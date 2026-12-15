// [Alien pure view (go) | 21 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }

// Part 01 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_sb_unlock_locks.
// local
func xaAirRtW2sGuardPart01() any {
	return []any{[]any{alSym("routine"), "rt_sb_unlock_locks", []any{[]any{alSym("msg"), alSym("val")}}, alSym("->"), nil, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
			[]any{
				alSym("locks"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 432}},
					0,
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("locks"), 0},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("locks"), 1}, 0},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_lock"}},
						0,
						0,
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("locks"), 2}, 0},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_lock"}},
						0,
						0,
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("locks"), 4}, 0},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_lock"}},
						0,
						0,
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("locks"), 8}, 0},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_lock"}},
						0,
						0,
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("locks"), 16}, 0},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ux_fd_lock"}},
						0,
						0,
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("locks"), 32}, 0},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_lock"}},
						0,
						0,
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("locks"), 64}, 0},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_peer_lock"}},
						0,
						0,
					},
				},
			},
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
			[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 440}},
			0,
			0,
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 448}},
			0,
			0,
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 456}},
			0,
			0,
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 464}},
			0,
			0,
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 472}},
			0,
			0,
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 496}},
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
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 63400}},
			0,
			0,
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65528}},
			0,
			0,
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("jht"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69728}},
						0,
					},
				},
				[]any{
					alSym("jhsz"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69736}},
						0,
					},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69728}},
				0,
				0,
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69736}},
				0,
				0,
			},
			[]any{
				alSym("store"),
				alSym("val"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69744}},
				0,
				[]any{nil},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("jht"), 0},
				[]any{alSym("sys-void"), alSym("munmap"), alSym("jht"), alSym("jhsz")},
			},
		},
		[]any{alSym("tc-store"), alSym("is-major"), 0},
		[]any{alSym("tc-store"), alSym("mv-count"), 0},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("mv"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 232}}}},
			[]any{alSym("store"), alSym("val"), alSym("mv"), 0, []any{nil}},
			[]any{alSym("store"), alSym("val"), alSym("mv"), 8, []any{nil}},
			[]any{alSym("store"), alSym("val"), alSym("mv"), 16, []any{nil}},
			[]any{alSym("store"), alSym("val"), alSym("mv"), 24, []any{nil}},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 3},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("stop_node"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 63408}},
							0,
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
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("node"), 0},
								[]any{alSym("=="), alSym("node"), alSym("stop_node")},
							},
							[]any{alSym("break")},
						},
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
								1,
							},
							[]any{alSym("break")},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
							0,
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554360}},
								0,
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
							0,
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554368}},
								0,
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 296}},
							0,
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554376}},
								0,
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 304}},
							0,
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554384}},
								0,
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
							0,
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554392}},
								0,
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 488}},
							0,
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554400}},
								0,
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nxt"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554424}},
										0,
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
								0,
								alSym("nxt"),
							},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("node"), 33554432},
						},
					},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("maddr"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
						0,
					},
				},
				[]any{
					alSym("msz"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("maddr"), 0},
				[]any{
					alSym("progn"),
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
					[]any{alSym("sys-void"), alSym("munmap"), alSym("maddr"), alSym("msz")},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("ebuf"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65504}},
						0,
					},
				},
				[]any{
					alSym("esz"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65512}},
						0,
					},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65504}},
				0,
				0,
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65512}},
				0,
				0,
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("ebuf"), 0},
				[]any{alSym("sys-void"), alSym("munmap"), alSym("ebuf"), alSym("esz")},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("fdp1"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("fdp1"), 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
						0,
						0,
					},
					[]any{alSym("sys-void"), alSym("close"), []any{alSym("-"), alSym("fdp1"), 1}},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("pjob"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69656}},
						0,
					},
				},
				[]any{
					alSym("pmbytes"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69664}},
						0,
					},
				},
				[]any{
					alSym("pout"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69672}},
						0,
					},
				},
				[]any{
					alSym("pcnt"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69680}},
						0,
					},
				},
				[]any{
					alSym("pidx"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69688}},
						0,
					},
				},
			},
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
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("pout"), 0},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), alSym("pidx")}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("pcnt")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("e"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pout")}, alSym("i"), 8, 0},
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
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("pjob"), 0},
					[]any{alSym("!="), alSym("pmbytes"), 0},
				},
				[]any{alSym("sys-void"), alSym("munmap"), alSym("pjob"), alSym("pmbytes")},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("fblk"),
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
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69696}},
				0,
				0,
			},
			[]any{
				alSym("while"),
				[]any{alSym("!="), alSym("fblk"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("nxt_fblk"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fblk")}, 72},
						},
						[]any{
							alSym("fenv"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fblk")}, 32},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fblk")}, 72, 0},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("fenv"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fblk")}, 32, 0},
							[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("fenv")},
						},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("fenc"), alSym("i64")}, []any{alSym("fok"), alSym("i64")}},
						[]any{alSym("call"), "rt_w2p_pool_try_enc", alSym("msg"), 1},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("fblk")},
							40,
							alSym("fenc"),
						},
					},
					[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fblk")}, 0, 3},
					[]any{alSym("sys-void"), alSym("futex"), alSym("fblk"), 129, 2147483647, 0, 0, 0},
					[]any{alSym("call-void"), "rt_w2p_fut_release_blk", alSym("fblk")},
					[]any{alSym("set!"), alSym("fblk"), alSym("nxt_fblk")},
				},
			},
		},
	}}}
}

// Part 02 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_w2s_unwind_try_jit + rt_fatal_str.
// local
func xaAirRtW2sGuardPart02() any {
	return []any{[]any{alSym("routine"), "rt_w2s_unwind_try_jit", []any{[]any{alSym("msg_in"), alSym("val")}}, alSym("->"), []any{alSym("val")}, []any{alSym("attrs"), alSym("noguard")}, []any{alSym("call-void"), "rt_w2s_jev_memo_end"}, []any{
		alSym("let"),
		[]any{
			[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
			[]any{
				alSym("stop_node"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 3},
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 63408}},
						0,
					},
					0,
				},
			},
			[]any{alSym("msg"), alSym("val"), alSym("msg_in")},
		},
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
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("node"), 0},
						[]any{alSym("=="), alSym("node"), alSym("stop_node")},
					},
					[]any{alSym("break")},
				},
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
						1,
					},
					[]any{alSym("break")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
					0,
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554360}},
						0,
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
					0,
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554368}},
						0,
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 296}},
					0,
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554376}},
						0,
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 304}},
					0,
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554384}},
						0,
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
					0,
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554392}},
						0,
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 488}},
					0,
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554400}},
						0,
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("nxt"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554424}},
								0,
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
						0,
						alSym("nxt"),
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("maddr"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
								0,
							},
						},
						[]any{
							alSym("msz"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("maddr"), 0},
						[]any{
							alSym("progn"),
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
							[]any{alSym("sys-void"), alSym("munmap"), alSym("maddr"), alSym("msz")},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ebuf"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65504}},
								0,
							},
						},
						[]any{
							alSym("esz"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65512}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("ebuf"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65504}},
								0,
								0,
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65512}},
								0,
								0,
							},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("ebuf"), alSym("esz")},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("fdp1"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("fdp1"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
								0,
								0,
							},
							[]any{alSym("sys-void"), alSym("close"), []any{alSym("-"), alSym("fdp1"), 1}},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
					0,
					alSym("node"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
					0,
					33554432,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 448}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 472}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65528}},
					0,
					0,
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("stash0"), alSym("val"), []any{alSym("tc-load"), alSym("root-stash")}}},
					[]any{alSym("tc-store"), alSym("root-stash"), []any{nil}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("msg")}, 7}, 4},
						[]any{alSym("set!"), alSym("msg"), []any{alSym("data"), "rt_d_w2s_msg_clo_jit"}},
					},
					[]any{
						alSym("set!"),
						alSym("msg"),
						[]any{
							alSym("call"),
							"rt_jit_evacuate_val",
							alSym("msg"),
							alSym("node"),
							[]any{alSym("+"), alSym("node"), 33554432},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("stash0")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("sw"), 7},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("sw"), 7}, 0},
								[]any{alSym("tc-store"), alSym("root-stash"), alSym("stash0")},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 4},
									[]any{
										alSym("tc-store"),
										alSym("root-stash"),
										[]any{
											alSym("call"),
											"rt_jit_evacuate_val",
											alSym("stash0"),
											alSym("node"),
											[]any{alSym("+"), alSym("node"), 33554432},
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
				[]any{alSym("sys-void"), alSym("munmap"), alSym("node"), 33554432},
			},
		},
		[]any{alSym("ret"), alSym("msg")},
	}}, []any{
		alSym("routine"),
		"rt_fatal_str",
		[]any{[]any{alSym("msg"), alSym("val")}},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
		[]any{alSym("call-void"), "rt_restore_heap_regs"},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}}},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("sb"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tc"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("tc-load"), alSym("base")}},
						},
					},
					[]any{alSym("tc-store"), alSym("stack-limit"), 0},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sb"), 2},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), alSym("tc"), 416, []any{alSym("hp-get")}},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("orig_hl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("tc"), 368}}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("orig_hl"), 0},
									[]any{alSym("hl-set"), alSym("orig_hl")},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sb"), 3},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("node"),
									alSym("i64"),
									[]any{alSym("val->i64"), []any{alSym("tc-load"), alSym("jit-chain")}},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("node"), 0},
									[]any{alSym("!="), alSym("node"), []any{alSym("load"), alSym("i64"), alSym("tc"), 63408}},
								},
								[]any{alSym("set!"), alSym("msg"), []any{alSym("call"), "rt_w2s_unwind_try_jit", alSym("msg")}},
							},
						},
					},
					[]any{alSym("call-void"), "rt_sb_unlock_locks", alSym("msg")},
					[]any{alSym("call-void"), "rt_sb_longjmp", alSym("msg")},
					[]any{alSym("ret")},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("act_catch"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("tc-load"), alSym("base")}},
						63392,
					},
				},
			},
			[]any{alSym("call-void"), "rt_w2s_jev_memo_end"},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("act_catch"), 0},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("av"), alSym("ptr"), []any{alSym("alloca"), 8}}},
					[]any{alSym("store"), alSym("val"), alSym("av"), 0, alSym("msg")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("_ign"),
								alSym("val"),
								[]any{
									alSym("call-rt"),
									"rt_jit_invoke_tramp",
									alSym("act_catch"),
									1,
									[]any{alSym("ptr->i64"), alSym("av")},
									0,
									0,
									0,
									0,
								},
							},
						},
						[]any{alSym("sys-void"), alSym("exit_group"), 1},
						[]any{alSym("ret")},
					},
				},
			},
		},
		[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_err_pfx"}},
		[]any{alSym("call-void"), "rt_write_cstr", 2, alSym("msg")},
		[]any{alSym("call-void"), "rt_fatal_nl", alSym("msg")},
		[]any{alSym("call-void"), "rt_print_backtrace"},
		[]any{alSym("sys-void"), alSym("exit_group"), 1},
		[]any{alSym("ret")},
	}}
}

// Part 03 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_b_error .. rt_w2s_error_uncaught.
// local
func xaAirRtW2sGuardPart03() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_error",
			[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("av"), alSym("i64"), []any{alSym("ptr->i64"), alSym("argv")}}},
				[]any{alSym("call-void"), "rt_restore_heap_regs"},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sb"), 0},
						[]any{
							alSym("tailcall"),
							"rt_w2s_error_uncaught",
							alSym("argc"),
							[]any{alSym("i64->ptr"), alSym("av")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("argc"), 0},
						[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_error"}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("argc"), 1},
						[]any{
							alSym("tailcall"),
							"rt_w2s_error_join_fatal",
							alSym("argc"),
							[]any{alSym("i64->ptr"), alSym("av")},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("msg"),
								alSym("val"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 0},
							},
							[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), []any{alSym("val->i64"), alSym("msg")}, 7}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tg"), 2},
							[]any{alSym("tailcall"), "rt_fatal_str", alSym("msg")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("sb"), 2},
								[]any{alSym("!="), alSym("tg"), 0},
								[]any{alSym("!="), alSym("tg"), 3},
								[]any{alSym("!="), alSym("tg"), 7},
							},
							[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_sb_err"}},
						},
						[]any{alSym("tailcall"), "rt_w2s_error_format", alSym("msg")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_error_format",
			[]any{[]any{alSym("msg"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_b_format_sexp", alSym("msg")}}},
				[]any{alSym("tailcall"), "rt_fatal_str", alSym("s")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_error_join_fatal",
			[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("s"),
						alSym("val"),
						[]any{alSym("call"), "rt_w2s_error_join", alSym("argc"), alSym("argv")},
					},
				},
				[]any{alSym("tailcall"), "rt_fatal_str", alSym("s")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_error_join",
			[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("argc"), 0},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_msg_error"}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("av"), alSym("i64"), []any{alSym("ptr->i64"), alSym("argv")}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("argc")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("tg"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{
											alSym("val->i64"),
											[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, alSym("i"), 8, 0},
										},
										7,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("tg"), 0},
									[]any{alSym("!="), alSym("tg"), 2},
									[]any{alSym("!="), alSym("tg"), 3},
									[]any{alSym("!="), alSym("tg"), 7},
								},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_w2s_msg_sb_err"}},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("acc"),
							alSym("val"),
							[]any{
								alSym("call"),
								"rt_w2s_error_part",
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 0},
							},
						},
						[]any{alSym("j"), alSym("i64"), 1},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("j"), alSym("argc")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sp"),
									alSym("val"),
									[]any{alSym("call"), "rt_str_append2", alSym("acc"), []any{alSym("data"), "rt_d_sp"}},
								},
								[]any{
									alSym("part"),
									alSym("val"),
									[]any{
										alSym("call"),
										"rt_w2s_error_part",
										[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, alSym("j"), 8, 0},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{alSym("call"), "rt_str_append2", alSym("sp"), alSym("part")},
							},
						},
						[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
					},
					[]any{alSym("ret"), alSym("acc")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_error_part",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("x")}, 7}, 2},
				[]any{alSym("ret"), alSym("x")},
			},
			[]any{alSym("tailcall"), "rt_b_format_sexp", alSym("x")},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_error_uncaught",
			[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("act_catch"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("tc-load"), alSym("base")}},
							63392,
						},
					},
				},
				[]any{alSym("call-void"), "rt_w2s_jev_memo_end"},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("act_catch"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("msg"),
								alSym("val"),
								[]any{alSym("call"), "rt_w2s_error_join", alSym("argc"), alSym("argv")},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("av"), alSym("ptr"), []any{alSym("alloca"), 8}}},
							[]any{alSym("store"), alSym("val"), alSym("av"), 0, alSym("msg")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("_ign"),
										alSym("val"),
										[]any{
											alSym("call-rt"),
											"rt_jit_invoke_tramp",
											alSym("act_catch"),
											1,
											[]any{alSym("ptr->i64"), alSym("av")},
											0,
											0,
											0,
											0,
										},
									},
								},
								[]any{alSym("sys-void"), alSym("exit_group"), 1},
								[]any{alSym("ret")},
							},
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("av_i"), alSym("i64"), []any{alSym("ptr->i64"), alSym("argv")}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_err_pfx"}},
				[]any{
					alSym("if"),
					[]any{alSym("<="), alSym("argc"), 0},
					[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_msg_error"}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("argc")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("i"), 0},
						[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_sp"}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("arg"),
								alSym("val"),
								[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av_i")}, alSym("i"), 8, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("arg")}, 7}, 2},
							[]any{alSym("call-void"), "rt_write_cstr", 2, alSym("arg")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_b_format_sexp", alSym("arg")}}},
								[]any{alSym("call-void"), "rt_write_cstr", 2, alSym("s")},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("call-void"), "rt_write_cstr", 2, []any{alSym("data"), "rt_d_nl"}},
				[]any{alSym("call-void"), "rt_print_backtrace"},
				[]any{alSym("sys-void"), alSym("exit_group"), 1},
				[]any{alSym("ret")},
			},
		},
	}
}

