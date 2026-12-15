// [Alien pure view (go) | 32 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alList(xs ...any) []any { return xs }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }

// Return static AIR (data ...) forms for supervision exit symbols and error diagnostics.
func xaAcrLinksDataForms() any {
	return []any{
		[]any{alSym("data"), "acr_d_sym_exit", "string", "exit"},
		[]any{alSym("data"), "acr_d_sym_kill", "string", "kill"},
		[]any{alSym("data"), "acr_d_msg_noproc", "string", "link: target process does not exist\n"},
		[]any{alSym("data"), "acr_d_msg_killed", "string", "actor exited by signal\n"},
	}
}

// Collect the locked link-list operations that manage peer pins and in-flight nodes.
// local
func xaAcrLinksLinkNodes() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_otp_link_has_locked",
			[]any{[]any{alSym("act"), alSym("i64")}, []any{alSym("peer"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("cur"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 176},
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
							alSym("peer"),
						},
						[]any{alSym("ret"), 1},
					},
					[]any{
						alSym("set!"),
						alSym("cur"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_otp_link_remove_locked",
			[]any{[]any{alSym("act"), alSym("i64")}, []any{alSym("peer"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("cur"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 176},
					},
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
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								alSym("peer"),
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("prev"), 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 176, alSym("nxt")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 8, alSym("nxt")},
								},
								[]any{alSym("call-void"), "rt_w2p_mon_free", alSym("cur")},
								[]any{alSym("call-void"), "rt_acr_desc_release", alSym("peer")},
								[]any{alSym("ret"), 1},
							},
						},
						[]any{alSym("set!"), alSym("prev"), alSym("cur")},
						[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_otp_link_remove_lid_locked",
			[]any{[]any{alSym("act"), alSym("i64")}, []any{alSym("lid"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("cur"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 176},
					},
					[]any{alSym("prev"), alSym("i64"), 0},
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
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
							},
							[]any{
								alSym("praw"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
							[]any{alSym("peer"), alSym("i64"), []any{alSym("and"), alSym("praw"), -2}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("peer"), 0},
								[]any{
									alSym("=="),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 0},
										4294967295,
									},
									alSym("lid"),
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("praw"), 1}, 0},
									[]any{alSym("ret"), 2},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("prev"), 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 176, alSym("nxt")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 8, alSym("nxt")},
								},
								[]any{alSym("call-void"), "rt_w2p_mon_free", alSym("cur")},
								[]any{alSym("call-void"), "rt_acr_desc_release", alSym("peer")},
								[]any{alSym("ret"), 1},
							},
						},
						[]any{alSym("set!"), alSym("prev"), alSym("cur")},
						[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_otp_link_mark_locked",
			[]any{[]any{alSym("act"), alSym("i64")}, []any{alSym("peer"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("cur"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 176},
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
							alSym("peer"),
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("cur")},
								0,
								[]any{alSym("or"), alSym("peer"), 1},
							},
							[]any{alSym("ret"), 1},
						},
					},
					[]any{
						alSym("set!"),
						alSym("cur"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_otp_link_unmark_locked",
			[]any{[]any{alSym("act"), alSym("i64")}, []any{alSym("peer"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("cur"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 176},
					},
					[]any{alSym("prev"), alSym("i64"), 0},
					[]any{alSym("tag"), alSym("i64"), []any{alSym("or"), alSym("peer"), 1}},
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
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								alSym("tag"),
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("prev"), 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 176, alSym("nxt")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 8, alSym("nxt")},
								},
								[]any{alSym("call-void"), "rt_w2p_mon_free", alSym("cur")},
								[]any{alSym("call-void"), "rt_acr_desc_release", alSym("peer")},
								[]any{alSym("ret"), 1},
							},
						},
						[]any{alSym("set!"), alSym("prev"), alSym("cur")},
						[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
	}
}

// Collect helpers to force a local exit or deliver a detached exit message.
// local
func xaAcrLinksExitDelivery() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_otp_force_exit",
			[]any{[]any{alSym("target"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("widx"),
						alSym("i64"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 8},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("widx"), 0}, []any{alSym("ret")}},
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
					[]any{alSym("if"), []any{alSym("=="), alSym("warr"), 0}, []any{alSym("ret")}},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("mlk"), alSym("i64"), []any{alSym("+"), alSym("target"), 64}},
							[]any{alSym("w"), alSym("i64"), 0},
							[]any{alSym("need_wake"), alSym("i64"), 0},
							[]any{alSym("pushed"), alSym("i64"), 0},
							[]any{alSym("marked"), alSym("i64"), 0},
						},
						[]any{alSym("call-void"), "rt_spin_lock", alSym("mlk")},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 88},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 192, 2},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("tc"),
											alSym("i64"),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 32},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("tc"), 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("job"),
													alSym("i64"),
													[]any{
														alSym("load-acq"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122984}},
														0,
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("job"), 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("child_pid"),
															alSym("i64"),
															[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 120},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym(">"), alSym("child_pid"), 1},
														[]any{alSym("sys-void"), alSym("kill"), alSym("child_pid"), 9},
													},
												},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("marked"), 1},
								[]any{
									alSym("set!"),
									alSym("widx"),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 8},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("widx"), 0},
									[]any{
										alSym("while"),
										[]any{alSym("=="), 1, 1},
										[]any{
											alSym("set!"),
											alSym("w"),
											[]any{alSym("+"), alSym("warr"), []any{alSym("*"), alSym("widx"), 192}},
										},
										[]any{alSym("call-void"), "rt_spin_lock", alSym("w")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("widx2"),
													alSym("i64"),
													[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 8},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("widx2"), alSym("widx")},
												[]any{
													alSym("progn"),
													[]any{
														alSym("if"),
														[]any{
															alSym("=="),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 16},
															4,
														},
														[]any{
															alSym("let-mv"),
															[]any{[]any{alSym("_old_fe"), alSym("i64")}, []any{alSym("fe_ok"), alSym("b1")}},
															[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 16, 4, 0},
															[]any{
																alSym("if"),
																alSym("fe_ok"),
																[]any{
																	alSym("progn"),
																	[]any{alSym("call-void"), "rt_acr_timer_remove_locked", alSym("w"), alSym("target")},
																	[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 128, 0},
																	[]any{alSym("call-void"), "rt_acr_runq_push_locked", alSym("w"), alSym("target")},
																	[]any{alSym("set!"), alSym("pushed"), 1},
																	[]any{alSym("set!"), alSym("need_wake"), []any{alSym("call"), "rt_acr_claim_worker_wake_ex", alSym("w")}},
																},
															},
														},
													},
													[]any{alSym("call-void"), "rt_spin_unlock", alSym("w")},
													[]any{alSym("break")},
												},
												[]any{
													alSym("progn"),
													[]any{alSym("call-void"), "rt_spin_unlock", alSym("w")},
													[]any{alSym("set!"), alSym("widx"), alSym("widx2")},
													[]any{alSym("if"), []any{alSym("<"), alSym("widx"), 0}, []any{alSym("break")}},
												},
											},
										},
									},
								},
							},
						},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("need_wake"), 0},
							[]any{alSym("call-void"), "rt_acr_signal_worker", alSym("w"), alSym("need_wake")},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("pushed"), 0},
								[]any{alSym("call-void"), "rt_acr_wake_sleeping_peer", alSym("w")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("marked"), 0},
							[]any{alSym("call-void"), "rt_acr_reactor_cancel_actor", alSym("target")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_otp_deliver_exit_sym",
			[]any{
				[]any{alSym("dst_act"), alSym("i64")},
				[]any{alSym("raw_pid"), alSym("i64")},
				[]any{alSym("kind"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("enc"), alSym("i64"), []any{alSym("call"), "rt_w2p_msg_alloc", 0}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("enc"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("enc"), 24}}},
						[]any{alSym("plen"), alSym("i64"), 33},
					},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 0, []any{alSym("trunc"), alSym("i8"), 5}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 1, []any{alSym("trunc"), alSym("i8"), 4}},
					[]any{alSym("store"), alSym("i32"), alSym("p"), 2, []any{alSym("trunc"), alSym("i32"), 4}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 6, []any{alSym("trunc"), alSym("i8"), 101}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 7, []any{alSym("trunc"), alSym("i8"), 120}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 8, []any{alSym("trunc"), alSym("i8"), 105}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 9, []any{alSym("trunc"), alSym("i8"), 116}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 10, []any{alSym("trunc"), alSym("i8"), 5}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 11, []any{alSym("trunc"), alSym("i8"), 8}},
					[]any{alSym("store"), alSym("i64"), alSym("p"), 12, alSym("raw_pid")},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 20, []any{alSym("trunc"), alSym("i8"), 5}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 21, []any{alSym("trunc"), alSym("i8"), 4}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("kind"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i32"), alSym("p"), 22, []any{alSym("trunc"), alSym("i32"), 6}},
							[]any{alSym("store"), alSym("i8"), alSym("p"), 26, []any{alSym("trunc"), alSym("i8"), 110}},
							[]any{alSym("store"), alSym("i8"), alSym("p"), 27, []any{alSym("trunc"), alSym("i8"), 111}},
							[]any{alSym("store"), alSym("i8"), alSym("p"), 28, []any{alSym("trunc"), alSym("i8"), 114}},
							[]any{alSym("store"), alSym("i8"), alSym("p"), 29, []any{alSym("trunc"), alSym("i8"), 109}},
							[]any{alSym("store"), alSym("i8"), alSym("p"), 30, []any{alSym("trunc"), alSym("i8"), 97}},
							[]any{alSym("store"), alSym("i8"), alSym("p"), 31, []any{alSym("trunc"), alSym("i8"), 108}},
							[]any{alSym("store"), alSym("i8"), alSym("p"), 32, []any{alSym("trunc"), alSym("i8"), 0}},
							[]any{alSym("set!"), alSym("plen"), 33},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("kind"), 3},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("i32"), alSym("p"), 22, []any{alSym("trunc"), alSym("i32"), 6}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 26, []any{alSym("trunc"), alSym("i8"), 110}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 27, []any{alSym("trunc"), alSym("i8"), 111}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 28, []any{alSym("trunc"), alSym("i8"), 112}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 29, []any{alSym("trunc"), alSym("i8"), 114}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 30, []any{alSym("trunc"), alSym("i8"), 111}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 31, []any{alSym("trunc"), alSym("i8"), 99}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 32, []any{alSym("trunc"), alSym("i8"), 0}},
								[]any{alSym("set!"), alSym("plen"), 33},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("i32"), alSym("p"), 22, []any{alSym("trunc"), alSym("i32"), 5}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 26, []any{alSym("trunc"), alSym("i8"), 101}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 27, []any{alSym("trunc"), alSym("i8"), 114}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 28, []any{alSym("trunc"), alSym("i8"), 114}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 29, []any{alSym("trunc"), alSym("i8"), 111}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 30, []any{alSym("trunc"), alSym("i8"), 114}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 31, []any{alSym("trunc"), alSym("i8"), 0}},
								[]any{alSym("set!"), alSym("plen"), 32},
							},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("enc")}, 16, alSym("plen")},
					[]any{
						alSym("if"),
						[]any{
							alSym("<="),
							[]any{alSym("call"), "rt_acr_deliver_msg", alSym("dst_act"), alSym("enc"), 0},
							0,
						},
						[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("enc")},
					},
				},
			},
		},
	}
}

// Collect local link, unlink, liveness and trap-exit entry points.
// local
func xaAcrLinksLinkApi() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_link",
			[]any{[]any{alSym("target_pid_val"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 32},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("target_pid_val")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 5}},
									0,
								},
								248,
							},
							72,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_not_pid"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("self_act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
						[]any{
							alSym("raw_pid"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("-"), []any{alSym("val->i64"), alSym("target_pid_val")}, 5},
								},
								8,
							},
						},
						[]any{alSym("dst_node"), alSym("i64"), []any{alSym("shr"), alSym("raw_pid"), 32}},
						[]any{alSym("dst_local"), alSym("i64"), []any{alSym("and"), alSym("raw_pid"), 4294967295}},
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
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("dst_node"), alSym("my_node")},
							[]any{alSym("=="), alSym("dst_node"), 0},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("target"),
									alSym("i64"),
									[]any{alSym("call"), "rt_acr_tbl_lookup", alSym("dst_local")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("target"), alSym("self_act")},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_acr_desc_release", alSym("target")},
									[]any{alSym("ret"), []any{alSym("true")}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("target"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("n1"), alSym("i64"), []any{alSym("call"), "rt_w2p_mon_alloc"}},
										[]any{alSym("n2"), alSym("i64"), []any{alSym("call"), "rt_w2p_mon_alloc"}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("=="), alSym("n1"), 0}, []any{alSym("=="), alSym("n2"), 0}},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("n1"), 0},
												[]any{alSym("call-void"), "rt_w2p_mon_free", alSym("n1")},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("n2"), 0},
												[]any{alSym("call-void"), "rt_w2p_mon_free", alSym("n2")},
											},
											[]any{alSym("call-void"), "rt_acr_desc_release", alSym("target")},
											[]any{alSym("call-void"), "rt_gc_oom"},
											[]any{alSym("ret"), []any{nil}},
										},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("lo"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("u<"), alSym("self_act"), alSym("target")},
													alSym("self_act"),
													alSym("target"),
												},
											},
											[]any{
												alSym("hi"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("u<"), alSym("self_act"), alSym("target")},
													alSym("target"),
													alSym("self_act"),
												},
											},
											[]any{alSym("lo_lk"), alSym("i64"), []any{alSym("+"), alSym("lo"), 64}},
											[]any{alSym("hi_lk"), alSym("i64"), []any{alSym("+"), alSym("hi"), 64}},
											[]any{alSym("linked"), alSym("i64"), 0},
										},
										[]any{alSym("call-void"), "rt_spin_lock", alSym("lo_lk")},
										[]any{alSym("call-void"), "rt_spin_lock", alSym("hi_lk")},
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 88},
												0,
											},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("linked"), 1},
												[]any{
													alSym("if"),
													[]any{
														alSym("=="),
														[]any{alSym("call"), "rt_acr_otp_link_has_locked", alSym("self_act"), alSym("target")},
														0,
													},
													[]any{
														alSym("progn"),
														[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("self_act")}, 208, 1},
														[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 208, 1},
														[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n1")}, 0, alSym("target")},
														[]any{
															alSym("store"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), alSym("n1")},
															8,
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("self_act")}, 176},
														},
														[]any{
															alSym("store"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), alSym("self_act")},
															176,
															alSym("n1"),
														},
														[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n2")}, 0, alSym("self_act")},
														[]any{
															alSym("store"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), alSym("n2")},
															8,
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 176},
														},
														[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 176, alSym("n2")},
														[]any{alSym("set!"), alSym("n1"), 0},
														[]any{alSym("set!"), alSym("n2"), 0},
													},
												},
											},
										},
										[]any{alSym("call-void"), "rt_spin_unlock", alSym("hi_lk")},
										[]any{alSym("call-void"), "rt_spin_unlock", alSym("lo_lk")},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("n1"), 0},
											[]any{alSym("call-void"), "rt_w2p_mon_free", alSym("n1")},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("n2"), 0},
											[]any{alSym("call-void"), "rt_w2p_mon_free", alSym("n2")},
										},
										[]any{alSym("call-void"), "rt_acr_desc_release", alSym("target")},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("linked"), 0},
											[]any{alSym("ret"), []any{alSym("true")}},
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
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("self_act")}, 184},
							0,
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_acr_otp_deliver_exit_sym", alSym("self_act"), alSym("raw_pid"), 3},
							[]any{alSym("ret"), []any{alSym("true")}},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_noproc"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_unlink",
			[]any{[]any{alSym("target_pid_val"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 32},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("target_pid_val")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 5}},
									0,
								},
								248,
							},
							72,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_not_pid"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("self_act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
						[]any{
							alSym("raw_pid"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("-"), []any{alSym("val->i64"), alSym("target_pid_val")}, 5},
								},
								8,
							},
						},
						[]any{alSym("dst_node"), alSym("i64"), []any{alSym("shr"), alSym("raw_pid"), 32}},
						[]any{alSym("dst_local"), alSym("i64"), []any{alSym("and"), alSym("raw_pid"), 4294967295}},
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
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("dst_node"), alSym("my_node")},
							[]any{alSym("=="), alSym("dst_node"), 0},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("target"),
									alSym("i64"),
									[]any{alSym("call"), "rt_acr_tbl_lookup", alSym("dst_local")},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("target"), 0},
									[]any{alSym("!="), alSym("target"), alSym("self_act")},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("lo"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym("u<"), alSym("self_act"), alSym("target")},
												alSym("self_act"),
												alSym("target"),
											},
										},
										[]any{
											alSym("hi"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym("u<"), alSym("self_act"), alSym("target")},
												alSym("target"),
												alSym("self_act"),
											},
										},
										[]any{alSym("lo_lk"), alSym("i64"), []any{alSym("+"), alSym("lo"), 64}},
										[]any{alSym("hi_lk"), alSym("i64"), []any{alSym("+"), alSym("hi"), 64}},
									},
									[]any{alSym("call-void"), "rt_spin_lock", alSym("lo_lk")},
									[]any{alSym("call-void"), "rt_spin_lock", alSym("hi_lk")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("_r1"),
												alSym("i64"),
												[]any{alSym("call"), "rt_acr_otp_link_remove_locked", alSym("self_act"), alSym("target")},
											},
											[]any{
												alSym("_r2"),
												alSym("i64"),
												[]any{alSym("call"), "rt_acr_otp_link_remove_locked", alSym("target"), alSym("self_act")},
											},
										},
										[]any{alSym("call-void"), "rt_spin_unlock", alSym("hi_lk")},
										[]any{alSym("call-void"), "rt_spin_unlock", alSym("lo_lk")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("target"), 0},
								[]any{alSym("call-void"), "rt_acr_desc_release", alSym("target")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("target"), alSym("self_act")},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("mlk"), alSym("i64"), []any{alSym("+"), alSym("self_act"), 64}},
										[]any{alSym("st"), alSym("i64"), 0},
									},
									[]any{
										alSym("while"),
										[]any{alSym("=="), 1, 1},
										[]any{alSym("call-void"), "rt_spin_lock", alSym("mlk")},
										[]any{
											alSym("set!"),
											alSym("st"),
											[]any{alSym("call"), "rt_acr_otp_link_remove_lid_locked", alSym("self_act"), alSym("dst_local")},
										},
										[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
										[]any{alSym("if"), []any{alSym("!="), alSym("st"), 2}, []any{alSym("break")}},
										[]any{alSym("sys-void"), alSym("sched_yield")},
									},
								},
							},
						},
					},
					[]any{alSym("ret"), []any{alSym("true")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_pid_alive",
			[]any{[]any{alSym("target_pid_val"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 32},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("target_pid_val")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 5}},
									0,
								},
								248,
							},
							72,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_not_pid"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("raw_pid"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 5}},
								8,
							},
						},
						[]any{alSym("dst_node"), alSym("i64"), []any{alSym("shr"), alSym("raw_pid"), 32}},
						[]any{alSym("dst_local"), alSym("i64"), []any{alSym("and"), alSym("raw_pid"), 4294967295}},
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
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("dst_node"), alSym("my_node")},
							[]any{alSym("!="), alSym("dst_node"), 0},
						},
						[]any{alSym("ret"), []any{alSym("true")}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("lf"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_tbl_alive_lf", alSym("dst_local")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("lf"), 0},
							[]any{
								alSym("ret"),
								[]any{alSym("if"), []any{alSym("!="), alSym("lf"), 0}, []any{alSym("true")}, []any{nil}},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("target"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_tbl_lookup", alSym("dst_local")},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("target"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("live"),
									alSym("i64"),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 88},
								},
							},
							[]any{alSym("call-void"), "rt_acr_desc_release", alSym("target")},
							[]any{
								alSym("ret"),
								[]any{alSym("if"), []any{alSym("!="), alSym("live"), 0}, []any{alSym("true")}, []any{nil}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_trap_exit",
			[]any{[]any{alSym("flag_val"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("self_act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{
						alSym("new_f"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("val->i64"), alSym("flag_val")}, 7}, 0, 1},
					},
					[]any{alSym("mlk"), alSym("i64"), []any{alSym("+"), alSym("self_act"), 64}},
					[]any{alSym("prev"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("mlk")},
				[]any{
					alSym("set!"),
					alSym("prev"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("self_act")}, 184},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("self_act")},
					184,
					alSym("new_f"),
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
				[]any{
					alSym("ret"),
					[]any{alSym("if"), []any{alSym("!="), alSym("prev"), 0}, []any{alSym("true")}, []any{nil}},
				},
			},
		},
	}
}

