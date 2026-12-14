// [Alien pure view (go) | 37 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }

// Instantiate checked `bytes-*-at` string-load routines from `((name width body) ...)`.
// local
func xaAirRtW1dBytesAtRows(rows any) any {
	return xaAirRtSubRows(
		[]any{
			alSym("routine"),
			alSym("__nm__"),
			[]any{[]any{alSym("s"), alSym("val")}, []any{alSym("off"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("off")}},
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
						[]any{alSym("o"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("o"), 0},
							[]any{alSym(">"), alSym("o"), []any{alSym("-"), alSym("slen"), alSym("__sz__")}},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					alSym("__body__"),
				},
			},
		},
		[]any{alSym("__nm__"), alSym("__sz__"), alSym("__body__")},
		rows,
		nil,
	)
}

// Expand shared bytes/strbuf boilerplate shorthands across the Group E routine bundle.
// local
func xaAirRtW1dBytesExpand(forms any) any {
	cpyCnt := []any{
		alSym("if"),
		[]any{alSym(">="), alSym("count"), 16},
		[]any{
			alSym("progn"),
			[]any{
				alSym("vstore"),
				[]any{alSym("vec"), alSym("i8"), 16},
				alSym("dst"),
				0,
				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("src"), 0},
			},
			[]any{
				alSym("vstore"),
				[]any{alSym("vec"), alSym("i8"), 16},
				alSym("dst"),
				[]any{alSym("-"), alSym("count"), 16},
				[]any{
					alSym("vload"),
					[]any{alSym("vec"), alSym("i8"), 16},
					alSym("src"),
					[]any{alSym("-"), alSym("count"), 16},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym(">="), alSym("count"), 8},
			[]any{
				alSym("progn"),
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("dst"),
					0,
					[]any{alSym("load"), alSym("i64"), alSym("src"), 0},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("dst"),
					[]any{alSym("-"), alSym("count"), 8},
					[]any{alSym("load"), alSym("i64"), alSym("src"), []any{alSym("-"), alSym("count"), 8}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("count"), 4},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("dst"),
						0,
						[]any{alSym("load"), alSym("i32"), alSym("src"), 0},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("dst"),
						[]any{alSym("-"), alSym("count"), 4},
						[]any{alSym("load"), alSym("i32"), alSym("src"), []any{alSym("-"), alSym("count"), 4}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("count"), 2},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i16"),
							alSym("dst"),
							0,
							[]any{alSym("load"), alSym("i16"), alSym("src"), 0},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("dst"),
							[]any{alSym("-"), alSym("count"), 1},
							[]any{alSym("load"), alSym("i8"), alSym("src"), []any{alSym("-"), alSym("count"), 1}},
						},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						alSym("dst"),
						0,
						[]any{alSym("load"), alSym("i8"), alSym("src"), 0},
					},
				},
			},
		},
	}
	fbip0 := xaAirRtPalFfiSub(
		[]any{
			alSym("let"),
			[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("wb")}}},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("p"), -5}, 248},
					208,
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_strbuf_copy_span",
					alSym("sb"),
					alSym("s"),
					0,
					alSym("count"),
					1,
				},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("count"), 0}, []any{alSym("ret"), alSym("sb")}},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("wb"), 5}},
					[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u<"), alSym("obj"), []any{alSym("tc-load"), alSym("arena-base")}},
						[]any{
							alSym("u>="),
							[]any{alSym("-"), alSym("obj"), alSym("ns")},
							[]any{alSym("-"), []any{alSym("tc-load"), alSym("nursery-end")}, alSym("ns")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("not"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-base")}, 0},
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
								[]any{
									alSym("or"),
									[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
									[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 3},
								},
								[]any{alSym("u>="), alSym("obj"), []any{alSym("tc-load"), alSym("old-start")}},
								[]any{alSym("u<"), alSym("obj"), []any{alSym("tc-load"), alSym("old-bump")}},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_strbuf_copy_span",
							alSym("sb"),
							alSym("s"),
							0,
							alSym("count"),
							1,
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 3}},
					[]any{alSym("cap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 11}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), []any{alSym("+"), alSym("n"), alSym("count")}, alSym("cap")},
					[]any{
						alSym("tailcall"),
						"rt_w1d_strbuf_copy_span",
						alSym("sb"),
						alSym("s"),
						0,
						alSym("count"),
						1,
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("count"), 32},
					[]any{
						alSym("tailcall"),
						"rt_w1d_strbuf_copy_long",
						alSym("sb"),
						[]any{alSym("+"), alSym("ws"), 14},
						[]any{alSym("+"), alSym("wb"), []any{alSym("+"), alSym("n"), 19}},
						alSym("count"),
						[]any{alSym("+"), alSym("n"), alSym("count")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("src"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 14}}},
						[]any{
							alSym("dst"),
							alSym("ptr"),
							[]any{alSym("ptr+"), alSym("p"), []any{alSym("+"), alSym("n"), 19}},
						},
					},
					alSym("__cpy16_cnt__"),
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("p"),
						3,
						[]any{alSym("+"), alSym("n"), alSym("count")},
					},
					[]any{alSym("ret"), alSym("sb")},
				},
			},
		},
		[]any{alCons(alSym("__cpy16_cnt__"), cpyCnt)},
	)
	return xaAirRtPalFfiSub(
		forms,
		alCons(alCons(alSym("__fbip_body0__"), fbip0), alCons(alCons(alSym("__cpy16_cnt__"), cpyCnt), []any{
			[]any{
				alSym("__cpy16_n__"),
				alSym("if"),
				[]any{alSym(">="), alSym("n"), 16},
				[]any{
					alSym("progn"),
					[]any{
						alSym("vstore"),
						[]any{alSym("vec"), alSym("i8"), 16},
						alSym("dst"),
						0,
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("src"), 0},
					},
					[]any{
						alSym("vstore"),
						[]any{alSym("vec"), alSym("i8"), 16},
						alSym("dst"),
						[]any{alSym("-"), alSym("n"), 16},
						[]any{
							alSym("vload"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("src"),
							[]any{alSym("-"), alSym("n"), 16},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("n"), 8},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("dst"),
							0,
							[]any{alSym("load"), alSym("i64"), alSym("src"), 0},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("dst"),
							[]any{alSym("-"), alSym("n"), 8},
							[]any{alSym("load"), alSym("i64"), alSym("src"), []any{alSym("-"), alSym("n"), 8}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("n"), 4},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("dst"),
								0,
								[]any{alSym("load"), alSym("i32"), alSym("src"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("dst"),
								[]any{alSym("-"), alSym("n"), 4},
								[]any{alSym("load"), alSym("i32"), alSym("src"), []any{alSym("-"), alSym("n"), 4}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("n"), 2},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i16"),
									alSym("dst"),
									0,
									[]any{alSym("load"), alSym("i16"), alSym("src"), 0},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("dst"),
									[]any{alSym("-"), alSym("n"), 1},
									[]any{alSym("load"), alSym("i8"), alSym("src"), []any{alSym("-"), alSym("n"), 1}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("dst"),
								0,
								[]any{alSym("load"), alSym("i8"), alSym("src"), 0},
							},
						},
					},
				},
			},
			[]any{
				alSym("__lut4_eq__"),
				alSym("while"),
				[]any{alSym("<"), alSym("pos"), alSym("lim4")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("c0"),
							alSym("i64"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("lut"), alSym("c0")}},
							0,
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("c1"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), alSym("sp"), []any{alSym("+"), alSym("pos"), 1}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("lut"), alSym("c1")}},
							0,
						},
						[]any{
							alSym("ret"),
							[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("pos"), 1}, 3}},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("c2"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), alSym("sp"), []any{alSym("+"), alSym("pos"), 2}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("lut"), alSym("c2")}},
							0,
						},
						[]any{
							alSym("ret"),
							[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("pos"), 2}, 3}},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("c3"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), alSym("sp"), []any{alSym("+"), alSym("pos"), 3}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("lut"), alSym("c3")}},
							0,
						},
						[]any{
							alSym("ret"),
							[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("pos"), 3}, 3}},
						},
					},
				},
				[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 4}},
			},
			[]any{
				alSym("__swar_fb__"),
				alSym("let*"),
				[]any{
					[]any{alSym("pos"), alSym("i64"), alSym("start")},
					[]any{alSym("lim"), alSym("i64"), []any{alSym("-"), alSym("slen"), 8}},
					[]any{alSym("ones"), alSym("i64"), 72340172838076673},
					[]any{alSym("highs"), alSym("i64"), -9187201950435737472},
					[]any{alSym("pat"), alSym("i64"), []any{alSym("*"), alSym("target"), alSym("ones")}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<="), alSym("pos"), alSym("lim")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("x"),
								alSym("i64"),
								[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("sp"), alSym("pos")}, alSym("pat")},
							},
							[]any{
								alSym("hz"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{
										alSym("and"),
										[]any{alSym("-"), alSym("x"), alSym("ones")},
										[]any{alSym("xor"), alSym("x"), -1},
									},
									alSym("highs"),
								},
							},
						},
						[]any{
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
						},
						[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 8}},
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
		})),
	)
}

// Part 1 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
// `rt_w1d_bytes_byte_slow` .. `rt_b_bytes_i64_at` (11 routines), verbatim in template order.
// local
func xaAirRtW1dBytesPart01() any {
	return xaAirRtW1dConcat(
		[]any{
			[]any{
				[]any{
					alSym("routine"),
					"rt_w1d_bytes_byte_slow",
					[]any{[]any{alSym("x"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 0},
									[]any{alSym("sar"), alSym("w"), 3},
									[]any{alSym("call"), "rt_w1d_val_to_low_u64", alSym("x")},
								},
							},
							[]any{alSym("b"), alSym("i64"), []any{alSym("and"), alSym("n"), 255}},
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
					alSym("routine"),
					"rt_b_bytes_byte",
					[]any{[]any{alSym("x"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 0},
							[]any{alSym("tailcall"), "rt_w1d_bytes_byte_slow", alSym("x")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("b"), alSym("i64"), []any{alSym("and"), []any{alSym("sar"), alSym("w"), 3}, 255}},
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
				},
				[]any{
					alSym("routine"),
					"rt_w1d_bytes_u32_slow",
					[]any{[]any{alSym("x"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
							[]any{
								alSym("v"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 0},
									[]any{alSym("sar"), alSym("w"), 3},
									[]any{alSym("call"), "rt_w1d_val_to_low_u64", alSym("x")},
								},
							},
							[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 24}},
							[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6160},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, 4},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("pp"),
							16,
							[]any{alSym("and"), alSym("v"), 4294967295},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 2}}},
					},
				},
				[]any{
					alSym("routine"),
					"rt_b_bytes_u32",
					[]any{[]any{alSym("x"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 0},
							[]any{alSym("tailcall"), "rt_w1d_bytes_u32_slow", alSym("x")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
								[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
								[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 24}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("u<"), alSym("nxt"), alSym("cur")},
									[]any{alSym("u>"), alSym("nxt"), alSym("lim")},
								},
								[]any{alSym("tailcall"), "rt_w1d_bytes_u32_slow", alSym("x")},
							},
							[]any{alSym("hp-set"), alSym("nxt")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
								[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6160},
								[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, 4},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("pp"),
									16,
									[]any{alSym("and"), []any{alSym("sar"), alSym("w"), 3}, 4294967295},
								},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
							},
						},
					},
				},
				[]any{
					alSym("routine"),
					"rt_w1d_bytes_u64_slow",
					[]any{[]any{alSym("x"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
							[]any{
								alSym("v"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 0},
									[]any{alSym("sar"), alSym("w"), 3},
									[]any{alSym("call"), "rt_w1d_val_to_low_u64", alSym("x")},
								},
							},
							[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 32}},
							[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 8208},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, 8},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, alSym("v")},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 24, 0},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 2}}},
					},
				},
				[]any{
					alSym("routine"),
					"rt_b_bytes_u64",
					[]any{[]any{alSym("x"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 0},
							[]any{alSym("tailcall"), "rt_w1d_bytes_u64_slow", alSym("x")},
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
									alSym("or"),
									[]any{alSym("u<"), alSym("nxt"), alSym("cur")},
									[]any{alSym("u>"), alSym("nxt"), alSym("lim")},
								},
								[]any{alSym("tailcall"), "rt_w1d_bytes_u64_slow", alSym("x")},
							},
							[]any{alSym("hp-set"), alSym("nxt")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
								[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 8208},
								[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, 8},
								[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, []any{alSym("sar"), alSym("w"), 3}},
								[]any{alSym("store"), alSym("i64"), alSym("pp"), 24, 0},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
							},
						},
					},
				},
				[]any{
					alSym("routine"),
					"rt_b_bytes_concat",
					[]any{[]any{alSym("lst"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("tailcall"),
							"rt_w1d_string_join_sb",
							alSym("lst"),
							[]any{alSym("data"), "rt_d_empty"},
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_join_nosep", alSym("lst")},
				},
				[]any{
					alSym("routine"),
					"rt_b_bytes_find_non_ascii",
					[]any{[]any{alSym("s"), alSym("val")}, []any{alSym("start"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
							[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
							[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
								},
								[]any{alSym("pos"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
								[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
								[]any{alSym("mask"), alSym("i64"), -9187201950435737472},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("pos"), 0},
									[]any{alSym(">"), alSym("pos"), alSym("n")},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("pos"), alSym("n")},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("end"), alSym("i64"), alSym("n")}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("sb"), 2},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
											[]any{
												alSym("if"),
												[]any{alSym("u>"), []any{alSym("-"), alSym("n"), alSym("pos")}, 64},
												[]any{alSym("set!"), alSym("end"), []any{alSym("+"), alSym("pos"), 64}},
											},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("p"),
												alSym("ptr"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("s")}, 14}},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym("u>="), []any{alSym("-"), alSym("end"), alSym("pos")}, 32},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("q"), alSym("ptr"), []any{alSym("ptr+"), alSym("p"), alSym("pos")}},
													[]any{
														alSym("a"),
														alSym("i64"),
														[]any{
															alSym("or"),
															[]any{alSym("load"), alSym("i64"), alSym("q"), 0},
															[]any{alSym("load"), alSym("i64"), alSym("q"), 8},
														},
													},
													[]any{
														alSym("b"),
														alSym("i64"),
														[]any{
															alSym("or"),
															[]any{alSym("load"), alSym("i64"), alSym("q"), 16},
															[]any{alSym("load"), alSym("i64"), alSym("q"), 24},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														[]any{alSym("and"), []any{alSym("or"), alSym("a"), alSym("b")}, alSym("mask")},
														0,
													},
													[]any{alSym("break")},
												},
											},
											[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 32}},
										},
										[]any{
											alSym("while"),
											[]any{alSym("u>="), []any{alSym("-"), alSym("end"), alSym("pos")}, 8},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													[]any{
														alSym("and"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("ptr+"), alSym("p"), alSym("pos")}, 0},
														alSym("mask"),
													},
													0,
												},
												[]any{alSym("break")},
											},
											[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 8}},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("pos"), alSym("end")},
											[]any{
												alSym("if"),
												[]any{
													alSym("u>="),
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), alSym("pos")}},
													128,
												},
												[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
											},
											[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
										},
									},
								},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("n"), 3}}},
						},
					},
				},
			},
			xaAirRtW1dBytesAtRows(
				[]any{
					[]any{
						alSym("routine"),
						"rt_b_bytes_u32_at",
						4,
						[]any{
							alSym("ret"),
							[]any{
								alSym("fix-word"),
								[]any{
									alSym("shl"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), alSym("o")}},
											14,
										},
									},
									3,
								},
							},
						},
					},
					[]any{
						alSym("routine"),
						"rt_b_bytes_u64_at",
						8,
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("u"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), alSym("o")}},
										14,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("shr"), alSym("u"), 60}, 0},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("u"), 3}}},
							},
							[]any{alSym("tailcall"), "rt_w1d_alloc_big2", 1, alSym("u")},
						},
					},
					[]any{
						alSym("routine"),
						"rt_b_bytes_i64_at",
						8,
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("v"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), alSym("o")}},
										14,
									},
								},
								[]any{alSym("sv"), alSym("i64"), []any{alSym("shl"), alSym("v"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("sar"), alSym("sv"), 3}, alSym("v")},
								[]any{alSym("ret"), []any{alSym("fix-word"), alSym("sv")}},
							},
							[]any{alSym("tailcall"), "rt_w1d_i64_to_val", alSym("v")},
						},
					},
				},
			),
		},
	)
}

// Part 2 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
// `rt_w1d_bytes_patch_u32_slow` .. `rt_b_bytes_patch_u32` (4 routines), verbatim in template order.
// local
func xaAirRtW1dBytesPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_bytes_patch_u32_slow",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("o"), alSym("i64")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("s")}},
							6,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), 1, []any{alSym("shr"), alSym("slen"), 6}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("val_v")}},
						[]any{
							alSym("uv"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("wv"), 7}, 0},
								[]any{alSym("sar"), alSym("wv"), 3},
								[]any{alSym("call"), "rt_w1d_val_to_low_u64", alSym("val_v")},
							},
						},
						[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc_any", alSym("slen")}},
						[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
						[]any{alSym("os"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("oo"), 16}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("os"), 16}},
						alSym("slen"),
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("oo"), 16}, alSym("o")}},
						0,
						[]any{alSym("trunc"), alSym("i32"), alSym("uv")},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_bytes_patch_copy_long",
			[]any{
				[]any{alSym("cur"), alSym("i64")},
				[]any{alSym("ws"), alSym("i64")},
				[]any{alSym("slen"), alSym("i64")},
				[]any{alSym("o"), alSym("i64")},
				[]any{alSym("uv"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("memcpy"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}},
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 14}},
				alSym("slen"),
			},
			[]any{
				alSym("store"),
				alSym("i32"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("cur"), 16}, alSym("o")}},
				0,
				[]any{alSym("trunc"), alSym("i32"), alSym("uv")},
			},
			[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_bytes_patch_fill",
			[]any{
				[]any{alSym("cur"), alSym("i64")},
				[]any{alSym("ws"), alSym("i64")},
				[]any{alSym("slen"), alSym("i64")},
				[]any{alSym("o"), alSym("i64")},
				[]any{alSym("uv"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}}},
					[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 14}}},
					[]any{alSym("rem"), alSym("i64"), alSym("slen")},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("rem"), 8},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("dp"),
							[]any{alSym("-"), alSym("rem"), 8},
							[]any{alSym("load"), alSym("i64"), alSym("sp"), []any{alSym("-"), alSym("rem"), 8}},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("rem"), 8},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("dp"),
								0,
								[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
							},
							[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 8}},
							[]any{alSym("set!"), alSym("sp"), []any{alSym("ptr+"), alSym("sp"), 8}},
							[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 8}},
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i32"),
							alSym("dp"),
							0,
							[]any{alSym("load"), alSym("i32"), alSym("sp"), 0},
						},
						[]any{
							alSym("store"),
							alSym("i32"),
							alSym("dp"),
							[]any{alSym("-"), alSym("rem"), 4},
							[]any{alSym("load"), alSym("i32"), alSym("sp"), []any{alSym("-"), alSym("rem"), 4}},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("cur"), 16}, alSym("o")}},
					0,
					[]any{alSym("trunc"), alSym("i32"), alSym("uv")},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_patch_u32",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("off"), alSym("val")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("off")}},
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("val_v")}},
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
						[]any{alSym("o"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("o"), 0},
							[]any{alSym(">"), alSym("o"), []any{alSym("-"), alSym("slen"), 4}},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 0},
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_bytes_patch_u32_slow",
							[]any{alSym("i64->val"), alSym("ws")},
							alSym("o"),
							[]any{alSym("i64->val"), alSym("wv")},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("totb"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("+"), alSym("slen"), 24}, -8},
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
							[]any{
								alSym("tailcall"),
								"rt_w1d_bytes_patch_u32_slow",
								[]any{alSym("i64->val"), alSym("ws")},
								alSym("o"),
								[]any{alSym("i64->val"), alSym("wv")},
							},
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
								[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 16},
							},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("slen")},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("pp"),
								[]any{alSym("+"), 16, alSym("slen")},
								[]any{alSym("trunc"), alSym("i8"), 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("slen"), 64},
							[]any{
								alSym("tailcall"),
								"rt_w1d_bytes_patch_copy_long",
								alSym("cur"),
								alSym("ws"),
								alSym("slen"),
								alSym("o"),
								[]any{alSym("sar"), alSym("wv"), 3},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_bytes_patch_fill",
							alSym("cur"),
							alSym("ws"),
							alSym("slen"),
							alSym("o"),
							[]any{alSym("sar"), alSym("wv"), 3},
						},
					},
				},
			},
		},
	}
}

// Fixnum word loads and integer appends: little-endian u16/u56 and big-endian u16/u32 string loads, and the
// low 2, 4, 7 or 8 bytes of an exact integer appended to a strbuf with strbuf-push-byte! ownership semantics.
// local
func xaAirRtW1dBytesWord() any {
	return xaAirRtW1dConcat(
		[]any{
			xaAirRtW1dBytesAtRows(
				[]any{
					[]any{
						alSym("routine"),
						"rt_b_bytes_u16_at",
						2,
						[]any{
							alSym("ret"),
							[]any{
								alSym("fix-word"),
								[]any{
									alSym("shl"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i16"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), alSym("o")}},
											14,
										},
									},
									3,
								},
							},
						},
					},
					[]any{
						alSym("routine"),
						"rt_b_bytes_u56_at",
						7,
						[]any{
							alSym("ret"),
							[]any{
								alSym("fix-word"),
								[]any{
									alSym("shl"),
									[]any{
										alSym("shr"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), alSym("o")}},
											13,
										},
										8,
									},
									3,
								},
							},
						},
					},
					[]any{
						alSym("routine"),
						"rt_b_bytes_u16be_at",
						2,
						[]any{
							alSym("ret"),
							[]any{
								alSym("fix-word"),
								[]any{
									alSym("shl"),
									[]any{
										alSym("and"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("bswap32"),
												[]any{
													alSym("load"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), alSym("o")}},
													12,
												},
											},
										},
										65535,
									},
									3,
								},
							},
						},
					},
					[]any{
						alSym("routine"),
						"rt_b_bytes_u32be_at",
						4,
						[]any{
							alSym("ret"),
							[]any{
								alSym("fix-word"),
								[]any{
									alSym("shl"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("bswap32"),
											[]any{
												alSym("load"),
												alSym("i32"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), alSym("o")}},
												14,
											},
										},
									},
									3,
								},
							},
						},
					},
				},
			),
			[]any{
				[]any{
					alSym("routine"),
					"rt_w1d_strbuf_word_commit",
					[]any{
						[]any{alSym("out"), alSym("val")},
						[]any{alSym("v"), alSym("i64")},
						[]any{alSym("k"), alSym("i64")},
						[]any{alSym("n"), alSym("i64")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("p"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("out")}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("k"), 8},
							[]any{alSym("store"), alSym("i64"), alSym("p"), []any{alSym("+"), alSym("n"), 19}, alSym("v")},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("k"), 7},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("p"),
										[]any{alSym("+"), alSym("n"), 19},
										[]any{alSym("trunc"), alSym("i32"), alSym("v")},
									},
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("p"),
										[]any{alSym("+"), alSym("n"), 22},
										[]any{alSym("trunc"), alSym("i32"), []any{alSym("shr"), alSym("v"), 24}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("k"), 4},
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("p"),
										[]any{alSym("+"), alSym("n"), 19},
										[]any{alSym("trunc"), alSym("i32"), alSym("v")},
									},
									[]any{
										alSym("store"),
										alSym("i16"),
										alSym("p"),
										[]any{alSym("+"), alSym("n"), 19},
										[]any{alSym("trunc"), alSym("i16"), alSym("v")},
									},
								},
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("p"), 3, []any{alSym("+"), alSym("n"), alSym("k")}},
						[]any{alSym("ret"), alSym("out")},
					},
				},
				[]any{
					alSym("routine"),
					"rt_w1d_strbuf_push_word",
					[]any{
						[]any{alSym("sb"), alSym("val")},
						[]any{alSym("x"), alSym("val")},
						[]any{alSym("k"), alSym("i64")},
						[]any{alSym("unique"), alSym("i64")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("v"), alSym("i64"), []any{alSym("call"), "rt_w1d_val_to_low_u64", alSym("x")}}},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("out"), alSym("val")}, []any{alSym("n"), alSym("i64")}},
							[]any{alSym("call"), "rt_w1d_strbuf_reserve", alSym("sb"), alSym("k"), alSym("unique")},
							[]any{
								alSym("tailcall"),
								"rt_w1d_strbuf_word_commit",
								alSym("out"),
								alSym("v"),
								alSym("k"),
								alSym("n"),
							},
						},
					},
				},
				[]any{
					alSym("routine"),
					"rt_w1d_strbuf_push_word_fbip",
					[]any{
						[]any{alSym("sb"), alSym("val")},
						[]any{alSym("x"), alSym("val")},
						[]any{alSym("k"), alSym("i64")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("wx"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
							[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("wx"), 7}, 0},
								[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 5},
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							},
							[]any{alSym("tailcall"), "rt_w1d_strbuf_push_word", alSym("sb"), alSym("x"), alSym("k"), 1},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ws")}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("p"), -5}, 248},
									208,
								},
								[]any{alSym("tailcall"), "rt_w1d_strbuf_push_word", alSym("sb"), alSym("x"), alSym("k"), 1},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 3}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("u>"),
											[]any{alSym("+"), alSym("n"), alSym("k")},
											[]any{alSym("load"), alSym("i64"), alSym("p"), 11},
										},
										[]any{alSym("=="), []any{alSym("call"), "rt_w1d_strbuf_writable", alSym("sb")}, 0},
									},
									[]any{alSym("tailcall"), "rt_w1d_strbuf_push_word", alSym("sb"), alSym("x"), alSym("k"), 1},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_strbuf_word_commit",
									alSym("sb"),
									[]any{alSym("sar"), alSym("wx"), 3},
									alSym("k"),
									alSym("n"),
								},
							},
						},
					},
				},
			},
			xaAirRtSubRows(
				[]any{
					alSym("routine"),
					alSym("__nm__"),
					[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("x"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					alSym("__body__"),
				},
				[]any{alSym("__nm__"), alSym("__body__")},
				[]any{
					[]any{
						"rt_b_strbuf_push_u16",
						[]any{alSym("tailcall"), "rt_w1d_strbuf_push_word", alSym("sb"), alSym("x"), 2, 0},
					},
					[]any{
						"rt_fbip_strbuf_push_u16",
						[]any{alSym("tailcall"), "rt_w1d_strbuf_push_word_fbip", alSym("sb"), alSym("x"), 2},
					},
					[]any{
						"rt_b_strbuf_push_u32",
						[]any{alSym("tailcall"), "rt_w1d_strbuf_push_word", alSym("sb"), alSym("x"), 4, 0},
					},
					[]any{
						"rt_fbip_strbuf_push_u32",
						[]any{alSym("tailcall"), "rt_w1d_strbuf_push_word_fbip", alSym("sb"), alSym("x"), 4},
					},
					[]any{
						"rt_b_strbuf_push_u56",
						[]any{alSym("tailcall"), "rt_w1d_strbuf_push_word", alSym("sb"), alSym("x"), 7, 0},
					},
					[]any{
						"rt_fbip_strbuf_push_u56",
						[]any{alSym("tailcall"), "rt_w1d_strbuf_push_word_fbip", alSym("sb"), alSym("x"), 7},
					},
					[]any{
						"rt_b_strbuf_push_u64",
						[]any{alSym("tailcall"), "rt_w1d_strbuf_push_word", alSym("sb"), alSym("x"), 8, 0},
					},
					[]any{
						"rt_fbip_strbuf_push_u64",
						[]any{alSym("tailcall"), "rt_w1d_strbuf_push_word_fbip", alSym("sb"), alSym("x"), 8},
					},
				},
				nil,
			),
		},
	)
}