// Part 04 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_sb_stack_err .. rt_sb_chk_cap.
// local
func xaAirRtW2sGuardPart04() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_sb_stack_err",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_sb_stack"}},
			},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_stk_ovf"}},
		},
		[]any{
			alSym("routine"),
			"rt_sandbox_stack_err",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_sb_stack"}},
		},
		[]any{
			alSym("routine"),
			"rt_sandbox_fuel_err",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_sb_fuel"}},
		},
		[]any{
			alSym("routine"),
			"rt_sandbox_mem_err",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 424}},
					0,
					1,
				},
			},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_sb_mem"}},
		},
		[]any{
			alSym("routine"),
			"rt_sandbox_tick",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("tc"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("tc-load"), alSym("base")}},
						},
						[]any{
							alSym("f"),
							alSym("i64"),
							[]any{alSym("-"), []any{alSym("load"), alSym("i64"), alSym("tc"), 328}, 1},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("tc"), 328, alSym("f")},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("f"), 0},
						[]any{alSym("tailcall"), "rt_sandbox_fuel_err"},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("slim"), alSym("i64"), []any{alSym("tc-load"), alSym("stack-limit")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("slim"), 0},
						[]any{alSym("u<="), []any{alSym("fp-get")}, alSym("slim")},
					},
					[]any{alSym("call-void"), "rt_sb_stack_err"},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_sb_chk_cap",
			[]any{[]any{alSym("need"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("need"), 0},
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("tc-load"), alSym("caps-mask")}, alSym("need")},
							alSym("need"),
						},
					},
					[]any{alSym("call-void"), "rt_sb_cap_err"},
				},
			},
		},
	}
}

// Part 05 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_alloc_slow.
// local
func xaAirRtW2sGuardPart05() any {
	return []any{[]any{alSym("routine"), "rt_alloc_slow", []any{[]any{alSym("nbytes"), alSym("i64")}}, alSym("->"), []any{alSym("i64")}, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("if"),
		[]any{alSym("u>"), alSym("nbytes"), 536870912},
		[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
	}, []any{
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
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc_p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tc")}},
					[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("sbhp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("tc_p"), 408}},
					[]any{alSym("used"), alSym("i64"), []any{alSym("-"), alSym("cur_hp"), alSym("sbhp")}},
					[]any{alSym("mlft"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("tc_p"), 336}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("used"), alSym("mlft")},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_sandbox_mem_err"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("mlft"), alSym("used")}}},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("sz"), alSym("rem")},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_sandbox_mem_err"}, []any{alSym("ret"), 0}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("nrem"), alSym("i64"), []any{alSym("-"), alSym("rem"), alSym("sz")}},
							[]any{alSym("orig_hl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("tc_p"), 368}},
							[]any{alSym("avail"), alSym("i64"), []any{alSym("-"), alSym("orig_hl"), alSym("cur_hp")}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("tc_p"), 336, alSym("nrem")},
						[]any{
							alSym("if"),
							[]any{alSym("u<="), alSym("sz"), alSym("avail")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("nhp"), alSym("i64"), []any{alSym("+"), alSym("cur_hp"), alSym("sz")}}},
								[]any{alSym("hp-set"), alSym("nhp")},
								[]any{alSym("store"), alSym("i64"), alSym("tc_p"), 408, alSym("nhp")},
								[]any{alSym("store"), alSym("i64"), alSym("tc_p"), 416, alSym("nhp")},
								[]any{
									alSym("hl-set"),
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("nrem"), []any{alSym("-"), alSym("avail"), alSym("sz")}},
										[]any{alSym("+"), alSym("nhp"), alSym("nrem")},
										alSym("orig_hl"),
									},
								},
								[]any{alSym("ret"), alSym("cur_hp")},
							},
						},
						[]any{alSym("hl-set"), alSym("orig_hl")},
					},
				},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("c0"), alSym("i64"), []any{alSym("hp-get")}},
				[]any{alSym("l0"), alSym("i64"), []any{alSym("hl-get")}},
				[]any{alSym("n0"), alSym("i64"), []any{alSym("+"), alSym("c0"), alSym("sz")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{
						alSym("not"),
						[]any{
							alSym("and"),
							[]any{alSym("u>="), alSym("n0"), alSym("c0")},
							[]any{alSym("u<="), alSym("n0"), alSym("l0")},
						},
					},
					[]any{
						alSym("or"),
						[]any{alSym("u<"), alSym("n0"), alSym("c0")},
						[]any{alSym("=="), []any{alSym("call"), "rt_w1s_arena_grow", alSym("n0")}, 0},
					},
				},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_w2s_large_old_p", alSym("sz")}, 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("sbm"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
								[]any{
									alSym("ac"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122992}},
											0,
										},
										1048575,
									},
								},
								[]any{alSym("nsz0"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-size")}},
								[]any{alSym("adep"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}},
								[]any{
									alSym("ac_lim"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("adep"), 0},
										[]any{alSym("-"), alSym("ac"), []any{alSym("shr"), alSym("ac"), 2}},
										[]any{alSym("shr"), alSym("ac"), 1},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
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
									[]any{alSym("!="), alSym("ac"), 0},
									[]any{alSym("u<"), alSym("nsz0"), alSym("ac")},
									[]any{alSym("u<="), alSym("sz"), 131072},
									[]any{alSym("u<="), alSym("sz"), alSym("ac_lim")},
									[]any{
										alSym("=="),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122904}},
											0,
										},
										0,
									},
									[]any{alSym("or"), []any{alSym("=="), alSym("sbm"), 0}, []any{alSym("=="), alSym("sbm"), 3}},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 123000}},
										0,
										alSym("sz"),
									},
									[]any{alSym("call-void"), "rt_gc_entry"},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 123000}},
										0,
										0,
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("cg"), alSym("i64"), []any{alSym("hp-get")}},
											[]any{alSym("lg"), alSym("i64"), []any{alSym("hl-get")}},
											[]any{alSym("ng"), alSym("i64"), []any{alSym("+"), alSym("cg"), alSym("sz")}},
											[]any{alSym("nsz1"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-size")}},
											[]any{
												alSym("nlim"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym(">"), alSym("adep"), 0},
													[]any{alSym("-"), alSym("nsz1"), []any{alSym("shr"), alSym("nsz1"), 2}},
													[]any{alSym("shr"), alSym("nsz1"), 1},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("u>="), alSym("ng"), alSym("cg")},
												[]any{alSym("u<="), alSym("ng"), alSym("lg")},
												[]any{alSym("u<="), alSym("sz"), alSym("nlim")},
											},
											[]any{alSym("progn"), []any{alSym("hp-set"), alSym("ng")}, []any{alSym("ret"), alSym("cg")}},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sbm"), 2},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("tc")},
									408,
									[]any{alSym("hp-get")},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("lp"), alSym("i64"), []any{alSym("call"), "rt_w2s_alloc_old_large", alSym("sz")}}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sbm"), 2},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("tc_p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tc")}},
											[]any{alSym("lhp"), alSym("i64"), []any{alSym("hp-get")}},
											[]any{alSym("lhl0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("tc_p"), 368}},
											[]any{
												alSym("lhl"),
												alSym("i64"),
												[]any{alSym("if"), []any{alSym("=="), alSym("lhl0"), 0}, []any{alSym("hl-get")}, alSym("lhl0")},
											},
											[]any{alSym("lmlft"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("tc_p"), 336}},
											[]any{
												alSym("lavail"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("u>="), alSym("lhl"), alSym("lhp")},
													[]any{alSym("-"), alSym("lhl"), alSym("lhp")},
													0,
												},
											},
										},
										[]any{alSym("store"), alSym("i64"), alSym("tc_p"), 368, alSym("lhl")},
										[]any{alSym("store"), alSym("i64"), alSym("tc_p"), 408, alSym("lhp")},
										[]any{alSym("store"), alSym("i64"), alSym("tc_p"), 416, alSym("lhp")},
										[]any{
											alSym("hl-set"),
											[]any{
												alSym("if"),
												[]any{alSym("u<"), alSym("lmlft"), alSym("lavail")},
												[]any{alSym("+"), alSym("lhp"), alSym("lmlft")},
												alSym("lhl"),
											},
										},
									},
								},
								[]any{alSym("ret"), alSym("lp")},
							},
						},
					},
					[]any{alSym("call-void"), "rt_gc_entry"},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("c1"), alSym("i64"), []any{alSym("hp-get")}},
							[]any{alSym("l1"), alSym("i64"), []any{alSym("hl-get")}},
							[]any{alSym("n1"), alSym("i64"), []any{alSym("+"), alSym("c1"), alSym("sz")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("not"),
									[]any{
										alSym("and"),
										[]any{alSym("u>="), alSym("n1"), alSym("c1")},
										[]any{alSym("u<="), alSym("n1"), alSym("l1")},
									},
								},
								[]any{alSym("=="), []any{alSym("call"), "rt_w1s_nursery_lift", alSym("n1")}, 0},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_gc_grow_for", alSym("sz")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("c2"), alSym("i64"), []any{alSym("hp-get")}},
										[]any{alSym("l2"), alSym("i64"), []any{alSym("hl-get")}},
										[]any{alSym("n2"), alSym("i64"), []any{alSym("+"), alSym("c2"), alSym("sz")}},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("not"),
											[]any{
												alSym("and"),
												[]any{alSym("u>="), alSym("n2"), alSym("c2")},
												[]any{alSym("u<="), alSym("n2"), alSym("l2")},
											},
										},
										[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), 0}},
									},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("p"), alSym("i64"), []any{alSym("hp-get")}},
				[]any{alSym("np"), alSym("i64"), []any{alSym("+"), alSym("p"), alSym("sz")}},
			},
			[]any{alSym("hp-set"), alSym("np")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("tc_p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tc")}},
						[]any{alSym("nhl"), alSym("i64"), []any{alSym("hl-get")}},
						[]any{alSym("mlft2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("tc_p"), 336}},
						[]any{alSym("avail2"), alSym("i64"), []any{alSym("-"), alSym("nhl"), alSym("np")}},
					},
					[]any{alSym("store"), alSym("i64"), alSym("tc_p"), 368, alSym("nhl")},
					[]any{alSym("store"), alSym("i64"), alSym("tc_p"), 408, alSym("np")},
					[]any{alSym("store"), alSym("i64"), alSym("tc_p"), 416, alSym("np")},
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("mlft2"), alSym("avail2")},
						[]any{alSym("hl-set"), []any{alSym("+"), alSym("np"), alSym("mlft2")}},
					},
				},
			},
			[]any{alSym("ret"), alSym("p")},
		},
	}}}
}

// Part 06 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_w2s_large_old_p .. rt_w2s_rem_push_obj.
// local
func xaAirRtW2sGuardPart06() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_large_old_p",
			[]any{[]any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("nsz"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-size")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("nsz"), 0},
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("nursery-start")}, 0},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{
							alSym("lim"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">"), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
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
								[]any{alSym("-"), alSym("nsz"), []any{alSym("shr"), alSym("nsz"), 2}},
								[]any{alSym("shr"), alSym("nsz"), 1},
							},
						},
					},
					[]any{alSym("if"), []any{alSym("u<="), alSym("sz"), alSym("lim")}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u<"), alSym("nsz"), 4194304},
							[]any{alSym("u>"), alSym("sz"), []any{alSym("shl"), alSym("nsz"), 2}},
						},
						1,
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_alloc_old_large",
			[]any{[]any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_old_alloc", alSym("sz")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("p"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("non-main")}, 2},
					[]any{
						alSym("memset"),
						[]any{alSym("i64->ptr"), alSym("p")},
						[]any{alSym("trunc"), alSym("i8"), 0},
						alSym("sz"),
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("p")},
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("sz"), 8}, 16},
				},
				[]any{alSym("call-void"), "rt_w2s_rem_push_obj", alSym("p")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ad"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("ad"), 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("ent"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 63424},
										[]any{alSym("shl"), []any{alSym("-"), alSym("ad"), 1}, 5},
									},
								},
								[]any{
									alSym("fl"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 16},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("ent")},
								16,
								[]any{alSym("or"), alSym("fl"), 2},
							},
						},
					},
				},
				[]any{alSym("ret"), alSym("p")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_rem_push_obj",
			[]any{[]any{alSym("obj"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cnt"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-count")}},
					[]any{alSym("cap"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-cap")}},
					[]any{alSym("buf"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-buf")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("buf"), 0},
						[]any{alSym(">="), alSym("cnt"), alSym("cap")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("ncap"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<="), alSym("cap"), 0},
									512,
									[]any{alSym("shl"), alSym("cap"), 1},
								},
							},
							[]any{alSym("nbytes"), alSym("i64"), []any{alSym("shl"), alSym("ncap"), 3}},
							[]any{
								alSym("m"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("mmap"), 0, alSym("nbytes"), 3, 34, -1, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("buf"), 0}, []any{alSym(">"), alSym("cnt"), 0}},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), alSym("m")},
								[]any{alSym("i64->ptr"), alSym("buf")},
								[]any{alSym("shl"), alSym("cnt"), 3},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("buf"), 0}, []any{alSym(">"), alSym("cap"), 0}},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), []any{alSym("shl"), alSym("cap"), 3}},
						},
						[]any{alSym("set!"), alSym("buf"), alSym("m")},
						[]any{alSym("tc-store"), alSym("remset-buf"), alSym("m")},
						[]any{alSym("tc-store"), alSym("remset-cap"), alSym("ncap")},
					},
				},
				[]any{
					alSym("storex"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("buf")},
					alSym("cnt"),
					8,
					0,
					[]any{alSym("or"), alSym("obj"), 1},
				},
				[]any{alSym("tc-store"), alSym("remset-count"), []any{alSym("+"), alSym("cnt"), 1}},
			},
		},
	}
}

// Returns Wave 2 Sandbox abort/unwind guards (lock cleanup, rt_fatal_str, rt_b_error),
// fuel/stack/memory-budget traps, capability checks, and sandbox-aware rt_alloc_slow.
func xaAirRtW2sGuardRoutines() any {
	return xaAirRtW2sConcat(
		[]any{
			xaAirRtW2sGuardPart01(),
			xaAirRtW2sGuardPart02(),
			xaAirRtW2sGuardPart03(),
			xaAirRtW2sGuardPart04(),
			xaAirRtW2sGuardPart05(),
			xaAirRtW2sGuardPart06(),
		},
	)
}

