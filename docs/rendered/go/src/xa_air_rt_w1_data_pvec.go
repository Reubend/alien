// [Alien pure view (go) | 29 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }

// Typed Alien-S raw byte-scan leaf (`rt_w1d_find_byte_raw`, flattened slice + start + target -> i64, noguard).
// Scans from `max(0, start)` 8 bytes at a time (SWAR zero-byte test of `word xor target*0x01..01`: borrows
// only mark lanes above a match, so the lowest marked lane is the first match), then byte by byte; a target
// outside 0..255 can never match a byte, so it returns -1 at once. All reads are checked and proven in bounds.
func xaAirRtW1dFindByteRawRoutine() any {
	return xaAirRtSExpand(
		[]any{
			alSym("def"),
			alSym("rt_w1d_find_byte_raw"),
			[]any{
				[]any{alSym("bytes"), []any{alSym("slice"), alSym("u8")}},
				[]any{alSym("start"), alSym("i64")},
				[]any{alSym("target"), alSym("i64")},
			},
			alSym("->"),
			alSym("i64"),
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("n"), alSym("i64"), []any{alSym("len"), alSym("bytes")}},
					[]any{
						alSym("i"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("<"), alSym("start"), 0}, 0, alSym("start")},
					},
				},
				[]any{alSym("if"), []any{alSym("u>"), alSym("target"), 255}, []any{alSym("return"), -1}},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("n"), 8},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("n"), 8}},
							[]any{alSym("ones"), alSym("i64"), 72340172838076673},
							[]any{alSym("highs"), alSym("i64"), -9187201950435737472},
							[]any{alSym("pat"), alSym("i64"), []any{alSym("*"), alSym("target"), alSym("ones")}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<="), alSym("i"), alSym("last")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("x"),
										alSym("i64"),
										[]any{alSym("bit-xor"), []any{alSym("load-u64"), alSym("bytes"), alSym("i")}, alSym("pat")},
									},
									[]any{
										alSym("hit"),
										alSym("i64"),
										[]any{
											alSym("bit-and"),
											[]any{
												alSym("bit-and"),
												[]any{alSym("-"), alSym("x"), alSym("ones")},
												[]any{alSym("bit-xor"), alSym("x"), -1},
											},
											alSym("highs"),
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("hit"), 0},
									[]any{
										alSym("return"),
										[]any{alSym("+"), alSym("i"), []any{alSym("shr"), []any{alSym("ctz"), alSym("hit")}, 3}},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("if"),
						[]any{alSym("="), []any{alSym("at"), alSym("bytes"), alSym("i")}, alSym("target")},
						[]any{alSym("return"), alSym("i")},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("return"), -1},
			},
		},
	)
}

// Part 1 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_b_i64_vecp` .. `rt_w1d_i64_vec_set_slow` (7 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_i64_vecp",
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
					alSym("ret"),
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
							136,
						},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i64_vec_len",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("vp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("vp"), 0}, 248},
							136,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("w")},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("fix-word"),
							[]any{alSym("shl"), []any{alSym("load"), alSym("i64"), alSym("vp"), 8}, 3},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_i64_vec_make_slow",
			[]any{[]any{alSym("n"), alSym("i64")}, []any{alSym("init"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("call-void"),
					"rt_w1d_sb_charge",
					[]any{alSym("+"), []any{alSym("shr"), alSym("n"), 6}, 1},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("iv"), alSym("i64"), []any{alSym("call"), "rt_w1d_val_to_i64", alSym("init")}},
					[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("pp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 136},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
				[]any{
					alSym("tailcall"),
					"rt_w1x_fill64",
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
					alSym("n"),
					alSym("iv"),
					[]any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i64_vec_make",
			[]any{[]any{alSym("n_v"), alSym("val")}, []any{alSym("init"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("n_v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 0},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("wn"), 3}}},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("n"), 33554432},
						[]any{alSym("tailcall"), "rt_w1d_err_vsz_val", 33554432},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("init")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							},
							[]any{alSym("tailcall"), "rt_w1d_i64_vec_make_slow", alSym("n"), alSym("init")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
								[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
								[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
								[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("u<"), alSym("nxt"), alSym("cur")},
									[]any{alSym("u>"), alSym("nxt"), alSym("lim")},
								},
								[]any{alSym("tailcall"), "rt_w1d_i64_vec_make_slow", alSym("n"), alSym("init")},
							},
							[]any{alSym("hp-set"), alSym("nxt")},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
									[]any{alSym("iv"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
									[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}}},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("pp"),
									0,
									[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 136},
								},
								[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("n"), 24},
									[]any{
										alSym("tailcall"),
										"rt_w1x_fill64",
										alSym("dp"),
										alSym("n"),
										alSym("iv"),
										[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("k"), alSym("i64"), alSym("n")}},
									[]any{
										alSym("while"),
										[]any{alSym(">="), alSym("k"), 8},
										[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("iv")},
										[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("iv")},
										[]any{alSym("store"), alSym("i64"), alSym("dp"), 16, alSym("iv")},
										[]any{alSym("store"), alSym("i64"), alSym("dp"), 24, alSym("iv")},
										[]any{alSym("store"), alSym("i64"), alSym("dp"), 32, alSym("iv")},
										[]any{alSym("store"), alSym("i64"), alSym("dp"), 40, alSym("iv")},
										[]any{alSym("store"), alSym("i64"), alSym("dp"), 48, alSym("iv")},
										[]any{alSym("store"), alSym("i64"), alSym("dp"), 56, alSym("iv")},
										[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 64}},
										[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 8}},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("k"), 4},
										[]any{
											alSym("progn"),
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("iv")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("iv")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 16, alSym("iv")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 24, alSym("iv")},
											[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 32}},
											[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 4}},
										},
									},
									[]any{
										alSym("while"),
										[]any{alSym(">"), alSym("k"), 0},
										[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("iv")},
										[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 8}},
										[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
									},
								},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i64_vec_from_list",
			[]any{[]any{alSym("lst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cur"), alSym("val"), alSym("lst")}, []any{alSym("n"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
					},
					[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 33554432},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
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
					alSym("if"),
					[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur")}, 7},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("*"), alSym("n"), 8}}},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
						[]any{alSym("c2"), alSym("val"), alSym("lst")},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("pp"),
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 136},
					},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c2")}, 1}},
								},
								[]any{alSym("el"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 8}},
								[]any{alSym("tl"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 16}},
								[]any{alSym("ev"), alSym("i64"), []any{alSym("call"), "rt_w1d_val_to_i64", alSym("el")}},
							},
							[]any{
								alSym("storex"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("p")},
								alSym("i"),
								8,
								16,
								alSym("ev"),
							},
							[]any{alSym("set!"), alSym("c2"), alSym("tl")},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i64_vec_ref",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("idx"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("w")}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("ov"), -5}, 248},
							136,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("w")},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ov"), 3}},
								[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("i"), alSym("n")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("i"), 0},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("i"), alSym("n")},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("x"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), alSym("ov"), alSym("i"), 8, 11},
									},
									[]any{alSym("sx"), alSym("i64"), []any{alSym("shl"), alSym("x"), 3}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("sar"), alSym("sx"), 3}, alSym("x")},
									[]any{alSym("ret"), []any{alSym("fix-word"), alSym("sx")}},
								},
								[]any{alSym("tailcall"), "rt_w1d_i64_to_val", alSym("x")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_i64_vec_set_slow",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("i"), alSym("i64")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
							8,
						},
					},
					[]any{alSym("nv"), alSym("i64"), []any{alSym("call"), "rt_w1d_val_to_i64", alSym("val_v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), []any{alSym("shr"), alSym("n"), 6}, 1},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 8}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ov"), 8}},
						[]any{alSym("-"), alSym("totb"), 8},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("p")},
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 136},
					},
					[]any{
						alSym("storex"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("p")},
						alSym("i"),
						8,
						16,
						alSym("nv"),
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
				},
			},
		},
	}
}

// Part 2 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_b_i64_vec_set` .. `rt_b_i64_vec_sum` (5 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_i64_vec_set",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
								248,
							},
							136,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("w")},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
								},
								[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("i"), alSym("n")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("i"), 0},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("i"), alSym("n")},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("val_v")}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), []any{alSym("and"), alSym("wv"), 7}, 0},
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
											[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
											[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("u>="), alSym("nxt"), alSym("cur")},
												[]any{alSym("u<="), alSym("nxt"), []any{alSym("hl-get")}},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("hp-set"), alSym("nxt")},
												[]any{
													alSym("memcpy"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 8}},
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ov"), 8}},
													[]any{alSym("-"), alSym("totb"), 8},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("cur")},
													0,
													[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 136},
												},
												[]any{
													alSym("storex"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("cur")},
													alSym("i"),
													8,
													16,
													[]any{alSym("sar"), alSym("wv"), 3},
												},
												[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
											},
										},
									},
								},
								[]any{alSym("tailcall"), "rt_w1d_i64_vec_set_slow", alSym("v"), alSym("i"), alSym("val_v")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_fbip_i64_vec_set_slow",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("i"), alSym("i64")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("nv"), alSym("i64"), []any{alSym("call"), "rt_w1d_val_to_i64", alSym("val_v")}}},
				[]any{
					alSym("storex"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
					alSym("i"),
					8,
					16,
					alSym("nv"),
				},
				[]any{alSym("ret"), alSym("v")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_i64_vec_set",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_b_i64_vec_set", alSym("v"), alSym("idx"), alSym("val_v")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
								248,
							},
							136,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("w")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("ab"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
							[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
							[]any{
								alSym("lo"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("ns"), alSym("ab")}, alSym("ab"), alSym("ns")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("u<"), alSym("ov"), alSym("lo")},
									[]any{alSym("u>="), alSym("ov"), alSym("ne")},
								},
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("ab"), 0},
									[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
									[]any{
										alSym("and"),
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 3},
									},
									[]any{alSym("u<"), alSym("ov"), []any{alSym("tc-load"), alSym("old-start")}},
									[]any{alSym("u>="), alSym("ov"), []any{alSym("tc-load"), alSym("old-bump")}},
								},
							},
							[]any{alSym("tailcall"), "rt_b_i64_vec_set", alSym("v"), alSym("idx"), alSym("val_v")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("n"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
									},
									[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("i"), alSym("n")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("i"), 0},
											[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("u>="), alSym("i"), alSym("n")},
											[]any{alSym("tailcall"), "rt_prim_oob_val"},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("val_v")}}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("wv"), 7}, 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("storex"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("ov")},
												alSym("i"),
												8,
												16,
												[]any{alSym("sar"), alSym("wv"), 3},
											},
											[]any{alSym("ret"), alSym("v")},
										},
									},
									[]any{alSym("tailcall"), "rt_w1d_fbip_i64_vec_set_slow", alSym("v"), alSym("i"), alSym("val_v")},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_i64_sum_lanes",
			[]any{[]any{alSym("p"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym(">="), alSym("n"), 8},
							[]any{
								alSym("!="),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
									0,
								},
								0,
							},
						},
						[]any{alSym("tailcall"), "rt_w1x_i64_sum_avx", alSym("p"), alSym("n")},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("c"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("n"), 2}},
					[]any{alSym("sh"), alSym("i64"), 0},
					[]any{alSym("sl"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("k"), 0},
					[]any{
						alSym("set!"),
						alSym("sl"),
						[]any{
							alSym("+"),
							alSym("sl"),
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("c"), 0}},
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("c"), 8}},
								},
								[]any{
									alSym("+"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("c"), 16}},
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("c"), 24}},
								},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("sh"),
						[]any{
							alSym("+"),
							alSym("sh"),
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									[]any{alSym("sext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("c"), 4}},
									[]any{alSym("sext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("c"), 12}},
								},
								[]any{
									alSym("+"),
									[]any{alSym("sext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("c"), 20}},
									[]any{alSym("sext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("c"), 28}},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("c"), []any{alSym("ptr+"), alSym("c"), 32}},
					[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
				},
				[]any{alSym("set!"), alSym("k"), []any{alSym("and"), alSym("n"), 3}},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("k"), 0},
					[]any{
						alSym("set!"),
						alSym("sl"),
						[]any{
							alSym("+"),
							alSym("sl"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("c"), 0}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("sh"),
						[]any{
							alSym("+"),
							alSym("sh"),
							[]any{alSym("sext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("c"), 4}},
						},
					},
					[]any{alSym("set!"), alSym("c"), []any{alSym("ptr+"), alSym("c"), 8}},
					[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("l1"), alSym("i64"), []any{alSym("shl"), alSym("sh"), 32}},
						[]any{alSym("lo"), alSym("i64"), []any{alSym("+"), alSym("l1"), alSym("sl")}},
						[]any{
							alSym("hi"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("sar"), alSym("sh"), 32},
								[]any{alSym("if"), []any{alSym("u<"), alSym("lo"), alSym("l1")}, 1, 0},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("hi"), []any{alSym("sar"), alSym("lo"), 63}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("sx"), alSym("i64"), []any{alSym("shl"), alSym("lo"), 3}}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("sar"), alSym("sx"), 3}, alSym("lo")},
								[]any{alSym("ret"), []any{alSym("fix-word"), alSym("sx")}},
							},
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_i128_to_val", alSym("lo"), alSym("hi")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_i64_vec_sum_sb",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("v")}},
							3,
						},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("n"), 1}},
				[]any{
					alSym("tailcall"),
					"rt_w1d_i64_sum_lanes",
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("v")}, 11},
					alSym("n"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i64_vec_sum",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
								248,
							},
							136,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("w")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("tailcall"), "rt_w1d_i64_vec_sum_sb", alSym("v")},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_i64_sum_lanes",
					[]any{alSym("+"), alSym("w"), 11},
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 3},
				},
			},
		},
	}
}

// Part 3 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_b_f64_vecp` .. `rt_w1d_fbip_f64_vec_set_slow` (7 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart03() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_f64_vecp",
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
					alSym("ret"),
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
							56,
						},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_len",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("vp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("vp"), 0}, 248},
							56,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("w")},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("fix-word"),
							[]any{alSym("shl"), []any{alSym("load"), alSym("i64"), alSym("vp"), 8}, 3},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_from_list",
			[]any{[]any{alSym("lst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cur"), alSym("val"), alSym("lst")}, []any{alSym("n"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
					},
					[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 33554432},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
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
					alSym("if"),
					[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur")}, 7},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("*"), alSym("n"), 8}}},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
						[]any{alSym("c2"), alSym("val"), alSym("lst")},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("pp"),
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
					},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c2")}, 1}},
								},
								[]any{alSym("el"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 8}},
								[]any{alSym("tl"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 16}},
								[]any{alSym("fv"), alSym("f64"), []any{alSym("call"), "rt_w1d_val_to_f64", alSym("el")}},
							},
							[]any{
								alSym("storex"),
								alSym("f64"),
								[]any{alSym("i64->ptr"), alSym("p")},
								alSym("i"),
								8,
								16,
								alSym("fv"),
							},
							[]any{alSym("set!"), alSym("c2"), alSym("tl")},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_ref",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("idx"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("w")}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("ov"), -5}, 248},
							56,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("w")},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ov"), 3}},
								[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("i"), alSym("n")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("i"), 0},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("i"), alSym("n")},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_f64_box",
								[]any{alSym("loadx"), alSym("f64"), alSym("ov"), alSym("i"), 8, 11},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_f64_vec_set_slow",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("i"), alSym("i64")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
							8,
						},
					},
					[]any{alSym("fv"), alSym("f64"), []any{alSym("call"), "rt_w1d_val_to_f64", alSym("val_v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), []any{alSym("shr"), alSym("n"), 6}, 1},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 8}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ov"), 8}},
						[]any{alSym("-"), alSym("totb"), 8},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("p")},
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
					},
					[]any{
						alSym("storex"),
						alSym("f64"),
						[]any{alSym("i64->ptr"), alSym("p")},
						alSym("i"),
						8,
						16,
						alSym("fv"),
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_set",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
								248,
							},
							56,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("w")},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
								},
								[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("i"), alSym("n")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("i"), 0},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("i"), alSym("n")},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("val_v")}},
										[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("wv"), 7}},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("tg"), 0},
											[]any{
												alSym("and"),
												[]any{alSym("=="), alSym("tg"), 5},
												[]any{
													alSym("=="),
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
													216,
												},
											},
										},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("fv"),
													alSym("f64"),
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("tg"), 0},
														[]any{alSym("i64->f64"), []any{alSym("sar"), alSym("wv"), 3}},
														[]any{
															alSym("load"),
															alSym("f64"),
															[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wv"), 5}},
															8,
														},
													},
												},
												[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
												[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
												[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
												[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("u>="), alSym("nxt"), alSym("cur")},
													[]any{alSym("u<="), alSym("nxt"), alSym("lim")},
												},
												[]any{
													alSym("progn"),
													[]any{alSym("hp-set"), alSym("nxt")},
													[]any{
														alSym("memcpy"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 8}},
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ov"), 8}},
														[]any{alSym("-"), alSym("totb"), 8},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("cur")},
														0,
														[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
													},
													[]any{
														alSym("storex"),
														alSym("f64"),
														[]any{alSym("i64->ptr"), alSym("cur")},
														alSym("i"),
														8,
														16,
														alSym("fv"),
													},
													[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
												},
											},
										},
									},
								},
							},
							[]any{alSym("tailcall"), "rt_w1d_f64_vec_set_slow", alSym("v"), alSym("i"), alSym("val_v")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_fbip_f64_vec_set_slow",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("i"), alSym("i64")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("fv"), alSym("f64"), []any{alSym("call"), "rt_w1d_val_to_f64", alSym("val_v")}}},
				[]any{
					alSym("storex"),
					alSym("f64"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
					alSym("i"),
					8,
					16,
					alSym("fv"),
				},
				[]any{alSym("ret"), alSym("v")},
			},
		},
	}
}

