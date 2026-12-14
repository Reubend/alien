// [Alien pure view (go) | 33 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }

// Part 1 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_in_jit_call_p .. rt_w2p_call_clo_barrier (8 routines).
// local
func xaAirRtW2pPoolPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_in_jit_call_p",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("node"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 400}},
							0,
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("node"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554352}},
								0,
							},
							2,
						},
						[]any{alSym("ret"), 1},
					},
					[]any{
						alSym("set!"),
						alSym("node"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554424}},
							0,
						},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_run_fresh_arena",
			[]any{[]any{alSym("th"), alSym("val")}, []any{alSym("direct"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("d"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("d"), 0},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("direct"), 0},
							[]any{alSym("call"), "rt_w2p_call_clo_barrier", alSym("th"), 0, 0},
							[]any{alSym("call-rt"), "rt_b_xa_try", alSym("th")},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{
							alSym("cd"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("u>"), alSym("d"), 64}, 64, alSym("d")},
						},
						[]any{alSym("nb"), alSym("i64"), []any{alSym("shl"), alSym("cd"), 5}},
						[]any{alSym("sbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 2560}}},
						[]any{alSym("abase"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
						[]any{alSym("aep"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-epoch")}},
						[]any{
							alSym("ep0"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
								[]any{alSym("tc-load"), alSym("gc-major-cnt")},
							},
						},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("sbuf")},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 63424}},
						alSym("nb"),
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("cd"), 1},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sbuf"), 2048}},
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 72192}},
							[]any{alSym("shl"), alSym("cd"), 3},
						},
					},
					[]any{alSym("tc-store"), alSym("arena-depth"), 0},
					[]any{alSym("tc-store"), alSym("arena-base"), 0},
					[]any{alSym("tc-store"), alSym("arena-epoch"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("res"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("direct"), 0},
									[]any{alSym("call"), "rt_w2p_call_clo_barrier", alSym("th"), 0, 0},
									[]any{alSym("call-rt"), "rt_b_xa_try", alSym("th")},
								},
							},
						},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 63424}},
							[]any{alSym("i64->ptr"), alSym("sbuf")},
							alSym("nb"),
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("cd"), 1},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 72192}},
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sbuf"), 2048}},
								[]any{alSym("shl"), alSym("cd"), 3},
							},
						},
						[]any{alSym("tc-store"), alSym("arena-depth"), alSym("cd")},
						[]any{alSym("tc-store"), alSym("arena-epoch"), alSym("aep")},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("+"),
									[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
									[]any{alSym("tc-load"), alSym("gc-major-cnt")},
								},
								alSym("ep0"),
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
									[]any{alSym("i"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("cd")},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 63424}, []any{alSym("shl"), alSym("i"), 5}},
										},
										0,
										alSym("ns"),
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
								[]any{alSym("tc-store"), alSym("arena-base"), alSym("ns")},
							},
							[]any{alSym("tc-store"), alSym("arena-base"), alSym("abase")},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("top"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), alSym("tc"), 63424},
										[]any{alSym("shl"), []any{alSym("-"), alSym("cd"), 1}, 5},
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("top")},
								16,
								[]any{
									alSym("or"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("top")}, 16},
									1,
								},
							},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_try_fresh_arena",
			[]any{[]any{alSym("th"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("tailcall"), "rt_w2p_run_fresh_arena", alSym("th"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_task_fresh_arena",
			[]any{[]any{alSym("th"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
				[]any{alSym("tailcall"), "rt_w2p_run_fresh_arena", alSym("th"), 1},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("res"),
						alSym("val"),
						[]any{alSym("call"), "rt_w2p_run_fresh_arena", alSym("th"), 0},
					},
					[]any{
						alSym("rp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("res")}, 5}},
					},
					[]any{alSym("tag"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 16}},
					[]any{alSym("payload"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 24}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("call"), "rt_w2p_is_ok_sym", alSym("tag")}, 0},
					[]any{alSym("ret"), alSym("payload")},
				},
				[]any{alSym("call-void"), "rt_fatal_str", alSym("payload")},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_task_vec_entry",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("self"), alSym("val"), []any{alSym("clo-self")}},
					[]any{
						alSym("sp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("self")}, 4}},
					},
					[]any{alSym("fn"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 40}},
					[]any{alSym("av"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 48}},
				},
				[]any{alSym("ret"), []any{alSym("call-rt"), "rt_call_clo_vec", alSym("fn"), alSym("av")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_task_fresh_p",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}}},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("sb"), 0}, []any{alSym("=="), alSym("sb"), 3}},
						1,
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_call_clo_task",
			[]any{
				[]any{alSym("clo"), alSym("val")},
				[]any{alSym("argc"), alSym("i64")},
				[]any{alSym("argv_i"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("argc"), 0},
					[]any{alSym("!="), []any{alSym("call"), "rt_w2p_task_fresh_p"}, 0},
				},
				[]any{alSym("tailcall"), "rt_w2p_task_fresh_arena", alSym("clo")},
			},
			[]any{
				alSym("tailcall"),
				"rt_w2p_call_clo_barrier",
				alSym("clo"),
				alSym("argc"),
				alSym("argv_i"),
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_call_clo_barrier",
			[]any{
				[]any{alSym("clo"), alSym("val")},
				[]any{alSym("argc"), alSym("i64")},
				[]any{alSym("argv_i"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("saved_ct"), alSym("i64"), []any{alSym("tc-load"), alSym("catch-top")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("saved_ct"), 0},
					[]any{
						alSym("ret"),
						[]any{alSym("call-rt"), "rt_call_clo", alSym("clo"), alSym("argc"), alSym("argv_i")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{alSym("rec"), alSym("i64"), []any{alSym("+"), alSym("saved_ct"), 32}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("rec"), []any{alSym("+"), alSym("tc"), 63392}},
						[]any{alSym("set!"), alSym("rec"), []any{alSym("+"), alSym("tc"), 66624}},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), alSym("rec"), []any{alSym("+"), alSym("tc"), 69632}},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_err_catch_depth"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("rp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("rec")}}},
						[]any{alSym("store"), alSym("i64"), alSym("rp"), 0, alSym("saved_ct")},
						[]any{alSym("store"), alSym("i64"), alSym("rp"), 8, []any{alSym("fp-get")}},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("rp"),
							16,
							[]any{alSym("ptr->i64"), []any{alSym("alloca"), 8}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("rp"), 24, []any{alSym("sym-addr"), "rt_bad_ret"}},
						[]any{alSym("tc-store"), alSym("catch-top"), alSym("rec")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("res"),
									alSym("val"),
									[]any{alSym("call-rt"), "rt_call_clo", alSym("clo"), alSym("argc"), alSym("argv_i")},
								},
							},
							[]any{alSym("tc-store"), alSym("catch-top"), alSym("saved_ct")},
							[]any{alSym("ret"), alSym("res")},
						},
					},
				},
			},
		},
	}
}

// Part 2 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_call_clo_task_vec .. rt_w2p_actor_reclaim_heap (3 routines).
// local
func xaAirRtW2pPoolPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_call_clo_task_vec",
			[]any{[]any{alSym("clo"), alSym("val")}, []any{alSym("args_vec"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("call"), "rt_w2p_task_fresh_p"}, 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("th"),
							alSym("val"),
							[]any{
								alSym("call"),
								"rt_alloc_clo",
								[]any{alSym("sym-addr"), "rt_w2p_task_vec_entry"},
								0,
								2,
								[]any{nil},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("th")}, 4}},
						40,
						alSym("clo"),
					},
					[]any{
						alSym("store"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("th")}, 4}},
						48,
						alSym("args_vec"),
					},
					[]any{alSym("tailcall"), "rt_w2p_task_fresh_arena", alSym("th")},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("saved_ct"), alSym("i64"), []any{alSym("tc-load"), alSym("catch-top")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("saved_ct"), 0},
					[]any{alSym("ret"), []any{alSym("call-rt"), "rt_call_clo_vec", alSym("clo"), alSym("args_vec")}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{alSym("rec"), alSym("i64"), []any{alSym("+"), alSym("saved_ct"), 32}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("rec"), []any{alSym("+"), alSym("tc"), 63392}},
						[]any{alSym("set!"), alSym("rec"), []any{alSym("+"), alSym("tc"), 66624}},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), alSym("rec"), []any{alSym("+"), alSym("tc"), 69632}},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_err_catch_depth"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("rp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("rec")}}},
						[]any{alSym("store"), alSym("i64"), alSym("rp"), 0, alSym("saved_ct")},
						[]any{alSym("store"), alSym("i64"), alSym("rp"), 8, []any{alSym("fp-get")}},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("rp"),
							16,
							[]any{alSym("ptr->i64"), []any{alSym("alloca"), 8}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("rp"), 24, []any{alSym("sym-addr"), "rt_bad_ret"}},
						[]any{alSym("tc-store"), alSym("catch-top"), alSym("rec")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("res"),
									alSym("val"),
									[]any{alSym("call-rt"), "rt_call_clo_vec", alSym("clo"), alSym("args_vec")},
								},
							},
							[]any{alSym("tc-store"), alSym("catch-top"), alSym("saved_ct")},
							[]any{alSym("ret"), alSym("res")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_apply1_entry",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("self"), alSym("val"), []any{alSym("clo-self")}},
					[]any{
						alSym("sp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("self")}, 4}},
					},
					[]any{alSym("fn"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 40}},
					[]any{alSym("arg"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 48}},
				},
				[]any{alSym("ret"), []any{alSym("call-clo"), alSym("fn"), alSym("arg")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_actor_reclaim_heap",
			[]any{[]any{alSym("tc"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_w2p_pool_reset_scratch"},
			[]any{alSym("tc-store"), alSym("is-major"), 0},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69632}},
						0,
					},
					0,
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
						[]any{alSym("oe"), alSym("i64"), []any{alSym("tc-load"), alSym("old-end")}},
						[]any{alSym("alt_s"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-start")}},
						[]any{alSym("alt_e"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-end")}},
						[]any{alSym("rb"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-buf")}},
						[]any{alSym("rc"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-cap")}},
						[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
						[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("os"), 0},
							[]any{alSym("u>"), alSym("oe"), alSym("os")},
						},
						[]any{
							alSym("sys-void"),
							alSym("munmap"),
							alSym("os"),
							[]any{alSym("-"), alSym("oe"), alSym("os")},
						},
					},
					[]any{alSym("tc-store"), alSym("old-start"), 0},
					[]any{alSym("tc-store"), alSym("old-end"), 0},
					[]any{alSym("tc-store"), alSym("old-bump"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("alt_s"), 0},
							[]any{alSym("!="), alSym("alt_s"), alSym("os")},
							[]any{alSym("!="), alSym("alt_s"), alSym("ns")},
							[]any{alSym("u>"), alSym("alt_e"), alSym("alt_s")},
						},
						[]any{
							alSym("sys-void"),
							alSym("munmap"),
							alSym("alt_s"),
							[]any{alSym("-"), alSym("alt_e"), alSym("alt_s")},
						},
					},
					[]any{alSym("tc-store"), alSym("old-alt-start"), 0},
					[]any{alSym("tc-store"), alSym("old-alt-end"), 0},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("!="), alSym("rb"), 0}, []any{alSym(">"), alSym("rc"), 0}},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("rb"), []any{alSym("shl"), alSym("rc"), 3}},
					},
					[]any{alSym("tc-store"), alSym("remset-buf"), 0},
					[]any{alSym("tc-store"), alSym("remset-count"), 0},
					[]any{alSym("tc-store"), alSym("remset-cap"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("ns"), 0},
							[]any{alSym("u>"), alSym("ne"), alSym("ns")},
							[]any{alSym("u>"), []any{alSym("-"), alSym("ne"), alSym("ns")}, 65536},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("nend"), alSym("i64"), []any{alSym("+"), alSym("ns"), 65536}}},
							[]any{
								alSym("sys-void"),
								alSym("munmap"),
								alSym("nend"),
								[]any{alSym("-"), alSym("ne"), alSym("nend")},
							},
							[]any{alSym("tc-store"), alSym("nursery-end"), alSym("nend")},
							[]any{alSym("tc-store"), alSym("nursery-size"), 65536},
							[]any{alSym("hl-set"), alSym("nend")},
						},
					},
					[]any{alSym("tc-store"), alSym("semi-size"), 65536},
				},
			},
		},
	}
}

// Part 3 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_actor_catch (1 routine).
// local
func xaAirRtW2pPoolPart03() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_actor_catch",
			[]any{[]any{alSym("msg"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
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
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 264}},
							0,
						},
					},
					[]any{
						alSym("sv"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("act"), 0},
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 96},
							0,
						},
					},
					[]any{alSym("cur_msg"), alSym("val"), alSym("msg")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 63392}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 504}},
					0,
					0,
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sv"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_err_pfx"}},
						[]any{alSym("call-void"), "rt_write_cstr", 2, alSym("cur_msg")},
						[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_nl"}},
						[]any{alSym("sys-void"), alSym("exit_group"), 1},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 344}},
					0,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 0},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 352}},
					0,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 8},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 360}},
					0,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 16},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 376}},
					0,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 24},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 384}},
					0,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 32},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 392}},
					0,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 40},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69632}},
							0,
						},
						0,
					},
					[]any{alSym("call-void"), "rt_sb_unlock_locks", alSym("cur_msg")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sb_ptr"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69632}},
									0,
								},
							},
							[]any{
								alSym("is_n"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb_ptr")}, 2376},
							},
							[]any{alSym("in_sblim"), alSym("i64"), []any{alSym("tc-load"), alSym("sb-stack-limit")}},
							[]any{
								alSym("out_sblim"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb_ptr")}, 216},
							},
							[]any{alSym("mw"), alSym("i64"), []any{alSym("val->i64"), alSym("cur_msg")}},
							[]any{alSym("mobj"), alSym("i64"), []any{alSym("and"), alSym("mw"), -8}},
							[]any{alSym("ns0"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("ne0"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
							[]any{alSym("os0"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
							[]any{alSym("oe0"), alSym("i64"), []any{alSym("tc-load"), alSym("old-end")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("in_sblim"), 0},
								[]any{alSym("!="), alSym("in_sblim"), alSym("out_sblim")},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("tc-store"), alSym("sb-stack-limit"), 0},
								[]any{
									alSym("sys-void"),
									alSym("munmap"),
									[]any{alSym("-"), alSym("in_sblim"), 131072},
									16777216,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("ns0"), 0},
									[]any{alSym("u>="), alSym("mobj"), alSym("ns0")},
									[]any{alSym("u<"), alSym("mobj"), alSym("ne0")},
								},
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("os0"), 0},
									[]any{alSym("u>="), alSym("mobj"), alSym("os0")},
									[]any{alSym("u<"), alSym("mobj"), alSym("oe0")},
								},
							},
							[]any{alSym("set!"), alSym("cur_msg"), []any{alSym("data"), "rt_d_msg_user"}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("is_n"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("j0"),
										alSym("i64"),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_job"}},
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("j0"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("jn"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("j0")}, 8},
											},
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
											[]any{
												alSym("done_p"),
												alSym("ptr"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_done"}},
											},
										},
										[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("j0")}, 16, alSym("jn")},
										[]any{
											alSym("while"),
											[]any{alSym("=="), 1, 1},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("d"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("done_p"), 0}}},
												[]any{alSym("if"), []any{alSym("u>="), alSym("d"), alSym("nw")}, []any{alSym("break")}},
												[]any{
													alSym("sys-void"),
													alSym("futex"),
													[]any{alSym("sym-addr"), "rt_pool_l0_done"},
													128,
													alSym("d"),
													0,
													0,
													0,
												},
											},
										},
										[]any{
											alSym("store-rel"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_job"}},
											0,
											0,
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("out_a"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("j0")}, 40},
												},
												[]any{
													alSym("mbytes"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("j0")}, 48},
												},
												[]any{alSym("k"), alSym("i64"), 0},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("out_a"), 0},
												[]any{
													alSym("while"),
													[]any{alSym("<"), alSym("k"), alSym("jn")},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("e"),
																alSym("i64"),
																[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out_a")}, alSym("k"), 8, 0},
															},
														},
														[]any{
															alSym("if"),
															[]any{
																alSym("or"),
																[]any{alSym("=="), []any{alSym("and"), alSym("e"), 7}, 1},
																[]any{alSym("=="), []any{alSym("and"), alSym("e"), 7}, 3},
															},
															[]any{alSym("call-void"), "rt_w2p_msg_free", []any{alSym("and"), alSym("e"), -8}},
														},
													},
													[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("mbytes"), 0},
												[]any{alSym("sys-void"), alSym("munmap"), alSym("j0"), alSym("mbytes")},
											},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("j1"),
										alSym("i64"),
										[]any{
											alSym("xchg"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_job"}},
											0,
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("j1"), 0},
									[]any{
										alSym("xchg"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("j1")},
										16,
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("j1")}, 8},
									},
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
													alSym("load-acq"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_helpers"}},
													0,
												},
											},
										},
										[]any{alSym("if"), []any{alSym("=="), alSym("h"), 0}, []any{alSym("break")}},
										[]any{
											alSym("sys-void"),
											alSym("futex"),
											[]any{alSym("sym-addr"), "rt_pool_l1_helpers"},
											128,
											alSym("h"),
											0,
											0,
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("j1"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("jn1"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("j1")}, 8},
											},
											[]any{
												alSym("out_a"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("j1")}, 40},
											},
											[]any{alSym("k"), alSym("i64"), 0},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("out_a"), 0},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("k"), alSym("jn1")},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("e"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out_a")}, alSym("k"), 8, 0},
														},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("or"),
															[]any{alSym("=="), []any{alSym("and"), alSym("e"), 7}, 1},
															[]any{alSym("=="), []any{alSym("and"), alSym("e"), 7}, 3},
														},
														[]any{alSym("call-void"), "rt_w2p_msg_free", []any{alSym("and"), alSym("e"), -8}},
													},
												},
												[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
											},
										},
									},
								},
							},
						},
						[]any{alSym("call-void"), "rt_w2p_pool_exit_steal", alSym("sb_ptr")},
					},
				},
				[]any{alSym("call-void"), "rt_sb_unlock_locks", alSym("cur_msg")},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("node"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
									0,
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("node"), 0}, []any{alSym("break")}},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
							0,
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554424}},
								0,
							},
						},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("node"), 33554432},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 296}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 304}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 488}},
					0,
					0,
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sblim"), alSym("i64"), []any{alSym("tc-load"), alSym("sb-stack-limit")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("sblim"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("tc-store"), alSym("sb-stack-limit"), 0},
							[]any{alSym("sys-void"), alSym("munmap"), []any{alSym("-"), alSym("sblim"), 131072}, 16777216},
						},
					},
				},
				[]any{alSym("call-void"), "rt_w2p_actor_reclaim_heap", alSym("tc")},
				[]any{alSym("call-void"), "rt_sb_longjmp", []any{nil}},
				[]any{alSym("ret")},
			},
		},
	}
}