// Part 01 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_charge .. jev_memo_sync.
// local
func xaAirRtW2sJevPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_jev_charge",
			[]any{[]any{alSym("nbytes"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("left"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65528}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("left"), 0},
					[]any{
						alSym("if"),
						[]any{alSym("u>="), alSym("nbytes"), alSym("left")},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w2s_jev_memo_end"},
							[]any{alSym("call-void"), "rt_sandbox_mem_err"},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65528}},
							0,
							[]any{alSym("-"), alSym("left"), alSym("nbytes")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_jev_depth_inc",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("d"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 448}},
								0,
							},
							1,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("d"), 256},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 448}},
							0,
							0,
						},
						[]any{alSym("call-void"), "rt_w2s_jev_memo_end"},
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_depth"}},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 448}},
					0,
					alSym("d"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_jev_depth_dec",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("d"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 448}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("d"), 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 448}},
						0,
						[]any{alSym("-"), alSym("d"), 1},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_jev_memo_end",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("ht"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69728}},
							0,
						},
					},
					[]any{
						alSym("hbytes"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69736}},
							0,
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 448}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69728}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69736}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69744}},
					0,
					[]any{nil},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("ht"), 0},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("ht"), alSym("hbytes")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_jev_memo_sync",
			[]any{[]any{alSym("ht"), alSym("i64")}},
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
							[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
							[]any{alSym("tc-load"), alSym("gc-major-cnt")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						alSym("ep"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ht")}, 32},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{
							alSym("cap"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ht")}, 0},
						},
						[]any{
							alSym("vlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ht")}, 16},
						},
						[]any{alSym("slots"), alSym("i64"), []any{alSym("+"), alSym("ht"), 48}},
						[]any{alSym("mask"), alSym("i64"), []any{alSym("-"), alSym("cap"), 1}},
						[]any{
							alSym("vv"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69744}},
								0,
							},
						},
						[]any{alSym("vv_p"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("vv")}, 5}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("memset"),
						[]any{alSym("i64->ptr"), alSym("slots")},
						0,
						[]any{alSym("shl"), alSym("cap"), 4},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("vlen")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("orig"),
									alSym("val"),
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), alSym("vv_p")},
										[]any{alSym("shl"), alSym("i"), 1},
										8,
										16,
									},
								},
								[]any{alSym("ek"), alSym("i64"), []any{alSym("val->i64"), alSym("orig")}},
								[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("ek"), 3}},
								[]any{
									alSym("j"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{
											alSym("*"),
											[]any{alSym("xor"), alSym("k"), []any{alSym("shr"), alSym("k"), 30}},
											-7046029254386353131,
										},
										alSym("mask"),
									},
								},
							},
							[]any{
								alSym("while"),
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("slots")},
										[]any{alSym("shl"), alSym("j"), 4},
									},
									0,
								},
								[]any{
									alSym("set!"),
									alSym("j"),
									[]any{alSym("and"), []any{alSym("+"), alSym("j"), 1}, alSym("mask")},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("off"), alSym("i64"), []any{alSym("shl"), alSym("j"), 4}}},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("slots")},
									alSym("off"),
									alSym("ek"),
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("slots")},
									[]any{alSym("+"), alSym("off"), 8},
									[]any{alSym("+"), alSym("i"), 1},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ht")}, 32, alSym("ep")},
				},
			},
		},
	}
}

// Part 02 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_memo_get, jev_memo_put.
// local
func xaAirRtW2sJevPart02() any {
	return []any{[]any{
		alSym("routine"),
		"rt_w2s_jev_memo_get",
		[]any{[]any{alSym("src_val"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val"), alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
				[]any{
					alSym("ht"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69728}},
						0,
					},
				},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("ht"), 0}, []any{alSym("ret"), []any{nil}, 0}},
			[]any{alSym("call-void"), "rt_w2s_jev_memo_sync", alSym("ht")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("key"), alSym("i64"), []any{alSym("val->i64"), alSym("src_val")}},
					[]any{
						alSym("cap"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ht")}, 0},
					},
					[]any{alSym("mask"), alSym("i64"), []any{alSym("-"), alSym("cap"), 1}},
					[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("key"), 3}},
					[]any{
						alSym("idx"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{
								alSym("*"),
								[]any{alSym("xor"), alSym("k"), []any{alSym("shr"), alSym("k"), 30}},
								-7046029254386353131,
							},
							alSym("mask"),
						},
					},
					[]any{alSym("slots"), alSym("i64"), []any{alSym("+"), alSym("ht"), 48}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("off"), alSym("i64"), []any{alSym("shl"), alSym("idx"), 4}},
							[]any{
								alSym("ek"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slots")}, alSym("off")},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("ek"), 0}, []any{alSym("ret"), []any{nil}, 0}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ek"), alSym("key")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("sidx"),
										alSym("i64"),
										[]any{
											alSym("-"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("slots")},
												[]any{alSym("+"), alSym("off"), 8},
											},
											1,
										},
									},
									[]any{
										alSym("vv"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69744}},
											0,
										},
									},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("vv")}, 5}},
										[]any{alSym("+"), []any{alSym("shl"), alSym("sidx"), 1}, 1},
										8,
										16,
									},
									1,
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("idx"),
							[]any{alSym("and"), []any{alSym("+"), alSym("idx"), 1}, alSym("mask")},
						},
					},
				},
				[]any{alSym("ret"), []any{nil}, 0},
			},
		},
	}, []any{alSym("routine"), "rt_w2s_jev_memo_put", []any{[]any{alSym("src_val"), alSym("val")}, []any{alSym("ev_val"), alSym("val")}}, alSym("->"), nil, []any{alSym("let*"), []any{
		[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
		[]any{
			alSym("ht"),
			alSym("i64"),
			[]any{
				alSym("load"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69728}},
				0,
			},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("=="), alSym("ht"), 0},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("m"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 4096, 3, 34, -1, 0}}},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
				[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret")}},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 0, 128},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 8, 0},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 16, 0},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 24, 64},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("m")},
				32,
				[]any{
					alSym("+"),
					[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
					[]any{alSym("tc-load"), alSym("gc-major-cnt")},
				},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 40, 0},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69728}},
				0,
				alSym("m"),
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69736}},
				0,
				4096,
			},
			[]any{alSym("set!"), alSym("ht"), alSym("m")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("vp"), alSym("i64"), []any{alSym("call"), "rt_alloc", 1040}},
					[]any{alSym("vpp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("vp")}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("vpp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), 1040, 8}, 104},
				},
				[]any{alSym("store"), alSym("i64"), alSym("vpp"), 8, 128},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 128},
					[]any{alSym("storex"), alSym("val"), alSym("vpp"), alSym("i"), 8, 16, []any{nil}},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("store"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69744}},
					0,
					[]any{alSym("i64->val"), []any{alSym("or"), alSym("vp"), 5}},
				},
			},
		},
	}, []any{
		alSym("let"),
		[]any{
			[]any{
				alSym("cap"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ht")}, 0},
			},
			[]any{
				alSym("cnt"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ht")}, 8},
			},
			[]any{
				alSym("vlen"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ht")}, 16},
			},
			[]any{
				alSym("vcap"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ht")}, 24},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym(">="), alSym("vlen"), alSym("vcap")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("nvcap"), alSym("i64"), []any{alSym("shl"), alSym("vcap"), 1}},
					[]any{alSym("nlen"), alSym("i64"), []any{alSym("shl"), alSym("nvcap"), 1}},
					[]any{
						alSym("ntot"),
						alSym("i64"),
						[]any{alSym("+"), 16, []any{alSym("shl"), alSym("nvcap"), 4}},
					},
					[]any{alSym("nvp"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("ntot")}},
					[]any{alSym("nvpp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("nvp")}},
					[]any{
						alSym("old_vv"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69744}},
							0,
						},
					},
					[]any{
						alSym("old_p"),
						alSym("i64"),
						[]any{alSym("-"), []any{alSym("val->i64"), alSym("old_vv")}, 5},
					},
					[]any{alSym("copy_cnt"), alSym("i64"), []any{alSym("shl"), alSym("vlen"), 1}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("nvpp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("ntot"), 8}, 104},
				},
				[]any{alSym("store"), alSym("i64"), alSym("nvpp"), 8, alSym("nlen")},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("nlen")},
					[]any{alSym("storex"), alSym("val"), alSym("nvpp"), alSym("i"), 8, 16, []any{nil}},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("set!"), alSym("i"), 0},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("copy_cnt")},
					[]any{
						alSym("call-void"),
						"rt_rem_slot",
						[]any{alSym("+"), alSym("nvp"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("i"), 3}}},
						[]any{
							alSym("val->i64"),
							[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("old_p")}, alSym("i"), 8, 16},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("store"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69744}},
					0,
					[]any{alSym("i64->val"), []any{alSym("or"), alSym("nvp"), 5}},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ht")}, 24, alSym("nvcap")},
			},
		},
		[]any{alSym("call-void"), "rt_w2s_jev_memo_sync", alSym("ht")},
		[]any{
			alSym("if"),
			[]any{alSym(">="), []any{alSym("shl"), alSym("cnt"), 1}, alSym("cap")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("old_bytes"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69736}},
							0,
						},
					},
					[]any{alSym("new_bytes"), alSym("i64"), []any{alSym("shl"), alSym("old_bytes"), 1}},
					[]any{alSym("new_cap"), alSym("i64"), []any{alSym("shl"), alSym("cap"), 1}},
					[]any{alSym("nmask"), alSym("i64"), []any{alSym("-"), alSym("new_cap"), 1}},
					[]any{
						alSym("nht"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("mmap"), 0, alSym("new_bytes"), 3, 34, -1, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("nht"), 0}, []any{alSym("u>"), alSym("nht"), -4096}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2s_jev_memo_end"},
						[]any{alSym("call-void"), "rt_gc_oom"},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nht")}, 0, alSym("new_cap")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nht")}, 8, alSym("cnt")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nht")}, 16, alSym("vlen")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("nht")},
					24,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ht")}, 24},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("nht")},
					32,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ht")}, 32},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nht")}, 40, 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("oslots"), alSym("i64"), []any{alSym("+"), alSym("ht"), 48}},
						[]any{alSym("nslots"), alSym("i64"), []any{alSym("+"), alSym("nht"), 48}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("cap")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("off"), alSym("i64"), []any{alSym("shl"), alSym("i"), 4}},
								[]any{
									alSym("ek"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oslots")}, alSym("off")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("ek"), 0},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("ev"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("oslots")},
												[]any{alSym("+"), alSym("off"), 8},
											},
										},
										[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("ek"), 3}},
										[]any{
											alSym("j"),
											alSym("i64"),
											[]any{
												alSym("and"),
												[]any{
													alSym("*"),
													[]any{alSym("xor"), alSym("k"), []any{alSym("shr"), alSym("k"), 30}},
													-7046029254386353131,
												},
												alSym("nmask"),
											},
										},
									},
									[]any{
										alSym("while"),
										[]any{
											alSym("!="),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("nslots")},
												[]any{alSym("shl"), alSym("j"), 4},
											},
											0,
										},
										[]any{
											alSym("set!"),
											alSym("j"),
											[]any{alSym("and"), []any{alSym("+"), alSym("j"), 1}, alSym("nmask")},
										},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("noff"), alSym("i64"), []any{alSym("shl"), alSym("j"), 4}}},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("nslots")},
											alSym("noff"),
											alSym("ek"),
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("nslots")},
											[]any{alSym("+"), alSym("noff"), 8},
											alSym("ev"),
										},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("sys-void"), alSym("munmap"), alSym("ht"), alSym("old_bytes")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69728}},
					0,
					alSym("nht"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69736}},
					0,
					alSym("new_bytes"),
				},
				[]any{alSym("set!"), alSym("ht"), alSym("nht")},
				[]any{alSym("set!"), alSym("cap"), alSym("new_cap")},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("sk"), alSym("i64"), []any{alSym("val->i64"), alSym("src_val")}},
				[]any{alSym("mask"), alSym("i64"), []any{alSym("-"), alSym("cap"), 1}},
				[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("sk"), 3}},
				[]any{
					alSym("idx"),
					alSym("i64"),
					[]any{
						alSym("and"),
						[]any{
							alSym("*"),
							[]any{alSym("xor"), alSym("k"), []any{alSym("shr"), alSym("k"), 30}},
							-7046029254386353131,
						},
						alSym("mask"),
					},
				},
				[]any{alSym("slots"), alSym("i64"), []any{alSym("+"), alSym("ht"), 48}},
				[]any{
					alSym("vv"),
					alSym("val"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69744}},
						0,
					},
				},
				[]any{alSym("vp"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("vv")}, 5}},
			},
			[]any{
				alSym("while"),
				[]any{alSym("=="), 1, 1},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("off"), alSym("i64"), []any{alSym("shl"), alSym("idx"), 4}},
						[]any{
							alSym("ek"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slots")}, alSym("off")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ek"), alSym("sk")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sidx"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("slots")},
											[]any{alSym("+"), alSym("off"), 8},
										},
										1,
									},
								},
							},
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), alSym("vp"), []any{alSym("+"), 24, []any{alSym("shl"), alSym("sidx"), 4}}},
								[]any{alSym("val->i64"), alSym("ev_val")},
							},
							[]any{alSym("ret")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ek"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), alSym("vp"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("vlen"), 4}}},
								alSym("sk"),
							},
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), alSym("vp"), []any{alSym("+"), 24, []any{alSym("shl"), alSym("vlen"), 4}}},
								[]any{alSym("val->i64"), alSym("ev_val")},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("ht")},
								16,
								[]any{alSym("+"), alSym("vlen"), 1},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("slots")},
								alSym("off"),
								alSym("sk"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("slots")},
								[]any{alSym("+"), alSym("off"), 8},
								[]any{alSym("+"), alSym("vlen"), 1},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("ht")},
								8,
								[]any{alSym("+"), alSym("cnt"), 1},
							},
							[]any{alSym("ret")},
						},
					},
					[]any{
						alSym("set!"),
						alSym("idx"),
						[]any{alSym("and"), []any{alSym("+"), alSym("idx"), 1}, alSym("mask")},
					},
				},
			},
		},
	}}}}
}