// Part 4 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_fbip_f64_vec_set`, verbatim in template order.
// local
func xaAirRtW1dPvecPart04() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_fbip_f64_vec_set",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_b_f64_vec_set", alSym("v"), alSym("idx"), alSym("val_v")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
								248,
							},
							56,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("w")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("oh"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
							},
							[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("ab"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
							[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
							[]any{
								alSym("lo"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("ns"), alSym("ab")}, alSym("ab"), alSym("ns")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("u<"), alSym("ov"), alSym("lo")},
									[]any{alSym("u>="), alSym("ov"), alSym("ne")},
								},
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("ab"), 0},
									[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
									[]any{
										alSym("and"),
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 3},
									},
									[]any{
										alSym("and"),
										[]any{
											alSym("or"),
											[]any{alSym("u<"), alSym("ov"), []any{alSym("tc-load"), alSym("old-start")}},
											[]any{alSym("u>="), alSym("ov"), []any{alSym("tc-load"), alSym("old-bump")}},
										},
										[]any{
											alSym("not"),
											[]any{
												alSym("and"),
												[]any{alSym("=="), []any{alSym("and"), alSym("ov"), 4095}, 16},
												[]any{alSym("!="), []any{alSym("and"), alSym("oh"), 4}, 0},
												[]any{
													alSym("=="),
													[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, -8},
													1,
												},
												[]any{
													alSym("=="),
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ov"), []any{alSym("shr"), alSym("oh"), 8}}},
														0,
													},
													0,
												},
											},
										},
									},
								},
							},
							[]any{alSym("tailcall"), "rt_b_f64_vec_set", alSym("v"), alSym("idx"), alSym("val_v")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("n"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
									},
									[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("i"), alSym("n")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("i"), 0},
											[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("u>="), alSym("i"), alSym("n")},
											[]any{alSym("tailcall"), "rt_prim_oob_val"},
										},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("val_v")}},
										[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("wv"), 7}},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("=="), alSym("tg"), 5},
											[]any{
												alSym("=="),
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
												216,
											},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("storex"),
												alSym("f64"),
												[]any{alSym("i64->ptr"), alSym("ov")},
												alSym("i"),
												8,
												16,
												[]any{
													alSym("load"),
													alSym("f64"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wv"), 5}},
													8,
												},
											},
											[]any{alSym("ret"), alSym("v")},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("tg"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("storex"),
												alSym("f64"),
												[]any{alSym("i64->ptr"), alSym("ov")},
												alSym("i"),
												8,
												16,
												[]any{alSym("i64->f64"), []any{alSym("sar"), alSym("wv"), 3}},
											},
											[]any{alSym("ret"), alSym("v")},
										},
									},
									[]any{alSym("tailcall"), "rt_w1d_fbip_f64_vec_set_slow", alSym("v"), alSym("i"), alSym("val_v")},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Part 5 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_w1d_f64_sum_chunk`, verbatim in template order.
// local
func xaAirRtW1dPvecPart05() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_f64_sum_chunk",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("start"), alSym("i64")},
				[]any{alSym("m"), alSym("i64")},
				[]any{alSym("has_avx"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cur"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}, 16},
										[]any{alSym("shl"), alSym("start"), 3},
									},
								},
							},
							[]any{
								alSym("avx"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("avx"), 0}, []any{alSym(">="), alSym("m"), 4}},
							[]any{alSym("tailcall"), "rt_w1x_f64_sum_avx", alSym("cur"), alSym("m")},
						},
						[]any{alSym("tailcall"), "rt_w1x_f64_sum_sse", alSym("cur"), alSym("m")},
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cur"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}, 16},
										[]any{alSym("shl"), alSym("start"), 3},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("has_avx"), 0}, []any{alSym("<"), alSym("m"), 4}},
							[]any{alSym("tailcall"), "rt_w1x_f64_sum_sse", alSym("cur"), alSym("m")},
						},
						[]any{alSym("tailcall"), "rt_w1x_f64_sum_avx", alSym("cur"), alSym("m")},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cur"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}, 16},
										[]any{alSym("shl"), alSym("start"), 3},
									},
								},
							},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("res"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("has_avx"), 0}, []any{alSym(">="), alSym("m"), 4}},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("y00"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y01"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y02"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y03"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y10"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y11"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y12"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y13"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y20"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y21"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y22"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y23"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y30"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y31"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y32"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y33"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("lim16"), alSym("i64"), []any{alSym("and"), alSym("m"), -16}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("lim16")},
									[]any{
										alSym("set!"),
										alSym("y00"),
										[]any{alSym("fadd"), alSym("y00"), []any{alSym("load"), alSym("f64"), alSym("cur"), 0}},
									},
									[]any{
										alSym("set!"),
										alSym("y01"),
										[]any{alSym("fadd"), alSym("y01"), []any{alSym("load"), alSym("f64"), alSym("cur"), 8}},
									},
									[]any{
										alSym("set!"),
										alSym("y02"),
										[]any{alSym("fadd"), alSym("y02"), []any{alSym("load"), alSym("f64"), alSym("cur"), 16}},
									},
									[]any{
										alSym("set!"),
										alSym("y03"),
										[]any{alSym("fadd"), alSym("y03"), []any{alSym("load"), alSym("f64"), alSym("cur"), 24}},
									},
									[]any{
										alSym("set!"),
										alSym("y10"),
										[]any{alSym("fadd"), alSym("y10"), []any{alSym("load"), alSym("f64"), alSym("cur"), 32}},
									},
									[]any{
										alSym("set!"),
										alSym("y11"),
										[]any{alSym("fadd"), alSym("y11"), []any{alSym("load"), alSym("f64"), alSym("cur"), 40}},
									},
									[]any{
										alSym("set!"),
										alSym("y12"),
										[]any{alSym("fadd"), alSym("y12"), []any{alSym("load"), alSym("f64"), alSym("cur"), 48}},
									},
									[]any{
										alSym("set!"),
										alSym("y13"),
										[]any{alSym("fadd"), alSym("y13"), []any{alSym("load"), alSym("f64"), alSym("cur"), 56}},
									},
									[]any{
										alSym("set!"),
										alSym("y20"),
										[]any{alSym("fadd"), alSym("y20"), []any{alSym("load"), alSym("f64"), alSym("cur"), 64}},
									},
									[]any{
										alSym("set!"),
										alSym("y21"),
										[]any{alSym("fadd"), alSym("y21"), []any{alSym("load"), alSym("f64"), alSym("cur"), 72}},
									},
									[]any{
										alSym("set!"),
										alSym("y22"),
										[]any{alSym("fadd"), alSym("y22"), []any{alSym("load"), alSym("f64"), alSym("cur"), 80}},
									},
									[]any{
										alSym("set!"),
										alSym("y23"),
										[]any{alSym("fadd"), alSym("y23"), []any{alSym("load"), alSym("f64"), alSym("cur"), 88}},
									},
									[]any{
										alSym("set!"),
										alSym("y30"),
										[]any{alSym("fadd"), alSym("y30"), []any{alSym("load"), alSym("f64"), alSym("cur"), 96}},
									},
									[]any{
										alSym("set!"),
										alSym("y31"),
										[]any{alSym("fadd"), alSym("y31"), []any{alSym("load"), alSym("f64"), alSym("cur"), 104}},
									},
									[]any{
										alSym("set!"),
										alSym("y32"),
										[]any{alSym("fadd"), alSym("y32"), []any{alSym("load"), alSym("f64"), alSym("cur"), 112}},
									},
									[]any{
										alSym("set!"),
										alSym("y33"),
										[]any{alSym("fadd"), alSym("y33"), []any{alSym("load"), alSym("f64"), alSym("cur"), 120}},
									},
									[]any{alSym("set!"), alSym("cur"), []any{alSym("ptr+"), alSym("cur"), 128}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
								},
								[]any{alSym("set!"), alSym("y00"), []any{alSym("fadd"), alSym("y00"), alSym("y10")}},
								[]any{alSym("set!"), alSym("y01"), []any{alSym("fadd"), alSym("y01"), alSym("y11")}},
								[]any{alSym("set!"), alSym("y02"), []any{alSym("fadd"), alSym("y02"), alSym("y12")}},
								[]any{alSym("set!"), alSym("y03"), []any{alSym("fadd"), alSym("y03"), alSym("y13")}},
								[]any{alSym("set!"), alSym("y20"), []any{alSym("fadd"), alSym("y20"), alSym("y30")}},
								[]any{alSym("set!"), alSym("y21"), []any{alSym("fadd"), alSym("y21"), alSym("y31")}},
								[]any{alSym("set!"), alSym("y22"), []any{alSym("fadd"), alSym("y22"), alSym("y32")}},
								[]any{alSym("set!"), alSym("y23"), []any{alSym("fadd"), alSym("y23"), alSym("y33")}},
								[]any{alSym("set!"), alSym("y00"), []any{alSym("fadd"), alSym("y00"), alSym("y20")}},
								[]any{alSym("set!"), alSym("y01"), []any{alSym("fadd"), alSym("y01"), alSym("y21")}},
								[]any{alSym("set!"), alSym("y02"), []any{alSym("fadd"), alSym("y02"), alSym("y22")}},
								[]any{alSym("set!"), alSym("y03"), []any{alSym("fadd"), alSym("y03"), alSym("y23")}},
								[]any{
									alSym("while"),
									[]any{alSym("<="), []any{alSym("+"), alSym("k"), 4}, alSym("m")},
									[]any{
										alSym("set!"),
										alSym("y00"),
										[]any{alSym("fadd"), alSym("y00"), []any{alSym("load"), alSym("f64"), alSym("cur"), 0}},
									},
									[]any{
										alSym("set!"),
										alSym("y01"),
										[]any{alSym("fadd"), alSym("y01"), []any{alSym("load"), alSym("f64"), alSym("cur"), 8}},
									},
									[]any{
										alSym("set!"),
										alSym("y02"),
										[]any{alSym("fadd"), alSym("y02"), []any{alSym("load"), alSym("f64"), alSym("cur"), 16}},
									},
									[]any{
										alSym("set!"),
										alSym("y03"),
										[]any{alSym("fadd"), alSym("y03"), []any{alSym("load"), alSym("f64"), alSym("cur"), 24}},
									},
									[]any{alSym("set!"), alSym("cur"), []any{alSym("ptr+"), alSym("cur"), 32}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 4}},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("x0"), alSym("f64"), []any{alSym("fadd"), alSym("y00"), alSym("y02")}},
										[]any{alSym("x1"), alSym("f64"), []any{alSym("fadd"), alSym("y01"), alSym("y03")}},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<="), []any{alSym("+"), alSym("k"), 2}, alSym("m")},
										[]any{
											alSym("set!"),
											alSym("x0"),
											[]any{alSym("fadd"), alSym("x0"), []any{alSym("load"), alSym("f64"), alSym("cur"), 0}},
										},
										[]any{
											alSym("set!"),
											alSym("x1"),
											[]any{alSym("fadd"), alSym("x1"), []any{alSym("load"), alSym("f64"), alSym("cur"), 8}},
										},
										[]any{alSym("set!"), alSym("cur"), []any{alSym("ptr+"), alSym("cur"), 16}},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 2}},
									},
									[]any{alSym("set!"), alSym("res"), []any{alSym("fadd"), alSym("x0"), alSym("x1")}},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("k"), alSym("m")},
										[]any{
											alSym("set!"),
											alSym("res"),
											[]any{alSym("fadd"), alSym("res"), []any{alSym("load"), alSym("f64"), alSym("cur"), 0}},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("x00"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("x01"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("x10"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("x11"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("x20"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("x21"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("x30"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("x31"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("lim8"), alSym("i64"), []any{alSym("and"), alSym("m"), -8}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("lim8")},
									[]any{
										alSym("set!"),
										alSym("x00"),
										[]any{alSym("fadd"), alSym("x00"), []any{alSym("load"), alSym("f64"), alSym("cur"), 0}},
									},
									[]any{
										alSym("set!"),
										alSym("x01"),
										[]any{alSym("fadd"), alSym("x01"), []any{alSym("load"), alSym("f64"), alSym("cur"), 8}},
									},
									[]any{
										alSym("set!"),
										alSym("x10"),
										[]any{alSym("fadd"), alSym("x10"), []any{alSym("load"), alSym("f64"), alSym("cur"), 16}},
									},
									[]any{
										alSym("set!"),
										alSym("x11"),
										[]any{alSym("fadd"), alSym("x11"), []any{alSym("load"), alSym("f64"), alSym("cur"), 24}},
									},
									[]any{
										alSym("set!"),
										alSym("x20"),
										[]any{alSym("fadd"), alSym("x20"), []any{alSym("load"), alSym("f64"), alSym("cur"), 32}},
									},
									[]any{
										alSym("set!"),
										alSym("x21"),
										[]any{alSym("fadd"), alSym("x21"), []any{alSym("load"), alSym("f64"), alSym("cur"), 40}},
									},
									[]any{
										alSym("set!"),
										alSym("x30"),
										[]any{alSym("fadd"), alSym("x30"), []any{alSym("load"), alSym("f64"), alSym("cur"), 48}},
									},
									[]any{
										alSym("set!"),
										alSym("x31"),
										[]any{alSym("fadd"), alSym("x31"), []any{alSym("load"), alSym("f64"), alSym("cur"), 56}},
									},
									[]any{alSym("set!"), alSym("cur"), []any{alSym("ptr+"), alSym("cur"), 64}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
								},
								[]any{alSym("set!"), alSym("x00"), []any{alSym("fadd"), alSym("x00"), alSym("x10")}},
								[]any{alSym("set!"), alSym("x01"), []any{alSym("fadd"), alSym("x01"), alSym("x11")}},
								[]any{alSym("set!"), alSym("x20"), []any{alSym("fadd"), alSym("x20"), alSym("x30")}},
								[]any{alSym("set!"), alSym("x21"), []any{alSym("fadd"), alSym("x21"), alSym("x31")}},
								[]any{alSym("set!"), alSym("x00"), []any{alSym("fadd"), alSym("x00"), alSym("x20")}},
								[]any{alSym("set!"), alSym("x01"), []any{alSym("fadd"), alSym("x01"), alSym("x21")}},
								[]any{
									alSym("while"),
									[]any{alSym("<="), []any{alSym("+"), alSym("k"), 2}, alSym("m")},
									[]any{
										alSym("set!"),
										alSym("x00"),
										[]any{alSym("fadd"), alSym("x00"), []any{alSym("load"), alSym("f64"), alSym("cur"), 0}},
									},
									[]any{
										alSym("set!"),
										alSym("x01"),
										[]any{alSym("fadd"), alSym("x01"), []any{alSym("load"), alSym("f64"), alSym("cur"), 8}},
									},
									[]any{alSym("set!"), alSym("cur"), []any{alSym("ptr+"), alSym("cur"), 16}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 2}},
								},
								[]any{alSym("set!"), alSym("res"), []any{alSym("fadd"), alSym("x00"), alSym("x01")}},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("k"), alSym("m")},
									[]any{
										alSym("set!"),
										alSym("res"),
										[]any{alSym("fadd"), alSym("res"), []any{alSym("load"), alSym("f64"), alSym("cur"), 0}},
									},
								},
							},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
			},
		},
	}
}

// Part 6 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_w1d_f64_dot_chunk` .. `rt_b_f64_vec_sum` (2 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart06() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_f64_dot_chunk",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("start"), alSym("i64")},
				[]any{alSym("m"), alSym("i64")},
				[]any{alSym("has_avx"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ca"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}, 16},
										[]any{alSym("shl"), alSym("start"), 3},
									},
								},
							},
							[]any{
								alSym("cb"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}, 16},
										[]any{alSym("shl"), alSym("start"), 3},
									},
								},
							},
							[]any{
								alSym("avx"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("avx"), 0},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("m"), 4},
								[]any{alSym("tailcall"), "rt_w1x_f64_dot_avx", alSym("ca"), alSym("cb"), alSym("m")},
							},
						},
						[]any{alSym("tailcall"), "rt_w1x_f64_dot_sse", alSym("ca"), alSym("cb"), alSym("m")},
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ca"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}, 16},
										[]any{alSym("shl"), alSym("start"), 3},
									},
								},
							},
							[]any{
								alSym("cb"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}, 16},
										[]any{alSym("shl"), alSym("start"), 3},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("has_avx"), 0}, []any{alSym("<"), alSym("m"), 4}},
							[]any{alSym("tailcall"), "rt_w1x_f64_dot_sse", alSym("ca"), alSym("cb"), alSym("m")},
						},
						[]any{alSym("tailcall"), "rt_w1x_f64_dot_avx", alSym("ca"), alSym("cb"), alSym("m")},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ca"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}, 16},
										[]any{alSym("shl"), alSym("start"), 3},
									},
								},
							},
							[]any{
								alSym("cb"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}, 16},
										[]any{alSym("shl"), alSym("start"), 3},
									},
								},
							},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("res"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("has_avx"), 0}, []any{alSym(">="), alSym("m"), 4}},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("y00"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y01"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y02"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y03"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y10"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y11"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y12"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y13"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y20"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y21"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y22"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y23"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y30"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y31"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y32"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("y33"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("lim16"), alSym("i64"), []any{alSym("and"), alSym("m"), -16}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("lim16")},
									[]any{
										alSym("set!"),
										alSym("y00"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 0},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 0},
											alSym("y00"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y01"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 8},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 8},
											alSym("y01"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y02"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 16},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 16},
											alSym("y02"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y03"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 24},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 24},
											alSym("y03"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y10"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 32},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 32},
											alSym("y10"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y11"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 40},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 40},
											alSym("y11"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y12"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 48},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 48},
											alSym("y12"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y13"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 56},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 56},
											alSym("y13"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y20"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 64},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 64},
											alSym("y20"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y21"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 72},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 72},
											alSym("y21"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y22"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 80},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 80},
											alSym("y22"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y23"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 88},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 88},
											alSym("y23"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y30"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 96},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 96},
											alSym("y30"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y31"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 104},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 104},
											alSym("y31"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y32"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 112},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 112},
											alSym("y32"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y33"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 120},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 120},
											alSym("y33"),
										},
									},
									[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 128}},
									[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 128}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
								},
								[]any{alSym("set!"), alSym("y00"), []any{alSym("fadd"), alSym("y00"), alSym("y10")}},
								[]any{alSym("set!"), alSym("y01"), []any{alSym("fadd"), alSym("y01"), alSym("y11")}},
								[]any{alSym("set!"), alSym("y02"), []any{alSym("fadd"), alSym("y02"), alSym("y12")}},
								[]any{alSym("set!"), alSym("y03"), []any{alSym("fadd"), alSym("y03"), alSym("y13")}},
								[]any{alSym("set!"), alSym("y20"), []any{alSym("fadd"), alSym("y20"), alSym("y30")}},
								[]any{alSym("set!"), alSym("y21"), []any{alSym("fadd"), alSym("y21"), alSym("y31")}},
								[]any{alSym("set!"), alSym("y22"), []any{alSym("fadd"), alSym("y22"), alSym("y32")}},
								[]any{alSym("set!"), alSym("y23"), []any{alSym("fadd"), alSym("y23"), alSym("y33")}},
								[]any{alSym("set!"), alSym("y00"), []any{alSym("fadd"), alSym("y00"), alSym("y20")}},
								[]any{alSym("set!"), alSym("y01"), []any{alSym("fadd"), alSym("y01"), alSym("y21")}},
								[]any{alSym("set!"), alSym("y02"), []any{alSym("fadd"), alSym("y02"), alSym("y22")}},
								[]any{alSym("set!"), alSym("y03"), []any{alSym("fadd"), alSym("y03"), alSym("y23")}},
								[]any{
									alSym("while"),
									[]any{alSym("<="), []any{alSym("+"), alSym("k"), 4}, alSym("m")},
									[]any{
										alSym("set!"),
										alSym("y00"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 0},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 0},
											alSym("y00"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y01"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 8},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 8},
											alSym("y01"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y02"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 16},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 16},
											alSym("y02"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("y03"),
										[]any{
											alSym("fma"),
											[]any{alSym("load"), alSym("f64"), alSym("ca"), 24},
											[]any{alSym("load"), alSym("f64"), alSym("cb"), 24},
											alSym("y03"),
										},
									},
									[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 32}},
									[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 32}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 4}},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("x0"), alSym("f64"), []any{alSym("fadd"), alSym("y00"), alSym("y02")}},
										[]any{alSym("x1"), alSym("f64"), []any{alSym("fadd"), alSym("y01"), alSym("y03")}},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<="), []any{alSym("+"), alSym("k"), 2}, alSym("m")},
										[]any{
											alSym("set!"),
											alSym("x0"),
											[]any{
												alSym("fadd"),
												alSym("x0"),
												[]any{
													alSym("fmul"),
													[]any{alSym("load"), alSym("f64"), alSym("ca"), 0},
													[]any{alSym("load"), alSym("f64"), alSym("cb"), 0},
												},
											},
										},
										[]any{
											alSym("set!"),
											alSym("x1"),
											[]any{
												alSym("fadd"),
												alSym("x1"),
												[]any{
													alSym("fmul"),
													[]any{alSym("load"), alSym("f64"), alSym("ca"), 8},
													[]any{alSym("load"), alSym("f64"), alSym("cb"), 8},
												},
											},
										},
										[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 16}},
										[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 16}},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 2}},
									},
									[]any{alSym("set!"), alSym("res"), []any{alSym("fadd"), alSym("x0"), alSym("x1")}},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("k"), alSym("m")},
										[]any{
											alSym("set!"),
											alSym("res"),
											[]any{
												alSym("fadd"),
												alSym("res"),
												[]any{
													alSym("fmul"),
													[]any{alSym("load"), alSym("f64"), alSym("ca"), 0},
													[]any{alSym("load"), alSym("f64"), alSym("cb"), 0},
												},
											},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("x00"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("x01"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("x10"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("x11"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("x20"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("x21"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("x30"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("x31"), alSym("f64"), []any{alSym("f"), 0.0}},
									[]any{alSym("lim8"), alSym("i64"), []any{alSym("and"), alSym("m"), -8}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("lim8")},
									[]any{
										alSym("set!"),
										alSym("x00"),
										[]any{
											alSym("fadd"),
											alSym("x00"),
											[]any{
												alSym("fmul"),
												[]any{alSym("load"), alSym("f64"), alSym("ca"), 0},
												[]any{alSym("load"), alSym("f64"), alSym("cb"), 0},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("x01"),
										[]any{
											alSym("fadd"),
											alSym("x01"),
											[]any{
												alSym("fmul"),
												[]any{alSym("load"), alSym("f64"), alSym("ca"), 8},
												[]any{alSym("load"), alSym("f64"), alSym("cb"), 8},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("x10"),
										[]any{
											alSym("fadd"),
											alSym("x10"),
											[]any{
												alSym("fmul"),
												[]any{alSym("load"), alSym("f64"), alSym("ca"), 16},
												[]any{alSym("load"), alSym("f64"), alSym("cb"), 16},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("x11"),
										[]any{
											alSym("fadd"),
											alSym("x11"),
											[]any{
												alSym("fmul"),
												[]any{alSym("load"), alSym("f64"), alSym("ca"), 24},
												[]any{alSym("load"), alSym("f64"), alSym("cb"), 24},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("x20"),
										[]any{
											alSym("fadd"),
											alSym("x20"),
											[]any{
												alSym("fmul"),
												[]any{alSym("load"), alSym("f64"), alSym("ca"), 32},
												[]any{alSym("load"), alSym("f64"), alSym("cb"), 32},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("x21"),
										[]any{
											alSym("fadd"),
											alSym("x21"),
											[]any{
												alSym("fmul"),
												[]any{alSym("load"), alSym("f64"), alSym("ca"), 40},
												[]any{alSym("load"), alSym("f64"), alSym("cb"), 40},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("x30"),
										[]any{
											alSym("fadd"),
											alSym("x30"),
											[]any{
												alSym("fmul"),
												[]any{alSym("load"), alSym("f64"), alSym("ca"), 48},
												[]any{alSym("load"), alSym("f64"), alSym("cb"), 48},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("x31"),
										[]any{
											alSym("fadd"),
											alSym("x31"),
											[]any{
												alSym("fmul"),
												[]any{alSym("load"), alSym("f64"), alSym("ca"), 56},
												[]any{alSym("load"), alSym("f64"), alSym("cb"), 56},
											},
										},
									},
									[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 64}},
									[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 64}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
								},
								[]any{alSym("set!"), alSym("x00"), []any{alSym("fadd"), alSym("x00"), alSym("x10")}},
								[]any{alSym("set!"), alSym("x01"), []any{alSym("fadd"), alSym("x01"), alSym("x11")}},
								[]any{alSym("set!"), alSym("x20"), []any{alSym("fadd"), alSym("x20"), alSym("x30")}},
								[]any{alSym("set!"), alSym("x21"), []any{alSym("fadd"), alSym("x21"), alSym("x31")}},
								[]any{alSym("set!"), alSym("x00"), []any{alSym("fadd"), alSym("x00"), alSym("x20")}},
								[]any{alSym("set!"), alSym("x01"), []any{alSym("fadd"), alSym("x01"), alSym("x21")}},
								[]any{
									alSym("while"),
									[]any{alSym("<="), []any{alSym("+"), alSym("k"), 2}, alSym("m")},
									[]any{
										alSym("set!"),
										alSym("x00"),
										[]any{
											alSym("fadd"),
											alSym("x00"),
											[]any{
												alSym("fmul"),
												[]any{alSym("load"), alSym("f64"), alSym("ca"), 0},
												[]any{alSym("load"), alSym("f64"), alSym("cb"), 0},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("x01"),
										[]any{
											alSym("fadd"),
											alSym("x01"),
											[]any{
												alSym("fmul"),
												[]any{alSym("load"), alSym("f64"), alSym("ca"), 8},
												[]any{alSym("load"), alSym("f64"), alSym("cb"), 8},
											},
										},
									},
									[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 16}},
									[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 16}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 2}},
								},
								[]any{alSym("set!"), alSym("res"), []any{alSym("fadd"), alSym("x00"), alSym("x01")}},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("k"), alSym("m")},
									[]any{
										alSym("set!"),
										alSym("res"),
										[]any{
											alSym("fadd"),
											alSym("res"),
											[]any{
												alSym("fmul"),
												[]any{alSym("load"), alSym("f64"), alSym("ca"), 0},
												[]any{alSym("load"), alSym("f64"), alSym("cb"), 0},
											},
										},
									},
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
			"rt_b_f64_vec_sum",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("s"), alSym("f64"), []any{alSym("call"), "rt_b_f64_vec_sum_u", alSym("v")}}},
				[]any{alSym("tailcall"), "rt_f64_box", alSym("s")},
			},
		},
	}
}

// Part 7 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_w1d_f64_add_lanes` .. `rt_b_f64_vec_mul` (4 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart07() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_f64_add_lanes",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("pa"), alSym("i64")},
				[]any{alSym("pb"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("res"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
								0,
							},
							0,
						},
						[]any{
							alSym("tailcall"),
							"rt_w1x_f64_add_sse",
							alSym("dp"),
							alSym("pa"),
							alSym("pb"),
							alSym("n"),
							alSym("res"),
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1x_f64_add_avx",
						alSym("dp"),
						alSym("pa"),
						alSym("pb"),
						alSym("n"),
						alSym("res"),
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("tailcall"),
						"rt_w1x_f64_add_sse",
						alSym("dp"),
						alSym("pa"),
						alSym("pb"),
						alSym("n"),
						alSym("res"),
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
							[]any{alSym("x"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa")}},
							[]any{alSym("y"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb")}},
							[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("n"), 2}},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								0,
								[]any{
									alSym("fadd"),
									[]any{alSym("load"), alSym("f64"), alSym("x"), 0},
									[]any{alSym("load"), alSym("f64"), alSym("y"), 0},
								},
							},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								8,
								[]any{
									alSym("fadd"),
									[]any{alSym("load"), alSym("f64"), alSym("x"), 8},
									[]any{alSym("load"), alSym("f64"), alSym("y"), 8},
								},
							},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								16,
								[]any{
									alSym("fadd"),
									[]any{alSym("load"), alSym("f64"), alSym("x"), 16},
									[]any{alSym("load"), alSym("f64"), alSym("y"), 16},
								},
							},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								24,
								[]any{
									alSym("fadd"),
									[]any{alSym("load"), alSym("f64"), alSym("x"), 24},
									[]any{alSym("load"), alSym("f64"), alSym("y"), 24},
								},
							},
							[]any{alSym("set!"), alSym("d"), []any{alSym("ptr+"), alSym("d"), 32}},
							[]any{alSym("set!"), alSym("x"), []any{alSym("ptr+"), alSym("x"), 32}},
							[]any{alSym("set!"), alSym("y"), []any{alSym("ptr+"), alSym("y"), 32}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("and"), alSym("n"), 3}},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								0,
								[]any{
									alSym("fadd"),
									[]any{alSym("load"), alSym("f64"), alSym("x"), 0},
									[]any{alSym("load"), alSym("f64"), alSym("y"), 0},
								},
							},
							[]any{alSym("set!"), alSym("d"), []any{alSym("ptr+"), alSym("d"), 8}},
							[]any{alSym("set!"), alSym("x"), []any{alSym("ptr+"), alSym("x"), 8}},
							[]any{alSym("set!"), alSym("y"), []any{alSym("ptr+"), alSym("y"), 8}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_f64_ew_slow",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("na"), alSym("i64")},
				[]any{alSym("is_mul"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("na"), 1}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("na"), 3}}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("pp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("na")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("is_mul"), 0},
					[]any{
						alSym("tailcall"),
						"rt_w1d_f64_add_lanes",
						[]any{alSym("+"), alSym("p"), 16},
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("a")}, 11},
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("b")}, 11},
						alSym("na"),
						[]any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_f64_mul_lanes",
						[]any{alSym("+"), alSym("p"), 16},
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("a")}, 11},
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("b")}, 11},
						alSym("na"),
						[]any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_add",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, -5},
								248,
							},
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wa")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, -5},
								248,
							},
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wb")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("na"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							alSym("na"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 3},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("tailcall"), "rt_w1d_f64_ew_slow", alSym("a"), alSym("b"), alSym("na"), 0},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("na"), 3}}},
							[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
							[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u<"), alSym("nxt"), alSym("cur")},
								[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
							},
							[]any{alSym("tailcall"), "rt_w1d_f64_ew_slow", alSym("a"), alSym("b"), alSym("na"), 0},
						},
						[]any{alSym("hp-set"), alSym("nxt")},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("cur")},
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8, alSym("na")},
						[]any{
							alSym("tailcall"),
							"rt_w1d_f64_add_lanes",
							[]any{alSym("+"), alSym("cur"), 16},
							[]any{alSym("+"), alSym("wa"), 11},
							[]any{alSym("+"), alSym("wb"), 11},
							alSym("na"),
							[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_f64_mul_lanes",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("pa"), alSym("i64")},
				[]any{alSym("pb"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("res"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
								0,
							},
							0,
						},
						[]any{
							alSym("tailcall"),
							"rt_w1x_f64_mul_sse",
							alSym("dp"),
							alSym("pa"),
							alSym("pb"),
							alSym("n"),
							alSym("res"),
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1x_f64_mul_avx",
						alSym("dp"),
						alSym("pa"),
						alSym("pb"),
						alSym("n"),
						alSym("res"),
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("tailcall"),
						"rt_w1x_f64_mul_sse",
						alSym("dp"),
						alSym("pa"),
						alSym("pb"),
						alSym("n"),
						alSym("res"),
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
							[]any{alSym("x"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa")}},
							[]any{alSym("y"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb")}},
							[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("n"), 2}},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								0,
								[]any{
									alSym("fmul"),
									[]any{alSym("load"), alSym("f64"), alSym("x"), 0},
									[]any{alSym("load"), alSym("f64"), alSym("y"), 0},
								},
							},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								8,
								[]any{
									alSym("fmul"),
									[]any{alSym("load"), alSym("f64"), alSym("x"), 8},
									[]any{alSym("load"), alSym("f64"), alSym("y"), 8},
								},
							},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								16,
								[]any{
									alSym("fmul"),
									[]any{alSym("load"), alSym("f64"), alSym("x"), 16},
									[]any{alSym("load"), alSym("f64"), alSym("y"), 16},
								},
							},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								24,
								[]any{
									alSym("fmul"),
									[]any{alSym("load"), alSym("f64"), alSym("x"), 24},
									[]any{alSym("load"), alSym("f64"), alSym("y"), 24},
								},
							},
							[]any{alSym("set!"), alSym("d"), []any{alSym("ptr+"), alSym("d"), 32}},
							[]any{alSym("set!"), alSym("x"), []any{alSym("ptr+"), alSym("x"), 32}},
							[]any{alSym("set!"), alSym("y"), []any{alSym("ptr+"), alSym("y"), 32}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("and"), alSym("n"), 3}},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								0,
								[]any{
									alSym("fmul"),
									[]any{alSym("load"), alSym("f64"), alSym("x"), 0},
									[]any{alSym("load"), alSym("f64"), alSym("y"), 0},
								},
							},
							[]any{alSym("set!"), alSym("d"), []any{alSym("ptr+"), alSym("d"), 8}},
							[]any{alSym("set!"), alSym("x"), []any{alSym("ptr+"), alSym("x"), 8}},
							[]any{alSym("set!"), alSym("y"), []any{alSym("ptr+"), alSym("y"), 8}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_mul",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, -5},
								248,
							},
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wa")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, -5},
								248,
							},
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wb")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("na"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							alSym("na"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 3},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("tailcall"), "rt_w1d_f64_ew_slow", alSym("a"), alSym("b"), alSym("na"), 1},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("na"), 3}}},
							[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
							[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u<"), alSym("nxt"), alSym("cur")},
								[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
							},
							[]any{alSym("tailcall"), "rt_w1d_f64_ew_slow", alSym("a"), alSym("b"), alSym("na"), 1},
						},
						[]any{alSym("hp-set"), alSym("nxt")},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("cur")},
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8, alSym("na")},
						[]any{
							alSym("tailcall"),
							"rt_w1d_f64_mul_lanes",
							[]any{alSym("+"), alSym("cur"), 16},
							[]any{alSym("+"), alSym("wa"), 11},
							[]any{alSym("+"), alSym("wb"), 11},
							alSym("na"),
							[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}},
						},
					},
				},
			},
		},
	}
}

// Part 8 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_w1d_f64_scale_lanes` .. `rt_b_f64_vec_axpy` (5 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart08() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_f64_scale_lanes",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("pv"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("sc"), alSym("f64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
								0,
							},
							0,
						},
						[]any{
							alSym("tailcall"),
							"rt_w1x_f64_scale_sse",
							alSym("dp"),
							alSym("pv"),
							alSym("n"),
							alSym("sc"),
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1x_f64_scale_avx",
						alSym("dp"),
						alSym("pv"),
						alSym("n"),
						alSym("sc"),
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("tailcall"),
						"rt_w1x_f64_scale_sse",
						alSym("dp"),
						alSym("pv"),
						alSym("n"),
						alSym("sc"),
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
							[]any{alSym("x"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pv")}},
							[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("n"), 2}},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								0,
								[]any{alSym("fmul"), []any{alSym("load"), alSym("f64"), alSym("x"), 0}, alSym("sc")},
							},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								8,
								[]any{alSym("fmul"), []any{alSym("load"), alSym("f64"), alSym("x"), 8}, alSym("sc")},
							},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								16,
								[]any{alSym("fmul"), []any{alSym("load"), alSym("f64"), alSym("x"), 16}, alSym("sc")},
							},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								24,
								[]any{alSym("fmul"), []any{alSym("load"), alSym("f64"), alSym("x"), 24}, alSym("sc")},
							},
							[]any{alSym("set!"), alSym("d"), []any{alSym("ptr+"), alSym("d"), 32}},
							[]any{alSym("set!"), alSym("x"), []any{alSym("ptr+"), alSym("x"), 32}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("and"), alSym("n"), 3}},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								0,
								[]any{alSym("fmul"), []any{alSym("load"), alSym("f64"), alSym("x"), 0}, alSym("sc")},
							},
							[]any{alSym("set!"), alSym("d"), []any{alSym("ptr+"), alSym("d"), 8}},
							[]any{alSym("set!"), alSym("x"), []any{alSym("ptr+"), alSym("x"), 8}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("ret")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_scale",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
				},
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
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wv")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 5}},
									0,
								},
								248,
							},
							216,
						},
					},
					[]any{alSym("tailcall"), "rt_w1n_err_not_f64_val", alSym("ws")},
				},
				[]any{
					alSym("tailcall"),
					"rt_b_f64_vec_scale_u",
					alSym("v"),
					[]any{
						alSym("load"),
						alSym("f64"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 5}},
						8,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_dot",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("s"),
						alSym("f64"),
						[]any{alSym("call"), "rt_b_f64_vec_dot_u", alSym("a"), alSym("b")},
					},
				},
				[]any{alSym("tailcall"), "rt_f64_box", alSym("s")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_f64_axpy_lanes",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("px"), alSym("i64")},
				[]any{alSym("py"), alSym("i64")},
				[]any{alSym("nf"), alSym("i64")},
				[]any{alSym("nu"), alSym("i64")},
				[]any{alSym("sc"), alSym("f64")},
				[]any{alSym("res"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
								0,
							},
							0,
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("nf"), 0},
							[]any{
								alSym("tailcall"),
								"rt_w1x_f64_axpy_avx",
								alSym("dp"),
								alSym("px"),
								alSym("py"),
								alSym("nf"),
								alSym("nu"),
								alSym("sc"),
								alSym("res"),
							},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1x_f64_axpy_sse",
						alSym("dp"),
						alSym("px"),
						alSym("py"),
						[]any{alSym("+"), []any{alSym("shl"), alSym("nf"), 2}, alSym("nu")},
						alSym("sc"),
						alSym("res"),
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("nf"), 0},
						[]any{
							alSym("tailcall"),
							"rt_w1x_f64_axpy_avx",
							alSym("dp"),
							alSym("px"),
							alSym("py"),
							alSym("nf"),
							alSym("nu"),
							alSym("sc"),
							alSym("res"),
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1x_f64_axpy_sse",
						alSym("dp"),
						alSym("px"),
						alSym("py"),
						alSym("nu"),
						alSym("sc"),
						alSym("res"),
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
							[]any{alSym("x"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("px")}},
							[]any{alSym("y"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("py")}},
							[]any{alSym("k"), alSym("i64"), alSym("nf")},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								0,
								[]any{
									alSym("fma"),
									alSym("sc"),
									[]any{alSym("load"), alSym("f64"), alSym("x"), 0},
									[]any{alSym("load"), alSym("f64"), alSym("y"), 0},
								},
							},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								8,
								[]any{
									alSym("fma"),
									alSym("sc"),
									[]any{alSym("load"), alSym("f64"), alSym("x"), 8},
									[]any{alSym("load"), alSym("f64"), alSym("y"), 8},
								},
							},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								16,
								[]any{
									alSym("fma"),
									alSym("sc"),
									[]any{alSym("load"), alSym("f64"), alSym("x"), 16},
									[]any{alSym("load"), alSym("f64"), alSym("y"), 16},
								},
							},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								24,
								[]any{
									alSym("fma"),
									alSym("sc"),
									[]any{alSym("load"), alSym("f64"), alSym("x"), 24},
									[]any{alSym("load"), alSym("f64"), alSym("y"), 24},
								},
							},
							[]any{alSym("set!"), alSym("d"), []any{alSym("ptr+"), alSym("d"), 32}},
							[]any{alSym("set!"), alSym("x"), []any{alSym("ptr+"), alSym("x"), 32}},
							[]any{alSym("set!"), alSym("y"), []any{alSym("ptr+"), alSym("y"), 32}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("set!"), alSym("k"), alSym("nu")},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{
								alSym("store"),
								alSym("f64"),
								alSym("d"),
								0,
								[]any{
									alSym("fadd"),
									[]any{alSym("fmul"), []any{alSym("load"), alSym("f64"), alSym("x"), 0}, alSym("sc")},
									[]any{alSym("load"), alSym("f64"), alSym("y"), 0},
								},
							},
							[]any{alSym("set!"), alSym("d"), []any{alSym("ptr+"), alSym("d"), 8}},
							[]any{alSym("set!"), alSym("x"), []any{alSym("ptr+"), alSym("x"), 8}},
							[]any{alSym("set!"), alSym("y"), []any{alSym("ptr+"), alSym("y"), 8}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_axpy",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("x"), alSym("val")},
				[]any{alSym("y"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}},
									0,
								},
								248,
							},
							216,
						},
					},
					[]any{alSym("tailcall"), "rt_w1n_err_not_f64_val", alSym("wa")},
				},
				[]any{
					alSym("tailcall"),
					"rt_b_f64_vec_axpy_u",
					[]any{
						alSym("load"),
						alSym("f64"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}},
						8,
					},
					alSym("x"),
					alSym("y"),
				},
			},
		},
	}
}

