// [Alien pure view (go) | 21 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Tail-recursively reverse-prepend elements of rxs onto acc.
// local
func xaAcrParRevPrepend(rxs any, acc any) any {
	if (rxs == nil) {
		return acc
	} else {
		return xaAcrParRevPrepend(alTail(rxs), alCons(alHead(rxs), acc))
	}
}

// Tail-recursively fold a list of form groups into a single reversed accumulator.
// local
func xaAcrParConcatRev(groups any, acc any) any {
	if (groups == nil) {
		return acc
	} else {
		return xaAcrParConcatRev(alTail(groups), xaAcrParRevPrepend(alHead(groups), acc))
	}
}

// Flatten a list of Alien-S v2 form groups preserving declaration order.
// local
func xaAcrParConcat(groups any) any {
	return reverse(xaAcrParConcatRev(groups, nil))
}

// Emit forward normalized x86-64 .data IR for the 6 ACR parallel builtin closures.
func xaAcrParDataIr() any {
	return reverse(
		func() any {
			__th_1 := xaAsm(nil, align8())
			__th_2 := xaRtDataBclo("rt_acr_clo_future", "rt_acr_future", 1, __th_1)
			__th_3 := xaRtDataBclo("rt_acr_clo_force", "rt_acr_force", 1, __th_2)
			__th_4 := xaRtDataBclo("rt_acr_clo_pmap", "rt_acr_pmap", 2, __th_3)
			__th_5 := xaRtDataBclo("rt_acr_clo_pmap_vec", "rt_acr_pmap_vec", 2, __th_4)
			__th_6 := xaRtDataBclo("rt_acr_clo_pfold", "rt_acr_pfold", 4, __th_5)
			return xaRtDataBclo("rt_acr_clo_par_run", "rt_acr_par_run", 1, __th_6)
		}(),
	)
}

// Return the exact list of static .data labels defined by xa-acr-par-data-ir.
func xaAcrParDataLabels() any {
	return []any{
		"rt_acr_clo_future",
		"rt_acr_clo_force",
		"rt_acr_clo_pmap",
		"rt_acr_clo_pmap_vec",
		"rt_acr_clo_pfold",
		"rt_acr_clo_par_run",
	}
}

// Return the exact quad-label relocation targets referenced by xa-acr-par-data-ir.
func xaAcrParRelocTargets() any {
	return []any{
		"rt_acr_future",
		"rt_acr_force",
		"rt_acr_pmap",
		"rt_acr_pmap_vec",
		"rt_acr_pfold",
		"rt_acr_par_run",
	}
}

// Return Alien-S v2 static string data forms for ACR parallel error messages.
// local
func xaAcrParDataForms() any {
	return []any{
		[]any{alSym("data"), "acr_d_par_msg_not_fut", "string", "Expected future\n"},
		[]any{
			alSym("data"),
			"acr_d_par_msg_sb_fut",
			"string",
			"Cannot force pending future inside sandbox",
		},
		[]any{
			alSym("data"),
			"acr_d_par_msg_xfer_cell",
			"string",
			"Task value holds a mutable cell and cannot be transferred between threads\n",
		},
	}
}

