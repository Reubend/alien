// [Alien pure view (go) | 16 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }
func alList(xs ...any) []any { return xs }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }

// Wave 1 numeric routines rt_err_f64_int through rt_w1n_alloc_big_raw_slow (part 1 of 14 of xa-air-rt-w1n-big-routines).
// local
func xaAirRtW1nBigPart1() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_err_f64_int",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_f64_int"}},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_fatal_sb_mem",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 424}},
				0,
				1,
			},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1n_sb_mem"}},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_ws_prefix",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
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
								alSym("c"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("buf")}, alSym("i")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("c"), 32},
								[]any{alSym("!="), alSym("c"), 10},
								[]any{alSym("!="), alSym("c"), 9},
								[]any{alSym("!="), alSym("c"), 13},
							},
							[]any{alSym("break")},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), alSym("i")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_s2n_ws_fuel",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("call-void"),
				"rt_w1n_sb_charge",
				[]any{alSym("+"), []any{alSym("call"), "rt_w1n_ws_prefix", alSym("buf"), alSym("n")}, 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_sb_charge",
			[]any{[]any{alSym("cost"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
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
								alSym("cur"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 328}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("cur"), alSym("cost")},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 328}},
									0,
									-1,
								},
								[]any{alSym("call-void"), "rt_sandbox_fuel_err"},
								[]any{alSym("ret")},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 328}},
							0,
							[]any{alSym("-"), alSym("cur"), alSym("cost")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_alloc_big",
			[]any{[]any{alSym("nlimbs"), alSym("i64")}, []any{alSym("sign"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("u<="), alSym("nlimbs"), 4},
					[]any{alSym("u>="), alSym("nlimbs"), 1},
					[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("totb"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), []any{alSym("shl"), alSym("nlimbs"), 2}, 31}, -8},
						},
						[]any{alSym("p"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("p"), alSym("totb")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u>="), alSym("end"), alSym("p")},
							[]any{alSym("u<="), alSym("end"), []any{alSym("hl-get")}},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}}},
							[]any{alSym("hp-set"), alSym("end")},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("pp"),
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 48},
							},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("sign")},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, alSym("nlimbs")},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 24, 0},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("nlimbs"), 2},
								[]any{alSym("store"), alSym("i64"), alSym("pp"), 32, 0},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 6}}},
						},
					},
				},
			},
			[]any{alSym("tailcall"), "rt_w1n_alloc_big_slow", alSym("nlimbs"), alSym("sign")},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_alloc_big_slow",
			[]any{[]any{alSym("nlimbs"), alSym("i64")}, []any{alSym("sign"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("nlimbs"), 0},
					[]any{alSym(">"), alSym("nlimbs"), 134217720},
				},
				[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym(">"), alSym("nlimbs"), 4096},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_w1n_fatal_sb_mem"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("totb"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), []any{alSym("shl"), alSym("nlimbs"), 2}, 31}, -8},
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
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, alSym("nlimbs")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("off"), alSym("i64"), 24}},
					[]any{
						alSym("while"),
						[]any{alSym("u<"), alSym("off"), alSym("totb")},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("off")}},
							0,
							0,
						},
						[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), 8}},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 6}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_alloc_big_raw",
			[]any{[]any{alSym("nlimbs"), alSym("i64")}, []any{alSym("sign"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("u<="), alSym("nlimbs"), 4},
					[]any{alSym("u>"), alSym("nlimbs"), 134217720},
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				},
				[]any{alSym("tailcall"), "rt_alloc_big", alSym("nlimbs"), alSym("sign")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("totb"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), []any{alSym("shl"), alSym("nlimbs"), 2}, 31}, -8},
					},
					[]any{alSym("p"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("p"), alSym("totb")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("u>="), alSym("end"), alSym("p")},
						[]any{alSym("u<="), alSym("end"), []any{alSym("hl-get")}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}}},
						[]any{alSym("hp-set"), alSym("end")},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("pp"),
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 48},
						},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("sign")},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, alSym("nlimbs")},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 6}}},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1n_alloc_big_raw_slow",
					alSym("totb"),
					alSym("nlimbs"),
					alSym("sign"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_alloc_big_raw_slow",
			[]any{
				[]any{alSym("totb"), alSym("i64")},
				[]any{alSym("nlimbs"), alSym("i64")},
				[]any{alSym("sign"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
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
					[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 48},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("sign")},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, alSym("nlimbs")},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("-"), alSym("totb"), 8}, 0},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 6}}},
			},
		},
	}
}

// Wave 1 numeric routines rt_big_norm through rt_val_to_i64_checked (part 2 of 14 of xa-air-rt-w1n-big-routines).
// local
func xaAirRtW1nBigPart2() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_big_norm",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 0},
					[]any{alSym("ret"), alSym("x")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), 6}},
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 16},
						},
						[]any{
							alSym("limbs_p"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 24}},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("top"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i32"),
											alSym("limbs_p"),
											[]any{alSym("*"), []any{alSym("-"), alSym("n"), 1}, 4},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("top"), 0},
								[]any{alSym("break")},
								[]any{alSym("set!"), alSym("n"), []any{alSym("-"), alSym("n"), 1}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("n"), 0},
						[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 16, alSym("n")},
					[]any{alSym("if"), []any{alSym(">"), alSym("n"), 2}, []any{alSym("ret"), alSym("x")}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("u"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("limbs_p"), 0}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("n"), 2},
							[]any{
								alSym("set!"),
								alSym("u"),
								[]any{
									alSym("or"),
									alSym("u"),
									[]any{
										alSym("shl"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("limbs_p"), 4}},
										32,
									},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sign"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("sign"), 0},
								[]any{
									alSym("if"),
									[]any{alSym("u<="), alSym("u"), 1152921504606846975},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("u"), 3}}},
									[]any{alSym("ret"), alSym("x")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u<="), alSym("u"), 1152921504606846976},
									[]any{
										alSym("ret"),
										[]any{alSym("i64->val"), []any{alSym("shl"), []any{alSym("-"), 0, alSym("u")}, 3}},
									},
									[]any{alSym("ret"), alSym("x")},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_to_big",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 6}, []any{alSym("ret"), alSym("x")}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("tg"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("v"), alSym("i64"), []any{alSym("sar"), alSym("w"), 3}},
						[]any{alSym("sign"), alSym("i64"), []any{alSym("if"), []any{alSym("<"), alSym("v"), 0}, -1, 1}},
						[]any{
							alSym("u"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("v"), 0},
								[]any{alSym("-"), 0, alSym("v")},
								alSym("v"),
							},
						},
						[]any{alSym("hi"), alSym("i64"), []any{alSym("shr"), alSym("u"), 32}},
						[]any{alSym("nl"), alSym("i64"), []any{alSym("if"), []any{alSym("=="), alSym("hi"), 0}, 1, 2}},
						[]any{
							alSym("b"),
							alSym("val"),
							[]any{alSym("call"), "rt_alloc_big", alSym("nl"), alSym("sign")},
						},
						[]any{alSym("bo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 6}},
						[]any{alSym("lp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("bo"), 24}}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("lp"),
						0,
						[]any{alSym("trunc"), alSym("i32"), alSym("u")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("nl"), 2},
						[]any{
							alSym("store"),
							alSym("i32"),
							alSym("lp"),
							4,
							[]any{alSym("trunc"), alSym("i32"), alSym("hi")},
						},
					},
					[]any{alSym("ret"), alSym("b")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_u64_to_val",
			[]any{[]any{alSym("x"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u<="), alSym("x"), 1152921504606846975},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("x"), 3}}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("b"), alSym("val"), []any{alSym("call"), "rt_alloc_big", 2, 1}},
					[]any{alSym("bo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 6}},
					[]any{alSym("lp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("bo"), 24}}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("lp"),
					0,
					[]any{alSym("trunc"), alSym("i32"), alSym("x")},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("lp"),
					4,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("shr"), alSym("x"), 32}},
				},
				[]any{alSym("ret"), alSym("b")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_i64_to_val",
			[]any{[]any{alSym("x"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym(">="), alSym("x"), -1152921504606846976},
					[]any{alSym("<="), alSym("x"), 1152921504606846975},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("x"), 3}}},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("x"), 1152921504606846975},
				[]any{alSym("tailcall"), "rt_u64_to_val", alSym("x")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("u"), alSym("i64"), []any{alSym("-"), 0, alSym("x")}},
					[]any{alSym("b"), alSym("val"), []any{alSym("call"), "rt_alloc_big", 2, -1}},
					[]any{alSym("bo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 6}},
					[]any{alSym("lp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("bo"), 24}}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("lp"),
					0,
					[]any{alSym("trunc"), alSym("i32"), alSym("u")},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("lp"),
					4,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("shr"), alSym("u"), 32}},
				},
				[]any{alSym("ret"), alSym("b")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_val_to_i64",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_val_to_i64_checked", alSym("x"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_val_to_raw_i64",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_val_to_i64_checked", alSym("x"), 1},
		},
		[]any{
			alSym("routine"),
			"rt_val_to_i64_overflow",
			[]any{[]any{alSym("raw"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("raw"), 0}, []any{alSym("tailcall"), "rt_prim_oob"}},
			[]any{alSym("tailcall"), "rt_err_i64raw_ovf"},
		},
		[]any{
			alSym("routine"),
			"rt_val_to_i64_checked",
			[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("raw"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 0},
					[]any{alSym("ret"), []any{alSym("sar"), alSym("w"), 3}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("tg"), 6},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_num"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), 6}},
						[]any{
							alSym("nl"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 16},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("nl"), 2},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_val_to_i64_overflow", alSym("raw")},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("u"), alSym("i64"), 0}},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("nl"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("lp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 24}}}},
								[]any{
									alSym("set!"),
									alSym("u"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("lp"), 0}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("nl"), 2},
									[]any{
										alSym("set!"),
										alSym("u"),
										[]any{
											alSym("or"),
											alSym("u"),
											[]any{
												alSym("shl"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("lp"), 4}},
												32,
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
									alSym("sign"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("sign"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("u"), -9223372036854775808},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_val_to_i64_overflow", alSym("raw")},
											[]any{alSym("ret"), 0},
										},
									},
									[]any{alSym("ret"), alSym("u")},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("u>"), alSym("u"), -9223372036854775808},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_val_to_i64_overflow", alSym("raw")},
											[]any{alSym("ret"), 0},
										},
									},
									[]any{alSym("ret"), []any{alSym("-"), 0, alSym("u")}},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Wave 1 numeric routines rt_big_cmp_abs through rt_big_sub_abs (part 3 of 14 of xa-air-rt-w1n-big-routines).
// local
func xaAirRtW1nBigPart3() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_big_cmp_abs",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("pa"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 6}},
					},
					[]any{
						alSym("pb"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 6}},
					},
					[]any{alSym("na"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pa"), 16}},
					[]any{alSym("nb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pb"), 16}},
				},
				[]any{alSym("if"), []any{alSym("u<"), alSym("na"), alSym("nb")}, []any{alSym("ret"), -1}},
				[]any{alSym("if"), []any{alSym("u>"), alSym("na"), alSym("nb")}, []any{alSym("ret"), 1}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), alSym("na")}},
					[]any{
						alSym("while"),
						[]any{alSym(">="), alSym("i"), 2},
						[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 2}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("va"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i64"), alSym("pa"), alSym("i"), 4, 24},
								},
								[]any{
									alSym("vb"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i64"), alSym("pb"), alSym("i"), 4, 24},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("va"), alSym("vb")},
								[]any{alSym("ret"), []any{alSym("select"), []any{alSym("u<"), alSym("va"), alSym("vb")}, -1, 1}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("i"), 1},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("va"), alSym("i32"), []any{alSym("load"), alSym("i32"), alSym("pa"), 24}},
								[]any{alSym("vb"), alSym("i32"), []any{alSym("load"), alSym("i32"), alSym("pb"), 24}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("va"), alSym("vb")},
								[]any{alSym("ret"), []any{alSym("select"), []any{alSym("u<"), alSym("va"), alSym("vb")}, -1, 1}},
							},
						},
					},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_big_add_abs",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("sign"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("na"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 6}},
							16,
						},
					},
					[]any{
						alSym("nb"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 6}},
							16,
						},
					},
					[]any{alSym("a_long"), alSym("b1"), []any{alSym("u>="), alSym("na"), alSym("nb")}},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{alSym("select"), alSym("a_long"), alSym("na"), alSym("nb")},
					},
					[]any{
						alSym("k"),
						alSym("i64"),
						[]any{alSym("select"), alSym("a_long"), alSym("nb"), alSym("na")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("call-void"), "rt_w1n_sb_charge", []any{alSym("+"), alSym("n"), 2}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{alSym("call"), "rt_w1n_alloc_big_raw", []any{alSym("+"), alSym("n"), 1}, alSym("sign")},
						},
						[]any{
							alSym("la"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("a")}, 18}},
						},
						[]any{
							alSym("lb"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("b")}, 18}},
						},
						[]any{
							alSym("lo"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 18}},
						},
						[]any{alSym("i"), alSym("i64"), 0},
						[]any{alSym("carry"), alSym("i64"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("kp"), alSym("i64"), []any{alSym("shr"), alSym("k"), 1}},
							[]any{alSym("j"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u<"), alSym("j"), alSym("kp")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("x"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), alSym("la"), alSym("j"), 8, 0},
									},
									[]any{
										alSym("y"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), alSym("lb"), alSym("j"), 8, 0},
									},
									[]any{
										true,
										alSym("i64"),
										[]any{alSym("+"), []any{alSym("+"), alSym("x"), alSym("y")}, alSym("carry")},
									},
								},
								[]any{alSym("storex"), alSym("i64"), alSym("lo"), alSym("j"), 8, 0, true},
								[]any{
									alSym("set!"),
									alSym("carry"),
									[]any{
										alSym("shr"),
										[]any{
											alSym("or"),
											[]any{alSym("and"), alSym("x"), alSym("y")},
											[]any{alSym("and"), []any{alSym("or"), alSym("x"), alSym("y")}, []any{alSym("xor"), true, -1}},
										},
										63,
									},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("shl"), alSym("kp"), 1}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("u<"), alSym("i"), alSym("k")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("s"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("la"), alSym("i"), 4, 0},
											},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("lb"), alSym("i"), 4, 0},
											},
										},
										alSym("carry"),
									},
								},
							},
							[]any{
								alSym("storex"),
								alSym("i32"),
								alSym("lo"),
								alSym("i"),
								4,
								0,
								[]any{alSym("trunc"), alSym("i32"), alSym("s")},
							},
							[]any{alSym("set!"), alSym("carry"), []any{alSym("shr"), alSym("s"), 32}},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rest"),
								alSym("ptr"),
								[]any{alSym("if"), alSym("a_long"), alSym("la"), alSym("lb")},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rp"),
									alSym("ptr"),
									[]any{alSym("ptr+"), alSym("rest"), []any{alSym("shl"), alSym("i"), 2}},
								},
								[]any{
									alSym("op"),
									alSym("ptr"),
									[]any{alSym("ptr+"), alSym("lo"), []any{alSym("shl"), alSym("i"), 2}},
								},
								[]any{
									alSym("rn"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("-"), alSym("n"), alSym("i")}, 1},
								},
								[]any{alSym("j"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("u<"), alSym("j"), alSym("rn")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("x"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i64"), alSym("rp"), alSym("j"), 8, 0},
										},
										[]any{true, alSym("i64"), []any{alSym("+"), alSym("x"), alSym("carry")}},
									},
									[]any{alSym("storex"), alSym("i64"), alSym("op"), alSym("j"), 8, 0, true},
									[]any{
										alSym("set!"),
										alSym("carry"),
										[]any{alSym("shr"), []any{alSym("and"), alSym("x"), []any{alSym("xor"), true, -1}}, 63},
									},
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
								},
							},
							[]any{
								alSym("set!"),
								alSym("i"),
								[]any{alSym("+"), alSym("i"), []any{alSym("shl"), alSym("rn"), 1}},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u<"), alSym("i"), alSym("n")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("s"),
										alSym("i64"),
										[]any{
											alSym("+"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("rest"), alSym("i"), 4, 0},
											},
											alSym("carry"),
										},
									},
								},
								[]any{
									alSym("storex"),
									alSym("i32"),
									alSym("lo"),
									alSym("i"),
									4,
									0,
									[]any{alSym("trunc"), alSym("i32"), alSym("s")},
								},
								[]any{alSym("set!"), alSym("carry"), []any{alSym("shr"), alSym("s"), 32}},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
					},
					[]any{
						alSym("storex"),
						alSym("i32"),
						alSym("lo"),
						alSym("n"),
						4,
						0,
						[]any{alSym("trunc"), alSym("i32"), alSym("carry")},
					},
					[]any{alSym("tailcall"), "rt_big_norm", alSym("out")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_big_sub_abs",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("sign"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("na"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 6}},
							16,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("call-void"), "rt_w1n_sb_charge", []any{alSym("+"), alSym("na"), 1}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{alSym("call"), "rt_w1n_alloc_big_raw", alSym("na"), alSym("sign")},
						},
						[]any{
							alSym("nb"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 6}},
								16,
							},
						},
						[]any{
							alSym("la"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("a")}, 18}},
						},
						[]any{
							alSym("lb"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("b")}, 18}},
						},
						[]any{
							alSym("lo"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 18}},
						},
						[]any{alSym("i"), alSym("i64"), 0},
						[]any{alSym("borrow"), alSym("i64"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("kp"), alSym("i64"), []any{alSym("shr"), alSym("nb"), 1}},
							[]any{alSym("j"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u<"), alSym("j"), alSym("kp")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("x"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), alSym("la"), alSym("j"), 8, 0},
									},
									[]any{
										alSym("y"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), alSym("lb"), alSym("j"), 8, 0},
									},
									[]any{
										true,
										alSym("i64"),
										[]any{alSym("-"), []any{alSym("-"), alSym("x"), alSym("y")}, alSym("borrow")},
									},
								},
								[]any{alSym("storex"), alSym("i64"), alSym("lo"), alSym("j"), 8, 0, true},
								[]any{
									alSym("set!"),
									alSym("borrow"),
									[]any{
										alSym("shr"),
										[]any{
											alSym("or"),
											[]any{alSym("and"), []any{alSym("xor"), alSym("x"), -1}, alSym("y")},
											[]any{alSym("and"), []any{alSym("xor"), []any{alSym("xor"), alSym("x"), alSym("y")}, -1}, true},
										},
										63,
									},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("shl"), alSym("kp"), 1}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("u<"), alSym("i"), alSym("nb")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("d"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{
											alSym("-"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("la"), alSym("i"), 4, 0},
											},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("lb"), alSym("i"), 4, 0},
											},
										},
										alSym("borrow"),
									},
								},
							},
							[]any{
								alSym("storex"),
								alSym("i32"),
								alSym("lo"),
								alSym("i"),
								4,
								0,
								[]any{alSym("trunc"), alSym("i32"), alSym("d")},
							},
							[]any{alSym("set!"), alSym("borrow"), []any{alSym("shr"), alSym("d"), 63}},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rp"),
								alSym("ptr"),
								[]any{alSym("ptr+"), alSym("la"), []any{alSym("shl"), alSym("i"), 2}},
							},
							[]any{
								alSym("op"),
								alSym("ptr"),
								[]any{alSym("ptr+"), alSym("lo"), []any{alSym("shl"), alSym("i"), 2}},
							},
							[]any{
								alSym("rn"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("-"), alSym("na"), alSym("i")}, 1},
							},
							[]any{alSym("j"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u<"), alSym("j"), alSym("rn")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("x"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), alSym("rp"), alSym("j"), 8, 0},
									},
									[]any{true, alSym("i64"), []any{alSym("-"), alSym("x"), alSym("borrow")}},
								},
								[]any{alSym("storex"), alSym("i64"), alSym("op"), alSym("j"), 8, 0, true},
								[]any{
									alSym("set!"),
									alSym("borrow"),
									[]any{alSym("shr"), []any{alSym("and"), []any{alSym("xor"), alSym("x"), -1}, true}, 63},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							},
						},
						[]any{
							alSym("set!"),
							alSym("i"),
							[]any{alSym("+"), alSym("i"), []any{alSym("shl"), alSym("rn"), 1}},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("u<"), alSym("i"), alSym("na")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("d"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("la"), alSym("i"), 4, 0},
										},
										alSym("borrow"),
									},
								},
							},
							[]any{
								alSym("storex"),
								alSym("i32"),
								alSym("lo"),
								alSym("i"),
								4,
								0,
								[]any{alSym("trunc"), alSym("i32"), alSym("d")},
							},
							[]any{alSym("set!"), alSym("borrow"), []any{alSym("shr"), alSym("d"), 63}},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{alSym("tailcall"), "rt_big_norm", alSym("out")},
				},
			},
		},
	}
}

