// [Alien pure view (go) | 16 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }

// Static modexp data: lazy CPUID flag word (8 B) and parameter validation error message.
func xaAirRtW1dModexpData() any {
	return []any{
		[]any{alSym("data"), "rt_d_modexp_hw_flags", "raw", []any{0, 0, 0, 0, 0, 0, 0, 0}},
		[]any{
			alSym("data"),
			"rt_d_modexp_bad",
			"string",
			"bytes-modexp-ct: invalid modulus (odd >= 3, 1..512 bytes) or input length (> 512 bytes)\n",
		},
	}
}

// Portable fallback stubs for targets without the x86-64 BMI2+ADX+AVX2 Montgomery leaves.
func xaAirRtW1dModexpNonx64Stubs() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_modexp_hw_probe",
			[]any{[]any{alSym("dummy"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 1},
		},
		[]any{
			alSym("routine"),
			"rt_mont_mul_hw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
				[]any{alSym("nl"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_mont_sqr_hw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
				[]any{alSym("nl"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_mont_gather_hw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("tblp"), alSym("i64")},
				[]any{alSym("idx"), alSym("i64")},
				[]any{alSym("nl"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_mont_rmodn_hw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
				[]any{alSym("nl"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_p384_mont_mul_hw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_p384_mont_sq_hw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_p384_add_hw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_p384_sub_hw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_p384_lookup_hw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
				[]any{alSym("k"), alSym("i64")},
				[]any{alSym("e"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("ret"), 0},
		},
	}
}

// Lazy HW dispatch probe, portable 64-bit CIOS Montgomery multiply, and mul/sqr dispatch wrappers.
// local
func xaAirRtW1dModexpMulRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_modexp_hw_flags",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("fp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_modexp_hw_flags"}}},
					},
					[]any{alSym("f"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fp"), 0}},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("f"), 0}, []any{alSym("ret"), alSym("f")}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("v"), alSym("i64"), []any{alSym("call"), "rt_modexp_hw_probe", 0}}},
					[]any{alSym("store"), alSym("i64"), alSym("fp"), 0, alSym("v")},
					[]any{alSym("ret"), alSym("v")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_modexp_mont_mul_sw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
				[]any{alSym("nl"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("a"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ap")}},
					[]any{alSym("b"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("bp")}},
					[]any{alSym("n"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("mp")}},
					[]any{true, alSym("ptr"), []any{alSym("i64->ptr"), alSym("tp")}},
					[]any{
						alSym("n0"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tp")}, 1040},
					},
					[]any{alSym("nb"), alSym("i64"), []any{alSym("shl"), alSym("nl"), 3}},
					[]any{alSym("z"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<="), alSym("z"), alSym("nb")},
					[]any{alSym("store"), alSym("i64"), true, alSym("z"), 0},
					[]any{alSym("set!"), alSym("z"), []any{alSym("+"), alSym("z"), 8}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("nb")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("bi"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("b"), alSym("i")}},
							[]any{alSym("c"), alSym("i64"), 0},
							[]any{alSym("j"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), alSym("nb")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("aj"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), alSym("j")}},
									[]any{alSym("lo"), alSym("i64"), []any{alSym("*"), alSym("aj"), alSym("bi")}},
									[]any{alSym("hi"), alSym("i64"), []any{alSym("umulh"), alSym("aj"), alSym("bi")}},
									[]any{alSym("tj"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, alSym("j")}},
									[]any{alSym("s1"), alSym("i64"), []any{alSym("+"), alSym("tj"), alSym("lo")}},
									[]any{
										alSym("c1"),
										alSym("i64"),
										[]any{alSym("select"), []any{alSym("u<"), alSym("s1"), alSym("tj")}, 1, 0},
									},
									[]any{alSym("s2"), alSym("i64"), []any{alSym("+"), alSym("s1"), alSym("c")}},
									[]any{
										alSym("c2"),
										alSym("i64"),
										[]any{alSym("select"), []any{alSym("u<"), alSym("s2"), alSym("s1")}, 1, 0},
									},
								},
								[]any{alSym("store"), alSym("i64"), true, alSym("j"), alSym("s2")},
								[]any{
									alSym("set!"),
									alSym("c"),
									[]any{alSym("+"), alSym("hi"), []any{alSym("+"), alSym("c1"), alSym("c2")}},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("tn"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, alSym("nb")}},
								[]any{alSym("s3"), alSym("i64"), []any{alSym("+"), alSym("tn"), alSym("c")}},
							},
							[]any{alSym("store"), alSym("i64"), true, alSym("nb"), alSym("s3")},
							[]any{
								alSym("store"),
								alSym("i64"),
								true,
								[]any{alSym("+"), alSym("nb"), 8},
								[]any{alSym("select"), []any{alSym("u<"), alSym("s3"), alSym("tn")}, 1, 0},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("m"),
								alSym("i64"),
								[]any{alSym("*"), []any{alSym("load"), alSym("i64"), true, 0}, alSym("n0")},
							},
							[]any{alSym("n0w"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("n"), 0}},
							[]any{alSym("lo0"), alSym("i64"), []any{alSym("*"), alSym("m"), alSym("n0w")}},
							[]any{alSym("hi0"), alSym("i64"), []any{alSym("umulh"), alSym("m"), alSym("n0w")}},
							[]any{
								alSym("s0"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("load"), alSym("i64"), true, 0}, alSym("lo0")},
							},
							[]any{
								alSym("c"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("hi0"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("s0"), alSym("lo0")}, 1, 0},
								},
							},
							[]any{alSym("j"), alSym("i64"), 8},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), alSym("nb")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("nj"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("n"), alSym("j")}},
									[]any{alSym("lo"), alSym("i64"), []any{alSym("*"), alSym("m"), alSym("nj")}},
									[]any{alSym("hi"), alSym("i64"), []any{alSym("umulh"), alSym("m"), alSym("nj")}},
									[]any{alSym("tj"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, alSym("j")}},
									[]any{alSym("s1"), alSym("i64"), []any{alSym("+"), alSym("tj"), alSym("lo")}},
									[]any{
										alSym("c1"),
										alSym("i64"),
										[]any{alSym("select"), []any{alSym("u<"), alSym("s1"), alSym("tj")}, 1, 0},
									},
									[]any{alSym("s2"), alSym("i64"), []any{alSym("+"), alSym("s1"), alSym("c")}},
									[]any{
										alSym("c2"),
										alSym("i64"),
										[]any{alSym("select"), []any{alSym("u<"), alSym("s2"), alSym("s1")}, 1, 0},
									},
								},
								[]any{alSym("store"), alSym("i64"), true, []any{alSym("-"), alSym("j"), 8}, alSym("s2")},
								[]any{
									alSym("set!"),
									alSym("c"),
									[]any{alSym("+"), alSym("hi"), []any{alSym("+"), alSym("c1"), alSym("c2")}},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("tn"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, alSym("nb")}},
								[]any{alSym("s3"), alSym("i64"), []any{alSym("+"), alSym("tn"), alSym("c")}},
								[]any{
									alSym("c3"),
									alSym("i64"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("s3"), alSym("tn")}, 1, 0},
								},
							},
							[]any{alSym("store"), alSym("i64"), true, []any{alSym("-"), alSym("nb"), 8}, alSym("s3")},
							[]any{
								alSym("store"),
								alSym("i64"),
								true,
								alSym("nb"),
								[]any{
									alSym("+"),
									[]any{alSym("load"), alSym("i64"), true, []any{alSym("+"), alSym("nb"), 8}},
									alSym("c3"),
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("bor"), alSym("i64"), 0}, []any{alSym("j"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("j"), alSym("nb")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("tj"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, alSym("j")}},
								[]any{alSym("nj"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("n"), alSym("j")}},
								[]any{alSym("d1"), alSym("i64"), []any{alSym("-"), alSym("tj"), alSym("nj")}},
								[]any{
									alSym("b1"),
									alSym("i64"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("tj"), alSym("nj")}, 1, 0},
								},
								[]any{alSym("d2"), alSym("i64"), []any{alSym("-"), alSym("d1"), alSym("bor")}},
								[]any{
									alSym("b2"),
									alSym("i64"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("d1"), alSym("bor")}, 1, 0},
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("d"), alSym("j"), alSym("d2")},
							[]any{alSym("set!"), alSym("bor"), []any{alSym("or"), alSym("b1"), alSym("b2")}},
						},
						[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("keep"),
								alSym("i64"),
								[]any{
									alSym("-"),
									0,
									[]any{
										alSym("select"),
										[]any{alSym("u<"), []any{alSym("load"), alSym("i64"), true, alSym("nb")}, alSym("bor")},
										1,
										0,
									},
								},
							},
							[]any{alSym("k"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("nb")},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("tv"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, alSym("k")}},
									[]any{alSym("dv"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("d"), alSym("k")}},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("d"),
									alSym("k"),
									[]any{
										alSym("xor"),
										alSym("dv"),
										[]any{alSym("and"), alSym("keep"), []any{alSym("xor"), alSym("tv"), alSym("dv")}},
									},
								},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_modexp_mont_mul",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("nl"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 2}, 0},
				[]any{
					alSym("call-void"),
					"rt_mont_mul_hw",
					alSym("dp"),
					alSym("ap"),
					alSym("bp"),
					alSym("sb"),
					[]any{alSym("+"), alSym("sb"), 3072},
					alSym("nl"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_modexp_mont_mul_sw",
					alSym("dp"),
					alSym("ap"),
					alSym("bp"),
					alSym("sb"),
					[]any{alSym("+"), alSym("sb"), 3072},
					alSym("nl"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_modexp_mont_sqr_n",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("nl"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 2}, 0},
				[]any{
					alSym("call-void"),
					"rt_mont_sqr_hw",
					alSym("dp"),
					alSym("dp"),
					alSym("sb"),
					[]any{alSym("+"), alSym("sb"), 3072},
					alSym("nl"),
					alSym("cnt"),
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("cnt")},
						[]any{
							alSym("call-void"),
							"rt_w1d_modexp_mont_mul_sw",
							alSym("dp"),
							alSym("dp"),
							alSym("dp"),
							alSym("sb"),
							[]any{alSym("+"), alSym("sb"), 3072},
							alSym("nl"),
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
			},
		},
	}
}

// Constant-time limb arithmetic helpers: fused 2-pass modular doubling and modular addition.
// local
func xaAirRtW1dModexpArithRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_modexp_dbl_mod",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("tmp_p"), alSym("i64")},
				[]any{alSym("nl"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("n"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("mp")}},
					[]any{alSym("u"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tmp_p")}},
					[]any{alSym("nb"), alSym("i64"), []any{alSym("shl"), alSym("nl"), 3}},
					[]any{alSym("carry"), alSym("i64"), 0},
					[]any{alSym("bor"), alSym("i64"), 0},
					[]any{alSym("j"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), alSym("nb")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("x"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("d"), alSym("j")}},
							[]any{
								alSym("y"),
								alSym("i64"),
								[]any{alSym("or"), []any{alSym("shl"), alSym("x"), 1}, alSym("carry")},
							},
							[]any{alSym("nj"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("n"), alSym("j")}},
							[]any{alSym("d1"), alSym("i64"), []any{alSym("-"), alSym("y"), alSym("nj")}},
							[]any{
								alSym("b1"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("y"), alSym("nj")}, 1, 0},
							},
							[]any{alSym("d2"), alSym("i64"), []any{alSym("-"), alSym("d1"), alSym("bor")}},
							[]any{
								alSym("b2"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("d1"), alSym("bor")}, 1, 0},
							},
						},
						[]any{alSym("set!"), alSym("carry"), []any{alSym("shr"), alSym("x"), 63}},
						[]any{alSym("store"), alSym("i64"), alSym("d"), alSym("j"), alSym("y")},
						[]any{alSym("store"), alSym("i64"), alSym("u"), alSym("j"), alSym("d2")},
						[]any{alSym("set!"), alSym("bor"), []any{alSym("or"), alSym("b1"), alSym("b2")}},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("keep"),
							alSym("i64"),
							[]any{
								alSym("-"),
								0,
								[]any{alSym("select"), []any{alSym("u<"), alSym("carry"), alSym("bor")}, 1, 0},
							},
						},
						[]any{alSym("k"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("nb")},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("xv"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("d"), alSym("k")}},
								[]any{alSym("uv"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("u"), alSym("k")}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("d"),
								alSym("k"),
								[]any{
									alSym("xor"),
									alSym("uv"),
									[]any{alSym("and"), alSym("keep"), []any{alSym("xor"), alSym("xv"), alSym("uv")}},
								},
							},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_modexp_add_mod",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("tmp_p"), alSym("i64")},
				[]any{alSym("nl"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("a"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ap")}},
					[]any{alSym("b"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("bp")}},
					[]any{alSym("n"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("mp")}},
					[]any{alSym("u"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tmp_p")}},
					[]any{alSym("nb"), alSym("i64"), []any{alSym("shl"), alSym("nl"), 3}},
					[]any{alSym("carry"), alSym("i64"), 0},
					[]any{alSym("bor"), alSym("i64"), 0},
					[]any{alSym("j"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), alSym("nb")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("aj"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), alSym("j")}},
							[]any{alSym("bj"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("b"), alSym("j")}},
							[]any{alSym("s1"), alSym("i64"), []any{alSym("+"), alSym("aj"), alSym("bj")}},
							[]any{
								alSym("c1"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("s1"), alSym("aj")}, 1, 0},
							},
							[]any{alSym("s2"), alSym("i64"), []any{alSym("+"), alSym("s1"), alSym("carry")}},
							[]any{
								alSym("c2"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("s2"), alSym("s1")}, 1, 0},
							},
							[]any{alSym("nj"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("n"), alSym("j")}},
							[]any{alSym("d1"), alSym("i64"), []any{alSym("-"), alSym("s2"), alSym("nj")}},
							[]any{
								alSym("b1"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("s2"), alSym("nj")}, 1, 0},
							},
							[]any{alSym("d2"), alSym("i64"), []any{alSym("-"), alSym("d1"), alSym("bor")}},
							[]any{
								alSym("b2"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("d1"), alSym("bor")}, 1, 0},
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("d"), alSym("j"), alSym("s2")},
						[]any{alSym("store"), alSym("i64"), alSym("u"), alSym("j"), alSym("d2")},
						[]any{alSym("set!"), alSym("carry"), []any{alSym("or"), alSym("c1"), alSym("c2")}},
						[]any{alSym("set!"), alSym("bor"), []any{alSym("or"), alSym("b1"), alSym("b2")}},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("keep"),
							alSym("i64"),
							[]any{
								alSym("-"),
								0,
								[]any{alSym("select"), []any{alSym("u<"), alSym("carry"), alSym("bor")}, 1, 0},
							},
						},
						[]any{alSym("k"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("nb")},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("sv"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("d"), alSym("k")}},
								[]any{alSym("uv"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("u"), alSym("k")}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("d"),
								alSym("k"),
								[]any{
									alSym("xor"),
									alSym("uv"),
									[]any{alSym("and"), alSym("keep"), []any{alSym("xor"), alSym("sv"), alSym("uv")}},
								},
							},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
					},
				},
			},
		},
	}
}