// Part 4 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_apply_list_entry .. rt_w2p_coll_elem (3 routines).
// local
func xaAirRtW2pPoolPart04() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_apply_list_entry",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc0"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("act"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 264}},
							0,
						},
					},
					[]any{alSym("sv"), alSym("ptr"), []any{alSym("alloca"), 48}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("sv"),
					0,
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 344}},
						0,
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("sv"),
					8,
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 352}},
						0,
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("sv"),
					16,
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 360}},
						0,
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("sv"),
					24,
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 376}},
						0,
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("sv"),
					32,
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 384}},
						0,
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("sv"),
					40,
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 392}},
						0,
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("act")},
					96,
					[]any{alSym("ptr->i64"), alSym("sv")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 63392}},
					0,
					[]any{alSym("sym-addr"), "rt_w2p_actor_catch"},
				},
				[]any{alSym("tc-store"), alSym("sandbox"), 0},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("fn"),
							alSym("val"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("act")}, 80},
						},
						[]any{
							alSym("amsg"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 88},
						},
					},
					[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("act")}, 80, []any{nil}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("args"), alSym("val"), []any{nil}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("amsg"), 0},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("dec"), alSym("val")}, []any{alSym("ok"), alSym("i64")}},
								[]any{alSym("call"), "rt_wire_decode", alSym("amsg")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 88, 0},
								[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("amsg")},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("ok"), 0},
									[]any{alSym("set!"), alSym("args"), alSym("dec")},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("_ign"),
									alSym("val"),
									[]any{alSym("call-rt"), "rt_apply_list", alSym("fn"), alSym("args")},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("tc1"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
									[]any{
										alSym("act1"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 264}},
											0,
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 63392}},
									0,
									0,
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("act1"), 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act1")}, 96, 0},
								},
								[]any{alSym("call-void"), "rt_w2p_actor_reclaim_heap", alSym("tc1")},
							},
							[]any{alSym("ret"), []any{nil}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pmap_chunk_entry",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("self"), alSym("val"), []any{alSym("clo-self")}},
					[]any{
						alSym("sp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("self")}, 4}},
					},
					[]any{alSym("fn"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 40}},
					[]any{alSym("v"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 48}},
					[]any{
						alSym("lo"),
						alSym("i64"),
						[]any{
							alSym("sar"),
							[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("sp"), 56}},
							3,
						},
					},
					[]any{
						alSym("hi"),
						alSym("i64"),
						[]any{
							alSym("sar"),
							[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("sp"), 64}},
							3,
						},
					},
					[]any{alSym("cnt"), alSym("i64"), []any{alSym("-"), alSym("hi"), alSym("lo")}},
					[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("cnt")}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("cnt")},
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
									[]any{alSym("+"), alSym("lo"), alSym("i")},
									8,
									16,
								},
							},
							[]any{alSym("res"), alSym("val"), []any{alSym("call-clo"), alSym("fn"), alSym("el")}},
							[]any{alSym("oobj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5}},
							[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u>="), alSym("oobj"), alSym("ns")},
								[]any{alSym("u<"), alSym("oobj"), alSym("ne")},
							},
							[]any{
								alSym("storex"),
								alSym("val"),
								[]any{alSym("i64->ptr"), alSym("oobj")},
								alSym("i"),
								8,
								16,
								alSym("res"),
							},
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), alSym("oobj"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("i"), 3}}},
								[]any{alSym("val->i64"), alSym("res")},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_coll_elem",
			[]any{[]any{alSym("coll"), alSym("val")}, []any{alSym("idx"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("coll")}},
					[]any{
						alSym("sub"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
								0,
							},
							248,
						},
					},
					[]any{alSym("iv"), alSym("val"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("idx"), 3}}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 104},
					[]any{
						alSym("ret"),
						[]any{
							alSym("loadx"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
							alSym("idx"),
							8,
							16,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 136},
					[]any{alSym("ret"), []any{alSym("call"), "rt_b_i64_vec_ref", alSym("coll"), alSym("iv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 56},
					[]any{alSym("ret"), []any{alSym("call"), "rt_b_f64_vec_ref", alSym("coll"), alSym("iv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 88},
					[]any{alSym("ret"), []any{alSym("call"), "rt_b_f32_vec_ref", alSym("coll"), alSym("iv")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 184},
					[]any{alSym("ret"), []any{alSym("call"), "rt_b_i32_vec_ref", alSym("coll"), alSym("iv")}},
				},
				[]any{alSym("ret"), []any{alSym("call"), "rt_b_u8_vec_ref", alSym("coll"), alSym("iv")}},
			},
		},
	}
}

// Part 5 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pfold_chunk_entry .. rt_w2p_count_allowed_cpus (3 routines).
// local
func xaAirRtW2pPoolPart05() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_pfold_chunk_entry",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("self"), alSym("val"), []any{alSym("clo-self")}},
					[]any{
						alSym("sp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("self")}, 4}},
					},
					[]any{alSym("map_fn"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 40}},
					[]any{alSym("comb"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 48}},
					[]any{alSym("acc"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 56}},
					[]any{alSym("xs"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 64}},
					[]any{
						alSym("lo"),
						alSym("i64"),
						[]any{
							alSym("sar"),
							[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("sp"), 72}},
							3,
						},
					},
					[]any{
						alSym("hi"),
						alSym("i64"),
						[]any{
							alSym("sar"),
							[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("sp"), 80}},
							3,
						},
					},
					[]any{
						alSym("sub"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("xs")}, 5}},
								0,
							},
							248,
						},
					},
					[]any{alSym("i"), alSym("i64"), alSym("lo")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("sub"), 104},
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("comb")}, 4}},
								8,
							},
							[]any{alSym("sym-addr"), "rt_b_add"},
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("hi")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("el"),
										alSym("val"),
										[]any{
											alSym("loadx"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("xs")}, 5}},
											alSym("i"),
											8,
											16,
										},
									},
									[]any{alSym("mv"), alSym("val"), []any{alSym("call-clo"), alSym("map_fn"), alSym("el")}},
									[]any{alSym("aw"), alSym("i64"), []any{alSym("val->i64"), alSym("acc")}},
									[]any{alSym("mw"), alSym("i64"), []any{alSym("val->i64"), alSym("mv")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("aw"), alSym("mw")}, 7}, 0},
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("sw"), alSym("i64")}, []any{alSym("ov"), alSym("b1")}},
										[]any{alSym("add-ovf"), alSym("aw"), alSym("mw")},
										[]any{
											alSym("if"),
											alSym("ov"),
											[]any{
												alSym("set!"),
												alSym("acc"),
												[]any{alSym("call-clo"), alSym("comb"), alSym("acc"), alSym("mv")},
											},
											[]any{alSym("set!"), alSym("acc"), []any{alSym("i64->val"), alSym("sw")}},
										},
									},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{alSym("call-clo"), alSym("comb"), alSym("acc"), alSym("mv")},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("ret"), alSym("acc")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 104},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("hi")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("el"),
									alSym("val"),
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("xs")}, 5}},
										alSym("i"),
										8,
										16,
									},
								},
								[]any{alSym("mv"), alSym("val"), []any{alSym("call-clo"), alSym("map_fn"), alSym("el")}},
							},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{alSym("call-clo"), alSym("comb"), alSym("acc"), alSym("mv")},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), 136},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("hi")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("raw"),
										alSym("i64"),
										[]any{
											alSym("loadx"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("xs")}, 5}},
											alSym("i"),
											8,
											16,
										},
									},
									[]any{
										alSym("el"),
										alSym("val"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("sar"), []any{alSym("shl"), alSym("raw"), 3}, 3}, alSym("raw")},
											[]any{alSym("fix-word"), []any{alSym("shl"), alSym("raw"), 3}},
											[]any{alSym("call"), "rt_i64_to_val", alSym("raw")},
										},
									},
									[]any{alSym("mv"), alSym("val"), []any{alSym("call-clo"), alSym("map_fn"), alSym("el")}},
								},
								[]any{
									alSym("set!"),
									alSym("acc"),
									[]any{alSym("call-clo"), alSym("comb"), alSym("acc"), alSym("mv")},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 248},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("hi")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("el"),
											alSym("val"),
											[]any{
												alSym("fix-word"),
												[]any{
													alSym("shl"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i8"),
															[]any{
																alSym("i64->ptr"),
																[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("xs")}, 5}, 16},
															},
															alSym("i"),
														},
													},
													3,
												},
											},
										},
										[]any{alSym("mv"), alSym("val"), []any{alSym("call-clo"), alSym("map_fn"), alSym("el")}},
									},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{alSym("call-clo"), alSym("comb"), alSym("acc"), alSym("mv")},
									},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 184},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("hi")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("el"),
												alSym("val"),
												[]any{
													alSym("fix-word"),
													[]any{
														alSym("shl"),
														[]any{
															alSym("sext"),
															alSym("i64"),
															[]any{
																alSym("loadx"),
																alSym("i32"),
																[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("xs")}, 5}},
																alSym("i"),
																4,
																16,
															},
														},
														3,
													},
												},
											},
											[]any{alSym("mv"), alSym("val"), []any{alSym("call-clo"), alSym("map_fn"), alSym("el")}},
										},
										[]any{
											alSym("set!"),
											alSym("acc"),
											[]any{alSym("call-clo"), alSym("comb"), alSym("acc"), alSym("mv")},
										},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("hi")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("el"),
												alSym("val"),
												[]any{alSym("call"), "rt_w2p_coll_elem", alSym("xs"), alSym("i")},
											},
											[]any{alSym("mv"), alSym("val"), []any{alSym("call-clo"), alSym("map_fn"), alSym("el")}},
										},
										[]any{
											alSym("set!"),
											alSym("acc"),
											[]any{alSym("call-clo"), alSym("comb"), alSym("acc"), alSym("mv")},
										},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
							},
						},
					},
				},
				[]any{alSym("ret"), alSym("acc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_alloc_vec_nil",
			[]any{[]any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym(">"), alSym("n"), 33554432}},
				[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("*"), alSym("n"), 8}}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("pp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 104},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{alSym("storex"), alSym("val"), alSym("pp"), alSym("i"), 8, 16, []any{nil}},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_count_allowed_cpus",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("fd"),
						alSym("i64"),
						[]any{
							alSym("sys"),
							alSym("openat"),
							-100,
							[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2p_thread_status"}},
							0,
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 4096}},
						[]any{
							alSym("nr"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("read"), alSym("fd"), []any{alSym("ptr->i64"), alSym("buf")}, 4096},
						},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
					[]any{
						alSym("while"),
						[]any{alSym("<="), []any{alSym("+"), alSym("i"), 13}, alSym("nr")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("ptr+"), alSym("buf"), alSym("i")}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("p"), 0}, 7812726516167831619},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 8}},
										1684371311,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 12}},
										58,
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("cnt"), alSym("i64"), 0}},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 13}},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("i"), alSym("nr")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("c"),
													alSym("i64"),
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("buf"), alSym("i")}},
												},
												[]any{alSym("lc"), alSym("i64"), []any{alSym("or"), alSym("c"), 32}},
											},
											[]any{alSym("if"), []any{alSym("=="), alSym("c"), 10}, []any{alSym("ret"), alSym("cnt")}},
											[]any{
												alSym("if"),
												[]any{alSym("and"), []any{alSym(">="), alSym("c"), 48}, []any{alSym("<="), alSym("c"), 57}},
												[]any{
													alSym("set!"),
													alSym("cnt"),
													[]any{alSym("+"), alSym("cnt"), []any{alSym("popcnt"), []any{alSym("-"), alSym("c"), 48}}},
												},
												[]any{
													alSym("if"),
													[]any{alSym("and"), []any{alSym(">="), alSym("lc"), 97}, []any{alSym("<="), alSym("lc"), 102}},
													[]any{
														alSym("set!"),
														alSym("cnt"),
														[]any{alSym("+"), alSym("cnt"), []any{alSym("popcnt"), []any{alSym("-"), alSym("lc"), 87}}},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("and"),
															[]any{alSym("!="), alSym("c"), 44},
															[]any{alSym("!="), alSym("c"), 9},
															[]any{alSym("!="), alSym("c"), 32},
														},
														[]any{alSym("ret"), 0},
													},
												},
											},
											[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
										},
									},
									[]any{alSym("ret"), 0},
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("<"), alSym("i"), alSym("nr")},
								[]any{
									alSym("!="),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("buf"), alSym("i")}},
									10,
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("ret"), 0},
				},
			},
		},
	}
}

// Part 6 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_count_online_cpus .. rt_w2p_pool_alloc_scratch (4 routines).
// local
func xaAirRtW2pPoolPart06() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_count_online_cpus",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("fd"),
						alSym("i64"),
						[]any{
							alSym("sys"),
							alSym("openat"),
							-100,
							[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2p_cpu_online"}},
							0,
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), 4}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 128}},
						[]any{
							alSym("nr"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("read"), alSym("fd"), []any{alSym("ptr->i64"), alSym("buf")}, 127},
						},
					},
					[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
					[]any{alSym("if"), []any{alSym("<="), alSym("nr"), 0}, []any{alSym("ret"), 4}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("cnt"), alSym("i64"), 0}, []any{alSym("i"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("nr")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("c"),
										alSym("i64"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("buf"), alSym("i")}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym(">="), alSym("c"), 48}, []any{alSym("<="), alSym("c"), 57}},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("a"), alSym("i64"), 0}},
										[]any{
											alSym("while"),
											[]any{
												alSym("and"),
												[]any{alSym("<"), alSym("i"), alSym("nr")},
												[]any{
													alSym(">="),
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("buf"), alSym("i")}},
													48,
												},
												[]any{
													alSym("<="),
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("buf"), alSym("i")}},
													57,
												},
											},
											[]any{
												alSym("set!"),
												alSym("a"),
												[]any{
													alSym("+"),
													[]any{alSym("*"), alSym("a"), 10},
													[]any{
														alSym("-"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("buf"), alSym("i")}},
														48,
													},
												},
											},
											[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("<"), alSym("i"), alSym("nr")},
												[]any{
													alSym("=="),
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("buf"), alSym("i")}},
													45,
												},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("b"), alSym("i64"), 0}},
												[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
												[]any{
													alSym("while"),
													[]any{
														alSym("and"),
														[]any{alSym("<"), alSym("i"), alSym("nr")},
														[]any{
															alSym(">="),
															[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("buf"), alSym("i")}},
															48,
														},
														[]any{
															alSym("<="),
															[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("buf"), alSym("i")}},
															57,
														},
													},
													[]any{
														alSym("set!"),
														alSym("b"),
														[]any{
															alSym("+"),
															[]any{alSym("*"), alSym("b"), 10},
															[]any{
																alSym("-"),
																[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("buf"), alSym("i")}},
																48,
															},
														},
													},
													[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
												},
												[]any{
													alSym("if"),
													[]any{alSym(">="), alSym("b"), alSym("a")},
													[]any{
														alSym("set!"),
														alSym("cnt"),
														[]any{alSym("+"), alSym("cnt"), []any{alSym("+"), []any{alSym("-"), alSym("b"), alSym("a")}, 1}},
													},
												},
											},
											[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
										},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
							},
						},
						[]any{alSym("ret"), []any{alSym("if"), []any{alSym(">"), alSym("cnt"), 0}, alSym("cnt"), 4}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_env_max_workers",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("vp"), alSym("i64")}, []any{alSym("vl"), alSym("i64")}},
				[]any{
					alSym("call"),
					"rt_w2p_env_get",
					[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2p_env_max_workers"}},
					23,
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("vp"), 0}, []any{alSym("=="), alSym("vl"), 0}},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("acc"), alSym("i64"), 0}, []any{alSym("i"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("vl")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ch"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("vp")}, alSym("i")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<"), alSym("ch"), 48}, []any{alSym(">"), alSym("ch"), 57}},
								[]any{alSym("ret"), 1},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("d"), alSym("i64"), []any{alSym("-"), alSym("ch"), 48}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u>"), alSym("acc"), 922337203685477580},
										[]any{
											alSym("and"),
											[]any{alSym("=="), alSym("acc"), 922337203685477580},
											[]any{alSym(">"), alSym("d"), 7},
										},
									},
									[]any{alSym("ret"), 1},
								},
								[]any{
									alSym("set!"),
									alSym("acc"),
									[]any{alSym("+"), []any{alSym("*"), alSym("acc"), 10}, alSym("d")},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("acc"), 0}, []any{alSym("ret"), 1}},
					[]any{
						alSym("ret"),
						[]any{alSym("if"), []any{alSym(">"), alSym("acc"), 1024}, 1024, alSym("acc")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pool_worker_count",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ncpu0"), alSym("i64"), []any{alSym("call"), "rt_w2p_count_allowed_cpus"}},
					[]any{
						alSym("ncpu"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("ncpu0"), 0},
							[]any{alSym("call"), "rt_w2p_count_online_cpus"},
							alSym("ncpu0"),
						},
					},
					[]any{alSym("base"), alSym("i64"), []any{alSym("call"), "rt_w2p_pool_cap_of", alSym("ncpu")}},
					[]any{alSym("env_tot"), alSym("i64"), []any{alSym("call"), "rt_w2p_env_max_workers"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("env_tot"), 1},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("ecap"), alSym("i64"), []any{alSym("-"), alSym("env_tot"), 1}}},
						[]any{
							alSym("ret"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("ecap"), alSym("base")},
								alSym("ecap"),
								alSym("base"),
							},
						},
					},
				},
				[]any{alSym("ret"), alSym("base")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pool_nursery_sz",
			nil,
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("semi"), alSym("i64"), []any{alSym("call"), "rt_w2p_semi_sz"}},
					[]any{
						alSym("wsz"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("u>"), alSym("semi"), 16777216}, 16777216, alSym("semi")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("semi"), 16777216},
					[]any{alSym("ret"), alSym("wsz"), 34},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_opt_sbworker"}},
								0,
							},
							0,
						},
						[]any{alSym("!="), []any{alSym("call"), "rt_w1s_rlim_ge2", -1}, 0},
					},
					[]any{alSym("ret"), alSym("wsz"), 16418},
				},
				[]any{alSym("ret"), alSym("wsz"), 34},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pool_alloc_scratch",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sc"), alSym("i64"), []any{alSym("call"), "rt_perm_alloc", 2688}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("sc"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("ssz0"), alSym("i64")}, []any{alSym("mfl0"), alSym("i64")}},
					[]any{alSym("call"), "rt_w2p_pool_nursery_sz"},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ssz"), alSym("i64"), alSym("ssz0")},
							[]any{alSym("mfl"), alSym("i64"), alSym("mfl0")},
							[]any{
								alSym("ns"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("mmap"), 0, alSym("ssz"), 3, alSym("mfl"), -1, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("<="), alSym("ns"), 0}, []any{alSym("u>"), alSym("ns"), -4096}},
								[]any{alSym("!="), alSym("mfl"), 34},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("ssz"), 16777216},
								[]any{alSym("set!"), alSym("mfl"), 34},
								[]any{
									alSym("set!"),
									alSym("ns"),
									[]any{alSym("sys"), alSym("mmap"), 0, alSym("ssz"), 3, 34, -1, 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("ns"), 0}, []any{alSym("u>"), alSym("ns"), -4096}},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("mfl"), 16418},
							[]any{alSym("call-void"), "rt_w1s_thp_hint", alSym("ns"), alSym("ssz"), 0},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("os"), alSym("i64"), 0}, []any{alSym("oe"), alSym("i64"), 0}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("mfl"), 16418},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("osz"), alSym("i64"), []any{alSym("shl"), alSym("ssz"), 1}},
										[]any{
											alSym("om"),
											alSym("i64"),
											[]any{alSym("sys"), alSym("mmap"), 0, alSym("osz"), 3, 16418, -1, 0},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym(">"), alSym("om"), 0}, []any{alSym("u<="), alSym("om"), -4096}},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("os"), alSym("om")},
											[]any{alSym("set!"), alSym("oe"), []any{alSym("+"), alSym("om"), alSym("osz")}},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sc")}}},
								[]any{alSym("store"), alSym("i64"), alSym("sp"), 0, alSym("ns")},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("sp"),
									8,
									[]any{alSym("+"), alSym("ns"), alSym("ssz")},
								},
								[]any{alSym("store"), alSym("i64"), alSym("sp"), 16, alSym("ssz")},
								[]any{alSym("store"), alSym("i64"), alSym("sp"), 24, alSym("os")},
								[]any{alSym("store"), alSym("i64"), alSym("sp"), 32, alSym("oe")},
								[]any{alSym("store"), alSym("i64"), alSym("sp"), 40, alSym("os")},
								[]any{alSym("store"), alSym("i64"), alSym("sp"), 48, 0},
								[]any{alSym("store"), alSym("i64"), alSym("sp"), 56, 0},
								[]any{alSym("store"), alSym("i64"), alSym("sp"), 64, alSym("ssz")},
								[]any{alSym("store"), alSym("i64"), alSym("sp"), 72, []any{alSym("+"), alSym("sc"), 80}},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sc"), 2128}},
									0,
									0,
								},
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
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sc"), 2672}},
									0,
									0,
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sc"), 2680}},
									0,
									0,
								},
								[]any{alSym("ret"), alSym("sc")},
							},
						},
					},
				},
			},
		},
	}
}

// Part 7 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_reset_scratch (1 routine).
// local
func xaAirRtW2pPoolPart07() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_pool_reset_scratch",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("sc"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("sc"), 0}, 0},
					[]any{alSym("call-void"), "rt_w2p_sbin_release_all", 0},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("sc"), 56, 0},
						[]any{alSym("store"), alSym("i64"), alSym("sc"), 64, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("sc"), 72}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_fut_weak_release_all", alSym("tc"), 0},
						[]any{alSym("call-void"), "rt_w2p_fut_drain_dead", alSym("tc")},
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("sc"), 104, 0},
				[]any{alSym("store"), alSym("i64"), alSym("sc"), 112, 0},
				[]any{alSym("store"), alSym("i64"), alSym("sc"), 120, 0},
				[]any{alSym("store"), alSym("i64"), alSym("sc"), 128, 0},
				[]any{alSym("store"), alSym("i64"), alSym("sc"), 136, 0},
				[]any{alSym("store"), alSym("i64"), alSym("sc"), 144, 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
					[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
				},
				[]any{alSym("hp-set"), alSym("ns")},
				[]any{alSym("hl-set"), alSym("ne")},
				[]any{alSym("tc-store"), alSym("old-bump"), alSym("os")},
				[]any{alSym("tc-store"), alSym("remset-count"), 0},
				[]any{alSym("tc-store"), alSym("arena-depth"), 0},
				[]any{alSym("tc-store"), alSym("arena-base"), 0},
				[]any{alSym("tc-store"), alSym("mv-count"), 0},
				[]any{alSym("tc-store"), alSym("mv-marker"), 0},
				[]any{alSym("tc-store"), alSym("catch-top"), 0},
				[]any{alSym("tc-store"), alSym("mv-roots"), 0, []any{nil}},
				[]any{alSym("tc-store"), alSym("mv-roots"), 1, []any{nil}},
				[]any{alSym("tc-store"), alSym("mv-roots"), 2, []any{nil}},
				[]any{alSym("tc-store"), alSym("mv-roots"), 3, []any{nil}},
				[]any{alSym("tc-store"), alSym("root-stash"), []any{nil}},
			},
		},
	}
}

// Part 8 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_enter_steal (1 routine).
// local
func xaAirRtW2pPoolPart08() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_pool_enter_steal",
			[]any{[]any{alSym("save_buf"), alSym("i64")}, []any{alSym("is_nest"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("sc"), alSym("i64"), 0},
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("is_nest"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sc0"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_scratch"}},
									0,
								},
							},
						},
						[]any{alSym("set!"), alSym("sc"), alSym("sc0")},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sc"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("sc"), []any{alSym("call"), "rt_w2p_pool_alloc_scratch"}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sc"), 0},
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_clone_err"}},
								},
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_scratch"}},
									0,
									alSym("sc"),
								},
							},
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("sc"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69640}},
								0,
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sc"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("sc"), []any{alSym("call"), "rt_w2p_pool_alloc_scratch"}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sc"), 0},
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_clone_err"}},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69640}},
									0,
									alSym("sc"),
								},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sb"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("save_buf")}}},
					[]any{alSym("store"), alSym("i64"), alSym("sb"), 0, []any{alSym("hp-get")}},
					[]any{alSym("store"), alSym("i64"), alSym("sb"), 8, []any{alSym("hl-get")}},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						16,
						[]any{alSym("tc-load"), alSym("nursery-start")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						24,
						[]any{alSym("tc-load"), alSym("nursery-end")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						32,
						[]any{alSym("tc-load"), alSym("nursery-size")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						40,
						[]any{alSym("tc-load"), alSym("old-start")},
					},
					[]any{alSym("store"), alSym("i64"), alSym("sb"), 48, []any{alSym("tc-load"), alSym("old-end")}},
					[]any{alSym("store"), alSym("i64"), alSym("sb"), 56, []any{alSym("tc-load"), alSym("old-bump")}},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						64,
						[]any{alSym("tc-load"), alSym("old-alt-start")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						72,
						[]any{alSym("tc-load"), alSym("old-alt-end")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						80,
						[]any{alSym("tc-load"), alSym("semi-size")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						88,
						[]any{alSym("tc-load"), alSym("remset-buf")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						96,
						[]any{alSym("tc-load"), alSym("remset-count")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						104,
						[]any{alSym("tc-load"), alSym("remset-cap")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						112,
						[]any{alSym("tc-load"), alSym("arena-base")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						120,
						[]any{alSym("tc-load"), alSym("arena-depth")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						128,
						[]any{alSym("tc-load"), alSym("non-main")},
					},
					[]any{
						alSym("store"),
						alSym("val"),
						alSym("sb"),
						136,
						[]any{alSym("tc-load"), alSym("mv-roots"), 0},
					},
					[]any{
						alSym("store"),
						alSym("val"),
						alSym("sb"),
						144,
						[]any{alSym("tc-load"), alSym("mv-roots"), 1},
					},
					[]any{
						alSym("store"),
						alSym("val"),
						alSym("sb"),
						152,
						[]any{alSym("tc-load"), alSym("mv-roots"), 2},
					},
					[]any{
						alSym("store"),
						alSym("val"),
						alSym("sb"),
						160,
						[]any{alSym("tc-load"), alSym("mv-roots"), 3},
					},
					[]any{
						alSym("store"),
						alSym("val"),
						alSym("sb"),
						168,
						[]any{alSym("tc-load"), alSym("root-stash")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						176,
						[]any{alSym("tc-load"), alSym("catch-top")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						184,
						[]any{alSym("tc-load"), alSym("mv-count")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						192,
						[]any{alSym("tc-load"), alSym("mv-marker")},
					},
					[]any{alSym("store"), alSym("i64"), alSym("sb"), 200, alSym("sc")},
					[]any{alSym("store"), alSym("i64"), alSym("sb"), 208, []any{alSym("tc-load"), alSym("sandbox")}},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						216,
						[]any{alSym("tc-load"), alSym("sb-stack-limit")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						224,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69632}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						232,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 432}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						240,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						248,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69696}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						2304,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69704}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						2312,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69712}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						2320,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						2328,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69752}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						2336,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69760}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						2344,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69768}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						2352,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69776}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						2360,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69784}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						2368,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69792}},
							0,
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("sb"), 2376, alSym("is_nest")},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("sb"),
						2384,
						[]any{alSym("tc-load"), alSym("arena-epoch")},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("ad"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}}},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("ad"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("cad"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym(">"), alSym("ad"), 64}, 64, alSym("ad")},
									},
								},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("save_buf"), 256}},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 63424}},
									[]any{alSym("shl"), alSym("cad"), 5},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("cad"), 1},
									[]any{
										alSym("memcpy"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("save_buf"), 2392}},
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 72192}},
										[]any{alSym("shl"), alSym("cad"), 3},
									},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("scp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sc")}}},
						[]any{alSym("hp-set"), []any{alSym("load"), alSym("i64"), alSym("scp"), 0}},
						[]any{alSym("hl-set"), []any{alSym("load"), alSym("i64"), alSym("scp"), 8}},
						[]any{
							alSym("tc-store"),
							alSym("nursery-start"),
							[]any{alSym("load"), alSym("i64"), alSym("scp"), 0},
						},
						[]any{
							alSym("tc-store"),
							alSym("nursery-end"),
							[]any{alSym("load"), alSym("i64"), alSym("scp"), 8},
						},
						[]any{
							alSym("tc-store"),
							alSym("nursery-size"),
							[]any{alSym("load"), alSym("i64"), alSym("scp"), 16},
						},
						[]any{
							alSym("tc-store"),
							alSym("old-start"),
							[]any{alSym("load"), alSym("i64"), alSym("scp"), 24},
						},
						[]any{alSym("tc-store"), alSym("old-end"), []any{alSym("load"), alSym("i64"), alSym("scp"), 32}},
						[]any{
							alSym("tc-store"),
							alSym("old-bump"),
							[]any{alSym("load"), alSym("i64"), alSym("scp"), 40},
						},
						[]any{alSym("tc-store"), alSym("old-alt-start"), 0},
						[]any{alSym("tc-store"), alSym("old-alt-end"), 0},
						[]any{
							alSym("tc-store"),
							alSym("remset-buf"),
							[]any{alSym("load"), alSym("i64"), alSym("scp"), 48},
						},
						[]any{alSym("tc-store"), alSym("remset-count"), 0},
						[]any{
							alSym("tc-store"),
							alSym("remset-cap"),
							[]any{alSym("load"), alSym("i64"), alSym("scp"), 56},
						},
						[]any{
							alSym("tc-store"),
							alSym("semi-size"),
							[]any{alSym("load"), alSym("i64"), alSym("scp"), 64},
						},
						[]any{alSym("tc-store"), alSym("arena-base"), 0},
						[]any{alSym("tc-store"), alSym("arena-depth"), 0},
						[]any{alSym("tc-store"), alSym("arena-epoch"), 0},
						[]any{alSym("tc-store"), alSym("non-main"), 2},
						[]any{alSym("tc-store"), alSym("sandbox"), 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69632}},
							0,
							alSym("save_buf"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 432}},
							0,
							0,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
							0,
							0,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69696}},
							0,
							0,
						},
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
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
							0,
							0,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69752}},
							0,
							0,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69760}},
							0,
							0,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69768}},
							0,
							0,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69776}},
							0,
							0,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69784}},
							0,
							0,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69792}},
							0,
							0,
						},
						[]any{alSym("tc-store"), alSym("catch-top"), 0},
						[]any{alSym("tc-store"), alSym("mv-count"), 0},
						[]any{alSym("tc-store"), alSym("mv-marker"), 0},
						[]any{alSym("tc-store"), alSym("mv-roots"), 0, []any{nil}},
						[]any{alSym("tc-store"), alSym("mv-roots"), 1, []any{nil}},
						[]any{alSym("tc-store"), alSym("mv-roots"), 2, []any{nil}},
						[]any{alSym("tc-store"), alSym("mv-roots"), 3, []any{nil}},
						[]any{alSym("tc-store"), alSym("root-stash"), []any{nil}},
					},
				},
			},
		},
	}
}