// Part 03 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_rawbox, jev_tagbox1, jev_map.
// local
func xaAirRtW2sJevPart03() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_jev_rawbox",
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
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
					[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), alSym("tg")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u<"), alSym("obj"), alSym("lo")},
						[]any{alSym("u>="), alSym("obj"), alSym("hi")},
					},
					[]any{alSym("ret"), alSym("v")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("hdr"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
						},
						[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
					},
					[]any{alSym("call-void"), "rt_w2s_jev_charge", alSym("totb")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("dst"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
							[]any{
								alSym("src"),
								alSym("i64"),
								[]any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, alSym("tg")},
							},
						},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), alSym("dst")},
							[]any{alSym("i64->ptr"), alSym("src")},
							alSym("totb"),
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("res"),
									alSym("val"),
									[]any{alSym("i64->val"), []any{alSym("or"), alSym("dst"), alSym("tg")}},
								},
							},
							[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("v"), alSym("res")},
							[]any{alSym("ret"), alSym("res")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_jev_tagbox1",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("lo"), alSym("i64")},
				[]any{alSym("hi"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w2s_jev_depth_inc"},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w0"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("obj0"), alSym("i64"), []any{alSym("-"), alSym("w0"), 5}},
					[]any{
						alSym("in_jit"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u>="), alSym("obj0"), alSym("lo")},
								[]any{alSym("u<"), alSym("obj0"), alSym("hi")},
							},
							1,
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("in_jit"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("hdr0"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj0")}, 0},
							},
							[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr0"), 8}},
						},
						[]any{alSym("call-void"), "rt_w2s_jev_charge", alSym("totb")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("dst"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
								[]any{alSym("dv"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("dst"), 5}}},
							},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), alSym("dst")},
								[]any{alSym("i64->ptr"), alSym("obj0")},
								alSym("totb"),
							},
							[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("dst")}, 8, []any{nil}},
							[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("v"), alSym("dv")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("f0"),
										alSym("val"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("obj0")}, 8},
									},
									[]any{
										alSym("f1"),
										alSym("val"),
										[]any{alSym("call"), "rt_w2s_jev_rec", alSym("f0"), alSym("lo"), alSym("hi")},
									},
								},
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dv")}, 5}, 8},
									[]any{alSym("val->i64"), alSym("f1")},
								},
								[]any{alSym("call-void"), "rt_w2s_jev_depth_dec"},
								[]any{alSym("ret"), alSym("dv")},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("f0"),
							alSym("val"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("obj0")}, 8},
						},
						[]any{
							alSym("f1"),
							alSym("val"),
							[]any{alSym("call"), "rt_w2s_jev_rec", alSym("f0"), alSym("lo"), alSym("hi")},
						},
						[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("val->i64"), alSym("f1")},
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("v"), alSym("v")},
							[]any{alSym("call-void"), "rt_w2s_jev_depth_dec"},
							[]any{alSym("ret"), alSym("v")},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("totb"),
								alSym("i64"),
								[]any{
									alSym("shr"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
									8,
								},
							},
						},
						[]any{alSym("call-void"), "rt_w2s_jev_charge", alSym("totb")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("dst"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
								[]any{alSym("src"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
							},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), alSym("dst")},
								[]any{alSym("i64->ptr"), alSym("src")},
								alSym("totb"),
							},
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), alSym("dst"), 8},
								[]any{alSym("val->i64"), alSym("f1")},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("res"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("dst"), 5}}}},
								[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("v"), alSym("res")},
								[]any{alSym("call-void"), "rt_w2s_jev_depth_dec"},
								[]any{alSym("ret"), alSym("res")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_jev_map",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("lo"), alSym("i64")},
				[]any{alSym("hi"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w2s_jev_depth_inc"},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("obj0"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
					[]any{
						alSym("in_jit"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u>="), alSym("obj0"), alSym("lo")},
								[]any{alSym("u<"), alSym("obj0"), alSym("hi")},
							},
							1,
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("in_jit"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2s_jev_charge", 24},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("dst"), alSym("i64"), []any{alSym("call"), "rt_alloc", 24}},
								[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dst")}},
								[]any{alSym("dv"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("dst"), 5}}},
							},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, 6312},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("dp"),
								8,
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj0")}, 8},
							},
							[]any{alSym("store"), alSym("val"), alSym("dp"), 16, []any{nil}},
							[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("v"), alSym("dv")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("r0"),
										alSym("val"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("obj0")}, 16},
									},
									[]any{
										alSym("r1"),
										alSym("val"),
										[]any{alSym("call"), "rt_w2s_jev_rec", alSym("r0"), alSym("lo"), alSym("hi")},
									},
								},
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dv")}, 5}, 16},
									[]any{alSym("val->i64"), alSym("r1")},
								},
								[]any{alSym("call-void"), "rt_w2s_jev_depth_dec"},
								[]any{alSym("ret"), alSym("dv")},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("r0"),
							alSym("val"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("obj0")}, 16},
						},
						[]any{
							alSym("r1"),
							alSym("val"),
							[]any{alSym("call"), "rt_w2s_jev_rec", alSym("r0"), alSym("lo"), alSym("hi")},
						},
						[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("val->i64"), alSym("r1")},
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("obj")}, 16},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("v"), alSym("v")},
							[]any{alSym("call-void"), "rt_w2s_jev_depth_dec"},
							[]any{alSym("ret"), alSym("v")},
						},
					},
					[]any{alSym("call-void"), "rt_w2s_jev_charge", 24},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("dst"), alSym("i64"), []any{alSym("call"), "rt_alloc", 24}},
							[]any{alSym("src"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
							[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dst")}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, 6312},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("dp"),
							8,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("src")}, 8},
						},
						[]any{
							alSym("call-void"),
							"rt_rem_slot",
							[]any{alSym("+"), alSym("dst"), 16},
							[]any{alSym("val->i64"), alSym("r1")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("res"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("dst"), 5}}}},
							[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("v"), alSym("res")},
							[]any{alSym("call-void"), "rt_w2s_jev_depth_dec"},
							[]any{alSym("ret"), alSym("res")},
						},
					},
				},
			},
		},
	}
}

// Part 04 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_hnode, jev_vec.
// local
func xaAirRtW2sJevPart04() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2s_jev_hnode",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("lo"), alSym("i64")},
				[]any{alSym("hi"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w2s_jev_depth_inc"},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("obj0"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
					[]any{
						alSym("hdr0"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj0")}, 0},
					},
					[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr0"), 8}},
					[]any{
						alSym("nslots"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("-"), alSym("totb"), 16}, 3},
					},
					[]any{
						alSym("in_jit"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u>="), alSym("obj0"), alSym("lo")},
								[]any{alSym("u<"), alSym("obj0"), alSym("hi")},
							},
							1,
							0,
						},
					},
					[]any{alSym("dv"), alSym("val"), alSym("v")},
					[]any{alSym("cloned"), alSym("i64"), 0},
					[]any{alSym("k"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("in_jit"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2s_jev_charge", alSym("totb")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("dst"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
								[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
								[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dst")}},
								[]any{alSym("i"), alSym("i64"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("dp"),
								0,
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("dp"),
								8,
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("nslots")},
								[]any{alSym("storex"), alSym("val"), alSym("dp"), alSym("i"), 8, 16, []any{nil}},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{alSym("set!"), alSym("dv"), []any{alSym("i64->val"), []any{alSym("or"), alSym("dst"), 5}}},
							[]any{alSym("set!"), alSym("cloned"), 1},
							[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("v"), alSym("dv")},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("k"), alSym("nslots")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("src_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
							[]any{
								alSym("ov"),
								alSym("val"),
								[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("src_i")}, alSym("k"), 8, 16},
							},
							[]any{
								alSym("nv"),
								alSym("val"),
								[]any{alSym("call"), "rt_w2s_jev_rec", alSym("ov"), alSym("lo"), alSym("hi")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("cloned"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ov2"),
										alSym("val"),
										[]any{
											alSym("loadx"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
											alSym("k"),
											8,
											16,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{alSym("val->i64"), alSym("nv")},
										[]any{alSym("val->i64"), alSym("ov2")},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_w2s_jev_charge", alSym("totb")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("dst"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
												[]any{alSym("src2"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
												[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dst")}},
												[]any{alSym("j"), alSym("i64"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dp"),
												0,
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("src2")}, 0},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dp"),
												8,
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("src2")}, 8},
											},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("j"), alSym("nslots")},
												[]any{alSym("storex"), alSym("val"), alSym("dp"), alSym("j"), 8, 16, []any{nil}},
												[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
											},
											[]any{alSym("set!"), alSym("dv"), []any{alSym("i64->val"), []any{alSym("or"), alSym("dst"), 5}}},
											[]any{alSym("set!"), alSym("cloned"), 1},
											[]any{alSym("set!"), alSym("j"), 0},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("j"), alSym("k")},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("el_j"),
															alSym("val"),
															[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("src2")}, alSym("j"), 8, 16},
														},
														[]any{alSym("dst_j"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dv")}, 5}},
													},
													[]any{
														alSym("call-void"),
														"rt_rem_slot",
														[]any{alSym("+"), alSym("dst_j"), 16, []any{alSym("*"), alSym("j"), 8}},
														[]any{alSym("val->i64"), alSym("el_j")},
													},
												},
												[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
											},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("cloned"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("dst_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dv")}, 5}}},
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									[]any{alSym("+"), alSym("dst_i"), 16, []any{alSym("*"), alSym("k"), 8}},
									[]any{alSym("val->i64"), alSym("nv")},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("in_jit"), 0},
					[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("v"), alSym("dv")},
				},
				[]any{alSym("call-void"), "rt_w2s_jev_depth_dec"},
				[]any{alSym("ret"), alSym("dv")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_jev_vec",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("lo"), alSym("i64")},
				[]any{alSym("hi"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w2s_jev_depth_inc"},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("obj0"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj0")}, 8},
					},
					[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("*"), alSym("n"), 8}}},
					[]any{
						alSym("in_jit"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u>="), alSym("obj0"), alSym("lo")},
								[]any{alSym("u<"), alSym("obj0"), alSym("hi")},
							},
							1,
							0,
						},
					},
					[]any{alSym("dv"), alSym("val"), alSym("v")},
					[]any{alSym("cloned"), alSym("i64"), 0},
					[]any{alSym("k"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("in_jit"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2s_jev_charge", alSym("totb")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("dst"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
								[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dst")}},
								[]any{alSym("i"), alSym("i64"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("dp"),
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 104},
							},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("n")},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("n")},
								[]any{alSym("storex"), alSym("val"), alSym("dp"), alSym("i"), 8, 16, []any{nil}},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{alSym("set!"), alSym("dv"), []any{alSym("i64->val"), []any{alSym("or"), alSym("dst"), 5}}},
							[]any{alSym("set!"), alSym("cloned"), 1},
							[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("v"), alSym("dv")},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("k"), alSym("n")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("src_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
							[]any{
								alSym("ov"),
								alSym("val"),
								[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("src_i")}, alSym("k"), 8, 16},
							},
							[]any{
								alSym("nv"),
								alSym("val"),
								[]any{alSym("call"), "rt_w2s_jev_rec", alSym("ov"), alSym("lo"), alSym("hi")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("cloned"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ov2"),
										alSym("val"),
										[]any{
											alSym("loadx"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
											alSym("k"),
											8,
											16,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{alSym("val->i64"), alSym("nv")},
										[]any{alSym("val->i64"), alSym("ov2")},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_w2s_jev_charge", alSym("totb")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("dst"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
												[]any{alSym("src2"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
												[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dst")}},
												[]any{alSym("j"), alSym("i64"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dp"),
												0,
												[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 104},
											},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("n")},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("j"), alSym("n")},
												[]any{alSym("storex"), alSym("val"), alSym("dp"), alSym("j"), 8, 16, []any{nil}},
												[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
											},
											[]any{alSym("set!"), alSym("dv"), []any{alSym("i64->val"), []any{alSym("or"), alSym("dst"), 5}}},
											[]any{alSym("set!"), alSym("cloned"), 1},
											[]any{alSym("set!"), alSym("j"), 0},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("j"), alSym("k")},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("el_j"),
															alSym("val"),
															[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("src2")}, alSym("j"), 8, 16},
														},
														[]any{alSym("dst_j"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dv")}, 5}},
													},
													[]any{
														alSym("call-void"),
														"rt_rem_slot",
														[]any{alSym("+"), alSym("dst_j"), 16, []any{alSym("*"), alSym("j"), 8}},
														[]any{alSym("val->i64"), alSym("el_j")},
													},
												},
												[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
											},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("cloned"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("dst_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dv")}, 5}}},
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									[]any{alSym("+"), alSym("dst_i"), 16, []any{alSym("*"), alSym("k"), 8}},
									[]any{alSym("val->i64"), alSym("nv")},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("in_jit"), 0},
					[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("v"), alSym("dv")},
				},
				[]any{alSym("call-void"), "rt_w2s_jev_depth_dec"},
				[]any{alSym("ret"), alSym("dv")},
			},
		},
	}
}