// Provide green-worker startup without requiring the public actor capability.
// local
func xaAcrParSpawnRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_par_spawn_green",
			[]any{[]any{alSym("fn"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("fn_keep"), alSym("val"), alSym("fn")},
					[]any{alSym("lid"), alSym("i64"), []any{alSym("call"), "rt_w2p_alloc_local_id"}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<="), alSym("lid"), 0},
						[]any{alSym("u>="), alSym("lid"), 4294967295},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("max_l"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_max_live"}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), []any{alSym("call"), "rt_acr_live_take", 0, alSym("max_l")}, 0},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_desc_alloc"}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("act"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("xadd"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_live_actors"}},
									0,
									-1,
								},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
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
								[]any{alSym("widx"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("nw"), 1},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("s"),
											alSym("i64"),
											[]any{
												alSym("xadd"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_rr_seed"}},
												0,
												1,
											},
										},
										[]any{alSym("i1"), alSym("i64"), []any{alSym("urem"), alSym("s"), alSym("nw")}},
										[]any{
											alSym("h"),
											alSym("i64"),
											[]any{alSym("shr"), []any{alSym("*"), alSym("s"), 2654435761}, 16},
										},
										[]any{
											alSym("i2"),
											alSym("i64"),
											[]any{
												alSym("urem"),
												[]any{
													alSym("+"),
													[]any{alSym("+"), alSym("i1"), 1},
													[]any{alSym("urem"), alSym("h"), []any{alSym("-"), alSym("nw"), 1}},
												},
												alSym("nw"),
											},
										},
										[]any{
											alSym("l1"),
											alSym("i64"),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("warr"), []any{alSym("*"), alSym("i1"), 192}}},
												56,
											},
										},
										[]any{
											alSym("l2"),
											alSym("i64"),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("warr"), []any{alSym("*"), alSym("i2"), 192}}},
												56,
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("widx"),
										[]any{alSym("if"), []any{alSym("<="), alSym("l1"), alSym("l2")}, alSym("i1"), alSym("i2")},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("w"),
										alSym("i64"),
										[]any{alSym("+"), alSym("warr"), []any{alSym("*"), alSym("widx"), 192}},
									},
									[]any{
										alSym("stk_bytes"),
										alSym("i64"),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_stack_bytes"}},
											0,
										},
									},
									[]any{
										alSym("nur_bytes"),
										alSym("i64"),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nursery_bytes"}},
											0,
										},
									},
									[]any{
										alSym("slab"),
										alSym("i64"),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_enabled"}},
											0,
										},
									},
									[]any{alSym("stk"), alSym("i64"), 0},
									[]any{alSym("tc"), alSym("i64"), 0},
									[]any{alSym("ns0"), alSym("i64"), 0},
									[]any{alSym("rb0"), alSym("i64"), 0},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("slab"), 0},
										[]any{
											alSym(">"),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_pool_cap"}},
												0,
											},
											0,
										},
										[]any{
											alSym(">"),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 136},
											0,
										},
									},
									[]any{
										alSym("let-mv"),
										[]any{
											[]any{alSym("ptc"), alSym("i64")},
											[]any{alSym("psb"), alSym("i64")},
											[]any{alSym("pns"), alSym("i64")},
											[]any{alSym("prb"), alSym("i64")},
										},
										[]any{alSym("call"), "rt_acr_pool_pop", alSym("w"), alSym("stk_bytes")},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("ptc"), 0},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("tc"), alSym("ptc")},
												[]any{alSym("set!"), alSym("stk"), alSym("psb")},
												[]any{alSym("set!"), alSym("ns0"), alSym("pns")},
												[]any{alSym("set!"), alSym("rb0"), alSym("prb")},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tc"), 0},
									[]any{
										alSym("let-mv"),
										[]any{
											[]any{alSym("astk"), alSym("i64")},
											[]any{alSym("atc"), alSym("i64")},
											[]any{alSym("ans"), alSym("i64")},
											[]any{alSym("arb"), alSym("i64")},
										},
										[]any{alSym("call"), "rt_acr_alloc_actor_region"},
										[]any{alSym("set!"), alSym("stk"), alSym("astk")},
										[]any{alSym("set!"), alSym("tc"), alSym("atc")},
										[]any{alSym("set!"), alSym("ns0"), alSym("ans")},
										[]any{alSym("set!"), alSym("rb0"), alSym("arb")},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("stk"), 0},
											[]any{
												alSym("progn"),
												[]any{alSym("call-void"), "rt_acr_desc_release", alSym("act")},
												[]any{
													alSym("xadd"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_live_actors"}},
													0,
													-1,
												},
												[]any{alSym("ret"), 0},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("slab"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("ns0"), []any{alSym("+"), alSym("tc"), 123008}},
										[]any{alSym("set!"), alSym("rb0"), []any{alSym("+"), alSym("ns0"), alSym("nur_bytes")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("call"), "rt_acr_fn_needs_tc", alSym("fn_keep")}, 0},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("tc"), []any{alSym("call"), "rt_acr_tc_fresh"}},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("tc"), 0},
												[]any{
													alSym("progn"),
													[]any{
														alSym("call-void"),
														"rt_acr_free_actor_region",
														alSym("stk"),
														0,
														alSym("ns0"),
														alSym("rb0"),
														alSym("stk_bytes"),
													},
													[]any{alSym("call-void"), "rt_acr_desc_release", alSym("act")},
													[]any{
														alSym("xadd"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_live_actors"}},
														0,
														-1,
													},
													[]any{alSym("ret"), 0},
												},
											},
										},
									},
								},
								[]any{
									alSym("let-mv"),
									[]any{
										[]any{alSym("c_fn"), alSym("val")},
										[]any{alSym("cap_b"), alSym("i64")},
										[]any{alSym("cap_bump"), alSym("i64")},
										[]any{alSym("cap_e"), alSym("i64")},
									},
									[]any{alSym("call"), "rt_acr_copy_capture", alSym("fn_keep"), alSym("tc")},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("cap_b"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("tc"), 0},
												[]any{
													alSym("progn"),
													[]any{alSym("call-void"), "rt_w2p_sbin_release_all_tc", alSym("tc"), 1},
													[]any{alSym("call-void"), "rt_w1s_fut_weak_release_all", alSym("tc"), 0},
													[]any{alSym("call-void"), "rt_w2p_fut_drain_dead", alSym("tc")},
													[]any{alSym("call-void"), "rt_w1s_fut_weak_unmap_tab", alSym("tc")},
													[]any{
														alSym("if"),
														[]any{alSym("!="), alSym("slab"), 0},
														[]any{alSym("call-void"), "rt_acr_tc_put", alSym("tc")},
													},
												},
											},
											[]any{
												alSym("call-void"),
												"rt_acr_free_actor_region",
												alSym("stk"),
												alSym("tc"),
												alSym("ns0"),
												alSym("rb0"),
												alSym("stk_bytes"),
											},
											[]any{alSym("call-void"), "rt_acr_desc_release", alSym("act")},
											[]any{
												alSym("xadd"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_live_actors"}},
												0,
												-1,
											},
											[]any{alSym("ret"), []any{alSym("if"), []any{alSym("=="), alSym("cap_b"), -3}, 0, -2}},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("cap_b"), 0},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("tp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tc")}}},
											[]any{alSym("store"), alSym("i64"), alSym("tp"), 40, alSym("cap_b")},
											[]any{alSym("store"), alSym("i64"), alSym("tp"), 48, alSym("cap_e")},
											[]any{alSym("store"), alSym("i64"), alSym("tp"), 56, alSym("cap_bump")},
											[]any{alSym("store"), alSym("i64"), alSym("tp"), 64, 0},
											[]any{alSym("store"), alSym("i64"), alSym("tp"), 72, 0},
										},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("ap"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("act")}}},
										[]any{alSym("store"), alSym("i64"), alSym("ap"), 0, alSym("lid")},
										[]any{alSym("store"), alSym("i64"), alSym("ap"), 8, alSym("widx")},
										[]any{alSym("store"), alSym("i64"), alSym("ap"), 16, 0},
										[]any{alSym("store"), alSym("i64"), alSym("ap"), 32, alSym("tc")},
										[]any{alSym("store"), alSym("i64"), alSym("ap"), 40, alSym("stk")},
										[]any{alSym("store"), alSym("i64"), alSym("ap"), 48, alSym("stk_bytes")},
										[]any{alSym("store-rel"), alSym("i64"), alSym("ap"), 88, 1},
										[]any{alSym("store"), alSym("val"), alSym("ap"), 104, alSym("c_fn")},
										[]any{alSym("store"), alSym("i64"), alSym("ap"), 112, 0},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("slab"), 0},
											[]any{alSym("store"), alSym("i64"), alSym("ap"), 24, 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("srsp"),
														alSym("i64"),
														[]any{alSym("call"), "rt_acr_init_tc", alSym("act"), alSym("w"), alSym("ns0"), alSym("rb0")},
													},
												},
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 24, alSym("srsp")},
											},
										},
										[]any{alSym("call-void"), "rt_acr_tbl_insert", alSym("act")},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("wake_peer"), alSym("i64"), 0}, []any{alSym("need_wake"), alSym("i64"), 0}},
											[]any{alSym("call-void"), "rt_spin_lock", alSym("w")},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("w")},
												56,
												[]any{
													alSym("+"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 56},
													1,
												},
											},
											[]any{alSym("call-void"), "rt_acr_runq_push_locked", alSym("w"), alSym("act")},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 8},
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
												},
												[]any{alSym("set!"), alSym("wake_peer"), 1},
											},
											[]any{
												alSym("set!"),
												alSym("need_wake"),
												[]any{alSym("call"), "rt_acr_claim_worker_wake_ex", alSym("w")},
											},
											[]any{alSym("call-void"), "rt_spin_unlock", alSym("w")},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("need_wake"), 0},
												[]any{alSym("call-void"), "rt_acr_signal_worker", alSym("w"), alSym("need_wake")},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("!="), alSym("wake_peer"), 0},
													[]any{alSym("=="), alSym("need_wake"), 0},
												},
												[]any{alSym("call-void"), "rt_acr_wake_sleeping_peer", alSym("w")},
											},
										},
										[]any{alSym("ret"), 1},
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