// Part 9 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_exit_steal .. rt_w2p_pool_dec_out (3 routines).
// local
func xaAirRtW2pPoolPart09() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_pool_exit_steal",
			[]any{[]any{alSym("save_buf"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("sb"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("save_buf")}},
					[]any{alSym("sc"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sb"), 200}},
					[]any{alSym("scp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sc")}},
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
							0,
						},
						0,
					},
					[]any{alSym("call-void"), "rt_w2p_sbin_release_all", 1},
					[]any{
						alSym("progn"),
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
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
							0,
						},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1s_fut_weak_release_all", alSym("tc"), 0},
						[]any{alSym("call-void"), "rt_w2p_fut_drain_dead", alSym("tc")},
						[]any{alSym("call-void"), "rt_w1s_fut_weak_unmap_tab", alSym("tc")},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scp"),
					0,
					[]any{alSym("tc-load"), alSym("nursery-start")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scp"),
					8,
					[]any{alSym("tc-load"), alSym("nursery-end")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scp"),
					16,
					[]any{alSym("tc-load"), alSym("nursery-size")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scp"),
					24,
					[]any{alSym("tc-load"), alSym("old-start")},
				},
				[]any{alSym("store"), alSym("i64"), alSym("scp"), 32, []any{alSym("tc-load"), alSym("old-end")}},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scp"),
					40,
					[]any{alSym("tc-load"), alSym("old-start")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scp"),
					48,
					[]any{alSym("tc-load"), alSym("remset-buf")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scp"),
					56,
					[]any{alSym("tc-load"), alSym("remset-cap")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scp"),
					64,
					[]any{alSym("tc-load"), alSym("semi-size")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("sa"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-start")}},
						[]any{alSym("se"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-end")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("sa"), 0},
							[]any{alSym("u>"), alSym("se"), alSym("sa")},
							[]any{alSym("!="), alSym("sa"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("!="), alSym("sa"), []any{alSym("tc-load"), alSym("old-start")}},
						},
						[]any{
							alSym("sys-void"),
							alSym("munmap"),
							alSym("sa"),
							[]any{alSym("-"), alSym("se"), alSym("sa")},
						},
					},
				},
				[]any{alSym("hp-set"), []any{alSym("load"), alSym("i64"), alSym("sb"), 0}},
				[]any{alSym("hl-set"), []any{alSym("load"), alSym("i64"), alSym("sb"), 8}},
				[]any{
					alSym("tc-store"),
					alSym("nursery-start"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 16},
				},
				[]any{
					alSym("tc-store"),
					alSym("nursery-end"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 24},
				},
				[]any{
					alSym("tc-store"),
					alSym("nursery-size"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 32},
				},
				[]any{
					alSym("tc-store"),
					alSym("old-start"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 40},
				},
				[]any{alSym("tc-store"), alSym("old-end"), []any{alSym("load"), alSym("i64"), alSym("sb"), 48}},
				[]any{alSym("tc-store"), alSym("old-bump"), []any{alSym("load"), alSym("i64"), alSym("sb"), 56}},
				[]any{
					alSym("tc-store"),
					alSym("old-alt-start"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 64},
				},
				[]any{
					alSym("tc-store"),
					alSym("old-alt-end"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 72},
				},
				[]any{
					alSym("tc-store"),
					alSym("semi-size"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 80},
				},
				[]any{
					alSym("tc-store"),
					alSym("remset-buf"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 88},
				},
				[]any{
					alSym("tc-store"),
					alSym("remset-count"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 96},
				},
				[]any{
					alSym("tc-store"),
					alSym("remset-cap"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 104},
				},
				[]any{
					alSym("tc-store"),
					alSym("arena-base"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 112},
				},
				[]any{
					alSym("tc-store"),
					alSym("arena-epoch"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 2384},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ad"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sb"), 120}}},
					[]any{alSym("tc-store"), alSym("arena-depth"), alSym("ad")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("ad"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("cad"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym(">"), alSym("ad"), 64}, 64, alSym("ad")},
								},
							},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 63424}},
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("save_buf"), 256}},
								[]any{alSym("shl"), alSym("cad"), 5},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("cad"), 1},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 72192}},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("save_buf"), 2392}},
									[]any{alSym("shl"), alSym("cad"), 3},
								},
							},
						},
					},
				},
				[]any{
					alSym("tc-store"),
					alSym("non-main"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 128},
				},
				[]any{
					alSym("tc-store"),
					alSym("mv-roots"),
					0,
					[]any{alSym("load"), alSym("val"), alSym("sb"), 136},
				},
				[]any{
					alSym("tc-store"),
					alSym("mv-roots"),
					1,
					[]any{alSym("load"), alSym("val"), alSym("sb"), 144},
				},
				[]any{
					alSym("tc-store"),
					alSym("mv-roots"),
					2,
					[]any{alSym("load"), alSym("val"), alSym("sb"), 152},
				},
				[]any{
					alSym("tc-store"),
					alSym("mv-roots"),
					3,
					[]any{alSym("load"), alSym("val"), alSym("sb"), 160},
				},
				[]any{
					alSym("tc-store"),
					alSym("root-stash"),
					[]any{alSym("load"), alSym("val"), alSym("sb"), 168},
				},
				[]any{
					alSym("tc-store"),
					alSym("catch-top"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 176},
				},
				[]any{
					alSym("tc-store"),
					alSym("mv-count"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 184},
				},
				[]any{
					alSym("tc-store"),
					alSym("mv-marker"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 192},
				},
				[]any{alSym("tc-store"), alSym("sandbox"), []any{alSym("load"), alSym("i64"), alSym("sb"), 208}},
				[]any{
					alSym("tc-store"),
					alSym("sb-stack-limit"),
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 216},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69632}},
					0,
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 224},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 432}},
					0,
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 232},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
					0,
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 240},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69696}},
					0,
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 248},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69704}},
					0,
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 2304},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69712}},
					0,
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 2312},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
					0,
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 2320},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69752}},
					0,
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 2328},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69760}},
					0,
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 2336},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69768}},
					0,
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 2344},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69776}},
					0,
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 2352},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69784}},
					0,
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 2360},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69792}},
					0,
					[]any{alSym("load"), alSym("i64"), alSym("sb"), 2368},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pool_enc_out",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 0},
						[]any{alSym("=="), alSym("w"), 7},
					},
					[]any{alSym("ret"), alSym("w")},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("m"), alSym("i64")}, []any{alSym("st"), alSym("i64")}},
					[]any{alSym("call"), "rt_w2p_xfer_pack", alSym("v")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("m"), 0},
						[]any{alSym("call-void"), "rt_w2p_xfer_raise", alSym("st")},
					},
					[]any{alSym("ret"), []any{alSym("or"), alSym("m"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pool_dec_out",
			[]any{[]any{alSym("enc"), alSym("i64")}, []any{alSym("keep"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), []any{alSym("and"), alSym("enc"), 7}, 0},
					[]any{alSym("=="), alSym("enc"), 7},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), alSym("enc")}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("msg"), alSym("i64"), []any{alSym("and"), alSym("enc"), -8}},
					[]any{alSym("v"), alSym("val"), []any{alSym("call"), "rt_w2p_xfer_unpack", alSym("msg")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("keep"), 0},
					[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("msg")},
				},
				[]any{alSym("ret"), alSym("v")},
			},
		},
	}
}

// Part 10 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_check_traps .. rt_w2p_is_ok_sym (5 routines).
// local
func xaAirRtW2pPoolPart10() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_pool_check_traps",
			[]any{
				[]any{alSym("out_arr"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("free_job"), alSym("i64")},
				[]any{alSym("job"), alSym("i64")},
				[]any{alSym("lock_addr"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{
				alSym("let"),
				[]any{[]any{alSym("i"), alSym("i64"), 0}, []any{alSym("found"), alSym("i64"), -1}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("e"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), alSym("out_arr"), []any{alSym("shl"), alSym("i"), 3}},
									},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("e"), 7}, 3},
							[]any{alSym("progn"), []any{alSym("set!"), alSym("found"), alSym("i")}, []any{alSym("break")}},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("found"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("err_enc"),
							alSym("i64"),
							[]any{
								alSym("loadx"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("out_arr")},
								alSym("found"),
								8,
								0,
							},
						},
						[]any{alSym("j"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("j"), alSym("n")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("j"), alSym("found")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("e"),
										alSym("i64"),
										[]any{
											alSym("loadx"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("out_arr")},
											alSym("j"),
											8,
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), []any{alSym("and"), alSym("e"), 7}, 1},
										[]any{alSym("=="), []any{alSym("and"), alSym("e"), 7}, 3},
									},
									[]any{alSym("call-void"), "rt_w2p_msg_free", []any{alSym("and"), alSym("e"), -8}},
								},
							},
						},
						[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("free_job"), 0},
						[]any{
							alSym("sys-void"),
							alSym("munmap"),
							alSym("job"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("lock_addr"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 12},
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("lock_addr")},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("one"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
							[]any{alSym("tcr"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("one")}, 0, alSym("err_enc")},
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
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("err_msg"),
								alSym("val"),
								[]any{alSym("call"), "rt_w2p_pool_dec_out", alSym("err_enc"), 0},
							},
							[]any{alSym("_clr"), alSym("i64"), []any{alSym("call"), "rt_w2p_pool_rec_clear"}},
							[]any{
								alSym("emsg"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("err_msg")}, 7}, 2},
									alSym("err_msg"),
									[]any{alSym("call"), "rt_b_format_sexp", alSym("err_msg")},
								},
							},
							[]any{alSym("av"), alSym("ptr"), []any{alSym("alloca"), 8}},
						},
						[]any{alSym("store"), alSym("val"), alSym("av"), 0, alSym("emsg")},
						[]any{alSym("call-void"), "rt_b_error", 1, alSym("av")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pfold_take_err",
			[]any{
				[]any{alSym("res_arr"), alSym("i64")},
				[]any{alSym("errj"), alSym("i64")},
				[]any{alSym("nchunks"), alSym("i64")},
				[]any{alSym("mbytes"), alSym("i64")},
				[]any{alSym("job"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("err_enc"),
						alSym("i64"),
						[]any{
							alSym("loadx"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("res_arr")},
							alSym("errj"),
							8,
							0,
						},
					},
					[]any{alSym("j"), alSym("i64"), []any{alSym("+"), alSym("errj"), 1}},
				},
				[]any{
					alSym("storex"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("res_arr")},
					alSym("errj"),
					8,
					0,
					0,
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), alSym("nchunks")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("e"),
								alSym("i64"),
								[]any{
									alSym("loadx"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("res_arr")},
									alSym("j"),
									8,
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), []any{alSym("and"), alSym("e"), 7}, 1},
								[]any{alSym("=="), []any{alSym("and"), alSym("e"), 7}, 3},
							},
							[]any{alSym("call-void"), "rt_w2p_msg_free", []any{alSym("and"), alSym("e"), -8}},
						},
						[]any{
							alSym("storex"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("res_arr")},
							alSym("j"),
							8,
							0,
							0,
						},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("mbytes"), 0},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("job"), alSym("mbytes")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("one"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
						[]any{alSym("tcr"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("one")}, 0, alSym("err_enc")},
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
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("err_msg"),
							alSym("val"),
							[]any{alSym("call"), "rt_w2p_pool_dec_out", alSym("err_enc"), 0},
						},
						[]any{alSym("_clr"), alSym("i64"), []any{alSym("call"), "rt_w2p_pool_rec_clear"}},
					},
					[]any{alSym("ret"), alSym("err_msg")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pool_rec_clear",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69656}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69664}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69672}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69680}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69688}},
					0,
					0,
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pool_prep_job",
			[]any{
				[]any{alSym("kind"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("lock_to_unlk"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("j"), alSym("i64"), 0},
					[]any{alSym("in_a"), alSym("i64"), 0},
					[]any{alSym("out_a"), alSym("i64"), 0},
					[]any{alSym("mbytes"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<="), alSym("n"), 126},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("j"), []any{alSym("sym-addr"), "rt_pool_l0_inline_job"}},
						[]any{alSym("set!"), alSym("in_a"), []any{alSym("+"), alSym("j"), 64}},
						[]any{alSym("set!"), alSym("out_a"), []any{alSym("+"), alSym("j"), 1088}},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("n"), 1048576},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("lock_to_unlk"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 4},
										[]any{alSym("call-void"), "rt_spin_unlock", alSym("lock_to_unlk")},
									},
								},
								[]any{alSym("call-void"), "rt_prim_oob"},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{
							alSym("set!"),
							alSym("mbytes"),
							[]any{alSym("and"), []any{alSym("+"), []any{alSym("shl"), alSym("n"), 4}, 4159}, -4096},
						},
						[]any{
							alSym("set!"),
							alSym("j"),
							[]any{alSym("sys"), alSym("mmap"), 0, alSym("mbytes"), 3, 34, -1, 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("j"), 0}, []any{alSym("u>"), alSym("j"), -4096}},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("lock_to_unlk"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 4},
										[]any{alSym("call-void"), "rt_spin_unlock", alSym("lock_to_unlk")},
									},
								},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_clone_err"}},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{alSym("set!"), alSym("in_a"), []any{alSym("+"), alSym("j"), 64}},
						[]any{
							alSym("set!"),
							alSym("out_a"),
							[]any{alSym("+"), alSym("in_a"), []any{alSym("shl"), alSym("n"), 3}},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("jp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("j")}}},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 0, alSym("kind")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 8, alSym("n")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 16, 0},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 24, 0},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 32, alSym("in_a")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 40, alSym("out_a")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 48, alSym("mbytes")},
					[]any{alSym("store"), alSym("val"), alSym("jp"), 56, []any{nil}},
					[]any{
						alSym("memset"),
						[]any{alSym("i64->ptr"), alSym("out_a")},
						[]any{alSym("trunc"), alSym("i8"), 0},
						[]any{alSym("shl"), alSym("n"), 3},
					},
					[]any{alSym("ret"), alSym("j")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pool_enc_entry",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("self"), alSym("val"), []any{alSym("clo-self")}},
					[]any{
						alSym("sp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("self")}, 4}},
					},
					[]any{alSym("payload"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 40}},
					[]any{
						alSym("is_err"),
						alSym("i64"),
						[]any{
							alSym("sar"),
							[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("sp"), 48}},
							3,
						},
					},
					[]any{alSym("enc_box"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 56}},
					[]any{alSym("enc"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("is_err"), 0},
					[]any{
						alSym("set!"),
						alSym("enc"),
						[]any{alSym("call"), "rt_w2p_pool_enc_out", alSym("payload")},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("e"), alSym("i64")}, []any{alSym("eok"), alSym("i64")}},
						[]any{alSym("call"), "rt_w2p_pool_try_enc", alSym("payload"), 1},
						[]any{alSym("set!"), alSym("enc"), alSym("e")},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("enc_box")}, 5}},
					16,
					alSym("enc"),
				},
				[]any{alSym("ret"), []any{alSym("true")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_is_ok_sym",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 3},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("sn"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 3}},
								8,
							},
						},
						[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("sn")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 2},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("sw"), 2}}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}, 2},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("select"),
								[]any{
									alSym("=="),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i16"), alSym("sp"), 16}},
									27503,
								},
								1,
								0,
							},
						},
					},
				},
			},
		},
	}
}

// Part 11 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_try_enc_opt .. rt_w2p_fut_build_clo (5 routines).
// local
func xaAirRtW2pPoolPart11() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_pool_try_enc_opt",
			[]any{
				[]any{alSym("payload"), alSym("val")},
				[]any{alSym("is_err"), alSym("i64")},
				[]any{alSym("allow_small"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("is_err"), 0},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("payload")}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), []any{alSym("and"), alSym("pw"), 7}, 0},
							[]any{alSym("=="), alSym("pw"), 7},
						},
						[]any{alSym("ret"), alSym("pw"), 1},
					},
				},
			},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("msg"), alSym("i64")}, []any{alSym("st"), alSym("i64")}},
				[]any{alSym("call"), "rt_w2p_xfer_pack_opt", alSym("payload"), alSym("allow_small")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("msg"), 0},
					[]any{
						alSym("ret"),
						[]any{
							alSym("or"),
							alSym("msg"),
							[]any{alSym("if"), []any{alSym("=="), alSym("is_err"), 0}, 1, 3},
						},
						1,
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("st"), 2}, []any{alSym("ret"), 3, 0}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("why"), alSym("val"), []any{alSym("call"), "rt_w2p_xfer_fail_msg", alSym("st")}}},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("fmsg"), alSym("i64")}, []any{alSym("fst"), alSym("i64")}},
						[]any{alSym("call"), "rt_w2p_xfer_pack_opt", alSym("why"), alSym("allow_small")},
						[]any{alSym("ret"), []any{alSym("or"), alSym("fmsg"), 3}, 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pool_try_enc",
			[]any{[]any{alSym("payload"), alSym("val")}, []any{alSym("is_err"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("tailcall"), "rt_w2p_pool_try_enc_opt", alSym("payload"), alSym("is_err"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_pool_exec_task",
			[]any{[]any{alSym("job"), alSym("i64")}, []any{alSym("idx"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("jp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("job")}},
					[]any{alSym("kind"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("jp"), 0}},
					[]any{alSym("in_a"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("jp"), 32}},
					[]any{alSym("wclo"), alSym("val"), []any{nil}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("kind"), 5},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("msg"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("in_a")}, alSym("idx"), 8, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("msg"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("dst"),
										alSym("i64"),
										[]any{
											alSym("loadx"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("load"), alSym("i64"), alSym("jp"), 40}},
											alSym("idx"),
											8,
											0,
										},
									},
									[]any{
										alSym("n"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("msg")}, 32},
									},
								},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("dst")},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("msg"), 48}},
									alSym("n"),
								},
								[]any{alSym("call"), "rt_w2p_xf_reloc_range", alSym("dst"), alSym("n")},
							},
						},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("kind"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("fn"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("jp"), 56}},
							[]any{
								alSym("el"),
								alSym("val"),
								[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("in_a")}, alSym("idx"), 8, 0},
							},
						},
						[]any{
							alSym("set!"),
							alSym("wclo"),
							[]any{
								alSym("call"),
								"rt_alloc_clo",
								[]any{alSym("sym-addr"), "rt_w2p_apply1_entry"},
								0,
								2,
								[]any{nil},
							},
						},
						[]any{
							alSym("store"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wclo")}, 4}},
							40,
							alSym("fn"),
						},
						[]any{
							alSym("store"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wclo")}, 4}},
							48,
							alSym("el"),
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("kind"), 1},
						[]any{
							alSym("set!"),
							alSym("wclo"),
							[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("in_a")}, alSym("idx"), 8, 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("kind"), 3},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("bounds"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("in_a")}, alSym("idx"), 8, 0},
									},
									[]any{alSym("lo"), alSym("i64"), []any{alSym("shr"), alSym("bounds"), 32}},
									[]any{alSym("hi"), alSym("i64"), []any{alSym("and"), alSym("bounds"), 4294967295}},
									[]any{alSym("fn"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("jp"), 56}},
									[]any{alSym("vv"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("jp"), 24}},
								},
								[]any{
									alSym("set!"),
									alSym("wclo"),
									[]any{
										alSym("call"),
										"rt_alloc_clo",
										[]any{alSym("sym-addr"), "rt_w2p_pmap_chunk_entry"},
										0,
										4,
										[]any{nil},
									},
								},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wclo")}, 4}},
									40,
									alSym("fn"),
								},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wclo")}, 4}},
									48,
									alSym("vv"),
								},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wclo")}, 4}},
									56,
									[]any{alSym("fix-word"), []any{alSym("shl"), alSym("lo"), 3}},
								},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wclo")}, 4}},
									64,
									[]any{alSym("fix-word"), []any{alSym("shl"), alSym("hi"), 3}},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("bounds"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("in_a")}, alSym("idx"), 8, 0},
									},
									[]any{alSym("lo"), alSym("i64"), []any{alSym("shr"), alSym("bounds"), 32}},
									[]any{alSym("hi"), alSym("i64"), []any{alSym("and"), alSym("bounds"), 4294967295}},
									[]any{alSym("mfn"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("jp"), 56}},
									[]any{
										alSym("ctxp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("load"), alSym("i64"), alSym("jp"), 24}},
									},
									[]any{alSym("xs"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("ctxp"), 0}},
									[]any{alSym("comb"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("ctxp"), 8}},
									[]any{alSym("init_v"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("ctxp"), 16}},
								},
								[]any{
									alSym("set!"),
									alSym("wclo"),
									[]any{
										alSym("call"),
										"rt_alloc_clo",
										[]any{alSym("sym-addr"), "rt_w2p_pfold_chunk_entry"},
										0,
										6,
										[]any{nil},
									},
								},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wclo")}, 4}},
									40,
									alSym("mfn"),
								},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wclo")}, 4}},
									48,
									alSym("comb"),
								},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wclo")}, 4}},
									56,
									alSym("init_v"),
								},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wclo")}, 4}},
									64,
									alSym("xs"),
								},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wclo")}, 4}},
									72,
									[]any{alSym("fix-word"), []any{alSym("shl"), alSym("lo"), 3}},
								},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wclo")}, 4}},
									80,
									[]any{alSym("fix-word"), []any{alSym("shl"), alSym("hi"), 3}},
								},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("res"), alSym("val"), []any{alSym("call-rt"), "rt_b_xa_try", alSym("wclo")}},
						[]any{
							alSym("rp"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("res")}, 5}},
						},
						[]any{alSym("tag"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 16}},
						[]any{alSym("payload"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 24}},
						[]any{
							alSym("is_err"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("call"), "rt_w2p_is_ok_sym", alSym("tag")}, 0},
								0,
								1,
							},
						},
						[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("payload")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("is_err"), 0},
							[]any{
								alSym("or"),
								[]any{alSym("=="), []any{alSym("and"), alSym("pw"), 7}, 0},
								[]any{alSym("=="), alSym("pw"), 7},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("out_a"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40},
								},
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), alSym("out_a"), []any{alSym("shl"), alSym("idx"), 3}},
								},
								0,
								alSym("pw"),
							},
							[]any{alSym("call-void"), "rt_w2p_pool_reset_scratch"},
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("enc"), alSym("i64")}, []any{alSym("eok"), alSym("i64")}},
							[]any{alSym("call"), "rt_w2p_pool_try_enc_opt", alSym("payload"), alSym("is_err"), 1},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("out_a"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40},
									},
								},
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), alSym("out_a"), []any{alSym("shl"), alSym("idx"), 3}},
									},
									0,
									alSym("enc"),
								},
							},
							[]any{alSym("call-void"), "rt_w2p_pool_reset_scratch"},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_fut_release_blk",
			[]any{[]any{alSym("blk"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<="), alSym("blk"), 2}, []any{alSym("ret")}},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("old"),
						alSym("i64"),
						[]any{
							alSym("xadd"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("blk"), 56}},
							0,
							-1,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("old"), 1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("enc"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("blk"), 40}},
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
							[]any{alSym("i64->ptr"), alSym("blk")},
							8,
							[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16384, 4096},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 16, 0},
						[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("blk")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_fut_build_clo",
			[]any{[]any{alSym("blk"), alSym("i64")}, []any{alSym("clear_env_first"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("blk")}},
					[]any{
						alSym("env_msg"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("clear_env_first"), 0},
							[]any{alSym("xchg"), alSym("i64"), alSym("bp"), 32, 0},
							[]any{alSym("load"), alSym("i64"), alSym("bp"), 32},
						},
					},
					[]any{alSym("env_lst"), alSym("val"), []any{nil}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("env_msg"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("ev"), alSym("val"), []any{alSym("call"), "rt_w2p_xfer_unpack", alSym("env_msg")}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("clear_env_first"), 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 32, 0},
						},
						[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("env_msg")},
						[]any{alSym("set!"), alSym("env_lst"), alSym("ev")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("bp2"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("blk")}},
						[]any{alSym("fn_p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp2"), 8}},
						[]any{alSym("ar"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp2"), 16}},
						[]any{alSym("nenv"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp2"), 24}},
						[]any{
							alSym("sv"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("env_lst")}, 7}, 1},
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("env_lst")}, 1}},
									8,
								},
								[]any{nil},
							},
						},
						[]any{
							alSym("clo"),
							alSym("val"),
							[]any{alSym("call"), "rt_alloc_clo", alSym("fn_p"), alSym("ar"), alSym("nenv"), alSym("sv")},
						},
						[]any{
							alSym("cur"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("env_lst")}, 7}, 1},
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("env_lst")}, 1}},
									16,
								},
								[]any{nil},
							},
						},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("nenv")},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ev"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
											8,
										},
									},
									[]any{
										alSym("nx"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
											16,
										},
									},
								},
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									[]any{
										alSym("+"),
										[]any{alSym("-"), []any{alSym("val->i64"), alSym("clo")}, 4},
										[]any{alSym("+"), 40, []any{alSym("*"), alSym("i"), 8}},
									},
									[]any{alSym("val->i64"), alSym("ev")},
								},
								[]any{alSym("set!"), alSym("cur"), alSym("nx")},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("ret"), alSym("clo")},
				},
			},
		},
	}
}