// Part 05 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_pair_mark_clean .. jev_pair.
// local
func xaAirRtW2sJevPart05() any {
	return []any{[]any{
		alSym("routine"),
		"rt_w2s_jev_pair_mark_clean",
		[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("clean_cnt"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("p"), alSym("val"), alSym("v")}, []any{alSym("i"), alSym("i64"), 0}},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("clean_cnt")},
				[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("p"), alSym("p")},
				[]any{
					alSym("set!"),
					alSym("p"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("p")}, 1}},
						16,
					},
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
			},
		},
		[]any{alSym("call-void"), "rt_w2s_jev_depth_dec"},
		[]any{alSym("ret"), alSym("v")},
	}, []any{
		alSym("routine"),
		"rt_w2s_jev_pair_copy_prefix",
		[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("clean_cnt"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("val"), alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("head_res"), alSym("val"), []any{nil}},
				[]any{alSym("prev"), alSym("val"), []any{nil}},
				[]any{alSym("p"), alSym("val"), alSym("v")},
				[]any{alSym("i"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("clean_cnt")},
				[]any{alSym("call-void"), "rt_w2s_jev_charge", 24},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("hd"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("p")}, 1}},
								8,
							},
						},
						[]any{alSym("nc"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("hd"), []any{nil}}},
					},
					[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("p"), alSym("nc")},
					[]any{
						alSym("set!"),
						alSym("p"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("p")}, 1}},
							16,
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("val->i64"), alSym("prev")}, 7},
						[]any{alSym("set!"), alSym("head_res"), alSym("nc")},
						[]any{
							alSym("call-void"),
							"rt_rem_slot",
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("prev")}, 1}, 16},
							[]any{alSym("val->i64"), alSym("nc")},
						},
					},
					[]any{alSym("set!"), alSym("prev"), alSym("nc")},
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
			},
			[]any{alSym("ret"), alSym("head_res"), alSym("prev")},
		},
	}, []any{
		alSym("routine"),
		"rt_w2s_jev_pair_finish_prefix",
		[]any{
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("clean_cnt"), alSym("i64")},
			[]any{alSym("tail"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("head_res"), alSym("val"), []any{nil}},
				[]any{alSym("prev"), alSym("val"), []any{nil}},
			},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("hp"), alSym("val")}, []any{alSym("pv"), alSym("val")}},
				[]any{alSym("call"), "rt_w2s_jev_pair_copy_prefix", alSym("v"), alSym("clean_cnt")},
				[]any{alSym("set!"), alSym("head_res"), alSym("hp")},
				[]any{alSym("set!"), alSym("prev"), alSym("pv")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("prev")}, 7},
				[]any{alSym("set!"), alSym("head_res"), alSym("tail")},
				[]any{
					alSym("call-void"),
					"rt_rem_slot",
					[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("prev")}, 1}, 16},
					[]any{alSym("val->i64"), alSym("tail")},
				},
			},
			[]any{alSym("call-void"), "rt_w2s_jev_depth_dec"},
			[]any{alSym("ret"), alSym("head_res")},
		},
	}, []any{
		alSym("routine"),
		"rt_w2s_jev_pair",
		[]any{
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("lo"), alSym("i64")},
			[]any{alSym("hi"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w2s_jev_depth_inc"},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("cur"), alSym("val"), alSym("v")},
				[]any{alSym("clean_cnt"), alSym("i64"), 0},
				[]any{alSym("dirty_has_eh"), alSym("i64"), 0},
				[]any{alSym("first_eh"), alSym("val"), []any{nil}},
			},
			[]any{
				alSym("while"),
				[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u>="), alSym("obj"), alSym("lo")},
							[]any{alSym("u<"), alSym("obj"), alSym("hi")},
						},
						[]any{alSym("break")},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("cached"), alSym("val")}, []any{alSym("hit"), alSym("i64")}},
						[]any{alSym("call"), "rt_w2s_jev_memo_get", alSym("cur")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("hit"), 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("val->i64"), alSym("cached")},
									[]any{alSym("val->i64"), alSym("cur")},
								},
								[]any{alSym("tailcall"), "rt_w2s_jev_pair_mark_clean", alSym("v"), alSym("clean_cnt")},
								[]any{
									alSym("tailcall"),
									"rt_w2s_jev_pair_finish_prefix",
									alSym("v"),
									alSym("clean_cnt"),
									alSym("cached"),
								},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("hd"),
								alSym("val"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
							},
							[]any{
								alSym("eh"),
								alSym("val"),
								[]any{alSym("call"), "rt_w2s_jev_rec", alSym("hd"), alSym("lo"), alSym("hi")},
							},
							[]any{
								alSym("hd2"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("val->i64"), alSym("eh")},
								[]any{alSym("val->i64"), alSym("hd2")},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("first_eh"), alSym("eh")},
								[]any{alSym("set!"), alSym("dirty_has_eh"), 1},
								[]any{alSym("break")},
							},
						},
						[]any{alSym("set!"), alSym("clean_cnt"), []any{alSym("+"), alSym("clean_cnt"), 1}},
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
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("acc"),
							alSym("val"),
							[]any{alSym("call"), "rt_w2s_jev_rec", alSym("cur"), alSym("lo"), alSym("hi")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("val->i64"), alSym("acc")},
							[]any{alSym("val->i64"), alSym("cur")},
						},
						[]any{alSym("tailcall"), "rt_w2s_jev_pair_mark_clean", alSym("v"), alSym("clean_cnt")},
						[]any{
							alSym("tailcall"),
							"rt_w2s_jev_pair_finish_prefix",
							alSym("v"),
							alSym("clean_cnt"),
							alSym("acc"),
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("head_res"), alSym("val"), []any{nil}},
					[]any{alSym("prev"), alSym("val"), []any{nil}},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("hp"), alSym("val")}, []any{alSym("pv"), alSym("val")}},
					[]any{alSym("call"), "rt_w2s_jev_pair_copy_prefix", alSym("v"), alSym("clean_cnt")},
					[]any{alSym("set!"), alSym("head_res"), alSym("hp")},
					[]any{alSym("set!"), alSym("prev"), alSym("pv")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("dirty_has_eh"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2s_jev_charge", 24},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nc"),
									alSym("val"),
									[]any{alSym("call"), "rt_b_cons", alSym("first_eh"), []any{nil}},
								},
							},
							[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("cur"), alSym("nc")},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("val->i64"), alSym("prev")}, 7},
								[]any{alSym("set!"), alSym("head_res"), alSym("nc")},
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("prev")}, 1}, 16},
									[]any{alSym("val->i64"), alSym("nc")},
								},
							},
							[]any{alSym("set!"), alSym("prev"), alSym("nc")},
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
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("cached"), alSym("val")}, []any{alSym("hit"), alSym("i64")}},
						[]any{alSym("call"), "rt_w2s_jev_memo_get", alSym("cur")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("hit"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("val->i64"), alSym("prev")}, 7},
									[]any{alSym("set!"), alSym("head_res"), alSym("cached")},
									[]any{
										alSym("call-void"),
										"rt_rem_slot",
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("prev")}, 1}, 16},
										[]any{alSym("val->i64"), alSym("cached")},
									},
								},
								[]any{alSym("call-void"), "rt_w2s_jev_depth_dec"},
								[]any{alSym("ret"), alSym("head_res")},
							},
						},
					},
					[]any{alSym("call-void"), "rt_w2s_jev_charge", 24},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("nc"), alSym("val"), []any{alSym("call"), "rt_b_cons", []any{nil}, []any{nil}}}},
						[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("cur"), alSym("nc")},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("val->i64"), alSym("prev")}, 7},
							[]any{alSym("set!"), alSym("head_res"), alSym("nc")},
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("prev")}, 1}, 16},
								[]any{alSym("val->i64"), alSym("nc")},
							},
						},
						[]any{alSym("set!"), alSym("prev"), alSym("nc")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("hd"),
									alSym("val"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
										8,
									},
								},
								[]any{
									alSym("eh"),
									alSym("val"),
									[]any{alSym("call"), "rt_w2s_jev_rec", alSym("hd"), alSym("lo"), alSym("hi")},
								},
							},
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nc")}, 1}, 8},
								[]any{alSym("val->i64"), alSym("eh")},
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
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("acc"),
							alSym("val"),
							[]any{alSym("call"), "rt_w2s_jev_rec", alSym("cur"), alSym("lo"), alSym("hi")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("val->i64"), alSym("prev")}, 7},
						[]any{alSym("set!"), alSym("head_res"), alSym("acc")},
						[]any{
							alSym("call-void"),
							"rt_rem_slot",
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("prev")}, 1}, 16},
							[]any{alSym("val->i64"), alSym("acc")},
						},
					},
					[]any{alSym("call-void"), "rt_w2s_jev_depth_dec"},
					[]any{alSym("ret"), alSym("head_res")},
				},
			},
		},
	}}
}

// Part 06 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_rec, jit_evacuate_val, cleanup_jit_chain.
// local
func xaAirRtW2sJevPart06() any {
	return []any{[]any{alSym("routine"), "rt_w2s_jev_rec", []any{
		[]any{alSym("v"), alSym("val")},
		[]any{alSym("lo"), alSym("i64")},
		[]any{alSym("hi"), alSym("i64")},
	}, alSym("->"), []any{alSym("val")}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
			[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
		},
		[]any{
			alSym("if"),
			[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 0}, []any{alSym("=="), alSym("w"), 7}},
			[]any{alSym("ret"), alSym("v")},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
				[]any{
					alSym("bud"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 472}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("bud"), 0},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("nb"), alSym("i64"), []any{alSym("-"), alSym("bud"), 1}}},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("nb"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w2s_jev_memo_end"},
							[]any{alSym("call-void"), "rt_sandbox_mem_err"},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 472}},
						0,
						alSym("nb"),
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tg"), 4},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_w2s_jev_memo_end"},
				[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_clo_jit"}},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), alSym("tg")}},
				[]any{
					alSym("in_jit"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u>="), alSym("obj"), alSym("lo")},
							[]any{alSym("u<"), alSym("obj"), alSym("hi")},
						},
						1,
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 3},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("sv"),
							alSym("val"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
						},
						[]any{alSym("so"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("sv")}, 2}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("in_jit"), 0},
							[]any{
								alSym("and"),
								[]any{alSym("u>="), alSym("so"), alSym("lo")},
								[]any{alSym("u<"), alSym("so"), alSym("hi")},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("cached"), alSym("val")}, []any{alSym("hit"), alSym("i64")}},
								[]any{alSym("call"), "rt_w2s_jev_memo_get", alSym("v")},
								[]any{alSym("if"), []any{alSym("!="), alSym("hit"), 0}, []any{alSym("ret"), alSym("cached")}},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("slen"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 8},
									},
									[]any{
										alSym("chgb"),
										alSym("i64"),
										[]any{alSym("+"), 32, []any{alSym("and"), []any{alSym("+"), alSym("slen"), 24}, -8}},
									},
								},
								[]any{alSym("call-void"), "rt_w2s_jev_charge", alSym("chgb")},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("res"), alSym("val"), []any{alSym("call"), "rt_b_string_to_symbol", alSym("sv")}}},
									[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("v"), alSym("res")},
									[]any{alSym("ret"), alSym("res")},
								},
							},
						},
					},
					[]any{alSym("ret"), alSym("v")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 6},
				[]any{
					alSym("progn"),
					[]any{alSym("if"), []any{alSym("=="), alSym("in_jit"), 0}, []any{alSym("ret"), alSym("v")}},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("cached"), alSym("val")}, []any{alSym("hit"), alSym("i64")}},
						[]any{alSym("call"), "rt_w2s_jev_memo_get", alSym("v")},
						[]any{alSym("if"), []any{alSym("!="), alSym("hit"), 0}, []any{alSym("ret"), alSym("cached")}},
					},
					[]any{alSym("tailcall"), "rt_w2s_jev_rawbox", alSym("v"), alSym("lo"), alSym("hi")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 2},
				[]any{
					alSym("progn"),
					[]any{alSym("if"), []any{alSym("=="), alSym("in_jit"), 0}, []any{alSym("ret"), alSym("v")}},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("cached"), alSym("val")}, []any{alSym("hit"), alSym("i64")}},
						[]any{alSym("call"), "rt_w2s_jev_memo_get", alSym("v")},
						[]any{alSym("if"), []any{alSym("!="), alSym("hit"), 0}, []any{alSym("ret"), alSym("cached")}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("slen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
							},
							[]any{
								alSym("chgb"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("+"), alSym("slen"), 24}, -8},
							},
						},
						[]any{alSym("call-void"), "rt_w2s_jev_charge", alSym("chgb")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("res"),
									alSym("val"),
									[]any{alSym("call"), "rt_w2s_str_from_buf", []any{alSym("+"), alSym("obj"), 16}, alSym("slen")},
								},
							},
							[]any{alSym("call-void"), "rt_w2s_jev_memo_put", alSym("v"), alSym("res")},
							[]any{alSym("ret"), alSym("res")},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 1},
				[]any{
					alSym("progn"),
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("cached"), alSym("val")}, []any{alSym("hit"), alSym("i64")}},
						[]any{alSym("call"), "rt_w2s_jev_memo_get", alSym("v")},
						[]any{alSym("if"), []any{alSym("!="), alSym("hit"), 0}, []any{alSym("ret"), alSym("cached")}},
					},
					[]any{alSym("tailcall"), "rt_w2s_jev_pair", alSym("v"), alSym("lo"), alSym("hi")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 5},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("sub"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
								248,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("sub"), 56},
							[]any{alSym("=="), alSym("sub"), 72},
							[]any{alSym("=="), alSym("sub"), 88},
							[]any{alSym("=="), alSym("sub"), 136},
							[]any{alSym("=="), alSym("sub"), 184},
							[]any{alSym("=="), alSym("sub"), 208},
							[]any{alSym("=="), alSym("sub"), 216},
							[]any{alSym("=="), alSym("sub"), 248},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("if"), []any{alSym("=="), alSym("in_jit"), 0}, []any{alSym("ret"), alSym("v")}},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("cached"), alSym("val")}, []any{alSym("hit"), alSym("i64")}},
								[]any{alSym("call"), "rt_w2s_jev_memo_get", alSym("v")},
								[]any{alSym("if"), []any{alSym("!="), alSym("hit"), 0}, []any{alSym("ret"), alSym("cached")}},
							},
							[]any{alSym("tailcall"), "rt_w2s_jev_rawbox", alSym("v"), alSym("lo"), alSym("hi")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("sub"), 104},
							[]any{alSym("=="), alSym("sub"), 232},
							[]any{alSym("=="), alSym("sub"), 168},
							[]any{alSym("=="), alSym("sub"), 40},
							[]any{alSym("=="), alSym("sub"), 64},
							[]any{alSym("=="), alSym("sub"), 120},
							[]any{alSym("=="), alSym("sub"), 152},
							[]any{alSym("=="), alSym("sub"), 176},
							[]any{alSym("=="), alSym("sub"), 200},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("cached"), alSym("val")}, []any{alSym("hit"), alSym("i64")}},
								[]any{alSym("call"), "rt_w2s_jev_memo_get", alSym("v")},
								[]any{alSym("if"), []any{alSym("!="), alSym("hit"), 0}, []any{alSym("ret"), alSym("cached")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 104},
								[]any{alSym("tailcall"), "rt_w2s_jev_vec", alSym("v"), alSym("lo"), alSym("hi")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 232},
								[]any{alSym("tailcall"), "rt_w2s_jev_hnode", alSym("v"), alSym("lo"), alSym("hi")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 168},
								[]any{alSym("tailcall"), "rt_w2s_jev_map", alSym("v"), alSym("lo"), alSym("hi")},
							},
							[]any{alSym("tailcall"), "rt_w2s_jev_tagbox1", alSym("v"), alSym("lo"), alSym("hi")},
						},
					},
				},
			},
			[]any{alSym("ret"), alSym("v")},
		},
	}}, []any{
		alSym("routine"),
		"rt_jit_evacuate_val",
		[]any{
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("lo"), alSym("i64")},
			[]any{alSym("hi"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{alSym("call"), "rt_ext_bytes_prescan_no_host_chk", []any{alSym("val->i64"), alSym("v")}},
				0,
			},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
				[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 0}, []any{alSym("=="), alSym("w"), 7}},
				[]any{alSym("ret"), alSym("v")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("res"),
						alSym("val"),
						[]any{alSym("call"), "rt_w2s_jev_rec", alSym("v"), alSym("lo"), alSym("hi")},
					},
				},
				[]any{alSym("call-void"), "rt_w2s_jev_memo_end"},
				[]any{alSym("ret"), alSym("res")},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_w2s_cleanup_jit_chain",
		[]any{[]any{alSym("stop_node"), alSym("i64")}, []any{alSym("kept_in"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
				[]any{alSym("kept"), alSym("val"), alSym("kept_in")},
			},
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
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("node"), 0},
							[]any{alSym("=="), alSym("node"), alSym("stop_node")},
						},
						[]any{alSym("break")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 448}},
						0,
						0,
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 472}},
						0,
						0,
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65528}},
						0,
						0,
					},
					[]any{
						alSym("set!"),
						alSym("kept"),
						[]any{
							alSym("call"),
							"rt_jit_evacuate_val",
							alSym("kept"),
							alSym("node"),
							[]any{alSym("+"), alSym("node"), 33554432},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nxt"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554424}},
									0,
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
							0,
							alSym("nxt"),
						},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("node"), 33554432},
					},
				},
			},
			[]any{alSym("ret"), alSym("kept")},
		},
	}}
}

// Returns Wave 2 Sandbox JIT-result evacuation helpers (memoization, raw/tagged boxing,
// map/hnode/vec/pair/record copying) and the JIT-unit cleanup chain walker.
func xaAirRtW2sJevRoutines() any {
	return xaAirRtW2sConcat(
		[]any{
			xaAirRtW2sJevPart01(),
			xaAirRtW2sJevPart02(),
			xaAirRtW2sJevPart03(),
			xaAirRtW2sJevPart04(),
			xaAirRtW2sJevPart05(),
			xaAirRtW2sJevPart06(),
		},
	)
}