// Part 3 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
// `rt_w1d_find_byte_words` .. `rt_w1d_find_byte_short` (2 routines), verbatim in template order.
// local
func xaAirRtW1dBytesPart03() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_find_byte_words",
			[]any{
				[]any{alSym("sp"), alSym("ptr")},
				[]any{alSym("start"), alSym("i64")},
				[]any{alSym("slen"), alSym("i64")},
				[]any{alSym("target"), alSym("i64")},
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
							alSym("and"),
							[]any{alSym(">="), []any{alSym("-"), alSym("slen"), alSym("start")}, 64},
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
							"rt_w1x_find_byte_avx",
							alSym("sp"),
							alSym("start"),
							alSym("slen"),
							alSym("target"),
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1x_find_byte_sse",
						alSym("sp"),
						alSym("start"),
						alSym("slen"),
						alSym("target"),
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("if"),
						[]any{alSym(">="), []any{alSym("-"), alSym("slen"), alSym("start")}, 16},
						[]any{
							alSym("tailcall"),
							"rt_w1x_find_byte_sse",
							alSym("sp"),
							alSym("start"),
							alSym("slen"),
							alSym("target"),
						},
					},
					alSym("__swar_fb__"),
				},
				[]any{alSym("portable"), alSym("__swar_fb__")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_find_byte_short",
			[]any{
				[]any{alSym("sp"), alSym("ptr")},
				[]any{alSym("p1"), alSym("i64")},
				[]any{alSym("slen"), alSym("i64")},
				[]any{alSym("target"), alSym("i64")},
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
						[]any{alSym("<="), []any{alSym("+"), alSym("p1"), 16}, alSym("slen")},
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
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("p1")},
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
										[]any{alSym("shl"), []any{alSym("+"), alSym("p1"), []any{alSym("ctz"), alSym("m0")}}, 3},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("pos"), alSym("i64"), []any{alSym("+"), alSym("p1"), 16}},
									[]any{alSym("cap"), alSym("i64"), []any{alSym("+"), alSym("p1"), 144}},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("cap"), alSym("slen")},
									[]any{alSym("set!"), alSym("cap"), alSym("slen")},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 32}, alSym("cap")},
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
									[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("cap")},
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
									alSym("tailcall"),
									"rt_w1d_find_byte_words",
									alSym("sp"),
									alSym("pos"),
									alSym("slen"),
									alSym("target"),
								},
							},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_find_byte_words",
						alSym("sp"),
						alSym("p1"),
						alSym("slen"),
						alSym("target"),
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("if"),
						[]any{alSym("<="), []any{alSym("+"), alSym("p1"), 16}, alSym("slen")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("vt"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, alSym("target")},
								},
								[]any{
									alSym("e0"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{
										alSym("veq"),
										[]any{
											alSym("vload"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{alSym("ptr+"), alSym("sp"), alSym("p1")},
											0,
										},
										alSym("vt"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("vred"), alSym("min"), alSym("e0")}, 0},
								[]any{
									alSym("ret"),
									[]any{
										alSym("fix-word"),
										[]any{
											alSym("shl"),
											[]any{alSym("+"), alSym("p1"), []any{alSym("ctz"), []any{alSym("vmask"), alSym("e0")}}},
											3,
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("p2"), alSym("i64"), []any{alSym("+"), alSym("p1"), 16}}},
								[]any{
									alSym("if"),
									[]any{alSym("<="), []any{alSym("+"), alSym("p2"), 16}, alSym("slen")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("e1"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{
													alSym("veq"),
													[]any{
														alSym("vload"),
														[]any{alSym("vec"), alSym("i8"), 16},
														[]any{alSym("ptr+"), alSym("sp"), alSym("p2")},
														0,
													},
													alSym("vt"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("vred"), alSym("min"), alSym("e1")}, 0},
											[]any{
												alSym("ret"),
												[]any{
													alSym("fix-word"),
													[]any{
														alSym("shl"),
														[]any{alSym("+"), alSym("p2"), []any{alSym("ctz"), []any{alSym("vmask"), alSym("e1")}}},
														3,
													},
												},
											},
										},
										[]any{
											alSym("tailcall"),
											"rt_w1d_find_byte_words",
											alSym("sp"),
											[]any{alSym("+"), alSym("p2"), 16},
											alSym("slen"),
											alSym("target"),
										},
									},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_find_byte_words",
									alSym("sp"),
									alSym("p2"),
									alSym("slen"),
									alSym("target"),
								},
							},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_find_byte_words",
						alSym("sp"),
						alSym("p1"),
						alSym("slen"),
						alSym("target"),
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("if"),
						[]any{alSym(">"), []any{alSym("+"), alSym("p1"), 8}, alSym("slen")},
						[]any{
							alSym("tailcall"),
							"rt_w1d_find_byte_words",
							alSym("sp"),
							alSym("p1"),
							alSym("slen"),
							alSym("target"),
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ones"), alSym("i64"), 72340172838076673},
							[]any{alSym("pat"), alSym("i64"), []any{alSym("*"), alSym("target"), alSym("ones")}},
							[]any{
								alSym("x0"),
								alSym("i64"),
								[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("sp"), alSym("p1")}, alSym("pat")},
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
									-9187201950435737472,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("hz0"), 0},
							[]any{
								alSym("ret"),
								[]any{
									alSym("fix-word"),
									[]any{
										alSym("shl"),
										[]any{alSym("+"), alSym("p1"), []any{alSym("shr"), []any{alSym("ctz"), alSym("hz0")}, 3}},
										3,
									},
								},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_find_byte_words",
							alSym("sp"),
							[]any{alSym("+"), alSym("p1"), 8},
							alSym("slen"),
							alSym("target"),
						},
					},
				},
			},
		},
	}
}

// Part 4 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
// `rt_b_bytes_find_byte` .. `rt_b_bytes_skip_ws` (2 routines), verbatim in template order.
// local
func xaAirRtW1dBytesPart04() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_bytes_find_byte",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
				[]any{alSym("byte_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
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
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("+"), alSym("ws"), 6},
									[]any{alSym("or"), alSym("wstart"), alSym("wb")},
								},
								7,
							},
							0,
						},
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_bytes_find_byte_full",
						[]any{alSym("i64->val"), alSym("ws")},
						[]any{alSym("i64->val"), alSym("wstart")},
						[]any{alSym("i64->val"), alSym("wb")},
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
								"rt_w1d_bytes_find_byte_full",
								[]any{alSym("i64->val"), alSym("ws")},
								[]any{alSym("i64->val"), alSym("wstart")},
								[]any{alSym("i64->val"), alSym("wb")},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 14}}},
							[]any{
								alSym("target"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("sar"), alSym("wb"), 3}, 255},
							},
						},
						[]any{
							alSym("impl"),
							[]any{
								alSym("x86-64"),
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("slen"), 16},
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
											[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("slen")},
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
												[]any{
													alSym("let"),
													[]any{
														[]any{alSym("p"), alSym("i64"), []any{alSym("+"), alSym("pos"), 16}},
														[]any{alSym("cap"), alSym("i64"), []any{alSym("+"), alSym("pos"), 144}},
													},
													[]any{
														alSym("if"),
														[]any{alSym(">"), alSym("cap"), alSym("slen")},
														[]any{alSym("set!"), alSym("cap"), alSym("slen")},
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
														[]any{alSym("=="), alSym("p"), alSym("slen")},
														[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
													},
													[]any{
														alSym("if"),
														[]any{alSym("<"), []any{alSym("-"), alSym("slen"), alSym("p")}, 16},
														[]any{
															alSym("let*"),
															[]any{
																[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("slen"), 16}},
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
														alSym("slen"),
														alSym("target"),
													},
												},
											},
										},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("slen"), 16}},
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
														[]any{alSym("-"), alSym("pos"), alSym("last")},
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
														[]any{alSym("shl"), []any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("mt")}}, 3},
													},
													[]any{alSym("i64->val"), -8},
												},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), []any{alSym("-"), alSym("slen"), alSym("pos")}, 8},
									[]any{
										alSym("tailcall"),
										"rt_w1x_find_byte_sse",
										alSym("sp"),
										alSym("pos"),
										alSym("slen"),
										alSym("target"),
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
									alSym("tailcall"),
									"rt_w1d_find_byte_short",
									alSym("sp"),
									alSym("pos"),
									alSym("slen"),
									alSym("target"),
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_skip_ws",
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
						"rt_w1d_bytes_skip_ws_full",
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
								"rt_w1d_bytes_skip_ws_full",
								[]any{alSym("i64->val"), alSym("ws")},
								[]any{alSym("i64->val"), alSym("wstart")},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("slen"), 3}}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("b0"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("ws")},
										[]any{alSym("+"), alSym("pos"), 14},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("b0"), 32},
							[]any{alSym("ret"), []any{alSym("i64->val"), alSym("wstart")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("b0"), 32},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("b0"), 10},
									[]any{alSym("and"), []any{alSym("!="), alSym("b0"), 9}, []any{alSym("!="), alSym("b0"), 13}},
								},
								[]any{alSym("ret"), []any{alSym("i64->val"), alSym("wstart")}},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("pos1"), alSym("i64"), []any{alSym("+"), alSym("pos"), 1}}},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("pos1"), alSym("slen")},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("slen"), 3}}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("b1"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("ws")},
											[]any{alSym("+"), alSym("pos"), 15},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("b1"), 32},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("wstart"), 8}}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("b1"), 32},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("b1"), 10},
										[]any{alSym("and"), []any{alSym("!="), alSym("b1"), 9}, []any{alSym("!="), alSym("b1"), 13}},
									},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("wstart"), 8}}},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("pos2"), alSym("i64"), []any{alSym("+"), alSym("pos"), 2}}},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("pos2"), alSym("slen")},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("slen"), 3}}},
							},
							[]any{
								alSym("impl"),
								[]any{
									alSym("x86-64"),
									[]any{
										alSym("let"),
										[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 14}}}},
										[]any{
											alSym("if"),
											[]any{alSym("<="), []any{alSym("+"), alSym("pos2"), 16}, alSym("slen")},
											[]any{
												alSym("let*"),
												[]any{
													[]any{
														alSym("vsp"),
														[]any{alSym("vec"), alSym("i8"), 16},
														[]any{
															alSym("vload"),
															[]any{alSym("vec"), alSym("i8"), 16},
															[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_simd_ws"}}},
															96,
														},
													},
													[]any{
														alSym("m"),
														alSym("i64"),
														[]any{
															alSym("xor"),
															[]any{
																alSym("vmask"),
																[]any{
																	alSym("veq"),
																	[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pos2")},
																	alSym("vsp"),
																},
															},
															65535,
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("m"), 0},
													[]any{
														alSym("let*"),
														[]any{
															[]any{
																alSym("p0"),
																alSym("i64"),
																[]any{alSym("+"), alSym("pos2"), []any{alSym("ctz"), alSym("m")}},
															},
															[]any{
																alSym("b"),
																alSym("i64"),
																[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("p0")}},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym("u>"), alSym("b"), 32},
															[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("p0"), 3}}},
														},
														[]any{
															alSym("if"),
															[]any{
																alSym("and"),
																[]any{alSym("!="), alSym("b"), 10},
																[]any{alSym("and"), []any{alSym("!="), alSym("b"), 9}, []any{alSym("!="), alSym("b"), 13}},
															},
															[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("p0"), 3}}},
														},
														[]any{
															alSym("tailcall"),
															"rt_w1d_skip_ws_rest",
															[]any{alSym("+"), alSym("ws"), 14},
															[]any{alSym("+"), alSym("p0"), 1},
															alSym("slen"),
														},
													},
												},
												[]any{
													alSym("tailcall"),
													"rt_w1d_skip_ws_rest",
													[]any{alSym("+"), alSym("ws"), 14},
													[]any{alSym("+"), alSym("pos2"), 16},
													alSym("slen"),
												},
											},
										},
										[]any{
											alSym("tailcall"),
											"rt_w1d_skip_ws_rest",
											[]any{alSym("+"), alSym("ws"), 14},
											alSym("pos2"),
											alSym("slen"),
										},
									},
								},
								[]any{
									alSym("portable"),
									[]any{
										alSym("tailcall"),
										"rt_w1d_skip_ws_rest",
										[]any{alSym("+"), alSym("ws"), 14},
										alSym("pos2"),
										alSym("slen"),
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

// Part 5 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
// `rt_w1d_skip_ws_rest` .. `rt_b_bytes_scan_atom` (2 routines), verbatim in template order.
// local
func xaAirRtW1dBytesPart05() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_skip_ws_rest",
			[]any{
				[]any{alSym("sp_i"), alSym("i64")},
				[]any{alSym("pos"), alSym("i64")},
				[]any{alSym("slen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sp_i")}}},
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
										alSym("vsp"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{
											alSym("vload"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_simd_ws"}}},
											96,
										},
									},
									[]any{
										alSym("m0"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{
												alSym("vmask"),
												[]any{
													alSym("veq"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pos")},
													alSym("vsp"),
												},
											},
											65535,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("m0"), 0},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("p0"),
												alSym("i64"),
												[]any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("m0")}},
											},
											[]any{
												alSym("b0"),
												alSym("i64"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("p0")}},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("u>"), alSym("b0"), 32},
											[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("p0"), 3}}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("b0"), 10},
												[]any{alSym("and"), []any{alSym("!="), alSym("b0"), 9}, []any{alSym("!="), alSym("b0"), 13}},
											},
											[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("p0"), 3}}},
										},
										[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("p0"), 1}},
									},
									[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 16}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("slen")},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("nonsp"), alSym("i64"), 0}},
										[]any{
											alSym("while"),
											[]any{alSym("=="), 1, 1},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("m"),
														alSym("i64"),
														[]any{
															alSym("xor"),
															[]any{
																alSym("vmask"),
																[]any{
																	alSym("veq"),
																	[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pos")},
																	alSym("vsp"),
																},
															},
															65535,
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("m"), 0},
													[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 16}},
													[]any{
														alSym("progn"),
														[]any{
															alSym("set!"),
															alSym("pos"),
															[]any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("m")}},
														},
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
																[]any{alSym("u>"), alSym("b"), 32},
																[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
															},
															[]any{
																alSym("if"),
																[]any{
																	alSym("and"),
																	[]any{alSym("!="), alSym("b"), 10},
																	[]any{alSym("and"), []any{alSym("!="), alSym("b"), 9}, []any{alSym("!="), alSym("b"), 13}},
																},
																[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
															},
															[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
															[]any{alSym("set!"), alSym("nonsp"), []any{alSym("+"), alSym("nonsp"), 1}},
															[]any{
																alSym("if"),
																[]any{
																	alSym("and"),
																	[]any{alSym(">="), alSym("nonsp"), 2},
																	[]any{alSym(">="), []any{alSym("-"), alSym("slen"), alSym("pos")}, 32},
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
																[]any{alSym("tailcall"), "rt_w1x_skip_ws_avx", alSym("sp"), alSym("pos"), alSym("slen")},
															},
														},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), []any{alSym("+"), alSym("pos"), 16}, alSym("slen")},
												[]any{alSym("break")},
											},
										},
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
										alSym("b"),
										alSym("i64"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("b"), 32},
									[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("b"), 32},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("b"), 10},
											[]any{alSym("and"), []any{alSym("!="), alSym("b"), 9}, []any{alSym("!="), alSym("b"), 13}},
										},
										[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
									},
								},
							},
							[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("slen"), 3}}},
					},
					[]any{
						alSym("aarch64"),
						[]any{
							alSym("if"),
							[]any{alSym(">="), []any{alSym("-"), alSym("slen"), alSym("pos")}, 16},
							[]any{alSym("tailcall"), "rt_w1x_skip_ws_avx", alSym("sp"), alSym("pos"), alSym("slen")},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("lut"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lut_ws"}}},
						},
						[]any{alSym("lim8"), alSym("i64"), []any{alSym("-"), alSym("slen"), 7}},
						[]any{alSym("lim4"), alSym("i64"), []any{alSym("-"), alSym("slen"), 3}},
					},
					[]any{
						alSym("while"),
						[]any{
							alSym("and"),
							[]any{alSym("<"), alSym("pos"), alSym("lim8")},
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("pos")},
								2314885530818453536,
							},
						},
						[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 8}},
					},
					alSym("__lut4_eq__"),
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
									alSym("=="),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("lut"), alSym("c")}},
									0,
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
		[]any{
			alSym("routine"),
			"rt_b_bytes_scan_atom",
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
						"rt_w1d_bytes_scan_atom_full",
						[]any{alSym("i64->val"), alSym("ws")},
						[]any{alSym("i64->val"), alSym("wstart")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
						},
						[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 14}}},
						[]any{alSym("w"), alSym("i64"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("pos"), alSym("i64"), []any{alSym("sar"), alSym("wstart"), 3}}},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), alSym("pos"), alSym("slen")},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("wstart"), 0},
								[]any{
									alSym("tailcall"),
									"rt_w1d_bytes_scan_atom_full",
									[]any{alSym("i64->val"), alSym("ws")},
									[]any{alSym("i64->val"), alSym("wstart")},
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("slen"), 3}}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), []any{alSym("+"), alSym("pos"), 8}, alSym("slen")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("lut"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lut_delim"}}},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("pos"), alSym("slen")},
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
													alSym("lut"),
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
												},
											},
											0,
										},
										[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
									},
									[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("slen"), 3}}},
							},
						},
						[]any{alSym("set!"), alSym("w"), []any{alSym("load"), alSym("i64"), alSym("sp"), alSym("pos")}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("m"),
								alSym("i64"),
								[]any{alSym("or"), alSym("w"), []any{alSym("-"), alSym("w"), 3255307777713450285}},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("x1"), alSym("i64"), []any{alSym("xor"), alSym("w"), 4268070197446523707}}},
							[]any{
								alSym("set!"),
								alSym("m"),
								[]any{
									alSym("or"),
									alSym("m"),
									[]any{
										alSym("and"),
										[]any{alSym("-"), alSym("x1"), 72340172838076673},
										[]any{alSym("xor"), alSym("x1"), -1},
									},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("x2"), alSym("i64"), []any{alSym("xor"), alSym("w"), 6944656592455360608}}},
							[]any{
								alSym("set!"),
								alSym("m"),
								[]any{
									alSym("and"),
									[]any{
										alSym("or"),
										alSym("m"),
										[]any{
											alSym("and"),
											[]any{alSym("-"), alSym("x2"), 72340172838076673},
											[]any{alSym("xor"), alSym("x2"), -1},
										},
									},
									-9187201950435737472,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("m"), 0},
							[]any{
								alSym("tailcall"),
								"rt_w1d_scan_atom_rest",
								alSym("sp"),
								[]any{alSym("+"), []any{alSym("sar"), alSym("wstart"), 3}, 8},
								alSym("slen"),
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("k8"), alSym("i64"), []any{alSym("and"), []any{alSym("ctz"), alSym("m")}, 56}},
								[]any{
									alSym("b"),
									alSym("i64"),
									[]any{alSym("and"), []any{alSym("shr"), alSym("w"), alSym("k8")}, 255},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("u>="), alSym("b"), 64},
									[]any{
										alSym("=="),
										[]any{alSym("and"), []any{alSym("shr"), 576482214255011328, alSym("b")}, 1},
										0,
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("b"), 96},
										[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("wstart"), alSym("k8")}}},
									},
									[]any{
										alSym("set!"),
										alSym("m"),
										[]any{alSym("and"), alSym("m"), []any{alSym("-"), alSym("m"), 1}},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("lut"),
												alSym("ptr"),
												[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lut_delim"}}},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym("!="), alSym("m"), 0},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("k2"), alSym("i64"), []any{alSym("and"), []any{alSym("ctz"), alSym("m")}, 56}}},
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
																alSym("lut"),
																[]any{alSym("and"), []any{alSym("shr"), alSym("w"), alSym("k2")}, 255},
															},
														},
														0,
													},
													[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("wstart"), alSym("k2")}}},
												},
												[]any{
													alSym("set!"),
													alSym("m"),
													[]any{alSym("and"), alSym("m"), []any{alSym("-"), alSym("m"), 1}},
												},
											},
										},
									},
									[]any{
										alSym("tailcall"),
										"rt_w1d_scan_atom_rest",
										alSym("sp"),
										[]any{alSym("+"), []any{alSym("sar"), alSym("wstart"), 3}, 8},
										alSym("slen"),
									},
								},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("wstart"), alSym("k8")}}},
						},
					},
				},
			},
		},
	}
}

// Part 6 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
// `rt_w1d_scan_atom_rest` .. `rt_w1d_json_special` (2 routines), verbatim in template order.
// local
func xaAirRtW1dBytesPart06() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_scan_atom_rest",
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
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("if"),
						[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("slen")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("ak"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_simd_atom_k"}}},
								},
								[]any{
									alSym("k211"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("ak"), 0},
								},
								[]any{
									alSym("k59"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("ak"), 32},
								},
								[]any{
									alSym("k96"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("ak"), 64},
								},
								[]any{
									alSym("v0"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pos")},
								},
								[]any{
									alSym("m0"),
									alSym("i64"),
									[]any{
										alSym("vmask"),
										[]any{
											alSym("vor"),
											[]any{alSym("vor"), []any{alSym("vadd"), alSym("v0"), alSym("k211")}, alSym("v0")},
											[]any{
												alSym("vor"),
												[]any{alSym("veq"), alSym("v0"), alSym("k59")},
												[]any{alSym("veq"), alSym("v0"), alSym("k96")},
											},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("m0"), 0},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("lut"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lut_delim"}}},
										},
										[]any{
											alSym("idx0"),
											alSym("i64"),
											[]any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("m0")}},
										},
									},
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
													alSym("lut"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), alSym("sp"), alSym("idx0")},
													},
												},
											},
											0,
										},
										[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("idx0"), 3}}},
									},
									[]any{
										alSym("set!"),
										alSym("m0"),
										[]any{alSym("and"), alSym("m0"), []any{alSym("-"), alSym("m0"), 1}},
									},
									[]any{
										alSym("while"),
										[]any{alSym("!="), alSym("m0"), 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("idx"),
													alSym("i64"),
													[]any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("m0")}},
												},
											},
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
															alSym("lut"),
															[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("idx")}},
														},
													},
													0,
												},
												[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("idx"), 3}}},
											},
											[]any{
												alSym("set!"),
												alSym("m0"),
												[]any{alSym("and"), alSym("m0"), []any{alSym("-"), alSym("m0"), 1}},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 16}},
							[]any{
								alSym("if"),
								[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("slen")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("v1"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pos")},
										},
										[]any{
											alSym("m1"),
											alSym("i64"),
											[]any{
												alSym("vmask"),
												[]any{
													alSym("vor"),
													[]any{alSym("vor"), []any{alSym("vadd"), alSym("v1"), alSym("k211")}, alSym("v1")},
													[]any{
														alSym("vor"),
														[]any{alSym("veq"), alSym("v1"), alSym("k59")},
														[]any{alSym("veq"), alSym("v1"), alSym("k96")},
													},
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("m1"), 0},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("lut"),
													alSym("ptr"),
													[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lut_delim"}}},
												},
												[]any{
													alSym("idx1"),
													alSym("i64"),
													[]any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("m1")}},
												},
											},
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
															alSym("lut"),
															[]any{
																alSym("zext"),
																alSym("i64"),
																[]any{alSym("load"), alSym("i8"), alSym("sp"), alSym("idx1")},
															},
														},
													},
													0,
												},
												[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("idx1"), 3}}},
											},
											[]any{
												alSym("set!"),
												alSym("m1"),
												[]any{alSym("and"), alSym("m1"), []any{alSym("-"), alSym("m1"), 1}},
											},
											[]any{
												alSym("while"),
												[]any{alSym("!="), alSym("m1"), 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("idx"),
															alSym("i64"),
															[]any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("m1")}},
														},
													},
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
																	alSym("lut"),
																	[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("idx")}},
																},
															},
															0,
														},
														[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("idx"), 3}}},
													},
													[]any{
														alSym("set!"),
														alSym("m1"),
														[]any{alSym("and"), alSym("m1"), []any{alSym("-"), alSym("m1"), 1}},
													},
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 16}},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), []any{alSym("-"), alSym("slen"), alSym("pos")}, 32},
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
								[]any{alSym("tailcall"), "rt_w1x_scan_atom_avx", alSym("sp"), alSym("pos"), alSym("slen")},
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
													[]any{alSym("vor"), []any{alSym("vadd"), alSym("v"), alSym("k211")}, alSym("v")},
													[]any{
														alSym("vor"),
														[]any{alSym("veq"), alSym("v"), alSym("k59")},
														[]any{alSym("veq"), alSym("v"), alSym("k96")},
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
													alSym("lut"),
													alSym("ptr"),
													[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lut_delim"}}},
												},
											},
											[]any{
												alSym("while"),
												[]any{alSym("!="), alSym("m"), 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("idx"),
															alSym("i64"),
															[]any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("m")}},
														},
													},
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
																	alSym("lut"),
																	[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("idx")}},
																},
															},
															0,
														},
														[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("idx"), 3}}},
													},
													[]any{
														alSym("set!"),
														alSym("m"),
														[]any{alSym("and"), alSym("m"), []any{alSym("-"), alSym("m"), 1}},
													},
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 16}},
								},
							},
						},
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("if"),
						[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("slen")},
						[]any{alSym("tailcall"), "rt_w1x_scan_atom_avx", alSym("sp"), alSym("pos"), alSym("slen")},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("c01"), alSym("i64"), 72340172838076673},
							[]any{
								alSym("lut"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lut_delim"}}},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 8}, alSym("slen")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("w"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), alSym("pos")}},
									[]any{
										alSym("m"),
										alSym("i64"),
										[]any{alSym("or"), alSym("w"), []any{alSym("-"), alSym("w"), 3255307777713450285}},
									},
									[]any{alSym("x"), alSym("i64"), []any{alSym("xor"), alSym("w"), 4268070197446523707}},
								},
								[]any{
									alSym("set!"),
									alSym("m"),
									[]any{
										alSym("or"),
										alSym("m"),
										[]any{
											alSym("and"),
											[]any{alSym("-"), alSym("x"), alSym("c01")},
											[]any{alSym("xor"), alSym("x"), -1},
										},
									},
								},
								[]any{alSym("set!"), alSym("x"), []any{alSym("xor"), alSym("w"), 6944656592455360608}},
								[]any{
									alSym("set!"),
									alSym("m"),
									[]any{
										alSym("and"),
										[]any{
											alSym("or"),
											alSym("m"),
											[]any{
												alSym("and"),
												[]any{alSym("-"), alSym("x"), alSym("c01")},
												[]any{alSym("xor"), alSym("x"), -1},
											},
										},
										-9187201950435737472,
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("m"), 0},
									[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 8}},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("idx"),
												alSym("i64"),
												[]any{alSym("+"), alSym("pos"), []any{alSym("shr"), []any{alSym("ctz"), alSym("m")}, 3}},
											},
										},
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
														alSym("lut"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("idx")}},
													},
												},
												0,
											},
											[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("idx"), 3}}},
										},
										[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("idx"), 1}},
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
						alSym("lut"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lut_delim"}}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("pos"), alSym("slen")},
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
									alSym("lut"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
								},
							},
							0,
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
					},
					[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
				},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("slen"), 3}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_json_special",
			[]any{
				[]any{alSym("sp_i"), alSym("i64")},
				[]any{alSym("pos"), alSym("i64")},
				[]any{alSym("lim"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sp_i")}}},
				[]any{
					alSym("impl"),
					[]any{
						alSym("x86-64"),
						[]any{
							alSym("if"),
							[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("lim")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("v32"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 32},
									},
									[]any{
										alSym("quote_v"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 34},
									},
									[]any{
										alSym("slash_v"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 92},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("lim")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("w"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pos")},
											},
											[]any{
												alSym("hit"),
												alSym("i64"),
												[]any{
													alSym("vmask"),
													[]any{
														alSym("vor"),
														[]any{alSym("vgt"), alSym("v32"), alSym("w")},
														[]any{
															alSym("vor"),
															[]any{alSym("veq"), alSym("w"), alSym("quote_v")},
															[]any{alSym("veq"), alSym("w"), alSym("slash_v")},
														},
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("hit"), 0},
											[]any{
												alSym("ret"),
												[]any{
													alSym("fix-word"),
													[]any{alSym("shl"), []any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("hit")}}, 3},
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 16}},
								},
							},
						},
					},
					[]any{
						alSym("aarch64"),
						[]any{
							alSym("if"),
							[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("lim")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("v32"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 32},
									},
									[]any{
										alSym("quote_v"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 34},
									},
									[]any{
										alSym("slash_v"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 92},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("lim")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("w"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pos")},
											},
											[]any{
												alSym("acc"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{
													alSym("vor"),
													[]any{alSym("vgt"), alSym("v32"), alSym("w")},
													[]any{
														alSym("vor"),
														[]any{alSym("veq"), alSym("w"), alSym("quote_v")},
														[]any{alSym("veq"), alSym("w"), alSym("slash_v")},
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("<"), []any{alSym("vred"), alSym("min"), alSym("acc")}, 0},
											[]any{
												alSym("ret"),
												[]any{
													alSym("fix-word"),
													[]any{
														alSym("shl"),
														[]any{alSym("+"), alSym("pos"), []any{alSym("ctz"), []any{alSym("vmask"), alSym("acc")}}},
														3,
													},
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 16}},
								},
							},
						},
					},
					[]any{
						alSym("portable"),
						[]any{
							alSym("while"),
							[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 8}, alSym("lim")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("w"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), alSym("pos")}},
									[]any{alSym("q"), alSym("i64"), []any{alSym("xor"), alSym("w"), 2459565876494606882}},
									[]any{alSym("b"), alSym("i64"), []any{alSym("xor"), alSym("w"), 6655295901103053916}},
									[]any{
										alSym("low"),
										alSym("i64"),
										[]any{alSym("or"), alSym("w"), []any{alSym("-"), alSym("w"), 2314885530818453536}},
									},
									[]any{
										alSym("m"),
										alSym("i64"),
										[]any{
											alSym("or"),
											alSym("low"),
											[]any{
												alSym("or"),
												[]any{
													alSym("and"),
													[]any{alSym("-"), alSym("q"), 72340172838076673},
													[]any{alSym("xor"), alSym("q"), -1},
												},
												[]any{
													alSym("and"),
													[]any{alSym("-"), alSym("b"), 72340172838076673},
													[]any{alSym("xor"), alSym("b"), -1},
												},
											},
										},
									},
									[]any{alSym("hit"), alSym("i64"), []any{alSym("and"), alSym("m"), -9187201950435737472}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("hit"), 0},
									[]any{
										alSym("ret"),
										[]any{
											alSym("fix-word"),
											[]any{
												alSym("shl"),
												[]any{alSym("+"), alSym("pos"), []any{alSym("shr"), []any{alSym("ctz"), alSym("hit")}, 3}},
												3,
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 8}},
						},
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
								alSym("or"),
								[]any{alSym("<"), alSym("b"), 32},
								[]any{alSym(">="), alSym("b"), 128},
								[]any{alSym("=="), alSym("b"), 34},
								[]any{alSym("=="), alSym("b"), 92},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
						},
					},
					[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
				},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("lim"), 3}}},
			},
		},
	}
}