// Big-endian byte pack/unpack and constant-time masked 16-entry table gather (AVX2 + portable).
// local
func xaAirRtW1dModexpIoRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_modexp_unpack_be",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("sp"), alSym("i64")},
				[]any{alSym("blen"), alSym("i64")},
				[]any{alSym("nl"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("s"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sp")}},
					[]any{alSym("nb"), alSym("i64"), []any{alSym("shl"), alSym("nl"), 3}},
					[]any{alSym("j"), alSym("i64"), 0},
					[]any{alSym("k"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), alSym("nb")},
					[]any{alSym("store"), alSym("i64"), alSym("d"), alSym("j"), 0},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("k"), alSym("blen")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("bv"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i8"),
										alSym("s"),
										[]any{alSym("-"), []any{alSym("-"), alSym("blen"), 1}, alSym("k")},
									},
								},
							},
							[]any{alSym("off"), alSym("i64"), []any{alSym("shl"), []any{alSym("shr"), alSym("k"), 3}, 3}},
							[]any{alSym("sh"), alSym("i64"), []any{alSym("shl"), []any{alSym("and"), alSym("k"), 7}, 3}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("d"),
							alSym("off"),
							[]any{
								alSym("or"),
								[]any{alSym("load"), alSym("i64"), alSym("d"), alSym("off")},
								[]any{alSym("shl"), alSym("bv"), alSym("sh")},
							},
						},
					},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_modexp_pack_be",
			[]any{
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("sp"), alSym("i64")},
				[]any{alSym("mlen"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("o"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("op")}},
					[]any{alSym("s"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sp")}},
					[]any{alSym("k"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("k"), alSym("mlen")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("w"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									alSym("s"),
									[]any{alSym("shl"), []any{alSym("shr"), alSym("k"), 3}, 3},
								},
							},
							[]any{
								alSym("bv"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("shr"), alSym("w"), []any{alSym("shl"), []any{alSym("and"), alSym("k"), 7}, 3}},
									255,
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("o"),
							[]any{alSym("-"), []any{alSym("-"), alSym("mlen"), 1}, alSym("k")},
							[]any{alSym("trunc"), alSym("i8"), alSym("bv")},
						},
					},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_modexp_ct_gather",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("tblp"), alSym("i64")},
				[]any{alSym("idx"), alSym("i64")},
				[]any{alSym("nl"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 2}, 0},
				[]any{
					alSym("call-void"),
					"rt_mont_gather_hw",
					alSym("dp"),
					alSym("tblp"),
					alSym("idx"),
					alSym("nl"),
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
						[]any{alSym("nb"), alSym("i64"), []any{alSym("shl"), alSym("nl"), 3}},
						[]any{alSym("j"), alSym("i64"), 0},
						[]any{alSym("k"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("j"), alSym("nb")},
						[]any{alSym("store"), alSym("i64"), alSym("d"), alSym("j"), 0},
						[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), 16},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("diff"), alSym("i64"), []any{alSym("xor"), alSym("k"), alSym("idx")}},
								[]any{
									alSym("nz"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("or"), alSym("diff"), []any{alSym("-"), 0, alSym("diff")}}, 63},
								},
								[]any{alSym("mask"), alSym("i64"), []any{alSym("-"), alSym("nz"), 1}},
								[]any{
									alSym("ep"),
									alSym("ptr"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), alSym("tblp"), []any{alSym("*"), alSym("k"), alSym("nb")}},
									},
								},
								[]any{alSym("o"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("o"), alSym("nb")},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("d"),
									alSym("o"),
									[]any{
										alSym("or"),
										[]any{alSym("load"), alSym("i64"), alSym("d"), alSym("o")},
										[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("ep"), alSym("o")}, alSym("mask")},
									},
								},
								[]any{alSym("set!"), alSym("o"), []any{alSym("+"), alSym("o"), 8}},
							},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
				},
			},
		},
	}
}

// Montgomery setup (`R mod N`, `R^2 mod N`), Horner base reduction, and 4-bit window step.
// local
func xaAirRtW1dModexpPrepRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_modexp_setup_r2",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("nl"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("omp"), alSym("i64"), []any{alSym("+"), alSym("sb"), 1024}},
					[]any{alSym("r2p"), alSym("i64"), []any{alSym("+"), alSym("sb"), 512}},
					[]any{alSym("winp"), alSym("i64"), []any{alSym("+"), alSym("sb"), 2560}},
					[]any{alSym("tmpp"), alSym("i64"), []any{alSym("+"), alSym("sb"), 2048}},
					[]any{alSym("om"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), 1024}}},
					[]any{alSym("nb"), alSym("i64"), []any{alSym("shl"), alSym("nl"), 3}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 2}, 0},
					[]any{
						alSym("call-void"),
						"rt_mont_rmodn_hw",
						alSym("omp"),
						alSym("sb"),
						alSym("tmpp"),
						alSym("nl"),
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("j"), alSym("i64"), 0},
							[]any{alSym("bits"), alSym("i64"), []any{alSym("shl"), alSym("nl"), 6}},
							[]any{alSym("b"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), alSym("nb")},
							[]any{alSym("store"), alSym("i64"), alSym("om"), alSym("j"), 0},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("om"), 0, 1},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("b"), alSym("bits")},
							[]any{
								alSym("call-void"),
								"rt_w1d_modexp_dbl_mod",
								alSym("omp"),
								alSym("sb"),
								alSym("tmpp"),
								alSym("nl"),
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
						},
					},
				},
				[]any{alSym("memcpy"), []any{alSym("i64->ptr"), alSym("winp")}, alSym("om"), alSym("nb")},
				[]any{
					alSym("call-void"),
					"rt_w1d_modexp_dbl_mod",
					alSym("winp"),
					alSym("sb"),
					alSym("tmpp"),
					alSym("nl"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_modexp_mont_sqr_n",
					alSym("winp"),
					alSym("sb"),
					alSym("nl"),
					6,
					alSym("hw"),
				},
				[]any{alSym("memcpy"), []any{alSym("i64->ptr"), alSym("r2p")}, alSym("om"), alSym("nb")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("e"), alSym("i64"), alSym("nl")}},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("e"), 0},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("e"), 1}, 0},
							[]any{
								alSym("call-void"),
								"rt_w1d_modexp_mont_mul",
								alSym("r2p"),
								alSym("r2p"),
								alSym("winp"),
								alSym("sb"),
								alSym("nl"),
								alSym("hw"),
							},
						},
						[]any{alSym("set!"), alSym("e"), []any{alSym("shr"), alSym("e"), 1}},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("e"), 0},
							[]any{
								alSym("call-void"),
								"rt_w1d_modexp_mont_sqr_n",
								alSym("winp"),
								alSym("sb"),
								alSym("nl"),
								1,
								alSym("hw"),
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_modexp_reduce_base",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("blen"), alSym("i64")},
				[]any{alSym("nl"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("accp"), alSym("i64"), []any{alSym("+"), alSym("sb"), 1536}},
					[]any{alSym("r2p"), alSym("i64"), []any{alSym("+"), alSym("sb"), 512}},
					[]any{alSym("tmpp"), alSym("i64"), []any{alSym("+"), alSym("sb"), 2048}},
					[]any{alSym("winp"), alSym("i64"), []any{alSym("+"), alSym("sb"), 2560}},
					[]any{alSym("ap"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), 1536}}},
					[]any{alSym("cbytes"), alSym("i64"), []any{alSym("shl"), alSym("nl"), 3}},
					[]any{alSym("j"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), alSym("cbytes")},
					[]any{alSym("store"), alSym("i64"), alSym("ap"), alSym("j"), 0},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("blen"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("first"), alSym("i64"), alSym("blen")}},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("first"), alSym("cbytes")},
							[]any{alSym("set!"), alSym("first"), []any{alSym("-"), alSym("first"), alSym("cbytes")}},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_modexp_unpack_be",
							alSym("winp"),
							alSym("bp"),
							alSym("first"),
							alSym("nl"),
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_modexp_mont_mul",
							alSym("accp"),
							alSym("winp"),
							alSym("r2p"),
							alSym("sb"),
							alSym("nl"),
							alSym("hw"),
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("pos"), alSym("i64"), alSym("first")}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("pos"), alSym("blen")},
								[]any{
									alSym("call-void"),
									"rt_w1d_modexp_mont_mul",
									alSym("tmpp"),
									alSym("accp"),
									alSym("r2p"),
									alSym("sb"),
									alSym("nl"),
									alSym("hw"),
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_modexp_unpack_be",
									alSym("winp"),
									[]any{alSym("+"), alSym("bp"), alSym("pos")},
									alSym("cbytes"),
									alSym("nl"),
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_modexp_mont_mul",
									alSym("accp"),
									alSym("winp"),
									alSym("r2p"),
									alSym("sb"),
									alSym("nl"),
									alSym("hw"),
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_modexp_add_mod",
									alSym("accp"),
									alSym("tmpp"),
									alSym("accp"),
									alSym("sb"),
									alSym("winp"),
									alSym("nl"),
								},
								[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), alSym("cbytes")}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_modexp_step4",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("nib"), alSym("i64")},
				[]any{alSym("nl"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("accp"), alSym("i64"), []any{alSym("+"), alSym("sb"), 1536}},
					[]any{alSym("winp"), alSym("i64"), []any{alSym("+"), alSym("sb"), 2560}},
					[]any{alSym("tblp"), alSym("i64"), []any{alSym("+"), alSym("sb"), 4128}},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_modexp_mont_sqr_n",
					alSym("accp"),
					alSym("sb"),
					alSym("nl"),
					4,
					alSym("hw"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_modexp_ct_gather",
					alSym("winp"),
					alSym("tblp"),
					alSym("nib"),
					alSym("nl"),
					alSym("hw"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_modexp_mont_mul",
					alSym("accp"),
					alSym("accp"),
					alSym("winp"),
					alSym("sb"),
					alSym("nl"),
					alSym("hw"),
				},
			},
		},
	}
}