// Collect future completion, ownership and result-caching helpers.
// local
func xaAcrParWorkerRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_par_fut_worker",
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
					[]any{alSym("thunk"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 40}},
					[]any{
						alSym("lo32"),
						alSym("i64"),
						[]any{
							alSym("shr"),
							[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("sp"), 48}},
							3,
						},
					},
					[]any{
						alSym("hi32"),
						alSym("i64"),
						[]any{
							alSym("shr"),
							[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("sp"), 56}},
							3,
						},
					},
					[]any{
						alSym("cell"),
						alSym("i64"),
						[]any{
							alSym("or"),
							[]any{alSym("and"), alSym("lo32"), 4294967295},
							[]any{alSym("shl"), alSym("hi32"), 32},
						},
					},
					[]any{alSym("res"), alSym("val"), []any{alSym("call-rt"), "rt_b_xa_try", alSym("thunk")}},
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
						alSym("let"),
						[]any{
							[]any{
								alSym("final_st"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("=="), alSym("is_err"), 0}, []any{alSym("!="), alSym("eok"), 0}},
									1,
									2,
								},
							},
							[]any{alSym("lk"), alSym("i64"), []any{alSym("+"), alSym("cell"), 8}},
							[]any{alSym("whead"), alSym("i64"), 0},
						},
						[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("cell")},
							40,
							alSym("enc"),
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("cell")},
							0,
							alSym("final_st"),
						},
						[]any{
							alSym("set!"),
							alSym("whead"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cell")}, 16},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cell")}, 16, 0},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("cur"), alSym("i64"), alSym("whead")}},
							[]any{
								alSym("while"),
								[]any{alSym("!="), alSym("cur"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("wact"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
										},
										[]any{
											alSym("nxt"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
										},
									},
									[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16, 1},
									[]any{alSym("call-void"), "rt_acr_wake_from_io", alSym("wact")},
									[]any{alSym("call-void"), "rt_acr_desc_release", alSym("wact")},
									[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
								},
							},
						},
						[]any{alSym("call-void"), "rt_w2p_fut_release_blk", alSym("cell")},
						[]any{alSym("ret"), []any{nil}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_par_owner_key",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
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
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("act"), 0},
						alSym("tc"),
						[]any{
							alSym("or"),
							[]any{
								alSym("shl"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 0},
								1,
							},
							1,
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_par_can_cache",
			[]any{[]any{alSym("fobj"), alSym("i64")}, []any{alSym("cell"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("cell"), 0},
						[]any{
							alSym("or"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cell")}, 24},
								[]any{alSym("call"), "rt_acr_par_owner_key"},
							},
							[]any{
								alSym("!="),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cell"), 64}},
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
			"rt_acr_par_cache_and_free",
			[]any{
				[]any{alSym("fut"), alSym("val")},
				[]any{alSym("res"), alSym("val")},
				[]any{alSym("cell"), alSym("i64")},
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
						[]any{alSym("call"), "rt_acr_par_can_cache", alSym("fobj0"), alSym("cell")},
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
									alSym("cell"),
								},
								[]any{
									alSym("=="),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cell"), 64}},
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
							[]any{alSym("call-void"), "rt_w1s_fut_weak_unreg", alSym("cell")},
							[]any{alSym("call-void"), "rt_w2p_fut_release_blk", alSym("cell")},
						},
					},
					[]any{alSym("ret"), alSym("res")},
				},
			},
		},
	}
}

// Collect the chunk entry and vector slicing helpers for parallel thunk execution.
// local
func xaAcrParChunkRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_par_run_chunk_entry",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("self"), alSym("val"), []any{alSym("clo-self")}},
					[]any{
						alSym("subv"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("self")}, 4}},
							40,
						},
					},
					[]any{
						alSym("cnt"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("subv")}, 5}},
							8,
						},
					},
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
								alSym("th"),
								alSym("val"),
								[]any{
									alSym("loadx"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("subv")}, 5}},
									alSym("i"),
									8,
									16,
								},
							},
							[]any{alSym("rv"), alSym("val"), []any{alSym("call-clo"), alSym("th")}},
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
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_par_slice_vec",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("lo"), alSym("i64")},
				[]any{alSym("hi"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cnt"), alSym("i64"), []any{alSym("-"), alSym("hi"), alSym("lo")}},
					[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("cnt")}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("cnt")},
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
									[]any{alSym("+"), alSym("lo"), alSym("i")},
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
								[]any{alSym("+"), 16, []any{alSym("*"), alSym("i"), 8}},
							},
							[]any{alSym("val->i64"), alSym("el")},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
	}
}

// Return the internal parallel worker and future support routines in manifest order.
// local
func xaAcrParHelperRoutines() any {
	return xaAppendFast(
		xaAcrParSpawnRoutines(),
		xaAppendFast(xaAcrParWorkerRoutines(), xaAcrParChunkRoutines()),
	)
}