// Wave 1 numeric routines rt_neg through rt_mul2 (part 4 of 14 of xa-air-rt-w1n-big-routines).
// local
func xaAirRtW1nBigPart4() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_neg",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 0},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("d"), alSym("i64")}, []any{alSym("ov"), alSym("b1")}},
						[]any{alSym("sub-ovf"), 0, alSym("w")},
						[]any{
							alSym("if"),
							[]any{alSym("not"), alSym("ov")},
							[]any{alSym("ret"), []any{alSym("i64->val"), alSym("d")}},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("bx"), alSym("val"), []any{alSym("call"), "rt_to_big", alSym("x")}},
						[]any{alSym("ob0"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bx")}, 6}},
						[]any{
							alSym("nl"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ob0")}, 16},
						},
						[]any{
							alSym("sg"),
							alSym("i64"),
							[]any{
								alSym("-"),
								0,
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ob0")}, 8},
							},
						},
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{alSym("call"), "rt_alloc_big", alSym("nl"), alSym("sg")},
						},
						[]any{
							alSym("lb"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bx")}, 6}, 24},
							},
						},
						[]any{
							alSym("lo"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 6}, 24},
							},
						},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("u<"), alSym("i"), alSym("nl")},
						[]any{
							alSym("store"),
							alSym("i32"),
							alSym("lo"),
							[]any{alSym("*"), alSym("i"), 4},
							[]any{alSym("load"), alSym("i32"), alSym("lb"), []any{alSym("*"), alSym("i"), 4}},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("tailcall"), "rt_big_norm", alSym("out")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_f64_both",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 5},
					[]any{alSym("ret"), 0},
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
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}},
								0,
							},
							248,
						},
						216,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 5},
					[]any{alSym("ret"), 0},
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
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 5}},
								0,
							},
							248,
						},
						216,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_add2",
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
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("s"), alSym("i64")}, []any{alSym("ov"), alSym("b1")}},
						[]any{alSym("add-ovf"), alSym("wa"), alSym("wb")},
						[]any{
							alSym("if"),
							[]any{alSym("not"), alSym("ov")},
							[]any{alSym("ret"), []any{alSym("i64->val"), alSym("s")}},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1n_add_slow", alSym("a"), alSym("b")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_add_slow",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{
						alSym("=="),
						[]any{
							alSym("and"),
							[]any{alSym("or"), []any{alSym("val->i64"), alSym("a")}, []any{alSym("val->i64"), alSym("b")}},
							7,
						},
						0,
					},
					[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				},
				[]any{
					alSym("tailcall"),
					"rt_i64_to_val",
					[]any{
						alSym("+"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("a")}, 3},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("b")}, 3},
					},
				},
			},
			[]any{alSym("tailcall"), "rt_w1n_add_gen", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_add_gen",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_f64_both", alSym("a"), alSym("b")}, 1},
				[]any{alSym("tailcall"), "rt_b_f64_add", alSym("a"), alSym("b")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ba"), alSym("val"), []any{alSym("call"), "rt_to_big", alSym("a")}},
					[]any{alSym("bb"), alSym("val"), []any{alSym("call"), "rt_to_big", alSym("b")}},
					[]any{
						alSym("sa"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ba")}, 6}},
							8,
						},
					},
					[]any{
						alSym("sb"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bb")}, 6}},
							8,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sa"), alSym("sb")},
					[]any{alSym("tailcall"), "rt_big_add_abs", alSym("ba"), alSym("bb"), alSym("sa")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), []any{alSym("call"), "rt_big_cmp_abs", alSym("ba"), alSym("bb")}, 0},
					[]any{alSym("tailcall"), "rt_big_sub_abs", alSym("bb"), alSym("ba"), alSym("sb")},
					[]any{alSym("tailcall"), "rt_big_sub_abs", alSym("ba"), alSym("bb"), alSym("sa")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_sub2",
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
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("d"), alSym("i64")}, []any{alSym("ov"), alSym("b1")}},
						[]any{alSym("sub-ovf"), alSym("wa"), alSym("wb")},
						[]any{
							alSym("if"),
							[]any{alSym("not"), alSym("ov")},
							[]any{alSym("ret"), []any{alSym("i64->val"), alSym("d")}},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1n_sub_slow", alSym("a"), alSym("b")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_sub_slow",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{
						alSym("=="),
						[]any{
							alSym("and"),
							[]any{alSym("or"), []any{alSym("val->i64"), alSym("a")}, []any{alSym("val->i64"), alSym("b")}},
							7,
						},
						0,
					},
					[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				},
				[]any{
					alSym("tailcall"),
					"rt_i64_to_val",
					[]any{
						alSym("-"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("a")}, 3},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("b")}, 3},
					},
				},
			},
			[]any{alSym("tailcall"), "rt_w1n_sub_gen", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_sub_gen",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_f64_both", alSym("a"), alSym("b")}, 1},
				[]any{alSym("tailcall"), "rt_b_f64_sub", alSym("a"), alSym("b")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("rhs"), alSym("val"), []any{alSym("call"), "rt_neg", alSym("b")}},
						[]any{alSym("ba"), alSym("val"), []any{alSym("call"), "rt_to_big", alSym("a")}},
						[]any{alSym("bb"), alSym("val"), []any{alSym("call"), "rt_to_big", alSym("rhs")}},
						[]any{
							alSym("sb"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bb")}, 6}},
								8,
							},
						},
					},
					[]any{alSym("tailcall"), "rt_w1n_add_big_signed", alSym("ba"), alSym("bb"), alSym("sb")},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("bb"), alSym("val"), []any{alSym("call"), "rt_to_big", alSym("b")}},
					[]any{alSym("ba"), alSym("val"), []any{alSym("call"), "rt_to_big", alSym("a")}},
					[]any{
						alSym("bsign"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bb")}, 6}},
							8,
						},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1n_add_big_signed",
					alSym("ba"),
					alSym("bb"),
					[]any{
						alSym("select"),
						[]any{alSym("=="), []any{alSym("val->i64"), alSym("b")}, 0},
						alSym("bsign"),
						[]any{alSym("-"), 0, alSym("bsign")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_add_big_signed",
			[]any{
				[]any{alSym("ba"), alSym("val")},
				[]any{alSym("bb"), alSym("val")},
				[]any{alSym("sb"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("sa"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ba")}, 6}},
							8,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sa"), alSym("sb")},
					[]any{alSym("tailcall"), "rt_big_add_abs", alSym("ba"), alSym("bb"), alSym("sa")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), []any{alSym("call"), "rt_big_cmp_abs", alSym("ba"), alSym("bb")}, 0},
					[]any{alSym("tailcall"), "rt_big_sub_abs", alSym("bb"), alSym("ba"), alSym("sb")},
				},
				[]any{alSym("tailcall"), "rt_big_sub_abs", alSym("ba"), alSym("bb"), alSym("sa")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_mul2",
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
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("p"), alSym("i64")}, []any{alSym("ov"), alSym("b1")}},
						[]any{alSym("mul-ovf"), []any{alSym("sar"), alSym("wa"), 3}, alSym("wb")},
						[]any{
							alSym("if"),
							[]any{alSym("not"), alSym("ov")},
							[]any{alSym("ret"), []any{alSym("i64->val"), alSym("p")}},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1n_mul_slow", alSym("a"), alSym("b")},
			},
		},
	}
}

// Wave 1 numeric routines rt_w1n_mul_slow through rt_w1n_mul_big_fix (part 5 of 14 of xa-air-rt-w1n-big-routines).
// local
func xaAirRtW1nBigPart5() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1n_mul_slow",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
						[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
						[]any{alSym("ta"), alSym("i64"), []any{alSym("and"), alSym("wa"), 7}},
						[]any{alSym("tb"), alSym("i64"), []any{alSym("and"), alSym("wb"), 7}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("or"), alSym("ta"), alSym("tb")}, 0},
						[]any{
							alSym("tailcall"),
							"rt_w1n_mul_fix",
							[]any{alSym("sar"), alSym("wa"), 3},
							[]any{alSym("sar"), alSym("wb"), 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("=="), alSym("ta"), 6}, []any{alSym("=="), alSym("tb"), 0}},
						[]any{alSym("tailcall"), "rt_w1n_mul_big_fix", alSym("a"), []any{alSym("sar"), alSym("wb"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("=="), alSym("ta"), 0}, []any{alSym("=="), alSym("tb"), 6}},
						[]any{alSym("tailcall"), "rt_w1n_mul_big_fix", alSym("b"), []any{alSym("sar"), alSym("wa"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("=="), alSym("ta"), 6}, []any{alSym("=="), alSym("tb"), 6}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("na"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 6}},
										16,
									},
								},
								[]any{
									alSym("nb"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 6}},
										16,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("u<="), alSym("na"), 4},
									[]any{alSym("u<="), alSym("nb"), 4},
									[]any{alSym("or"), []any{alSym("u>"), alSym("na"), 2}, []any{alSym("u>"), alSym("nb"), 2}},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1n_mul_big_small",
									alSym("a"),
									alSym("b"),
									alSym("na"),
									alSym("nb"),
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("or"), []any{alSym("u>"), alSym("na"), 2}, []any{alSym("u>"), alSym("nb"), 2}},
									[]any{alSym("u<="), []any{alSym("+"), alSym("na"), alSym("nb")}, 134217700},
								},
								[]any{alSym("tailcall"), "rt_w1n_mul_big64", alSym("a"), alSym("b")},
							},
						},
					},
				},
			},
			[]any{alSym("tailcall"), "rt_w1n_mul_gen", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_mul_gen",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_f64_both", alSym("a"), alSym("b")}, 1},
				[]any{alSym("tailcall"), "rt_b_f64_mul", alSym("a"), alSym("b")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ba"), alSym("val"), []any{alSym("call"), "rt_to_big", alSym("a")}},
					[]any{alSym("bb"), alSym("val"), []any{alSym("call"), "rt_to_big", alSym("b")}},
					[]any{alSym("oa0"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ba")}, 6}},
					[]any{alSym("ob0"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bb")}, 6}},
					[]any{
						alSym("na"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oa0")}, 16},
					},
					[]any{
						alSym("nb"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ob0")}, 16},
					},
					[]any{
						alSym("sa"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oa0")}, 8},
					},
					[]any{
						alSym("sb"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ob0")}, 8},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("call-void"),
						"rt_w1n_sb_charge",
						[]any{alSym("+"), []any{alSym("*"), alSym("na"), alSym("nb")}, 1},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{
								alSym("call"),
								"rt_alloc_big",
								[]any{alSym("+"), alSym("na"), alSym("nb")},
								[]any{alSym("*"), alSym("sa"), alSym("sb")},
							},
						},
						[]any{
							alSym("pa"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ba")}, 6}},
						},
						[]any{
							alSym("pb"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bb")}, 6}},
						},
						[]any{
							alSym("po"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 6}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("<="), alSym("na"), 2},
							[]any{alSym("<="), alSym("nb"), 2},
							[]any{alSym(">="), []any{alSym("+"), alSym("na"), alSym("nb")}, 2},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("x"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w1n_big_u64", alSym("pa"), alSym("na")},
								},
								[]any{
									alSym("y"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w1n_big_u64", alSym("pb"), alSym("nb")},
								},
								[]any{alSym("lo"), alSym("i64"), []any{alSym("*"), alSym("x"), alSym("y")}},
							},
							[]any{alSym("store"), alSym("i64"), alSym("po"), 24, alSym("lo")},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("+"), alSym("na"), alSym("nb")}, 4},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("po"),
									32,
									[]any{alSym("umulh"), alSym("x"), alSym("y")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("+"), alSym("na"), alSym("nb")}, 3},
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("po"),
										32,
										[]any{alSym("trunc"), alSym("i32"), []any{alSym("umulh"), alSym("x"), alSym("y")}},
									},
								},
							},
							[]any{alSym("tailcall"), "rt_big_norm", alSym("out")},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("i"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("u<"), alSym("i"), alSym("na")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ai"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("pa"), alSym("i"), 4, 24},
										},
									},
									[]any{
										alSym("loi"),
										alSym("ptr"),
										[]any{alSym("ptr+"), alSym("po"), []any{alSym("+"), []any{alSym("shl"), alSym("i"), 2}, 24}},
									},
									[]any{alSym("j"), alSym("i64"), 0},
									[]any{alSym("carry"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("u<"), alSym("j"), alSym("nb")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("bj"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i32"), alSym("pb"), alSym("j"), 4, 24},
												},
											},
											[]any{
												alSym("cur"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i32"), alSym("loi"), alSym("j"), 4, 0},
												},
											},
											[]any{
												alSym("prod"),
												alSym("i64"),
												[]any{
													alSym("+"),
													[]any{alSym("+"), []any{alSym("*"), alSym("ai"), alSym("bj")}, alSym("cur")},
													alSym("carry"),
												},
											},
										},
										[]any{
											alSym("storex"),
											alSym("i32"),
											alSym("loi"),
											alSym("j"),
											4,
											0,
											[]any{alSym("trunc"), alSym("i32"), alSym("prod")},
										},
										[]any{alSym("set!"), alSym("carry"), []any{alSym("shr"), alSym("prod"), 32}},
										[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
									},
								},
								[]any{
									alSym("storex"),
									alSym("i32"),
									alSym("loi"),
									alSym("j"),
									4,
									0,
									[]any{alSym("trunc"), alSym("i32"), alSym("carry")},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{alSym("tailcall"), "rt_big_norm", alSym("out")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_mul_fix",
			[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sign"),
						alSym("i64"),
						[]any{alSym("select"), []any{alSym("<"), []any{alSym("xor"), alSym("x"), alSym("y")}, 0}, -1, 1},
					},
					[]any{
						alSym("ux"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("<"), alSym("x"), 0},
							[]any{alSym("-"), 0, alSym("x")},
							alSym("x"),
						},
					},
					[]any{
						alSym("uy"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("<"), alSym("y"), 0},
							[]any{alSym("-"), 0, alSym("y")},
							alSym("y"),
						},
					},
					[]any{alSym("lo"), alSym("i64"), []any{alSym("*"), alSym("ux"), alSym("uy")}},
					[]any{alSym("hi"), alSym("i64"), []any{alSym("umulh"), alSym("ux"), alSym("uy")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("hi"), 0},
					[]any{alSym("tailcall"), "rt_w1n_signed_u64", alSym("lo"), alSym("sign")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("nl"),
							alSym("i64"),
							[]any{alSym("select"), []any{alSym("u<"), alSym("hi"), 4294967296}, 3, 4},
						},
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{alSym("call"), "rt_alloc_big", alSym("nl"), alSym("sign")},
						},
						[]any{
							alSym("po"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 6}},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("po"), 24, alSym("lo")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("nl"), 3},
						[]any{
							alSym("store"),
							alSym("i32"),
							alSym("po"),
							32,
							[]any{alSym("trunc"), alSym("i32"), alSym("hi")},
						},
						[]any{alSym("store"), alSym("i64"), alSym("po"), 32, alSym("hi")},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_mul_big_fix",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("y"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("y"), 0},
				[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("oa"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 6}},
					},
					[]any{alSym("na"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("oa"), 16}},
					[]any{alSym("sa"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("oa"), 8}},
					[]any{
						alSym("u"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("<"), alSym("y"), 0},
							[]any{alSym("-"), 0, alSym("y")},
							alSym("y"),
						},
					},
					[]any{alSym("np"), alSym("i64"), []any{alSym("shr"), alSym("na"), 1}},
					[]any{
						alSym("out"),
						alSym("val"),
						[]any{
							alSym("call"),
							"rt_w1n_alloc_big_raw",
							[]any{alSym("+"), alSym("na"), 3},
							[]any{
								alSym("select"),
								[]any{alSym("<"), alSym("y"), 0},
								[]any{alSym("-"), 0, alSym("sa")},
								alSym("sa"),
							},
						},
					},
					[]any{
						alSym("la"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("a")}, 18}},
					},
					[]any{
						alSym("lo"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 18}},
					},
					[]any{alSym("j"), alSym("i64"), 0},
					[]any{alSym("carry"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("j"), alSym("np")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("x"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i64"), alSym("la"), alSym("j"), 8, 0},
							},
							[]any{alSym("pl"), alSym("i64"), []any{alSym("*"), alSym("x"), alSym("u")}},
							[]any{alSym("ph"), alSym("i64"), []any{alSym("umulh"), alSym("x"), alSym("u")}},
							[]any{true, alSym("i64"), []any{alSym("+"), alSym("pl"), alSym("carry")}},
						},
						[]any{alSym("storex"), alSym("i64"), alSym("lo"), alSym("j"), 8, 0, true},
						[]any{
							alSym("set!"),
							alSym("carry"),
							[]any{
								alSym("+"),
								alSym("ph"),
								[]any{alSym("select"), []any{alSym("u<"), true, alSym("pl")}, 1, 0},
							},
						},
						[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("na"), 1}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("storex"), alSym("i64"), alSym("lo"), alSym("np"), 8, 0, alSym("carry")},
						[]any{
							alSym("storex"),
							alSym("i32"),
							alSym("lo"),
							[]any{alSym("+"), alSym("na"), 2},
							4,
							0,
							[]any{alSym("trunc"), alSym("i32"), 0},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("x"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("la"), []any{alSym("-"), alSym("na"), 1}, 4, 0},
								},
							},
							[]any{alSym("pl"), alSym("i64"), []any{alSym("*"), alSym("x"), alSym("u")}},
							[]any{alSym("ph"), alSym("i64"), []any{alSym("umulh"), alSym("x"), alSym("u")}},
							[]any{true, alSym("i64"), []any{alSym("+"), alSym("pl"), alSym("carry")}},
						},
						[]any{alSym("storex"), alSym("i64"), alSym("lo"), alSym("np"), 8, 0, true},
						[]any{
							alSym("storex"),
							alSym("i64"),
							alSym("lo"),
							[]any{alSym("+"), alSym("na"), 1},
							4,
							0,
							[]any{
								alSym("+"),
								alSym("ph"),
								[]any{alSym("select"), []any{alSym("u<"), true, alSym("pl")}, 1, 0},
							},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_big_norm", alSym("out")},
			},
		},
	}
}

