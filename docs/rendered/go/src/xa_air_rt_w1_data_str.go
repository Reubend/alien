// [Alien pure view (go) | 51 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Emits a string-or-slice decode form assigning byte pointer `bvar` and length `lvar` from word `wvar`/`tvar`.
// local
func xaAirRtW1dStrOrSlice(wvar any, tvar any, bvar any, lvar any, spvar any, bsvar any, err any) any {
	return xaAirRtPalFfiSub(
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("__t__"), 2},
			[]any{
				alSym("progn"),
				[]any{
					alSym("set!"),
					alSym("__l__"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("__w__"), 2}},
						8,
					},
				},
				[]any{
					alSym("set!"),
					alSym("__b__"),
					[]any{alSym("+"), []any{alSym("-"), alSym("__w__"), 2}, 16},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("__t__"), 5},
					[]any{
						alSym("=="),
						[]any{
							alSym("and"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("__w__"), 5}},
								0,
							},
							248,
						},
						200,
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("__sp__"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("__w__"), 5}},
						},
						[]any{alSym("__bs__"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("__sp__"), 8}},
					},
					[]any{alSym("set!"), alSym("__l__"), []any{alSym("load"), alSym("i64"), alSym("__sp__"), 24}},
					[]any{
						alSym("set!"),
						alSym("__b__"),
						[]any{
							alSym("+"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("__bs__")}, 2}, 16},
							[]any{alSym("load"), alSym("i64"), alSym("__sp__"), 16},
						},
					},
				},
				alSym("__err__"),
			},
		},
		[]any{
			alCons(alSym("__w__"), wvar),
			alCons(alSym("__t__"), tvar),
			alCons(alSym("__b__"), bvar),
			alCons(alSym("__l__"), lvar),
			alCons(alSym("__sp__"), spvar),
			alCons(alSym("__bs__"), bsvar),
			alCons(alSym("__err__"), err),
		},
	)
}

// Part 1 of the Group C slice/string routine bundle (`rt_slice_chk` .. `rt_b_slice_ref`).
// local
func xaAirRtW1dSlicePart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_slice_chk",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("i"), alSym("val")},
				[]any{alSym("j"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("i")}},
					[]any{alSym("wj"), alSym("i64"), []any{alSym("val->i64"), alSym("j")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("wj"), 7}, 0},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("si"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
						[]any{alSym("sj"), alSym("i64"), []any{alSym("sar"), alSym("wj"), 3}},
						[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
						[]any{alSym("ts"), alSym("i64"), []any{alSym("and"), alSym("ws"), 7}},
						[]any{alSym("slen"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ts"), 2},
						[]any{
							alSym("set!"),
							alSym("slen"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 2}},
								8,
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("ts"), 5},
								[]any{
									alSym("=="),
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
									200,
								},
							},
							[]any{
								alSym("set!"),
								alSym("slen"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 5}},
									24,
								},
							},
							[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("si"), 0},
							[]any{alSym(">"), alSym("si"), alSym("sj")},
							[]any{alSym(">"), alSym("sj"), alSym("slen")},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{alSym("ret"), []any{nil}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_slice_alloc_slow",
			[]any{
				[]any{alSym("bstr"), alSym("val")},
				[]any{alSym("off"), alSym("i64")},
				[]any{alSym("slen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 32}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 8392},
				[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("bstr")},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, alSym("off")},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 24, alSym("slen")},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_slice",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
				[]any{alSym("end"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("w1"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
					[]any{alSym("w2"), alSym("i64"), []any{alSym("val->i64"), alSym("end")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w1"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("w2"), 7}, 0},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
						[]any{alSym("ts"), alSym("i64"), []any{alSym("and"), alSym("ws"), 7}},
						[]any{alSym("bstr"), alSym("val"), alSym("s")},
						[]any{alSym("off0"), alSym("i64"), 0},
						[]any{alSym("len0"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ts"), 2},
						[]any{
							alSym("set!"),
							alSym("len0"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 2}},
								8,
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("ts"), 5},
								[]any{
									alSym("=="),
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
									200,
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 5}}}},
								[]any{alSym("set!"), alSym("bstr"), []any{alSym("load"), alSym("val"), alSym("sp"), 8}},
								[]any{alSym("set!"), alSym("off0"), []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
								[]any{alSym("set!"), alSym("len0"), []any{alSym("load"), alSym("i64"), alSym("sp"), 24}},
							},
							[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("si"), alSym("i64"), []any{alSym("sar"), alSym("w1"), 3}},
							[]any{alSym("ei"), alSym("i64"), []any{alSym("sar"), alSym("w2"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("si"), 0},
								[]any{alSym(">"), alSym("si"), alSym("ei")},
								[]any{alSym(">"), alSym("ei"), alSym("len0")},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
								[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
								[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 32}},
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
										alSym("let"),
										[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
										[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 8392},
										[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("bstr")},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("pp"),
											16,
											[]any{alSym("+"), alSym("off0"), alSym("si")},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("pp"),
											24,
											[]any{alSym("-"), alSym("ei"), alSym("si")},
										},
										[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
									},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_slice_alloc_slow",
								alSym("bstr"),
								[]any{alSym("+"), alSym("off0"), alSym("si")},
								[]any{alSym("-"), alSym("ei"), alSym("si")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_slicep",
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
					alSym("let"),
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
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("hdr"), 248}, 200},
							[]any{alSym("true")},
							[]any{nil},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_slice_len",
			[]any{[]any{alSym("sl"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("sl")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_slice_val"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, 248},
							200,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_slice_val"},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("fix-word"),
							[]any{alSym("shl"), []any{alSym("load"), alSym("i64"), alSym("sp"), 24}, 3},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_slice_ref",
			[]any{[]any{alSym("sl"), alSym("val")}, []any{alSym("idx"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("sl")}},
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_slice_val"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, 248},
							200,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_slice_val"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("slen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 24}},
							[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), alSym("i"), alSym("slen")},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("i"), 0},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("slen")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("i"), alSym("slen")},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("bstr"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 8}},
								[]any{alSym("off"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
								[]any{
									alSym("b"),
									alSym("i8"),
									[]any{
										alSym("load"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("bstr")}},
										[]any{alSym("+"), []any{alSym("+"), 14, alSym("off")}, alSym("i")},
									},
								},
							},
							[]any{
								alSym("ret"),
								[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("zext"), alSym("i64"), alSym("b")}, 3}},
							},
						},
					},
				},
			},
		},
	}
}

// Part 2 of the Group C slice/string routine bundle (`rt_b_slice_eq` .. `rt_b_slice_to_symbol`).
// local
func xaAirRtW1dSlicePart02() any {
	return xaAirRtPalFfiSub(
		[]any{
			[]any{
				alSym("routine"),
				"rt_b_slice_eq",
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
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("tailcall"), "rt_w1d_slice_eq_full", alSym("a"), alSym("b")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("wa"), 7}, 2},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("wb"), 7}, 2},
								[]any{
									alSym("tailcall"),
									"rt_w1d_eq_bytes_val",
									[]any{alSym("+"), alSym("wa"), 14},
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 2}},
										8,
									},
									[]any{alSym("+"), alSym("wb"), 14},
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 2}},
										8,
									},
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
										200,
									},
								},
								[]any{alSym("tailcall"), "rt_w1d_slice_eq_full", alSym("a"), alSym("b")},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("spb"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 5}}}},
								[]any{
									alSym("tailcall"),
									"rt_w1d_eq_bytes_val",
									[]any{alSym("+"), alSym("wa"), 14},
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 2}},
										8,
									},
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("spb"), 8}},
											14,
										},
										[]any{alSym("load"), alSym("i64"), alSym("spb"), 16},
									},
									[]any{alSym("load"), alSym("i64"), alSym("spb"), 24},
								},
							},
						},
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
								200,
							},
						},
						[]any{alSym("tailcall"), "rt_w1d_slice_eq_full", alSym("a"), alSym("b")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("spa"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}}},
							[]any{
								alSym("pa"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("+"),
										[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("spa"), 8}},
										14,
									},
									[]any{alSym("load"), alSym("i64"), alSym("spa"), 16},
								},
							},
							[]any{alSym("la"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("spa"), 24}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("wb"), 7}, 2},
							[]any{
								alSym("tailcall"),
								"rt_w1d_eq_bytes_val",
								alSym("pa"),
								alSym("la"),
								[]any{alSym("+"), alSym("wb"), 14},
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 2}},
									8,
								},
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
									200,
								},
							},
							[]any{alSym("tailcall"), "rt_w1d_slice_eq_full", alSym("a"), alSym("b")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("spb"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 5}}}},
							[]any{
								alSym("tailcall"),
								"rt_w1d_eq_bytes_val",
								alSym("pa"),
								alSym("la"),
								[]any{
									alSym("+"),
									[]any{
										alSym("+"),
										[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("spb"), 8}},
										14,
									},
									[]any{alSym("load"), alSym("i64"), alSym("spb"), 16},
								},
								[]any{alSym("load"), alSym("i64"), alSym("spb"), 24},
							},
						},
					},
				},
			},
			[]any{
				alSym("routine"),
				"rt_w1d_slice_eq_full",
				[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
						[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
						[]any{alSym("ta"), alSym("i64"), []any{alSym("and"), alSym("wa"), 7}},
						[]any{alSym("tb"), alSym("i64"), []any{alSym("and"), alSym("wb"), 7}},
						[]any{alSym("ba"), alSym("i64"), 0},
						[]any{alSym("la"), alSym("i64"), 0},
						[]any{alSym("bb"), alSym("i64"), 0},
						[]any{alSym("lb"), alSym("i64"), 0},
					},
					alSym("__dec_a__"),
					alSym("__dec_b__"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("la"), alSym("lb")},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("la"), 6}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ba"), alSym("bb")},
						[]any{alSym("ret"), []any{alSym("true")}},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("call"), "rt_w1d_eq_bytes_raw", alSym("ba"), alSym("la"), alSym("bb"), alSym("lb")},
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
				"rt_b_slice_to_string",
				[]any{[]any{alSym("sl"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("sl")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_err_not_slice"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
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
							200,
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_err_not_slice"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("slen"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
									24,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("slen"), 0},
							[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("slen"), 1},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}},
									[]any{alSym("bstr"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 8}},
									[]any{alSym("off"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
									[]any{
										alSym("b"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i8"),
												[]any{
													alSym("i64->ptr"),
													[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bstr")}, 2}, 16},
												},
												alSym("off"),
											},
										},
									},
									[]any{
										alSym("tbl"),
										alSym("i64"),
										[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_byte_strs"}},
									},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("i64->val"),
										[]any{alSym("or"), []any{alSym("+"), alSym("tbl"), []any{alSym("*"), alSym("b"), 24}}, 2},
									},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc_any", alSym("slen")}},
								[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
								[]any{
									alSym("sp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("sl")}, 5}},
								},
								[]any{alSym("bstr"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 8}},
								[]any{alSym("off"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
								[]any{
									alSym("src"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bstr")}, 2}, 16},
										alSym("off"),
									},
								},
							},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("oo"), 16}},
								[]any{alSym("i64->ptr"), alSym("src")},
								alSym("slen"),
							},
							[]any{alSym("ret"), alSym("out")},
						},
					},
				},
			},
			[]any{
				alSym("routine"),
				"rt_w1d_slice_to_symbol_long",
				[]any{[]any{alSym("sl"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_b_slice_to_string", alSym("sl")}}},
					[]any{alSym("tailcall"), "rt_b_string_to_symbol", alSym("s")},
				},
			},
			[]any{
				alSym("routine"),
				"rt_b_slice_to_symbol",
				[]any{[]any{alSym("sl"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("sl")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
						[]any{alSym("tailcall"), "rt_w1d_err_not_slice_val"},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, 248},
								200,
							},
							[]any{alSym("tailcall"), "rt_w1d_err_not_slice_val"},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("slen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 24}}},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("slen"), 512},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("bstr"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 8}},
										[]any{alSym("off"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
										[]any{
											alSym("src"),
											alSym("i64"),
											[]any{
												alSym("+"),
												[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bstr")}, 2}, 16},
												alSym("off"),
											},
										},
									},
									[]any{alSym("tailcall"), "rt_intern_buf_ptr", alSym("src"), alSym("slen")},
								},
								[]any{alSym("tailcall"), "rt_w1d_slice_to_symbol_long", alSym("sl")},
							},
						},
					},
				},
			},
		},
		[]any{
			alCons(alSym("__dec_a__"), xaAirRtW1dStrOrSlice(
				alSym("wa"),
				alSym("ta"),
				alSym("ba"),
				alSym("la"),
				alSym("sp"),
				alSym("bs"),
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_str"},
					[]any{alSym("ret"), []any{nil}},
				},
			)),
			alCons(alSym("__dec_b__"), xaAirRtW1dStrOrSlice(
				alSym("wb"),
				alSym("tb"),
				alSym("bb"),
				alSym("lb"),
				alSym("sp"),
				alSym("bs"),
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_str"},
					[]any{alSym("ret"), []any{nil}},
				},
			)),
		},
	)
}

// Short-span (< 16 B) overlapping word/byte equality checks for pointers `a`/`b` and length symbol `n`.
// local
func xaAirRtW1dShortEq(n any) any {
	return xaAirRtPalFfiSub(
		[]any{
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("__n__"), 8},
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
									[]any{alSym("load"), alSym("i64"), alSym("a"), []any{alSym("-"), alSym("__n__"), 8}},
									[]any{alSym("load"), alSym("i64"), alSym("b"), []any{alSym("-"), alSym("__n__"), 8}},
								},
							},
							0,
						},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("__n__"), 4},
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
										[]any{alSym("load"), alSym("i32"), alSym("a"), []any{alSym("-"), alSym("__n__"), 4}},
									},
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), alSym("b"), []any{alSym("-"), alSym("__n__"), 4}},
									},
								},
							},
							0,
						},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("__n__"), 2},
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
										[]any{alSym("load"), alSym("i16"), alSym("a"), []any{alSym("-"), alSym("__n__"), 2}},
									},
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i16"), alSym("b"), []any{alSym("-"), alSym("__n__"), 2}},
									},
								},
							},
							0,
						},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("__n__"), 1},
				[]any{
					alSym("ret"),
					[]any{
						alSym("select"),
						[]any{
							alSym("=="),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("a"), 0}},
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("b"), 0}},
						},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
			[]any{alSym("ret"), []any{alSym("true")}},
		},
		[]any{alCons(alSym("__n__"), n)},
	)
}

// x86-64 >= 16 B equality forms (16..32B SSE2, >= 64B AVX2 tailcall, prefix-first 32B SSE2 loop).
// local
func xaAirRtW1dEqX6416() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("<="), alSym("n"), 32},
			[]any{
				alSym("ret"),
				[]any{
					alSym("select"),
					[]any{
						alSym("=="),
						[]any{
							alSym("and"),
							[]any{
								alSym("vmask"),
								[]any{
									alSym("veq"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("a"), 0},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("b"), 0},
								},
							},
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
						},
						65535,
					},
					[]any{alSym("true")},
					[]any{nil},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym(">="), alSym("n"), 64},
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
			[]any{alSym("tailcall"), "rt_w1x_eq_bytes_avx_val", alSym("a"), alSym("b"), alSym("n")},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("a0"), alSym("ptr"), alSym("a")},
				[]any{alSym("b0"), alSym("ptr"), alSym("b")},
				[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), []any{alSym("-"), alSym("n"), 1}, 5}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("vmask"),
							[]any{
								alSym("veq"),
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("a"),
									[]any{alSym("-"), alSym("n"), 32},
								},
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("b"),
									[]any{alSym("-"), alSym("n"), 32},
								},
							},
						},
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
					},
					65535,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("while"),
				[]any{alSym(">"), alSym("k"), 0},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("vmask"),
								[]any{
									alSym("veq"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("a"), 0},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("b"), 0},
								},
							},
							[]any{
								alSym("vmask"),
								[]any{
									alSym("veq"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("a"), 16},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("b"), 16},
								},
							},
						},
						65535,
					},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{alSym("set!"), alSym("a"), []any{alSym("ptr+"), alSym("a"), 32}},
				[]any{alSym("set!"), alSym("b"), []any{alSym("ptr+"), alSym("b"), 32}},
				[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
			},
			[]any{alSym("ret"), []any{alSym("true")}},
		},
	}
}

// AArch64 NEON 16..32B return form and 32B/iter loop form for `a`/`b` and length `n`.
// local
func xaAirRtW1dEqA64Parts() any {
	return alCons([]any{
		alSym("ret"),
		[]any{
			alSym("select"),
			[]any{
				alSym("=="),
				[]any{
					alSym("vred"),
					alSym("max"),
					[]any{
						alSym("vadd"),
						[]any{
							alSym("veq"),
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("a"), 0},
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("b"), 0},
						},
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
				},
				-2,
			},
			[]any{alSym("true")},
			[]any{nil},
		},
	}, []any{
		alSym("let"),
		[]any{
			[]any{alSym("a0"), alSym("ptr"), alSym("a")},
			[]any{alSym("b0"), alSym("ptr"), alSym("b")},
			[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), []any{alSym("-"), alSym("n"), 1}, 5}},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{
					alSym("vred"),
					alSym("max"),
					[]any{
						alSym("vadd"),
						[]any{
							alSym("veq"),
							[]any{
								alSym("vload"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("a"),
								[]any{alSym("-"), alSym("n"), 32},
							},
							[]any{
								alSym("vload"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("b"),
								[]any{alSym("-"), alSym("n"), 32},
							},
						},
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
				},
				-2,
			},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("while"),
			[]any{alSym(">"), alSym("k"), 0},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("vred"),
						alSym("max"),
						[]any{
							alSym("vadd"),
							[]any{
								alSym("veq"),
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("a"), 0},
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("b"), 0},
							},
							[]any{
								alSym("veq"),
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("a"), 16},
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("b"), 16},
							},
						},
					},
					-2,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{alSym("set!"), alSym("a"), []any{alSym("ptr+"), alSym("a"), 32}},
			[]any{alSym("set!"), alSym("b"), []any{alSym("ptr+"), alSym("b"), 32}},
			[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
		},
		[]any{alSym("ret"), []any{alSym("true")}},
	})
}

// Part 3 of the Group C slice/string routine bundle (`rt_str_range_eq` .. `rt_str_range_to_sym`).
// local
func xaAirRtW1dSlicePart03() any {
	return xaAirRtPalFfiSub(
		[]any{
			[]any{
				alSym("routine"),
				"rt_str_range_eq",
				[]any{
					[]any{alSym("s"), alSym("val")},
					[]any{alSym("i"), alSym("val")},
					[]any{alSym("j"), alSym("val")},
					[]any{alSym("other"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("i")}},
						[]any{alSym("wj"), alSym("i64"), []any{alSym("val->i64"), alSym("j")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("wj"), 7}, 0},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("si"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
							[]any{alSym("sj"), alSym("i64"), []any{alSym("sar"), alSym("wj"), 3}},
							[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
							[]any{alSym("ts"), alSym("i64"), []any{alSym("and"), alSym("ws"), 7}},
							[]any{alSym("ba"), alSym("i64"), 0},
							[]any{alSym("slen"), alSym("i64"), 0},
						},
						alSym("__dec_s__"),
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("si"), 0},
								[]any{alSym(">"), alSym("si"), alSym("sj")},
								[]any{alSym(">"), alSym("sj"), alSym("slen")},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("other")}},
								[]any{alSym("to"), alSym("i64"), []any{alSym("and"), alSym("wo"), 7}},
								[]any{alSym("bb"), alSym("i64"), 0},
								[]any{alSym("lb"), alSym("i64"), 0},
							},
							alSym("__dec_o__"),
							[]any{
								alSym("let"),
								[]any{[]any{alSym("rlen"), alSym("i64"), []any{alSym("-"), alSym("sj"), alSym("si")}}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("rlen"), alSym("lb")},
									[]any{alSym("ret"), []any{nil}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
									[]any{
										alSym("call-void"),
										"rt_w1d_sb_charge",
										[]any{alSym("+"), 1, []any{alSym("shr"), alSym("rlen"), 6}},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("pa"), alSym("i64"), []any{alSym("+"), alSym("ba"), alSym("si")}}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("pa"), alSym("bb")},
										[]any{alSym("ret"), []any{alSym("true")}},
									},
									[]any{alSym("if"), []any{alSym("<"), alSym("rlen"), 16}, alSym("__short_eq__")},
									[]any{
										alSym("ret"),
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{
													alSym("call"),
													"rt_w1d_eq_bytes_raw",
													alSym("pa"),
													alSym("rlen"),
													alSym("bb"),
													alSym("lb"),
												},
												0,
											},
											[]any{alSym("true")},
											[]any{nil},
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
				"rt_str_range_to_str",
				[]any{
					[]any{alSym("s"), alSym("val")},
					[]any{alSym("i"), alSym("val")},
					[]any{alSym("j"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("i")}},
						[]any{alSym("wj"), alSym("i64"), []any{alSym("val->i64"), alSym("j")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("wj"), 7}, 0},
						},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("si"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
							[]any{alSym("sj"), alSym("i64"), []any{alSym("sar"), alSym("wj"), 3}},
							[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
							[]any{alSym("ts"), alSym("i64"), []any{alSym("and"), alSym("ws"), 7}},
							[]any{alSym("slen"), alSym("i64"), 0},
							[]any{alSym("is_slice"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ts"), 2},
							[]any{
								alSym("set!"),
								alSym("slen"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 2}},
									8,
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("ts"), 5},
									[]any{
										alSym("=="),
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
										200,
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("set!"),
										alSym("slen"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 5}},
											24,
										},
									},
									[]any{alSym("set!"), alSym("is_slice"), 1},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_err_not_str"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("si"), 0},
								[]any{alSym(">"), alSym("si"), alSym("sj")},
								[]any{alSym(">"), alSym("sj"), alSym("slen")},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("rlen"), alSym("i64"), []any{alSym("-"), alSym("sj"), alSym("si")}}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("rlen"), 0},
								[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc_any", alSym("rlen")}},
									[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
									[]any{alSym("src"), alSym("i64"), 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("is_slice"), 0},
									[]any{
										alSym("set!"),
										alSym("src"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2},
											[]any{alSym("+"), 16, alSym("si")},
										},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("sp"),
												alSym("ptr"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 5}},
											},
											[]any{alSym("bstr"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 8}},
											[]any{alSym("off"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
										},
										[]any{
											alSym("set!"),
											alSym("src"),
											[]any{
												alSym("+"),
												[]any{
													alSym("+"),
													[]any{alSym("-"), []any{alSym("val->i64"), alSym("bstr")}, 2},
													[]any{alSym("+"), 16, alSym("off")},
												},
												alSym("si"),
											},
										},
									},
								},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("oo"), 16}},
									[]any{alSym("i64->ptr"), alSym("src")},
									alSym("rlen"),
								},
								[]any{alSym("ret"), alSym("out")},
							},
						},
					},
				},
			},
			[]any{
				alSym("routine"),
				"rt_w1d_str_range_to_sym_long",
				[]any{
					[]any{alSym("s"), alSym("val")},
					[]any{alSym("i"), alSym("val")},
					[]any{alSym("j"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tmp"),
							alSym("val"),
							[]any{alSym("call"), "rt_str_range_to_str", alSym("s"), alSym("i"), alSym("j")},
						},
					},
					[]any{alSym("tailcall"), "rt_b_string_to_symbol", alSym("tmp")},
				},
			},
			[]any{
				alSym("routine"),
				"rt_str_range_to_sym",
				[]any{
					[]any{alSym("s"), alSym("val")},
					[]any{alSym("i"), alSym("val")},
					[]any{alSym("j"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("i")}},
						[]any{alSym("wj"), alSym("i64"), []any{alSym("val->i64"), alSym("j")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("wj"), 7}, 0},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("si"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
							[]any{alSym("sj"), alSym("i64"), []any{alSym("sar"), alSym("wj"), 3}},
							[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
							[]any{alSym("ts"), alSym("i64"), []any{alSym("and"), alSym("ws"), 7}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ts"), 2},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("slen"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 2}},
											8,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("si"), 0},
										[]any{alSym(">"), alSym("si"), alSym("sj")},
										[]any{alSym(">"), alSym("sj"), alSym("slen")},
									},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("rlen"), alSym("i64"), []any{alSym("-"), alSym("sj"), alSym("si")}}},
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("rlen"), 512},
										[]any{
											alSym("tailcall"),
											"rt_intern_buf_ptr",
											[]any{alSym("+"), []any{alSym("+"), alSym("ws"), 14}, alSym("si")},
											alSym("rlen"),
										},
										[]any{alSym("tailcall"), "rt_w1d_str_range_to_sym_long", alSym("s"), alSym("i"), alSym("j")},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("ts"), 5},
								[]any{
									alSym("=="),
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
									200,
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 5}}},
									[]any{alSym("slen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 24}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("si"), 0},
										[]any{alSym(">"), alSym("si"), alSym("sj")},
										[]any{alSym(">"), alSym("sj"), alSym("slen")},
									},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("rlen"), alSym("i64"), []any{alSym("-"), alSym("sj"), alSym("si")}}},
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("rlen"), 512},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("bstr"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 8}},
												[]any{alSym("off"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
											},
											[]any{
												alSym("tailcall"),
												"rt_intern_buf_ptr",
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{alSym("-"), []any{alSym("val->i64"), alSym("bstr")}, 2},
														[]any{alSym("+"), 16, alSym("off")},
													},
													alSym("si"),
												},
												alSym("rlen"),
											},
										},
										[]any{alSym("tailcall"), "rt_w1d_str_range_to_sym_long", alSym("s"), alSym("i"), alSym("j")},
									},
								},
							},
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
					},
				},
			},
		},
		[]any{
			alCons(alSym("__dec_s__"), xaAirRtW1dStrOrSlice(
				alSym("ws"),
				alSym("ts"),
				alSym("ba"),
				alSym("slen"),
				alSym("sp"),
				alSym("bstr"),
				[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
			)),
			alCons(alSym("__dec_o__"), xaAirRtW1dStrOrSlice(
				alSym("wo"),
				alSym("to"),
				alSym("bb"),
				alSym("lb"),
				alSym("sp2"),
				alSym("bstr2"),
				[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
			)),
			alCons(alSym("__short_eq__"), alCons(alSym("let"), alCons([]any{
				[]any{alSym("a"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa")}},
				[]any{alSym("b"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("bb")}},
			}, xaAirRtW1dShortEq(alSym("rlen"))))),
		},
	)
}

// Part 4a of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
// `rt_b_string_eq_at`, with straight-line 16..32B and prefix-first 32B SSE2/NEON matching.
// local
func xaAirRtW1dSlicePart04a() any {
	a64 := xaAirRtW1dEqA64Parts()
	return xaAirRtPalFfiSub(
		[]any{
			[]any{
				alSym("routine"),
				"rt_b_string_eq_at",
				[]any{
					[]any{alSym("s"), alSym("val")},
					[]any{alSym("idx"), alSym("val")},
					[]any{alSym("sub"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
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
							alSym("or"),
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
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						},
						[]any{alSym("tailcall"), "rt_w1d_string_eq_at_full", alSym("s"), alSym("idx"), alSym("sub")},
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
							alSym("let"),
							[]any{
								[]any{
									alSym("a"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), []any{alSym("+"), alSym("i"), 14}}},
								},
								[]any{alSym("b"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wsub"), 14}}},
							},
							[]any{alSym("if"), []any{alSym("<"), alSym("n"), 16}, alSym("__short_eq__")},
							[]any{alSym("impl"), alSym("__x64__"), alSym("__a64__")},
							[]any{
								alSym("tailcall"),
								"rt_w1d_eq_bytes_val",
								[]any{alSym("+"), alSym("ws"), []any{alSym("+"), alSym("i"), 14}},
								alSym("n"),
								[]any{alSym("+"), alSym("wsub"), 14},
								alSym("n"),
							},
						},
					},
				},
			},
		},
		[]any{
			alCons(alSym("__short_eq__"), alCons(alSym("progn"), xaAirRtW1dShortEq(alSym("n")))),
			alCons(alSym("__x64__"), alCons(alSym("x86-64"), xaAirRtW1dEqX6416())),
			alCons(alSym("__a64__"), []any{
				alSym("aarch64"),
				[]any{alSym("if"), []any{alSym("<="), alSym("n"), 32}, alHead(a64)},
				alTail(a64),
			}),
		},
	)
}

// Part 4b of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
// `rt_w1d_eq_bytes_val`, with straight-line 16..32B and prefix-first 32B SSE2/NEON matching.
// local
func xaAirRtW1dSlicePart04b() any {
	a64 := xaAirRtW1dEqA64Parts()
	short := alCons(alSym("let"), alCons([]any{
		[]any{alSym("a"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa")}},
		[]any{alSym("b"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb")}},
	}, xaAirRtW1dShortEq(alSym("n"))))
	return xaAirRtPalFfiSub(
		[]any{
			[]any{
				alSym("routine"),
				"rt_w1d_eq_bytes_val",
				[]any{
					[]any{alSym("pa"), alSym("i64")},
					[]any{alSym("n"), alSym("i64")},
					[]any{alSym("pb"), alSym("i64")},
					[]any{alSym("lb"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("impl"),
					[]any{
						alSym("x86-64"),
						[]any{alSym("if"), []any{alSym("!="), alSym("n"), alSym("lb")}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("pa"), alSym("pb")},
							[]any{alSym("ret"), []any{alSym("true")}},
						},
						[]any{alSym("if"), []any{alSym(">="), alSym("n"), 16}, alSym("__x64_let__")},
						alSym("__short_eq__"),
					},
					[]any{
						alSym("aarch64"),
						[]any{alSym("if"), []any{alSym("!="), alSym("n"), alSym("lb")}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("pa"), alSym("pb")},
							[]any{alSym("ret"), []any{alSym("true")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("n"), 16},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("a"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa")}},
									[]any{alSym("b"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb")}},
								},
								[]any{alSym("if"), []any{alSym(">="), alSym("n"), 32}, alSym("__a64_32__")},
								alSym("__a64_16__"),
							},
						},
						alSym("__short_eq__"),
					},
					[]any{
						alSym("portable"),
						[]any{
							alSym("ret"),
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{alSym("call"), "rt_w1d_eq_bytes_raw", alSym("pa"), alSym("n"), alSym("pb"), alSym("lb")},
									0,
								},
								[]any{alSym("true")},
								[]any{nil},
							},
						},
					},
				},
			},
		},
		[]any{
			alCons(alSym("__short_eq__"), short),
			alCons(alSym("__x64_let__"), alCons(alSym("let"), alCons([]any{
				[]any{alSym("a"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pa")}},
				[]any{alSym("b"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("pb")}},
			}, xaAirRtW1dEqX6416()))),
			alCons(alSym("__a64_32__"), alTail(a64)),
			alCons(alSym("__a64_16__"), alHead(a64)),
		},
	)
}

// Part 5 of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
// `rt_w1d_string_eq_at_full` .. `rt_w1d_sfind_verify_resume` (4 routines), verbatim in template order.
// local
func xaAirRtW1dSlicePart05() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_string_eq_at_full",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("sub"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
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
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("wsub"), 7}, 2},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ti"), alSym("i64"), []any{alSym("and"), alSym("wi"), 7}}},
					[]any{alSym("if"), []any{alSym("=="), alSym("ti"), 6}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("ti"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_err_not_num"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 2}},
								8,
							},
						},
						[]any{
							alSym("sublen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wsub"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("i"), 0},
							[]any{alSym(">"), []any{alSym("+"), alSym("i"), alSym("sublen")}, alSym("slen")},
						},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("sublen"), 6}},
						},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("call"),
									"rt_w1d_eq_bytes_raw",
									[]any{alSym("+"), []any{alSym("+"), []any{alSym("-"), alSym("ws"), 2}, 16}, alSym("i")},
									alSym("sublen"),
									[]any{alSym("+"), []any{alSym("-"), alSym("wsub"), 2}, 16},
									alSym("sublen"),
								},
								0,
							},
							[]any{alSym("true")},
							[]any{nil},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_string_find_sb",
			[]any{
				[]any{alSym("hay"), alSym("val")},
				[]any{alSym("needle"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hay")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("needle")}},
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
					[]any{
						alSym("si"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("start")}, 3},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("si"), 0}, []any{alSym("set!"), alSym("si"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("nlen"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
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
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("lim"), alSym("i64"), []any{alSym("-"), alSym("hlen"), alSym("nlen")}}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("si"), alSym("lim")},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
							[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("c0"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("wn")}, 14},
								},
							},
							[]any{alSym("pos"), alSym("i64"), alSym("si")},
						},
						[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
						[]any{
							alSym("while"),
							[]any{alSym("<="), alSym("pos"), alSym("lim")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("hp1"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("hay")}, 14}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), alSym("hp1"), alSym("pos")},
										},
										alSym("c0"),
									},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("pos"), 63}, 0},
											[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
										},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("k"), alSym("i64"), 1}, []any{alSym("ok"), alSym("i64"), 1}},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("k"), alSym("nlen")},
											[]any{
												alSym("if"),
												[]any{alSym("=="), []any{alSym("and"), alSym("k"), 63}, 0},
												[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("hp2"),
														alSym("ptr"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("hay")}, 14}},
													},
													[]any{
														alSym("np2"),
														alSym("ptr"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("needle")}, 14}},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i8"), alSym("hp2"), []any{alSym("+"), alSym("pos"), alSym("k")}},
														},
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("np2"), alSym("k")}},
													},
													[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
												},
											},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("ok"), 0},
											[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
										},
										[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
										[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
									},
								},
							},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sfind_tail",
			[]any{
				[]any{alSym("hp"), alSym("ptr")},
				[]any{alSym("np"), alSym("ptr")},
				[]any{alSym("si"), alSym("i64")},
				[]any{alSym("lim"), alSym("i64")},
				[]any{alSym("nlen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("li"), alSym("i64"), []any{alSym("-"), alSym("nlen"), 1}},
					[]any{
						alSym("c0"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("np"), 0}},
					},
					[]any{
						alSym("clast"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("np"), alSym("li")}},
					},
					[]any{alSym("pos"), alSym("i64"), alSym("si")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<="), alSym("pos"), alSym("lim")},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{
								alSym("=="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("hp"), alSym("pos")}},
								alSym("c0"),
							},
							[]any{
								alSym("=="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), alSym("hp"), []any{alSym("+"), alSym("pos"), alSym("li")}},
								},
								alSym("clast"),
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("li"), 1},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_sfind_verify_resume",
								alSym("hp"),
								alSym("np"),
								alSym("pos"),
								alSym("lim"),
								[]any{alSym("+"), alSym("li"), 1},
								1,
								1,
							},
						},
					},
					[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sfind_verify_resume",
			[]any{
				[]any{alSym("hp"), alSym("ptr")},
				[]any{alSym("np"), alSym("ptr")},
				[]any{alSym("pos"), alSym("i64")},
				[]any{alSym("lim"), alSym("i64")},
				[]any{alSym("nlen"), alSym("i64")},
				[]any{alSym("m_in"), alSym("i64")},
				[]any{alSym("step"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("last_idx"), alSym("i64"), []any{alSym("-"), alSym("nlen"), 1}},
					[]any{alSym("mm"), alSym("i64"), alSym("m_in")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("mm"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cand"),
								alSym("ptr"),
								[]any{
									alSym("ptr+"),
									alSym("hp"),
									[]any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("mm")}},
								},
							},
							[]any{alSym("j"), alSym("i64"), 1},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("<="), []any{alSym("+"), alSym("j"), 8}, alSym("last_idx")},
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), alSym("cand"), alSym("j")},
									[]any{alSym("load"), alSym("i64"), alSym("np"), alSym("j")},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("<="), []any{alSym("+"), alSym("j"), 4}, alSym("last_idx")},
								[]any{
									alSym("=="),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), alSym("cand"), alSym("j")},
									},
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("np"), alSym("j")}},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 4}},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("<"), alSym("j"), alSym("last_idx")},
								[]any{
									alSym("=="),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("cand"), alSym("j")}},
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("np"), alSym("j")}},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("j"), alSym("last_idx")},
							[]any{
								alSym("ret"),
								[]any{
									alSym("fix-word"),
									[]any{
										alSym("shl"),
										[]any{
											alSym("-"),
											[]any{alSym("ptr->i64"), alSym("cand")},
											[]any{alSym("ptr->i64"), alSym("hp")},
										},
										3,
									},
								},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("mm"),
						[]any{alSym("and"), alSym("mm"), []any{alSym("-"), alSym("mm"), 1}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("pos"), alSym("step")}}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("nxt"), alSym("lim")},
						[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("span"), alSym("i64"), []any{alSym("-"), alSym("lim"), alSym("nxt")}}},
						[]any{
							alSym("impl"),
							[]any{
								alSym("x86-64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">="), alSym("span"), 31},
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
									[]any{
										alSym("tailcall"),
										"rt_w1d_sfind_avx2",
										alSym("hp"),
										alSym("np"),
										alSym("nxt"),
										alSym("lim"),
										alSym("nlen"),
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("span"), 15},
									[]any{
										alSym("tailcall"),
										"rt_w1d_sfind_sse2",
										alSym("hp"),
										alSym("np"),
										alSym("nxt"),
										alSym("lim"),
										alSym("nlen"),
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("span"), 7},
									[]any{
										alSym("tailcall"),
										"rt_w1d_sfind_tail8",
										alSym("hp"),
										alSym("np"),
										alSym("nxt"),
										alSym("lim"),
										alSym("nlen"),
									},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_sfind_tail",
									alSym("hp"),
									alSym("np"),
									alSym("nxt"),
									alSym("lim"),
									alSym("nlen"),
								},
							},
							[]any{
								alSym("aarch64"),
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("span"), 15},
									[]any{
										alSym("tailcall"),
										"rt_w1d_sfind_neon",
										alSym("hp"),
										alSym("np"),
										alSym("nxt"),
										alSym("lim"),
										alSym("nlen"),
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("span"), 7},
									[]any{
										alSym("tailcall"),
										"rt_w1d_sfind_tail8",
										alSym("hp"),
										alSym("np"),
										alSym("nxt"),
										alSym("lim"),
										alSym("nlen"),
									},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_sfind_tail",
									alSym("hp"),
									alSym("np"),
									alSym("nxt"),
									alSym("lim"),
									alSym("nlen"),
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("tailcall"),
									"rt_w1d_sfind_tail",
									alSym("hp"),
									alSym("np"),
									alSym("nxt"),
									alSym("lim"),
									alSym("nlen"),
								},
							},
						},
					},
				},
			},
		},
	}
}