// Collect the explicit exit-signal entry point and the reaper propagation hook.
// local
func xaAcrLinksExitPropagation() any {
	return []any{[]any{alSym("routine"), "rt_acr_exit_signal", []any{[]any{alSym("target_pid_val"), alSym("val")}, []any{alSym("reason_val"), alSym("val")}}, alSym("->"), []any{alSym("val")}, []any{alSym("call-void"), "rt_w1s_chk_cap", 32}, []any{
		alSym("let"),
		[]any{[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("target_pid_val")}}},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 5},
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 5}},
							0,
						},
						248,
					},
					72,
				},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_not_pid"}},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("pid_keep"), alSym("val"), alSym("target_pid_val")},
				[]any{alSym("reason_keep"), alSym("val"), alSym("reason_val")},
				[]any{
					alSym("kill_sym"),
					alSym("val"),
					[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "acr_d_sym_kill"}},
				},
				[]any{
					alSym("norm_sym"),
					alSym("val"),
					[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "acr_d_sym_normal"}},
				},
				[]any{
					alSym("is_kill"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("val->i64"), alSym("reason_keep")},
							[]any{alSym("val->i64"), alSym("kill_sym")},
						},
						1,
						0,
					},
				},
				[]any{
					alSym("is_norm"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("val->i64"), alSym("reason_keep")},
							[]any{alSym("val->i64"), alSym("norm_sym")},
						},
						1,
						0,
					},
				},
				[]any{
					alSym("raw_pid"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pid_keep")}, 5}},
						8,
					},
				},
				[]any{alSym("dst_node"), alSym("i64"), []any{alSym("shr"), alSym("raw_pid"), 32}},
				[]any{alSym("dst_local"), alSym("i64"), []any{alSym("and"), alSym("raw_pid"), 4294967295}},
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
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("self_act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("dst_node"), alSym("my_node")},
						[]any{alSym("!="), alSym("dst_node"), 0},
					},
					[]any{alSym("ret"), []any{alSym("true")}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("target"),
							alSym("i64"),
							[]any{alSym("call"), "rt_acr_tbl_lookup", alSym("dst_local")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("target"), 0},
						[]any{alSym("ret"), []any{alSym("true")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("is_kill"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("target"), alSym("self_act")},
									[]any{
										alSym(">="),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 8},
										0,
									},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_acr_desc_release", alSym("target")},
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_killed"}},
									[]any{alSym("ret"), []any{alSym("true")}},
								},
							},
							[]any{alSym("call-void"), "rt_acr_otp_force_exit", alSym("target")},
							[]any{alSym("call-void"), "rt_acr_desc_release", alSym("target")},
							[]any{alSym("ret"), []any{alSym("true")}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("trap"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 184},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("trap"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("is_norm"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("=="), alSym("target"), alSym("self_act")},
												[]any{
													alSym(">="),
													[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 8},
													0,
												},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("call-void"), "rt_acr_desc_release", alSym("target")},
												[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_killed"}},
												[]any{alSym("ret"), []any{alSym("true")}},
											},
										},
										[]any{alSym("call-void"), "rt_acr_otp_force_exit", alSym("target")},
									},
								},
								[]any{alSym("call-void"), "rt_acr_desc_release", alSym("target")},
								[]any{alSym("ret"), []any{alSym("true")}},
							},
						},
					},
					[]any{alSym("call-void"), "rt_acr_desc_release", alSym("target")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("sender_pid"), alSym("val"), []any{alSym("call"), "rt_acr_self"}},
							[]any{
								alSym("exit_sym"),
								alSym("val"),
								[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "acr_d_sym_exit"}},
							},
							[]any{
								alSym("tail1"),
								alSym("val"),
								[]any{alSym("call"), "rt_b_cons", alSym("reason_keep"), []any{nil}},
							},
							[]any{
								alSym("tail2"),
								alSym("val"),
								[]any{alSym("call"), "rt_b_cons", alSym("sender_pid"), alSym("tail1")},
							},
							[]any{
								alSym("msg_val"),
								alSym("val"),
								[]any{alSym("call"), "rt_b_cons", alSym("exit_sym"), alSym("tail2")},
							},
							[]any{alSym("enc"), alSym("i64"), []any{alSym("call"), "rt_wire_encode", alSym("msg_val"), 256}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("enc"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("dst"), alSym("i64"), []any{alSym("call"), "rt_acr_tbl_lookup", alSym("dst_local")}},
									[]any{alSym("delivered"), alSym("i64"), 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("dst"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dst")}, 184},
												0,
											},
											[]any{
												alSym("set!"),
												alSym("delivered"),
												[]any{alSym("call"), "rt_acr_deliver_msg", alSym("dst"), alSym("enc"), 0},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("is_norm"), 0},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("=="), alSym("dst"), alSym("self_act")},
														[]any{
															alSym(">="),
															[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dst")}, 8},
															0,
														},
													},
													[]any{
														alSym("progn"),
														[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("enc")},
														[]any{alSym("set!"), alSym("enc"), 0},
														[]any{alSym("call-void"), "rt_acr_desc_release", alSym("dst")},
														[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_killed"}},
														[]any{alSym("ret"), []any{alSym("true")}},
													},
													[]any{alSym("call-void"), "rt_acr_otp_force_exit", alSym("dst")},
												},
											},
										},
										[]any{alSym("call-void"), "rt_acr_desc_release", alSym("dst")},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("enc"), 0},
										[]any{alSym("<="), alSym("delivered"), 0},
									},
									[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("enc")},
								},
							},
						},
						[]any{alSym("ret"), []any{alSym("true")}},
					},
				},
			},
		},
	}}, []any{
		alSym("routine"),
		"rt_acr_propagate_links",
		[]any{[]any{alSym("dying_act"), alSym("i64")}, []any{alSym("is_err"), alSym("i64")}},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("mlk"), alSym("i64"), []any{alSym("+"), alSym("dying_act"), 64}},
				[]any{alSym("links"), alSym("i64"), 0},
			},
			[]any{alSym("call-void"), "rt_spin_lock", alSym("mlk")},
			[]any{
				alSym("set!"),
				alSym("links"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dying_act")}, 176},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dying_act")}, 176, 0},
			[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
			[]any{alSym("if"), []any{alSym("=="), alSym("links"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("let*"),
				[]any{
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
					[]any{
						alSym("lid"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dying_act")}, 0},
							4294967295,
						},
					},
					[]any{
						alSym("raw_pid"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shl"), alSym("nid"), 32}, alSym("lid")},
					},
					[]any{alSym("cur"), alSym("i64"), alSym("links")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("cur"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("peer"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
									-2,
								},
							},
							[]any{
								alSym("nxt"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
							},
						},
						[]any{alSym("call-void"), "rt_w2p_mon_free", alSym("cur")},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("peer"), 0},
								[]any{alSym("!="), alSym("peer"), alSym("dying_act")},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("plk"), alSym("i64"), []any{alSym("+"), alSym("peer"), 64}},
									[]any{alSym("marked"), alSym("i64"), 0},
									[]any{alSym("palive"), alSym("i64"), 0},
									[]any{alSym("ptrap"), alSym("i64"), 0},
								},
								[]any{alSym("call-void"), "rt_spin_lock", alSym("plk")},
								[]any{
									alSym("set!"),
									alSym("marked"),
									[]any{alSym("call"), "rt_acr_otp_link_mark_locked", alSym("peer"), alSym("dying_act")},
								},
								[]any{
									alSym("set!"),
									alSym("palive"),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 88},
								},
								[]any{
									alSym("set!"),
									alSym("ptrap"),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 184},
								},
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("plk")},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("marked"), 0},
										[]any{alSym("!="), alSym("palive"), 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("ptrap"), 0},
										[]any{
											alSym("call-void"),
											"rt_acr_otp_deliver_exit_sym",
											alSym("peer"),
											alSym("raw_pid"),
											[]any{alSym("if"), []any{alSym("=="), alSym("is_err"), 0}, 0, 1},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("is_err"), 0},
											[]any{alSym("call-void"), "rt_acr_otp_force_exit", alSym("peer")},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("marked"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_spin_lock", alSym("plk")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("_r"),
													alSym("i64"),
													[]any{alSym("call"), "rt_acr_otp_link_unmark_locked", alSym("peer"), alSym("dying_act")},
												},
											},
											[]any{alSym("call-void"), "rt_spin_unlock", alSym("plk")},
										},
									},
								},
							},
						},
						[]any{alSym("call-void"), "rt_acr_desc_release", alSym("peer")},
						[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
					},
				},
			},
		},
	}}
}

// Collect connection lifecycle and outgoing remote-monitor bookkeeping routines.
// local
func xaAcrLinksRemoteMonitorNodes() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_conn_alloc",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_conn_fl_lock"}},
					[]any{alSym("fl"), alSym("i64"), []any{alSym("sym-addr"), "acr_conn_fl_head"}},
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
					[]any{alSym("set!"), alSym("n"), []any{alSym("call"), "rt_perm_alloc_try", 48}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("n"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("np"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("n")}}},
						[]any{alSym("store"), alSym("i64"), alSym("np"), 0, 0},
						[]any{alSym("store-rel"), alSym("i64"), alSym("np"), 8, -1},
						[]any{alSym("store-rel"), alSym("i64"), alSym("np"), 16, 1},
						[]any{alSym("store"), alSym("i64"), alSym("np"), 24, -1},
						[]any{alSym("store"), alSym("i64"), alSym("np"), 32, 0},
						[]any{alSym("store"), alSym("i64"), alSym("np"), 40, 0},
					},
				},
				[]any{alSym("ret"), alSym("n")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_conn_release",
			[]any{[]any{alSym("conn"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("conn"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("prev"),
						alSym("i64"),
						[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("conn")}, 16, -1},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("prev"), 1},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_conn_fl_lock"}},
							[]any{alSym("fl"), alSym("i64"), []any{alSym("sym-addr"), "acr_conn_fl_head"}},
						},
						[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("conn")},
							0,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fl")}, 0},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fl")}, 0, alSym("conn")},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_conn_close",
			[]any{[]any{alSym("conn"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("conn"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("old_fd"), alSym("i64"), -1}},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("conn")},
				[]any{
					alSym("set!"),
					alSym("old_fd"),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("conn")}, 8},
				},
				[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("conn")}, 8, -1},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("conn")},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("old_fd"), 0},
					[]any{alSym("sys-void"), alSym("close"), alSym("old_fd")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_rmon_alloc",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_rmon_fl_lock"}},
					[]any{alSym("fl"), alSym("i64"), []any{alSym("sym-addr"), "acr_rmon_fl_head"}},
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
		[]any{
			alSym("routine"),
			"rt_acr_rmon_free",
			[]any{[]any{alSym("n"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("n"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_rmon_fl_lock"}},
					[]any{alSym("fl"), alSym("i64"), []any{alSym("sym-addr"), "acr_rmon_fl_head"}},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("n")},
					0,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fl")}, 0},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fl")}, 0, alSym("n")},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_rmon_add",
			[]any{
				[]any{alSym("ref"), alSym("i64")},
				[]any{alSym("watcher_node"), alSym("i64")},
				[]any{alSym("watcher_lid"), alSym("i64")},
				[]any{alSym("remote_pid"), alSym("i64")},
				[]any{alSym("target_node"), alSym("i64")},
				[]any{alSym("conn_gen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_acr_rmon_alloc"}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("n"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_rmon_lock"}},
						[]any{alSym("hd"), alSym("i64"), []any{alSym("sym-addr"), "acr_rmon_head"}},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n")}, 8, alSym("ref")},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("n")},
						16,
						alSym("watcher_lid"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("n")},
						24,
						alSym("remote_pid"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("n")},
						32,
						alSym("target_node"),
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n")}, 40, alSym("conn_gen")},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("n")},
						48,
						alSym("watcher_node"),
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n")}, 56, 0},
					[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("n")},
						0,
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0},
					},
					[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0, alSym("n")},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
					[]any{alSym("ret"), 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_rmon_take_node",
			[]any{[]any{alSym("ref"), alSym("i64")}, []any{alSym("req_owner"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_rmon_lock"}},
					[]any{alSym("hd"), alSym("i64"), []any{alSym("sym-addr"), "acr_rmon_head"}},
					[]any{alSym("node"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cur"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0},
						},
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
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
										alSym("ref"),
									},
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("req_owner"), 0},
										[]any{
											alSym("=="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
											alSym("req_owner"),
										},
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("prev"), 0},
										[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0, alSym("nxt")},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 0, alSym("nxt")},
									},
									[]any{alSym("set!"), alSym("node"), alSym("cur")},
									[]any{alSym("break")},
								},
							},
							[]any{alSym("set!"), alSym("prev"), alSym("cur")},
							[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
						},
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
				[]any{alSym("ret"), alSym("node")},
			},
		},
	}
}

// Collect the encoding and authenticated delivery routines for remote DOWN messages.
// local
func xaAcrLinksRemoteMonitorDelivery() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_deliver_rmon_down",
			[]any{
				[]any{alSym("dst_act"), alSym("i64")},
				[]any{alSym("ref"), alSym("i64")},
				[]any{alSym("remote_pid"), alSym("i64")},
				[]any{alSym("reason_code"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("enc"), alSym("i64"), []any{alSym("call"), "rt_w2p_msg_alloc", 0}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("enc"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("enc"), 24}}},
						[]any{alSym("plen"), alSym("i64"), 44},
					},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 0, []any{alSym("trunc"), alSym("i8"), 5}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 1, []any{alSym("trunc"), alSym("i8"), 4}},
					[]any{alSym("store"), alSym("i32"), alSym("p"), 2, []any{alSym("trunc"), alSym("i32"), 5}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 6, []any{alSym("trunc"), alSym("i8"), 58}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 7, []any{alSym("trunc"), alSym("i8"), 100}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 8, []any{alSym("trunc"), alSym("i8"), 111}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 9, []any{alSym("trunc"), alSym("i8"), 119}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 10, []any{alSym("trunc"), alSym("i8"), 110}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 11, []any{alSym("trunc"), alSym("i8"), 5}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 12, []any{alSym("trunc"), alSym("i8"), 1}},
					[]any{alSym("store"), alSym("i64"), alSym("p"), 13, alSym("ref")},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 21, []any{alSym("trunc"), alSym("i8"), 5}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 22, []any{alSym("trunc"), alSym("i8"), 8}},
					[]any{alSym("store"), alSym("i64"), alSym("p"), 23, alSym("remote_pid")},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 31, []any{alSym("trunc"), alSym("i8"), 5}},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 32, []any{alSym("trunc"), alSym("i8"), 4}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("reason_code"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i32"), alSym("p"), 33, []any{alSym("trunc"), alSym("i32"), 6}},
							[]any{alSym("store"), alSym("i8"), alSym("p"), 37, []any{alSym("trunc"), alSym("i8"), 110}},
							[]any{alSym("store"), alSym("i8"), alSym("p"), 38, []any{alSym("trunc"), alSym("i8"), 111}},
							[]any{alSym("store"), alSym("i8"), alSym("p"), 39, []any{alSym("trunc"), alSym("i8"), 114}},
							[]any{alSym("store"), alSym("i8"), alSym("p"), 40, []any{alSym("trunc"), alSym("i8"), 109}},
							[]any{alSym("store"), alSym("i8"), alSym("p"), 41, []any{alSym("trunc"), alSym("i8"), 97}},
							[]any{alSym("store"), alSym("i8"), alSym("p"), 42, []any{alSym("trunc"), alSym("i8"), 108}},
							[]any{alSym("store"), alSym("i8"), alSym("p"), 43, []any{alSym("trunc"), alSym("i8"), 0}},
							[]any{alSym("set!"), alSym("plen"), 44},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("reason_code"), 1},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("i32"), alSym("p"), 33, []any{alSym("trunc"), alSym("i32"), 5}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 37, []any{alSym("trunc"), alSym("i8"), 101}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 38, []any{alSym("trunc"), alSym("i8"), 114}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 39, []any{alSym("trunc"), alSym("i8"), 114}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 40, []any{alSym("trunc"), alSym("i8"), 111}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 41, []any{alSym("trunc"), alSym("i8"), 114}},
								[]any{alSym("store"), alSym("i8"), alSym("p"), 42, []any{alSym("trunc"), alSym("i8"), 0}},
								[]any{alSym("set!"), alSym("plen"), 43},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("reason_code"), 2},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i32"), alSym("p"), 33, []any{alSym("trunc"), alSym("i32"), 6}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 37, []any{alSym("trunc"), alSym("i8"), 110}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 38, []any{alSym("trunc"), alSym("i8"), 111}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 39, []any{alSym("trunc"), alSym("i8"), 112}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 40, []any{alSym("trunc"), alSym("i8"), 114}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 41, []any{alSym("trunc"), alSym("i8"), 111}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 42, []any{alSym("trunc"), alSym("i8"), 99}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 43, []any{alSym("trunc"), alSym("i8"), 0}},
									[]any{alSym("set!"), alSym("plen"), 44},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i32"), alSym("p"), 33, []any{alSym("trunc"), alSym("i32"), 13}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 37, []any{alSym("trunc"), alSym("i8"), 58}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 38, []any{alSym("trunc"), alSym("i8"), 110}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 39, []any{alSym("trunc"), alSym("i8"), 111}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 40, []any{alSym("trunc"), alSym("i8"), 99}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 41, []any{alSym("trunc"), alSym("i8"), 111}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 42, []any{alSym("trunc"), alSym("i8"), 110}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 43, []any{alSym("trunc"), alSym("i8"), 110}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 44, []any{alSym("trunc"), alSym("i8"), 101}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 45, []any{alSym("trunc"), alSym("i8"), 99}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 46, []any{alSym("trunc"), alSym("i8"), 116}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 47, []any{alSym("trunc"), alSym("i8"), 105}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 48, []any{alSym("trunc"), alSym("i8"), 111}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 49, []any{alSym("trunc"), alSym("i8"), 110}},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 50, []any{alSym("trunc"), alSym("i8"), 0}},
									[]any{alSym("set!"), alSym("plen"), 51},
								},
							},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("enc")}, 16, alSym("plen")},
					[]any{
						alSym("if"),
						[]any{
							alSym("<="),
							[]any{alSym("call"), "rt_acr_deliver_msg", alSym("dst_act"), alSym("enc"), 0},
							0,
						},
						[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("enc")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_rmon_handle_down",
			[]any{
				[]any{alSym("peer_node"), alSym("i64")},
				[]any{alSym("conn_gen"), alSym("i64")},
				[]any{alSym("ref"), alSym("i64")},
				[]any{alSym("remote_pid"), alSym("i64")},
				[]any{alSym("reason_code"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("reason_code"), 0},
					[]any{alSym(">"), alSym("reason_code"), 3},
					[]any{alSym("!="), []any{alSym("shr"), alSym("remote_pid"), 32}, alSym("peer_node")},
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_rmon_lock"}},
					[]any{alSym("hd"), alSym("i64"), []any{alSym("sym-addr"), "acr_rmon_head"}},
					[]any{alSym("wl"), alSym("i64"), 0},
					[]any{alSym("node"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cur"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0},
						},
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
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								},
								[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}, alSym("ref")},
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 24}, alSym("remote_pid")},
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 32}, alSym("peer_node")},
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 40}, alSym("conn_gen")},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("prev"), 0},
										[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0, alSym("nxt")},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 0, alSym("nxt")},
									},
									[]any{alSym("set!"), alSym("wl"), []any{alSym("load"), alSym("i64"), alSym("cp"), 16}},
									[]any{alSym("set!"), alSym("node"), alSym("cur")},
									[]any{alSym("break")},
								},
							},
							[]any{alSym("set!"), alSym("prev"), alSym("cur")},
							[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
						},
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("node"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_rmon_free", alSym("node")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("wact"), alSym("i64"), []any{alSym("call"), "rt_acr_tbl_lookup", alSym("wl")}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("wact"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("call-void"),
										"rt_acr_deliver_rmon_down",
										alSym("wact"),
										alSym("ref"),
										alSym("remote_pid"),
										alSym("reason_code"),
									},
									[]any{alSym("call-void"), "rt_acr_desc_release", alSym("wact")},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Collect generation-scoped remote-monitor cleanup and incoming watcher allocation.