// Collect the public future creation and force routines.
// local
func xaAcrParFutureAbi() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_future",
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
				alSym("call-void"),
				"rt_ext_bytes_prescan_no_host",
				[]any{alSym("val->i64"), alSym("thunk")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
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
			[]any{alSym("call-void"), "rt_acr_ensure_sched"},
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
					alSym("let"),
					[]any{[]any{alSym("cell"), alSym("i64"), []any{alSym("call"), "rt_w2p_msg_alloc", 0}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("cell"), 0},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("owner"), alSym("i64"), []any{alSym("call"), "rt_acr_par_owner_key"}},
							[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cell")}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, 0},
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 8, 0},
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 16, 0},
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 24, alSym("owner")},
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 32, 0},
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 40, 0},
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 48, 0},
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 56, 2},
						[]any{alSym("store"), alSym("i64"), alSym("cp"), 64, 0},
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
									alSym("cell"),
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("wreg"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("wclo"),
										alSym("val"),
										[]any{
											alSym("call"),
											"rt_alloc_clo",
											[]any{alSym("sym-addr"), "rt_acr_par_fut_worker"},
											0,
											3,
											[]any{nil},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wclo")}, 4}},
									48,
									[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("and"), alSym("cell"), 4294967295}, 3}},
								},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wclo")}, 4}},
									56,
									[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("shr"), alSym("cell"), 32}, 3}},
								},
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wclo")}, 4}, 40},
									[]any{alSym("val->i64"), alSym("thunk")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("sp_rc"),
											alSym("i64"),
											[]any{alSym("call"), "rt_acr_par_spawn_green", alSym("wclo")},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("sp_rc"), 1},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store-rel"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("fval")}, 5}},
												16,
												alSym("cell"),
											},
											[]any{alSym("ret"), alSym("fval")},
										},
									},
									[]any{alSym("call-void"), "rt_w1s_fut_weak_unreg", alSym("cell")},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("cell")},
										8,
										[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16384, 4096},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cell")}, 16, 0},
									[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("cell")},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("sp_rc"), -2},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_par_msg_xfer_cell"}},
											[]any{alSym("ret"), []any{nil}},
										},
									},
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("cell")},
									8,
									[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16384, 4096},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cell")}, 16, 0},
								[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("cell")},
							},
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
		[]any{
			alSym("routine"),
			"rt_acr_force",
			[]any{[]any{alSym("fut"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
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
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_par_msg_not_fut"}},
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
							[]any{
								[]any{
									alSym("emsg"),
									alSym("val"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
										8,
									},
								},
							},
							[]any{alSym("call-void"), "rt_fatal_str", alSym("emsg")},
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
								[]any{alSym("!="), []any{alSym("call"), "rt_acr_par_can_cache", alSym("fobj0"), 0}, 0},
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
							[]any{alSym("cell"), alSym("i64"), alSym("st")},
							[]any{
								alSym("cst"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cell")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("cst"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_par_msg_sb_fut"}},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
										[]any{alSym("wnode"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 24}}},
										[]any{alSym("lk"), alSym("i64"), []any{alSym("+"), alSym("cell"), 8}},
										[]any{alSym("enqueued"), alSym("i64"), 0},
									},
									[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
									[]any{
										alSym("set!"),
										alSym("cst"),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cell")}, 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("cst"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 216, 0},
											[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 208, 1},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wnode")}, 0, alSym("act")},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("wnode")},
												8,
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cell")}, 16},
											},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wnode")}, 16, 0},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cell")}, 16, alSym("wnode")},
											[]any{alSym("set!"), alSym("enqueued"), 1},
										},
									},
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("enqueued"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("while"),
												[]any{
													alSym("=="),
													[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wnode")}, 16},
													0,
												},
												[]any{alSym("call-void"), "rt_acr_park_wait_io", alSym("act")},
											},
											[]any{
												alSym("set!"),
												alSym("cst"),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cell")}, 0},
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
									alSym("enc"),
									alSym("i64"),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cell")}, 40},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("cst"), 1},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("dv"), alSym("val"), []any{alSym("call"), "rt_w2p_pool_dec_out", alSym("enc"), 1}}},
									[]any{
										alSym("tailcall"),
										"rt_acr_par_cache_and_free",
										alSym("fut"),
										alSym("dv"),
										alSym("cell"),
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
								[]any{alSym("call"), "rt_acr_par_cache_and_free", alSym("fut"), alSym("emsg"), alSym("cell"), 1},
								[]any{alSym("call-void"), "rt_fatal_str", alSym("emsg")},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
			},
		},
	}
}