// Part 6a of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
// `rt_w1d_sfind_sse2` (moved `rt_w1d_sfind_tail8` to xa-air-rt-w1d-poly-part-20 to keep shard LOC < 3000).
// local
func xaAirRtW1dSlicePart06a() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sfind_sse2",
			[]any{
				[]any{alSym("hp"), alSym("ptr")},
				[]any{alSym("np"), alSym("ptr")},
				[]any{alSym("si"), alSym("i64")},
				[]any{alSym("lim"), alSym("i64")},
				[]any{alSym("nlen"), alSym("i64")},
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
						[]any{alSym("<"), []any{alSym("-"), alSym("lim"), alSym("si")}, 15},
						[]any{
							alSym("if"),
							[]any{alSym(">="), []any{alSym("-"), alSym("lim"), alSym("si")}, 7},
							[]any{
								alSym("tailcall"),
								"rt_w1d_sfind_tail8",
								alSym("hp"),
								alSym("np"),
								alSym("si"),
								alSym("lim"),
								alSym("nlen"),
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_sfind_tail",
								alSym("hp"),
								alSym("np"),
								alSym("si"),
								alSym("lim"),
								alSym("nlen"),
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cur0"), alSym("ptr"), []any{alSym("ptr+"), alSym("hp"), alSym("si")}},
							[]any{
								alSym("cur1"),
								alSym("ptr"),
								[]any{alSym("ptr+"), alSym("cur0"), []any{alSym("-"), alSym("nlen"), 1}},
							},
							[]any{
								alSym("end16"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("hp")}, []any{alSym("-"), alSym("lim"), 15}},
							},
							[]any{
								alSym("vc0"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{
									alSym("vbcast"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("np"), 0}},
								},
							},
							[]any{
								alSym("vcl"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{
									alSym("vbcast"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), alSym("np"), []any{alSym("-"), alSym("nlen"), 1}},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("u<="),
								[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("cur0")}, 16},
								alSym("end16"),
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("end32"), alSym("i64"), []any{alSym("-"), alSym("end16"), 16}}},
								[]any{
									alSym("while"),
									[]any{alSym("u<="), []any{alSym("ptr->i64"), alSym("cur0")}, alSym("end32")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("m0"),
												alSym("i64"),
												[]any{
													alSym("and"),
													[]any{
														alSym("vmask"),
														[]any{
															alSym("veq"),
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cur0"), 0},
															alSym("vc0"),
														},
													},
													[]any{
														alSym("vmask"),
														[]any{
															alSym("veq"),
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cur1"), 0},
															alSym("vcl"),
														},
													},
												},
											},
											[]any{
												alSym("m1"),
												alSym("i64"),
												[]any{
													alSym("and"),
													[]any{
														alSym("vmask"),
														[]any{
															alSym("veq"),
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cur0"), 16},
															alSym("vc0"),
														},
													},
													[]any{
														alSym("vmask"),
														[]any{
															alSym("veq"),
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cur1"), 16},
															alSym("vcl"),
														},
													},
												},
											},
											[]any{
												alSym("m"),
												alSym("i64"),
												[]any{alSym("or"), alSym("m0"), []any{alSym("shl"), alSym("m1"), 16}},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("m"), 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("pos"),
														alSym("i64"),
														[]any{
															alSym("-"),
															[]any{alSym("ptr->i64"), alSym("cur0")},
															[]any{alSym("ptr->i64"), alSym("hp")},
														},
													},
													[]any{
														alSym("nl"),
														alSym("i64"),
														[]any{
															alSym("+"),
															[]any{
																alSym("-"),
																[]any{alSym("ptr->i64"), alSym("cur1")},
																[]any{alSym("ptr->i64"), alSym("cur0")},
															},
															1,
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("nl"), 2},
													[]any{
														alSym("ret"),
														[]any{
															alSym("fix-word"),
															[]any{alSym("shl"), []any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("m")}}, 3},
														},
													},
												},
												[]any{
													alSym("tailcall"),
													"rt_w1d_sfind_verify_resume",
													alSym("hp"),
													alSym("np"),
													alSym("pos"),
													[]any{alSym("+"), []any{alSym("-"), alSym("end32"), []any{alSym("ptr->i64"), alSym("hp")}}, 31},
													alSym("nl"),
													alSym("m"),
													32,
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("cur0"), []any{alSym("ptr+"), alSym("cur0"), 32}},
									[]any{alSym("set!"), alSym("cur1"), []any{alSym("ptr+"), alSym("cur1"), 32}},
								},
								[]any{alSym("set!"), alSym("end16"), []any{alSym("+"), alSym("end32"), 16}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<="), []any{alSym("ptr->i64"), alSym("cur0")}, alSym("end16")},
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
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cur0"), 0},
													alSym("vc0"),
												},
											},
											[]any{
												alSym("vmask"),
												[]any{
													alSym("veq"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cur1"), 0},
													alSym("vcl"),
												},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("m"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("pos"),
												alSym("i64"),
												[]any{
													alSym("-"),
													[]any{alSym("ptr->i64"), alSym("cur0")},
													[]any{alSym("ptr->i64"), alSym("hp")},
												},
											},
											[]any{
												alSym("nl"),
												alSym("i64"),
												[]any{
													alSym("+"),
													[]any{
														alSym("-"),
														[]any{alSym("ptr->i64"), alSym("cur1")},
														[]any{alSym("ptr->i64"), alSym("cur0")},
													},
													1,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("nl"), 2},
											[]any{
												alSym("ret"),
												[]any{
													alSym("fix-word"),
													[]any{alSym("shl"), []any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("m")}}, 3},
												},
											},
										},
										[]any{
											alSym("tailcall"),
											"rt_w1d_sfind_verify_resume",
											alSym("hp"),
											alSym("np"),
											alSym("pos"),
											[]any{alSym("+"), []any{alSym("-"), alSym("end16"), []any{alSym("ptr->i64"), alSym("hp")}}, 15},
											alSym("nl"),
											alSym("m"),
											16,
										},
									},
								},
								[]any{alSym("set!"), alSym("cur0"), []any{alSym("ptr+"), alSym("cur0"), 16}},
								[]any{alSym("set!"), alSym("cur1"), []any{alSym("ptr+"), alSym("cur1"), 16}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("pos"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{alSym("ptr->i64"), alSym("cur0")},
										[]any{alSym("ptr->i64"), alSym("hp")},
									},
								},
								[]any{
									alSym("last"),
									alSym("i64"),
									[]any{alSym("-"), alSym("end16"), []any{alSym("ptr->i64"), alSym("hp")}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("pos"), []any{alSym("+"), alSym("last"), 15}},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("nl"),
											alSym("i64"),
											[]any{
												alSym("+"),
												[]any{
													alSym("-"),
													[]any{alSym("ptr->i64"), alSym("cur1")},
													[]any{alSym("ptr->i64"), alSym("cur0")},
												},
												1,
											},
										},
										[]any{
											alSym("hm"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_simd_hmask"}}},
										},
										[]any{
											alSym("m"),
											alSym("i64"),
											[]any{
												alSym("and"),
												[]any{
													alSym("and"),
													[]any{
														alSym("vmask"),
														[]any{
															alSym("veq"),
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("hp"), alSym("last")},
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
																[]any{alSym("+"), alSym("last"), []any{alSym("-"), alSym("nl"), 1}},
															},
															alSym("vcl"),
														},
													},
												},
												[]any{
													alSym("load"),
													alSym("i64"),
													alSym("hm"),
													[]any{alSym("shl"), []any{alSym("-"), alSym("pos"), alSym("last")}, 3},
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("m"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("nl"), 2},
												[]any{
													alSym("ret"),
													[]any{
														alSym("fix-word"),
														[]any{alSym("shl"), []any{alSym("+"), alSym("last"), []any{alSym("ctz"), alSym("m")}}, 3},
													},
												},
											},
											[]any{
												alSym("tailcall"),
												"rt_w1d_sfind_verify_resume",
												alSym("hp"),
												alSym("np"),
												alSym("last"),
												[]any{alSym("+"), alSym("last"), 15},
												alSym("nl"),
												alSym("m"),
												16,
											},
										},
									},
								},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("tailcall"),
						"rt_w1d_sfind_tail",
						alSym("hp"),
						alSym("np"),
						alSym("si"),
						alSym("lim"),
						alSym("nlen"),
					},
				},
			},
		},
	}
}

// Part 6b of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
// `rt_w1d_sfind_avx2` .. `rt_w1d_sfind_swar` (3 routines), verbatim in template order.
// local
func xaAirRtW1dSlicePart06b() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sfind_avx2",
			[]any{
				[]any{alSym("hp"), alSym("ptr")},
				[]any{alSym("np"), alSym("ptr")},
				[]any{alSym("si"), alSym("i64")},
				[]any{alSym("lim"), alSym("i64")},
				[]any{alSym("nlen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cur0"), alSym("ptr"), []any{alSym("ptr+"), alSym("hp"), alSym("si")}},
							[]any{
								alSym("cur1"),
								alSym("ptr"),
								[]any{alSym("ptr+"), alSym("cur0"), []any{alSym("-"), alSym("nlen"), 1}},
							},
							[]any{
								alSym("end32"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("hp")}, []any{alSym("-"), alSym("lim"), 31}},
							},
							[]any{
								alSym("vc0"),
								[]any{alSym("vec"), alSym("i8"), 32},
								[]any{
									alSym("vbcast"),
									[]any{alSym("vec"), alSym("i8"), 32},
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("np"), 0}},
								},
							},
							[]any{
								alSym("vcl"),
								[]any{alSym("vec"), alSym("i8"), 32},
								[]any{
									alSym("vbcast"),
									[]any{alSym("vec"), alSym("i8"), 32},
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), alSym("np"), []any{alSym("-"), alSym("nlen"), 1}},
									},
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u<="), []any{alSym("ptr->i64"), alSym("cur0")}, alSym("end32")},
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
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("cur0"), 0},
													alSym("vc0"),
												},
											},
											[]any{
												alSym("vmask"),
												[]any{
													alSym("veq"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("cur1"), 0},
													alSym("vcl"),
												},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("m"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("vzeroupper")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("pos"),
													alSym("i64"),
													[]any{
														alSym("-"),
														[]any{alSym("ptr->i64"), alSym("cur0")},
														[]any{alSym("ptr->i64"), alSym("hp")},
													},
												},
												[]any{
													alSym("nl"),
													alSym("i64"),
													[]any{
														alSym("+"),
														[]any{
															alSym("-"),
															[]any{alSym("ptr->i64"), alSym("cur1")},
															[]any{alSym("ptr->i64"), alSym("cur0")},
														},
														1,
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("nl"), 2},
												[]any{
													alSym("ret"),
													[]any{
														alSym("fix-word"),
														[]any{alSym("shl"), []any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("m")}}, 3},
													},
												},
											},
											[]any{
												alSym("tailcall"),
												"rt_w1d_sfind_verify_resume",
												alSym("hp"),
												alSym("np"),
												alSym("pos"),
												[]any{alSym("+"), []any{alSym("-"), alSym("end32"), []any{alSym("ptr->i64"), alSym("hp")}}, 31},
												alSym("nl"),
												alSym("m"),
												32,
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("cur0"), []any{alSym("ptr+"), alSym("cur0"), 32}},
							[]any{alSym("set!"), alSym("cur1"), []any{alSym("ptr+"), alSym("cur1"), 32}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("pos"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{alSym("ptr->i64"), alSym("cur0")},
										[]any{alSym("ptr->i64"), alSym("hp")},
									},
								},
								[]any{
									alSym("last"),
									alSym("i64"),
									[]any{alSym("-"), alSym("end32"), []any{alSym("ptr->i64"), alSym("hp")}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("pos"), []any{alSym("+"), alSym("last"), 31}},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("nl"),
											alSym("i64"),
											[]any{
												alSym("+"),
												[]any{
													alSym("-"),
													[]any{alSym("ptr->i64"), alSym("cur1")},
													[]any{alSym("ptr->i64"), alSym("cur0")},
												},
												1,
											},
										},
										[]any{
											alSym("hm"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_simd_hmask"}}},
										},
										[]any{
											alSym("m"),
											alSym("i64"),
											[]any{
												alSym("and"),
												[]any{
													alSym("and"),
													[]any{
														alSym("vmask"),
														[]any{
															alSym("veq"),
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 32}, alSym("hp"), alSym("last")},
															alSym("vc0"),
														},
													},
													[]any{
														alSym("vmask"),
														[]any{
															alSym("veq"),
															[]any{
																alSym("vload"),
																[]any{alSym("vec"), alSym("i8"), 32},
																alSym("hp"),
																[]any{alSym("+"), alSym("last"), []any{alSym("-"), alSym("nl"), 1}},
															},
															alSym("vcl"),
														},
													},
												},
												[]any{
													alSym("load"),
													alSym("i64"),
													alSym("hm"),
													[]any{alSym("shl"), []any{alSym("-"), alSym("pos"), alSym("last")}, 3},
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("m"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("vzeroupper")},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("nl"), 2},
												[]any{
													alSym("ret"),
													[]any{
														alSym("fix-word"),
														[]any{alSym("shl"), []any{alSym("+"), alSym("last"), []any{alSym("ctz"), alSym("m")}}, 3},
													},
												},
											},
											[]any{
												alSym("tailcall"),
												"rt_w1d_sfind_verify_resume",
												alSym("hp"),
												alSym("np"),
												alSym("last"),
												[]any{alSym("+"), alSym("last"), 31},
												alSym("nl"),
												alSym("m"),
												32,
											},
										},
									},
								},
							},
							[]any{alSym("vzeroupper")},
							[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("tailcall"),
						"rt_w1d_sfind_tail",
						alSym("hp"),
						alSym("np"),
						alSym("si"),
						alSym("lim"),
						alSym("nlen"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sfind_neon",
			[]any{
				[]any{alSym("hp"), alSym("ptr")},
				[]any{alSym("np"), alSym("ptr")},
				[]any{alSym("si"), alSym("i64")},
				[]any{alSym("lim"), alSym("i64")},
				[]any{alSym("nlen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), []any{alSym("-"), alSym("lim"), alSym("si")}, 15},
						[]any{
							alSym("tailcall"),
							"rt_w1d_sfind_tail",
							alSym("hp"),
							alSym("np"),
							alSym("si"),
							alSym("lim"),
							alSym("nlen"),
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cur0"), alSym("ptr"), []any{alSym("ptr+"), alSym("hp"), alSym("si")}},
							[]any{
								alSym("cur1"),
								alSym("ptr"),
								[]any{alSym("ptr+"), alSym("cur0"), []any{alSym("-"), alSym("nlen"), 1}},
							},
							[]any{
								alSym("end0"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("hp")}, []any{alSym("-"), alSym("lim"), 15}},
							},
							[]any{
								alSym("vc0"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{
									alSym("vbcast"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("np"), 0}},
								},
							},
							[]any{
								alSym("vcl"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{
									alSym("vbcast"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), alSym("np"), []any{alSym("-"), alSym("nlen"), 1}},
									},
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u<="), []any{alSym("ptr->i64"), alSym("cur0")}, alSym("end0")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("e0"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{
											alSym("veq"),
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cur0"), 0},
											alSym("vc0"),
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("vred"), alSym("min"), alSym("e0")}, 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("m"),
												alSym("i64"),
												[]any{
													alSym("and"),
													[]any{alSym("vmask"), alSym("e0")},
													[]any{
														alSym("vmask"),
														[]any{
															alSym("veq"),
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cur1"), 0},
															alSym("vcl"),
														},
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("m"), 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("pos"),
														alSym("i64"),
														[]any{
															alSym("-"),
															[]any{alSym("ptr->i64"), alSym("cur0")},
															[]any{alSym("ptr->i64"), alSym("hp")},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("nlen"), 2},
													[]any{
														alSym("ret"),
														[]any{
															alSym("fix-word"),
															[]any{alSym("shl"), []any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("m")}}, 3},
														},
													},
												},
												[]any{
													alSym("tailcall"),
													"rt_w1d_sfind_verify_resume",
													alSym("hp"),
													alSym("np"),
													alSym("pos"),
													alSym("lim"),
													alSym("nlen"),
													alSym("m"),
													16,
												},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("cur0"), []any{alSym("ptr+"), alSym("cur0"), 16}},
							[]any{alSym("set!"), alSym("cur1"), []any{alSym("ptr+"), alSym("cur1"), 16}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("pos"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{alSym("ptr->i64"), alSym("cur0")},
										[]any{alSym("ptr->i64"), alSym("hp")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("pos"), alSym("lim")},
								[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_sfind_tail",
								alSym("hp"),
								alSym("np"),
								alSym("pos"),
								alSym("lim"),
								alSym("nlen"),
							},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("tailcall"),
						"rt_w1d_sfind_tail",
						alSym("hp"),
						alSym("np"),
						alSym("si"),
						alSym("lim"),
						alSym("nlen"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sfind_swar",
			[]any{
				[]any{alSym("hp"), alSym("ptr")},
				[]any{alSym("np"), alSym("ptr")},
				[]any{alSym("si"), alSym("i64")},
				[]any{alSym("lim"), alSym("i64")},
				[]any{alSym("nlen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("last_idx"), alSym("i64"), []any{alSym("-"), alSym("nlen"), 1}},
					[]any{
						alSym("c0"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("np"), 0}},
					},
					[]any{
						alSym("clast"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), alSym("np"), alSym("last_idx")},
						},
					},
					[]any{alSym("ones"), alSym("i64"), 72340172838076673},
					[]any{alSym("highs"), alSym("i64"), -9187201950435737472},
					[]any{alSym("pat0"), alSym("i64"), []any{alSym("*"), alSym("c0"), alSym("ones")}},
					[]any{alSym("patl"), alSym("i64"), []any{alSym("*"), alSym("clast"), alSym("ones")}},
					[]any{alSym("swar_lim"), alSym("i64"), []any{alSym("-"), alSym("lim"), 7}},
					[]any{alSym("pos"), alSym("i64"), alSym("si")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<="), alSym("pos"), alSym("swar_lim")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("x0"),
								alSym("i64"),
								[]any{
									alSym("xor"),
									[]any{alSym("load"), alSym("i64"), alSym("hp"), alSym("pos")},
									alSym("pat0"),
								},
							},
							[]any{
								alSym("hz0"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{
										alSym("and"),
										[]any{alSym("-"), alSym("x0"), alSym("ones")},
										[]any{alSym("xor"), alSym("x0"), -1},
									},
									alSym("highs"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("hz0"), 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("x1"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{
												alSym("load"),
												alSym("i64"),
												alSym("hp"),
												[]any{alSym("+"), alSym("pos"), alSym("last_idx")},
											},
											alSym("patl"),
										},
									},
									[]any{
										alSym("hz"),
										alSym("i64"),
										[]any{
											alSym("and"),
											alSym("hz0"),
											[]any{
												alSym("and"),
												[]any{
													alSym("and"),
													[]any{alSym("-"), alSym("x1"), alSym("ones")},
													[]any{alSym("xor"), alSym("x1"), -1},
												},
												alSym("highs"),
											},
										},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("!="), alSym("hz"), 0},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("off"), alSym("i64"), []any{alSym("shr"), []any{alSym("ctz"), alSym("hz")}, 3}},
											[]any{alSym("cand"), alSym("i64"), []any{alSym("+"), alSym("pos"), alSym("off")}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{
													alSym("=="),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), alSym("hp"), alSym("cand")},
													},
													alSym("c0"),
												},
												[]any{
													alSym("=="),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i8"),
															alSym("hp"),
															[]any{alSym("+"), alSym("cand"), alSym("last_idx")},
														},
													},
													alSym("clast"),
												},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("ok"), alSym("i64"), 1}, []any{alSym("k"), alSym("i64"), 1}},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("nlen"), 2},
													[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("cand"), 3}}},
												},
												[]any{
													alSym("while"),
													[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("last_idx")},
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
														[]any{alSym("<"), alSym("k"), alSym("last_idx")},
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
									},
									[]any{
										alSym("set!"),
										alSym("hz"),
										[]any{alSym("and"), alSym("hz"), []any{alSym("-"), alSym("hz"), 1}},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("pos"), alSym("lim")},
					[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_sfind_tail",
					alSym("hp"),
					alSym("np"),
					alSym("pos"),
					alSym("lim"),
					alSym("nlen"),
				},
			},
		},
	}
}