// Part 12 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_fut_run_entry .. rt_w2p_exec_future_inline_try (3 routines).
// local
func xaAirRtW2pPoolPart12() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_fut_run_entry",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("self"), alSym("val"), []any{alSym("clo-self")}},
					[]any{
						alSym("blk"),
						alSym("i64"),
						[]any{
							alSym("val->i64"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("self")}, 4}},
								40,
							},
						},
					},
					[]any{alSym("clo"), alSym("val"), []any{alSym("call"), "rt_w2p_fut_build_clo", alSym("blk"), 0}},
				},
				[]any{alSym("ret"), []any{alSym("call-rt"), "rt_call_clo", alSym("clo"), 0, 0}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pool_exec_future",
			[]any{[]any{alSym("blk"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("wclo"),
						alSym("val"),
						[]any{
							alSym("call"),
							"rt_alloc_clo",
							[]any{alSym("sym-addr"), "rt_w2p_fut_run_entry"},
							0,
							1,
							[]any{nil},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wclo")}, 4}},
					40,
					[]any{alSym("i64->val"), alSym("blk")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("res"), alSym("val"), []any{alSym("call"), "rt_w2p_try_fresh_arena", alSym("wclo")}},
						[]any{
							alSym("left"),
							alSym("i64"),
							[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 32, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("left"), 0},
						[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("left")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("rp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("res")}, 5}},
							},
							[]any{alSym("tag"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 16}},
							[]any{alSym("payload"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 24}},
							[]any{
								alSym("is_err"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("call"), "rt_w2p_is_ok_sym", alSym("tag")}, 0},
									0,
									1,
								},
							},
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("enc"), alSym("i64")}, []any{alSym("eok"), alSym("i64")}},
							[]any{alSym("call"), "rt_w2p_pool_try_enc", alSym("payload"), alSym("is_err")},
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym("=="), alSym("is_err"), 0}, []any{alSym("!="), alSym("eok"), 0}},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store-rel"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("blk")},
										40,
										alSym("enc"),
									},
									[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 0, 2},
									[]any{alSym("sys-void"), alSym("futex"), alSym("blk"), 129, 2147483647, 0, 0, 0},
									[]any{alSym("call-void"), "rt_w2p_fut_release_blk", alSym("blk")},
									[]any{alSym("ret"), alSym("payload")},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store-rel"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("blk")},
										40,
										alSym("enc"),
									},
									[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 0, 3},
									[]any{alSym("sys-void"), alSym("futex"), alSym("blk"), 129, 2147483647, 0, 0, 0},
									[]any{alSym("call-void"), "rt_w2p_fut_release_blk", alSym("blk")},
									[]any{alSym("ret"), alSym("payload")},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_exec_future_inline_try",
			[]any{[]any{alSym("blk"), alSym("i64")}, []any{alSym("prev_blk"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("clo"), alSym("val"), []any{alSym("call"), "rt_w2p_fut_build_clo", alSym("blk"), 0}},
					[]any{
						alSym("payload"),
						alSym("val"),
						[]any{alSym("call"), "rt_call_clo_task", alSym("clo"), 0, 0},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("enc"), alSym("i64")}, []any{alSym("eok"), alSym("i64")}},
					[]any{alSym("call"), "rt_w2p_pool_try_enc", alSym("payload"), 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 69696}},
						0,
						alSym("prev_blk"),
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 72, 0},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("eok"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("blk")},
								40,
								alSym("enc"),
							},
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 0, 2},
							[]any{alSym("sys-void"), alSym("futex"), alSym("blk"), 129, 2147483647, 0, 0, 0},
							[]any{alSym("call-void"), "rt_w2p_fut_release_blk", alSym("blk")},
							[]any{alSym("ret"), alSym("payload")},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("blk")},
								40,
								alSym("enc"),
							},
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 0, 3},
							[]any{alSym("sys-void"), alSym("futex"), alSym("blk"), 129, 2147483647, 0, 0, 0},
							[]any{alSym("call-void"), "rt_w2p_fut_release_blk", alSym("blk")},
							[]any{alSym("ret"), alSym("payload")},
						},
					},
				},
			},
		},
	}
}

// Part 13 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_pool_worker_entry (1 routine).
// local
func xaAirRtW2pPoolPart13() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pool_worker_entry",
			[]any{[]any{alSym("arg"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("l0_gen_seen"), alSym("i64"), 0},
					[]any{
						alSym("trim_gen"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("!="), []any{alSym("tc-load"), alSym("old-start")}, 0}, 0, -1},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("impl"),
						[]any{alSym("static"), []any{alSym("progn")}},
						[]any{
							alSym("linux"),
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_stop"}},
										0,
									},
									0,
								},
								[]any{alSym("break")},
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
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_stop"}},
										0,
									},
									0,
								},
								[]any{alSym("break")},
							},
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
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_stop"}},
										0,
									},
									0,
								},
								[]any{alSym("break")},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("l0_gen"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_gen"}},
									0,
								},
							},
							[]any{alSym("did_work"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("l0_gen"), alSym("l0_gen_seen")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("j0"),
										alSym("i64"),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_job"}},
											0,
										},
									},
								},
								[]any{alSym("set!"), alSym("l0_gen_seen"), alSym("l0_gen")},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("j0"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("jn"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("j0")}, 8},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym("=="), 1, 1},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("idx"),
														alSym("i64"),
														[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("j0")}, 16, 1},
													},
												},
												[]any{alSym("if"), []any{alSym("u>="), alSym("idx"), alSym("jn")}, []any{alSym("break")}},
												[]any{alSym("call-void"), "rt_pool_exec_task", alSym("j0"), alSym("idx")},
												[]any{alSym("set!"), alSym("did_work"), 1},
											},
										},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("done_p"),
													alSym("ptr"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_done"}},
												},
												[]any{alSym("prev"), alSym("i64"), []any{alSym("xadd"), alSym("i64"), alSym("done_p"), 0, 1}},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("u>="),
													[]any{alSym("+"), alSym("prev"), 1},
													[]any{
														alSym("load-acq"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
														0,
													},
												},
												[]any{
													alSym("sys-void"),
													alSym("futex"),
													[]any{alSym("sym-addr"), "rt_pool_l0_done"},
													129,
													2147483647,
													0,
													0,
													0,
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
								[]any{
									alSym("j1"),
									alSym("i64"),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_job"}},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("j1"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("xadd"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_helpers"}},
										0,
										1,
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("j1b"),
												alSym("i64"),
												[]any{
													alSym("load-acq"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_job"}},
													0,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("j1b"), 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("jn1"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("j1b")}, 8},
													},
												},
												[]any{
													alSym("while"),
													[]any{alSym("=="), 1, 1},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("idx"),
																alSym("i64"),
																[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("j1b")}, 16, 1},
															},
														},
														[]any{alSym("if"), []any{alSym("u>="), alSym("idx"), alSym("jn1")}, []any{alSym("break")}},
														[]any{alSym("call-void"), "rt_pool_exec_task", alSym("j1b"), alSym("idx")},
														[]any{alSym("set!"), alSym("did_work"), 1},
														[]any{
															alSym("let"),
															[]any{
																[]any{
																	alSym("p1"),
																	alSym("i64"),
																	[]any{
																		alSym("xadd"),
																		alSym("i64"),
																		[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_done"}},
																		0,
																		1,
																	},
																},
															},
															[]any{
																alSym("if"),
																[]any{alSym("u>="), []any{alSym("+"), alSym("p1"), 1}, alSym("jn1")},
																[]any{
																	alSym("sys-void"),
																	alSym("futex"),
																	[]any{alSym("sym-addr"), "rt_pool_l1_done"},
																	129,
																	2147483647,
																	0,
																	0,
																	0,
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
											[]any{
												alSym("hp"),
												alSym("i64"),
												[]any{
													alSym("xadd"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_helpers"}},
													0,
													-1,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("hp"), 1},
											[]any{
												alSym("sys-void"),
												alSym("futex"),
												[]any{alSym("sym-addr"), "rt_pool_l1_helpers"},
												129,
												2147483647,
												0,
												0,
												0,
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
									alSym("ring"),
									alSym("i64"),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_ring"}},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("ring"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("hd"),
											alSym("i64"),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_head"}},
												0,
											},
										},
										[]any{
											alSym("tl"),
											alSym("i64"),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_tail"}},
												0,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("hd"), alSym("tl")},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("flk"), alSym("i64"), []any{alSym("sym-addr"), "rt_pool_fut_lock"}},
												[]any{alSym("blk"), alSym("i64"), 0},
											},
											[]any{alSym("call-void"), "rt_spin_lock", alSym("flk")},
											[]any{alSym("call-void"), "rt_w2p_tc_lock_set", 32},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("hd2"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_head"}},
															0,
														},
													},
													[]any{
														alSym("tl2"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_tail"}},
															0,
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("hd2"), alSym("tl2")},
													[]any{
														alSym("progn"),
														[]any{
															alSym("set!"),
															alSym("blk"),
															[]any{
																alSym("loadx"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), alSym("ring")},
																[]any{alSym("and"), alSym("hd2"), 255},
																8,
																0,
															},
														},
														[]any{
															alSym("store-rel"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_head"}},
															0,
															[]any{alSym("+"), alSym("hd2"), 1},
														},
													},
												},
											},
											[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 32},
											[]any{alSym("call-void"), "rt_spin_unlock", alSym("flk")},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("blk"), 0},
												[]any{
													alSym("let-mv"),
													[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
													[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 0, 0, 1},
													[]any{
														alSym("if"),
														alSym("ok"),
														[]any{
															alSym("progn"),
															[]any{alSym("call"), "rt_pool_exec_future", alSym("blk")},
															[]any{alSym("call-void"), "rt_w2p_pool_reset_scratch"},
															[]any{alSym("set!"), alSym("did_work"), 1},
														},
														[]any{alSym("call-void"), "rt_w2p_fut_release_blk", alSym("blk")},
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
							[]any{alSym("=="), alSym("did_work"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sp"), alSym("i64"), 0}, []any{alSym("got_w"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("sp"), 256},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_gen"}},
												0,
											},
											alSym("l0_gen_seen"),
										},
										[]any{alSym("progn"), []any{alSym("set!"), alSym("got_w"), 1}, []any{alSym("break")}},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_job"}},
												0,
											},
											0,
										},
										[]any{alSym("progn"), []any{alSym("set!"), alSym("got_w"), 1}, []any{alSym("break")}},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("r2"),
												alSym("i64"),
												[]any{
													alSym("load-acq"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_ring"}},
													0,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("r2"), 0},
												[]any{
													alSym("!="),
													[]any{
														alSym("load-acq"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_head"}},
														0,
													},
													[]any{
														alSym("load-acq"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_tail"}},
														0,
													},
												},
											},
											[]any{alSym("progn"), []any{alSym("set!"), alSym("got_w"), 1}, []any{alSym("break")}},
										},
									},
									[]any{alSym("spin-hint")},
									[]any{alSym("set!"), alSym("sp"), []any{alSym("+"), alSym("sp"), 1}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("got_w"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("ws2"),
												alSym("i64"),
												[]any{
													alSym("load-acq"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_wake_seq"}},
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
													[]any{
														alSym("load-acq"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_gen"}},
														0,
													},
													alSym("l0_gen_seen"),
												},
												[]any{
													alSym("=="),
													[]any{
														alSym("load-acq"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_job"}},
														0,
													},
													0,
												},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("r3"),
														alSym("i64"),
														[]any{
															alSym("load-acq"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_ring"}},
															0,
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("or"),
														[]any{alSym("=="), alSym("r3"), 0},
														[]any{
															alSym("=="),
															[]any{
																alSym("load-acq"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_head"}},
																0,
															},
															[]any{
																alSym("load-acq"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_tail"}},
																0,
															},
														},
													},
													[]any{
														alSym("set!"),
														alSym("trim_gen"),
														[]any{alSym("call"), "rt_w2p_pool_park", alSym("ws2"), alSym("trim_gen"), alSym("l0_gen_seen")},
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
				[]any{
					alSym("call-void"),
					"rt_w2p_poa_drop",
					[]any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 69952},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pool_park",
			[]any{
				[]any{alSym("ws2"), alSym("i64")},
				[]any{alSym("trim_gen"), alSym("i64")},
				[]any{alSym("gen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym(">="), alSym("trim_gen"), 0},
					[]any{alSym("!="), alSym("trim_gen"), alSym("gen")},
				},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_w2p_pool_park_grace", alSym("ws2")}, 0},
						[]any{
							alSym("ret"),
							[]any{alSym("call"), "rt_w2p_pool_park_trim", alSym("trim_gen"), alSym("gen")},
						},
					},
					[]any{alSym("ret"), alSym("trim_gen")},
				},
			},
			[]any{
				alSym("impl"),
				[]any{
					alSym("static"),
					[]any{
						alSym("sys-void"),
						alSym("futex"),
						[]any{alSym("sym-addr"), "rt_pool_wake_seq"},
						128,
						alSym("ws2"),
						0,
						0,
						0,
					},
				},
				[]any{
					alSym("linux"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_stop"}},
								0,
							},
							0,
						},
						[]any{
							alSym("sys-void"),
							alSym("futex"),
							[]any{alSym("sym-addr"), "rt_pool_wake_seq"},
							128,
							alSym("ws2"),
							0,
							0,
							0,
						},
					},
				},
				[]any{
					alSym("android"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_stop"}},
								0,
							},
							0,
						},
						[]any{
							alSym("sys-void"),
							alSym("futex"),
							[]any{alSym("sym-addr"), "rt_pool_wake_seq"},
							128,
							alSym("ws2"),
							0,
							0,
							0,
						},
					},
				},
				[]any{
					alSym("apple"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_stop"}},
								0,
							},
							0,
						},
						[]any{
							alSym("sys-void"),
							alSym("futex"),
							[]any{alSym("sym-addr"), "rt_pool_wake_seq"},
							128,
							alSym("ws2"),
							0,
							0,
							0,
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("sys-void"),
						alSym("futex"),
						[]any{alSym("sym-addr"), "rt_pool_wake_seq"},
						128,
						alSym("ws2"),
						0,
						0,
						0,
					},
				},
			},
			[]any{alSym("ret"), alSym("trim_gen")},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pool_park_grace",
			[]any{[]any{alSym("ws"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("static"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("ts"), alSym("ptr"), []any{alSym("alloca"), 16}}},
						[]any{alSym("store"), alSym("i64"), alSym("ts"), 0, 0},
						[]any{alSym("store"), alSym("i64"), alSym("ts"), 8, 50000000},
						[]any{
							alSym("ret"),
							[]any{
								alSym("select"),
								[]any{
									alSym("=="),
									[]any{
										alSym("sys"),
										alSym("futex"),
										[]any{alSym("sym-addr"), "rt_pool_wake_seq"},
										128,
										alSym("ws"),
										[]any{alSym("ptr->i64"), alSym("ts")},
										0,
										0,
									},
									-110,
								},
								1,
								0,
							},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret"), 1}},
			},
		},
	}
}

// Part 14 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_init_abort (1 routine).
// local
func xaAirRtW2pPoolPart14() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_pool_init_abort",
			[]any{[]any{alSym("spawned"), alSym("i64")}, []any{alSym("plk"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
				0,
				alSym("spawned"),
			},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("spawned"), 0},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_inited"}},
					0,
					[]any{alSym("or"), 1, []any{alSym("shl"), alSym("spawned"), 8}},
				},
			},
			[]any{alSym("call-void"), "rt_spin_unlock", alSym("plk")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_clone_err"}},
		},
	}
}