// Part 01 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: sb_parse_cap_tok .. sb_parse_caps.
// local
func xaAirRtW2sSbPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_sb_parse_cap_tok",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("buf")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("n"), 2},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("c0"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 0}},
							},
							[]any{
								alSym("c1"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 1}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("=="), alSym("c0"), 105}, []any{alSym("=="), alSym("c1"), 111}},
							[]any{alSym("ret"), 1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("=="), alSym("c0"), 102}, []any{alSym("=="), alSym("c1"), 115}},
							[]any{alSym("ret"), 6},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("n"), 3},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("c0"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 0}},
							},
							[]any{
								alSym("c1"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 1}},
							},
							[]any{
								alSym("c2"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 2}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("c0"), 110},
								[]any{alSym("=="), alSym("c1"), 101},
								[]any{alSym("=="), alSym("c2"), 116},
							},
							[]any{alSym("ret"), 8},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("c0"), 106},
								[]any{alSym("=="), alSym("c1"), 105},
								[]any{alSym("=="), alSym("c2"), 116},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("c0"), 102},
								[]any{alSym("=="), alSym("c1"), 102},
								[]any{alSym("=="), alSym("c2"), 105},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("c0"), 116},
								[]any{alSym("=="), alSym("c1"), 114},
								[]any{alSym("=="), alSym("c2"), 121},
							},
							[]any{alSym("ret"), 128},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("c0"), 100},
								[]any{alSym("=="), alSym("c1"), 121},
								[]any{alSym("=="), alSym("c2"), 110},
							},
							[]any{alSym("ret"), 256},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("n"), 4},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{
								alSym("=="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 0}},
								101,
							},
							[]any{
								alSym("=="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 1}},
								120,
							},
							[]any{
								alSym("=="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 2}},
								101,
							},
							[]any{
								alSym("=="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 3}},
								99,
							},
						},
						[]any{alSym("ret"), 16},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("n"), 5},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("=="),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 0}},
									102,
								},
								[]any{
									alSym("=="),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 1}},
									115,
								},
								[]any{
									alSym("=="),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 2}},
									45,
								},
								[]any{
									alSym("=="),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 3}},
									114,
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("c4"),
										alSym("i64"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 4}},
									},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("c4"), 111}, []any{alSym("ret"), 2}},
								[]any{alSym("if"), []any{alSym("=="), alSym("c4"), 119}, []any{alSym("ret"), 6}},
							},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("n"), 6},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{
								alSym("=="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 0}},
								97,
							},
							[]any{
								alSym("=="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 1}},
								99,
							},
							[]any{
								alSym("=="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 2}},
								116,
							},
							[]any{
								alSym("=="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 3}},
								111,
							},
							[]any{
								alSym("=="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 4}},
								114,
							},
							[]any{
								alSym("=="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 5}},
								115,
							},
						},
						[]any{alSym("ret"), 32},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_sb_is_all_str",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
					[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("obj")}},
					[]any{alSym("slen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("slen"), 1},
						[]any{
							alSym("=="),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), 16}},
							42,
						},
					},
					[]any{alSym("ret"), 191},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("slen"), 3},
						[]any{
							alSym("=="),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), 16}},
							97,
						},
						[]any{
							alSym("=="),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), 17}},
							108,
						},
						[]any{
							alSym("=="),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), 18}},
							108,
						},
					},
					[]any{alSym("ret"), 191},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2s_sb_parse_str_csv",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
					},
					[]any{alSym("base_p"), alSym("i64"), []any{alSym("+"), alSym("obj"), 16}},
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("mask"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("slen")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("start"), alSym("i64"), alSym("i")}},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("<"), alSym("i"), alSym("slen")},
								[]any{
									alSym("!="),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("base_p")}, alSym("i")},
									},
									44,
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{
							alSym("set!"),
							alSym("mask"),
							[]any{
								alSym("or"),
								alSym("mask"),
								[]any{
									alSym("call"),
									"rt_sb_parse_cap_tok",
									[]any{alSym("+"), alSym("base_p"), alSym("start")},
									[]any{alSym("-"), alSym("i"), alSym("start")},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), alSym("mask")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_sb_parse_caps",
			[]any{[]any{alSym("caps"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("caps")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("w"), 7}, []any{alSym("ret"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 2}, []any{alSym("=="), alSym("tg"), 3}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sv"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tg"), 2},
									alSym("caps"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 3}},
										8,
									},
								},
							},
							[]any{alSym("allm"), alSym("i64"), []any{alSym("call"), "rt_w2s_sb_is_all_str", alSym("sv")}},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("allm"), 0}, []any{alSym("ret"), alSym("allm")}},
						[]any{alSym("tailcall"), "rt_w2s_sb_parse_str_csv", alSym("sv")},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("tg"), 1}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("hd"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 1}},
								8,
							},
						},
						[]any{
							alSym("tl"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 1}},
								16,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("val->i64"), alSym("tl")}, 7},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("hd")}},
								[]any{alSym("htg"), alSym("i64"), []any{alSym("and"), alSym("hw"), 7}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("htg"), 2}, []any{alSym("=="), alSym("htg"), 3}},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("sv"),
											alSym("val"),
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("htg"), 2},
												alSym("hd"),
												[]any{
													alSym("load"),
													alSym("val"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("hw"), 3}},
													8,
												},
											},
										},
										[]any{alSym("allm"), alSym("i64"), []any{alSym("call"), "rt_w2s_sb_is_all_str", alSym("sv")}},
									},
									[]any{alSym("if"), []any{alSym("!="), alSym("allm"), 0}, []any{alSym("ret"), alSym("allm")}},
									[]any{
										alSym("ret"),
										[]any{
											alSym("call"),
											"rt_sb_parse_cap_tok",
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("sv")}, 2}, 16},
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("sv")}, 2}},
												8,
											},
										},
									},
								},
							},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("cur"), alSym("val"), alSym("caps")}, []any{alSym("mask"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("el"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
											8,
										},
									},
									[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
									[]any{alSym("etg"), alSym("i64"), []any{alSym("and"), alSym("ew"), 7}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("etg"), 2}, []any{alSym("=="), alSym("etg"), 3}},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("sv"),
												alSym("val"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("etg"), 2},
													alSym("el"),
													[]any{
														alSym("load"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ew"), 3}},
														8,
													},
												},
											},
										},
										[]any{
											alSym("set!"),
											alSym("mask"),
											[]any{
												alSym("or"),
												alSym("mask"),
												[]any{
													alSym("call"),
													"rt_sb_parse_cap_tok",
													[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("sv")}, 2}, 16},
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("sv")}, 2}},
														8,
													},
												},
											},
										},
									},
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
						[]any{alSym("ret"), alSym("mask")},
					},
				},
			},
		},
	}
}

// Provide the original argument validation and diagnostics in standalone ELFs with no embedded JIT compiler.
// local
func xaAirRtW2sUnbackedJitRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_aot_jit_call",
			[]any{
				[]any{alSym("forms"), alSym("val")},
				[]any{alSym("fn_name"), alSym("val")},
				[]any{alSym("args"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_sb_jitcall"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("fn_name")}, 7}, 2},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_str"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{alSym("call-void"), "rt_w2s_check_no_nul", alSym("fn_name")},
			[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_nojit"}},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_aot_jit_cli_exec",
			[]any{
				[]any{alSym("forms"), alSym("val")},
				[]any{alSym("fn_name"), alSym("i64")},
				[]any{alSym("args"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_nojit"}},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_aot_jit_unwind",
			[]any{[]any{alSym("msg"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), alSym("msg")},
		},
		[]any{
			alSym("routine"),
			"rt_sb_unlock_locks_nopar",
			[]any{[]any{alSym("msg"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("locks"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 432}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("locks"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("locks"), 1}, 0},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_lock"}},
								0,
								0,
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("locks"), 2}, 0},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_lock"}},
								0,
								0,
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("locks"), 4}, 0},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_lock"}},
								0,
								0,
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("locks"), 8}, 0},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l1_lock"}},
								0,
								0,
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("locks"), 16}, 0},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ux_fd_lock"}},
								0,
								0,
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("locks"), 32}, 0},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_fut_lock"}},
								0,
								0,
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("locks"), 64}, 0},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_peer_lock"}},
								0,
								0,
							},
						},
					},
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
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 440}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 448}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 456}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 464}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 472}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 496}},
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
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 63400}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65528}},
					0,
					0,
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("jht"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69728}},
								0,
							},
						},
						[]any{
							alSym("jhsz"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69736}},
								0,
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69728}},
						0,
						0,
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69736}},
						0,
						0,
					},
					[]any{
						alSym("store"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69744}},
						0,
						[]any{nil},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("jht"), 0},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("jht"), alSym("jhsz")},
					},
				},
				[]any{alSym("tc-store"), alSym("is-major"), 0},
				[]any{alSym("tc-store"), alSym("mv-count"), 0},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("mv"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 232}}}},
					[]any{alSym("store"), alSym("val"), alSym("mv"), 0, []any{nil}},
					[]any{alSym("store"), alSym("val"), alSym("mv"), 8, []any{nil}},
					[]any{alSym("store"), alSym("val"), alSym("mv"), 16, []any{nil}},
					[]any{alSym("store"), alSym("val"), alSym("mv"), 24, []any{nil}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("maddr"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
								0,
							},
						},
						[]any{
							alSym("msz"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("maddr"), 0},
						[]any{
							alSym("progn"),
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
							[]any{alSym("sys-void"), alSym("munmap"), alSym("maddr"), alSym("msz")},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ebuf"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65504}},
								0,
							},
						},
						[]any{
							alSym("esz"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65512}},
								0,
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65504}},
						0,
						0,
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65512}},
						0,
						0,
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("ebuf"), 0},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("ebuf"), alSym("esz")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("fdp1"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("fdp1"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
								0,
								0,
							},
							[]any{alSym("sys-void"), alSym("close"), []any{alSym("-"), alSym("fdp1"), 1}},
						},
					},
				},
			},
		},
	}
}

// Part 02 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: rt_b_xa_jit_call.
// local
func xaAirRtW2sSbPart02() any {
	return []any{[]any{alSym("routine"), "rt_b_xa_jit_call", []any{
		[]any{alSym("forms"), alSym("val")},
		[]any{alSym("fn_name"), alSym("val")},
		[]any{alSym("args"), alSym("val")},
	}, alSym("->"), []any{alSym("val")}, []any{
		alSym("if"),
		[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_sb_jitcall"}},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("fn_name")}, 7}, 2},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_err_not_str"},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{alSym("call-void"), "rt_w2s_check_no_nul", alSym("fn_name")}, []any{alSym("let"), []any{
		[]any{
			alSym("comp_clo"),
			alSym("val"),
			[]any{
				alSym("call"),
				"rt_w2s_host_export_cached",
				8,
				[]any{
					alSym("+"),
					[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_jit_comp"}}, 2},
					16,
				},
			},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("=="), []any{alSym("val->i64"), alSym("comp_clo")}, 0},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_nojit"}},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{alSym("let*"), []any{
		[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
		[]any{alSym("sb0"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
		[]any{
			alSym("saved_jrs"),
			alSym("i64"),
			[]any{
				alSym("load"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
				0,
			},
		},
		[]any{
			alSym("saved_jre"),
			alSym("i64"),
			[]any{
				alSym("load"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
				0,
			},
		},
		[]any{
			alSym("saved_exp"),
			alSym("i64"),
			[]any{
				alSym("load"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 296}},
				0,
			},
		},
		[]any{
			alSym("saved_ini"),
			alSym("i64"),
			[]any{
				alSym("load"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 304}},
				0,
			},
		},
		[]any{
			alSym("saved_480"),
			alSym("i64"),
			[]any{
				alSym("load"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
				0,
			},
		},
		[]any{
			alSym("saved_488"),
			alSym("i64"),
			[]any{
				alSym("load"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 488}},
				0,
			},
		},
		[]any{
			alSym("saved_chain"),
			alSym("i64"),
			[]any{
				alSym("load"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
				0,
			},
		},
		[]any{alSym("jit_buf"), alSym("i64"), []any{alSym("call"), "rt_w2s_jit_acquire"}},
	}, []any{
		alSym("if"),
		[]any{alSym("<="), alSym("jit_buf"), 0},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_jit_oom"}},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554352}},
		0,
		[]any{alSym("if"), []any{alSym("=="), alSym("sb0"), 3}, 1, 0},
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554360}},
		0,
		alSym("saved_jrs"),
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554368}},
		0,
		alSym("saved_jre"),
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554376}},
		0,
		alSym("saved_exp"),
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554384}},
		0,
		alSym("saved_ini"),
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554392}},
		0,
		alSym("saved_480"),
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554400}},
		0,
		alSym("saved_488"),
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554408}},
		0,
		0,
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554416}},
		0,
		0,
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554424}},
		0,
		alSym("saved_chain"),
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
		0,
		alSym("jit_buf"),
	}, []any{alSym("let*"), []any{
		[]any{alSym("symalist"), alSym("val"), []any{alSym("call"), "rt_build_jit_symalist"}},
		[]any{
			alSym("cargs"),
			alSym("val"),
			[]any{
				alSym("call"),
				"rt_b_cons",
				alSym("forms"),
				[]any{
					alSym("call"),
					"rt_b_cons",
					alSym("symalist"),
					[]any{
						alSym("call"),
						"rt_b_cons",
						[]any{alSym("i64->val"), []any{alSym("shl"), alSym("jit_buf"), 3}},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("pkg"),
			alSym("val"),
			[]any{alSym("call"), "rt_apply_list", alSym("comp_clo"), alSym("cargs")},
		},
	}, []any{
		alSym("let-mv"),
		[]any{
			[]any{alSym("init_fn"), alSym("i64")},
			[]any{alSym("jit_exp"), alSym("i64")},
			[]any{alSym("r_start"), alSym("i64")},
			[]any{alSym("r_end"), alSym("i64")},
		},
		[]any{alSym("call"), "rt_w2s_install_jit", alSym("jit_buf"), alSym("pkg")},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("init_fn"), 0},
			[]any{
				alSym("progn"),
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
					0,
					alSym("saved_chain"),
				},
				[]any{alSym("call-void"), "rt_w2s_jit_release", alSym("jit_buf")},
				[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_jit_oom"}},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("saved_ct"), alSym("i64"), []any{alSym("tc-load"), alSym("catch-top")}},
				[]any{
					alSym("saved_224"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 224}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("saved_ct"), 0},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("rec"), alSym("i64"), []any{alSym("+"), alSym("saved_ct"), 32}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("rec"), []any{alSym("+"), alSym("tc"), 63392}},
						[]any{alSym("set!"), alSym("rec"), []any{alSym("+"), alSym("tc"), 66624}},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), alSym("rec"), []any{alSym("+"), alSym("tc"), 69632}},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
									0,
									alSym("saved_chain"),
								},
								[]any{alSym("call-void"), "rt_w2s_jit_release", alSym("jit_buf")},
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
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("saved_480"), 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
						0,
						alSym("saved_jrs"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 488}},
						0,
						alSym("saved_jre"),
					},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
				0,
				alSym("r_start"),
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
				0,
				alSym("r_end"),
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 296}},
				0,
				alSym("jit_exp"),
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 304}},
				0,
				alSym("init_fn"),
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("_init_ign"),
						alSym("val"),
						[]any{alSym("call-rt"), "rt_jit_invoke_tramp", alSym("init_fn"), 0, 0, 0, 0, 0, 0},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("fn_clo"),
							alSym("val"),
							[]any{
								alSym("call"),
								"rt_find_export",
								alSym("jit_exp"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("fn_name")}, 2}, 16},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("val->i64"), alSym("fn_clo")}, 0},
						[]any{
							alSym("progn"),
							[]any{alSym("tc-store"), alSym("catch-top"), alSym("saved_ct")},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 224}},
								0,
								alSym("saved_224"),
							},
							[]any{alSym("tc-store"), alSym("mv-count"), 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
								0,
								alSym("saved_jrs"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
								0,
								alSym("saved_jre"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 296}},
								0,
								alSym("saved_exp"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 304}},
								0,
								alSym("saved_ini"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
								0,
								alSym("saved_480"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 488}},
								0,
								alSym("saved_488"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
								0,
								alSym("saved_chain"),
							},
							[]any{alSym("call-void"), "rt_w2s_jit_release", alSym("jit_buf")},
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_notfound"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("raw_res"),
								alSym("val"),
								[]any{alSym("call"), "rt_apply_list", alSym("fn_clo"), alSym("args")},
							},
						},
						[]any{alSym("tc-store"), alSym("catch-top"), alSym("saved_ct")},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 224}},
							0,
							alSym("saved_224"),
						},
						[]any{alSym("tc-store"), alSym("mv-count"), 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("ev_res"),
									alSym("val"),
									[]any{
										alSym("call"),
										"rt_jit_evacuate_val",
										alSym("raw_res"),
										alSym("jit_buf"),
										[]any{alSym("+"), alSym("jit_buf"), 33554432},
									},
								},
								[]any{alSym("stash0"), alSym("val"), []any{alSym("tc-load"), alSym("root-stash")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("val->i64"), alSym("stash0")}, 7},
								[]any{
									alSym("tc-store"),
									alSym("root-stash"),
									[]any{
										alSym("call"),
										"rt_jit_evacuate_val",
										alSym("stash0"),
										alSym("jit_buf"),
										[]any{alSym("+"), alSym("jit_buf"), 33554432},
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
								0,
								alSym("saved_jrs"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
								0,
								alSym("saved_jre"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 296}},
								0,
								alSym("saved_exp"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 304}},
								0,
								alSym("saved_ini"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
								0,
								alSym("saved_480"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 488}},
								0,
								alSym("saved_488"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
								0,
								alSym("saved_chain"),
							},
							[]any{alSym("call-void"), "rt_w2s_jit_release", alSym("jit_buf")},
							[]any{alSym("ret"), alSym("ev_res")},
						},
					},
				},
			},
		},
	}}}}}}
}