// Part 7b of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
// `rt_b_bytes_find_json_special` .. `rt_b_strbufp` (4 routines).
// local
func xaAirRtW1dBytesPart07b() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_bytes_find_json_special",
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
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("a"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
					[]any{alSym("b"), alSym("i64"), []any{alSym("val->i64"), alSym("end")}},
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
									[]any{alSym("xor"), alSym("ws"), 2},
									[]any{alSym("or"), alSym("a"), alSym("b")},
								},
								7,
							},
							0,
						},
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					},
					[]any{alSym("tailcall"), "rt_w1d_bounded_scan", alSym("s"), alSym("start"), alSym("end"), 1, 0},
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
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("hi"), alSym("n")},
							[]any{alSym("u>"), alSym("lo"), alSym("hi")},
						},
						[]any{
							alSym("progn"),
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
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("lo"), alSym("hi")},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("hi"), 3}}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 14}}}},
						[]any{
							alSym("impl"),
							[]any{
								alSym("x86-64"),
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("n"), 16},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("v32"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 32},
											},
											[]any{
												alSym("qv"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 34},
											},
											[]any{
												alSym("sv"),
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
														alSym("hit"),
														alSym("i64"),
														[]any{
															alSym("vmask"),
															[]any{
																alSym("vor"),
																[]any{alSym("vgt"), alSym("v32"), alSym("w")},
																[]any{
																	alSym("vor"),
																	[]any{alSym("veq"), alSym("w"), alSym("qv")},
																	[]any{alSym("veq"), alSym("w"), alSym("sv")},
																},
															},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("hit"), 0},
													[]any{
														alSym("ret"),
														[]any{
															alSym("fix-word"),
															[]any{alSym("shl"), []any{alSym("+"), alSym("lo"), []any{alSym("ctz"), alSym("hit")}}, 3},
														},
													},
												},
											},
											[]any{alSym("set!"), alSym("lo"), []any{alSym("+"), alSym("lo"), 16}},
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
													alSym("base"),
													alSym("i64"),
													[]any{
														alSym("select"),
														[]any{alSym("<="), []any{alSym("+"), alSym("lo"), 16}, alSym("n")},
														alSym("lo"),
														[]any{alSym("-"), alSym("n"), 16},
													},
												},
												[]any{
													alSym("w"),
													[]any{alSym("vec"), alSym("i8"), 16},
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("base")},
												},
												[]any{
													alSym("hit"),
													alSym("i64"),
													[]any{
														alSym("shr"),
														[]any{
															alSym("vmask"),
															[]any{
																alSym("vor"),
																[]any{alSym("vgt"), alSym("v32"), alSym("w")},
																[]any{
																	alSym("vor"),
																	[]any{alSym("veq"), alSym("w"), alSym("qv")},
																	[]any{alSym("veq"), alSym("w"), alSym("sv")},
																},
															},
														},
														[]any{alSym("-"), alSym("lo"), alSym("base")},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("hit"), 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("idx"),
															alSym("i64"),
															[]any{alSym("+"), alSym("lo"), []any{alSym("ctz"), alSym("hit")}},
														},
													},
													[]any{
														alSym("ret"),
														[]any{
															alSym("fix-word"),
															[]any{
																alSym("shl"),
																[]any{alSym("select"), []any{alSym("<"), alSym("idx"), alSym("hi")}, alSym("idx"), alSym("hi")},
																3,
															},
														},
													},
												},
											},
											[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("hi"), 3}}},
										},
									},
								},
							},
							[]any{
								alSym("aarch64"),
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
												alSym("qv"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 34},
											},
											[]any{
												alSym("sv"),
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
														alSym("acc"),
														[]any{alSym("vec"), alSym("i8"), 16},
														[]any{
															alSym("vor"),
															[]any{alSym("vgt"), alSym("v32"), alSym("w")},
															[]any{
																alSym("vor"),
																[]any{alSym("veq"), alSym("w"), alSym("qv")},
																[]any{alSym("veq"), alSym("w"), alSym("sv")},
															},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("<"), []any{alSym("vred"), alSym("min"), alSym("acc")}, 0},
													[]any{
														alSym("ret"),
														[]any{
															alSym("fix-word"),
															[]any{
																alSym("shl"),
																[]any{alSym("+"), alSym("lo"), []any{alSym("ctz"), []any{alSym("vmask"), alSym("acc")}}},
																3,
															},
														},
													},
												},
											},
											[]any{alSym("set!"), alSym("lo"), []any{alSym("+"), alSym("lo"), 16}},
										},
									},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("if"),
									[]any{alSym(">="), []any{alSym("-"), alSym("hi"), alSym("lo")}, 16},
									[]any{
										alSym("tailcall"),
										"rt_w1d_json_special",
										[]any{alSym("+"), alSym("ws"), 14},
										alSym("lo"),
										alSym("hi"),
									},
								},
							},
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
			"rt_b_bytes_skip_json_ws",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
				[]any{alSym("end"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_w1d_bounded_scan", alSym("s"), alSym("start"), alSym("end"), 2, 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_alloc",
			[]any{[]any{alSym("cap"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
				[]any{alSym("tailcall"), "rt_w1d_strbuf_alloc_arena", alSym("cap"), alSym("n")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("size"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("cap"), 32}, -8}},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("size")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("u<"), alSym("size"), 262144},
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
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_strbuf_alloc_slow", alSym("cap"), alSym("n"), alSym("size")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_strbufp",
			[]any{[]any{alSym("sb"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}}},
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
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
								248,
							},
							208,
						},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
	}
}

// Part 8a of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
// `rt_w1d_strbuf_err` .. `rt_w1d_strbuf_reserve` (6 routines).
// local
func xaAirRtW1dBytesPart08a() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_err",
			[]any{[]any{alSym("sb"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_err_expects_val",
				[]any{alSym("data"), "rt_d_ef_strbuf"},
				[]any{alSym("val->i64"), alSym("sb")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_strbuf_new",
			[]any{[]any{alSym("cap"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("cap")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("w"), 3}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 0},
						[]any{alSym("u>"), alSym("n"), 268435456},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("size"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("<"), alSym("n"), 32}, 32, alSym("n")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("size"), 6}},
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_strbuf_alloc", alSym("size"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_strbuf_len",
			[]any{[]any{alSym("sb"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_strbuf_err", alSym("sb")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
							248,
						},
						208,
					},
					[]any{alSym("tailcall"), "rt_w1d_strbuf_err", alSym("sb")},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("fix-word"),
						[]any{
							alSym("shl"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 3},
							3,
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_writable",
			[]any{[]any{alSym("sb"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("sb")}, 5}},
					[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
					[]any{alSym("ab"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("u>="), alSym("obj"), alSym("ns")},
						[]any{alSym("u>="), alSym("obj"), alSym("ab")},
						[]any{alSym("u<"), alSym("obj"), alSym("ne")},
					},
					[]any{alSym("ret"), 1},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("mode"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("and"), []any{alSym("!="), alSym("mode"), 0}, []any{alSym("!="), alSym("mode"), 3}},
							[]any{alSym("u<"), alSym("obj"), []any{alSym("tc-load"), alSym("old-start")}},
							[]any{alSym("u>="), alSym("obj"), []any{alSym("tc-load"), alSym("old-bump")}},
						},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("ab"), 0},
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
						},
						[]any{alSym("ret"), 1},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("obj")}},
							[]any{
								alSym("totb"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("load"), alSym("i64"), alSym("p"), 0}, 8},
							},
							[]any{alSym("cap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 16}},
							[]any{alSym("ep"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-epoch")}},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("ep"), 0},
									[]any{alSym("u>="), alSym("totb"), []any{alSym("+"), alSym("cap"), 33}},
									[]any{
										alSym("=="),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), []any{alSym("-"), alSym("totb"), 8}}},
											0,
										},
										alSym("ep"),
									},
								},
								1,
								0,
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_room",
			[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("extra"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}},
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("w")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("p"), -5}, 248},
						208,
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 3}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("u>"),
								[]any{alSym("+"), alSym("n"), alSym("extra")},
								[]any{alSym("load"), alSym("i64"), alSym("p"), 11},
							},
							[]any{alSym("=="), []any{alSym("call"), "rt_w1d_strbuf_writable", alSym("sb")}, 0},
						},
						[]any{alSym("ret"), -1},
					},
					[]any{alSym("ret"), alSym("n")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_reserve",
			[]any{
				[]any{alSym("sb"), alSym("val")},
				[]any{alSym("extra"), alSym("i64")},
				[]any{alSym("unique"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}}},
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
							208,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call"), "rt_w1d_strbuf_err", alSym("sb")},
						[]any{alSym("ret"), []any{nil}, 0},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("sb")}}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 3}},
					[]any{alSym("cap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 11}},
					[]any{alSym("need"), alSym("i64"), []any{alSym("+"), alSym("n"), alSym("extra")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("need"), 268435456},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_prim_oob"},
						[]any{alSym("ret"), []any{nil}, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), 1, []any{alSym("shr"), alSym("extra"), 6}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("extra"), 0},
					[]any{alSym("ret"), alSym("sb"), alSym("n")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("unique"), 0},
						[]any{alSym("<="), alSym("need"), alSym("cap")},
						[]any{alSym("!="), []any{alSym("call"), "rt_w1d_strbuf_writable", alSym("sb")}, 0},
					},
					[]any{alSym("ret"), alSym("sb"), alSym("n")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("next"), alSym("i64"), alSym("cap")}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("next"), alSym("need")},
						[]any{
							alSym("set!"),
							alSym("next"),
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("next"), 134217728},
								268435456,
								[]any{alSym("shl"), alSym("next"), 1},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("+"), alSym("next"), alSym("n")}, 6}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{alSym("call"), "rt_w1d_strbuf_alloc", alSym("next"), alSym("n")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("n"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("dst"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 19}},
									},
									[]any{
										alSym("src"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("sb")}, 19}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("n"), 2048},
									[]any{alSym("memcpy"), alSym("dst"), alSym("src"), alSym("n")},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("n"), 32},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("off"), alSym("i64"), 0},
												[]any{alSym("lim"), alSym("i64"), []any{alSym("-"), alSym("n"), 32}},
											},
											[]any{
												alSym("while"),
												[]any{alSym("u<"), alSym("off"), alSym("lim")},
												[]any{
													alSym("vstore"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("dst"),
													alSym("off"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("src"), alSym("off")},
												},
												[]any{
													alSym("vstore"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("dst"),
													[]any{alSym("+"), alSym("off"), 16},
													[]any{
														alSym("vload"),
														[]any{alSym("vec"), alSym("i8"), 16},
														alSym("src"),
														[]any{alSym("+"), alSym("off"), 16},
													},
												},
												[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), 32}},
											},
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("dst"),
												alSym("lim"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("src"), alSym("lim")},
											},
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("dst"),
												[]any{alSym("-"), alSym("n"), 16},
												[]any{
													alSym("vload"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("src"),
													[]any{alSym("-"), alSym("n"), 16},
												},
											},
										},
										alSym("__cpy16_n__"),
									},
								},
							},
						},
						[]any{alSym("ret"), alSym("out"), alSym("n")},
					},
				},
			},
		},
	}
}

// Part 8b of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
// `rt_w1d_strbuf_push_byte` .. `rt_w1d_strbuf_copy_commit` (4 routines).
// local
func xaAirRtW1dBytesPart08b() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_push_byte",
			[]any{
				[]any{alSym("sb"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("unique"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 0},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("out"), alSym("val")}, []any{alSym("n"), alSym("i64")}},
					[]any{alSym("call"), "rt_w1d_strbuf_reserve", alSym("sb"), 1, alSym("unique")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("p"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("out")}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("p"),
							[]any{alSym("+"), alSym("n"), 19},
							[]any{alSym("trunc"), alSym("i8"), []any{alSym("sar"), alSym("w"), 3}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("p"), 3, []any{alSym("+"), alSym("n"), 1}},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_strbuf_push_byte",
			[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_w1d_strbuf_push_byte", alSym("sb"), alSym("b"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_strbuf_push_byte",
			[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 0},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}},
						[]any{alSym("mode"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 5},
							[]any{alSym("=="), alSym("mode"), 2},
						},
						[]any{alSym("tailcall"), "rt_w1d_strbuf_push_byte", alSym("sb"), alSym("b"), 1},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ws")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("p"), -5}, 248},
								208,
							},
							[]any{alSym("tailcall"), "rt_w1d_strbuf_push_byte", alSym("sb"), alSym("b"), 1},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 3}},
								[]any{alSym("cap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 11}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("n"), alSym("cap")},
								[]any{alSym("tailcall"), "rt_w1d_strbuf_push_byte", alSym("sb"), alSym("b"), 1},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("ws"), 5}},
									[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
									[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
									[]any{alSym("ab"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("and"),
											[]any{alSym("u>="), alSym("obj"), alSym("ns")},
											[]any{alSym("u>="), alSym("obj"), alSym("ab")},
											[]any{alSym("u<"), alSym("obj"), alSym("ne")},
										},
										[]any{
											alSym("and"),
											[]any{alSym("=="), alSym("ab"), 0},
											[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
											[]any{alSym("or"), []any{alSym("=="), alSym("mode"), 0}, []any{alSym("=="), alSym("mode"), 3}},
											[]any{alSym("u>="), alSym("obj"), []any{alSym("tc-load"), alSym("old-start")}},
											[]any{alSym("u<"), alSym("obj"), []any{alSym("tc-load"), alSym("old-bump")}},
										},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i8"),
											alSym("p"),
											[]any{alSym("+"), alSym("n"), 19},
											[]any{alSym("trunc"), alSym("i8"), []any{alSym("sar"), alSym("wb"), 3}},
										},
										[]any{alSym("store"), alSym("i64"), alSym("p"), 3, []any{alSym("+"), alSym("n"), 1}},
										[]any{alSym("ret"), alSym("sb")},
									},
								},
							},
							[]any{alSym("tailcall"), "rt_w1d_strbuf_push_byte", alSym("sb"), alSym("b"), 1},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_copy_commit",
			[]any{
				[]any{alSym("out"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("lo"), alSym("i64")},
				[]any{alSym("count"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("count"), 0}, []any{alSym("ret"), alSym("out")}},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("count"), 32},
				[]any{
					alSym("tailcall"),
					"rt_w1d_strbuf_copy_long",
					alSym("out"),
					[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("s")}, 14}, alSym("lo")},
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, []any{alSym("+"), alSym("n"), 19}},
					alSym("count"),
					[]any{alSym("+"), alSym("n"), alSym("count")},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("out")}},
					},
					[]any{
						alSym("src"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("s")}, 14}, alSym("lo")},
						},
					},
					[]any{
						alSym("dst"),
						alSym("ptr"),
						[]any{alSym("ptr+"), alSym("p"), []any{alSym("+"), alSym("n"), 19}},
					},
				},
				alSym("__cpy16_cnt__"),
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("p"),
					3,
					[]any{alSym("+"), alSym("n"), alSym("count")},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
	}
}