// local
func xaAcrLinksRemoteMonitorCleanup() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_rmon_flush_node_gen",
			[]any{[]any{alSym("peer_node"), alSym("i64")}, []any{alSym("conn_gen"), alSym("i64")}},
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
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_rmon_head"}},
						0,
					},
					0,
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_rmon_lock"}},
					[]any{alSym("hd"), alSym("i64"), []any{alSym("sym-addr"), "acr_rmon_head"}},
					[]any{alSym("detached"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cur"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0},
						},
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
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 32},
										alSym("peer_node"),
									},
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 40},
										alSym("conn_gen"),
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("prev"), 0},
										[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0, alSym("nxt")},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 0, alSym("nxt")},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("cur")},
										0,
										alSym("detached"),
									},
									[]any{alSym("set!"), alSym("detached"), alSym("cur")},
								},
								[]any{alSym("set!"), alSym("prev"), alSym("cur")},
							},
							[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
						},
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("c"), alSym("i64"), alSym("detached")}},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("c"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nxt"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 0},
								},
								[]any{
									alSym("ref"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 8},
								},
								[]any{
									alSym("wl"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 16},
								},
								[]any{
									alSym("rp"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 24},
								},
							},
							[]any{alSym("call-void"), "rt_acr_rmon_free", alSym("c")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("wact"), alSym("i64"), []any{alSym("call"), "rt_acr_tbl_lookup", alSym("wl")}}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("wact"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("call-void"),
											"rt_acr_deliver_rmon_down",
											alSym("wact"),
											alSym("ref"),
											alSym("rp"),
											3,
										},
										[]any{alSym("call-void"), "rt_acr_desc_release", alSym("wact")},
									},
								},
							},
							[]any{alSym("set!"), alSym("c"), alSym("nxt")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_rmon_purge_watcher",
			[]any{[]any{alSym("watcher_lid"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_rmon_lock"}},
					[]any{alSym("hd"), alSym("i64"), []any{alSym("sym-addr"), "acr_rmon_head"}},
					[]any{alSym("detached"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cur"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0},
						},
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
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
									alSym("watcher_lid"),
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("prev"), 0},
										[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0, alSym("nxt")},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 0, alSym("nxt")},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("cur")},
										0,
										alSym("detached"),
									},
									[]any{alSym("set!"), alSym("detached"), alSym("cur")},
								},
								[]any{alSym("set!"), alSym("prev"), alSym("cur")},
							},
							[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
						},
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("c"), alSym("i64"), alSym("detached")}},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("c"), 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("c")}},
								[]any{alSym("nxt"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
								[]any{alSym("ref"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
								[]any{alSym("rp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 24}},
								[]any{alSym("tn"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 32}},
								[]any{alSym("cgen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 40}},
								[]any{alSym("wn"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 48}},
							},
							[]any{alSym("call-void"), "rt_acr_rmon_free", alSym("c")},
							[]any{
								alSym("call-void"),
								"rt_acr_node_send_demon_async",
								alSym("rp"),
								alSym("tn"),
								alSym("wn"),
								alSym("watcher_lid"),
								alSym("ref"),
								alSym("cgen"),
							},
							[]any{alSym("set!"), alSym("c"), alSym("nxt")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_rwatch_alloc",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_rwatch_fl_lock"}},
					[]any{alSym("fl"), alSym("i64"), []any{alSym("sym-addr"), "acr_rwatch_fl_head"}},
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
		[]any{
			alSym("routine"),
			"rt_acr_rwatch_free",
			[]any{[]any{alSym("n"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("n"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_rwatch_fl_lock"}},
					[]any{alSym("fl"), alSym("i64"), []any{alSym("sym-addr"), "acr_rwatch_fl_head"}},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("n")},
					0,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fl")}, 0},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fl")}, 0, alSym("n")},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
			},
		},
	}
}

// Collect the operations that attach, remove and purge incoming watchers.
// local
func xaAcrLinksRemoteWatcherRegistry() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_rwatch_attach",
			[]any{
				[]any{alSym("target_lid"), alSym("i64")},
				[]any{alSym("remote_pid"), alSym("i64")},
				[]any{alSym("watcher_node"), alSym("i64")},
				[]any{alSym("watcher_lid"), alSym("i64")},
				[]any{alSym("ref"), alSym("i64")},
				[]any{alSym("conn"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("conn"), 0}, []any{alSym("ret"), -1}},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("target"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_tbl_lookup", alSym("target_lid")},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("target"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("rn"), alSym("i64"), []any{alSym("call"), "rt_acr_rwatch_alloc"}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("rn"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_acr_desc_release", alSym("target")},
							[]any{alSym("ret"), -1},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("mlk"), alSym("i64"), []any{alSym("+"), alSym("target"), 64}},
							[]any{alSym("status"), alSym("i64"), 0},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("rn")},
							8,
							alSym("target_lid"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("rn")},
							16,
							alSym("remote_pid"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("rn")},
							24,
							alSym("watcher_node"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("rn")},
							32,
							alSym("watcher_lid"),
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rn")}, 40, alSym("ref")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rn")}, 48, alSym("conn")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rn")}, 56, 0},
						[]any{alSym("call-void"), "rt_spin_lock", alSym("mlk")},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 88},
								0,
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("rlk"), alSym("i64"), []any{alSym("sym-addr"), "acr_rwatch_lock"}},
									[]any{alSym("rhd"), alSym("i64"), []any{alSym("sym-addr"), "acr_rwatch_head"}},
									[]any{alSym("dup"), alSym("i64"), 0},
								},
								[]any{alSym("call-void"), "rt_spin_lock", alSym("rlk")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("cur"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rhd")}, 0},
										},
									},
									[]any{
										alSym("while"),
										[]any{alSym("!="), alSym("cur"), 0},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 24}, alSym("watcher_node")},
													[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 32}, alSym("watcher_lid")},
													[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 40}, alSym("ref")},
												},
												[]any{alSym("progn"), []any{alSym("set!"), alSym("dup"), 1}, []any{alSym("break")}},
											},
										},
										[]any{
											alSym("set!"),
											alSym("cur"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("dup"), 0},
									[]any{alSym("set!"), alSym("status"), 2},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("gcnt"),
												alSym("i64"),
												[]any{
													alSym("load-acq"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_rwatch_cnt"}},
													0,
												},
											},
											[]any{
												alSym("ccnt"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("conn")}, 32},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym(">="), alSym("ccnt"), 4096},
												[]any{alSym(">="), alSym("gcnt"), 16384},
											},
											[]any{alSym("set!"), alSym("status"), -1},
											[]any{
												alSym("progn"),
												[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("conn")}, 16, 1},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("conn")},
													32,
													[]any{alSym("+"), alSym("ccnt"), 1},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("rn")},
													0,
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rhd")}, 0},
												},
												[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rhd")}, 0, alSym("rn")},
												[]any{
													alSym("xadd"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_rwatch_cnt"}},
													0,
													1,
												},
												[]any{alSym("set!"), alSym("status"), 1},
											},
										},
									},
								},
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("rlk")},
							},
						},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("mlk")},
						[]any{alSym("call-void"), "rt_acr_desc_release", alSym("target")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("status"), 1},
							[]any{alSym("call-void"), "rt_acr_rwatch_free", alSym("rn")},
						},
						[]any{alSym("ret"), alSym("status")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_rwatch_remove",
			[]any{
				[]any{alSym("conn"), alSym("i64")},
				[]any{alSym("target_lid"), alSym("i64")},
				[]any{alSym("watcher_node"), alSym("i64")},
				[]any{alSym("watcher_lid"), alSym("i64")},
				[]any{alSym("ref"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("conn"), 0},
					[]any{
						alSym("=="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_rwatch_cnt"}},
							0,
						},
						0,
					},
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("rlk"), alSym("i64"), []any{alSym("sym-addr"), "acr_rwatch_lock"}},
					[]any{alSym("rhd"), alSym("i64"), []any{alSym("sym-addr"), "acr_rwatch_head"}},
					[]any{alSym("found"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("rlk")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cur"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rhd")}, 0},
						},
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
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								},
								[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 48}, alSym("conn")},
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}, alSym("target_lid")},
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 24}, alSym("watcher_node")},
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 32}, alSym("watcher_lid")},
									[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 40}, alSym("ref")},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("prev"), 0},
										[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rhd")}, 0, alSym("nxt")},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 0, alSym("nxt")},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("conn")},
										32,
										[]any{
											alSym("-"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("conn")}, 32},
											1,
										},
									},
									[]any{
										alSym("xadd"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_rwatch_cnt"}},
										0,
										-1,
									},
									[]any{alSym("set!"), alSym("found"), alSym("cur")},
									[]any{alSym("break")},
								},
							},
							[]any{alSym("set!"), alSym("prev"), alSym("cur")},
							[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
						},
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("rlk")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("found"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_rwatch_free", alSym("found")},
						[]any{alSym("call-void"), "rt_acr_conn_release", alSym("conn")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_rwatch_purge_conn",
			[]any{[]any{alSym("conn"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("conn"), 0},
					[]any{
						alSym("=="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_rwatch_cnt"}},
							0,
						},
						0,
					},
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("rlk"), alSym("i64"), []any{alSym("sym-addr"), "acr_rwatch_lock"}},
					[]any{alSym("rhd"), alSym("i64"), []any{alSym("sym-addr"), "acr_rwatch_head"}},
					[]any{alSym("detached"), alSym("i64"), 0},
					[]any{alSym("removed"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("rlk")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cur"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rhd")}, 0},
						},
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
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 48},
									alSym("conn"),
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("prev"), 0},
										[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rhd")}, 0, alSym("nxt")},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 0, alSym("nxt")},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("cur")},
										0,
										alSym("detached"),
									},
									[]any{alSym("set!"), alSym("detached"), alSym("cur")},
									[]any{alSym("set!"), alSym("removed"), []any{alSym("+"), alSym("removed"), 1}},
								},
								[]any{alSym("set!"), alSym("prev"), alSym("cur")},
							},
							[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("removed"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("conn")},
							32,
							[]any{
								alSym("-"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("conn")}, 32},
								alSym("removed"),
							},
						},
						[]any{
							alSym("xadd"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_rwatch_cnt"}},
							0,
							[]any{alSym("-"), 0, alSym("removed")},
						},
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("rlk")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("c"), alSym("i64"), alSym("detached")}},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("c"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nxt"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 0},
								},
							},
							[]any{alSym("call-void"), "rt_acr_rwatch_free", alSym("c")},
							[]any{alSym("call-void"), "rt_acr_conn_release", alSym("conn")},
							[]any{alSym("set!"), alSym("c"), alSym("nxt")},
						},
					},
				},
			},
		},
	}
}

// Collect the reaper notification and outgoing demonitor routines.
// local
func xaAcrLinksRemoteWatchExit() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_rwatch_on_exit",
			[]any{[]any{alSym("target_lid"), alSym("i64")}, []any{alSym("is_err"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("rlk"), alSym("i64"), []any{alSym("sym-addr"), "acr_rwatch_lock"}},
					[]any{alSym("rhd"), alSym("i64"), []any{alSym("sym-addr"), "acr_rwatch_head"}},
					[]any{alSym("detached"), alSym("i64"), 0},
					[]any{alSym("removed"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("rlk")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cur"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rhd")}, 0},
						},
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
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
									alSym("target_lid"),
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("cn"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 48},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("prev"), 0},
										[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rhd")}, 0, alSym("nxt")},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 0, alSym("nxt")},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("cn"), 0},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("cn")},
											32,
											[]any{
												alSym("-"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cn")}, 32},
												1,
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("cur")},
										0,
										alSym("detached"),
									},
									[]any{alSym("set!"), alSym("detached"), alSym("cur")},
									[]any{alSym("set!"), alSym("removed"), []any{alSym("+"), alSym("removed"), 1}},
								},
								[]any{alSym("set!"), alSym("prev"), alSym("cur")},
							},
							[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("removed"), 0},
					[]any{
						alSym("xadd"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_rwatch_cnt"}},
						0,
						[]any{alSym("-"), 0, alSym("removed")},
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("rlk")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("c"), alSym("i64"), alSym("detached")},
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("=="), alSym("is_err"), 0}, 0, 1},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("c"), 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("nxt"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 0},
								},
								[]any{
									alSym("rpid"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 16},
								},
								[]any{
									alSym("wl"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 32},
								},
								[]any{
									alSym("ref"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 40},
								},
								[]any{
									alSym("conn"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 48},
								},
							},
							[]any{alSym("call-void"), "rt_acr_rwatch_free", alSym("c")},
							[]any{
								alSym("call-void"),
								"rt_acr_node_send_down_async",
								alSym("conn"),
								alSym("rpid"),
								alSym("wl"),
								alSym("ref"),
								alSym("rc"),
							},
							[]any{alSym("set!"), alSym("c"), alSym("nxt")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_demonitor",
			[]any{[]any{alSym("ref_val"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 32},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("ref_val")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 0},
					[]any{alSym("ret"), []any{alSym("true")}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ref"), alSym("i64"), []any{alSym("sar"), alSym("w"), 3}}},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("ref"), 0},
						[]any{alSym("ret"), []any{alSym("true")}},
					},
					[]any{alSym("call-void"), "rt_w2p_enter_multicore"},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("self_act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
							[]any{
								alSym("my_lid"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("self_act")}, 0},
									4294967295,
								},
							},
							[]any{
								alSym("node"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_rmon_take_node", alSym("ref"), alSym("my_lid")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("node"), 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("np"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("node")}},
									[]any{alSym("rpid"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("np"), 24}},
									[]any{alSym("tn"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("np"), 32}},
									[]any{alSym("cgen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("np"), 40}},
									[]any{alSym("wn"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("np"), 48}},
								},
								[]any{alSym("call-void"), "rt_acr_rmon_free", alSym("node")},
								[]any{
									alSym("call-void"),
									"rt_acr_node_send_demon_async",
									alSym("rpid"),
									alSym("tn"),
									alSym("wn"),
									alSym("my_lid"),
									alSym("ref"),
									alSym("cgen"),
								},
							},
						},
						[]any{alSym("ret"), []any{alSym("true")}},
					},
				},
			},
		},
	}
}

// Emit the per-word delta pack and relative-word recheck routines for template-delta parked images.
func xaAcrLinksDimgPack() any {
	return []any{[]any{alSym("routine"), "rt_acr_dimg_pack", []any{
		[]any{alSym("p"), alSym("i64")},
		[]any{alSym("n"), alSym("i64")},
		[]any{alSym("bit0"), alSym("i64")},
		[]any{alSym("d"), alSym("i64")},
		[]any{alSym("ctx"), alSym("i64")},
	}, alSym("->"), []any{alSym("i64")}, []any{alSym("attrs"), alSym("noguard")}, []any{alSym("if"), []any{alSym("=="), alSym("d"), 0}, []any{alSym("ret"), 0}}, []any{alSym("let"), []any{
		[]any{
			true,
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 16},
		},
		[]any{alSym("i"), alSym("i64"), 0},
		[]any{alSym("q"), alSym("i64"), alSym("d")},
	}, []any{alSym("while"), []any{alSym("<"), alSym("i"), alSym("n")}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("idx"), alSym("i64"), []any{alSym("+"), alSym("bit0"), alSym("i")}},
			[]any{alSym("sh"), alSym("i64"), []any{alSym("and"), alSym("idx"), 63}},
			[]any{alSym("room"), alSym("i64"), []any{alSym("-"), 64, alSym("sh")}},
			[]any{
				alSym("take"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{alSym("<"), []any{alSym("-"), alSym("n"), alSym("i")}, alSym("room")},
					[]any{alSym("-"), alSym("n"), alSym("i")},
					alSym("room"),
				},
			},
			[]any{
				alSym("msk"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("take"), 64},
					[]any{alSym("-"), []any{alSym("shl"), 1, alSym("take")}, 1},
					-1,
				},
			},
			[]any{
				alSym("wo"),
				alSym("i64"),
				[]any{alSym("+"), true, []any{alSym("shl"), []any{alSym("shr"), alSym("idx"), 6}, 3}},
			},
			[]any{
				alSym("rtw"),
				alSym("i64"),
				[]any{
					alSym("and"),
					[]any{
						alSym("shr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wo")}, 32},
						alSym("sh"),
					},
					alSym("msk"),
				},
			},
			[]any{
				alSym("raw"),
				alSym("i64"),
				[]any{
					alSym("and"),
					[]any{
						alSym("shr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wo")}, 80},
						alSym("sh"),
					},
					alSym("msk"),
				},
			},
			[]any{alSym("mm"), alSym("i64"), 0},
			[]any{alSym("k"), alSym("i64"), 0},
			[]any{
				alSym("pp"),
				alSym("i64"),
				[]any{alSym("+"), alSym("p"), []any{alSym("shl"), alSym("i"), 3}},
			},
			[]any{
				alSym("tp"),
				alSym("i64"),
				[]any{alSym("+"), []any{alSym("+"), true, 176}, []any{alSym("shl"), alSym("idx"), 3}},
			},
			[]any{alSym("bit"), alSym("i64"), 1},
		},
		[]any{
			alSym("while"),
			[]any{alSym("<="), []any{alSym("+"), alSym("k"), 4}, alSym("take")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("pp_p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pp")}},
					[]any{alSym("tp_p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tp")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("or"),
							[]any{
								alSym("or"),
								[]any{
									alSym("xor"),
									[]any{alSym("load"), alSym("i64"), alSym("pp_p"), 0},
									[]any{alSym("load"), alSym("i64"), alSym("tp_p"), 0},
								},
								[]any{
									alSym("xor"),
									[]any{alSym("load"), alSym("i64"), alSym("pp_p"), 8},
									[]any{alSym("load"), alSym("i64"), alSym("tp_p"), 8},
								},
							},
							[]any{
								alSym("or"),
								[]any{
									alSym("xor"),
									[]any{alSym("load"), alSym("i64"), alSym("pp_p"), 16},
									[]any{alSym("load"), alSym("i64"), alSym("tp_p"), 16},
								},
								[]any{
									alSym("xor"),
									[]any{alSym("load"), alSym("i64"), alSym("pp_p"), 24},
									[]any{alSym("load"), alSym("i64"), alSym("tp_p"), 24},
								},
							},
						},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), alSym("pp_p"), 0},
								[]any{alSym("load"), alSym("i64"), alSym("tp_p"), 0},
							},
							[]any{alSym("set!"), alSym("mm"), []any{alSym("or"), alSym("mm"), alSym("bit")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), alSym("pp_p"), 8},
								[]any{alSym("load"), alSym("i64"), alSym("tp_p"), 8},
							},
							[]any{
								alSym("set!"),
								alSym("mm"),
								[]any{alSym("or"), alSym("mm"), []any{alSym("shl"), alSym("bit"), 1}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), alSym("pp_p"), 16},
								[]any{alSym("load"), alSym("i64"), alSym("tp_p"), 16},
							},
							[]any{
								alSym("set!"),
								alSym("mm"),
								[]any{alSym("or"), alSym("mm"), []any{alSym("shl"), alSym("bit"), 2}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), alSym("pp_p"), 24},
								[]any{alSym("load"), alSym("i64"), alSym("tp_p"), 24},
							},
							[]any{
								alSym("set!"),
								alSym("mm"),
								[]any{alSym("or"), alSym("mm"), []any{alSym("shl"), alSym("bit"), 3}},
							},
						},
					},
				},
			},
			[]any{alSym("set!"), alSym("pp"), []any{alSym("+"), alSym("pp"), 32}},
			[]any{alSym("set!"), alSym("tp"), []any{alSym("+"), alSym("tp"), 32}},
			[]any{alSym("set!"), alSym("bit"), []any{alSym("shl"), alSym("bit"), 4}},
			[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 4}},
		},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("k"), alSym("take")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp")}, 0},
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tp")}, 0},
				},
				[]any{alSym("set!"), alSym("mm"), []any{alSym("or"), alSym("mm"), alSym("bit")}},
			},
			[]any{alSym("set!"), alSym("pp"), []any{alSym("+"), alSym("pp"), 8}},
			[]any{alSym("set!"), alSym("tp"), []any{alSym("+"), alSym("tp"), 8}},
			[]any{alSym("set!"), alSym("bit"), []any{alSym("shl"), alSym("bit"), 1}},
			[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("rtw"), 0},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("otop"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 24},
					},
					[]any{
						alSym("pp0"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), []any{alSym("shl"), alSym("i"), 3}}},
					},
					[]any{
						alSym("tp0"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("+"), true, 176}, []any{alSym("shl"), alSym("idx"), 3}},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("rtw"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("rk"), alSym("i64"), []any{alSym("ctz"), alSym("rtw")}},
							[]any{alSym("rb"), alSym("i64"), []any{alSym("shl"), 1, alSym("rk")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("loadx"), alSym("i64"), alSym("pp0"), alSym("rk"), 8, 0},
								[]any{
									alSym("+"),
									[]any{alSym("loadx"), alSym("i64"), alSym("tp0"), alSym("rk"), 8, 0},
									alSym("otop"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("mm"),
								[]any{alSym("and"), alSym("mm"), []any{alSym("xor"), alSym("rb"), -1}},
							},
							[]any{alSym("set!"), alSym("mm"), []any{alSym("or"), alSym("mm"), alSym("rb")}},
						},
						[]any{
							alSym("set!"),
							alSym("rtw"),
							[]any{alSym("and"), alSym("rtw"), []any{alSym("-"), alSym("rtw"), 1}},
						},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("raw"), 0},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("act"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 32},
					},
					[]any{
						alSym("pp0"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), []any{alSym("shl"), alSym("i"), 3}}},
					},
					[]any{
						alSym("tp0"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("+"), true, 176}, []any{alSym("shl"), alSym("idx"), 3}},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("raw"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("rk"), alSym("i64"), []any{alSym("ctz"), alSym("raw")}},
							[]any{alSym("rb"), alSym("i64"), []any{alSym("shl"), 1, alSym("rk")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("loadx"), alSym("i64"), alSym("pp0"), alSym("rk"), 8, 0},
								[]any{
									alSym("+"),
									[]any{alSym("loadx"), alSym("i64"), alSym("tp0"), alSym("rk"), 8, 0},
									alSym("act"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("mm"),
								[]any{alSym("and"), alSym("mm"), []any{alSym("xor"), alSym("rb"), -1}},
							},
							[]any{alSym("set!"), alSym("mm"), []any{alSym("or"), alSym("mm"), alSym("rb")}},
						},
						[]any{
							alSym("set!"),
							alSym("raw"),
							[]any{alSym("and"), alSym("raw"), []any{alSym("-"), alSym("raw"), 1}},
						},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("mm"), 0},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("bp"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 0},
								[]any{alSym("shl"), []any{alSym("shr"), alSym("idx"), 6}, 3},
							},
						},
					},
					[]any{
						alSym("lim"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 8},
					},
					[]any{
						alSym("pp0"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), []any{alSym("shl"), alSym("i"), 3}}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("bp"),
					0,
					[]any{
						alSym("or"),
						[]any{alSym("load"), alSym("i64"), alSym("bp"), 0},
						[]any{alSym("shl"), alSym("mm"), alSym("sh")},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("mm"), 0},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), []any{alSym("+"), alSym("q"), 8}, alSym("lim")},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("q")},
						0,
						[]any{alSym("loadx"), alSym("i64"), alSym("pp0"), []any{alSym("ctz"), alSym("mm")}, 8, 0},
					},
					[]any{alSym("set!"), alSym("q"), []any{alSym("+"), alSym("q"), 8}},
					[]any{
						alSym("set!"),
						alSym("mm"),
						[]any{alSym("and"), alSym("mm"), []any{alSym("-"), alSym("mm"), 1}},
					},
				},
			},
		},
		[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("take")}},
	}}, []any{alSym("ret"), alSym("q")}}}}
}