// Exponentiation driver and `bytes-modexp-ct` builtin entrypoint.
// local
func xaAirRtW1dModexpEntryRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_modexp_raw",
			[]any{
				[]any{alSym("ob"), alSym("i64")},
				[]any{alSym("oe"), alSym("i64")},
				[]any{alSym("om"), alSym("i64")},
				[]any{alSym("oo"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("blen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ob")}, 8},
					},
					[]any{
						alSym("elen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oe")}, 8},
					},
					[]any{
						alSym("mlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("om")}, 8},
					},
					[]any{alSym("nl"), alSym("i64"), []any{alSym("shr"), []any{alSym("+"), alSym("mlen"), 7}, 3}},
					[]any{alSym("stride"), alSym("i64"), []any{alSym("shl"), alSym("nl"), 3}},
					[]any{alSym("hw"), alSym("i64"), []any{alSym("call"), "rt_w1d_modexp_hw_flags"}},
					[]any{alSym("scr"), alSym("ptr"), []any{alSym("alloca"), 12800}},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("ptr->i64"), alSym("scr")}},
					[]any{alSym("omp"), alSym("i64"), []any{alSym("+"), alSym("sb"), 1024}},
					[]any{alSym("accp"), alSym("i64"), []any{alSym("+"), alSym("sb"), 1536}},
					[]any{alSym("tmpp"), alSym("i64"), []any{alSym("+"), alSym("sb"), 2048}},
					[]any{alSym("winp"), alSym("i64"), []any{alSym("+"), alSym("sb"), 2560}},
					[]any{alSym("tblp"), alSym("i64"), []any{alSym("+"), alSym("sb"), 4128}},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_modexp_unpack_be",
					alSym("sb"),
					[]any{alSym("+"), alSym("om"), 16},
					alSym("mlen"),
					alSym("nl"),
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("w0"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 0},
						},
						[]any{alSym("inv"), alSym("i64"), 1},
					},
					[]any{
						alSym("set!"),
						alSym("inv"),
						[]any{
							alSym("*"),
							alSym("inv"),
							[]any{alSym("-"), 2, []any{alSym("*"), alSym("w0"), alSym("inv")}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("inv"),
						[]any{
							alSym("*"),
							alSym("inv"),
							[]any{alSym("-"), 2, []any{alSym("*"), alSym("w0"), alSym("inv")}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("inv"),
						[]any{
							alSym("*"),
							alSym("inv"),
							[]any{alSym("-"), 2, []any{alSym("*"), alSym("w0"), alSym("inv")}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("inv"),
						[]any{
							alSym("*"),
							alSym("inv"),
							[]any{alSym("-"), 2, []any{alSym("*"), alSym("w0"), alSym("inv")}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("inv"),
						[]any{
							alSym("*"),
							alSym("inv"),
							[]any{alSym("-"), 2, []any{alSym("*"), alSym("w0"), alSym("inv")}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("inv"),
						[]any{
							alSym("*"),
							alSym("inv"),
							[]any{alSym("-"), 2, []any{alSym("*"), alSym("w0"), alSym("inv")}},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), 3072}},
						1040,
						[]any{alSym("-"), 0, alSym("inv")},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_modexp_setup_r2", alSym("sb"), alSym("nl"), alSym("hw")},
				[]any{
					alSym("call-void"),
					"rt_w1d_modexp_reduce_base",
					alSym("sb"),
					[]any{alSym("+"), alSym("ob"), 16},
					alSym("blen"),
					alSym("nl"),
					alSym("hw"),
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("tblp")},
					[]any{alSym("i64->ptr"), alSym("omp")},
					alSym("stride"),
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tblp"), alSym("stride")}},
					[]any{alSym("i64->ptr"), alSym("accp")},
					alSym("stride"),
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("k"), alSym("i64"), 2}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), 16},
						[]any{
							alSym("call-void"),
							"rt_w1d_modexp_mont_mul",
							[]any{alSym("+"), alSym("tblp"), []any{alSym("*"), alSym("k"), alSym("stride")}},
							[]any{
								alSym("+"),
								alSym("tblp"),
								[]any{alSym("*"), []any{alSym("-"), alSym("k"), 1}, alSym("stride")},
							},
							[]any{alSym("+"), alSym("tblp"), alSym("stride")},
							alSym("sb"),
							alSym("nl"),
							alSym("hw"),
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("elen"), 0},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("accp")},
						[]any{alSym("i64->ptr"), alSym("omp")},
						alSym("stride"),
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("es"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("oe"), 16}}},
							[]any{
								alSym("b0"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("es"), 0}},
							},
							[]any{alSym("i"), alSym("i64"), 1},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_modexp_ct_gather",
							alSym("accp"),
							alSym("tblp"),
							[]any{alSym("shr"), alSym("b0"), 4},
							alSym("nl"),
							alSym("hw"),
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_modexp_step4",
							alSym("sb"),
							[]any{alSym("and"), alSym("b0"), 15},
							alSym("nl"),
							alSym("hw"),
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("elen")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("eb"),
										alSym("i64"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("es"), alSym("i")}},
									},
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_modexp_step4",
									alSym("sb"),
									[]any{alSym("shr"), alSym("eb"), 4},
									alSym("nl"),
									alSym("hw"),
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_modexp_step4",
									alSym("sb"),
									[]any{alSym("and"), alSym("eb"), 15},
									alSym("nl"),
									alSym("hw"),
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("j"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("j"), alSym("stride")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("winp")}, alSym("j"), 0},
						[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("winp")}, 0, 1},
				[]any{
					alSym("call-void"),
					"rt_w1d_modexp_mont_mul",
					alSym("tmpp"),
					alSym("accp"),
					alSym("winp"),
					alSym("sb"),
					alSym("nl"),
					alSym("hw"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_modexp_pack_be",
					[]any{alSym("+"), alSym("oo"), 16},
					alSym("tmpp"),
					alSym("mlen"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_aead_zero_buf",
					alSym("scr"),
					[]any{alSym("+"), 4128, []any{alSym("shl"), alSym("stride"), 4}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_modexp_scrub_stack",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 14336}}},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("buf"), 14336},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_modexp_ct",
			[]any{
				[]any{alSym("base"), alSym("val")},
				[]any{alSym("exp"), alSym("val")},
				[]any{alSym("mod"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("base")}},
					[]any{alSym("we"), alSym("i64"), []any{alSym("val->i64"), alSym("exp")}},
					[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("mod")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("we"), 7}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 2},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("blen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 2}},
								8,
							},
						},
						[]any{
							alSym("elen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("we"), 2}},
								8,
							},
						},
						[]any{
							alSym("mlen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wm"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), []any{alSym("-"), alSym("mlen"), 1}, 511},
							[]any{alSym("u>"), alSym("blen"), 512},
							[]any{alSym("u>"), alSym("elen"), 512},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_modexp_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("mp0"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("-"), alSym("wm"), 2}, 16}},
							},
							[]any{
								alSym("last"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), alSym("mp0"), []any{alSym("-"), alSym("mlen"), 1}},
								},
							},
							[]any{alSym("hi_or"), alSym("i64"), 0},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), []any{alSym("-"), alSym("mlen"), 1}},
							[]any{
								alSym("set!"),
								alSym("hi_or"),
								[]any{
									alSym("or"),
									alSym("hi_or"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("mp0"), alSym("i")}},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("bad"),
									alSym("i64"),
									[]any{
										alSym("or"),
										[]any{alSym("xor"), []any{alSym("and"), alSym("last"), 1}, 1},
										[]any{
											alSym("and"),
											[]any{alSym("select"), []any{alSym("=="), alSym("hi_or"), 0}, 1, 0},
											[]any{alSym("select"), []any{alSym("<"), alSym("last"), 3}, 1, 0},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("bad"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_modexp_bad"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("nl"), alSym("i64"), []any{alSym("shr"), []any{alSym("+"), alSym("mlen"), 7}, 3}},
								[]any{alSym("nl2"), alSym("i64"), []any{alSym("*"), alSym("nl"), alSym("nl")}},
							},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{
									alSym("+"),
									[]any{alSym("+"), 1, []any{alSym("shl"), alSym("nl2"), 2}},
									[]any{
										alSym("shr"),
										[]any{alSym("*"), alSym("nl2"), []any{alSym("+"), []any{alSym("shl"), alSym("elen"), 3}, 48}},
										2,
									},
								},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("mlen")}},
							[]any{alSym("ob"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("base")}, 2}},
							[]any{alSym("oe"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("exp")}, 2}},
							[]any{alSym("om"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("mod")}, 2}},
							[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_modexp_raw",
							alSym("ob"),
							alSym("oe"),
							alSym("om"),
							alSym("oo"),
						},
						[]any{alSym("call-void"), "rt_w1d_modexp_scrub_stack"},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// Portable 6x64-bit P-384 field arithmetic (part 1): prime words, csub, add, and sub.
// local
func xaAirRtW1dP384SwLo() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_pw",
			[]any{[]any{alSym("i"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("select"),
					[]any{alSym("=="), alSym("i"), 0},
					4294967295,
					[]any{
						alSym("select"),
						[]any{alSym("=="), alSym("i"), 1},
						-4294967296,
						[]any{alSym("select"), []any{alSym("=="), alSym("i"), 2}, -2, -1},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_csub",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("sp"), alSym("i64")},
				[]any{alSym("top"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("s"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sp")}},
					[]any{alSym("u"), alSym("ptr"), []any{alSym("alloca"), 48}},
					[]any{alSym("w"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 6},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("o"), alSym("i64"), []any{alSym("shl"), alSym("i"), 3}},
							[]any{alSym("x"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("s"), alSym("o")}},
							[]any{alSym("pj"), alSym("i64"), []any{alSym("call"), "rt_w1d_ecc_p384_pw", alSym("i")}},
							[]any{alSym("y"), alSym("i64"), []any{alSym("-"), alSym("x"), alSym("pj")}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("u"),
							alSym("o"),
							[]any{alSym("-"), alSym("y"), alSym("w")},
						},
						[]any{
							alSym("set!"),
							alSym("w"),
							[]any{
								alSym("+"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("x"), alSym("pj")}, 1, 0},
								[]any{alSym("select"), []any{alSym("u<"), alSym("y"), alSym("w")}, 1, 0},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("keep"),
							alSym("i64"),
							[]any{alSym("-"), 0, []any{alSym("select"), []any{alSym("u<"), alSym("top"), alSym("w")}, 1, 0}},
						},
						[]any{alSym("j"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("j"), 48},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("x"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("s"), alSym("j")}},
								[]any{alSym("y"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("u"), alSym("j")}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("d"),
								alSym("j"),
								[]any{
									alSym("xor"),
									alSym("y"),
									[]any{alSym("and"), alSym("keep"), []any{alSym("xor"), alSym("x"), alSym("y")}},
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("u"), alSym("j"), 0},
						},
						[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_add_sw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("a"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ap")}},
					[]any{alSym("b"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("bp")}},
					[]any{alSym("u"), alSym("ptr"), []any{alSym("alloca"), 48}},
					[]any{alSym("c"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 48},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("x"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), alSym("i")}},
							[]any{
								alSym("s"),
								alSym("i64"),
								[]any{alSym("+"), alSym("x"), []any{alSym("load"), alSym("i64"), alSym("b"), alSym("i")}},
							},
							[]any{alSym("s2"), alSym("i64"), []any{alSym("+"), alSym("s"), alSym("c")}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("u"), alSym("i"), alSym("s2")},
						[]any{
							alSym("set!"),
							alSym("c"),
							[]any{
								alSym("+"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("s"), alSym("x")}, 1, 0},
								[]any{alSym("select"), []any{alSym("u<"), alSym("s2"), alSym("s")}, 1, 0},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_csub",
					alSym("dp"),
					[]any{alSym("ptr->i64"), alSym("u")},
					alSym("c"),
				},
				[]any{alSym("memset"), alSym("u"), 0, 48},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_sub_sw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("a"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ap")}},
					[]any{alSym("b"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("bp")}},
					[]any{alSym("u"), alSym("ptr"), []any{alSym("alloca"), 48}},
					[]any{alSym("w"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 48},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("x"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), alSym("i")}},
							[]any{alSym("y"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("b"), alSym("i")}},
							[]any{alSym("z"), alSym("i64"), []any{alSym("-"), alSym("x"), alSym("y")}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("u"),
							alSym("i"),
							[]any{alSym("-"), alSym("z"), alSym("w")},
						},
						[]any{
							alSym("set!"),
							alSym("w"),
							[]any{
								alSym("+"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("x"), alSym("y")}, 1, 0},
								[]any{alSym("select"), []any{alSym("u<"), alSym("z"), alSym("w")}, 1, 0},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("m"), alSym("i64"), []any{alSym("-"), 0, alSym("w")}},
						[]any{alSym("c"), alSym("i64"), 0},
						[]any{alSym("j"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("j"), 6},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("o"), alSym("i64"), []any{alSym("shl"), alSym("j"), 3}},
								[]any{alSym("x"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("u"), alSym("o")}},
								[]any{
									alSym("s"),
									alSym("i64"),
									[]any{
										alSym("+"),
										alSym("x"),
										[]any{alSym("and"), alSym("m"), []any{alSym("call"), "rt_w1d_ecc_p384_pw", alSym("j")}},
									},
								},
								[]any{alSym("s2"), alSym("i64"), []any{alSym("+"), alSym("s"), alSym("c")}},
							},
							[]any{alSym("store"), alSym("i64"), alSym("d"), alSym("o"), alSym("s2")},
							[]any{alSym("store"), alSym("i64"), alSym("u"), alSym("o"), 0},
							[]any{
								alSym("set!"),
								alSym("c"),
								[]any{
									alSym("+"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("s"), alSym("x")}, 1, 0},
									[]any{alSym("select"), []any{alSym("u<"), alSym("s2"), alSym("s")}, 1, 0},
								},
							},
						},
						[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
					},
				},
			},
		},
	}
}