// Part 7a of the Group C slice/string routine bundle: `rt_w1d_string_find_dispatch`.
// local
func xaAirRtW1dSlicePart07a() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_string_find_dispatch",
			[]any{
				[]any{alSym("wh"), alSym("i64")},
				[]any{alSym("wn"), alSym("i64")},
				[]any{alSym("si"), alSym("i64")},
				[]any{alSym("nlen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("hlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wh")}, 6},
					},
					[]any{alSym("lim"), alSym("i64"), []any{alSym("-"), alSym("hlen"), alSym("nlen")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("si"), alSym("lim")},
					[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("hp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wh"), 14}}},
						[]any{alSym("np"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wn"), 14}}},
						[]any{alSym("span"), alSym("i64"), []any{alSym("-"), alSym("lim"), alSym("si")}},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("x86-64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("span"), 31},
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
								[]any{
									alSym("tailcall"),
									"rt_w1d_sfind_avx2",
									alSym("hp"),
									alSym("np"),
									alSym("si"),
									alSym("lim"),
									alSym("nlen"),
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("span"), 15},
								[]any{
									alSym("tailcall"),
									"rt_w1d_sfind_sse2",
									alSym("hp"),
									alSym("np"),
									alSym("si"),
									alSym("lim"),
									alSym("nlen"),
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("lim"), 15},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("last0"), alSym("i64"), []any{alSym("-"), alSym("lim"), 15}},
										[]any{
											alSym("vc0"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{
												alSym("vbcast"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("np"), 0}},
											},
										},
										[]any{
											alSym("vcl"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{
												alSym("vbcast"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), alSym("np"), []any{alSym("-"), alSym("nlen"), 1}},
												},
											},
										},
										[]any{
											alSym("m"),
											alSym("i64"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("and"),
													[]any{
														alSym("vmask"),
														[]any{
															alSym("veq"),
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("hp"), alSym("last0")},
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
																[]any{alSym("+"), alSym("last0"), []any{alSym("-"), alSym("nlen"), 1}},
															},
															alSym("vcl"),
														},
													},
												},
												[]any{alSym("-"), alSym("si"), alSym("last0")},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("m"), 0},
										[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("nlen"), 2},
										[]any{
											alSym("ret"),
											[]any{
												alSym("fix-word"),
												[]any{alSym("shl"), []any{alSym("+"), alSym("si"), []any{alSym("ctz"), alSym("m")}}, 3},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("nlen"), 16},
										[]any{
											alSym("progn"),
											[]any{
												alSym("while"),
												[]any{alSym("!="), alSym("m"), 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("cand"),
															alSym("ptr"),
															[]any{
																alSym("ptr+"),
																alSym("hp"),
																[]any{alSym("+"), alSym("si"), []any{alSym("ctz"), alSym("m")}},
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("nlen"), 3},
															[]any{
																alSym("=="),
																[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("cand"), 1}},
																[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("np"), 1}},
															},
															[]any{
																alSym("if"),
																[]any{alSym("<="), alSym("nlen"), 7},
																[]any{
																	alSym("and"),
																	[]any{
																		alSym("=="),
																		[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("cand"), 0}},
																		[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("np"), 0}},
																	},
																	[]any{
																		alSym("=="),
																		[]any{
																			alSym("zext"),
																			alSym("i64"),
																			[]any{alSym("load"), alSym("i32"), alSym("cand"), []any{alSym("-"), alSym("nlen"), 4}},
																		},
																		[]any{
																			alSym("zext"),
																			alSym("i64"),
																			[]any{alSym("load"), alSym("i32"), alSym("np"), []any{alSym("-"), alSym("nlen"), 4}},
																		},
																	},
																},
																[]any{
																	alSym("and"),
																	[]any{
																		alSym("=="),
																		[]any{alSym("load"), alSym("i64"), alSym("cand"), 0},
																		[]any{alSym("load"), alSym("i64"), alSym("np"), 0},
																	},
																	[]any{
																		alSym("=="),
																		[]any{alSym("load"), alSym("i64"), alSym("cand"), []any{alSym("-"), alSym("nlen"), 8}},
																		[]any{alSym("load"), alSym("i64"), alSym("np"), []any{alSym("-"), alSym("nlen"), 8}},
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
																		alSym("-"),
																		[]any{alSym("ptr->i64"), alSym("cand")},
																		[]any{alSym("ptr->i64"), alSym("hp")},
																	},
																	3,
																},
															},
														},
													},
												},
												[]any{
													alSym("set!"),
													alSym("m"),
													[]any{alSym("and"), alSym("m"), []any{alSym("-"), alSym("m"), 1}},
												},
											},
											[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
										},
									},
									[]any{
										alSym("tailcall"),
										"rt_w1d_sfind_verify_resume",
										alSym("hp"),
										alSym("np"),
										alSym("si"),
										alSym("lim"),
										alSym("nlen"),
										alSym("m"),
										16,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("span"), 7},
								[]any{
									alSym("tailcall"),
									"rt_w1d_sfind_tail8",
									alSym("hp"),
									alSym("np"),
									alSym("si"),
									alSym("lim"),
									alSym("nlen"),
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_sfind_tail",
								alSym("hp"),
								alSym("np"),
								alSym("si"),
								alSym("lim"),
								alSym("nlen"),
							},
						},
						[]any{
							alSym("aarch64"),
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("span"), 15},
								[]any{
									alSym("tailcall"),
									"rt_w1d_sfind_neon",
									alSym("hp"),
									alSym("np"),
									alSym("si"),
									alSym("lim"),
									alSym("nlen"),
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("span"), 7},
								[]any{
									alSym("tailcall"),
									"rt_w1d_sfind_tail8",
									alSym("hp"),
									alSym("np"),
									alSym("si"),
									alSym("lim"),
									alSym("nlen"),
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_sfind_tail",
								alSym("hp"),
								alSym("np"),
								alSym("si"),
								alSym("lim"),
								alSym("nlen"),
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("tailcall"),
								"rt_w1d_sfind_swar",
								alSym("hp"),
								alSym("np"),
								alSym("si"),
								alSym("lim"),
								alSym("nlen"),
							},
						},
					},
				},
			},
		},
	}
}

// Part 7b of the Group C slice/string routine bundle: `rt_b_string_find`.
// local
func xaAirRtW1dSlicePart07b() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_string_find",
			[]any{
				[]any{alSym("hay"), alSym("val")},
				[]any{alSym("needle"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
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
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("wh"), 7}, 2},
								[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 2},
							},
							[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("tailcall"),
						"rt_w1d_string_find_sb",
						[]any{alSym("i64->val"), alSym("wh")},
						[]any{alSym("i64->val"), alSym("wn")},
						[]any{alSym("i64->val"), alSym("ws")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("si"), alSym("i64"), []any{alSym("sar"), alSym("ws"), 3}},
						[]any{
							alSym("nlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wn")}, 6},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("si"), 0}, []any{alSym("set!"), alSym("si"), 0}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("nlen"), 1},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("hlen"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wh")}, 6},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("si"), alSym("hlen")},
								[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wh"), 14}}},
									[]any{
										alSym("target"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("wn")}, 14},
										},
									},
								},
								[]any{
									alSym("impl"),
									[]any{
										alSym("x86-64"),
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("hlen"), 16},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("vt"),
														[]any{alSym("vec"), alSym("i8"), 16},
														[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, alSym("target")},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym(">="), []any{alSym("-"), alSym("hlen"), alSym("si")}, 64},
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
													[]any{
														alSym("tailcall"),
														"rt_w1d_find_byte_words",
														alSym("sp"),
														alSym("si"),
														alSym("hlen"),
														alSym("target"),
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("<="), []any{alSym("+"), alSym("si"), 16}, alSym("hlen")},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("m0"),
																alSym("i64"),
																[]any{
																	alSym("vmask"),
																	[]any{
																		alSym("veq"),
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("si")},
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
																	[]any{alSym("shl"), []any{alSym("+"), alSym("si"), []any{alSym("ctz"), alSym("m0")}}, 3},
																},
															},
														},
														[]any{
															alSym("let"),
															[]any{
																[]any{alSym("p"), alSym("i64"), []any{alSym("+"), alSym("si"), 16}},
																[]any{alSym("cap"), alSym("i64"), []any{alSym("+"), alSym("si"), 272}},
															},
															[]any{
																alSym("if"),
																[]any{alSym(">"), alSym("cap"), alSym("hlen")},
																[]any{alSym("set!"), alSym("cap"), alSym("hlen")},
															},
															[]any{
																alSym("while"),
																[]any{alSym("<="), []any{alSym("+"), alSym("p"), 32}, alSym("cap")},
																[]any{
																	alSym("let"),
																	[]any{
																		[]any{
																			alSym("v0"),
																			[]any{alSym("vec"), alSym("i8"), 16},
																			[]any{
																				alSym("veq"),
																				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("p")},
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
																					[]any{alSym("+"), alSym("p"), 16},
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
																						[]any{alSym("shl"), []any{alSym("+"), alSym("p"), []any{alSym("ctz"), alSym("ma")}}, 3},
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
																								[]any{alSym("+"), alSym("p"), 16},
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
																[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 32}},
															},
															[]any{
																alSym("if"),
																[]any{alSym("<="), []any{alSym("+"), alSym("p"), 16}, alSym("cap")},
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
																					[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("p")},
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
																				[]any{alSym("shl"), []any{alSym("+"), alSym("p"), []any{alSym("ctz"), alSym("m1")}}, 3},
																			},
																		},
																	},
																	[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 16}},
																},
															},
															[]any{
																alSym("if"),
																[]any{alSym("=="), alSym("p"), alSym("hlen")},
																[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
															},
															[]any{
																alSym("if"),
																[]any{alSym("<"), []any{alSym("-"), alSym("hlen"), alSym("p")}, 16},
																[]any{
																	alSym("let*"),
																	[]any{
																		[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("hlen"), 16}},
																		[]any{
																			alSym("mt"),
																			alSym("i64"),
																			[]any{
																				alSym("shr"),
																				[]any{
																					alSym("vmask"),
																					[]any{
																						alSym("veq"),
																						[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("last")},
																						alSym("vt"),
																					},
																				},
																				[]any{alSym("-"), alSym("p"), alSym("last")},
																			},
																		},
																	},
																	[]any{
																		alSym("ret"),
																		[]any{
																			alSym("if"),
																			[]any{alSym("!="), alSym("mt"), 0},
																			[]any{
																				alSym("fix-word"),
																				[]any{alSym("shl"), []any{alSym("+"), alSym("p"), []any{alSym("ctz"), alSym("mt")}}, 3},
																			},
																			[]any{alSym("i64->val"), -8},
																		},
																	},
																},
															},
															[]any{
																alSym("tailcall"),
																"rt_w1d_find_byte_words",
																alSym("sp"),
																alSym("p"),
																alSym("hlen"),
																alSym("target"),
															},
														},
													},
												},
												[]any{
													alSym("let*"),
													[]any{
														[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("hlen"), 16}},
														[]any{
															alSym("mt"),
															alSym("i64"),
															[]any{
																alSym("shr"),
																[]any{
																	alSym("vmask"),
																	[]any{
																		alSym("veq"),
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("last")},
																		alSym("vt"),
																	},
																},
																[]any{alSym("-"), alSym("si"), alSym("last")},
															},
														},
													},
													[]any{
														alSym("ret"),
														[]any{
															alSym("if"),
															[]any{alSym("!="), alSym("mt"), 0},
															[]any{
																alSym("fix-word"),
																[]any{alSym("shl"), []any{alSym("+"), alSym("si"), []any{alSym("ctz"), alSym("mt")}}, 3},
															},
															[]any{alSym("i64->val"), -8},
														},
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">="), []any{alSym("-"), alSym("hlen"), alSym("si")}, 8},
											[]any{
												alSym("tailcall"),
												"rt_w1x_find_byte_sse",
												alSym("sp"),
												alSym("si"),
												alSym("hlen"),
												alSym("target"),
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("si"), alSym("hlen")},
											[]any{
												alSym("if"),
												[]any{
													alSym("=="),
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("si")}},
													alSym("target"),
												},
												[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("si"), 3}}},
											},
											[]any{alSym("set!"), alSym("si"), []any{alSym("+"), alSym("si"), 1}},
										},
										[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
									},
									[]any{
										alSym("portable"),
										[]any{
											alSym("tailcall"),
											"rt_w1d_find_byte_words",
											alSym("sp"),
											alSym("si"),
											alSym("hlen"),
											alSym("target"),
										},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("nlen"), 0},
						[]any{
							alSym("ret"),
							[]any{
								alSym("if"),
								[]any{
									alSym(">"),
									alSym("si"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wh")}, 6},
								},
								[]any{alSym("i64->val"), -8},
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("si"), 3}},
							},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_string_find_dispatch",
						alSym("wh"),
						alSym("wn"),
						alSym("si"),
						alSym("nlen"),
					},
				},
			},
		},
	}
}

// Returns Wave 1 Data zero-copy string slice routines (slice, ref, eq, conversions)
// along with range-based string equality, search, and join utilities.
func xaAirRtW1dSliceRoutines() any {
	return xaAirRtW1dConcat(
		[]any{
			xaAirRtW1dSlicePart01(),
			xaAirRtW1dSlicePart02(),
			xaAirRtW1dSlicePart03(),
			xaAirRtW1dSlicePart04a(),
			xaAirRtW1dSlicePart04b(),
			xaAirRtW1dSlicePart05(),
			xaAirRtW1dSlicePart06a(),
			xaAirRtW1dSlicePart06b(),
			xaAirRtW1dSlicePart07a(),
			xaAirRtW1dSlicePart07b(),
		},
	)
}

// Part 1 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
// `rt_w1d_sha256_block` .. `rt_w1d_sha_final` (4 routines), verbatim in template order.
// local
func xaAirRtW1dCryptoPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sha256_block",
			[]any{[]any{alSym("st"), alSym("ptr")}, []any{alSym("blk"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sha_ni"}},
						0,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_sha256_blocks_shani", alSym("st"), alSym("blk"), 1},
				[]any{alSym("tailcall"), "rt_w1d_sha256_blocks_scalar", alSym("st"), alSym("blk"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sha_init",
			[]any{[]any{alSym("st"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("memcpy"),
				alSym("st"),
				[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha_h0"}}},
				32,
			},
			[]any{alSym("store"), alSym("i64"), alSym("st"), 32, 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sha_update",
			[]any{
				[]any{alSym("st"), alSym("ptr")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tot0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 32}},
					[]any{alSym("fill"), alSym("i64"), []any{alSym("and"), alSym("tot0"), 63}},
					[]any{alSym("pos"), alSym("i64"), 0},
					[]any{alSym("sbuf"), alSym("i64"), []any{alSym("+"), []any{alSym("ptr->i64"), alSym("st")}, 40}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("st"),
					32,
					[]any{alSym("+"), alSym("tot0"), alSym("n")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("fill"), 0},
						[]any{alSym(">="), []any{alSym("+"), alSym("fill"), alSym("n")}, 64},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("need"), alSym("i64"), []any{alSym("-"), 64, alSym("fill")}}},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sbuf"), alSym("fill")}},
							[]any{alSym("i64->ptr"), alSym("buf")},
							alSym("need"),
						},
						[]any{alSym("call-void"), "rt_w1d_sha256_block", alSym("st"), alSym("sbuf")},
						[]any{alSym("set!"), alSym("pos"), alSym("need")},
						[]any{alSym("set!"), alSym("fill"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("n"), alSym("pos")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rem_b"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("-"), alSym("n"), alSym("pos")}, 6},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("rem_b"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("end_p"),
										alSym("i64"),
										[]any{alSym("+"), alSym("pos"), []any{alSym("shl"), alSym("rem_b"), 6}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sha_ni"}},
											0,
										},
										0,
									},
									[]any{
										alSym("call-void"),
										"rt_sha256_blocks_shani",
										alSym("st"),
										[]any{alSym("+"), alSym("buf"), alSym("pos")},
										alSym("rem_b"),
									},
									[]any{
										alSym("call-void"),
										"rt_w1d_sha256_blocks_scalar",
										alSym("st"),
										[]any{alSym("+"), alSym("buf"), alSym("pos")},
										alSym("rem_b"),
									},
								},
								[]any{alSym("set!"), alSym("pos"), alSym("end_p")},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("n"), alSym("pos")}}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("rem"), 0},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sbuf"), alSym("fill")}},
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("buf"), alSym("pos")}},
							alSym("rem"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sha_final",
			[]any{[]any{alSym("st"), alSym("ptr")}, []any{alSym("out32"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tot"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 32}},
					[]any{alSym("fill"), alSym("i64"), []any{alSym("and"), alSym("tot"), 63}},
					[]any{alSym("sbuf"), alSym("i64"), []any{alSym("+"), []any{alSym("ptr->i64"), alSym("st")}, 40}},
					[]any{alSym("sptr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sbuf")}},
				},
				[]any{
					alSym("store"),
					alSym("i8"),
					alSym("sptr"),
					alSym("fill"),
					[]any{alSym("trunc"), alSym("i8"), 128},
				},
				[]any{alSym("set!"), alSym("fill"), []any{alSym("+"), alSym("fill"), 1}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("fill"), 56},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("fill"), 64},
							[]any{
								alSym("memset"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sbuf"), alSym("fill")}},
								[]any{alSym("trunc"), alSym("i8"), 0},
								[]any{alSym("-"), 64, alSym("fill")},
							},
						},
						[]any{alSym("call-void"), "rt_w1d_sha256_block", alSym("st"), alSym("sbuf")},
						[]any{alSym("set!"), alSym("fill"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("fill"), 56},
					[]any{
						alSym("memset"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sbuf"), alSym("fill")}},
						[]any{alSym("trunc"), alSym("i8"), 0},
						[]any{alSym("-"), 56, alSym("fill")},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("sptr"),
					56,
					[]any{alSym("bswap64"), []any{alSym("shl"), alSym("tot"), 3}},
				},
				[]any{alSym("call-void"), "rt_w1d_sha256_block", alSym("st"), alSym("sbuf")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("out32")}}},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						0,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 0}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						4,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 4}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						8,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 8}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						12,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 12}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						16,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 16}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						20,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 20}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						24,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 24}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						28,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 28}},
					},
				},
			},
		},
	}
}