// Emit the per-word delta unpack and whole-image trial pack for template-delta parked images.
func xaAcrLinksDimgUnpack() any {
	return []any{[]any{alSym("routine"), "rt_acr_dimg_unpack", []any{
		[]any{alSym("p"), alSym("i64")},
		[]any{alSym("n"), alSym("i64")},
		[]any{alSym("bit0"), alSym("i64")},
		[]any{alSym("q0"), alSym("i64")},
		[]any{alSym("ctx"), alSym("i64")},
		[]any{alSym("skipz"), alSym("i64")},
	}, alSym("->"), []any{alSym("i64")}, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let"),
		[]any{
			[]any{
				true,
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 16},
			},
			[]any{alSym("i"), alSym("i64"), 0},
			[]any{alSym("q"), alSym("i64"), alSym("q0")},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("skipz"), 0},
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("n"), 16},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("p")},
					[]any{
						alSym("i64->ptr"),
						[]any{alSym("+"), []any{alSym("+"), true, 176}, []any{alSym("shl"), alSym("bit0"), 3}},
					},
					[]any{alSym("shl"), alSym("n"), 3},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("dst"), alSym("i64"), alSym("p")},
						[]any{
							alSym("src"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), true, 176}, []any{alSym("shl"), alSym("bit0"), 3}},
						},
						[]any{alSym("rem"), alSym("i64"), alSym("n")},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">="), alSym("rem"), 4},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dst")}},
								[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("src")}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("dp"),
								0,
								[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("dp"),
								8,
								[]any{alSym("load"), alSym("i64"), alSym("sp"), 8},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("dp"),
								16,
								[]any{alSym("load"), alSym("i64"), alSym("sp"), 16},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("dp"),
								24,
								[]any{alSym("load"), alSym("i64"), alSym("sp"), 24},
							},
						},
						[]any{alSym("set!"), alSym("dst"), []any{alSym("+"), alSym("dst"), 32}},
						[]any{alSym("set!"), alSym("src"), []any{alSym("+"), alSym("src"), 32}},
						[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 4}},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("rem"), 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("dst")},
							0,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("src")}, 0},
						},
						[]any{alSym("set!"), alSym("dst"), []any{alSym("+"), alSym("dst"), 8}},
						[]any{alSym("set!"), alSym("src"), []any{alSym("+"), alSym("src"), 8}},
						[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 1}},
					},
				},
			},
		},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("i"), alSym("n")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("idx"), alSym("i64"), []any{alSym("+"), alSym("bit0"), alSym("i")}},
					[]any{alSym("sh"), alSym("i64"), []any{alSym("and"), alSym("idx"), 63}},
					[]any{alSym("room"), alSym("i64"), []any{alSym("-"), 64, alSym("sh")}},
					[]any{
						alSym("take"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), []any{alSym("-"), alSym("n"), alSym("i")}, alSym("room")},
							[]any{alSym("-"), alSym("n"), alSym("i")},
							alSym("room"),
						},
					},
					[]any{
						alSym("msk"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("take"), 64},
							[]any{alSym("-"), []any{alSym("shl"), 1, alSym("take")}, 1},
							-1,
						},
					},
					[]any{alSym("widx"), alSym("i64"), []any{alSym("shl"), []any{alSym("shr"), alSym("idx"), 6}, 3}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("+"), true, alSym("widx")}},
					[]any{
						alSym("bw"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{
								alSym("shr"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("+"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 0},
											alSym("widx"),
										},
									},
									0,
								},
								alSym("sh"),
							},
							alSym("msk"),
						},
					},
					[]any{alSym("nbw"), alSym("i64"), []any{alSym("xor"), alSym("bw"), -1}},
					[]any{
						alSym("rtw"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{
								alSym("and"),
								[]any{
									alSym("shr"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wo")}, 32},
									alSym("sh"),
								},
								alSym("msk"),
							},
							alSym("nbw"),
						},
					},
					[]any{
						alSym("raw"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{
								alSym("and"),
								[]any{
									alSym("shr"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wo")}, 80},
									alSym("sh"),
								},
								alSym("msk"),
							},
							alSym("nbw"),
						},
					},
					[]any{
						alSym("pp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), []any{alSym("shl"), alSym("i"), 3}}},
					},
					[]any{
						alSym("tp"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("+"), true, 176}, []any{alSym("shl"), alSym("idx"), 3}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("skipz"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nzw"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{
										alSym("and"),
										[]any{
											alSym("shr"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wo")}, 128},
											alSym("sh"),
										},
										alSym("msk"),
									},
									alSym("nbw"),
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("!="), alSym("nzw"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("k"), alSym("i64"), []any{alSym("ctz"), alSym("nzw")}}},
								[]any{
									alSym("storex"),
									alSym("i64"),
									alSym("pp"),
									alSym("k"),
									8,
									0,
									[]any{alSym("loadx"), alSym("i64"), alSym("tp"), alSym("k"), 8, 0},
								},
								[]any{
									alSym("set!"),
									alSym("nzw"),
									[]any{alSym("and"), alSym("nzw"), []any{alSym("-"), alSym("nzw"), 1}},
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("or"), []any{alSym("or"), alSym("rtw"), alSym("raw")}, alSym("bw")},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("rtw"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("otop"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 24},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("!="), alSym("rtw"), 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("k"), alSym("i64"), []any{alSym("ctz"), alSym("rtw")}}},
										[]any{
											alSym("storex"),
											alSym("i64"),
											alSym("pp"),
											alSym("k"),
											8,
											0,
											[]any{
												alSym("+"),
												[]any{alSym("loadx"), alSym("i64"), alSym("tp"), alSym("k"), 8, 0},
												alSym("otop"),
											},
										},
										[]any{
											alSym("set!"),
											alSym("rtw"),
											[]any{alSym("and"), alSym("rtw"), []any{alSym("-"), alSym("rtw"), 1}},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("raw"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("act"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 32},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("!="), alSym("raw"), 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("k"), alSym("i64"), []any{alSym("ctz"), alSym("raw")}}},
										[]any{
											alSym("storex"),
											alSym("i64"),
											alSym("pp"),
											alSym("k"),
											8,
											0,
											[]any{
												alSym("+"),
												[]any{alSym("loadx"), alSym("i64"), alSym("tp"), alSym("k"), 8, 0},
												alSym("act"),
											},
										},
										[]any{
											alSym("set!"),
											alSym("raw"),
											[]any{alSym("and"), alSym("raw"), []any{alSym("-"), alSym("raw"), 1}},
										},
									},
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("!="), alSym("bw"), 0},
							[]any{
								alSym("storex"),
								alSym("i64"),
								alSym("pp"),
								[]any{alSym("ctz"), alSym("bw")},
								8,
								0,
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("q")}, 0},
							},
							[]any{alSym("set!"), alSym("q"), []any{alSym("+"), alSym("q"), 8}},
							[]any{
								alSym("set!"),
								alSym("bw"),
								[]any{alSym("and"), alSym("bw"), []any{alSym("-"), alSym("bw"), 1}},
							},
						},
					},
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("take")}},
			},
		},
		[]any{alSym("ret"), alSym("q")},
	}}, []any{
		alSym("routine"),
		"rt_acr_dimg_try",
		[]any{
			[]any{true, alSym("i64")},
			[]any{alSym("tc"), alSym("i64")},
			[]any{alSym("srsp"), alSym("i64")},
			[]any{alSym("used"), alSym("i64")},
			[]any{alSym("bm"), alSym("i64")},
			[]any{alSym("nbw"), alSym("i64")},
			[]any{alSym("lim"), alSym("i64")},
			[]any{alSym("otop"), alSym("i64")},
			[]any{alSym("act"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("memset"),
			[]any{alSym("i64->ptr"), alSym("bm")},
			[]any{alSym("trunc"), alSym("i8"), 0},
			[]any{alSym("shl"), alSym("nbw"), 3},
		},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("ctx"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 40}}}},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 0, alSym("bm")},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 8, alSym("lim")},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 16, true},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 24, alSym("otop")},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 32, alSym("act")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("q0"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_acr_dimg_pack",
							[]any{alSym("+"), alSym("tc"), 122880},
							14,
							0,
							[]any{alSym("+"), alSym("bm"), []any{alSym("shl"), alSym("nbw"), 3}},
							alSym("ctx"),
						},
					},
					[]any{
						alSym("q1"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_acr_dimg_pack",
							[]any{alSym("+"), alSym("tc"), 8},
							63,
							14,
							alSym("q0"),
							alSym("ctx"),
						},
					},
					[]any{
						alSym("q2"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_acr_dimg_pack",
							[]any{alSym("+"), alSym("tc"), 63392},
							4,
							77,
							alSym("q1"),
							alSym("ctx"),
						},
					},
					[]any{
						alSym("q3"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_acr_dimg_pack",
							[]any{alSym("+"), alSym("tc"), 65472},
							8,
							81,
							alSym("q2"),
							alSym("ctx"),
						},
					},
					[]any{
						alSym("q4"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_acr_dimg_pack",
							[]any{alSym("+"), alSym("tc"), 69632},
							21,
							89,
							alSym("q3"),
							alSym("ctx"),
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("call"),
						"rt_acr_dimg_pack",
						alSym("srsp"),
						[]any{alSym("shr"), alSym("used"), 3},
						110,
						alSym("q4"),
						alSym("ctx"),
					},
				},
			},
		},
	}}
}

// Emit the lock-free fan-in lane of native main's mailbox: green senders on workers push single immediate words onto
// a Treiber stack instead of contending for main's mailbox lock. Every locked delivery to main first spills the lane
// into the queue, and main takes the lane under its lock only once the queue is empty. The head word packs the
// newest node with the lane depth in bits 48..63; nodes are 16 bytes (+0 next, +8 word) from worker magazines
// (sched TC+127696) refilled from the worker return batch (slot+8) or the shared free stack acr_mlane_free.
func xaAcrLinksMlane() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_mlane_node",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("mw"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
							0,
						},
					},
					[]any{
						alSym("slot"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("mw"), 0},
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mw")}, 48},
								127696,
							},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("slot"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("h"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("h"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("set!"),
								alSym("h"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 8},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("h"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 8, 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 16, 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 24, 0},
								},
								[]any{
									alSym("set!"),
									alSym("h"),
									[]any{
										alSym("xchg"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_mlane_free"}},
										0,
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("h"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("m"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 65536, 3, 34, -1, 0}},
										[]any{alSym("i"), alSym("i64"), 1},
									},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
										[]any{alSym("ret"), 0},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("i"), 4096},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("m"), []any{alSym("shl"), alSym("i"), 4}}},
											0,
											[]any{
												alSym("if"),
												[]any{alSym("<"), alSym("i"), 4095},
												[]any{alSym("+"), alSym("m"), []any{alSym("shl"), []any{alSym("+"), alSym("i"), 1}, 4}},
												0,
											},
										},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("m")},
										0,
										[]any{alSym("+"), alSym("m"), 16},
									},
									[]any{alSym("set!"), alSym("h"), alSym("m")},
								},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("slot")},
						0,
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("h")}, 0},
					},
					[]any{alSym("ret"), alSym("h")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_mlane_free_chain",
			[]any{[]any{alSym("first"), alSym("i64")}, []any{alSym("last"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("fp"), alSym("i64"), []any{alSym("sym-addr"), "acr_mlane_free"}},
					[]any{alSym("done"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), alSym("done"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("old"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("last")}, 0, alSym("old")},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("_seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
							[]any{
								alSym("cas"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("fp")},
								0,
								alSym("old"),
								alSym("first"),
							},
							[]any{alSym("if"), alSym("ok"), []any{alSym("set!"), alSym("done"), 1}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_mlane_push",
			[]any{[]any{alSym("act"), alSym("i64")}, []any{alSym("word"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("impl"), []any{alSym("acr-lib"), []any{alSym("ret"), 0}}},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_sim_seed"}},
						0,
					},
					0,
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("mcap"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_max_mbox"}},
							0,
						},
					},
					[]any{alSym("hp"), alSym("i64"), []any{alSym("sym-addr"), "acr_mlane_head"}},
					[]any{
						alSym("h"),
						alSym("i64"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("mcap"), 65536},
						[]any{
							alSym(">="),
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									[]any{
										alSym("+"),
										[]any{alSym("shr"), alSym("h"), 48},
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 168},
									},
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 224},
								},
								8192,
							},
							alSym("mcap"),
						},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), []any{alSym("shr"), alSym("h"), 48}, 64},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("mlk"), alSym("i64"), []any{alSym("+"), alSym("act"), 64}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mlk")}, 0, 1},
								0,
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sr"),
										alSym("i64"),
										[]any{alSym("call"), "rt_acr_mlane_spill_locked", alSym("act")},
									},
								},
								[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mlk")}, 0, 0},
								[]any{alSym("if"), []any{alSym("<"), alSym("sr"), 0}, []any{alSym("ret"), 0}},
								[]any{
									alSym("set!"),
									alSym("h"),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0},
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), []any{alSym("shr"), alSym("h"), 48}, 4096},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_acr_mlane_node"}},
						[]any{alSym("done"), alSym("i64"), 0},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("n"), 0}, []any{alSym("ret"), 0}},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n")}, 8, alSym("word")},
					[]any{
						alSym("while"),
						[]any{alSym("=="), alSym("done"), 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("n")},
							0,
							[]any{alSym("and"), alSym("h"), 281474976710655},
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
							[]any{
								alSym("cas"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("hp")},
								0,
								alSym("h"),
								[]any{
									alSym("or"),
									alSym("n"),
									[]any{alSym("shl"), []any{alSym("+"), []any{alSym("shr"), alSym("h"), 48}, 1}, 48},
								},
							},
							[]any{
								alSym("if"),
								alSym("ok"),
								[]any{alSym("set!"), alSym("done"), 1},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("h"), alSym("seen")},
									[]any{
										alSym("if"),
										[]any{alSym(">="), []any{alSym("shr"), alSym("h"), 48}, 4096},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("slot"), alSym("i64"), []any{alSym("call"), "rt_acr_mag_slot", 127696}}},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("n")},
												0,
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
											},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0, alSym("n")},
											[]any{alSym("ret"), 0},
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
							[]any{alSym("=="), alSym("h"), 0},
							[]any{
								alSym("!="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 120},
								0,
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 152, 1},
							[]any{alSym("sys-void"), alSym("futex"), []any{alSym("+"), alSym("act"), 152}, 129, 1, 0, 0, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_wake_stats"}},
								0,
							},
							1,
						},
						[]any{alSym("call-void"), "rt_acr_wake_stat_k", 6},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
	}
}

// Emit lock-free per-green-actor immediate fan-in lane (act+152) and worker return-batch helpers.
// local
func xaAcrLinksGlaneRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_mlane_ret_one",
			[]any{[]any{alSym("node"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("mw"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
							0,
						},
					},
					[]any{
						alSym("slot"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("mw"), 0},
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mw")}, 48},
								127696,
							},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("slot"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_mlane_free_chain", alSym("node"), alSym("node")},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("hd"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 8},
						},
						[]any{
							alSym("cnt"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 24},
								1,
							},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("node")}, 0, alSym("hd")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 8, alSym("node")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("hd"), 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 16, alSym("node")},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("cnt"), 256},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("tl"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 16},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 8, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 16, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 24, 0},
							[]any{alSym("call-void"), "rt_acr_mlane_free_chain", alSym("node"), alSym("tl")},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 24, alSym("cnt")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_mlane_free_list",
			[]any{[]any{alSym("first"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("first"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("p"), alSym("i64"), alSym("first")},
					[]any{alSym("last"), alSym("i64"), alSym("first")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("p"), 0},
					[]any{alSym("set!"), alSym("last"), alSym("p")},
					[]any{
						alSym("set!"),
						alSym("p"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
					},
				},
				[]any{alSym("call-void"), "rt_acr_mlane_free_chain", alSym("first"), alSym("last")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_glane_wake",
			[]any{[]any{alSym("act"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("mlk"), alSym("i64"), []any{alSym("+"), alSym("act"), 64}},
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
						alSym("cur_w"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
							0,
						},
					},
					[]any{alSym("w"), alSym("i64"), 0},
					[]any{alSym("need_wake"), alSym("i64"), 0},
					[]any{alSym("wake_peer"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mlk")}, 0, 1},
						0,
					},
					[]any{alSym("call-void"), "rt_spin_lock", alSym("mlk")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 88},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 16},
							4,
						},
						[]any{alSym("!="), alSym("warr"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("widx"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("widx"), 0},
								[]any{
									alSym("=="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 128},
									0,
								},
								[]any{
									alSym("=="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 144},
									0,
								},
								[]any{
									alSym("=="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 16},
									4,
								},
								[]any{
									alSym("=="),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_sim_seed"}},
										0,
									},
									0,
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("tw"),
										alSym("i64"),
										[]any{alSym("+"), alSym("warr"), []any{alSym("*"), alSym("widx"), 192}},
									},
									[]any{
										alSym("tstc"),
										alSym("i64"),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tw")}, 48},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("tstc"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 16, 0},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 128, 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("ir"),
													alSym("i64"),
													[]any{alSym("call"), "rt_acr_inbox_push", alSym("tw"), alSym("act"), 0},
												},
											},
											[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mlk")}, 0, 0},
											[]any{alSym("call-void"), "rt_acr_inbox_wake", alSym("tw"), alSym("ir")},
											[]any{alSym("ret")},
										},
									},
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">="), alSym("widx"), 0},
							[]any{
								alSym("set!"),
								alSym("w"),
								[]any{alSym("+"), alSym("warr"), []any{alSym("*"), alSym("widx"), 192}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, 1},
									0,
								},
								[]any{alSym("call-void"), "rt_spin_lock", alSym("w")},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("widx2"),
										alSym("i64"),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 8},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("widx2"), alSym("widx")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 16},
												4,
											},
											[]any{
												alSym("progn"),
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 144},
														0,
													},
													[]any{alSym("call-void"), "rt_acr_timer_remove_locked", alSym("w"), alSym("act")},
												},
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 16, 0},
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 128, 0},
												[]any{alSym("call-void"), "rt_acr_runq_push_locked", alSym("w"), alSym("act")},
												[]any{alSym("set!"), alSym("wake_peer"), 1},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("w"), alSym("cur_w")},
													[]any{
														alSym("set!"),
														alSym("need_wake"),
														[]any{alSym("call"), "rt_acr_claim_worker_wake_ex", alSym("w")},
													},
												},
											},
										},
										[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, 0},
										[]any{alSym("break")},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, 0},
										[]any{alSym("set!"), alSym("widx"), alSym("widx2")},
									},
								},
							},
						},
					},
				},
				[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mlk")}, 0, 0},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("need_wake"), 0},
					[]any{alSym("call-void"), "rt_acr_signal_worker", alSym("w"), alSym("need_wake")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("wake_peer"), 0},
						[]any{alSym("=="), alSym("need_wake"), 0},
					},
					[]any{alSym("call-void"), "rt_acr_wake_sleeping_peer", alSym("w")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_glane_push",
			[]any{[]any{alSym("act"), alSym("i64")}, []any{alSym("word"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("impl"), []any{alSym("acr-lib"), []any{alSym("ret"), 0}}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("mcap"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_max_mbox"}},
							0,
						},
					},
					[]any{alSym("hp"), alSym("i64"), []any{alSym("+"), alSym("act"), 152}},
					[]any{
						alSym("h"),
						alSym("i64"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("h"), 1}, 0},
					[]any{alSym("ret"), -3},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("and"), alSym("h"), 2}, 0},
						[]any{alSym("<"), alSym("mcap"), 65536},
						[]any{alSym(">="), []any{alSym("shr"), alSym("h"), 48}, 4096},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("dm"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("shr"), alSym("h"), 48},
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 168},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), []any{alSym("+"), alSym("dm"), 12288}, alSym("mcap")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("plen"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 112},
											0,
										},
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 224},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym(">="),
									[]any{alSym("+"), []any{alSym("+"), alSym("dm"), alSym("plen")}, 8192},
									alSym("mcap"),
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
							alSym("mw"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
								0,
							},
						},
						[]any{
							alSym("slot"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("mw"), 0},
								[]any{
									alSym("+"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mw")}, 48},
									127696,
								},
								0,
							},
						},
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("slot"), 0},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
								0,
							},
						},
						[]any{alSym("done"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("n"), 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("slot")},
							0,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n")}, 0},
						},
						[]any{alSym("set!"), alSym("n"), []any{alSym("call"), "rt_acr_mlane_node"}},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("n"), 0}, []any{alSym("ret"), 0}},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n")}, 8, alSym("word")},
					[]any{
						alSym("while"),
						[]any{alSym("=="), alSym("done"), 0},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("h"), 3}, 2},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("n")},
									0,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0, alSym("n")},
								[]any{
									alSym("ret"),
									[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("h"), 1}, 0}, -3, 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), []any{alSym("shr"), alSym("h"), 48}, 4096},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("n")},
									0,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0, alSym("n")},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("n")},
							0,
							[]any{alSym("and"), alSym("h"), 281474976710652},
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
							[]any{
								alSym("cas"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("hp")},
								0,
								alSym("h"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), alSym("n"), 2},
									[]any{alSym("shl"), []any{alSym("+"), []any{alSym("shr"), alSym("h"), 48}, 1}, 48},
								},
							},
							[]any{
								alSym("if"),
								alSym("ok"),
								[]any{alSym("set!"), alSym("done"), 1},
								[]any{
									alSym("progn"),
									[]any{alSym("spin-hint")},
									[]any{alSym("set!"), alSym("h"), alSym("seen")},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 16},
							4,
						},
						[]any{alSym("call-void"), "rt_acr_glane_wake", alSym("act")},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_glane_spill_locked",
			[]any{[]any{alSym("act"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("hp"), alSym("i64"), []any{alSym("+"), alSym("act"), 152}},
					[]any{
						alSym("h0"),
						alSym("i64"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("shr"), alSym("h0"), 48}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("h0"), 1}, 0},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("c"),
							alSym("i64"),
							[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0, 2},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("shr"), alSym("c"), 48}, 0},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rem"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_acr_mlane_append_chain",
									alSym("act"),
									[]any{alSym("call"), "rt_acr_mlane_reverse", []any{alSym("and"), alSym("c"), 281474976710652}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("rem"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_mlane_free_list", alSym("rem")},
								[]any{alSym("ret"), -2},
							},
						},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
	}
}