// Wave 1 numeric routines rt_w1n_mul_big_small through rt_w1n_signed_u64 (part 6 of 14 of xa-air-rt-w1n-big-routines).
// local
func xaAirRtW1nBigPart6() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1n_mul_big_small",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("na"), alSym("i64")},
				[]any{alSym("nb"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("nw"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("+"), []any{alSym("+"), alSym("na"), alSym("nb")}, 1}, 1},
					},
					[]any{
						alSym("out"),
						alSym("val"),
						[]any{
							alSym("call"),
							"rt_w1n_alloc_big_raw",
							[]any{alSym("shl"), alSym("nw"), 1},
							[]any{
								alSym("*"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 6}},
									8,
								},
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 6}},
									8,
								},
							},
						},
					},
					[]any{
						alSym("la"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("a")}, 18}},
					},
					[]any{
						alSym("lb"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("b")}, 18}},
					},
					[]any{
						alSym("lo"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 18}},
					},
					[]any{alSym("x0"), alSym("i64"), 0},
					[]any{alSym("x1"), alSym("i64"), 0},
					[]any{alSym("y0"), alSym("i64"), 0},
					[]any{alSym("y1"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("na"), 1},
					[]any{
						alSym("set!"),
						alSym("x0"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("la"), 0}},
					},
					[]any{alSym("set!"), alSym("x0"), []any{alSym("load"), alSym("i64"), alSym("la"), 0}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("na"), 3},
					[]any{
						alSym("set!"),
						alSym("x1"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("la"), 8}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("na"), 4},
					[]any{alSym("set!"), alSym("x1"), []any{alSym("load"), alSym("i64"), alSym("la"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("nb"), 1},
					[]any{
						alSym("set!"),
						alSym("y0"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("lb"), 0}},
					},
					[]any{alSym("set!"), alSym("y0"), []any{alSym("load"), alSym("i64"), alSym("lb"), 0}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("nb"), 3},
					[]any{
						alSym("set!"),
						alSym("y1"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("lb"), 8}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("nb"), 4},
					[]any{alSym("set!"), alSym("y1"), []any{alSym("load"), alSym("i64"), alSym("lb"), 8}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("p00l"), alSym("i64"), []any{alSym("*"), alSym("x0"), alSym("y0")}},
						[]any{alSym("p00h"), alSym("i64"), []any{alSym("umulh"), alSym("x0"), alSym("y0")}},
						[]any{alSym("p01l"), alSym("i64"), []any{alSym("*"), alSym("x0"), alSym("y1")}},
						[]any{alSym("p01h"), alSym("i64"), []any{alSym("umulh"), alSym("x0"), alSym("y1")}},
						[]any{alSym("p10l"), alSym("i64"), []any{alSym("*"), alSym("x1"), alSym("y0")}},
						[]any{alSym("p10h"), alSym("i64"), []any{alSym("umulh"), alSym("x1"), alSym("y0")}},
						[]any{alSym("p11l"), alSym("i64"), []any{alSym("*"), alSym("x1"), alSym("y1")}},
						[]any{alSym("p11h"), alSym("i64"), []any{alSym("umulh"), alSym("x1"), alSym("y1")}},
						[]any{alSym("t1"), alSym("i64"), []any{alSym("+"), alSym("p00h"), alSym("p01l")}},
						[]any{alSym("r1"), alSym("i64"), []any{alSym("+"), alSym("t1"), alSym("p10l")}},
						[]any{
							alSym("c1"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("t1"), alSym("p00h")}, 1, 0},
								[]any{alSym("select"), []any{alSym("u<"), alSym("r1"), alSym("t1")}, 1, 0},
							},
						},
						[]any{alSym("t2"), alSym("i64"), []any{alSym("+"), alSym("p01h"), alSym("p10h")}},
						[]any{alSym("t3"), alSym("i64"), []any{alSym("+"), alSym("t2"), alSym("c1")}},
						[]any{alSym("r2"), alSym("i64"), []any{alSym("+"), alSym("t3"), alSym("p11l")}},
						[]any{
							alSym("r3"),
							alSym("i64"),
							[]any{
								alSym("+"),
								alSym("p11h"),
								[]any{
									alSym("+"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("t2"), alSym("p01h")}, 1, 0},
									[]any{
										alSym("+"),
										[]any{alSym("select"), []any{alSym("u<"), alSym("t3"), alSym("t2")}, 1, 0},
										[]any{alSym("select"), []any{alSym("u<"), alSym("r2"), alSym("t3")}, 1, 0},
									},
								},
							},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("lo"), 0, alSym("p00l")},
					[]any{alSym("store"), alSym("i64"), alSym("lo"), 8, alSym("r1")},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("nw"), 2},
						[]any{alSym("store"), alSym("i64"), alSym("lo"), 16, alSym("r2")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("nw"), 3},
						[]any{alSym("store"), alSym("i64"), alSym("lo"), 24, alSym("r3")},
					},
					[]any{alSym("tailcall"), "rt_big_norm", alSym("out")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_mul_big64",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("oa"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 6}},
					},
					[]any{
						alSym("ob"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 6}},
					},
					[]any{alSym("na"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("oa"), 16}},
					[]any{alSym("nb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ob"), 16}},
					[]any{alSym("pa_n"), alSym("i64"), []any{alSym("shr"), []any{alSym("+"), alSym("na"), 1}, 1}},
					[]any{alSym("pb_n"), alSym("i64"), []any{alSym("shr"), []any{alSym("+"), alSym("nb"), 1}, 1}},
					[]any{alSym("bf"), alSym("i64"), []any{alSym("shr"), alSym("nb"), 1}},
					[]any{
						alSym("out"),
						alSym("val"),
						[]any{
							alSym("call"),
							"rt_alloc_big",
							[]any{alSym("shl"), []any{alSym("+"), alSym("pa_n"), alSym("pb_n")}, 1},
							[]any{
								alSym("*"),
								[]any{alSym("load"), alSym("i64"), alSym("oa"), 8},
								[]any{alSym("load"), alSym("i64"), alSym("ob"), 8},
							},
						},
					},
					[]any{
						alSym("la"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("a")}, 18}},
					},
					[]any{
						alSym("lb"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("b")}, 18}},
					},
					[]any{
						alSym("lo"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 18}},
					},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("i"), alSym("pa_n")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("x"),
								alSym("i64"),
								[]any{
									alSym("select"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), []any{alSym("+"), alSym("i"), 1}, alSym("pa_n")},
										[]any{alSym("!="), []any{alSym("and"), alSym("na"), 1}, 0},
									},
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i32"), alSym("la"), []any{alSym("-"), alSym("na"), 1}, 4, 0},
									},
									[]any{alSym("loadx"), alSym("i64"), alSym("la"), alSym("i"), 8, 0},
								},
							},
							[]any{
								alSym("row"),
								alSym("ptr"),
								[]any{alSym("ptr+"), alSym("lo"), []any{alSym("shl"), alSym("i"), 3}},
							},
							[]any{alSym("j"), alSym("i64"), 0},
							[]any{alSym("carry"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u<"), alSym("j"), alSym("bf")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("y"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), alSym("lb"), alSym("j"), 8, 0},
									},
									[]any{alSym("pl"), alSym("i64"), []any{alSym("*"), alSym("x"), alSym("y")}},
									[]any{alSym("ph"), alSym("i64"), []any{alSym("umulh"), alSym("x"), alSym("y")}},
									[]any{
										alSym("s1"),
										alSym("i64"),
										[]any{
											alSym("+"),
											alSym("pl"),
											[]any{alSym("loadx"), alSym("i64"), alSym("row"), alSym("j"), 8, 0},
										},
									},
									[]any{alSym("s2"), alSym("i64"), []any{alSym("+"), alSym("s1"), alSym("carry")}},
								},
								[]any{alSym("storex"), alSym("i64"), alSym("row"), alSym("j"), 8, 0, alSym("s2")},
								[]any{
									alSym("set!"),
									alSym("carry"),
									[]any{
										alSym("+"),
										alSym("ph"),
										[]any{
											alSym("+"),
											[]any{alSym("select"), []any{alSym("u<"), alSym("s1"), alSym("pl")}, 1, 0},
											[]any{alSym("select"), []any{alSym("u<"), alSym("s2"), alSym("s1")}, 1, 0},
										},
									},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("nb"), 1}, 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("y"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("lb"), []any{alSym("-"), alSym("nb"), 1}, 4, 0},
										},
									},
									[]any{alSym("pl"), alSym("i64"), []any{alSym("*"), alSym("x"), alSym("y")}},
									[]any{alSym("ph"), alSym("i64"), []any{alSym("umulh"), alSym("x"), alSym("y")}},
									[]any{
										alSym("s1"),
										alSym("i64"),
										[]any{
											alSym("+"),
											alSym("pl"),
											[]any{alSym("loadx"), alSym("i64"), alSym("row"), alSym("j"), 8, 0},
										},
									},
									[]any{alSym("s2"), alSym("i64"), []any{alSym("+"), alSym("s1"), alSym("carry")}},
								},
								[]any{alSym("storex"), alSym("i64"), alSym("row"), alSym("j"), 8, 0, alSym("s2")},
								[]any{
									alSym("set!"),
									alSym("carry"),
									[]any{
										alSym("+"),
										alSym("ph"),
										[]any{
											alSym("+"),
											[]any{alSym("select"), []any{alSym("u<"), alSym("s1"), alSym("pl")}, 1, 0},
											[]any{alSym("select"), []any{alSym("u<"), alSym("s2"), alSym("s1")}, 1, 0},
										},
									},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							},
						},
						[]any{alSym("storex"), alSym("i64"), alSym("row"), alSym("j"), 8, 0, alSym("carry")},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("tailcall"), "rt_big_norm", alSym("out")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_big_u64",
			[]any{[]any{alSym("p"), alSym("ptr")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("n"), 2},
				[]any{alSym("ret"), []any{alSym("load"), alSym("i64"), alSym("p"), 24}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("n"), 1},
				[]any{
					alSym("ret"),
					[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 24}},
				},
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_signed_u64",
			[]any{[]any{alSym("u"), alSym("i64")}, []any{alSym("sign"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("sign"), 0},
				[]any{alSym("tailcall"), "rt_u64_to_val", alSym("u")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u<="), alSym("u"), 1152921504606846976},
				[]any{
					alSym("ret"),
					[]any{alSym("i64->val"), []any{alSym("shl"), []any{alSym("-"), 0, alSym("u")}, 3}},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_alloc_big", 2, -1}}},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 6}},
					24,
					alSym("u"),
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
	}
}

// Returns the multi-limb branch of rt_divmod_big, spliced into it: Knuth Algorithm D in base 2^32 on normalized
// scratch copies, writing the quotient and, for mod, the unnormalized remainder.
// local
func xaAirRtW1nDivmodKnuthD() any {
	return []any{alSym("let"), []any{
		[]any{alSym("u_buf"), alSym("val"), []any{nil}},
		[]any{alSym("v_buf"), alSym("val"), []any{nil}},
		[]any{alSym("lu_i"), alSym("i64"), 0},
		[]any{alSym("lv_i"), alSym("i64"), 0},
	}, []any{
		alSym("if"),
		[]any{alSym("<="), alSym("na"), 31},
		[]any{
			alSym("progn"),
			[]any{alSym("set!"), alSym("lu_i"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
			[]any{alSym("set!"), alSym("lv_i"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
		},
		[]any{
			alSym("progn"),
			[]any{
				alSym("set!"),
				alSym("u_buf"),
				[]any{alSym("call"), "rt_str_alloc", []any{alSym("shl"), []any{alSym("+"), alSym("na"), 1}, 2}},
			},
			[]any{
				alSym("set!"),
				alSym("v_buf"),
				[]any{alSym("call"), "rt_str_alloc", []any{alSym("shl"), alSym("nb"), 2}},
			},
			[]any{
				alSym("set!"),
				alSym("lu_i"),
				[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("u_buf")}, 2}, 16},
			},
			[]any{
				alSym("set!"),
				alSym("lv_i"),
				[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v_buf")}, 2}, 16},
			},
		},
	}, []any{alSym("let*"), []any{
		[]any{
			alSym("la2"),
			alSym("ptr"),
			[]any{
				alSym("i64->ptr"),
				[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ba")}, 6}, 24},
			},
		},
		[]any{
			alSym("lb2"),
			alSym("ptr"),
			[]any{
				alSym("i64->ptr"),
				[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bb")}, 6}, 24},
			},
		},
		[]any{
			alSym("lq2"),
			alSym("ptr"),
			[]any{
				alSym("i64->ptr"),
				[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("q_big")}, 6}, 24},
			},
		},
		[]any{
			alSym("lr2"),
			alSym("ptr"),
			[]any{
				alSym("i64->ptr"),
				[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("r_big")}, 6}, 24},
			},
		},
		[]any{alSym("lu"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("lu_i")}},
		[]any{alSym("lv"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("lv_i")}},
		[]any{
			alSym("top_b"),
			alSym("i64"),
			[]any{
				alSym("zext"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i32"),
					alSym("lb2"),
					[]any{alSym("*"), []any{alSym("-"), alSym("nb"), 1}, 4},
				},
			},
		},
		[]any{alSym("s"), alSym("i64"), []any{alSym("-"), []any{alSym("clz"), alSym("top_b")}, 32}},
	}, []any{
		alSym("if"),
		[]any{alSym("=="), alSym("s"), 0},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("ki"), alSym("i64"), 0}},
			[]any{
				alSym("while"),
				[]any{alSym("u<"), alSym("ki"), alSym("nb")},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("lv"),
					[]any{alSym("*"), alSym("ki"), 4},
					[]any{alSym("load"), alSym("i32"), alSym("lb2"), []any{alSym("*"), alSym("ki"), 4}},
				},
				[]any{alSym("set!"), alSym("ki"), []any{alSym("+"), alSym("ki"), 1}},
			},
			[]any{alSym("set!"), alSym("ki"), 0},
			[]any{
				alSym("while"),
				[]any{alSym("u<"), alSym("ki"), alSym("na")},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("lu"),
					[]any{alSym("*"), alSym("ki"), 4},
					[]any{alSym("load"), alSym("i32"), alSym("la2"), []any{alSym("*"), alSym("ki"), 4}},
				},
				[]any{alSym("set!"), alSym("ki"), []any{alSym("+"), alSym("ki"), 1}},
			},
			[]any{
				alSym("store"),
				alSym("i32"),
				alSym("lu"),
				[]any{alSym("*"), alSym("na"), 4},
				[]any{alSym("trunc"), alSym("i32"), 0},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("rs"), alSym("i64"), []any{alSym("-"), 32, alSym("s")}},
				[]any{alSym("carry"), alSym("i64"), 0},
				[]any{alSym("ki"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("u<"), alSym("ki"), alSym("nb")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("w"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), alSym("lb2"), []any{alSym("*"), alSym("ki"), 4}},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("lv"),
						[]any{alSym("*"), alSym("ki"), 4},
						[]any{
							alSym("trunc"),
							alSym("i32"),
							[]any{alSym("or"), []any{alSym("shl"), alSym("w"), alSym("s")}, alSym("carry")},
						},
					},
					[]any{alSym("set!"), alSym("carry"), []any{alSym("shr"), alSym("w"), alSym("rs")}},
					[]any{alSym("set!"), alSym("ki"), []any{alSym("+"), alSym("ki"), 1}},
				},
			},
			[]any{alSym("set!"), alSym("carry"), 0},
			[]any{alSym("set!"), alSym("ki"), 0},
			[]any{
				alSym("while"),
				[]any{alSym("u<"), alSym("ki"), alSym("na")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("w"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), alSym("la2"), []any{alSym("*"), alSym("ki"), 4}},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("lu"),
						[]any{alSym("*"), alSym("ki"), 4},
						[]any{
							alSym("trunc"),
							alSym("i32"),
							[]any{alSym("or"), []any{alSym("shl"), alSym("w"), alSym("s")}, alSym("carry")},
						},
					},
					[]any{alSym("set!"), alSym("carry"), []any{alSym("shr"), alSym("w"), alSym("rs")}},
					[]any{alSym("set!"), alSym("ki"), []any{alSym("+"), alSym("ki"), 1}},
				},
			},
			[]any{
				alSym("store"),
				alSym("i32"),
				alSym("lu"),
				[]any{alSym("*"), alSym("na"), 4},
				[]any{alSym("trunc"), alSym("i32"), alSym("carry")},
			},
		},
	}, []any{alSym("let"), []any{
		[]any{
			alSym("vn1"),
			alSym("i64"),
			[]any{
				alSym("zext"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i32"),
					alSym("lv"),
					[]any{alSym("*"), []any{alSym("-"), alSym("nb"), 1}, 4},
				},
			},
		},
		[]any{
			alSym("vn2"),
			alSym("i64"),
			[]any{
				alSym("zext"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i32"),
					alSym("lv"),
					[]any{alSym("*"), []any{alSym("-"), alSym("nb"), 2}, 4},
				},
			},
		},
		[]any{alSym("j"), alSym("i64"), []any{alSym("-"), alSym("na"), alSym("nb")}},
	}, []any{
		alSym("while"),
		[]any{alSym(">="), alSym("j"), 0},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("luj"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("lu_i"), []any{alSym("shl"), alSym("j"), 2}}},
				},
				[]any{
					alSym("u2"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i32"), alSym("luj"), []any{alSym("*"), alSym("nb"), 4}},
					},
				},
				[]any{
					alSym("u1"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i32"),
							alSym("luj"),
							[]any{alSym("*"), []any{alSym("-"), alSym("nb"), 1}, 4},
						},
					},
				},
				[]any{
					alSym("u0"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i32"),
							alSym("luj"),
							[]any{alSym("*"), []any{alSym("-"), alSym("nb"), 2}, 4},
						},
					},
				},
				[]any{
					alSym("num"),
					alSym("i64"),
					[]any{alSym("or"), []any{alSym("shl"), alSym("u2"), 32}, alSym("u1")},
				},
				[]any{alSym("qhat"), alSym("i64"), []any{alSym("udiv"), alSym("num"), alSym("vn1")}},
				[]any{
					alSym("rhat"),
					alSym("i64"),
					[]any{alSym("-"), alSym("num"), []any{alSym("*"), alSym("qhat"), alSym("vn1")}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>="), alSym("qhat"), 4294967296},
				[]any{
					alSym("progn"),
					[]any{alSym("set!"), alSym("qhat"), 4294967295},
					[]any{
						alSym("set!"),
						alSym("rhat"),
						[]any{alSym("-"), alSym("num"), []any{alSym("*"), alSym("qhat"), alSym("vn1")}},
					},
				},
			},
			[]any{
				alSym("while"),
				[]any{
					alSym("and"),
					[]any{alSym("u<"), alSym("rhat"), 4294967296},
					[]any{
						alSym("u>"),
						[]any{alSym("*"), alSym("qhat"), alSym("vn2")},
						[]any{alSym("or"), []any{alSym("shl"), alSym("rhat"), 32}, alSym("u0")},
					},
				},
				[]any{alSym("set!"), alSym("qhat"), []any{alSym("-"), alSym("qhat"), 1}},
				[]any{alSym("set!"), alSym("rhat"), []any{alSym("+"), alSym("rhat"), alSym("vn1")}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("mcarry"), alSym("i64"), 0},
					[]any{alSym("sborrow"), alSym("i64"), 0},
					[]any{alSym("mi"), alSym("i64"), 0},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("pn"), alSym("i64"), []any{alSym("shr"), alSym("nb"), 1}},
						[]any{alSym("pj"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("u<"), alSym("pj"), alSym("pn")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("vw"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i64"), alSym("lv"), alSym("pj"), 8, 0},
								},
								[]any{alSym("pl"), alSym("i64"), []any{alSym("*"), alSym("qhat"), alSym("vw")}},
								[]any{alSym("ph"), alSym("i64"), []any{alSym("umulh"), alSym("qhat"), alSym("vw")}},
								[]any{alSym("plo"), alSym("i64"), []any{alSym("+"), alSym("pl"), alSym("mcarry")}},
								[]any{
									alSym("uw"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i64"), alSym("luj"), alSym("pj"), 8, 0},
								},
								[]any{
									alSym("dw"),
									alSym("i64"),
									[]any{alSym("-"), []any{alSym("-"), alSym("uw"), alSym("plo")}, alSym("sborrow")},
								},
							},
							[]any{
								alSym("set!"),
								alSym("mcarry"),
								[]any{
									alSym("+"),
									alSym("ph"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("plo"), alSym("pl")}, 1, 0},
								},
							},
							[]any{
								alSym("set!"),
								alSym("sborrow"),
								[]any{
									alSym("shr"),
									[]any{
										alSym("or"),
										[]any{alSym("and"), []any{alSym("xor"), alSym("uw"), -1}, alSym("plo")},
										[]any{
											alSym("and"),
											[]any{alSym("xor"), []any{alSym("xor"), alSym("uw"), alSym("plo")}, -1},
											alSym("dw"),
										},
									},
									63,
								},
							},
							[]any{alSym("storex"), alSym("i64"), alSym("luj"), alSym("pj"), 8, 0, alSym("dw")},
							[]any{alSym("set!"), alSym("pj"), []any{alSym("+"), alSym("pj"), 1}},
						},
					},
					[]any{alSym("set!"), alSym("mi"), []any{alSym("shl"), alSym("pn"), 1}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("mi"), alSym("nb")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("vi"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), alSym("lv"), []any{alSym("*"), alSym("mi"), 4}},
								},
							},
							[]any{
								alSym("p"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("*"), alSym("qhat"), alSym("vi")}, alSym("mcarry")},
							},
							[]any{alSym("plo"), alSym("i64"), []any{alSym("and"), alSym("p"), 4294967295}},
							[]any{
								alSym("uji"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), alSym("luj"), []any{alSym("*"), alSym("mi"), 4}},
								},
							},
							[]any{
								alSym("sub"),
								alSym("i64"),
								[]any{alSym("-"), []any{alSym("-"), alSym("uji"), alSym("plo")}, alSym("sborrow")},
							},
						},
						[]any{alSym("set!"), alSym("mcarry"), []any{alSym("shr"), alSym("p"), 32}},
						[]any{
							alSym("set!"),
							alSym("sborrow"),
							[]any{alSym("select"), []any{alSym("<"), alSym("sub"), 0}, 1, 0},
						},
						[]any{
							alSym("store"),
							alSym("i32"),
							alSym("luj"),
							[]any{alSym("*"), alSym("mi"), 4},
							[]any{alSym("trunc"), alSym("i32"), alSym("sub")},
						},
						[]any{alSym("set!"), alSym("mi"), []any{alSym("+"), alSym("mi"), 1}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tsub"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{
									alSym("-"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), alSym("luj"), []any{alSym("*"), alSym("nb"), 4}},
									},
									alSym("mcarry"),
								},
								alSym("sborrow"),
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("luj"),
						[]any{alSym("*"), alSym("nb"), 4},
						[]any{alSym("trunc"), alSym("i32"), alSym("tsub")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("tsub"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("ac"), alSym("i64"), 0}, []any{alSym("ai"), alSym("i64"), 0}},
							[]any{alSym("set!"), alSym("qhat"), []any{alSym("-"), alSym("qhat"), 1}},
							[]any{
								alSym("while"),
								[]any{alSym("u<"), alSym("ai"), alSym("nb")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("sm"),
											alSym("i64"),
											[]any{
												alSym("+"),
												[]any{
													alSym("+"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i32"), alSym("luj"), []any{alSym("*"), alSym("ai"), 4}},
													},
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i32"), alSym("lv"), []any{alSym("*"), alSym("ai"), 4}},
													},
												},
												alSym("ac"),
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("luj"),
										[]any{alSym("*"), alSym("ai"), 4},
										[]any{alSym("trunc"), alSym("i32"), alSym("sm")},
									},
									[]any{alSym("set!"), alSym("ac"), []any{alSym("shr"), alSym("sm"), 32}},
									[]any{alSym("set!"), alSym("ai"), []any{alSym("+"), alSym("ai"), 1}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("luj"),
								[]any{alSym("*"), alSym("nb"), 4},
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("+"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i32"), alSym("luj"), []any{alSym("*"), alSym("nb"), 4}},
										},
										alSym("ac"),
									},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("is_mod"), 0},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("lq2"),
					[]any{alSym("*"), alSym("j"), 4},
					[]any{alSym("trunc"), alSym("i32"), alSym("qhat")},
				},
			},
		},
		[]any{alSym("set!"), alSym("j"), []any{alSym("-"), alSym("j"), 1}},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), alSym("is_mod"), 0},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("s"), 0},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ri"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("ri"), alSym("nb")},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("lr2"),
						[]any{alSym("*"), alSym("ri"), 4},
						[]any{alSym("load"), alSym("i32"), alSym("lu"), []any{alSym("*"), alSym("ri"), 4}},
					},
					[]any{alSym("set!"), alSym("ri"), []any{alSym("+"), alSym("ri"), 1}},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ls"), alSym("i64"), []any{alSym("-"), 32, alSym("s")}},
					[]any{alSym("ri"), alSym("i64"), 0},
					[]any{alSym("nbm1"), alSym("i64"), []any{alSym("-"), alSym("nb"), 1}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("ri"), alSym("nbm1")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("w0"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), alSym("lu"), []any{alSym("*"), alSym("ri"), 4}},
								},
							},
							[]any{
								alSym("w1"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										alSym("lu"),
										[]any{alSym("*"), []any{alSym("+"), alSym("ri"), 1}, 4},
									},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i32"),
							alSym("lr2"),
							[]any{alSym("*"), alSym("ri"), 4},
							[]any{
								alSym("trunc"),
								alSym("i32"),
								[]any{
									alSym("or"),
									[]any{alSym("shr"), alSym("w0"), alSym("s")},
									[]any{alSym("shl"), alSym("w1"), alSym("ls")},
								},
							},
						},
						[]any{alSym("set!"), alSym("ri"), []any{alSym("+"), alSym("ri"), 1}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("wlast"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), alSym("lu"), []any{alSym("*"), alSym("nbm1"), 4}},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("lr2"),
						[]any{alSym("*"), alSym("nbm1"), 4},
						[]any{alSym("trunc"), alSym("i32"), []any{alSym("shr"), alSym("wlast"), alSym("s")}},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("sa"), alSym("sb")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ri"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("ri"), alSym("nb")},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), alSym("lu"), []any{alSym("*"), alSym("ri"), 4}},
							},
							0,
						},
						[]any{alSym("progn"), []any{alSym("set!"), alSym("rem_nz"), 1}, []any{alSym("break")}},
					},
					[]any{alSym("set!"), alSym("ri"), []any{alSym("+"), alSym("ri"), 1}},
				},
			},
		},
	}}}}
}