// Part 2 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
// `rt_sha256_raw` .. `rt_b_sha256` (2 routines), verbatim in template order.
// local
func xaAirRtW1dCryptoPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_sha256_raw",
			[]any{
				[]any{alSym("msg_ptr"), alSym("i64")},
				[]any{alSym("mlen"), alSym("i64")},
				[]any{alSym("out32_ptr"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("scratch"), alSym("ptr"), []any{alSym("alloca"), 96}},
					[]any{alSym("st"), alSym("ptr"), alSym("scratch")},
					[]any{alSym("blk"), alSym("ptr"), []any{alSym("ptr+"), alSym("scratch"), 32}},
					[]any{
						alSym("h0p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha_h0"}}},
					},
					[]any{
						alSym("shani"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sha_ni"}},
							0,
						},
					},
					[]any{alSym("pos"), alSym("i64"), 0},
				},
				[]any{
					alSym("vstore"),
					[]any{alSym("vec"), alSym("i8"), 16},
					alSym("st"),
					0,
					[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("h0p"), 0},
				},
				[]any{
					alSym("vstore"),
					[]any{alSym("vec"), alSym("i8"), 16},
					alSym("st"),
					16,
					[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("h0p"), 16},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("mlen"), 64},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("nblks"), alSym("i64"), []any{alSym("shr"), alSym("mlen"), 6}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("shani"), 0},
							[]any{
								alSym("call-void"),
								"rt_sha256_blocks_shani",
								alSym("st"),
								alSym("msg_ptr"),
								alSym("nblks"),
							},
							[]any{
								alSym("call-void"),
								"rt_w1d_sha256_blocks_scalar",
								alSym("st"),
								alSym("msg_ptr"),
								alSym("nblks"),
							},
						},
						[]any{alSym("set!"), alSym("pos"), []any{alSym("shl"), alSym("nblks"), 6}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("mlen"), alSym("pos")}},
						[]any{
							alSym("mptr"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("msg_ptr"), alSym("pos")}},
						},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("rem")},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("blk"),
							alSym("i"),
							[]any{alSym("load"), alSym("i64"), alSym("mptr"), alSym("i")},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("rem"), 56},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), alSym("blk"), 56, 0},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("rem")},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("blk"),
									alSym("i"),
									[]any{alSym("load"), alSym("i8"), alSym("mptr"), alSym("i")},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("blk"),
								alSym("rem"),
								[]any{alSym("trunc"), alSym("i8"), 128},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("shani"), 0},
								[]any{
									alSym("call-void"),
									"rt_sha256_blocks_shani",
									alSym("st"),
									[]any{alSym("ptr->i64"), alSym("blk")},
									1,
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_sha256_blocks_scalar",
									alSym("st"),
									[]any{alSym("ptr->i64"), alSym("blk")},
									1,
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("blk"), 0, 0},
							[]any{alSym("store"), alSym("i64"), alSym("blk"), 8, 0},
							[]any{alSym("store"), alSym("i64"), alSym("blk"), 16, 0},
							[]any{alSym("store"), alSym("i64"), alSym("blk"), 24, 0},
							[]any{alSym("store"), alSym("i64"), alSym("blk"), 32, 0},
							[]any{alSym("store"), alSym("i64"), alSym("blk"), 40, 0},
							[]any{alSym("store"), alSym("i64"), alSym("blk"), 48, 0},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("let"),
								[]any{[]any{alSym("z"), alSym("i64"), alSym("i")}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("z"), 56},
									[]any{alSym("store"), alSym("i64"), alSym("blk"), alSym("z"), 0},
									[]any{alSym("set!"), alSym("z"), []any{alSym("+"), alSym("z"), 8}},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("rem")},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("blk"),
									alSym("i"),
									[]any{alSym("load"), alSym("i8"), alSym("mptr"), alSym("i")},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("blk"),
								alSym("rem"),
								[]any{alSym("trunc"), alSym("i8"), 128},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("blk"),
						56,
						[]any{alSym("bswap64"), []any{alSym("shl"), alSym("mlen"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("shani"), 0},
						[]any{
							alSym("call-void"),
							"rt_sha256_blocks_shani",
							alSym("st"),
							[]any{alSym("ptr->i64"), alSym("blk")},
							1,
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_sha256_blocks_scalar",
							alSym("st"),
							[]any{alSym("ptr->i64"), alSym("blk")},
							1,
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("out32_ptr")}}},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						0,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 0}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						4,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 4}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						8,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 8}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						12,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 12}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						16,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 16}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						20,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 20}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						24,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 24}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("op"),
						28,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 28}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("base"), alSym("i64"), []any{alSym("ptr->i64"), alSym("scratch")}},
						[]any{alSym("wi"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("wi"), 96},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("wi")}},
							0,
							0,
						},
						[]any{alSym("set!"), alSym("wi"), []any{alSym("+"), alSym("wi"), 8}},
					},
				},
				[]any{alSym("fence")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_sha256",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("slen0"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 2}},
									8,
								},
							},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("slen0"), 6}},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("hp0"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
						[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("hp0"), 56}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
							[]any{alSym("u>="), alSym("nxt"), alSym("hp0")},
							[]any{alSym("u<="), alSym("nxt"), alSym("lim")},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("hp-set"), alSym("nxt")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp0")}},
									[]any{alSym("os"), alSym("i64"), []any{alSym("-"), alSym("ws"), 2}},
									[]any{
										alSym("slen"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("os")}, 8},
									},
								},
								[]any{alSym("store"), alSym("i64"), alSym("op"), 0, 14352},
								[]any{alSym("store"), alSym("i64"), alSym("op"), 8, 32},
								[]any{alSym("store"), alSym("i64"), alSym("op"), 48, 0},
								[]any{
									alSym("call-void"),
									"rt_sha256_raw",
									[]any{alSym("+"), alSym("os"), 16},
									alSym("slen"),
									[]any{alSym("+"), alSym("hp0"), 16},
								},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("hp0"), 2}}},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", 32}},
							[]any{alSym("os"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
							[]any{
								alSym("slen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("os")}, 8},
							},
							[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
						},
						[]any{
							alSym("call-void"),
							"rt_sha256_raw",
							[]any{alSym("+"), alSym("os"), 16},
							alSym("slen"),
							[]any{alSym("+"), alSym("oo"), 16},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// Piece 1 of the oversized `rt_hmac_sha256_raw` routine form: consecutive child forms of one
// nested list, verbatim, spliced back in order by xa-air-rt-w1d-hmac-sha256-raw-form.
// local
func xaAirRtW1dHmacSha256RawPiece1() any {
	return []any{
		alSym("let*"),
		[]any{
			[]any{alSym("scratch"), alSym("ptr"), []any{alSym("alloca"), 288}},
			[]any{
				alSym("shani"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sha_ni"}},
					0,
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("klen"), 32},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("kptr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("kp")}},
					[]any{alSym("k0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("kptr"), 0}},
					[]any{alSym("k1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("kptr"), 8}},
					[]any{alSym("k2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("kptr"), 16}},
					[]any{alSym("k3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("kptr"), 24}},
					[]any{
						alSym("hcp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_hmac_consts"}}},
					},
					[]any{
						alSym("ip16"),
						[]any{alSym("vec"), alSym("i8"), 16},
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("hcp"), 0},
					},
					[]any{
						alSym("op16"),
						[]any{alSym("vec"), alSym("i8"), 16},
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("hcp"), 16},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scratch"),
					32,
					[]any{alSym("xor"), alSym("k0"), 3906369333256140342},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scratch"),
					40,
					[]any{alSym("xor"), alSym("k1"), 3906369333256140342},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scratch"),
					48,
					[]any{alSym("xor"), alSym("k2"), 3906369333256140342},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scratch"),
					56,
					[]any{alSym("xor"), alSym("k3"), 3906369333256140342},
				},
				[]any{
					alSym("vstore"),
					[]any{alSym("vec"), alSym("i8"), 16},
					alSym("scratch"),
					64,
					alSym("ip16"),
				},
				[]any{
					alSym("vstore"),
					[]any{alSym("vec"), alSym("i8"), 16},
					alSym("scratch"),
					80,
					alSym("ip16"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scratch"),
					160,
					[]any{alSym("xor"), alSym("k0"), 6655295901103053916},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scratch"),
					168,
					[]any{alSym("xor"), alSym("k1"), 6655295901103053916},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scratch"),
					176,
					[]any{alSym("xor"), alSym("k2"), 6655295901103053916},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scratch"),
					184,
					[]any{alSym("xor"), alSym("k3"), 6655295901103053916},
				},
				[]any{
					alSym("vstore"),
					[]any{alSym("vec"), alSym("i8"), 16},
					alSym("scratch"),
					192,
					alSym("op16"),
				},
				[]any{
					alSym("vstore"),
					[]any{alSym("vec"), alSym("i8"), 16},
					alSym("scratch"),
					208,
					alSym("op16"),
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("klen"), 64},
				[]any{
					alSym("progn"),
					[]any{
						alSym("call-void"),
						"rt_sha256_raw",
						alSym("kp"),
						alSym("klen"),
						[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("k0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("scratch"), 32}},
							[]any{alSym("k1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("scratch"), 40}},
							[]any{alSym("k2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("scratch"), 48}},
							[]any{alSym("k3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("scratch"), 56}},
							[]any{
								alSym("hcp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_hmac_consts"}}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scratch"),
							32,
							[]any{alSym("xor"), alSym("k0"), 3906369333256140342},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scratch"),
							40,
							[]any{alSym("xor"), alSym("k1"), 3906369333256140342},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scratch"),
							48,
							[]any{alSym("xor"), alSym("k2"), 3906369333256140342},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scratch"),
							56,
							[]any{alSym("xor"), alSym("k3"), 3906369333256140342},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ip16"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("hcp"), 0},
								},
								[]any{
									alSym("op16"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("hcp"), 16},
								},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("scratch"),
								64,
								alSym("ip16"),
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("scratch"),
								80,
								alSym("ip16"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("scratch"),
								160,
								[]any{alSym("xor"), alSym("k0"), 6655295901103053916},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("scratch"),
								168,
								[]any{alSym("xor"), alSym("k1"), 6655295901103053916},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("scratch"),
								176,
								[]any{alSym("xor"), alSym("k2"), 6655295901103053916},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("scratch"),
								184,
								[]any{alSym("xor"), alSym("k3"), 6655295901103053916},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("scratch"),
								192,
								alSym("op16"),
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("scratch"),
								208,
								alSym("op16"),
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("kptr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("kp")}},
						[]any{alSym("ipad"), alSym("ptr"), []any{alSym("ptr+"), alSym("scratch"), 32}},
						[]any{alSym("opad"), alSym("ptr"), []any{alSym("ptr+"), alSym("scratch"), 160}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("klen")},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("ipad"),
							alSym("i"),
							[]any{alSym("load"), alSym("i64"), alSym("kptr"), alSym("i")},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("z"), alSym("i64"), alSym("i")}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("z"), 64},
							[]any{alSym("store"), alSym("i64"), alSym("ipad"), alSym("z"), 0},
							[]any{alSym("set!"), alSym("z"), []any{alSym("+"), alSym("z"), 8}},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("klen")},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("ipad"),
							alSym("i"),
							[]any{alSym("load"), alSym("i8"), alSym("kptr"), alSym("i")},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("j"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), 8},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("kw"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), alSym("ipad"), alSym("j"), 8, 0},
									},
								},
								[]any{
									alSym("storex"),
									alSym("i64"),
									alSym("ipad"),
									alSym("j"),
									8,
									0,
									[]any{alSym("xor"), alSym("kw"), 3906369333256140342},
								},
								[]any{
									alSym("storex"),
									alSym("i64"),
									alSym("opad"),
									alSym("j"),
									8,
									0,
									[]any{alSym("xor"), alSym("kw"), 6655295901103053916},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
						},
					},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("h0p"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha_h0"}}},
				},
			},
			[]any{
				alSym("vstore"),
				[]any{alSym("vec"), alSym("i8"), 16},
				alSym("scratch"),
				0,
				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("h0p"), 0},
			},
			[]any{
				alSym("vstore"),
				[]any{alSym("vec"), alSym("i8"), 16},
				alSym("scratch"),
				16,
				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("h0p"), 16},
			},
		},
	}
}

// Piece 2 of the oversized `rt_hmac_sha256_raw` routine form: consecutive child forms of one
// nested list, verbatim, spliced back in order by xa-air-rt-w1d-hmac-sha256-raw-form.
// local
func xaAirRtW1dHmacSha256RawPiece2() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("<"), alSym("mlen"), 56},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("mptr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("mp")}},
					[]any{alSym("mblk"), alSym("ptr"), []any{alSym("ptr+"), alSym("scratch"), 96}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("mlen")},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("mblk"),
						alSym("i"),
						[]any{alSym("load"), alSym("i64"), alSym("mptr"), alSym("i")},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("z"), alSym("i64"), alSym("i")}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("z"), 56},
						[]any{alSym("store"), alSym("i64"), alSym("mblk"), alSym("z"), 0},
						[]any{alSym("set!"), alSym("z"), []any{alSym("+"), alSym("z"), 8}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("mlen")},
					[]any{
						alSym("store"),
						alSym("i8"),
						alSym("mblk"),
						alSym("i"),
						[]any{alSym("load"), alSym("i8"), alSym("mptr"), alSym("i")},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("store"),
					alSym("i8"),
					alSym("mblk"),
					alSym("mlen"),
					[]any{alSym("trunc"), alSym("i8"), 128},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("scratch"),
					152,
					[]any{alSym("bswap64"), []any{alSym("shl"), []any{alSym("+"), 64, alSym("mlen")}, 3}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("shani"), 0},
					[]any{
						alSym("call-void"),
						"rt_sha256_blocks_shani",
						alSym("scratch"),
						[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
						2,
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_sha256_blocks_scalar",
						alSym("scratch"),
						[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
						2,
					},
				},
			},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("shani"), 0},
					[]any{
						alSym("call-void"),
						"rt_sha256_blocks_shani",
						alSym("scratch"),
						[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
						1,
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_sha256_blocks_scalar",
						alSym("scratch"),
						[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 32},
						1,
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("pos"), alSym("i64"), 0}},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("mlen"), 64},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("nblks"), alSym("i64"), []any{alSym("shr"), alSym("mlen"), 6}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("shani"), 0},
								[]any{
									alSym("call-void"),
									"rt_sha256_blocks_shani",
									alSym("scratch"),
									alSym("mp"),
									alSym("nblks"),
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_sha256_blocks_scalar",
									alSym("scratch"),
									alSym("mp"),
									alSym("nblks"),
								},
							},
							[]any{alSym("set!"), alSym("pos"), []any{alSym("shl"), alSym("nblks"), 6}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("mlen"), alSym("pos")}},
							[]any{
								alSym("mptr"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("mp"), alSym("pos")}},
							},
							[]any{alSym("mblk"), alSym("ptr"), []any{alSym("ptr+"), alSym("scratch"), 96}},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("rem")},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("mblk"),
								alSym("i"),
								[]any{alSym("load"), alSym("i64"), alSym("mptr"), alSym("i")},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("rem"), 56},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("i64"), alSym("mblk"), 56, 0},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("rem")},
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("mblk"),
										alSym("i"),
										[]any{alSym("load"), alSym("i8"), alSym("mptr"), alSym("i")},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("mblk"),
									alSym("rem"),
									[]any{alSym("trunc"), alSym("i8"), 128},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("shani"), 0},
									[]any{
										alSym("call-void"),
										"rt_sha256_blocks_shani",
										alSym("scratch"),
										[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 96},
										1,
									},
									[]any{
										alSym("call-void"),
										"rt_w1d_sha256_blocks_scalar",
										alSym("scratch"),
										[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 96},
										1,
									},
								},
								[]any{alSym("store"), alSym("i64"), alSym("mblk"), 0, 0},
								[]any{alSym("store"), alSym("i64"), alSym("mblk"), 8, 0},
								[]any{alSym("store"), alSym("i64"), alSym("mblk"), 16, 0},
								[]any{alSym("store"), alSym("i64"), alSym("mblk"), 24, 0},
								[]any{alSym("store"), alSym("i64"), alSym("mblk"), 32, 0},
								[]any{alSym("store"), alSym("i64"), alSym("mblk"), 40, 0},
								[]any{alSym("store"), alSym("i64"), alSym("mblk"), 48, 0},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("let"),
									[]any{[]any{alSym("z"), alSym("i64"), alSym("i")}},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("z"), 56},
										[]any{alSym("store"), alSym("i64"), alSym("mblk"), alSym("z"), 0},
										[]any{alSym("set!"), alSym("z"), []any{alSym("+"), alSym("z"), 8}},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("rem")},
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("mblk"),
										alSym("i"),
										[]any{alSym("load"), alSym("i8"), alSym("mptr"), alSym("i")},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("mblk"),
									alSym("rem"),
									[]any{alSym("trunc"), alSym("i8"), 128},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("mblk"),
							56,
							[]any{alSym("bswap64"), []any{alSym("shl"), []any{alSym("+"), 64, alSym("mlen")}, 3}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("shani"), 0},
							[]any{
								alSym("call-void"),
								"rt_sha256_blocks_shani",
								alSym("scratch"),
								[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 96},
								1,
							},
							[]any{
								alSym("call-void"),
								"rt_w1d_sha256_blocks_scalar",
								alSym("scratch"),
								[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 96},
								1,
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("store"),
			alSym("i32"),
			alSym("scratch"),
			224,
			[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 0}},
		},
		[]any{
			alSym("store"),
			alSym("i32"),
			alSym("scratch"),
			228,
			[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 4}},
		},
		[]any{
			alSym("store"),
			alSym("i32"),
			alSym("scratch"),
			232,
			[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 8}},
		},
		[]any{
			alSym("store"),
			alSym("i32"),
			alSym("scratch"),
			236,
			[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 12}},
		},
		[]any{
			alSym("store"),
			alSym("i32"),
			alSym("scratch"),
			240,
			[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 16}},
		},
		[]any{
			alSym("store"),
			alSym("i32"),
			alSym("scratch"),
			244,
			[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 20}},
		},
		[]any{
			alSym("store"),
			alSym("i32"),
			alSym("scratch"),
			248,
			[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 24}},
		},
		[]any{
			alSym("store"),
			alSym("i32"),
			alSym("scratch"),
			252,
			[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 28}},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("hcp"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_hmac_consts"}}},
				},
				[]any{
					alSym("h0p"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha_h0"}}},
				},
			},
			[]any{
				alSym("vstore"),
				[]any{alSym("vec"), alSym("i8"), 16},
				alSym("scratch"),
				256,
				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("hcp"), 32},
			},
			[]any{
				alSym("vstore"),
				[]any{alSym("vec"), alSym("i8"), 16},
				alSym("scratch"),
				272,
				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("hcp"), 48},
			},
			[]any{
				alSym("vstore"),
				[]any{alSym("vec"), alSym("i8"), 16},
				alSym("scratch"),
				0,
				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("h0p"), 0},
			},
			[]any{
				alSym("vstore"),
				[]any{alSym("vec"), alSym("i8"), 16},
				alSym("scratch"),
				16,
				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("h0p"), 16},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("shani"), 0},
			[]any{
				alSym("call-void"),
				"rt_sha256_blocks_shani",
				alSym("scratch"),
				[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 160},
				2,
			},
			[]any{
				alSym("call-void"),
				"rt_w1d_sha256_blocks_scalar",
				alSym("scratch"),
				[]any{alSym("+"), []any{alSym("ptr->i64"), alSym("scratch")}, 160},
				2,
			},
		},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("outp")}}},
			[]any{
				alSym("store"),
				alSym("i32"),
				alSym("op"),
				0,
				[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 0}},
			},
			[]any{
				alSym("store"),
				alSym("i32"),
				alSym("op"),
				4,
				[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 4}},
			},
			[]any{
				alSym("store"),
				alSym("i32"),
				alSym("op"),
				8,
				[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 8}},
			},
			[]any{
				alSym("store"),
				alSym("i32"),
				alSym("op"),
				12,
				[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 12}},
			},
			[]any{
				alSym("store"),
				alSym("i32"),
				alSym("op"),
				16,
				[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 16}},
			},
			[]any{
				alSym("store"),
				alSym("i32"),
				alSym("op"),
				20,
				[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 20}},
			},
			[]any{
				alSym("store"),
				alSym("i32"),
				alSym("op"),
				24,
				[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 24}},
			},
			[]any{
				alSym("store"),
				alSym("i32"),
				alSym("op"),
				28,
				[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("scratch"), 28}},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("base"), alSym("i64"), []any{alSym("ptr->i64"), alSym("scratch")}},
				[]any{alSym("wi"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("wi"), 288},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("wi")}},
					0,
					0,
				},
				[]any{alSym("set!"), alSym("wi"), []any{alSym("+"), alSym("wi"), 8}},
			},
		},
		[]any{alSym("fence")},
	}
}

// Rebuilds the oversized `rt_hmac_sha256_raw` routine form from inline quoted heads and same-shard
// pieces so no helper exceeds the function size cap; the result is `equal` to the original.
// local
func xaAirRtW1dHmacSha256RawForm() any {
	return xaAirRtW1dConcat(
		[]any{
			[]any{
				alSym("routine"),
				"rt_hmac_sha256_raw",
				[]any{
					[]any{alSym("kp"), alSym("i64")},
					[]any{alSym("klen"), alSym("i64")},
					[]any{alSym("mp"), alSym("i64")},
					[]any{alSym("mlen"), alSym("i64")},
					[]any{alSym("outp"), alSym("i64")},
				},
				alSym("->"),
				nil,
				[]any{alSym("attrs"), alSym("noguard")},
			},
			[]any{xaAirRtW1dConcat([]any{xaAirRtW1dHmacSha256RawPiece1(), xaAirRtW1dHmacSha256RawPiece2()})},
		},
	)
}

// Part 3 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
// `rt_b_hmac_sha256`, verbatim in template order.
// local
func xaAirRtW1dCryptoPart03() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_hmac_sha256",
			[]any{[]any{alSym("key"), alSym("val")}, []any{alSym("msg"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wk"), alSym("i64"), []any{alSym("val->i64"), alSym("key")}},
					[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("msg")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wk"), 7}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 2},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("klen0"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wk"), 2}},
									8,
								},
							},
							[]any{
								alSym("mlen0"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wm"), 2}},
									8,
								},
							},
							[]any{
								alSym("kcost"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym(">"), alSym("klen0"), 64}, alSym("klen0"), 0},
							},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 2, []any{alSym("shr"), []any{alSym("+"), alSym("kcost"), alSym("mlen0")}, 6}},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("hp0"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
						[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("hp0"), 56}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
							[]any{alSym("u>="), alSym("nxt"), alSym("hp0")},
							[]any{alSym("u<="), alSym("nxt"), alSym("lim")},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("hp-set"), alSym("nxt")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp0")}},
									[]any{alSym("ok"), alSym("i64"), []any{alSym("-"), alSym("wk"), 2}},
									[]any{
										alSym("klen"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ok")}, 8},
									},
									[]any{alSym("om"), alSym("i64"), []any{alSym("-"), alSym("wm"), 2}},
									[]any{
										alSym("mlen"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("om")}, 8},
									},
								},
								[]any{alSym("store"), alSym("i64"), alSym("op"), 0, 14352},
								[]any{alSym("store"), alSym("i64"), alSym("op"), 8, 32},
								[]any{alSym("store"), alSym("i64"), alSym("op"), 48, 0},
								[]any{
									alSym("call-void"),
									"rt_hmac_sha256_raw",
									[]any{alSym("+"), alSym("ok"), 16},
									alSym("klen"),
									[]any{alSym("+"), alSym("om"), 16},
									alSym("mlen"),
									[]any{alSym("+"), alSym("hp0"), 16},
								},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("hp0"), 2}}},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", 32}},
							[]any{alSym("ok"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("key")}, 2}},
							[]any{
								alSym("klen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ok")}, 8},
							},
							[]any{alSym("om"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("msg")}, 2}},
							[]any{
								alSym("mlen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("om")}, 8},
							},
							[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
						},
						[]any{
							alSym("call-void"),
							"rt_hmac_sha256_raw",
							[]any{alSym("+"), alSym("ok"), 16},
							alSym("klen"),
							[]any{alSym("+"), alSym("om"), 16},
							alSym("mlen"),
							[]any{alSym("+"), alSym("oo"), 16},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// Returns Wave 1 Data streaming SHA-256 (init, block compression, update, final) and HMAC-SHA256 routines.
func xaAirRtW1dCryptoRoutines() any {
	return alCons(xaAirRtW1dSha256BlockRoutine(), xaAirRtW1dConcat(
		[]any{
			xaAirRtW1dCryptoPart01(),
			xaAirRtW1dCryptoPart02(),
			[]any{xaAirRtW1dHmacSha256RawForm()},
			xaAirRtW1dCryptoPart03(),
		},
	))
}

// Boxed `vec-make`, `list-to-vec`, and family-polymorphic `vecx` routines: inline nursery bump fills and
// checked GC-safe paths keeping old-to-young and cross-arena write barriers for boxed vectors.
func xaAirRtW1dVecMakeRoutines() any {
	return xaAppendFast(
		xaAirRtW1dVecxRoutines(),
		xaAppendFast(
			xaAirRtW1dListToVecRoutines(),
			[]any{
				[]any{
					alSym("routine"),
					"rt_w1d_vec_make_slow",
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
							[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
							[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
							[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
							[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("init")}},
							[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
							[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}}},
							[]any{alSym("k"), alSym("i64"), alSym("n")},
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
							alSym("let"),
							[]any{
								[]any{
									alSym("res"),
									alSym("val"),
									[]any{
										alSym("call"),
										"rt_w1x_fill64",
										alSym("dp"),
										alSym("n"),
										alSym("wi"),
										[]any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">"), alSym("n"), 0},
									[]any{alSym("u<"), []any{alSym("-"), []any{alSym("and"), alSym("wi"), 7}, 1}, 6},
									[]any{
										alSym("or"),
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
										[]any{
											alSym("u>="),
											[]any{alSym("-"), alSym("p"), alSym("ns")},
											[]any{alSym("-"), alSym("ne"), alSym("ns")},
										},
									},
								},
								[]any{alSym("call-void"), "rt_rem_slot", []any{alSym("+"), alSym("p"), 16}, alSym("wi")},
							},
							[]any{alSym("ret"), alSym("res")},
						},
					},
				},
				[]any{
					alSym("routine"),
					"rt_b_vec_make",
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
								[]any{
									alSym("or"),
									[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
									[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
								},
								[]any{alSym("tailcall"), "rt_w1d_vec_make_slow", alSym("n"), alSym("init")},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
									[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
									[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
									[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u<"), alSym("nxt"), alSym("cur")},
										[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
										[]any{
											alSym("u>="),
											[]any{alSym("-"), alSym("cur"), alSym("ns")},
											[]any{alSym("-"), []any{alSym("tc-load"), alSym("nursery-end")}, alSym("ns")},
										},
									},
									[]any{alSym("tailcall"), "rt_w1d_vec_make_slow", alSym("n"), alSym("init")},
								},
								[]any{alSym("hp-set"), alSym("nxt")},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
										[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}}},
										[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("init")}},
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
										alSym("if"),
										[]any{alSym(">="), alSym("n"), 24},
										[]any{
											alSym("tailcall"),
											"rt_w1x_fill64",
											alSym("dp"),
											alSym("n"),
											alSym("wi"),
											[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}},
										},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("k"), alSym("i64"), alSym("n")}},
										[]any{
											alSym("while"),
											[]any{alSym(">="), alSym("k"), 8},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("wi")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("wi")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 16, alSym("wi")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 24, alSym("wi")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 32, alSym("wi")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 40, alSym("wi")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 48, alSym("wi")},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 56, alSym("wi")},
											[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 64}},
											[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 8}},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("k"), 4},
											[]any{
												alSym("progn"),
												[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("wi")},
												[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("wi")},
												[]any{alSym("store"), alSym("i64"), alSym("dp"), 16, alSym("wi")},
												[]any{alSym("store"), alSym("i64"), alSym("dp"), 24, alSym("wi")},
												[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 32}},
												[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 4}},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym(">"), alSym("k"), 0},
											[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("wi")},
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
		),
	)
}

// Windows x64 one-row gather-dot loop of rt_w1d_f32_dots (src/xa_air_rt_w1_data_bytes.aln, kept here for that file's
// size cap): Win64 allocates only xmm0..xmm5, so the x86-64 arm's eight 8-lane accumulators spill and a spilled
// 256-bit value has no lowering. Each row keeps its own two accumulators (the same 16 canonical lanes, f64 reduction
// xa-air-rt-w1d-f32-red-x64 and unfused tail), so every result is bit-identical to the x86-64 arm.
func xaAirRtW1dF32DotsWin() any {
	return []any{
		alSym("windows"),
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("has"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
						0,
					},
				},
				[]any{alSym("rb4"), alSym("i64"), []any{alSym("shl"), alSym("rs"), 2}},
				[]any{alSym("lim16"), alSym("i64"), []any{alSym("and"), alSym("dim"), -16}},
				[]any{alSym("i"), alSym("i64"), 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("has"), 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("cnt")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("r"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("idp"), 0},
										[]any{alSym("+"), alSym("start"), alSym("i")},
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("idp")}, alSym("i"), 4, 0},
										},
									},
								},
							},
							[]any{
								alSym("storex"),
								alSym("f64"),
								[]any{alSym("i64->ptr"), alSym("op")},
								alSym("i"),
								8,
								0,
								[]any{
									alSym("call"),
									"rt_w1d_f32_dot32_sc",
									alSym("qp"),
									[]any{alSym("+"), alSym("fp"), []any{alSym("*"), alSym("r"), alSym("rb4")}},
									alSym("dim"),
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("cnt")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("r0"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("idp"), 0},
								[]any{alSym("+"), alSym("start"), alSym("i")},
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("idp")}, alSym("i"), 4, 0},
								},
							},
						},
						[]any{
							alSym("pa"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("fp"), []any{alSym("*"), alSym("r0"), alSym("rb4")}},
							},
						},
						[]any{alSym("pq"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("qp")}},
						[]any{
							alSym("a0"),
							[]any{alSym("vec"), alSym("f32"), 8},
							[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
						},
						[]any{
							alSym("a1"),
							[]any{alSym("vec"), alSym("f32"), 8},
							[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
						},
						[]any{alSym("k"), alSym("i64"), 0},
						[]any{alSym("da"), alSym("f64"), []any{alSym("f"), 0.0}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("lim16")},
						[]any{
							alSym("set!"),
							alSym("a0"),
							[]any{
								alSym("vfma"),
								[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
								[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pq"), 0},
								alSym("a0"),
							},
						},
						[]any{
							alSym("set!"),
							alSym("a1"),
							[]any{
								alSym("vfma"),
								[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 32},
								[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pq"), 32},
								alSym("a1"),
							},
						},
						[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 64}},
						[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 64}},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("dim")},
						[]any{
							alSym("progn"),
							[]any{
								alSym("set!"),
								alSym("a0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pq"), 0},
									alSym("a0"),
								},
							},
							[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 32}},
							[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 32}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
						},
					},
					xaAirRtW1dF32RedX64(alSym("a0"), alSym("a1"), alSym("da")),
					[]any{alSym("vzeroupper")},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("dim")},
						[]any{
							alSym("set!"),
							alSym("da"),
							[]any{
								alSym("fadd"),
								alSym("da"),
								[]any{
									alSym("fmul"),
									[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pq"), 0}},
									[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
								},
							},
						},
						[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 4}},
						[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{
						alSym("storex"),
						alSym("f64"),
						[]any{alSym("i64->ptr"), alSym("op")},
						alSym("i"),
						8,
						0,
						alSym("da"),
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
			[]any{alSym("ret")},
		},
	}
}

// Argument checks and the stepwise heap walk of f32-beam-search.
// local
func xaAirRtW1dBeamSearchA() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_beam_search_chk",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("b_v"), alSym("val")},
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("fl"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("g"), alSym("val")},
				[]any{alSym("gb_v"), alSym("val")},
				[]any{alSym("gs_v"), alSym("val")},
				[]any{alSym("skip"), alSym("val")},
				[]any{alSym("sl_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_beam_chk", alSym("s"), alSym("b_v")}, 0},
				[]any{alSym("ret"), -1},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wq"), alSym("i64"), []any{alSym("val->i64"), alSym("q")}},
					[]any{alSym("wf"), alSym("i64"), []any{alSym("val->i64"), alSym("fl")}},
					[]any{alSym("wg"), alSym("i64"), []any{alSym("val->i64"), alSym("g")}},
					[]any{alSym("wk"), alSym("i64"), []any{alSym("val->i64"), alSym("skip")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wq"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wq")}, -5},
								248,
							},
							88,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_f32v", alSym("wq")},
						[]any{alSym("ret"), -1},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wf"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wf")}, -5},
								248,
							},
							88,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_f32v", alSym("wf")},
						[]any{alSym("ret"), -1},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wg"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wg")}, -5},
								248,
							},
							184,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_i32v", alSym("wg")},
						[]any{alSym("ret"), -1},
					},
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
							248,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_u8v", alSym("wk")},
						[]any{alSym("ret"), -1},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("rs_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("gb_v")},
									[]any{
										alSym("or"),
										[]any{alSym("val->i64"), alSym("gs_v")},
										[]any{alSym("val->i64"), alSym("sl_v")},
									},
								},
							},
							7,
						},
						0,
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_num"}, []any{alSym("ret"), -1}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("b"), alSym("i64"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("b_v")}, 3}},
						[]any{
							alSym("rs"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rs_v")}, 3},
						},
						[]any{
							alSym("gb"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("gb_v")}, 3},
						},
						[]any{
							alSym("gs"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("gs_v")}, 3},
						},
						[]any{
							alSym("sl"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("sl_v")}, 3},
						},
						[]any{
							alSym("ns"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("s")}},
								3,
							},
						},
						[]any{
							alSym("nf"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wf")}, 3},
						},
						[]any{
							alSym("ng"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wg")}, 3},
						},
						[]any{
							alSym("nk"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wk")}, 3},
						},
						[]any{
							alSym("sp"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("s")}, 11}},
						},
						[]any{
							alSym("bend"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), alSym("b"), 4},
								[]any{
									alSym("shl"),
									[]any{
										alSym("+"),
										[]any{alSym("f64->i64"), []any{alSym("loadx"), alSym("f64"), alSym("sp"), alSym("b"), 8, 0}},
										[]any{alSym("f64->i64"), []any{alSym("loadx"), alSym("f64"), alSym("sp"), alSym("b"), 8, 16}},
									},
									1,
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("b"), 1},
							[]any{alSym("<"), alSym("rs"), 1},
							[]any{
								alSym(">"),
								alSym("rs"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wq")}, 3},
							},
							[]any{alSym(">"), alSym("rs"), alSym("nf")},
							[]any{alSym("<"), alSym("gb"), 0},
							[]any{alSym(">"), alSym("gb"), alSym("ng")},
							[]any{alSym("<"), alSym("gs"), 1},
							[]any{alSym(">"), alSym("gs"), alSym("ng")},
							[]any{alSym("<="), alSym("sl"), alSym("bend")},
							[]any{alSym(">"), alSym("sl"), alSym("ns")},
						},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), -1}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("nrow"), alSym("i64"), []any{alSym("udiv"), alSym("nf"), alSym("rs")}},
							[]any{
								alSym("xs"),
								alSym("i64"),
								[]any{alSym("shl"), []any{alSym("-"), alSym("ns"), alSym("sl")}, 1},
							},
							[]any{
								alSym("x1"),
								alSym("i64"),
								[]any{
									alSym("select"),
									[]any{alSym("<"), alSym("xs"), alSym("nrow")},
									alSym("xs"),
									alSym("nrow"),
								},
							},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("select"),
								[]any{
									alSym("and"),
									[]any{alSym(">"), alSym("nk"), 0},
									[]any{alSym("<"), alSym("nk"), alSym("x1")},
								},
								alSym("nk"),
								alSym("x1"),
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_beam_search_run",
			[]any{
				[]any{alSym("ws"), alSym("i64")},
				[]any{alSym("b"), alSym("i64")},
				[]any{alSym("wq"), alSym("i64")},
				[]any{alSym("wf"), alSym("i64")},
				[]any{alSym("rs"), alSym("i64")},
				[]any{alSym("wg"), alSym("i64")},
				[]any{alSym("gb"), alSym("i64")},
				[]any{alSym("gs"), alSym("i64")},
				[]any{alSym("wk"), alSym("i64")},
				[]any{alSym("sl"), alSym("i64")},
				[]any{alSym("xmax"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("sa"), alSym("i64"), []any{alSym("+"), alSym("ws"), 11}},
					[]any{alSym("ga"), alSym("i64"), []any{alSym("+"), alSym("wg"), 11}},
					[]any{
						alSym("ng"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wg")}, 3},
					},
					[]any{
						alSym("umax"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("ng"), alSym("gb")},
							[]any{
								alSym("udiv"),
								[]any{alSym("-"), []any{alSym("-"), alSym("ng"), alSym("gb")}, 1},
								alSym("gs"),
							},
							-1,
						},
					},
					[]any{
						alSym("k"),
						alSym("i64"),
						[]any{
							alSym("f64->i64"),
							[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("sa")}, alSym("b"), 8, 0},
						},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					[]any{alSym("go"), alSym("i64"), 1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wk")}, 3},
							0,
						},
						[]any{
							alSym("=="),
							[]any{
								alSym("f64->i64"),
								[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("sa")}, alSym("b"), 8, 8},
							},
							0,
						},
						[]any{alSym(">="), alSym("k"), 1},
						[]any{
							alSym(">="),
							[]any{
								alSym("f64->i64"),
								[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("sa")}, alSym("b"), 8, 16},
							},
							alSym("k"),
						},
						[]any{alSym("<"), alSym("k"), 2147483648},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_beam_pool_run",
						alSym("ws"),
						alSym("b"),
						alSym("wq"),
						alSym("wf"),
						alSym("rs"),
						alSym("wg"),
						alSym("gb"),
						alSym("gs"),
						alSym("umax"),
						alSym("sl"),
						alSym("xmax"),
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("go"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("uf"),
								alSym("f64"),
								[]any{
									alSym("loadx"),
									alSym("f64"),
									[]any{alSym("i64->ptr"), alSym("sa")},
									[]any{alSym("-"), alSym("b"), 1},
									8,
									0,
								},
							},
							[]any{alSym("u"), alSym("i64"), []any{alSym("f64->i64"), alSym("uf")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("f<"), alSym("uf"), []any{alSym("f"), 0.0}},
							[]any{alSym("set!"), alSym("go"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("!="),
											[]any{alSym("f64->bits"), []any{alSym("i64->f64"), alSym("u")}},
											[]any{alSym("f64->bits"), alSym("uf")},
										},
										[]any{alSym(">"), alSym("u"), alSym("umax")},
									},
									[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("base"),
											alSym("i64"),
											[]any{alSym("+"), alSym("gb"), []any{alSym("*"), alSym("u"), alSym("gs")}},
										},
										[]any{
											alSym("cnt"),
											alSym("i64"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("ga")}, alSym("base"), 4, 0},
											},
										},
										[]any{alSym("i"), alSym("i64"), 0},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("<"), alSym("cnt"), 0},
											[]any{alSym(">"), alSym("cnt"), 512},
											[]any{
												alSym(">"),
												[]any{alSym("+"), []any{alSym("+"), alSym("base"), 1}, alSym("cnt")},
												alSym("ng"),
											},
										},
										[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("i"), alSym("cnt")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("x"),
													alSym("i64"),
													[]any{
														alSym("sext"),
														alSym("i64"),
														[]any{
															alSym("loadx"),
															alSym("i32"),
															[]any{alSym("i64->ptr"), alSym("ga")},
															[]any{alSym("+"), []any{alSym("+"), alSym("base"), 1}, alSym("i")},
															4,
															0,
														},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("<"), alSym("x"), 0},
													[]any{alSym(">="), alSym("x"), alSym("xmax")},
												},
												[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
											},
										},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("sb"), 2},
										[]any{
											alSym("call-void"),
											"rt_w1d_sb_charge",
											[]any{alSym("+"), 1, []any{alSym("*"), alSym("cnt"), []any{alSym("+"), alSym("rs"), 1}}},
										},
									},
									[]any{
										alSym("call-void"),
										"rt_w1d_beam_step_run",
										alSym("ws"),
										alSym("b"),
										alSym("wq"),
										alSym("wf"),
										alSym("rs"),
										alSym("wg"),
										[]any{alSym("+"), alSym("base"), 1},
										alSym("cnt"),
										alSym("wk"),
										alSym("sl"),
									},
								},
							},
						},
					},
				},
				[]any{alSym("ret"), 1},
			},
		},
	}
}