// Part 9 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_fbip_f64_vec_axpy` .. `rt_b_f32_vec_from_list` (6 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart09() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_fbip_f64_vec_axpy",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("x"), alSym("val")},
				[]any{alSym("y"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}},
									0,
								},
								248,
							},
							216,
						},
					},
					[]any{alSym("tailcall"), "rt_w1n_err_not_f64_val", alSym("wa")},
				},
				[]any{
					alSym("tailcall"),
					"rt_fbip_f64_vec_axpy_u",
					[]any{
						alSym("load"),
						alSym("f64"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}},
						8,
					},
					alSym("x"),
					alSym("y"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f32_vecp",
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
					alSym("ret"),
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
							88,
						},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f32_vec_len",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f32v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("vp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("vp"), 0}, 248},
							88,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_f32v_val", alSym("w")},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("fix-word"),
							[]any{alSym("shl"), []any{alSym("load"), alSym("i64"), alSym("vp"), 8}, 3},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_f32_vec_make_slow",
			[]any{[]any{alSym("n"), alSym("i64")}, []any{alSym("init"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("n"), 1}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("u32"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1d_val_to_f32_bits", alSym("init")},
						},
					},
					[]any{
						alSym("totb"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 2}}, 7},
							-8,
						},
					},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					[]any{alSym("nw"), alSym("i64"), []any{alSym("shr"), alSym("n"), 1}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("pp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 88},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("n"), 1}, 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("pp"),
						[]any{alSym("+"), 16, []any{alSym("shl"), alSym("nw"), 3}},
						alSym("u32"),
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1x_fill64",
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
					alSym("nw"),
					[]any{alSym("or"), alSym("u32"), []any{alSym("shl"), alSym("u32"), 32}},
					[]any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f32_vec_make",
			[]any{[]any{alSym("n_v"), alSym("val")}, []any{alSym("init"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("n_v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 0},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("wn"), 3}}},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("n"), 134217724},
						[]any{alSym("tailcall"), "rt_w1d_err_vsz_val", 134217724},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("tailcall"), "rt_w1d_f32_vec_make_slow", alSym("n"), alSym("init")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("init")}},
							[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("wi"), 7}},
							[]any{alSym("u32"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("tg"), 5},
								[]any{
									alSym("=="),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wi")}, -5},
										248,
									},
									216,
								},
							},
							[]any{
								alSym("set!"),
								alSym("u32"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("f32->bits"),
										[]any{
											alSym("f64->f32"),
											[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("wi")}, 3},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("tg"), 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("iv"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}}},
									[]any{
										alSym("if"),
										[]any{alSym("u>"), []any{alSym("+"), alSym("iv"), 16777216}, 33554432},
										[]any{
											alSym("tailcall"),
											"rt_w1d_f32_vec_make_slow",
											alSym("n"),
											[]any{alSym("i64->val"), alSym("wi")},
										},
									},
									[]any{
										alSym("set!"),
										alSym("u32"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("f32->bits"), []any{alSym("f64->f32"), []any{alSym("i64->f64"), alSym("iv")}}},
										},
									},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_f32_vec_make_slow",
									alSym("n"),
									[]any{alSym("i64->val"), alSym("wi")},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("totb"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 2}}, 7},
										-8,
									},
								},
								[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
								[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
								[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("u<"), alSym("nxt"), alSym("cur")},
									[]any{alSym("u>"), alSym("nxt"), alSym("lim")},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_f32_vec_make_slow",
									alSym("n"),
									[]any{alSym("i64->val"), alSym("wi")},
								},
							},
							[]any{alSym("hp-set"), alSym("nxt")},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
									[]any{
										alSym("w64"),
										alSym("i64"),
										[]any{alSym("or"), alSym("u32"), []any{alSym("shl"), alSym("u32"), 32}},
									},
									[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}}},
									[]any{alSym("nw"), alSym("i64"), []any{alSym("shr"), alSym("n"), 1}},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("pp"),
									0,
									[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 88},
								},
								[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("n"), 1}, 0},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dp"),
										[]any{alSym("shl"), alSym("nw"), 3},
										alSym("u32"),
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("nw"), 24},
									[]any{
										alSym("tailcall"),
										"rt_w1x_fill64",
										alSym("dp"),
										alSym("nw"),
										alSym("w64"),
										[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("q"), alSym("i64"), alSym("nw")}},
									[]any{
										alSym("while"),
										[]any{alSym(">="), alSym("q"), 4},
										[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("w64")},
										[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("w64")},
										[]any{alSym("store"), alSym("i64"), alSym("dp"), 16, alSym("w64")},
										[]any{alSym("store"), alSym("i64"), alSym("dp"), 24, alSym("w64")},
										[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 32}},
										[]any{alSym("set!"), alSym("q"), []any{alSym("-"), alSym("q"), 4}},
									},
									[]any{
										alSym("while"),
										[]any{alSym(">"), alSym("q"), 0},
										[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("w64")},
										[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 8}},
										[]any{alSym("set!"), alSym("q"), []any{alSym("-"), alSym("q"), 1}},
									},
								},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f32_vec_from_list",
			[]any{[]any{alSym("lst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cur"), alSym("val"), alSym("lst")}, []any{alSym("n"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
					},
					[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 134217724},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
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
					alSym("if"),
					[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur")}, 7},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("totb"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("*"), alSym("n"), 4}}, 7},
								-8,
							},
						},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
						[]any{alSym("c2"), alSym("val"), alSym("lst")},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("pp"),
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 88},
					},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c2")}, 1}},
								},
								[]any{alSym("el"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 8}},
								[]any{alSym("tl"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 16}},
								[]any{alSym("fb"), alSym("i32"), []any{alSym("call"), "rt_w1d_val_to_f32_bits", alSym("el")}},
							},
							[]any{
								alSym("storex"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("p")},
								alSym("i"),
								4,
								16,
								alSym("fb"),
							},
							[]any{alSym("set!"), alSym("c2"), alSym("tl")},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
				},
			},
		},
	}
}

// Part 10 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_b_f32_vec_ref` .. `rt_w1d_f32_sum4_lanes` (6 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart10() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_f32_vec_ref",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("idx"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f32v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("w")}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("ov"), -5}, 248},
							88,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_f32v_val", alSym("w")},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ov"), 3}},
								[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("i"), alSym("n")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("i"), 0},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("i"), alSym("n")},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_f64_box",
								[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("ov"), alSym("i"), 4, 11}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_f32_vec_set_slow",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("i"), alSym("i64")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
							8,
						},
					},
					[]any{alSym("fb"), alSym("i32"), []any{alSym("call"), "rt_w1d_val_to_f32_bits", alSym("val_v")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), []any{alSym("shr"), alSym("n"), 6}, 1},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("totb"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 2}}, 7},
								-8,
							},
						},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 8}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ov"), 8}},
						[]any{alSym("-"), alSym("totb"), 8},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("p")},
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 88},
					},
					[]any{
						alSym("storex"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), alSym("p")},
						alSym("i"),
						4,
						16,
						alSym("fb"),
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f32_vec_set",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f32v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
								248,
							},
							88,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_f32v_val", alSym("w")},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
								},
								[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("i"), alSym("n")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("i"), 0},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("i"), alSym("n")},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("val_v")}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
										[]any{alSym("=="), []any{alSym("and"), alSym("wv"), 7}, 5},
										[]any{
											alSym("=="),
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
											216,
										},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("fb"),
												alSym("i32"),
												[]any{
													alSym("f32->bits"),
													[]any{
														alSym("f64->f32"),
														[]any{
															alSym("load"),
															alSym("f64"),
															[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wv"), 5}},
															8,
														},
													},
												},
											},
											[]any{
												alSym("totb"),
												alSym("i64"),
												[]any{
													alSym("and"),
													[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 2}}, 7},
													-8,
												},
											},
											[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
											[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
											[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("u>="), alSym("nxt"), alSym("cur")},
												[]any{alSym("u<="), alSym("nxt"), alSym("lim")},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("hp-set"), alSym("nxt")},
												[]any{
													alSym("memcpy"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 8}},
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ov"), 8}},
													[]any{alSym("-"), alSym("totb"), 8},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("cur")},
													0,
													[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 88},
												},
												[]any{
													alSym("storex"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), alSym("cur")},
													alSym("i"),
													4,
													16,
													alSym("fb"),
												},
												[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
											},
										},
									},
								},
								[]any{alSym("tailcall"), "rt_w1d_f32_vec_set_slow", alSym("v"), alSym("i"), alSym("val_v")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_fbip_f32_vec_set_slow",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("i"), alSym("i64")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("fb"), alSym("i32"), []any{alSym("call"), "rt_w1d_val_to_f32_bits", alSym("val_v")}}},
				[]any{
					alSym("storex"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
					alSym("i"),
					4,
					16,
					alSym("fb"),
				},
				[]any{alSym("ret"), alSym("v")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_f32_vec_set",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_b_f32_vec_set", alSym("v"), alSym("idx"), alSym("val_v")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f32v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
								248,
							},
							88,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_f32v_val", alSym("w")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("ab"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
							[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
							[]any{
								alSym("lo"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("ns"), alSym("ab")}, alSym("ab"), alSym("ns")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("u<"), alSym("ov"), alSym("lo")},
									[]any{alSym("u>="), alSym("ov"), alSym("ne")},
								},
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("ab"), 0},
									[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
									[]any{
										alSym("and"),
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 3},
									},
									[]any{alSym("u<"), alSym("ov"), []any{alSym("tc-load"), alSym("old-start")}},
									[]any{alSym("u>="), alSym("ov"), []any{alSym("tc-load"), alSym("old-bump")}},
								},
							},
							[]any{alSym("tailcall"), "rt_b_f32_vec_set", alSym("v"), alSym("idx"), alSym("val_v")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("n"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
									},
									[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("i"), alSym("n")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("i"), 0},
											[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("u>="), alSym("i"), alSym("n")},
											[]any{alSym("tailcall"), "rt_prim_oob_val"},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("val_v")}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("=="), []any{alSym("and"), alSym("wv"), 7}, 5},
											[]any{
												alSym("=="),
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
												216,
											},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("storex"),
												alSym("i32"),
												[]any{alSym("i64->ptr"), alSym("ov")},
												alSym("i"),
												4,
												16,
												[]any{
													alSym("f32->bits"),
													[]any{
														alSym("f64->f32"),
														[]any{
															alSym("load"),
															alSym("f64"),
															[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wv"), 5}},
															8,
														},
													},
												},
											},
											[]any{alSym("ret"), alSym("v")},
										},
									},
									[]any{alSym("tailcall"), "rt_w1d_fbip_f32_vec_set_slow", alSym("v"), alSym("i"), alSym("val_v")},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_f32_sum4_lanes",
			[]any{
				[]any{alSym("p"), alSym("i64")},
				[]any{alSym("nb"), alSym("i64")},
				[]any{alSym("out"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("c"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					[]any{alSym("k"), alSym("i64"), alSym("nb")},
					[]any{
						alSym("s0"),
						alSym("f64"),
						[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("out")}, 0},
					},
					[]any{
						alSym("s1"),
						alSym("f64"),
						[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("out")}, 8},
					},
					[]any{
						alSym("s2"),
						alSym("f64"),
						[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("out")}, 16},
					},
					[]any{
						alSym("s3"),
						alSym("f64"),
						[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("out")}, 24},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("k"), 0},
					[]any{
						alSym("set!"),
						alSym("s0"),
						[]any{
							alSym("fadd"),
							alSym("s0"),
							[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("c"), 0}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("s1"),
						[]any{
							alSym("fadd"),
							alSym("s1"),
							[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("c"), 4}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("s2"),
						[]any{
							alSym("fadd"),
							alSym("s2"),
							[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("c"), 8}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("s3"),
						[]any{
							alSym("fadd"),
							alSym("s3"),
							[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("c"), 12}},
						},
					},
					[]any{alSym("set!"), alSym("c"), []any{alSym("ptr+"), alSym("c"), 64}},
					[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("o"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("out")}}},
					[]any{alSym("store"), alSym("f64"), alSym("o"), 0, alSym("s0")},
					[]any{alSym("store"), alSym("f64"), alSym("o"), 8, alSym("s1")},
					[]any{alSym("store"), alSym("f64"), alSym("o"), 16, alSym("s2")},
					[]any{alSym("store"), alSym("f64"), alSym("o"), 24, alSym("s3")},
				},
				[]any{alSym("ret")},
			},
		},
	}
}

// Part 11 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_w1d_f32_dot4_lanes` .. `rt_w1d_f32_red_tiled` (2 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart11() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_f32_dot4_lanes",
			[]any{
				[]any{alSym("pa"), alSym("i64")},
				[]any{alSym("pb"), alSym("i64")},
				[]any{alSym("nb"), alSym("i64")},
				[]any{alSym("out"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ca"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa")}},
					[]any{alSym("cb"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb")}},
					[]any{alSym("k"), alSym("i64"), alSym("nb")},
					[]any{
						alSym("s0"),
						alSym("f64"),
						[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("out")}, 0},
					},
					[]any{
						alSym("s1"),
						alSym("f64"),
						[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("out")}, 8},
					},
					[]any{
						alSym("s2"),
						alSym("f64"),
						[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("out")}, 16},
					},
					[]any{
						alSym("s3"),
						alSym("f64"),
						[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("out")}, 24},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("k"), 0},
					[]any{
						alSym("set!"),
						alSym("s0"),
						[]any{
							alSym("fma"),
							[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("ca"), 0}},
							[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("cb"), 0}},
							alSym("s0"),
						},
					},
					[]any{
						alSym("set!"),
						alSym("s1"),
						[]any{
							alSym("fma"),
							[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("ca"), 4}},
							[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("cb"), 4}},
							alSym("s1"),
						},
					},
					[]any{
						alSym("set!"),
						alSym("s2"),
						[]any{
							alSym("fma"),
							[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("ca"), 8}},
							[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("cb"), 8}},
							alSym("s2"),
						},
					},
					[]any{
						alSym("set!"),
						alSym("s3"),
						[]any{
							alSym("fma"),
							[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("ca"), 12}},
							[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("cb"), 12}},
							alSym("s3"),
						},
					},
					[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr+"), alSym("ca"), 64}},
					[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr+"), alSym("cb"), 64}},
					[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("o"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("out")}}},
					[]any{alSym("store"), alSym("f64"), alSym("o"), 0, alSym("s0")},
					[]any{alSym("store"), alSym("f64"), alSym("o"), 8, alSym("s1")},
					[]any{alSym("store"), alSym("f64"), alSym("o"), 16, alSym("s2")},
					[]any{alSym("store"), alSym("f64"), alSym("o"), 24, alSym("s3")},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_f32_red_tiled",
			[]any{
				[]any{alSym("ca"), alSym("i64")},
				[]any{alSym("cb"), alSym("i64")},
				[]any{alSym("nb"), alSym("i64")},
				[]any{alSym("dot"), alSym("i64")},
				[]any{alSym("yi"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("y"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("yi")}},
					[]any{alSym("j"), alSym("i64"), 0},
					[]any{true, alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), 16},
					[]any{alSym("storex"), alSym("i64"), alSym("y"), alSym("j"), 8, 0, 0},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), true, alSym("nb")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("tb"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), []any{alSym("-"), alSym("nb"), true}, 128},
									[]any{alSym("-"), alSym("nb"), true},
									128,
								},
							},
							[]any{alSym("off"), alSym("i64"), []any{alSym("shl"), true, 6}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("dot"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_w1d_f32_dot4_lanes",
									[]any{alSym("+"), alSym("ca"), alSym("off")},
									[]any{alSym("+"), alSym("cb"), alSym("off")},
									alSym("tb"),
									alSym("yi"),
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_f32_dot4_lanes",
									[]any{alSym("+"), alSym("ca"), []any{alSym("+"), alSym("off"), 16}},
									[]any{alSym("+"), alSym("cb"), []any{alSym("+"), alSym("off"), 16}},
									alSym("tb"),
									[]any{alSym("+"), alSym("yi"), 32},
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_f32_dot4_lanes",
									[]any{alSym("+"), alSym("ca"), []any{alSym("+"), alSym("off"), 32}},
									[]any{alSym("+"), alSym("cb"), []any{alSym("+"), alSym("off"), 32}},
									alSym("tb"),
									[]any{alSym("+"), alSym("yi"), 64},
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_f32_dot4_lanes",
									[]any{alSym("+"), alSym("ca"), []any{alSym("+"), alSym("off"), 48}},
									[]any{alSym("+"), alSym("cb"), []any{alSym("+"), alSym("off"), 48}},
									alSym("tb"),
									[]any{alSym("+"), alSym("yi"), 96},
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_w1d_f32_sum4_lanes",
									[]any{alSym("+"), alSym("ca"), alSym("off")},
									alSym("tb"),
									alSym("yi"),
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_f32_sum4_lanes",
									[]any{alSym("+"), alSym("ca"), []any{alSym("+"), alSym("off"), 16}},
									alSym("tb"),
									[]any{alSym("+"), alSym("yi"), 32},
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_f32_sum4_lanes",
									[]any{alSym("+"), alSym("ca"), []any{alSym("+"), alSym("off"), 32}},
									alSym("tb"),
									[]any{alSym("+"), alSym("yi"), 64},
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_f32_sum4_lanes",
									[]any{alSym("+"), alSym("ca"), []any{alSym("+"), alSym("off"), 48}},
									alSym("tb"),
									[]any{alSym("+"), alSym("yi"), 96},
								},
							},
						},
						[]any{alSym("set!"), true, []any{alSym("+"), true, alSym("tb")}},
					},
				},
				[]any{alSym("ret")},
			},
		},
	}
}

// Part 12 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_w1d_f32_red_chunk`, verbatim in template order.
// local
func xaAirRtW1dPvecPart12() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_f32_red_chunk",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("start"), alSym("i64")},
				[]any{alSym("m"), alSym("i64")},
				[]any{alSym("has_avx"), alSym("i64")},
				[]any{alSym("dot"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ca"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}, 16},
									[]any{alSym("shl"), alSym("start"), 2},
								},
							},
							[]any{
								alSym("cb"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}, 16},
									[]any{alSym("shl"), alSym("start"), 2},
								},
							},
							[]any{
								alSym("avx"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("avx"), 0},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("m"), 8},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("dot"), 0},
										[]any{alSym("tailcall"), "rt_w1x_f32_dot_avx", alSym("ca"), alSym("cb"), alSym("m")},
									},
									[]any{alSym("tailcall"), "rt_w1x_f32_sum_avx", alSym("ca"), alSym("m")},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("pa"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ca")}},
								[]any{alSym("pb"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cb")}},
								[]any{alSym("k"), alSym("i64"), 0},
								[]any{alSym("acc"), alSym("f64"), []any{alSym("f"), 0.0}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("dot"), 0},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("m")},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{
											alSym("fadd"),
											alSym("acc"),
											[]any{
												alSym("fmul"),
												[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
												[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 0}},
											},
										},
									},
									[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
									[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 4}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("m")},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{
											alSym("fadd"),
											alSym("acc"),
											[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
										},
									},
									[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
							},
							[]any{alSym("ret"), alSym("acc")},
						},
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ca"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}, 16},
									[]any{alSym("shl"), alSym("start"), 2},
								},
							},
							[]any{
								alSym("cb"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}, 16},
									[]any{alSym("shl"), alSym("start"), 2},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("has_avx"), 0}, []any{alSym(">="), alSym("m"), 8}},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("dot"), 0},
									[]any{alSym("tailcall"), "rt_w1x_f32_dot_avx", alSym("ca"), alSym("cb"), alSym("m")},
								},
								[]any{alSym("tailcall"), "rt_w1x_f32_sum_avx", alSym("ca"), alSym("m")},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("pa"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ca")}},
								[]any{alSym("pb"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cb")}},
								[]any{alSym("k"), alSym("i64"), 0},
								[]any{alSym("acc"), alSym("f64"), []any{alSym("f"), 0.0}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("dot"), 0},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("m")},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{
											alSym("fadd"),
											alSym("acc"),
											[]any{
												alSym("fmul"),
												[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
												[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 0}},
											},
										},
									},
									[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
									[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 4}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("m")},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{
											alSym("fadd"),
											alSym("acc"),
											[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
										},
									},
									[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
							},
							[]any{alSym("ret"), alSym("acc")},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ca"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}, 16},
									[]any{alSym("shl"), alSym("start"), 2},
								},
							},
							[]any{
								alSym("cb"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}, 16},
									[]any{alSym("shl"), alSym("start"), 2},
								},
							},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("acc"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("has_avx"), 0}, []any{alSym(">="), alSym("m"), 8}},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("ys"), alSym("ptr"), []any{alSym("alloca"), 128}},
									[]any{alSym("nb"), alSym("i64"), []any{alSym("shr"), alSym("m"), 4}},
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_f32_red_tiled",
									alSym("ca"),
									alSym("cb"),
									alSym("nb"),
									alSym("dot"),
									[]any{alSym("ptr->i64"), alSym("ys")},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("and"), alSym("m"), -16}},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("pa"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ca"), []any{alSym("shl"), alSym("k"), 2}}},
										},
										[]any{
											alSym("pb"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cb"), []any{alSym("shl"), alSym("k"), 2}}},
										},
										[]any{
											alSym("y0"),
											alSym("f64"),
											[]any{
												alSym("fadd"),
												[]any{alSym("load"), alSym("f64"), alSym("ys"), 0},
												[]any{alSym("load"), alSym("f64"), alSym("ys"), 32},
											},
										},
										[]any{
											alSym("y1"),
											alSym("f64"),
											[]any{
												alSym("fadd"),
												[]any{alSym("load"), alSym("f64"), alSym("ys"), 8},
												[]any{alSym("load"), alSym("f64"), alSym("ys"), 40},
											},
										},
										[]any{
											alSym("y2"),
											alSym("f64"),
											[]any{
												alSym("fadd"),
												[]any{alSym("load"), alSym("f64"), alSym("ys"), 16},
												[]any{alSym("load"), alSym("f64"), alSym("ys"), 48},
											},
										},
										[]any{
											alSym("y3"),
											alSym("f64"),
											[]any{
												alSym("fadd"),
												[]any{alSym("load"), alSym("f64"), alSym("ys"), 24},
												[]any{alSym("load"), alSym("f64"), alSym("ys"), 56},
											},
										},
										[]any{
											alSym("z0"),
											alSym("f64"),
											[]any{
												alSym("fadd"),
												[]any{alSym("load"), alSym("f64"), alSym("ys"), 64},
												[]any{alSym("load"), alSym("f64"), alSym("ys"), 96},
											},
										},
										[]any{
											alSym("z1"),
											alSym("f64"),
											[]any{
												alSym("fadd"),
												[]any{alSym("load"), alSym("f64"), alSym("ys"), 72},
												[]any{alSym("load"), alSym("f64"), alSym("ys"), 104},
											},
										},
										[]any{
											alSym("z2"),
											alSym("f64"),
											[]any{
												alSym("fadd"),
												[]any{alSym("load"), alSym("f64"), alSym("ys"), 80},
												[]any{alSym("load"), alSym("f64"), alSym("ys"), 112},
											},
										},
										[]any{
											alSym("z3"),
											alSym("f64"),
											[]any{
												alSym("fadd"),
												[]any{alSym("load"), alSym("f64"), alSym("ys"), 88},
												[]any{alSym("load"), alSym("f64"), alSym("ys"), 120},
											},
										},
									},
									[]any{alSym("set!"), alSym("y0"), []any{alSym("fadd"), alSym("y0"), alSym("z0")}},
									[]any{alSym("set!"), alSym("y1"), []any{alSym("fadd"), alSym("y1"), alSym("z1")}},
									[]any{alSym("set!"), alSym("y2"), []any{alSym("fadd"), alSym("y2"), alSym("z2")}},
									[]any{alSym("set!"), alSym("y3"), []any{alSym("fadd"), alSym("y3"), alSym("z3")}},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("dot"), 0},
										[]any{
											alSym("while"),
											[]any{alSym("<="), []any{alSym("+"), alSym("k"), 4}, alSym("m")},
											[]any{
												alSym("set!"),
												alSym("y0"),
												[]any{
													alSym("fma"),
													[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
													[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 0}},
													alSym("y0"),
												},
											},
											[]any{
												alSym("set!"),
												alSym("y1"),
												[]any{
													alSym("fma"),
													[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 4}},
													[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 4}},
													alSym("y1"),
												},
											},
											[]any{
												alSym("set!"),
												alSym("y2"),
												[]any{
													alSym("fma"),
													[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 8}},
													[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 8}},
													alSym("y2"),
												},
											},
											[]any{
												alSym("set!"),
												alSym("y3"),
												[]any{
													alSym("fma"),
													[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 12}},
													[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 12}},
													alSym("y3"),
												},
											},
											[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 16}},
											[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 16}},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 4}},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<="), []any{alSym("+"), alSym("k"), 4}, alSym("m")},
											[]any{
												alSym("set!"),
												alSym("y0"),
												[]any{
													alSym("fadd"),
													alSym("y0"),
													[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
												},
											},
											[]any{
												alSym("set!"),
												alSym("y1"),
												[]any{
													alSym("fadd"),
													alSym("y1"),
													[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 4}},
												},
											},
											[]any{
												alSym("set!"),
												alSym("y2"),
												[]any{
													alSym("fadd"),
													alSym("y2"),
													[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 8}},
												},
											},
											[]any{
												alSym("set!"),
												alSym("y3"),
												[]any{
													alSym("fadd"),
													alSym("y3"),
													[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 12}},
												},
											},
											[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 16}},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 4}},
										},
									},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{
											alSym("fadd"),
											[]any{
												alSym("fadd"),
												[]any{alSym("fadd"), []any{alSym("fadd"), alSym("acc"), alSym("y0")}, alSym("y1")},
												alSym("y2"),
											},
											alSym("y3"),
										},
									},
									[]any{alSym("set!"), alSym("ca"), []any{alSym("ptr->i64"), alSym("pa")}},
									[]any{alSym("set!"), alSym("cb"), []any{alSym("ptr->i64"), alSym("pb")}},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("pa"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ca")}},
								[]any{alSym("pb"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cb")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("dot"), 0},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("m")},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{
											alSym("fadd"),
											alSym("acc"),
											[]any{
												alSym("fmul"),
												[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
												[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 0}},
											},
										},
									},
									[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
									[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 4}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("m")},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{
											alSym("fadd"),
											alSym("acc"),
											[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
										},
									},
									[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
							},
						},
						[]any{alSym("ret"), alSym("acc")},
					},
				},
			},
		},
	}
}