// Wave 1 numeric routines rt_divmod_big (part 7 of 14 of xa-air-rt-w1n-big-routines).
// local
func xaAirRtW1nBigPart7() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_divmod_big", alList(alList(alSym("a"), alSym("val")), alList(alSym("b"), alSym("val")), alList(alSym("is_mod"), alSym("i64"))), alSym("->"), alList(alSym("val")), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alSym("is_mod"), 0), alList(alSym("=="), alList(alSym("call"), "rt_f64_both", alSym("a"), alSym("b")), 1)), alList(alSym("tailcall"), "rt_b_f64_div", alSym("a"), alSym("b"))), alList(alSym("if"), alList(alSym("=="), alList(alSym("val->i64"), alSym("b")), 0), alList(alSym("let"), alList(alList(alSym("ta"), alSym("i64"), alList(alSym("and"), alList(alSym("val->i64"), alSym("a")), 7))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("ta"), 0), alList(alSym("!="), alSym("ta"), 6)), alList(alSym("progn"), alList(alSym("call-void"), "rt_err_not_num"), alList(alSym("ret"), alList(nil)))), alList(alSym("call-void"), "rt_div_zero"), alList(alSym("ret"), alList(nil)))), alList(alSym("let*"), alList(alList(alSym("ba"), alSym("val"), alList(alSym("call"), "rt_to_big", alSym("a"))), alList(alSym("bb"), alSym("val"), alList(alSym("call"), "rt_to_big", alSym("b"))), alList(alSym("oa0"), alSym("i64"), alList(alSym("-"), alList(alSym("val->i64"), alSym("ba")), 6)), alList(alSym("ob0"), alSym("i64"), alList(alSym("-"), alList(alSym("val->i64"), alSym("bb")), 6)), alList(alSym("sa"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("oa0")), 8)), alList(alSym("sb"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ob0")), 8)), alList(alSym("na"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("oa0")), 16)), alList(alSym("nb"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ob0")), 16))), alList(alSym("while"), alList(alSym("and"), alList(alSym(">"), alSym("na"), 1), alList(alSym("=="), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("oa0"), 24)), alList(alSym("*"), alList(alSym("-"), alSym("na"), 1), 4))), 0)), alList(alSym("set!"), alSym("na"), alList(alSym("-"), alSym("na"), 1))), alList(alSym("while"), alList(alSym("and"), alList(alSym(">"), alSym("nb"), 1), alList(alSym("=="), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("ob0"), 24)), alList(alSym("*"), alList(alSym("-"), alSym("nb"), 1), 4))), 0)), alList(alSym("set!"), alSym("nb"), alList(alSym("-"), alSym("nb"), 1))), alList(alSym("if"), alList(alSym("or"), alList(alSym("<="), alSym("nb"), 0), alList(alSym("and"), alList(alSym("=="), alSym("nb"), 1), alList(alSym("=="), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("ob0"), 24)), 0)), 0))), alList(alSym("progn"), alList(alSym("call-void"), "rt_div_zero"), alList(alSym("ret"), alList(nil)))), alList(alSym("if"), alList(alSym("and"), alList(alSym("<="), alSym("na"), 2), alList(alSym("<="), alSym("nb"), 2), alList(alSym("!="), alList(alSym("tc-load"), alSym("sandbox")), 2)), alList(alSym("let*"), alList(alList(alSym("ua"), alSym("i64"), alList(alSym("call"), "rt_w1n_big_u64", alList(alSym("i64->ptr"), alSym("oa0")), alSym("na"))), alList(alSym("ub"), alSym("i64"), alList(alSym("call"), "rt_w1n_big_u64", alList(alSym("i64->ptr"), alSym("ob0")), alSym("nb"))), alList(alSym("q"), alSym("i64"), alList(alSym("udiv"), alSym("ua"), alSym("ub"))), alList(alSym("r"), alSym("i64"), alList(alSym("-"), alSym("ua"), alList(alSym("*"), alSym("q"), alSym("ub"))))), alList(alSym("if"), alList(alSym("=="), alSym("is_mod"), 0), alList(alSym("if"), alList(alSym("=="), alSym("sa"), alSym("sb")), alList(alSym("tailcall"), "rt_u64_to_val", alSym("q")), alList(alSym("tailcall"), "rt_w1n_signed_u64", alList(alSym("+"), alSym("q"), alList(alSym("select"), alList(alSym("!="), alSym("r"), 0), 1, 0)), -1))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("r"), 0), alList(alSym("!="), alSym("sa"), alSym("sb"))), alList(alSym("set!"), alSym("r"), alList(alSym("-"), alSym("ub"), alSym("r")))), alList(alSym("tailcall"), "rt_w1n_signed_u64", alSym("r"), alSym("sb")))), alList(alSym("if"), alList(alSym("=="), alList(alSym("tc-load"), alSym("sandbox")), 2), alList(alSym("call-void"), "rt_w1n_sb_charge", alList(alSym("if"), alList(alSym("or"), alList(alSym("=="), alSym("nb"), 1), alList(alSym("u<"), alSym("na"), alSym("nb"))), alList(alSym("+"), alSym("na"), 1), alList(alSym("+"), alList(alSym("*"), alList(alSym("-"), alList(alSym("+"), alSym("na"), 1), alSym("nb")), alSym("nb")), alList(alSym("+"), alSym("na"), 1))))), alList(alSym("let"), alList(alList(alSym("q_big"), alSym("val"), alList(alSym("if"), alList(alSym("=="), alSym("is_mod"), 0), alList(alSym("call"), "rt_alloc_big", alSym("na"), 1), alList(alSym("i64->val"), 0))), alList(alSym("r_big"), alSym("val"), alList(alSym("if"), alList(alSym("!="), alSym("is_mod"), 0), alList(alSym("call"), "rt_alloc_big", alList(alSym("+"), alSym("nb"), 1), 1), alList(alSym("i64->val"), 0))), alList(alSym("rem_nz"), alSym("i64"), 0)), alList(alSym("let*"), alList(alList(alSym("la"), alSym("ptr"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("-"), alList(alSym("val->i64"), alSym("ba")), 6), 24))), alList(alSym("lb"), alSym("ptr"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("-"), alList(alSym("val->i64"), alSym("bb")), 6), 24))), alList(alSym("lq"), alSym("ptr"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("-"), alList(alSym("val->i64"), alSym("q_big")), 6), 24))), alList(alSym("lr"), alSym("ptr"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("-"), alList(alSym("val->i64"), alSym("r_big")), 6), 24)))), alList(alSym("if"), alList(alSym("=="), alSym("nb"), 1), alList(alSym("let"), alList(alList(alSym("d0"), alSym("i64"), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alSym("lb"), 0))), alList(alSym("rem"), alSym("i64"), 0), alList(alSym("k"), alSym("i64"), alSym("na"))), alList(alSym("while"), alList(alSym(">"), alSym("k"), 0), alList(alSym("set!"), alSym("k"), alList(alSym("-"), alSym("k"), 1)), alList(alSym("let*"), alList(alList(alSym("cur"), alSym("i64"), alList(alSym("or"), alList(alSym("shl"), alSym("rem"), 32), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alSym("la"), alList(alSym("*"), alSym("k"), 4))))), alList(alSym("qdigit"), alSym("i64"), alList(alSym("udiv"), alSym("cur"), alSym("d0")))), alList(alSym("set!"), alSym("rem"), alList(alSym("-"), alSym("cur"), alList(alSym("*"), alSym("qdigit"), alSym("d0")))), alList(alSym("if"), alList(alSym("=="), alSym("is_mod"), 0), alList(alSym("store"), alSym("i32"), alSym("lq"), alList(alSym("*"), alSym("k"), 4), alList(alSym("trunc"), alSym("i32"), alSym("qdigit")))))), alList(alSym("if"), alList(alSym("!="), alSym("rem"), 0), alList(alSym("set!"), alSym("rem_nz"), 1)), alList(alSym("if"), alList(alSym("!="), alSym("is_mod"), 0), alList(alSym("store"), alSym("i32"), alSym("lr"), 0, alList(alSym("trunc"), alSym("i32"), alSym("rem"))))), alList(alSym("if"), alList(alSym("u<"), alSym("na"), alSym("nb")), alList(alSym("let"), alList(alList(alSym("ci"), alSym("i64"), 0)), alList(alSym("while"), alList(alSym("u<"), alSym("ci"), alSym("na")), alList(alSym("let"), alList(alList(alSym("w"), alSym("i32"), alList(alSym("load"), alSym("i32"), alSym("la"), alList(alSym("*"), alSym("ci"), 4)))), alList(alSym("if"), alList(alSym("!="), alList(alSym("zext"), alSym("i64"), alSym("w")), 0), alList(alSym("set!"), alSym("rem_nz"), 1)), alList(alSym("if"), alList(alSym("!="), alSym("is_mod"), 0), alList(alSym("store"), alSym("i32"), alSym("lr"), alList(alSym("*"), alSym("ci"), 4), alSym("w")))), alList(alSym("set!"), alSym("ci"), alList(alSym("+"), alSym("ci"), 1)))), alUnquote(xaAirRtW1nDivmodKnuthD()))), alList(alSym("if"), alList(alSym("=="), alSym("is_mod"), 0), alList(alSym("let"), alList(alList(alSym("qv"), alSym("val"), alList(alSym("call"), "rt_big_norm", alSym("q_big")))), alList(alSym("if"), alList(alSym("=="), alSym("sa"), alSym("sb")), alList(alSym("ret"), alSym("qv"))), alList(alSym("if"), alList(alSym("!="), alSym("rem_nz"), 0), alList(alSym("set!"), alSym("qv"), alList(alSym("call"), "rt_add2", alSym("qv"), alList(alSym("i64->val"), 8)))), alList(alSym("tailcall"), "rt_neg", alSym("qv"))), alList(alSym("let"), alList(alList(alSym("rv"), alSym("val"), alList(alSym("call"), "rt_big_norm", alSym("r_big")))), alList(alSym("if"), alList(alSym("=="), alList(alSym("val->i64"), alSym("rv")), 0), alList(alSym("ret"), alList(alSym("i64->val"), 0))), alList(alSym("if"), alList(alSym("=="), alSym("sa"), alSym("sb")), alList(alSym("if"), alList(alSym(">="), alSym("sb"), 0), alList(alSym("ret"), alSym("rv")), alList(alSym("tailcall"), "rt_neg", alSym("rv"))), alList(alSym("let"), alList(alList(alSym("br"), alSym("val"), alList(alSym("call"), "rt_to_big", alSym("rv")))), alList(alSym("tailcall"), "rt_big_sub_abs", alSym("bb"), alSym("br"), alSym("sb"))))))))))))
}

// Wave 1 numeric routines rt_div2 through rt_cmp (part 8 of 14 of xa-air-rt-w1n-big-routines).
// local
func xaAirRtW1nBigPart8() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_div2",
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
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
						[]any{alSym("!="), alSym("wb"), 0},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("not"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("wa"), -9223372036854775808},
								[]any{alSym("=="), alSym("wb"), -8},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("q"), alSym("i64"), []any{alSym("sdiv"), alSym("wa"), alSym("wb")}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("<"), []any{alSym("xor"), alSym("wa"), alSym("wb")}, 0},
									[]any{alSym("!="), alSym("wa"), []any{alSym("*"), alSym("q"), alSym("wb")}},
								},
								[]any{alSym("set!"), alSym("q"), []any{alSym("-"), alSym("q"), 1}},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("q"), 3}}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), alSym("wa"), 7}, 6},
						[]any{alSym("=="), []any{alSym("and"), alSym("wb"), 7}, 0},
						[]any{alSym("!="), alSym("wb"), 0},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					},
					[]any{alSym("tailcall"), "rt_w1n_div_big_fixnum", alSym("a"), alSym("b")},
				},
			},
			[]any{alSym("tailcall"), "rt_divmod_big", alSym("a"), alSym("b"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_div_big_fixnum",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("divisor"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("b")}, 3},
					},
					[]any{
						alSym("d"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("<"), alSym("divisor"), 0},
							[]any{alSym("-"), 0, alSym("divisor")},
							alSym("divisor"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("d"), 4294967295},
					[]any{alSym("tailcall"), "rt_divmod_big", alSym("a"), alSym("b"), 0},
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
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 6}},
								16,
							},
						},
						[]any{
							alSym("neg"),
							alSym("i64"),
							[]any{
								alSym("select"),
								[]any{
									alSym("<"),
									[]any{
										alSym("xor"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 6}},
											8,
										},
										alSym("divisor"),
									},
									0,
								},
								1,
								0,
							},
						},
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{
								alSym("call"),
								"rt_w1n_alloc_big_raw",
								alSym("na"),
								[]any{alSym("select"), []any{alSym("!="), alSym("neg"), 0}, -1, 1},
							},
						},
						[]any{
							alSym("la"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("a")}, 18}},
						},
						[]any{
							alSym("lq"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 18}},
						},
						[]any{alSym("rem"), alSym("i64"), 0},
						[]any{alSym("k"), alSym("i64"), alSym("na")},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("k"), 0},
						[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cur"),
									alSym("i64"),
									[]any{
										alSym("or"),
										[]any{alSym("shl"), alSym("rem"), 32},
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("la"), alSym("k"), 4, 0},
										},
									},
								},
								[]any{alSym("q"), alSym("i64"), []any{alSym("udiv"), alSym("cur"), alSym("d")}},
							},
							[]any{
								alSym("set!"),
								alSym("rem"),
								[]any{alSym("-"), alSym("cur"), []any{alSym("*"), alSym("q"), alSym("d")}},
							},
							[]any{
								alSym("storex"),
								alSym("i32"),
								alSym("lq"),
								alSym("k"),
								4,
								0,
								[]any{alSym("trunc"), alSym("i32"), alSym("q")},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("!="), alSym("neg"), 0}, []any{alSym("!="), alSym("rem"), 0}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("i"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("u<"), alSym("i"), alSym("na")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("v"),
											alSym("i64"),
											[]any{
												alSym("+"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i32"), alSym("lq"), alSym("i"), 4, 0},
												},
												1,
											},
										},
									},
									[]any{
										alSym("storex"),
										alSym("i32"),
										alSym("lq"),
										alSym("i"),
										4,
										0,
										[]any{alSym("trunc"), alSym("i32"), alSym("v")},
									},
									[]any{alSym("if"), []any{alSym("u<"), alSym("v"), 4294967296}, []any{alSym("break")}},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
							},
						},
					},
					[]any{alSym("tailcall"), "rt_big_norm", alSym("out")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_mod2",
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
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
						[]any{alSym("!="), alSym("wb"), 0},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("not"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("wa"), -9223372036854775808},
								[]any{alSym("=="), alSym("wb"), -8},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("r"), alSym("i64"), []any{alSym("srem"), alSym("wa"), alSym("wb")}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("r"), 0},
									[]any{alSym("<"), []any{alSym("xor"), alSym("r"), alSym("wb")}, 0},
								},
								[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), alSym("wb")}},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), alSym("r")}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), alSym("wa"), 7}, 6},
						[]any{alSym("=="), []any{alSym("and"), alSym("wb"), 7}, 0},
						[]any{alSym("!="), alSym("wb"), 0},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					},
					[]any{alSym("tailcall"), "rt_w1n_mod_big_fixnum", alSym("a"), alSym("b")},
				},
			},
			[]any{alSym("tailcall"), "rt_divmod_big", alSym("a"), alSym("b"), 1},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_mod_big_fixnum",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 6}},
					},
					[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 16}},
					[]any{
						alSym("divisor"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("b")}, 3},
					},
					[]any{
						alSym("d"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("<"), alSym("divisor"), 0},
							[]any{alSym("-"), 0, alSym("divisor")},
							alSym("divisor"),
						},
					},
					[]any{alSym("r"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<="), alSym("d"), 4294967295},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("k"), alSym("i64"), alSym("n")}},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("k"), 0},
							[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
							[]any{
								alSym("set!"),
								alSym("r"),
								[]any{
									alSym("urem"),
									[]any{
										alSym("or"),
										[]any{alSym("shl"), alSym("r"), 32},
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("p"), alSym("k"), 4, 24},
										},
									},
									alSym("d"),
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("n"), 2},
						[]any{
							alSym("set!"),
							alSym("r"),
							[]any{alSym("urem"), []any{alSym("load"), alSym("i64"), alSym("p"), 24}, alSym("d")},
						},
						[]any{alSym("tailcall"), "rt_divmod_big", alSym("a"), alSym("b"), 1},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("r"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sa"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 8}}},
						[]any{
							alSym("if"),
							[]any{alSym("<"), []any{alSym("xor"), alSym("sa"), alSym("divisor")}, 0},
							[]any{alSym("set!"), alSym("r"), []any{alSym("-"), alSym("d"), alSym("r")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("divisor"), 0},
							[]any{alSym("set!"), alSym("r"), []any{alSym("-"), 0, alSym("r")}},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("r"), 3}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_cmp",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("if"), []any{alSym("<"), alSym("wa"), alSym("wb")}, []any{alSym("ret"), -1}},
						[]any{alSym("if"), []any{alSym(">"), alSym("wa"), alSym("wb")}, []any{alSym("ret"), 1}},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{alSym("tailcall"), "rt_w1n_cmp_slow", alSym("a"), alSym("b")},
			},
		},
	}
}