// Portable 6x64-bit P-384 CIOS Montgomery multiply/square (multiply-free sparse reduction) and HW/SW dispatch.
// local
func xaAirRtW1dP384SwHi() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_mul_sw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("a"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ap")}},
					[]any{alSym("b"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("bp")}},
					[]any{true, alSym("ptr"), []any{alSym("i64->ptr"), alSym("tp")}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{alSym("memset"), true, 0, 64},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 48},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("bi"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("b"), alSym("i")}},
							[]any{alSym("c"), alSym("i64"), 0},
							[]any{alSym("j"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), 48},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("aj"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), alSym("j")}},
									[]any{alSym("lo"), alSym("i64"), []any{alSym("*"), alSym("aj"), alSym("bi")}},
									[]any{alSym("hi"), alSym("i64"), []any{alSym("umulh"), alSym("aj"), alSym("bi")}},
									[]any{alSym("tj"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, alSym("j")}},
									[]any{alSym("s1"), alSym("i64"), []any{alSym("+"), alSym("tj"), alSym("lo")}},
									[]any{alSym("s2"), alSym("i64"), []any{alSym("+"), alSym("s1"), alSym("c")}},
								},
								[]any{alSym("store"), alSym("i64"), true, alSym("j"), alSym("s2")},
								[]any{
									alSym("set!"),
									alSym("c"),
									[]any{
										alSym("+"),
										alSym("hi"),
										[]any{
											alSym("+"),
											[]any{alSym("select"), []any{alSym("u<"), alSym("s1"), alSym("tj")}, 1, 0},
											[]any{alSym("select"), []any{alSym("u<"), alSym("s2"), alSym("s1")}, 1, 0},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("t6"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, 48}},
								[]any{alSym("s6"), alSym("i64"), []any{alSym("+"), alSym("t6"), alSym("c")}},
							},
							[]any{alSym("store"), alSym("i64"), true, 48, alSym("s6")},
							[]any{
								alSym("store"),
								alSym("i64"),
								true,
								56,
								[]any{alSym("select"), []any{alSym("u<"), alSym("s6"), alSym("t6")}, 1, 0},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("t0"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, 0}},
							[]any{alSym("lv"), alSym("i64"), []any{alSym("shl"), alSym("t0"), 32}},
							[]any{alSym("m"), alSym("i64"), []any{alSym("+"), alSym("t0"), alSym("lv")}},
							[]any{
								alSym("cf"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("m"), alSym("t0")}, 1, 0},
							},
							[]any{alSym("hv"), alSym("i64"), []any{alSym("shr"), alSym("m"), 32}},
							[]any{alSym("c0"), alSym("i64"), []any{alSym("+"), alSym("hv"), alSym("cf")}},
							[]any{alSym("v1"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, 8}},
							[]any{alSym("r1"), alSym("i64"), []any{alSym("+"), alSym("v1"), alSym("c0")}},
							[]any{
								alSym("c"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("r1"), alSym("v1")}, 1, 0},
							},
							[]any{alSym("k"), alSym("i64"), 16},
						},
						[]any{alSym("store"), alSym("i64"), true, 8, alSym("r1")},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), 48},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("vk"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, alSym("k")}},
									[]any{alSym("rk"), alSym("i64"), []any{alSym("+"), alSym("vk"), alSym("c")}},
								},
								[]any{alSym("store"), alSym("i64"), true, alSym("k"), alSym("rk")},
								[]any{
									alSym("set!"),
									alSym("c"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("rk"), alSym("vk")}, 1, 0},
								},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("v6"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, 48}},
								[]any{alSym("r6a"), alSym("i64"), []any{alSym("+"), alSym("v6"), alSym("m")}},
								[]any{
									alSym("c6a"),
									alSym("i64"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("r6a"), alSym("v6")}, 1, 0},
								},
								[]any{alSym("r6b"), alSym("i64"), []any{alSym("+"), alSym("r6a"), alSym("c")}},
								[]any{
									alSym("c6b"),
									alSym("i64"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("r6b"), alSym("r6a")}, 1, 0},
								},
							},
							[]any{alSym("store"), alSym("i64"), true, 48, alSym("r6b")},
							[]any{
								alSym("store"),
								alSym("i64"),
								true,
								56,
								[]any{
									alSym("+"),
									[]any{alSym("load"), alSym("i64"), true, 56},
									[]any{alSym("+"), alSym("c6a"), alSym("c6b")},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("mh"), alSym("i64"), []any{alSym("+"), alSym("m"), alSym("hv")}},
								[]any{
									alSym("mh_hi"),
									alSym("i64"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("mh"), alSym("m")}, 1, 0},
								},
								[]any{alSym("u1"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, 8}},
								[]any{
									alSym("bor"),
									alSym("i64"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("u1"), alSym("lv")}, 1, 0},
								},
								[]any{alSym("u2"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, 16}},
								[]any{alSym("d2a"), alSym("i64"), []any{alSym("-"), alSym("u2"), alSym("mh")}},
								[]any{
									alSym("b2a"),
									alSym("i64"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("u2"), alSym("mh")}, 1, 0},
								},
								[]any{alSym("d2b"), alSym("i64"), []any{alSym("-"), alSym("d2a"), alSym("bor")}},
								[]any{
									alSym("b2b"),
									alSym("i64"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("d2a"), alSym("bor")}, 1, 0},
								},
								[]any{alSym("q"), alSym("i64"), 24},
							},
							[]any{alSym("store"), alSym("i64"), true, 0, []any{alSym("-"), alSym("u1"), alSym("lv")}},
							[]any{alSym("store"), alSym("i64"), true, 8, alSym("d2b")},
							[]any{
								alSym("set!"),
								alSym("bor"),
								[]any{alSym("+"), alSym("mh_hi"), []any{alSym("+"), alSym("b2a"), alSym("b2b")}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("q"), 56},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("uq"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, alSym("q")}}},
									[]any{
										alSym("store"),
										alSym("i64"),
										true,
										[]any{alSym("-"), alSym("q"), 8},
										[]any{alSym("-"), alSym("uq"), alSym("bor")},
									},
									[]any{
										alSym("set!"),
										alSym("bor"),
										[]any{alSym("select"), []any{alSym("u<"), alSym("uq"), alSym("bor")}, 1, 0},
									},
								},
								[]any{alSym("set!"), alSym("q"), []any{alSym("+"), alSym("q"), 8}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								true,
								48,
								[]any{alSym("-"), []any{alSym("load"), alSym("i64"), true, 56}, alSym("bor")},
							},
							[]any{alSym("store"), alSym("i64"), true, 56, 0},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_csub",
					alSym("dp"),
					alSym("tp"),
					[]any{alSym("load"), alSym("i64"), true, 48},
				},
				[]any{alSym("memset"), true, 0, 64},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_sqr_sw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("src"), alSym("i64"), alSym("ap")}, []any{alSym("k"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("k"), alSym("n")},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_mul_sw",
						alSym("dp"),
						alSym("src"),
						alSym("src"),
						alSym("tp"),
					},
					[]any{alSym("set!"), alSym("src"), alSym("dp")},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_mul",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("hw"), 0},
				[]any{alSym("call-void"), "rt_p384_mont_mul_hw", alSym("dp"), alSym("ap"), alSym("bp")},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_mul_sw",
					alSym("dp"),
					alSym("ap"),
					alSym("bp"),
					alSym("tp"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_sqr",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("hw"), 0},
				[]any{alSym("call-void"), "rt_p384_mont_sq_hw", alSym("dp"), alSym("ap"), alSym("n")},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_sqr_sw",
					alSym("dp"),
					alSym("ap"),
					alSym("n"),
					alSym("tp"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_add",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("hw"), 0},
				[]any{alSym("call-void"), "rt_p384_add_hw", alSym("dp"), alSym("ap"), alSym("bp")},
				[]any{alSym("call-void"), "rt_w1d_ecc_p384_add_sw", alSym("dp"), alSym("ap"), alSym("bp")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_sub",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("hw"), 0},
				[]any{alSym("call-void"), "rt_p384_sub_hw", alSym("dp"), alSym("ap"), alSym("bp")},
				[]any{alSym("call-void"), "rt_w1d_ecc_p384_sub_sw", alSym("dp"), alSym("ap"), alSym("bp")},
			},
		},
	}
}