// Part 13 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_b_f32_vec_sum` .. `rt_b_f32_vec_scale` (5 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart13() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_f32_vec_sum",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_f32v", alSym("w")},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
								248,
							},
							88,
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_err_not_f32v", alSym("w")},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
							},
							[]any{alSym("acc"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("n"), 1}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("has_avx"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("n"), 32768},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("ch"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("n"), 2}, -16}},
										[]any{
											alSym("c0"),
											alSym("f64"),
											[]any{
												alSym("call"),
												"rt_w1d_f32_red_chunk",
												alSym("v"),
												alSym("v"),
												0,
												alSym("ch"),
												alSym("has_avx"),
												0,
											},
										},
										[]any{
											alSym("c1"),
											alSym("f64"),
											[]any{
												alSym("call"),
												"rt_w1d_f32_red_chunk",
												alSym("v"),
												alSym("v"),
												alSym("ch"),
												alSym("ch"),
												alSym("has_avx"),
												0,
											},
										},
										[]any{
											alSym("c2"),
											alSym("f64"),
											[]any{
												alSym("call"),
												"rt_w1d_f32_red_chunk",
												alSym("v"),
												alSym("v"),
												[]any{alSym("*"), alSym("ch"), 2},
												alSym("ch"),
												alSym("has_avx"),
												0,
											},
										},
										[]any{alSym("s3"), alSym("i64"), []any{alSym("*"), alSym("ch"), 3}},
										[]any{
											alSym("c3"),
											alSym("f64"),
											[]any{
												alSym("call"),
												"rt_w1d_f32_red_chunk",
												alSym("v"),
												alSym("v"),
												alSym("s3"),
												[]any{alSym("-"), alSym("n"), alSym("s3")},
												alSym("has_avx"),
												0,
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{
											alSym("fadd"),
											[]any{alSym("fadd"), alSym("c0"), alSym("c1")},
											[]any{alSym("fadd"), alSym("c2"), alSym("c3")},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("acc"),
									[]any{
										alSym("call"),
										"rt_w1d_f32_red_chunk",
										alSym("v"),
										alSym("v"),
										0,
										alSym("n"),
										alSym("has_avx"),
										0,
									},
								},
							},
						},
						[]any{alSym("tailcall"), "rt_f64_box", alSym("acc")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_f32_add_lanes",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("pa"), alSym("i64")},
				[]any{alSym("pb"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("res"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
								0,
							},
							0,
						},
						[]any{
							alSym("tailcall"),
							"rt_w1x_f32_add_sse",
							alSym("dp"),
							alSym("pa"),
							alSym("pb"),
							alSym("n"),
							alSym("res"),
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1x_f32_add_avx",
						alSym("dp"),
						alSym("pa"),
						alSym("pb"),
						alSym("n"),
						alSym("res"),
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("tailcall"),
						"rt_w1x_f32_add_sse",
						alSym("dp"),
						alSym("pa"),
						alSym("pb"),
						alSym("n"),
						alSym("res"),
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
							[]any{alSym("x"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa")}},
							[]any{alSym("y"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb")}},
							[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("n"), 2}},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{
								alSym("store"),
								alSym("f32"),
								alSym("d"),
								0,
								[]any{
									alSym("f32-add"),
									[]any{alSym("load"), alSym("f32"), alSym("x"), 0},
									[]any{alSym("load"), alSym("f32"), alSym("y"), 0},
								},
							},
							[]any{
								alSym("store"),
								alSym("f32"),
								alSym("d"),
								4,
								[]any{
									alSym("f32-add"),
									[]any{alSym("load"), alSym("f32"), alSym("x"), 4},
									[]any{alSym("load"), alSym("f32"), alSym("y"), 4},
								},
							},
							[]any{
								alSym("store"),
								alSym("f32"),
								alSym("d"),
								8,
								[]any{
									alSym("f32-add"),
									[]any{alSym("load"), alSym("f32"), alSym("x"), 8},
									[]any{alSym("load"), alSym("f32"), alSym("y"), 8},
								},
							},
							[]any{
								alSym("store"),
								alSym("f32"),
								alSym("d"),
								12,
								[]any{
									alSym("f32-add"),
									[]any{alSym("load"), alSym("f32"), alSym("x"), 12},
									[]any{alSym("load"), alSym("f32"), alSym("y"), 12},
								},
							},
							[]any{alSym("set!"), alSym("d"), []any{alSym("ptr+"), alSym("d"), 16}},
							[]any{alSym("set!"), alSym("x"), []any{alSym("ptr+"), alSym("x"), 16}},
							[]any{alSym("set!"), alSym("y"), []any{alSym("ptr+"), alSym("y"), 16}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("and"), alSym("n"), 3}},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{
								alSym("store"),
								alSym("f32"),
								alSym("d"),
								0,
								[]any{
									alSym("f32-add"),
									[]any{alSym("load"), alSym("f32"), alSym("x"), 0},
									[]any{alSym("load"), alSym("f32"), alSym("y"), 0},
								},
							},
							[]any{alSym("set!"), alSym("d"), []any{alSym("ptr+"), alSym("d"), 4}},
							[]any{alSym("set!"), alSym("x"), []any{alSym("ptr+"), alSym("x"), 4}},
							[]any{alSym("set!"), alSym("y"), []any{alSym("ptr+"), alSym("y"), 4}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_f32_vec_add_slow",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("na"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("a")}},
							3,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						alSym("na"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("b")}},
							3,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_f32add_len"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("na"), 1}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("totb"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("na"), 2}}, 7},
								-8,
							},
						},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("pp"),
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 88},
					},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("na")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("na"), 0},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_f32_add_lanes",
						[]any{alSym("+"), alSym("p"), 16},
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("a")}, 11},
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("b")}, 11},
						alSym("na"),
						[]any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f32_vec_add",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, -5},
								248,
							},
							88,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f32v_val", alSym("wa")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, -5},
								248,
							},
							88,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f32v_val", alSym("wb")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("na"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("!="),
								alSym("na"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 3},
							},
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						},
						[]any{alSym("tailcall"), "rt_w1d_f32_vec_add_slow", alSym("a"), alSym("b")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("totb"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("na"), 2}}, 7},
									-8,
								},
							},
							[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
							[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u<"), alSym("nxt"), alSym("cur")},
								[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
							},
							[]any{alSym("tailcall"), "rt_w1d_f32_vec_add_slow", alSym("a"), alSym("b")},
						},
						[]any{alSym("hp-set"), alSym("nxt")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("pp"),
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 88},
							},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("na")},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("na"), 0},
								[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_f32_add_lanes",
							[]any{alSym("+"), alSym("cur"), 16},
							[]any{alSym("+"), alSym("wa"), 11},
							[]any{alSym("+"), alSym("wb"), 11},
							alSym("na"),
							[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_f32_scale_lanes",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("pv"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("sc64"), alSym("f64")},
				[]any{alSym("res"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
								0,
							},
							0,
						},
						[]any{
							alSym("tailcall"),
							"rt_w1x_f32_scale_sse",
							alSym("dp"),
							alSym("pv"),
							alSym("n"),
							alSym("sc64"),
							alSym("res"),
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1x_f32_scale_avx",
						alSym("dp"),
						alSym("pv"),
						alSym("n"),
						alSym("sc64"),
						alSym("res"),
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("tailcall"),
						"rt_w1x_f32_scale_sse",
						alSym("dp"),
						alSym("pv"),
						alSym("n"),
						alSym("sc64"),
						alSym("res"),
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
							[]any{alSym("x"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pv")}},
							[]any{alSym("sc"), alSym("f32"), []any{alSym("f64->f32"), alSym("sc64")}},
							[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("n"), 2}},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{
								alSym("store"),
								alSym("f32"),
								alSym("d"),
								0,
								[]any{alSym("f32-mul"), []any{alSym("load"), alSym("f32"), alSym("x"), 0}, alSym("sc")},
							},
							[]any{
								alSym("store"),
								alSym("f32"),
								alSym("d"),
								4,
								[]any{alSym("f32-mul"), []any{alSym("load"), alSym("f32"), alSym("x"), 4}, alSym("sc")},
							},
							[]any{
								alSym("store"),
								alSym("f32"),
								alSym("d"),
								8,
								[]any{alSym("f32-mul"), []any{alSym("load"), alSym("f32"), alSym("x"), 8}, alSym("sc")},
							},
							[]any{
								alSym("store"),
								alSym("f32"),
								alSym("d"),
								12,
								[]any{alSym("f32-mul"), []any{alSym("load"), alSym("f32"), alSym("x"), 12}, alSym("sc")},
							},
							[]any{alSym("set!"), alSym("d"), []any{alSym("ptr+"), alSym("d"), 16}},
							[]any{alSym("set!"), alSym("x"), []any{alSym("ptr+"), alSym("x"), 16}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("and"), alSym("n"), 3}},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{
								alSym("store"),
								alSym("f32"),
								alSym("d"),
								0,
								[]any{alSym("f32-mul"), []any{alSym("load"), alSym("f32"), alSym("x"), 0}, alSym("sc")},
							},
							[]any{alSym("set!"), alSym("d"), []any{alSym("ptr+"), alSym("d"), 4}},
							[]any{alSym("set!"), alSym("x"), []any{alSym("ptr+"), alSym("x"), 4}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_f32_vec_scale_slow",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sc"),
						alSym("f32"),
						[]any{alSym("bits->f32"), []any{alSym("call"), "rt_w1d_val_to_f32_bits", alSym("s")}},
					},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("v")}},
							3,
						},
					},
					[]any{
						alSym("totb"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 2}}, 7},
							-8,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("n"), 1}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("pp"),
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 88},
					},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_f32_scale_lanes",
						[]any{alSym("+"), alSym("p"), 16},
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("v")}, 11},
						alSym("n"),
						[]any{alSym("f32->f64"), alSym("sc")},
						[]any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f32_vec_scale",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, -5},
								248,
							},
							88,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f32v_val", alSym("wv")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, -5},
								248,
							},
							216,
						},
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					},
					[]any{alSym("tailcall"), "rt_w1d_f32_vec_scale_slow", alSym("v"), alSym("s")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, 3},
						},
						[]any{
							alSym("totb"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 2}}, 7},
								-8,
							},
						},
						[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u<"), alSym("nxt"), alSym("cur")},
							[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
						},
						[]any{alSym("tailcall"), "rt_w1d_f32_vec_scale_slow", alSym("v"), alSym("s")},
					},
					[]any{alSym("hp-set"), alSym("nxt")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
							[]any{
								alSym("sc64"),
								alSym("f64"),
								[]any{
									alSym("f32->f64"),
									[]any{
										alSym("f64->f32"),
										[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("ws")}, 3},
									},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("pp"),
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 88},
						},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("n"), 0},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_f32_scale_lanes",
							[]any{alSym("+"), alSym("cur"), 16},
							[]any{alSym("+"), alSym("wv"), 11},
							alSym("n"),
							alSym("sc64"),
							[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}},
						},
					},
				},
			},
		},
	}
}

// Part 14 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_b_f32_vec_dot` .. `rt_b_i32_vec_from_list` (6 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart14() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_f32_vec_dot",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}},
									0,
								},
								248,
							},
							88,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_f32v", alSym("wa")},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 5}},
									0,
								},
								248,
							},
							88,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_f32v", alSym("wb")},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("na"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}},
								8,
							},
						},
						[]any{
							alSym("nb"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 5}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("na"), alSym("nb")},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("na"), 1}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("has_avx"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
									0,
								},
							},
							[]any{alSym("acc"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("na"), 32768},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("ch"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("na"), 2}, -16}},
									[]any{
										alSym("c0"),
										alSym("f64"),
										[]any{
											alSym("call"),
											"rt_w1d_f32_red_chunk",
											alSym("a"),
											alSym("b"),
											0,
											alSym("ch"),
											alSym("has_avx"),
											1,
										},
									},
									[]any{
										alSym("c1"),
										alSym("f64"),
										[]any{
											alSym("call"),
											"rt_w1d_f32_red_chunk",
											alSym("a"),
											alSym("b"),
											alSym("ch"),
											alSym("ch"),
											alSym("has_avx"),
											1,
										},
									},
									[]any{
										alSym("c2"),
										alSym("f64"),
										[]any{
											alSym("call"),
											"rt_w1d_f32_red_chunk",
											alSym("a"),
											alSym("b"),
											[]any{alSym("*"), alSym("ch"), 2},
											alSym("ch"),
											alSym("has_avx"),
											1,
										},
									},
									[]any{alSym("s3"), alSym("i64"), []any{alSym("*"), alSym("ch"), 3}},
									[]any{
										alSym("c3"),
										alSym("f64"),
										[]any{
											alSym("call"),
											"rt_w1d_f32_red_chunk",
											alSym("a"),
											alSym("b"),
											alSym("s3"),
											[]any{alSym("-"), alSym("na"), alSym("s3")},
											alSym("has_avx"),
											1,
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("acc"),
									[]any{
										alSym("fadd"),
										[]any{alSym("fadd"), alSym("c0"), alSym("c1")},
										[]any{alSym("fadd"), alSym("c2"), alSym("c3")},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{
									alSym("call"),
									"rt_w1d_f32_red_chunk",
									alSym("a"),
									alSym("b"),
									0,
									alSym("na"),
									alSym("has_avx"),
									1,
								},
							},
						},
						[]any{alSym("tailcall"), "rt_f64_box", alSym("acc")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i32_vecp",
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
					alSym("ret"),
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
							184,
						},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i32_vec_len",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("vp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("vp"), 0}, 248},
							184,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("w")},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("fix-word"),
							[]any{alSym("shl"), []any{alSym("load"), alSym("i64"), alSym("vp"), 8}, 3},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_i32_vec_make_slow",
			[]any{[]any{alSym("n"), alSym("i64")}, []any{alSym("init"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("n"), 1}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("u32"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("call"), "rt_w1d_val_to_i32", alSym("init")}, 4294967295},
					},
					[]any{
						alSym("totb"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 2}}, 7},
							-8,
						},
					},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					[]any{alSym("nw"), alSym("i64"), []any{alSym("shr"), alSym("n"), 1}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("pp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 184},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("n"), 1}, 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("pp"),
						[]any{alSym("+"), 16, []any{alSym("shl"), alSym("nw"), 3}},
						alSym("u32"),
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1x_fill64",
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
					alSym("nw"),
					[]any{alSym("or"), alSym("u32"), []any{alSym("shl"), alSym("u32"), 32}},
					[]any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i32_vec_make",
			[]any{[]any{alSym("n_v"), alSym("val")}, []any{alSym("init"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("n_v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 0},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("wn"), 3}}},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("n"), 134217724},
						[]any{alSym("tailcall"), "rt_w1d_err_vsz_val", 134217724},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("init")}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("tailcall"),
								"rt_w1d_i32_vec_make_slow",
								alSym("n"),
								[]any{alSym("i64->val"), alSym("wi")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("wi"), 7}, 6},
								[]any{alSym("tailcall"), "rt_w1d_err_i32_rng_val"},
								[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("iv"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("iv"), -2147483648},
									[]any{alSym(">"), alSym("iv"), 2147483647},
								},
								[]any{alSym("tailcall"), "rt_w1d_err_i32_rng_val"},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("totb"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 2}}, 7},
											-8,
										},
									},
									[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
									[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
									[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u<"), alSym("nxt"), alSym("cur")},
										[]any{alSym("u>"), alSym("nxt"), alSym("lim")},
									},
									[]any{
										alSym("tailcall"),
										"rt_w1d_i32_vec_make_slow",
										alSym("n"),
										[]any{alSym("i64->val"), alSym("wi")},
									},
								},
								[]any{alSym("hp-set"), alSym("nxt")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
										[]any{alSym("u32"), alSym("i64"), []any{alSym("and"), alSym("iv"), 4294967295}},
										[]any{
											alSym("w64"),
											alSym("i64"),
											[]any{alSym("or"), alSym("u32"), []any{alSym("shl"), alSym("u32"), 32}},
										},
										[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}}},
										[]any{alSym("nw"), alSym("i64"), []any{alSym("shr"), alSym("n"), 1}},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("pp"),
										0,
										[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 184},
									},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("n"), 1}, 0},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("dp"),
											[]any{alSym("shl"), alSym("nw"), 3},
											alSym("u32"),
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("nw"), 24},
										[]any{
											alSym("tailcall"),
											"rt_w1x_fill64",
											alSym("dp"),
											alSym("nw"),
											alSym("w64"),
											[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}},
										},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("q"), alSym("i64"), alSym("nw")}},
										[]any{
											alSym("while"),
											[]any{alSym(">="), alSym("q"), 4},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("w64")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("w64")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 16, alSym("w64")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 24, alSym("w64")},
											[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 32}},
											[]any{alSym("set!"), alSym("q"), []any{alSym("-"), alSym("q"), 4}},
										},
										[]any{
											alSym("while"),
											[]any{alSym(">"), alSym("q"), 0},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("w64")},
											[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 8}},
											[]any{alSym("set!"), alSym("q"), []any{alSym("-"), alSym("q"), 1}},
										},
									},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i32_vec_from_list",
			[]any{[]any{alSym("lst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cur"), alSym("val"), alSym("lst")}, []any{alSym("n"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
					},
					[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 134217724},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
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
					alSym("if"),
					[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur")}, 7},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("totb"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("*"), alSym("n"), 4}}, 7},
								-8,
							},
						},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
						[]any{alSym("c2"), alSym("val"), alSym("lst")},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("pp"),
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 184},
					},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c2")}, 1}},
								},
								[]any{alSym("el"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 8}},
								[]any{alSym("tl"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 16}},
								[]any{
									alSym("iv"),
									alSym("i32"),
									[]any{alSym("trunc"), alSym("i32"), []any{alSym("call"), "rt_w1d_val_to_i32", alSym("el")}},
								},
							},
							[]any{
								alSym("storex"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("p")},
								alSym("i"),
								4,
								16,
								alSym("iv"),
							},
							[]any{alSym("set!"), alSym("c2"), alSym("tl")},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
				},
			},
		},
	}
}

// Part 15 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_b_i32_vec_ref` .. `rt_fbip_i32_vec_set` (4 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart15() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_i32_vec_ref",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("idx"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("w")}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("ov"), -5}, 248},
							184,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("w")},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ov"), 3}},
								[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("i"), alSym("n")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("i"), 0},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("i"), alSym("n")},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
								},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("fix-word"),
									[]any{
										alSym("shl"),
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("ov"), alSym("i"), 4, 11},
										},
										3,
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
			"rt_w1d_i32_vec_set_slow",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("i"), alSym("i64")},
				[]any{alSym("iv"), alSym("i32")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
							8,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), []any{alSym("shr"), alSym("n"), 6}, 1},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("totb"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 2}}, 7},
								-8,
							},
						},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 8}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ov"), 8}},
						[]any{alSym("-"), alSym("totb"), 8},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("p")},
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 184},
					},
					[]any{
						alSym("storex"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), alSym("p")},
						alSym("i"),
						4,
						16,
						alSym("iv"),
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i32_vec_set",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
								248,
							},
							184,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("w")},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
								},
								[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("i"), alSym("n")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("i"), 0},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("i"), alSym("n")},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("val_v")}}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 0},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("wv"), 7}, 6},
										[]any{alSym("tailcall"), "rt_w1d_err_i32_rng_val"},
										[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("iv"), alSym("i64"), []any{alSym("sar"), alSym("wv"), 3}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{alSym("sext"), alSym("i64"), []any{alSym("trunc"), alSym("i32"), alSym("iv")}},
											alSym("iv"),
										},
										[]any{alSym("tailcall"), "rt_w1d_err_i32_rng_val"},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("totb"),
													alSym("i64"),
													[]any{
														alSym("and"),
														[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 2}}, 7},
														-8,
													},
												},
												[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
												[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
												[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("u>="), alSym("nxt"), alSym("cur")},
													[]any{alSym("u<="), alSym("nxt"), alSym("lim")},
												},
												[]any{
													alSym("progn"),
													[]any{alSym("hp-set"), alSym("nxt")},
													[]any{
														alSym("memcpy"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 8}},
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ov"), 8}},
														[]any{alSym("-"), alSym("totb"), 8},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("cur")},
														0,
														[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 184},
													},
													[]any{
														alSym("storex"),
														alSym("i32"),
														[]any{alSym("i64->ptr"), alSym("cur")},
														alSym("i"),
														4,
														16,
														[]any{alSym("trunc"), alSym("i32"), alSym("iv")},
													},
													[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
												},
											},
										},
									},
									[]any{
										alSym("tailcall"),
										"rt_w1d_i32_vec_set_slow",
										alSym("v"),
										alSym("i"),
										[]any{alSym("trunc"), alSym("i32"), alSym("iv")},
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
			"rt_fbip_i32_vec_set",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_b_i32_vec_set", alSym("v"), alSym("idx"), alSym("val_v")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
								248,
							},
							184,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("w")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("ab"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
							[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
							[]any{
								alSym("lo"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("ns"), alSym("ab")}, alSym("ab"), alSym("ns")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("u<"), alSym("ov"), alSym("lo")},
									[]any{alSym("u>="), alSym("ov"), alSym("ne")},
								},
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("ab"), 0},
									[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
									[]any{
										alSym("and"),
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 3},
									},
									[]any{alSym("u<"), alSym("ov"), []any{alSym("tc-load"), alSym("old-start")}},
									[]any{alSym("u>="), alSym("ov"), []any{alSym("tc-load"), alSym("old-bump")}},
								},
							},
							[]any{alSym("tailcall"), "rt_b_i32_vec_set", alSym("v"), alSym("idx"), alSym("val_v")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("n"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
									},
									[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("i"), alSym("n")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("i"), 0},
											[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("u>="), alSym("i"), alSym("n")},
											[]any{alSym("tailcall"), "rt_prim_oob_val"},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("val_v")}}},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 0},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("wv"), 7}, 6},
											[]any{alSym("tailcall"), "rt_w1d_err_i32_rng_val"},
											[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
										},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("iv"), alSym("i64"), []any{alSym("sar"), alSym("wv"), 3}}},
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{alSym("sext"), alSym("i64"), []any{alSym("trunc"), alSym("i32"), alSym("iv")}},
												alSym("iv"),
											},
											[]any{alSym("tailcall"), "rt_w1d_err_i32_rng_val"},
										},
										[]any{
											alSym("storex"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), alSym("ov")},
											alSym("i"),
											4,
											16,
											[]any{alSym("trunc"), alSym("i32"), alSym("iv")},
										},
										[]any{alSym("ret"), alSym("v")},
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

// Part 16 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_w1d_i32_sum_lanes` .. `rt_b_i32_vec_add` (4 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart16() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_i32_sum_lanes",
			[]any{[]any{alSym("p"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
								0,
							},
							0,
						},
						[]any{alSym("tailcall"), "rt_w1x_i32_sum_avx", alSym("p"), alSym("n")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("c"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
							[]any{alSym("i"), alSym("i64"), 0},
							[]any{alSym("n4"), alSym("i64"), []any{alSym("and"), alSym("n"), -4}},
							[]any{alSym("s"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("n4")},
							[]any{
								alSym("set!"),
								alSym("s"),
								[]any{
									alSym("+"),
									alSym("s"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("c"), alSym("i"), 4, 0},
											},
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("c"), alSym("i"), 4, 4},
											},
										},
										[]any{
											alSym("+"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("c"), alSym("i"), 4, 8},
											},
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("c"), alSym("i"), 4, 12},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 4}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("n")},
							[]any{
								alSym("set!"),
								alSym("s"),
								[]any{
									alSym("+"),
									alSym("s"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i32"), alSym("c"), alSym("i"), 4, 0},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("ret"), alSym("s")},
					},
				},
				[]any{alSym("aarch64"), []any{alSym("tailcall"), "rt_w1x_i32_sum_avx", alSym("p"), alSym("n")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("c"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
							[]any{alSym("i"), alSym("i64"), 0},
							[]any{alSym("n4"), alSym("i64"), []any{alSym("and"), alSym("n"), -4}},
							[]any{alSym("s"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("n4")},
							[]any{
								alSym("set!"),
								alSym("s"),
								[]any{
									alSym("+"),
									alSym("s"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("c"), alSym("i"), 4, 0},
											},
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("c"), alSym("i"), 4, 4},
											},
										},
										[]any{
											alSym("+"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("c"), alSym("i"), 4, 8},
											},
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("c"), alSym("i"), 4, 12},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 4}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("n")},
							[]any{
								alSym("set!"),
								alSym("s"),
								[]any{
									alSym("+"),
									alSym("s"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i32"), alSym("c"), alSym("i"), 4, 0},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("ret"), alSym("s")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i32_vec_sum",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_i32v", alSym("w")},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
								248,
							},
							184,
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_err_not_i32v", alSym("w")},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("n"), 1}},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_i64_to_val",
							[]any{
								alSym("call"),
								"rt_w1d_i32_sum_lanes",
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("v")}, 11},
								alSym("n"),
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_i32_add_lanes",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("pa"), alSym("i64")},
				[]any{alSym("pb"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("res"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
								0,
							},
							0,
						},
						[]any{
							alSym("tailcall"),
							"rt_w1x_i32_add_sse",
							alSym("dp"),
							alSym("pa"),
							alSym("pb"),
							alSym("n"),
							alSym("res"),
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1x_i32_add_avx",
						alSym("dp"),
						alSym("pa"),
						alSym("pb"),
						alSym("n"),
						alSym("res"),
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("tailcall"),
						"rt_w1x_i32_add_sse",
						alSym("dp"),
						alSym("pa"),
						alSym("pb"),
						alSym("n"),
						alSym("res"),
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
							[]any{alSym("x"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa")}},
							[]any{alSym("y"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb")}},
							[]any{alSym("i"), alSym("i64"), 0},
							[]any{alSym("n2"), alSym("i64"), []any{alSym("and"), alSym("n"), -2}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("n2")},
							[]any{
								alSym("storex"),
								alSym("i32"),
								alSym("d"),
								alSym("i"),
								4,
								0,
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("+"),
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("x"), alSym("i"), 4, 0},
										},
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("y"), alSym("i"), 4, 0},
										},
									},
								},
							},
							[]any{
								alSym("storex"),
								alSym("i32"),
								alSym("d"),
								alSym("i"),
								4,
								4,
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("+"),
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("x"), alSym("i"), 4, 4},
										},
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("y"), alSym("i"), 4, 4},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 2}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("i"), alSym("n")},
							[]any{
								alSym("storex"),
								alSym("i32"),
								alSym("d"),
								alSym("i"),
								4,
								0,
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("+"),
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("x"), alSym("i"), 4, 0},
										},
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("y"), alSym("i"), 4, 0},
										},
									},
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
			"rt_w1d_i32_vec_add_slow",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("na"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("a")}},
							3,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						alSym("na"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("b")}},
							3,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_i32add_len"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("na"), 1}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("totb"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("na"), 2}}, 7},
								-8,
							},
						},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("pp"),
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 184},
					},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("na")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("na"), 0},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_i32_add_lanes",
						[]any{alSym("+"), alSym("p"), 16},
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("a")}, 11},
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("b")}, 11},
						alSym("na"),
						[]any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i32_vec_add",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, -5},
								248,
							},
							184,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("wa")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, -5},
								248,
							},
							184,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("wb")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("na"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("!="),
								alSym("na"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 3},
							},
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						},
						[]any{alSym("tailcall"), "rt_w1d_i32_vec_add_slow", alSym("a"), alSym("b")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("totb"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("na"), 2}}, 7},
									-8,
								},
							},
							[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
							[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u<"), alSym("nxt"), alSym("cur")},
								[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
							},
							[]any{alSym("tailcall"), "rt_w1d_i32_vec_add_slow", alSym("a"), alSym("b")},
						},
						[]any{alSym("hp-set"), alSym("nxt")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("pp"),
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 184},
							},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("na")},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("na"), 0},
								[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_i32_add_lanes",
							[]any{alSym("+"), alSym("cur"), 16},
							[]any{alSym("+"), alSym("wa"), 11},
							[]any{alSym("+"), alSym("wb"), 11},
							alSym("na"),
							[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}},
						},
					},
				},
			},
		},
	}
}