// Piece 1 of rt_pool_ensure_init: worker slot allocation and TC setup loop.
// local
func xaAirRtW2pPoolInitPiece1() any {
	return []any{
		alSym("let*"),
		[]any{
			[]any{alSym("cap"), alSym("i64"), []any{alSym("call"), "rt_w2p_pool_worker_count"}},
			[]any{
				alSym("nw"),
				alSym("i64"),
				[]any{alSym("if"), []any{alSym(">"), alSym("cap"), 7}, 7, alSym("cap")},
			},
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
			[]any{alSym("descs"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 280}}},
			[]any{alSym("i"), alSym("i64"), 0},
		},
		[]any{
			alSym("if"),
			[]any{alSym("<="), alSym("cap"), 0},
			[]any{
				alSym("progn"),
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
					1,
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("plk")},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("store-rel"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
			0,
			alSym("nw"),
		},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("i"), alSym("nw")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("blk"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 2228224, 3, 34, -1, 0}}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("blk"), 0}, []any{alSym("u>"), alSym("blk"), -4096}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("k"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("i")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("dp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("descs"), []any{alSym("*"), alSym("k"), 40}}},
									},
									[]any{alSym("kb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 0}},
									[]any{alSym("kn"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 8}},
									[]any{alSym("kw"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 16}},
									[]any{alSym("ko"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 24}},
									[]any{alSym("ke"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 32}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("ko"), 0},
										[]any{alSym("u>"), alSym("ke"), alSym("ko")},
									},
									[]any{
										alSym("sys-void"),
										alSym("munmap"),
										alSym("ko"),
										[]any{alSym("-"), alSym("ke"), alSym("ko")},
									},
								},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("kn"), alSym("kw")},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("kb"), 2228224},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{alSym("call-void"), "rt_w2p_pool_init_abort", 0, alSym("plk")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), []any{alSym("sys"), alSym("mprotect"), alSym("blk"), 4096, 0}, 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("k"), alSym("i64"), 0}},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("blk"), 2228224},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("i")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("dp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("descs"), []any{alSym("*"), alSym("k"), 40}}},
									},
									[]any{alSym("kb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 0}},
									[]any{alSym("kn"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 8}},
									[]any{alSym("kw"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 16}},
									[]any{alSym("ko"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 24}},
									[]any{alSym("ke"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 32}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("ko"), 0},
										[]any{alSym("u>"), alSym("ke"), alSym("ko")},
									},
									[]any{
										alSym("sys-void"),
										alSym("munmap"),
										alSym("ko"),
										[]any{alSym("-"), alSym("ke"), alSym("ko")},
									},
								},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("kn"), alSym("kw")},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("kb"), 2228224},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{alSym("call-void"), "rt_w2p_pool_init_abort", 0, alSym("plk")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("wsz"), alSym("i64"), alSym("wsz0")},
						[]any{alSym("mfl"), alSym("i64"), alSym("mfl0")},
						[]any{
							alSym("ns"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("mmap"), 0, alSym("wsz"), 3, alSym("mfl"), -1, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("or"), []any{alSym("<="), alSym("ns"), 0}, []any{alSym("u>"), alSym("ns"), -4096}},
							[]any{alSym("!="), alSym("mfl"), 34},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("wsz"), 16777216},
							[]any{alSym("set!"), alSym("mfl"), 34},
							[]any{
								alSym("set!"),
								alSym("ns"),
								[]any{alSym("sys"), alSym("mmap"), 0, alSym("wsz"), 3, 34, -1, 0},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("ns"), 0}, []any{alSym("u>"), alSym("ns"), -4096}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("k"), alSym("i64"), 0}},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("blk"), 2228224},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("k"), alSym("i")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("dp"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("descs"), []any{alSym("*"), alSym("k"), 40}}},
										},
										[]any{alSym("kb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 0}},
										[]any{alSym("kn"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 8}},
										[]any{alSym("kw"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 16}},
										[]any{alSym("ko"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 24}},
										[]any{alSym("ke"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 32}},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("ko"), 0},
											[]any{alSym("u>"), alSym("ke"), alSym("ko")},
										},
										[]any{
											alSym("sys-void"),
											alSym("munmap"),
											alSym("ko"),
											[]any{alSym("-"), alSym("ke"), alSym("ko")},
										},
									},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("kn"), alSym("kw")},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("kb"), 2228224},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
							},
							[]any{alSym("call-void"), "rt_w2p_pool_init_abort", 0, alSym("plk")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("mfl"), 16418},
						[]any{alSym("call-void"), "rt_w1s_thp_hint", alSym("ns"), alSym("wsz"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("os"), alSym("i64"), 0}, []any{alSym("oe"), alSym("i64"), 0}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("mfl"), 16418},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("osz"), alSym("i64"), []any{alSym("shl"), alSym("wsz"), 1}},
									[]any{
										alSym("om"),
										alSym("i64"),
										[]any{alSym("sys"), alSym("mmap"), 0, alSym("osz"), 3, 16418, -1, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym(">"), alSym("om"), 0}, []any{alSym("u<="), alSym("om"), -4096}},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("os"), alSym("om")},
										[]any{alSym("set!"), alSym("oe"), []any{alSym("+"), alSym("om"), alSym("osz")}},
									},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("lid"), alSym("i64"), []any{alSym("call"), "rt_w2p_alloc_local_id"}},
								[]any{alSym("tc"), alSym("i64"), []any{alSym("+"), alSym("blk"), 2097152}},
								[]any{alSym("tp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tc")}},
								[]any{
									alSym("dp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("descs"), []any{alSym("*"), alSym("i"), 40}}},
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
									[]any{alSym("and"), alSym("lid"), 4294967295},
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 16, alSym("ns")},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("tp"),
								24,
								[]any{alSym("+"), alSym("ns"), alSym("wsz")},
							},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 32, alSym("wsz")},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 40, alSym("os")},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 48, alSym("oe")},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 56, alSym("os")},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 64, 0},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 72, 0},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 80, alSym("wsz")},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 120, 0},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 136, 0},
							[]any{alSym("store"), alSym("val"), alSym("tp"), 232, []any{nil}},
							[]any{alSym("store"), alSym("val"), alSym("tp"), 240, []any{nil}},
							[]any{alSym("store"), alSym("val"), alSym("tp"), 248, []any{nil}},
							[]any{alSym("store"), alSym("val"), alSym("tp"), 256, []any{nil}},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 272, 2},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 504, []any{alSym("+"), alSym("blk"), 131072}},
							[]any{alSym("store"), alSym("val"), alSym("tp"), 65480, []any{nil}},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 69648, 0},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("blk")},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("ns")},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 16, alSym("wsz")},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 24, alSym("os")},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 32, alSym("oe")},
						},
					},
				},
			},
			[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
		},
	}
}

// Piece 2 of rt_pool_ensure_init: thread spawn loop and pool publication.
// local
func xaAirRtW2pPoolInitPiece2() any {
	return []any{
		[]any{alSym("set!"), alSym("i"), 0},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("i"), alSym("nw")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("dp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("descs"), []any{alSym("*"), alSym("i"), 40}}},
							},
							[]any{alSym("blk"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 0}},
							[]any{alSym("tc"), alSym("i64"), []any{alSym("+"), alSym("blk"), 2097152}},
							[]any{alSym("hout"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
							[]any{
								alSym("tid"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_pal_thread_spawn_tc_lib",
									[]any{alSym("sym-addr"), "rt_pool_worker_entry"},
									0,
									alSym("tc"),
									alSym("hout"),
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("tid"), 0},
								[]any{
									alSym("!="),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
										0,
									},
									0,
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ep"),
										alSym("ptr"),
										[]any{
											alSym("i64->ptr"),
											[]any{
												alSym("+"),
												[]any{alSym("sym-addr"), "rt_lib_pool_thr"},
												[]any{alSym("shl"), alSym("i"), 4},
											},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("ep"),
									0,
									[]any{
										alSym("or"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hout")}, 0},
										[]any{alSym("shl"), 1, 63},
									},
								},
								[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, alSym("tc")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("tid"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("k"), alSym("i64"), alSym("i")}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("nw")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("dp2"),
												alSym("ptr"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("descs"), []any{alSym("*"), alSym("k"), 40}}},
											},
											[]any{alSym("kb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp2"), 0}},
											[]any{alSym("kn"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp2"), 8}},
											[]any{alSym("kw"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp2"), 16}},
											[]any{alSym("ko"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp2"), 24}},
											[]any{alSym("ke"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp2"), 32}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("ko"), 0},
												[]any{alSym("u>"), alSym("ke"), alSym("ko")},
											},
											[]any{
												alSym("sys-void"),
												alSym("munmap"),
												alSym("ko"),
												[]any{alSym("-"), alSym("ke"), alSym("ko")},
											},
										},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("kn"), alSym("kw")},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("kb"), 2228224},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
								[]any{alSym("call-void"), "rt_w2p_pool_init_abort", alSym("i"), alSym("plk")},
							},
						},
					},
				},
				[]any{
					alSym("android"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("dp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("descs"), []any{alSym("*"), alSym("i"), 40}}},
							},
							[]any{alSym("blk"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 0}},
							[]any{alSym("tc"), alSym("i64"), []any{alSym("+"), alSym("blk"), 2097152}},
							[]any{alSym("hout"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
							[]any{
								alSym("tid"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_pal_thread_spawn_tc",
									[]any{alSym("sym-addr"), "rt_pool_worker_entry"},
									0,
									alSym("tc"),
									alSym("hout"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("tid"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ep"),
										alSym("ptr"),
										[]any{
											alSym("i64->ptr"),
											[]any{
												alSym("+"),
												[]any{alSym("sym-addr"), "rt_lib_pool_thr"},
												[]any{alSym("shl"), alSym("i"), 4},
											},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("ep"),
									0,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hout")}, 0},
								},
								[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, alSym("tc")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("tid"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("k"), alSym("i64"), alSym("i")}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("nw")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("dp2"),
												alSym("ptr"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("descs"), []any{alSym("*"), alSym("k"), 40}}},
											},
											[]any{alSym("kb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp2"), 0}},
											[]any{alSym("kn"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp2"), 8}},
											[]any{alSym("kw"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp2"), 16}},
											[]any{alSym("ko"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp2"), 24}},
											[]any{alSym("ke"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp2"), 32}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("ko"), 0},
												[]any{alSym("u>"), alSym("ke"), alSym("ko")},
											},
											[]any{
												alSym("sys-void"),
												alSym("munmap"),
												alSym("ko"),
												[]any{alSym("-"), alSym("ke"), alSym("ko")},
											},
										},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("kn"), alSym("kw")},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("kb"), 2228224},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
									0,
									alSym("i"),
								},
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_inited"}},
									0,
									[]any{alSym("or"), 1, []any{alSym("shl"), alSym("i"), 8}},
								},
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("plk")},
								[]any{alSym("ret")},
							},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("dp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("descs"), []any{alSym("*"), alSym("i"), 40}}},
							},
							[]any{alSym("blk"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 0}},
							[]any{alSym("tc"), alSym("i64"), []any{alSym("+"), alSym("blk"), 2097152}},
							[]any{
								alSym("tid"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_pal_spawn_thread",
									[]any{alSym("sym-addr"), "rt_pool_worker_entry"},
									0,
									alSym("blk"),
									2097152,
									alSym("tc"),
									0,
								},
							},
						},
						[]any{
							alSym("impl"),
							[]any{alSym("static"), []any{alSym("progn")}},
							[]any{
								alSym("linux"),
								[]any{
									alSym("if"),
									[]any{alSym("u<="), alSym("tid"), -4096},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("ep"),
												alSym("ptr"),
												[]any{
													alSym("i64->ptr"),
													[]any{
														alSym("+"),
														[]any{alSym("sym-addr"), "rt_lib_pool_thr"},
														[]any{alSym("shl"), alSym("i"), 4},
													},
												},
											},
										},
										[]any{alSym("store"), alSym("i64"), alSym("ep"), 0, alSym("tid")},
										[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, alSym("tc")},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("tid"), -4096},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("k"), alSym("i64"), alSym("i")}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("nw")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("dp2"),
												alSym("ptr"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("descs"), []any{alSym("*"), alSym("k"), 40}}},
											},
											[]any{alSym("kb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp2"), 0}},
											[]any{alSym("kn"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp2"), 8}},
											[]any{alSym("kw"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp2"), 16}},
											[]any{alSym("ko"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp2"), 24}},
											[]any{alSym("ke"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp2"), 32}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("ko"), 0},
												[]any{alSym("u>"), alSym("ke"), alSym("ko")},
											},
											[]any{
												alSym("sys-void"),
												alSym("munmap"),
												alSym("ko"),
												[]any{alSym("-"), alSym("ke"), alSym("ko")},
											},
										},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("kn"), alSym("kw")},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("kb"), 2228224},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
								[]any{alSym("call-void"), "rt_w2p_pool_init_abort", alSym("i"), alSym("plk")},
							},
						},
					},
				},
			},
			[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
		},
		[]any{
			alSym("store-rel"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_inited"}},
			0,
			[]any{
				alSym("or"),
				1,
				[]any{
					alSym("shl"),
					[]any{alSym("if"), []any{alSym("=="), alSym("mfl0"), 16418}, alSym("cap"), alSym("nw")},
					8,
				},
			},
		},
		[]any{alSym("call-void"), "rt_spin_unlock", alSym("plk")},
	}
}

// Rebuilds rt_pool_ensure_init from quoted pieces so every helper stays under the size cap.
// local
func xaAirRtW2pPoolEnsureInitForm() any {
	return xaAirRtW2pConcat(
		[]any{
			[]any{
				alSym("routine"),
				"rt_pool_ensure_init",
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
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_inited"}},
							0,
						},
						0,
					},
					[]any{alSym("ret")},
				},
			},
			[]any{
				xaAirRtW2pConcat(
					[]any{
						[]any{
							alSym("let"),
							[]any{[]any{alSym("plk"), alSym("i64"), []any{alSym("sym-addr"), "rt_pool_lock"}}},
							[]any{alSym("call-void"), "rt_spin_lock", alSym("plk")},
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
									alSym("progn"),
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("plk")},
									[]any{alSym("ret")},
								},
							},
						},
						[]any{
							xaAirRtW2pConcat(
								[]any{
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("wsz0"), alSym("i64")}, []any{alSym("mfl0"), alSym("i64")}},
										[]any{alSym("call"), "rt_w2p_pool_nursery_sz"},
									},
									[]any{xaAirRtW2pConcat([]any{xaAirRtW2pPoolInitPiece1(), xaAirRtW2pPoolInitPiece2()})},
								},
							),
						},
					},
				),
			},
		},
	)
}

// Part 15 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_run_l0 .. rt_b_pmap (2 routines).
// local
func xaAirRtW2pPoolPart15() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_pool_run_l0",
			[]any{[]any{alSym("job"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("save_buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 3088}}},
					[]any{
						alSym("jn"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 8},
					},
				},
				[]any{alSym("call-void"), "rt_w2p_pool_enter_steal", alSym("save_buf"), 0},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_done"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_job"}},
					0,
					alSym("job"),
				},
				[]any{
					alSym("xadd"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_gen"}},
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
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
						0,
					},
					0,
					0,
					0,
				},
				[]any{alSym("call-void"), "rt_w2p_pool_grow", []any{alSym("-"), alSym("jn"), 1}},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("idx"),
								alSym("i64"),
								[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 16, 1},
							},
						},
						[]any{alSym("if"), []any{alSym("u>="), alSym("idx"), alSym("jn")}, []any{alSym("break")}},
						[]any{alSym("call-void"), "rt_pool_exec_task", alSym("job"), alSym("idx")},
					},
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
						[]any{
							alSym("done_p"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_done"}},
						},
						[]any{alSym("sp"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("sp"), 1024},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), []any{alSym("load-acq"), alSym("i64"), alSym("done_p"), 0}, alSym("nw")},
							[]any{alSym("break")},
						},
						[]any{alSym("spin-hint")},
						[]any{alSym("set!"), alSym("sp"), []any{alSym("+"), alSym("sp"), 1}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), 1, 1},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("d"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("done_p"), 0}}},
							[]any{alSym("if"), []any{alSym("u>="), alSym("d"), alSym("nw")}, []any{alSym("break")}},
							[]any{
								alSym("sys-void"),
								alSym("futex"),
								[]any{alSym("sym-addr"), "rt_pool_l0_done"},
								128,
								alSym("d"),
								0,
								0,
								0,
							},
						},
					},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_job"}},
					0,
					0,
				},
				[]any{alSym("call-void"), "rt_w2p_pool_exit_steal", alSym("save_buf")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_pmap",
			[]any{[]any{alSym("fn"), alSym("val")}, []any{alSym("xs"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_sb_cap_err"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("fn")}, 7}, 4},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_notfn"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("impl"),
				[]any{alSym("wasm32"), []any{alSym("progn")}},
				[]any{
					alSym("portable"),
					[]any{alSym("call-void"), "rt_ext_bytes_prescan_no_host", []any{alSym("val->i64"), alSym("fn")}},
					[]any{alSym("call-void"), "rt_ext_bytes_prescan_no_host", []any{alSym("val->i64"), alSym("xs")}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("xs")}, 7},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cur"), alSym("val"), alSym("xs")}, []any{alSym("cnt"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur")}, 7},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
					[]any{
						alSym("set!"),
						alSym("cur"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
							16,
						},
					},
				},
				[]any{
					alSym("impl"),
					[]any{
						alSym("wasm32"),
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("racc"), alSym("val"), []any{nil}},
								[]any{alSym("c3"), alSym("val"), alSym("xs")},
							},
							[]any{
								alSym("while"),
								[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("c3")}, 7}, 1},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("hd"),
											alSym("val"),
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c3")}, 1}},
												8,
											},
										},
										[]any{
											alSym("tl"),
											alSym("val"),
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c3")}, 1}},
												16,
											},
										},
									},
									[]any{alSym("set!"), alSym("c3"), alSym("tl")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("rv"),
												alSym("val"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
													[]any{alSym("call-clo"), alSym("fn"), alSym("hd")},
													[]any{alSym("call"), "rt_w2p_wasm_call1", alSym("fn"), alSym("hd")},
												},
											},
										},
										[]any{
											alSym("set!"),
											alSym("racc"),
											[]any{alSym("call"), "rt_b_cons", alSym("rv"), alSym("racc")},
										},
									},
								},
							},
							[]any{alSym("ret"), []any{alSym("call"), "rt_b_reverse", alSym("racc")}},
						},
					},
					[]any{
						alSym("portable"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("cnt"), 1},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("el"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("xs")}, 1}},
											8,
										},
									},
									[]any{alSym("av"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", 1}},
								},
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("av")}, 5}, 16},
									[]any{alSym("val->i64"), alSym("el")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("r"),
											alSym("val"),
											[]any{alSym("call"), "rt_call_clo_task_vec", alSym("fn"), alSym("av")},
										},
									},
									[]any{alSym("ret"), []any{alSym("call"), "rt_b_cons", alSym("r"), []any{nil}}},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("use_pool"), alSym("i64"), 0},
								[]any{alSym("l0lk"), alSym("i64"), []any{alSym("sym-addr"), "rt_pool_l0_lock"}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), []any{alSym("tc-load"), alSym("non-main")}, 2},
									[]any{alSym("=="), []any{alSym("call"), "rt_w2p_in_jit_call_p"}, 0},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
									[]any{alSym("call-void"), "rt_pool_ensure_init"},
									[]any{
										alSym("if"),
										[]any{
											alSym(">"),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
												0,
											},
											0,
										},
										[]any{
											alSym("let-mv"),
											[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
											[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("l0lk")}, 0, 0, 1},
											[]any{
												alSym("if"),
												alSym("ok"),
												[]any{
													alSym("progn"),
													[]any{alSym("call-void"), "rt_w2p_tc_lock_set", 4},
													[]any{alSym("set!"), alSym("use_pool"), 1},
												},
											},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("use_pool"), 0},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("job"),
											alSym("i64"),
											[]any{alSym("call"), "rt_w2p_pool_prep_job", 0, alSym("cnt"), alSym("l0lk")},
										},
										[]any{
											alSym("in_a"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32},
										},
										[]any{alSym("c2"), alSym("val"), alSym("xs")},
										[]any{alSym("i"), alSym("i64"), 0},
									},
									[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("fn")},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("i"), alSym("cnt")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("hd"),
													alSym("val"),
													[]any{
														alSym("load"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c2")}, 1}},
														8,
													},
												},
												[]any{
													alSym("tl"),
													alSym("val"),
													[]any{
														alSym("load"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c2")}, 1}},
														16,
													},
												},
											},
											[]any{
												alSym("storex"),
												alSym("val"),
												[]any{alSym("i64->ptr"), alSym("in_a")},
												alSym("i"),
												8,
												0,
												alSym("hd"),
											},
											[]any{alSym("set!"), alSym("c2"), alSym("tl")},
											[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
										},
									},
									[]any{alSym("call-void"), "rt_w2p_pool_run_l0", alSym("job")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("out_a"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40},
											},
											[]any{
												alSym("mbytes"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48},
											},
											[]any{alSym("local_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 1008}}},
											[]any{alSym("res_arr"), alSym("i64"), alSym("out_a")},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("mbytes"), 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("memcpy"),
													[]any{alSym("i64->ptr"), alSym("local_out")},
													[]any{alSym("i64->ptr"), alSym("out_a")},
													[]any{alSym("shl"), alSym("cnt"), 3},
												},
												[]any{alSym("set!"), alSym("res_arr"), alSym("local_out")},
											},
										},
										[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 4},
										[]any{alSym("call-void"), "rt_spin_unlock", alSym("l0lk")},
										[]any{
											alSym("call-void"),
											"rt_w2p_pool_check_traps",
											alSym("res_arr"),
											alSym("cnt"),
											[]any{alSym("if"), []any{alSym("!="), alSym("mbytes"), 0}, 1, 0},
											alSym("job"),
											0,
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("tc0"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69656}},
												0,
												[]any{alSym("if"), []any{alSym("!="), alSym("mbytes"), 0}, alSym("job"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69664}},
												0,
												alSym("mbytes"),
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69672}},
												0,
												alSym("res_arr"),
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69680}},
												0,
												alSym("cnt"),
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69688}},
												0,
												0,
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("acc"), alSym("val"), []any{nil}},
												[]any{alSym("k"), alSym("i64"), []any{alSym("-"), alSym("cnt"), 1}},
											},
											[]any{
												alSym("while"),
												[]any{alSym(">="), alSym("k"), 0},
												[]any{
													alSym("let*"),
													[]any{
														[]any{
															alSym("enc"),
															alSym("i64"),
															[]any{
																alSym("loadx"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), alSym("res_arr")},
																alSym("k"),
																8,
																0,
															},
														},
														[]any{alSym("dv"), alSym("val"), []any{alSym("call"), "rt_w2p_pool_dec_out", alSym("enc"), 0}},
													},
													[]any{
														alSym("storex"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("res_arr")},
														alSym("k"),
														8,
														0,
														0,
													},
													[]any{alSym("set!"), alSym("acc"), []any{alSym("call"), "rt_b_cons", alSym("dv"), alSym("acc")}},
												},
												[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("mbytes"), 0},
												[]any{alSym("sys-void"), alSym("munmap"), alSym("job"), alSym("mbytes")},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("tc1"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 69656}},
													0,
													0,
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 69664}},
													0,
													0,
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 69672}},
													0,
													0,
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 69680}},
													0,
													0,
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 69688}},
													0,
													0,
												},
											},
											[]any{alSym("ret"), alSym("acc")},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("racc"), alSym("val"), []any{nil}},
									[]any{alSym("c3"), alSym("val"), alSym("xs")},
									[]any{alSym("av"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", 1}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("c3")}, 7}, 1},
									[]any{alSym("call-void"), "rt_w1s_sb_tick"},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("hd"),
												alSym("val"),
												[]any{
													alSym("load"),
													alSym("val"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c3")}, 1}},
													8,
												},
											},
											[]any{
												alSym("tl"),
												alSym("val"),
												[]any{
													alSym("load"),
													alSym("val"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c3")}, 1}},
													16,
												},
											},
										},
										[]any{alSym("set!"), alSym("c3"), alSym("tl")},
										[]any{
											alSym("call-void"),
											"rt_rem_slot",
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("av")}, 5}, 16},
											[]any{alSym("val->i64"), alSym("hd")},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("rv"),
													alSym("val"),
													[]any{alSym("call"), "rt_call_clo_task_vec", alSym("fn"), alSym("av")},
												},
											},
											[]any{
												alSym("set!"),
												alSym("racc"),
												[]any{alSym("call"), "rt_b_cons", alSym("rv"), alSym("racc")},
											},
										},
									},
								},
								[]any{alSym("ret"), []any{alSym("call"), "rt_b_reverse", alSym("racc")}},
							},
						},
					},
				},
			},
		},
	}
}