// P-384 8x48 <-> 6x64 lane codec, branch-free zero mask, and signed 5-bit Booth window extractor.
// local
func xaAirRtW1dP384Codec() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_pack",
			[]any{[]any{alSym("dp"), alSym("i64")}, []any{alSym("ap"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("a"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ap")}},
					[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("m"), alSym("i64"), 281474976710655},
					[]any{
						alSym("l0"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("a"), 0}, alSym("m")},
					},
					[]any{
						alSym("l1"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("a"), 8}, alSym("m")},
					},
					[]any{
						alSym("l2"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("a"), 16}, alSym("m")},
					},
					[]any{
						alSym("l3"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("a"), 24}, alSym("m")},
					},
					[]any{
						alSym("l4"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("a"), 32}, alSym("m")},
					},
					[]any{
						alSym("l5"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("a"), 40}, alSym("m")},
					},
					[]any{
						alSym("l6"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("a"), 48}, alSym("m")},
					},
					[]any{
						alSym("l7"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("a"), 56}, alSym("m")},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("d"),
					0,
					[]any{alSym("or"), alSym("l0"), []any{alSym("shl"), alSym("l1"), 48}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("d"),
					8,
					[]any{alSym("or"), []any{alSym("shr"), alSym("l1"), 16}, []any{alSym("shl"), alSym("l2"), 32}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("d"),
					16,
					[]any{alSym("or"), []any{alSym("shr"), alSym("l2"), 32}, []any{alSym("shl"), alSym("l3"), 16}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("d"),
					24,
					[]any{alSym("or"), alSym("l4"), []any{alSym("shl"), alSym("l5"), 48}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("d"),
					32,
					[]any{alSym("or"), []any{alSym("shr"), alSym("l5"), 16}, []any{alSym("shl"), alSym("l6"), 32}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("d"),
					40,
					[]any{alSym("or"), []any{alSym("shr"), alSym("l6"), 32}, []any{alSym("shl"), alSym("l7"), 16}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_unpack",
			[]any{[]any{alSym("dp"), alSym("i64")}, []any{alSym("ap"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("a"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ap")}},
					[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("m"), alSym("i64"), 281474976710655},
					[]any{alSym("w0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), 0}},
					[]any{alSym("w1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), 8}},
					[]any{alSym("w2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), 16}},
					[]any{alSym("w3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), 24}},
					[]any{alSym("w4"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), 32}},
					[]any{alSym("w5"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), 40}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("d"), 0, []any{alSym("and"), alSym("w0"), alSym("m")}},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("d"),
					8,
					[]any{
						alSym("and"),
						[]any{alSym("or"), []any{alSym("shr"), alSym("w0"), 48}, []any{alSym("shl"), alSym("w1"), 16}},
						alSym("m"),
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("d"),
					16,
					[]any{
						alSym("and"),
						[]any{alSym("or"), []any{alSym("shr"), alSym("w1"), 32}, []any{alSym("shl"), alSym("w2"), 32}},
						alSym("m"),
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("d"), 24, []any{alSym("shr"), alSym("w2"), 16}},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("d"),
					32,
					[]any{alSym("and"), alSym("w3"), alSym("m")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("d"),
					40,
					[]any{
						alSym("and"),
						[]any{alSym("or"), []any{alSym("shr"), alSym("w3"), 48}, []any{alSym("shl"), alSym("w4"), 16}},
						alSym("m"),
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("d"),
					48,
					[]any{
						alSym("and"),
						[]any{alSym("or"), []any{alSym("shr"), alSym("w4"), 32}, []any{alSym("shl"), alSym("w5"), 32}},
						alSym("m"),
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("d"), 56, []any{alSym("shr"), alSym("w5"), 16}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_zero_mask",
			[]any{[]any{alSym("ap"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("a"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ap")}},
					[]any{
						alSym("v"),
						alSym("i64"),
						[]any{
							alSym("or"),
							[]any{
								alSym("or"),
								[]any{alSym("load"), alSym("i64"), alSym("a"), 0},
								[]any{alSym("load"), alSym("i64"), alSym("a"), 8},
							},
							[]any{
								alSym("or"),
								[]any{
									alSym("or"),
									[]any{alSym("load"), alSym("i64"), alSym("a"), 16},
									[]any{alSym("load"), alSym("i64"), alSym("a"), 24},
								},
								[]any{
									alSym("or"),
									[]any{alSym("load"), alSym("i64"), alSym("a"), 32},
									[]any{alSym("load"), alSym("i64"), alSym("a"), 40},
								},
							},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("-"),
						[]any{alSym("shr"), []any{alSym("or"), alSym("v"), []any{alSym("-"), 0, alSym("v")}}, 63},
						1,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_booth",
			[]any{[]any{alSym("kp"), alSym("i64")}, []any{alSym("win"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("k"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("kp")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("win"), 0},
					[]any{
						alSym("ret"),
						[]any{
							alSym("and"),
							[]any{alSym("shl"), []any{alSym("load"), alSym("i64"), alSym("k"), 0}, 1},
							63,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("win"), 76},
					[]any{
						alSym("ret"),
						[]any{
							alSym("and"),
							[]any{alSym("shr"), []any{alSym("load"), alSym("i64"), alSym("k"), 40}, 59},
							31,
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("pos"), alSym("i64"), []any{alSym("-"), []any{alSym("*"), 5, alSym("win")}, 1}},
						[]any{alSym("wi"), alSym("i64"), []any{alSym("shr"), alSym("pos"), 6}},
						[]any{alSym("sh"), alSym("i64"), []any{alSym("and"), alSym("pos"), 63}},
						[]any{
							alSym("lo"),
							alSym("i64"),
							[]any{
								alSym("shr"),
								[]any{alSym("load"), alSym("i64"), alSym("k"), []any{alSym("shl"), alSym("wi"), 3}},
								alSym("sh"),
							},
						},
						[]any{
							alSym("hi"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym(">"), alSym("sh"), 58}, []any{alSym("<"), alSym("wi"), 5}},
								[]any{
									alSym("shl"),
									[]any{
										alSym("load"),
										alSym("i64"),
										alSym("k"),
										[]any{alSym("shl"), []any{alSym("+"), alSym("wi"), 1}, 3},
									},
									[]any{alSym("-"), 64, alSym("sh")},
								},
								0,
							},
						},
					},
					[]any{alSym("ret"), []any{alSym("and"), []any{alSym("or"), alSym("lo"), alSym("hi")}, 63}},
				},
			},
		},
	}
}

// P-384 Jacobian a = -3 point doubling (3M + 5S, complete on O) and Jacobian addition (11M + 5S).
// local
func xaAirRtW1dP384PtOps() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_dbl",
			[]any{
				[]any{alSym("pp"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 336}},
					[]any{alSym("t0"), alSym("i64"), []any{alSym("ptr->i64"), alSym("st")}},
					[]any{alSym("t1"), alSym("i64"), []any{alSym("+"), alSym("t0"), 48}},
					[]any{alSym("t2"), alSym("i64"), []any{alSym("+"), alSym("t0"), 96}},
					[]any{alSym("t3"), alSym("i64"), []any{alSym("+"), alSym("t0"), 144}},
					[]any{alSym("t4"), alSym("i64"), []any{alSym("+"), alSym("t0"), 192}},
					[]any{alSym("t5"), alSym("i64"), []any{alSym("+"), alSym("t0"), 240}},
					[]any{alSym("t6"), alSym("i64"), []any{alSym("+"), alSym("t0"), 288}},
					[]any{alSym("px"), alSym("i64"), alSym("pp")},
					[]any{alSym("py"), alSym("i64"), []any{alSym("+"), alSym("pp"), 48}},
					[]any{alSym("pz"), alSym("i64"), []any{alSym("+"), alSym("pp"), 96}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("cnt")},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_sqr",
						alSym("t0"),
						alSym("pz"),
						1,
						alSym("hw"),
						alSym("tp"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_sqr",
						alSym("t1"),
						alSym("py"),
						1,
						alSym("hw"),
						alSym("tp"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_mul",
						alSym("t2"),
						alSym("px"),
						alSym("t1"),
						alSym("hw"),
						alSym("tp"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_sub",
						alSym("t4"),
						alSym("px"),
						alSym("t0"),
						alSym("hw"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_add",
						alSym("t5"),
						alSym("px"),
						alSym("t0"),
						alSym("hw"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_mul",
						alSym("t3"),
						alSym("t4"),
						alSym("t5"),
						alSym("hw"),
						alSym("tp"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_add",
						alSym("t4"),
						alSym("t3"),
						alSym("t3"),
						alSym("hw"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_add",
						alSym("t3"),
						alSym("t4"),
						alSym("t3"),
						alSym("hw"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_add",
						alSym("t4"),
						alSym("py"),
						alSym("pz"),
						alSym("hw"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_sqr",
						alSym("t4"),
						alSym("t4"),
						1,
						alSym("hw"),
						alSym("tp"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_sub",
						alSym("t4"),
						alSym("t4"),
						alSym("t1"),
						alSym("hw"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_sub",
						alSym("pz"),
						alSym("t4"),
						alSym("t0"),
						alSym("hw"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_add",
						alSym("t4"),
						alSym("t2"),
						alSym("t2"),
						alSym("hw"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_add",
						alSym("t4"),
						alSym("t4"),
						alSym("t4"),
						alSym("hw"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_add",
						alSym("t5"),
						alSym("t4"),
						alSym("t4"),
						alSym("hw"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_sqr",
						alSym("t6"),
						alSym("t3"),
						1,
						alSym("hw"),
						alSym("tp"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_sub",
						alSym("px"),
						alSym("t6"),
						alSym("t5"),
						alSym("hw"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_sub",
						alSym("t4"),
						alSym("t4"),
						alSym("px"),
						alSym("hw"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_mul",
						alSym("t4"),
						alSym("t3"),
						alSym("t4"),
						alSym("hw"),
						alSym("tp"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_sqr",
						alSym("t6"),
						alSym("t1"),
						1,
						alSym("hw"),
						alSym("tp"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_add",
						alSym("t6"),
						alSym("t6"),
						alSym("t6"),
						alSym("hw"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_add",
						alSym("t6"),
						alSym("t6"),
						alSym("t6"),
						alSym("hw"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_add",
						alSym("t6"),
						alSym("t6"),
						alSym("t6"),
						alSym("hw"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_p384_sub",
						alSym("py"),
						alSym("t4"),
						alSym("t6"),
						alSym("hw"),
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("st"), 336},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_jadd",
			[]any{
				[]any{alSym("pp"), alSym("i64")},
				[]any{alSym("qp"), alSym("i64")},
				[]any{alSym("neg"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
				[]any{alSym("dbl_fb"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 912}},
					[]any{alSym("z1z1"), alSym("i64"), []any{alSym("ptr->i64"), alSym("st")}},
					[]any{alSym("z2z2"), alSym("i64"), []any{alSym("+"), alSym("z1z1"), 48}},
					[]any{alSym("u1"), alSym("i64"), []any{alSym("+"), alSym("z1z1"), 96}},
					[]any{alSym("u2"), alSym("i64"), []any{alSym("+"), alSym("z1z1"), 144}},
					[]any{alSym("s1"), alSym("i64"), []any{alSym("+"), alSym("z1z1"), 192}},
					[]any{alSym("s2"), alSym("i64"), []any{alSym("+"), alSym("z1z1"), 240}},
					[]any{alSym("hh"), alSym("i64"), []any{alSym("+"), alSym("z1z1"), 288}},
					[]any{alSym("ii"), alSym("i64"), []any{alSym("+"), alSym("z1z1"), 336}},
					[]any{alSym("jj"), alSym("i64"), []any{alSym("+"), alSym("z1z1"), 384}},
					[]any{alSym("rr"), alSym("i64"), []any{alSym("+"), alSym("z1z1"), 432}},
					[]any{alSym("vv"), alSym("i64"), []any{alSym("+"), alSym("z1z1"), 480}},
					[]any{alSym("qy"), alSym("i64"), []any{alSym("+"), alSym("z1z1"), 528}},
					[]any{alSym("rx"), alSym("i64"), []any{alSym("+"), alSym("z1z1"), 576}},
					[]any{alSym("ry"), alSym("i64"), []any{alSym("+"), alSym("z1z1"), 624}},
					[]any{alSym("rz"), alSym("i64"), []any{alSym("+"), alSym("z1z1"), 672}},
					[]any{alSym("z0"), alSym("i64"), []any{alSym("+"), alSym("z1z1"), 720}},
					[]any{alSym("dt"), alSym("i64"), []any{alSym("+"), alSym("z1z1"), 768}},
					[]any{alSym("px"), alSym("i64"), alSym("pp")},
					[]any{alSym("py"), alSym("i64"), []any{alSym("+"), alSym("pp"), 48}},
					[]any{alSym("pz"), alSym("i64"), []any{alSym("+"), alSym("pp"), 96}},
					[]any{alSym("qx"), alSym("i64"), alSym("qp")},
					[]any{alSym("qy0"), alSym("i64"), []any{alSym("+"), alSym("qp"), 48}},
					[]any{alSym("qz"), alSym("i64"), []any{alSym("+"), alSym("qp"), 96}},
					[]any{alSym("nm"), alSym("i64"), []any{alSym("-"), 0, []any{alSym("and"), alSym("neg"), 1}}},
					[]any{
						alSym("z1z"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_ecc_p384_zero_mask", alSym("pz")},
					},
					[]any{
						alSym("z2z"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_ecc_p384_zero_mask", alSym("qz")},
					},
				},
				[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("z0")}, 0, 48},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_sub",
					alSym("u1"),
					alSym("z0"),
					alSym("qy0"),
					alSym("hw"),
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("qy")},
					[]any{alSym("i64->ptr"), alSym("qy0")},
					48,
				},
				[]any{alSym("call-void"), "rt_w1d_ecc_cmov", alSym("qy"), alSym("u1"), 6, alSym("nm")},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_sqr",
					alSym("z1z1"),
					alSym("pz"),
					1,
					alSym("hw"),
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_sqr",
					alSym("z2z2"),
					alSym("qz"),
					1,
					alSym("hw"),
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_mul",
					alSym("u1"),
					alSym("px"),
					alSym("z2z2"),
					alSym("hw"),
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_mul",
					alSym("u2"),
					alSym("qx"),
					alSym("z1z1"),
					alSym("hw"),
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_mul",
					alSym("s1"),
					alSym("qz"),
					alSym("z2z2"),
					alSym("hw"),
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_mul",
					alSym("s1"),
					alSym("py"),
					alSym("s1"),
					alSym("hw"),
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_mul",
					alSym("s2"),
					alSym("pz"),
					alSym("z1z1"),
					alSym("hw"),
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_mul",
					alSym("s2"),
					alSym("qy"),
					alSym("s2"),
					alSym("hw"),
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_sub",
					alSym("hh"),
					alSym("u2"),
					alSym("u1"),
					alSym("hw"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_sub",
					alSym("rr"),
					alSym("s2"),
					alSym("s1"),
					alSym("hw"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_add",
					alSym("rr"),
					alSym("rr"),
					alSym("rr"),
					alSym("hw"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_add",
					alSym("ii"),
					alSym("hh"),
					alSym("hh"),
					alSym("hw"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_sqr",
					alSym("ii"),
					alSym("ii"),
					1,
					alSym("hw"),
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_mul",
					alSym("jj"),
					alSym("hh"),
					alSym("ii"),
					alSym("hw"),
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_mul",
					alSym("vv"),
					alSym("u1"),
					alSym("ii"),
					alSym("hw"),
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_sqr",
					alSym("rx"),
					alSym("rr"),
					1,
					alSym("hw"),
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_sub",
					alSym("rx"),
					alSym("rx"),
					alSym("jj"),
					alSym("hw"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_sub",
					alSym("rx"),
					alSym("rx"),
					alSym("vv"),
					alSym("hw"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_sub",
					alSym("rx"),
					alSym("rx"),
					alSym("vv"),
					alSym("hw"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_sub",
					alSym("ry"),
					alSym("vv"),
					alSym("rx"),
					alSym("hw"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_mul",
					alSym("ry"),
					alSym("rr"),
					alSym("ry"),
					alSym("hw"),
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_mul",
					alSym("u1"),
					alSym("s1"),
					alSym("jj"),
					alSym("hw"),
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_add",
					alSym("u1"),
					alSym("u1"),
					alSym("u1"),
					alSym("hw"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_sub",
					alSym("ry"),
					alSym("ry"),
					alSym("u1"),
					alSym("hw"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_add",
					alSym("rz"),
					alSym("pz"),
					alSym("qz"),
					alSym("hw"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_sqr",
					alSym("rz"),
					alSym("rz"),
					1,
					alSym("hw"),
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_sub",
					alSym("rz"),
					alSym("rz"),
					alSym("z1z1"),
					alSym("hw"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_sub",
					alSym("rz"),
					alSym("rz"),
					alSym("z2z2"),
					alSym("hw"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_p384_mul",
					alSym("rz"),
					alSym("rz"),
					alSym("hh"),
					alSym("hw"),
					alSym("tp"),
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("dbl_fb"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("hz"), alSym("i64"), []any{alSym("call"), "rt_w1d_ecc_p384_zero_mask", alSym("hh")}},
							[]any{
								alSym("rzm"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1d_ecc_p384_zero_mask", alSym("rr")},
							},
							[]any{
								alSym("dm"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("and"), alSym("hz"), alSym("rzm")},
									[]any{
										alSym("and"),
										[]any{alSym("xor"), alSym("z1z"), -1},
										[]any{alSym("xor"), alSym("z2z"), -1},
									},
								},
							},
						},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), alSym("dt")},
							[]any{alSym("i64->ptr"), alSym("pp")},
							144,
						},
						[]any{alSym("call-void"), "rt_w1d_ecc_p384_dbl", alSym("dt"), 1, alSym("hw"), alSym("tp")},
						[]any{alSym("call-void"), "rt_w1d_ecc_cmov", alSym("rx"), alSym("dt"), 18, alSym("dm")},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_ecc_cmov", alSym("rx"), alSym("qx"), 6, alSym("z1z")},
				[]any{alSym("call-void"), "rt_w1d_ecc_cmov", alSym("ry"), alSym("qy"), 6, alSym("z1z")},
				[]any{alSym("call-void"), "rt_w1d_ecc_cmov", alSym("rz"), alSym("qz"), 6, alSym("z1z")},
				[]any{alSym("call-void"), "rt_w1d_ecc_cmov", alSym("rx"), alSym("pp"), 18, alSym("z2z")},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("pp")},
					[]any{alSym("i64->ptr"), alSym("rx")},
					144,
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("st"), 912},
			},
		},
	}
}

// P-384 constant-time signed 5-bit Booth scalar multiplication, VM ops 17..25 dispatcher, fuel surcharge, and stack scrub.
// local
func xaAirRtW1dP384MulpOps() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_mulp",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("kp"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 2656}},
					[]any{alSym("tbl"), alSym("i64"), []any{alSym("ptr->i64"), alSym("st")}},
					[]any{alSym("qpt"), alSym("i64"), []any{alSym("+"), alSym("tbl"), 2304}},
					[]any{alSym("acc"), alSym("i64"), []any{alSym("+"), alSym("tbl"), 2448}},
					[]any{alSym("tp"), alSym("i64"), []any{alSym("+"), alSym("tbl"), 2592}},
					[]any{alSym("m"), alSym("i64"), 1},
					[]any{alSym("win"), alSym("i64"), 76},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("tbl")},
					[]any{alSym("i64->ptr"), alSym("bp")},
					96,
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("z1p"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("tbl"), 96}}}},
					[]any{alSym("store"), alSym("i64"), alSym("z1p"), 0, -4294967295},
					[]any{alSym("store"), alSym("i64"), alSym("z1p"), 8, 4294967295},
					[]any{alSym("store"), alSym("i64"), alSym("z1p"), 16, 1},
					[]any{alSym("store"), alSym("i64"), alSym("z1p"), 24, 0},
					[]any{alSym("store"), alSym("i64"), alSym("z1p"), 32, 0},
					[]any{alSym("store"), alSym("i64"), alSym("z1p"), 40, 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("m"), 16},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("dst"),
								alSym("i64"),
								[]any{alSym("+"), alSym("tbl"), []any{alSym("*"), alSym("m"), 144}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("m"), 1}, 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("dst")},
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), alSym("tbl"), []any{alSym("*"), []any{alSym("shr"), alSym("m"), 1}, 144}},
									},
									144,
								},
								[]any{alSym("call-void"), "rt_w1d_ecc_p384_dbl", alSym("dst"), 1, alSym("hw"), alSym("tp")},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("dst")},
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), alSym("tbl"), []any{alSym("*"), []any{alSym("-"), alSym("m"), 1}, 144}},
									},
									144,
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_ecc_p384_jadd",
									alSym("dst"),
									alSym("tbl"),
									0,
									alSym("hw"),
									alSym("tp"),
									0,
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("m"), []any{alSym("+"), alSym("m"), 1}},
				},
				[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("acc")}, 0, 144},
				[]any{
					alSym("while"),
					[]any{alSym(">="), alSym("win"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("w6"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1d_ecc_p384_booth", alSym("kp"), alSym("win")},
							},
							[]any{alSym("sign"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w6"), 5}, 1}},
							[]any{alSym("sm"), alSym("i64"), []any{alSym("-"), 0, alSym("sign")}},
							[]any{
								alSym("wabs"),
								alSym("i64"),
								[]any{alSym("xor"), alSym("w6"), []any{alSym("and"), alSym("sm"), 63}},
							},
							[]any{alSym("mag"), alSym("i64"), []any{alSym("shr"), []any{alSym("+"), alSym("wabs"), 1}, 1}},
							[]any{alSym("idx"), alSym("i64"), []any{alSym("-"), alSym("mag"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("win"), 76},
							[]any{alSym("call-void"), "rt_w1d_ecc_p384_dbl", alSym("acc"), 5, alSym("hw"), alSym("tp")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("hw"), 0},
							[]any{alSym("call-void"), "rt_p384_lookup_hw", alSym("qpt"), alSym("tbl"), alSym("idx"), 16},
							[]any{alSym("call-void"), "rt_w1d_ecc_lookup", alSym("qpt"), alSym("tbl"), 18, 16, alSym("idx")},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_ecc_p384_jadd",
							alSym("acc"),
							alSym("qpt"),
							alSym("sign"),
							alSym("hw"),
							alSym("tp"),
							[]any{alSym("select"), []any{alSym("=="), alSym("win"), 0}, 1, 0},
						},
					},
					[]any{alSym("set!"), alSym("win"), []any{alSym("-"), alSym("win"), 1}},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("dp")},
					[]any{alSym("i64->ptr"), alSym("acc")},
					144,
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("st"), 2656},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_op",
			[]any{
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("op"), alSym("i64"), []any{alSym("and"), alSym("w"), 31}},
					[]any{alSym("f"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 5}, 1}},
					[]any{alSym("d"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 6}, 8191}},
					[]any{alSym("a"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 19}, 65535}},
					[]any{alSym("b"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 35}, 8191}},
					[]any{
						alSym("dp"),
						alSym("i64"),
						[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("d"), 3}},
					},
					[]any{
						alSym("ap"),
						alSym("i64"),
						[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("a"), 3}},
					},
					[]any{
						alSym("bp"),
						alSym("i64"),
						[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("b"), 3}},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("f"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 17},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u<="), []any{alSym("+"), alSym("d"), 6}, alSym("n")},
							[]any{alSym("u<="), []any{alSym("+"), alSym("a"), 6}, alSym("n")},
							[]any{alSym("u<="), []any{alSym("+"), alSym("b"), 6}, alSym("n")},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_w1d_ecc_p384_mul",
								alSym("dp"),
								alSym("ap"),
								alSym("bp"),
								alSym("hw"),
								alSym("tp"),
							},
							[]any{alSym("ret"), 1},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 18},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u<="), []any{alSym("+"), alSym("d"), 6}, alSym("n")},
							[]any{alSym("u<="), []any{alSym("+"), alSym("a"), 6}, alSym("n")},
							[]any{alSym("!="), alSym("b"), 0},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_w1d_ecc_p384_sqr",
								alSym("dp"),
								alSym("ap"),
								alSym("b"),
								alSym("hw"),
								alSym("tp"),
							},
							[]any{alSym("ret"), 1},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 19},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u<="), []any{alSym("+"), alSym("d"), 6}, alSym("n")},
							[]any{alSym("u<="), []any{alSym("+"), alSym("a"), 6}, alSym("n")},
							[]any{alSym("u<="), []any{alSym("+"), alSym("b"), 6}, alSym("n")},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_w1d_ecc_p384_add",
								alSym("dp"),
								alSym("ap"),
								alSym("bp"),
								alSym("hw"),
							},
							[]any{alSym("ret"), 1},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 20},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u<="), []any{alSym("+"), alSym("d"), 6}, alSym("n")},
							[]any{alSym("u<="), []any{alSym("+"), alSym("a"), 6}, alSym("n")},
							[]any{alSym("u<="), []any{alSym("+"), alSym("b"), 6}, alSym("n")},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_w1d_ecc_p384_sub",
								alSym("dp"),
								alSym("ap"),
								alSym("bp"),
								alSym("hw"),
							},
							[]any{alSym("ret"), 1},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 21},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u<="), []any{alSym("+"), alSym("d"), 6}, alSym("n")},
							[]any{alSym("u<="), []any{alSym("+"), alSym("a"), 8}, alSym("n")},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1d_ecc_p384_pack", alSym("dp"), alSym("ap")},
							[]any{alSym("ret"), 1},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 22},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u<="), []any{alSym("+"), alSym("d"), 8}, alSym("n")},
							[]any{alSym("u<="), []any{alSym("+"), alSym("a"), 6}, alSym("n")},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1d_ecc_p384_unpack", alSym("dp"), alSym("ap")},
							[]any{alSym("ret"), 1},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 23},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("c0"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 48}, 255}},
							[]any{
								alSym("cn"),
								alSym("i64"),
								[]any{
									alSym("*"),
									6,
									[]any{alSym("+"), alSym("c0"), []any{alSym("select"), []any{alSym("=="), alSym("c0"), 0}, 1, 0}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u<="), []any{alSym("+"), alSym("d"), alSym("cn")}, alSym("n")},
								[]any{alSym("u<="), []any{alSym("+"), alSym("a"), alSym("cn")}, alSym("n")},
								[]any{alSym("u<"), alSym("b"), alSym("n")},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_w1d_ecc_cmov",
									alSym("dp"),
									alSym("ap"),
									alSym("cn"),
									[]any{
										alSym("-"),
										0,
										[]any{
											alSym("and"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bp")}, 0},
											1,
										},
									},
								},
								[]any{alSym("ret"), 1},
							},
							[]any{alSym("ret"), 0},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 24},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u<="), []any{alSym("+"), alSym("d"), 18}, alSym("n")},
							[]any{alSym("u<="), []any{alSym("+"), alSym("a"), 6}, alSym("n")},
							[]any{alSym("u<="), []any{alSym("+"), alSym("b"), 12}, alSym("n")},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_w1d_ecc_p384_mulp",
								alSym("dp"),
								alSym("ap"),
								alSym("bp"),
								alSym("hw"),
							},
							[]any{alSym("ret"), 1},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 25},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u<"), alSym("d"), alSym("n")},
							[]any{alSym("u<="), []any{alSym("+"), alSym("a"), 6}, alSym("n")},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								0,
								[]any{alSym("and"), []any{alSym("call"), "rt_w1d_ecc_p384_zero_mask", alSym("ap")}, 1},
							},
							[]any{alSym("ret"), 1},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p384_fuel",
			[]any{
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("c"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("op"), 17}, []any{alSym("ret"), 8}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("op"), 18},
				[]any{
					alSym("ret"),
					[]any{alSym("*"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 35}, 8191}, 10},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("and"), []any{alSym("u>="), alSym("op"), 19}, []any{alSym("u<="), alSym("op"), 22}},
				[]any{alSym("ret"), 2},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("op"), 23},
				[]any{alSym("ret"), []any{alSym("*"), alSym("c"), 6}},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("op"), 24}, []any{alSym("ret"), 81920}},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_scrub_stack",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noinline")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 7168}}},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("buf"), 7168},
			},
		},
	}
}

// Field VM non-arithmetic op dispatcher (ops 4..25, including op 16 comb/vmul and P-384 ops 17..25).
// local
func xaAirRtW1dEccDispatch() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_op",
			[]any{
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("op"), alSym("i64"), []any{alSym("and"), alSym("w"), 31}},
					[]any{alSym("f"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 5}, 1}},
					[]any{alSym("c0"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 48}, 255}},
					[]any{
						alSym("c"),
						alSym("i64"),
						[]any{alSym("+"), alSym("c0"), []any{alSym("select"), []any{alSym("=="), alSym("c0"), 0}, 1, 0}},
					},
					[]any{alSym("cn"), alSym("i64"), []any{alSym("shl"), alSym("c"), 2}},
					[]any{alSym("e"), alSym("i64"), []any{alSym("shr"), alSym("w"), 56}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 4},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_cswap",
						alSym("ap"),
						alSym("bp"),
						alSym("cn"),
						[]any{
							alSym("-"),
							0,
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dp")}, 0},
								1,
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 5},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_cmov",
						alSym("dp"),
						alSym("ap"),
						alSym("cn"),
						[]any{
							alSym("-"),
							0,
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bp")}, 0},
								1,
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 10},
					[]any{alSym("call-void"), "rt_w1d_ecc_cmov", alSym("dp"), alSym("ap"), alSym("cn"), -1},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 6},
					[]any{alSym("call-void"), "rt_w1d_ecc_pack", alSym("dp"), alSym("ap"), alSym("f"), alSym("tp")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 7},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_unpack",
						alSym("dp"),
						alSym("ap"),
						alSym("f"),
						alSym("tp"),
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 8},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("dp")},
						[]any{alSym("i64->ptr"), alSym("ap")},
						[]any{alSym("shl"), alSym("c"), 5},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 9},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("k"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bp")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("hw"), 0},
								[]any{alSym("or"), []any{alSym("=="), alSym("c"), 2}, []any{alSym("=="), alSym("c"), 3}},
							},
							[]any{
								alSym("call-void"),
								"rt_ecc_lookup_hw",
								alSym("dp"),
								alSym("ap"),
								alSym("c"),
								alSym("e"),
								alSym("k"),
							},
							[]any{
								alSym("call-void"),
								"rt_w1d_ecc_lookup",
								alSym("dp"),
								alSym("ap"),
								alSym("cn"),
								alSym("e"),
								alSym("k"),
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 11},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("m"),
								alSym("i64"),
								[]any{
									alSym("-"),
									0,
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bp")}, 0},
										1,
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("hw"), 0},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("f"), 0},
								[]any{
									alSym("call-void"),
									"rt_fe25519_sub_hw",
									alSym("tp"),
									[]any{alSym("+"), alSym("tp"), 64},
									alSym("ap"),
								},
								[]any{
									alSym("call-void"),
									"rt_p256_sub_hw",
									alSym("tp"),
									[]any{alSym("+"), alSym("tp"), 64},
									alSym("ap"),
								},
							},
							[]any{
								alSym("call-void"),
								"rt_w1d_ecc_sub",
								alSym("tp"),
								[]any{alSym("+"), alSym("tp"), 64},
								alSym("ap"),
								alSym("f"),
							},
						},
						[]any{alSym("call-void"), "rt_w1d_ecc_cmov", alSym("dp"), alSym("ap"), 4, -1},
						[]any{alSym("call-void"), "rt_w1d_ecc_cmov", alSym("dp"), alSym("tp"), 4, alSym("m")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_slow",
			[]any{[]any{alSym("w"), alSym("i64")}, []any{alSym("cx"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("c"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cx")}},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("c"), 0}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("c"), 8}},
					[]any{alSym("cb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("c"), 16}},
					[]any{alSym("cl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("c"), 24}},
					[]any{alSym("hw"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("c"), 128}},
					[]any{alSym("op"), alSym("i64"), []any{alSym("and"), alSym("w"), 31}},
					[]any{alSym("f"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 5}, 1}},
					[]any{alSym("d"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 6}, 8191}},
					[]any{alSym("a"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 19}, 65535}},
					[]any{alSym("b"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 35}, 8191}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 12},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("dn"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("=="), alSym("f"), 0}, 16, 12},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u<="), []any{alSym("+"), alSym("d"), alSym("dn")}, alSym("n")},
								[]any{alSym("!="), alSym("b"), 0},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("dp"),
										alSym("i64"),
										[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("d"), 3}},
									},
									[]any{alSym("e"), alSym("i64"), []any{alSym("shr"), alSym("w"), 56}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("f"), 0},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("hw"), 0},
										[]any{alSym("call-void"), "rt_fe25519_ed_dbl_hw", alSym("dp"), alSym("b"), alSym("e")},
										[]any{alSym("call-void"), "rt_w1d_ecc_ed_dbl_sw", alSym("dp"), alSym("b"), alSym("e")},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("hw"), 0},
										[]any{alSym("call-void"), "rt_p256_dbl_hw", alSym("dp"), alSym("b")},
										[]any{alSym("call-void"), "rt_w1d_ecc_p256_dbl_sw", alSym("dp"), alSym("b")},
									},
								},
								[]any{alSym("ret"), 1},
							},
							[]any{alSym("ret"), 0},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 13},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("e"), alSym("i64"), []any{alSym("shr"), alSym("w"), 56}},
							[]any{alSym("c0"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 48}, 255}},
							[]any{
								alSym("dn"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("=="), alSym("f"), 0}, 16, 12},
							},
							[]any{
								alSym("an"),
								alSym("i64"),
								[]any{
									alSym("select"),
									[]any{alSym("=="), alSym("f"), 0},
									[]any{alSym("select"), []any{alSym("!="), []any{alSym("and"), alSym("e"), 2}, 0}, 16, 12},
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u<="), []any{alSym("+"), alSym("d"), alSym("dn")}, alSym("n")},
								[]any{alSym("u<="), []any{alSym("+"), alSym("a"), alSym("an")}, alSym("n")},
								[]any{
									alSym("or"),
									[]any{alSym("u>="), alSym("b"), 8190},
									[]any{alSym("u<"), alSym("b"), alSym("n")},
								},
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("f"), 0},
									[]any{alSym("u<"), alSym("c0"), alSym("n")},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("dp"),
										alSym("i64"),
										[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("d"), 3}},
									},
									[]any{
										alSym("ap"),
										alSym("i64"),
										[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("a"), 3}},
									},
									[]any{
										alSym("neg"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("b"), 8191},
											0,
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("b"), 8190},
												1,
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("b"), 3}}},
													0,
												},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("f"), 0},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("hw"), 0},
										[]any{
											alSym("call-void"),
											"rt_fe25519_ed_add_hw",
											alSym("dp"),
											alSym("ap"),
											alSym("neg"),
											alSym("e"),
										},
										[]any{
											alSym("call-void"),
											"rt_w1d_ecc_ed_add_sw",
											alSym("dp"),
											alSym("ap"),
											alSym("neg"),
											alSym("e"),
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("rp"),
												alSym("i64"),
												[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("c0"), 3}},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("hw"), 0},
											[]any{
												alSym("call-void"),
												"rt_p256_madd_hw",
												alSym("dp"),
												alSym("ap"),
												alSym("neg"),
												alSym("rp"),
											},
											[]any{
												alSym("call-void"),
												"rt_w1d_ecc_p256_madd_sw",
												alSym("dp"),
												alSym("ap"),
												alSym("neg"),
												alSym("rp"),
											},
										},
									},
								},
								[]any{alSym("ret"), 1},
							},
							[]any{alSym("ret"), 0},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("=="), alSym("op"), 9}, []any{alSym("!="), alSym("hw"), 0}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("c0"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 48}, 255}},
							[]any{
								alSym("c1"),
								alSym("i64"),
								[]any{alSym("+"), alSym("c0"), []any{alSym("select"), []any{alSym("=="), alSym("c0"), 0}, 1, 0}},
							},
							[]any{alSym("e"), alSym("i64"), []any{alSym("shr"), alSym("w"), 56}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("=="), alSym("c1"), 2}, []any{alSym("=="), alSym("c1"), 3}},
								[]any{
									alSym("u<="),
									[]any{alSym("+"), alSym("d"), []any{alSym("shl"), alSym("c1"), 2}},
									alSym("n"),
								},
								[]any{alSym("u<"), alSym("b"), alSym("n")},
								[]any{
									alSym("u<="),
									[]any{
										alSym("shl"),
										[]any{alSym("+"), alSym("a"), []any{alSym("*"), alSym("c1"), alSym("e")}},
										5,
									},
									alSym("cl"),
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_ecc_lookup_hw",
									[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("d"), 3}},
									[]any{alSym("+"), alSym("cb"), []any{alSym("shl"), alSym("a"), 5}},
									alSym("c1"),
									alSym("e"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("b"), 3}}},
										0,
									},
								},
								[]any{alSym("ret"), 1},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 14},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u<="), []any{alSym("+"), alSym("d"), 5}, alSym("n")},
							[]any{alSym("u<="), []any{alSym("+"), alSym("a"), 5}, alSym("n")},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("f"), 1},
								[]any{
									alSym("call-void"),
									"rt_w1d_ecc_inv_n",
									[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("d"), 3}},
									[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("a"), 3}},
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_ecc_inv_n_pub",
									[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("d"), 3}},
									[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("a"), 3}},
								},
							},
							[]any{alSym("ret"), 1},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 15},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("f"), 1},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u<="), 256, alSym("n")},
								[]any{alSym("u<="), []any{alSym("+"), alSym("d"), 5}, alSym("n")},
								[]any{alSym("u<="), []any{alSym("+"), alSym("b"), 5}, alSym("n")},
								[]any{alSym("u<="), []any{alSym("shl"), []any{alSym("+"), alSym("a"), 128}, 5}, alSym("cl")},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_w1d_ecc_p256_straus",
									alSym("sb"),
									[]any{alSym("+"), alSym("cb"), []any{alSym("shl"), alSym("a"), 5}},
									[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("d"), 3}},
									[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("b"), 3}},
									alSym("hw"),
								},
								[]any{alSym("ret"), 1},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u<="), 310, alSym("n")},
								[]any{alSym("u<="), []any{alSym("+"), alSym("d"), 256}, alSym("n")},
								[]any{alSym("u<="), []any{alSym("+"), alSym("b"), 256}, alSym("n")},
								[]any{alSym("u<="), []any{alSym("shl"), []any{alSym("+"), alSym("a"), 96}, 5}, alSym("cl")},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_w1d_ecc_ed_straus",
									alSym("sb"),
									[]any{alSym("+"), alSym("cb"), []any{alSym("shl"), alSym("a"), 5}},
									[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("d"), 3}},
									[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("b"), 3}},
									alSym("hw"),
								},
								[]any{alSym("ret"), 1},
							},
							[]any{alSym("ret"), 0},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 16},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("f"), 1},
							[]any{alSym("u<="), 220, alSym("n")},
							[]any{alSym("u<="), []any{alSym("+"), alSym("d"), 5}, alSym("n")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("shr"), alSym("w"), 56}, 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_w1d_ecc_p256_vmul",
									alSym("sb"),
									[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("d"), 3}},
									alSym("hw"),
								},
								[]any{alSym("ret"), 1},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<="), []any{alSym("shl"), []any{alSym("+"), alSym("a"), 1024}, 5}, alSym("cl")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("call-void"),
										"rt_w1d_ecc_p256_comb",
										alSym("sb"),
										[]any{alSym("+"), alSym("cb"), []any{alSym("shl"), alSym("a"), 5}},
										[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("d"), 3}},
										alSym("hw"),
									},
									[]any{alSym("ret"), 1},
								},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("u>="), alSym("op"), 17}, []any{alSym("u<="), alSym("op"), 25}},
					[]any{
						alSym("ret"),
						[]any{
							alSym("call"),
							"rt_w1d_ecc_p384_op",
							alSym("w"),
							alSym("sb"),
							alSym("n"),
							alSym("hw"),
							[]any{alSym("+"), alSym("cx"), 32},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("code"),
							alSym("i64"),
							[]any{
								alSym("select"),
								[]any{alSym("or"), []any{alSym("=="), alSym("op"), 8}, []any{alSym("=="), alSym("op"), 9}},
								1,
								0,
							},
						},
						[]any{
							alSym("ok"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1d_ecc_ok", alSym("w"), alSym("n"), alSym("cl")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("ok"), 0},
						[]any{
							alSym("call-void"),
							"rt_w1d_ecc_op",
							alSym("w"),
							[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("d"), 3}},
							[]any{
								alSym("select"),
								[]any{alSym("=="), alSym("code"), 1},
								[]any{alSym("+"), alSym("cb"), []any{alSym("shl"), alSym("a"), 5}},
								[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("a"), 3}},
							},
							[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("b"), 3}},
							[]any{alSym("+"), alSym("cx"), 32},
							alSym("sb"),
							alSym("hw"),
						},
					},
					[]any{alSym("ret"), alSym("ok")},
				},
			},
		},
	}
}