// Part 17 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_w1d_i32_dot_lanes` .. `rt_b_i32_vec_dot` (2 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart17() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_i32_dot_lanes",
			[]any{
				[]any{alSym("pa"), alSym("i64")},
				[]any{alSym("pb"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("x"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa")}},
					[]any{alSym("y"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb")}},
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("n8"), alSym("i64"), []any{alSym("and"), alSym("n"), -8}},
					[]any{alSym("sh"), alSym("i64"), 0},
					[]any{alSym("sl"), alSym("i64"), 0},
					[]any{alSym("rsum"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n8")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("q"), alSym("i64"), 0},
							[]any{
								alSym("p"),
								alSym("i64"),
								[]any{
									alSym("*"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i32"), alSym("x"), alSym("i"), 4, 0},
									},
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i32"), alSym("y"), alSym("i"), 4, 0},
									},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("q"),
							[]any{alSym("+"), alSym("q"), []any{alSym("sar"), alSym("p"), 3}},
						},
						[]any{
							alSym("set!"),
							alSym("rsum"),
							[]any{alSym("+"), alSym("rsum"), []any{alSym("and"), alSym("p"), 7}},
						},
						[]any{
							alSym("set!"),
							alSym("p"),
							[]any{
								alSym("*"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("x"), alSym("i"), 4, 4},
								},
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("y"), alSym("i"), 4, 4},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("q"),
							[]any{alSym("+"), alSym("q"), []any{alSym("sar"), alSym("p"), 3}},
						},
						[]any{
							alSym("set!"),
							alSym("rsum"),
							[]any{alSym("+"), alSym("rsum"), []any{alSym("and"), alSym("p"), 7}},
						},
						[]any{
							alSym("set!"),
							alSym("p"),
							[]any{
								alSym("*"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("x"), alSym("i"), 4, 8},
								},
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("y"), alSym("i"), 4, 8},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("q"),
							[]any{alSym("+"), alSym("q"), []any{alSym("sar"), alSym("p"), 3}},
						},
						[]any{
							alSym("set!"),
							alSym("rsum"),
							[]any{alSym("+"), alSym("rsum"), []any{alSym("and"), alSym("p"), 7}},
						},
						[]any{
							alSym("set!"),
							alSym("p"),
							[]any{
								alSym("*"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("x"), alSym("i"), 4, 12},
								},
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("y"), alSym("i"), 4, 12},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("q"),
							[]any{alSym("+"), alSym("q"), []any{alSym("sar"), alSym("p"), 3}},
						},
						[]any{
							alSym("set!"),
							alSym("rsum"),
							[]any{alSym("+"), alSym("rsum"), []any{alSym("and"), alSym("p"), 7}},
						},
						[]any{
							alSym("set!"),
							alSym("p"),
							[]any{
								alSym("*"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("x"), alSym("i"), 4, 16},
								},
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("y"), alSym("i"), 4, 16},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("q"),
							[]any{alSym("+"), alSym("q"), []any{alSym("sar"), alSym("p"), 3}},
						},
						[]any{
							alSym("set!"),
							alSym("rsum"),
							[]any{alSym("+"), alSym("rsum"), []any{alSym("and"), alSym("p"), 7}},
						},
						[]any{
							alSym("set!"),
							alSym("p"),
							[]any{
								alSym("*"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("x"), alSym("i"), 4, 20},
								},
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("y"), alSym("i"), 4, 20},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("q"),
							[]any{alSym("+"), alSym("q"), []any{alSym("sar"), alSym("p"), 3}},
						},
						[]any{
							alSym("set!"),
							alSym("rsum"),
							[]any{alSym("+"), alSym("rsum"), []any{alSym("and"), alSym("p"), 7}},
						},
						[]any{
							alSym("set!"),
							alSym("p"),
							[]any{
								alSym("*"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("x"), alSym("i"), 4, 24},
								},
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("y"), alSym("i"), 4, 24},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("q"),
							[]any{alSym("+"), alSym("q"), []any{alSym("sar"), alSym("p"), 3}},
						},
						[]any{
							alSym("set!"),
							alSym("rsum"),
							[]any{alSym("+"), alSym("rsum"), []any{alSym("and"), alSym("p"), 7}},
						},
						[]any{
							alSym("set!"),
							alSym("p"),
							[]any{
								alSym("*"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("x"), alSym("i"), 4, 28},
								},
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("y"), alSym("i"), 4, 28},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("q"),
							[]any{alSym("+"), alSym("q"), []any{alSym("sar"), alSym("p"), 3}},
						},
						[]any{
							alSym("set!"),
							alSym("rsum"),
							[]any{alSym("+"), alSym("rsum"), []any{alSym("and"), alSym("p"), 7}},
						},
						[]any{
							alSym("set!"),
							alSym("sh"),
							[]any{alSym("+"), alSym("sh"), []any{alSym("sar"), alSym("q"), 29}},
						},
						[]any{
							alSym("set!"),
							alSym("sl"),
							[]any{
								alSym("+"),
								alSym("sl"),
								[]any{alSym("shl"), []any{alSym("and"), alSym("q"), 536870911}, 3},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("qt"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("p"),
									alSym("i64"),
									[]any{
										alSym("*"),
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("x"), alSym("i"), 4, 0},
										},
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("y"), alSym("i"), 4, 0},
										},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("qt"),
								[]any{alSym("+"), alSym("qt"), []any{alSym("sar"), alSym("p"), 3}},
							},
							[]any{
								alSym("set!"),
								alSym("rsum"),
								[]any{alSym("+"), alSym("rsum"), []any{alSym("and"), alSym("p"), 7}},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("set!"),
						alSym("sh"),
						[]any{alSym("+"), alSym("sh"), []any{alSym("sar"), alSym("qt"), 29}},
					},
					[]any{
						alSym("set!"),
						alSym("sl"),
						[]any{
							alSym("+"),
							alSym("sl"),
							[]any{
								alSym("+"),
								[]any{alSym("shl"), []any{alSym("and"), alSym("qt"), 536870911}, 3},
								alSym("rsum"),
							},
						},
					},
				},
				[]any{alSym("ret"), alSym("sh"), alSym("sl")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i32_vec_dot",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}},
									0,
								},
								248,
							},
							184,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_i32v", alSym("wa")},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 5}},
									0,
								},
								248,
							},
							184,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_i32v", alSym("wb")},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("na"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}},
								8,
							},
						},
						[]any{
							alSym("nb"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 5}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("na"), alSym("nb")},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("na"), 1}},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("sh"), alSym("i64")}, []any{alSym("sl"), alSym("i64")}},
						[]any{
							alSym("call"),
							"rt_w1d_i32_dot_lanes",
							[]any{alSym("+"), []any{alSym("val->i64"), alSym("a")}, 11},
							[]any{alSym("+"), []any{alSym("val->i64"), alSym("b")}, 11},
							alSym("na"),
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("lo"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("shl"), alSym("sh"), 32}, alSym("sl")},
								},
								[]any{
									alSym("hi"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("sar"), alSym("sh"), 32},
										[]any{alSym("if"), []any{alSym("u<"), alSym("lo"), alSym("sl")}, 1, 0},
									},
								},
							},
							[]any{alSym("tailcall"), "rt_w1d_i128_to_val", alSym("lo"), alSym("hi")},
						},
					},
				},
			},
		},
	}
}

// Part 18 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_b_u8_vecp` .. `rt_b_u8_vec_ref` (6 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart18() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_u8_vecp",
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
					alSym("ret"),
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
							248,
						},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_u8_vec_len",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("vp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("vp"), 0}, 248},
							248,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("fix-word"),
							[]any{alSym("shl"), []any{alSym("load"), alSym("i64"), alSym("vp"), 8}, 3},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_u8_vec_make_slow",
			[]any{[]any{alSym("n"), alSym("i64")}, []any{alSym("init"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("call-void"),
					"rt_w1d_sb_charge",
					[]any{alSym("+"), []any{alSym("shr"), alSym("n"), 3}, 1},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("bv"),
						alSym("i8"),
						[]any{alSym("trunc"), alSym("i8"), []any{alSym("call"), "rt_w1d_val_to_u8", alSym("init")}},
					},
					[]any{
						alSym("totb"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("n")}, 7}, -8},
					},
					[]any{
						alSym("ap"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("n"), 256},
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							},
							1,
							0,
						},
					},
					[]any{
						alSym("p0"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_alloc",
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("ap"), 0},
								[]any{alSym("+"), alSym("totb"), 40},
								alSym("totb"),
							},
						},
					},
					[]any{
						alSym("r32"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("ap"), 0},
								[]any{alSym("=="), []any{alSym("and"), alSym("p0"), 7}, 0},
							},
							[]any{alSym("and"), []any{alSym("+"), alSym("p0"), 16}, 31},
							0,
						},
					},
					[]any{
						alSym("pad"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("r32"), 0},
							0,
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("r32"), 24},
								40,
								[]any{alSym("-"), 32, alSym("r32")},
							},
						},
					},
					[]any{
						alSym("tail"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("!="), alSym("ap"), 0}, []any{alSym("-"), 40, alSym("pad")}, 0},
					},
					[]any{alSym("p"), alSym("i64"), []any{alSym("+"), alSym("p0"), alSym("pad")}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("pad"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("fp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p0")}}},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("fp"),
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("pad"), 8}, 248},
						},
						[]any{alSym("store"), alSym("i64"), alSym("fp"), 8, 0},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("pp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 248},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("tail"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("tp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("totb")}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("tp"),
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("tail"), 8}, 248},
						},
						[]any{alSym("store"), alSym("i64"), alSym("tp"), 8, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("n"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("w64"),
								alSym("i64"),
								[]any{alSym("*"), []any{alSym("zext"), alSym("i64"), alSym("bv")}, 72340172838076673},
							},
							[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}}},
							[]any{alSym("nw"), alSym("i64"), []any{alSym("shr"), alSym("n"), 3}},
							[]any{alSym("rem"), alSym("i64"), []any{alSym("and"), alSym("n"), 7}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("rem"), 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("dp"),
								[]any{alSym("shl"), alSym("nw"), 3},
								[]any{
									alSym("and"),
									alSym("w64"),
									[]any{alSym("-"), []any{alSym("shl"), 1, []any{alSym("shl"), alSym("rem"), 3}}, 1},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("nw"), 24},
							[]any{
								alSym("tailcall"),
								"rt_w1x_fill64",
								alSym("dp"),
								alSym("nw"),
								alSym("w64"),
								[]any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}},
							},
						},
						[]any{alSym("memset"), alSym("dp"), alSym("bv"), alSym("n")},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_u8_vec_make",
			[]any{[]any{alSym("n_v"), alSym("val")}, []any{alSym("init"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("n_v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 0},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("wn"), 3}}},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("n"), 268435456},
						[]any{alSym("tailcall"), "rt_w1d_err_vsz_val", 268435456},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("init")}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("tailcall"),
								"rt_w1d_u8_vec_make_slow",
								alSym("n"),
								[]any{alSym("i64->val"), alSym("wi")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("wi"), 7}, 6},
								[]any{alSym("tailcall"), "rt_w1d_err_u8_rng_val"},
								[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("bv"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}}},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("bv"), 255},
								[]any{alSym("tailcall"), "rt_w1d_err_u8_rng_val"},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("totb"),
										alSym("i64"),
										[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("n")}, 7}, -8},
									},
									[]any{alSym("cur0"), alSym("i64"), []any{alSym("hp-get")}},
									[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
									[]any{
										alSym("r32"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym(">="), alSym("n"), 256},
												[]any{alSym("=="), []any{alSym("and"), alSym("cur0"), 7}, 0},
											},
											[]any{alSym("and"), []any{alSym("+"), alSym("cur0"), 16}, 31},
											0,
										},
									},
									[]any{
										alSym("pad"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("r32"), 0},
											0,
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("r32"), 24},
												40,
												[]any{alSym("-"), 32, alSym("r32")},
											},
										},
									},
									[]any{alSym("cur"), alSym("i64"), []any{alSym("+"), alSym("cur0"), alSym("pad")}},
									[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u<"), alSym("cur"), alSym("cur0")},
										[]any{alSym("u<"), alSym("nxt"), alSym("cur")},
										[]any{alSym("u>"), alSym("nxt"), alSym("lim")},
									},
									[]any{
										alSym("tailcall"),
										"rt_w1d_u8_vec_make_slow",
										alSym("n"),
										[]any{alSym("i64->val"), alSym("wi")},
									},
								},
								[]any{alSym("hp-set"), alSym("nxt")},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("pad"), 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("fp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur0")}}},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("fp"),
											0,
											[]any{alSym("or"), []any{alSym("shl"), alSym("pad"), 8}, 248},
										},
										[]any{alSym("store"), alSym("i64"), alSym("fp"), 8, 0},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("pp"),
										0,
										[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 248},
									},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("n"), 0},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("w64"), alSym("i64"), []any{alSym("*"), alSym("bv"), 72340172838076673}},
												[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}}},
												[]any{alSym("nw"), alSym("i64"), []any{alSym("shr"), alSym("n"), 3}},
												[]any{alSym("rem"), alSym("i64"), []any{alSym("and"), alSym("n"), 7}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("rem"), 0},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("dp"),
													[]any{alSym("shl"), alSym("nw"), 3},
													[]any{
														alSym("and"),
														alSym("w64"),
														[]any{alSym("-"), []any{alSym("shl"), 1, []any{alSym("shl"), alSym("rem"), 3}}, 1},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">="), alSym("nw"), 24},
												[]any{
													alSym("tailcall"),
													"rt_w1x_fill64",
													alSym("dp"),
													alSym("nw"),
													alSym("w64"),
													[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}},
												},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("q"), alSym("i64"), alSym("nw")}},
												[]any{
													alSym("while"),
													[]any{alSym(">="), alSym("q"), 4},
													[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("w64")},
													[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("w64")},
													[]any{alSym("store"), alSym("i64"), alSym("dp"), 16, alSym("w64")},
													[]any{alSym("store"), alSym("i64"), alSym("dp"), 24, alSym("w64")},
													[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 32}},
													[]any{alSym("set!"), alSym("q"), []any{alSym("-"), alSym("q"), 4}},
												},
												[]any{
													alSym("while"),
													[]any{alSym(">"), alSym("q"), 0},
													[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("w64")},
													[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 8}},
													[]any{alSym("set!"), alSym("q"), []any{alSym("-"), alSym("q"), 1}},
												},
											},
										},
									},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_u8_vec_from_list",
			[]any{[]any{alSym("lst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cur"), alSym("val"), alSym("lst")}, []any{alSym("n"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
					},
					[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 268435456},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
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
					alSym("if"),
					[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur")}, 7},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("totb"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("n")}, 7}, -8},
						},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
						[]any{alSym("c2"), alSym("val"), alSym("lst")},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("pp"),
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 248},
					},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c2")}, 1}},
								},
								[]any{alSym("el"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 8}},
								[]any{alSym("tl"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 16}},
								[]any{
									alSym("bv"),
									alSym("i8"),
									[]any{alSym("trunc"), alSym("i8"), []any{alSym("call"), "rt_w1d_val_to_u8", alSym("el")}},
								},
							},
							[]any{
								alSym("storex"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("p")},
								alSym("i"),
								1,
								16,
								alSym("bv"),
							},
							[]any{alSym("set!"), alSym("c2"), alSym("tl")},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_u8_vec_ref",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("idx"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("w")}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("ov"), -5}, 248},
							248,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ov"), 3}},
								[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("i"), alSym("n")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("i"), 0},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("i"), alSym("n")},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
								},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("fix-word"),
									[]any{
										alSym("shl"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i8"), alSym("ov"), alSym("i"), 1, 11},
										},
										3,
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

// Part 19 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_w1d_u8_vec_set_slow` .. `rt_fbip_u8_vec_copy_str` (6 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart19() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_u8_vec_set_slow",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("i"), alSym("i64")},
				[]any{alSym("bv"), alSym("i8")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
							8,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), []any{alSym("shr"), alSym("n"), 6}, 1},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("totb"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("n")}, 7}, -8},
						},
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 8}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ov"), 8}},
						[]any{alSym("-"), alSym("totb"), 8},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("p")},
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 248},
					},
					[]any{
						alSym("storex"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), alSym("p")},
						alSym("i"),
						1,
						16,
						alSym("bv"),
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_u8_vec_set",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
								248,
							},
							248,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
								},
								[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("i"), alSym("n")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("i"), 0},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("i"), alSym("n")},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("val_v")}}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 0},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("wv"), 7}, 6},
										[]any{alSym("tailcall"), "rt_w1d_err_u8_rng_val"},
										[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("bv"), alSym("i64"), []any{alSym("sar"), alSym("wv"), 3}}},
									[]any{
										alSym("if"),
										[]any{alSym("u>"), alSym("bv"), 255},
										[]any{alSym("tailcall"), "rt_w1d_err_u8_rng_val"},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("totb"),
													alSym("i64"),
													[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("n")}, 7}, -8},
												},
												[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
												[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
												[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("u>="), alSym("nxt"), alSym("cur")},
													[]any{alSym("u<="), alSym("nxt"), alSym("lim")},
												},
												[]any{
													alSym("progn"),
													[]any{alSym("hp-set"), alSym("nxt")},
													[]any{
														alSym("memcpy"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 8}},
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ov"), 8}},
														[]any{alSym("-"), alSym("totb"), 8},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("cur")},
														0,
														[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 248},
													},
													[]any{
														alSym("storex"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("cur")},
														alSym("i"),
														1,
														16,
														[]any{alSym("trunc"), alSym("i8"), alSym("bv")},
													},
													[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
												},
											},
										},
									},
									[]any{
										alSym("tailcall"),
										"rt_w1d_u8_vec_set_slow",
										alSym("v"),
										alSym("i"),
										[]any{alSym("trunc"), alSym("i8"), alSym("bv")},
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
			"rt_fbip_u8_vec_set",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_b_u8_vec_set", alSym("v"), alSym("idx"), alSym("val_v")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
								248,
							},
							248,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("ab"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
							[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
							[]any{
								alSym("lo"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("ns"), alSym("ab")}, alSym("ab"), alSym("ns")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("u<"), alSym("ov"), alSym("lo")},
									[]any{alSym("u>="), alSym("ov"), alSym("ne")},
								},
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("ab"), 0},
									[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
									[]any{
										alSym("and"),
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 3},
									},
									[]any{alSym("u<"), alSym("ov"), []any{alSym("tc-load"), alSym("old-start")}},
									[]any{alSym("u>="), alSym("ov"), []any{alSym("tc-load"), alSym("old-bump")}},
								},
							},
							[]any{alSym("tailcall"), "rt_b_u8_vec_set", alSym("v"), alSym("idx"), alSym("val_v")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("n"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
									},
									[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("i"), alSym("n")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("i"), 0},
											[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("u>="), alSym("i"), alSym("n")},
											[]any{alSym("tailcall"), "rt_prim_oob_val"},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("val_v")}}},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 0},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("wv"), 7}, 6},
											[]any{alSym("tailcall"), "rt_w1d_err_u8_rng_val"},
											[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
										},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("bv"), alSym("i64"), []any{alSym("sar"), alSym("wv"), 3}}},
										[]any{
											alSym("if"),
											[]any{alSym("u>"), alSym("bv"), 255},
											[]any{alSym("tailcall"), "rt_w1d_err_u8_rng_val"},
										},
										[]any{
											alSym("storex"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("ov")},
											alSym("i"),
											1,
											16,
											[]any{alSym("trunc"), alSym("i8"), alSym("bv")},
										},
										[]any{alSym("ret"), alSym("v")},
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
			"rt_w1d_u8_copy_str_alloc",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("i"), alSym("i64")},
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("len"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("v")}},
							3,
						},
					},
					[]any{
						alSym("total"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), alSym("len"), 23}, -8},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), 1, []any{alSym("shr"), alSym("total"), 6}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("obj"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("total")}},
						[]any{alSym("src"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 8}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("src"), 8}},
						[]any{alSym("-"), alSym("total"), 8},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("obj")},
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("total"), 8}, 248},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("obj"), 16}, alSym("i")}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("s")}, 14}},
						alSym("n"),
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("obj"), 5}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_u8_copy_str",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("affine"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("vw"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("off")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("vw"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vw")}, -5},
								248,
							},
							248,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("vw")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
					[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wo"), 7}, 0},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{
							alSym("len"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vw")}, 3},
						},
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("i"), alSym("len")},
							[]any{alSym("u>"), alSym("n"), []any{alSym("-"), alSym("len"), alSym("i")}},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("n"), 0},
						[]any{alSym("ret"), []any{alSym("i64->val"), alSym("vw")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("affine"), 0},
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_u8_copy_str_alloc",
							[]any{alSym("i64->val"), alSym("vw")},
							alSym("i"),
							[]any{alSym("i64->val"), alSym("ws")},
							alSym("n"),
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("vw"), 5}},
							[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("ab"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
							[]any{
								alSym("lo"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("ns"), alSym("ab")}, alSym("ab"), alSym("ns")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("u<"), alSym("obj"), alSym("lo")},
									[]any{alSym("u>="), alSym("obj"), []any{alSym("tc-load"), alSym("nursery-end")}},
								},
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("ab"), 0},
									[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
									[]any{
										alSym("and"),
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 3},
									},
									[]any{alSym("u<"), alSym("obj"), []any{alSym("tc-load"), alSym("old-start")}},
									[]any{alSym("u>="), alSym("obj"), []any{alSym("tc-load"), alSym("old-bump")}},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_u8_copy_str_alloc",
								[]any{alSym("i64->val"), alSym("vw")},
								alSym("i"),
								[]any{alSym("i64->val"), alSym("ws")},
								alSym("n"),
							},
						},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("x86-64"),
							[]any{
								alSym("if"),
								[]any{alSym("u<="), alSym("n"), 64},
								[]any{
									alSym("tailcall"),
									"rt_w1f_u8_copy_short",
									[]any{alSym("i64->val"), alSym("vw")},
									[]any{alSym("+"), []any{alSym("+"), alSym("vw"), 11}, alSym("i")},
									[]any{alSym("+"), alSym("ws"), 14},
									alSym("n"),
								},
							},
						},
						[]any{alSym("portable"), []any{alSym("progn")}},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("vw"), 11}, alSym("i")}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 14}},
						alSym("n"),
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), alSym("vw")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_u8_vec_copy_str",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_w1d_u8_copy_str", alSym("v"), alSym("off"), alSym("s"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_u8_vec_copy_str",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_w1d_u8_copy_str", alSym("v"), alSym("off"), alSym("s"), 1},
		},
	}
}

// Part 20 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
// `rt_w1d_u8_sum_lanes` .. `rt_w1d_u8_vec_find_full` (4 routines), verbatim in template order.
// local
func xaAirRtW1dPvecPart20() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_u8_sum_lanes",
			[]any{[]any{alSym("p"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("c"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					[]any{
						alSym("m0f"),
						alSym("i64"),
						[]any{alSym("or"), 71777214294589695, []any{alSym("and"), alSym("n"), 0}},
					},
					[]any{alSym("nq"), alSym("i64"), []any{alSym("shr"), alSym("n"), 5}},
					[]any{alSym("tot"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("nq"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("blk"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("u<"), alSym("nq"), 64}, alSym("nq"), 64},
							},
							[]any{alSym("ln0"), alSym("i64"), 0},
							[]any{alSym("ln1"), alSym("i64"), 0},
						},
						[]any{alSym("set!"), alSym("nq"), []any{alSym("-"), alSym("nq"), alSym("blk")}},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("blk"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("c"), 0}}},
								[]any{
									alSym("set!"),
									alSym("ln0"),
									[]any{
										alSym("+"),
										alSym("ln0"),
										[]any{
											alSym("+"),
											[]any{alSym("and"), alSym("w"), alSym("m0f")},
											[]any{alSym("and"), []any{alSym("shr"), alSym("w"), 8}, alSym("m0f")},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("c"), 8}}},
								[]any{
									alSym("set!"),
									alSym("ln0"),
									[]any{
										alSym("+"),
										alSym("ln0"),
										[]any{
											alSym("+"),
											[]any{alSym("and"), alSym("w"), alSym("m0f")},
											[]any{alSym("and"), []any{alSym("shr"), alSym("w"), 8}, alSym("m0f")},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("c"), 16}}},
								[]any{
									alSym("set!"),
									alSym("ln1"),
									[]any{
										alSym("+"),
										alSym("ln1"),
										[]any{
											alSym("+"),
											[]any{alSym("and"), alSym("w"), alSym("m0f")},
											[]any{alSym("and"), []any{alSym("shr"), alSym("w"), 8}, alSym("m0f")},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("c"), 24}}},
								[]any{
									alSym("set!"),
									alSym("ln1"),
									[]any{
										alSym("+"),
										alSym("ln1"),
										[]any{
											alSym("+"),
											[]any{alSym("and"), alSym("w"), alSym("m0f")},
											[]any{alSym("and"), []any{alSym("shr"), alSym("w"), 8}, alSym("m0f")},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("c"), []any{alSym("ptr+"), alSym("c"), 32}},
							[]any{alSym("set!"), alSym("blk"), []any{alSym("-"), alSym("blk"), 1}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("a0"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("and"), alSym("ln0"), 281470681808895},
										[]any{alSym("and"), []any{alSym("shr"), alSym("ln0"), 16}, 281470681808895},
									},
								},
								[]any{
									alSym("a1"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("and"), alSym("ln1"), 281470681808895},
										[]any{alSym("and"), []any{alSym("shr"), alSym("ln1"), 16}, 281470681808895},
									},
								},
								[]any{alSym("aa"), alSym("i64"), []any{alSym("+"), alSym("a0"), alSym("a1")}},
							},
							[]any{
								alSym("set!"),
								alSym("tot"),
								[]any{
									alSym("+"),
									alSym("tot"),
									[]any{
										alSym("+"),
										[]any{alSym("and"), alSym("aa"), 4294967295},
										[]any{alSym("shr"), alSym("aa"), 32},
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("nw"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("n"), 3}, 3}},
						[]any{alSym("ln"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("nw"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("c"), 0}}},
							[]any{
								alSym("set!"),
								alSym("ln"),
								[]any{
									alSym("+"),
									alSym("ln"),
									[]any{
										alSym("+"),
										[]any{alSym("and"), alSym("w"), alSym("m0f")},
										[]any{alSym("and"), []any{alSym("shr"), alSym("w"), 8}, alSym("m0f")},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("c"), []any{alSym("ptr+"), alSym("c"), 8}},
						[]any{alSym("set!"), alSym("nw"), []any{alSym("-"), alSym("nw"), 1}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("l2"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("and"), alSym("ln"), 281470681808895},
									[]any{alSym("and"), []any{alSym("shr"), alSym("ln"), 16}, 281470681808895},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("tot"),
							[]any{
								alSym("+"),
								alSym("tot"),
								[]any{
									alSym("+"),
									[]any{alSym("and"), alSym("l2"), 4294967295},
									[]any{alSym("shr"), alSym("l2"), 32},
								},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("r"), alSym("i64"), []any{alSym("and"), alSym("n"), 7}}},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("r"), 0},
						[]any{
							alSym("set!"),
							alSym("tot"),
							[]any{
								alSym("+"),
								alSym("tot"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("c"), 0}},
							},
						},
						[]any{alSym("set!"), alSym("c"), []any{alSym("ptr+"), alSym("c"), 1}},
						[]any{alSym("set!"), alSym("r"), []any{alSym("-"), alSym("r"), 1}},
					},
				},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("tot"), 3}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_u8_vec_sum_sb",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("v")}},
							3,
						},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_sb_charge",
					[]any{alSym("+"), []any{alSym("shr"), alSym("n"), 3}, 1},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_u8_sum_lanes",
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("v")}, 11},
					alSym("n"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_u8_vec_sum",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
								248,
							},
							248,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("w")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("tailcall"), "rt_w1d_u8_vec_sum_sb", alSym("v")},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_u8_sum_lanes",
					[]any{alSym("+"), alSym("w"), 11},
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 3},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_u8_vec_find",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("bv"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("bv")}},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
						[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 0},
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					},
					[]any{alSym("tailcall"), "rt_w1d_u8_vec_find_full", alSym("v"), alSym("bv"), alSym("start")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}},
						[]any{alSym("target"), alSym("i64"), []any{alSym("sar"), alSym("wb"), 3}},
						[]any{alSym("si"), alSym("i64"), []any{alSym("sar"), alSym("ws"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
									248,
								},
								248,
							},
							[]any{alSym("u>"), alSym("target"), 255},
						},
						[]any{alSym("tailcall"), "rt_w1d_u8_vec_find_full", alSym("v"), alSym("bv"), alSym("start")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("si"), 0},
								[]any{alSym(">"), alSym("si"), alSym("n")},
							},
							[]any{alSym("tailcall"), "rt_w1d_u8_vec_find_full", alSym("v"), alSym("bv"), alSym("start")},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_find_byte_words",
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ov"), 16}},
							alSym("si"),
							alSym("n"),
							alSym("target"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_u8_vec_find_full",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("bv"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_u8v", alSym("w")},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
								248,
							},
							248,
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_err_not_u8v", alSym("w")},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("target"), alSym("i64"), []any{alSym("call"), "rt_w1d_val_to_u8", alSym("bv")}},
							[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 0},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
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
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
										8,
									},
								},
								[]any{alSym("si"), alSym("i64"), []any{alSym("sar"), alSym("ws"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("si"), 0},
									[]any{alSym(">"), alSym("si"), alSym("n")},
								},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{
									alSym("call-void"),
									"rt_w1d_sb_charge",
									[]any{alSym("+"), []any{alSym("shr"), []any{alSym("-"), alSym("n"), alSym("si")}, 3}, 1},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("idx"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_w1d_find_byte_raw",
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}, 16},
											alSym("n"),
											alSym("si"),
											alSym("target"),
										},
									},
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("idx"), 3}}},
							},
						},
					},
				},
			},
		},
	}
}