// Emit batched worker local ID allocation and worker send-target cache helpers.
// local
func xaAcrLinksFastHelpers() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_alloc_lid",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{
						alSym(">"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_live_actors"}},
							0,
						},
						256,
					},
					[]any{
						alSym("=="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_sim_seed"}},
							0,
						},
						0,
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("mw"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
								0,
							},
						},
						[]any{
							alSym("slot"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("mw"), 0},
								[]any{
									alSym("+"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mw")}, 48},
									127552,
								},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("slot"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("cur"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
								},
								[]any{
									alSym("end"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("cur"), alSym("end")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("slot")},
										0,
										[]any{alSym("+"), alSym("cur"), 1},
									},
									[]any{alSym("ret"), alSym("cur")},
								},
							},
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
											[]any{alSym("g"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("ap"), 0}},
											[]any{
												alSym("base"),
												alSym("i64"),
												[]any{alSym("if"), []any{alSym("<"), alSym("g"), 2}, 2, alSym("g")},
											},
										},
										[]any{alSym("if"), []any{alSym("u>="), alSym("base"), 4294967230}, []any{alSym("break")}},
										[]any{
											alSym("let-mv"),
											[]any{[]any{alSym("_old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
											[]any{
												alSym("cas"),
												alSym("i64"),
												alSym("ap"),
												0,
												alSym("g"),
												[]any{alSym("+"), alSym("base"), 64},
											},
											[]any{
												alSym("if"),
												alSym("ok"),
												[]any{
													alSym("progn"),
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("slot")},
														0,
														[]any{alSym("+"), alSym("base"), 1},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("slot")},
														8,
														[]any{alSym("+"), alSym("base"), 64},
													},
													[]any{alSym("ret"), alSym("base")},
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
			[]any{alSym("tailcall"), "rt_w2p_alloc_local_id"},
		},
		[]any{
			alSym("routine"),
			"rt_acr_wsc_set",
			[]any{
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("act"), alSym("i64")},
				[]any{alSym("lid"), alSym("i64")},
			},
			alSym("->"),
			nil,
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
						alSym("old"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127536}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("old"), alSym("act")},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_desc_release", alSym("act")},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127536}},
					0,
					alSym("act"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127544}},
					0,
					alSym("lid"),
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("old"), 0},
					[]any{alSym("call-void"), "rt_acr_desc_release", alSym("old")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_wsc_clear",
			[]any{[]any{alSym("stc"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("old"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127536}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("old"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127536}},
							0,
							0,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127544}},
							0,
							0,
						},
						[]any{alSym("call-void"), "rt_acr_desc_release", alSym("old")},
					},
				},
			},
		},
	}
}

// Emit zero-GC scheduler-side direct park evacuation for small pid/pair-only nurseries (inverse of park_heap_direct).
// local
func xaAcrLinksParkDirect() any {
	return []any{[]any{
		alSym("routine"),
		"rt_acr_nursery_direct_p",
		[]any{
			[]any{alSym("tc"), alSym("i64")},
			[]any{alSym("cns"), alSym("i64")},
			[]any{alSym("used"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("<"), alSym("used"), 0},
				[]any{alSym(">"), alSym("used"), 128},
				[]any{alSym("!="), []any{alSym("and"), alSym("used"), 7}, 0},
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("tp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tc")}}},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 40}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 64}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 72}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 96}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 104}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 112}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 128}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 200}, 0},
					[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("tp"), 272}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 280}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 320}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 400}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 480}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 65496}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 69648}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 69720}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 70056}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 73696}, 0},
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("tp"), 73704}, 0},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("p"), alSym("i64"), alSym("cns")},
				[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("cns"), alSym("used")}},
			},
			[]any{
				alSym("while"),
				[]any{alSym("u<"), alSym("p"), alSym("end")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("h"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("h"), 4168},
						[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 16}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("h"), 6152},
							[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 24}},
							[]any{alSym("ret"), 0},
						},
					},
				},
			},
			[]any{alSym("ret"), []any{alSym("if"), []any{alSym("=="), alSym("p"), alSym("end")}, 1, 0}},
		},
	}, []any{alSym("routine"), "rt_acr_park_evac_direct", []any{[]any{alSym("act"), alSym("i64")}, []any{alSym("atc"), alSym("i64")}}, alSym("->"), []any{alSym("i64")}, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("stk"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 40},
			},
			[]any{
				alSym("ssz"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 48},
			},
			[]any{
				alSym("srsp"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 24},
			},
			[]any{
				alSym("top"),
				alSym("i64"),
				[]any{alSym("+"), []any{alSym("+"), alSym("stk"), alSym("ssz")}, 2560},
			},
			[]any{alSym("cns"), alSym("i64"), []any{alSym("+"), alSym("top"), 896}},
			[]any{
				alSym("nsz"),
				alSym("i64"),
				[]any{
					alSym("load-acq"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nursery_bytes"}},
					0,
				},
			},
			[]any{
				alSym("x64"),
				alSym("i64"),
				[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 0}, 1, 0},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("=="), alSym("stk"), 0},
				[]any{alSym("=="), alSym("srsp"), 0},
				[]any{alSym("=="), alSym("atc"), []any{alSym("+"), alSym("stk"), alSym("ssz")}},
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("atc")}, 16},
					alSym("cns"),
				},
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("atc")}, 24},
					[]any{alSym("+"), alSym("cns"), alSym("nsz")},
				},
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("atc")}, 120},
					[]any{alSym("+"), alSym("cns"), alSym("nsz")},
				},
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("atc")}, 136},
					512,
				},
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("atc")}, 344},
					0,
				},
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("atc")}, 352},
					0,
				},
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("atc")}, 360},
					0,
				},
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("atc")}, 376},
					0,
				},
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("atc")}, 384},
					0,
				},
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("atc")}, 392},
					0,
				},
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("sv"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("atc"), 122920}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("u<"), alSym("sv"), alSym("srsp")},
					[]any{alSym("u>"), []any{alSym("+"), alSym("sv"), 48}, alSym("top")},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 0},
						0,
					},
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 8},
						0,
					},
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 16},
						0,
					},
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 24},
						0,
					},
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 32},
						0,
					},
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sv")}, 40},
						0,
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("hp_off"),
					alSym("i64"),
					[]any{alSym("if"), []any{alSym("!="), alSym("x64"), 0}, 24, 80},
				},
				[]any{
					alSym("saved_hp"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("srsp"), alSym("hp_off")}},
						0,
					},
				},
				[]any{alSym("hlen"), alSym("i64"), []any{alSym("-"), alSym("saved_hp"), alSym("cns")}},
				[]any{alSym("stk_u"), alSym("i64"), []any{alSym("-"), alSym("top"), alSym("srsp")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<="), alSym("stk_u"), 0},
					[]any{alSym(">"), []any{alSym("+"), 96, alSym("stk_u")}, 2048},
					[]any{alSym("!="), []any{alSym("and"), alSym("stk_u"), 7}, 0},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("call"), "rt_acr_nursery_direct_p", alSym("atc"), alSym("cns"), alSym("hlen")},
					0,
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("soff"),
						alSym("i64"),
						[]any{alSym("+"), 64, []any{alSym("and"), []any{alSym("+"), alSym("hlen"), 15}, -16}},
					},
					[]any{
						alSym("hkey"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("shl"), alSym("stk_u"), 16}, alSym("hlen")},
					},
					[]any{alSym("hc"), alSym("i64"), []any{alSym("call"), "rt_acr_dimg_hint", alSym("hkey"), 32}},
					[]any{
						alSym("cls"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("hc"), 32},
							alSym("hc"),
							[]any{
								alSym("shr"),
								[]any{
									alSym("-"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), alSym("soff"), []any{alSym("call"), "rt_acr_park_snap_bytes", alSym("atc")}},
										alSym("stk_u"),
									},
									1,
								},
								6,
							},
						},
					},
					[]any{
						alSym("blk"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("cls"), 31},
							[]any{alSym("call"), "rt_acr_cblk_alloc", alSym("cls")},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("blk"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("hlen"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("hb"), alSym("i64"), []any{alSym("+"), alSym("blk"), 64}},
							[]any{alSym("delta"), alSym("i64"), []any{alSym("-"), alSym("hb"), alSym("cns")}},
							[]any{
								alSym("rs"),
								alSym("i64"),
								[]any{alSym("+"), alSym("srsp"), []any{alSym("if"), []any{alSym("!="), alSym("x64"), 0}, 0, 16}},
							},
							[]any{
								alSym("fp"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), alSym("srsp"), []any{alSym("if"), []any{alSym("!="), alSym("x64"), 0}, 40, 0}},
									},
									0,
								},
							},
						},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), alSym("hb")},
							[]any{alSym("i64->ptr"), alSym("cns")},
							alSym("hlen"),
						},
						[]any{
							alSym("call-void"),
							"rt_acr_rebase_range",
							alSym("rs"),
							[]any{alSym("+"), alSym("rs"), []any{alSym("if"), []any{alSym("!="), alSym("x64"), 0}, 16, 32}},
							alSym("cns"),
							alSym("hlen"),
							alSym("delta"),
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("x64"), 0},
							[]any{
								alSym("call-void"),
								"rt_acr_rebase_range",
								[]any{alSym("+"), alSym("srsp"), 32},
								[]any{alSym("+"), alSym("srsp"), 40},
								alSym("cns"),
								alSym("hlen"),
								alSym("delta"),
							},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("fp"), 0},
								[]any{alSym("=="), []any{alSym("and"), alSym("fp"), 7}, 0},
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
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("fp"), 8}},
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym(">"), alSym("n"), 0}, []any{alSym("<"), alSym("n"), 65536}},
									[]any{
										alSym("call-void"),
										"rt_acr_rebase_range",
										[]any{alSym("-"), alSym("fp"), []any{alSym("shl"), []any{alSym("+"), alSym("n"), 1}, 3}},
										[]any{alSym("-"), alSym("fp"), 8},
										alSym("cns"),
										alSym("hlen"),
										alSym("delta"),
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("fp"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0},
							},
						},
						[]any{
							alSym("call-void"),
							"rt_acr_rebase_range",
							[]any{alSym("+"), alSym("atc"), 232},
							[]any{alSym("+"), alSym("atc"), 264},
							alSym("cns"),
							alSym("hlen"),
							alSym("delta"),
						},
						[]any{
							alSym("call-void"),
							"rt_acr_rebase_range",
							[]any{alSym("+"), alSym("atc"), 65480},
							[]any{alSym("+"), alSym("atc"), 65488},
							alSym("cns"),
							alSym("hlen"),
							alSym("delta"),
						},
						[]any{
							alSym("call-void"),
							"rt_acr_rebase_range",
							[]any{alSym("+"), alSym("atc"), 69744},
							[]any{alSym("+"), alSym("atc"), 69800},
							alSym("cns"),
							alSym("hlen"),
							alSym("delta"),
						},
						[]any{
							alSym("call-void"),
							"rt_acr_rebase_pairs",
							alSym("hb"),
							[]any{alSym("+"), alSym("hb"), alSym("hlen")},
							alSym("cns"),
							alSym("hlen"),
							alSym("delta"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("srsp"), alSym("hp_off")}},
							0,
							alSym("cns"),
						},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 0, alSym("cls")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 8, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 16, alSym("hlen")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 24, 0},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("blk")},
					56,
					[]any{
						alSym("or"),
						alSym("hkey"),
						[]any{alSym("if"), []any{alSym("<"), alSym("hc"), 32}, []any{alSym("shl"), 1, 40}, 0},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 248, alSym("blk")},
				[]any{alSym("ret"), alSym("blk")},
			},
		},
	}}}
}

// Emit frameless leaf local green immediate delivery and dTLB-clean recv-match stash helpers.
// local
func xaAcrLinksFastMsg() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_deliver_imm_wake", alList(alList(alSym("cur_w"), alSym("i64")), alList(alSym("mlk"), alSym("i64")), alList(alSym("old_rn"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("if"), alList(alSym("!="), alSym("old_rn"), 0), alList(alSym("progn"), alUnquote(xaAcrClPushPubForm(alSym("cur_w"), alSym("old_rn"), nil)), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("mlk")), 0, 0), alList(alSym("call-void"), "rt_acr_wake_sleeping_peer", alSym("cur_w")), alList(alSym("ret"), 1))), alList(alSym("call-void"), "rt_acr_signal_sleeping_peer", alSym("cur_w")), alList(alSym("ret"), 1)), alList(alSym("routine"), "rt_acr_deliver_imm_fast", alList(alList(alSym("act"), alSym("i64")), alList(alSym("payload"), alSym("i64")), alList(alSym("cur_w"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("if"), alList(alSym("or"), alList(alSym("=="), alSym("cur_w"), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_glane_any")), 0), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_sim_seed")), 0), 0), alList(alSym("<="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_max_mbox")), 0), 1), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cur_w")), 80), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cur_w")), 8), 0)), alList(alSym("tailcall"), "rt_acr_deliver_msg", alSym("act"), alSym("payload"), 1)), alList(alSym("let"), alList(alList(alSym("cl_em0"), alSym("i64"), 0)), alUnquote(xaAcrClOwnerEmptyForm(alSym("cur_w"), alSym("cl_em0"))), alList(alSym("if"), alList(alSym("=="), alSym("cl_em0"), 0), alList(alSym("tailcall"), "rt_acr_deliver_msg", alSym("act"), alSym("payload"), 1))), alList(alSym("let"), alList(alList(alSym("mlk"), alSym("i64"), alList(alSym("+"), alSym("act"), 64))), alList(alSym("if"), alList(alSym("!="), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("mlk")), 0, 1), 0), alList(alSym("tailcall"), "rt_acr_deliver_msg", alSym("act"), alSym("payload"), 1)), alList(alSym("let"), alList(alList(alSym("btc"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 32))), alList(alSym("if"), alList(alSym("or"), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 88), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 16), 4), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 168), 0), alList(alSym("and"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 112), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 224), 0)), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 144), 0), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 128), -2), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 8), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cur_w")), 72)), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 152), 0), alList(alSym("=="), alSym("btc"), 0), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 24), 0), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 248), 0), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("btc"), 122960)), 0), 0)), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("mlk")), 0, 0), alList(alSym("tailcall"), "rt_acr_deliver_msg", alSym("act"), alSym("payload"), 1))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 16, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("btc"), 122960)), 0, alList(alSym("xor"), alSym("payload"), 3)), alList(alSym("let"), alList(alList(alSym("old_rn"), alSym("i64"), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cur_w")), 80, alSym("act")))), alList(alSym("if"), alList(alSym("!="), alSym("old_rn"), 0), alList(alSym("tailcall"), "rt_acr_deliver_imm_wake", alSym("cur_w"), alSym("mlk"), alSym("old_rn"))), alList(alSym("let"), alList(alList(alSym("wake_i"), alSym("i64"), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_nappers")), 0), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_sleepers")), 0), 0)), 1, 0))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("mlk")), 0, 0), alList(alSym("if"), alList(alSym("!="), alSym("wake_i"), 0), alList(alSym("tailcall"), "rt_acr_deliver_imm_wake", alSym("cur_w"), 0, 0)), alList(alSym("ret"), 1)))))), alList(alSym("routine"), "rt_acr_recv_stash_take", nil, alSym("->"), alList(alSym("val")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alList(alSym("tc-load"), alSym("sandbox")), 2), alList(alSym("=="), alList(alSym("and"), alList(alSym("tc-load"), alSym("caps-mask")), 32), 0)), alList(alSym("tailcall"), "rt_w2p_sb_cap_err_val")), alList(alSym("if"), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("tc-load"), alSym("base")), 122968)), 0), 0), alList(alSym("ret"), alList(nil))), alList(alSym("let"), alList(alList(alSym("st"), alSym("val"), alList(alSym("tc-load"), alSym("root-stash")))), alList(alSym("tc-store"), alSym("root-stash"), alList(nil)), alList(alSym("ret"), alList(alSym("if"), alList(alSym("=="), alList(alSym("val->i64"), alSym("st")), 0), alList(nil), alSym("st"))))), alList(alSym("routine"), "rt_acr_recv_stash_put", alList(alList(alSym("lst"), alSym("val"))), alSym("->"), alList(alSym("val")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alList(alSym("tc-load"), alSym("sandbox")), 2), alList(alSym("=="), alList(alSym("and"), alList(alSym("tc-load"), alSym("caps-mask")), 32), 0)), alList(alSym("tailcall"), "rt_w2p_sb_cap_err_val")), alList(alSym("let"), alList(alList(alSym("tc"), alSym("i64"), alList(alSym("tc-load"), alSym("base")))), alList(alSym("if"), alList(alSym("!="), alList(alSym("val->i64"), alSym("lst")), 7), alList(alSym("progn"), alList(alSym("if"), alList(alSym("!="), alList(alSym("and"), alList(alSym("val->i64"), alSym("lst")), 7), 1), alList(alSym("tailcall"), "rt_w2p_err_type_val")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 122968)), 0, 1), alList(alSym("let"), alList(alList(alSym("ad"), alSym("i64"), alList(alSym("tc-load"), alSym("arena-depth")))), alList(alSym("if"), alList(alSym(">"), alSym("ad"), 0), alList(alSym("let"), alList(alList(alSym("obj"), alSym("i64"), alList(alSym("-"), alList(alSym("val->i64"), alSym("lst")), 1)), alList(alSym("a0"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 63424)), 0)), alList(alSym("cur_hp"), alSym("i64"), alList(alSym("hp-get")))), alList(alSym("if"), alList(alSym("and"), alList(alSym("u>="), alSym("obj"), alSym("a0")), alList(alSym("u<"), alSym("obj"), alSym("cur_hp"))), alList(alSym("let"), alList(alList(alSym("top"), alSym("ptr"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("+"), alSym("tc"), 63424), alList(alSym("shl"), alList(alSym("-"), alSym("ad"), 1), 5))))), alList(alSym("store"), alSym("i64"), alSym("top"), 16, alList(alSym("or"), alList(alSym("load"), alSym("i64"), alSym("top"), 16), 1))))))))), alList(alSym("if"), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 122968)), 0), 0), alList(alSym("tc-store"), alSym("root-stash"), alSym("lst"))), alList(alSym("ret"), alList(nil)))), alList(alSym("routine"), "rt_acr_pool_lock", alList(alList(alSym("lk"), alSym("i64"))), alSym("->"), nil, alList(alSym("attrs"), alSym("noguard")), alList(alSym("let"), alList(alList(alSym("lp"), alSym("ptr"), alList(alSym("i64->ptr"), alSym("lk")))), alList(alSym("if"), alList(alSym("=="), alList(alSym("xchg"), alSym("i64"), alSym("lp"), 0, 1), 0), alList(alSym("ret"))), alList(alSym("let"), alList(alList(alSym("sp"), alSym("i64"), 0)), alList(alSym("while"), alList(alSym("=="), 1, 1), alList(alSym("while"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alSym("lp"), 0), 0), alList(alSym("set!"), alSym("sp"), alList(alSym("+"), alSym("sp"), 1)), alList(alSym("if"), alList(alSym(">="), alSym("sp"), 64), alList(alSym("progn"), alList(alSym("sys-void"), alSym("sched_yield")), alList(alSym("set!"), alSym("sp"), 0)), alList(alSym("spin-hint")))), alList(alSym("if"), alList(alSym("=="), alList(alSym("xchg"), alSym("i64"), alSym("lp"), 0, 1), 0), alList(alSym("ret")))))))))
}