// Field VM main interpreter loop, output lane sanitizer, and argument validator.
// local
func xaAirRtW1dEccVmRun() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_run",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("cb"), alSym("i64")},
				[]any{alSym("cl"), alSym("i64")},
				[]any{alSym("lo"), alSym("i64")},
				[]any{alSym("hi"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cx"), alSym("ptr"), []any{alSym("alloca"), 136}},
					[]any{alSym("tp"), alSym("i64"), []any{alSym("+"), []any{alSym("ptr->i64"), alSym("cx")}, 32}},
					[]any{alSym("n4"), alSym("i64"), []any{alSym("-"), alSym("n"), 4}},
					[]any{alSym("pc"), alSym("i64"), alSym("lo")},
					[]any{alSym("ok"), alSym("i64"), 1},
					[]any{
						alSym("hw"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("call"), "rt_w1d_ecc_hw_flags"}, 2},
					},
				},
				[]any{alSym("memset"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("tp"), 64}}, 0, 32},
				[]any{alSym("store"), alSym("i64"), alSym("cx"), 0, alSym("sb")},
				[]any{alSym("store"), alSym("i64"), alSym("cx"), 8, alSym("n")},
				[]any{alSym("store"), alSym("i64"), alSym("cx"), 16, alSym("cb")},
				[]any{alSym("store"), alSym("i64"), alSym("cx"), 24, alSym("cl")},
				[]any{alSym("store"), alSym("i64"), alSym("cx"), 128, alSym("hw")},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("<"), alSym("pc"), alSym("hi")},
						[]any{alSym("!="), alSym("ok"), 0},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("w"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("cb")},
									[]any{alSym("shl"), alSym("pc"), 3},
								},
							},
							[]any{alSym("op"), alSym("i64"), []any{alSym("and"), alSym("w"), 63}},
							[]any{alSym("k"), alSym("i64"), []any{alSym("and"), alSym("w"), 31}},
							[]any{alSym("d"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 6}, 8191}},
							[]any{alSym("a"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 19}, 65535}},
							[]any{alSym("b"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 35}, 8191}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("k"), 4},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("n4"), 0},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("u<="), alSym("d"), alSym("n4")},
										[]any{
											alSym("and"),
											[]any{alSym("u<="), alSym("a"), alSym("n4")},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("k"), 1},
												[]any{alSym("!="), alSym("b"), 0},
												[]any{alSym("u<="), alSym("b"), alSym("n4")},
											},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("dp"),
												alSym("i64"),
												[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("d"), 3}},
											},
											[]any{
												alSym("ap"),
												alSym("i64"),
												[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("a"), 3}},
											},
											[]any{
												alSym("bp"),
												alSym("i64"),
												[]any{alSym("+"), alSym("sb"), []any{alSym("shl"), alSym("b"), 3}},
											},
											[]any{alSym("f"), alSym("i64"), []any{alSym("shr"), alSym("op"), 5}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("k"), 0},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("hw"), 0},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("f"), 0},
													[]any{alSym("call-void"), "rt_fe25519_mul_hw", alSym("dp"), alSym("ap"), alSym("bp")},
													[]any{alSym("call-void"), "rt_p256_mont_mul_hw", alSym("dp"), alSym("ap"), alSym("bp")},
												},
												[]any{
													alSym("call-void"),
													"rt_w1d_ecc_mul",
													alSym("dp"),
													alSym("ap"),
													alSym("bp"),
													alSym("f"),
													alSym("tp"),
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("k"), 1},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("hw"), 0},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("f"), 0},
														[]any{alSym("call-void"), "rt_fe25519_sq_hw", alSym("dp"), alSym("ap"), alSym("b")},
														[]any{alSym("call-void"), "rt_p256_mont_sq_hw", alSym("dp"), alSym("ap"), alSym("b")},
													},
													[]any{
														alSym("call-void"),
														"rt_w1d_ecc_sqr",
														alSym("dp"),
														alSym("ap"),
														alSym("b"),
														alSym("f"),
														alSym("tp"),
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("hw"), 0},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("k"), 2},
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("f"), 0},
															[]any{alSym("call-void"), "rt_fe25519_add_hw", alSym("dp"), alSym("ap"), alSym("bp")},
															[]any{alSym("call-void"), "rt_p256_add_hw", alSym("dp"), alSym("ap"), alSym("bp")},
														},
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("f"), 0},
															[]any{alSym("call-void"), "rt_fe25519_sub_hw", alSym("dp"), alSym("ap"), alSym("bp")},
															[]any{alSym("call-void"), "rt_p256_sub_hw", alSym("dp"), alSym("ap"), alSym("bp")},
														},
													},
													[]any{
														alSym("progn"),
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("k"), 2},
															[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("tp"), alSym("ap"), alSym("bp"), alSym("f")},
															[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("tp"), alSym("ap"), alSym("bp"), alSym("f")},
														},
														[]any{
															alSym("memcpy"),
															[]any{alSym("i64->ptr"), alSym("dp")},
															[]any{alSym("i64->ptr"), alSym("tp")},
															32,
														},
													},
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("ok"), 0},
								},
								[]any{alSym("set!"), alSym("ok"), 0},
							},
							[]any{
								alSym("set!"),
								alSym("ok"),
								[]any{alSym("call"), "rt_w1d_ecc_slow", alSym("w"), []any{alSym("ptr->i64"), alSym("cx")}},
							},
						},
						[]any{alSym("set!"), alSym("pc"), []any{alSym("+"), alSym("pc"), 1}},
					},
				},
				[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("tp")}, 0, 64},
				[]any{alSym("ret"), alSym("ok")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_san",
			[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sb")}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("o"), alSym("i64"), []any{alSym("shl"), alSym("i"), 3}}},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("p"),
							alSym("o"),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), alSym("p"), alSym("o")},
								4503599627370495,
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_chk",
			[]any{
				[]any{alSym("st"), alSym("val")},
				[]any{alSym("code"), alSym("val")},
				[]any{alSym("lo"), alSym("val")},
				[]any{alSym("hi"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("st")}},
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("code")}},
					[]any{alSym("wl"), alSym("i64"), []any{alSym("val->i64"), alSym("lo")}},
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hi")}},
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
							136,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_i64v", alSym("ws")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wc"), 7}, 2},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_str"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("or"), []any{alSym("and"), alSym("wl"), 7}, []any{alSym("and"), alSym("wh"), 7}},
						0,
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_num"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("u_lo"), alSym("i64"), []any{alSym("sar"), alSym("wl"), 3}},
						[]any{alSym("u_hi"), alSym("i64"), []any{alSym("sar"), alSym("wh"), 3}},
						[]any{alSym("r_hi"), alSym("i64"), []any{alSym("and"), alSym("u_hi"), 4095}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("u_lo"), 0},
							[]any{alSym("<"), alSym("u_hi"), 0},
							[]any{alSym(">="), alSym("u_hi"), 8192},
							[]any{alSym(">"), alSym("u_lo"), alSym("r_hi")},
							[]any{
								alSym("u>"),
								alSym("r_hi"),
								[]any{
									alSym("shr"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wc"), 2}},
										8,
									},
									3,
								},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_ecc_bad"}},
							[]any{alSym("ret"), 0},
						},
					},
				},
				[]any{alSym("ret"), 1},
			},
		},
	}
}