// Branchless 8-way bitmask+ctz range-filter & scatter-add/histogram kernels over packed vectors (pure, portable).
// local
func xaAirRtW1dPvecFilter() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_i32_filter_write",
			[]any{
				[]any{alSym("vp"), alSym("ptr")},
				[]any{alSym("dst"), alSym("ptr")},
				[]any{alSym("lo"), alSym("i64")},
				[]any{alSym("hi"), alSym("i64")},
				[]any{alSym("min_v"), alSym("i64")},
				[]any{alSym("span"), alSym("i64")},
				[]any{alSym("k_lim"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
								0,
							},
							0,
						},
						[]any{
							alSym("tailcall"),
							"rt_w1x_i32_filter_write_avx",
							alSym("vp"),
							alSym("dst"),
							alSym("lo"),
							alSym("hi"),
							alSym("min_v"),
							[]any{alSym("+"), alSym("min_v"), alSym("span")},
							alSym("k_lim"),
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("i"), alSym("i64"), alSym("lo")},
					[]any{alSym("lim4"), alSym("i64"), []any{alSym("-"), alSym("hi"), 3}},
					[]any{alSym("k"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("lim4")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("m0"),
								alSym("i64"),
								[]any{
									alSym("select"),
									[]any{
										alSym("u<="),
										[]any{
											alSym("-"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("i"), 4, 0},
											},
											alSym("min_v"),
										},
										alSym("span"),
									},
									1,
									0,
								},
							},
							[]any{
								alSym("m1"),
								alSym("i64"),
								[]any{
									alSym("select"),
									[]any{
										alSym("u<="),
										[]any{
											alSym("-"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("i"), 4, 4},
											},
											alSym("min_v"),
										},
										alSym("span"),
									},
									1,
									0,
								},
							},
							[]any{
								alSym("m2"),
								alSym("i64"),
								[]any{
									alSym("select"),
									[]any{
										alSym("u<="),
										[]any{
											alSym("-"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("i"), 4, 8},
											},
											alSym("min_v"),
										},
										alSym("span"),
									},
									1,
									0,
								},
							},
							[]any{
								alSym("m3"),
								alSym("i64"),
								[]any{
									alSym("select"),
									[]any{
										alSym("u<="),
										[]any{
											alSym("-"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("i"), 4, 12},
											},
											alSym("min_v"),
										},
										alSym("span"),
									},
									1,
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<="), []any{alSym("+"), alSym("k"), 4}, alSym("k_lim")},
							[]any{
								alSym("progn"),
								[]any{
									alSym("storex"),
									alSym("i32"),
									alSym("dst"),
									alSym("k"),
									4,
									0,
									[]any{alSym("trunc"), alSym("i32"), alSym("i")},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), alSym("m0")}},
								[]any{
									alSym("storex"),
									alSym("i32"),
									alSym("dst"),
									alSym("k"),
									4,
									0,
									[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("i"), 1}},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), alSym("m1")}},
								[]any{
									alSym("storex"),
									alSym("i32"),
									alSym("dst"),
									alSym("k"),
									4,
									0,
									[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("i"), 2}},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), alSym("m2")}},
								[]any{
									alSym("storex"),
									alSym("i32"),
									alSym("dst"),
									alSym("k"),
									4,
									0,
									[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("i"), 3}},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), alSym("m3")}},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("m0"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("storex"),
											alSym("i32"),
											alSym("dst"),
											alSym("k"),
											4,
											0,
											[]any{alSym("trunc"), alSym("i32"), alSym("i")},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("m1"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("storex"),
											alSym("i32"),
											alSym("dst"),
											alSym("k"),
											4,
											0,
											[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("i"), 1}},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("m2"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("storex"),
											alSym("i32"),
											alSym("dst"),
											alSym("k"),
											4,
											0,
											[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("i"), 2}},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("m3"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("storex"),
											alSym("i32"),
											alSym("dst"),
											alSym("k"),
											4,
											0,
											[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("i"), 3}},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 4}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("hi")},
					[]any{
						alSym("if"),
						[]any{
							alSym("u<="),
							[]any{
								alSym("-"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("i"), 4, 0},
								},
								alSym("min_v"),
							},
							alSym("span"),
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("storex"),
								alSym("i32"),
								alSym("dst"),
								alSym("k"),
								4,
								0,
								[]any{alSym("trunc"), alSym("i32"), alSym("i")},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), alSym("k")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_i32_filter_count",
			[]any{
				[]any{alSym("vp"), alSym("ptr")},
				[]any{alSym("lo"), alSym("i64")},
				[]any{alSym("hi"), alSym("i64")},
				[]any{alSym("min_v"), alSym("i64")},
				[]any{alSym("span"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
								0,
							},
							0,
						},
						[]any{
							alSym("tailcall"),
							"rt_w1x_i32_filter_count_avx",
							alSym("vp"),
							alSym("lo"),
							alSym("hi"),
							alSym("min_v"),
							[]any{alSym("+"), alSym("min_v"), alSym("span")},
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("i"), alSym("i64"), alSym("lo")},
					[]any{alSym("lim8"), alSym("i64"), []any{alSym("-"), alSym("hi"), 7}},
					[]any{alSym("k"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("lim8")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("c0"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("select"),
										[]any{
											alSym("u<="),
											[]any{
												alSym("-"),
												[]any{
													alSym("sext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("i"), 4, 0},
												},
												alSym("min_v"),
											},
											alSym("span"),
										},
										1,
										0,
									},
									[]any{
										alSym("select"),
										[]any{
											alSym("u<="),
											[]any{
												alSym("-"),
												[]any{
													alSym("sext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("i"), 4, 4},
												},
												alSym("min_v"),
											},
											alSym("span"),
										},
										1,
										0,
									},
								},
							},
							[]any{
								alSym("c1"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("select"),
										[]any{
											alSym("u<="),
											[]any{
												alSym("-"),
												[]any{
													alSym("sext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("i"), 4, 8},
												},
												alSym("min_v"),
											},
											alSym("span"),
										},
										1,
										0,
									},
									[]any{
										alSym("select"),
										[]any{
											alSym("u<="),
											[]any{
												alSym("-"),
												[]any{
													alSym("sext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("i"), 4, 12},
												},
												alSym("min_v"),
											},
											alSym("span"),
										},
										1,
										0,
									},
								},
							},
							[]any{
								alSym("c2"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("select"),
										[]any{
											alSym("u<="),
											[]any{
												alSym("-"),
												[]any{
													alSym("sext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("i"), 4, 16},
												},
												alSym("min_v"),
											},
											alSym("span"),
										},
										1,
										0,
									},
									[]any{
										alSym("select"),
										[]any{
											alSym("u<="),
											[]any{
												alSym("-"),
												[]any{
													alSym("sext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("i"), 4, 20},
												},
												alSym("min_v"),
											},
											alSym("span"),
										},
										1,
										0,
									},
								},
							},
							[]any{
								alSym("c3"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("select"),
										[]any{
											alSym("u<="),
											[]any{
												alSym("-"),
												[]any{
													alSym("sext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("i"), 4, 24},
												},
												alSym("min_v"),
											},
											alSym("span"),
										},
										1,
										0,
									},
									[]any{
										alSym("select"),
										[]any{
											alSym("u<="),
											[]any{
												alSym("-"),
												[]any{
													alSym("sext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("i"), 4, 28},
												},
												alSym("min_v"),
											},
											alSym("span"),
										},
										1,
										0,
									},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("k"),
							[]any{
								alSym("+"),
								alSym("k"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), alSym("c0"), alSym("c1")},
									[]any{alSym("+"), alSym("c2"), alSym("c3")},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("hi")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("d0"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("i"), 4, 0},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("k"),
							[]any{
								alSym("+"),
								alSym("k"),
								[]any{
									alSym("select"),
									[]any{alSym("u<="), []any{alSym("-"), alSym("d0"), alSym("min_v")}, alSym("span")},
									1,
									0,
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), alSym("k")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i32_vec_filter_range",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("lo_v"), alSym("val")},
				[]any{alSym("hi_v"), alSym("val")},
				[]any{alSym("min_val"), alSym("val")},
				[]any{alSym("max_val"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("wv")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, -5},
							248,
						},
						184,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("wv")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("wlo"), alSym("i64"), []any{alSym("val->i64"), alSym("lo_v")}},
						[]any{alSym("whi"), alSym("i64"), []any{alSym("val->i64"), alSym("hi_v")}},
						[]any{alSym("wmn"), alSym("i64"), []any{alSym("val->i64"), alSym("min_val")}},
						[]any{alSym("wmx"), alSym("i64"), []any{alSym("val->i64"), alSym("max_val")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wlo"), 7}, 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("whi"), 7}, 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("wmn"), 7}, 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("wmx"), 7}, 0},
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, 3},
							},
							[]any{alSym("lo"), alSym("i64"), []any{alSym("sar"), alSym("wlo"), 3}},
							[]any{alSym("hi"), alSym("i64"), []any{alSym("sar"), alSym("whi"), 3}},
							[]any{alSym("mn"), alSym("i64"), []any{alSym("sar"), alSym("wmn"), 3}},
							[]any{alSym("mx"), alSym("i64"), []any{alSym("sar"), alSym("wmx"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("lo"), 0},
								[]any{alSym("<"), alSym("hi"), alSym("lo")},
								[]any{alSym(">"), alSym("hi"), alSym("n")},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("mn"), -2147483648},
								[]any{alSym(">"), alSym("mn"), 2147483647},
								[]any{alSym("<"), alSym("mx"), -2147483648},
								[]any{alSym(">"), alSym("mx"), 2147483647},
							},
							[]any{alSym("tailcall"), "rt_w1d_err_i32_rng_val"},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("cnt"), alSym("i64"), []any{alSym("-"), alSym("hi"), alSym("lo")}}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{
									alSym("call-void"),
									"rt_w1d_sb_charge",
									[]any{alSym("+"), 1, []any{alSym("shr"), alSym("cnt"), 5}},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("cnt"), 0},
									[]any{alSym(">"), alSym("mn"), alSym("mx")},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("p0"), alSym("i64"), []any{alSym("call"), "rt_alloc", 16}},
										[]any{alSym("pp0"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p0")}},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("pp0"),
										0,
										[]any{alSym("or"), []any{alSym("shl"), 16, 8}, 184},
									},
									[]any{alSym("store"), alSym("i64"), alSym("pp0"), 8, 0},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p0"), 5}}},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("span"), alSym("i64"), []any{alSym("-"), alSym("mx"), alSym("mn")}}},
								[]any{
									alSym("if"),
									[]any{alSym("<="), alSym("cnt"), 4096},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("sbuf"), alSym("ptr"), []any{alSym("alloca"), 16416}},
											[]any{alSym("sbuf_i"), alSym("i64"), []any{alSym("ptr->i64"), alSym("sbuf")}},
											[]any{
												alSym("k"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_w1d_i32_filter_write",
													[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("v")}, 11}},
													alSym("sbuf"),
													alSym("lo"),
													alSym("hi"),
													alSym("mn"),
													alSym("span"),
													4104,
												},
											},
											[]any{alSym("nb"), alSym("i64"), []any{alSym("shl"), alSym("k"), 2}},
											[]any{
												alSym("totb"),
												alSym("i64"),
												[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("nb")}, 7}, -8},
											},
											[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
											[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("pp"),
											0,
											[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 184},
										},
										[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("k")},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("nb"), 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), []any{alSym("-"), alSym("totb"), 8}}},
													0,
													0,
												},
												[]any{
													alSym("memcpy"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
													[]any{alSym("i64->ptr"), alSym("sbuf_i")},
													alSym("nb"),
												},
											},
										},
										[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("k"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_w1d_i32_filter_count",
													[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("v")}, 11}},
													alSym("lo"),
													alSym("hi"),
													alSym("mn"),
													alSym("span"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("k"), 0},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("p0"), alSym("i64"), []any{alSym("call"), "rt_alloc", 16}},
													[]any{alSym("pp0"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p0")}},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("pp0"),
													0,
													[]any{alSym("or"), []any{alSym("shl"), 16, 8}, 184},
												},
												[]any{alSym("store"), alSym("i64"), alSym("pp0"), 8, 0},
												[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p0"), 5}}},
											},
										},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("totb"),
													alSym("i64"),
													[]any{
														alSym("and"),
														[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("k"), 2}}, 7},
														-8,
													},
												},
												[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
												[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("pp"),
												0,
												[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 184},
											},
											[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("k")},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), []any{alSym("-"), alSym("totb"), 8}}},
												0,
												0,
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("_k2"),
														alSym("i64"),
														[]any{
															alSym("call"),
															"rt_w1d_i32_filter_write",
															[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("v")}, 11}},
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
															alSym("lo"),
															alSym("hi"),
															alSym("mn"),
															alSym("span"),
															alSym("k"),
														},
													},
												},
												[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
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
	}
}

// Selection-vector f64 filter, dense i32 histogram, and f64 scatter-add routines (pure, portable).
// local
func xaAirRtW1dPvecScatter() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_filter_sel",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("sel"), alSym("val")},
				[]any{alSym("op_v"), alSym("val")},
				[]any{alSym("lo_v"), alSym("val")},
				[]any{alSym("hi_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sel")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("op_v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, -5},
								248,
							},
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wv")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, -5},
								248,
							},
							184,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("ws")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wo"), 7}, 0},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let*"),
					[]any{[]any{alSym("op"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}}},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("op"), 0}, []any{alSym(">"), alSym("op"), 2}},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("lo"), alSym("f64"), []any{alSym("call"), "rt_w1d_val_to_f64", alSym("lo_v")}},
							[]any{alSym("hi"), alSym("f64"), []any{alSym("call"), "rt_w1d_val_to_f64", alSym("hi_v")}},
							[]any{
								alSym("vn"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("v")}},
									3,
								},
							},
							[]any{
								alSym("sn"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("sel")}},
									3,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{alSym("+"), 1, []any{alSym("shr"), alSym("sn"), 5}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sn"), 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("p0"), alSym("i64"), []any{alSym("call"), "rt_alloc", 16}},
									[]any{alSym("pp0"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p0")}},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("pp0"),
									0,
									[]any{alSym("or"), []any{alSym("shl"), 16, 8}, 184},
								},
								[]any{alSym("store"), alSym("i64"), alSym("pp0"), 8, 0},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p0"), 5}}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("sn"), 4096},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("sbuf"), alSym("ptr"), []any{alSym("alloca"), 16388}},
									[]any{alSym("sbuf_i"), alSym("i64"), []any{alSym("ptr->i64"), alSym("sbuf")}},
									[]any{
										alSym("vp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("v")}, 11}},
									},
									[]any{
										alSym("sp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("sel")}, 11}},
									},
									[]any{alSym("j"), alSym("i64"), 0},
									[]any{alSym("lim4"), alSym("i64"), []any{alSym("-"), alSym("sn"), 3}},
									[]any{alSym("k"), alSym("i64"), 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("op"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("j"), alSym("lim4")},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("r0"),
														alSym("i64"),
														[]any{
															alSym("sext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i32"), alSym("sp"), alSym("j"), 4, 0},
														},
													},
													[]any{
														alSym("r1"),
														alSym("i64"),
														[]any{
															alSym("sext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i32"), alSym("sp"), alSym("j"), 4, 4},
														},
													},
													[]any{
														alSym("r2"),
														alSym("i64"),
														[]any{
															alSym("sext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i32"), alSym("sp"), alSym("j"), 4, 8},
														},
													},
													[]any{
														alSym("r3"),
														alSym("i64"),
														[]any{
															alSym("sext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i32"), alSym("sp"), alSym("j"), 4, 12},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("or"),
														[]any{alSym("u>="), alSym("r0"), alSym("vn")},
														[]any{alSym("u>="), alSym("r1"), alSym("vn")},
														[]any{alSym("u>="), alSym("r2"), alSym("vn")},
														[]any{alSym("u>="), alSym("r3"), alSym("vn")},
													},
													[]any{alSym("tailcall"), "rt_prim_oob_val"},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("x0"),
															alSym("f64"),
															[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("r0"), 8, 0},
														},
														[]any{
															alSym("x1"),
															alSym("f64"),
															[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("r1"), 8, 0},
														},
														[]any{
															alSym("x2"),
															alSym("f64"),
															[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("r2"), 8, 0},
														},
														[]any{
															alSym("x3"),
															alSym("f64"),
															[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("r3"), 8, 0},
														},
													},
													[]any{
														alSym("storex"),
														alSym("i32"),
														alSym("sbuf"),
														alSym("k"),
														4,
														0,
														[]any{alSym("trunc"), alSym("i32"), alSym("r0")},
													},
													[]any{
														alSym("set!"),
														alSym("k"),
														[]any{
															alSym("+"),
															alSym("k"),
															[]any{
																alSym("and"),
																[]any{alSym("select"), []any{alSym("f>="), alSym("x0"), alSym("lo")}, 1, 0},
																[]any{alSym("select"), []any{alSym("f<="), alSym("x0"), alSym("hi")}, 1, 0},
															},
														},
													},
													[]any{
														alSym("storex"),
														alSym("i32"),
														alSym("sbuf"),
														alSym("k"),
														4,
														0,
														[]any{alSym("trunc"), alSym("i32"), alSym("r1")},
													},
													[]any{
														alSym("set!"),
														alSym("k"),
														[]any{
															alSym("+"),
															alSym("k"),
															[]any{
																alSym("and"),
																[]any{alSym("select"), []any{alSym("f>="), alSym("x1"), alSym("lo")}, 1, 0},
																[]any{alSym("select"), []any{alSym("f<="), alSym("x1"), alSym("hi")}, 1, 0},
															},
														},
													},
													[]any{
														alSym("storex"),
														alSym("i32"),
														alSym("sbuf"),
														alSym("k"),
														4,
														0,
														[]any{alSym("trunc"), alSym("i32"), alSym("r2")},
													},
													[]any{
														alSym("set!"),
														alSym("k"),
														[]any{
															alSym("+"),
															alSym("k"),
															[]any{
																alSym("and"),
																[]any{alSym("select"), []any{alSym("f>="), alSym("x2"), alSym("lo")}, 1, 0},
																[]any{alSym("select"), []any{alSym("f<="), alSym("x2"), alSym("hi")}, 1, 0},
															},
														},
													},
													[]any{
														alSym("storex"),
														alSym("i32"),
														alSym("sbuf"),
														alSym("k"),
														4,
														0,
														[]any{alSym("trunc"), alSym("i32"), alSym("r3")},
													},
													[]any{
														alSym("set!"),
														alSym("k"),
														[]any{
															alSym("+"),
															alSym("k"),
															[]any{
																alSym("and"),
																[]any{alSym("select"), []any{alSym("f>="), alSym("x3"), alSym("lo")}, 1, 0},
																[]any{alSym("select"), []any{alSym("f<="), alSym("x3"), alSym("hi")}, 1, 0},
															},
														},
													},
													[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 4}},
												},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("j"), alSym("sn")},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("r"),
														alSym("i64"),
														[]any{
															alSym("sext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i32"), alSym("sp"), alSym("j"), 4, 0},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("u>="), alSym("r"), alSym("vn")},
													[]any{alSym("tailcall"), "rt_prim_oob_val"},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("x"),
															alSym("f64"),
															[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("r"), 8, 0},
														},
													},
													[]any{
														alSym("storex"),
														alSym("i32"),
														alSym("sbuf"),
														alSym("k"),
														4,
														0,
														[]any{alSym("trunc"), alSym("i32"), alSym("r")},
													},
													[]any{
														alSym("set!"),
														alSym("k"),
														[]any{
															alSym("+"),
															alSym("k"),
															[]any{
																alSym("and"),
																[]any{alSym("select"), []any{alSym("f>="), alSym("x"), alSym("lo")}, 1, 0},
																[]any{alSym("select"), []any{alSym("f<="), alSym("x"), alSym("hi")}, 1, 0},
															},
														},
													},
													[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("op"), 1},
										[]any{
											alSym("progn"),
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("j"), alSym("lim4")},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("r0"),
															alSym("i64"),
															[]any{
																alSym("sext"),
																alSym("i64"),
																[]any{alSym("loadx"), alSym("i32"), alSym("sp"), alSym("j"), 4, 0},
															},
														},
														[]any{
															alSym("r1"),
															alSym("i64"),
															[]any{
																alSym("sext"),
																alSym("i64"),
																[]any{alSym("loadx"), alSym("i32"), alSym("sp"), alSym("j"), 4, 4},
															},
														},
														[]any{
															alSym("r2"),
															alSym("i64"),
															[]any{
																alSym("sext"),
																alSym("i64"),
																[]any{alSym("loadx"), alSym("i32"), alSym("sp"), alSym("j"), 4, 8},
															},
														},
														[]any{
															alSym("r3"),
															alSym("i64"),
															[]any{
																alSym("sext"),
																alSym("i64"),
																[]any{alSym("loadx"), alSym("i32"), alSym("sp"), alSym("j"), 4, 12},
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("or"),
															[]any{alSym("u>="), alSym("r0"), alSym("vn")},
															[]any{alSym("u>="), alSym("r1"), alSym("vn")},
															[]any{alSym("u>="), alSym("r2"), alSym("vn")},
															[]any{alSym("u>="), alSym("r3"), alSym("vn")},
														},
														[]any{alSym("tailcall"), "rt_prim_oob_val"},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("x0"),
																alSym("f64"),
																[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("r0"), 8, 0},
															},
															[]any{
																alSym("x1"),
																alSym("f64"),
																[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("r1"), 8, 0},
															},
															[]any{
																alSym("x2"),
																alSym("f64"),
																[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("r2"), 8, 0},
															},
															[]any{
																alSym("x3"),
																alSym("f64"),
																[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("r3"), 8, 0},
															},
														},
														[]any{
															alSym("storex"),
															alSym("i32"),
															alSym("sbuf"),
															alSym("k"),
															4,
															0,
															[]any{alSym("trunc"), alSym("i32"), alSym("r0")},
														},
														[]any{
															alSym("set!"),
															alSym("k"),
															[]any{
																alSym("+"),
																alSym("k"),
																[]any{alSym("select"), []any{alSym("f<"), alSym("x0"), alSym("hi")}, 1, 0},
															},
														},
														[]any{
															alSym("storex"),
															alSym("i32"),
															alSym("sbuf"),
															alSym("k"),
															4,
															0,
															[]any{alSym("trunc"), alSym("i32"), alSym("r1")},
														},
														[]any{
															alSym("set!"),
															alSym("k"),
															[]any{
																alSym("+"),
																alSym("k"),
																[]any{alSym("select"), []any{alSym("f<"), alSym("x1"), alSym("hi")}, 1, 0},
															},
														},
														[]any{
															alSym("storex"),
															alSym("i32"),
															alSym("sbuf"),
															alSym("k"),
															4,
															0,
															[]any{alSym("trunc"), alSym("i32"), alSym("r2")},
														},
														[]any{
															alSym("set!"),
															alSym("k"),
															[]any{
																alSym("+"),
																alSym("k"),
																[]any{alSym("select"), []any{alSym("f<"), alSym("x2"), alSym("hi")}, 1, 0},
															},
														},
														[]any{
															alSym("storex"),
															alSym("i32"),
															alSym("sbuf"),
															alSym("k"),
															4,
															0,
															[]any{alSym("trunc"), alSym("i32"), alSym("r3")},
														},
														[]any{
															alSym("set!"),
															alSym("k"),
															[]any{
																alSym("+"),
																alSym("k"),
																[]any{alSym("select"), []any{alSym("f<"), alSym("x3"), alSym("hi")}, 1, 0},
															},
														},
														[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 4}},
													},
												},
											},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("j"), alSym("sn")},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("r"),
															alSym("i64"),
															[]any{
																alSym("sext"),
																alSym("i64"),
																[]any{alSym("loadx"), alSym("i32"), alSym("sp"), alSym("j"), 4, 0},
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("u>="), alSym("r"), alSym("vn")},
														[]any{alSym("tailcall"), "rt_prim_oob_val"},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("x"),
																alSym("f64"),
																[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("r"), 8, 0},
															},
														},
														[]any{
															alSym("storex"),
															alSym("i32"),
															alSym("sbuf"),
															alSym("k"),
															4,
															0,
															[]any{alSym("trunc"), alSym("i32"), alSym("r")},
														},
														[]any{
															alSym("set!"),
															alSym("k"),
															[]any{
																alSym("+"),
																alSym("k"),
																[]any{alSym("select"), []any{alSym("f<"), alSym("x"), alSym("hi")}, 1, 0},
															},
														},
														[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
													},
												},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("j"), alSym("sn")},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("r"),
														alSym("i64"),
														[]any{
															alSym("sext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i32"), alSym("sp"), alSym("j"), 4, 0},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("u>="), alSym("r"), alSym("vn")},
													[]any{alSym("tailcall"), "rt_prim_oob_val"},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("x"),
															alSym("f64"),
															[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("r"), 8, 0},
														},
													},
													[]any{
														alSym("storex"),
														alSym("i32"),
														alSym("sbuf"),
														alSym("k"),
														4,
														0,
														[]any{alSym("trunc"), alSym("i32"), alSym("r")},
													},
													[]any{
														alSym("set!"),
														alSym("k"),
														[]any{
															alSym("+"),
															alSym("k"),
															[]any{alSym("select"), []any{alSym("f>"), alSym("x"), alSym("lo")}, 1, 0},
														},
													},
													[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
												},
											},
										},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("nb"), alSym("i64"), []any{alSym("shl"), alSym("k"), 2}},
										[]any{
											alSym("totb"),
											alSym("i64"),
											[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("nb")}, 7}, -8},
										},
										[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
										[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("pp"),
										0,
										[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 184},
									},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("k")},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("nb"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), []any{alSym("-"), alSym("totb"), 8}}},
												0,
												0,
											},
											[]any{
												alSym("memcpy"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
												[]any{alSym("i64->ptr"), alSym("sbuf_i")},
												alSym("nb"),
											},
										},
									},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("vp0"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("v")}, 11}},
								},
								[]any{
									alSym("sp0"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("sel")}, 11}},
								},
								[]any{alSym("j"), alSym("i64"), 0},
								[]any{alSym("k_tot"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("j"), alSym("sn")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("r"),
											alSym("i64"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("sp0"), alSym("j"), 4, 0},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("r"), alSym("vn")},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("x"),
												alSym("f64"),
												[]any{alSym("loadx"), alSym("f64"), alSym("vp0"), alSym("r"), 8, 0},
											},
										},
										[]any{
											alSym("set!"),
											alSym("k_tot"),
											[]any{
												alSym("+"),
												alSym("k_tot"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("op"), 0},
													[]any{
														alSym("and"),
														[]any{alSym("select"), []any{alSym("f>="), alSym("x"), alSym("lo")}, 1, 0},
														[]any{alSym("select"), []any{alSym("f<="), alSym("x"), alSym("hi")}, 1, 0},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("op"), 1},
														[]any{alSym("select"), []any{alSym("f<"), alSym("x"), alSym("hi")}, 1, 0},
														[]any{alSym("select"), []any{alSym("f>"), alSym("x"), alSym("lo")}, 1, 0},
													},
												},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("k_tot"), 0},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("p0"), alSym("i64"), []any{alSym("call"), "rt_alloc", 16}},
										[]any{alSym("pp0"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p0")}},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("pp0"),
										0,
										[]any{alSym("or"), []any{alSym("shl"), 16, 8}, 184},
									},
									[]any{alSym("store"), alSym("i64"), alSym("pp0"), 8, 0},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p0"), 5}}},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("totb"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("k_tot"), 2}}, 7},
											-8,
										},
									},
									[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
									[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
									[]any{
										alSym("vp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("v")}, 11}},
									},
									[]any{
										alSym("sp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("sel")}, 11}},
									},
									[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}}},
									[]any{alSym("k"), alSym("i64"), 0},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("pp"),
									0,
									[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 184},
								},
								[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("k_tot")},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), []any{alSym("-"), alSym("totb"), 8}}},
									0,
									0,
								},
								[]any{alSym("set!"), alSym("j"), 0},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), alSym("sn")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("r"),
												alSym("i64"),
												[]any{
													alSym("sext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i32"), alSym("sp"), alSym("j"), 4, 0},
												},
											},
											[]any{
												alSym("x"),
												alSym("f64"),
												[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("r"), 8, 0},
											},
										},
										[]any{
											alSym("storex"),
											alSym("i32"),
											alSym("dp"),
											alSym("k"),
											4,
											0,
											[]any{alSym("trunc"), alSym("i32"), alSym("r")},
										},
										[]any{
											alSym("set!"),
											alSym("k"),
											[]any{
												alSym("+"),
												alSym("k"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("op"), 0},
													[]any{
														alSym("and"),
														[]any{alSym("select"), []any{alSym("f>="), alSym("x"), alSym("lo")}, 1, 0},
														[]any{alSym("select"), []any{alSym("f<="), alSym("x"), alSym("hi")}, 1, 0},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("op"), 1},
														[]any{alSym("select"), []any{alSym("f<"), alSym("x"), alSym("hi")}, 1, 0},
														[]any{alSym("select"), []any{alSym("f>"), alSym("x"), alSym("lo")}, 1, 0},
													},
												},
											},
										},
										[]any{alSym("if"), []any{alSym("=="), alSym("k"), alSym("k_tot")}, []any{alSym("break")}},
									},
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
								},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
							},
						},
					},
				},
			},
		},
	}
}