// Emit native-main actor bootstrap and current-actor lookup (shared by xa-acr-rt-core-routines).
func xaAcrRtCoreMainActor() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_no_thp_main",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("linux-kernel"),
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 123000}},
						0,
						1,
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
							[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
								[]any{
									alSym("rb"),
									alSym("i64"),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_nur_rsv_base"}},
										0,
									},
								},
								[]any{
									alSym("re"),
									alSym("i64"),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_nur_rsv_end"}},
										0,
									},
								},
								[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
								[]any{alSym("oe"), alSym("i64"), []any{alSym("tc-load"), alSym("old-end")}},
								[]any{alSym("as"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-start")}},
								[]any{alSym("ae"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-end")}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("rb"), 0},
									[]any{alSym("=="), alSym("rb"), alSym("ns")},
									[]any{alSym("u>"), alSym("re"), alSym("rb")},
								},
								[]any{
									alSym("sys-void"),
									alSym("madvise"),
									alSym("rb"),
									[]any{alSym("-"), alSym("re"), alSym("rb")},
									15,
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("as"), 1}, 0},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("sb"), alSym("i64"), []any{alSym("and"), alSym("as"), -2}},
										[]any{alSym("rr"), alSym("i64"), []any{alSym("-"), alSym("ae"), alSym("sb")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym("!="), alSym("os"), 0}, []any{alSym("u>"), alSym("rr"), 0}},
										[]any{alSym("sys-void"), alSym("madvise"), alSym("os"), alSym("rr"), 15},
									},
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym("!="), alSym("sb"), 0}, []any{alSym("u>"), alSym("rr"), 0}},
										[]any{alSym("sys-void"), alSym("madvise"), alSym("sb"), alSym("rr"), 15},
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
										alSym("sys-void"),
										alSym("madvise"),
										alSym("os"),
										[]any{alSym("-"), alSym("oe"), alSym("os")},
										15,
									},
								},
							},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_ensure_main",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("mp"), alSym("i64"), []any{alSym("sym-addr"), "acr_main_act"}},
					[]any{
						alSym("cur"),
						alSym("i64"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mp")}, 0},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("cur"), 0}, []any{alSym("ret"), alSym("cur")}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_main_lock"}}},
					[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
					[]any{
						alSym("set!"),
						alSym("cur"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mp")}, 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("cur"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
							[]any{alSym("ret"), alSym("cur")},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_desc_alloc"}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("act"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
								[]any{alSym("call-void"), "rt_gc_oom"},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("ap"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("act")}}},
							[]any{alSym("store"), alSym("i64"), alSym("ap"), 0, 1},
							[]any{alSym("store"), alSym("i64"), alSym("ap"), 8, -1},
							[]any{alSym("store"), alSym("i64"), alSym("ap"), 16, 7},
							[]any{alSym("store"), alSym("i64"), alSym("ap"), 32, 0},
							[]any{alSym("store-rel"), alSym("i64"), alSym("ap"), 88, 1},
							[]any{alSym("store"), alSym("val"), alSym("ap"), 104, []any{nil}},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("tk"), alSym("i64"), []any{alSym("tc-load"), alSym("thread-kind")}}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("tk"), 4294967295}, 0},
								[]any{
									alSym("let"),
									[]any{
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
									[]any{
										alSym("tc-store"),
										alSym("thread-kind"),
										[]any{alSym("or"), []any{alSym("shl"), alSym("nid"), 32}, 1},
									},
								},
							},
						},
						[]any{alSym("call-void"), "rt_acr_tbl_insert", alSym("act")},
						[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mp")}, 0, alSym("act")},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
						[]any{alSym("call-void"), "rt_acr_no_thp_main"},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_msg_cap"}},
									0,
								},
								0,
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("mdef"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 1024, 4096},
									},
									[]any{
										alSym("mcap"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_acr_parse_env_u64",
											[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_env_msg_pool_cap"}},
											23,
											alSym("mdef"),
											0,
											65536,
										},
									},
								},
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_msg_cap"}},
									0,
									[]any{alSym("+"), alSym("mcap"), 1},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("<="),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_old_pool_cap"}},
									0,
								},
								0,
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ocap"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_acr_parse_env_u64",
											[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_env_old_pool_cap"}},
											23,
											67108864,
											0,
											1073741824,
										},
									},
								},
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_old_pool_cap"}},
									0,
									[]any{alSym("+"), alSym("ocap"), 1},
								},
							},
						},
						[]any{alSym("ret"), alSym("act")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_current_actor",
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
				[]any{alSym("if"), []any{alSym("!="), alSym("act"), 0}, []any{alSym("ret"), alSym("act")}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122896}},
								0,
							},
							0,
						},
						[]any{
							alSym("and"),
							[]any{alSym("!="), []any{alSym("tc-load"), alSym("thread-kind")}, 0},
							[]any{
								alSym("!="),
								[]any{alSym("and"), []any{alSym("tc-load"), alSym("thread-kind")}, 4294967295},
								1,
							},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_not_actor"}},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{alSym("tailcall"), "rt_acr_ensure_main"},
			},
		},
	}
}

// Emit rt_acr_stpl_alloc with mmap outside acr_stpl_lock so 128..256 workers never convoy on first detach.
func xaAcrLinksStplAlloc() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_stpl_alloc",
			[]any{[]any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_stpl_lock"}},
					[]any{alSym("r"), alSym("i64"), 0},
					[]any{alSym("drop_m"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_acr_pool_lock", alSym("lk")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("p"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_stpl_ptr"}},
								0,
							},
						},
						[]any{
							alSym("e"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_stpl_end"}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("p"), 0},
							[]any{alSym("u>"), []any{alSym("+"), alSym("p"), alSym("sz")}, alSym("e")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("<"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_stpl_bytes"}},
									0,
								},
								4194304,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("m"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 65536, 3, 34, -1, 0}}},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
										[]any{alSym("ret"), 0},
									},
									[]any{alSym("call-void"), "rt_acr_pool_lock", alSym("lk")},
									[]any{
										alSym("set!"),
										alSym("p"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_stpl_ptr"}},
											0,
										},
									},
									[]any{
										alSym("set!"),
										alSym("e"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_stpl_end"}},
											0,
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("p"), 0},
											[]any{alSym("u<="), []any{alSym("+"), alSym("p"), alSym("sz")}, alSym("e")},
										},
										[]any{alSym("set!"), alSym("drop_m"), alSym("m")},
										[]any{
											alSym("if"),
											[]any{
												alSym("<"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_stpl_bytes"}},
													0,
												},
												4194304,
											},
											[]any{
												alSym("progn"),
												[]any{
													alSym("impl"),
													[]any{alSym("acr-lib"), []any{alSym("call-void"), "rt_acr_lib_track", alSym("m"), 65536}},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_stpl_bytes"}},
													0,
													[]any{
														alSym("+"),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_stpl_bytes"}},
															0,
														},
														65536,
													},
												},
												[]any{alSym("set!"), alSym("p"), alSym("m")},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_stpl_end"}},
													0,
													[]any{alSym("+"), alSym("m"), 65536},
												},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("drop_m"), alSym("m")},
												[]any{alSym("set!"), alSym("p"), 0},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("p"), 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("p"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_stpl_ptr"}},
								0,
								[]any{alSym("+"), alSym("p"), alSym("sz")},
							},
							[]any{alSym("set!"), alSym("r"), alSym("p")},
						},
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("drop_m"), 0},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("drop_m"), 65536},
				},
				[]any{alSym("ret"), alSym("r")},
			},
		},
	}
}

// Emit static .data globals for the grown-nursery slab pool, chunk-grow serialization and idle-trim hysteresis.
func xaAcrLinksDataIr(acc any) any {
	return xaAsm(
		acc,
		label("acr_slab_growing"),
		quadData(0),
		label("acr_tcp_growing"),
		quadData(0),
		label("acr_slab_act"),
		quadData(0),
		label("acr_slab_trim_seen"),
		quadData(0),
		label("acr_slab_trim_ns"),
		quadData(0),
		label("acr_cap_act"),
		quadData(0),
		label("acr_cap_trim_seen"),
		quadData(0),
		label("acr_cap_trim_ns"),
		quadData(0),
		label("acr_nur_pool_lock"),
		quadData(0),
		label("acr_nur_pool_free"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_nur_pool_cnt"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_nur_pool_cap"),
		quadData(0),
		label("acr_nur_pool_bytes"),
		quadData(0),
		label("acr_nur_bkt_act"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_nur_bkt_seen"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
		label("acr_nur_bkt_ns"),
		quadData(0),
		quadData(0),
		quadData(0),
		quadData(0),
	)
}

// Return the static .data labels emitted by xa-acr-links-data-ir.
func xaAcrLinksDataLabels() any {
	return []any{
		"acr_slab_growing",
		"acr_tcp_growing",
		"acr_slab_act",
		"acr_slab_trim_seen",
		"acr_slab_trim_ns",
		"acr_cap_act",
		"acr_cap_trim_seen",
		"acr_cap_trim_ns",
		"acr_nur_pool_lock",
		"acr_nur_pool_free",
		"acr_nur_pool_cnt",
		"acr_nur_pool_cap",
		"acr_nur_pool_bytes",
		"acr_nur_bkt_act",
		"acr_nur_bkt_seen",
		"acr_nur_bkt_ns",
	}
}

// Emit grown-nursery pool allocation and release (32K, 64K, 128K, 256K; lock-free worker mags at TC+130176).
// local
func xaAcrLinksNurPoolCore() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_nur_bucket",
			[]any{[]any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("sz"), 32768}, []any{alSym("ret"), 0}},
			[]any{alSym("if"), []any{alSym("=="), alSym("sz"), 65536}, []any{alSym("ret"), 1}},
			[]any{alSym("if"), []any{alSym("=="), alSym("sz"), 131072}, []any{alSym("ret"), 2}},
			[]any{alSym("if"), []any{alSym("=="), alSym("sz"), 262144}, []any{alSym("ret"), 3}},
			[]any{alSym("ret"), -1},
		},
		[]any{
			alSym("routine"),
			"rt_acr_nur_pool_cap",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("<"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_pool_cap"}},
						0,
					},
					0,
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("<="),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_pool_cap"}},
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
						alSym("bud"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_budget"}},
							0,
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("bud"), 33554432},
						33554432,
						[]any{alSym("if"), []any{alSym(">"), alSym("bud"), 268435456}, 268435456, alSym("bud")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_nur_pool_reserve",
			[]any{[]any{alSym("sz"), alSym("i64")}, []any{alSym("cap"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("bp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_pool_bytes"}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("cur"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("bp"), 0}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("cur"), 0},
								[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), alSym("sz")}, alSym("cap")},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("_old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
							[]any{
								alSym("cas"),
								alSym("i64"),
								alSym("bp"),
								0,
								alSym("cur"),
								[]any{alSym("+"), alSym("cur"), alSym("sz")},
							},
							[]any{alSym("if"), alSym("ok"), []any{alSym("ret"), 1}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_nur_alloc",
			[]any{[]any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("b"), alSym("i64"), []any{alSym("call"), "rt_acr_nur_bucket", alSym("sz")}},
					[]any{
						alSym("cap"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("b"), 0},
							[]any{alSym("call"), "rt_acr_nur_pool_cap"},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym(">="), alSym("b"), 0}, []any{alSym(">"), alSym("cap"), 0}},
					[]any{
						alSym("progn"),
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("mslot"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_acr_mag_slot",
										[]any{alSym("+"), 130176, []any{alSym("shl"), alSym("b"), 4}},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("mslot"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("hd"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 0},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("hd"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("mslot")},
												0,
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("mslot")},
												8,
												[]any{
													alSym("-"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 8},
													1,
												},
											},
											[]any{alSym("ret"), alSym("hd")},
										},
									},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_nur_pool_lock"}},
								[]any{
									alSym("fp"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("sym-addr"), "acr_nur_pool_free"},
										[]any{alSym("shl"), alSym("b"), 3},
									},
								},
								[]any{
									alSym("cp"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("sym-addr"), "acr_nur_pool_cnt"},
										[]any{alSym("shl"), alSym("b"), 3},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0},
									0,
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lk")}, 0, 1},
											0,
										},
										[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("hd"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("hd"), 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("fp")},
													0,
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("cp")},
													0,
													[]any{
														alSym("-"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cp")}, 0},
														1,
													},
												},
												[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lk")}, 0, 0},
												[]any{
													alSym("xadd"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_pool_bytes"}},
													0,
													[]any{alSym("-"), 0, alSym("sz")},
												},
												[]any{
													alSym("xadd"),
													alSym("i64"),
													[]any{
														alSym("i64->ptr"),
														[]any{
															alSym("+"),
															[]any{alSym("sym-addr"), "acr_nur_bkt_act"},
															[]any{alSym("shl"), alSym("b"), 3},
														},
													},
													0,
													1,
												},
												[]any{alSym("ret"), alSym("hd")},
											},
										},
									},
									[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lk")}, 0, 0},
								},
							},
						},
						[]any{
							alSym("xadd"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{
									alSym("+"),
									[]any{alSym("sym-addr"), "acr_nur_bkt_act"},
									[]any{alSym("shl"), alSym("b"), 3},
								},
							},
							0,
							1,
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("sys"), alSym("mmap"), 0, alSym("sz"), 3, 34, -1, 0}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_nur_free",
			[]any{[]any{alSym("p"), alSym("i64")}, []any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("p"), 0}, []any{alSym("<="), alSym("sz"), 0}},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("b"), alSym("i64"), []any{alSym("call"), "rt_acr_nur_bucket", alSym("sz")}},
					[]any{
						alSym("cap"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("b"), 0},
							[]any{alSym("call"), "rt_acr_nur_pool_cap"},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym(">="), alSym("b"), 0}, []any{alSym(">"), alSym("cap"), 0}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("mslot"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_acr_mag_slot",
									[]any{alSym("+"), 130176, []any{alSym("shl"), alSym("b"), 4}},
								},
							},
							[]any{alSym("wcap"), alSym("i64"), []any{alSym("shr"), 8, alSym("b")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("mslot"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("cnt"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 8},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("cnt"), alSym("wcap")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("p")},
											0,
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 0},
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 0, alSym("p")},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("mslot")},
											8,
											[]any{alSym("+"), alSym("cnt"), 1},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("cnt"), []any{alSym("if"), []any{alSym("=="), alSym("b"), 0}, 1, 0}},
											[]any{
												alSym("xadd"),
												alSym("i64"),
												[]any{
													alSym("i64->ptr"),
													[]any{
														alSym("+"),
														[]any{alSym("sym-addr"), "acr_nur_bkt_act"},
														[]any{alSym("shl"), alSym("b"), 3},
													},
												},
												0,
												1,
											},
										},
										[]any{alSym("ret")},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("call"), "rt_acr_nur_pool_reserve", alSym("sz"), alSym("cap")},
								0,
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_nur_pool_lock"}},
									[]any{
										alSym("fp"),
										alSym("i64"),
										[]any{
											alSym("+"),
											[]any{alSym("sym-addr"), "acr_nur_pool_free"},
											[]any{alSym("shl"), alSym("b"), 3},
										},
									},
									[]any{
										alSym("cp"),
										alSym("i64"),
										[]any{
											alSym("+"),
											[]any{alSym("sym-addr"), "acr_nur_pool_cnt"},
											[]any{alSym("shl"), alSym("b"), 3},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lk")}, 0, 1},
										0,
									},
									[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("p")},
									0,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0, alSym("p")},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("cp")},
									0,
									[]any{
										alSym("+"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cp")}, 0},
										1,
									},
								},
								[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lk")}, 0, 0},
								[]any{
									alSym("xadd"),
									alSym("i64"),
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("+"),
											[]any{alSym("sym-addr"), "acr_nur_bkt_act"},
											[]any{alSym("shl"), alSym("b"), 3},
										},
									},
									0,
									1,
								},
								[]any{alSym("ret")},
							},
						},
					},
				},
				[]any{alSym("sys-void"), alSym("munmap"), alSym("p"), alSym("sz")},
				[]any{alSym("ret")},
			},
		},
	}
}

// Emit grown-nursery pool idle trimming (250 ms hysteresis) and --lib no-TC drain.
// local
func xaAcrLinksNurPoolMaint() any {
	return []any{[]any{
		alSym("routine"),
		"rt_acr_nur_keep_floor",
		nil,
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("pcap"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_pool_cap"}},
						0,
					},
				},
			},
			[]any{alSym("ret"), []any{alSym("if"), []any{alSym("<="), alSym("pcap"), 16}, 0, 2097152}},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_nur_bkt_idle",
		[]any{[]any{alSym("b"), alSym("i64")}, []any{alSym("now"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("o"), alSym("i64"), []any{alSym("shl"), alSym("b"), 3}},
				[]any{
					alSym("act"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("sym-addr"), "acr_nur_bkt_act"}, alSym("o")},
						},
						0,
					},
				},
				[]any{
					alSym("sp"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("sym-addr"), "acr_nur_bkt_seen"}, alSym("o")},
				},
				[]any{
					alSym("tp"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("sym-addr"), "acr_nur_bkt_ns"}, alSym("o")},
				},
				[]any{
					alSym("ts"),
					alSym("i64"),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tp")}, 0},
				},
			},
			[]any{alSym("if"), []any{alSym("<="), alSym("now"), 0}, []any{alSym("ret"), 1}},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("ts"), 0},
					[]any{
						alSym("!="),
						alSym("act"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
					},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0, alSym("act")},
					[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tp")}, 0, alSym("now")},
					[]any{alSym("ret"), 0},
				},
			},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym(">="), []any{alSym("-"), alSym("now"), alSym("ts")}, 250000000},
					1,
					0,
				},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_nur_trim_due",
		nil,
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("keep_b"), alSym("i64"), []any{alSym("call"), "rt_acr_nur_keep_floor"}},
				[]any{
					alSym("bytes"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_pool_bytes"}},
						0,
					},
				},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("keep_b"), 0}, []any{alSym("ret"), 0}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("b"), alSym("i64"), 0}, []any{alSym("ts"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("b"), 4},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("bt"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("+"),
											[]any{alSym("sym-addr"), "acr_nur_bkt_ns"},
											[]any{alSym("shl"), alSym("b"), 3},
										},
									},
									0,
								},
							},
							[]any{
								alSym("ms"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_acr_mag_slot",
									[]any{alSym("+"), 130176, []any{alSym("shl"), alSym("b"), 4}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("bt"), 0},
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("ts"), 0},
									[]any{alSym("<"), alSym("bt"), alSym("ts")},
								},
								[]any{
									alSym("or"),
									[]any{
										alSym("and"),
										[]any{alSym(">"), alSym("bytes"), alSym("keep_b")},
										[]any{
											alSym("!="),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{
													alSym("i64->ptr"),
													[]any{
														alSym("+"),
														[]any{alSym("sym-addr"), "acr_nur_pool_cnt"},
														[]any{alSym("shl"), alSym("b"), 3},
													},
												},
												0,
											},
											0,
										},
									},
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("ms"), 0},
										[]any{
											alSym(">"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ms")}, 8},
											[]any{alSym("if"), []any{alSym("=="), alSym("b"), 0}, 1, 0},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("ts"), alSym("bt")},
						},
					},
					[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("ts"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}},
						[]any{alSym("due"), alSym("i64"), []any{alSym("+"), alSym("ts"), 251000000}},
					},
					[]any{alSym("if"), []any{alSym("<="), alSym("now"), 0}, []any{alSym("ret"), 0}},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("due"), alSym("now")},
							alSym("due"),
							[]any{alSym("+"), alSym("now"), 10000000},
						},
					},
				},
			},
		},
	}, []any{alSym("routine"), "rt_acr_nur_pool_trim_idle", []any{
		[]any{alSym("w"), alSym("i64")},
		[]any{alSym("wseq_s"), alSym("i64")},
		[]any{alSym("dl"), alSym("i64")},
		[]any{alSym("epfd"), alSym("i64")},
	}, alSym("->"), nil, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("keep_b"), alSym("i64"), []any{alSym("call"), "rt_acr_nur_keep_floor"}},
			[]any{alSym("ba"), alSym("i64"), []any{alSym("sym-addr"), "acr_nur_pool_bytes"}},
			[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_nur_pool_lock"}},
			[]any{alSym("now"), alSym("i64"), 0},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("!="), alSym("keep_b"), 0},
				[]any{
					alSym("<="),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ba")}, 0},
					alSym("keep_b"),
				},
			},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("w"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("has_m"), alSym("i64"), 0}, []any{alSym("bm"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("bm"), 4},
							[]any{
								alSym("if"),
								[]any{
									alSym(">"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{
											alSym("i64->ptr"),
											[]any{
												alSym("+"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48},
												[]any{alSym("+"), 130176, []any{alSym("shl"), alSym("bm"), 4}},
											},
										},
										8,
									},
									[]any{alSym("if"), []any{alSym("=="), alSym("bm"), 0}, 1, 0},
								},
								[]any{alSym("set!"), alSym("has_m"), 1},
							},
							[]any{alSym("set!"), alSym("bm"), []any{alSym("+"), alSym("bm"), 1}},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("has_m"), 0}, []any{alSym("ret")}},
					},
					[]any{alSym("ret")},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("keep_b"), 0},
			[]any{alSym("set!"), alSym("now"), []any{alSym("call"), "rt_acr_now_ns"}},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("!="), alSym("w"), 0},
				[]any{alSym("or"), []any{alSym("=="), alSym("keep_b"), 0}, []any{alSym("!="), alSym("now"), 0}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("b"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("b"), 4},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("mslot"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48},
									[]any{alSym("+"), 130176, []any{alSym("shl"), alSym("b"), 4}},
								},
							},
							[]any{alSym("sz"), alSym("i64"), []any{alSym("shl"), 32768, alSym("b")}},
							[]any{
								alSym("mkeep"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("keep_b"), 0}, []any{alSym(">"), alSym("b"), 0}},
									0,
									1,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym(">"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 8},
									alSym("mkeep"),
								},
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("keep_b"), 0},
									[]any{alSym("!="), []any{alSym("call"), "rt_acr_nur_bkt_idle", alSym("b"), alSym("now")}, 0},
								},
							},
							[]any{
								alSym("while"),
								[]any{
									alSym("and"),
									[]any{
										alSym(">"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 8},
										alSym("mkeep"),
									},
									[]any{
										alSym("!="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 0},
										0,
									},
									[]any{
										alSym("=="),
										[]any{
											alSym("call"),
											"rt_acr_slab_reclaim_yield",
											alSym("w"),
											alSym("wseq_s"),
											alSym("dl"),
											alSym("epfd"),
										},
										0,
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("hd"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 0},
										},
										[]any{
											alSym("nx"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0},
										},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 0, alSym("nx")},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("mslot")},
										8,
										[]any{
											alSym("-"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 8},
											1,
										},
									},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("hd"), alSym("sz")},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
				},
			},
		},
		[]any{
			alSym("while"),
			[]any{
				alSym(">"),
				[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ba")}, 0},
				alSym("keep_b"),
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("w"), 0},
					[]any{
						alSym("!="),
						[]any{
							alSym("call"),
							"rt_acr_slab_reclaim_yield",
							alSym("w"),
							alSym("wseq_s"),
							alSym("dl"),
							alSym("epfd"),
						},
						0,
					},
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("b"), alSym("i64"), 3}, []any{alSym("popped"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym(">="), alSym("b"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("sz"), alSym("i64"), []any{alSym("shl"), 32768, alSym("b")}},
							[]any{
								alSym("fp"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("sym-addr"), "acr_nur_pool_free"},
									[]any{alSym("shl"), alSym("b"), 3},
								},
							},
							[]any{
								alSym("cp"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("sym-addr"), "acr_nur_pool_cnt"},
									[]any{alSym("shl"), alSym("b"), 3},
								},
							},
							[]any{alSym("batch"), alSym("i64"), 0},
							[]any{alSym("n"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("!="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0},
									0,
								},
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("keep_b"), 0},
									[]any{alSym("!="), []any{alSym("call"), "rt_acr_nur_bkt_idle", alSym("b"), alSym("now")}, 0},
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lk")}, 0, 1},
										0,
									},
									[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("cur_b"),
											alSym("i64"),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ba")}, 0},
										},
										[]any{
											alSym("cur"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0},
										},
										[]any{
											alSym("cnt"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cp")}, 0},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("w"), 0},
											[]any{
												alSym("=="),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 32},
												alSym("wseq_s"),
											},
										},
										[]any{
											alSym("while"),
											[]any{
												alSym("and"),
												[]any{alSym(">"), alSym("cur_b"), alSym("keep_b")},
												[]any{alSym("!="), alSym("cur"), 0},
												[]any{alSym("<"), alSym("n"), 8},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("nx"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
													},
												},
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0, alSym("batch")},
												[]any{alSym("set!"), alSym("batch"), alSym("cur")},
												[]any{alSym("set!"), alSym("cur"), alSym("nx")},
												[]any{alSym("set!"), alSym("cnt"), []any{alSym("-"), alSym("cnt"), 1}},
												[]any{alSym("set!"), alSym("cur_b"), []any{alSym("-"), alSym("cur_b"), alSym("sz")}},
												[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
											},
										},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0, alSym("cur")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cp")}, 0, alSym("cnt")},
								},
								[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lk")}, 0, 0},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("n"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("xadd"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("ba")},
											0,
											[]any{alSym("-"), 0, []any{alSym("*"), alSym("n"), alSym("sz")}},
										},
										[]any{alSym("set!"), alSym("popped"), []any{alSym("+"), alSym("popped"), alSym("n")}},
										[]any{
											alSym("while"),
											[]any{alSym("!="), alSym("batch"), 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("nx"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("batch")}, 0},
													},
												},
												[]any{alSym("sys-void"), alSym("munmap"), alSym("batch"), alSym("sz")},
												[]any{alSym("set!"), alSym("batch"), alSym("nx")},
											},
										},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("b"), []any{alSym("-"), alSym("b"), 1}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("popped"), 0}, []any{alSym("ret")}},
			},
		},
	}}, []any{
		alSym("routine"),
		"rt_acr_nur_pool_drain",
		nil,
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("lp"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_pool_lock"}},
				},
				[]any{alSym("fbase"), alSym("i64"), []any{alSym("sym-addr"), "acr_nur_pool_free"}},
				[]any{alSym("cbase"), alSym("i64"), []any{alSym("sym-addr"), "acr_nur_pool_cnt"}},
				[]any{alSym("hds"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
				[]any{alSym("b"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("!="), []any{alSym("xchg"), alSym("i64"), alSym("lp"), 0, 1}, 0},
				[]any{
					alSym("while"),
					[]any{alSym("!="), []any{alSym("load-acq"), alSym("i64"), alSym("lp"), 0}, 0},
					[]any{alSym("spin-hint")},
				},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("b"), 4},
				[]any{
					alSym("storex"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("hds")},
					alSym("b"),
					8,
					0,
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("fbase"), []any{alSym("shl"), alSym("b"), 3}}},
						0,
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("fbase"), []any{alSym("shl"), alSym("b"), 3}}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cbase"), []any{alSym("shl"), alSym("b"), 3}}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{
						alSym("i64->ptr"),
						[]any{
							alSym("+"),
							[]any{alSym("sym-addr"), "acr_nur_bkt_seen"},
							[]any{alSym("shl"), alSym("b"), 3},
						},
					},
					0,
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								[]any{alSym("sym-addr"), "acr_nur_bkt_act"},
								[]any{alSym("shl"), alSym("b"), 3},
							},
						},
						0,
					},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{
						alSym("i64->ptr"),
						[]any{
							alSym("+"),
							[]any{alSym("sym-addr"), "acr_nur_bkt_ns"},
							[]any{alSym("shl"), alSym("b"), 3},
						},
					},
					0,
					0,
				},
				[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_pool_bytes"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_pool_cap"}},
				0,
				-1,
			},
			[]any{alSym("store-rel"), alSym("i64"), alSym("lp"), 0, 0},
			[]any{alSym("set!"), alSym("b"), 0},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("b"), 4},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cur"),
							alSym("i64"),
							[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hds")}, alSym("b"), 8, 0},
						},
						[]any{alSym("sz"), alSym("i64"), []any{alSym("shl"), 32768, alSym("b")}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("cur"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nx"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								},
							},
							[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("cur"), alSym("sz")},
							[]any{alSym("set!"), alSym("cur"), alSym("nx")},
						},
					},
				},
				[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
			},
			[]any{alSym("ret")},
		},
	}}
}