// Part 16 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_b_pmap_vec (1 routine).
// local
func xaAirRtW2pPoolPart16() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_pmap_vec",
			[]any{[]any{alSym("fn"), alSym("val")}, []any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("fn")}, 7}, 4},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_notfn"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wv"), 5}},
									0,
								},
								248,
							},
							104,
						},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("impl"),
					[]any{alSym("wasm32"), []any{alSym("progn")}},
					[]any{
						alSym("portable"),
						[]any{alSym("call-void"), "rt_ext_bytes_prescan_no_host", []any{alSym("val->i64"), alSym("fn")}},
						[]any{alSym("call-void"), "rt_ext_bytes_prescan_no_host", alSym("wv")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wv"), 5}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("n"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", 0}},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("wasm32"),
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("n")}},
									[]any{alSym("i"), alSym("i64"), 0},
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
											[]any{
												alSym("rv"),
												alSym("val"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
													[]any{alSym("call-clo"), alSym("fn"), alSym("el")},
													[]any{alSym("call"), "rt_w2p_wasm_call1", alSym("fn"), alSym("el")},
												},
											},
										},
										[]any{
											alSym("call-void"),
											"rt_rem_slot",
											[]any{
												alSym("+"),
												[]any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5},
												[]any{alSym("+"), 16, []any{alSym("shl"), alSym("i"), 3}},
											},
											[]any{alSym("val->i64"), alSym("rv")},
										},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
								[]any{alSym("ret"), alSym("out")},
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("use_pool"), alSym("i64"), 0},
									[]any{alSym("l0lk"), alSym("i64"), []any{alSym("sym-addr"), "rt_pool_l0_lock"}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("non-main")}, 2},
										[]any{alSym(">="), alSym("n"), 4},
										[]any{alSym("=="), []any{alSym("call"), "rt_w2p_in_jit_call_p"}, 0},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
										[]any{alSym("call-void"), "rt_pool_ensure_init"},
										[]any{
											alSym("if"),
											[]any{
												alSym(">"),
												[]any{
													alSym("load-acq"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
													0,
												},
												0,
											},
											[]any{
												alSym("let-mv"),
												[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
												[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("l0lk")}, 0, 0, 1},
												[]any{
													alSym("if"),
													alSym("ok"),
													[]any{
														alSym("progn"),
														[]any{alSym("call-void"), "rt_w2p_tc_lock_set", 4},
														[]any{alSym("set!"), alSym("use_pool"), 1},
													},
												},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("use_pool"), 0},
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("n"), 126},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("job"),
													alSym("i64"),
													[]any{alSym("call"), "rt_w2p_pool_prep_job", 0, alSym("n"), alSym("l0lk")},
												},
												[]any{
													alSym("in_a"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32},
												},
												[]any{alSym("i"), alSym("i64"), 0},
											},
											[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("fn")},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("i"), alSym("n")},
												[]any{
													alSym("storex"),
													alSym("val"),
													[]any{alSym("i64->ptr"), alSym("in_a")},
													alSym("i"),
													8,
													0,
													[]any{
														alSym("loadx"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
														alSym("i"),
														8,
														16,
													},
												},
												[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
											},
											[]any{alSym("call-void"), "rt_w2p_pool_run_l0", alSym("job")},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("out_a"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40},
													},
													[]any{alSym("local_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 1008}}},
												},
												[]any{
													alSym("memcpy"),
													[]any{alSym("i64->ptr"), alSym("local_out")},
													[]any{alSym("i64->ptr"), alSym("out_a")},
													[]any{alSym("shl"), alSym("n"), 3},
												},
												[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 4},
												[]any{alSym("call-void"), "rt_spin_unlock", alSym("l0lk")},
												[]any{alSym("call-void"), "rt_w2p_pool_check_traps", alSym("local_out"), alSym("n"), 0, 0, 0},
												[]any{
													alSym("ret"),
													[]any{alSym("call"), "rt_w2p_pmap_vec_dec_direct", alSym("local_out"), alSym("n")},
												},
											},
										},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("nw"), alSym("i64"), []any{alSym("call"), "rt_w2p_pool_chunk_workers"}},
												[]any{alSym("nchunks"), alSym("i64"), []any{alSym("shl"), []any{alSym("+"), alSym("nw"), 1}, 1}},
												[]any{
													alSym("job"),
													alSym("i64"),
													[]any{alSym("call"), "rt_w2p_pool_prep_job", 3, alSym("nchunks"), alSym("l0lk")},
												},
												[]any{
													alSym("in_a"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32},
												},
												[]any{alSym("c"), alSym("i64"), 0},
												[]any{alSym("prev"), alSym("i64"), 0},
											},
											[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("fn")},
											[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("v")},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("c"), alSym("nchunks")},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("hi"),
															alSym("i64"),
															[]any{
																alSym("udiv"),
																[]any{alSym("*"), []any{alSym("+"), alSym("c"), 1}, alSym("n")},
																alSym("nchunks"),
															},
														},
													},
													[]any{
														alSym("storex"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("in_a")},
														alSym("c"),
														8,
														0,
														[]any{alSym("or"), []any{alSym("shl"), alSym("prev"), 32}, alSym("hi")},
													},
													[]any{alSym("set!"), alSym("prev"), alSym("hi")},
												},
												[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
											},
											[]any{alSym("call-void"), "rt_w2p_pool_run_l0", alSym("job")},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("out_a"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40},
													},
													[]any{alSym("local_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 256}}},
												},
												[]any{
													alSym("memcpy"),
													[]any{alSym("i64->ptr"), alSym("local_out")},
													[]any{alSym("i64->ptr"), alSym("out_a")},
													[]any{alSym("shl"), alSym("nchunks"), 3},
												},
												[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 4},
												[]any{alSym("call-void"), "rt_spin_unlock", alSym("l0lk")},
												[]any{
													alSym("call-void"),
													"rt_w2p_pool_check_traps",
													alSym("local_out"),
													alSym("nchunks"),
													0,
													0,
													0,
												},
												[]any{
													alSym("ret"),
													[]any{
														alSym("call"),
														"rt_w2p_pmap_vec_dec_chunks",
														alSym("local_out"),
														alSym("nchunks"),
														alSym("n"),
													},
												},
											},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("n")}},
										[]any{alSym("i"), alSym("i64"), 0},
										[]any{alSym("av"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", 1}},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("i"), alSym("n")},
										[]any{alSym("call-void"), "rt_w1s_sb_tick"},
										[]any{
											alSym("let"),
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
											},
											[]any{
												alSym("call-void"),
												"rt_rem_slot",
												[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("av")}, 5}, 16},
												[]any{alSym("val->i64"), alSym("el")},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("rv"),
														alSym("val"),
														[]any{alSym("call"), "rt_call_clo_task_vec", alSym("fn"), alSym("av")},
													},
												},
												[]any{
													alSym("call-void"),
													"rt_rem_slot",
													[]any{
														alSym("+"),
														[]any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5},
														[]any{alSym("+"), 16, []any{alSym("*"), alSym("i"), 8}},
													},
													[]any{alSym("val->i64"), alSym("rv")},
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
				},
			},
		},
	}
}

// Part 16b of the work-steal pool routine bundle: parallel decode of pmap-vec task images into the caller's heap.
// local
func xaAirRtW2pPoolPart16b() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_pool_rec_set",
			[]any{[]any{alSym("arr"), alSym("i64")}, []any{alSym("m"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69656}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69664}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69672}},
					0,
					alSym("arr"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69680}},
					0,
					alSym("m"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69688}},
					0,
					0,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pool_dec_par_p",
			[]any{[]any{alSym("e"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("e"), 7}, 1},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("msg"), alSym("i64"), []any{alSym("and"), alSym("e"), -8}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("msg")}, 40},
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("select"),
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("msg")}, 32},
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
			"rt_w2p_pool_decode_par",
			[]any{[]any{alSym("arr"), alSym("i64")}, []any{alSym("m"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("if"),
				[]any{
					alSym("<"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
						0,
					},
					2,
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("total"), alSym("i64"), 0},
					[]any{alSym("k"), alSym("i64"), 0},
					[]any{alSym("l0lk"), alSym("i64"), []any{alSym("sym-addr"), "rt_pool_l0_lock"}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("k"), alSym("m")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("e"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("arr")}, alSym("k"), 8, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("call"), "rt_w2p_pool_dec_par_p", alSym("e")}, 0},
							[]any{
								alSym("set!"),
								alSym("total"),
								[]any{
									alSym("+"),
									alSym("total"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("and"), alSym("e"), -8}},
										32,
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u<"), alSym("total"), 65536},
						[]any{alSym("u>"), alSym("total"), 536870912},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
					[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("l0lk")}, 0, 0, 1},
					[]any{alSym("if"), []any{alSym("not"), alSym("ok")}, []any{alSym("ret"), 0}},
				},
				[]any{alSym("call-void"), "rt_w2p_tc_lock_set", 4},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("base"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("total")}},
						[]any{
							alSym("job"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w2p_pool_prep_job", 5, alSym("m"), alSym("l0lk")},
						},
						[]any{
							alSym("in_a"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32},
						},
						[]any{
							alSym("out_a"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40},
						},
						[]any{alSym("off"), alSym("i64"), alSym("base")},
					},
					[]any{alSym("set!"), alSym("k"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("m")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("e"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("arr")}, alSym("k"), 8, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("call"), "rt_w2p_pool_dec_par_p", alSym("e")}, 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("storex"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("in_a")},
										alSym("k"),
										8,
										0,
										[]any{alSym("and"), alSym("e"), -8},
									},
									[]any{
										alSym("storex"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("out_a")},
										alSym("k"),
										8,
										0,
										alSym("off"),
									},
									[]any{
										alSym("set!"),
										alSym("off"),
										[]any{
											alSym("+"),
											alSym("off"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("and"), alSym("e"), -8}},
												32,
											},
										},
									},
								},
								[]any{
									alSym("storex"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("in_a")},
									alSym("k"),
									8,
									0,
									0,
								},
							},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{alSym("call-void"), "rt_w2p_pool_run_l0", alSym("job")},
					[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 4},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("l0lk")},
					[]any{alSym("ret"), alSym("base")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pool_dec_at",
			[]any{[]any{alSym("e"), alSym("i64")}, []any{alSym("dst"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("msg"), alSym("i64"), []any{alSym("and"), alSym("e"), -8}},
					[]any{
						alSym("root"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("msg")}, 24},
					},
				},
				[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("msg")},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("<"), alSym("root"), 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("root"), 7}, 0},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("i64->val"),
							[]any{alSym("+"), alSym("root"), []any{alSym("xor"), alSym("dst"), -9223372036854775808}},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), alSym("root")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pmap_vec_dec_direct",
			[]any{[]any{alSym("arr"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w2p_pool_rec_set", alSym("arr"), alSym("n")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("n")}},
					[]any{
						alSym("off"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w2p_pool_decode_par", alSym("arr"), alSym("n")},
					},
					[]any{alSym("k"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("off"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("n")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("e"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("arr")}, alSym("k"), 8, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("call"), "rt_w2p_pool_dec_par_p", alSym("e")}, 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("sz"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("and"), alSym("e"), -8}},
												32,
											},
										},
									},
									[]any{
										alSym("storex"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("arr")},
										alSym("k"),
										8,
										0,
										5,
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("dv"),
												alSym("val"),
												[]any{alSym("call"), "rt_w2p_pool_dec_at", alSym("e"), alSym("off")},
											},
										},
										[]any{
											alSym("call-void"),
											"rt_rem_slot",
											[]any{
												alSym("+"),
												[]any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5},
												[]any{alSym("+"), 16, []any{alSym("shl"), alSym("k"), 3}},
											},
											[]any{alSym("val->i64"), alSym("dv")},
										},
									},
									[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("sz")}},
								},
							},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
				},
				[]any{alSym("set!"), alSym("k"), 0},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("k"), alSym("n")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("e"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("arr")}, alSym("k"), 8, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("e"), 5},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("dv"), alSym("val"), []any{alSym("call"), "rt_w2p_pool_dec_out", alSym("e"), 0}}},
								[]any{
									alSym("storex"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("arr")},
									alSym("k"),
									8,
									0,
									5,
								},
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									[]any{
										alSym("+"),
										[]any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5},
										[]any{alSym("+"), 16, []any{alSym("shl"), alSym("k"), 3}},
									},
									[]any{alSym("val->i64"), alSym("dv")},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
				},
				[]any{alSym("call"), "rt_w2p_pool_rec_clear"},
				[]any{alSym("ret"), alSym("out")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pmap_vec_put_chunk",
			[]any{
				[]any{alSym("out"), alSym("val")},
				[]any{alSym("subv"), alSym("val")},
				[]any{alSym("lo"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("sn"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("subv")}, 5}},
							8,
						},
					},
					[]any{alSym("si"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("si"), alSym("sn")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("el"),
								alSym("val"),
								[]any{
									alSym("loadx"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("subv")}, 5}},
									alSym("si"),
									8,
									16,
								},
							},
						},
						[]any{
							alSym("call-void"),
							"rt_rem_slot",
							[]any{
								alSym("+"),
								[]any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5},
								[]any{alSym("+"), 16, []any{alSym("shl"), []any{alSym("+"), alSym("lo"), alSym("si")}, 3}},
							},
							[]any{alSym("val->i64"), alSym("el")},
						},
					},
					[]any{alSym("set!"), alSym("si"), []any{alSym("+"), alSym("si"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_pmap_vec_dec_chunks",
			[]any{
				[]any{alSym("arr"), alSym("i64")},
				[]any{alSym("nchunks"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w2p_pool_rec_set", alSym("arr"), alSym("nchunks")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("n")}},
					[]any{
						alSym("off"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w2p_pool_decode_par", alSym("arr"), alSym("nchunks")},
					},
					[]any{alSym("ci"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("off"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("ci"), alSym("nchunks")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("e"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("arr")}, alSym("ci"), 8, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("call"), "rt_w2p_pool_dec_par_p", alSym("e")}, 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("sz"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("and"), alSym("e"), -8}},
												32,
											},
										},
									},
									[]any{
										alSym("storex"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("arr")},
										alSym("ci"),
										8,
										0,
										5,
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("subv"),
												alSym("val"),
												[]any{alSym("call"), "rt_w2p_pool_dec_at", alSym("e"), alSym("off")},
											},
										},
										[]any{
											alSym("call-void"),
											"rt_w2p_pmap_vec_put_chunk",
											alSym("out"),
											alSym("subv"),
											[]any{alSym("udiv"), []any{alSym("*"), alSym("ci"), alSym("n")}, alSym("nchunks")},
										},
									},
									[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("sz")}},
								},
							},
						},
						[]any{alSym("set!"), alSym("ci"), []any{alSym("+"), alSym("ci"), 1}},
					},
				},
				[]any{alSym("set!"), alSym("ci"), 0},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("ci"), alSym("nchunks")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("e"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("arr")}, alSym("ci"), 8, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("e"), 5},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("subv"), alSym("val"), []any{alSym("call"), "rt_w2p_pool_dec_out", alSym("e"), 0}}},
								[]any{
									alSym("storex"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("arr")},
									alSym("ci"),
									8,
									0,
									5,
								},
								[]any{
									alSym("call-void"),
									"rt_w2p_pmap_vec_put_chunk",
									alSym("out"),
									alSym("subv"),
									[]any{alSym("udiv"), []any{alSym("*"), alSym("ci"), alSym("n")}, alSym("nchunks")},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("ci"), []any{alSym("+"), alSym("ci"), 1}},
				},
				[]any{alSym("call"), "rt_w2p_pool_rec_clear"},
				[]any{alSym("ret"), alSym("out")},
			},
		},
	}
}

// Piece 1 of rt_b_pfold: parallel chunk dispatch and work-steal execution.
// local
func xaAirRtW2pPfoldPiece1() any {
	return []any{
		alSym("let*"),
		[]any{
			[]any{alSym("k0"), alSym("i64"), []any{alSym("shr"), alSym("n"), 5}},
			[]any{
				alSym("nchunks"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("k0"), 1},
					1,
					[]any{alSym("if"), []any{alSym(">"), alSym("k0"), 4096}, 4096, alSym("k0")},
				},
			},
			[]any{alSym("use_pool"), alSym("i64"), 0},
			[]any{alSym("l0lk"), alSym("i64"), []any{alSym("sym-addr"), "rt_pool_l0_lock"}},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("!="), []any{alSym("tc-load"), alSym("non-main")}, 2},
				[]any{alSym(">="), alSym("nchunks"), 2},
				[]any{alSym("=="), []any{alSym("call"), "rt_w2p_in_jit_call_p"}, 0},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
				[]any{alSym("call-void"), "rt_pool_ensure_init"},
				[]any{
					alSym("if"),
					[]any{
						alSym(">"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
							0,
						},
						0,
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
						[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("l0lk")}, 0, 0, 1},
						[]any{
							alSym("if"),
							alSym("ok"),
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w2p_tc_lock_set", 4},
								[]any{alSym("set!"), alSym("use_pool"), 1},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("use_pool"), 0},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("coll"), alSym("val"), alSym("xs")}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("is_list"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("v"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("n")}},
							[]any{alSym("c2"), alSym("val"), alSym("xs")},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("n")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("hd"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c2")}, 1}},
											8,
										},
									},
									[]any{
										alSym("tl"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c2")}, 1}},
											16,
										},
									},
								},
								[]any{
									alSym("storex"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
									alSym("i"),
									8,
									16,
									alSym("hd"),
								},
								[]any{alSym("set!"), alSym("c2"), alSym("tl")},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("set!"), alSym("coll"), alSym("v")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ctx"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 24}}},
						[]any{
							alSym("job"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w2p_pool_prep_job", 4, alSym("nchunks"), alSym("l0lk")},
						},
						[]any{
							alSym("in_a"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32},
						},
						[]any{alSym("c"), alSym("i64"), 0},
						[]any{alSym("prev"), alSym("i64"), 0},
					},
					[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("ctx")}, 0, alSym("coll")},
					[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("ctx")}, 8, alSym("combine")},
					[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("ctx")}, 16, alSym("init")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 24, alSym("ctx")},
					[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("job")}, 56, alSym("map_fn")},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("c"), alSym("nchunks")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("hi"),
									alSym("i64"),
									[]any{
										alSym("udiv"),
										[]any{alSym("*"), []any{alSym("+"), alSym("c"), 1}, alSym("n")},
										alSym("nchunks"),
									},
								},
							},
							[]any{
								alSym("storex"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("in_a")},
								alSym("c"),
								8,
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("prev"), 32}, alSym("hi")},
							},
							[]any{alSym("set!"), alSym("prev"), alSym("hi")},
						},
						[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
					},
					[]any{alSym("call-void"), "rt_w2p_pool_run_l0", alSym("job")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("out_a"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40},
							},
							[]any{
								alSym("mbytes"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48},
							},
							[]any{alSym("local_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 1008}}},
							[]any{alSym("res_arr"), alSym("i64"), alSym("out_a")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("mbytes"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("local_out")},
									[]any{alSym("i64->ptr"), alSym("out_a")},
									[]any{alSym("shl"), alSym("nchunks"), 3},
								},
								[]any{alSym("set!"), alSym("res_arr"), alSym("local_out")},
							},
						},
						[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 4},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("l0lk")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("tc0"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69656}},
								0,
								[]any{alSym("if"), []any{alSym("!="), alSym("mbytes"), 0}, alSym("job"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69664}},
								0,
								alSym("mbytes"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69672}},
								0,
								alSym("res_arr"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69680}},
								0,
								alSym("nchunks"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69688}},
								0,
								0,
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("cvec"),
									alSym("val"),
									[]any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("nchunks")},
								},
								[]any{alSym("ci"), alSym("i64"), 0},
								[]any{alSym("errj"), alSym("i64"), -1},
								[]any{alSym("err_msg"), alSym("val"), []any{nil}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("ci"), alSym("nchunks")},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("and"),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{
													alSym("i64->ptr"),
													[]any{alSym("+"), alSym("res_arr"), []any{alSym("shl"), alSym("ci"), 3}},
												},
												0,
											},
											7,
										},
										3,
									},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("errj"), alSym("ci")}, []any{alSym("break")}},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("dv"),
											alSym("val"),
											[]any{
												alSym("call"),
												"rt_w2p_pool_dec_out",
												[]any{
													alSym("loadx"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("res_arr")},
													alSym("ci"),
													8,
													0,
												},
												0,
											},
										},
									},
									[]any{
										alSym("storex"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("res_arr")},
										alSym("ci"),
										8,
										0,
										0,
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 69688}},
										0,
										[]any{alSym("+"), alSym("ci"), 1},
									},
									[]any{
										alSym("call-void"),
										"rt_rem_slot",
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), alSym("cvec")}, 5},
											[]any{alSym("+"), 16, []any{alSym("*"), alSym("ci"), 8}},
										},
										[]any{alSym("val->i64"), alSym("dv")},
									},
								},
								[]any{alSym("set!"), alSym("ci"), []any{alSym("+"), alSym("ci"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("errj"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("mbytes"), 0},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("job"), alSym("mbytes")},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("_clr"), alSym("i64"), []any{alSym("call"), "rt_w2p_pool_rec_clear"}}},
										[]any{alSym("set!"), alSym("_clr"), 0},
									},
								},
								[]any{
									alSym("set!"),
									alSym("err_msg"),
									[]any{
										alSym("call"),
										"rt_w2p_pfold_take_err",
										alSym("res_arr"),
										alSym("errj"),
										alSym("nchunks"),
										alSym("mbytes"),
										alSym("job"),
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("acc"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cvec")}, 5}},
											16,
										},
									},
									[]any{alSym("av2"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", 2}},
									[]any{alSym("k"), alSym("i64"), 1},
									[]any{
										alSym("kend"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym("<"), alSym("errj"), 0}, alSym("nchunks"), alSym("errj")},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("kend")},
									[]any{
										alSym("call-void"),
										"rt_rem_slot",
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("av2")}, 5}, 16},
										[]any{alSym("val->i64"), alSym("acc")},
									},
									[]any{
										alSym("call-void"),
										"rt_rem_slot",
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("av2")}, 5}, 24},
										[]any{
											alSym("val->i64"),
											[]any{
												alSym("loadx"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cvec")}, 5}},
												alSym("k"),
												8,
												16,
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{alSym("call"), "rt_call_clo_task_vec", alSym("combine"), alSym("av2")},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("errj"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("emsg"),
												alSym("val"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("err_msg")}, 7}, 2},
													alSym("err_msg"),
													[]any{alSym("call"), "rt_b_format_sexp", alSym("err_msg")},
												},
											},
											[]any{alSym("av"), alSym("ptr"), []any{alSym("alloca"), 8}},
										},
										[]any{alSym("store"), alSym("val"), alSym("av"), 0, alSym("emsg")},
										[]any{alSym("call-void"), "rt_b_error", 1, alSym("av")},
									},
								},
								[]any{alSym("ret"), alSym("acc")},
							},
						},
					},
				},
			},
		},
	}
}

// Piece 2 of rt_b_pfold: deterministic binary tree reduction of chunk results.
// local
func xaAirRtW2pPfoldPiece2() any {
	return []any{
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("c"), alSym("i64"), 0},
				[]any{alSym("idx"), alSym("i64"), 0},
				[]any{alSym("cur"), alSym("val"), alSym("xs")},
				[]any{alSym("total"), alSym("val"), alSym("init")},
				[]any{alSym("av1"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", 1}},
				[]any{alSym("av2"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", 2}},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("c"), alSym("nchunks")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("hi"),
							alSym("i64"),
							[]any{
								alSym("udiv"),
								[]any{alSym("*"), []any{alSym("+"), alSym("c"), 1}, alSym("n")},
								alSym("nchunks"),
							},
						},
						[]any{alSym("cacc"), alSym("val"), alSym("init")},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("idx"), alSym("hi")},
						[]any{alSym("call-void"), "rt_w1s_sb_tick"},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("el"), alSym("val"), []any{nil}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("is_list"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("set!"),
										alSym("el"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
											8,
										},
									},
									[]any{
										alSym("set!"),
										alSym("cur"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
											16,
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("el"),
									[]any{alSym("call"), "rt_w2p_coll_elem", alSym("xs"), alSym("idx")},
								},
							},
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("av1")}, 5}, 16},
								[]any{alSym("val->i64"), alSym("el")},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("mv"),
										alSym("val"),
										[]any{alSym("call"), "rt_call_clo_task_vec", alSym("map_fn"), alSym("av1")},
									},
								},
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("av2")}, 5}, 16},
									[]any{alSym("val->i64"), alSym("cacc")},
								},
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("av2")}, 5}, 24},
									[]any{alSym("val->i64"), alSym("mv")},
								},
								[]any{
									alSym("set!"),
									alSym("cacc"),
									[]any{alSym("call"), "rt_call_clo_task_vec", alSym("combine"), alSym("av2")},
								},
							},
						},
						[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("idx"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("c"), 0},
						[]any{alSym("set!"), alSym("total"), alSym("cacc")},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("av2")}, 5}, 16},
								[]any{alSym("val->i64"), alSym("total")},
							},
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("av2")}, 5}, 24},
								[]any{alSym("val->i64"), alSym("cacc")},
							},
							[]any{
								alSym("set!"),
								alSym("total"),
								[]any{alSym("call"), "rt_call_clo_task_vec", alSym("combine"), alSym("av2")},
							},
						},
					},
				},
				[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
			},
			[]any{alSym("ret"), alSym("total")},
		},
	}
}