// Dense i32 histogram and single-column f64 scatter-add routines (pure, portable).
// local
func xaAirRtW1dPvecHist() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_i32_vec_hist",
			[]any{
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("lo_v"), alSym("val")},
				[]any{alSym("hi_v"), alSym("val")},
				[]any{alSym("nb_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}},
					[]any{alSym("wlo"), alSym("i64"), []any{alSym("val->i64"), alSym("lo_v")}},
					[]any{alSym("whi"), alSym("i64"), []any{alSym("val->i64"), alSym("hi_v")}},
					[]any{alSym("wnb"), alSym("i64"), []any{alSym("val->i64"), alSym("nb_v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wi")}, -5},
								248,
							},
							184,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("wi")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wlo"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("whi"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("wnb"), 7}, 0},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wi")}, 3},
						},
						[]any{alSym("lo"), alSym("i64"), []any{alSym("sar"), alSym("wlo"), 3}},
						[]any{alSym("hi"), alSym("i64"), []any{alSym("sar"), alSym("whi"), 3}},
						[]any{alSym("nb"), alSym("i64"), []any{alSym("sar"), alSym("wnb"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("lo"), 0},
							[]any{alSym("<"), alSym("hi"), alSym("lo")},
							[]any{alSym(">"), alSym("hi"), alSym("n")},
							[]any{alSym("<"), alSym("nb"), 0},
							[]any{alSym(">"), alSym("nb"), 1048576},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{
								alSym("+"),
								[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("-"), alSym("hi"), alSym("lo")}, 5}},
								[]any{alSym("shr"), alSym("nb"), 3},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("nb"), 3}}},
							[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
							[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
							[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("pp"),
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 136},
						},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("nb")},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("nb"), 0},
							[]any{
								alSym("memset"),
								alSym("dp"),
								[]any{alSym("trunc"), alSym("i8"), 0},
								[]any{alSym("shl"), alSym("nb"), 3},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ip"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("idx")}, 11}},
								},
								[]any{alSym("i"), alSym("i64"), alSym("lo")},
								[]any{alSym("lim4"), alSym("i64"), []any{alSym("-"), alSym("hi"), 3}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("lim4")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("g0"),
											alSym("i64"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("ip"), alSym("i"), 4, 0},
											},
										},
										[]any{
											alSym("g1"),
											alSym("i64"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("ip"), alSym("i"), 4, 4},
											},
										},
										[]any{
											alSym("g2"),
											alSym("i64"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("ip"), alSym("i"), 4, 8},
											},
										},
										[]any{
											alSym("g3"),
											alSym("i64"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("ip"), alSym("i"), 4, 12},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("g0"), alSym("nb")},
										[]any{
											alSym("storex"),
											alSym("i64"),
											alSym("dp"),
											alSym("g0"),
											8,
											0,
											[]any{alSym("+"), []any{alSym("loadx"), alSym("i64"), alSym("dp"), alSym("g0"), 8, 0}, 1},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("g1"), alSym("nb")},
										[]any{
											alSym("storex"),
											alSym("i64"),
											alSym("dp"),
											alSym("g1"),
											8,
											0,
											[]any{alSym("+"), []any{alSym("loadx"), alSym("i64"), alSym("dp"), alSym("g1"), 8, 0}, 1},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("g2"), alSym("nb")},
										[]any{
											alSym("storex"),
											alSym("i64"),
											alSym("dp"),
											alSym("g2"),
											8,
											0,
											[]any{alSym("+"), []any{alSym("loadx"), alSym("i64"), alSym("dp"), alSym("g2"), 8, 0}, 1},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("g3"), alSym("nb")},
										[]any{
											alSym("storex"),
											alSym("i64"),
											alSym("dp"),
											alSym("g3"),
											8,
											0,
											[]any{alSym("+"), []any{alSym("loadx"), alSym("i64"), alSym("dp"), alSym("g3"), 8, 0}, 1},
										},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 4}},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("hi")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("g"),
											alSym("i64"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("ip"), alSym("i"), 4, 0},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("g"), alSym("nb")},
										[]any{
											alSym("storex"),
											alSym("i64"),
											alSym("dp"),
											alSym("g"),
											8,
											0,
											[]any{alSym("+"), []any{alSym("loadx"), alSym("i64"), alSym("dp"), alSym("g"), 8, 0}, 1},
										},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
							},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_scatter_add",
			[]any{
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("vals"), alSym("val")},
				[]any{alSym("lo_v"), alSym("val")},
				[]any{alSym("hi_v"), alSym("val")},
				[]any{alSym("nb_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}},
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("vals")}},
					[]any{alSym("wlo"), alSym("i64"), []any{alSym("val->i64"), alSym("lo_v")}},
					[]any{alSym("whi"), alSym("i64"), []any{alSym("val->i64"), alSym("hi_v")}},
					[]any{alSym("wnb"), alSym("i64"), []any{alSym("val->i64"), alSym("nb_v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wi")}, -5},
								248,
							},
							184,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("wi")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, -5},
								248,
							},
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wv")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wlo"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("whi"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("wnb"), 7}, 0},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ni"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wi")}, 3},
						},
						[]any{
							alSym("nv"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, 3},
						},
						[]any{alSym("lo"), alSym("i64"), []any{alSym("sar"), alSym("wlo"), 3}},
						[]any{alSym("hi"), alSym("i64"), []any{alSym("sar"), alSym("whi"), 3}},
						[]any{alSym("nb"), alSym("i64"), []any{alSym("sar"), alSym("wnb"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("lo"), 0},
							[]any{alSym("<"), alSym("hi"), alSym("lo")},
							[]any{alSym(">"), alSym("hi"), alSym("ni")},
							[]any{alSym(">"), alSym("hi"), alSym("nv")},
							[]any{alSym("<"), alSym("nb"), 0},
							[]any{alSym(">"), alSym("nb"), 1048576},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{
								alSym("+"),
								[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("-"), alSym("hi"), alSym("lo")}, 5}},
								[]any{alSym("shr"), alSym("nb"), 3},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("nb"), 3}}},
							[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
							[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
							[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("pp"),
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
						},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("nb")},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("nb"), 0},
							[]any{
								alSym("memset"),
								alSym("dp"),
								[]any{alSym("trunc"), alSym("i8"), 0},
								[]any{alSym("shl"), alSym("nb"), 3},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ip"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("idx")}, 11}},
								},
								[]any{
									alSym("vp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("vals")}, 11}},
								},
								[]any{alSym("i"), alSym("i64"), alSym("lo")},
								[]any{alSym("lim4"), alSym("i64"), []any{alSym("-"), alSym("hi"), 3}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("lim4")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("g0"),
											alSym("i64"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("ip"), alSym("i"), 4, 0},
											},
										},
										[]any{
											alSym("g1"),
											alSym("i64"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("ip"), alSym("i"), 4, 4},
											},
										},
										[]any{
											alSym("g2"),
											alSym("i64"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("ip"), alSym("i"), 4, 8},
											},
										},
										[]any{
											alSym("g3"),
											alSym("i64"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("ip"), alSym("i"), 4, 12},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("g0"), alSym("nb")},
										[]any{
											alSym("storex"),
											alSym("f64"),
											alSym("dp"),
											alSym("g0"),
											8,
											0,
											[]any{
												alSym("fadd"),
												[]any{alSym("loadx"), alSym("f64"), alSym("dp"), alSym("g0"), 8, 0},
												[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("i"), 8, 0},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("g1"), alSym("nb")},
										[]any{
											alSym("storex"),
											alSym("f64"),
											alSym("dp"),
											alSym("g1"),
											8,
											0,
											[]any{
												alSym("fadd"),
												[]any{alSym("loadx"), alSym("f64"), alSym("dp"), alSym("g1"), 8, 0},
												[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("i"), 8, 8},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("g2"), alSym("nb")},
										[]any{
											alSym("storex"),
											alSym("f64"),
											alSym("dp"),
											alSym("g2"),
											8,
											0,
											[]any{
												alSym("fadd"),
												[]any{alSym("loadx"), alSym("f64"), alSym("dp"), alSym("g2"), 8, 0},
												[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("i"), 8, 16},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("g3"), alSym("nb")},
										[]any{
											alSym("storex"),
											alSym("f64"),
											alSym("dp"),
											alSym("g3"),
											8,
											0,
											[]any{
												alSym("fadd"),
												[]any{alSym("loadx"), alSym("f64"), alSym("dp"), alSym("g3"), 8, 0},
												[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("i"), 8, 24},
											},
										},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 4}},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("hi")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("g"),
											alSym("i64"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("ip"), alSym("i"), 4, 0},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("g"), alSym("nb")},
										[]any{
											alSym("storex"),
											alSym("f64"),
											alSym("dp"),
											alSym("g"),
											8,
											0,
											[]any{
												alSym("fadd"),
												[]any{alSym("loadx"), alSym("f64"), alSym("dp"), alSym("g"), 8, 0},
												[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("i"), 8, 0},
											},
										},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
							},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
					},
				},
			},
		},
	}
}

// General-purpose 8-way radix hash partitioner for i64 keys + f64 payloads (pure, GC-safe, 1-mul Fibonacci hash).
// local
func xaAirRtW1dPvecRadix() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_i64_vec_radix_part8",
			[]any{
				[]any{alSym("keys"), alSym("val")},
				[]any{alSym("vals"), alSym("val")},
				[]any{alSym("lo_v"), alSym("val")},
				[]any{alSym("hi_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wk"), alSym("i64"), []any{alSym("val->i64"), alSym("keys")}},
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("vals")}},
					[]any{alSym("wlo"), alSym("i64"), []any{alSym("val->i64"), alSym("lo_v")}},
					[]any{alSym("whi"), alSym("i64"), []any{alSym("val->i64"), alSym("hi_v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wk"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wk")}, -5},
								248,
							},
							136,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("wk")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, -5},
								248,
							},
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wv")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wlo"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("whi"), 7}, 0},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("nk"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wk")}, 3},
						},
						[]any{
							alSym("nv"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, 3},
						},
						[]any{alSym("lo"), alSym("i64"), []any{alSym("sar"), alSym("wlo"), 3}},
						[]any{alSym("hi"), alSym("i64"), []any{alSym("sar"), alSym("whi"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("lo"), 0},
							[]any{alSym("<"), alSym("hi"), alSym("lo")},
							[]any{alSym(">"), alSym("hi"), alSym("nk")},
							[]any{alSym(">"), alSym("hi"), alSym("nv")},
							[]any{alSym(">"), []any{alSym("-"), alSym("hi"), alSym("lo")}, 8388608},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("-"), alSym("hi"), alSym("lo")}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{alSym("+"), 1, []any{alSym("shr"), alSym("n"), 4}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("cnts_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 64}}},
								[]any{alSym("cur_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 64}}},
							},
							[]any{
								alSym("memset"),
								[]any{alSym("i64->ptr"), alSym("cnts_i")},
								[]any{alSym("trunc"), alSym("i8"), 0},
								64,
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("kp0"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("keys")}, 11}},
									},
									[]any{alSym("cnts0"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cnts_i")}},
									[]any{alSym("i"), alSym("i64"), alSym("lo")},
									[]any{alSym("lim2"), alSym("i64"), []any{alSym("-"), alSym("hi"), 1}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("lim2")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("k0"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i64"), alSym("kp0"), alSym("i"), 8, 0},
											},
											[]any{
												alSym("k1"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i64"), alSym("kp0"), alSym("i"), 8, 8},
											},
											[]any{
												alSym("b0"),
												alSym("i64"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("*"),
														[]any{alSym("xor"), alSym("k0"), []any{alSym("shr"), alSym("k0"), 32}},
														-7046029254386353131,
													},
													61,
												},
											},
											[]any{
												alSym("b1"),
												alSym("i64"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("*"),
														[]any{alSym("xor"), alSym("k1"), []any{alSym("shr"), alSym("k1"), 32}},
														-7046029254386353131,
													},
													61,
												},
											},
										},
										[]any{
											alSym("storex"),
											alSym("i64"),
											alSym("cnts0"),
											alSym("b0"),
											8,
											0,
											[]any{alSym("+"), []any{alSym("loadx"), alSym("i64"), alSym("cnts0"), alSym("b0"), 8, 0}, 1},
										},
										[]any{
											alSym("storex"),
											alSym("i64"),
											alSym("cnts0"),
											alSym("b1"),
											8,
											0,
											[]any{alSym("+"), []any{alSym("loadx"), alSym("i64"), alSym("cnts0"), alSym("b1"), 8, 0}, 1},
										},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 2}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("i"), alSym("hi")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("k"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i64"), alSym("kp0"), alSym("i"), 8, 0},
											},
											[]any{
												alSym("b"),
												alSym("i64"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("*"),
														[]any{alSym("xor"), alSym("k"), []any{alSym("shr"), alSym("k"), 32}},
														-7046029254386353131,
													},
													61,
												},
											},
										},
										[]any{
											alSym("storex"),
											alSym("i64"),
											alSym("cnts0"),
											alSym("b"),
											8,
											0,
											[]any{alSym("+"), []any{alSym("loadx"), alSym("i64"), alSym("cnts0"), alSym("b"), 8, 0}, 1},
										},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("po"), alSym("i64"), []any{alSym("call"), "rt_alloc", 88}},
									[]any{alSym("ppo"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("po")}},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("ppo"),
									0,
									[]any{alSym("or"), []any{alSym("shl"), 88, 8}, 136},
								},
								[]any{alSym("store"), alSym("i64"), alSym("ppo"), 8, 9},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("offs_v"),
											alSym("val"),
											[]any{alSym("i64->val"), []any{alSym("or"), alSym("po"), 5}},
										},
										[]any{alSym("tot_b"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("acc"), alSym("i64"), 0},
											[]any{alSym("cnts1"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cnts_i")}},
											[]any{alSym("cur1"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_i")}},
											[]any{alSym("b"), alSym("i64"), 0},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("b"), 8},
											[]any{
												alSym("storex"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("po"), 16}},
												alSym("b"),
												8,
												0,
												alSym("acc"),
											},
											[]any{alSym("storex"), alSym("i64"), alSym("cur1"), alSym("b"), 8, 0, alSym("acc")},
											[]any{
												alSym("set!"),
												alSym("acc"),
												[]any{
													alSym("+"),
													alSym("acc"),
													[]any{alSym("loadx"), alSym("i64"), alSym("cnts1"), alSym("b"), 8, 0},
												},
											},
											[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("po"), 16}},
											64,
											alSym("acc"),
										},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("pk"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("tot_b")}},
											[]any{alSym("ppk"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pk")}},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("ppk"),
											0,
											[]any{alSym("or"), []any{alSym("shl"), alSym("tot_b"), 8}, 136},
										},
										[]any{alSym("store"), alSym("i64"), alSym("ppk"), 8, alSym("n")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("pks_v"),
													alSym("val"),
													[]any{alSym("i64->val"), []any{alSym("or"), alSym("pk"), 5}},
												},
											},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("pv"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("tot_b")}},
													[]any{alSym("ppv"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pv")}},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("ppv"),
													0,
													[]any{alSym("or"), []any{alSym("shl"), alSym("tot_b"), 8}, 56},
												},
												[]any{alSym("store"), alSym("i64"), alSym("ppv"), 8, alSym("n")},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("pvs_v"),
															alSym("val"),
															[]any{alSym("i64->val"), []any{alSym("or"), alSym("pv"), 5}},
														},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("kp"),
																alSym("ptr"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("keys")}, 11}},
															},
															[]any{
																alSym("vp"),
																alSym("ptr"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("vals")}, 11}},
															},
															[]any{
																alSym("dk"),
																alSym("ptr"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("pks_v")}, 11}},
															},
															[]any{
																alSym("dv"),
																alSym("ptr"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("pvs_v")}, 11}},
															},
															[]any{alSym("cur2"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_i")}},
															[]any{alSym("i"), alSym("i64"), alSym("lo")},
															[]any{alSym("lim2"), alSym("i64"), []any{alSym("-"), alSym("hi"), 1}},
														},
														[]any{
															alSym("while"),
															[]any{alSym("<"), alSym("i"), alSym("lim2")},
															[]any{
																alSym("let*"),
																[]any{
																	[]any{
																		alSym("k0"),
																		alSym("i64"),
																		[]any{alSym("loadx"), alSym("i64"), alSym("kp"), alSym("i"), 8, 0},
																	},
																	[]any{
																		alSym("k1"),
																		alSym("i64"),
																		[]any{alSym("loadx"), alSym("i64"), alSym("kp"), alSym("i"), 8, 8},
																	},
																	[]any{
																		alSym("v0"),
																		alSym("f64"),
																		[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("i"), 8, 0},
																	},
																	[]any{
																		alSym("v1"),
																		alSym("f64"),
																		[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("i"), 8, 8},
																	},
																	[]any{
																		alSym("b0"),
																		alSym("i64"),
																		[]any{
																			alSym("shr"),
																			[]any{
																				alSym("*"),
																				[]any{alSym("xor"), alSym("k0"), []any{alSym("shr"), alSym("k0"), 32}},
																				-7046029254386353131,
																			},
																			61,
																		},
																	},
																	[]any{
																		alSym("b1"),
																		alSym("i64"),
																		[]any{
																			alSym("shr"),
																			[]any{
																				alSym("*"),
																				[]any{alSym("xor"), alSym("k1"), []any{alSym("shr"), alSym("k1"), 32}},
																				-7046029254386353131,
																			},
																			61,
																		},
																	},
																	[]any{
																		alSym("p0"),
																		alSym("i64"),
																		[]any{alSym("loadx"), alSym("i64"), alSym("cur2"), alSym("b0"), 8, 0},
																	},
																},
																[]any{
																	alSym("storex"),
																	alSym("i64"),
																	alSym("cur2"),
																	alSym("b0"),
																	8,
																	0,
																	[]any{alSym("+"), alSym("p0"), 1},
																},
																[]any{alSym("storex"), alSym("i64"), alSym("dk"), alSym("p0"), 8, 0, alSym("k0")},
																[]any{alSym("storex"), alSym("f64"), alSym("dv"), alSym("p0"), 8, 0, alSym("v0")},
																[]any{
																	alSym("let"),
																	[]any{
																		[]any{
																			alSym("p1"),
																			alSym("i64"),
																			[]any{alSym("loadx"), alSym("i64"), alSym("cur2"), alSym("b1"), 8, 0},
																		},
																	},
																	[]any{
																		alSym("storex"),
																		alSym("i64"),
																		alSym("cur2"),
																		alSym("b1"),
																		8,
																		0,
																		[]any{alSym("+"), alSym("p1"), 1},
																	},
																	[]any{alSym("storex"), alSym("i64"), alSym("dk"), alSym("p1"), 8, 0, alSym("k1")},
																	[]any{alSym("storex"), alSym("f64"), alSym("dv"), alSym("p1"), 8, 0, alSym("v1")},
																},
																[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 2}},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym("<"), alSym("i"), alSym("hi")},
															[]any{
																alSym("let*"),
																[]any{
																	[]any{
																		alSym("k"),
																		alSym("i64"),
																		[]any{alSym("loadx"), alSym("i64"), alSym("kp"), alSym("i"), 8, 0},
																	},
																	[]any{
																		alSym("b"),
																		alSym("i64"),
																		[]any{
																			alSym("shr"),
																			[]any{
																				alSym("*"),
																				[]any{alSym("xor"), alSym("k"), []any{alSym("shr"), alSym("k"), 32}},
																				-7046029254386353131,
																			},
																			61,
																		},
																	},
																	[]any{
																		alSym("pos"),
																		alSym("i64"),
																		[]any{alSym("loadx"), alSym("i64"), alSym("cur2"), alSym("b"), 8, 0},
																	},
																},
																[]any{
																	alSym("storex"),
																	alSym("i64"),
																	alSym("cur2"),
																	alSym("b"),
																	8,
																	0,
																	[]any{alSym("+"), alSym("pos"), 1},
																},
																[]any{alSym("storex"), alSym("i64"), alSym("dk"), alSym("pos"), 8, 0, alSym("k")},
																[]any{
																	alSym("storex"),
																	alSym("f64"),
																	alSym("dv"),
																	alSym("pos"),
																	8,
																	0,
																	[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("i"), 8, 0},
																},
															},
														},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("tail_v"),
																alSym("val"),
																[]any{alSym("call"), "rt_b_cons", alSym("pks_v"), alSym("pvs_v")},
															},
														},
														[]any{alSym("ret"), []any{alSym("call"), "rt_b_cons", alSym("offs_v"), alSym("tail_v")}},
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
		},
	}
}