// Part 9 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
// `rt_w1d_strbuf_copy_span` .. `rt_fbip_strbuf_push_slice` (7 routines), verbatim in template order.
// local
func xaAirRtW1dBytesPart09() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_copy_span",
			[]any{
				[]any{alSym("sb"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("lo"), alSym("i64")},
				[]any{alSym("count"), alSym("i64")},
				[]any{alSym("unique"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("unique"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1d_strbuf_room", alSym("sb"), alSym("count")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("n"), 0},
						[]any{
							alSym("tailcall"),
							"rt_w1d_strbuf_copy_commit",
							alSym("sb"),
							alSym("s"),
							alSym("lo"),
							alSym("count"),
							alSym("n"),
						},
					},
				},
			},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("out"), alSym("val")}, []any{alSym("n"), alSym("i64")}},
				[]any{alSym("call"), "rt_w1d_strbuf_reserve", alSym("sb"), alSym("count"), alSym("unique")},
				[]any{
					alSym("tailcall"),
					"rt_w1d_strbuf_copy_commit",
					alSym("out"),
					alSym("s"),
					alSym("lo"),
					alSym("count"),
					alSym("n"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_push_str",
			[]any{
				[]any{alSym("sb"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("unique"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 2},
					[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_strbuf_copy_span",
					alSym("sb"),
					alSym("s"),
					0,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 6},
					alSym("unique"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_strbuf_push_str",
			[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_w1d_strbuf_push_str", alSym("sb"), alSym("s"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_strbuf_push_str",
			[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
					[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("count"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
						},
						[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 5},
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_strbuf_copy_span",
							alSym("sb"),
							alSym("s"),
							0,
							alSym("count"),
							1,
						},
					},
					alSym("__fbip_body0__"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_push_slice",
			[]any{
				[]any{alSym("sb"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
				[]any{alSym("end"), alSym("val")},
				[]any{alSym("unique"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("a"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
					[]any{alSym("b"), alSym("i64"), []any{alSym("val->i64"), alSym("end")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 2},
					[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("a"), alSym("b")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("lo"), alSym("i64"), []any{alSym("sar"), alSym("a"), 3}},
						[]any{alSym("hi"), alSym("i64"), []any{alSym("sar"), alSym("b"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("lo"), alSym("hi")},
							[]any{
								alSym("u>"),
								alSym("hi"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 6},
							},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_strbuf_copy_span",
						alSym("sb"),
						alSym("s"),
						alSym("lo"),
						[]any{alSym("-"), alSym("hi"), alSym("lo")},
						alSym("unique"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_strbuf_push_slice",
			[]any{
				[]any{alSym("sb"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
				[]any{alSym("end"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_strbuf_push_slice",
				alSym("sb"),
				alSym("s"),
				alSym("start"),
				alSym("end"),
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_strbuf_push_slice",
			[]any{
				[]any{alSym("sb"), alSym("val")},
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
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("a"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
					[]any{alSym("b"), alSym("i64"), []any{alSym("val->i64"), alSym("end")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
					[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("a"), alSym("b")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("lo"), alSym("i64"), []any{alSym("sar"), alSym("a"), 3}},
						[]any{alSym("hi"), alSym("i64"), []any{alSym("sar"), alSym("b"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("lo"), alSym("hi")},
							[]any{
								alSym("u>"),
								alSym("hi"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
							},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("count"), alSym("i64"), []any{alSym("-"), alSym("hi"), alSym("lo")}},
							[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 5},
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_strbuf_copy_span",
								alSym("sb"),
								alSym("s"),
								alSym("lo"),
								alSym("count"),
								1,
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("wb")}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("p"), -5}, 248},
									208,
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_strbuf_copy_span",
									alSym("sb"),
									alSym("s"),
									alSym("lo"),
									alSym("count"),
									1,
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("count"), 0}, []any{alSym("ret"), alSym("sb")}},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("wb"), 5}},
									[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u<"), alSym("obj"), []any{alSym("tc-load"), alSym("arena-base")}},
										[]any{
											alSym("u>="),
											[]any{alSym("-"), alSym("obj"), alSym("ns")},
											[]any{alSym("-"), []any{alSym("tc-load"), alSym("nursery-end")}, alSym("ns")},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("not"),
											[]any{
												alSym("and"),
												[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-base")}, 0},
												[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
												[]any{
													alSym("or"),
													[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
													[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 3},
												},
												[]any{alSym("u>="), alSym("obj"), []any{alSym("tc-load"), alSym("old-start")}},
												[]any{alSym("u<"), alSym("obj"), []any{alSym("tc-load"), alSym("old-bump")}},
											},
										},
										[]any{
											alSym("tailcall"),
											"rt_w1d_strbuf_copy_span",
											alSym("sb"),
											alSym("s"),
											alSym("lo"),
											alSym("count"),
											1,
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 3}},
									[]any{alSym("cap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 11}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), []any{alSym("+"), alSym("n"), alSym("count")}, alSym("cap")},
									[]any{
										alSym("tailcall"),
										"rt_w1d_strbuf_copy_span",
										alSym("sb"),
										alSym("s"),
										alSym("lo"),
										alSym("count"),
										1,
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("count"), 32},
									[]any{
										alSym("tailcall"),
										"rt_w1d_strbuf_copy_long",
										alSym("sb"),
										[]any{alSym("+"), []any{alSym("+"), alSym("ws"), 14}, alSym("lo")},
										[]any{alSym("+"), alSym("wb"), []any{alSym("+"), alSym("n"), 19}},
										alSym("count"),
										[]any{alSym("+"), alSym("n"), alSym("count")},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("src"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("ws"), 14}, alSym("lo")}},
										},
										[]any{
											alSym("dst"),
											alSym("ptr"),
											[]any{alSym("ptr+"), alSym("p"), []any{alSym("+"), alSym("n"), 19}},
										},
									},
									alSym("__cpy16_cnt__"),
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("p"),
										3,
										[]any{alSym("+"), alSym("n"), alSym("count")},
									},
									[]any{alSym("ret"), alSym("sb")},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Part 10 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
// `rt_w1d_strbuf_push_i64` .. `rt_b_strbuf_to_str` (4 routines), verbatim in template order.
// local
func xaAirRtW1dBytesPart10() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_push_i64",
			[]any{
				[]any{alSym("sb"), alSym("val")},
				[]any{alSym("value"), alSym("val")},
				[]any{alSym("unique"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("x"), alSym("i64"), []any{alSym("call"), "rt_w1d_val_to_i64", alSym("value")}},
					[]any{alSym("neg"), alSym("i64"), []any{alSym("if"), []any{alSym("<"), alSym("x"), 0}, 1, 0}},
					[]any{
						alSym("m"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("x"), 0},
							[]any{alSym("-"), 0, alSym("x")},
							alSym("x"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("m"), 100000000},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("d"), alSym("i64"), xaAirRtW1nDlen8(alSym("m"))},
							[]any{alSym("count"), alSym("i64"), []any{alSym("+"), alSym("d"), alSym("neg")}},
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("out"), alSym("val")}, []any{alSym("n"), alSym("i64")}},
							[]any{alSym("call"), "rt_w1d_strbuf_reserve", alSym("sb"), alSym("count"), alSym("unique")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("p"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("out")}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("neg"), 0},
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("p"),
										[]any{alSym("+"), alSym("n"), 19},
										[]any{alSym("trunc"), alSym("i8"), 45},
									},
								},
								xaAirRtW1nPutD8(
									[]any{
										alSym("ptr+"),
										alSym("p"),
										[]any{alSym("+"), []any{alSym("+"), alSym("n"), 19}, alSym("neg")},
									},
									alSym("m"),
									alSym("d"),
								),
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("p"),
									3,
									[]any{alSym("+"), alSym("n"), alSym("count")},
								},
								[]any{alSym("ret"), alSym("out")},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("m"), 10000000000000000},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("hi"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("umulh"), alSym("m"), -6067343680855748867}, 26},
								},
								[]any{
									alSym("lo"),
									alSym("i64"),
									[]any{alSym("-"), alSym("m"), []any{alSym("*"), alSym("hi"), 100000000}},
								},
								[]any{alSym("hd"), alSym("i64"), xaAirRtW1nDlen8(alSym("hi"))},
								[]any{
									alSym("count"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), alSym("hd"), 8}, alSym("neg")},
								},
							},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("out"), alSym("val")}, []any{alSym("n"), alSym("i64")}},
								[]any{alSym("call"), "rt_w1d_strbuf_reserve", alSym("sb"), alSym("count"), alSym("unique")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("p"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("out")}},
										},
										[]any{
											alSym("dp"),
											alSym("ptr"),
											[]any{
												alSym("ptr+"),
												[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("out")}},
												[]any{alSym("+"), []any{alSym("+"), alSym("n"), 19}, alSym("neg")},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("neg"), 0},
										[]any{
											alSym("store"),
											alSym("i8"),
											alSym("p"),
											[]any{alSym("+"), alSym("n"), 19},
											[]any{alSym("trunc"), alSym("i8"), 45},
										},
									},
									xaAirRtW1nPutD8(alSym("dp"), alSym("hi"), alSym("hd")),
									[]any{
										alSym("let*"),
										xaAirRtW1nSwar8Binds(alSym("lo"), alSym("dw_lo")),
										[]any{alSym("store"), alSym("i64"), alSym("dp"), alSym("hd"), alSym("dw_lo")},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("p"),
										3,
										[]any{alSym("+"), alSym("n"), alSym("count")},
									},
									[]any{alSym("ret"), alSym("out")},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("q1"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("umulh"), alSym("m"), -6067343680855748867}, 26},
								},
								[]any{
									alSym("lo"),
									alSym("i64"),
									[]any{alSym("-"), alSym("m"), []any{alSym("*"), alSym("q1"), 100000000}},
								},
								[]any{
									alSym("top"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("umulh"), alSym("q1"), -6067343680855748867}, 26},
								},
								[]any{
									alSym("mid"),
									alSym("i64"),
									[]any{alSym("-"), alSym("q1"), []any{alSym("*"), alSym("top"), 100000000}},
								},
								[]any{
									alSym("td"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("top"), 100},
										[]any{alSym("if"), []any{alSym("u<"), alSym("top"), 10}, 1, 2},
										[]any{alSym("if"), []any{alSym("u<"), alSym("top"), 1000}, 3, 4},
									},
								},
								[]any{
									alSym("count"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), alSym("td"), 16}, alSym("neg")},
								},
							},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("out"), alSym("val")}, []any{alSym("n"), alSym("i64")}},
								[]any{alSym("call"), "rt_w1d_strbuf_reserve", alSym("sb"), alSym("count"), alSym("unique")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("p"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("out")}},
										},
										[]any{
											alSym("dp"),
											alSym("ptr"),
											[]any{
												alSym("ptr+"),
												[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("out")}},
												[]any{alSym("+"), []any{alSym("+"), alSym("n"), 19}, alSym("neg")},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("neg"), 0},
										[]any{
											alSym("store"),
											alSym("i8"),
											alSym("p"),
											[]any{alSym("+"), alSym("n"), 19},
											[]any{alSym("trunc"), alSym("i8"), 45},
										},
									},
									xaAirRtW1nPutD8(alSym("dp"), alSym("top"), alSym("td")),
									[]any{
										alSym("let*"),
										xaAirRtW1nSwar8Binds(alSym("mid"), alSym("dw_mid")),
										[]any{alSym("store"), alSym("i64"), alSym("dp"), alSym("td"), alSym("dw_mid")},
									},
									[]any{
										alSym("let*"),
										xaAirRtW1nSwar8Binds(alSym("lo"), alSym("dw_lo")),
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("dp"),
											[]any{alSym("+"), alSym("td"), 8},
											alSym("dw_lo"),
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("p"),
										3,
										[]any{alSym("+"), alSym("n"), alSym("count")},
									},
									[]any{alSym("ret"), alSym("out")},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_strbuf_push_i64",
			[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_w1d_strbuf_push_i64", alSym("sb"), alSym("x"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_strbuf_push_i64",
			[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("wx"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}},
					[]any{alSym("mode"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wx"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 5},
						[]any{alSym("=="), alSym("mode"), 2},
					},
					[]any{alSym("tailcall"), "rt_w1d_strbuf_push_i64", alSym("sb"), alSym("x"), 1},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("wb")}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("p"), -5}, 248},
							208,
						},
						[]any{alSym("tailcall"), "rt_w1d_strbuf_push_i64", alSym("sb"), alSym("x"), 1},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("wb"), 5}},
							[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
							[]any{alSym("ab"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("not"),
								[]any{
									alSym("or"),
									[]any{
										alSym("and"),
										[]any{alSym("u>="), alSym("obj"), alSym("ns")},
										[]any{alSym("u>="), alSym("obj"), alSym("ab")},
										[]any{alSym("u<"), alSym("obj"), alSym("ne")},
									},
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("ab"), 0},
										[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
										[]any{alSym("or"), []any{alSym("=="), alSym("mode"), 0}, []any{alSym("=="), alSym("mode"), 3}},
										[]any{alSym("u>="), alSym("obj"), []any{alSym("tc-load"), alSym("old-start")}},
										[]any{alSym("u<"), alSym("obj"), []any{alSym("tc-load"), alSym("old-bump")}},
									},
								},
							},
							[]any{alSym("tailcall"), "rt_w1d_strbuf_push_i64", alSym("sb"), alSym("x"), 1},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("v"), alSym("i64"), []any{alSym("sar"), alSym("wx"), 3}},
							[]any{alSym("neg"), alSym("i64"), []any{alSym("if"), []any{alSym("<"), alSym("v"), 0}, 1, 0}},
							[]any{
								alSym("m"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("v"), 0},
									[]any{alSym("-"), 0, alSym("v")},
									alSym("v"),
								},
							},
							[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 3}},
							[]any{alSym("cap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 11}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("m"), 100000000},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("d"), alSym("i64"), xaAirRtW1nDlen8(alSym("m"))},
									[]any{alSym("count"), alSym("i64"), []any{alSym("+"), alSym("d"), alSym("neg")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), []any{alSym("+"), alSym("n"), alSym("count")}, alSym("cap")},
									[]any{alSym("tailcall"), "rt_w1d_strbuf_push_i64", alSym("sb"), alSym("x"), 1},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("neg"), 0},
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("p"),
										[]any{alSym("+"), alSym("n"), 19},
										[]any{alSym("trunc"), alSym("i8"), 45},
									},
								},
								xaAirRtW1nPutD8(
									[]any{
										alSym("ptr+"),
										alSym("p"),
										[]any{alSym("+"), []any{alSym("+"), alSym("n"), 19}, alSym("neg")},
									},
									alSym("m"),
									alSym("d"),
								),
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("p"),
									3,
									[]any{alSym("+"), alSym("n"), alSym("count")},
								},
								[]any{alSym("ret"), alSym("sb")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("m"), 10000000000000000},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("hi"),
											alSym("i64"),
											[]any{alSym("shr"), []any{alSym("umulh"), alSym("m"), -6067343680855748867}, 26},
										},
										[]any{
											alSym("lo"),
											alSym("i64"),
											[]any{alSym("-"), alSym("m"), []any{alSym("*"), alSym("hi"), 100000000}},
										},
										[]any{alSym("hd"), alSym("i64"), xaAirRtW1nDlen8(alSym("hi"))},
										[]any{
											alSym("count"),
											alSym("i64"),
											[]any{alSym("+"), []any{alSym("+"), alSym("hd"), 8}, alSym("neg")},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>"), []any{alSym("+"), alSym("n"), alSym("count")}, alSym("cap")},
										[]any{alSym("tailcall"), "rt_w1d_strbuf_push_i64", alSym("sb"), alSym("x"), 1},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("dp"),
												alSym("ptr"),
												[]any{
													alSym("ptr+"),
													alSym("p"),
													[]any{alSym("+"), []any{alSym("+"), alSym("n"), 19}, alSym("neg")},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("neg"), 0},
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("p"),
												[]any{alSym("+"), alSym("n"), 19},
												[]any{alSym("trunc"), alSym("i8"), 45},
											},
										},
										xaAirRtW1nPutD8(alSym("dp"), alSym("hi"), alSym("hd")),
										[]any{
											alSym("let*"),
											xaAirRtW1nSwar8Binds(alSym("lo"), alSym("dw_lo")),
											[]any{alSym("store"), alSym("i64"), alSym("dp"), alSym("hd"), alSym("dw_lo")},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("p"),
											3,
											[]any{alSym("+"), alSym("n"), alSym("count")},
										},
										[]any{alSym("ret"), alSym("sb")},
									},
								},
								[]any{alSym("tailcall"), "rt_w1d_strbuf_push_i64", alSym("sb"), alSym("x"), 1},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_strbuf_to_str",
			[]any{[]any{alSym("sb"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_strbuf_err", alSym("sb")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
							248,
						},
						208,
					},
					[]any{alSym("tailcall"), "rt_w1d_strbuf_err", alSym("sb")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("tailcall"), "rt_w1d_strbuf_to_str_slow", alSym("sb"), alSym("n")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("n"), 0},
						[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
							[]any{alSym("totb"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("n"), 24}, -8}},
							[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("n"), 65536},
								[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
							},
							[]any{alSym("tailcall"), "rt_w1d_strbuf_to_str_slow", alSym("sb"), alSym("n")},
						},
						[]any{alSym("hp-set"), alSym("nxt")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nxt")}, -8, 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("cur")},
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 16},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8, alSym("n")},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("n"), 32},
							[]any{
								alSym("tailcall"),
								"rt_w1d_str_fill_long",
								alSym("cur"),
								[]any{alSym("+"), alSym("w"), 19},
								alSym("n"),
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("dst"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}}},
								[]any{alSym("src"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), 19}}},
							},
							alSym("__cpy16_n__"),
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
					},
				},
			},
		},
	}
}

// Part 11 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
// `rt_b_strbuf_clear` .. `rt_w1d_bytes_find_byte_full` (3 routines), verbatim in template order.
// local
func xaAirRtW1dBytesPart11() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_strbuf_clear",
			[]any{[]any{alSym("sb"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_strbuf_err", alSym("sb")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
							248,
						},
						208,
					},
					[]any{alSym("tailcall"), "rt_w1d_strbuf_err", alSym("sb")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cap"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 11},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("cap"), 6}},
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_strbuf_alloc", alSym("cap"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_strbuf_clear",
			[]any{[]any{alSym("sb"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_strbuf_err", alSym("sb")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("w")}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("p"), -5}, 248},
							208,
						},
						[]any{alSym("tailcall"), "rt_w1d_strbuf_err", alSym("sb")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}},
							[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
							[]any{alSym("ab"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
							[]any{alSym("mode"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("and"),
									[]any{alSym("u>="), alSym("obj"), alSym("ab")},
									[]any{
										alSym("u<"),
										[]any{alSym("-"), alSym("obj"), alSym("ns")},
										[]any{alSym("-"), alSym("ne"), alSym("ns")},
									},
								},
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("ab"), 0},
									[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
									[]any{alSym("or"), []any{alSym("=="), alSym("mode"), 0}, []any{alSym("=="), alSym("mode"), 3}},
									[]any{alSym("u>="), alSym("obj"), []any{alSym("tc-load"), alSym("old-start")}},
									[]any{alSym("u<"), alSym("obj"), []any{alSym("tc-load"), alSym("old-bump")}},
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("i64"), alSym("p"), 3, 0},
								[]any{alSym("ret"), alSym("sb")},
							},
						},
						[]any{alSym("tailcall"), "rt_w1d_strbuf_clear_slow", alSym("sb")},
					},
				},
			},
		},
	}
}

// Part 12 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
// `rt_w1d_bytes_find_byte_full`, `rt_w1d_bytes_skip_ws_full`, `rt_w1d_bytes_scan_atom_full` (3 routines).
// local
func xaAirRtW1dBytesPart12() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_bytes_find_byte_full",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
				[]any{alSym("byte_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("wstart"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("byte_v")}},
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
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wstart"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 0},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("pos"), alSym("i64"), []any{alSym("sar"), alSym("wstart"), 3}},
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
							alSym("target"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("sar"), alSym("wb"), 3}, 255},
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
						alSym("let"),
						[]any{
							[]any{
								alSym("sp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("-"), alSym("ws"), 2}, 16}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("let*"),
								[]any{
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
									[]any{alSym("start_pos"), alSym("i64"), alSym("pos")},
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
											[]any{alSym("+"), alSym("start_pos"), []any{alSym("shl"), alSym("f"), 6}},
											alSym("slen"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("lim"),
										[]any{alSym("+"), alSym("start_pos"), []any{alSym("shl"), alSym("f"), 6}},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("pos"), alSym("lim")},
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
											alSym("target"),
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("call-void"),
												"rt_w1d_sb_charge",
												[]any{
													alSym("+"),
													1,
													[]any{alSym("shr"), []any{alSym("-"), alSym("pos"), alSym("start_pos")}, 6},
												},
											},
											[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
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
										[]any{
											alSym("+"),
											1,
											[]any{alSym("shr"), []any{alSym("-"), alSym("slen"), alSym("start_pos")}, 6},
										},
									},
								},
								[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
							},
						},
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
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("pos"), alSym("slen")},
							[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
						},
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
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("pos"), []any{alSym("-"), alSym("slen"), 16}},
							[]any{
								alSym("tailcall"),
								"rt_w1d_find_byte_words",
								alSym("sp"),
								alSym("pos"),
								alSym("slen"),
								alSym("target"),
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
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_bytes_skip_ws_full",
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
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 2}},
								8,
							},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("pos"), 0}, []any{alSym("set!"), alSym("pos"), 0}},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("pos"), alSym("slen")},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("slen"), 3}}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("-"), alSym("ws"), 2}, 16}},
							},
							[]any{
								alSym("lut"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lut_ws"}}},
							},
							[]any{alSym("lim8"), alSym("i64"), []any{alSym("-"), alSym("slen"), 7}},
							[]any{alSym("lim4"), alSym("i64"), []any{alSym("-"), alSym("slen"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("let*"),
								[]any{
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
									[]any{alSym("start_pos"), alSym("i64"), alSym("pos")},
									[]any{alSym("lim"), alSym("i64"), alSym("slen")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<="), alSym("f"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
										[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("slen"), 3}}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("<="), alSym("f"), 1048576},
										[]any{
											alSym("<"),
											[]any{alSym("+"), alSym("start_pos"), []any{alSym("shl"), alSym("f"), 6}},
											alSym("slen"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("lim"),
										[]any{alSym("+"), alSym("start_pos"), []any{alSym("shl"), alSym("f"), 6}},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("pos"), alSym("lim")},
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
												alSym("=="),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("lut"), alSym("c")}},
												0,
											},
											[]any{
												alSym("progn"),
												[]any{
													alSym("call-void"),
													"rt_w1d_sb_charge",
													[]any{
														alSym("+"),
														1,
														[]any{alSym("shr"), []any{alSym("-"), alSym("pos"), alSym("start_pos")}, 6},
													},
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
										[]any{
											alSym("+"),
											1,
											[]any{alSym("shr"), []any{alSym("-"), alSym("slen"), alSym("start_pos")}, 6},
										},
									},
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("slen"), 3}}},
							},
						},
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
										alSym("lut"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
									},
								},
								0,
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
						},
						[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("<"), alSym("pos"), alSym("lim8")},
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), []any{alSym("-"), alSym("ws"), 2}, []any{alSym("+"), 16, alSym("pos")}},
										},
										0,
									},
									2314885530818453536,
								},
							},
							[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 8}},
						},
						alSym("__lut4_eq__"),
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
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("lut"), alSym("c")}},
										0,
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
			"rt_w1d_bytes_scan_atom_full",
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
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 2}},
								8,
							},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("pos"), 0}, []any{alSym("set!"), alSym("pos"), 0}},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("pos"), alSym("slen")},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("slen"), 3}}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("-"), alSym("ws"), 2}, 16}},
							},
							[]any{
								alSym("lut"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lut_delim"}}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("let*"),
								[]any{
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
									[]any{alSym("start_pos"), alSym("i64"), alSym("pos")},
									[]any{alSym("lim"), alSym("i64"), alSym("slen")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<="), alSym("f"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
										[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("slen"), 3}}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("<="), alSym("f"), 1048576},
										[]any{
											alSym("<"),
											[]any{alSym("+"), alSym("start_pos"), []any{alSym("shl"), alSym("f"), 6}},
											alSym("slen"),
										},
									},
									[]any{
										alSym("set!"),
										alSym("lim"),
										[]any{alSym("+"), alSym("start_pos"), []any{alSym("shl"), alSym("f"), 6}},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("pos"), alSym("lim")},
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
												alSym("!="),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("lut"), alSym("c")}},
												0,
											},
											[]any{
												alSym("progn"),
												[]any{
													alSym("call-void"),
													"rt_w1d_sb_charge",
													[]any{
														alSym("+"),
														1,
														[]any{alSym("shr"), []any{alSym("-"), alSym("pos"), alSym("start_pos")}, 6},
													},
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
										[]any{
											alSym("+"),
											1,
											[]any{alSym("shr"), []any{alSym("-"), alSym("slen"), alSym("start_pos")}, 6},
										},
									},
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("slen"), 3}}},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("lim4"), alSym("i64"), []any{alSym("-"), alSym("slen"), 3}}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("pos"), alSym("lim4")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("c0"),
											alSym("i64"),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("lut"), alSym("c0")}},
											0,
										},
										[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("c1"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), alSym("sp"), []any{alSym("+"), alSym("pos"), 1}},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("lut"), alSym("c1")}},
											0,
										},
										[]any{
											alSym("ret"),
											[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("pos"), 1}, 3}},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("c2"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), alSym("sp"), []any{alSym("+"), alSym("pos"), 2}},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("lut"), alSym("c2")}},
											0,
										},
										[]any{
											alSym("ret"),
											[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("pos"), 2}, 3}},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("c3"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), alSym("sp"), []any{alSym("+"), alSym("pos"), 3}},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("lut"), alSym("c3")}},
											0,
										},
										[]any{
											alSym("ret"),
											[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("pos"), 3}, 3}},
										},
									},
								},
								[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 4}},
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
											alSym("!="),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("lut"), alSym("c")}},
											0,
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
		},
	}
}

// Part 13 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
// `rt_b_bytes_write_file`, verbatim in template order.
// local
func xaAirRtW1dBytesPart13() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_bytes_write_file",
			[]any{
				[]any{alSym("data_v"), alSym("val")},
				[]any{alSym("path"), alSym("val")},
				[]any{alSym("mode"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_sb_chk_cap", 4},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}}},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("path")}},
						[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("data_v")}},
						[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("mode")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 2},
							[]any{alSym("!="), []any{alSym("and"), alSym("wd"), 7}, 2},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_err_not_str"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 0},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("plen"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 2}},
									8,
								},
							},
							[]any{alSym("pbuf"), alSym("i64"), []any{alSym("+"), []any{alSym("-"), alSym("wp"), 2}, 16}},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("plen")},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pbuf")}, alSym("i")},
									},
									0,
								},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_nul"}, []any{alSym("ret"), []any{nil}}},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("m"), alSym("i64"), []any{alSym("and"), []any{alSym("sar"), alSym("wm"), 3}, 4095}},
								[]any{
									alSym("oflags"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("=="), alSym("sb"), 2}, 526913, 524865},
								},
								[]any{
									alSym("fd"),
									alSym("i64"),
									[]any{alSym("sys"), alSym("openat"), -100, alSym("pbuf"), alSym("oflags"), alSym("m")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("fd"), 0},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_io"}, []any{alSym("ret"), []any{nil}}},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
									0,
									[]any{alSym("+"), alSym("fd"), 1},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sb"), 2},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 48}},
											[]any{
												alSym("src"),
												alSym("i64"),
												[]any{alSym("call"), "rt_w1s_stat_fd", alSym("fd"), alSym("st")},
											},
											[]any{
												alSym("st_mode"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("<"), alSym("src"), 0},
													0,
													[]any{alSym("load"), alSym("i64"), alSym("st"), 0},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("<"), alSym("src"), 0},
												[]any{alSym("!="), []any{alSym("and"), alSym("st_mode"), 61440}, 32768},
											},
											[]any{
												alSym("progn"),
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
													0,
													0,
												},
												[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
												[]any{alSym("call-void"), "rt_err_io"},
												[]any{alSym("ret"), []any{nil}},
											},
										},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("dlen"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wd"), 2}},
												8,
											},
										},
										[]any{alSym("dbuf"), alSym("i64"), []any{alSym("+"), []any{alSym("-"), alSym("wd"), 2}, 16}},
										[]any{alSym("off"), alSym("i64"), 0},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("off"), alSym("dlen")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("rc"),
													alSym("i64"),
													[]any{
														alSym("sys"),
														alSym("write"),
														alSym("fd"),
														[]any{alSym("+"), alSym("dbuf"), alSym("off")},
														[]any{alSym("-"), alSym("dlen"), alSym("off")},
													},
												},
											},
											[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
											[]any{
												alSym("if"),
												[]any{alSym("<="), alSym("rc"), 0},
												[]any{
													alSym("progn"),
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
														0,
														0,
													},
													[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
													[]any{alSym("call-void"), "rt_err_io"},
													[]any{alSym("ret"), []any{nil}},
												},
											},
											[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
										},
									},
									[]any{alSym("sys-void"), alSym("fchmod"), alSym("fd"), alSym("m")},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 65520}},
										0,
										0,
									},
									[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
									[]any{alSym("ret"), []any{alSym("true")}},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Checked overlapping byte-buffer append. Geometric copies always use disjoint initialized ranges.
// local
func xaAirRtW1dBytesBackref() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_backref_commit",
			[]any{
				[]any{alSym("out"), alSym("val")},
				[]any{alSym("dist"), alSym("i64")},
				[]any{alSym("count"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("out")}},
					},
					[]any{
						alSym("dst"),
						alSym("ptr"),
						[]any{alSym("ptr+"), alSym("p"), []any{alSym("+"), alSym("n"), 19}},
					},
					[]any{
						alSym("src"),
						alSym("ptr"),
						[]any{alSym("ptr+"), alSym("dst"), []any{alSym("-"), 0, alSym("dist")}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("dist"), 1},
					[]any{
						alSym("memset"),
						alSym("dst"),
						[]any{alSym("load"), alSym("i8"), alSym("src"), 0},
						alSym("count"),
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("made"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("count"), alSym("dist")},
									alSym("count"),
									alSym("dist"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("made"), 16},
							[]any{alSym("memcpy"), alSym("dst"), alSym("src"), alSym("made")},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("made"), 8},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dst"),
										0,
										[]any{alSym("load"), alSym("i64"), alSym("src"), 0},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dst"),
										[]any{alSym("-"), alSym("made"), 8},
										[]any{alSym("load"), alSym("i64"), alSym("src"), []any{alSym("-"), alSym("made"), 8}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("made"), 4},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i32"),
											alSym("dst"),
											0,
											[]any{alSym("load"), alSym("i32"), alSym("src"), 0},
										},
										[]any{
											alSym("store"),
											alSym("i32"),
											alSym("dst"),
											[]any{alSym("-"), alSym("made"), 4},
											[]any{alSym("load"), alSym("i32"), alSym("src"), []any{alSym("-"), alSym("made"), 4}},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("made"), 2},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i16"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i16"), alSym("src"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("dst"),
												[]any{alSym("-"), alSym("made"), 1},
												[]any{alSym("load"), alSym("i8"), alSym("src"), []any{alSym("-"), alSym("made"), 1}},
											},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											alSym("dst"),
											0,
											[]any{alSym("load"), alSym("i8"), alSym("src"), 0},
										},
									},
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("made"), alSym("count")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("left"), alSym("i64"), []any{alSym("-"), alSym("count"), alSym("made")}},
									[]any{
										alSym("take"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("left"), alSym("made")},
											alSym("left"),
											alSym("made"),
										},
									},
								},
								[]any{
									alSym("memcpy"),
									[]any{alSym("ptr+"), alSym("dst"), alSym("made")},
									alSym("dst"),
									alSym("take"),
								},
								[]any{alSym("set!"), alSym("made"), []any{alSym("+"), alSym("made"), alSym("take")}},
							},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("p"),
					3,
					[]any{alSym("+"), alSym("n"), alSym("count")},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_push_backref",
			[]any{
				[]any{alSym("sb"), alSym("val")},
				[]any{alSym("distance"), alSym("val")},
				[]any{alSym("length"), alSym("val")},
				[]any{alSym("unique"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}},
					[]any{alSym("d"), alSym("i64"), []any{alSym("val->i64"), alSym("distance")}},
					[]any{alSym("k"), alSym("i64"), []any{alSym("val->i64"), alSym("length")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_strbuf_err", alSym("sb")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("w")}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("p"), -5}, 248},
							208,
						},
						[]any{alSym("tailcall"), "rt_w1d_strbuf_err", alSym("sb")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("dist"), alSym("i64"), []any{alSym("sar"), alSym("d"), 3}},
							[]any{alSym("count"), alSym("i64"), []any{alSym("sar"), alSym("k"), 3}},
							[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("d"), alSym("k")}, 7}, 0},
								[]any{alSym("<="), alSym("dist"), 0},
								[]any{alSym("u>"), alSym("dist"), alSym("n")},
								[]any{alSym("<"), alSym("count"), 0},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("count"), 0}, []any{alSym("ret"), alSym("sb")}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("unique"), 0},
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{
									alSym("u<="),
									[]any{alSym("+"), alSym("n"), alSym("count")},
									[]any{alSym("load"), alSym("i64"), alSym("p"), 11},
								},
								[]any{alSym("!="), []any{alSym("call"), "rt_w1d_strbuf_writable", alSym("sb")}, 0},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_strbuf_backref_commit",
								alSym("sb"),
								alSym("dist"),
								alSym("count"),
								alSym("n"),
							},
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("out"), alSym("val")}, []any{alSym("used"), alSym("i64")}},
							[]any{alSym("call"), "rt_w1d_strbuf_reserve", alSym("sb"), alSym("count"), alSym("unique")},
							[]any{
								alSym("tailcall"),
								"rt_w1d_strbuf_backref_commit",
								alSym("out"),
								alSym("dist"),
								alSym("count"),
								alSym("used"),
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_strbuf_push_backref",
			[]any{
				[]any{alSym("sb"), alSym("val")},
				[]any{alSym("distance"), alSym("val")},
				[]any{alSym("length"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_strbuf_push_backref",
				alSym("sb"),
				alSym("distance"),
				alSym("length"),
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_backref_short",
			[]any{
				[]any{alSym("p"), alSym("ptr")},
				[]any{alSym("dist"), alSym("i64")},
				[]any{alSym("count"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("dst"),
						alSym("ptr"),
						[]any{alSym("ptr+"), alSym("p"), []any{alSym("+"), alSym("n"), 19}},
					},
					[]any{
						alSym("src"),
						alSym("ptr"),
						[]any{alSym("ptr+"), alSym("dst"), []any{alSym("-"), 0, alSym("dist")}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym(">="), alSym("dist"), 8}, []any{alSym(">="), alSym("count"), 8}},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("dst"),
							0,
							[]any{alSym("load"), alSym("i64"), alSym("src"), 0},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("dst"),
							[]any{alSym("-"), alSym("count"), 8},
							[]any{alSym("load"), alSym("i64"), alSym("src"), []any{alSym("-"), alSym("count"), 8}},
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i32"),
							alSym("dst"),
							0,
							[]any{alSym("load"), alSym("i32"), alSym("src"), 0},
						},
						[]any{
							alSym("store"),
							alSym("i32"),
							alSym("dst"),
							[]any{alSym("-"), alSym("count"), 4},
							[]any{alSym("load"), alSym("i32"), alSym("src"), []any{alSym("-"), alSym("count"), 4}},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("p"),
					3,
					[]any{alSym("+"), alSym("n"), alSym("count")},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_backref_wide",
			[]any{
				[]any{alSym("p"), alSym("ptr")},
				[]any{alSym("dist"), alSym("i64")},
				[]any{alSym("count"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("dst"),
						alSym("ptr"),
						[]any{alSym("ptr+"), alSym("p"), []any{alSym("+"), alSym("n"), 19}},
					},
					[]any{
						alSym("src"),
						alSym("ptr"),
						[]any{alSym("ptr+"), alSym("dst"), []any{alSym("-"), 0, alSym("dist")}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("dst"),
					0,
					[]any{alSym("load"), alSym("i64"), alSym("src"), 0},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("dst"),
					8,
					[]any{alSym("load"), alSym("i64"), alSym("src"), 8},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("count"), 16},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("dst"),
							16,
							[]any{alSym("load"), alSym("i64"), alSym("src"), 16},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("dst"),
							24,
							[]any{alSym("load"), alSym("i64"), alSym("src"), 24},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("p"),
					3,
					[]any{alSym("+"), alSym("n"), alSym("count")},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_strbuf_push_backref",
			[]any{
				[]any{alSym("sb"), alSym("val")},
				[]any{alSym("distance"), alSym("val")},
				[]any{alSym("length"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}},
					[]any{alSym("d"), alSym("i64"), []any{alSym("val->i64"), alSym("distance")}},
					[]any{alSym("k"), alSym("i64"), []any{alSym("val->i64"), alSym("length")}},
					[]any{alSym("dist"), alSym("i64"), []any{alSym("sar"), alSym("d"), 3}},
					[]any{alSym("count"), alSym("i64"), []any{alSym("sar"), alSym("k"), 3}},
					[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("u<="), []any{alSym("-"), alSym("count"), 4}, 28},
						[]any{alSym(">="), alSym("dist"), 4},
						[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 5},
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("d"), alSym("k")}, 7}, 0},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("or"),
							[]any{
								alSym("and"),
								[]any{alSym("u>="), alSym("obj"), []any{alSym("tc-load"), alSym("nursery-start")}},
								[]any{alSym("u>="), alSym("obj"), []any{alSym("tc-load"), alSym("arena-base")}},
								[]any{alSym("u<"), alSym("obj"), []any{alSym("tc-load"), alSym("nursery-end")}},
							},
							[]any{
								alSym("and"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-base")}, 0},
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
								[]any{
									alSym("or"),
									[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
									[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 3},
								},
								[]any{alSym("u>="), alSym("obj"), []any{alSym("tc-load"), alSym("old-start")}},
								[]any{alSym("u<"), alSym("obj"), []any{alSym("tc-load"), alSym("old-bump")}},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("w")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("p"), -5}, 248},
								208,
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 3}},
									[]any{alSym("cap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 11}},
									[]any{
										alSym("wide"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym("<="), alSym("count"), 16}, 16, 32},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u<="), alSym("dist"), alSym("n")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym(">="), alSym("dist"), 16},
												[]any{alSym("u<="), []any{alSym("+"), alSym("n"), alSym("wide")}, alSym("cap")},
											},
											[]any{
												alSym("progn"),
												[]any{
													alSym("call-void"),
													"rt_w1d_strbuf_backref_wide",
													alSym("p"),
													alSym("dist"),
													alSym("count"),
													alSym("n"),
												},
												[]any{alSym("ret"), alSym("sb")},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("<="), alSym("count"), 16},
												[]any{alSym("or"), []any{alSym(">="), alSym("dist"), 8}, []any{alSym("<="), alSym("count"), 8}},
												[]any{alSym("u<="), []any{alSym("+"), alSym("n"), alSym("count")}, alSym("cap")},
											},
											[]any{
												alSym("progn"),
												[]any{
													alSym("call-void"),
													"rt_w1d_strbuf_backref_short",
													alSym("p"),
													alSym("dist"),
													alSym("count"),
													alSym("n"),
												},
												[]any{alSym("ret"), alSym("sb")},
											},
										},
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_strbuf_push_backref",
					alSym("sb"),
					alSym("distance"),
					alSym("length"),
					1,
				},
			},
		},
	}
}