// Wasm32 single-threaded pfold body matching rt_b_pfold's exact chunk reduction tree and error precedence.
// local
func xaAirRtW2pPfoldWasmPiece() any {
	return []any{
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("k0"), alSym("i64"), []any{alSym("shr"), alSym("n"), 5}},
				[]any{
					alSym("nchunks"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("k0"), 1},
						1,
						[]any{alSym("if"), []any{alSym(">"), alSym("k0"), 4096}, 4096, alSym("k0")},
					},
				},
				[]any{alSym("c"), alSym("i64"), 0},
				[]any{alSym("idx"), alSym("i64"), 0},
				[]any{alSym("cur"), alSym("val"), alSym("xs")},
				[]any{alSym("total"), alSym("val"), alSym("init")},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("c"), alSym("nchunks")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("hi"),
							alSym("i64"),
							[]any{
								alSym("udiv"),
								[]any{alSym("*"), []any{alSym("+"), alSym("c"), 1}, alSym("n")},
								alSym("nchunks"),
							},
						},
						[]any{alSym("cacc"), alSym("val"), alSym("init")},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("idx"), alSym("hi")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("el"), alSym("val"), []any{nil}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("is_list"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("set!"),
										alSym("el"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
											8,
										},
									},
									[]any{
										alSym("set!"),
										alSym("cur"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
											16,
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("el"),
									[]any{alSym("call"), "rt_w2p_coll_elem", alSym("xs"), alSym("idx")},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("mv"),
										alSym("val"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
											[]any{alSym("call-clo"), alSym("map_fn"), alSym("el")},
											[]any{alSym("call"), "rt_w2p_wasm_call1", alSym("map_fn"), alSym("el")},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("cacc"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
										[]any{alSym("call-clo"), alSym("combine"), alSym("cacc"), alSym("mv")},
										[]any{alSym("call"), "rt_w2p_wasm_call2", alSym("combine"), alSym("cacc"), alSym("mv")},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("idx"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("c"), 0},
						[]any{alSym("set!"), alSym("total"), alSym("cacc")},
						[]any{
							alSym("set!"),
							alSym("total"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
								[]any{alSym("call-clo"), alSym("combine"), alSym("total"), alSym("cacc")},
								[]any{alSym("call"), "rt_w2p_wasm_call2", alSym("combine"), alSym("total"), alSym("cacc")},
							},
						},
					},
				},
				[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
			},
			[]any{alSym("ret"), alSym("total")},
		},
	}
}

// Rebuilds rt_b_pfold from quoted pieces so every helper stays under the size cap.
// local
func xaAirRtW2pPfoldForm() any {
	return xaAirRtW2pConcat(
		[]any{
			[]any{
				alSym("routine"),
				"rt_b_pfold",
				[]any{
					[]any{alSym("map_fn"), alSym("val")},
					[]any{alSym("combine"), alSym("val")},
					[]any{alSym("init"), alSym("val")},
					[]any{alSym("xs"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("map_fn")}, 7}, 4},
						[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("combine")}, 7}, 4},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_notfn"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("impl"),
					[]any{alSym("wasm32"), []any{alSym("progn")}},
					[]any{
						alSym("portable"),
						[]any{
							alSym("call-void"),
							"rt_ext_bytes_prescan_no_host",
							[]any{alSym("val->i64"), alSym("map_fn")},
						},
						[]any{
							alSym("call-void"),
							"rt_ext_bytes_prescan_no_host",
							[]any{alSym("val->i64"), alSym("combine")},
						},
						[]any{
							alSym("call-void"),
							"rt_ext_bytes_prescan_no_host",
							[]any{alSym("val->i64"), alSym("init")},
						},
						[]any{alSym("call-void"), "rt_ext_bytes_prescan_no_host", []any{alSym("val->i64"), alSym("xs")}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("val->i64"), alSym("xs")}, 7},
					[]any{alSym("ret"), alSym("init")},
				},
			},
			[]any{
				xaAirRtW2pConcat(
					[]any{
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("is_list"), alSym("i64"), 0},
								[]any{alSym("n"), alSym("i64"), 0},
								[]any{alSym("wx"), alSym("i64"), []any{alSym("val->i64"), alSym("xs")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("wx"), 7}, 1},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("cur"), alSym("val"), alSym("xs")}},
									[]any{alSym("set!"), alSym("is_list"), 1},
									[]any{
										alSym("while"),
										[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur")}, 7},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
											[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), []any{nil}}},
										},
										[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
										[]any{
											alSym("set!"),
											alSym("cur"),
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
												16,
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("wx"), 7}, 5},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("sub"),
												alSym("i64"),
												[]any{
													alSym("and"),
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wx"), 5}},
														0,
													},
													248,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("=="), alSym("sub"), 104},
												[]any{alSym("=="), alSym("sub"), 136},
												[]any{alSym("=="), alSym("sub"), 56},
												[]any{alSym("=="), alSym("sub"), 88},
												[]any{alSym("=="), alSym("sub"), 184},
												[]any{alSym("=="), alSym("sub"), 248},
											},
											[]any{
												alSym("set!"),
												alSym("n"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wx"), 5}},
													8,
												},
											},
											[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), []any{nil}}},
										},
									},
									[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), []any{nil}}},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("n"), 0}, []any{alSym("ret"), alSym("init")}},
						},
						[]any{
							[]any{
								alSym("impl"),
								alCons(alSym("wasm32"), xaAirRtW2pPfoldWasmPiece()),
								[]any{
									alSym("portable"),
									xaAirRtW2pConcat([]any{xaAirRtW2pPfoldPiece1(), xaAirRtW2pPfoldPiece2()}),
								},
							},
						},
					},
				),
			},
		},
	)
}

// Piece 1 of rt_b_par_run: L0 pool batch dispatch branch.
// local
func xaAirRtW2pParRunPiece1() any {
	return []any{
		alSym("if"),
		[]any{alSym("!="), []any{alSym("tc-load"), alSym("non-main")}, 2},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("l0lk"), alSym("i64"), []any{alSym("sym-addr"), "rt_pool_l0_lock"}}},
			[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
			[]any{alSym("call-void"), "rt_pool_ensure_init"},
			[]any{
				alSym("if"),
				[]any{
					alSym(">"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
						0,
					},
					0,
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
					[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("l0lk")}, 0, 0, 1},
					[]any{
						alSym("if"),
						alSym("ok"),
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w2p_tc_lock_set", 4},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("job"),
										alSym("i64"),
										[]any{alSym("call"), "rt_w2p_pool_prep_job", 1, alSym("n"), alSym("l0lk")},
									},
									[]any{
										alSym("in_a"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 32},
									},
									[]any{alSym("k"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("n")},
									[]any{
										alSym("storex"),
										alSym("val"),
										[]any{alSym("i64->ptr"), alSym("in_a")},
										alSym("k"),
										8,
										0,
										[]any{
											alSym("loadx"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("thunks")}, 5}},
											alSym("k"),
											8,
											16,
										},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
								[]any{alSym("call-void"), "rt_w2p_pool_run_l0", alSym("job")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("out_a"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 40},
										},
										[]any{
											alSym("mbytes"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 48},
										},
										[]any{alSym("local_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 1008}}},
										[]any{alSym("res_arr"), alSym("i64"), alSym("out_a")},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("mbytes"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("memcpy"),
												[]any{alSym("i64->ptr"), alSym("local_out")},
												[]any{alSym("i64->ptr"), alSym("out_a")},
												[]any{alSym("shl"), alSym("n"), 3},
											},
											[]any{alSym("set!"), alSym("res_arr"), alSym("local_out")},
										},
									},
									[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 4},
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("l0lk")},
									[]any{
										alSym("call-void"),
										"rt_w2p_pool_check_traps",
										alSym("res_arr"),
										alSym("n"),
										[]any{alSym("if"), []any{alSym("!="), alSym("mbytes"), 0}, 1, 0},
										alSym("job"),
										0,
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("tc0"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69656}},
											0,
											[]any{alSym("if"), []any{alSym("!="), alSym("mbytes"), 0}, alSym("job"), 0},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69664}},
											0,
											alSym("mbytes"),
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69672}},
											0,
											alSym("res_arr"),
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69680}},
											0,
											alSym("n"),
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69688}},
											0,
											0,
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("n")}},
											[]any{alSym("m"), alSym("i64"), 0},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("m"), alSym("n")},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("dv"),
														alSym("val"),
														[]any{
															alSym("call"),
															"rt_w2p_pool_dec_out",
															[]any{
																alSym("loadx"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), alSym("res_arr")},
																alSym("m"),
																8,
																0,
															},
															0,
														},
													},
												},
												[]any{
													alSym("storex"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("res_arr")},
													alSym("m"),
													8,
													0,
													0,
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 69688}},
													0,
													[]any{alSym("+"), alSym("m"), 1},
												},
												[]any{
													alSym("call-void"),
													"rt_rem_slot",
													[]any{
														alSym("+"),
														[]any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5},
														[]any{alSym("+"), 16, []any{alSym("*"), alSym("m"), 8}},
													},
													[]any{alSym("val->i64"), alSym("dv")},
												},
											},
											[]any{alSym("set!"), alSym("m"), []any{alSym("+"), alSym("m"), 1}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("mbytes"), 0},
											[]any{alSym("sys-void"), alSym("munmap"), alSym("job"), alSym("mbytes")},
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("tc1"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 69656}},
												0,
												0,
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 69664}},
												0,
												0,
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 69672}},
												0,
												0,
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 69680}},
												0,
												0,
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 69688}},
												0,
												0,
											},
										},
										[]any{alSym("ret"), alSym("out")},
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

// Piece 2 of rt_b_par_run: L1 nested pool dispatch branch.
// local
func xaAirRtW2pParRunPiece2() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{
					alSym("=="),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 69632}},
						0,
					},
					0,
				},
				[]any{alSym("<="), alSym("n"), 16},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("l1lk"), alSym("i64"), []any{alSym("sym-addr"), "rt_pool_l1_lock"}}},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
					[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("l1lk")}, 0, 0, 1},
					[]any{
						alSym("if"),
						alSym("ok"),
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w2p_tc_lock_set", 8},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("j1"), alSym("i64"), []any{alSym("sym-addr"), "rt_pool_l1_inline_job"}},
									[]any{alSym("j1p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("j1")}},
									[]any{alSym("in_a"), alSym("i64"), []any{alSym("+"), alSym("j1"), 64}},
									[]any{alSym("out_a"), alSym("i64"), []any{alSym("+"), alSym("j1"), 192}},
									[]any{alSym("save_buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 3088}}},
									[]any{alSym("local_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
									[]any{alSym("k"), alSym("i64"), 0},
								},
								[]any{alSym("store"), alSym("i64"), alSym("j1p"), 0, 1},
								[]any{alSym("store"), alSym("i64"), alSym("j1p"), 8, alSym("n")},
								[]any{alSym("store"), alSym("i64"), alSym("j1p"), 16, 0},
								[]any{alSym("store"), alSym("i64"), alSym("j1p"), 24, 0},
								[]any{alSym("store"), alSym("i64"), alSym("j1p"), 32, alSym("in_a")},
								[]any{alSym("store"), alSym("i64"), alSym("j1p"), 40, alSym("out_a")},
								[]any{alSym("store"), alSym("i64"), alSym("j1p"), 48, 0},
								[]any{alSym("store"), alSym("val"), alSym("j1p"), 56, []any{nil}},
								[]any{
									alSym("memset"),
									[]any{alSym("i64->ptr"), alSym("out_a")},
									[]any{alSym("trunc"), alSym("i8"), 0},
									[]any{alSym("shl"), alSym("n"), 3},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("n")},
									[]any{
										alSym("storex"),
										alSym("val"),
										[]any{alSym("i64->ptr"), alSym("in_a")},
										alSym("k"),
										8,
										0,
										[]any{
											alSym("loadx"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("thunks")}, 5}},
											alSym("k"),
											8,
											16,
										},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
								[]any{alSym("call-void"), "rt_w2p_pool_enter_steal", alSym("save_buf"), 1},
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_done"}},
									0,
									0,
								},
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_job"}},
									0,
									alSym("j1"),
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
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
										0,
									},
									0,
									0,
									0,
								},
								[]any{
									alSym("while"),
									[]any{alSym("=="), 1, 1},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("idx"),
												alSym("i64"),
												[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("j1")}, 16, 1},
											},
										},
										[]any{alSym("if"), []any{alSym("u>="), alSym("idx"), alSym("n")}, []any{alSym("break")}},
										[]any{alSym("call-void"), "rt_pool_exec_task", alSym("j1"), alSym("idx")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("p1"),
													alSym("i64"),
													[]any{
														alSym("xadd"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_done"}},
														0,
														1,
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("u>="), []any{alSym("+"), alSym("p1"), 1}, alSym("n")},
												[]any{
													alSym("sys-void"),
													alSym("futex"),
													[]any{alSym("sym-addr"), "rt_pool_l1_done"},
													129,
													2147483647,
													0,
													0,
													0,
												},
											},
										},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("=="), 1, 1},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("d"),
												alSym("i64"),
												[]any{
													alSym("load-acq"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_done"}},
													0,
												},
											},
										},
										[]any{alSym("if"), []any{alSym("u>="), alSym("d"), alSym("n")}, []any{alSym("break")}},
										[]any{
											alSym("sys-void"),
											alSym("futex"),
											[]any{alSym("sym-addr"), "rt_pool_l1_done"},
											128,
											alSym("d"),
											0,
											0,
											0,
										},
									},
								},
								[]any{
									alSym("xchg"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_job"}},
									0,
									0,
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
													alSym("load-acq"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_helpers"}},
													0,
												},
											},
										},
										[]any{alSym("if"), []any{alSym("=="), alSym("h"), 0}, []any{alSym("break")}},
										[]any{
											alSym("sys-void"),
											alSym("futex"),
											[]any{alSym("sym-addr"), "rt_pool_l1_helpers"},
											128,
											alSym("h"),
											0,
											0,
											0,
										},
									},
								},
								[]any{alSym("call-void"), "rt_w2p_pool_exit_steal", alSym("save_buf")},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("local_out")},
									[]any{alSym("i64->ptr"), alSym("out_a")},
									[]any{alSym("shl"), alSym("n"), 3},
								},
								[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 8},
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("l1lk")},
								[]any{alSym("call-void"), "rt_w2p_pool_check_traps", alSym("local_out"), alSym("n"), 0, 0, 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("tc0"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69656}},
										0,
										0,
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69664}},
										0,
										0,
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69672}},
										0,
										alSym("local_out"),
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69680}},
										0,
										alSym("n"),
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc0"), 69688}},
										0,
										0,
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("n")}},
										[]any{alSym("m"), alSym("i64"), 0},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("m"), alSym("n")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("dv"),
													alSym("val"),
													[]any{
														alSym("call"),
														"rt_w2p_pool_dec_out",
														[]any{
															alSym("loadx"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), alSym("local_out")},
															alSym("m"),
															8,
															0,
														},
														0,
													},
												},
											},
											[]any{
												alSym("storex"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("local_out")},
												alSym("m"),
												8,
												0,
												0,
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 69688}},
												0,
												[]any{alSym("+"), alSym("m"), 1},
											},
											[]any{
												alSym("call-void"),
												"rt_rem_slot",
												[]any{
													alSym("+"),
													[]any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5},
													[]any{alSym("+"), 16, []any{alSym("*"), alSym("m"), 8}},
												},
												[]any{alSym("val->i64"), alSym("dv")},
											},
										},
										[]any{alSym("set!"), alSym("m"), []any{alSym("+"), alSym("m"), 1}},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("tc1"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 69672}},
											0,
											0,
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 69680}},
											0,
											0,
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc1"), 69688}},
											0,
											0,
										},
									},
									[]any{alSym("ret"), alSym("out")},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Wasm32 single-threaded par-run body executing thunks[0..n-1] sequentially with fresh arena budgets and GC rooting.
// local
func xaAirRtW2pParRunWasmPiece() any {
	return []any{
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("n")}},
				[]any{alSym("k"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("k"), alSym("n")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("th"),
							alSym("val"),
							[]any{
								alSym("loadx"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("thunks")}, 5}},
								alSym("k"),
								8,
								16,
							},
						},
						[]any{
							alSym("rv"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
								[]any{alSym("call-clo"), alSym("th")},
								[]any{alSym("call"), "rt_w2p_wasm_call0", alSym("th")},
							},
						},
					},
					[]any{
						alSym("call-void"),
						"rt_rem_slot",
						[]any{
							alSym("+"),
							[]any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5},
							[]any{alSym("+"), 16, []any{alSym("shl"), alSym("k"), 3}},
						},
						[]any{alSym("val->i64"), alSym("rv")},
					},
				},
				[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
			},
			[]any{alSym("ret"), alSym("out")},
		},
	}
}

// Rebuilds rt_b_par_run from quoted pieces so every helper stays under the size cap.
// local
func xaAirRtW2pParRunForm() any {
	return xaAirRtW2pConcat(
		[]any{
			[]any{
				alSym("routine"),
				"rt_b_par_run",
				[]any{[]any{alSym("thunks"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
			},
			[]any{
				xaAirRtW2pConcat(
					[]any{
						[]any{
							alSym("let"),
							[]any{[]any{alSym("wt"), alSym("i64"), []any{alSym("val->i64"), alSym("thunks")}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), []any{alSym("and"), alSym("wt"), 7}, 5},
									[]any{
										alSym("!="),
										[]any{
											alSym("and"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wt"), 5}},
												0,
											},
											248,
										},
										104,
									},
								},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), []any{nil}}},
							},
							[]any{
								alSym("impl"),
								[]any{alSym("wasm32"), []any{alSym("progn")}},
								[]any{alSym("portable"), []any{alSym("call-void"), "rt_ext_bytes_prescan_no_host", alSym("wt")}},
							},
						},
						[]any{
							xaAirRtW2pConcat(
								[]any{
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("n"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wt"), 5}},
													8,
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
														alSym("th"),
														alSym("val"),
														[]any{
															alSym("loadx"),
															alSym("val"),
															[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("thunks")}, 5}},
															alSym("i"),
															8,
															16,
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("th")}, 7}, 4},
													[]any{
														alSym("progn"),
														[]any{alSym("call-void"), "rt_err_notfn"},
														[]any{alSym("ret"), []any{nil}},
													},
												},
											},
											[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("n"), 0},
											[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", 0}},
										},
									},
									[]any{
										[]any{
											alSym("impl"),
											alCons(alSym("wasm32"), xaAirRtW2pParRunWasmPiece()),
											alCons(alSym("portable"), []any{
												xaAirRtW2pConcat(
													[]any{
														[]any{
															alSym("if"),
															[]any{
																alSym("and"),
																[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
																[]any{alSym(">"), alSym("n"), 1},
																[]any{alSym("=="), []any{alSym("call"), "rt_w2p_in_jit_call_p"}, 0},
															},
														},
														[]any{xaAirRtW2pConcat([]any{xaAirRtW2pParRunPiece1(), xaAirRtW2pParRunPiece2()})},
													},
												),
												[]any{
													alSym("let"),
													[]any{
														[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("n")}},
														[]any{alSym("k"), alSym("i64"), 0},
													},
													[]any{
														alSym("while"),
														[]any{alSym("<"), alSym("k"), alSym("n")},
														[]any{alSym("call-void"), "rt_w1s_sb_tick"},
														[]any{
															alSym("let*"),
															[]any{
																[]any{
																	alSym("th"),
																	alSym("val"),
																	[]any{
																		alSym("loadx"),
																		alSym("val"),
																		[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("thunks")}, 5}},
																		alSym("k"),
																		8,
																		16,
																	},
																},
																[]any{alSym("rv"), alSym("val"), []any{alSym("call"), "rt_call_clo_task", alSym("th"), 0, 0}},
															},
															[]any{
																alSym("call-void"),
																"rt_rem_slot",
																[]any{
																	alSym("+"),
																	[]any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5},
																	[]any{alSym("+"), 16, []any{alSym("*"), alSym("k"), 8}},
																},
																[]any{alSym("val->i64"), alSym("rv")},
															},
														},
														[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
													},
													[]any{alSym("ret"), alSym("out")},
												},
											}),
										},
									},
								},
							),
						},
					},
				),
			},
		},
	)
}