// General-purpose conditional 2-column dense key packer, open-addressing hash-sum, and count-distinct-sel.
// local
func xaAirRtW1dPvecHash() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_i32_vec_pack_cond",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("sh_v"), alSym("val")},
				[]any{alSym("cv"), alSym("val")},
				[]any{alSym("lo_v"), alSym("val")},
				[]any{alSym("hi_v"), alSym("val")},
				[]any{alSym("disc_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("cv")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, -5},
								248,
							},
							184,
						},
						[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, -5},
								248,
							},
							184,
						},
						[]any{alSym("!="), []any{alSym("and"), alSym("wc"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wc")}, -5},
								248,
							},
							184,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("wa")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("wsh"), alSym("i64"), []any{alSym("val->i64"), alSym("sh_v")}},
						[]any{alSym("wlo"), alSym("i64"), []any{alSym("val->i64"), alSym("lo_v")}},
						[]any{alSym("whi"), alSym("i64"), []any{alSym("val->i64"), alSym("hi_v")}},
						[]any{alSym("wds"), alSym("i64"), []any{alSym("val->i64"), alSym("disc_v")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wsh"), 7}, 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("wlo"), 7}, 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("whi"), 7}, 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("wds"), 7}, 0},
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 3},
							},
							[]any{
								alSym("nb"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 3},
							},
							[]any{
								alSym("nc"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wc")}, 3},
							},
							[]any{alSym("sh"), alSym("i64"), []any{alSym("sar"), alSym("wsh"), 3}},
							[]any{alSym("mn"), alSym("i64"), []any{alSym("sar"), alSym("wlo"), 3}},
							[]any{alSym("mx"), alSym("i64"), []any{alSym("sar"), alSym("whi"), 3}},
							[]any{alSym("disc"), alSym("i64"), []any{alSym("sar"), alSym("wds"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), alSym("n"), alSym("nb")},
								[]any{alSym("!="), alSym("n"), alSym("nc")},
								[]any{alSym("<"), alSym("sh"), 0},
								[]any{alSym(">"), alSym("sh"), 30},
								[]any{alSym(">"), alSym("mn"), alSym("mx")},
								[]any{alSym("<"), alSym("disc"), -2147483648},
								[]any{alSym(">"), alSym("disc"), 2147483647},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{alSym("+"), 1, []any{alSym("shr"), alSym("n"), 5}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("totb"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 2}}, 7},
										-8,
									},
								},
								[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
								[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
								[]any{
									alSym("ap"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("a")}, 11}},
								},
								[]any{
									alSym("bp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("b")}, 11}},
								},
								[]any{
									alSym("cp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("cv")}, 11}},
								},
								[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}}},
								[]any{alSym("span"), alSym("i64"), []any{alSym("-"), alSym("mx"), alSym("mn")}},
								[]any{alSym("bmask"), alSym("i64"), []any{alSym("-"), []any{alSym("shl"), 1, alSym("sh")}, 1}},
								[]any{alSym("alim"), alSym("i64"), []any{alSym("shl"), 1, []any{alSym("-"), 31, alSym("sh")}}},
								[]any{alSym("i"), alSym("i64"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("pp"),
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 184},
							},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("n"), 0},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), []any{alSym("-"), alSym("totb"), 8}}},
									0,
									0,
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("n")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("c"),
											alSym("i64"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("cp"), alSym("i"), 4, 0},
											},
										},
										[]any{
											alSym("av"),
											alSym("i64"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("ap"), alSym("i"), 4, 0},
											},
										},
										[]any{
											alSym("bv"),
											alSym("i64"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("bp"), alSym("i"), 4, 0},
											},
										},
										[]any{
											alSym("in_r"),
											alSym("i64"),
											[]any{
												alSym("select"),
												[]any{alSym("u<="), []any{alSym("-"), alSym("c"), alSym("mn")}, alSym("span")},
												1,
												0,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("in_r"), 0},
											[]any{
												alSym("or"),
												[]any{alSym("u>="), alSym("av"), alSym("alim")},
												[]any{alSym("u>"), alSym("bv"), alSym("bmask")},
											},
										},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("pk"),
												alSym("i64"),
												[]any{
													alSym("or"),
													[]any{alSym("shl"), alSym("av"), alSym("sh")},
													[]any{alSym("and"), alSym("bv"), alSym("bmask")},
												},
											},
											[]any{
												alSym("outv"),
												alSym("i64"),
												[]any{alSym("select"), []any{alSym("!="), alSym("in_r"), 0}, alSym("pk"), alSym("disc")},
											},
										},
										[]any{
											alSym("storex"),
											alSym("i32"),
											alSym("dp"),
											alSym("i"),
											4,
											0,
											[]any{alSym("trunc"), alSym("i32"), alSym("outv")},
										},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
									},
								},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_cdist_run",
			[]any{
				[]any{alSym("kp"), alSym("ptr")},
				[]any{alSym("sp"), alSym("ptr")},
				[]any{alSym("hkp"), alSym("ptr")},
				[]any{alSym("j_in"), alSym("i64")},
				[]any{alSym("ctx"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("j"), alSym("i64"), alSym("j_in")},
					[]any{alSym("nk"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 0}},
					[]any{alSym("ns"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 8}},
					[]any{alSym("mask"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 16}},
					[]any{alSym("salt"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 24}},
					[]any{alSym("used"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 32}},
					[]any{
						alSym("lim"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("mask"), 33554431},
							[]any{alSym("+"), alSym("mask"), 2},
							[]any{alSym("+"), []any{alSym("shr"), alSym("mask"), 1}, 1},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), alSym("ns")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("r"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("sp"), alSym("j"), 4, 0},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("u>="), alSym("r"), alSym("nk")}, []any{alSym("ret"), -1}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("k"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i64"), alSym("kp"), alSym("r"), 8, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("k"), 0},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 40, 1},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("x0"), alSym("i64"), []any{alSym("xor"), alSym("k"), alSym("salt")}},
										[]any{
											alSym("h"),
											alSym("i64"),
											[]any{
												alSym("*"),
												[]any{alSym("xor"), alSym("x0"), []any{alSym("shr"), alSym("x0"), 32}},
												-7046029254386353131,
											},
										},
										[]any{
											alSym("s"),
											alSym("i64"),
											[]any{alSym("and"), []any{alSym("shr"), alSym("h"), 32}, alSym("mask")},
										},
									},
									[]any{
										alSym("while"),
										[]any{alSym("=="), 0, 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("ek"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i64"), alSym("hkp"), alSym("s"), 8, 0},
												},
											},
											[]any{alSym("if"), []any{alSym("=="), alSym("ek"), alSym("k")}, []any{alSym("break")}},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("ek"), 0},
												[]any{
													alSym("progn"),
													[]any{alSym("storex"), alSym("i64"), alSym("hkp"), alSym("s"), 8, 0, alSym("k")},
													[]any{alSym("set!"), alSym("used"), []any{alSym("+"), alSym("used"), 1}},
													[]any{
														alSym("if"),
														[]any{alSym(">="), alSym("used"), alSym("lim")},
														[]any{
															alSym("progn"),
															[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, alSym("used")},
															[]any{alSym("ret"), []any{alSym("+"), alSym("j"), 1}},
														},
													},
													[]any{alSym("break")},
												},
											},
											[]any{
												alSym("set!"),
												alSym("s"),
												[]any{alSym("and"), []any{alSym("+"), alSym("s"), 1}, alSym("mask")},
											},
										},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, alSym("used")},
				[]any{alSym("ret"), alSym("j")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i64_vec_count_distinct_sel",
			[]any{[]any{alSym("keys"), alSym("val")}, []any{alSym("sel"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wk"), alSym("i64"), []any{alSym("val->i64"), alSym("keys")}},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sel")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wk"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wk")}, -5},
								248,
							},
							136,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("wk")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, -5},
								248,
							},
							184,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("ws")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("nk"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wk")}, 3},
						},
						[]any{
							alSym("ns"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("ns"), 4}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ns"), 0},
						[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("cap"), alSym("i64"), 1024},
							[]any{
								alSym("cmax"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym(">"), alSym("ns"), 262144}, 1048576, 8192},
							},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("<"), alSym("cap"), alSym("cmax")},
								[]any{alSym("<"), alSym("cap"), []any{alSym("+"), alSym("ns"), alSym("ns")}},
							},
							[]any{alSym("set!"), alSym("cap"), []any{alSym("shl"), alSym("cap"), 1}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("hk"),
									alSym("val"),
									[]any{
										alSym("call"),
										"rt_b_i64_vec_make",
										[]any{alSym("fix-word"), []any{alSym("shl"), alSym("cap"), 3}},
										[]any{alSym("fix-word"), 0},
									},
								},
								[]any{alSym("ctx_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 48}}},
								[]any{alSym("salt"), alSym("i64"), alSym("ctx_i")},
								[]any{alSym("used"), alSym("i64"), 0},
								[]any{alSym("j"), alSym("i64"), 0},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx_i")}, 0, alSym("nk")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx_i")}, 8, alSym("ns")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx_i")}, 24, alSym("salt")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx_i")}, 32, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx_i")}, 40, 0},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("j"), alSym("ns")},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("ctx_i")},
									16,
									[]any{alSym("-"), alSym("cap"), 1},
								},
								[]any{
									alSym("set!"),
									alSym("j"),
									[]any{
										alSym("call"),
										"rt_w1d_cdist_run",
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("keys")}, 11}},
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("sel")}, 11}},
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("hk")}, 11}},
										alSym("j"),
										[]any{alSym("i64->ptr"), alSym("ctx_i")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("j"), 0},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
								[]any{
									alSym("set!"),
									alSym("used"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx_i")}, 32},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("<"), alSym("j"), alSym("ns")},
										[]any{alSym("<"), alSym("cap"), 33554432},
										[]any{alSym(">="), []any{alSym("shl"), alSym("used"), 1}, alSym("cap")},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("ncap"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("<"), alSym("cap"), 16777216},
														[]any{
															alSym(">"),
															[]any{alSym("udiv"), []any{alSym("*"), alSym("used"), alSym("ns")}, alSym("j")},
															alSym("cap"),
														},
													},
													[]any{alSym("shl"), alSym("cap"), 2},
													[]any{alSym("shl"), alSym("cap"), 1},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
											[]any{
												alSym("call-void"),
												"rt_w1d_sb_charge",
												[]any{alSym("+"), 1, []any{alSym("shr"), alSym("ncap"), 3}},
											},
										},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("nmask"), alSym("i64"), []any{alSym("-"), alSym("ncap"), 1}},
												[]any{
													alSym("nhk"),
													alSym("val"),
													[]any{
														alSym("call"),
														"rt_b_i64_vec_make",
														[]any{alSym("fix-word"), []any{alSym("shl"), alSym("ncap"), 3}},
														[]any{alSym("fix-word"), 0},
													},
												},
												[]any{
													alSym("nhkp"),
													alSym("ptr"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("nhk")}, 11}},
												},
												[]any{
													alSym("ohkp"),
													alSym("ptr"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("hk")}, 11}},
												},
												[]any{alSym("p"), alSym("i64"), 0},
											},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("p"), alSym("cap")},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("ek"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i64"), alSym("ohkp"), alSym("p"), 8, 0},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("!="), alSym("ek"), 0},
														[]any{
															alSym("let*"),
															[]any{
																[]any{alSym("ex0"), alSym("i64"), []any{alSym("xor"), alSym("ek"), alSym("salt")}},
																[]any{
																	alSym("eh"),
																	alSym("i64"),
																	[]any{
																		alSym("*"),
																		[]any{alSym("xor"), alSym("ex0"), []any{alSym("shr"), alSym("ex0"), 32}},
																		-7046029254386353131,
																	},
																},
																[]any{
																	alSym("es"),
																	alSym("i64"),
																	[]any{alSym("and"), []any{alSym("shr"), alSym("eh"), 32}, alSym("nmask")},
																},
															},
															[]any{
																alSym("while"),
																[]any{alSym("!="), []any{alSym("loadx"), alSym("i64"), alSym("nhkp"), alSym("es"), 8, 0}, 0},
																[]any{
																	alSym("set!"),
																	alSym("es"),
																	[]any{alSym("and"), []any{alSym("+"), alSym("es"), 1}, alSym("nmask")},
																},
															},
															[]any{alSym("storex"), alSym("i64"), alSym("nhkp"), alSym("es"), 8, 0, alSym("ek")},
														},
													},
												},
												[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
											},
											[]any{alSym("set!"), alSym("hk"), alSym("nhk")},
											[]any{alSym("set!"), alSym("cap"), alSym("ncap")},
										},
									},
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
											alSym("used"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx_i")}, 40},
										},
										3,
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

// General-purpose dynamic open-addressing i64-key -> f64-sum hash aggregate (pure, GC-safe).
// local
func xaAirRtW1dPvecHashSum() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_hash_sum_run",
			[]any{
				[]any{alSym("kp"), alSym("ptr")},
				[]any{alSym("vp"), alSym("ptr")},
				[]any{alSym("hkp"), alSym("ptr")},
				[]any{alSym("hsp"), alSym("ptr")},
				[]any{alSym("i_in"), alSym("i64")},
				[]any{alSym("ctx"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("i"), alSym("i64"), alSym("i_in")},
					[]any{alSym("hi"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 0}},
					[]any{alSym("mask"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 8}},
					[]any{alSym("salt"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 16}},
					[]any{alSym("used"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 24}},
					[]any{
						alSym("lim"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("mask"), 33554431},
							[]any{alSym("+"), alSym("mask"), 2},
							[]any{alSym("+"), []any{alSym("shr"), alSym("mask"), 1}, 1},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("hi")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("k"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i64"), alSym("kp"), alSym("i"), 8, 0},
							},
							[]any{
								alSym("xv"),
								alSym("f64"),
								[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("i"), 8, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("k"), 0},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("ctx"), 32}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, 1},
									[]any{alSym("store"), alSym("f64"), alSym("ctx"), 40, alSym("xv")},
								},
								[]any{
									alSym("store"),
									alSym("f64"),
									alSym("ctx"),
									40,
									[]any{alSym("fadd"), []any{alSym("load"), alSym("f64"), alSym("ctx"), 40}, alSym("xv")},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("x0"), alSym("i64"), []any{alSym("xor"), alSym("k"), alSym("salt")}},
									[]any{
										alSym("h"),
										alSym("i64"),
										[]any{
											alSym("*"),
											[]any{alSym("xor"), alSym("x0"), []any{alSym("shr"), alSym("x0"), 32}},
											-7046029254386353131,
										},
									},
									[]any{
										alSym("s"),
										alSym("i64"),
										[]any{alSym("and"), []any{alSym("shr"), alSym("h"), 32}, alSym("mask")},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("=="), 0, 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("ek"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i64"), alSym("hkp"), alSym("s"), 8, 0},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("ek"), alSym("k")},
											[]any{
												alSym("progn"),
												[]any{
													alSym("storex"),
													alSym("f64"),
													alSym("hsp"),
													alSym("s"),
													8,
													0,
													[]any{
														alSym("fadd"),
														[]any{alSym("loadx"), alSym("f64"), alSym("hsp"), alSym("s"), 8, 0},
														alSym("xv"),
													},
												},
												[]any{alSym("break")},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("ek"), 0},
											[]any{
												alSym("progn"),
												[]any{alSym("storex"), alSym("i64"), alSym("hkp"), alSym("s"), 8, 0, alSym("k")},
												[]any{alSym("storex"), alSym("f64"), alSym("hsp"), alSym("s"), 8, 0, alSym("xv")},
												[]any{alSym("set!"), alSym("used"), []any{alSym("+"), alSym("used"), 1}},
												[]any{
													alSym("if"),
													[]any{alSym(">="), alSym("used"), alSym("lim")},
													[]any{
														alSym("progn"),
														[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, alSym("used")},
														[]any{alSym("ret"), []any{alSym("+"), alSym("i"), 1}},
													},
												},
												[]any{alSym("break")},
											},
										},
										[]any{
											alSym("set!"),
											alSym("s"),
											[]any{alSym("and"), []any{alSym("+"), alSym("s"), 1}, alSym("mask")},
										},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, alSym("used")},
				[]any{alSym("ret"), alSym("i")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i64_vec_hash_sum",
			[]any{
				[]any{alSym("keys"), alSym("val")},
				[]any{alSym("vals"), alSym("val")},
				[]any{alSym("lo_v"), alSym("val")},
				[]any{alSym("hi_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wk"), alSym("i64"), []any{alSym("val->i64"), alSym("keys")}},
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("vals")}},
					[]any{alSym("wlo"), alSym("i64"), []any{alSym("val->i64"), alSym("lo_v")}},
					[]any{alSym("whi"), alSym("i64"), []any{alSym("val->i64"), alSym("hi_v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wk"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wk")}, -5},
								248,
							},
							136,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("wk")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, -5},
								248,
							},
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wv")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wlo"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("whi"), 7}, 0},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("nk"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wk")}, 3},
						},
						[]any{
							alSym("nv"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, 3},
						},
						[]any{alSym("lo"), alSym("i64"), []any{alSym("sar"), alSym("wlo"), 3}},
						[]any{alSym("hi"), alSym("i64"), []any{alSym("sar"), alSym("whi"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("lo"), 0},
							[]any{alSym("<"), alSym("hi"), alSym("lo")},
							[]any{alSym(">"), alSym("hi"), alSym("nk")},
							[]any{alSym(">"), alSym("hi"), alSym("nv")},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("-"), alSym("hi"), alSym("lo")}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{alSym("+"), 1, []any{alSym("shr"), alSym("n"), 4}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("cap"), alSym("i64"), 1024},
								[]any{
									alSym("cmax"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym(">"), alSym("n"), 262144}, 524288, 8192},
								},
							},
							[]any{
								alSym("while"),
								[]any{
									alSym("and"),
									[]any{alSym("<"), alSym("cap"), alSym("cmax")},
									[]any{alSym("<"), alSym("cap"), alSym("n")},
								},
								[]any{alSym("set!"), alSym("cap"), []any{alSym("shl"), alSym("cap"), 1}},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("hk"),
										alSym("val"),
										[]any{
											alSym("call"),
											"rt_b_i64_vec_make",
											[]any{alSym("fix-word"), []any{alSym("shl"), alSym("cap"), 3}},
											[]any{alSym("fix-word"), 0},
										},
									},
									[]any{alSym("htot"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("cap"), 3}}},
									[]any{alSym("hsp0"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("htot")}},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("hsp0")},
									0,
									[]any{alSym("or"), []any{alSym("shl"), alSym("htot"), 8}, 56},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hsp0")}, 8, alSym("cap")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("hs"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("hsp0"), 5}}},
										[]any{alSym("ctx_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 48}}},
										[]any{alSym("salt"), alSym("i64"), alSym("ctx_i")},
										[]any{alSym("used"), alSym("i64"), 0},
										[]any{alSym("i"), alSym("i64"), alSym("lo")},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx_i")}, 0, alSym("hi")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx_i")}, 16, alSym("salt")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx_i")}, 24, 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx_i")}, 32, 0},
									[]any{
										alSym("store"),
										alSym("f64"),
										[]any{alSym("i64->ptr"), alSym("ctx_i")},
										40,
										[]any{alSym("bits->f64"), 0},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("i"), alSym("hi")},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("ctx_i")},
											8,
											[]any{alSym("-"), alSym("cap"), 1},
										},
										[]any{
											alSym("set!"),
											alSym("i"),
											[]any{
												alSym("call"),
												"rt_w1d_hash_sum_run",
												[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("keys")}, 11}},
												[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("vals")}, 11}},
												[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("hk")}, 11}},
												[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("hs")}, 11}},
												alSym("i"),
												[]any{alSym("i64->ptr"), alSym("ctx_i")},
											},
										},
										[]any{
											alSym("set!"),
											alSym("used"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx_i")}, 24},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("<"), alSym("i"), alSym("hi")},
												[]any{alSym("<"), alSym("cap"), 33554432},
												[]any{alSym(">="), []any{alSym("shl"), alSym("used"), 1}, alSym("cap")},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("ncap"),
														alSym("i64"),
														[]any{
															alSym("if"),
															[]any{
																alSym("and"),
																[]any{alSym("<"), alSym("cap"), 16777216},
																[]any{
																	alSym(">"),
																	[]any{
																		alSym("udiv"),
																		[]any{alSym("*"), alSym("used"), alSym("n")},
																		[]any{alSym("-"), alSym("i"), alSym("lo")},
																	},
																	alSym("cap"),
																},
															},
															[]any{alSym("shl"), alSym("cap"), 2},
															[]any{alSym("shl"), alSym("cap"), 1},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
													[]any{
														alSym("call-void"),
														"rt_w1d_sb_charge",
														[]any{alSym("+"), 1, []any{alSym("shr"), alSym("ncap"), 3}},
													},
												},
												[]any{
													alSym("let*"),
													[]any{
														[]any{alSym("nmask"), alSym("i64"), []any{alSym("-"), alSym("ncap"), 1}},
														[]any{
															alSym("nhk"),
															alSym("val"),
															[]any{
																alSym("call"),
																"rt_b_i64_vec_make",
																[]any{alSym("fix-word"), []any{alSym("shl"), alSym("ncap"), 3}},
																[]any{alSym("fix-word"), 0},
															},
														},
														[]any{alSym("ntot"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("ncap"), 3}}},
														[]any{alSym("np0"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("ntot")}},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("np0")},
														0,
														[]any{alSym("or"), []any{alSym("shl"), alSym("ntot"), 8}, 56},
													},
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("np0")}, 8, alSym("ncap")},
													[]any{
														alSym("let*"),
														[]any{
															[]any{alSym("nhs"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("np0"), 5}}},
															[]any{
																alSym("nhkp"),
																alSym("ptr"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("nhk")}, 11}},
															},
															[]any{
																alSym("nhsp"),
																alSym("ptr"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("nhs")}, 11}},
															},
															[]any{
																alSym("ohkp"),
																alSym("ptr"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("hk")}, 11}},
															},
															[]any{
																alSym("ohsp"),
																alSym("ptr"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("hs")}, 11}},
															},
															[]any{alSym("p"), alSym("i64"), 0},
														},
														[]any{
															alSym("while"),
															[]any{alSym("<"), alSym("p"), alSym("cap")},
															[]any{
																alSym("let"),
																[]any{
																	[]any{
																		alSym("ek"),
																		alSym("i64"),
																		[]any{alSym("loadx"), alSym("i64"), alSym("ohkp"), alSym("p"), 8, 0},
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
																				alSym("f64"),
																				[]any{alSym("loadx"), alSym("f64"), alSym("ohsp"), alSym("p"), 8, 0},
																			},
																			[]any{alSym("ex0"), alSym("i64"), []any{alSym("xor"), alSym("ek"), alSym("salt")}},
																			[]any{
																				alSym("eh"),
																				alSym("i64"),
																				[]any{
																					alSym("*"),
																					[]any{alSym("xor"), alSym("ex0"), []any{alSym("shr"), alSym("ex0"), 32}},
																					-7046029254386353131,
																				},
																			},
																			[]any{
																				alSym("es"),
																				alSym("i64"),
																				[]any{alSym("and"), []any{alSym("shr"), alSym("eh"), 32}, alSym("nmask")},
																			},
																		},
																		[]any{
																			alSym("while"),
																			[]any{alSym("!="), []any{alSym("loadx"), alSym("i64"), alSym("nhkp"), alSym("es"), 8, 0}, 0},
																			[]any{
																				alSym("set!"),
																				alSym("es"),
																				[]any{alSym("and"), []any{alSym("+"), alSym("es"), 1}, alSym("nmask")},
																			},
																		},
																		[]any{alSym("storex"), alSym("i64"), alSym("nhkp"), alSym("es"), 8, 0, alSym("ek")},
																		[]any{alSym("storex"), alSym("f64"), alSym("nhsp"), alSym("es"), 8, 0, alSym("ev")},
																	},
																},
															},
															[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
														},
														[]any{alSym("set!"), alSym("hk"), alSym("nhk")},
														[]any{alSym("set!"), alSym("hs"), alSym("nhs")},
														[]any{alSym("set!"), alSym("cap"), alSym("ncap")},
													},
												},
											},
										},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("hz"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx_i")}, 32},
											},
											[]any{alSym("total"), alSym("i64"), []any{alSym("+"), alSym("used"), alSym("hz")}},
											[]any{
												alSym("otot"),
												alSym("i64"),
												[]any{alSym("+"), 16, []any{alSym("shl"), alSym("total"), 3}},
											},
											[]any{alSym("okp0"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("otot")}},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("okp0")},
											0,
											[]any{alSym("or"), []any{alSym("shl"), alSym("otot"), 8}, 136},
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("okp0")}, 8, alSym("total")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("ok"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("okp0"), 5}}},
												[]any{alSym("osp0"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("otot")}},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("osp0")},
												0,
												[]any{alSym("or"), []any{alSym("shl"), alSym("otot"), 8}, 56},
											},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("osp0")}, 8, alSym("total")},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("os"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("osp0"), 5}}},
													[]any{
														alSym("okp"),
														alSym("ptr"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("ok")}, 11}},
													},
													[]any{
														alSym("osp"),
														alSym("ptr"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("os")}, 11}},
													},
													[]any{
														alSym("fhkp"),
														alSym("ptr"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("hk")}, 11}},
													},
													[]any{
														alSym("fhsp"),
														alSym("ptr"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("hs")}, 11}},
													},
													[]any{alSym("p"), alSym("i64"), 0},
													[]any{alSym("dst"), alSym("i64"), 0},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("hz"), 0},
													[]any{
														alSym("progn"),
														[]any{alSym("storex"), alSym("i64"), alSym("okp"), 0, 8, 0, 0},
														[]any{
															alSym("storex"),
															alSym("f64"),
															alSym("osp"),
															0,
															8,
															0,
															[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("ctx_i")}, 40},
														},
														[]any{alSym("set!"), alSym("dst"), 1},
													},
												},
												[]any{
													alSym("while"),
													[]any{alSym("<"), alSym("p"), alSym("cap")},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("ek"),
																alSym("i64"),
																[]any{alSym("loadx"), alSym("i64"), alSym("fhkp"), alSym("p"), 8, 0},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym("!="), alSym("ek"), 0},
															[]any{
																alSym("progn"),
																[]any{alSym("storex"), alSym("i64"), alSym("okp"), alSym("dst"), 8, 0, alSym("ek")},
																[]any{
																	alSym("storex"),
																	alSym("f64"),
																	alSym("osp"),
																	alSym("dst"),
																	8,
																	0,
																	[]any{alSym("loadx"), alSym("f64"), alSym("fhsp"), alSym("p"), 8, 0},
																},
																[]any{alSym("set!"), alSym("dst"), []any{alSym("+"), alSym("dst"), 1}},
															},
														},
													},
													[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
												},
												[]any{alSym("ret"), []any{alSym("call"), "rt_b_cons", alSym("ok"), alSym("os")}},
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
	}
}

// f64-vec-make, the f64 twin of f32-vec-make: a fast bump-allocated fill and an exact slow path.
// local
func xaAirRtW1dPvecF64Make() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_f64_vec_make_slow",
			[]any{[]any{alSym("n"), alSym("i64")}, []any{alSym("init"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("call-void"),
					"rt_w1d_sb_charge",
					[]any{alSym("+"), []any{alSym("shr"), alSym("n"), 6}, 1},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("bits"),
						alSym("i64"),
						[]any{alSym("f64->bits"), []any{alSym("call"), "rt_w1d_val_to_f64", alSym("init")}},
					},
					[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("pp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("bits"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("memset"),
							alSym("dp"),
							[]any{alSym("trunc"), alSym("i8"), 0},
							[]any{alSym("shl"), alSym("n"), 3},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1x_fill64",
					alSym("dp"),
					alSym("n"),
					alSym("bits"),
					[]any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_make",
			[]any{[]any{alSym("n_v"), alSym("val")}, []any{alSym("init"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("n_v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 0},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("wn"), 3}}},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("n"), 33554432},
						[]any{alSym("tailcall"), "rt_w1d_err_vsz_val", 33554432},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("tailcall"), "rt_w1d_f64_vec_make_slow", alSym("n"), alSym("init")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("init")}},
							[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("wi"), 7}},
							[]any{alSym("bits"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("tg"), 5},
								[]any{
									alSym("=="),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wi")}, -5},
										248,
									},
									216,
								},
							},
							[]any{
								alSym("set!"),
								alSym("bits"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wi")}, 3},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("tg"), 0},
								[]any{
									alSym("set!"),
									alSym("bits"),
									[]any{alSym("f64->bits"), []any{alSym("i64->f64"), []any{alSym("sar"), alSym("wi"), 3}}},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_f64_vec_make_slow",
									alSym("n"),
									[]any{alSym("i64->val"), alSym("wi")},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("u>="), alSym("totb"), 1048576},
									[]any{alSym("=="), []any{alSym("tc-load"), alSym("non-main")}, 2},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("sp"),
											alSym("i64"),
											[]any{alSym("call"), "rt_w1s_worker_slab_alloc", alSym("totb"), 56, alSym("n")},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("sp"), 0},
										[]any{
											alSym("tailcall"),
											"rt_w1x_fill64",
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sp"), 16}},
											alSym("n"),
											alSym("bits"),
											[]any{alSym("i64->val"), []any{alSym("or"), alSym("sp"), 5}},
										},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
									[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u<"), alSym("nxt"), alSym("cur")},
										[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
									},
									[]any{
										alSym("tailcall"),
										"rt_w1d_f64_vec_make_slow",
										alSym("n"),
										[]any{alSym("i64->val"), alSym("wi")},
									},
								},
								[]any{alSym("hp-set"), alSym("nxt")},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
										[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}}},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("pp"),
										0,
										[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
									},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("n"), 24},
										[]any{
											alSym("tailcall"),
											"rt_w1x_fill64",
											alSym("dp"),
											alSym("n"),
											alSym("bits"),
											[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}},
										},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("k"), alSym("i64"), alSym("n")}},
										[]any{
											alSym("while"),
											[]any{alSym(">="), alSym("k"), 8},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("bits")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("bits")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 16, alSym("bits")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 24, alSym("bits")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 32, alSym("bits")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 40, alSym("bits")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 48, alSym("bits")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 56, alSym("bits")},
											[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 64}},
											[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 8}},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("k"), 4},
											[]any{
												alSym("progn"),
												[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("bits")},
												[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("bits")},
												[]any{alSym("store"), alSym("i64"), alSym("dp"), 16, alSym("bits")},
												[]any{alSym("store"), alSym("i64"), alSym("dp"), 24, alSym("bits")},
												[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 32}},
												[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 4}},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym(">"), alSym("k"), 0},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("bits")},
											[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 8}},
											[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
										},
									},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Returns Wave 1 Data packed typed vector routines (i64, f64, f32, i32, u8),
// FBIP in-place mutators, and chunked arithmetic/reduction/dot/axpy kernels.
func xaAirRtW1dPvecRoutines() any {
	return alCons(xaAirRtW1dFindByteRawRoutine(), xaAirRtW1dConcat(
		[]any{
			xaAirRtW1dPvecPart01(),
			xaAirRtW1dPvecPart02(),
			xaAirRtW1dPvecPart03(),
			xaAirRtW1dPvecPart04(),
			xaAirRtW1dPvecPart05(),
			xaAirRtW1dPvecPart06(),
			xaAirRtW1dPvecPart07(),
			xaAirRtW1dPvecPart08(),
			xaAirRtW1dPvecPart09(),
			xaAirRtW1dPvecF64Make(),
			xaAirRtW1dPvecPart10(),
			xaAirRtW1dPvecPart11(),
			xaAirRtW1dPvecPart12(),
			xaAirRtW1dPvecPart13(),
			xaAirRtW1dPvecPart14(),
			xaAirRtW1dPvecPart15(),
			xaAirRtW1dPvecPart16(),
			xaAirRtW1dPvecPart17(),
			xaAirRtW1dPvecPart18(),
			xaAirRtW1dPvecPart19(),
			xaAirRtW1dPvecPart20(),
			xaAirRtW1dPvecFilter(),
			xaAirRtW1dPvecScatter(),
			xaAirRtW1dPvecHist(),
			xaAirRtW1dPvecRadix(),
			xaAirRtW1dPvecHash(),
			xaAirRtW1dPvecHashSum(),
		},
	))
}