// Slicing-by-8 Castagnoli CRC32C and bulk bytes <-> packed typed-vector routines.
// local
func xaAirRtW1dBytesCrcPvec() any {
	return xaAirRtW1dConcat(
		[]any{
			[]any{
				[]any{
					alSym("routine"),
					"rt_b_bytes_crc32c",
					[]any{
						[]any{alSym("src"), alSym("val")},
						[]any{alSym("start_v"), alSym("val")},
						[]any{alSym("len_v"), alSym("val")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("src")}},
							[]any{alSym("w0"), alSym("i64"), []any{alSym("val->i64"), alSym("start_v")}},
							[]any{alSym("w1"), alSym("i64"), []any{alSym("val->i64"), alSym("len_v")}},
							[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("ws"), 7}},
							[]any{alSym("slen"), alSym("i64"), 0},
							[]any{alSym("base"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tg"), 2},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("slen"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
								},
								[]any{alSym("set!"), alSym("base"), []any{alSym("+"), alSym("ws"), 14}},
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
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, -5},
											248,
										},
										248,
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("set!"),
										alSym("slen"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 3},
									},
									[]any{alSym("set!"), alSym("base"), []any{alSym("+"), alSym("ws"), 11}},
								},
								[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("w0"), 7}, 0},
								[]any{alSym("!="), []any{alSym("and"), alSym("w1"), 7}, 0},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("st"), alSym("i64"), []any{alSym("sar"), alSym("w0"), 3}},
								[]any{alSym("n"), alSym("i64"), []any{alSym("sar"), alSym("w1"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("st"), 0},
									[]any{alSym("<"), alSym("n"), 0},
									[]any{alSym(">"), alSym("st"), alSym("slen")},
									[]any{alSym(">"), alSym("n"), []any{alSym("-"), alSym("slen"), alSym("st")}},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{
									alSym("call-void"),
									"rt_w1d_sb_charge",
									[]any{alSym("+"), 1, []any{alSym("shr"), alSym("n"), 6}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("c"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_crc32c_raw",
											0,
											[]any{alSym("+"), alSym("base"), alSym("st")},
											alSym("n"),
										},
									},
								},
								[]any{
									alSym("ret"),
									[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("and"), alSym("c"), 4294967295}, 3}},
								},
							},
						},
					},
				},
				[]any{
					alSym("routine"),
					"rt_w1d_bytes_to_pvec",
					[]any{
						[]any{alSym("src"), alSym("val")},
						[]any{alSym("boff_v"), alSym("val")},
						[]any{alSym("cnt_v"), alSym("val")},
						[]any{alSym("subtag"), alSym("i64")},
						[]any{alSym("shift"), alSym("i64")},
						[]any{alSym("maxc"), alSym("i64")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ws0"), alSym("i64"), []any{alSym("val->i64"), alSym("src")}},
							[]any{alSym("w0"), alSym("i64"), []any{alSym("val->i64"), alSym("boff_v")}},
							[]any{alSym("w1"), alSym("i64"), []any{alSym("val->i64"), alSym("cnt_v")}},
							[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("ws0"), 7}},
							[]any{alSym("slen"), alSym("i64"), 0},
							[]any{alSym("poff"), alSym("i64"), 14},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tg"), 2},
							[]any{
								alSym("set!"),
								alSym("slen"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws0")}, 6},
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
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws0")}, -5},
											248,
										},
										248,
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("set!"),
										alSym("slen"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws0")}, 3},
									},
									[]any{alSym("set!"), alSym("poff"), 11},
								},
								[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("w0"), 7}, 0},
								[]any{alSym("!="), []any{alSym("and"), alSym("w1"), 7}, 0},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("boff"), alSym("i64"), []any{alSym("sar"), alSym("w0"), 3}},
								[]any{alSym("cnt"), alSym("i64"), []any{alSym("sar"), alSym("w1"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("boff"), 0},
									[]any{alSym("<"), alSym("cnt"), 0},
									[]any{alSym("u>"), alSym("cnt"), alSym("maxc")},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("nbytes"), alSym("i64"), []any{alSym("shl"), alSym("cnt"), alSym("shift")}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym(">"), alSym("boff"), alSym("slen")},
										[]any{alSym(">"), alSym("nbytes"), []any{alSym("-"), alSym("slen"), alSym("boff")}},
									},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
									[]any{
										alSym("call-void"),
										"rt_w1d_sb_charge",
										[]any{alSym("+"), 1, []any{alSym("shr"), alSym("nbytes"), 6}},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("totb"),
											alSym("i64"),
											[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("nbytes")}, 7}, -8},
										},
										[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
										[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("pp"),
										0,
										[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, alSym("subtag")},
									},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("cnt")},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("nbytes"), 0},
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
												alSym("let"),
												[]any{[]any{alSym("ws1"), alSym("i64"), []any{alSym("val->i64"), alSym("src")}}},
												[]any{
													alSym("memcpy"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
													[]any{
														alSym("i64->ptr"),
														[]any{alSym("+"), []any{alSym("+"), alSym("ws1"), alSym("poff")}, alSym("boff")},
													},
													alSym("nbytes"),
												},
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
			xaAirRtSubRows(
				[]any{
					alSym("routine"),
					alSym("__nm__"),
					[]any{
						[]any{alSym("src"), alSym("val")},
						[]any{alSym("boff_v"), alSym("val")},
						[]any{alSym("cnt_v"), alSym("val")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("tailcall"),
						"rt_w1d_bytes_to_pvec",
						alSym("src"),
						alSym("boff_v"),
						alSym("cnt_v"),
						alSym("__sub__"),
						alSym("__sh__"),
						alSym("__max__"),
					},
				},
				[]any{alSym("__nm__"), alSym("__sub__"), alSym("__sh__"), alSym("__max__")},
				[]any{
					[]any{"rt_b_bytes_to_i64_vec", 136, 3, 8388608},
					[]any{"rt_b_bytes_to_f64_vec", 56, 3, 8388608},
					[]any{"rt_b_bytes_to_i32_vec", 184, 2, 16777216},
					[]any{"rt_b_bytes_to_f32_vec", 88, 2, 16777216},
				},
				nil,
			),
			[]any{
				[]any{
					alSym("routine"),
					"rt_b_bytes_from_tvec",
					[]any{
						[]any{alSym("v"), alSym("val")},
						[]any{alSym("start_v"), alSym("val")},
						[]any{alSym("cnt_v"), alSym("val")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("wv0"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
							[]any{alSym("w0"), alSym("i64"), []any{alSym("val->i64"), alSym("start_v")}},
							[]any{alSym("w1"), alSym("i64"), []any{alSym("val->i64"), alSym("cnt_v")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wv0"), 7}, 5},
							[]any{alSym("tailcall"), "rt_w1d_err_len_type_val", alSym("v")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sub"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv0")}, -5},
										248,
									},
								},
								[]any{alSym("sh"), alSym("i64"), -1},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 56}, []any{alSym("=="), alSym("sub"), 136}},
								[]any{alSym("set!"), alSym("sh"), 3},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 88}, []any{alSym("=="), alSym("sub"), 184}},
								[]any{alSym("set!"), alSym("sh"), 2},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 248}, []any{alSym("set!"), alSym("sh"), 0}},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("sh"), 0},
								[]any{alSym("tailcall"), "rt_w1d_err_len_type_val", alSym("v")},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), []any{alSym("and"), alSym("w0"), 7}, 0},
									[]any{alSym("!="), []any{alSym("and"), alSym("w1"), 7}, 0},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("st"), alSym("i64"), []any{alSym("sar"), alSym("w0"), 3}},
									[]any{alSym("cnt"), alSym("i64"), []any{alSym("sar"), alSym("w1"), 3}},
									[]any{
										alSym("vlen"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv0")}, 3},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("st"), 0},
										[]any{alSym("<"), alSym("cnt"), 0},
										[]any{alSym(">"), alSym("st"), alSym("vlen")},
										[]any{alSym(">"), alSym("cnt"), []any{alSym("-"), alSym("vlen"), alSym("st")}},
									},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("nbytes"), alSym("i64"), []any{alSym("shl"), alSym("cnt"), alSym("sh")}}},
									[]any{
										alSym("if"),
										[]any{alSym("u>"), alSym("nbytes"), 67108864},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
										[]any{
											alSym("call-void"),
											"rt_w1d_sb_charge",
											[]any{alSym("+"), 1, []any{alSym("shr"), alSym("nbytes"), 6}},
										},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc_any", alSym("nbytes")}}},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("nbytes"), 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{alSym("wv1"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
													[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("out")}},
												},
												[]any{
													alSym("memcpy"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wo"), 14}},
													[]any{
														alSym("i64->ptr"),
														[]any{
															alSym("+"),
															[]any{alSym("+"), alSym("wv1"), 11},
															[]any{alSym("shl"), alSym("st"), alSym("sh")},
														},
													},
													alSym("nbytes"),
												},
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
	)
}

// Fused AVX2 affine-scaled multiplication `a * (1 + alpha * b)`.
// local
func xaAirRtW1dPvecFma() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_mul_add1",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("alpha_v"), alSym("val")},
			},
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
					alSym("let*"),
					[]any{
						[]any{alSym("alpha"), alSym("f64"), []any{alSym("call"), "rt_w1d_val_to_f64", alSym("alpha_v")}},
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
						[]any{
							alSym("nb"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("b")}},
								3,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("na"), alSym("nb")},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("na"), 5}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("na"), 3}}},
							[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
							[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
							[]any{
								alSym("pa"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("a")}, 11}},
							},
							[]any{
								alSym("pb"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("b")}, 11}},
							},
							[]any{alSym("pd"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}}},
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
										alSym("progn"),
										[]any{
											alSym("call-void"),
											"rt_w1x_f64_mul_add1_avx",
											alSym("pa"),
											alSym("pb"),
											alSym("pd"),
											alSym("na"),
											alSym("alpha"),
											1.0,
										},
										[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
									},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("i"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("na")},
								[]any{
									alSym("storex"),
									alSym("f64"),
									alSym("pd"),
									alSym("i"),
									8,
									0,
									[]any{
										alSym("fmul"),
										[]any{alSym("loadx"), alSym("f64"), alSym("pa"), alSym("i"), 8, 0},
										[]any{
											alSym("fadd"),
											1.0,
											[]any{
												alSym("fmul"),
												alSym("alpha"),
												[]any{alSym("loadx"), alSym("f64"), alSym("pb"), alSym("i"), 8, 0},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_scatter_add2",
			[]any{
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("va"), alSym("val")},
				[]any{alSym("vb"), alSym("val")},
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
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("va")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("vb")}},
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
							alSym("na"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 3},
						},
						[]any{
							alSym("nbv"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 3},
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
							[]any{alSym(">"), alSym("hi"), alSym("na")},
							[]any{alSym(">"), alSym("hi"), alSym("nbv")},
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
								[]any{alSym("shr"), alSym("nb"), 2},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("nb"), 3}}},
							[]any{alSym("pa"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("pa")},
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa")}, 8, alSym("nb")},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("nb"), 0},
							[]any{
								alSym("memset"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pa"), 16}},
								[]any{alSym("trunc"), alSym("i8"), 0},
								[]any{alSym("shl"), alSym("nb"), 3},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("da_v"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("pa"), 5}}},
								[]any{alSym("pb"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("pb")},
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb")}, 8, alSym("nb")},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("nb"), 0},
								[]any{
									alSym("memset"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pb"), 16}},
									[]any{alSym("trunc"), alSym("i8"), 0},
									[]any{alSym("shl"), alSym("nb"), 3},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("db_v"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("pb"), 5}}},
									[]any{
										alSym("ip"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("idx")}, 11}},
									},
									[]any{
										alSym("vap"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("va")}, 11}},
									},
									[]any{
										alSym("vbp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("vb")}, 11}},
									},
									[]any{
										alSym("dap"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("da_v")}, 11}},
									},
									[]any{
										alSym("dbp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("db_v")}, 11}},
									},
									[]any{alSym("i"), alSym("i64"), alSym("lo")},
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
												alSym("progn"),
												[]any{
													alSym("storex"),
													alSym("f64"),
													alSym("dap"),
													alSym("g"),
													8,
													0,
													[]any{
														alSym("fadd"),
														[]any{alSym("loadx"), alSym("f64"), alSym("dap"), alSym("g"), 8, 0},
														[]any{alSym("loadx"), alSym("f64"), alSym("vap"), alSym("i"), 8, 0},
													},
												},
												[]any{
													alSym("storex"),
													alSym("f64"),
													alSym("dbp"),
													alSym("g"),
													8,
													0,
													[]any{
														alSym("fadd"),
														[]any{alSym("loadx"), alSym("f64"), alSym("dbp"), alSym("g"), 8, 0},
														[]any{alSym("loadx"), alSym("f64"), alSym("vbp"), alSym("i"), 8, 0},
													},
												},
											},
										},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
									},
								},
								[]any{alSym("ret"), []any{alSym("call"), "rt_b_cons", alSym("da_v"), alSym("db_v")}},
							},
						},
					},
				},
			},
		},
	}
}

// Branchless SelectionVector i32 range filter & indexed f64 dot product (pure, portable).
// local
func xaAirRtW1dPvecSel2() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_i32_vec_filter_sel",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("sel"), alSym("val")},
				[]any{alSym("mn_v"), alSym("val")},
				[]any{alSym("mx_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sel")}},
					[]any{alSym("wmn"), alSym("i64"), []any{alSym("val->i64"), alSym("mn_v")}},
					[]any{alSym("wmx"), alSym("i64"), []any{alSym("val->i64"), alSym("mx_v")}},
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
							184,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("wv")},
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
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wmn"), 7}, 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("wmx"), 7}, 0},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("vn"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, 3},
						},
						[]any{
							alSym("sn"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 3},
						},
						[]any{alSym("mn"), alSym("i64"), []any{alSym("sar"), alSym("wmn"), 3}},
						[]any{alSym("mx"), alSym("i64"), []any{alSym("sar"), alSym("wmx"), 3}},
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
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("sn"), 0},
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
									[]any{alSym("k"), alSym("i64"), 0},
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
													alSym("i64"),
													[]any{
														alSym("sext"),
														alSym("i64"),
														[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("r"), 4, 0},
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
												[]any{alSym("trunc"), alSym("i32"), alSym("r")},
											},
											[]any{
												alSym("set!"),
												alSym("k"),
												[]any{
													alSym("+"),
													alSym("k"),
													[]any{
														alSym("select"),
														[]any{alSym("u<="), []any{alSym("-"), alSym("x"), alSym("mn")}, alSym("span")},
														1,
														0,
													},
												},
											},
											[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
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
											alSym("set!"),
											alSym("k_tot"),
											[]any{
												alSym("+"),
												alSym("k_tot"),
												[]any{
													alSym("select"),
													[]any{
														alSym("u<="),
														[]any{
															alSym("-"),
															[]any{
																alSym("sext"),
																alSym("i64"),
																[]any{alSym("loadx"), alSym("i32"), alSym("vp0"), alSym("r"), 4, 0},
															},
															alSym("mn"),
														},
														alSym("span"),
													},
													1,
													0,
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
													alSym("i64"),
													[]any{
														alSym("sext"),
														alSym("i64"),
														[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("r"), 4, 0},
													},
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
														alSym("select"),
														[]any{alSym("u<="), []any{alSym("-"), alSym("x"), alSym("mn")}, alSym("span")},
														1,
														0,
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
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_dot_sel",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("sel"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sel")}},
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
							alSym("na"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 3},
						},
						[]any{
							alSym("nb"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 3},
						},
						[]any{
							alSym("sn"),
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
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("sn"), 5}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("ap"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), 11}}},
							[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), 11}}},
							[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 11}}},
							[]any{
								alSym("lim"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("<"), alSym("na"), alSym("nb")}, alSym("na"), alSym("nb")},
							},
							[]any{alSym("j"), alSym("i64"), 0},
							[]any{alSym("acc"), alSym("f64"), 0.0},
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
									[]any{alSym("u>="), alSym("r"), alSym("lim")},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
								[]any{
									alSym("set!"),
									alSym("acc"),
									[]any{
										alSym("fadd"),
										alSym("acc"),
										[]any{
											alSym("fmul"),
											[]any{alSym("loadx"), alSym("f64"), alSym("ap"), alSym("r"), 8, 0},
											[]any{alSym("loadx"), alSym("f64"), alSym("bp"), alSym("r"), 8, 0},
										},
									},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							},
						},
						[]any{alSym("ret"), []any{alSym("call"), "rt_f64_box", alSym("acc")}},
					},
				},
			},
		},
	}
}

// Composable packed-bitmask filter & masked dot-product kernels (1 bit/row, AVX2-accelerated, pure, portable).
// local
func xaAirRtW1dPvecMask() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_i32_vec_mask_range",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("lo_v"), alSym("val")},
				[]any{alSym("hi_v"), alSym("val")},
				[]any{alSym("mn_v"), alSym("val")},
				[]any{alSym("mx_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("wlo"), alSym("i64"), []any{alSym("val->i64"), alSym("lo_v")}},
					[]any{alSym("whi"), alSym("i64"), []any{alSym("val->i64"), alSym("hi_v")}},
					[]any{alSym("wmn"), alSym("i64"), []any{alSym("val->i64"), alSym("mn_v")}},
					[]any{alSym("wmx"), alSym("i64"), []any{alSym("val->i64"), alSym("mx_v")}},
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
							184,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("wv")},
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
						alSym("let*"),
						[]any{
							[]any{alSym("cnt"), alSym("i64"), []any{alSym("-"), alSym("hi"), alSym("lo")}},
							[]any{alSym("nb"), alSym("i64"), []any{alSym("shr"), []any{alSym("+"), alSym("cnt"), 7}, 3}},
						},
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
							alSym("let*"),
							[]any{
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
								[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 248},
							},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("nb")},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("nb"), 0},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), []any{alSym("-"), alSym("totb"), 8}}},
									0,
									0,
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
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("nb"), 0},
										[]any{
											alSym("memset"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
											[]any{alSym("trunc"), alSym("i8"), 0},
											alSym("nb"),
										},
									},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("vp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("v")}, 11}},
									},
									[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}}},
								},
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
												alSym("progn"),
												[]any{
													alSym("call-void"),
													"rt_w1x_i32_mask_range_avx",
													alSym("vp"),
													alSym("dp"),
													alSym("lo"),
													alSym("hi"),
													alSym("mn"),
													alSym("mx"),
												},
												[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
											},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("span"), alSym("i64"), []any{alSym("-"), alSym("mx"), alSym("mn")}},
										[]any{alSym("bi"), alSym("i64"), 0},
										[]any{alSym("off"), alSym("i64"), 0},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("off"), alSym("cnt")},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("b"), alSym("i64"), 0},
												[]any{alSym("bit"), alSym("i64"), 0},
												[]any{
													alSym("lim"),
													alSym("i64"),
													[]any{
														alSym("select"),
														[]any{alSym("<"), []any{alSym("+"), alSym("off"), 8}, alSym("cnt")},
														[]any{alSym("+"), alSym("off"), 8},
														alSym("cnt"),
													},
												},
											},
											[]any{
												alSym("while"),
												[]any{alSym("<"), []any{alSym("+"), alSym("off"), alSym("bit")}, alSym("lim")},
												[]any{
													alSym("if"),
													[]any{
														alSym("u<="),
														[]any{
															alSym("-"),
															[]any{
																alSym("sext"),
																alSym("i64"),
																[]any{
																	alSym("loadx"),
																	alSym("i32"),
																	alSym("vp"),
																	[]any{alSym("+"), alSym("lo"), []any{alSym("+"), alSym("off"), alSym("bit")}},
																	4,
																	0,
																},
															},
															alSym("mn"),
														},
														alSym("span"),
													},
													[]any{
														alSym("set!"),
														alSym("b"),
														[]any{alSym("or"), alSym("b"), []any{alSym("shl"), 1, alSym("bit")}},
													},
												},
												[]any{alSym("set!"), alSym("bit"), []any{alSym("+"), alSym("bit"), 1}},
											},
											[]any{
												alSym("storex"),
												alSym("i8"),
												alSym("dp"),
												alSym("bi"),
												1,
												0,
												[]any{alSym("trunc"), alSym("i8"), alSym("b")},
											},
											[]any{alSym("set!"), alSym("bi"), []any{alSym("+"), alSym("bi"), 1}},
											[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), 8}},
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
	}
}