// Field VM execution driver, sandbox fuel precharge, and `i64-vec-ecc` copying/FBIP entrypoints.
// local
func xaAirRtW1dEccVmEntry() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_exec",
			[]any{
				[]any{alSym("ws"), alSym("i64")},
				[]any{alSym("code"), alSym("val")},
				[]any{alSym("lo"), alSym("val")},
				[]any{alSym("hi"), alSym("val")},
			},
			alSym("->"),
			nil,
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("code")}},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 3},
					},
					[]any{
						alSym("u_lo"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("lo")}, 3},
					},
					[]any{
						alSym("u_hi"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("hi")}, 3},
					},
					[]any{alSym("r_hi"), alSym("i64"), []any{alSym("and"), alSym("u_hi"), 4095}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("u_lo"), alSym("r_hi")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ok"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1d_ecc_run",
									[]any{alSym("+"), alSym("ws"), 11},
									alSym("n"),
									[]any{alSym("+"), alSym("wc"), 14},
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wc"), 2}},
										8,
									},
									alSym("u_lo"),
									alSym("r_hi"),
								},
							},
						},
						[]any{alSym("call-void"), "rt_w1d_ecc_scrub_stack"},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ok"), 0},
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_ecc_bad"}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("u_hi"), 4096}, 0},
					[]any{alSym("call-void"), "rt_w1d_ecc_san", []any{alSym("+"), alSym("ws"), 11}, alSym("n")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_fuel",
			[]any{
				[]any{alSym("code"), alSym("val")},
				[]any{alSym("lo"), alSym("val")},
				[]any{alSym("hi"), alSym("val")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("code")}, 14}},
					},
					[]any{alSym("pc"), alSym("i64"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("lo")}, 3}},
					[]any{
						alSym("flags"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("hi")}, 3},
					},
					[]any{alSym("end"), alSym("i64"), []any{alSym("and"), alSym("flags"), 4095}},
					[]any{
						alSym("cost"),
						alSym("i64"),
						[]any{
							alSym("+"),
							1,
							[]any{
								alSym("select"),
								[]any{alSym("=="), []any{alSym("and"), alSym("flags"), 4096}, 0},
								alSym("n"),
								[]any{alSym("shl"), alSym("n"), 1},
							},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("pc"), alSym("end")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("w"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), alSym("p"), []any{alSym("shl"), alSym("pc"), 3}},
							},
							[]any{alSym("op"), alSym("i64"), []any{alSym("and"), alSym("w"), 31}},
							[]any{alSym("c0"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 48}, 255}},
							[]any{
								alSym("c"),
								alSym("i64"),
								[]any{alSym("+"), alSym("c0"), []any{alSym("select"), []any{alSym("=="), alSym("c0"), 0}, 1, 0}},
							},
						},
						[]any{alSym("set!"), alSym("cost"), []any{alSym("+"), alSym("cost"), 4}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("op"), 1},
							[]any{
								alSym("set!"),
								alSym("cost"),
								[]any{
									alSym("+"),
									alSym("cost"),
									[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 35}, 8191}, 2},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("op"), 12},
							[]any{
								alSym("set!"),
								alSym("cost"),
								[]any{
									alSym("+"),
									alSym("cost"),
									[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 35}, 8191}, 6},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("op"), 13},
							[]any{alSym("set!"), alSym("cost"), []any{alSym("+"), alSym("cost"), 64}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("op"), 14},
							[]any{alSym("set!"), alSym("cost"), []any{alSym("+"), alSym("cost"), 128}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("op"), 15},
							[]any{alSym("set!"), alSym("cost"), []any{alSym("+"), alSym("cost"), 24576}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("op"), 16},
							[]any{
								alSym("set!"),
								alSym("cost"),
								[]any{
									alSym("+"),
									alSym("cost"),
									[]any{alSym("select"), []any{alSym("=="), []any{alSym("shr"), alSym("w"), 56}, 0}, 16384, 24576},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("u>="), alSym("op"), 17}, []any{alSym("u<="), alSym("op"), 25}},
							[]any{
								alSym("set!"),
								alSym("cost"),
								[]any{
									alSym("+"),
									alSym("cost"),
									[]any{alSym("call"), "rt_w1d_ecc_p384_fuel", alSym("w"), alSym("op"), alSym("c")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("op"), 4},
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("op"), 5},
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("op"), 8},
										[]any{alSym("or"), []any{alSym("=="), alSym("op"), 9}, []any{alSym("=="), alSym("op"), 10}},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("cost"),
								[]any{
									alSym("+"),
									alSym("cost"),
									[]any{
										alSym("shl"),
										[]any{
											alSym("*"),
											alSym("c"),
											[]any{
												alSym("select"),
												[]any{alSym("=="), alSym("op"), 9},
												[]any{alSym("+"), 1, []any{alSym("shr"), alSym("w"), 56}},
												1,
											},
										},
										2,
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("pc"), []any{alSym("+"), alSym("pc"), 1}},
				},
				[]any{alSym("call-void"), "rt_w1d_sb_charge", alSym("cost")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i64_vec_ecc",
			[]any{
				[]any{alSym("st"), alSym("val")},
				[]any{alSym("code"), alSym("val")},
				[]any{alSym("lo"), alSym("val")},
				[]any{alSym("hi"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("call"), "rt_w1d_ecc_chk", alSym("st"), alSym("code"), alSym("lo"), alSym("hi")},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_fuel",
					alSym("code"),
					alSym("lo"),
					alSym("hi"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("st")}},
						3,
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("cnt"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("st")}},
							3,
						},
					},
					[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("cnt"), 3}}},
					[]any{alSym("pc"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("pc")},
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("st")}, 5}},
					alSym("totb"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("pc")},
					0,
					[]any{
						alSym("and"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("st")}, 5}},
							0,
						},
						-5,
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_exec",
					[]any{alSym("+"), alSym("pc"), 5},
					alSym("code"),
					alSym("lo"),
					alSym("hi"),
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("pc"), 5}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_i64_vec_ecc",
			[]any{
				[]any{alSym("st"), alSym("val")},
				[]any{alSym("code"), alSym("val")},
				[]any{alSym("lo"), alSym("val")},
				[]any{alSym("hi"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{
						alSym("!="),
						[]any{alSym("and"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("hi")}, 3}, 4096},
						0,
					},
					[]any{alSym("=="), []any{alSym("call"), "rt_w1d_i64v_inplace", alSym("st")}, 0},
				},
				[]any{
					alSym("tailcall"),
					"rt_b_i64_vec_ecc",
					alSym("st"),
					alSym("code"),
					alSym("lo"),
					alSym("hi"),
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("call"), "rt_w1d_ecc_chk", alSym("st"), alSym("code"), alSym("lo"), alSym("hi")},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("call-void"),
				"rt_w1d_ecc_exec",
				[]any{alSym("val->i64"), alSym("st")},
				alSym("code"),
				alSym("lo"),
				alSym("hi"),
			},
			[]any{alSym("ret"), alSym("st")},
		},
	}
}

// Complete modexp, P-384, and ECC VM dispatch/entry routine list merged into `xa-air-rt-w1d-routines`.
func xaAirRtW1dModexpRoutines() any {
	return xaAppendFast(
		xaAirRtW1dModexpMulRoutines(),
		xaAppendFast(
			xaAirRtW1dModexpArithRoutines(),
			xaAppendFast(
				xaAirRtW1dModexpIoRoutines(),
				xaAppendFast(
					xaAirRtW1dModexpPrepRoutines(),
					xaAppendFast(
						xaAirRtW1dModexpEntryRoutines(),
						xaAppendFast(
							xaAirRtW1dP384SwLo(),
							xaAppendFast(
								xaAirRtW1dP384SwHi(),
								xaAppendFast(
									xaAirRtW1dP384Codec(),
									xaAppendFast(
										xaAirRtW1dP384PtOps(),
										xaAppendFast(
											xaAirRtW1dP384MulpOps(),
											xaAppendFast(
												xaAirRtW1dEccDispatch(),
												xaAppendFast(xaAirRtW1dEccVmRun(), xaAirRtW1dEccVmEntry()),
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