// The pool walk of f32-beam-search and its builtin forms.
// local
func xaAirRtW1dBeamSearchB() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_pool_stamp",
			[]any{
				[]any{alSym("vp"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("st"), alSym("i64")},
				[]any{alSym("g32"), alSym("i64")},
				[]any{alSym("idp"), alSym("i64")},
				[]any{alSym("xmax"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("v"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("vp")}},
					[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("st")}},
					[]any{alSym("ip"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("idp")}},
					[]any{alSym("w"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("cnt")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("x"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("v"), alSym("i"), 4, 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("x"), 0},
								[]any{alSym(">="), alSym("x"), alSym("xmax")},
							},
							[]any{alSym("ret"), -1},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nw"),
									alSym("i64"),
									[]any{
										alSym("select"),
										[]any{
											alSym("!="),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("sp"), alSym("x"), 4, 0},
											},
											alSym("g32"),
										},
										1,
										0,
									},
								},
							},
							[]any{
								alSym("storex"),
								alSym("i32"),
								alSym("sp"),
								alSym("x"),
								4,
								0,
								[]any{alSym("trunc"), alSym("i32"), alSym("g32")},
							},
							[]any{
								alSym("storex"),
								alSym("i32"),
								alSym("ip"),
								alSym("w"),
								4,
								0,
								[]any{alSym("trunc"), alSym("i32"), alSym("x")},
							},
							[]any{alSym("set!"), alSym("w"), []any{alSym("+"), alSym("w"), alSym("nw")}},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), alSym("w")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_pool_merge",
			[]any{
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("k"), alSym("i64")},
				[]any{alSym("rn"), alSym("i64")},
				[]any{alSym("cur"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("idp"), alSym("i64")},
				[]any{alSym("w"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("hp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("h")}},
					[]any{alSym("n"), alSym("i64"), alSym("rn")},
					[]any{alSym("c"), alSym("i64"), alSym("cur")},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("w")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("key"),
								alSym("f64"),
								[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("bp")}, alSym("i"), 8, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("n"), alSym("k")},
								[]any{
									alSym("f<"),
									alSym("key"),
									[]any{alSym("loadx"), alSym("f64"), alSym("hp"), []any{alSym("-"), alSym("n"), 1}, 16, 0},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("j"),
										alSym("i64"),
										[]any{
											alSym("select"),
											[]any{alSym("<"), alSym("n"), alSym("k")},
											alSym("n"),
											[]any{alSym("-"), alSym("n"), 1},
										},
									},
									[]any{
										alSym("q"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("h"), []any{alSym("shl"), alSym("j"), 4}}},
									},
									[]any{alSym("go"), alSym("i64"), 1},
								},
								[]any{
									alSym("while"),
									[]any{alSym("and"), []any{alSym("!="), alSym("go"), 0}, []any{alSym(">"), alSym("j"), 0}},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("pk"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("q"), -16}}},
										[]any{
											alSym("if"),
											[]any{alSym("f>"), alSym("pk"), alSym("key")},
											[]any{
												alSym("progn"),
												[]any{alSym("store"), alSym("f64"), alSym("q"), 0, alSym("pk")},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("q"),
													8,
													[]any{alSym("load"), alSym("i64"), alSym("q"), -8},
												},
												[]any{alSym("set!"), alSym("q"), []any{alSym("ptr+"), alSym("q"), -16}},
												[]any{alSym("set!"), alSym("j"), []any{alSym("-"), alSym("j"), 1}},
											},
											[]any{alSym("set!"), alSym("go"), 0},
										},
									},
								},
								[]any{alSym("store"), alSym("f64"), alSym("q"), 0, alSym("key")},
								[]any{
									alSym("store"),
									alSym("f64"),
									alSym("q"),
									8,
									[]any{
										alSym("i64->f64"),
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("idp")}, alSym("i"), 4, 0},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("n"), alSym("k")},
									[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("j"), alSym("c")},
									[]any{alSym("set!"), alSym("c"), alSym("j")},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), []any{alSym("or"), []any{alSym("shl"), alSym("n"), 32}, alSym("c")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_beam_pool_run",
			[]any{
				[]any{alSym("ws"), alSym("i64")},
				[]any{alSym("b"), alSym("i64")},
				[]any{alSym("wq"), alSym("i64")},
				[]any{alSym("wf"), alSym("i64")},
				[]any{alSym("rs"), alSym("i64")},
				[]any{alSym("wg"), alSym("i64")},
				[]any{alSym("gb"), alSym("i64")},
				[]any{alSym("gs"), alSym("i64")},
				[]any{alSym("umax"), alSym("i64")},
				[]any{alSym("sl"), alSym("i64")},
				[]any{alSym("xmax"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("ids"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 2048}}},
					[]any{alSym("sa"), alSym("i64"), []any{alSym("+"), alSym("ws"), 11}},
					[]any{alSym("ga"), alSym("i64"), []any{alSym("+"), alSym("wg"), 11}},
					[]any{
						alSym("st"),
						alSym("i64"),
						[]any{alSym("+"), alSym("sa"), []any{alSym("shl"), alSym("sl"), 3}},
					},
					[]any{
						alSym("g32"),
						alSym("i64"),
						[]any{
							alSym("sext"),
							alSym("i64"),
							[]any{
								alSym("trunc"),
								alSym("i32"),
								[]any{
									alSym("f64->i64"),
									[]any{
										alSym("loadx"),
										alSym("f64"),
										[]any{alSym("i64->ptr"), alSym("sa")},
										[]any{alSym("-"), alSym("sl"), 1},
										8,
										0,
									},
								},
							},
						},
					},
					[]any{
						alSym("k"),
						alSym("i64"),
						[]any{
							alSym("f64->i64"),
							[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("sa")}, alSym("b"), 8, 0},
						},
					},
					[]any{
						alSym("ra"),
						alSym("i64"),
						[]any{alSym("+"), alSym("sa"), []any{alSym("shl"), []any{alSym("+"), alSym("b"), 4}, 3}},
					},
					[]any{
						alSym("ng"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wg")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					[]any{alSym("rn"), alSym("i64"), 0},
					[]any{alSym("cur"), alSym("i64"), 0},
					[]any{alSym("j"), alSym("i64"), 0},
					[]any{
						alSym("uf"),
						alSym("f64"),
						[]any{
							alSym("loadx"),
							alSym("f64"),
							[]any{alSym("i64->ptr"), alSym("sa")},
							[]any{alSym("-"), alSym("b"), 1},
							8,
							0,
						},
					},
					[]any{alSym("go"), alSym("i64"), 1},
				},
				[]any{alSym("call-void"), "rt_w1d_beam_sort_run", alSym("ws"), alSym("b"), alSym("k")},
				[]any{
					alSym("set!"),
					alSym("rn"),
					[]any{
						alSym("f64->i64"),
						[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("sa")}, alSym("b"), 8, 24},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("rn"), 0},
						[]any{alSym(">"), alSym("rn"), alSym("k")},
					},
					[]any{alSym("set!"), alSym("rn"), alSym("k")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), alSym("rn")},
					[]any{
						alSym("storex"),
						alSym("f64"),
						[]any{alSym("i64->ptr"), alSym("ra")},
						alSym("j"),
						16,
						8,
						[]any{
							alSym("fsub"),
							[]any{alSym("f"), -1.0},
							[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("ra")}, alSym("j"), 16, 8},
						},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
				[]any{alSym("set!"), alSym("cur"), alSym("rn")},
				[]any{
					alSym("if"),
					[]any{alSym("f<"), alSym("uf"), []any{alSym("f"), 0.0}},
					[]any{alSym("set!"), alSym("go"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("go"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("u"), alSym("i64"), []any{alSym("f64->i64"), alSym("uf")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("!="),
									[]any{alSym("f64->bits"), []any{alSym("i64->f64"), alSym("u")}},
									[]any{alSym("f64->bits"), alSym("uf")},
								},
								[]any{alSym(">"), alSym("u"), alSym("umax")},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("base"),
									alSym("i64"),
									[]any{alSym("+"), alSym("gb"), []any{alSym("*"), alSym("u"), alSym("gs")}},
								},
								[]any{
									alSym("cnt"),
									alSym("i64"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("ga")}, alSym("base"), 4, 0},
									},
								},
								[]any{alSym("w"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("cnt"), 0},
									[]any{alSym(">"), alSym("cnt"), 512},
									[]any{
										alSym(">"),
										[]any{alSym("+"), []any{alSym("+"), alSym("base"), 1}, alSym("cnt")},
										alSym("ng"),
									},
								},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sb"), 2},
								[]any{
									alSym("call-void"),
									"rt_w1d_sb_charge",
									[]any{alSym("+"), 1, []any{alSym("*"), alSym("cnt"), []any{alSym("+"), alSym("rs"), 1}}},
								},
							},
							[]any{
								alSym("set!"),
								alSym("w"),
								[]any{
									alSym("call"),
									"rt_w1d_pool_stamp",
									[]any{alSym("+"), alSym("ga"), []any{alSym("shl"), []any{alSym("+"), alSym("base"), 1}, 2}},
									alSym("cnt"),
									alSym("st"),
									alSym("g32"),
									alSym("ids"),
									alSym("xmax"),
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("w"), 0},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("w"), 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("r"), alSym("i64"), 0}},
									[]any{
										alSym("call-void"),
										"rt_w1d_f32_dots",
										[]any{alSym("+"), alSym("wq"), 11},
										[]any{alSym("+"), alSym("wf"), 11},
										alSym("rs"),
										alSym("rs"),
										alSym("ids"),
										0,
										alSym("w"),
										alSym("buf"),
									},
									[]any{
										alSym("set!"),
										alSym("r"),
										[]any{
											alSym("call"),
											"rt_w1d_pool_merge",
											alSym("ra"),
											alSym("k"),
											alSym("rn"),
											alSym("cur"),
											alSym("buf"),
											alSym("ids"),
											alSym("w"),
										},
									},
									[]any{alSym("set!"), alSym("rn"), []any{alSym("shr"), alSym("r"), 32}},
									[]any{alSym("set!"), alSym("cur"), []any{alSym("and"), alSym("r"), 4294967295}},
								},
							},
							[]any{
								alSym("while"),
								[]any{
									alSym("and"),
									[]any{alSym("<"), alSym("cur"), alSym("rn")},
									[]any{
										alSym("f<"),
										[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("ra")}, alSym("cur"), 16, 8},
										[]any{alSym("f"), 0.0},
									},
								},
								[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("cur"), alSym("rn")},
								[]any{alSym("set!"), alSym("go"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("set!"),
										alSym("uf"),
										[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("ra")}, alSym("cur"), 16, 8},
									},
									[]any{
										alSym("storex"),
										alSym("f64"),
										[]any{alSym("i64->ptr"), alSym("ra")},
										alSym("cur"),
										16,
										8,
										[]any{alSym("fsub"), []any{alSym("f"), -1.0}, alSym("uf")},
									},
									[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 1}},
								},
							},
						},
					},
				},
				[]any{alSym("set!"), alSym("j"), 0},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), alSym("rn")},
					[]any{
						alSym("storex"),
						alSym("f64"),
						[]any{alSym("i64->ptr"), alSym("ra")},
						alSym("j"),
						16,
						8,
						[]any{
							alSym("fsub"),
							[]any{alSym("f"), -1.0},
							[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("ra")}, alSym("j"), 16, 8},
						},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
				[]any{alSym("call-void"), "rt_w1d_pairs_reverse", alSym("ra"), alSym("rn")},
				[]any{
					alSym("storex"),
					alSym("f64"),
					[]any{alSym("i64->ptr"), alSym("sa")},
					alSym("b"),
					8,
					8,
					[]any{alSym("f"), 0.0},
				},
				[]any{
					alSym("storex"),
					alSym("f64"),
					[]any{alSym("i64->ptr"), alSym("sa")},
					alSym("b"),
					8,
					24,
					[]any{alSym("i64->f64"), alSym("rn")},
				},
				[]any{
					alSym("storex"),
					alSym("f64"),
					[]any{alSym("i64->ptr"), alSym("sa")},
					[]any{alSym("-"), alSym("b"), 1},
					8,
					0,
					[]any{alSym("f"), -1.0},
				},
				[]any{alSym("ret"), 1},
			},
		},
		alSym("__beam_b__"),
		alSym("__beam_fbip__"),
	}
}

// Builds the copying and in-place FBIP entry routines for `f32-beam-search`.
// local
func xaAirRtW1dBeamEntries() any {
	params := []any{
		[]any{alSym("s"), alSym("val")},
		[]any{alSym("b_v"), alSym("val")},
		[]any{alSym("q"), alSym("val")},
		[]any{alSym("fl"), alSym("val")},
		[]any{alSym("rs_v"), alSym("val")},
		[]any{alSym("g"), alSym("val")},
		[]any{alSym("gb_v"), alSym("val")},
		[]any{alSym("gs_v"), alSym("val")},
		[]any{alSym("skip"), alSym("val")},
		[]any{alSym("sl_v"), alSym("val")},
	}
	runCall := []any{
		alSym("call"),
		"rt_w1d_beam_search_run",
		[]any{alSym("val->i64"), alSym("__target__")},
		[]any{alSym("sar"), []any{alSym("val->i64"), alSym("b_v")}, 3},
		[]any{alSym("val->i64"), alSym("q")},
		[]any{alSym("val->i64"), alSym("fl")},
		[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rs_v")}, 3},
		[]any{alSym("val->i64"), alSym("g")},
		[]any{alSym("sar"), []any{alSym("val->i64"), alSym("gb_v")}, 3},
		[]any{alSym("sar"), []any{alSym("val->i64"), alSym("gs_v")}, 3},
		[]any{alSym("val->i64"), alSym("skip")},
		[]any{alSym("sar"), []any{alSym("val->i64"), alSym("sl_v")}, 3},
		alSym("lim"),
	}
	return alCons(xaAirRtPalFfiSub(
		[]any{
			alSym("routine"),
			"rt_b_f32_beam_search",
			alSym("__params__"),
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("lim"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_w1d_beam_search_chk",
							alSym("s"),
							alSym("b_v"),
							alSym("q"),
							alSym("fl"),
							alSym("rs_v"),
							alSym("g"),
							alSym("gb_v"),
							alSym("gs_v"),
							alSym("skip"),
							alSym("sl_v"),
						},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("lim"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("c"), alSym("val"), []any{alSym("call"), "rt_w1d_f64v_copy", alSym("s")}}},
					[]any{alSym("if"), []any{alSym("=="), alSym("__run__"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{alSym("ret"), alSym("c")},
				},
			},
		},
		[]any{
			alCons(alSym("__params__"), params),
			alCons(alSym("__run__"), xaAirRtPalFfiSub(runCall, []any{alCons(alSym("__target__"), alSym("c"))})),
		},
	), xaAirRtPalFfiSub(
		[]any{
			alSym("routine"),
			"rt_fbip_f32_beam_search",
			alSym("__params__"),
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("s")}, 0},
				[]any{
					alSym("tailcall"),
					"rt_b_f32_beam_search",
					alSym("s"),
					alSym("b_v"),
					alSym("q"),
					alSym("fl"),
					alSym("rs_v"),
					alSym("g"),
					alSym("gb_v"),
					alSym("gs_v"),
					alSym("skip"),
					alSym("sl_v"),
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("lim"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_w1d_beam_search_chk",
							alSym("s"),
							alSym("b_v"),
							alSym("q"),
							alSym("fl"),
							alSym("rs_v"),
							alSym("g"),
							alSym("gb_v"),
							alSym("gs_v"),
							alSym("skip"),
							alSym("sl_v"),
						},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("lim"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("__run__"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{alSym("ret"), alSym("s")},
			},
		},
		[]any{
			alCons(alSym("__params__"), params),
			alCons(alSym("__run__"), xaAirRtPalFfiSub(runCall, []any{alCons(alSym("__target__"), alSym("s"))})),
		},
	))
}

// Returns the f32-beam-search routines (argument checks, heap and pool walks, builtin forms).
func xaAirRtW1dBeamSearchRoutines() any {
	ents := xaAirRtW1dBeamEntries()
	return xaAirRtW1dConcat(
		[]any{
			xaAirRtW1dBeamSearchA(),
			xaAirRtPalFfiSub(
				xaAirRtW1dBeamSearchB(),
				[]any{alCons(alSym("__beam_b__"), alHead(ents)), alCons(alSym("__beam_fbip__"), alTail(ents))},
			),
		},
	)
}

// Argument checks and kernels of the code row scans.
// local
func xaAirRtW1dCodeScanA() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_code_rows_chk",
			[]any{
				[]any{alSym("c"), alSym("val")},
				[]any{alSym("w_v"), alSym("val")},
				[]any{alSym("st_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
				[]any{alSym("out"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("c")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("out")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wc"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wc")}, -5},
								248,
							},
							248,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_u8v", alSym("wc")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wo"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wo")}, -5},
								248,
							},
							56,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_f64v", alSym("wo")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("w_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("st_v")},
									[]any{alSym("val->i64"), alSym("cnt_v")},
								},
							},
							7,
						},
						0,
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_num"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("w"), alSym("i64"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("w_v")}, 3}},
						[]any{
							alSym("st"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("st_v")}, 3},
						},
						[]any{
							alSym("cnt"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
						},
						[]any{
							alSym("nc"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wc")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("w"), 0},
							[]any{alSym("<"), alSym("st"), 0},
							[]any{alSym("<"), alSym("cnt"), 0},
							[]any{
								alSym(">"),
								alSym("cnt"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wo")}, 3},
							},
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("w"), 0},
								[]any{
									alSym("or"),
									[]any{alSym(">"), alSym("st"), alSym("nc")},
									[]any{
										alSym(">"),
										[]any{alSym("+"), alSym("st"), alSym("cnt")},
										[]any{alSym("udiv"), alSym("nc"), alSym("w")},
									},
								},
							},
						},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{
								alSym("+"),
								1,
								[]any{
									alSym("+"),
									alSym("cnt"),
									[]any{alSym("shr"), []any{alSym("*"), alSym("cnt"), alSym("w")}, 3},
								},
							},
						},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ham_chk",
			[]any{
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("c"), alSym("val")},
				[]any{alSym("nb_v"), alSym("val")},
				[]any{alSym("st_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
				[]any{alSym("out"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wq"), alSym("i64"), []any{alSym("val->i64"), alSym("q")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wq"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wq")}, -5},
								248,
							},
							248,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_u8v", alSym("wq")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("call"),
							"rt_w1d_code_rows_chk",
							alSym("c"),
							alSym("nb_v"),
							alSym("st_v"),
							alSym("cnt_v"),
							alSym("out"),
						},
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym(">"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("nb_v")}, 3},
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wq")}, 3},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_adc_chk",
			[]any{
				[]any{alSym("c"), alSym("val")},
				[]any{alSym("m_v"), alSym("val")},
				[]any{alSym("lut"), alSym("val")},
				[]any{alSym("st_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
				[]any{alSym("out"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wl"), alSym("i64"), []any{alSym("val->i64"), alSym("lut")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wl"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wl")}, -5},
								248,
							},
							56,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_f64v", alSym("wl")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("call"),
							"rt_w1d_code_rows_chk",
							alSym("c"),
							alSym("m_v"),
							alSym("st_v"),
							alSym("cnt_v"),
							alSym("out"),
						},
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym(">"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("m_v")}, 3},
						[]any{
							alSym("shr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wl")}, 3},
							8,
						},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ham_run",
			[]any{
				[]any{alSym("qp"), alSym("i64")},
				[]any{alSym("cp"), alSym("i64")},
				[]any{alSym("nb"), alSym("i64")},
				[]any{alSym("st"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("o"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("op")}},
					[]any{alSym("lim"), alSym("i64"), []any{alSym("and"), alSym("nb"), -8}},
					[]any{
						alSym("rp"),
						alSym("i64"),
						[]any{alSym("+"), alSym("cp"), []any{alSym("*"), alSym("st"), alSym("nb")}},
					},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("cnt")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("j"), alSym("i64"), 0}, []any{alSym("d"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), alSym("lim")},
							[]any{
								alSym("set!"),
								alSym("d"),
								[]any{
									alSym("+"),
									alSym("d"),
									[]any{
										alSym("popcnt"),
										[]any{
											alSym("xor"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("qp"), alSym("j")}},
												0,
											},
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("rp"), alSym("j")}},
												0,
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), alSym("nb")},
							[]any{
								alSym("set!"),
								alSym("d"),
								[]any{
									alSym("+"),
									alSym("d"),
									[]any{
										alSym("popcnt"),
										[]any{
											alSym("xor"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("qp"), alSym("j")}},
													0,
												},
											},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("rp"), alSym("j")}},
													0,
												},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
						},
						[]any{
							alSym("storex"),
							alSym("f64"),
							alSym("o"),
							alSym("i"),
							8,
							0,
							[]any{alSym("i64->f64"), alSym("d")},
						},
					},
					[]any{alSym("set!"), alSym("rp"), []any{alSym("+"), alSym("rp"), alSym("nb")}},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_adc_run",
			[]any{
				[]any{alSym("cp"), alSym("i64")},
				[]any{alSym("m"), alSym("i64")},
				[]any{alSym("lp"), alSym("i64")},
				[]any{alSym("st"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("o"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("op")}},
					[]any{alSym("l"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("lp")}},
					[]any{
						alSym("rp"),
						alSym("i64"),
						[]any{alSym("+"), alSym("cp"), []any{alSym("*"), alSym("st"), alSym("m")}},
					},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("cnt")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("r"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("rp")}},
							[]any{alSym("j"), alSym("i64"), 0},
							[]any{alSym("s0"), alSym("f64"), []any{alSym("f"), 0.0}},
							[]any{alSym("s1"), alSym("f64"), []any{alSym("f"), 0.0}},
							[]any{alSym("s2"), alSym("f64"), []any{alSym("f"), 0.0}},
							[]any{alSym("s3"), alSym("f64"), []any{alSym("f"), 0.0}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<="), []any{alSym("+"), alSym("j"), 4}, alSym("m")},
							[]any{
								alSym("set!"),
								alSym("s0"),
								[]any{
									alSym("fadd"),
									alSym("s0"),
									[]any{
										alSym("loadx"),
										alSym("f64"),
										alSym("l"),
										[]any{
											alSym("+"),
											[]any{alSym("shl"), alSym("j"), 8},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), alSym("r"), alSym("j"), 1, 0},
											},
										},
										8,
										0,
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("s1"),
								[]any{
									alSym("fadd"),
									alSym("s1"),
									[]any{
										alSym("loadx"),
										alSym("f64"),
										alSym("l"),
										[]any{
											alSym("+"),
											[]any{alSym("shl"), []any{alSym("+"), alSym("j"), 1}, 8},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), alSym("r"), []any{alSym("+"), alSym("j"), 1}, 1, 0},
											},
										},
										8,
										0,
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("s2"),
								[]any{
									alSym("fadd"),
									alSym("s2"),
									[]any{
										alSym("loadx"),
										alSym("f64"),
										alSym("l"),
										[]any{
											alSym("+"),
											[]any{alSym("shl"), []any{alSym("+"), alSym("j"), 2}, 8},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), alSym("r"), []any{alSym("+"), alSym("j"), 2}, 1, 0},
											},
										},
										8,
										0,
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("s3"),
								[]any{
									alSym("fadd"),
									alSym("s3"),
									[]any{
										alSym("loadx"),
										alSym("f64"),
										alSym("l"),
										[]any{
											alSym("+"),
											[]any{alSym("shl"), []any{alSym("+"), alSym("j"), 3}, 8},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), alSym("r"), []any{alSym("+"), alSym("j"), 3}, 1, 0},
											},
										},
										8,
										0,
									},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 4}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("j"), alSym("m")},
							[]any{
								alSym("set!"),
								alSym("s0"),
								[]any{
									alSym("fadd"),
									alSym("s0"),
									[]any{
										alSym("loadx"),
										alSym("f64"),
										alSym("l"),
										[]any{
											alSym("+"),
											[]any{alSym("shl"), alSym("j"), 8},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), alSym("r"), alSym("j"), 1, 0},
											},
										},
										8,
										0,
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), []any{alSym("+"), alSym("j"), 1}, alSym("m")},
							[]any{
								alSym("set!"),
								alSym("s1"),
								[]any{
									alSym("fadd"),
									alSym("s1"),
									[]any{
										alSym("loadx"),
										alSym("f64"),
										alSym("l"),
										[]any{
											alSym("+"),
											[]any{alSym("shl"), []any{alSym("+"), alSym("j"), 1}, 8},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), alSym("r"), []any{alSym("+"), alSym("j"), 1}, 1, 0},
											},
										},
										8,
										0,
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), []any{alSym("+"), alSym("j"), 2}, alSym("m")},
							[]any{
								alSym("set!"),
								alSym("s2"),
								[]any{
									alSym("fadd"),
									alSym("s2"),
									[]any{
										alSym("loadx"),
										alSym("f64"),
										alSym("l"),
										[]any{
											alSym("+"),
											[]any{alSym("shl"), []any{alSym("+"), alSym("j"), 2}, 8},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), alSym("r"), []any{alSym("+"), alSym("j"), 2}, 1, 0},
											},
										},
										8,
										0,
									},
								},
							},
						},
						[]any{
							alSym("storex"),
							alSym("f64"),
							alSym("o"),
							alSym("i"),
							8,
							0,
							[]any{
								alSym("fadd"),
								[]any{alSym("fadd"), alSym("s0"), alSym("s1")},
								[]any{alSym("fadd"), alSym("s2"), alSym("s3")},
							},
						},
					},
					[]any{alSym("set!"), alSym("rp"), []any{alSym("+"), alSym("rp"), alSym("m")}},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret")},
			},
		},
	}
}