// 64-bit word ctz f64 mask helpers (range & lt) and public f64-vec-mask-filter dispatcher.
// local
func xaAirRtW1dPvecMaskF64() any {
	return append(
		xaAirRtSubRows(
			[]any{
				alSym("routine"),
				alSym("__nm__"),
				alSym("__params__"),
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
								alSym("!="),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
									0,
								},
								0,
							},
							alSym("__avx__"),
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("bi"), alSym("i64"), 0},
						[]any{alSym("nb8"), alSym("i64"), []any{alSym("and"), alSym("nb"), -8}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("bi"), alSym("nb8")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("mw"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("ptr->i64"), alSym("mp")}, alSym("bi")}},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("mw"), 0},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("ptr->i64"), alSym("dp")}, alSym("bi")}},
									0,
									0,
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("base"),
											alSym("i64"),
											[]any{alSym("+"), alSym("lo"), []any{alSym("shl"), alSym("bi"), 3}},
										},
										[]any{alSym("ow"), alSym("i64"), 0},
									},
									[]any{
										alSym("while"),
										[]any{alSym("!="), alSym("mw"), 0},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("tz"), alSym("i64"), []any{alSym("ctz"), alSym("mw")}},
												[]any{alSym("idx"), alSym("i64"), []any{alSym("+"), alSym("base"), alSym("tz")}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("u>="), alSym("idx"), alSym("vn")},
												[]any{alSym("tailcall"), "rt_prim_oob"},
											},
											alSym("__w_step__"),
											[]any{
												alSym("set!"),
												alSym("mw"),
												[]any{alSym("and"), alSym("mw"), []any{alSym("-"), alSym("mw"), 1}},
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("ptr->i64"), alSym("dp")}, alSym("bi")}},
										0,
										alSym("ow"),
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("bi"), []any{alSym("+"), alSym("bi"), 8}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("bi"), alSym("nb")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("mb"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i8"), alSym("mp"), alSym("bi"), 1, 0},
									},
								},
								[]any{
									alSym("base"),
									alSym("i64"),
									[]any{alSym("+"), alSym("lo"), []any{alSym("shl"), alSym("bi"), 3}},
								},
								[]any{alSym("ob"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("!="), alSym("mb"), 0},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("tz"), alSym("i64"), []any{alSym("ctz"), alSym("mb")}},
										[]any{alSym("idx"), alSym("i64"), []any{alSym("+"), alSym("base"), alSym("tz")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("idx"), alSym("vn")},
										[]any{alSym("tailcall"), "rt_prim_oob"},
									},
									alSym("__b_step__"),
									[]any{
										alSym("set!"),
										alSym("mb"),
										[]any{alSym("and"), alSym("mb"), []any{alSym("-"), alSym("mb"), 1}},
									},
								},
							},
							[]any{
								alSym("storex"),
								alSym("i8"),
								alSym("dp"),
								alSym("bi"),
								1,
								0,
								[]any{alSym("trunc"), alSym("i8"), alSym("ob")},
							},
						},
						[]any{alSym("set!"), alSym("bi"), []any{alSym("+"), alSym("bi"), 1}},
					},
				},
			},
			[]any{
				alSym("__nm__"),
				alSym("__params__"),
				alSym("__avx__"),
				alSym("__w_step__"),
				alSym("__b_step__"),
			},
			[]any{
				[]any{
					"rt_w1d_f64_mask_range",
					[]any{
						[]any{alSym("vp"), alSym("ptr")},
						[]any{alSym("mp"), alSym("ptr")},
						[]any{alSym("dp"), alSym("ptr")},
						[]any{alSym("lo"), alSym("i64")},
						[]any{alSym("vn"), alSym("i64")},
						[]any{alSym("nb"), alSym("i64")},
						[]any{alSym("mn"), alSym("f64")},
						[]any{alSym("mx"), alSym("f64")},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1x_f64_mask_range_avx",
						alSym("vp"),
						alSym("mp"),
						alSym("dp"),
						alSym("lo"),
						alSym("vn"),
						alSym("nb"),
						alSym("mn"),
						alSym("mx"),
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("x"),
								alSym("f64"),
								[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("idx"), 8, 0},
							},
							[]any{
								alSym("ok"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("select"), []any{alSym("f>="), alSym("x"), alSym("mn")}, 1, 0},
									[]any{alSym("select"), []any{alSym("f<="), alSym("x"), alSym("mx")}, 1, 0},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("ow"),
							[]any{alSym("or"), alSym("ow"), []any{alSym("shl"), alSym("ok"), alSym("tz")}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("x"),
								alSym("f64"),
								[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("idx"), 8, 0},
							},
						},
						[]any{
							alSym("set!"),
							alSym("ob"),
							[]any{
								alSym("or"),
								alSym("ob"),
								[]any{
									alSym("shl"),
									[]any{
										alSym("and"),
										[]any{alSym("select"), []any{alSym("f>="), alSym("x"), alSym("mn")}, 1, 0},
										[]any{alSym("select"), []any{alSym("f<="), alSym("x"), alSym("mx")}, 1, 0},
									},
									alSym("tz"),
								},
							},
						},
					},
				},
				[]any{
					"rt_w1d_f64_mask_lt",
					[]any{
						[]any{alSym("vp"), alSym("ptr")},
						[]any{alSym("mp"), alSym("ptr")},
						[]any{alSym("dp"), alSym("ptr")},
						[]any{alSym("lo"), alSym("i64")},
						[]any{alSym("vn"), alSym("i64")},
						[]any{alSym("nb"), alSym("i64")},
						[]any{alSym("mx"), alSym("f64")},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1x_f64_mask_lt_avx",
						alSym("vp"),
						alSym("mp"),
						alSym("dp"),
						alSym("lo"),
						alSym("vn"),
						alSym("nb"),
						alSym("mx"),
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ok"),
								alSym("i64"),
								[]any{
									alSym("select"),
									[]any{
										alSym("f<"),
										[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("idx"), 8, 0},
										alSym("mx"),
									},
									1,
									0,
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("ow"),
							[]any{alSym("or"), alSym("ow"), []any{alSym("shl"), alSym("ok"), alSym("tz")}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("ob"),
						[]any{
							alSym("or"),
							alSym("ob"),
							[]any{
								alSym("shl"),
								[]any{
									alSym("select"),
									[]any{
										alSym("f<"),
										[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("idx"), 8, 0},
										alSym("mx"),
									},
									1,
									0,
								},
								alSym("tz"),
							},
						},
					},
				},
			},
			nil,
		),
		[]any{
			[]any{
				alSym("routine"),
				"rt_b_f64_vec_mask_filter",
				[]any{
					[]any{alSym("v"), alSym("val")},
					[]any{alSym("mask"), alSym("val")},
					[]any{alSym("lo_v"), alSym("val")},
					[]any{alSym("op_v"), alSym("val")},
					[]any{alSym("mn_v"), alSym("val")},
					[]any{alSym("mx_v"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
						[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("mask")}},
						[]any{alSym("wlo"), alSym("i64"), []any{alSym("val->i64"), alSym("lo_v")}},
						[]any{alSym("wop"), alSym("i64"), []any{alSym("val->i64"), alSym("op_v")}},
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
							[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 5},
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wm")}, -5},
									248,
								},
								248,
							},
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("wm")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wlo"), 7}, 0},
							[]any{alSym("!="), []any{alSym("and"), alSym("wop"), 7}, 0},
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("mn"), alSym("f64"), []any{alSym("call"), "rt_w1d_val_to_f64", alSym("mn_v")}},
							[]any{alSym("mx"), alSym("f64"), []any{alSym("call"), "rt_w1d_val_to_f64", alSym("mx_v")}},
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
								alSym("nb"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("mask")}},
									3,
								},
							},
							[]any{alSym("lo"), alSym("i64"), []any{alSym("sar"), alSym("wlo"), 3}},
							[]any{alSym("op"), alSym("i64"), []any{alSym("sar"), alSym("wop"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("lo"), 0},
								[]any{alSym(">"), alSym("lo"), alSym("vn")},
								[]any{alSym("<"), alSym("op"), 0},
								[]any{alSym(">"), alSym("op"), 2},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), 1, alSym("nb")}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("totb"),
									alSym("i64"),
									[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("nb")}, 7}, -8},
								},
								[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
								[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
								[]any{
									alSym("vp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("v")}, 11}},
								},
								[]any{
									alSym("mp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("mask")}, 11}},
								},
								[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("pp"),
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 248},
							},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("nb")},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("nb"), 0},
								[]any{
									alSym("memset"),
									alSym("dp"),
									[]any{alSym("trunc"), alSym("i8"), 0},
									[]any{alSym("-"), alSym("totb"), 16},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("op"), 0},
								[]any{
									alSym("call-void"),
									"rt_w1d_f64_mask_range",
									alSym("vp"),
									alSym("mp"),
									alSym("dp"),
									alSym("lo"),
									alSym("vn"),
									alSym("nb"),
									alSym("mn"),
									alSym("mx"),
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("op"), 1},
									[]any{
										alSym("call-void"),
										"rt_w1d_f64_mask_lt",
										alSym("vp"),
										alSym("mp"),
										alSym("dp"),
										alSym("lo"),
										alSym("vn"),
										alSym("nb"),
										alSym("mx"),
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("bi"), alSym("i64"), 0}},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("bi"), alSym("nb")},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("mb"),
														alSym("i64"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i8"), alSym("mp"), alSym("bi"), 1, 0},
														},
													},
													[]any{
														alSym("base"),
														alSym("i64"),
														[]any{alSym("+"), alSym("lo"), []any{alSym("shl"), alSym("bi"), 3}},
													},
													[]any{alSym("ob"), alSym("i64"), 0},
												},
												[]any{
													alSym("while"),
													[]any{alSym("!="), alSym("mb"), 0},
													[]any{
														alSym("let*"),
														[]any{
															[]any{alSym("tz"), alSym("i64"), []any{alSym("ctz"), alSym("mb")}},
															[]any{alSym("idx"), alSym("i64"), []any{alSym("+"), alSym("base"), alSym("tz")}},
														},
														[]any{
															alSym("if"),
															[]any{alSym("u>="), alSym("idx"), alSym("vn")},
															[]any{alSym("tailcall"), "rt_prim_oob_val"},
														},
														[]any{
															alSym("set!"),
															alSym("ob"),
															[]any{
																alSym("or"),
																alSym("ob"),
																[]any{
																	alSym("shl"),
																	[]any{
																		alSym("select"),
																		[]any{
																			alSym("f>"),
																			[]any{alSym("loadx"), alSym("f64"), alSym("vp"), alSym("idx"), 8, 0},
																			alSym("mn"),
																		},
																		1,
																		0,
																	},
																	alSym("tz"),
																},
															},
														},
														[]any{
															alSym("set!"),
															alSym("mb"),
															[]any{alSym("and"), alSym("mb"), []any{alSym("-"), alSym("mb"), 1}},
														},
													},
												},
												[]any{
													alSym("storex"),
													alSym("i8"),
													alSym("dp"),
													alSym("bi"),
													1,
													0,
													[]any{alSym("trunc"), alSym("i8"), alSym("ob")},
												},
											},
											[]any{alSym("set!"), alSym("bi"), []any{alSym("+"), alSym("bi"), 1}},
										},
									},
								},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
						},
					},
				},
			},
		},
	)
}

// Packed-bitmask masked dot product skipping 64-row zero qwords in O(1) (pure, portable).
// local
func xaAirRtW1dPvecMaskDot() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_mask_dot",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("mask"), alSym("val")},
				[]any{alSym("lo_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
					[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("mask")}},
					[]any{alSym("wlo"), alSym("i64"), []any{alSym("val->i64"), alSym("lo_v")}},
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
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wa")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wm")}, -5},
								248,
							},
							248,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("wm")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wlo"), 7}, 0},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("na"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 3},
						},
						[]any{
							alSym("nb_v"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 3},
						},
						[]any{
							alSym("nb"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wm")}, 3},
						},
						[]any{alSym("lo"), alSym("i64"), []any{alSym("sar"), alSym("wlo"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("lo"), 0},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), 1, alSym("nb")}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("ap"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), 11}}},
							[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), 11}}},
							[]any{alSym("mp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wm"), 11}}},
							[]any{
								alSym("lim"),
								alSym("i64"),
								[]any{
									alSym("select"),
									[]any{alSym("<"), alSym("na"), alSym("nb_v")},
									alSym("na"),
									alSym("nb_v"),
								},
							},
							[]any{alSym("nb8"), alSym("i64"), []any{alSym("and"), alSym("nb"), -8}},
							[]any{alSym("bi"), alSym("i64"), 0},
							[]any{alSym("acc"), alSym("f64"), 0.0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("bi"), alSym("nb8")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("mw"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("ptr->i64"), alSym("mp")}, alSym("bi")}},
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("mw"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("base"),
												alSym("i64"),
												[]any{alSym("+"), alSym("lo"), []any{alSym("shl"), alSym("bi"), 3}},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym("!="), alSym("mw"), 0},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("tz"), alSym("i64"), []any{alSym("ctz"), alSym("mw")}},
													[]any{alSym("idx"), alSym("i64"), []any{alSym("+"), alSym("base"), alSym("tz")}},
												},
												[]any{
													alSym("if"),
													[]any{alSym("u>="), alSym("idx"), alSym("lim")},
													[]any{alSym("tailcall"), "rt_prim_oob_val"},
												},
												[]any{
													alSym("set!"),
													alSym("acc"),
													[]any{
														alSym("fadd"),
														alSym("acc"),
														[]any{
															alSym("fmul"),
															[]any{alSym("loadx"), alSym("f64"), alSym("ap"), alSym("idx"), 8, 0},
															[]any{alSym("loadx"), alSym("f64"), alSym("bp"), alSym("idx"), 8, 0},
														},
													},
												},
												[]any{
													alSym("set!"),
													alSym("mw"),
													[]any{alSym("and"), alSym("mw"), []any{alSym("-"), alSym("mw"), 1}},
												},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("bi"), []any{alSym("+"), alSym("bi"), 8}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("bi"), alSym("nb")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("mb"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i8"), alSym("mp"), alSym("bi"), 1, 0},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("mb"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("base"),
												alSym("i64"),
												[]any{alSym("+"), alSym("lo"), []any{alSym("shl"), alSym("bi"), 3}},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym("!="), alSym("mb"), 0},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("tz"), alSym("i64"), []any{alSym("ctz"), alSym("mb")}},
													[]any{alSym("idx"), alSym("i64"), []any{alSym("+"), alSym("base"), alSym("tz")}},
												},
												[]any{
													alSym("if"),
													[]any{alSym("u>="), alSym("idx"), alSym("lim")},
													[]any{alSym("tailcall"), "rt_prim_oob_val"},
												},
												[]any{
													alSym("set!"),
													alSym("acc"),
													[]any{
														alSym("fadd"),
														alSym("acc"),
														[]any{
															alSym("fmul"),
															[]any{alSym("loadx"), alSym("f64"), alSym("ap"), alSym("idx"), 8, 0},
															[]any{alSym("loadx"), alSym("f64"), alSym("bp"), alSym("idx"), 8, 0},
														},
													},
												},
												[]any{
													alSym("set!"),
													alSym("mb"),
													[]any{alSym("and"), alSym("mb"), []any{alSym("-"), alSym("mb"), 1}},
												},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("bi"), []any{alSym("+"), alSym("bi"), 1}},
						},
						[]any{alSym("ret"), []any{alSym("call"), "rt_f64_box", alSym("acc")}},
					},
				},
			},
		},
	}
}

// Float loads and ASCII case mapping: little-endian f64 and f32 (widened) and big-endian f64 string loads boxed
// by the runtime, and SWAR ASCII upper/lower casing that returns the input itself when no byte changes.
// local
func xaAirRtW1dBytesWord2() any {
	return xaAirRtW1dConcat(
		[]any{
			xaAirRtW1dBytesAtRows(
				[]any{
					[]any{
						alSym("routine"),
						"rt_b_bytes_f64_at",
						8,
						[]any{
							alSym("tailcall"),
							"rt_f64_box",
							[]any{
								alSym("load"),
								alSym("f64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), alSym("o")}},
								14,
							},
						},
					},
					[]any{
						alSym("routine"),
						"rt_b_bytes_f32_at",
						4,
						[]any{
							alSym("tailcall"),
							"rt_f64_box",
							[]any{
								alSym("f32->f64"),
								[]any{
									alSym("load"),
									alSym("f32"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), alSym("o")}},
									14,
								},
							},
						},
					},
					[]any{
						alSym("routine"),
						"rt_b_bytes_f64be_at",
						8,
						[]any{
							alSym("tailcall"),
							"rt_f64_box",
							[]any{
								alSym("bits->f64"),
								[]any{
									alSym("bswap64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), alSym("o")}},
										14,
									},
								},
							},
						},
					},
				},
			),
			[]any{
				[]any{
					alSym("routine"),
					"rt_w1d_ascii_case",
					[]any{
						[]any{alSym("s"), alSym("val")},
						[]any{alSym("first"), alSym("i64")},
						[]any{alSym("ca"), alSym("i64")},
						[]any{alSym("cz"), alSym("i64")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("slen"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("s")}},
									6,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_sb_charge",
								[]any{alSym("+"), 1, []any{alSym("shr"), alSym("slen"), 6}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("s")}, 14}},
								},
								[]any{alSym("m7"), alSym("i64"), 9187201950435737471},
								[]any{alSym("m80"), alSym("i64"), -9187201950435737472},
								[]any{alSym("i"), alSym("i64"), 0},
								[]any{alSym("hit"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("slen")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("w"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), alSym("i")}},
										[]any{alSym("lo"), alSym("i64"), []any{alSym("and"), alSym("w"), alSym("m7")}},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{
												alSym("and"),
												[]any{
													alSym("and"),
													[]any{
														alSym("xor"),
														[]any{alSym("+"), alSym("lo"), alSym("ca")},
														[]any{alSym("+"), alSym("lo"), alSym("cz")},
													},
													[]any{alSym("xor"), alSym("w"), -1},
												},
												alSym("m80"),
											},
											0,
										},
										[]any{alSym("progn"), []any{alSym("set!"), alSym("hit"), 1}, []any{alSym("break")}},
									},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("hit"), 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("j"), alSym("i64"), alSym("i")}},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("j"), alSym("slen")},
										[]any{
											alSym("if"),
											[]any{
												alSym("u<"),
												[]any{
													alSym("-"),
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("j")}},
													alSym("first"),
												},
												26,
											},
											[]any{alSym("progn"), []any{alSym("set!"), alSym("hit"), 1}, []any{alSym("break")}},
										},
										[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
									},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("hit"), 0}, []any{alSym("ret"), alSym("s")}},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("out"), alSym("val"), []any{nil}}},
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("slen"), 262144},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("tb"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("slen"), 24}, -8}},
											[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_w1s_pfree_large_alloc", alSym("tb")}},
											[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("pp"),
											0,
											[]any{alSym("or"), []any{alSym("shl"), alSym("tb"), 8}, 16},
										},
										[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("slen")},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("tb")}},
											-8,
											0,
										},
										[]any{alSym("set!"), alSym("out"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 2}}},
									},
									[]any{alSym("set!"), alSym("out"), []any{alSym("call"), "rt_str_alloc_any", alSym("slen")}},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("op"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 14}},
										},
										[]any{
											alSym("sp2"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("s")}, 14}},
										},
										[]any{alSym("j"), alSym("i64"), alSym("i")},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("i"), 0},
										[]any{alSym("memcpy"), alSym("op"), alSym("sp2"), alSym("i")},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<="), []any{alSym("+"), alSym("j"), 8}, alSym("slen")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("w"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp2"), alSym("j")}},
												[]any{alSym("lo"), alSym("i64"), []any{alSym("and"), alSym("w"), alSym("m7")}},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("op"),
												alSym("j"),
												[]any{
													alSym("xor"),
													alSym("w"),
													[]any{
														alSym("shr"),
														[]any{
															alSym("and"),
															[]any{
																alSym("and"),
																[]any{
																	alSym("xor"),
																	[]any{alSym("+"), alSym("lo"), alSym("ca")},
																	[]any{alSym("+"), alSym("lo"), alSym("cz")},
																},
																[]any{alSym("xor"), alSym("w"), -1},
															},
															alSym("m80"),
														},
														2,
													},
												},
											},
										},
										[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("j"), alSym("slen")},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("slen"), 8},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("k"), alSym("i64"), []any{alSym("-"), alSym("slen"), 8}},
													[]any{alSym("w"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp2"), alSym("k")}},
													[]any{alSym("lo"), alSym("i64"), []any{alSym("and"), alSym("w"), alSym("m7")}},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("op"),
													alSym("k"),
													[]any{
														alSym("xor"),
														alSym("w"),
														[]any{
															alSym("shr"),
															[]any{
																alSym("and"),
																[]any{
																	alSym("and"),
																	[]any{
																		alSym("xor"),
																		[]any{alSym("+"), alSym("lo"), alSym("ca")},
																		[]any{alSym("+"), alSym("lo"), alSym("cz")},
																	},
																	[]any{alSym("xor"), alSym("w"), -1},
																},
																alSym("m80"),
															},
															2,
														},
													},
												},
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
															[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp2"), alSym("j")}},
														},
													},
													[]any{
														alSym("store"),
														alSym("i8"),
														alSym("op"),
														alSym("j"),
														[]any{
															alSym("trunc"),
															alSym("i8"),
															[]any{
																alSym("if"),
																[]any{alSym("u<"), []any{alSym("-"), alSym("c"), alSym("first")}, 26},
																[]any{alSym("xor"), alSym("c"), 32},
																alSym("c"),
															},
														},
													},
												},
												[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
											},
										},
									},
									[]any{alSym("ret"), alSym("out")},
								},
							},
						},
					},
				},
			},
			xaAirRtSubRows(
				[]any{
					alSym("routine"),
					alSym("__nm__"),
					[]any{[]any{alSym("s"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("s")}, 7}, 2},
						[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_ascii_case",
						alSym("s"),
						alSym("__f__"),
						alSym("__ca__"),
						alSym("__cz__"),
					},
				},
				[]any{alSym("__nm__"), alSym("__f__"), alSym("__ca__"), alSym("__cz__")},
				[]any{
					[]any{alSym("routine"), "rt_b_bytes_ascii_upcase", 97, 2242545357980376863, 361700864190383365},
					[]any{
						alSym("routine"),
						"rt_b_bytes_ascii_downcase",
						65,
						4557430888798830399,
						2676586395008836901,
					},
				},
				nil,
			),
		},
	)
}