// Part 03 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: jit_cli_cleanup, jit_cli_exec.
// local
func xaAirRtW2sSbPart03() any {
	return []any{[]any{
		alSym("routine"),
		"rt_w2s_jit_cli_cleanup",
		nil,
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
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
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("node"), 0},
					[]any{
						alSym("=="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554352}},
							0,
						},
						2,
					},
				},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
						0,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554360}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
						0,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554368}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 296}},
						0,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554376}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 304}},
						0,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554384}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
						0,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554392}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 488}},
						0,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554400}},
							0,
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nxt"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("node"), 33554424}},
									0,
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
							0,
							alSym("nxt"),
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
									0,
								},
								0,
							},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("node"), 33554432},
						},
					},
				},
			},
		},
	}, []any{alSym("routine"), "rt_w2s_jit_cli_exec", []any{
		[]any{alSym("forms"), alSym("val")},
		[]any{alSym("call_name_cstr"), alSym("i64")},
		[]any{alSym("call_args"), alSym("val")},
	}, alSym("->"), []any{alSym("val")}, []any{
		alSym("let"),
		[]any{
			[]any{
				alSym("comp_clo"),
				alSym("val"),
				[]any{
					alSym("call"),
					"rt_w2s_host_export_cached",
					8,
					[]any{
						alSym("+"),
						[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_jit_comp"}}, 2},
						16,
					},
				},
			},
			[]any{alSym("dem_clo"), alSym("val"), []any{alSym("i64->val"), 0}},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), []any{alSym("val->i64"), alSym("comp_clo")}, 0},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_nojit"}},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("call_name_cstr"), 0},
			[]any{
				alSym("set!"),
				alSym("dem_clo"),
				[]any{
					alSym("call"),
					"rt_find_export",
					[]any{alSym("sym-addr"), "xa_exports_table"},
					[]any{
						alSym("+"),
						[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_jit_dem"}}, 2},
						16,
					},
				},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
				[]any{
					alSym("saved_jrs"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
						0,
					},
				},
				[]any{
					alSym("saved_jre"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
						0,
					},
				},
				[]any{
					alSym("saved_exp"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 296}},
						0,
					},
				},
				[]any{
					alSym("saved_ini"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 304}},
						0,
					},
				},
				[]any{
					alSym("saved_480"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
						0,
					},
				},
				[]any{
					alSym("saved_488"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 488}},
						0,
					},
				},
				[]any{
					alSym("saved_chain"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
						0,
					},
				},
				[]any{alSym("jit_buf"), alSym("i64"), []any{alSym("call"), "rt_w2s_jit_mmap"}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("jit_buf"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_jit_oom"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554352}},
				0,
				2,
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554360}},
				0,
				alSym("saved_jrs"),
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554368}},
				0,
				alSym("saved_jre"),
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554376}},
				0,
				alSym("saved_exp"),
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554384}},
				0,
				alSym("saved_ini"),
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554392}},
				0,
				alSym("saved_480"),
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554400}},
				0,
				alSym("saved_488"),
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554408}},
				0,
				0,
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554416}},
				0,
				0,
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554424}},
				0,
				alSym("saved_chain"),
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
				0,
				alSym("jit_buf"),
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("symalist"), alSym("val"), []any{alSym("call"), "rt_build_jit_symalist"}},
					[]any{alSym("pkg"), alSym("val"), []any{nil}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("val->i64"), alSym("dem_clo")}, 0},
					[]any{
						alSym("set!"),
						alSym("pkg"),
						[]any{
							alSym("call"),
							"rt_apply_list",
							alSym("dem_clo"),
							[]any{
								alSym("call"),
								"rt_b_cons",
								alSym("forms"),
								[]any{
									alSym("call"),
									"rt_b_cons",
									alSym("symalist"),
									[]any{
										alSym("call"),
										"rt_b_cons",
										[]any{alSym("i64->val"), []any{alSym("shl"), alSym("jit_buf"), 3}},
										[]any{
											alSym("call"),
											"rt_b_cons",
											[]any{alSym("call"), "rt_w1s_str_from_cstr", alSym("call_name_cstr")},
											[]any{nil},
										},
									},
								},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("pkg"),
						[]any{
							alSym("call"),
							"rt_apply_list",
							alSym("comp_clo"),
							[]any{
								alSym("call"),
								"rt_b_cons",
								alSym("forms"),
								[]any{
									alSym("call"),
									"rt_b_cons",
									alSym("symalist"),
									[]any{
										alSym("call"),
										"rt_b_cons",
										[]any{alSym("i64->val"), []any{alSym("shl"), alSym("jit_buf"), 3}},
										[]any{nil},
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{
						[]any{alSym("init_fn"), alSym("i64")},
						[]any{alSym("jit_exp"), alSym("i64")},
						[]any{alSym("r_start"), alSym("i64")},
						[]any{alSym("r_end"), alSym("i64")},
					},
					[]any{alSym("call"), "rt_w2s_install_jit", alSym("jit_buf"), alSym("pkg")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("init_fn"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
								0,
								alSym("saved_chain"),
							},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("jit_buf"), 33554432},
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_jit_oom"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("saved_480"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
								0,
								alSym("saved_jrs"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 488}},
								0,
								alSym("saved_jre"),
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
						0,
						alSym("r_start"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
						0,
						alSym("r_end"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 296}},
						0,
						alSym("jit_exp"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 304}},
						0,
						alSym("init_fn"),
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("_init_ign"),
								alSym("val"),
								[]any{alSym("call-rt"), "rt_jit_invoke_tramp", alSym("init_fn"), 0, 0, 0, 0, 0, 0},
							},
						},
						[]any{alSym("call-void"), "rt_w2s_cli_freeze", 1},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("call_name_cstr"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w2s_jit_cli_cleanup"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("fn_clo"),
									alSym("val"),
									[]any{alSym("call"), "rt_find_export", alSym("jit_exp"), alSym("call_name_cstr")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("val->i64"), alSym("fn_clo")}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w2s_jit_cli_cleanup"},
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_notfound"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("raw_res"),
										alSym("val"),
										[]any{alSym("call"), "rt_apply_list", alSym("fn_clo"), alSym("call_args")},
									},
								},
								[]any{alSym("ret"), alSym("raw_res")},
							},
						},
					},
				},
			},
		},
	}}}
}

// Part 04 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: capture_sb_stats, sb_runner.
// local
func xaAirRtW2sSbPart04() any {
	return []any{[]any{
		alSym("routine"),
		"rt_w2s_capture_sb_stats",
		[]any{[]any{alSym("stats_ptr"), alSym("i64")}},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("stats_ptr")}},
				[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_w2s_now_ns"}},
				[]any{alSym("t0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}},
				[]any{alSym("ns_el"), alSym("i64"), []any{alSym("-"), alSym("now"), alSym("t0")}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("ns_el"), 0},
				[]any{alSym("set!"), alSym("ns_el"), 0},
			},
			[]any{alSym("store"), alSym("i64"), alSym("sp"), 40, alSym("ns_el")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("sp"), 8}, 0},
				[]any{
					alSym("progn"),
					[]any{alSym("store"), alSym("i64"), alSym("sp"), 24, 0},
					[]any{alSym("store"), alSym("i64"), alSym("sp"), 32, 0},
					[]any{alSym("store"), alSym("i64"), alSym("sp"), 16, 1},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{alSym("max_s"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 56}},
					[]any{
						alSym("rem_s"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 328}},
							0,
						},
					},
					[]any{alSym("st_used"), alSym("i64"), []any{alSym("-"), alSym("max_s"), alSym("rem_s")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("st_used"), 0},
					[]any{alSym("set!"), alSym("st_used"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("st_used"), alSym("max_s")},
					[]any{alSym("set!"), alSym("st_used"), alSym("max_s")},
				},
				[]any{alSym("store"), alSym("i64"), alSym("sp"), 24, alSym("st_used")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("mem_b"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 64}},
						[]any{
							alSym("oom_f"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 424}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("oom_f"), 0},
						[]any{alSym("store"), alSym("i64"), alSym("sp"), 32, alSym("mem_b")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("hwm"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 416}},
										0,
									},
								},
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
									alSym("rem_m"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
										0,
									},
								},
								[]any{
									alSym("cur_used"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("u>"), alSym("hwm"), alSym("sbhp")},
										[]any{alSym("-"), alSym("hwm"), alSym("sbhp")},
										0,
									},
								},
								[]any{
									alSym("m_used"),
									alSym("i64"),
									[]any{alSym("-"), alSym("mem_b"), []any{alSym("-"), alSym("rem_m"), alSym("cur_used")}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("m_used"), 0},
								[]any{alSym("set!"), alSym("m_used"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("m_used"), alSym("mem_b")},
								[]any{alSym("set!"), alSym("m_used"), alSym("mem_b")},
							},
							[]any{alSym("store"), alSym("i64"), alSym("sp"), 32, alSym("m_used")},
						},
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("sp"), 16, 1},
			},
		},
	}, []any{alSym("routine"), "rt_w2s_sb_runner", []any{[]any{alSym("req"), alSym("val")}, []any{alSym("stats_ptr"), alSym("i64")}}, alSym("->"), []any{alSym("val")}, []any{alSym("let*"), []any{
		[]any{
			alSym("rp"),
			alSym("ptr"),
			[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("req")}, 5}},
		},
		[]any{alSym("forms"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 16}},
		[]any{alSym("fn_name"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 24}},
		[]any{alSym("fn_args"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 32}},
		[]any{alSym("caps"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 40}},
		[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("stats_ptr")}},
		[]any{alSym("want_stats"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 48}},
		[]any{alSym("max_steps"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 56}},
		[]any{alSym("mem_bytes"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 64}},
		[]any{alSym("caps_mask"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 72}},
		[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
		[]any{
			alSym("saved_chain"),
			alSym("i64"),
			[]any{
				alSym("load"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
				0,
			},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), alSym("want_stats"), 0},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("stats_ptr")},
			0,
			[]any{alSym("call"), "rt_w2s_now_ns"},
		},
	}, []any{alSym("let"), []any{[]any{alSym("jit_buf"), alSym("i64"), []any{alSym("call"), "rt_w2s_jit_mmap"}}}, []any{
		alSym("if"),
		[]any{alSym("<="), alSym("jit_buf"), 0},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_jit_oom"}},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554376}},
		0,
		[]any{
			alSym("load"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 296}},
			0,
		},
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554408}},
		0,
		0,
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554416}},
		0,
		0,
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jit_buf"), 33554424}},
		0,
		alSym("saved_chain"),
	}, []any{
		alSym("store"),
		alSym("i64"),
		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
		0,
		alSym("jit_buf"),
	}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("symalist"), alSym("val"), []any{alSym("call"), "rt_build_jit_symalist"}},
			[]any{
				alSym("cargs"),
				alSym("val"),
				[]any{
					alSym("call"),
					"rt_b_cons",
					alSym("forms"),
					[]any{
						alSym("call"),
						"rt_b_cons",
						alSym("symalist"),
						[]any{
							alSym("call"),
							"rt_b_cons",
							[]any{alSym("i64->val"), []any{alSym("shl"), alSym("jit_buf"), 3}},
							[]any{alSym("call"), "rt_b_cons", alSym("caps"), []any{nil}},
						},
					},
				},
			},
			[]any{
				alSym("comp_clo"),
				alSym("val"),
				[]any{
					alSym("call"),
					"rt_w2s_host_export_cached",
					16,
					[]any{
						alSym("+"),
						[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_jit_sb"}}, 2},
						16,
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), []any{alSym("val->i64"), alSym("comp_clo")}, 0},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_nojit"}},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("pkg"),
					alSym("val"),
					[]any{alSym("call"), "rt_apply_list", alSym("comp_clo"), alSym("cargs")},
				},
			},
			[]any{
				alSym("let-mv"),
				[]any{
					[]any{alSym("init_fn"), alSym("i64")},
					[]any{alSym("jit_exp"), alSym("i64")},
					[]any{alSym("r_start"), alSym("i64")},
					[]any{alSym("r_end"), alSym("i64")},
				},
				[]any{alSym("call"), "rt_w2s_install_jit", alSym("jit_buf"), alSym("pkg")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("init_fn"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_jit_oom"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
							0,
						},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
							0,
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
								0,
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 488}},
							0,
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
								0,
							},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
					0,
					alSym("r_start"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
					0,
					alSym("r_end"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 296}},
					0,
					alSym("jit_exp"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 304}},
					0,
					alSym("init_fn"),
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("cur_hl"), alSym("i64"), []any{alSym("call"), "rt_w1s_nursery_unsoft"}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 328}},
						0,
						alSym("max_steps"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
						0,
						alSym("mem_bytes"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 368}},
						0,
						alSym("cur_hl"),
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
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 424}},
						0,
						0,
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 496}},
						0,
						alSym("caps_mask"),
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("mem_bytes"), []any{alSym("-"), alSym("cur_hl"), alSym("cur_hp")}},
						[]any{alSym("hl-set"), []any{alSym("+"), alSym("cur_hp"), alSym("mem_bytes")}},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stats_ptr")}, 8, 1},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("want_stats"), 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("stats_ptr")},
						0,
						[]any{alSym("call"), "rt_w2s_now_ns"},
					},
				},
				[]any{alSym("tc-store"), alSym("sandbox"), 2},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("_init_ign"),
							alSym("val"),
							[]any{alSym("call-rt"), "rt_jit_invoke_tramp", alSym("init_fn"), 0, 0, 0, 0, 0, 0},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("fn_clo"),
								alSym("val"),
								[]any{
									alSym("call"),
									"rt_find_export",
									alSym("jit_exp"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("fn_name")}, 2}, 16},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("val->i64"), alSym("fn_clo")}, 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_notfound"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("raw_res"),
									alSym("val"),
									[]any{alSym("call"), "rt_apply_list", alSym("fn_clo"), alSym("fn_args")},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 416}},
								0,
								[]any{alSym("hp-get")},
							},
							[]any{
								alSym("hl-set"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 368}},
									0,
								},
							},
							[]any{alSym("tc-store"), alSym("caps-mask"), 0},
							[]any{alSym("tc-store"), alSym("sandbox"), 1},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stats_ptr")}, 16, 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 448}},
								0,
								0,
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("bud0"), alSym("i64"), []any{alSym("shr"), alSym("mem_bytes"), 3}},
									[]any{
										alSym("bud1"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym("u<"), alSym("bud0"), 65536}, 65536, alSym("bud0")},
									},
									[]any{
										alSym("bud2"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym("u>"), alSym("bud1"), 4194304}, 4194304, alSym("bud1")},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 472}},
									0,
									alSym("bud2"),
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("cap_b"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("u<"), alSym("mem_bytes"), 16777216},
											alSym("mem_bytes"),
											16777216,
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65528}},
									0,
									[]any{alSym("+"), alSym("cap_b"), 1},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ev_res"),
										alSym("val"),
										[]any{
											alSym("call"),
											"rt_jit_evacuate_val",
											alSym("raw_res"),
											alSym("jit_buf"),
											[]any{alSym("+"), alSym("jit_buf"), 33554432},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 472}},
									0,
									0,
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65528}},
									0,
									0,
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("want_stats"), 0},
									[]any{alSym("call-void"), "rt_w2s_capture_sb_stats", alSym("stats_ptr")},
								},
								[]any{alSym("ret"), alSym("ev_res")},
							},
						},
					},
				},
			},
		},
	}}}}}
}