// Emit idle-trim hysteresis for slab slots/TC batches (20 ms), capture blocks (250 ms), and combined trim deadline.
// local
func xaAcrLinksSlabHyst() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_slab_trim_ready",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("<="),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_pool_cap"}},
						0,
					},
					16,
				},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("act"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_act"}},
							0,
						},
					},
					[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}},
					[]any{
						alSym("ts"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_trim_ns"}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("<="), alSym("now"), 0}, []any{alSym("ret"), 1}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("ts"), 0},
						[]any{
							alSym("!="),
							alSym("act"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_trim_seen"}},
								0,
							},
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_trim_seen"}},
							0,
							alSym("act"),
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_trim_ns"}},
							0,
							alSym("now"),
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym(">="), []any{alSym("-"), alSym("now"), alSym("ts")}, 20000000},
						1,
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_slab_trim_due",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("pcap"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_pool_cap"}},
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
					[]any{
						alSym("keep"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("pcap"), 16},
							0,
							[]any{alSym("if"), []any{alSym(">"), alSym("nw"), 16}, []any{alSym("shl"), alSym("nw"), 2}, 64},
						},
					},
					[]any{
						alSym("ts"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_trim_ns"}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("ts"), 0}, []any{alSym("<="), alSym("pcap"), 16}},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{
							alSym("<="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_warm_count"}},
								0,
							},
							alSym("keep"),
						},
						[]any{
							alSym("=="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_batches"}},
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
						[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}},
						[]any{alSym("due"), alSym("i64"), []any{alSym("+"), alSym("ts"), 21000000}},
					},
					[]any{alSym("if"), []any{alSym("<="), alSym("now"), 0}, []any{alSym("ret"), 0}},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("due"), alSym("now")},
							alSym("due"),
							[]any{alSym("+"), alSym("now"), 10000000},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_cap_trim_ready",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("<="),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_pool_cap"}},
						0,
					},
					16,
				},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("act"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_cap_act"}},
							0,
						},
					},
					[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}},
					[]any{
						alSym("ts"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_cap_trim_ns"}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("<="), alSym("now"), 0}, []any{alSym("ret"), 1}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("ts"), 0},
						[]any{
							alSym("!="),
							alSym("act"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_cap_trim_seen"}},
								0,
							},
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_cap_trim_seen"}},
							0,
							alSym("act"),
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_cap_trim_ns"}},
							0,
							alSym("now"),
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym(">="), []any{alSym("-"), alSym("now"), alSym("ts")}, 250000000},
						1,
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_cap_trim_due",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("pcap"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_pool_cap"}},
							0,
						},
					},
					[]any{
						alSym("ts"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_cap_trim_ns"}},
							0,
						},
					},
					[]any{alSym("ms"), alSym("i64"), []any{alSym("call"), "rt_acr_mag_slot", 127520}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("ts"), 0}, []any{alSym("<="), alSym("pcap"), 16}},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{
							alSym("<="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_cap_cnt"}},
								0,
							},
							4,
						},
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("ms"), 0},
							[]any{
								alSym("<="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ms")}, 8},
								4,
							},
						},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}},
						[]any{alSym("due"), alSym("i64"), []any{alSym("+"), alSym("ts"), 251000000}},
					},
					[]any{alSym("if"), []any{alSym("<="), alSym("now"), 0}, []any{alSym("ret"), 0}},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("due"), alSym("now")},
							alSym("due"),
							[]any{alSym("+"), alSym("now"), 10000000},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_all_trim_due",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("best"), alSym("i64"), []any{alSym("call"), "rt_acr_msg_trim_due"}},
					[]any{alSym("d1"), alSym("i64"), []any{alSym("call"), "rt_acr_old_trim_due"}},
					[]any{alSym("d2"), alSym("i64"), []any{alSym("call"), "rt_acr_nur_trim_due"}},
					[]any{alSym("d3"), alSym("i64"), []any{alSym("call"), "rt_acr_slab_trim_due"}},
					[]any{alSym("d4"), alSym("i64"), []any{alSym("call"), "rt_acr_cap_trim_due"}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("d1"), 0},
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("best"), 0},
							[]any{alSym("<"), alSym("d1"), alSym("best")},
						},
					},
					[]any{alSym("set!"), alSym("best"), alSym("d1")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("d2"), 0},
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("best"), 0},
							[]any{alSym("<"), alSym("d2"), alSym("best")},
						},
					},
					[]any{alSym("set!"), alSym("best"), alSym("d2")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("d3"), 0},
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("best"), 0},
							[]any{alSym("<"), alSym("d3"), alSym("best")},
						},
					},
					[]any{alSym("set!"), alSym("best"), alSym("d3")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("d4"), 0},
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("best"), 0},
							[]any{alSym("<"), alSym("d4"), alSym("best")},
						},
					},
					[]any{alSym("set!"), alSym("best"), alSym("d4")},
				},
				[]any{alSym("ret"), alSym("best")},
			},
		},
	}
}

// Return the shared lock-free Treiber MPSC inbox CAS push form (sets res_sym to 1 on 0->non-empty, 2 otherwise).
// local
func xaAcrLinksInboxPushForm(stc_sym any, act_sym any, ld_sym any, res_sym any) any {
	return alQuasiquote(alList(alSym("progn"), alList(alSym("if"), alList(alSym("!="), alUnquote(ld_sym), 0), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(stc_sym), 130312)), 0, alUnquote(ld_sym))), alList(alSym("let*"), alList(alList(alSym("hp"), alSym("i64"), alList(alSym("+"), alUnquote(stc_sym), 130304)), alList(alSym("old"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("hp")), 0))), alList(alSym("while"), alList(alSym("=="), 1, 1), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(act_sym)), 56, alSym("old")), alList(alSym("let-mv"), alList(alList(alSym("seen"), alSym("i64")), alList(alSym("ok"), alSym("b1"))), alList(alSym("cas"), alSym("i64"), alList(alSym("i64->ptr"), alSym("hp")), 0, alSym("old"), alUnquote(act_sym)), alList(alSym("if"), alSym("ok"), alList(alSym("progn"), alList(alSym("set!"), alUnquote(res_sym), alList(alSym("if"), alList(alSym("=="), alSym("old"), 0), 1, 2)), alList(alSym("break")))), alList(alSym("spin-hint")), alList(alSym("set!"), alSym("old"), alSym("seen")))))))
}

// Emit lock-free intrusive MPSC remote inbox push, wake, owner drain, and work-stealing routines (sched TC +130304/+130312).
// local
func xaAcrLinksInboxCore() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_inbox_push", alList(alList(alSym("w"), alSym("i64")), alList(alSym("act"), alSym("i64")), alList(alSym("ld"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("let"), alList(alList(alSym("stc"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 48)), alList(alSym("ires"), alSym("i64"), -1)), alList(alSym("if"), alList(alSym("=="), alSym("stc"), 0), alList(alSym("ret"), -1)), alUnquote(xaAcrLinksInboxPushForm(alSym("stc"), alSym("act"), alSym("ld"), alSym("ires"))), alList(alSym("ret"), alSym("ires")))), alList(alSym("routine"), "rt_acr_inbox_wake", alList(alList(alSym("w"), alSym("i64")), alList(alSym("ires"), alSym("i64"))), alSym("->"), nil, alList(alSym("attrs"), alSym("noguard")), alList(alSym("if"), alList(alSym("<="), alSym("ires"), 0), alList(alSym("ret"))), alList(alSym("fence")), alList(alSym("let"), alList(alList(alSym("need"), alSym("i64"), 0)), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 176), 0), alList(alSym("set!"), alSym("need"), alList(alSym("call"), "rt_acr_claim_worker_wake_ex", alSym("w")))), alList(alSym("if"), alList(alSym("!="), alSym("need"), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_acr_signal_worker", alSym("w"), alSym("need")), alList(alSym("ret")))), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_sleepers")), 0), 0), alList(alSym("call-void"), "rt_acr_signal_sleeping_peer", alSym("w"))))), alList(alSym("routine"), "rt_acr_inbox_drain", alList(alList(alSym("w"), alSym("i64")), alList(alSym("tc"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("let"), alList(alList(alSym("hp"), alSym("i64"), alList(alSym("+"), alSym("tc"), 130304))), alList(alSym("if"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("hp")), 0), 0), alList(alSym("ret"), 0)), alList(alSym("let"), alList(alList(alSym("raw"), alSym("i64"), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("hp")), 0, 0))), alList(alSym("if"), alList(alSym("=="), alSym("raw"), 0), alList(alSym("ret"), 0)), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 130312)), 0), 0), alList(alSym("let"), alList(alList(alSym("ld"), alSym("i64"), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 130312)), 0, 0))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 127576)), 0, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 127576)), 0), alSym("ld"))))), alList(alSym("let"), alList(alList(alSym("prev"), alSym("i64"), 0), alList(alSym("p"), alSym("i64"), alSym("raw")), alList(alSym("cnt"), alSym("i64"), 0)), alList(alSym("while"), alList(alSym("!="), alSym("p"), 0), alList(alSym("let"), alList(alList(alSym("nx"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("p")), 56))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("p")), 56, alSym("prev")), alList(alSym("set!"), alSym("prev"), alSym("p")), alList(alSym("set!"), alSym("p"), alSym("nx")), alList(alSym("set!"), alSym("cnt"), alList(alSym("+"), alSym("cnt"), 1)))), alList(alSym("let*"), alList(alList(alSym("first"), alSym("i64"), alSym("prev")), alList(alSym("rest"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("first")), 56))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("first")), 56, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("first")), 16, 1), alList(alSym("if"), alList(alSym("=="), alSym("rest"), 0), alList(alSym("progn"), alList(alSym("if"), alList(alSym("and"), alList(alSym("<="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 128064)), 0), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 128072)), 0)), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 152), 0)), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 160, 1)), alList(alSym("ret"), alSym("first")))), alList(alSym("let*"), alList(alList(alSym("cl_b"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 128064)), 0)), alList(alSym("cl_t"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 128072)), 0))), alList(alSym("if"), alList(alSym("<"), alList(alSym("-"), 256, alList(alSym("-"), alSym("cl_b"), alSym("cl_t"))), alList(alSym("-"), alSym("cnt"), 1)), alList(alSym("progn"), alList(alSym("set!"), alSym("cl_t"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 127936)), 0)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 128072)), 0, alSym("cl_t")))), alList(alSym("let"), alList(alList(alSym("room"), alSym("i64"), alList(alSym("-"), 256, alList(alSym("-"), alSym("cl_b"), alSym("cl_t")))), alList(alSym("pushed"), alSym("i64"), 0)), alList(alSym("while"), alList(alSym("and"), alList(alSym("!="), alSym("rest"), 0), alList(alSym("<"), alSym("pushed"), alSym("room"))), alList(alSym("let"), alList(alList(alSym("nx2"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("rest")), 56))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("rest")), 56, 0), alList(alSym("storex"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 128128)), alList(alSym("and"), alList(alSym("+"), alSym("cl_b"), alSym("pushed")), 255), 8, 0, alSym("rest")), alList(alSym("set!"), alSym("pushed"), alList(alSym("+"), alSym("pushed"), 1)), alList(alSym("set!"), alSym("rest"), alSym("nx2")))), alList(alSym("if"), alList(alSym(">"), alSym("pushed"), 0), alList(alSym("let"), alList(alList(alSym("nb"), alSym("i64"), alList(alSym("+"), alSym("cl_b"), alSym("pushed")))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 128064)), 0, alSym("nb")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 128000)), 0, alSym("nb")))))), alList(alSym("if"), alList(alSym("!="), alSym("rest"), 0), alList(alSym("let"), alList(alList(alSym("rtail"), alSym("i64"), alSym("rest")), alList(alSym("rcnt"), alSym("i64"), 1)), alList(alSym("while"), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("rtail")), 56), 0), alList(alSym("set!"), alSym("rtail"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("rtail")), 56)), alList(alSym("set!"), alSym("rcnt"), alList(alSym("+"), alSym("rcnt"), 1))), alList(alSym("if"), alList(alSym("!="), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 0, 1), 0), alList(alSym("call-void"), "rt_spin_lock", alSym("w"))), alList(alSym("let"), alList(alList(alSym("tl"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 16))), alList(alSym("if"), alList(alSym("=="), alSym("tl"), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 8, alSym("rest")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tl")), 56, alSym("rest"))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 16, alSym("rtail")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 152, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 152), alSym("rcnt")))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 0, 0))), alList(alSym("fence")), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_sleepers")), 0), 0), alList(alSym("call-void"), "rt_acr_wake_sleeping_peer", alSym("w"))), alList(alSym("ret"), alSym("first"))))))), alList(alSym("routine"), "rt_acr_inbox_steal", alList(alList(alSym("w"), alSym("i64")), alList(alSym("wid"), alSym("i64")), alList(alSym("victim"), alSym("i64")), alList(alSym("v_stc"), alSym("i64")), alList(alSym("snap"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("let"), alList(alList(alSym("raw"), alSym("i64"), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("v_stc"), 130304)), 0, 0))), alList(alSym("if"), alList(alSym("=="), alSym("raw"), 0), alList(alSym("ret"), 0)), alList(alSym("let"), alList(alList(alSym("prev"), alSym("i64"), 0), alList(alSym("p"), alSym("i64"), alSym("raw")), alList(alSym("got"), alSym("i64"), 0)), alList(alSym("while"), alList(alSym("!="), alSym("p"), 0), alList(alSym("let"), alList(alList(alSym("nx"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("p")), 56))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("p")), 8, alSym("wid")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("p")), 56, alSym("prev")), alList(alSym("set!"), alSym("prev"), alSym("p")), alList(alSym("set!"), alSym("p"), alSym("nx")), alList(alSym("set!"), alSym("got"), alList(alSym("+"), alSym("got"), 1)))), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("v_stc"), 127944)), 0, alSym("got")), alList(alSym("let"), alList(alList(alSym("ldp"), alSym("i64"), alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 48), 127576))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ldp")), 0, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ldp")), 0), alSym("got")))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("snap")), 8, 0), alList(alSym("let*"), alList(alList(alSym("first"), alSym("i64"), alSym("prev")), alList(alSym("rest"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("first")), 56))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("first")), 56, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("first")), 16, 1), alList(alSym("while"), alList(alSym("!="), alSym("rest"), 0), alList(alSym("let"), alList(alList(alSym("nx2"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("rest")), 56))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("rest")), 56, 0), alUnquote(xaAcrClPushPubForm(alSym("w"), alSym("rest"), nil)), alList(alSym("set!"), alSym("rest"), alSym("nx2")))), alList(alSym("if"), alList(alSym(">"), alSym("got"), 1), alList(alSym("call-void"), "rt_acr_wake_sleeping_peer", alSym("w"))), alList(alSym("ret"), alSym("first"))))))))
}