// Collect the vector and list parallel mapping entry points.
// local
func xaAcrParMapAbi() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_pmap_vec",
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
				[]any{alSym("call-void"), "rt_ext_bytes_prescan_no_host", []any{alSym("val->i64"), alSym("fn")}},
				[]any{alSym("call-void"), "rt_ext_bytes_prescan_no_host", alSym("wv")},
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
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("<"), alSym("n"), 4},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("n")}},
								[]any{alSym("av"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", 1}},
								[]any{alSym("i"), alSym("i64"), 0},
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
					[]any{alSym("call-void"), "rt_acr_ensure_sched"},
					[]any{
						alSym("let*"),
						[]any{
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
							[]any{alSym("nc0"), alSym("i64"), []any{alSym("shl"), alSym("nw"), 2}},
							[]any{
								alSym("nc1"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("nc0"), 2},
									2,
									[]any{alSym("if"), []any{alSym(">"), alSym("nc0"), 256}, 256, alSym("nc0")},
								},
							},
							[]any{
								alSym("nchunks"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym(">"), alSym("nc1"), alSym("n")}, alSym("n"), alSym("nc1")},
							},
							[]any{
								alSym("cfuts"),
								alSym("val"),
								[]any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("nchunks")},
							},
							[]any{alSym("c"), alSym("i64"), 1},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("c"), alSym("nchunks")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("lo"),
										alSym("i64"),
										[]any{alSym("udiv"), []any{alSym("*"), alSym("c"), alSym("n")}, alSym("nchunks")},
									},
									[]any{
										alSym("hi"),
										alSym("i64"),
										[]any{
											alSym("udiv"),
											[]any{alSym("*"), []any{alSym("+"), alSym("c"), 1}, alSym("n")},
											alSym("nchunks"),
										},
									},
									[]any{
										alSym("subv"),
										alSym("val"),
										[]any{alSym("call"), "rt_acr_par_slice_vec", alSym("v"), alSym("lo"), alSym("hi")},
									},
									[]any{
										alSym("cclo"),
										alSym("val"),
										[]any{
											alSym("call"),
											"rt_alloc_clo",
											[]any{alSym("sym-addr"), "rt_w2p_pmap_chunk_entry"},
											0,
											4,
											[]any{nil},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cclo")}, 4}},
									56,
									[]any{alSym("fix-word"), 0},
								},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cclo")}, 4}},
									64,
									[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("-"), alSym("hi"), alSym("lo")}, 3}},
								},
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cclo")}, 4}, 40},
									[]any{alSym("val->i64"), alSym("fn")},
								},
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cclo")}, 4}, 48},
									[]any{alSym("val->i64"), alSym("subv")},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("f"), alSym("val"), []any{alSym("call"), "rt_acr_future", alSym("cclo")}}},
									[]any{
										alSym("call-void"),
										"rt_rem_slot",
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), alSym("cfuts")}, 5},
											[]any{alSym("+"), 16, []any{alSym("*"), alSym("c"), 8}},
										},
										[]any{alSym("val->i64"), alSym("f")},
									},
								},
							},
							[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("hi0"), alSym("i64"), []any{alSym("udiv"), alSym("n"), alSym("nchunks")}},
								[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("n")}},
								[]any{alSym("av"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", 1}},
								[]any{alSym("i"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("hi0")},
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
							[]any{
								alSym("let"),
								[]any{[]any{alSym("wp"), alSym("i64"), alSym("hi0")}, []any{alSym("ci"), alSym("i64"), 1}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("ci"), alSym("nchunks")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("f"),
												alSym("val"),
												[]any{
													alSym("loadx"),
													alSym("val"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cfuts")}, 5}},
													alSym("ci"),
													8,
													16,
												},
											},
											[]any{alSym("subres"), alSym("val"), []any{alSym("call"), "rt_acr_force", alSym("f")}},
											[]any{
												alSym("sn"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("subres")}, 5}},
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
															[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("subres")}, 5}},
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
														[]any{alSym("+"), 16, []any{alSym("*"), alSym("wp"), 8}},
													},
													[]any{alSym("val->i64"), alSym("el")},
												},
											},
											[]any{alSym("set!"), alSym("wp"), []any{alSym("+"), alSym("wp"), 1}},
											[]any{alSym("set!"), alSym("si"), []any{alSym("+"), alSym("si"), 1}},
										},
									},
									[]any{alSym("set!"), alSym("ci"), []any{alSym("+"), alSym("ci"), 1}},
								},
							},
							[]any{alSym("ret"), alSym("out")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_pmap",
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
			[]any{alSym("call-void"), "rt_ext_bytes_prescan_no_host", []any{alSym("val->i64"), alSym("fn")}},
			[]any{alSym("call-void"), "rt_ext_bytes_prescan_no_host", []any{alSym("val->i64"), alSym("xs")}},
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
					alSym("if"),
					[]any{alSym("<"), alSym("cnt"), 4},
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
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("v"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("cnt")}},
						[]any{alSym("c2"), alSym("val"), alSym("xs")},
						[]any{alSym("i"), alSym("i64"), 0},
					},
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
								alSym("call-void"),
								"rt_rem_slot",
								[]any{
									alSym("+"),
									[]any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5},
									[]any{alSym("+"), 16, []any{alSym("*"), alSym("i"), 8}},
								},
								[]any{alSym("val->i64"), alSym("hd")},
							},
							[]any{alSym("set!"), alSym("c2"), alSym("tl")},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rv"),
								alSym("val"),
								[]any{alSym("call"), "rt_acr_pmap_vec", alSym("fn"), alSym("v")},
							},
							[]any{alSym("acc"), alSym("val"), []any{nil}},
							[]any{alSym("k"), alSym("i64"), []any{alSym("-"), alSym("cnt"), 1}},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">="), alSym("k"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("el"),
										alSym("val"),
										[]any{
											alSym("loadx"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("rv")}, 5}},
											alSym("k"),
											8,
											16,
										},
									},
								},
								[]any{alSym("set!"), alSym("acc"), []any{alSym("call"), "rt_b_cons", alSym("el"), alSym("acc")}},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("acc")},
					},
				},
			},
		},
	}
}

// Provide the parallel map-reduce entry point.
// local
func xaAcrParFoldAbi() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_pfold",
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
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("xs")}, 7},
				[]any{alSym("ret"), alSym("init")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("is_list"), alSym("i64"), 0},
					[]any{alSym("sub"), alSym("i64"), 0},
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
							alSym("progn"),
							[]any{
								alSym("set!"),
								alSym("sub"),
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
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("<"), alSym("n"), 64},
					},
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
				},
				[]any{alSym("call-void"), "rt_acr_ensure_sched"},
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
										alSym("call-void"),
										"rt_rem_slot",
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5},
											[]any{alSym("+"), 16, []any{alSym("*"), alSym("i"), 8}},
										},
										[]any{alSym("val->i64"), alSym("hd")},
									},
									[]any{alSym("set!"), alSym("c2"), alSym("tl")},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{alSym("set!"), alSym("coll"), alSym("v")},
							[]any{alSym("set!"), alSym("sub"), 104},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_acr_pfold_par",
						alSym("map_fn"),
						alSym("combine"),
						alSym("init"),
						alSym("coll"),
						alSym("n"),
						alSym("sub"),
					},
				},
			},
		},
	}
}