// Part 17 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_b_future .. rt_b_futurep (2 routines).
// local
func xaAirRtW2pPoolPart17() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_future",
			[]any{[]any{alSym("thunk"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("thunk")}, 7}, 4},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_notfn"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("impl"),
				[]any{
					alSym("wasm32"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("fp"), alSym("i64"), []any{alSym("call"), "rt_alloc", 24}}},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0, 6320},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 16, 1},
						[]any{
							alSym("call-void"),
							"rt_rem_slot",
							[]any{alSym("+"), alSym("fp"), 8},
							[]any{alSym("val->i64"), alSym("thunk")},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("fp"), 5}}},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("call-void"),
						"rt_ext_bytes_prescan_no_host",
						[]any{alSym("val->i64"), alSym("thunk")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("!="), []any{alSym("call"), "rt_w2p_in_jit_call_p"}, 0},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("fp"), alSym("i64"), []any{alSym("call"), "rt_alloc", 24}}},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0, 6320},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 16, 1},
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), alSym("fp"), 8},
								[]any{alSym("val->i64"), alSym("thunk")},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("fp"), 5}}},
						},
					},
					[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
					[]any{alSym("call-void"), "rt_pool_ensure_init"},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
								0,
							},
							0,
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("fp"), alSym("i64"), []any{alSym("call"), "rt_alloc", 24}}},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0, 6320},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 16, 1},
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), alSym("fp"), 8},
								[]any{alSym("val->i64"), alSym("thunk")},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("fp"), 5}}},
						},
					},
					[]any{alSym("call-void"), "rt_w2p_fut_gc_pressure"},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("fp0"), alSym("i64"), []any{alSym("call"), "rt_alloc", 24}},
							[]any{
								alSym("fval"),
								alSym("val"),
								[]any{alSym("i64->val"), []any{alSym("or"), alSym("fp0"), 5}},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp0")}, 0, 6320},
						[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("fp0")}, 8, []any{nil}},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp0")}, 16, 1},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("thunk")}, 4}},
								},
								[]any{alSym("fn_p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
								[]any{alSym("ar"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 16}},
								[]any{alSym("nenv"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 24}},
								[]any{alSym("sv"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 32}},
								[]any{alSym("env_msg"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym(">"), alSym("nenv"), 0},
									[]any{alSym("!="), []any{alSym("val->i64"), alSym("sv")}, 7},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("acc"), alSym("val"), []any{nil}},
										[]any{alSym("i"), alSym("i64"), []any{alSym("-"), alSym("nenv"), 1}},
									},
									[]any{
										alSym("while"),
										[]any{alSym(">="), alSym("i"), 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("ev"),
													alSym("val"),
													[]any{
														alSym("loadx"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("thunk")}, 4}},
														alSym("i"),
														8,
														40,
													},
												},
											},
											[]any{alSym("set!"), alSym("acc"), []any{alSym("call"), "rt_b_cons", alSym("ev"), alSym("acc")}},
										},
										[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
									},
									[]any{alSym("set!"), alSym("acc"), []any{alSym("call"), "rt_b_cons", alSym("sv"), alSym("acc")}},
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("em"), alSym("i64")}, []any{alSym("es"), alSym("i64")}},
										[]any{alSym("call"), "rt_w2p_xfer_pack", alSym("acc")},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("em"), 0},
											[]any{alSym("call-void"), "rt_w2p_xfer_raise", alSym("es")},
										},
										[]any{alSym("set!"), alSym("env_msg"), alSym("em")},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("blk"), alSym("i64"), []any{alSym("call"), "rt_w2p_msg_alloc", 0}}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("blk"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("env_msg"), 0},
											[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("env_msg")},
										},
										[]any{alSym("call-void"), "rt_gc_oom"},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("blk")}}},
									[]any{alSym("store"), alSym("i64"), alSym("bp"), 0, 0},
									[]any{alSym("store"), alSym("i64"), alSym("bp"), 8, alSym("fn_p")},
									[]any{alSym("store"), alSym("i64"), alSym("bp"), 16, alSym("ar")},
									[]any{alSym("store"), alSym("i64"), alSym("bp"), 24, alSym("nenv")},
									[]any{alSym("store"), alSym("i64"), alSym("bp"), 32, alSym("env_msg")},
									[]any{alSym("store"), alSym("i64"), alSym("bp"), 40, 0},
									[]any{alSym("store"), alSym("i64"), alSym("bp"), 48, []any{alSym("tc-load"), alSym("base")}},
									[]any{alSym("store"), alSym("i64"), alSym("bp"), 56, 2},
									[]any{alSym("store"), alSym("i64"), alSym("bp"), 64, 0},
									[]any{alSym("store"), alSym("i64"), alSym("bp"), 72, 0},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("wreg"),
											alSym("i64"),
											[]any{
												alSym("call"),
												"rt_w1s_fut_weak_reg",
												[]any{alSym("-"), []any{alSym("val->i64"), alSym("fval")}, 5},
												alSym("blk"),
												0,
											},
										},
										[]any{alSym("flk"), alSym("i64"), []any{alSym("sym-addr"), "rt_pool_fut_lock"}},
										[]any{alSym("pushed"), alSym("i64"), 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("wreg"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_spin_lock", alSym("flk")},
											[]any{alSym("call-void"), "rt_w2p_tc_lock_set", 32},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("ring"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_ring"}},
															0,
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("ring"), 0},
													[]any{
														alSym("progn"),
														[]any{alSym("set!"), alSym("ring"), []any{alSym("call"), "rt_perm_alloc_try", 2048}},
														[]any{
															alSym("if"),
															[]any{alSym("!="), alSym("ring"), 0},
															[]any{
																alSym("store-rel"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_ring"}},
																0,
																alSym("ring"),
															},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("ring"), 0},
													[]any{
														alSym("let*"),
														[]any{
															[]any{
																alSym("hd"),
																alSym("i64"),
																[]any{
																	alSym("load"),
																	alSym("i64"),
																	[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_head"}},
																	0,
																},
															},
															[]any{
																alSym("tl"),
																alSym("i64"),
																[]any{
																	alSym("load"),
																	alSym("i64"),
																	[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_tail"}},
																	0,
																},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym("<"), []any{alSym("-"), alSym("tl"), alSym("hd")}, 256},
															[]any{
																alSym("progn"),
																[]any{
																	alSym("storex"),
																	alSym("i64"),
																	[]any{alSym("i64->ptr"), alSym("ring")},
																	[]any{alSym("and"), alSym("tl"), 255},
																	8,
																	0,
																	alSym("blk"),
																},
																[]any{
																	alSym("store-rel"),
																	alSym("i64"),
																	[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_tail"}},
																	0,
																	[]any{alSym("+"), alSym("tl"), 1},
																},
																[]any{alSym("set!"), alSym("pushed"), 1},
															},
														},
													},
												},
											},
											[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 32},
											[]any{alSym("call-void"), "rt_spin_unlock", alSym("flk")},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("pushed"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store-rel"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("fval")}, 5}},
												16,
												alSym("blk"),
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
												1,
												0,
												0,
												0,
											},
											[]any{alSym("ret"), alSym("fval")},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("wreg"), 0},
												[]any{alSym("call-void"), "rt_w1s_fut_weak_unreg", alSym("blk")},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("blk")},
												8,
												[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16384, 4096},
											},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 16, 0},
											[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("blk")},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("env_msg"), 0},
												[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("env_msg")},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("fp"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("fval")}, 5}}},
												[]any{
													alSym("call-void"),
													"rt_rem_slot",
													[]any{alSym("+"), alSym("fp"), 8},
													[]any{alSym("val->i64"), alSym("thunk")},
												},
												[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 16, 1},
												[]any{alSym("ret"), alSym("fval")},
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
		[]any{
			alSym("routine"),
			"rt_b_futurep",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("and"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
								0,
							},
							248,
						},
						176,
					},
					[]any{alSym("ret"), []any{alSym("true")}},
				},
				[]any{alSym("ret"), []any{nil}},
			},
		},
	}
}

// Part 18 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_fut_gc_pressure .. rt_w2p_fut_cache_and_free (4 routines).
// local
func xaAirRtW2pPoolPart18() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_fut_gc_pressure",
			nil,
			alSym("->"),
			nil,
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tab"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 69720}},
							0,
						},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tab"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("flen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8},
						},
						[]any{
							alSym("fhd"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 24},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("sb"), 1},
							[]any{alSym("!="), alSym("sb"), 2},
							[]any{alSym(">="), alSym("flen"), 64},
							[]any{alSym(">="), alSym("flen"), []any{alSym("shl"), []any{alSym("shr"), alSym("fhd"), 32}, 1}},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("tc-store"), alSym("is-major"), 1},
							[]any{alSym("call-void"), "rt_gc_entry"},
						},
					},
				},
			},
			[]any{alSym("call-void"), "rt_w2p_fut_drain_dead", []any{alSym("tc-load"), alSym("base")}},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_hold_gc_pressure",
			nil,
			alSym("->"),
			nil,
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}}},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("!="), alSym("sb"), 1}, []any{alSym("!="), alSym("sb"), 2}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("stats"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 69704}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u>="), []any{alSym("load"), alSym("i64"), alSym("stats"), 0}, 134217728},
								[]any{alSym("u>="), []any{alSym("load"), alSym("i64"), alSym("stats"), 8}, 256},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("tc-store"), alSym("is-major"), 1},
								[]any{alSym("call-void"), "rt_gc_entry"},
							},
						},
					},
				},
			},
			[]any{alSym("tailcall"), "rt_w2p_fut_gc_pressure"},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_fut_can_cache",
			[]any{[]any{alSym("fobj"), alSym("i64")}, []any{alSym("blk"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69632}},
							0,
						},
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("blk"), 0},
						[]any{
							alSym("or"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 48},
								alSym("tc"),
							},
							[]any{
								alSym("!="),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("blk"), 64}},
									0,
								},
								0,
							},
						},
					},
					[]any{alSym("ret"), 0},
				},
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
								[]any{alSym("u>="), alSym("fobj"), alSym("ns")},
								[]any{alSym("u<"), alSym("fobj"), alSym("ne")},
							},
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("os"), 0},
								[]any{alSym("u>="), alSym("fobj"), alSym("os")},
								[]any{alSym("u<"), alSym("fobj"), alSym("oe")},
							},
						},
						[]any{alSym("ret"), 1},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_fut_cache_and_free",
			[]any{
				[]any{alSym("fut"), alSym("val")},
				[]any{alSym("res"), alSym("val")},
				[]any{alSym("blk"), alSym("i64")},
				[]any{alSym("is_err"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("fobj0"),
						alSym("i64"),
						[]any{alSym("-"), []any{alSym("val->i64"), alSym("fut")}, 5},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("call"), "rt_w2p_fut_can_cache", alSym("fobj0"), alSym("blk")},
						0,
					},
					[]any{alSym("ret"), alSym("res")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("flk"), alSym("i64"), []any{alSym("sym-addr"), "rt_pool_fut_lock"}},
						[]any{alSym("freed"), alSym("i64"), 0},
					},
					[]any{alSym("call-void"), "rt_spin_lock", alSym("flk")},
					[]any{alSym("call-void"), "rt_w2p_tc_lock_set", 32},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("fobj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("fut")}, 5}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("=="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fobj")}, 16},
									alSym("blk"),
								},
								[]any{
									alSym("=="),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("blk"), 64}},
										0,
									},
									0,
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									[]any{alSym("+"), alSym("fobj"), 8},
									[]any{alSym("val->i64"), alSym("res")},
								},
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("fobj")},
									16,
									[]any{alSym("if"), []any{alSym("=="), alSym("is_err"), 0}, 0, 2},
								},
								[]any{alSym("set!"), alSym("freed"), 1},
							},
						},
					},
					[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 32},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("flk")},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("freed"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_fut_weak_unreg", alSym("blk")},
							[]any{alSym("call-void"), "rt_w2p_fut_release_blk", alSym("blk")},
						},
					},
					[]any{alSym("ret"), alSym("res")},
				},
			},
		},
	}
}

// Part 19 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_b_force (1 routine).
// local
func xaAirRtW2pPoolPart19() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_force",
			[]any{[]any{alSym("fut"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("wasm32"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("fut")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
								[]any{
									alSym("!="),
									[]any{
										alSym("and"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
											0,
										},
										248,
									},
									176,
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_not_fut"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("st"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
										16,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("st"), 0},
								[]any{
									alSym("ret"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
										8,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("st"), 2},
								[]any{
									alSym("progn"),
									[]any{
										alSym("call-void"),
										"rt_fatal_str",
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
											8,
										},
									},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("th"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
											8,
										},
									},
									[]any{
										alSym("rv"),
										alSym("val"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
											[]any{alSym("call-clo"), alSym("th")},
											[]any{alSym("call"), "rt_w2p_wasm_call0", alSym("th")},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("fobj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("fut")}, 5}},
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
												[]any{alSym("u>="), alSym("fobj"), alSym("ns")},
												[]any{alSym("u<"), alSym("fobj"), alSym("ne")},
											},
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("os"), 0},
												[]any{alSym("u>="), alSym("fobj"), alSym("os")},
												[]any{alSym("u<"), alSym("fobj"), alSym("oe")},
											},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("call-void"),
												"rt_rem_slot",
												[]any{alSym("+"), alSym("fobj"), 8},
												[]any{alSym("val->i64"), alSym("rv")},
											},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fobj")}, 16, 0},
										},
									},
								},
								[]any{alSym("ret"), alSym("rv")},
							},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{alSym("call-void"), "rt_w2p_fut_drain_dead", []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("fut")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
								[]any{
									alSym("!="),
									[]any{
										alSym("and"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
											0,
										},
										248,
									},
									176,
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_not_fut"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("st"),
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
								[]any{alSym("=="), alSym("st"), 0},
								[]any{
									alSym("ret"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
										8,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("st"), 2},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("av"), alSym("ptr"), []any{alSym("alloca"), 8}}},
									[]any{
										alSym("store"),
										alSym("val"),
										alSym("av"),
										0,
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
											8,
										},
									},
									[]any{alSym("call-void"), "rt_b_error", 1, alSym("av")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("st"), 1},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("th"),
											alSym("val"),
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
												8,
											},
										},
										[]any{alSym("rv"), alSym("val"), []any{alSym("call"), "rt_call_clo_task", alSym("th"), 0, 0}},
										[]any{
											alSym("fobj0"),
											alSym("i64"),
											[]any{alSym("-"), []any{alSym("val->i64"), alSym("fut")}, 5},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("call"), "rt_w2p_fut_can_cache", alSym("fobj0"), 0}, 0},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("flk"), alSym("i64"), []any{alSym("sym-addr"), "rt_pool_fut_lock"}}},
											[]any{alSym("call-void"), "rt_spin_lock", alSym("flk")},
											[]any{alSym("call-void"), "rt_w2p_tc_lock_set", 32},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("fobj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("fut")}, 5}}},
												[]any{
													alSym("if"),
													[]any{
														alSym("=="),
														[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fobj")}, 16},
														1,
													},
													[]any{
														alSym("progn"),
														[]any{
															alSym("call-void"),
															"rt_rem_slot",
															[]any{alSym("+"), alSym("fobj"), 8},
															[]any{alSym("val->i64"), alSym("rv")},
														},
														[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fobj")}, 16, 0},
													},
												},
											},
											[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 32},
											[]any{alSym("call-void"), "rt_spin_unlock", alSym("flk")},
										},
									},
									[]any{alSym("ret"), alSym("rv")},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("blk"), alSym("i64"), alSym("st")},
									[]any{
										alSym("bst"),
										alSym("i64"),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("bst"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
											[]any{
												alSym("progn"),
												[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_sb_fut"}},
												[]any{alSym("ret"), []any{nil}},
											},
										},
										[]any{
											alSym("let-mv"),
											[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
											[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 0, 0, 1},
											[]any{
												alSym("if"),
												alSym("ok"),
												[]any{
													alSym("let"),
													[]any{
														[]any{alSym("saved_sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
														[]any{alSym("rv"), alSym("val"), []any{nil}},
													},
													[]any{
														alSym("xadd"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("blk"), 56}},
														0,
														1,
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("saved_sb"), 3},
														[]any{
															alSym("let*"),
															[]any{
																[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
																[]any{
																	alSym("prev_blk"),
																	alSym("i64"),
																	[]any{
																		alSym("load"),
																		alSym("i64"),
																		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69696}},
																		0,
																	},
																},
															},
															[]any{
																alSym("store"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), alSym("blk")},
																72,
																alSym("prev_blk"),
															},
															[]any{
																alSym("store"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69696}},
																0,
																alSym("blk"),
															},
															[]any{
																alSym("set!"),
																alSym("rv"),
																[]any{alSym("call"), "rt_w2p_exec_future_inline_try", alSym("blk"), alSym("prev_blk")},
															},
														},
														[]any{
															alSym("progn"),
															[]any{alSym("tc-store"), alSym("sandbox"), 0},
															[]any{alSym("set!"), alSym("rv"), []any{alSym("call"), "rt_pool_exec_future", alSym("blk")}},
															[]any{alSym("tc-store"), alSym("sandbox"), alSym("saved_sb")},
														},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("=="),
															[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 0},
															3,
														},
														[]any{
															alSym("let*"),
															[]any{
																[]any{
																	alSym("err_v"),
																	alSym("val"),
																	[]any{
																		alSym("call"),
																		"rt_w2p_pool_dec_out",
																		[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 40},
																		1,
																	},
																},
																[]any{
																	alSym("emsg"),
																	alSym("val"),
																	[]any{
																		alSym("if"),
																		[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("err_v")}, 7}, 2},
																		alSym("err_v"),
																		[]any{alSym("call"), "rt_b_format_sexp", alSym("err_v")},
																	},
																},
															},
															[]any{alSym("call"), "rt_w2p_fut_cache_and_free", alSym("fut"), alSym("emsg"), alSym("blk"), 1},
															[]any{
																alSym("let"),
																[]any{[]any{alSym("av"), alSym("ptr"), []any{alSym("alloca"), 8}}},
																[]any{alSym("store"), alSym("val"), alSym("av"), 0, alSym("emsg")},
																[]any{alSym("call-void"), "rt_b_error", 1, alSym("av")},
																[]any{alSym("ret"), []any{nil}},
															},
														},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("dv"),
																alSym("val"),
																[]any{
																	alSym("call"),
																	"rt_w2p_pool_dec_out",
																	[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 40},
																	1,
																},
															},
														},
														[]any{
															alSym("tailcall"),
															"rt_w2p_fut_cache_and_free",
															alSym("fut"),
															alSym("dv"),
															alSym("blk"),
															0,
														},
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
										alSym("set!"),
										alSym("bst"),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("=="), alSym("bst"), 2}, []any{alSym("=="), alSym("bst"), 3}},
										[]any{alSym("break")},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_sb_fut"}},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{alSym("sys-void"), alSym("futex"), alSym("blk"), 128, alSym("bst"), 0, 0, 0},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("enc"),
											alSym("i64"),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 40},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("bst"), 2},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("dv"), alSym("val"), []any{alSym("call"), "rt_w2p_pool_dec_out", alSym("enc"), 1}}},
											[]any{
												alSym("tailcall"),
												"rt_w2p_fut_cache_and_free",
												alSym("fut"),
												alSym("dv"),
												alSym("blk"),
												0,
											},
										},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("err_msg"),
												alSym("val"),
												[]any{alSym("call"), "rt_w2p_pool_dec_out", alSym("enc"), 1},
											},
											[]any{
												alSym("emsg"),
												alSym("val"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("err_msg")}, 7}, 2},
													alSym("err_msg"),
													[]any{alSym("call"), "rt_b_format_sexp", alSym("err_msg")},
												},
											},
										},
										[]any{alSym("call"), "rt_w2p_fut_cache_and_free", alSym("fut"), alSym("emsg"), alSym("blk"), 1},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("av"), alSym("ptr"), []any{alSym("alloca"), 8}}},
											[]any{alSym("store"), alSym("val"), alSym("av"), 0, alSym("emsg")},
											[]any{alSym("call-void"), "rt_b_error", 1, alSym("av")},
											[]any{alSym("ret"), []any{nil}},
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

// Part 20 of the work-steal pool routine bundle: wasm32 fresh-arena task helpers and unwind hooks (6 routines).
// local
func xaAirRtW2pPoolPart20() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_wasm_arena_save",
			[]any{[]any{alSym("sbuf"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("wasm32"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sbuf"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w2p_wasm_arena_unwind", 0},
							[]any{alSym("ret")},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{alSym("d"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}},
							[]any{
								alSym("cd"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("u>"), alSym("d"), 64}, 64, alSym("d")},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("sbuf")},
							0,
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70088}},
								0,
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sbuf")}, 8, alSym("cd")},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("sbuf")},
							16,
							[]any{alSym("tc-load"), alSym("arena-base")},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("sbuf")},
							24,
							[]any{
								alSym("+"),
								[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
								[]any{alSym("tc-load"), alSym("gc-major-cnt")},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("sbuf")},
							32,
							[]any{alSym("tc-load"), alSym("arena-epoch")},
						},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sbuf"), 40}},
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 63424}},
							[]any{alSym("shl"), alSym("cd"), 5},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("cd"), 1},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sbuf"), 2088}},
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 72192}},
								[]any{alSym("shl"), alSym("cd"), 3},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70088}},
							0,
							alSym("sbuf"),
						},
						[]any{alSym("tc-store"), alSym("arena-depth"), 0},
						[]any{alSym("tc-store"), alSym("arena-base"), 0},
						[]any{alSym("tc-store"), alSym("arena-epoch"), 0},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_wasm_arena_restore",
			[]any{[]any{alSym("sbuf"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("wasm32"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{
								alSym("prev"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sbuf")}, 0},
							},
							[]any{
								alSym("cd"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sbuf")}, 8},
							},
							[]any{
								alSym("abase"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sbuf")}, 16},
							},
							[]any{
								alSym("ep0"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sbuf")}, 24},
							},
							[]any{
								alSym("aep"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sbuf")}, 32},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70088}},
							0,
							alSym("prev"),
						},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 63424}},
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sbuf"), 40}},
							[]any{alSym("shl"), alSym("cd"), 5},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("cd"), 1},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 72192}},
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sbuf"), 2088}},
								[]any{alSym("shl"), alSym("cd"), 3},
							},
						},
						[]any{alSym("tc-store"), alSym("arena-depth"), alSym("cd")},
						[]any{alSym("tc-store"), alSym("arena-epoch"), alSym("aep")},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("cd"), 0},
							[]any{alSym("progn"), []any{alSym("tc-store"), alSym("arena-base"), 0}, []any{alSym("ret")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("+"),
									[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
									[]any{alSym("tc-load"), alSym("gc-major-cnt")},
								},
								alSym("ep0"),
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
									[]any{alSym("i"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("cd")},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 63424}, []any{alSym("shl"), alSym("i"), 5}},
										},
										0,
										alSym("ns"),
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
								[]any{alSym("tc-store"), alSym("arena-base"), alSym("ns")},
							},
							[]any{alSym("tc-store"), alSym("arena-base"), alSym("abase")},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("top"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), alSym("tc"), 63424},
										[]any{alSym("shl"), []any{alSym("-"), alSym("cd"), 1}, 5},
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("top")},
								16,
								[]any{
									alSym("or"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("top")}, 16},
									1,
								},
							},
						},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_wasm_arena_unwind",
			[]any{[]any{alSym("limit_ssp"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("wasm32"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{
								alSym("node"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70088}},
									0,
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("node"), 0},
								[]any{alSym("u<"), alSym("node"), alSym("limit_ssp")},
							},
							[]any{alSym("call-void"), "rt_w2p_wasm_arena_restore", alSym("node")},
							[]any{
								alSym("set!"),
								alSym("node"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70088}},
									0,
								},
							},
						},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_wasm_call0",
			[]any{[]any{alSym("th"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("wasm32"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 2600}}}},
						[]any{alSym("call-void"), "rt_w2p_wasm_arena_save", alSym("sbuf")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("res"), alSym("val"), []any{alSym("call-clo"), alSym("th")}}},
							[]any{alSym("call-void"), "rt_w2p_wasm_arena_restore", alSym("sbuf")},
							[]any{alSym("ret"), alSym("res")},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret"), []any{nil}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_wasm_call1",
			[]any{[]any{alSym("fn"), alSym("val")}, []any{alSym("a"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("wasm32"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 2600}}}},
						[]any{alSym("call-void"), "rt_w2p_wasm_arena_save", alSym("sbuf")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("res"), alSym("val"), []any{alSym("call-clo"), alSym("fn"), alSym("a")}}},
							[]any{alSym("call-void"), "rt_w2p_wasm_arena_restore", alSym("sbuf")},
							[]any{alSym("ret"), alSym("res")},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret"), []any{nil}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_wasm_call2",
			[]any{
				[]any{alSym("fn"), alSym("val")},
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("wasm32"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 2600}}}},
						[]any{alSym("call-void"), "rt_w2p_wasm_arena_save", alSym("sbuf")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("res"), alSym("val"), []any{alSym("call-clo"), alSym("fn"), alSym("a"), alSym("b")}}},
							[]any{alSym("call-void"), "rt_w2p_wasm_arena_restore", alSym("sbuf")},
							[]any{alSym("ret"), alSym("res")},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret"), []any{nil}}},
			},
		},
	}
}

// Returns Wave 2 Parallel work-stealing pool, pmap/pfold/par-run, and future routines.
func xaAirRtW2pPoolRoutines() any {
	return xaAirRtW2pConcat(
		[]any{
			xaAirRtW2pPoolPart01(),
			xaAirRtW2pPoolPart02(),
			xaAirRtW2pPoolPart03(),
			xaAirRtW2pPoolPart04(),
			xaAirRtW2pPoolPart05(),
			xaAirRtW2pPoolPart06(),
			xaAirRtW2pPoolPart07(),
			xaAirRtW2pPoolPart08(),
			xaAirRtW2pPoolPart09(),
			xaAirRtW2pPoolPart10(),
			xaAirRtW2pPoolPart11(),
			xaAirRtW2pPoolPart12(),
			xaAirRtW2pPoolPart13(),
			xaAirRtW2pPoolPart14(),
			[]any{xaAirRtW2pPoolEnsureInitForm()},
			xaAirRtW2pPoolPart15(),
			xaAirRtW2pPoolPart16(),
			xaAirRtW2pPoolPart16b(),
			[]any{xaAirRtW2pPfoldForm()},
			[]any{xaAirRtW2pParRunForm()},
			xaAirRtW2pPoolPart17(),
			xaAirRtW2pPoolPart18(),
			xaAirRtW2pPoolPart19(),
			xaAirRtW2pPoolPart20(),
		},
	)
}