// Part 05 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: sb_early_err, sb_common, b_xa_jit_sandbox, b_xa_jit_sandbox_stats.
// local
func xaAirRtW2sSbPart05() any {
	return []any{[]any{
		alSym("routine"),
		"rt_w2s_sb_early_err",
		[]any{
			[]any{alSym("msg"), alSym("val")},
			[]any{alSym("want_stats"), alSym("i64")},
			[]any{alSym("t0"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("esym"),
					alSym("val"),
					[]any{
						alSym("call"),
						"rt_intern_buf",
						[]any{
							alSym("+"),
							[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2s_err"}}, 2},
							16,
						},
						3,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("want_stats"), 0},
				[]any{alSym("tailcall"), "rt_w2s_iso_mk_pair", alSym("esym"), alSym("msg")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("el0"),
						alSym("i64"),
						[]any{alSym("-"), []any{alSym("call"), "rt_w2s_now_ns"}, alSym("t0")},
					},
					[]any{
						alSym("el"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("<"), alSym("el0"), 0}, 0, alSym("el0")},
					},
					[]any{alSym("nv"), alSym("val"), []any{alSym("call-rt"), "rt_u64_to_val", alSym("el")}},
					[]any{alSym("vp"), alSym("i64"), []any{alSym("call"), "rt_alloc", 56}},
					[]any{alSym("vpp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("vp")}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("vpp"), 0, 14440},
				[]any{alSym("store"), alSym("i64"), alSym("vpp"), 8, 5},
				[]any{alSym("storex"), alSym("val"), alSym("vpp"), 0, 8, 16, alSym("esym")},
				[]any{alSym("storex"), alSym("val"), alSym("vpp"), 1, 8, 16, alSym("msg")},
				[]any{alSym("storex"), alSym("val"), alSym("vpp"), 2, 8, 16, []any{alSym("i64->val"), 0}},
				[]any{alSym("storex"), alSym("val"), alSym("vpp"), 3, 8, 16, []any{alSym("i64->val"), 0}},
				[]any{alSym("storex"), alSym("val"), alSym("vpp"), 4, 8, 16, alSym("nv")},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("vp"), 5}}},
			},
		},
	}, []any{alSym("routine"), "rt_w2s_sb_common", []any{
		[]any{alSym("argc"), alSym("i64")},
		[]any{alSym("argv"), alSym("ptr")},
		[]any{alSym("want_stats"), alSym("i64")},
	}, alSym("->"), []any{alSym("val")}, []any{
		alSym("if"),
		[]any{alSym("!="), alSym("argc"), 6},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_sb_arity"}},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_sb_nested"}},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{alSym("let*"), []any{
		[]any{alSym("av"), alSym("i64"), []any{alSym("ptr->i64"), alSym("argv")}},
		[]any{
			alSym("t0"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("want_stats"), 0},
				[]any{alSym("call"), "rt_w2s_now_ns"},
				0,
			},
		},
		[]any{
			alSym("forms"),
			alSym("val"),
			[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 0, 8, 0},
		},
		[]any{
			alSym("fn_name"),
			alSym("val"),
			[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 1, 8, 0},
		},
		[]any{
			alSym("fn_args"),
			alSym("val"),
			[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 2, 8, 0},
		},
		[]any{
			alSym("caps"),
			alSym("val"),
			[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 3, 8, 0},
		},
		[]any{
			alSym("mem_v"),
			alSym("val"),
			[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 4, 8, 0},
		},
		[]any{
			alSym("steps_v"),
			alSym("val"),
			[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 5, 8, 0},
		},
		[]any{alSym("mw"), alSym("i64"), []any{alSym("val->i64"), alSym("mem_v")}},
		[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("steps_v")}},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), []any{alSym("and"), alSym("mw"), 7}, 0},
		[]any{
			alSym("ret"),
			[]any{
				alSym("call"),
				"rt_w2s_sb_early_err",
				[]any{alSym("data"), "rt_d_msg_not_num"},
				alSym("want_stats"),
				alSym("t0"),
			},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("<="), alSym("mw"), 0},
		[]any{
			alSym("ret"),
			[]any{
				alSym("call"),
				"rt_w2s_sb_early_err",
				[]any{alSym("data"), "rt_d_w2s_msg_sb_lim"},
				alSym("want_stats"),
				alSym("t0"),
			},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 0},
		[]any{
			alSym("ret"),
			[]any{
				alSym("call"),
				"rt_w2s_sb_early_err",
				[]any{alSym("data"), "rt_d_msg_not_num"},
				alSym("want_stats"),
				alSym("t0"),
			},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("<="), alSym("sw"), 0},
		[]any{
			alSym("ret"),
			[]any{
				alSym("call"),
				"rt_w2s_sb_early_err",
				[]any{alSym("data"), "rt_d_w2s_msg_sb_lim"},
				alSym("want_stats"),
				alSym("t0"),
			},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("fn_name")}, 7}, 2},
		[]any{
			alSym("ret"),
			[]any{
				alSym("call"),
				"rt_w2s_sb_early_err",
				[]any{alSym("data"), "rt_d_msg_not_str"},
				alSym("want_stats"),
				alSym("t0"),
			},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), []any{alSym("call"), "rt_w2s_str_has_nul", alSym("fn_name")}, 0},
		[]any{
			alSym("ret"),
			[]any{
				alSym("call"),
				"rt_w2s_sb_early_err",
				[]any{alSym("data"), "rt_d_w1s_io"},
				alSym("want_stats"),
				alSym("t0"),
			},
		},
	}, []any{alSym("let"), []any{
		[]any{alSym("mem_b0"), alSym("i64"), []any{alSym("sar"), alSym("mw"), 3}},
		[]any{alSym("steps0"), alSym("i64"), []any{alSym("sar"), alSym("sw"), 3}},
	}, []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("mem_bytes"),
				alSym("i64"),
				[]any{alSym("if"), []any{alSym(">"), alSym("mem_b0"), 67108864}, 67108864, alSym("mem_b0")},
			},
			[]any{
				alSym("max_steps"),
				alSym("i64"),
				[]any{alSym("if"), []any{alSym(">"), alSym("steps0"), 1000000000}, 1000000000, alSym("steps0")},
			},
			[]any{alSym("caps_mask"), alSym("i64"), []any{alSym("call"), "rt_sb_parse_caps", alSym("caps")}},
			[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
			[]any{
				alSym("saved_jrs"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
					0,
				},
			},
			[]any{
				alSym("saved_jre"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
					0,
				},
			},
			[]any{
				alSym("saved_exp"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 296}},
					0,
				},
			},
			[]any{
				alSym("saved_ini"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 304}},
					0,
				},
			},
			[]any{
				alSym("saved_480"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
					0,
				},
			},
			[]any{
				alSym("saved_488"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 488}},
					0,
				},
			},
			[]any{
				alSym("saved_chain"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
					0,
				},
			},
			[]any{alSym("saved_stash"), alSym("val"), []any{alSym("tc-load"), alSym("root-stash")}},
			[]any{alSym("stats_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 96}}},
			[]any{
				alSym("sb_stk"),
				alSym("i64"),
				[]any{alSym("sys"), alSym("mmap"), 0, 16777216, 3, 16418, -1, 0},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("<="), alSym("sb_stk"), 0},
				[]any{alSym("u>"), alSym("sb_stk"), -4096},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_jit_oom"}},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("<"), []any{alSym("sys"), alSym("mprotect"), alSym("sb_stk"), 65536, 0}, 0},
			[]any{
				alSym("progn"),
				[]any{alSym("sys-void"), alSym("munmap"), alSym("sb_stk"), 16777216},
				[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2s_msg_jit_oom"}},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{alSym("tc-store"), alSym("root-stash"), []any{nil}},
		[]any{alSym("tc-store"), alSym("sb-stack-limit"), []any{alSym("+"), alSym("sb_stk"), 131072}},
		[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("stats_i")}, 0, 96},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("stats_i")},
			48,
			alSym("want_stats"),
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("stats_i")},
			56,
			alSym("max_steps"),
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("stats_i")},
			64,
			alSym("mem_bytes"),
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("stats_i")},
			72,
			alSym("caps_mask"),
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("req_p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 48}},
				[]any{alSym("req_pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("req_p")}},
			},
			[]any{alSym("store"), alSym("i64"), alSym("req_pp"), 0, 12392},
			[]any{alSym("store"), alSym("i64"), alSym("req_pp"), 8, 4},
			[]any{alSym("storex"), alSym("val"), alSym("req_pp"), 0, 8, 16, alSym("forms")},
			[]any{alSym("storex"), alSym("val"), alSym("req_pp"), 1, 8, 16, alSym("fn_name")},
			[]any{alSym("storex"), alSym("val"), alSym("req_pp"), 2, 8, 16, alSym("fn_args")},
			[]any{alSym("storex"), alSym("val"), alSym("req_pp"), 3, 8, 16, alSym("caps")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("req"),
						alSym("val"),
						[]any{alSym("i64->val"), []any{alSym("or"), alSym("req_p"), 5}},
					},
					[]any{alSym("rav"), alSym("ptr"), []any{alSym("alloca"), 16}},
				},
				[]any{alSym("store"), alSym("val"), alSym("rav"), 0, alSym("req")},
				[]any{alSym("store"), alSym("i64"), alSym("rav"), 8, alSym("stats_i")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("res_pair"),
							alSym("val"),
							[]any{
								alSym("call-rt"),
								"rt_jit_invoke_tramp",
								[]any{alSym("sym-addr"), "rt_w2s_sb_runner"},
								2,
								[]any{alSym("ptr->i64"), alSym("rav")},
								1,
								alSym("max_steps"),
								alSym("mem_bytes"),
								alSym("caps_mask"),
							},
						},
					},
					[]any{alSym("tc-store"), alSym("sb-stack-limit"), 0},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("sb_stk"), 16777216},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("want_stats"), 0},
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stats_i")}, 16},
								0,
							},
						},
						[]any{alSym("call-void"), "rt_w2s_capture_sb_stats", alSym("stats_i")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("rp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("res_pair")}, 5}},
							},
							[]any{alSym("tag_s"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 16}},
							[]any{alSym("payload"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("rp"), 24}},
							[]any{
								alSym("ev_pl"),
								alSym("val"),
								[]any{alSym("call"), "rt_w2s_cleanup_jit_chain", alSym("saved_chain"), alSym("payload")},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
							0,
							alSym("saved_jrs"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
							0,
							alSym("saved_jre"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 296}},
							0,
							alSym("saved_exp"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 304}},
							0,
							alSym("saved_ini"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
							0,
							alSym("saved_480"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 488}},
							0,
							alSym("saved_488"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 400}},
							0,
							alSym("saved_chain"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 424}},
							0,
							0,
						},
						[]any{alSym("tc-store"), alSym("root-stash"), alSym("saved_stash")},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("want_stats"), 0},
							[]any{alSym("tailcall"), "rt_w2s_iso_mk_pair", alSym("tag_s"), alSym("ev_pl")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sv"),
									alSym("val"),
									[]any{
										alSym("call-rt"),
										"rt_u64_to_val",
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stats_i")}, 24},
									},
								},
								[]any{
									alSym("mv"),
									alSym("val"),
									[]any{
										alSym("call-rt"),
										"rt_u64_to_val",
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stats_i")}, 32},
									},
								},
								[]any{
									alSym("nv"),
									alSym("val"),
									[]any{
										alSym("call-rt"),
										"rt_u64_to_val",
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stats_i")}, 40},
									},
								},
								[]any{alSym("vp"), alSym("i64"), []any{alSym("call"), "rt_alloc", 56}},
								[]any{alSym("vpp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("vp")}},
							},
							[]any{alSym("store"), alSym("i64"), alSym("vpp"), 0, 14440},
							[]any{alSym("store"), alSym("i64"), alSym("vpp"), 8, 5},
							[]any{alSym("storex"), alSym("val"), alSym("vpp"), 0, 8, 16, alSym("tag_s")},
							[]any{alSym("storex"), alSym("val"), alSym("vpp"), 1, 8, 16, alSym("ev_pl")},
							[]any{alSym("storex"), alSym("val"), alSym("vpp"), 2, 8, 16, alSym("sv")},
							[]any{alSym("storex"), alSym("val"), alSym("vpp"), 3, 8, 16, alSym("mv")},
							[]any{alSym("storex"), alSym("val"), alSym("vpp"), 4, 8, 16, alSym("nv")},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("vp"), 5}}},
						},
					},
				},
			},
		},
	}}}}, []any{
		alSym("routine"),
		"rt_b_xa_jit_sandbox",
		[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("tailcall"), "rt_w2s_sb_common", alSym("argc"), alSym("argv"), 0},
	}, []any{
		alSym("routine"),
		"rt_b_xa_jit_sandbox_stats",
		[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("tailcall"), "rt_w2s_sb_common", alSym("argc"), alSym("argv"), 1},
	}}
}

// Returns Wave 2 Sandbox capability parsing, the W^X xa-jit-call builtin,
// xa-jit-sandbox entry/common runner, and per-sandbox stats capture.
func xaAirRtW2sSbRoutines() any {
	return xaAirRtW2sConcat(
		[]any{
			xaAirRtW2sSbPart01(),
			xaAirRtW2sUnbackedJitRoutines(),
			xaAirRtW2sSbPart02(),
			xaAirRtW2sSbPart03(),
			xaAirRtW2sSbPart04(),
			xaAirRtW2sSbPart05(),
		},
	)
}