// Canonical scalar gather-dot of dim f32 lanes at qp and rp (hosts without AVX2+FMA, portable targets).
// local
func xaAirRtW1dF32DotScalar() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_f32_dot32_sc",
			[]any{
				[]any{alSym("qp"), alSym("i64")},
				[]any{alSym("rp"), alSym("i64")},
				[]any{alSym("dim"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("acc"), alSym("ptr"), []any{alSym("alloca"), 128}},
					[]any{alSym("pq"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("qp")}},
					[]any{alSym("pr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("rp")}},
					[]any{alSym("lim16"), alSym("i64"), []any{alSym("and"), alSym("dim"), -16}},
					[]any{alSym("j"), alSym("i64"), 0},
					[]any{alSym("k"), alSym("i64"), 0},
					[]any{alSym("d"), alSym("f64"), []any{alSym("f"), 0.0}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), 16},
					[]any{alSym("storex"), alSym("f64"), alSym("acc"), alSym("j"), 8, 0, []any{alSym("f"), 0.0}},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("k"), alSym("lim16")},
					[]any{alSym("set!"), alSym("j"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("j"), 16},
						[]any{
							alSym("storex"),
							alSym("f64"),
							alSym("acc"),
							alSym("j"),
							8,
							0,
							[]any{
								alSym("f32->f64"),
								[]any{
									alSym("f64->f32"),
									[]any{
										alSym("fma"),
										[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("pq"), alSym("j"), 4, 0}},
										[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("pr"), alSym("j"), 4, 0}},
										[]any{alSym("loadx"), alSym("f64"), alSym("acc"), alSym("j"), 8, 0},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
					},
					[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 64}},
					[]any{alSym("set!"), alSym("pr"), []any{alSym("ptr+"), alSym("pr"), 64}},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("dim")},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("j"), 0},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), 8},
							[]any{
								alSym("storex"),
								alSym("f64"),
								alSym("acc"),
								alSym("j"),
								8,
								0,
								[]any{
									alSym("f32->f64"),
									[]any{
										alSym("f64->f32"),
										[]any{
											alSym("fma"),
											[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("pq"), alSym("j"), 4, 0}},
											[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("pr"), alSym("j"), 4, 0}},
											[]any{alSym("loadx"), alSym("f64"), alSym("acc"), alSym("j"), 8, 0},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
						},
						[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 32}},
						[]any{alSym("set!"), alSym("pr"), []any{alSym("ptr+"), alSym("pr"), 32}},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
					},
				},
				[]any{alSym("set!"), alSym("j"), 0},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), 8},
					[]any{
						alSym("storex"),
						alSym("f64"),
						alSym("acc"),
						alSym("j"),
						8,
						0,
						[]any{
							alSym("f32->f64"),
							[]any{
								alSym("f64->f32"),
								[]any{
									alSym("fadd"),
									[]any{alSym("loadx"), alSym("f64"), alSym("acc"), alSym("j"), 8, 0},
									[]any{alSym("loadx"), alSym("f64"), alSym("acc"), alSym("j"), 8, 64},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
				[]any{
					alSym("set!"),
					alSym("d"),
					[]any{
						alSym("fadd"),
						[]any{
							alSym("fadd"),
							[]any{
								alSym("fadd"),
								[]any{alSym("load"), alSym("f64"), alSym("acc"), 0},
								[]any{alSym("load"), alSym("f64"), alSym("acc"), 32},
							},
							[]any{
								alSym("fadd"),
								[]any{alSym("load"), alSym("f64"), alSym("acc"), 16},
								[]any{alSym("load"), alSym("f64"), alSym("acc"), 48},
							},
						},
						[]any{
							alSym("fadd"),
							[]any{
								alSym("fadd"),
								[]any{alSym("load"), alSym("f64"), alSym("acc"), 8},
								[]any{alSym("load"), alSym("f64"), alSym("acc"), 40},
							},
							[]any{
								alSym("fadd"),
								[]any{alSym("load"), alSym("f64"), alSym("acc"), 24},
								[]any{alSym("load"), alSym("f64"), alSym("acc"), 56},
							},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("k"), alSym("dim")},
					[]any{
						alSym("set!"),
						alSym("d"),
						[]any{
							alSym("fadd"),
							alSym("d"),
							[]any{
								alSym("fmul"),
								[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pq"), 0}},
								[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pr"), 0}},
							},
						},
					},
					[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 4}},
					[]any{alSym("set!"), alSym("pr"), []any{alSym("ptr+"), alSym("pr"), 4}},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
				},
				[]any{alSym("ret"), alSym("d")},
			},
		},
	}
}

// Statement setting dst to the f64 total of one row's two 8-lane f32 accumulators (lanes 0..7 and 8..15) in the
// canonical order (x86-64 form), emitting `vzeroupper` before 128-bit SSE `vadd`/`fadd` to avoid AVX-SSE stalls.
func xaAirRtW1dF32RedX64(lo any, hi any, dst any) any {
	return []any{
		alSym("let*"),
		[]any{
			[]any{alSym("sv"), []any{alSym("vec"), alSym("f32"), 8}, []any{alSym("vadd"), lo, hi}},
			[]any{
				alSym("wv"),
				[]any{alSym("vec"), alSym("f64"), 4},
				[]any{
					alSym("vadd"),
					[]any{
						alSym("vwiden"),
						[]any{alSym("vec"), alSym("f64"), 4},
						[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sv"), 0},
					},
					[]any{
						alSym("vwiden"),
						[]any{alSym("vec"), alSym("f64"), 4},
						[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sv"), 1},
					},
				},
			},
			[]any{
				alSym("lo2"),
				[]any{alSym("vec"), alSym("f64"), 2},
				[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 0},
			},
			[]any{
				alSym("hi2"),
				[]any{alSym("vec"), alSym("f64"), 2},
				[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wv"), 1},
			},
		},
		[]any{alSym("vzeroupper")},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("hv"),
					[]any{alSym("vec"), alSym("f64"), 2},
					[]any{alSym("vadd"), alSym("lo2"), alSym("hi2")},
				},
			},
			[]any{
				alSym("set!"),
				dst,
				[]any{
					alSym("fadd"),
					[]any{alSym("vget"), alSym("f64"), alSym("hv"), 0},
					[]any{alSym("vget"), alSym("f64"), alSym("hv"), 1},
				},
			},
		},
	}
}

// x86-64 AVX2+FMA gather-dot driver: contiguous scans (`idp == 0`) dispatch to 1-row sequential `rt_w1d_f32_dots_seq_x64`
// to saturate L3/DRAM hardware stream prefetchers; random gathers (`idp != 0`) run 4 rows simultaneously with one
// hoisted `vzeroupper` before all four 128-bit reductions (zero AVX-SSE transitions).
// local
func xaAirRtW1dF32DotsX64() any {
	return []any{
		alSym("x86-64"),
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
				alSym("if"),
				[]any{alSym("=="), alSym("idp"), 0},
				[]any{
					alSym("tailcall"),
					"rt_w1d_f32_dots_seq_x64",
					alSym("qp"),
					[]any{alSym("+"), alSym("fp"), []any{alSym("*"), alSym("start"), alSym("rb4")}},
					alSym("dim"),
					alSym("rb4"),
					alSym("cnt"),
					alSym("op"),
				},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("cnt")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("i1"),
							alSym("i64"),
							[]any{
								alSym("select"),
								[]any{alSym("<"), []any{alSym("+"), alSym("i"), 1}, alSym("cnt")},
								[]any{alSym("+"), alSym("i"), 1},
								alSym("i"),
							},
						},
						[]any{
							alSym("i2"),
							alSym("i64"),
							[]any{
								alSym("select"),
								[]any{alSym("<"), []any{alSym("+"), alSym("i"), 2}, alSym("cnt")},
								[]any{alSym("+"), alSym("i"), 2},
								alSym("i1"),
							},
						},
						[]any{
							alSym("i3"),
							alSym("i64"),
							[]any{
								alSym("select"),
								[]any{alSym("<"), []any{alSym("+"), alSym("i"), 3}, alSym("cnt")},
								[]any{alSym("+"), alSym("i"), 3},
								alSym("i2"),
							},
						},
						[]any{
							alSym("r0"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("idp")}, alSym("i"), 4, 0},
							},
						},
						[]any{
							alSym("r1"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("idp")}, alSym("i1"), 4, 0},
							},
						},
						[]any{
							alSym("r2"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("idp")}, alSym("i2"), 4, 0},
							},
						},
						[]any{
							alSym("r3"),
							alSym("i64"),
							[]any{
								alSym("sext"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("idp")}, alSym("i3"), 4, 0},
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
						[]any{
							alSym("pb"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("fp"), []any{alSym("*"), alSym("r1"), alSym("rb4")}},
							},
						},
						[]any{
							alSym("pc"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("fp"), []any{alSym("*"), alSym("r2"), alSym("rb4")}},
							},
						},
						[]any{
							alSym("pd"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("fp"), []any{alSym("*"), alSym("r3"), alSym("rb4")}},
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
						[]any{
							alSym("b0"),
							[]any{alSym("vec"), alSym("f32"), 8},
							[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
						},
						[]any{
							alSym("b1"),
							[]any{alSym("vec"), alSym("f32"), 8},
							[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
						},
						[]any{
							alSym("c0"),
							[]any{alSym("vec"), alSym("f32"), 8},
							[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
						},
						[]any{
							alSym("c1"),
							[]any{alSym("vec"), alSym("f32"), 8},
							[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
						},
						[]any{
							alSym("d0"),
							[]any{alSym("vec"), alSym("f32"), 8},
							[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
						},
						[]any{
							alSym("d1"),
							[]any{alSym("vec"), alSym("f32"), 8},
							[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 8}},
						},
						[]any{alSym("k"), alSym("i64"), 0},
						[]any{alSym("da"), alSym("f64"), []any{alSym("f"), 0.0}},
						[]any{alSym("db"), alSym("f64"), []any{alSym("f"), 0.0}},
						[]any{alSym("dc"), alSym("f64"), []any{alSym("f"), 0.0}},
						[]any{alSym("dd"), alSym("f64"), []any{alSym("f"), 0.0}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("lim16")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("q0"),
									[]any{alSym("vec"), alSym("f32"), 8},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pq"), 0},
								},
								[]any{
									alSym("q1"),
									[]any{alSym("vec"), alSym("f32"), 8},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pq"), 32},
								},
							},
							[]any{
								alSym("set!"),
								alSym("a0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
									alSym("q0"),
									alSym("a0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("a1"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 32},
									alSym("q1"),
									alSym("a1"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("b0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 0},
									alSym("q0"),
									alSym("b0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("b1"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 32},
									alSym("q1"),
									alSym("b1"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("c0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pc"), 0},
									alSym("q0"),
									alSym("c0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("c1"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pc"), 32},
									alSym("q1"),
									alSym("c1"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("d0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pd"), 0},
									alSym("q0"),
									alSym("d0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("d1"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pd"), 32},
									alSym("q1"),
									alSym("d1"),
								},
							},
						},
						[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 64}},
						[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 64}},
						[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 64}},
						[]any{alSym("set!"), alSym("pc"), []any{alSym("ptr+"), alSym("pc"), 64}},
						[]any{alSym("set!"), alSym("pd"), []any{alSym("ptr+"), alSym("pd"), 64}},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("dim")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("q0"),
									[]any{alSym("vec"), alSym("f32"), 8},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pq"), 0},
								},
							},
							[]any{
								alSym("set!"),
								alSym("a0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pa"), 0},
									alSym("q0"),
									alSym("a0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("b0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pb"), 0},
									alSym("q0"),
									alSym("b0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("c0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pc"), 0},
									alSym("q0"),
									alSym("c0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("d0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 8}, alSym("pd"), 0},
									alSym("q0"),
									alSym("d0"),
								},
							},
							[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 32}},
							[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 32}},
							[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 32}},
							[]any{alSym("set!"), alSym("pc"), []any{alSym("ptr+"), alSym("pc"), 32}},
							[]any{alSym("set!"), alSym("pd"), []any{alSym("ptr+"), alSym("pd"), 32}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sa"),
								[]any{alSym("vec"), alSym("f32"), 8},
								[]any{alSym("vadd"), alSym("a0"), alSym("a1")},
							},
							[]any{
								alSym("wa"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{
									alSym("vadd"),
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sa"), 0},
									},
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sa"), 1},
									},
								},
							},
							[]any{
								alSym("la"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wa"), 0},
							},
							[]any{
								alSym("ha"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wa"), 1},
							},
							[]any{
								alSym("sb"),
								[]any{alSym("vec"), alSym("f32"), 8},
								[]any{alSym("vadd"), alSym("b0"), alSym("b1")},
							},
							[]any{
								alSym("wb"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{
									alSym("vadd"),
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sb"), 0},
									},
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sb"), 1},
									},
								},
							},
							[]any{
								alSym("lb"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wb"), 0},
							},
							[]any{
								alSym("hb"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wb"), 1},
							},
							[]any{
								alSym("sc"),
								[]any{alSym("vec"), alSym("f32"), 8},
								[]any{alSym("vadd"), alSym("c0"), alSym("c1")},
							},
							[]any{
								alSym("wc"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{
									alSym("vadd"),
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sc"), 0},
									},
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sc"), 1},
									},
								},
							},
							[]any{
								alSym("lc"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wc"), 0},
							},
							[]any{
								alSym("hc"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wc"), 1},
							},
							[]any{
								alSym("sd"),
								[]any{alSym("vec"), alSym("f32"), 8},
								[]any{alSym("vadd"), alSym("d0"), alSym("d1")},
							},
							[]any{
								alSym("wd"),
								[]any{alSym("vec"), alSym("f64"), 4},
								[]any{
									alSym("vadd"),
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sd"), 0},
									},
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("f64"), 4},
										[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 4}, alSym("sd"), 1},
									},
								},
							},
							[]any{
								alSym("ld"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wd"), 0},
							},
							[]any{
								alSym("hd"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vget"), []any{alSym("vec"), alSym("f64"), 2}, alSym("wd"), 1},
							},
						},
						[]any{alSym("vzeroupper")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("hva"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{alSym("vadd"), alSym("la"), alSym("ha")},
								},
								[]any{
									alSym("hvb"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{alSym("vadd"), alSym("lb"), alSym("hb")},
								},
								[]any{
									alSym("hvc"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{alSym("vadd"), alSym("lc"), alSym("hc")},
								},
								[]any{
									alSym("hvd"),
									[]any{alSym("vec"), alSym("f64"), 2},
									[]any{alSym("vadd"), alSym("ld"), alSym("hd")},
								},
							},
							[]any{
								alSym("set!"),
								alSym("da"),
								[]any{
									alSym("fadd"),
									[]any{alSym("vget"), alSym("f64"), alSym("hva"), 0},
									[]any{alSym("vget"), alSym("f64"), alSym("hva"), 1},
								},
							},
							[]any{
								alSym("set!"),
								alSym("db"),
								[]any{
									alSym("fadd"),
									[]any{alSym("vget"), alSym("f64"), alSym("hvb"), 0},
									[]any{alSym("vget"), alSym("f64"), alSym("hvb"), 1},
								},
							},
							[]any{
								alSym("set!"),
								alSym("dc"),
								[]any{
									alSym("fadd"),
									[]any{alSym("vget"), alSym("f64"), alSym("hvc"), 0},
									[]any{alSym("vget"), alSym("f64"), alSym("hvc"), 1},
								},
							},
							[]any{
								alSym("set!"),
								alSym("dd"),
								[]any{
									alSym("fadd"),
									[]any{alSym("vget"), alSym("f64"), alSym("hvd"), 0},
									[]any{alSym("vget"), alSym("f64"), alSym("hvd"), 1},
								},
							},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("dim")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("qv"),
									alSym("f64"),
									[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pq"), 0}},
								},
							},
							[]any{
								alSym("set!"),
								alSym("da"),
								[]any{
									alSym("fadd"),
									alSym("da"),
									[]any{
										alSym("fmul"),
										alSym("qv"),
										[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pa"), 0}},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("db"),
								[]any{
									alSym("fadd"),
									alSym("db"),
									[]any{
										alSym("fmul"),
										alSym("qv"),
										[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pb"), 0}},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("dc"),
								[]any{
									alSym("fadd"),
									alSym("dc"),
									[]any{
										alSym("fmul"),
										alSym("qv"),
										[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pc"), 0}},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("dd"),
								[]any{
									alSym("fadd"),
									alSym("dd"),
									[]any{
										alSym("fmul"),
										alSym("qv"),
										[]any{alSym("f32->f64"), []any{alSym("load"), alSym("f32"), alSym("pd"), 0}},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 4}},
						[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 4}},
						[]any{alSym("set!"), alSym("pb"), []any{alSym("ptr+"), alSym("pb"), 4}},
						[]any{alSym("set!"), alSym("pc"), []any{alSym("ptr+"), alSym("pc"), 4}},
						[]any{alSym("set!"), alSym("pd"), []any{alSym("ptr+"), alSym("pd"), 4}},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{
						alSym("storex"),
						alSym("f64"),
						[]any{alSym("i64->ptr"), alSym("op")},
						alSym("i3"),
						8,
						0,
						alSym("dd"),
					},
					[]any{
						alSym("storex"),
						alSym("f64"),
						[]any{alSym("i64->ptr"), alSym("op")},
						alSym("i2"),
						8,
						0,
						alSym("dc"),
					},
					[]any{
						alSym("storex"),
						alSym("f64"),
						[]any{alSym("i64->ptr"), alSym("op")},
						alSym("i1"),
						8,
						0,
						alSym("db"),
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
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 4}},
				},
			},
			[]any{alSym("ret")},
		},
	}
}

// AArch64 NEON one-row gather-dot loop of rt_w1d_f32_dots (4 q accumulators = the 16 canonical lanes).
// local
func xaAirRtW1dF32DotsA64() any {
	return []any{
		alSym("aarch64"),
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("rb4"), alSym("i64"), []any{alSym("shl"), alSym("rs"), 2}},
				[]any{alSym("lim16"), alSym("i64"), []any{alSym("and"), alSym("dim"), -16}},
				[]any{alSym("i"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("cnt")},
				[]any{
					alSym("let*"),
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
						[]any{
							alSym("pa"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("fp"), []any{alSym("*"), alSym("r"), alSym("rb4")}},
							},
						},
						[]any{alSym("pq"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("qp")}},
						[]any{
							alSym("n0"),
							[]any{alSym("vec"), alSym("f32"), 4},
							[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 4}},
						},
						[]any{
							alSym("n1"),
							[]any{alSym("vec"), alSym("f32"), 4},
							[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 4}},
						},
						[]any{
							alSym("n2"),
							[]any{alSym("vec"), alSym("f32"), 4},
							[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 4}},
						},
						[]any{
							alSym("n3"),
							[]any{alSym("vec"), alSym("f32"), 4},
							[]any{alSym("vzero"), []any{alSym("vec"), alSym("f32"), 4}},
						},
						[]any{alSym("k"), alSym("i64"), 0},
						[]any{alSym("d"), alSym("f64"), []any{alSym("f"), 0.0}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("lim16")},
						[]any{
							alSym("set!"),
							alSym("n0"),
							[]any{
								alSym("vfma"),
								[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 0},
								[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pq"), 0},
								alSym("n0"),
							},
						},
						[]any{
							alSym("set!"),
							alSym("n1"),
							[]any{
								alSym("vfma"),
								[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 16},
								[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pq"), 16},
								alSym("n1"),
							},
						},
						[]any{
							alSym("set!"),
							alSym("n2"),
							[]any{
								alSym("vfma"),
								[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 32},
								[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pq"), 32},
								alSym("n2"),
							},
						},
						[]any{
							alSym("set!"),
							alSym("n3"),
							[]any{
								alSym("vfma"),
								[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 48},
								[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pq"), 48},
								alSym("n3"),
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
								alSym("n0"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 0},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pq"), 0},
									alSym("n0"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("n1"),
								[]any{
									alSym("vfma"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pa"), 16},
									[]any{alSym("vload"), []any{alSym("vec"), alSym("f32"), 4}, alSym("pq"), 16},
									alSym("n1"),
								},
							},
							[]any{alSym("set!"), alSym("pq"), []any{alSym("ptr+"), alSym("pq"), 32}},
							[]any{alSym("set!"), alSym("pa"), []any{alSym("ptr+"), alSym("pa"), 32}},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("lo"),
								[]any{alSym("vec"), alSym("f32"), 4},
								[]any{alSym("vadd"), alSym("n0"), alSym("n2")},
							},
							[]any{
								alSym("hi"),
								[]any{alSym("vec"), alSym("f32"), 4},
								[]any{alSym("vadd"), alSym("n1"), alSym("n3")},
							},
							[]any{
								alSym("w01"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{
									alSym("vadd"),
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 2}, alSym("lo"), 0},
									},
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 2}, alSym("hi"), 0},
									},
								},
							},
							[]any{
								alSym("w23"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{
									alSym("vadd"),
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 2}, alSym("lo"), 1},
									},
									[]any{
										alSym("vwiden"),
										[]any{alSym("vec"), alSym("f64"), 2},
										[]any{alSym("vget"), []any{alSym("vec"), alSym("f32"), 2}, alSym("hi"), 1},
									},
								},
							},
							[]any{
								alSym("h"),
								[]any{alSym("vec"), alSym("f64"), 2},
								[]any{alSym("vadd"), alSym("w01"), alSym("w23")},
							},
						},
						[]any{
							alSym("set!"),
							alSym("d"),
							[]any{
								alSym("fadd"),
								[]any{alSym("vget"), alSym("f64"), alSym("h"), 0},
								[]any{alSym("vget"), alSym("f64"), alSym("h"), 1},
							},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("dim")},
						[]any{
							alSym("set!"),
							alSym("d"),
							[]any{
								alSym("fadd"),
								alSym("d"),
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
						alSym("d"),
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
			[]any{alSym("ret")},
		},
	}
}

// Raw gather-dot driver: out[i] (f64 at op) = dot(q, row_i) over dim lanes for i < cnt, where row_i starts at
// fp + 4*rs*r with r = start + i (idp = 0) or the i32 lane idp[i]. Callers validate every row; it never allocates.
// local
func xaAirRtW1dF32Dots() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_f32_dots",
			[]any{
				[]any{alSym("qp"), alSym("i64")},
				[]any{alSym("fp"), alSym("i64")},
				[]any{alSym("dim"), alSym("i64")},
				[]any{alSym("rs"), alSym("i64")},
				[]any{alSym("idp"), alSym("i64")},
				[]any{alSym("start"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				xaAirRtW1dF32DotsX64(),
				xaAirRtW1dF32DotsWin(),
				xaAirRtW1dF32DotsA64(),
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("rb4"), alSym("i64"), []any{alSym("shl"), alSym("rs"), 2}},
							[]any{alSym("i"), alSym("i64"), 0},
						},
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
			},
		},
	}
}

// Argument checks shared by the f32 gather-dot builtins (1 = valid; otherwise the type or bounds error is raised).
// local
func xaAirRtW1dF32DotsChk() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_f32_dots_chk",
			[]any{
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("fl"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
				[]any{alSym("out"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wq"), alSym("i64"), []any{alSym("val->i64"), alSym("q")}},
					[]any{alSym("wf"), alSym("i64"), []any{alSym("val->i64"), alSym("fl")}},
					[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("dim_v")}},
					[]any{alSym("wr"), alSym("i64"), []any{alSym("val->i64"), alSym("rs_v")}},
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("cnt_v")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("out")}},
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
							[]any{alSym("or"), alSym("wd"), []any{alSym("or"), alSym("wr"), alSym("wc")}},
							7,
						},
						0,
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_num"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("dim"), alSym("i64"), []any{alSym("sar"), alSym("wd"), 3}},
						[]any{alSym("rs"), alSym("i64"), []any{alSym("sar"), alSym("wr"), 3}},
						[]any{alSym("cnt"), alSym("i64"), []any{alSym("sar"), alSym("wc"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("dim"), 0},
							[]any{
								alSym(">"),
								alSym("dim"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wq")}, 3},
							},
							[]any{alSym("<"), alSym("rs"), 0},
							[]any{
								alSym(">"),
								alSym("rs"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wf")}, 3},
							},
							[]any{alSym("<"), alSym("cnt"), 0},
							[]any{
								alSym(">"),
								alSym("cnt"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wo")}, 3},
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
							[]any{alSym("+"), 1, []any{alSym("*"), alSym("cnt"), []any{alSym("+"), alSym("dim"), 1}}},
						},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_f32_dot_ids_chk",
			[]any{
				[]any{alSym("fl"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("ids"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("ids")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("off_v")}},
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
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_i32v", alSym("wi")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wo"), 7}, 0},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_num"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("let*"),
					[]any{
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
							alSym("cnt"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
						},
						[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{
							alSym("flen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("fl")}},
								3,
							},
						},
						[]any{alSym("ip"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wi"), 11}}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("off"), 0},
							[]any{
								alSym(">"),
								alSym("off"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wi")}, 3},
							},
							[]any{
								alSym(">"),
								[]any{alSym("+"), alSym("off"), alSym("cnt")},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wi")}, 3},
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
									alSym("id"),
									alSym("i64"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{
											alSym("loadx"),
											alSym("i32"),
											alSym("ip"),
											[]any{alSym("+"), alSym("off"), alSym("i")},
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
									[]any{alSym("<"), alSym("id"), 0},
									[]any{
										alSym(">"),
										[]any{alSym("+"), []any{alSym("*"), alSym("id"), alSym("rs")}, alSym("dim")},
										alSym("flen"),
									},
								},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_f32_dot_rows_chk",
			[]any{
				[]any{alSym("fl"), alSym("val")},
				[]any{alSym("dim_v"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("start_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("start_v")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 0},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_num"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("let"),
					[]any{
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
							alSym("cnt"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
						},
						[]any{alSym("start"), alSym("i64"), []any{alSym("sar"), alSym("ws"), 3}},
						[]any{
							alSym("flen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("fl")}},
								3,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("start"), 0},
							[]any{alSym(">"), alSym("start"), alSym("flen")},
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("cnt"), 0},
								[]any{
									alSym(">"),
									[]any{
										alSym("+"),
										[]any{
											alSym("*"),
											[]any{alSym("-"), []any{alSym("+"), alSym("start"), alSym("cnt")}, 1},
											alSym("rs"),
										},
										alSym("dim"),
									},
									alSym("flen"),
								},
							},
						},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
	}
}

// Public f32 gather-dot builtins: copying (rt_b_*) and in-place FBIP (rt_fbip_*, unique out) forms.
// local
func xaAirRtW1dF32DotsPub() any {
	return append(
		xaAirRtW1dConcat(
			xaAirRtSubRows(
				[]any{
					[]any{
						alSym("routine"),
						alSym("__bnm__"),
						alSym("__params__"),
						alSym("->"),
						[]any{alSym("val")},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("call"),
									"rt_w1d_f32_dots_chk",
									alSym("q"),
									alSym("fl"),
									alSym("dim_v"),
									alSym("rs_v"),
									alSym("cnt_v"),
									alSym("out"),
								},
								0,
							},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("__chk2__"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("out")}},
										3,
									},
								},
								[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
								[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
							},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), alSym("p")},
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5}},
								alSym("totb"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("p")},
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
							},
							[]any{
								alSym("call-void"),
								"rt_w1d_f32_dots",
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("q")}, 11},
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("fl")}, 11},
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("dim_v")}, 3},
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rs_v")}, 3},
								alSym("__idp__"),
								alSym("__st__"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
								[]any{alSym("+"), alSym("p"), 16},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
						},
					},
					[]any{
						alSym("routine"),
						alSym("__fnm__"),
						alSym("__params__"),
						alSym("->"),
						[]any{alSym("val")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("out")}}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("out")}, 0},
								alSym("__fcall__"),
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("call"),
										"rt_w1d_f32_dots_chk",
										alSym("q"),
										alSym("fl"),
										alSym("dim_v"),
										alSym("rs_v"),
										alSym("cnt_v"),
										alSym("out"),
									},
									0,
								},
								[]any{alSym("ret"), []any{nil}},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("__chk2__"), 0}, []any{alSym("ret"), []any{nil}}},
							[]any{
								alSym("call-void"),
								"rt_w1d_f32_dots",
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("q")}, 11},
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("fl")}, 11},
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("dim_v")}, 3},
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rs_v")}, 3},
								alSym("__idp__"),
								alSym("__st__"),
								[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
								[]any{alSym("+"), alSym("wo"), 11},
							},
							[]any{alSym("ret"), alSym("out")},
						},
					},
				},
				[]any{
					alSym("__bnm__"),
					alSym("__fnm__"),
					alSym("__params__"),
					alSym("__chk2__"),
					alSym("__idp__"),
					alSym("__st__"),
					alSym("__fcall__"),
				},
				[]any{
					[]any{
						alSym("routine"),
						"rt_b_f32_vec_dot_batch",
						"rt_fbip_f32_vec_dot_batch",
						[]any{
							[]any{alSym("q"), alSym("val")},
							[]any{alSym("fl"), alSym("val")},
							[]any{alSym("dim_v"), alSym("val")},
							[]any{alSym("rs_v"), alSym("val")},
							[]any{alSym("ids"), alSym("val")},
							[]any{alSym("off_v"), alSym("val")},
							[]any{alSym("cnt_v"), alSym("val")},
							[]any{alSym("out"), alSym("val")},
						},
						[]any{
							alSym("call"),
							"rt_w1d_f32_dot_ids_chk",
							alSym("fl"),
							alSym("dim_v"),
							alSym("rs_v"),
							alSym("ids"),
							alSym("off_v"),
							alSym("cnt_v"),
						},
						[]any{
							alSym("+"),
							[]any{alSym("+"), []any{alSym("val->i64"), alSym("ids")}, 11},
							[]any{alSym("shl"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3}, 2},
						},
						0,
						[]any{
							alSym("tailcall"),
							"rt_b_f32_vec_dot_batch",
							alSym("q"),
							alSym("fl"),
							alSym("dim_v"),
							alSym("rs_v"),
							alSym("ids"),
							alSym("off_v"),
							alSym("cnt_v"),
							alSym("out"),
						},
					},
					[]any{
						alSym("routine"),
						"rt_b_f32_vec_dot_rows",
						"rt_fbip_f32_vec_dot_rows",
						[]any{
							[]any{alSym("q"), alSym("val")},
							[]any{alSym("fl"), alSym("val")},
							[]any{alSym("dim_v"), alSym("val")},
							[]any{alSym("rs_v"), alSym("val")},
							[]any{alSym("start_v"), alSym("val")},
							[]any{alSym("cnt_v"), alSym("val")},
							[]any{alSym("out"), alSym("val")},
						},
						[]any{
							alSym("call"),
							"rt_w1d_f32_dot_rows_chk",
							alSym("fl"),
							alSym("dim_v"),
							alSym("rs_v"),
							alSym("start_v"),
							alSym("cnt_v"),
						},
						0,
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("start_v")}, 3},
						[]any{
							alSym("tailcall"),
							"rt_b_f32_vec_dot_rows",
							alSym("q"),
							alSym("fl"),
							alSym("dim_v"),
							alSym("rs_v"),
							alSym("start_v"),
							alSym("cnt_v"),
							alSym("out"),
						},
					},
				},
				nil,
			),
		),
		[]any{
			[]any{
				alSym("routine"),
				"rt_b_f32_vec_dot_at",
				[]any{
					[]any{alSym("a"), alSym("val")},
					[]any{alSym("ao_v"), alSym("val")},
					[]any{alSym("b"), alSym("val")},
					[]any{alSym("bo_v"), alSym("val")},
					[]any{alSym("dim_v"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
						[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
						[]any{alSym("wao"), alSym("i64"), []any{alSym("val->i64"), alSym("ao_v")}},
						[]any{alSym("wbo"), alSym("i64"), []any{alSym("val->i64"), alSym("bo_v")}},
						[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("dim_v")}},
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
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("or"), alSym("wao"), []any{alSym("or"), alSym("wbo"), alSym("wd")}},
								7,
							},
							0,
						},
						[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("ao"), alSym("i64"), []any{alSym("sar"), alSym("wao"), 3}},
							[]any{alSym("bo"), alSym("i64"), []any{alSym("sar"), alSym("wbo"), 3}},
							[]any{alSym("dim"), alSym("i64"), []any{alSym("sar"), alSym("wd"), 3}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("ao"), 0},
								[]any{alSym("<"), alSym("bo"), 0},
								[]any{alSym("<"), alSym("dim"), 0},
								[]any{
									alSym(">"),
									alSym("ao"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 3},
								},
								[]any{
									alSym(">"),
									alSym("bo"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 3},
								},
								[]any{
									alSym(">"),
									[]any{alSym("+"), alSym("ao"), alSym("dim")},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 3},
								},
								[]any{
									alSym(">"),
									[]any{alSym("+"), alSym("bo"), alSym("dim")},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 3},
								},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("dim"), 1}},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("ys"), alSym("ptr"), []any{alSym("alloca"), 8}}},
							[]any{
								alSym("call-void"),
								"rt_w1d_f32_dots",
								[]any{alSym("+"), []any{alSym("+"), alSym("wa"), 11}, []any{alSym("shl"), alSym("ao"), 2}},
								[]any{alSym("+"), []any{alSym("+"), alSym("wb"), 11}, []any{alSym("shl"), alSym("bo"), 2}},
								alSym("dim"),
								alSym("dim"),
								0,
								0,
								1,
								[]any{alSym("ptr->i64"), alSym("ys")},
							},
							[]any{alSym("tailcall"), "rt_f64_box", []any{alSym("load"), alSym("f64"), alSym("ys"), 0}},
						},
					},
				},
			},
		},
	)
}

// The f32 gather-dot routine bundle (kernels, checks and public builtins).
// local
func xaAirRtW1dF32Gather() any {
	return xaAirRtW1dConcat(
		[]any{
			xaAirRtW1dF32DotScalar(),
			xaAirRtW1dF32Dots(),
			xaAirRtW1dF32DotsChk(),
			xaAirRtW1dF32DotsPub(),
		},
	)
}