// Public code row scan builtins: copying (rt_b_*) and in-place FBIP (rt_fbip_*, unique out) forms.
// local
func xaAirRtW1dCodeScanB() any {
	return xaAirRtW1dConcat(
		xaAirRtSubRows(
			[]any{
				[]any{
					alSym("routine"),
					alSym("__bnm__"),
					[]any{
						[]any{alSym("__a1__"), alSym("val")},
						[]any{alSym("__a2__"), alSym("val")},
						[]any{alSym("__a3__"), alSym("val")},
						[]any{alSym("st_v"), alSym("val")},
						[]any{alSym("cnt_v"), alSym("val")},
						[]any{alSym("out"), alSym("val")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("call"),
								alSym("__chk__"),
								alSym("__a1__"),
								alSym("__a2__"),
								alSym("__a3__"),
								alSym("st_v"),
								alSym("cnt_v"),
								alSym("out"),
							},
							0,
						},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("o"), alSym("val"), []any{alSym("call"), "rt_w1d_f64v_copy", alSym("out")}}},
						[]any{
							alSym("call-void"),
							alSym("__run__"),
							alSym("__r1__"),
							alSym("__r2__"),
							alSym("__r3__"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("st_v")}, 3},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
							[]any{alSym("+"), []any{alSym("val->i64"), alSym("o")}, 11},
						},
						[]any{alSym("ret"), alSym("o")},
					},
				},
				[]any{
					alSym("routine"),
					alSym("__fnm__"),
					[]any{
						[]any{alSym("__a1__"), alSym("val")},
						[]any{alSym("__a2__"), alSym("val")},
						[]any{alSym("__a3__"), alSym("val")},
						[]any{alSym("st_v"), alSym("val")},
						[]any{alSym("cnt_v"), alSym("val")},
						[]any{alSym("out"), alSym("val")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{
						alSym("if"),
						alSym("__guard__"),
						[]any{
							alSym("tailcall"),
							alSym("__bnm__"),
							alSym("__a1__"),
							alSym("__a2__"),
							alSym("__a3__"),
							alSym("st_v"),
							alSym("cnt_v"),
							alSym("out"),
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("call"),
								alSym("__chk__"),
								alSym("__a1__"),
								alSym("__a2__"),
								alSym("__a3__"),
								alSym("st_v"),
								alSym("cnt_v"),
								alSym("out"),
							},
							0,
						},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("call-void"),
						alSym("__run__"),
						alSym("__r1__"),
						alSym("__r2__"),
						alSym("__r3__"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("st_v")}, 3},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
			[]any{
				alSym("__bnm__"),
				alSym("__fnm__"),
				alSym("__a1__"),
				alSym("__a2__"),
				alSym("__a3__"),
				alSym("__chk__"),
				alSym("__run__"),
				alSym("__r1__"),
				alSym("__r2__"),
				alSym("__r3__"),
				alSym("__guard__"),
			},
			[]any{
				[]any{
					alSym("routine"),
					"rt_b_u8_vec_hamming_rows",
					"rt_fbip_u8_vec_hamming_rows",
					alSym("q"),
					alSym("c"),
					alSym("nb_v"),
					"rt_w1d_ham_chk",
					"rt_w1d_ham_run",
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("q")}, 11},
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("c")}, 11},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("nb_v")}, 3},
					[]any{alSym("=="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("out")}, 0},
				},
				[]any{
					alSym("routine"),
					"rt_b_u8_vec_adc_rows",
					"rt_fbip_u8_vec_adc_rows",
					alSym("c"),
					alSym("m_v"),
					alSym("lut"),
					"rt_w1d_adc_chk",
					"rt_w1d_adc_run",
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("c")}, 11},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("m_v")}, 3},
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("lut")}, 11},
					[]any{
						alSym("or"),
						[]any{
							alSym("=="),
							[]any{alSym("val->i64"), alSym("out")},
							[]any{alSym("val->i64"), alSym("lut")},
						},
						[]any{alSym("=="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("out")}, 0},
					},
				},
			},
			nil,
		),
	)
}

// Returns the compact-code row scan routines (u8-vec-hamming-rows, u8-vec-adc-rows).
func xaAirRtW1dCodeScanRoutines() any {
	return xaAirRtW1dConcat([]any{xaAirRtW1dCodeScanA(), xaAirRtW1dCodeScanB()})
}

// Rectangle geometry, overlap-safe move and row-copy kernels shared by the 2D byte copies.
// local
func xaAirRtW1dU82dA() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_span2d_ok",
			[]any{
				[]any{alSym("len"), alSym("i64")},
				[]any{alSym("off"), alSym("i64")},
				[]any{alSym("st"), alSym("i64")},
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("rows"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("len"), alSym("off")}}},
				[]any{alSym("if"), []any{alSym("u>"), alSym("w"), alSym("rem")}, []any{alSym("ret"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("rows"), 1}, []any{alSym("=="), alSym("st"), 0}},
					[]any{alSym("ret"), 1},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{
							alSym("u<="),
							[]any{alSym("-"), alSym("rows"), 1},
							[]any{alSym("udiv"), []any{alSym("-"), alSym("rem"), alSym("w")}, alSym("st")},
						},
						1,
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_mul_sat62",
			[]any{[]any{alSym("a"), alSym("i64")}, []any{alSym("b"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("a"), 0}, []any{alSym("=="), alSym("b"), 0}},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("a"), []any{alSym("udiv"), 4611686018427387904, alSym("b")}},
				[]any{alSym("ret"), 4611686018427387904},
			},
			[]any{alSym("ret"), []any{alSym("*"), alSym("a"), alSym("b")}},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_u8_move",
			[]any{
				[]any{alSym("d"), alSym("i64")},
				[]any{alSym("s"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("d"), alSym("s")},
					[]any{alSym("=="), alSym("n"), 0},
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("u<="), []any{alSym("+"), alSym("s"), alSym("n")}, alSym("d")},
					[]any{alSym("u<="), []any{alSym("+"), alSym("d"), alSym("n")}, alSym("s")},
				},
				[]any{
					alSym("progn"),
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("d")},
						[]any{alSym("i64->ptr"), alSym("s")},
						alSym("n"),
					},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u<"), alSym("d"), alSym("s")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("gap"), alSym("i64"), []any{alSym("-"), alSym("s"), alSym("d")}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>="), alSym("gap"), 64},
						[]any{
							alSym("while"),
							[]any{alSym("u<"), alSym("i"), alSym("n")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("k"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("u<"), alSym("gap"), []any{alSym("-"), alSym("n"), alSym("i")}},
											alSym("gap"),
											[]any{alSym("-"), alSym("n"), alSym("i")},
										},
									},
								},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), alSym("i")}},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("s"), alSym("i")}},
									alSym("k"),
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("k")}},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("while"),
								[]any{alSym("u<="), []any{alSym("+"), alSym("i"), 8}, alSym("n")},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), alSym("i")}},
									0,
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("s"), alSym("i")}},
										0,
									},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("u<"), alSym("i"), alSym("n")},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), alSym("i")}},
									0,
									[]any{
										alSym("load"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("s"), alSym("i")}},
										0,
									},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("gap"), alSym("i64"), []any{alSym("-"), alSym("d"), alSym("s")}},
						[]any{alSym("j"), alSym("i64"), alSym("n")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>="), alSym("gap"), 64},
						[]any{
							alSym("while"),
							[]any{alSym("u>"), alSym("j"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("k"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym("u<"), alSym("gap"), alSym("j")}, alSym("gap"), alSym("j")},
									},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("-"), alSym("j"), alSym("k")}},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), alSym("j")}},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("s"), alSym("j")}},
									alSym("k"),
								},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("while"),
								[]any{alSym("u>="), alSym("j"), 8},
								[]any{alSym("set!"), alSym("j"), []any{alSym("-"), alSym("j"), 8}},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), alSym("j")}},
									0,
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("s"), alSym("j")}},
										0,
									},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("u>"), alSym("j"), 0},
								[]any{alSym("set!"), alSym("j"), []any{alSym("-"), alSym("j"), 1}},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("d"), alSym("j")}},
									0,
									[]any{
										alSym("load"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("s"), alSym("j")}},
										0,
									},
								},
							},
						},
					},
				},
			},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_blit2d_rows",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("dst"), alSym("i64")},
				[]any{alSym("sp"), alSym("i64")},
				[]any{alSym("sst"), alSym("i64")},
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("rows"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("dst"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("s1"),
							alSym("i64"),
							[]any{
								alSym("+"),
								alSym("sp"),
								[]any{alSym("*"), []any{alSym("-"), alSym("rows"), 1}, alSym("sst")},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u>="), alSym("w"), 32},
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
						[]any{alSym("tailcall"), "rt_w1f_u8_copy_avx", alSym("dp"), alSym("s1"), alSym("w")},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("dp")},
						[]any{alSym("i64->ptr"), alSym("s1")},
						alSym("w"),
					},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("k"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("u<"), alSym("dst"), alSym("w")}, alSym("dst"), alSym("w")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("u>="), alSym("k"), 32},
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
					[]any{
						alSym("tailcall"),
						"rt_w1f_blit2d_rows_avx",
						alSym("dp"),
						alSym("dst"),
						alSym("sp"),
						alSym("sst"),
						alSym("w"),
						alSym("rows"),
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("r"), alSym("i64"), alSym("rows")},
						[]any{alSym("d"), alSym("i64"), alSym("dp")},
						[]any{alSym("s"), alSym("i64"), alSym("sp")},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("r"), 1},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), alSym("d")},
							[]any{alSym("i64->ptr"), alSym("s")},
							alSym("k"),
						},
						[]any{alSym("set!"), alSym("d"), []any{alSym("+"), alSym("d"), alSym("dst")}},
						[]any{alSym("set!"), alSym("s"), []any{alSym("+"), alSym("s"), alSym("sst")}},
						[]any{alSym("set!"), alSym("r"), []any{alSym("-"), alSym("r"), 1}},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("d")},
						[]any{alSym("i64->ptr"), alSym("s")},
						alSym("w"),
					},
				},
			},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_blit2d_self",
			[]any{
				[]any{alSym("d"), alSym("val")},
				[]any{alSym("doff"), alSym("i64")},
				[]any{alSym("soff"), alSym("i64")},
				[]any{alSym("st"), alSym("i64")},
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("rows"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u<="), alSym("st"), alSym("w")},
				[]any{
					alSym("call-void"),
					"rt_w1d_u8_move",
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("d")}, []any{alSym("+"), 11, alSym("doff")}},
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("d")}, []any{alSym("+"), 11, alSym("soff")}},
					[]any{
						alSym("+"),
						[]any{alSym("*"), []any{alSym("-"), alSym("rows"), 1}, alSym("st")},
						alSym("w"),
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("doff"), alSym("soff")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("i"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("rows")},
							[]any{
								alSym("call-void"),
								"rt_w1d_u8_move",
								[]any{
									alSym("+"),
									[]any{alSym("val->i64"), alSym("d")},
									[]any{
										alSym("+"),
										11,
										[]any{alSym("+"), alSym("doff"), []any{alSym("*"), alSym("i"), alSym("st")}},
									},
								},
								[]any{
									alSym("+"),
									[]any{alSym("val->i64"), alSym("d")},
									[]any{
										alSym("+"),
										11,
										[]any{alSym("+"), alSym("soff"), []any{alSym("*"), alSym("i"), alSym("st")}},
									},
								},
								alSym("w"),
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("i"), alSym("i64"), alSym("rows")}},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("i"), 0},
							[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
							[]any{
								alSym("call-void"),
								"rt_w1d_u8_move",
								[]any{
									alSym("+"),
									[]any{alSym("val->i64"), alSym("d")},
									[]any{
										alSym("+"),
										11,
										[]any{alSym("+"), alSym("doff"), []any{alSym("*"), alSym("i"), alSym("st")}},
									},
								},
								[]any{
									alSym("+"),
									[]any{alSym("val->i64"), alSym("d")},
									[]any{
										alSym("+"),
										11,
										[]any{alSym("+"), alSym("soff"), []any{alSym("*"), alSym("i"), alSym("st")}},
									},
								},
								alSym("w"),
							},
						},
					},
				},
			},
			[]any{alSym("ret"), alSym("d")},
		},
	}
}

// Checked entries of the 2D byte copies: copying (rt_b_*) and in-place FBIP (rt_fbip_*, affine destination) forms.
// local
func xaAirRtW1dU82dB() any {
	cpTmpl := []any{
		alSym("let"),
		[]any{
			[]any{
				alSym("total"),
				alSym("i64"),
				[]any{alSym("and"), []any{alSym("+"), alSym("__len__"), 23}, -8},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sb"), 2},
			[]any{
				alSym("call-void"),
				"rt_w1d_sb_charge",
				[]any{
					alSym("+"),
					1,
					[]any{
						alSym("shr"),
						[]any{
							alSym("+"),
							alSym("total"),
							[]any{alSym("call"), "rt_w1d_mul_sat62", alSym("r"), alSym("__wid__")},
						},
						6,
					},
				},
			},
		},
		[]any{alSym("set!"), alSym("obj"), []any{alSym("call"), "rt_alloc", alSym("total")}},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("src"),
					alSym("i64"),
					[]any{alSym("-"), []any{alSym("val->i64"), alSym("__vec__")}, 5},
				},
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
		},
	}
	copyWrap := xaAirRtSubRows(
		[]any{
			alSym("routine"),
			alSym("__nm__"),
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off"), alSym("val")},
				[]any{alSym("st"), alSym("val")},
				[]any{alSym("rows"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_u8_copy_str_2d",
				alSym("v"),
				alSym("off"),
				alSym("st"),
				alSym("rows"),
				alSym("s"),
				alSym("__af__"),
			},
		},
		[]any{alSym("__nm__"), alSym("__af__")},
		[]any{
			[]any{alSym("routine"), "rt_b_u8_vec_copy_str_2d", 0},
			[]any{alSym("routine"), "rt_fbip_u8_vec_copy_str_2d", 1},
		},
		nil,
	)
	blitWrap := xaAirRtSubRows(
		[]any{
			alSym("routine"),
			alSym("__nm__"),
			[]any{
				[]any{alSym("d"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("soff"), alSym("val")},
				[]any{alSym("sst"), alSym("val")},
				[]any{alSym("w"), alSym("val")},
				[]any{alSym("rows"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_u8_blit_2d",
				alSym("__af__"),
				alSym("d"),
				alSym("doff"),
				alSym("dst"),
				alSym("s"),
				alSym("soff"),
				alSym("sst"),
				alSym("w"),
				alSym("rows"),
			},
		},
		[]any{alSym("__nm__"), alSym("__af__")},
		[]any{
			[]any{alSym("routine"), "rt_b_u8_vec_blit_2d", 0},
			[]any{alSym("routine"), "rt_fbip_u8_vec_blit_2d", 1},
		},
		nil,
	)
	core := xaAirRtPalFfiSub(
		[]any{
			[]any{
				alSym("routine"),
				"rt_w1d_u8_copy_str_2d",
				[]any{
					[]any{alSym("v"), alSym("val")},
					[]any{alSym("off"), alSym("val")},
					[]any{alSym("st_v"), alSym("val")},
					[]any{alSym("rows_v"), alSym("val")},
					[]any{alSym("s"), alSym("val")},
					[]any{alSym("affine"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("vw"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("vw"), 7}, 5},
						[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("vw")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vw")}, -5},
								248,
							},
							248,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("vw")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("s")}, 7}, 2},
						[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("off")},
									[]any{
										alSym("or"),
										[]any{alSym("val->i64"), alSym("st_v")},
										[]any{alSym("val->i64"), alSym("rows_v")},
									},
								},
								7,
							},
							0,
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("off")}, 3}},
							[]any{
								alSym("st"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("st_v")}, 3},
							},
							[]any{
								alSym("r"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rows_v")}, 3},
							},
							[]any{
								alSym("len"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vw")}, 3},
							},
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("s")}},
									6,
								},
							},
							[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
							[]any{alSym("obj"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("st"), 0},
								[]any{alSym("<"), alSym("r"), 0},
								[]any{alSym("u>"), alSym("i"), alSym("len")},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("r"), 0}, []any{alSym("=="), alSym("n"), 0}},
							[]any{alSym("ret"), alSym("v")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("call"),
									"rt_w1d_span2d_ok",
									alSym("len"),
									alSym("i"),
									alSym("st"),
									alSym("n"),
									alSym("r"),
								},
								0,
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("affine"), 0},
								[]any{alSym("!="), alSym("sb"), 2},
								[]any{
									alSym("=="),
									[]any{
										alSym("call"),
										"rt_w1d_vec_writable",
										[]any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5},
									},
									1,
								},
							},
							[]any{alSym("set!"), alSym("obj"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
							alSym("__cp_str__"),
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("res"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("obj"), 5}}}},
							[]any{
								alSym("call-void"),
								"rt_w1d_blit2d_rows",
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("res")}, []any{alSym("+"), 11, alSym("i")}},
								alSym("st"),
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("s")}, 14},
								0,
								alSym("n"),
								alSym("r"),
							},
							[]any{alSym("ret"), alSym("res")},
						},
					},
				},
			},
			[]any{
				alSym("routine"),
				"rt_w1d_u8_blit_2d",
				[]any{
					[]any{alSym("affine"), alSym("i64")},
					[]any{alSym("d"), alSym("val")},
					[]any{alSym("doff_v"), alSym("val")},
					[]any{alSym("dst_v"), alSym("val")},
					[]any{alSym("s"), alSym("val")},
					[]any{alSym("soff_v"), alSym("val")},
					[]any{alSym("sst_v"), alSym("val")},
					[]any{alSym("w_v"), alSym("val")},
					[]any{alSym("rows_v"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("d")}},
						[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
						[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
								248,
							},
							248,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 5},
						[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("sw")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, -5},
								248,
							},
							248,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("sw")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{
										alSym("or"),
										[]any{alSym("val->i64"), alSym("doff_v")},
										[]any{alSym("val->i64"), alSym("dst_v")},
									},
									[]any{
										alSym("or"),
										[]any{
											alSym("or"),
											[]any{alSym("val->i64"), alSym("soff_v")},
											[]any{alSym("val->i64"), alSym("sst_v")},
										},
										[]any{
											alSym("or"),
											[]any{alSym("val->i64"), alSym("w_v")},
											[]any{alSym("val->i64"), alSym("rows_v")},
										},
									},
								},
								7,
							},
							0,
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("doff"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
							},
							[]any{
								alSym("dst"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("dst_v")}, 3},
							},
							[]any{
								alSym("soff"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("soff_v")}, 3},
							},
							[]any{
								alSym("sst"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("sst_v")}, 3},
							},
							[]any{alSym("w"), alSym("i64"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("w_v")}, 3}},
							[]any{
								alSym("r"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rows_v")}, 3},
							},
							[]any{
								alSym("dlen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
							},
							[]any{
								alSym("slen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, 3},
							},
							[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
							[]any{
								alSym("same"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("=="), alSym("dw"), alSym("sw")}, 1, 0},
							},
							[]any{alSym("reuse"), alSym("i64"), 0},
							[]any{alSym("obj"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("dst"), 0},
								[]any{alSym("<"), alSym("sst"), 0},
								[]any{alSym("<"), alSym("w"), 0},
								[]any{alSym("<"), alSym("r"), 0},
								[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
								[]any{alSym("u>"), alSym("soff"), alSym("slen")},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("r"), 0}, []any{alSym("=="), alSym("w"), 0}},
							[]any{alSym("ret"), alSym("d")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("=="),
									[]any{
										alSym("call"),
										"rt_w1d_span2d_ok",
										alSym("dlen"),
										alSym("doff"),
										alSym("dst"),
										alSym("w"),
										alSym("r"),
									},
									0,
								},
								[]any{
									alSym("=="),
									[]any{
										alSym("call"),
										"rt_w1d_span2d_ok",
										alSym("slen"),
										alSym("soff"),
										alSym("sst"),
										alSym("w"),
										alSym("r"),
									},
									0,
								},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("same"), 1},
								[]any{alSym("=="), alSym("doff"), alSym("soff")},
								[]any{alSym("=="), alSym("dst"), alSym("sst")},
							},
							[]any{alSym("ret"), alSym("d")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("affine"), 0},
								[]any{alSym("!="), alSym("sb"), 2},
								[]any{
									alSym("=="),
									[]any{
										alSym("call"),
										"rt_w1d_vec_writable",
										[]any{alSym("-"), []any{alSym("val->i64"), alSym("d")}, 5},
									},
									1,
								},
							},
							[]any{alSym("set!"), alSym("reuse"), 1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("=="), alSym("reuse"), 1}, []any{alSym("=="), alSym("same"), 1}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("dst"), alSym("sst")},
								[]any{
									alSym("tailcall"),
									"rt_w1d_blit2d_self",
									alSym("d"),
									alSym("doff"),
									alSym("soff"),
									alSym("dst"),
									alSym("w"),
									alSym("r"),
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{
											alSym("u<"),
											alSym("soff"),
											[]any{
												alSym("+"),
												[]any{
													alSym("+"),
													alSym("doff"),
													[]any{alSym("*"), []any{alSym("-"), alSym("r"), 1}, alSym("dst")},
												},
												alSym("w"),
											},
										},
										[]any{
											alSym("u<"),
											alSym("doff"),
											[]any{
												alSym("+"),
												[]any{
													alSym("+"),
													alSym("soff"),
													[]any{alSym("*"), []any{alSym("-"), alSym("r"), 1}, alSym("sst")},
												},
												alSym("w"),
											},
										},
									},
									[]any{alSym("set!"), alSym("reuse"), 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("reuse"), 1},
							[]any{alSym("set!"), alSym("obj"), []any{alSym("-"), []any{alSym("val->i64"), alSym("d")}, 5}},
							alSym("__cp_blit__"),
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("res"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("obj"), 5}}}},
							[]any{
								alSym("call-void"),
								"rt_w1d_blit2d_rows",
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("res")}, []any{alSym("+"), 11, alSym("doff")}},
								alSym("dst"),
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("s")}, []any{alSym("+"), 11, alSym("soff")}},
								alSym("sst"),
								alSym("w"),
								alSym("r"),
							},
							[]any{alSym("ret"), alSym("res")},
						},
					},
				},
			},
		},
		[]any{
			alCons(alSym("__cp_str__"), xaAirRtPalFfiSub(
				cpTmpl,
				[]any{
					alCons(alSym("__len__"), alSym("len")),
					alCons(alSym("__wid__"), alSym("n")),
					alCons(alSym("__vec__"), alSym("v")),
				},
			)),
			alCons(alSym("__cp_blit__"), xaAirRtPalFfiSub(
				cpTmpl,
				[]any{
					alCons(alSym("__len__"), alSym("dlen")),
					alCons(alSym("__wid__"), alSym("w")),
					alCons(alSym("__vec__"), alSym("d")),
				},
			)),
		},
	)
	return xaAirRtW1dConcat([]any{[]any{alHead(core)}, copyWrap, alTail(core), blitWrap})
}

// Returns the 2D byte copy routines (u8-vec-copy-str-2d, u8-vec-blit-2d).
func xaAirRtW1dU82dRoutines() any {
	return xaAirRtW1dConcat([]any{xaAirRtW1dU82dA(), xaAirRtW1dU82dB()})
}

// Diversity-pruning neighbor selection (the HNSW/NSG/Vamana heuristic) and its builtin forms.
func xaAirRtW1dRng() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_rng_chk",
			[]any{
				[]any{alSym("g"), alSym("val")},
				[]any{alSym("ob_v"), alSym("val")},
				[]any{alSym("mt_v"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("b_v"), alSym("val")},
				[]any{alSym("qadd"), alSym("val")},
				[]any{alSym("fl"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("mc_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wg"), alSym("i64"), []any{alSym("val->i64"), alSym("g")}},
					[]any{alSym("wq"), alSym("i64"), []any{alSym("val->i64"), alSym("qadd")}},
					[]any{alSym("wf"), alSym("i64"), []any{alSym("val->i64"), alSym("fl")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wg"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wg")}, -5},
								248,
							},
							184,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_i32v", alSym("wg")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("call"), "rt_w1d_beam_chk", alSym("s"), alSym("b_v")}, 0},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wq"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wq")}, -5},
								248,
							},
							216,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_f64", alSym("wq")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wf"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wf")}, -5},
								248,
							},
							88,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_f32v", alSym("wf")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("ob_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("mt_v")},
									[]any{
										alSym("or"),
										[]any{alSym("val->i64"), alSym("dim_v")},
										[]any{
											alSym("or"),
											[]any{alSym("val->i64"), alSym("rs_v")},
											[]any{alSym("val->i64"), alSym("mc_v")},
										},
									},
								},
							},
							7,
						},
						0,
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_num"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ob"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("ob_v")}, 3},
						},
						[]any{
							alSym("mt"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("mt_v")}, 3},
						},
						[]any{
							alSym("dim"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("dim_v")}, 3},
						},
						[]any{
							alSym("rs"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rs_v")}, 3},
						},
						[]any{
							alSym("mc"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("mc_v")}, 3},
						},
						[]any{
							alSym("ng"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wg")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("ob"), 0},
							[]any{alSym("<"), alSym("mt"), 0},
							[]any{alSym(">"), alSym("mt"), 512},
							[]any{alSym(">"), alSym("ob"), alSym("ng")},
							[]any{alSym(">="), []any{alSym("+"), alSym("ob"), alSym("mt")}, alSym("ng")},
							[]any{alSym("<"), alSym("dim"), 0},
							[]any{alSym("<="), alSym("rs"), alSym("dim")},
							[]any{
								alSym(">"),
								alSym("rs"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wf")}, 3},
							},
							[]any{alSym("<"), alSym("mc"), 0},
							[]any{alSym(">"), alSym("mc"), 2},
						},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{
								alSym("+"),
								1,
								[]any{
									alSym("*"),
									[]any{
										alSym("f64->i64"),
										[]any{
											alSym("load"),
											alSym("f64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("s")}, 11}},
											[]any{alSym("shl"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("b_v")}, 3}, 3},
										},
									},
									[]any{alSym("*"), []any{alSym("+"), alSym("mt"), 1}, []any{alSym("+"), alSym("dim"), 1}},
								},
							},
						},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_rng_keep",
			[]any{
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("np"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("cx"), alSym("f64")},
				[]any{alSym("wgt"), alSym("f64")},
				[]any{alSym("dq"), alSym("f64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("b"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("bp")}},
					[]any{alSym("nb"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("np")}},
					[]any{alSym("j"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), alSym("n")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("nv"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("nb"), 0}},
							[]any{alSym("dv"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("b"), 0}},
							[]any{alSym("t1"), alSym("f64"), []any{alSym("fadd"), alSym("cx"), alSym("nv")}},
							[]any{alSym("t2"), alSym("f64"), []any{alSym("fmul"), alSym("wgt"), alSym("dv")}},
							[]any{alSym("d"), alSym("f64"), []any{alSym("fsub"), alSym("t1"), alSym("t2")}},
						},
						[]any{alSym("if"), []any{alSym("f<"), alSym("d"), alSym("dq")}, []any{alSym("ret"), 0}},
					},
					[]any{alSym("set!"), alSym("b"), []any{alSym("ptr+"), alSym("b"), 8}},
					[]any{alSym("set!"), alSym("nb"), []any{alSym("ptr+"), alSym("nb"), 8}},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_rng_run",
			[]any{
				[]any{alSym("wg"), alSym("i64")},
				[]any{alSym("ob"), alSym("i64")},
				[]any{alSym("mt"), alSym("i64")},
				[]any{alSym("ws"), alSym("i64")},
				[]any{alSym("b"), alSym("i64")},
				[]any{alSym("qadd"), alSym("f64")},
				[]any{alSym("wf"), alSym("i64")},
				[]any{alSym("dim"), alSym("i64")},
				[]any{alSym("rs"), alSym("i64")},
				[]any{alSym("mc"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 11}}},
					[]any{
						alSym("k"),
						alSym("i64"),
						[]any{alSym("f64->i64"), []any{alSym("loadx"), alSym("f64"), alSym("sp"), alSym("b"), 8, 0}},
					},
					[]any{
						alSym("rp"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), alSym("ws"), 11},
								[]any{alSym("shl"), []any{alSym("+"), alSym("b"), 4}, 3},
							},
						},
					},
					[]any{alSym("gp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wg"), 11}}},
					[]any{alSym("fp"), alSym("i64"), []any{alSym("+"), alSym("wf"), 11}},
					[]any{
						alSym("nf"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wf")}, 3},
					},
					[]any{
						alSym("mx0"),
						alSym("i64"),
						[]any{
							alSym("udiv"),
							[]any{alSym("-"), alSym("nf"), []any{alSym("+"), alSym("dim"), 1}},
							alSym("rs"),
						},
					},
					[]any{
						alSym("maxx"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym(">"), alSym("mx0"), 2147483647}, 2147483647, alSym("mx0")},
					},
					[]any{alSym("rb4"), alSym("i64"), []any{alSym("shl"), alSym("rs"), 2}},
					[]any{
						alSym("wgt"),
						alSym("f64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("mc"), 0},
							[]any{alSym("f"), 2.0},
							[]any{alSym("f"), 1.0},
						},
					},
					[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 4096}},
					[]any{alSym("nbuf"), alSym("ptr"), []any{alSym("alloca"), 4096}},
					[]any{alSym("nsel"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("<"), alSym("i"), alSym("k")},
						[]any{alSym("<"), alSym("nsel"), alSym("mt")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("key"),
								alSym("f64"),
								[]any{alSym("loadx"), alSym("f64"), alSym("rp"), alSym("i"), 16, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("f<"), alSym("key"), []any{alSym("f"), 1.0e+299}},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("xf"),
										alSym("f64"),
										[]any{alSym("loadx"), alSym("f64"), alSym("rp"), alSym("i"), 16, 8},
									},
									[]any{alSym("x"), alSym("i64"), []any{alSym("f64->i64"), alSym("xf")}},
									[]any{alSym("dq"), alSym("f64"), []any{alSym("fadd"), alSym("key"), alSym("qadd")}},
									[]any{alSym("keep"), alSym("i64"), 1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("!="),
											[]any{alSym("f64->bits"), []any{alSym("i64->f64"), alSym("x")}},
											[]any{alSym("f64->bits"), alSym("xf")},
										},
										[]any{alSym("<"), alSym("x"), 0},
										[]any{alSym(">"), alSym("x"), alSym("maxx")},
									},
									[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("nx"),
											alSym("f64"),
											[]any{
												alSym("f32->f64"),
												[]any{
													alSym("load"),
													alSym("f32"),
													[]any{
														alSym("i64->ptr"),
														[]any{
															alSym("+"),
															alSym("fp"),
															[]any{
																alSym("+"),
																[]any{alSym("*"), alSym("x"), alSym("rb4")},
																[]any{alSym("shl"), alSym("dim"), 2},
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
										[]any{alSym(">"), alSym("nsel"), 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("cx"),
													alSym("f64"),
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("mc"), 0},
														alSym("nx"),
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("mc"), 1},
															[]any{alSym("f"), 1.0},
															[]any{alSym("f"), 0.0},
														},
													},
												},
											},
											[]any{
												alSym("call-void"),
												"rt_w1d_f32_dots",
												[]any{alSym("+"), alSym("fp"), []any{alSym("*"), alSym("x"), alSym("rb4")}},
												alSym("fp"),
												alSym("dim"),
												alSym("rs"),
												[]any{
													alSym("+"),
													[]any{alSym("ptr->i64"), alSym("gp")},
													[]any{alSym("shl"), []any{alSym("+"), alSym("ob"), 1}, 2},
												},
												0,
												alSym("nsel"),
												[]any{alSym("ptr->i64"), alSym("buf")},
											},
											[]any{
												alSym("set!"),
												alSym("keep"),
												[]any{
													alSym("call"),
													"rt_w1d_rng_keep",
													[]any{alSym("ptr->i64"), alSym("buf")},
													[]any{alSym("ptr->i64"), alSym("nbuf")},
													alSym("nsel"),
													alSym("cx"),
													alSym("wgt"),
													alSym("dq"),
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("keep"), 0},
										[]any{alSym("storex"), alSym("f64"), alSym("nbuf"), alSym("nsel"), 8, 0, alSym("nx")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("keep"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("storex"),
											alSym("i32"),
											alSym("gp"),
											[]any{alSym("+"), []any{alSym("+"), alSym("ob"), 1}, alSym("nsel")},
											4,
											0,
											[]any{alSym("trunc"), alSym("i32"), alSym("x")},
										},
										[]any{alSym("set!"), alSym("nsel"), []any{alSym("+"), alSym("nsel"), 1}},
									},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{alSym("set!"), alSym("i"), alSym("k")},
						},
					},
				},
				[]any{
					alSym("storex"),
					alSym("i32"),
					alSym("gp"),
					alSym("ob"),
					4,
					0,
					[]any{alSym("trunc"), alSym("i32"), alSym("nsel")},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f32_vec_rng_select",
			[]any{
				[]any{alSym("g"), alSym("val")},
				[]any{alSym("ob_v"), alSym("val")},
				[]any{alSym("mt_v"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("b_v"), alSym("val")},
				[]any{alSym("qadd"), alSym("val")},
				[]any{alSym("fl"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("mc_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("call"),
						"rt_w1d_rng_chk",
						alSym("g"),
						alSym("ob_v"),
						alSym("mt_v"),
						alSym("s"),
						alSym("b_v"),
						alSym("qadd"),
						alSym("fl"),
						alSym("dim_v"),
						alSym("rs_v"),
						alSym("mc_v"),
					},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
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
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("g")}, 5}},
								0,
							},
							8,
						},
					},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
					[]any{alSym("c"), alSym("i64"), []any{alSym("or"), alSym("p"), 5}},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("p")},
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("g")}, 5}},
					alSym("totb"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("p")},
					0,
					[]any{
						alSym("and"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
						-5,
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("call"),
							"rt_w1d_rng_run",
							alSym("c"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("ob_v")}, 3},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("mt_v")}, 3},
							[]any{alSym("val->i64"), alSym("s")},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("b_v")}, 3},
							[]any{
								alSym("load"),
								alSym("f64"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("qadd")}},
								3,
							},
							[]any{alSym("val->i64"), alSym("fl")},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("dim_v")}, 3},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rs_v")}, 3},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("mc_v")}, 3},
						},
						0,
					},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), alSym("c")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_f32_vec_rng_select",
			[]any{
				[]any{alSym("g"), alSym("val")},
				[]any{alSym("ob_v"), alSym("val")},
				[]any{alSym("mt_v"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("b_v"), alSym("val")},
				[]any{alSym("qadd"), alSym("val")},
				[]any{alSym("fl"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("mc_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wg"), alSym("i64"), []any{alSym("val->i64"), alSym("g")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("wg"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wg")}, -5},
								248,
							},
							184,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("wg"), 5}},
							0,
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_b_f32_vec_rng_select",
						alSym("g"),
						alSym("ob_v"),
						alSym("mt_v"),
						alSym("s"),
						alSym("b_v"),
						alSym("qadd"),
						alSym("fl"),
						alSym("dim_v"),
						alSym("rs_v"),
						alSym("mc_v"),
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("call"),
							"rt_w1d_rng_chk",
							alSym("g"),
							alSym("ob_v"),
							alSym("mt_v"),
							alSym("s"),
							alSym("b_v"),
							alSym("qadd"),
							alSym("fl"),
							alSym("dim_v"),
							alSym("rs_v"),
							alSym("mc_v"),
						},
						0,
					},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("call"),
							"rt_w1d_rng_run",
							alSym("wg"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("ob_v")}, 3},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("mt_v")}, 3},
							[]any{alSym("val->i64"), alSym("s")},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("b_v")}, 3},
							[]any{
								alSym("load"),
								alSym("f64"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("qadd")}},
								3,
							},
							[]any{alSym("val->i64"), alSym("fl")},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("dim_v")}, 3},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rs_v")}, 3},
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("mc_v")}, 3},
						},
						0,
					},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{alSym("ret"), alSym("g")},
			},
		},
	}
}