// Wave 1 numeric routines rt_w1n_cmp_slow through rt_b_fx_sub (part 9 of 14 of xa-air-rt-w1n-big-routines).
// local
func xaAirRtW1nBigPart9() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1n_cmp_slow",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
					[]any{alSym("ta"), alSym("i64"), []any{alSym("and"), alSym("wa"), 7}},
					[]any{alSym("tb"), alSym("i64"), []any{alSym("and"), alSym("wb"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("ta"), 5},
						[]any{alSym("=="), alSym("tb"), 5},
						[]any{
							alSym("=="),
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
						[]any{
							alSym("=="),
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
							216,
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("fa"),
								alSym("f64"),
								[]any{
									alSym("load"),
									alSym("f64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}},
									8,
								},
							},
							[]any{
								alSym("fb"),
								alSym("f64"),
								[]any{
									alSym("load"),
									alSym("f64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 5}},
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("not"), []any{alSym("f-ord"), alSym("fa"), alSym("fb")}},
							[]any{alSym("ret"), 2},
						},
						[]any{alSym("if"), []any{alSym("f<"), alSym("fa"), alSym("fb")}, []any{alSym("ret"), -1}},
						[]any{alSym("if"), []any{alSym("f>"), alSym("fa"), alSym("fb")}, []any{alSym("ret"), 1}},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("=="), alSym("ta"), 6}, []any{alSym("=="), alSym("tb"), 6}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sa"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 6}},
									8,
								},
							},
							[]any{
								alSym("sb"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 6}},
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("sa"), alSym("sb")},
							[]any{alSym("ret"), alSym("sa")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1n_sb_charge",
								[]any{
									alSym("+"),
									[]any{
										alSym("shr"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 6}},
											16,
										},
										6,
									},
									1,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("sa"), 0},
							[]any{alSym("tailcall"), "rt_big_cmp_abs", alSym("a"), alSym("b")},
						},
						[]any{
							alSym("ret"),
							[]any{alSym("-"), 0, []any{alSym("call"), "rt_big_cmp_abs", alSym("a"), alSym("b")}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("=="), alSym("ta"), 0}, []any{alSym("=="), alSym("tb"), 6}},
					[]any{
						alSym("ret"),
						[]any{
							alSym("-"),
							0,
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 6}},
								8,
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("=="), alSym("ta"), 6}, []any{alSym("=="), alSym("tb"), 0}},
					[]any{
						alSym("ret"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 6}},
							8,
						},
					},
				},
				[]any{alSym("call-void"), "rt_err_not_num"},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_cmp_i",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_f64_both", alSym("a"), alSym("b")}, 1},
				[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_num"}, []any{alSym("ret"), 0}},
			},
			[]any{alSym("tailcall"), "rt_cmp", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_lt_slow",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("c"), alSym("i64"), []any{alSym("call"), "rt_cmp", alSym("a"), alSym("b")}}},
				[]any{
					alSym("ret"),
					[]any{alSym("if"), []any{alSym("=="), alSym("c"), -1}, []any{alSym("true")}, []any{nil}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_lt",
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
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("wa"), alSym("wb")},
							[]any{alSym("true")},
							[]any{nil},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1n_lt_slow", alSym("a"), alSym("b")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_gt_slow",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("c"), alSym("i64"), []any{alSym("call"), "rt_cmp", alSym("a"), alSym("b")}}},
				[]any{
					alSym("ret"),
					[]any{alSym("if"), []any{alSym("=="), alSym("c"), 1}, []any{alSym("true")}, []any{nil}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_gt",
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
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("wa"), alSym("wb")},
							[]any{alSym("true")},
							[]any{nil},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1n_gt_slow", alSym("a"), alSym("b")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_le_slow",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("c"), alSym("i64"), []any{alSym("call"), "rt_cmp_i", alSym("a"), alSym("b")}}},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("c"), -1}, []any{alSym("=="), alSym("c"), 0}},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_le",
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
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("wa"), alSym("wb")},
							[]any{alSym("true")},
							[]any{nil},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1n_le_slow", alSym("a"), alSym("b")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_ge_slow",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("c"), alSym("i64"), []any{alSym("call"), "rt_cmp_i", alSym("a"), alSym("b")}}},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("c"), 1}, []any{alSym("=="), alSym("c"), 0}},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_ge",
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
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("wa"), alSym("wb")},
							[]any{alSym("true")},
							[]any{nil},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1n_ge_slow", alSym("a"), alSym("b")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_num_eq_slow",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("c"), alSym("i64"), []any{alSym("call"), "rt_cmp", alSym("a"), alSym("b")}}},
				[]any{
					alSym("ret"),
					[]any{alSym("if"), []any{alSym("=="), alSym("c"), 0}, []any{alSym("true")}, []any{nil}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_num_eq",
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
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("wa"), alSym("wb")},
							[]any{alSym("true")},
							[]any{nil},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1n_num_eq_slow", alSym("a"), alSym("b")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_div_zero_val",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_div_zero"},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_add",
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
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_w1n_fmt_bad"},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("wa"), alSym("wb")}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_sub",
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
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_w1n_fmt_bad"},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("-"), alSym("wa"), alSym("wb")}}},
			},
		},
	}
}