// Provide the chunk-group distribution of a large pfold.
// local
func xaAcrParFoldPar() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_pfold_par",
			[]any{
				[]any{alSym("map_fn"), alSym("val")},
				[]any{alSym("combine"), alSym("val")},
				[]any{alSym("init"), alSym("val")},
				[]any{alSym("coll"), alSym("val")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("sub"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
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
					[]any{alSym("max_g0"), alSym("i64"), []any{alSym("shl"), alSym("nw"), 2}},
					[]any{
						alSym("max_g"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("max_g0"), 2},
							2,
							[]any{alSym("if"), []any{alSym(">"), alSym("max_g0"), 256}, 256, alSym("max_g0")},
						},
					},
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
					[]any{
						alSym("ngroups"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("nchunks"), alSym("max_g")},
							alSym("max_g"),
							alSym("nchunks"),
						},
					},
					[]any{
						alSym("gfuts"),
						alSym("val"),
						[]any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("ngroups")},
					},
					[]any{alSym("g"), alSym("i64"), 1},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("g"), alSym("ngroups")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("c_lo"),
								alSym("i64"),
								[]any{alSym("udiv"), []any{alSym("*"), alSym("g"), alSym("nchunks")}, alSym("ngroups")},
							},
							[]any{
								alSym("c_hi"),
								alSym("i64"),
								[]any{
									alSym("udiv"),
									[]any{alSym("*"), []any{alSym("+"), alSym("g"), 1}, alSym("nchunks")},
									alSym("ngroups"),
								},
							},
							[]any{
								alSym("e_lo"),
								alSym("i64"),
								[]any{alSym("udiv"), []any{alSym("*"), alSym("c_lo"), alSym("n")}, alSym("nchunks")},
							},
							[]any{alSym("g_coll"), alSym("val"), alSym("coll")},
							[]any{alSym("base"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 104},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("g_coll"),
									[]any{
										alSym("call"),
										"rt_acr_par_slice_vec",
										alSym("coll"),
										alSym("e_lo"),
										[]any{alSym("udiv"), []any{alSym("*"), alSym("c_hi"), alSym("n")}, alSym("nchunks")},
									},
								},
								[]any{alSym("set!"), alSym("base"), alSym("e_lo")},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("gclo"),
									alSym("val"),
									[]any{
										alSym("call"),
										"rt_alloc_clo",
										[]any{alSym("sym-addr"), "rt_acr_pfold_group_entry"},
										0,
										9,
										[]any{nil},
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("gclo")}, 4}},
								72,
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("c_lo"), 3}},
							},
							[]any{
								alSym("store"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("gclo")}, 4}},
								80,
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("c_hi"), 3}},
							},
							[]any{
								alSym("store"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("gclo")}, 4}},
								88,
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}},
							},
							[]any{
								alSym("store"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("gclo")}, 4}},
								96,
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("nchunks"), 3}},
							},
							[]any{
								alSym("store"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("gclo")}, 4}},
								104,
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("base"), 3}},
							},
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("gclo")}, 4}, 40},
								[]any{alSym("val->i64"), alSym("map_fn")},
							},
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("gclo")}, 4}, 48},
								[]any{alSym("val->i64"), alSym("combine")},
							},
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("gclo")}, 4}, 56},
								[]any{alSym("val->i64"), alSym("init")},
							},
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("gclo")}, 4}, 64},
								[]any{alSym("val->i64"), alSym("g_coll")},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("f"), alSym("val"), []any{alSym("call"), "rt_acr_future", alSym("gclo")}}},
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									[]any{
										alSym("+"),
										[]any{alSym("-"), []any{alSym("val->i64"), alSym("gfuts")}, 5},
										[]any{alSym("+"), 16, []any{alSym("*"), alSym("g"), 8}},
									},
									[]any{alSym("val->i64"), alSym("f")},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("g"), []any{alSym("+"), alSym("g"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("acc"), alSym("val"), alSym("init")},
						[]any{alSym("av2"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", 2}},
						[]any{alSym("c"), alSym("i64"), 0},
						[]any{alSym("c0_hi"), alSym("i64"), []any{alSym("udiv"), alSym("nchunks"), alSym("ngroups")}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("c"), alSym("c0_hi")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("r"),
									alSym("val"),
									[]any{
										alSym("call"),
										"rt_acr_pfold_chunk_inline",
										alSym("map_fn"),
										alSym("combine"),
										alSym("init"),
										alSym("coll"),
										alSym("sub"),
										[]any{alSym("udiv"), []any{alSym("*"), alSym("c"), alSym("n")}, alSym("nchunks")},
										[]any{
											alSym("udiv"),
											[]any{alSym("*"), []any{alSym("+"), alSym("c"), 1}, alSym("n")},
											alSym("nchunks"),
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("c"), 0},
								[]any{alSym("set!"), alSym("acc"), alSym("r")},
								[]any{
									alSym("progn"),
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
										[]any{alSym("val->i64"), alSym("r")},
									},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{alSym("call"), "rt_call_clo_task_vec", alSym("combine"), alSym("av2")},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("gi"), alSym("i64"), 1}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("gi"), alSym("ngroups")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("rv"),
										alSym("val"),
										[]any{
											alSym("call"),
											"rt_acr_force",
											[]any{
												alSym("loadx"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("gfuts")}, 5}},
												alSym("gi"),
												8,
												16,
											},
										},
									},
									[]any{
										alSym("k"),
										alSym("i64"),
										[]any{
											alSym("sar"),
											[]any{
												alSym("val->i64"),
												[]any{
													alSym("load"),
													alSym("val"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("rv")}, 5}},
													16,
												},
											},
											3,
										},
									},
									[]any{
										alSym("m"),
										alSym("i64"),
										[]any{
											alSym("-"),
											[]any{
												alSym("udiv"),
												[]any{alSym("*"), []any{alSym("+"), alSym("gi"), 1}, alSym("nchunks")},
												alSym("ngroups"),
											},
											[]any{alSym("udiv"), []any{alSym("*"), alSym("gi"), alSym("nchunks")}, alSym("ngroups")},
										},
									},
									[]any{alSym("j"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), alSym("k")},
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
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("rv")}, 5}},
												[]any{alSym("+"), alSym("j"), 2},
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
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("k"), alSym("m")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("err"),
												alSym("val"),
												[]any{
													alSym("load"),
													alSym("val"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("rv")}, 5}},
													24,
												},
											},
											[]any{
												alSym("emsg"),
												alSym("val"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("err")}, 7}, 2},
													alSym("err"),
													[]any{alSym("call"), "rt_b_format_sexp", alSym("err")},
												},
											},
										},
										[]any{alSym("call-void"), "rt_fatal_str", alSym("emsg")},
										[]any{alSym("ret"), []any{nil}},
									},
								},
							},
							[]any{alSym("set!"), alSym("gi"), []any{alSym("+"), alSym("gi"), 1}},
						},
					},
					[]any{alSym("ret"), alSym("acc")},
				},
			},
		},
	}
}