// `rt_fbip_strbuf_to_str`, which AIR lowering selects for the `strbuf-to-str` of a uniquely owned builder that is dead
// after the call (xa-air-sbf-fn turns every other site back into the copying `rt_b_strbuf_to_str`).
func xaAirRtW1dStrbufFreezeRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_fbip_strbuf_to_str_old",
			[]any{[]any{alSym("sb"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}},
					[]any{alSym("mode"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("w")}},
					[]any{alSym("hdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), -5}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 3}},
					[]any{alSym("wa"), alSym("i64"), []any{alSym("and"), alSym("n"), -8}},
					[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}},
					[]any{
						alSym("end"),
						alSym("i64"),
						[]any{alSym("+"), alSym("obj"), []any{alSym("shr"), alSym("hdr"), 8}},
					},
					[]any{
						alSym("send"),
						alSym("i64"),
						[]any{alSym("+"), alSym("obj"), []any{alSym("+"), alSym("wa"), 32}},
					},
					[]any{alSym("ab"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("or"), []any{alSym("=="), alSym("mode"), 0}, []any{alSym("=="), alSym("mode"), 3}},
						[]any{alSym("u>="), alSym("obj"), []any{alSym("tc-load"), alSym("old-start")}},
						[]any{alSym("u<"), alSym("obj"), []any{alSym("tc-load"), alSym("old-bump")}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("old_ok"), alSym("i64"), 0}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("ab"), 0},
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
							},
							[]any{alSym("set!"), alSym("old_ok"), 1},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("ep"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-epoch")}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("ep"), 0},
										[]any{
											alSym("u>="),
											[]any{alSym("-"), alSym("end"), alSym("obj")},
											[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("p"), 11}, 33},
										},
										[]any{
											alSym("=="),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("end"), 8}},
												0,
											},
											alSym("ep"),
										},
									},
									[]any{alSym("set!"), alSym("old_ok"), 1},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("old_ok"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("tail"), alSym("i64"), []any{alSym("-"), alSym("end"), alSym("send")}},
									[]any{
										alSym("at_ob"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("=="), alSym("end"), []any{alSym("tc-load"), alSym("old-bump")}},
												[]any{
													alSym("or"),
													[]any{alSym("!="), []any{alSym("and"), []any{alSym("tc-load"), alSym("old-alt-start")}, 1}, 0},
													[]any{alSym("=="), []any{alSym("tc-load"), alSym("non-main")}, 2},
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
										alSym("and"),
										[]any{alSym("=="), alSym("at_ob"), 0},
										[]any{alSym("u>"), alSym("tail"), 4096},
										[]any{alSym("u<"), alSym("n"), alSym("tail")},
									},
									[]any{alSym("tailcall"), "rt_b_strbuf_to_str", alSym("sb")},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("p"),
									[]any{alSym("+"), alSym("wa"), 19},
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), alSym("p"), []any{alSym("+"), alSym("wa"), 19}},
										[]any{
											alSym("-"),
											[]any{alSym("shl"), 1, []any{alSym("shl"), []any{alSym("and"), alSym("n"), 7}, 3}},
											1,
										},
									},
								},
								[]any{alSym("store"), alSym("i64"), alSym("p"), 11, alSym("n")},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("p"),
									3,
									[]any{alSym("or"), []any{alSym("shl"), []any{alSym("+"), alSym("wa"), 24}, 8}, 16},
								},
								[]any{alSym("store"), alSym("i64"), alSym("p"), -5, 2064},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("at_ob"), 0},
									[]any{alSym("tc-store"), alSym("old-bump"), alSym("send")},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("tail"), 0},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("send")},
											0,
											[]any{alSym("or"), []any{alSym("shl"), alSym("tail"), 8}, 16},
										},
									},
								},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("w"), 5}}},
							},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_b_strbuf_to_str", alSym("sb")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_strbuf_to_str",
			[]any{[]any{alSym("sb"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					},
					[]any{alSym("tailcall"), "rt_b_strbuf_to_str", []any{alSym("i64->val"), alSym("w")}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("hdr"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 248}, 208},
						[]any{alSym("tailcall"), "rt_b_strbuf_to_str", []any{alSym("i64->val"), alSym("w")}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 3},
							},
							[]any{alSym("wa"), alSym("i64"), []any{alSym("and"), alSym("n"), -8}},
							[]any{
								alSym("end"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), alSym("w"), 5}, []any{alSym("shr"), alSym("hdr"), 8}},
							},
							[]any{
								alSym("send"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), alSym("w"), 27}, alSym("wa")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("n"), 0},
								[]any{alSym("u>"), alSym("send"), alSym("end")},
							},
							[]any{alSym("tailcall"), "rt_b_strbuf_to_str", []any{alSym("i64->val"), alSym("w")}},
						},
						[]any{
							alSym("let*"),
							[]any{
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
									alSym("or"),
									[]any{alSym("u<"), []any{alSym("-"), alSym("w"), 5}, alSym("lo")},
									[]any{
										alSym("u>="),
										[]any{alSym("-"), alSym("w"), 5},
										[]any{alSym("tc-load"), alSym("nursery-end")},
									},
								},
								[]any{alSym("tailcall"), "rt_w1d_fbip_strbuf_to_str_old", []any{alSym("i64->val"), alSym("w")}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("end"), []any{alSym("hp-get")}},
							[]any{alSym("hp-set"), alSym("send")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("tail"), alSym("i64"), []any{alSym("-"), alSym("end"), alSym("send")}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("u>"), alSym("tail"), 4096},
										[]any{alSym("u<"), alSym("n"), alSym("tail")},
									},
									[]any{alSym("tailcall"), "rt_b_strbuf_to_str", []any{alSym("i64->val"), alSym("w")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("tail"), 0},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("send")},
										0,
										[]any{alSym("or"), []any{alSym("shl"), alSym("tail"), 8}, 16},
									},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("w")},
							3,
							[]any{alSym("or"), []any{alSym("shl"), []any{alSym("+"), alSym("wa"), 24}, 8}, 16},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 11, alSym("n")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5, 2064},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("rem"), alSym("i64"), []any{alSym("and"), alSym("n"), 7}},
								[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("send")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("rem"), 0},
								[]any{alSym("store"), alSym("i64"), alSym("sp"), -8, 0},
								[]any{
									alSym("if"),
									[]any{alSym("<="), alSym("rem"), 4},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i32"),
											[]any{alSym("ptr+"), alSym("sp"), []any{alSym("-"), alSym("rem"), 8}},
											0,
											[]any{alSym("trunc"), alSym("i32"), 0},
										},
										[]any{alSym("store"), alSym("i32"), alSym("sp"), -4, []any{alSym("trunc"), alSym("i32"), 0}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("rem"), 6},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i16"),
												[]any{alSym("ptr+"), alSym("sp"), []any{alSym("-"), alSym("rem"), 8}},
												0,
												[]any{alSym("trunc"), alSym("i16"), 0},
											},
											[]any{alSym("store"), alSym("i16"), alSym("sp"), -2, []any{alSym("trunc"), alSym("i16"), 0}},
										},
										[]any{alSym("store"), alSym("i8"), alSym("sp"), -1, []any{alSym("trunc"), alSym("i8"), 0}},
									},
								},
							},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("w"), 5}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_alloc_slow",
			[]any{
				[]any{alSym("cap"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("size"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_w1s_pfree_large_alloc", alSym("size")}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("pp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("size"), 8}, 208},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, alSym("cap")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("memset"),
						[]any{alSym("ptr+"), alSym("pp"), 24},
						[]any{alSym("trunc"), alSym("i8"), 0},
						[]any{alSym("-"), alSym("size"), 24},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_alloc_arena",
			[]any{[]any{alSym("cap"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("tailcall"),
					"rt_w1d_strbuf_alloc_slow",
					alSym("cap"),
					alSym("n"),
					[]any{alSym("and"), []any{alSym("+"), alSym("cap"), 32}, -8},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("size"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("cap"), 40}, -8}},
					[]any{alSym("ep"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-epoch")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ep"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("gen"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-epoch-gen")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("<="),
								[]any{alSym("sext"), alSym("i64"), []any{alSym("trunc"), alSym("i32"), alSym("gen")}},
								0,
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_strbuf_alloc_arena_slow",
								alSym("cap"),
								alSym("n"),
								alSym("size"),
							},
						},
						[]any{alSym("set!"), alSym("ep"), []any{alSym("+"), alSym("gen"), 1}},
						[]any{alSym("tc-store"), alSym("arena-epoch-gen"), alSym("ep")},
						[]any{alSym("tc-store"), alSym("arena-epoch"), alSym("ep")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("size")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u>="), alSym("nxt"), alSym("cur")},
							[]any{alSym("u<="), alSym("nxt"), []any{alSym("hl-get")}},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
							[]any{alSym("hp-set"), alSym("nxt")},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("pp"),
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("size"), 8}, 208},
							},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, alSym("cap")},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("nxt"), 8}},
								0,
								alSym("ep"),
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_strbuf_alloc_arena_slow",
						alSym("cap"),
						alSym("n"),
						alSym("size"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_alloc_arena_slow",
			[]any{
				[]any{alSym("cap"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("size"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ep"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-epoch")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ep"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("gen"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-epoch-gen")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("<="),
								[]any{alSym("sext"), alSym("i64"), []any{alSym("trunc"), alSym("i32"), alSym("gen")}},
								0,
							},
							[]any{
								alSym("set!"),
								alSym("gen"),
								[]any{
									alSym("+"),
									[]any{
										alSym("xadd"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_arena_epoch_gen"}},
										0,
										4294967296,
									},
									4294967296,
								},
							},
						},
						[]any{alSym("set!"), alSym("ep"), []any{alSym("+"), alSym("gen"), 1}},
						[]any{alSym("tc-store"), alSym("arena-epoch-gen"), alSym("ep")},
						[]any{alSym("tc-store"), alSym("arena-epoch"), alSym("ep")},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("size")}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("pp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("size"), 8}, 208},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, alSym("cap")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), []any{alSym("-"), alSym("size"), 8}}},
					0,
					[]any{alSym("tc-load"), alSym("arena-epoch")},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
	}
}

// Single-pass proper-list to fresh boxed vector routines backing direct `(apply vec xs)` lowering: frameless nursery
// bump fast path plus checked slow path for sandbox-2, arenas, and full-nursery/old-space allocations.
// local
func xaAirRtW1dListToVecRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_list_to_vec_slow_n",
			[]any{[]any{alSym("xs"), alSym("val")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					[]any{alSym("vec"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
					[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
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
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
						[]any{
							alSym("u<"),
							[]any{alSym("-"), alSym("p"), alSym("ns")},
							[]any{alSym("-"), alSym("ne"), alSym("ns")},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}}},
							[]any{alSym("c"), alSym("i64"), []any{alSym("val->i64"), alSym("xs")}},
							[]any{alSym("k"), alSym("i64"), alSym("n")},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("dp"),
								0,
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 7},
							},
							[]any{
								alSym("set!"),
								alSym("c"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 15},
							},
							[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 8}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("cur"), alSym("val"), alSym("xs")}, []any{alSym("i"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("n")},
							[]any{
								alSym("call-void"),
								"rt_rem_slot",
								[]any{alSym("+"), []any{alSym("+"), alSym("p"), 16}, []any{alSym("shl"), alSym("i"), 3}},
								[]any{
									alSym("val->i64"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
										8,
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
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
				},
				[]any{alSym("ret"), alSym("vec")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_list_to_vec_slow",
			[]any{[]any{alSym("xs"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("val"), alSym("xs")},
					[]any{alSym("n"), alSym("i64"), 0},
					[]any{
						alSym("sb2"),
						alSym("b1"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
					[]any{alSym("if"), alSym("sb2"), []any{alSym("call-void"), "rt_w1d_sb_charge", 1}},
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
				[]any{
					alSym("if"),
					[]any{alSym("and"), alSym("sb2"), []any{alSym("=="), alSym("n"), 0}},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur")}, 7},
					[]any{
						alSym("progn"),
						[]any{
							alSym("call-void"),
							"rt_err_expects",
							[]any{alSym("data"), "rt_d_ef_aplist"},
							[]any{alSym("val->i64"), alSym("cur")},
						},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("n"), 33554432},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{alSym("tailcall"), "rt_w1d_list_to_vec_slow_n", alSym("xs"), alSym("n")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_list_to_vec",
			[]any{[]any{alSym("xs"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
				},
				[]any{alSym("tailcall"), "rt_w1d_list_to_vec_slow", alSym("xs")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("c"), alSym("i64"), []any{alSym("val->i64"), alSym("xs")}},
					[]any{alSym("n"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), alSym("c"), 7}, 1},
					[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
					[]any{
						alSym("set!"),
						alSym("c"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c")}, 15},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("c"), 7},
					[]any{
						alSym("tailcall"),
						"rt_w1d_err_expects_val",
						[]any{alSym("data"), "rt_d_ef_aplist"},
						alSym("c"),
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("n"), 33554432},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
						[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
						[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u<"), alSym("nxt"), alSym("cur")},
							[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
							[]any{
								alSym("u>="),
								[]any{alSym("-"), alSym("cur"), alSym("ns")},
								[]any{alSym("-"), []any{alSym("tc-load"), alSym("nursery-end")}, alSym("ns")},
							},
						},
						[]any{alSym("tailcall"), "rt_w1d_list_to_vec_slow_n", alSym("xs"), alSym("n")},
					},
					[]any{alSym("hp-set"), alSym("nxt")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
							[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}}},
							[]any{alSym("src"), alSym("i64"), []any{alSym("val->i64"), alSym("xs")}},
							[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("n"), 2}},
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
							[]any{alSym(">"), alSym("k"), 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("s1"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("src")}, 15},
									},
									[]any{
										alSym("s2"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("s1")}, 15},
									},
									[]any{
										alSym("s3"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("s2")}, 15},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("dp"),
									0,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("src")}, 7},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("dp"),
									8,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("s1")}, 7},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("dp"),
									16,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("s2")}, 7},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("dp"),
									24,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("s3")}, 7},
								},
								[]any{
									alSym("set!"),
									alSym("src"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("s3")}, 15},
								},
								[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 32}},
								[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
							},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("and"), alSym("n"), 3}},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("dp"),
								0,
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("src")}, 7},
							},
							[]any{
								alSym("set!"),
								alSym("src"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("src")}, 15},
							},
							[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 8}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
					},
				},
			},
		},
	}
}

// Emits the boxed write-barrier check and return tail shared by `vecx` append, push, and sub.
// local
func xaAirRtW1dVecxWbRet(cnd any) any {
	return xaAirRtPalFfiSub(
		[]any{
			alSym("let"),
			[]any{[]any{alSym("res"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}}},
			[]any{
				alSym("if"),
				alSym("__cnd__"),
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
						[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
							[]any{
								alSym("u>="),
								[]any{alSym("-"), alSym("p"), alSym("ns")},
								[]any{alSym("-"), alSym("ne"), alSym("ns")},
							},
						},
						[]any{alSym("call-void"), "rt_w1d_vecx_wb_slots", alSym("res"), alSym("n")},
					},
				},
			},
			[]any{alSym("ret"), alSym("res")},
		},
		[]any{alCons(alSym("__cnd__"), cnd)},
	)
}

// Emits the single-segment 3-way memcpy / `rt_w1d_vecx_fin` copy dispatch for `vec-push` and `vec-sub`.
// local
func xaAirRtW1dVecxCopy1(src any, nb any) any {
	return xaAirRtPalFfiSub(
		[]any{
			alSym("if"),
			[]any{alSym("u<"), []any{alSym("-"), alSym("__nb__"), 1}, 255},
			[]any{
				alSym("memcpy"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
				[]any{alSym("i64->ptr"), alSym("__src__")},
				alSym("__nb__"),
			},
			[]any{
				alSym("if"),
				[]any{alSym("u<"), []any{alSym("-"), alSym("__nb__"), 256}, 192},
				[]any{
					alSym("tailcall"),
					"rt_w1d_vecx_fin",
					[]any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}},
					alSym("__src__"),
					alSym("__nb__"),
					0,
					0,
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("__nb__"), 0},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
						[]any{alSym("i64->ptr"), alSym("__src__")},
						alSym("__nb__"),
					},
				},
			},
		},
		[]any{alCons(alSym("__src__"), src), alCons(alSym("__nb__"), nb)},
	)
}

// Part 1 of the family-polymorphic vector bundle: family classification, boxed write-barrier sweep, and `vec-append`.
// local
func xaAirRtW1dVecxPart01() any {
	return xaAirRtPalFfiSub(
		[]any{
			[]any{
				alSym("routine"),
				"rt_w1d_vecx_fam",
				[]any{[]any{alSym("v"), alSym("val")}},
				alSym("->"),
				[]any{alSym("i64"), alSym("i64"), alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), 0, 0, 0}},
					},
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
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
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
							},
							[]any{alSym("ret"), alSym("sub"), 3, 33554432},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 88}, []any{alSym("=="), alSym("sub"), 184}},
							[]any{alSym("ret"), alSym("sub"), 2, 134217724},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 248},
							[]any{alSym("ret"), alSym("sub"), 0, 268435456},
						},
						[]any{alSym("call-void"), "rt_err_type"},
						[]any{alSym("ret"), 0, 0, 0},
					},
				},
			},
			[]any{
				alSym("routine"),
				"rt_w1d_vecx_wb_slots",
				[]any{[]any{alSym("res"), alSym("val")}, []any{alSym("n"), alSym("i64")}},
				alSym("->"),
				nil,
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("p"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("res")}, 5}},
						[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
						[]any{alSym("ret")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{
								alSym("u<"),
								[]any{alSym("-"), alSym("p"), alSym("ns")},
								[]any{alSym("-"), []any{alSym("tc-load"), alSym("nursery-end")}, alSym("ns")},
							},
							[]any{alSym("u>="), alSym("p"), []any{alSym("tc-load"), alSym("arena-base")}},
							[]any{
								alSym("u<="),
								[]any{alSym("+"), []any{alSym("+"), alSym("p"), 16}, []any{alSym("shl"), alSym("n"), 3}},
								[]any{alSym("hp-get")},
							},
						},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("slot"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("res")}, 5}, 16},
										[]any{alSym("shl"), alSym("i"), 3},
									},
								},
								[]any{
									alSym("vw"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), []any{alSym("-"), []any{alSym("and"), alSym("vw"), 7}, 1}, 6},
								[]any{alSym("call-void"), "rt_rem_slot", alSym("slot"), alSym("vw")},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
			},
			[]any{
				alSym("routine"),
				"rt_w1d_vecx_fin",
				[]any{
					[]any{alSym("res"), alSym("val")},
					[]any{alSym("s1"), alSym("i64")},
					[]any{alSym("n1"), alSym("i64")},
					[]any{alSym("s2"), alSym("i64")},
					[]any{alSym("n2"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("dd"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("res")}, 11}},
						[]any{alSym("ss"), alSym("i64"), alSym("s1")},
						[]any{alSym("nb"), alSym("i64"), alSym("n1")},
						[]any{alSym("seg"), alSym("i64"), 2},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("seg"), 0},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), []any{alSym("-"), alSym("nb"), 256}, 192},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dd")}},
									[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ss")}},
									[]any{alSym("k"), alSym("i64"), []any{alSym("shr"), alSym("nb"), 5}},
								},
								[]any{
									alSym("while"),
									[]any{alSym(">"), alSym("k"), 0},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("dp"),
										0,
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 0},
									},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("dp"),
										16,
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 16},
									},
									[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 32}},
									[]any{alSym("set!"), alSym("sp"), []any{alSym("ptr+"), alSym("sp"), 32}},
									[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("nb"), 16}, 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("vstore"),
											[]any{alSym("vec"), alSym("i8"), 16},
											alSym("dp"),
											0,
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 0},
										},
										[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 16}},
										[]any{alSym("set!"), alSym("sp"), []any{alSym("ptr+"), alSym("sp"), 16}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("nb"), 8}, 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("dp"),
											0,
											[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
										},
										[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 8}},
										[]any{alSym("set!"), alSym("sp"), []any{alSym("ptr+"), alSym("sp"), 8}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("nb"), 4}, 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i32"),
											alSym("dp"),
											0,
											[]any{alSym("load"), alSym("i32"), alSym("sp"), 0},
										},
										[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 4}},
										[]any{alSym("set!"), alSym("sp"), []any{alSym("ptr+"), alSym("sp"), 4}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("nb"), 2}, 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i16"),
											alSym("dp"),
											0,
											[]any{alSym("load"), alSym("i16"), alSym("sp"), 0},
										},
										[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 2}},
										[]any{alSym("set!"), alSym("sp"), []any{alSym("ptr+"), alSym("sp"), 2}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("nb"), 1}, 0},
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("dp"),
										0,
										[]any{alSym("load"), alSym("i8"), alSym("sp"), 0},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("nb"), 0},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("dd")},
									[]any{alSym("i64->ptr"), alSym("ss")},
									alSym("nb"),
								},
							},
						},
						[]any{alSym("set!"), alSym("dd"), []any{alSym("+"), alSym("dd"), alSym("nb")}},
						[]any{alSym("set!"), alSym("ss"), alSym("s2")},
						[]any{alSym("set!"), alSym("nb"), alSym("n2")},
						[]any{alSym("set!"), alSym("seg"), []any{alSym("-"), alSym("seg"), 1}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("p"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("res")}, 5}},
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8},
						},
						[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{
								alSym("=="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
									248,
								},
								104,
							},
							[]any{alSym(">"), alSym("n"), 0},
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
								[]any{
									alSym("u>="),
									[]any{alSym("-"), alSym("p"), alSym("ns")},
									[]any{alSym("-"), []any{alSym("tc-load"), alSym("nursery-end")}, alSym("ns")},
								},
							},
						},
						[]any{alSym("call-void"), "rt_w1d_vecx_wb_slots", alSym("res"), alSym("n")},
					},
				},
				[]any{alSym("ret"), alSym("res")},
			},
			[]any{
				alSym("routine"),
				"rt_b_vecx_append",
				[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("let-mv"),
					[]any{
						[]any{alSym("sub"), alSym("i64")},
						[]any{alSym("sh"), alSym("i64")},
						[]any{alSym("mx"), alSym("i64")},
					},
					[]any{alSym("call"), "rt_w1d_vecx_fam", alSym("a")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 5},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sub_b"),
									alSym("i64"),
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
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("sub_b"), alSym("sub")},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), []any{nil}}},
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
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}},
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
								[]any{alSym("n"), alSym("i64"), []any{alSym("+"), alSym("na"), alSym("nb")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("n"), alSym("mx")},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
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
											[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), alSym("sh")}}, 7},
											-8,
										},
									},
									[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
									[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
									[]any{alSym("oa"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}},
									[]any{alSym("ob"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}},
									[]any{alSym("ba"), alSym("i64"), []any{alSym("shl"), alSym("na"), alSym("sh")}},
									[]any{alSym("bb"), alSym("i64"), []any{alSym("shl"), alSym("nb"), alSym("sh")}},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("pp"),
									0,
									[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, alSym("sub")},
								},
								[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("!="), alSym("sub"), 104}, []any{alSym(">"), alSym("n"), 0}},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u<"), []any{alSym("-"), alSym("ba"), 256}, 192},
										[]any{alSym("u<"), []any{alSym("-"), alSym("bb"), 256}, 192},
									},
									[]any{
										alSym("tailcall"),
										"rt_w1d_vecx_fin",
										[]any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}},
										[]any{alSym("+"), alSym("oa"), 16},
										alSym("ba"),
										[]any{alSym("+"), alSym("ob"), 16},
										alSym("bb"),
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("ba"), 0},
											[]any{
												alSym("memcpy"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("oa"), 16}},
												alSym("ba"),
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("bb"), 0},
											[]any{
												alSym("memcpy"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("p"), 16}, alSym("ba")}},
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ob"), 16}},
												alSym("bb"),
											},
										},
									},
								},
								alSym("__wb_ret__"),
							},
						},
					},
				},
			},
		},
		[]any{alCons(alSym("__wb_ret__"), xaAirRtW1dVecxWbRet([]any{alSym("and"), []any{alSym("=="), alSym("sub"), 104}, []any{alSym(">"), alSym("n"), 0}}))},
	)
}