// Wave 1 numeric routines rt_b_fx_mul through rt_w1n_fmt_bad (part 10 of 14 of xa-air-rt-w1n-big-routines).
// local
func xaAirRtW1nBigPart10() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_fx_mul",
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
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_w1n_fmt_bad"},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("i64->val"), []any{alSym("*"), []any{alSym("sar"), alSym("wa"), 3}, alSym("wb")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_div",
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
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_w1n_fmt_bad"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wb"), 0},
					[]any{alSym("tailcall"), "rt_w1n_div_zero_val"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ax"), alSym("i64"), []any{alSym("sar"), alSym("wa"), 3}},
						[]any{alSym("bx"), alSym("i64"), []any{alSym("sar"), alSym("wb"), 3}},
						[]any{alSym("q"), alSym("i64"), []any{alSym("sdiv"), alSym("ax"), alSym("bx")}},
						[]any{alSym("r"), alSym("i64"), []any{alSym("srem"), alSym("ax"), alSym("bx")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("r"), 0},
							[]any{alSym("<"), []any{alSym("xor"), alSym("r"), alSym("bx")}, 0},
						},
						[]any{alSym("set!"), alSym("q"), []any{alSym("-"), alSym("q"), 1}},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("q"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_mod",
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
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_w1n_fmt_bad"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wb"), 0},
					[]any{alSym("tailcall"), "rt_w1n_div_zero_val"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ax"), alSym("i64"), []any{alSym("sar"), alSym("wa"), 3}},
						[]any{alSym("bx"), alSym("i64"), []any{alSym("sar"), alSym("wb"), 3}},
						[]any{alSym("r"), alSym("i64"), []any{alSym("srem"), alSym("ax"), alSym("bx")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("r"), 0},
							[]any{alSym("<"), []any{alSym("xor"), alSym("r"), alSym("bx")}, 0},
						},
						[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), alSym("bx")}},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("r"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_lt",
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
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_w1n_fmt_bad"},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("wa"), alSym("wb")},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_gt",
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
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_w1n_fmt_bad"},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("wa"), alSym("wb")},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_le",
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
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_w1n_fmt_bad"},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("wa"), alSym("wb")},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_ge",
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
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_w1n_fmt_bad"},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("wa"), alSym("wb")},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_eq",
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
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("wa"), alSym("wb")}, 7}, 0},
					[]any{alSym("tailcall"), "rt_w1n_fmt_bad"},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("wa"), alSym("wb")},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_fx_sub_v",
			[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("av"), alSym("i64"), []any{alSym("ptr->i64"), alSym("argv")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("argc"), 1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("w0"),
								alSym("i64"),
								[]any{
									alSym("val->i64"),
									[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 0, 8, 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("w0"), 7}, 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_err_not_num"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("-"), 0, alSym("w0")}}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("argc"), 2},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("w0"),
								alSym("i64"),
								[]any{
									alSym("val->i64"),
									[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 0, 8, 0},
								},
							},
							[]any{
								alSym("w1"),
								alSym("i64"),
								[]any{
									alSym("val->i64"),
									[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, 1, 8, 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("or"), alSym("w0"), alSym("w1")}, 7}, 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_err_not_num"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("-"), alSym("w0"), alSym("w1")}}},
					},
				},
				[]any{alSym("call-void"), "rt_err_arity"},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_number_to_string",
			[]any{[]any{alSym("n"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("n")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("u<="), alSym("w"), 792},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("tbl"),
										alSym("i64"),
										[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1n_i100_strs"}},
									},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("i64->val"),
										[]any{alSym("or"), []any{alSym("+"), alSym("tbl"), []any{alSym("*"), alSym("w"), 3}}, 2},
									},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("mask"), alSym("i64"), []any{alSym("sar"), alSym("w"), 63}},
								[]any{alSym("x"), alSym("i64"), []any{alSym("sar"), alSym("w"), 3}},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1n_fmt_u64",
								[]any{alSym("-"), []any{alSym("xor"), alSym("x"), alSym("mask")}, alSym("mask")},
								[]any{alSym("and"), alSym("mask"), 1},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("w"), 7}, 6},
					[]any{alSym("tailcall"), "rt_w1n_fmt_big", alSym("n")},
				},
				[]any{alSym("tailcall"), "rt_w1n_fmt_bad"},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_fmt_bad",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_err_not_num"},
			[]any{alSym("ret"), []any{nil}},
		},
	}
}