// Provide the per-chunk folds of a large pfold.
// local
func xaAcrParFoldChunks() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_pfold_group_entry",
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
					[]any{alSym("init"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 56}},
					[]any{alSym("coll"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 64}},
					[]any{
						alSym("c_lo"),
						alSym("i64"),
						[]any{
							alSym("sar"),
							[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("sp"), 72}},
							3,
						},
					},
					[]any{
						alSym("c_hi"),
						alSym("i64"),
						[]any{
							alSym("sar"),
							[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("sp"), 80}},
							3,
						},
					},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("sar"),
							[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("sp"), 88}},
							3,
						},
					},
					[]any{
						alSym("nchunks"),
						alSym("i64"),
						[]any{
							alSym("sar"),
							[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("sp"), 96}},
							3,
						},
					},
					[]any{
						alSym("base"),
						alSym("i64"),
						[]any{
							alSym("sar"),
							[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("sp"), 104}},
							3,
						},
					},
					[]any{
						alSym("out"),
						alSym("val"),
						[]any{
							alSym("call"),
							"rt_w2p_alloc_vec_nil",
							[]any{alSym("+"), []any{alSym("-"), alSym("c_hi"), alSym("c_lo")}, 2},
						},
					},
					[]any{alSym("c"), alSym("i64"), alSym("c_lo")},
					[]any{alSym("k"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("c"), alSym("c_hi")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cclo"),
								alSym("val"),
								[]any{
									alSym("call"),
									"rt_alloc_clo",
									[]any{alSym("sym-addr"), "rt_w2p_pfold_chunk_entry"},
									0,
									6,
									[]any{nil},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cclo")}, 4}},
							72,
							[]any{
								alSym("fix-word"),
								[]any{
									alSym("shl"),
									[]any{
										alSym("-"),
										[]any{alSym("udiv"), []any{alSym("*"), alSym("c"), alSym("n")}, alSym("nchunks")},
										alSym("base"),
									},
									3,
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cclo")}, 4}},
							80,
							[]any{
								alSym("fix-word"),
								[]any{
									alSym("shl"),
									[]any{
										alSym("-"),
										[]any{
											alSym("udiv"),
											[]any{alSym("*"), []any{alSym("+"), alSym("c"), 1}, alSym("n")},
											alSym("nchunks"),
										},
										alSym("base"),
									},
									3,
								},
							},
						},
						[]any{
							alSym("call-void"),
							"rt_rem_slot",
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cclo")}, 4}, 40},
							[]any{alSym("val->i64"), alSym("map_fn")},
						},
						[]any{
							alSym("call-void"),
							"rt_rem_slot",
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cclo")}, 4}, 48},
							[]any{alSym("val->i64"), alSym("comb")},
						},
						[]any{
							alSym("call-void"),
							"rt_rem_slot",
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cclo")}, 4}, 56},
							[]any{alSym("val->i64"), alSym("init")},
						},
						[]any{
							alSym("call-void"),
							"rt_rem_slot",
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cclo")}, 4}, 64},
							[]any{alSym("val->i64"), alSym("coll")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("res"), alSym("val"), []any{alSym("call-rt"), "rt_b_xa_try", alSym("cclo")}},
								[]any{
									alSym("tag"),
									alSym("val"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("res")}, 5}},
										16,
									},
								},
								[]any{
									alSym("payload"),
									alSym("val"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("res")}, 5}},
										24,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("call"), "rt_w2p_is_ok_sym", alSym("tag")}, 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("call-void"),
										"rt_rem_slot",
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5}, 24},
										[]any{alSym("val->i64"), alSym("payload")},
									},
									[]any{alSym("set!"), alSym("c"), alSym("c_hi")},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("call-void"),
										"rt_rem_slot",
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5},
											[]any{alSym("+"), 32, []any{alSym("*"), alSym("k"), 8}},
										},
										[]any{alSym("val->i64"), alSym("payload")},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
									[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
								},
							},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5}},
					16,
					[]any{alSym("fix-word"), []any{alSym("shl"), alSym("k"), 3}},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_pfold_chunk_inline",
			[]any{
				[]any{alSym("map_fn"), alSym("val")},
				[]any{alSym("combine"), alSym("val")},
				[]any{alSym("init"), alSym("val")},
				[]any{alSym("coll"), alSym("val")},
				[]any{alSym("sub"), alSym("i64")},
				[]any{alSym("lo"), alSym("i64")},
				[]any{alSym("hi"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("acc"), alSym("val"), alSym("init")},
					[]any{alSym("av1"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", 1}},
					[]any{alSym("av2"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", 2}},
					[]any{alSym("i"), alSym("i64"), alSym("lo")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("hi")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("el"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sub"), 104},
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("coll")}, 5}},
										alSym("i"),
										8,
										16,
									},
									[]any{alSym("call"), "rt_w2p_coll_elem", alSym("coll"), alSym("i")},
								},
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
								[]any{alSym("val->i64"), alSym("acc")},
							},
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("av2")}, 5}, 24},
								[]any{alSym("val->i64"), alSym("mv")},
							},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{alSym("call"), "rt_call_clo_task_vec", alSym("combine"), alSym("av2")},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), alSym("acc")},
			},
		},
	}
}