// Float appends: the 8 little-endian IEEE-754 bytes of a number as f64, or the 4 of its single rounding, appended
// with strbuf-push-byte! ownership semantics (the shared form copies the builder, the rt_fbip_ form extends a
// writable unique builder in place).
// local
func xaAirRtW1dBytesPushf() any {
	return xaAirRtW1dConcat(
		[]any{
			[]any{
				[]any{
					alSym("routine"),
					"rt_w1d_strbuf_push_raw",
					[]any{
						[]any{alSym("sb"), alSym("val")},
						[]any{alSym("v"), alSym("i64")},
						[]any{alSym("k"), alSym("i64")},
						[]any{alSym("unique"), alSym("i64")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("out"), alSym("val")}, []any{alSym("n"), alSym("i64")}},
						[]any{alSym("call"), "rt_w1d_strbuf_reserve", alSym("sb"), alSym("k"), alSym("unique")},
						[]any{
							alSym("tailcall"),
							"rt_w1d_strbuf_word_commit",
							alSym("out"),
							alSym("v"),
							alSym("k"),
							alSym("n"),
						},
					},
				},
				[]any{
					alSym("routine"),
					"rt_w1d_strbuf_push_raw_fbip",
					[]any{
						[]any{alSym("sb"), alSym("val")},
						[]any{alSym("v"), alSym("i64")},
						[]any{alSym("k"), alSym("i64")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("sb")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 5},
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							},
							[]any{alSym("tailcall"), "rt_w1d_strbuf_push_raw", alSym("sb"), alSym("v"), alSym("k"), 1},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ws")}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("p"), -5}, 248},
									208,
								},
								[]any{alSym("tailcall"), "rt_w1d_strbuf_push_raw", alSym("sb"), alSym("v"), alSym("k"), 1},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 3}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("u>"),
											[]any{alSym("+"), alSym("n"), alSym("k")},
											[]any{alSym("load"), alSym("i64"), alSym("p"), 11},
										},
										[]any{alSym("=="), []any{alSym("call"), "rt_w1d_strbuf_writable", alSym("sb")}, 0},
									},
									[]any{alSym("tailcall"), "rt_w1d_strbuf_push_raw", alSym("sb"), alSym("v"), alSym("k"), 1},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_strbuf_word_commit",
									alSym("sb"),
									alSym("v"),
									alSym("k"),
									alSym("n"),
								},
							},
						},
					},
				},
			},
			xaAirRtSubRows(
				[]any{
					alSym("routine"),
					alSym("__nm__"),
					[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("x"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					alSym("__body__"),
				},
				[]any{alSym("__nm__"), alSym("__body__")},
				[]any{
					[]any{
						"rt_b_strbuf_push_f64",
						[]any{
							alSym("tailcall"),
							"rt_w1d_strbuf_push_raw",
							alSym("sb"),
							[]any{alSym("f64->bits"), []any{alSym("call"), "rt_w1d_val_to_f64", alSym("x")}},
							8,
							0,
						},
					},
					[]any{
						"rt_fbip_strbuf_push_f64",
						[]any{
							alSym("tailcall"),
							"rt_w1d_strbuf_push_raw_fbip",
							alSym("sb"),
							[]any{alSym("f64->bits"), []any{alSym("call"), "rt_w1d_val_to_f64", alSym("x")}},
							8,
						},
					},
				},
				nil,
			),
			[]any{
				[]any{
					alSym("routine"),
					"rt_w1d_f32_push_bits",
					[]any{[]any{alSym("x"), alSym("val")}},
					alSym("->"),
					[]any{alSym("i64")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), []any{alSym("val->i64"), alSym("x")}, 7}}},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 0}, []any{alSym("=="), alSym("tg"), 6}},
							[]any{
								alSym("ret"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("call"), "rt_w1d_val_to_f32_bits", alSym("x")}},
							},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("f32->bits"),
									[]any{alSym("f64->f32"), []any{alSym("call"), "rt_w1d_val_to_f64", alSym("x")}},
								},
							},
						},
					},
				},
			},
			xaAirRtSubRows(
				[]any{
					alSym("routine"),
					alSym("__nm__"),
					[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("x"), alSym("val")}},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					alSym("__body__"),
				},
				[]any{alSym("__nm__"), alSym("__body__")},
				[]any{
					[]any{
						"rt_b_strbuf_push_f32",
						[]any{
							alSym("tailcall"),
							"rt_w1d_strbuf_push_raw",
							alSym("sb"),
							[]any{alSym("call"), "rt_w1d_f32_push_bits", alSym("x")},
							4,
							0,
						},
					},
					[]any{
						"rt_fbip_strbuf_push_f32",
						[]any{
							alSym("tailcall"),
							"rt_w1d_strbuf_push_raw_fbip",
							alSym("sb"),
							[]any{alSym("call"), "rt_w1d_f32_push_bits", alSym("x")},
							4,
						},
					},
				},
				nil,
			),
		},
	)
}

// XXH32 and XXH64 of a checked string range: the shared entry checks and the XXH32 stripe loop over untagged
// 32-bit words (no tagging or allocation inside the loop, the same code on every target).
// local
func xaAirRtW1dBytesXxh32() any {
	return xaAirRtW1dConcat(
		[]any{
			[]any{
				[]any{
					alSym("routine"),
					"rt_w1d_xxh_entry",
					[]any{
						[]any{alSym("s"), alSym("val")},
						[]any{alSym("start"), alSym("val")},
						[]any{alSym("end"), alSym("val")},
						[]any{alSym("seed"), alSym("val")},
						[]any{alSym("mode"), alSym("i64")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
							[]any{
								alSym("ta"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("val->i64"), alSym("start")}, 7},
							},
							[]any{alSym("tb"), alSym("i64"), []any{alSym("and"), []any{alSym("val->i64"), alSym("end")}, 7}},
							[]any{
								alSym("tk"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("val->i64"), alSym("seed")}, 7},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
							[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("or"),
									[]any{alSym("and"), []any{alSym("!="), alSym("ta"), 0}, []any{alSym("!="), alSym("ta"), 6}},
									[]any{alSym("and"), []any{alSym("!="), alSym("tb"), 0}, []any{alSym("!="), alSym("tb"), 6}},
								},
								[]any{alSym("and"), []any{alSym("!="), alSym("tk"), 0}, []any{alSym("!="), alSym("tk"), 6}},
							},
							[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("or"), alSym("ta"), alSym("tb")}, 0},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("lo"),
									alSym("i64"),
									[]any{alSym("sar"), []any{alSym("val->i64"), alSym("start")}, 3},
								},
								[]any{alSym("hi"), alSym("i64"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("end")}, 3}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("lo"), 0},
										[]any{alSym("<"), alSym("hi"), alSym("lo")},
									},
									[]any{
										alSym(">"),
										alSym("hi"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
									},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("k"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("tk"), 0},
											[]any{alSym("sar"), []any{alSym("val->i64"), alSym("seed")}, 3},
											[]any{alSym("call"), "rt_w1d_val_to_low_u64", alSym("seed")},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
									[]any{
										alSym("call-void"),
										"rt_w1d_sb_charge",
										[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("-"), alSym("hi"), alSym("lo")}, 6}},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("p"),
											alSym("ptr"),
											[]any{
												alSym("i64->ptr"),
												[]any{alSym("+"), []any{alSym("val->i64"), alSym("s")}, []any{alSym("+"), alSym("lo"), 14}},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("mode"), 0},
										[]any{
											alSym("ret"),
											[]any{
												alSym("fix-word"),
												[]any{
													alSym("shl"),
													[]any{
														alSym("call"),
														"rt_w1d_xxh32_core",
														alSym("p"),
														[]any{alSym("-"), alSym("hi"), alSym("lo")},
														[]any{alSym("and"), alSym("k"), 4294967295},
													},
													3,
												},
											},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("h"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_w1d_xxh64_core",
													alSym("p"),
													[]any{alSym("-"), alSym("hi"), alSym("lo")},
													alSym("k"),
													-7046029288634856825,
													-4417276706812531889,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("mode"), 2},
											[]any{
												alSym("ret"),
												[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("and"), alSym("h"), 4294967295}, 3}},
											},
										},
										[]any{alSym("tailcall"), "rt_w1d_u64_to_val", alSym("h")},
									},
								},
							},
						},
					},
				},
			},
			xaAirRtSubRows(
				[]any{
					alSym("routine"),
					alSym("__nm__"),
					[]any{
						[]any{alSym("s"), alSym("val")},
						[]any{alSym("start"), alSym("val")},
						[]any{alSym("end"), alSym("val")},
						[]any{alSym("seed"), alSym("val")},
					},
					alSym("->"),
					[]any{alSym("val")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("tailcall"),
						"rt_w1d_xxh_entry",
						alSym("s"),
						alSym("start"),
						alSym("end"),
						alSym("seed"),
						alSym("__mode__"),
					},
				},
				[]any{alSym("__nm__"), alSym("__mode__")},
				[]any{
					[]any{alSym("routine"), "rt_b_bytes_xxh32", 0},
					[]any{alSym("routine"), "rt_b_bytes_xxh64", 1},
					[]any{alSym("routine"), "rt_b_bytes_xxh64_low", 2},
				},
				nil,
			),
			[]any{
				[]any{
					alSym("routine"),
					"rt_w1d_xxh32_core",
					[]any{
						[]any{alSym("p"), alSym("ptr")},
						[]any{alSym("n"), alSym("i64")},
						[]any{alSym("k"), alSym("i64")},
					},
					alSym("->"),
					[]any{alSym("i64")},
					[]any{alSym("attrs"), alSym("noguard")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("h"), alSym("i64"), []any{alSym("+"), alSym("k"), 374761393}},
							[]any{alSym("q"), alSym("ptr"), alSym("p")},
							[]any{alSym("m"), alSym("i64"), alSym("n")},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("n"), 16},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("v1"), alSym("i64"), []any{alSym("+"), alSym("k"), 606290984}},
									[]any{alSym("v2"), alSym("i64"), []any{alSym("+"), alSym("k"), 2246822519}},
									[]any{alSym("v3"), alSym("i64"), alSym("k")},
									[]any{alSym("v4"), alSym("i64"), []any{alSym("+"), alSym("k"), 1640531535}},
									[]any{alSym("c"), alSym("i64"), []any{alSym("shr"), alSym("n"), 4}},
								},
								[]any{
									alSym("while"),
									[]any{alSym(">"), alSym("c"), 0},
									[]any{
										alSym("set!"),
										alSym("v1"),
										[]any{
											alSym("*"),
											[]any{
												alSym("rotr32"),
												[]any{
													alSym("+"),
													alSym("v1"),
													[]any{
														alSym("*"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("q"), 0}},
														-2048144777,
													},
												},
												19,
											},
											-1640531535,
										},
									},
									[]any{
										alSym("set!"),
										alSym("v2"),
										[]any{
											alSym("*"),
											[]any{
												alSym("rotr32"),
												[]any{
													alSym("+"),
													alSym("v2"),
													[]any{
														alSym("*"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("q"), 4}},
														-2048144777,
													},
												},
												19,
											},
											-1640531535,
										},
									},
									[]any{
										alSym("set!"),
										alSym("v3"),
										[]any{
											alSym("*"),
											[]any{
												alSym("rotr32"),
												[]any{
													alSym("+"),
													alSym("v3"),
													[]any{
														alSym("*"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("q"), 8}},
														-2048144777,
													},
												},
												19,
											},
											-1640531535,
										},
									},
									[]any{
										alSym("set!"),
										alSym("v4"),
										[]any{
											alSym("*"),
											[]any{
												alSym("rotr32"),
												[]any{
													alSym("+"),
													alSym("v4"),
													[]any{
														alSym("*"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("q"), 12}},
														-2048144777,
													},
												},
												19,
											},
											-1640531535,
										},
									},
									[]any{alSym("set!"), alSym("q"), []any{alSym("ptr+"), alSym("q"), 16}},
									[]any{alSym("set!"), alSym("c"), []any{alSym("-"), alSym("c"), 1}},
								},
								[]any{
									alSym("set!"),
									alSym("h"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{alSym("rotr32"), alSym("v1"), 31},
											[]any{alSym("rotr32"), alSym("v2"), 25},
										},
										[]any{
											alSym("+"),
											[]any{alSym("rotr32"), alSym("v3"), 20},
											[]any{alSym("rotr32"), alSym("v4"), 14},
										},
									},
								},
								[]any{alSym("set!"), alSym("m"), []any{alSym("and"), alSym("n"), 15}},
							},
						},
						[]any{alSym("set!"), alSym("h"), []any{alSym("+"), alSym("h"), alSym("n")}},
						[]any{
							alSym("while"),
							[]any{alSym(">="), alSym("m"), 4},
							[]any{
								alSym("set!"),
								alSym("h"),
								[]any{
									alSym("*"),
									[]any{
										alSym("rotr32"),
										[]any{
											alSym("+"),
											alSym("h"),
											[]any{
												alSym("*"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("q"), 0}},
												-1028477379,
											},
										},
										15,
									},
									668265263,
								},
							},
							[]any{alSym("set!"), alSym("q"), []any{alSym("ptr+"), alSym("q"), 4}},
							[]any{alSym("set!"), alSym("m"), []any{alSym("-"), alSym("m"), 4}},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("m"), 0},
							[]any{
								alSym("set!"),
								alSym("h"),
								[]any{
									alSym("*"),
									[]any{
										alSym("rotr32"),
										[]any{
											alSym("+"),
											alSym("h"),
											[]any{
												alSym("*"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 0}},
												374761393,
											},
										},
										21,
									},
									-1640531535,
								},
							},
							[]any{alSym("set!"), alSym("q"), []any{alSym("ptr+"), alSym("q"), 1}},
							[]any{alSym("set!"), alSym("m"), []any{alSym("-"), alSym("m"), 1}},
						},
						[]any{alSym("set!"), alSym("h"), []any{alSym("and"), alSym("h"), 4294967295}},
						[]any{
							alSym("set!"),
							alSym("h"),
							[]any{
								alSym("and"),
								[]any{
									alSym("*"),
									[]any{alSym("xor"), alSym("h"), []any{alSym("shr"), alSym("h"), 15}},
									-2048144777,
								},
								4294967295,
							},
						},
						[]any{
							alSym("set!"),
							alSym("h"),
							[]any{
								alSym("and"),
								[]any{
									alSym("*"),
									[]any{alSym("xor"), alSym("h"), []any{alSym("shr"), alSym("h"), 13}},
									-1028477379,
								},
								4294967295,
							},
						},
						[]any{alSym("ret"), []any{alSym("xor"), alSym("h"), []any{alSym("shr"), alSym("h"), 16}}},
					},
				},
			},
		},
	)
}

// XXH64 stripe loop over untagged 64-bit words (wrapping multiplies and rotates, no allocation or call).
// local
func xaAirRtW1dBytesXxh64() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_xxh64_core",
			[]any{
				[]any{alSym("p"), alSym("ptr")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("k"), alSym("i64")},
				[]any{alSym("p1"), alSym("i64")},
				[]any{alSym("p2"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("h"), alSym("i64"), []any{alSym("+"), alSym("k"), 2870177450012600261}},
					[]any{alSym("q"), alSym("ptr"), alSym("p")},
					[]any{alSym("m"), alSym("i64"), alSym("n")},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("n"), 32},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("v1"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), alSym("k"), alSym("p1")}, alSym("p2")},
							},
							[]any{alSym("v2"), alSym("i64"), []any{alSym("+"), alSym("k"), alSym("p2")}},
							[]any{alSym("v3"), alSym("i64"), alSym("k")},
							[]any{alSym("v4"), alSym("i64"), []any{alSym("-"), alSym("k"), alSym("p1")}},
							[]any{alSym("c"), alSym("i64"), []any{alSym("shr"), alSym("n"), 6}},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("c"), 0},
							[]any{
								alSym("set!"),
								alSym("v1"),
								[]any{
									alSym("+"),
									alSym("v1"),
									[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("q"), 0}, alSym("p2")},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{true, alSym("i64"), []any{alSym("shr"), alSym("v1"), 33}}},
								[]any{
									alSym("set!"),
									alSym("v1"),
									[]any{alSym("*"), []any{alSym("or"), []any{alSym("shl"), alSym("v1"), 31}, true}, alSym("p1")},
								},
							},
							[]any{
								alSym("set!"),
								alSym("v2"),
								[]any{
									alSym("+"),
									alSym("v2"),
									[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("q"), 8}, alSym("p2")},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{true, alSym("i64"), []any{alSym("shr"), alSym("v2"), 33}}},
								[]any{
									alSym("set!"),
									alSym("v2"),
									[]any{alSym("*"), []any{alSym("or"), []any{alSym("shl"), alSym("v2"), 31}, true}, alSym("p1")},
								},
							},
							[]any{
								alSym("set!"),
								alSym("v3"),
								[]any{
									alSym("+"),
									alSym("v3"),
									[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("q"), 16}, alSym("p2")},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{true, alSym("i64"), []any{alSym("shr"), alSym("v3"), 33}}},
								[]any{
									alSym("set!"),
									alSym("v3"),
									[]any{alSym("*"), []any{alSym("or"), []any{alSym("shl"), alSym("v3"), 31}, true}, alSym("p1")},
								},
							},
							[]any{
								alSym("set!"),
								alSym("v4"),
								[]any{
									alSym("+"),
									alSym("v4"),
									[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("q"), 24}, alSym("p2")},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{true, alSym("i64"), []any{alSym("shr"), alSym("v4"), 33}}},
								[]any{
									alSym("set!"),
									alSym("v4"),
									[]any{alSym("*"), []any{alSym("or"), []any{alSym("shl"), alSym("v4"), 31}, true}, alSym("p1")},
								},
							},
							[]any{
								alSym("set!"),
								alSym("v1"),
								[]any{
									alSym("+"),
									alSym("v1"),
									[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("q"), 32}, alSym("p2")},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{true, alSym("i64"), []any{alSym("shr"), alSym("v1"), 33}}},
								[]any{
									alSym("set!"),
									alSym("v1"),
									[]any{alSym("*"), []any{alSym("or"), []any{alSym("shl"), alSym("v1"), 31}, true}, alSym("p1")},
								},
							},
							[]any{
								alSym("set!"),
								alSym("v2"),
								[]any{
									alSym("+"),
									alSym("v2"),
									[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("q"), 40}, alSym("p2")},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{true, alSym("i64"), []any{alSym("shr"), alSym("v2"), 33}}},
								[]any{
									alSym("set!"),
									alSym("v2"),
									[]any{alSym("*"), []any{alSym("or"), []any{alSym("shl"), alSym("v2"), 31}, true}, alSym("p1")},
								},
							},
							[]any{
								alSym("set!"),
								alSym("v3"),
								[]any{
									alSym("+"),
									alSym("v3"),
									[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("q"), 48}, alSym("p2")},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{true, alSym("i64"), []any{alSym("shr"), alSym("v3"), 33}}},
								[]any{
									alSym("set!"),
									alSym("v3"),
									[]any{alSym("*"), []any{alSym("or"), []any{alSym("shl"), alSym("v3"), 31}, true}, alSym("p1")},
								},
							},
							[]any{
								alSym("set!"),
								alSym("v4"),
								[]any{
									alSym("+"),
									alSym("v4"),
									[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("q"), 56}, alSym("p2")},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{true, alSym("i64"), []any{alSym("shr"), alSym("v4"), 33}}},
								[]any{
									alSym("set!"),
									alSym("v4"),
									[]any{alSym("*"), []any{alSym("or"), []any{alSym("shl"), alSym("v4"), 31}, true}, alSym("p1")},
								},
							},
							[]any{alSym("set!"), alSym("q"), []any{alSym("ptr+"), alSym("q"), 64}},
							[]any{alSym("set!"), alSym("c"), []any{alSym("-"), alSym("c"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("n"), 32}, 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("v1"),
									[]any{
										alSym("+"),
										alSym("v1"),
										[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("q"), 0}, alSym("p2")},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{true, alSym("i64"), []any{alSym("shr"), alSym("v1"), 33}}},
									[]any{
										alSym("set!"),
										alSym("v1"),
										[]any{alSym("*"), []any{alSym("or"), []any{alSym("shl"), alSym("v1"), 31}, true}, alSym("p1")},
									},
								},
								[]any{
									alSym("set!"),
									alSym("v2"),
									[]any{
										alSym("+"),
										alSym("v2"),
										[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("q"), 8}, alSym("p2")},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{true, alSym("i64"), []any{alSym("shr"), alSym("v2"), 33}}},
									[]any{
										alSym("set!"),
										alSym("v2"),
										[]any{alSym("*"), []any{alSym("or"), []any{alSym("shl"), alSym("v2"), 31}, true}, alSym("p1")},
									},
								},
								[]any{
									alSym("set!"),
									alSym("v3"),
									[]any{
										alSym("+"),
										alSym("v3"),
										[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("q"), 16}, alSym("p2")},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{true, alSym("i64"), []any{alSym("shr"), alSym("v3"), 33}}},
									[]any{
										alSym("set!"),
										alSym("v3"),
										[]any{alSym("*"), []any{alSym("or"), []any{alSym("shl"), alSym("v3"), 31}, true}, alSym("p1")},
									},
								},
								[]any{
									alSym("set!"),
									alSym("v4"),
									[]any{
										alSym("+"),
										alSym("v4"),
										[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("q"), 24}, alSym("p2")},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{true, alSym("i64"), []any{alSym("shr"), alSym("v4"), 33}}},
									[]any{
										alSym("set!"),
										alSym("v4"),
										[]any{alSym("*"), []any{alSym("or"), []any{alSym("shl"), alSym("v4"), 31}, true}, alSym("p1")},
									},
								},
								[]any{alSym("set!"), alSym("q"), []any{alSym("ptr+"), alSym("q"), 32}},
							},
						},
						[]any{
							alSym("set!"),
							alSym("h"),
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									[]any{alSym("or"), []any{alSym("shl"), alSym("v1"), 1}, []any{alSym("shr"), alSym("v1"), 63}},
									[]any{alSym("or"), []any{alSym("shl"), alSym("v2"), 7}, []any{alSym("shr"), alSym("v2"), 57}},
								},
								[]any{
									alSym("+"),
									[]any{alSym("or"), []any{alSym("shl"), alSym("v3"), 12}, []any{alSym("shr"), alSym("v3"), 52}},
									[]any{alSym("or"), []any{alSym("shl"), alSym("v4"), 18}, []any{alSym("shr"), alSym("v4"), 46}},
								},
							},
						},
						[]any{alSym("set!"), alSym("v1"), []any{alSym("*"), alSym("v1"), alSym("p2")}},
						[]any{
							alSym("set!"),
							alSym("h"),
							[]any{
								alSym("+"),
								[]any{
									alSym("*"),
									[]any{
										alSym("xor"),
										alSym("h"),
										[]any{
											alSym("*"),
											[]any{alSym("or"), []any{alSym("shl"), alSym("v1"), 31}, []any{alSym("shr"), alSym("v1"), 33}},
											alSym("p1"),
										},
									},
									alSym("p1"),
								},
								-8796714831421723037,
							},
						},
						[]any{alSym("set!"), alSym("v2"), []any{alSym("*"), alSym("v2"), alSym("p2")}},
						[]any{
							alSym("set!"),
							alSym("h"),
							[]any{
								alSym("+"),
								[]any{
									alSym("*"),
									[]any{
										alSym("xor"),
										alSym("h"),
										[]any{
											alSym("*"),
											[]any{alSym("or"), []any{alSym("shl"), alSym("v2"), 31}, []any{alSym("shr"), alSym("v2"), 33}},
											alSym("p1"),
										},
									},
									alSym("p1"),
								},
								-8796714831421723037,
							},
						},
						[]any{alSym("set!"), alSym("v3"), []any{alSym("*"), alSym("v3"), alSym("p2")}},
						[]any{
							alSym("set!"),
							alSym("h"),
							[]any{
								alSym("+"),
								[]any{
									alSym("*"),
									[]any{
										alSym("xor"),
										alSym("h"),
										[]any{
											alSym("*"),
											[]any{alSym("or"), []any{alSym("shl"), alSym("v3"), 31}, []any{alSym("shr"), alSym("v3"), 33}},
											alSym("p1"),
										},
									},
									alSym("p1"),
								},
								-8796714831421723037,
							},
						},
						[]any{alSym("set!"), alSym("v4"), []any{alSym("*"), alSym("v4"), alSym("p2")}},
						[]any{
							alSym("set!"),
							alSym("h"),
							[]any{
								alSym("+"),
								[]any{
									alSym("*"),
									[]any{
										alSym("xor"),
										alSym("h"),
										[]any{
											alSym("*"),
											[]any{alSym("or"), []any{alSym("shl"), alSym("v4"), 31}, []any{alSym("shr"), alSym("v4"), 33}},
											alSym("p1"),
										},
									},
									alSym("p1"),
								},
								-8796714831421723037,
							},
						},
						[]any{alSym("set!"), alSym("m"), []any{alSym("and"), alSym("n"), 31}},
					},
				},
				[]any{alSym("set!"), alSym("h"), []any{alSym("+"), alSym("h"), alSym("n")}},
				[]any{
					alSym("while"),
					[]any{alSym(">="), alSym("m"), 8},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("w"),
								alSym("i64"),
								[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("q"), 0}, alSym("p2")},
							},
						},
						[]any{
							alSym("set!"),
							alSym("h"),
							[]any{
								alSym("xor"),
								alSym("h"),
								[]any{
									alSym("*"),
									[]any{alSym("or"), []any{alSym("shl"), alSym("w"), 31}, []any{alSym("shr"), alSym("w"), 33}},
									alSym("p1"),
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("h"),
							[]any{
								alSym("+"),
								[]any{
									alSym("*"),
									[]any{alSym("or"), []any{alSym("shl"), alSym("h"), 27}, []any{alSym("shr"), alSym("h"), 37}},
									alSym("p1"),
								},
								-8796714831421723037,
							},
						},
					},
					[]any{alSym("set!"), alSym("q"), []any{alSym("ptr+"), alSym("q"), 8}},
					[]any{alSym("set!"), alSym("m"), []any{alSym("-"), alSym("m"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("m"), 4},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("h"),
							[]any{
								alSym("xor"),
								alSym("h"),
								[]any{
									alSym("*"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("q"), 0}},
									alSym("p1"),
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("h"),
							[]any{
								alSym("+"),
								[]any{
									alSym("*"),
									[]any{alSym("or"), []any{alSym("shl"), alSym("h"), 23}, []any{alSym("shr"), alSym("h"), 41}},
									alSym("p2"),
								},
								1609587929392839161,
							},
						},
						[]any{alSym("set!"), alSym("q"), []any{alSym("ptr+"), alSym("q"), 4}},
						[]any{alSym("set!"), alSym("m"), []any{alSym("-"), alSym("m"), 4}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("m"), 0},
					[]any{
						alSym("set!"),
						alSym("h"),
						[]any{
							alSym("xor"),
							alSym("h"),
							[]any{
								alSym("*"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("q"), 0}},
								2870177450012600261,
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("h"),
						[]any{
							alSym("*"),
							[]any{alSym("or"), []any{alSym("shl"), alSym("h"), 11}, []any{alSym("shr"), alSym("h"), 53}},
							alSym("p1"),
						},
					},
					[]any{alSym("set!"), alSym("q"), []any{alSym("ptr+"), alSym("q"), 1}},
					[]any{alSym("set!"), alSym("m"), []any{alSym("-"), alSym("m"), 1}},
				},
				[]any{
					alSym("set!"),
					alSym("h"),
					[]any{
						alSym("*"),
						[]any{alSym("xor"), alSym("h"), []any{alSym("shr"), alSym("h"), 33}},
						alSym("p2"),
					},
				},
				[]any{
					alSym("set!"),
					alSym("h"),
					[]any{
						alSym("*"),
						[]any{alSym("xor"), alSym("h"), []any{alSym("shr"), alSym("h"), 29}},
						1609587929392839161,
					},
				},
				[]any{alSym("ret"), []any{alSym("xor"), alSym("h"), []any{alSym("shr"), alSym("h"), 32}}},
			},
		},
	}
}

// Returns Wave 1 Data raw byte-buffer routines for little-endian integer packing/patching,
// word-at-a-time byte scanning, whitespace/atom skipping, and binary file output.
func xaAirRtW1dBytesRoutines() any {
	return xaAirRtW1dBytesExpand(
		xaAirRtW1dConcat(
			[]any{
				xaAirRtW1dBytesPart01(),
				xaAirRtW1dBytesPart02(),
				xaAirRtW1dBytesWord(),
				xaAirRtW1dBytesWord2(),
				xaAirRtW1dBytesXxh32(),
				xaAirRtW1dBytesXxh64(),
				xaAirRtW1dBytesPushf(),
				xaAirRtW1dBytesPart03(),
				xaAirRtW1dBytesPart04(),
				xaAirRtW1dBytesPart05(),
				xaAirRtW1dBytesPart06(),
				xaAirRtW1dBytesPart07b(),
				xaAirRtW1dBytesPart08a(),
				xaAirRtW1dBytesPart08b(),
				xaAirRtW1dBytesPart09(),
				xaAirRtW1dBytesPart10(),
				xaAirRtW1dBytesPart11(),
				xaAirRtW1dBytesPart12(),
				xaAirRtW1dBytesPart13(),
				xaAirRtW1dBytesBackref(),
				xaAirRtW1dBytesCrcPvec(),
				xaAirRtW1dPvecFma(),
				xaAirRtW1dPvecSel2(),
				xaAirRtW1dPvecMask(),
				xaAirRtW1dPvecMaskF64(),
				xaAirRtW1dPvecMaskDot(),
				xaAirRtW1dF32Gather(),
			},
		),
	)
}