// Wave 1 numeric routines rt_w1n_fmt_u64 through rt_w1n_fmt_big_stack (part 11 of 14 of xa-air-rt-w1n-big-routines).
// local
func xaAirRtW1nBigPart11() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1n_fmt_u64",
			[]any{[]any{alSym("u"), alSym("i64")}, []any{alSym("neg"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u>="), alSym("u"), 10000},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("u"), 100000000},
					[]any{alSym("tailcall"), "rt_w1n_fmt_u64_d8", alSym("u"), alSym("neg")},
					[]any{alSym("tailcall"), "rt_w1n_fmt_u64_long", alSym("u"), alSym("neg")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u<"), alSym("u"), 10},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("d1"), alSym("i64"), []any{alSym("+"), alSym("u"), 48}},
						[]any{
							alSym("d_out"),
							alSym("i64"),
							[]any{
								alSym("select"),
								[]any{alSym("!="), alSym("neg"), 0},
								[]any{alSym("or"), []any{alSym("shl"), alSym("d1"), 8}, 45},
								alSym("d1"),
							},
						},
						[]any{alSym("l_out"), alSym("i64"), []any{alSym("+"), 1, alSym("neg")}},
						[]any{alSym("hp"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("hp"), 24}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u<"), alSym("end"), alSym("hp")},
							[]any{alSym("u>"), alSym("end"), []any{alSym("hl-get")}},
						},
						[]any{alSym("tailcall"), "rt_w1n_fmt_short_slow", alSym("d_out"), alSym("l_out")},
					},
					[]any{alSym("hp-set"), alSym("end")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp")}}},
						[]any{alSym("store"), alSym("i64"), alSym("p"), 0, 6160},
						[]any{alSym("store"), alSym("i64"), alSym("p"), 8, alSym("l_out")},
						[]any{alSym("store"), alSym("i64"), alSym("p"), 16, alSym("d_out")},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("hp"), 2}}},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tbl_i"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_digits100"}}, 14},
					},
					[]any{alSym("digits"), alSym("i64"), 0},
					[]any{alSym("len"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("u"), 100},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("digits"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i16"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tbl_i"), []any{alSym("shl"), alSym("u"), 1}}},
									0,
								},
							},
						},
						[]any{alSym("set!"), alSym("len"), 2},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("q"), alSym("i64"), []any{alSym("shr"), []any{alSym("*"), alSym("u"), 5243}, 19}},
							[]any{
								alSym("r"),
								alSym("i64"),
								[]any{alSym("-"), alSym("u"), []any{alSym("*"), alSym("q"), 100}},
							},
							[]any{
								alSym("lo"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i16"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tbl_i"), []any{alSym("shl"), alSym("r"), 1}}},
										0,
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("q"), 10},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("digits"),
									[]any{alSym("or"), []any{alSym("+"), alSym("q"), 48}, []any{alSym("shl"), alSym("lo"), 8}},
								},
								[]any{alSym("set!"), alSym("len"), 3},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("digits"),
									[]any{
										alSym("or"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i16"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tbl_i"), []any{alSym("shl"), alSym("q"), 1}}},
												0,
											},
										},
										[]any{alSym("shl"), alSym("lo"), 16},
									},
								},
								[]any{alSym("set!"), alSym("len"), 4},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("d_out"),
							alSym("i64"),
							[]any{
								alSym("select"),
								[]any{alSym("!="), alSym("neg"), 0},
								[]any{alSym("or"), []any{alSym("shl"), alSym("digits"), 8}, 45},
								alSym("digits"),
							},
						},
						[]any{alSym("l_out"), alSym("i64"), []any{alSym("+"), alSym("len"), alSym("neg")}},
						[]any{alSym("hp"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("hp"), 24}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u<"), alSym("end"), alSym("hp")},
							[]any{alSym("u>"), alSym("end"), []any{alSym("hl-get")}},
						},
						[]any{alSym("tailcall"), "rt_w1n_fmt_short_slow", alSym("d_out"), alSym("l_out")},
					},
					[]any{alSym("hp-set"), alSym("end")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp")}}},
						[]any{alSym("store"), alSym("i64"), alSym("p"), 0, 6160},
						[]any{alSym("store"), alSym("i64"), alSym("p"), 8, alSym("l_out")},
						[]any{alSym("store"), alSym("i64"), alSym("p"), 16, alSym("d_out")},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("hp"), 2}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_fmt_short_slow",
			[]any{[]any{alSym("digits"), alSym("i64")}, []any{alSym("len"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("len")}}},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
					16,
					alSym("digits"),
				},
				[]any{alSym("ret"), alSym("s")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_fmt_neg8_slow",
			[]any{[]any{alSym("digits"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_str_alloc", 9}},
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
					},
				},
				[]any{alSym("store"), alSym("i8"), alSym("p"), 16, []any{alSym("trunc"), alSym("i8"), 45}},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 17, alSym("digits")},
				[]any{alSym("ret"), alSym("s")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_fmt_big",
			[]any{[]any{alSym("n"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("obj"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("n")}, 6}},
					},
					[]any{alSym("sign"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("obj"), 8}},
					[]any{alSym("nl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("obj"), 16}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<="), alSym("nl"), 0},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_zero_str"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("call-void"),
						"rt_w1n_sb_charge",
						[]any{
							alSym("+"),
							[]any{alSym("*"), alSym("nl"), alSym("nl")},
							[]any{alSym("+"), alSym("nl"), 1},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<="), alSym("nl"), 2},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("p"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("n")}, 6}},
							},
							[]any{
								alSym("lo"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 24}},
							},
							[]any{
								alSym("hi"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("nl"), 2},
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 28}},
									0,
								},
							},
							[]any{
								alSym("u"),
								alSym("i64"),
								[]any{alSym("or"), alSym("lo"), []any{alSym("shl"), alSym("hi"), 32}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("u"), 0},
							[]any{alSym("ret"), []any{alSym("data"), "rt_d_zero_str"}},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1n_fmt_u64",
							alSym("u"),
							[]any{alSym("select"), []any{alSym("<"), alSym("sign"), 0}, 1, 0},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("nl"), 32},
						[]any{alSym("<="), alSym("nl"), 256},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("floor"), alSym("i64"), []any{alSym("tc-load"), alSym("stack-limit")}},
							[]any{alSym("fp"), alSym("i64"), []any{alSym("fp-get")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("floor"), 0},
								[]any{alSym("u>"), alSym("fp"), alSym("floor")},
								[]any{alSym("u>"), []any{alSym("-"), alSym("fp"), alSym("floor")}, 8192},
							},
							[]any{alSym("tailcall"), "rt_w1n_fmt_big_stack", alSym("n"), alSym("nl"), alSym("sign")},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("maxd"), alSym("i64"), []any{alSym("+"), []any{alSym("*"), alSym("nl"), 10}, 16}},
						[]any{alSym("digits"), alSym("val"), []any{nil}},
						[]any{
							alSym("use_stk"),
							alSym("i64"),
							[]any{alSym("select"), []any{alSym("<="), alSym("nl"), 32}, 1, 0},
						},
						[]any{alSym("work"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 128}}},
						[]any{alSym("buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 352}}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("use_stk"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("limbs"), alSym("val"), []any{alSym("call"), "rt_alloc_big", alSym("nl"), 1}}},
							[]any{alSym("set!"), alSym("digits"), []any{alSym("call"), "rt_str_alloc", alSym("maxd")}},
							[]any{
								alSym("set!"),
								alSym("work"),
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("limbs")}, 18},
							},
							[]any{
								alSym("set!"),
								alSym("buf"),
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("digits")}, 14},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("wp"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1n_fmt_big_digits",
									alSym("n"),
									alSym("nl"),
									alSym("sign"),
									[]any{alSym("i64->ptr"), alSym("work")},
									[]any{alSym("i64->ptr"), alSym("buf")},
									alSym("maxd"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("wp"), 0},
							[]any{alSym("ret"), []any{alSym("data"), "rt_d_zero_str"}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("out_len"), alSym("i64"), []any{alSym("-"), alSym("maxd"), alSym("wp")}},
								[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("out_len")}},
								[]any{
									alSym("src"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("use_stk"), 0},
										alSym("buf"),
										[]any{alSym("+"), []any{alSym("val->i64"), alSym("digits")}, 14},
									},
								},
								[]any{
									alSym("dst"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 14}},
								},
							},
							[]any{
								alSym("memcpy"),
								alSym("dst"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("src"), alSym("wp")}},
								alSym("out_len"),
							},
							[]any{alSym("ret"), alSym("out")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_fmt_big_stack",
			[]any{
				[]any{alSym("n"), alSym("val")},
				[]any{alSym("nl"), alSym("i64")},
				[]any{alSym("sign"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("work"), alSym("ptr"), []any{alSym("alloca"), 1024}},
					[]any{alSym("buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 2576}}},
					[]any{alSym("cap"), alSym("i64"), []any{alSym("+"), []any{alSym("*"), alSym("nl"), 10}, 16}},
					[]any{
						alSym("wp"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_w1n_fmt_big_digits",
							alSym("n"),
							alSym("nl"),
							alSym("sign"),
							alSym("work"),
							[]any{alSym("i64->ptr"), alSym("buf")},
							alSym("cap"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("wp"), 0},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_zero_str"}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("len"), alSym("i64"), []any{alSym("-"), alSym("cap"), alSym("wp")}},
						[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("len")}},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 14}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("buf"), alSym("wp")}},
						alSym("len"),
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
	}
}

// Wave 1 numeric routines rt_w1n_fmt_big_digits through rt_cstr_to_num (part 12 of 14 of xa-air-rt-w1n-big-routines).
// local
func xaAirRtW1nBigPart12() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1n_fmt_big_digits",
			[]any{
				[]any{alSym("n"), alSym("val")},
				[]any{alSym("nl"), alSym("i64")},
				[]any{alSym("sign"), alSym("i64")},
				[]any{alSym("work"), alSym("ptr")},
				[]any{alSym("digits"), alSym("ptr")},
				[]any{alSym("maxd"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("memcpy"),
				alSym("work"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("n")}, 18}},
				[]any{alSym("shl"), alSym("nl"), 2},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur_n"), alSym("i64"), alSym("nl")},
					[]any{alSym("wp"), alSym("i64"), alSym("maxd")},
					[]any{
						alSym("tbl"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_digits100"}}, 14},
						},
					},
					[]any{alSym("m1e9"), alSym("i64"), 4835703278458517},
					[]any{alSym("m25"), alSym("i64"), 2951479051793528259},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("cur_n"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("loadx"), alSym("i32"), alSym("work"), []any{alSym("-"), alSym("cur_n"), 1}, 4, 0},
							0,
						},
						[]any{alSym("break")},
						[]any{alSym("set!"), alSym("cur_n"), []any{alSym("-"), alSym("cur_n"), 1}},
					},
				},
				[]any{alSym("if"), []any{alSym("<="), alSym("cur_n"), 0}, []any{alSym("ret"), -1}},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("cur_n"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("rem"), alSym("i64"), 0}, []any{alSym("di"), alSym("i64"), alSym("cur_n")}},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("di"), 0},
							[]any{alSym("set!"), alSym("di"), []any{alSym("-"), alSym("di"), 1}},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("cur"),
										alSym("i64"),
										[]any{
											alSym("or"),
											[]any{alSym("shl"), alSym("rem"), 32},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("work"), alSym("di"), 4, 0},
											},
										},
									},
									[]any{
										alSym("q"),
										alSym("i64"),
										[]any{
											alSym("shr"),
											[]any{alSym("umulh"), []any{alSym("shr"), alSym("cur"), 9}, alSym("m1e9")},
											9,
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("rem"),
									[]any{alSym("-"), alSym("cur"), []any{alSym("*"), alSym("q"), 1000000000}},
								},
								[]any{
									alSym("storex"),
									alSym("i32"),
									alSym("work"),
									alSym("di"),
									4,
									0,
									[]any{alSym("trunc"), alSym("i32"), alSym("q")},
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("cur_n"), 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{alSym("loadx"), alSym("i32"), alSym("work"), []any{alSym("-"), alSym("cur_n"), 1}, 4, 0},
									0,
								},
								[]any{alSym("break")},
								[]any{alSym("set!"), alSym("cur_n"), []any{alSym("-"), alSym("cur_n"), 1}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("cur_n"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("k"), alSym("i64"), 0}},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("wp"), 9},
									[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), -1}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), 4},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("q"),
												alSym("i64"),
												[]any{
													alSym("shr"),
													[]any{alSym("umulh"), []any{alSym("shr"), alSym("rem"), 2}, alSym("m25")},
													2,
												},
											},
											[]any{
												alSym("r"),
												alSym("i64"),
												[]any{alSym("-"), alSym("rem"), []any{alSym("*"), alSym("q"), 100}},
											},
										},
										[]any{alSym("set!"), alSym("rem"), alSym("q")},
										[]any{alSym("set!"), alSym("wp"), []any{alSym("-"), alSym("wp"), 2}},
										[]any{
											alSym("store"),
											alSym("i16"),
											alSym("digits"),
											alSym("wp"),
											[]any{alSym("loadx"), alSym("i16"), alSym("tbl"), alSym("r"), 2, 0},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
									},
								},
								[]any{alSym("set!"), alSym("wp"), []any{alSym("-"), alSym("wp"), 1}},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("digits"),
									alSym("wp"),
									[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), alSym("rem"), 48}},
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("while"),
									[]any{alSym("u>="), alSym("rem"), 100},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("wp"), 2},
										[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), -1}},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("q"),
												alSym("i64"),
												[]any{
													alSym("shr"),
													[]any{alSym("umulh"), []any{alSym("shr"), alSym("rem"), 2}, alSym("m25")},
													2,
												},
											},
											[]any{
												alSym("r"),
												alSym("i64"),
												[]any{alSym("-"), alSym("rem"), []any{alSym("*"), alSym("q"), 100}},
											},
										},
										[]any{alSym("set!"), alSym("rem"), alSym("q")},
										[]any{alSym("set!"), alSym("wp"), []any{alSym("-"), alSym("wp"), 2}},
										[]any{
											alSym("store"),
											alSym("i16"),
											alSym("digits"),
											alSym("wp"),
											[]any{alSym("loadx"), alSym("i16"), alSym("tbl"), alSym("r"), 2, 0},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("rem"), 10},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("wp"), 2},
											[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), -1}},
										},
										[]any{alSym("set!"), alSym("wp"), []any{alSym("-"), alSym("wp"), 2}},
										[]any{
											alSym("store"),
											alSym("i16"),
											alSym("digits"),
											alSym("wp"),
											[]any{alSym("loadx"), alSym("i16"), alSym("tbl"), alSym("rem"), 2, 0},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("rem"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym("<="), alSym("wp"), 0},
												[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), -1}},
											},
											[]any{alSym("set!"), alSym("wp"), []any{alSym("-"), alSym("wp"), 1}},
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("digits"),
												alSym("wp"),
												[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), alSym("rem"), 48}},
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
					[]any{alSym("<"), alSym("sign"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("wp"), 0},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), -1}},
						},
						[]any{alSym("set!"), alSym("wp"), []any{alSym("-"), alSym("wp"), 1}},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("digits"),
							alSym("wp"),
							[]any{alSym("trunc"), alSym("i8"), 45},
						},
					},
				},
				[]any{alSym("ret"), alSym("wp")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_cstr_to_num",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("call-void"), "rt_w1n_s2n_ws_fuel", alSym("buf"), alSym("n")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("fast"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1n_parse_fixnum_fast", alSym("buf"), alSym("n")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("fast"), 7}, 0},
					[]any{alSym("ret"), []any{alSym("i64->val"), alSym("fast")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("n"), 67108864},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("i"), alSym("i64"), []any{alSym("shr"), alSym("fast"), 2}},
						[]any{alSym("neg"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("fast"), 1}, 1}},
						[]any{
							alSym("saw_sign"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("neg"), 0},
								1,
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">"), alSym("i"), 0},
										[]any{
											alSym("=="),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("buf")},
													[]any{alSym("-"), alSym("i"), 1},
												},
											},
											43,
										},
									},
									1,
									0,
								},
							},
						},
						[]any{alSym("start"), alSym("i64"), []any{alSym("-"), alSym("i"), alSym("saw_sign")}},
						[]any{alSym("sublen"), alSym("i64"), []any{alSym("-"), alSym("n"), alSym("start")}},
						[]any{alSym("tmp"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("sublen")}},
					},
					[]any{
						alSym("memcpy"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("tmp")}, 2}, 16},
						},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("buf"), alSym("start")}},
						alSym("sublen"),
					},
					[]any{alSym("tailcall"), "rt_b_string_to_number", alSym("tmp")},
				},
			},
		},
	}
}