// Provide the parallel thunk-vector entry point.
// local
func xaAcrParRunAbi() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_par_run",
			[]any{[]any{alSym("thunks"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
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
				[]any{alSym("call-void"), "rt_ext_bytes_prescan_no_host", alSym("wt")},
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
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("=="), alSym("n"), 1},
						},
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
					},
					[]any{alSym("call-void"), "rt_acr_ensure_sched"},
					[]any{
						alSym("let*"),
						[]any{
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
							[]any{alSym("max_dir0"), alSym("i64"), []any{alSym("shl"), alSym("nw"), 2}},
							[]any{
								alSym("max_dir"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("max_dir0"), 16},
									16,
									[]any{alSym("if"), []any{alSym(">"), alSym("max_dir0"), 256}, 256, alSym("max_dir0")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("n"), alSym("max_dir")},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("n")}},
									[]any{alSym("k"), alSym("i64"), 1},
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
											[]any{alSym("f"), alSym("val"), []any{alSym("call"), "rt_acr_future", alSym("th")}},
										},
										[]any{
											alSym("call-void"),
											"rt_rem_slot",
											[]any{
												alSym("+"),
												[]any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5},
												[]any{alSym("+"), 16, []any{alSym("*"), alSym("k"), 8}},
											},
											[]any{alSym("val->i64"), alSym("f")},
										},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("th0"),
											alSym("val"),
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("thunks")}, 5}},
												16,
											},
										},
										[]any{alSym("r0"), alSym("val"), []any{alSym("call"), "rt_call_clo_task", alSym("th0"), 0, 0}},
									},
									[]any{
										alSym("call-void"),
										"rt_rem_slot",
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5}, 16},
										[]any{alSym("val->i64"), alSym("r0")},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("m"), alSym("i64"), 1}},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("m"), alSym("n")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("f"),
													alSym("val"),
													[]any{
														alSym("loadx"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5}},
														alSym("m"),
														8,
														16,
													},
												},
												[]any{alSym("rm"), alSym("val"), []any{alSym("call"), "rt_acr_force", alSym("f")}},
											},
											[]any{
												alSym("call-void"),
												"rt_rem_slot",
												[]any{
													alSym("+"),
													[]any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5},
													[]any{alSym("+"), 16, []any{alSym("*"), alSym("m"), 8}},
												},
												[]any{alSym("val->i64"), alSym("rm")},
											},
										},
										[]any{alSym("set!"), alSym("m"), []any{alSym("+"), alSym("m"), 1}},
									},
								},
								[]any{alSym("ret"), alSym("out")},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("nchunks"), alSym("i64"), alSym("max_dir")},
								[]any{
									alSym("cfuts"),
									alSym("val"),
									[]any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("nchunks")},
								},
								[]any{alSym("c"), alSym("i64"), 1},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("c"), alSym("nchunks")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("lo"),
											alSym("i64"),
											[]any{alSym("udiv"), []any{alSym("*"), alSym("c"), alSym("n")}, alSym("nchunks")},
										},
										[]any{
											alSym("hi"),
											alSym("i64"),
											[]any{
												alSym("udiv"),
												[]any{alSym("*"), []any{alSym("+"), alSym("c"), 1}, alSym("n")},
												alSym("nchunks"),
											},
										},
										[]any{
											alSym("subv"),
											alSym("val"),
											[]any{alSym("call"), "rt_acr_par_slice_vec", alSym("thunks"), alSym("lo"), alSym("hi")},
										},
										[]any{
											alSym("cclo"),
											alSym("val"),
											[]any{
												alSym("call"),
												"rt_alloc_clo",
												[]any{alSym("sym-addr"), "rt_acr_par_run_chunk_entry"},
												0,
												1,
												[]any{nil},
											},
										},
									},
									[]any{
										alSym("call-void"),
										"rt_rem_slot",
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cclo")}, 4}, 40},
										[]any{alSym("val->i64"), alSym("subv")},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("f"), alSym("val"), []any{alSym("call"), "rt_acr_future", alSym("cclo")}}},
										[]any{
											alSym("call-void"),
											"rt_rem_slot",
											[]any{
												alSym("+"),
												[]any{alSym("-"), []any{alSym("val->i64"), alSym("cfuts")}, 5},
												[]any{alSym("+"), 16, []any{alSym("*"), alSym("c"), 8}},
											},
											[]any{alSym("val->i64"), alSym("f")},
										},
									},
								},
								[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("hi0"), alSym("i64"), []any{alSym("udiv"), alSym("n"), alSym("nchunks")}},
									[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("n")}},
									[]any{alSym("k"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("hi0")},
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
								[]any{
									alSym("let"),
									[]any{[]any{alSym("wp"), alSym("i64"), alSym("hi0")}, []any{alSym("ci"), alSym("i64"), 1}},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("ci"), alSym("nchunks")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("f"),
													alSym("val"),
													[]any{
														alSym("loadx"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cfuts")}, 5}},
														alSym("ci"),
														8,
														16,
													},
												},
												[]any{alSym("subres"), alSym("val"), []any{alSym("call"), "rt_acr_force", alSym("f")}},
												[]any{
													alSym("sn"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("subres")}, 5}},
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
																[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("subres")}, 5}},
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
															[]any{alSym("+"), 16, []any{alSym("*"), alSym("wp"), 8}},
														},
														[]any{alSym("val->i64"), alSym("el")},
													},
												},
												[]any{alSym("set!"), alSym("wp"), []any{alSym("+"), alSym("wp"), 1}},
												[]any{alSym("set!"), alSym("si"), []any{alSym("+"), alSym("si"), 1}},
											},
										},
										[]any{alSym("set!"), alSym("ci"), []any{alSym("+"), alSym("ci"), 1}},
									},
								},
								[]any{alSym("ret"), alSym("out")},
							},
						},
					},
				},
			},
		},
	}
}

// Return the public structured-parallelism ABI routines in manifest order.
// local
func xaAcrParAbiRoutines() any {
	return xaAppendFast(
		xaAcrParFutureAbi(),
		xaAppendFast(
			xaAcrParMapAbi(),
			xaAppendFast(
				xaAcrParFoldAbi(),
				xaAppendFast(xaAcrParFoldPar(), xaAppendFast(xaAcrParFoldChunks(), xaAcrParRunAbi())),
			),
		),
	)
}

// Return the complete list of trusted Alien-S v2 forms for the ACR structured parallelism module.
func xaAcrParForms() any {
	return xaAcrParConcat([]any{xaAcrParDataForms(), xaAcrParHelperRoutines(), xaAcrParAbiRoutines()})
}

// Return the exact signature allowlist matching every (routine ...) in xa-acr-par-forms.
func xaAcrParExpectedSigs() any {
	return []any{
		[]any{"rt_acr_par_spawn_green", []any{"val"}, []any{"i64"}},
		[]any{"rt_acr_par_fut_worker", nil, []any{"val"}},
		[]any{"rt_acr_par_owner_key", nil, []any{"i64"}},
		[]any{"rt_acr_par_can_cache", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_par_cache_and_free", []any{"val", "val", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_par_run_chunk_entry", nil, []any{"val"}},
		[]any{"rt_acr_par_slice_vec", []any{"val", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_future", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_force", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_pmap_vec", []any{"val", "val"}, []any{"val"}},
		[]any{"rt_acr_pmap", []any{"val", "val"}, []any{"val"}},
		[]any{"rt_acr_pfold", []any{"val", "val", "val", "val"}, []any{"val"}},
		[]any{"rt_acr_pfold_par", []any{"val", "val", "val", "val", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_pfold_group_entry", nil, []any{"val"}},
		[]any{
			"rt_acr_pfold_chunk_inline",
			[]any{"val", "val", "val", "val", "i64", "i64", "i64"},
			[]any{"val"},
		},
		[]any{"rt_acr_par_run", []any{"val"}, []any{"val"}},
	}
}

// Extend fn-lbl-map with first-class ACR parallel builtin closure mappings.
func xaAcrParBcloFnLbls(fnLblMap any) any {
	__th_1 := fnLblMap
	__th_2 := xaSbPut("__acr_b_future", []any{"rt_acr_future", "rt_acr_clo_future", 1}, __th_1)
	__th_3 := xaSbPut("__acr_b_force", []any{"rt_acr_force", "rt_acr_clo_force", 1}, __th_2)
	__th_4 := xaSbPut("__acr_b_pmap", []any{"rt_acr_pmap", "rt_acr_clo_pmap", 2}, __th_3)
	__th_5 := xaSbPut("__acr_b_pmap_vec", []any{"rt_acr_pmap_vec", "rt_acr_clo_pmap_vec", 2}, __th_4)
	__th_6 := xaSbPut("__acr_b_pfold", []any{"rt_acr_pfold", "rt_acr_clo_pfold", 4}, __th_5)
	return xaSbPut("__acr_b_par_run", []any{"rt_acr_par_run", "rt_acr_clo_par_run", 1}, __th_6)
}