// Emit lock-free remote delivery wake and spawn enqueue helpers using the MPSC remote inbox.
// local
func xaAcrLinksInboxOps() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_deliver_remote_lf", alList(alList(alSym("act"), alSym("i64")), alList(alSym("mlk"), alSym("i64")), alList(alSym("w"), alSym("i64")), alList(alSym("cur_w"), alSym("i64")), alList(alSym("cur_act"), alSym("i64")), alList(alSym("can_direct"), alSym("i64")), alList(alSym("payload"), alSym("i64")), alList(alSym("offload"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("let"), alList(alList(alSym("steal_en"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_steal_enabled")), 0)), alList(alSym("tw"), alSym("i64"), alSym("w")), alList(alSym("ld"), alSym("i64"), 0)), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alSym("offload"), 0), alList(alSym("!="), alSym("cur_act"), 0), alList(alSym("!="), alSym("cur_w"), 0), alList(alSym("!="), alSym("steal_en"), 0), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cur_w")), 80), 0), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cur_w")), 8), 0)), alList(alSym("let"), alList(alList(alSym("cl_em"), alSym("i64"), 0), alList(alSym("w_stc"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 48))), alUnquote(xaAcrClOwnerEmptyForm(alSym("cur_w"), alSym("cl_em"))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("cl_em"), 0), alList(alSym("!="), alSym("w_stc"), 0)), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 16, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 128, 0), alList(alSym("if"), alList(alSym("!="), alSym("can_direct"), 0), alList(alSym("let"), alList(alList(alSym("btc"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 32))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("btc"), 0), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 24), 0), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 248), 0), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("btc"), 122960)), 0), 0)), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("btc"), 122960)), 0, alList(alSym("xor"), alSym("payload"), 3)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 200, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 168, 0))))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 8, alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cur_w")), 72)), alList(alSym("let"), alList(alList(alSym("ldp"), alSym("i64"), alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cur_w")), 48), 127576))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ldp")), 0, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ldp")), 0), 1))), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("w_stc"), 127944)), 0, 1), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 56, 0), alList(alSym("let"), alList(alList(alSym("old_rn"), alSym("i64"), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cur_w")), 80, alSym("act")))), alList(alSym("if"), alList(alSym("!="), alSym("old_rn"), 0), alUnquote(xaAcrClPushPubForm(alSym("cur_w"), alSym("old_rn"), nil))), alList(alSym("let"), alList(alList(alSym("wake_i"), alSym("i64"), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_nappers")), 0), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_sleepers")), 0), 0)), 1, 0))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("mlk")), 0, 0), alList(alSym("if"), alList(alSym("!="), alSym("old_rn"), 0), alList(alSym("call-void"), "rt_acr_wake_sleeping_peer", alSym("cur_w")), alList(alSym("if"), alList(alSym("!="), alSym("wake_i"), 0), alList(alSym("call-void"), "rt_acr_signal_sleeping_peer", alSym("cur_w")))), alList(alSym("ret"), 1))))))), alList(alSym("let"), alList(alList(alSym("tstc"), alSym("i64"), 0)), alList(alSym("if"), alList(alSym("!="), alSym("offload"), 0), alList(alSym("let*"), alList(alList(alSym("nw"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_nworkers")), 0)), alList(alSym("warr"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_workers_ptr")), 0))), alList(alSym("if"), alList(alSym("<="), alSym("nw"), 1), alList(alSym("ret"), 0)), alList(alSym("let*"), alList(alList(alSym("cidx"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cur_w")), 72)), alList(alSym("aid"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 0)), alList(alSym("nmask"), alSym("i64"), alList(alSym("-"), alSym("nw"), 1)), alList(alSym("r"), alSym("i64"), alList(alSym("and"), alSym("aid"), alSym("nmask"))), alList(alSym("oidx"), alSym("i64"), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("nw"), alSym("nmask")), 0), alList(alSym("if"), alList(alSym("=="), alSym("r"), alSym("cidx")), alList(alSym("and"), alList(alSym("+"), alSym("r"), 1), alSym("nmask")), alSym("r")), alList(alSym("urem"), alList(alSym("+"), alList(alSym("+"), alSym("cidx"), 1), alList(alSym("urem"), alSym("aid"), alSym("nmask"))), alSym("nw"))))), alList(alSym("set!"), alSym("tw"), alList(alSym("+"), alSym("warr"), alList(alSym("*"), alSym("oidx"), 192))), alList(alSym("set!"), alSym("tstc"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tw")), 48)), alList(alSym("if"), alList(alSym("=="), alSym("tstc"), 0), alList(alSym("ret"), 0)), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 8, alSym("oidx")), alList(alSym("let"), alList(alList(alSym("ldp"), alSym("i64"), alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cur_w")), 48), 127576))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ldp")), 0, alList(alSym("-"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ldp")), 0), 1))), alList(alSym("set!"), alSym("ld"), 1))), alList(alSym("progn"), alList(alSym("set!"), alSym("tstc"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tw")), 48)), alList(alSym("if"), alList(alSym("=="), alSym("tstc"), 0), alList(alSym("ret"), 0)))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 16, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 128, 0), alList(alSym("if"), alList(alSym("!="), alSym("can_direct"), 0), alList(alSym("let"), alList(alList(alSym("btc"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 32))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("btc"), 0), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 24), 0), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 248), 0), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("btc"), 122960)), 0), 0)), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("btc"), 122960)), 0, alList(alSym("xor"), alSym("payload"), 3)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 200, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 168, 0))))), alList(alSym("let"), alList(alList(alSym("ir"), alSym("i64"), 0)), alUnquote(xaAcrLinksInboxPushForm(alSym("tstc"), alSym("act"), alSym("ld"), alSym("ir"))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("mlk")), 0, 0), alList(alSym("fence")), alList(alSym("let"), alList(alList(alSym("need"), alSym("i64"), 0)), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tw")), 176), 0), alList(alSym("set!"), alSym("need"), alList(alSym("call"), "rt_acr_claim_worker_wake_ex", alSym("tw")))), alList(alSym("if"), alList(alSym("!="), alSym("need"), 0), alList(alSym("call-void"), "rt_acr_signal_worker", alSym("tw"), alSym("need")), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_sleepers")), 0), 0), alList(alSym("call-void"), "rt_acr_signal_sleeping_peer", alSym("tw"))))), alList(alSym("ret"), 1))))), alList(alSym("routine"), "rt_acr_spawn_enqueue", alList(alList(alSym("w"), alSym("i64")), alList(alSym("cur_w"), alSym("i64")), alList(alSym("act"), alSym("i64"))), alSym("->"), nil, alList(alSym("attrs"), alSym("noguard")), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("cur_w"), 0), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_sim_seed")), 0), 0)), alList(alSym("if"), alList(alSym("=="), alSym("w"), alSym("cur_w")), alList(alSym("let"), alList(alList(alSym("ldp"), alSym("i64"), alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cur_w")), 48), 127576))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ldp")), 0, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ldp")), 0), 1)), alUnquote(xaAcrClPushPubForm(alSym("cur_w"), alSym("act"), nil)), alList(alSym("let"), alList(alList(alSym("ql_s"), alSym("i64"), 0)), alUnquote(xaAcrClLenSetForm(alSym("cur_w"), alSym("ql_s"))), alList(alSym("if"), alList(alSym("or"), alList(alSym("=="), alSym("ql_s"), 1), alList(alSym("=="), alSym("ql_s"), 2), alList(alSym("and"), alList(alSym(">="), alSym("ql_s"), 256), alList(alSym("=="), alList(alSym("and"), alSym("ql_s"), 255), 0))), alList(alSym("progn"), alList(alSym("fence")), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_sleepers")), 0), 0), alList(alSym("call-void"), "rt_acr_signal_sleeping_peer", alSym("cur_w")))))), alList(alSym("ret"))), alList(alSym("let"), alList(alList(alSym("ir"), alSym("i64"), alList(alSym("call"), "rt_acr_inbox_push", alSym("w"), alSym("act"), 1))), alList(alSym("if"), alList(alSym(">"), alSym("ir"), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_acr_inbox_wake", alSym("w"), alSym("ir")), alList(alSym("ret"))))))), alList(alSym("if"), alList(alSym("!="), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 0, 1), 0), alList(alSym("call-void"), "rt_spin_lock", alSym("w"))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 56, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 56), 1)), alList(alSym("call-void"), "rt_acr_runq_push_locked", alSym("w"), alSym("act")), alList(alSym("let"), alList(alList(alSym("sim_main"), alSym("b1"), alList(alSym("and"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_sim_seed")), 0), 0), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("tc-load"), alSym("base")), 122888)), 0), 0), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_sim_started")), 0), 0))), alList(alSym("ql"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 152))), alList(alSym("let"), alList(alList(alSym("wake"), alSym("i64"), alList(alSym("if"), alList(alSym("or"), alSym("sim_main"), alList(alSym("=="), alSym("w"), alSym("cur_w")), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 176), 0)), 0, alList(alSym("call"), "rt_acr_claim_worker_wake_ex", alSym("w"))))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 0, 0), alList(alSym("if"), alList(alSym("!="), alSym("wake"), 0), alList(alSym("call-void"), "rt_acr_signal_worker", alSym("w"), alSym("wake"))), alList(alSym("if"), alList(alSym("and"), alList(alSym("or"), alList(alSym(">"), alSym("ql"), 1), alList(alSym("=="), alSym("wake"), 0)), alList(alSym("or"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_sleepers")), 0), 0), alList(alSym("if"), alList(alSym(">"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_live_actors")), 0), 256), alList(alSym("or"), alList(alSym("<="), alSym("ql"), 2), alList(alSym("=="), alList(alSym("and"), alSym("ql"), 255), 0)), alList(alSym("or"), alList(alSym("<="), alSym("ql"), 4), alList(alSym("=="), alList(alSym("and"), alSym("ql"), 15), 0))))), alList(alSym("call-void"), "rt_acr_wake_sleeping_peer", alSym("w"))))))))
}

// Return the lock-free glane private-batch pop form (odd-tagged act+232 chain); mv_p selects (ret v 1) vs (ret v).
func xaAcrLinksRecvPbatchForm(mv_p any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("sp_r"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 232))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("sp_r"), 0), alList(alSym("!="), alList(alSym("and"), alSym("sp_r"), 1), 0)), alList(alSym("let*"), alList(alList(alSym("c_r"), alSym("i64"), alList(alSym("-"), alSym("sp_r"), 1)), alList(alSym("w_r"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("c_r")), 8)), alList(alSym("nx_r"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("c_r")), 0))), alList(alSym("if"), alList(alSym("!="), alSym("nx_r"), 0), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 232, alList(alSym("or"), alSym("nx_r"), 1)), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 224, alList(alSym("-"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 224), 1))), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 224, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 232, 0))), alList(alSym("call-void"), "rt_acr_mlane_ret_one", alSym("c_r")), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("w_r"), 7), 0), alUnquote(func() any { if alTruthy(mv_p) { return []any{alSym("ret"), []any{alSym("i64->val"), alSym("w_r")}, 1} }; return []any{alSym("ret"), []any{alSym("i64->val"), alSym("w_r")}} }())), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("w_r"), 7), 2), alUnquote(func() any { if alTruthy(mv_p) { return []any{alSym("ret"), []any{alSym("call"), "rt_acr_decode_local_down", alSym("w_r")}, 1} }; return []any{alSym("ret"), []any{alSym("call"), "rt_acr_decode_local_down", alSym("w_r")}} }())), alUnquote(func() any {
		if alTruthy(mv_p) {
			return []any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("w_r"), 6},
					[]any{alSym("true")},
					[]any{alSym("i64->val"), alSym("w_r")},
				},
				1,
			}
		} else {
			return []any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("w_r"), 6},
					[]any{alSym("true")},
					[]any{alSym("i64->val"), alSym("w_r")},
				},
			}
		}
	}())))))
}

// Return the shared inline w+8 direct actor->actor handoff form for I/O waiters (max_slm caps consecutive handoffs).
func xaAcrLinksIoFastHandoffForm(max_slm any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("handed_io"), alSym("i64"), 0)), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 8), 0), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 184), 0), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 144), 0), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 216), 0)), alList(alSym("let*"), alList(alList(alSym("stc_io"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 48)), alList(alSym("th_io"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 24)), alList(alSym("stk_io"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 120)), alList(alSym("slm_io"), alSym("i64"), alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc_io"), 126472)), 0), 0), alList(alSym("and"), alList(alSym("!="), alSym("th_io"), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("th_io")), 0), 0))), 15, alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 80), 0), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc_io"), 130304)), 0), 0)), alUnquote(max_slm), 63)))), alList(alSym("if"), alList(alSym("<"), alSym("stk_io"), alSym("slm_io")), alList(alSym("progn"), alList(alSym("if"), alList(alSym("!="), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 0, 1), 0), alList(alSym("call-void"), "rt_spin_lock", alSym("cw"))), alList(alSym("if"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 216), 0), alList(alSym("let"), alList(alList(alSym("nx_a"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 8))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("nx_a"), 0), alList(alSym("!="), alSym("nx_a"), alSym("act")), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("nx_a")), 24), 0), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("nx_a")), 32), 0)), alList(alSym("let*"), alList(alList(alSym("nx2"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("nx_a")), 56)), alList(alSym("ql_io"), alSym("i64"), alList(alSym("-"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 152), 1)), alList(alSym("ntc_io"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("nx_a")), 32))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("nx_a")), 56, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 8, alSym("nx2")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 152, alSym("ql_io")), alList(alSym("if"), alList(alSym("=="), alSym("ql_io"), 0), alList(alSym("if"), alList(alSym("and"), alList(alSym("<="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc_io"), 128064)), 0), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc_io"), 127936)), 0)), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc_io"), 130304)), 0), 0)), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 160, 1))), alList(alSym("if"), alList(alSym("=="), alSym("nx2"), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 16, 0)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 16, 5), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 120, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 120), 1)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 128, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("ntc_io"), 122896)), 0, alSym("cw")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("nx_a")), 16, 1), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("ntc_io"), 122912)), 0, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("ntc_io"), 122928)), 0, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("ntc_io"), 122880)), 0, alList(alSym("if"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("nx_a")), 192), 2), 0, alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_slice_budget")), 0))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 88, alSym("nx_a")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 96, alList(alSym("-"), alSym("cw"), 64)), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 120, alList(alSym("+"), alSym("stk_io"), 1)), alList(alSym("set!"), alSym("handed_io"), 1), alList(alSym("call-void"), "rt_acr_ctx_switch", alList(alSym("+"), alSym("act"), 24), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("nx_a")), 24), alSym("ntc_io")), alList(alSym("let"), alList(alList(alSym("w2_io"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("tc-load"), alSym("base")), 122896)), 0))), alList(alSym("if"), alList(alSym("!="), alSym("w2_io"), 0), alList(alSym("let"), alList(alList(alSym("pr_io"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w2_io")), 96))), alList(alSym("if"), alList(alSym("!="), alSym("pr_io"), 0), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w2_io")), 96, 0), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("pr_io")), 64, 0)))))), alList(alSym("if"), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 128), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 128, 0), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 216), 0), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 216, 0))), alList(alSym("if"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 192), 2), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("tc-load"), alSym("base")), 122880)), 0, 0))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 0, 0))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 0, 0)))))), alList(alSym("if"), alList(alSym("=="), alSym("handed_io"), 0), alList(alSym("call-void"), "rt_acr_park_wait_io", alSym("act")))))
}

// Return the adaptive post-run spin form (brief <=8w pre-spin + single-spinner acr_idle_spinner slot).
func xaAcrLinksWorkerSpin() any {
	return []any{
		alSym("if"),
		[]any{
			alSym("and"),
			[]any{alSym("=="), alSym("act"), 0},
			[]any{alSym("!="), alSym("ran"), 0},
			[]any{alSym("=="), alSym("sim"), 0},
		},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("spin_ok"), alSym("i64"), 1}},
			[]any{
				alSym("impl"),
				[]any{alSym("acr-no-reactor"), []any{alSym("progn")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("call"), "rt_acr_reactor_shard_has_waiters", alSym("w")}, 0},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pdl_i")}, 0},
								0,
							},
						},
						[]any{alSym("set!"), alSym("spin_ok"), 0},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("spin_ok"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("sp"), alSym("i64"), 0},
						[]any{
							alSym("nw_sp"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nworkers"}},
								0,
							},
						},
						[]any{alSym("spa"), alSym("i64"), []any{alSym("sym-addr"), "acr_idle_spinner"}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym(">"), alSym("nw_sp"), 1}, []any{alSym("<="), alSym("nw_sp"), 8}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("ps"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("ps"), 512},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("!="),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 80},
											0,
										},
										[]any{
											alSym("!="),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 8},
											0,
										},
										[]any{
											alSym("!="),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 130304}},
												0,
											},
											0,
										},
										[]any{
											alSym(">"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 128064}},
												0,
											},
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 127936}},
												0,
											},
										},
									},
									[]any{alSym("break")},
								},
								[]any{alSym("spin-hint")},
								[]any{alSym("set!"), alSym("ps"), []any{alSym("+"), alSym("ps"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{
										alSym("!="),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 80},
										0,
									},
									[]any{
										alSym("!="),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 8},
										0,
									},
									[]any{
										alSym("!="),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 130304}},
											0,
										},
										0,
									},
									[]any{
										alSym(">"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 128064}},
											0,
										},
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 127936}},
											0,
										},
									},
								},
								[]any{alSym("continue")},
							},
						},
					},
					[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("spa")}, 0, alSym("w")},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("sp"), 4096},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("!="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 80},
									0,
								},
								[]any{
									alSym("!="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 8},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 130304}},
										0,
									},
									0,
								},
								[]any{
									alSym(">"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 128064}},
										0,
									},
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 127936}},
										0,
									},
								},
								[]any{
									alSym("!="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("spa")}, 0},
									alSym("w"),
								},
							},
							[]any{alSym("break")},
						},
						[]any{alSym("spin-hint")},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("sp"), 255}, 255},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("act"), []any{alSym("call"), "rt_acr_try_steal", alSym("w"), 0}},
								[]any{alSym("if"), []any{alSym("!="), alSym("act"), 0}, []any{alSym("break")}},
							},
						},
						[]any{alSym("set!"), alSym("sp"), []any{alSym("+"), alSym("sp"), 1}},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("_sp_old"), alSym("i64")}, []any{alSym("_sp_ok"), alSym("b1")}},
						[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("spa")}, 0, alSym("w"), 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("act"), 0},
								[]any{
									alSym("or"),
									[]any{
										alSym("!="),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 80},
										0,
									},
									[]any{
										alSym("!="),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 8},
										0,
									},
									[]any{
										alSym("!="),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 130304}},
											0,
										},
										0,
									},
									[]any{
										alSym(">"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 128064}},
											0,
										},
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 127936}},
											0,
										},
									},
								},
							},
							[]any{alSym("continue")},
						},
					},
				},
			},
		},
	}
}

// Return the ACR supervision and remote-monitor runtime routines in manifest order.
func xaAcrLinksRoutines() any {
	return xaAppendFast(
		xaAcrLinksLinkNodes(),
		xaAppendFast(
			xaAcrLinksExitDelivery(),
			xaAppendFast(
				xaAcrLinksLinkApi(),
				xaAppendFast(
					xaAcrLinksExitPropagation(),
					xaAppendFast(
						xaAcrLinksRemoteMonitorNodes(),
						xaAppendFast(
							xaAcrLinksRemoteMonitorDelivery(),
							xaAppendFast(
								xaAcrLinksRemoteMonitorCleanup(),
								xaAppendFast(
									xaAcrLinksRemoteWatcherRegistry(),
									xaAppendFast(
										xaAcrLinksRemoteWatchExit(),
										xaAppendFast(
											xaAcrLinksGlaneRoutines(),
											xaAppendFast(
												xaAcrLinksFastHelpers(),
												xaAppendFast(
													xaAcrLinksParkDirect(),
													xaAppendFast(
														xaAcrLinksFastMsg(),
														xaAppendFast(
															xaAcrLinksNurPoolCore(),
															xaAppendFast(
																xaAcrLinksNurPoolMaint(),
																xaAppendFast(xaAcrLinksSlabHyst(), xaAppendFast(xaAcrLinksInboxCore(), xaAcrLinksInboxOps())),
															),
														),
													),
												),
											),
										),
									),
								),
							),
						),
					),
				),
			),
		),
	)
}

// Return the exact signature allowlist matching every (routine ...) in xa-acr-links-routines.
func xaAcrLinksExpectedSigs() any {
	return []any{
		[]any{"rt_acr_otp_link_has_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_otp_link_remove_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_otp_link_remove_lid_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_otp_link_mark_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_otp_link_unmark_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_otp_force_exit", []any{"i64"}, nil},
		[]any{"rt_acr_otp_deliver_exit_sym", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_link", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_unlink", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_pid_alive", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_trap_exit", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_exit_signal", []any{"val", "val"}, []any{"val"}},
		[]any{"rt_acr_propagate_links", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_conn_alloc", nil, []any{"i64"}},
		[]any{"rt_acr_conn_release", []any{"i64"}, nil},
		[]any{"rt_acr_conn_close", []any{"i64"}, nil},
		[]any{"rt_acr_rmon_alloc", nil, []any{"i64"}},
		[]any{"rt_acr_rmon_free", []any{"i64"}, nil},
		[]any{"rt_acr_rmon_add", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_rmon_take_node", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_deliver_rmon_down", []any{"i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_rmon_handle_down", []any{"i64", "i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_rmon_flush_node_gen", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_rmon_purge_watcher", []any{"i64"}, nil},
		[]any{"rt_acr_rwatch_alloc", nil, []any{"i64"}},
		[]any{"rt_acr_rwatch_free", []any{"i64"}, nil},
		[]any{"rt_acr_rwatch_attach", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_rwatch_remove", []any{"i64", "i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_rwatch_purge_conn", []any{"i64"}, nil},
		[]any{"rt_acr_rwatch_on_exit", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_demonitor", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_mlane_ret_one", []any{"i64"}, nil},
		[]any{"rt_acr_mlane_free_list", []any{"i64"}, nil},
		[]any{"rt_acr_glane_wake", []any{"i64"}, nil},
		[]any{"rt_acr_glane_push", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_glane_spill_locked", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_alloc_lid", nil, []any{"i64"}},
		[]any{"rt_acr_wsc_set", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_wsc_clear", []any{"i64"}, nil},
		[]any{"rt_acr_nursery_direct_p", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_park_evac_direct", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_deliver_imm_wake", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_deliver_imm_fast", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_recv_stash_take", nil, []any{"val"}},
		[]any{"rt_acr_recv_stash_put", []any{"val"}, []any{"val"}},
		[]any{"rt_acr_pool_lock", []any{"i64"}, nil},
		[]any{"rt_acr_nur_bucket", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_nur_pool_cap", nil, []any{"i64"}},
		[]any{"rt_acr_nur_pool_reserve", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_nur_alloc", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_nur_free", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_nur_keep_floor", nil, []any{"i64"}},
		[]any{"rt_acr_nur_bkt_idle", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_nur_trim_due", nil, []any{"i64"}},
		[]any{"rt_acr_nur_pool_trim_idle", []any{"i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_nur_pool_drain", nil, nil},
		[]any{"rt_acr_slab_trim_ready", nil, []any{"i64"}},
		[]any{"rt_acr_slab_trim_due", nil, []any{"i64"}},
		[]any{"rt_acr_cap_trim_ready", nil, []any{"i64"}},
		[]any{"rt_acr_cap_trim_due", nil, []any{"i64"}},
		[]any{"rt_acr_all_trim_due", nil, []any{"i64"}},
		[]any{"rt_acr_inbox_push", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_inbox_wake", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_inbox_drain", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_inbox_steal", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{
			"rt_acr_deliver_remote_lf",
			[]any{"i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"},
			[]any{"i64"},
		},
		[]any{"rt_acr_spawn_enqueue", []any{"i64", "i64", "i64"}, nil},
	}
}