// Wave 1 numeric routines rt_b_string_to_number (part 13 of 14 of xa-air-rt-w1n-big-routines).
// local
func xaAirRtW1nBigPart13() any {
	return []any{[]any{alSym("routine"), "rt_b_string_to_number", []any{[]any{alSym("s"), alSym("val")}}, alSym("->"), []any{alSym("val")}, []any{alSym("attrs"), alSym("noguard")}, []any{alSym("let"), []any{[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}}}, []any{
		alSym("if"),
		[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_err_not_str"},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("os0"), alSym("i64"), []any{alSym("-"), alSym("ws"), 2}},
			[]any{
				alSym("slen"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("os0")}, 8},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("<="), alSym("slen"), 0},
					[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("sp0"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("os0"), 16}}},
						[]any{
							alSym("c0"),
							alSym("i64"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp0"), 0}},
						},
						[]any{alSym("neg"), alSym("i64"), 0},
						[]any{alSym("i0"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("c0"), 45},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("slen"), 1},
								[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
							},
							[]any{alSym("set!"), alSym("neg"), 1},
							[]any{alSym("set!"), alSym("i0"), 1},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("neg"), 0},
							[]any{alSym("u<="), []any{alSym("-"), alSym("c0"), 48}, 9},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("rem0"), alSym("i64"), []any{alSym("-"), alSym("slen"), alSym("i0")}}},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("rem0"), 67108864},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_err_not_num"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("n18"),
										alSym("i64"),
										[]any{alSym("select"), []any{alSym("u<"), alSym("rem0"), 18}, alSym("rem0"), 18},
									},
									[]any{alSym("lim"), alSym("i64"), []any{alSym("+"), alSym("i0"), alSym("n18")}},
									[]any{alSym("p"), alSym("i64"), alSym("i0")},
									[]any{alSym("acc"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("u<="), []any{alSym("+"), alSym("p"), 8}, alSym("lim")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("v0"),
												alSym("i64"),
												[]any{
													alSym("xor"),
													[]any{alSym("load"), alSym("i64"), alSym("sp0"), alSym("p")},
													3472328296227680304,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{
													alSym("and"),
													[]any{alSym("or"), alSym("v0"), []any{alSym("+"), alSym("v0"), 434041037028460038}},
													-1085102592571150096,
												},
												0,
											},
											[]any{alSym("break")},
										},
										[]any{
											alSym("set!"),
											alSym("v0"),
											[]any{
												alSym("and"),
												[]any{alSym("shr"), []any{alSym("*"), alSym("v0"), 2561}, 8},
												71777214294589695,
											},
										},
										[]any{
											alSym("set!"),
											alSym("v0"),
											[]any{
												alSym("and"),
												[]any{alSym("shr"), []any{alSym("*"), alSym("v0"), 6553601}, 16},
												281470681808895,
											},
										},
										[]any{
											alSym("set!"),
											alSym("acc"),
											[]any{
												alSym("+"),
												[]any{alSym("*"), alSym("acc"), 100000000},
												[]any{alSym("shr"), []any{alSym("*"), alSym("v0"), 42949672960001}, 32},
											},
										},
										[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 8}},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("u<"), alSym("p"), alSym("lim")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("d"),
												alSym("i64"),
												[]any{
													alSym("-"),
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp0"), alSym("p")}},
													48,
												},
											},
										},
										[]any{alSym("if"), []any{alSym("u>"), alSym("d"), 9}, []any{alSym("break")}},
										[]any{
											alSym("set!"),
											alSym("acc"),
											[]any{alSym("+"), []any{alSym("*"), alSym("acc"), 10}, alSym("d")},
										},
										[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u<="), alSym("rem0"), 18},
										[]any{alSym("u<"), alSym("p"), alSym("lim")},
										[]any{
											alSym("u>"),
											[]any{
												alSym("-"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp0"), alSym("p")}},
												48,
											},
											9,
										},
									},
									[]any{
										alSym("ret"),
										[]any{
											alSym("i64->val"),
											[]any{
												alSym("shl"),
												[]any{
													alSym("select"),
													[]any{alSym("!="), alSym("neg"), 0},
													[]any{alSym("-"), 0, alSym("acc")},
													alSym("acc"),
												},
												3,
											},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("e"), alSym("i64"), alSym("p")}},
									[]any{
										alSym("while"),
										[]any{alSym("<="), []any{alSym("+"), alSym("e"), 8}, alSym("slen")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("v0"),
													alSym("i64"),
													[]any{
														alSym("xor"),
														[]any{alSym("load"), alSym("i64"), alSym("sp0"), alSym("e")},
														3472328296227680304,
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													[]any{
														alSym("and"),
														[]any{alSym("or"), alSym("v0"), []any{alSym("+"), alSym("v0"), 434041037028460038}},
														-1085102592571150096,
													},
													0,
												},
												[]any{alSym("break")},
											},
											[]any{alSym("set!"), alSym("e"), []any{alSym("+"), alSym("e"), 8}},
										},
									},
									[]any{
										alSym("while"),
										[]any{
											alSym("and"),
											[]any{alSym("<"), alSym("e"), alSym("slen")},
											[]any{
												alSym("u<="),
												[]any{
													alSym("-"),
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp0"), alSym("e")}},
													48,
												},
												9,
											},
										},
										[]any{alSym("set!"), alSym("e"), []any{alSym("+"), alSym("e"), 1}},
									},
									[]any{alSym("tailcall"), "rt_w1n_s2n_big", alSym("s"), alSym("i0"), alSym("e"), alSym("neg")},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("call-void"),
				"rt_w1n_s2n_ws_fuel",
				[]any{alSym("+"), alSym("os0"), 16},
				alSym("slen"),
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("fast"),
					alSym("i64"),
					[]any{
						alSym("call"),
						"rt_w1n_parse_fixnum_fast",
						[]any{alSym("+"), alSym("os0"), 16},
						alSym("slen"),
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("and"), alSym("fast"), 7}, 0},
				[]any{alSym("ret"), []any{alSym("i64->val"), alSym("fast")}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("i"), alSym("i64"), []any{alSym("shr"), alSym("fast"), 2}},
					[]any{alSym("neg"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("fast"), 1}, 1}},
					[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("slen"), alSym("i")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("rem"), 67108864},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("rem"), 18},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("os0"), 16}}},
							[]any{alSym("e"), alSym("i64"), alSym("i")},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<="), []any{alSym("+"), alSym("e"), 8}, alSym("slen")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("v0"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("e")},
											3472328296227680304,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{
											alSym("and"),
											[]any{alSym("or"), alSym("v0"), []any{alSym("+"), alSym("v0"), 434041037028460038}},
											-1085102592571150096,
										},
										0,
									},
									[]any{alSym("break")},
								},
								[]any{alSym("set!"), alSym("e"), []any{alSym("+"), alSym("e"), 8}},
							},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("<"), alSym("e"), alSym("slen")},
								[]any{
									alSym("u<="),
									[]any{
										alSym("-"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("e")}},
										48,
									},
									9,
								},
							},
							[]any{alSym("set!"), alSym("e"), []any{alSym("+"), alSym("e"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), []any{alSym("-"), alSym("e"), alSym("i")}, 18},
							[]any{alSym("tailcall"), "rt_w1n_s2n_big", alSym("s"), alSym("i"), alSym("e"), alSym("neg")},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("acc"), alSym("val"), []any{alSym("i64->val"), 0}}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("slen")},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("call-void"), "rt_w1n_sb_charge", 2},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sp"),
									alSym("ptr"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
									},
								},
								[]any{alSym("start"), alSym("i64"), alSym("i")},
								[]any{
									alSym("end"),
									alSym("i64"),
									[]any{
										alSym("select"),
										[]any{alSym("<"), []any{alSym("-"), alSym("slen"), alSym("i")}, 18},
										alSym("slen"),
										[]any{alSym("+"), alSym("i"), 18},
									},
								},
								[]any{alSym("chunk"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("end")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("v0"),
											alSym("i64"),
											[]any{
												alSym("xor"),
												[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("i")},
												3472328296227680304,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{
												alSym("and"),
												[]any{alSym("or"), alSym("v0"), []any{alSym("+"), alSym("v0"), 434041037028460038}},
												-1085102592571150096,
											},
											0,
										},
										[]any{alSym("break")},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("v1"),
												alSym("i64"),
												[]any{
													alSym("and"),
													[]any{alSym("shr"), []any{alSym("*"), alSym("v0"), 2561}, 8},
													71777214294589695,
												},
											},
											[]any{
												alSym("v2"),
												alSym("i64"),
												[]any{
													alSym("and"),
													[]any{alSym("shr"), []any{alSym("*"), alSym("v1"), 6553601}, 16},
													281470681808895,
												},
											},
											[]any{
												alSym("d8"),
												alSym("i64"),
												[]any{alSym("shr"), []any{alSym("*"), alSym("v2"), 42949672960001}, 32},
											},
										},
										[]any{
											alSym("set!"),
											alSym("chunk"),
											[]any{alSym("+"), []any{alSym("*"), alSym("chunk"), 100000000}, alSym("d8")},
										},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
									},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("end")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("d"),
											alSym("i64"),
											[]any{
												alSym("-"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")}},
												48,
											},
										},
									},
									[]any{alSym("if"), []any{alSym("u>"), alSym("d"), 9}, []any{alSym("break")}},
									[]any{
										alSym("set!"),
										alSym("chunk"),
										[]any{alSym("+"), []any{alSym("*"), alSym("chunk"), 10}, alSym("d")},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("i"), alSym("start")}, []any{alSym("break")}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("val->i64"), alSym("acc")}, 0},
								[]any{
									alSym("set!"),
									alSym("acc"),
									[]any{alSym("i64->val"), []any{alSym("shl"), alSym("chunk"), 3}},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("k"), alSym("i64"), []any{alSym("-"), alSym("i"), alSym("start")}},
										[]any{
											alSym("pow10"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_ryu_pow10_u64"}}},
										},
										[]any{
											alSym("power"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i64"), alSym("pow10"), alSym("k"), 8, 0},
										},
										[]any{
											alSym("scaled"),
											alSym("val"),
											[]any{
												alSym("call"),
												"rt_mul2",
												alSym("acc"),
												[]any{alSym("i64->val"), []any{alSym("shl"), alSym("power"), 3}},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("chunk"), 0},
										[]any{
											alSym("set!"),
											alSym("acc"),
											[]any{
												alSym("call"),
												"rt_add2",
												alSym("scaled"),
												[]any{alSym("i64->val"), []any{alSym("shl"), alSym("chunk"), 3}},
											},
										},
										[]any{alSym("set!"), alSym("acc"), alSym("scaled")},
									},
								},
							},
							[]any{alSym("if"), []any{alSym("<"), alSym("i"), alSym("end")}, []any{alSym("break")}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("neg"), 0},
							[]any{alSym("!="), []any{alSym("val->i64"), alSym("acc")}, 0},
						},
						[]any{alSym("tailcall"), "rt_neg", alSym("acc")},
						[]any{alSym("ret"), alSym("acc")},
					},
				},
			},
		},
	}}}}
}

// Wave 1 numeric routines rt_w1n_s2n_big through rt_b_int (part 14 of 14 of xa-air-rt-w1n-big-routines).
// local
func xaAirRtW1nBigPart14() any {
	return []any{[]any{alSym("routine"), "rt_w1n_s2n_big", []any{
		[]any{alSym("s"), alSym("val")},
		[]any{alSym("i0_in"), alSym("i64")},
		[]any{alSym("e"), alSym("i64")},
		[]any{alSym("neg"), alSym("i64")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("let"), []any{
		[]any{
			alSym("sp0"),
			alSym("ptr"),
			[]any{
				alSym("i64->ptr"),
				[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
			},
		},
		[]any{alSym("i0"), alSym("i64"), alSym("i0_in")},
	}, []any{
		alSym("while"),
		[]any{
			alSym("and"),
			[]any{alSym("<"), alSym("i0"), alSym("e")},
			[]any{
				alSym("=="),
				[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp0"), alSym("i0")}},
				48,
			},
		},
		[]any{alSym("set!"), alSym("i0"), []any{alSym("+"), alSym("i0"), 1}},
	}, []any{
		alSym("if"),
		[]any{alSym(">="), alSym("i0"), alSym("e")},
		[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
	}, []any{
		alSym("let"),
		[]any{[]any{alSym("d"), alSym("i64"), []any{alSym("-"), alSym("e"), alSym("i0")}}},
		[]any{
			alSym("if"),
			[]any{alSym("u<="), alSym("d"), 20},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("n18"),
						alSym("i64"),
						[]any{alSym("select"), []any{alSym("u<"), alSym("d"), 18}, alSym("d"), 18},
					},
					[]any{alSym("lim"), alSym("i64"), []any{alSym("+"), alSym("i0"), alSym("n18")}},
					[]any{alSym("p"), alSym("i64"), alSym("i0")},
					[]any{alSym("u"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<="), []any{alSym("+"), alSym("p"), 8}, alSym("lim")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("v0"),
								alSym("i64"),
								[]any{
									alSym("xor"),
									[]any{alSym("load"), alSym("i64"), alSym("sp0"), alSym("p")},
									3472328296227680304,
								},
							},
							[]any{
								alSym("v1"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("shr"), []any{alSym("*"), alSym("v0"), 2561}, 8},
									71777214294589695,
								},
							},
							[]any{
								alSym("v2"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("shr"), []any{alSym("*"), alSym("v1"), 6553601}, 16},
									281470681808895,
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("u"),
							[]any{
								alSym("+"),
								[]any{alSym("*"), alSym("u"), 100000000},
								[]any{alSym("shr"), []any{alSym("*"), alSym("v2"), 42949672960001}, 32},
							},
						},
						[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 8}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("p"), alSym("lim")},
					[]any{
						alSym("set!"),
						alSym("u"),
						[]any{
							alSym("+"),
							[]any{alSym("*"), alSym("u"), 10},
							[]any{
								alSym("-"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp0"), alSym("p")}},
								48,
							},
						},
					},
					[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<="), alSym("d"), 18},
					[]any{
						alSym("ret"),
						[]any{
							alSym("i64->val"),
							[]any{
								alSym("shl"),
								[]any{
									alSym("select"),
									[]any{alSym("!="), alSym("neg"), 0},
									[]any{alSym("-"), 0, alSym("u")},
									alSym("u"),
								},
								3,
							},
						},
					},
				},
				[]any{
					alSym("set!"),
					alSym("u"),
					[]any{
						alSym("+"),
						[]any{alSym("*"), alSym("u"), 10},
						[]any{
							alSym("-"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp0"), alSym("p")}},
							48,
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("sign"),
							alSym("i64"),
							[]any{alSym("select"), []any{alSym("!="), alSym("neg"), 0}, -1, 1},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("d"), 19},
						[]any{alSym("tailcall"), "rt_w1n_signed_u64", alSym("u"), alSym("sign")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("d19"),
								alSym("i64"),
								[]any{
									alSym("-"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), alSym("sp0"), []any{alSym("+"), alSym("p"), 1}},
									},
									48,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u<"), alSym("u"), 1844674407370955161},
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("u"), 1844674407370955161},
									[]any{alSym("u<="), alSym("d19"), 5},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1n_signed_u64",
								[]any{alSym("+"), []any{alSym("*"), alSym("u"), 10}, alSym("d19")},
								alSym("sign"),
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("np"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("shr"), []any{alSym("*"), alSym("d"), 1701}, 15}, 3},
				},
				[]any{
					alSym("out"),
					alSym("val"),
					[]any{
						alSym("call"),
						"rt_alloc_big",
						[]any{alSym("shl"), alSym("np"), 1},
						[]any{alSym("select"), []any{alSym("!="), alSym("neg"), 0}, -1, 1},
					},
				},
				[]any{
					alSym("pow10"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_ryu_pow10_u64"}}},
				},
				[]any{alSym("cur_p"), alSym("i64"), 0},
				[]any{alSym("i"), alSym("i64"), alSym("i0")},
				[]any{
					alSym("k"),
					alSym("i64"),
					[]any{
						alSym("-"),
						alSym("d"),
						[]any{alSym("*"), 18, []any{alSym("udiv"), []any{alSym("-"), alSym("d"), 1}, 18}},
					},
				},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("e")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("sp"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
							},
						},
						[]any{
							alSym("lp"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 18}},
						},
						[]any{alSym("cend"), alSym("i64"), []any{alSym("+"), alSym("i"), alSym("k")}},
						[]any{alSym("chunk"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("cend")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("v0"),
									alSym("i64"),
									[]any{
										alSym("xor"),
										[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("i")},
										3472328296227680304,
									},
								},
								[]any{
									alSym("v1"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{alSym("shr"), []any{alSym("*"), alSym("v0"), 2561}, 8},
										71777214294589695,
									},
								},
								[]any{
									alSym("v2"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{alSym("shr"), []any{alSym("*"), alSym("v1"), 6553601}, 16},
										281470681808895,
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("chunk"),
								[]any{
									alSym("+"),
									[]any{alSym("*"), alSym("chunk"), 100000000},
									[]any{alSym("shr"), []any{alSym("*"), alSym("v2"), 42949672960001}, 32},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("cend")},
						[]any{
							alSym("set!"),
							alSym("chunk"),
							[]any{
								alSym("+"),
								[]any{alSym("*"), alSym("chunk"), 10},
								[]any{
									alSym("-"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")}},
									48,
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("m"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i64"), alSym("pow10"), alSym("k"), 8, 0},
							},
							[]any{alSym("j"), alSym("i64"), 0},
							[]any{alSym("carry"), alSym("i64"), alSym("chunk")},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u<"), alSym("j"), alSym("cur_p")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("x"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), alSym("lp"), alSym("j"), 8, 0},
									},
									[]any{alSym("pl"), alSym("i64"), []any{alSym("*"), alSym("x"), alSym("m")}},
									[]any{alSym("ph"), alSym("i64"), []any{alSym("umulh"), alSym("x"), alSym("m")}},
									[]any{true, alSym("i64"), []any{alSym("+"), alSym("pl"), alSym("carry")}},
								},
								[]any{alSym("storex"), alSym("i64"), alSym("lp"), alSym("j"), 8, 0, true},
								[]any{
									alSym("set!"),
									alSym("carry"),
									[]any{
										alSym("+"),
										alSym("ph"),
										[]any{alSym("select"), []any{alSym("u<"), true, alSym("pl")}, 1, 0},
									},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("carry"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("storex"), alSym("i64"), alSym("lp"), alSym("cur_p"), 8, 0, alSym("carry")},
								[]any{alSym("set!"), alSym("cur_p"), []any{alSym("+"), alSym("cur_p"), 1}},
							},
						},
					},
					[]any{alSym("set!"), alSym("k"), 18},
				},
			},
			[]any{alSym("tailcall"), "rt_big_norm", alSym("out")},
		},
	}}}, []any{
		alSym("routine"),
		"rt_b_int",
		[]any{[]any{alSym("x"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
				[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 0}, []any{alSym("=="), alSym("tg"), 6}},
				[]any{alSym("ret"), alSym("x")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 2},
				[]any{alSym("tailcall"), "rt_b_string_to_number", alSym("x")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 5},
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
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("hdr"), 248}, 216},
						[]any{alSym("tailcall"), "rt_b_f64_to_int", alSym("x")},
					},
				},
			},
			[]any{alSym("call-void"), "rt_err_expects", []any{alSym("data"), "rt_d_ef_int"}, alSym("w")},
			[]any{alSym("ret"), []any{nil}},
		},
	}}
}

// Exported shard aggregator for the BigInt half of xa-air-rt-w1n-routines: error/allocation helpers, generic arithmetic,
// comparisons, unchecked fixnum primitives and number/string conversions, in their canonical runtime order.
func xaAirRtW1nBigRoutines() any {
	__th_1 := xaAirRtW1nBigPart14()
	__th_2 := xaAppendFast(xaAirRtW1nBigPart13(), __th_1)
	__th_3 := xaAppendFast(xaAirRtW1nBigPart12(), __th_2)
	__th_4 := xaAppendFast(xaAirRtW1nBigPart11(), __th_3)
	__th_5 := xaAppendFast(xaAirRtW1nBigPart10(), __th_4)
	__th_6 := xaAppendFast(xaAirRtW1nBigPart9(), __th_5)
	__th_7 := xaAppendFast(xaAirRtW1nBigPart8(), __th_6)
	__th_8 := xaAppendFast(xaAirRtW1nBigPart7(), __th_7)
	__th_9 := xaAppendFast(xaAirRtW1nBigPart6(), __th_8)
	__th_10 := xaAppendFast(xaAirRtW1nBigPart5(), __th_9)
	__th_11 := xaAppendFast(xaAirRtW1nBigPart4(), __th_10)
	__th_12 := xaAppendFast(xaAirRtW1nBigPart3(), __th_11)
	__th_13 := xaAppendFast(xaAirRtW1nBigPart2(), __th_12)
	return xaAppendFast(xaAirRtW1nBigPart1(), __th_13)
}