// Part 2 of the family-polymorphic vector bundle: `vec-push` with exact family element conversion and barriers.
// local
func xaAirRtW1dVecxPart02() any {
	return xaAirRtPalFfiSub(
		[]any{
			[]any{
				alSym("routine"),
				"rt_b_vecx_push",
				[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("x"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("let-mv"),
					[]any{
						[]any{alSym("sub"), alSym("i64")},
						[]any{alSym("sh"), alSym("i64")},
						[]any{alSym("mx"), alSym("i64")},
					},
					[]any{alSym("call"), "rt_w1d_vecx_fam", alSym("v")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("lane"), alSym("i64"), 0}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 136},
							[]any{alSym("set!"), alSym("lane"), []any{alSym("call"), "rt_w1d_val_to_i64", alSym("x")}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 56},
								[]any{
									alSym("set!"),
									alSym("lane"),
									[]any{alSym("f64->bits"), []any{alSym("call"), "rt_w1d_val_to_f64", alSym("x")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sub"), 88},
									[]any{
										alSym("set!"),
										alSym("lane"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("call"), "rt_w1d_val_to_f32_bits", alSym("x")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("sub"), 184},
										[]any{alSym("set!"), alSym("lane"), []any{alSym("call"), "rt_w1d_val_to_i32", alSym("x")}},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("sub"), 248},
											[]any{alSym("set!"), alSym("lane"), []any{alSym("call"), "rt_w1d_val_to_u8", alSym("x")}},
										},
									},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("nv"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
										8,
									},
								},
								[]any{alSym("n"), alSym("i64"), []any{alSym("+"), alSym("nv"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("n"), alSym("mx")},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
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
											[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), alSym("sh")}}, 7},
											-8,
										},
									},
									[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
									[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
									[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
									[]any{alSym("bv"), alSym("i64"), []any{alSym("shl"), alSym("nv"), alSym("sh")}},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("pp"),
									0,
									[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, alSym("sub")},
								},
								[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("sub"), 104},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sub"), 104},
									[]any{alSym("storex"), alSym("val"), alSym("pp"), alSym("nv"), 8, 16, alSym("x")},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("sh"), 3},
										[]any{alSym("storex"), alSym("i64"), alSym("pp"), alSym("nv"), 8, 16, alSym("lane")},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("sh"), 2},
											[]any{
												alSym("storex"),
												alSym("i32"),
												alSym("pp"),
												alSym("nv"),
												4,
												16,
												[]any{alSym("trunc"), alSym("i32"), alSym("lane")},
											},
											[]any{
												alSym("storex"),
												alSym("i8"),
												alSym("pp"),
												alSym("nv"),
												1,
												16,
												[]any{alSym("trunc"), alSym("i8"), alSym("lane")},
											},
										},
									},
								},
								alSym("__cp1__"),
								alSym("__wb_ret__"),
							},
						},
					},
				},
			},
		},
		[]any{
			alCons(alSym("__cp1__"), xaAirRtW1dVecxCopy1([]any{alSym("+"), alSym("ov"), 16}, alSym("bv"))),
			alCons(alSym("__wb_ret__"), xaAirRtW1dVecxWbRet([]any{alSym("=="), alSym("sub"), 104})),
		},
	)
}

// Part 3 of the family-polymorphic vector bundle: `vec-sub` and thin tail-calling `vec-take`, `vec-drop`, `vec-tail`.
// local
func xaAirRtW1dVecxPart03() any {
	return xaAppendFast(
		xaAirRtPalFfiSub(
			[]any{
				[]any{
					alSym("routine"),
					"rt_b_vecx_sub",
					[]any{
						[]any{alSym("v"), alSym("val")},
						[]any{alSym("lo_v"), alSym("val")},
						[]any{alSym("hi_v"), alSym("val")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{
						alSym("let-mv"),
						[]any{
							[]any{alSym("sub"), alSym("i64")},
							[]any{alSym("sh"), alSym("i64")},
							[]any{alSym("mx"), alSym("i64")},
						},
						[]any{alSym("call"), "rt_w1d_vecx_fam", alSym("v")},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("wlo"), alSym("i64"), []any{alSym("val->i64"), alSym("lo_v")}},
								[]any{alSym("whi"), alSym("i64"), []any{alSym("val->i64"), alSym("hi_v")}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), []any{alSym("and"), alSym("wlo"), 7}, 0},
									[]any{alSym("!="), []any{alSym("and"), alSym("whi"), 7}, 0},
								},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), []any{nil}}},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("lo"), alSym("i64"), []any{alSym("sar"), alSym("wlo"), 3}},
									[]any{alSym("hi"), alSym("i64"), []any{alSym("sar"), alSym("whi"), 3}},
									[]any{
										alSym("nv"),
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
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("lo"), 0},
										[]any{alSym(">"), alSym("lo"), alSym("hi")},
										[]any{alSym(">"), alSym("hi"), alSym("nv")},
									},
									[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("-"), alSym("hi"), alSym("lo")}}},
									[]any{
										alSym("if"),
										[]any{alSym("u>"), alSym("n"), alSym("mx")},
										[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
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
													[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), alSym("sh")}}, 7},
													-8,
												},
											},
											[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
											[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
											[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
											[]any{alSym("nb"), alSym("i64"), []any{alSym("shl"), alSym("n"), alSym("sh")}},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("pp"),
											0,
											[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, alSym("sub")},
										},
										[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
										[]any{
											alSym("if"),
											[]any{alSym("and"), []any{alSym("!="), alSym("sub"), 104}, []any{alSym(">"), alSym("n"), 0}},
											[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
										},
										alSym("__cp1__"),
										alSym("__wb_ret__"),
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("routine"),
					"rt_b_vecx_take",
					[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("k"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{alSym("tailcall"), "rt_b_vecx_sub", alSym("v"), []any{alSym("fix-word"), 0}, alSym("k")},
				},
			},
			[]any{
				alCons(alSym("__cp1__"), xaAirRtW1dVecxCopy1(
					[]any{
						alSym("+"),
						[]any{alSym("+"), alSym("ov"), 16},
						[]any{alSym("shl"), alSym("lo"), alSym("sh")},
					},
					alSym("nb"),
				)),
				alCons(alSym("__wb_ret__"), xaAirRtW1dVecxWbRet([]any{alSym("and"), []any{alSym("=="), alSym("sub"), 104}, []any{alSym(">"), alSym("n"), 0}})),
			},
		),
		xaAirRtSubRows(
			[]any{
				alSym("routine"),
				alSym("__nm__"),
				alSym("__params__"),
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 5},
						[]any{alSym("tailcall"), "rt_err_type_val"},
					},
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
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wv"), 5}},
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
								alSym("tailcall"),
								"rt_b_vecx_sub",
								alSym("v"),
								alSym("__lo__"),
								[]any{
									alSym("fix-word"),
									[]any{
										alSym("shl"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wv"), 5}},
											8,
										},
										3,
									},
								},
							},
							[]any{alSym("tailcall"), "rt_err_type_val"},
						},
					},
				},
			},
			[]any{alSym("__nm__"), alSym("__params__"), alSym("__lo__")},
			[]any{
				[]any{
					"rt_b_vecx_drop",
					[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("k"), alSym("val")}},
					alSym("k"),
				},
				[]any{"rt_b_vecx_tail", []any{[]any{alSym("v"), alSym("val")}}, []any{alSym("fix-word"), 8}},
			},
			nil,
		),
	)
}

// Assembles the Wave-T21 Pillar C family-polymorphic vector routines merged via xa-air-rt-w1d-vec-make-routines.
// local
func xaAirRtW1dVecxRoutines() any {
	__th_1 := xaAirRtW1dVecxPart03()
	__th_2 := xaAppendFast(xaAirRtW1dVecxPart02(), __th_1)
	return xaAppendFast(xaAirRtW1dVecxPart01(), __th_2)
}

// Splat rows of the vector classifier (34, 1, 39, 2 and 62 at 32-byte strides): the SSE2 and NEON kernels read the
// first 16 bytes of a row and the AVX2 kernel all 32.
func xaAirRtW1dHtmlData() any {
	return []any{
		[]any{
			alSym("data"),
			"rt_d_simd_html",
			"raw",
			xaAirRtW1dSplats32Rev([]any{62, 2, 39, 1, 34}, nil),
		},
	}
}

// Emits the vector HTML special-byte classifier expression for vector variable `v`.
// local
func xaAirRtW1dHtmlCls(v any) any {
	return xaAirRtPalFfiSub(
		[]any{
			alSym("vor"),
			[]any{alSym("veq"), alSym("__v__"), alSym("k34")},
			[]any{
				alSym("vor"),
				[]any{alSym("veq"), []any{alSym("vor"), alSym("__v__"), alSym("k1")}, alSym("k39")},
				[]any{alSym("veq"), []any{alSym("vor"), alSym("__v__"), alSym("k2")}, alSym("k62")},
			},
		},
		[]any{alCons(alSym("__v__"), v)},
	)
}

// Emits the 6 `let*` bindings loading the HTML splat table rows at vector width `w` (16 or 32).
// local
func xaAirRtW1dHtmlSplats(w any) any {
	return xaAirRtPalFfiSub(
		[]any{
			[]any{
				alSym("tb"),
				alSym("ptr"),
				[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_simd_html"}}},
			},
			[]any{
				alSym("k34"),
				[]any{alSym("vec"), alSym("i8"), alSym("__w__")},
				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), alSym("__w__")}, alSym("tb"), 0},
			},
			[]any{
				alSym("k1"),
				[]any{alSym("vec"), alSym("i8"), alSym("__w__")},
				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), alSym("__w__")}, alSym("tb"), 32},
			},
			[]any{
				alSym("k39"),
				[]any{alSym("vec"), alSym("i8"), alSym("__w__")},
				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), alSym("__w__")}, alSym("tb"), 64},
			},
			[]any{
				alSym("k2"),
				[]any{alSym("vec"), alSym("i8"), alSym("__w__")},
				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), alSym("__w__")}, alSym("tb"), 96},
			},
			[]any{
				alSym("k62"),
				[]any{alSym("vec"), alSym("i8"), alSym("__w__")},
				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), alSym("__w__")}, alSym("tb"), 128},
			},
		},
		[]any{alCons(alSym("__w__"), w)},
	)
}

// Emits the 8-byte SWAR HTML special-byte test `let*` block for word expression `wexpr` and trailing forms `tail`.
// local
func xaAirRtW1dHtmlSwar(wexpr any, tail any) any {
	return alCons(alSym("let*"), alCons(xaAirRtPalFfiSub(
		[]any{
			[]any{alSym("w"), alSym("i64"), alSym("__wexpr__")},
			[]any{alSym("x1"), alSym("i64"), []any{alSym("xor"), alSym("w"), 2459565876494606882}},
			[]any{
				alSym("x2"),
				alSym("i64"),
				[]any{alSym("xor"), []any{alSym("or"), alSym("w"), alSym("ones")}, 2821266740684990247},
			},
			[]any{
				alSym("x3"),
				alSym("i64"),
				[]any{alSym("xor"), []any{alSym("or"), alSym("w"), 144680345676153346}, 4485090715960753726},
			},
			[]any{
				alSym("hz"),
				alSym("i64"),
				[]any{
					alSym("and"),
					[]any{
						alSym("or"),
						[]any{
							alSym("and"),
							[]any{alSym("-"), alSym("x1"), alSym("ones")},
							[]any{alSym("xor"), alSym("x1"), -1},
						},
						[]any{
							alSym("or"),
							[]any{
								alSym("and"),
								[]any{alSym("-"), alSym("x2"), alSym("ones")},
								[]any{alSym("xor"), alSym("x2"), -1},
							},
							[]any{
								alSym("and"),
								[]any{alSym("-"), alSym("x3"), alSym("ones")},
								[]any{alSym("xor"), alSym("x3"), -1},
							},
						},
					},
					alSym("highs"),
				},
			},
		},
		[]any{alCons(alSym("__wexpr__"), wexpr)},
	), alCons([]any{
		alSym("if"),
		[]any{alSym("!="), alSym("hz"), 0},
		[]any{
			alSym("ret"),
			[]any{
				alSym("fix-word"),
				[]any{
					alSym("shl"),
					[]any{alSym("+"), alSym("pos"), []any{alSym("shr"), []any{alSym("ctz"), alSym("hz")}, 3}},
					3,
				},
			},
		},
	}, tail)))
}

// Entry, full checks and the SWAR word scan of bytes-find-html-special.
// local
func xaAirRtW1dHtmlScanA() any {
	return xaAirRtPalFfiSub(
		[]any{
			[]any{
				alSym("routine"),
				"rt_b_bytes_find_html_special",
				[]any{[]any{alSym("s"), alSym("val")}, []any{alSym("start"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
						[]any{alSym("wstart"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("!="),
								[]any{alSym("and"), []any{alSym("or"), []any{alSym("+"), alSym("ws"), 6}, alSym("wstart")}, 7},
								0,
							},
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_html_special_full",
							[]any{alSym("i64->val"), alSym("ws")},
							[]any{alSym("i64->val"), alSym("wstart")},
						},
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
							[]any{alSym("u>="), alSym("pos"), alSym("slen")},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("pos"), 0},
								[]any{
									alSym("tailcall"),
									"rt_w1d_html_special_full",
									[]any{alSym("i64->val"), alSym("ws")},
									[]any{alSym("i64->val"), alSym("wstart")},
								},
								[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 14}}}},
							[]any{
								alSym("if"),
								[]any{alSym(">"), []any{alSym("+"), alSym("pos"), 16}, alSym("slen")},
								[]any{alSym("tailcall"), "rt_w1d_html_special_words", alSym("sp"), alSym("pos"), alSym("slen")},
							},
							[]any{
								alSym("impl"),
								[]any{
									alSym("x86-64"),
									[]any{
										alSym("let*"),
										alSym("__splats16_entry__"),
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
										[]any{
											alSym("if"),
											[]any{alSym(">"), []any{alSym("+"), alSym("p2"), 16}, alSym("slen")},
											[]any{
												alSym("progn"),
												[]any{
													alSym("if"),
													[]any{alSym(">="), alSym("p2"), alSym("slen")},
													[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
												},
												[]any{
													alSym("let*"),
													[]any{
														[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("slen"), 16}},
														[]any{
															alSym("w"),
															[]any{alSym("vec"), alSym("i8"), 16},
															[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("last")},
														},
														[]any{alSym("m2"), alSym("i64"), []any{alSym("vmask"), alSym("__clsw__")}},
													},
													[]any{
														alSym("if"),
														[]any{alSym("!="), alSym("m2"), 0},
														[]any{
															alSym("ret"),
															[]any{
																alSym("fix-word"),
																[]any{alSym("shl"), []any{alSym("+"), alSym("last"), []any{alSym("ctz"), alSym("m2")}}, 3},
															},
														},
													},
													[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym(">="), []any{alSym("-"), alSym("slen"), alSym("p2")}, 64},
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
											[]any{alSym("tailcall"), "rt_w1x_html_special_avx", alSym("sp"), alSym("p2"), alSym("slen")},
										},
										[]any{alSym("tailcall"), "rt_w1x_html_special_sse", alSym("sp"), alSym("p2"), alSym("slen")},
									},
								},
								[]any{
									alSym("aarch64"),
									[]any{alSym("tailcall"), "rt_w1x_html_special_sse", alSym("sp"), alSym("pos"), alSym("slen")},
								},
								[]any{
									alSym("portable"),
									[]any{alSym("tailcall"), "rt_w1d_html_special_words", alSym("sp"), alSym("pos"), alSym("slen")},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("routine"),
				"rt_w1d_html_special_full",
				[]any{[]any{alSym("s"), alSym("val")}, []any{alSym("start"), alSym("val")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
						[]any{alSym("wstart"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_err_not_str"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wstart"), 7}, 0},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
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
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
								[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("tailcall"),
								"rt_b_bytes_find_html_special",
								[]any{alSym("i64->val"), alSym("ws")},
								[]any{alSym("i64->val"), []any{alSym("shl"), alSym("pos"), 3}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 14}}},
								[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
								[]any{
									alSym("f"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 328}},
										0,
									},
								},
								[]any{alSym("p0"), alSym("i64"), alSym("pos")},
								[]any{alSym("lim"), alSym("i64"), alSym("slen")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("f"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
									[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("<="), alSym("f"), 1048576},
									[]any{
										alSym("<"),
										[]any{alSym("+"), alSym("p0"), []any{alSym("shl"), alSym("f"), 6}},
										alSym("slen"),
									},
								},
								[]any{
									alSym("set!"),
									alSym("lim"),
									[]any{alSym("+"), alSym("p0"), []any{alSym("shl"), alSym("f"), 6}},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("pos"), alSym("lim")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("b"),
											alSym("i64"),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("u<"), alSym("b"), 64},
											[]any{
												alSym("!="),
												[]any{alSym("and"), []any{alSym("shr"), 5764608364847824896, alSym("b")}, 1},
												0,
											},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("call-void"),
												"rt_w1d_sb_charge",
												[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("-"), alSym("pos"), alSym("p0")}, 6}},
											},
											[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
										},
									},
								},
								[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("lim"), alSym("slen")},
								[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("f"), 1}},
								[]any{
									alSym("call-void"),
									"rt_w1d_sb_charge",
									[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("-"), alSym("slen"), alSym("p0")}, 6}},
								},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
						},
					},
				},
			},
			[]any{
				alSym("routine"),
				"rt_w1d_html_special_words",
				[]any{
					[]any{alSym("sp"), alSym("ptr")},
					[]any{alSym("pos"), alSym("i64")},
					[]any{alSym("slen"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ones"), alSym("i64"), 72340172838076673},
						[]any{alSym("highs"), alSym("i64"), -9187201950435737472},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 8}, alSym("slen")},
						alSym("__swar1__"),
						[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 8}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("pos"), alSym("slen")},
						[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
					},
					[]any{alSym("if"), []any{alSym(">="), alSym("slen"), 8}, alSym("__swar2__")},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("pos"), alSym("slen")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("b"),
									alSym("i64"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("u<"), alSym("b"), 64},
									[]any{
										alSym("!="),
										[]any{alSym("and"), []any{alSym("shr"), 5764608364847824896, alSym("b")}, 1},
										0,
									},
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
		[]any{
			alCons(alSym("__splats16_entry__"), xaAppendFast(
				xaAirRtW1dHtmlSplats(16),
				[]any{
					[]any{
						alSym("v"),
						[]any{alSym("vec"), alSym("i8"), 16},
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pos")},
					},
					[]any{alSym("m"), alSym("i64"), []any{alSym("vmask"), xaAirRtW1dHtmlCls(alSym("v"))}},
					[]any{alSym("p2"), alSym("i64"), []any{alSym("+"), alSym("pos"), 16}},
				},
			)),
			alCons(alSym("__clsw__"), xaAirRtW1dHtmlCls(alSym("w"))),
			alCons(alSym("__swar1__"), xaAirRtW1dHtmlSwar([]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("pos")}, nil)),
			alCons(alSym("__swar2__"), xaAirRtW1dHtmlSwar(
				[]any{
					alSym("shr"),
					[]any{alSym("load"), alSym("i64"), alSym("sp"), []any{alSym("-"), alSym("slen"), 8}},
					[]any{alSym("shl"), []any{alSym("-"), []any{alSym("+"), alSym("pos"), 8}, alSym("slen")}, 3},
				},
				[]any{[]any{alSym("ret"), []any{alSym("i64->val"), -8}}},
			)),
		},
	)
}

// Emits the x86-64 vector scan `let*` body for `rt_w1x_html_special_sse` (w=16) and `rt_w1x_html_special_avx` (w=32).
// local
func xaAirRtW1dHtmlX64Body(w any, w2 any, vz any) any {
	hitPos := func() any {
		if alTruthy(vz) {
			return []any{
				alSym("progn"),
				[]any{alSym("vzeroupper")},
				[]any{
					alSym("ret"),
					[]any{
						alSym("fix-word"),
						[]any{alSym("shl"), []any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("m")}}, 3},
					},
				},
			}
		} else {
			return []any{
				alSym("ret"),
				[]any{
					alSym("fix-word"),
					[]any{alSym("shl"), []any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("m")}}, 3},
				},
			}
		}
	}()
	hitLast := func() any {
		if alTruthy(vz) {
			return []any{
				alSym("progn"),
				[]any{alSym("vzeroupper")},
				[]any{
					alSym("ret"),
					[]any{
						alSym("fix-word"),
						[]any{alSym("shl"), []any{alSym("+"), alSym("last"), []any{alSym("ctz"), alSym("m")}}, 3},
					},
				},
			}
		} else {
			return []any{
				alSym("ret"),
				[]any{
					alSym("fix-word"),
					[]any{alSym("shl"), []any{alSym("+"), alSym("last"), []any{alSym("ctz"), alSym("m")}}, 3},
				},
			}
		}
	}()
	return alCons(alSym("let*"), alCons(xaAirRtW1dHtmlSplats(w), xaAppendFast(
		xaAirRtPalFfiSub(
			[]any{
				[]any{
					alSym("while"),
					[]any{alSym("<="), []any{alSym("+"), alSym("pos"), alSym("__w2__")}, alSym("slen")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("v0"),
								[]any{alSym("vec"), alSym("i8"), alSym("__w__")},
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), alSym("__w__")},
									alSym("sp"),
									alSym("pos"),
								},
							},
							[]any{
								alSym("v1"),
								[]any{alSym("vec"), alSym("i8"), alSym("__w__")},
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), alSym("__w__")},
									alSym("sp"),
									[]any{alSym("+"), alSym("pos"), alSym("__w__")},
								},
							},
							[]any{
								alSym("m"),
								alSym("i64"),
								[]any{
									alSym("or"),
									[]any{alSym("vmask"), alSym("__c0__")},
									[]any{alSym("shl"), []any{alSym("vmask"), alSym("__c1__")}, alSym("__w__")},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("m"), 0}, alSym("__hpos__")},
					},
					[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), alSym("__w2__")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<="), []any{alSym("+"), alSym("pos"), alSym("__w__")}, alSym("slen")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("v"),
								[]any{alSym("vec"), alSym("i8"), alSym("__w__")},
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), alSym("__w__")},
									alSym("sp"),
									alSym("pos"),
								},
							},
							[]any{alSym("m"), alSym("i64"), []any{alSym("vmask"), alSym("__cv__")}},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("m"), 0}, alSym("__hpos__")},
						[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), alSym("__w__")}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("pos"), alSym("slen")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("slen"), alSym("__w__")}},
							[]any{
								alSym("hm"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_simd_hmask"}}},
							},
							[]any{
								alSym("v"),
								[]any{alSym("vec"), alSym("i8"), alSym("__w__")},
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), alSym("__w__")},
									alSym("sp"),
									alSym("last"),
								},
							},
							[]any{
								alSym("m"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("vmask"), alSym("__cv__")},
									[]any{
										alSym("load"),
										alSym("i64"),
										alSym("hm"),
										[]any{alSym("shl"), []any{alSym("-"), alSym("pos"), alSym("last")}, 3},
									},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("m"), 0}, alSym("__hlast__")},
					},
				},
			},
			[]any{
				alCons(alSym("__w__"), w),
				alCons(alSym("__w2__"), w2),
				alCons(alSym("__c0__"), xaAirRtW1dHtmlCls(alSym("v0"))),
				alCons(alSym("__c1__"), xaAirRtW1dHtmlCls(alSym("v1"))),
				alCons(alSym("__cv__"), xaAirRtW1dHtmlCls(alSym("v"))),
				alCons(alSym("__hpos__"), hitPos),
				alCons(alSym("__hlast__"), hitLast),
			},
		),
		func() any { if alTruthy(vz) { return []any{[]any{alSym("vzeroupper")}, []any{alSym("ret"), []any{alSym("i64->val"), -8}}} }; return []any{[]any{alSym("ret"), []any{alSym("i64->val"), -8}}} }(),
	)))
}

// The 16-byte and AVX2 vector kernels of bytes-find-html-special.
// local
func xaAirRtW1dHtmlScanB() any {
	return xaAirRtPalFfiSub(
		[]any{
			[]any{
				alSym("routine"),
				"rt_w1x_html_special_sse",
				[]any{
					[]any{alSym("sp"), alSym("ptr")},
					[]any{alSym("pos"), alSym("i64")},
					[]any{alSym("slen"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("impl"),
					[]any{alSym("x86-64"), alSym("__sse_x64__")},
					[]any{
						alSym("aarch64"),
						[]any{
							alSym("let*"),
							alSym("__splats16__"),
							[]any{
								alSym("while"),
								[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 32}, alSym("slen")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("v0"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pos")},
										},
										[]any{
											alSym("v1"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{
												alSym("vload"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("sp"),
												[]any{alSym("+"), alSym("pos"), 16},
											},
										},
										[]any{alSym("e0"), []any{alSym("vec"), alSym("i8"), 16}, alSym("__c0__")},
										[]any{alSym("e1"), []any{alSym("vec"), alSym("i8"), 16}, alSym("__c1__")},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{alSym("vred"), alSym("min"), []any{alSym("vor"), alSym("e0"), alSym("e1")}},
											0,
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("m0"), alSym("i64"), []any{alSym("vmask"), alSym("e0")}}},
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
											[]any{
												alSym("ret"),
												[]any{
													alSym("fix-word"),
													[]any{
														alSym("shl"),
														[]any{
															alSym("+"),
															[]any{alSym("+"), alSym("pos"), 16},
															[]any{alSym("ctz"), []any{alSym("vmask"), alSym("e1")}},
														},
														3,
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
									alSym("let*"),
									[]any{
										[]any{
											alSym("v"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pos")},
										},
										[]any{alSym("e"), []any{alSym("vec"), alSym("i8"), 16}, alSym("__cv__")},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("vred"), alSym("min"), alSym("e")}, 0},
										[]any{
											alSym("ret"),
											[]any{
												alSym("fix-word"),
												[]any{
													alSym("shl"),
													[]any{alSym("+"), alSym("pos"), []any{alSym("ctz"), []any{alSym("vmask"), alSym("e")}}},
													3,
												},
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
										[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("slen"), 16}},
										[]any{
											alSym("hm"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_simd_hmask"}}},
										},
										[]any{
											alSym("v"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("last")},
										},
										[]any{
											alSym("m"),
											alSym("i64"),
											[]any{
												alSym("and"),
												[]any{alSym("vmask"), alSym("__cv__")},
												[]any{
													alSym("load"),
													alSym("i64"),
													alSym("hm"),
													[]any{alSym("shl"), []any{alSym("-"), alSym("pos"), alSym("last")}, 3},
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
												[]any{alSym("shl"), []any{alSym("+"), alSym("last"), []any{alSym("ctz"), alSym("m")}}, 3},
											},
										},
									},
								},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
						},
					},
					[]any{
						alSym("portable"),
						[]any{alSym("tailcall"), "rt_w1d_html_special_words", alSym("sp"), alSym("pos"), alSym("slen")},
					},
				},
			},
			[]any{
				alSym("routine"),
				"rt_w1x_html_special_avx",
				[]any{
					[]any{alSym("sp"), alSym("ptr")},
					[]any{alSym("pos"), alSym("i64")},
					[]any{alSym("slen"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("impl"),
					[]any{alSym("x86-64"), alSym("__avx_x64__")},
					[]any{
						alSym("windows"),
						[]any{alSym("tailcall"), "rt_w1x_html_special_sse", alSym("sp"), alSym("pos"), alSym("slen")},
					},
					[]any{
						alSym("portable"),
						[]any{alSym("tailcall"), "rt_w1x_html_special_sse", alSym("sp"), alSym("pos"), alSym("slen")},
					},
				},
			},
		},
		[]any{
			alCons(alSym("__sse_x64__"), xaAirRtW1dHtmlX64Body(16, 32, nil)),
			alCons(alSym("__avx_x64__"), xaAirRtW1dHtmlX64Body(32, 64, 1)),
			alCons(alSym("__splats16__"), xaAirRtW1dHtmlSplats(16)),
			alCons(alSym("__c0__"), xaAirRtW1dHtmlCls(alSym("v0"))),
			alCons(alSym("__c1__"), xaAirRtW1dHtmlCls(alSym("v1"))),
			alCons(alSym("__cv__"), xaAirRtW1dHtmlCls(alSym("v"))),
		},
	)
}

// Returns the bytes-find-html-special routines (entry, full checks, SWAR word scan, 16-byte and AVX2 kernels).
func xaAirRtW1dHtmlScanRoutines() any {
	return xaAirRtW1dConcat([]any{xaAirRtW1dHtmlScanA(), xaAirRtW1dHtmlScanB()})
}

