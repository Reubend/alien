// [Alien pure view (go) | 28 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }

// Part 17 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_map_put_root_split` .. `rt_w1d_map_put_root_ins` (2 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart17() any {
	return []any{[]any{alSym("routine"), "rt_w1d_map_put_root_split", []any{
		[]any{alSym("m"), alSym("val")},
		[]any{alSym("k"), alSym("val")},
		[]any{alSym("v"), alSym("val")},
		[]any{alSym("h"), alSym("i64")},
		[]any{alSym("sflag"), alSym("i64")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("slot_idx"), alSym("i64"), []any{alSym("and"), alSym("sflag"), 31}},
			[]any{alSym("fbip"), alSym("i64"), []any{alSym("and"), alSym("sflag"), 65536}},
			[]any{
				alSym("rw"),
				alSym("i64"),
				[]any{
					alSym("val->i64"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
						11,
					},
				},
			},
			[]any{
				alSym("el"),
				alSym("val"),
				[]any{
					alSym("loadx"),
					alSym("val"),
					[]any{alSym("i64->ptr"), alSym("rw")},
					alSym("slot_idx"),
					8,
					11,
				},
			},
			[]any{
				alSym("pkw"),
				alSym("i64"),
				[]any{
					alSym("val->i64"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("el")}},
						7,
					},
				},
			},
			[]any{alSym("ptg"), alSym("i64"), []any{alSym("and"), alSym("pkw"), 7}},
			[]any{alSym("h0"), alSym("i64"), 0},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ptg"), 2},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 6},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("u>"), alSym("plen"), 32},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("fbip"), 0},
						[]any{
							alSym("tailcall"),
							"rt_w1d_fbip_map_put_h",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("h"),
						},
						[]any{alSym("tailcall"), "rt_w1d_map_put_h", alSym("m"), alSym("k"), alSym("v"), alSym("h")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("seed"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
								0,
							},
						},
						[]any{
							alSym("sn"),
							alSym("i64"),
							[]any{alSym("*"), []any{alSym("xor"), alSym("seed"), alSym("plen")}, -1800455987208640293},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("plen"), 8},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("plen"), 16},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("a"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 14},
											alSym("seed"),
										},
									},
									[]any{
										alSym("b"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("plen"), 1, 6},
											alSym("sn"),
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("h0"),
									[]any{
										alSym("xor"),
										[]any{alSym("*"), alSym("a"), alSym("b")},
										[]any{alSym("umulh"), alSym("a"), alSym("b")},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("a0"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 14},
											alSym("seed"),
										},
									},
									[]any{
										alSym("b0"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 22},
											alSym("sn"),
										},
									},
									[]any{
										alSym("h1"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("*"), alSym("a0"), alSym("b0")},
											[]any{alSym("umulh"), alSym("a0"), alSym("b0")},
										},
									},
									[]any{
										alSym("a1"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{
												alSym("loadx"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("pkw")},
												alSym("plen"),
												1,
												-2,
											},
											alSym("h1"),
										},
									},
									[]any{
										alSym("b1"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("plen"), 1, 6},
											alSym("sn"),
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("h0"),
									[]any{
										alSym("xor"),
										[]any{alSym("*"), alSym("a1"), alSym("b1")},
										[]any{alSym("umulh"), alSym("a1"), alSym("b1")},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("plen"), 4},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("a"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pkw")}, 14},
											},
											alSym("seed"),
										},
									},
									[]any{
										alSym("b"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("loadx"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), alSym("pkw")},
													alSym("plen"),
													1,
													10,
												},
											},
											alSym("sn"),
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("h0"),
									[]any{
										alSym("xor"),
										[]any{alSym("*"), alSym("a"), alSym("b")},
										[]any{alSym("umulh"), alSym("a"), alSym("b")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("plen"), 0},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("w"),
											alSym("i64"),
											[]any{
												alSym("or"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, 14},
												},
												[]any{
													alSym("or"),
													[]any{
														alSym("shl"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, []any{alSym("shr"), alSym("plen"), 1}, 1, 14},
														},
														8,
													},
													[]any{
														alSym("shl"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("plen"), 1, 13},
														},
														16,
													},
												},
											},
										},
										[]any{alSym("a"), alSym("i64"), []any{alSym("xor"), alSym("w"), alSym("seed")}},
									},
									[]any{
										alSym("set!"),
										alSym("h0"),
										[]any{
											alSym("xor"),
											[]any{alSym("*"), alSym("a"), alSym("sn")},
											[]any{alSym("umulh"), alSym("a"), alSym("sn")},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("h0"),
									[]any{
										alSym("xor"),
										[]any{alSym("*"), alSym("seed"), alSym("sn")},
										[]any{alSym("umulh"), alSym("seed"), alSym("sn")},
									},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("ptg"), 3},
				[]any{
					alSym("set!"),
					alSym("h0"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 13},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("ptg"), 0}, []any{alSym("=="), alSym("ptg"), 7}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("seed"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
									0,
								},
							},
							[]any{alSym("x"), alSym("i64"), []any{alSym("xor"), alSym("pkw"), alSym("seed")}},
							[]any{
								alSym("y"),
								alSym("i64"),
								[]any{
									alSym("*"),
									[]any{alSym("xor"), alSym("x"), []any{alSym("shr"), alSym("x"), 30}},
									-4658895280553007687,
								},
							},
							[]any{
								alSym("z"),
								alSym("i64"),
								[]any{
									alSym("*"),
									[]any{alSym("xor"), alSym("y"), []any{alSym("shr"), alSym("y"), 27}},
									-7723592293110705685,
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("h0"),
							[]any{alSym("xor"), alSym("z"), []any{alSym("shr"), alSym("z"), 31}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("fbip"), 0},
						[]any{
							alSym("tailcall"),
							"rt_w1d_fbip_map_put_h",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("h"),
						},
						[]any{alSym("tailcall"), "rt_w1d_map_put_h", alSym("m"), alSym("k"), alSym("v"), alSym("h")},
					},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("i0"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("h0"), 5}, 31}},
				[]any{alSym("i1"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("h"), 5}, 31}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("i0"), alSym("i1")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("fbip"), 0},
					[]any{
						alSym("tailcall"),
						"rt_w1d_fbip_map_put_h",
						alSym("m"),
						alSym("k"),
						alSym("v"),
						alSym("h"),
					},
					[]any{alSym("tailcall"), "rt_w1d_map_put_h", alSym("m"), alSym("k"), alSym("v"), alSym("h")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("fbip"), 0},
				[]any{
					alSym("tailcall"),
					"rt_w1d_fbip_map_put_root_split_do",
					alSym("m"),
					alSym("k"),
					alSym("v"),
					alSym("slot_idx"),
					[]any{alSym("or"), alSym("i0"), []any{alSym("shl"), alSym("i1"), 8}},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_map_put_root_split_do",
					alSym("m"),
					alSym("k"),
					alSym("v"),
					alSym("slot_idx"),
					[]any{alSym("or"), alSym("i0"), []any{alSym("shl"), alSym("i1"), 8}},
				},
			},
		},
	}}, []any{alSym("routine"), "rt_w1d_map_put_root_ins", []any{
		[]any{alSym("m"), alSym("val")},
		[]any{alSym("k"), alSym("val")},
		[]any{alSym("v"), alSym("val")},
		[]any{alSym("slot_idx"), alSym("i64")},
		[]any{alSym("nbmap"), alSym("i64")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("rw"),
				alSym("i64"),
				[]any{
					alSym("val->i64"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
						11,
					},
				},
			},
			[]any{
				alSym("need"),
				alSym("i64"),
				[]any{
					alSym("+"),
					[]any{
						alSym("shr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
						8,
					},
					56,
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("u>"),
				[]any{alSym("+"), []any{alSym("hp-get")}, alSym("need")},
				[]any{alSym("hl-get")},
			},
			[]any{alSym("tailcall"), "rt_w1d_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
				[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
			},
			[]any{alSym("hp-set"), []any{alSym("+"), alSym("cur"), alSym("need")}},
			[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
			[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("k")},
			[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("v")},
			[]any{alSym("store"), alSym("i64"), alSym("pp"), 32, alSym("nbmap")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("hn_p"), alSym("i64"), []any{alSym("+"), alSym("cur"), 24}},
					[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hn_p")}},
					[]any{alSym("new_totb"), alSym("i64"), []any{alSym("-"), alSym("need"), 48}},
					[]any{alSym("pre_b"), alSym("i64"), []any{alSym("shl"), alSym("slot_idx"), 3}},
					[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("rw"), 5}}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("dp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("new_totb"), 8}, 232},
				},
				[]any{
					alSym("store"),
					alSym("val"),
					alSym("dp"),
					[]any{alSym("+"), 16, alSym("pre_b")},
					[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("np"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("hn_p"), alSym("new_totb")}},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("np"), 0, 6312},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("np"),
						8,
						[]any{
							alSym("+"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
								3,
							},
							1,
						},
					},
					[]any{
						alSym("store"),
						alSym("val"),
						alSym("np"),
						16,
						[]any{alSym("i64->val"), []any{alSym("+"), alSym("hn_p"), 5}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("pre_b"), 0},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("pre_b"), 32},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("cd"), alSym("ptr"), []any{alSym("ptr+"), alSym("dp"), 16}},
								[]any{alSym("cs"), alSym("ptr"), []any{alSym("ptr+"), alSym("sp"), 16}},
								[]any{alSym("rem"), alSym("i64"), alSym("pre_b")},
							},
							[]any{
								alSym("while"),
								[]any{alSym(">"), alSym("rem"), 32},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cd"),
									0,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 0},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cd"),
									16,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 16},
								},
								[]any{alSym("set!"), alSym("cd"), []any{alSym("ptr+"), alSym("cd"), 32}},
								[]any{alSym("set!"), alSym("cs"), []any{alSym("ptr+"), alSym("cs"), 32}},
								[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 32}},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("dp"),
								[]any{alSym("-"), alSym("pre_b"), 16},
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("sp"),
									[]any{alSym("-"), alSym("pre_b"), 16},
								},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("dp"),
								alSym("pre_b"),
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pre_b")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("pre_b"), 16},
							[]any{
								alSym("progn"),
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("dp"),
									16,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 16},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("dp"),
									alSym("pre_b"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pre_b")},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("dp"),
								16,
								[]any{alSym("load"), alSym("i64"), alSym("sp"), 16},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tail_b"),
							alSym("i64"),
							[]any{alSym("-"), []any{alSym("-"), alSym("new_totb"), 24}, alSym("pre_b")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("tail_b"), 0},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("tail_b"), 32},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("cd"),
										alSym("ptr"),
										[]any{alSym("ptr+"), alSym("dp"), []any{alSym("+"), 24, alSym("pre_b")}},
									},
									[]any{
										alSym("cs"),
										alSym("ptr"),
										[]any{alSym("ptr+"), alSym("sp"), []any{alSym("+"), 16, alSym("pre_b")}},
									},
									[]any{alSym("rem"), alSym("i64"), alSym("tail_b")},
								},
								[]any{
									alSym("while"),
									[]any{alSym(">"), alSym("rem"), 32},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("cd"),
										0,
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 0},
									},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("cd"),
										16,
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 16},
									},
									[]any{alSym("set!"), alSym("cd"), []any{alSym("ptr+"), alSym("cd"), 32}},
									[]any{alSym("set!"), alSym("cs"), []any{alSym("ptr+"), alSym("cs"), 32}},
									[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 32}},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("dp"),
									[]any{alSym("-"), alSym("new_totb"), 32},
									[]any{
										alSym("vload"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("sp"),
										[]any{alSym("-"), alSym("new_totb"), 40},
									},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("dp"),
									[]any{alSym("-"), alSym("new_totb"), 16},
									[]any{
										alSym("vload"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("sp"),
										[]any{alSym("-"), alSym("new_totb"), 24},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("tail_b"), 16},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("cd"),
											alSym("ptr"),
											[]any{alSym("ptr+"), alSym("dp"), []any{alSym("+"), 24, alSym("pre_b")}},
										},
										[]any{
											alSym("cs"),
											alSym("ptr"),
											[]any{alSym("ptr+"), alSym("sp"), []any{alSym("+"), 16, alSym("pre_b")}},
										},
									},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("cd"),
										0,
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 0},
									},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("cd"),
										[]any{alSym("-"), alSym("tail_b"), 16},
										[]any{
											alSym("vload"),
											[]any{alSym("vec"), alSym("i8"), 16},
											alSym("cs"),
											[]any{alSym("-"), alSym("tail_b"), 16},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("dp"),
									[]any{alSym("+"), 24, alSym("pre_b")},
									[]any{alSym("load"), alSym("i64"), alSym("sp"), []any{alSym("+"), 16, alSym("pre_b")}},
								},
							},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("i64->val"),
						[]any{alSym("+"), []any{alSym("+"), alSym("hn_p"), alSym("new_totb")}, 5},
					},
				},
			},
		},
	}}}
}

// Part 18 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_map_put_root_upd` .. `rt_w1d_map_put_lvl2_upd` (3 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart18() any {
	return []any{[]any{
		alSym("routine"),
		"rt_w1d_map_put_root_upd",
		[]any{
			[]any{alSym("m"), alSym("val")},
			[]any{alSym("k"), alSym("val")},
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("slot_idx"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("rw"),
					alSym("i64"),
					[]any{
						alSym("val->i64"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
							11,
						},
					},
				},
				[]any{
					alSym("totb"),
					alSym("i64"),
					[]any{
						alSym("shr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
						8,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("u>"),
					[]any{alSym("+"), []any{alSym("hp-get")}, []any{alSym("+"), alSym("totb"), 48}},
					[]any{alSym("hl-get")},
				},
				[]any{alSym("tailcall"), "rt_w1d_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{
						alSym("nxt"),
						alSym("i64"),
						[]any{alSym("+"), alSym("cur"), []any{alSym("+"), alSym("totb"), 48}},
					},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
				},
				[]any{alSym("hp-set"), alSym("nxt")},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
				[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("k")},
				[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("v")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("hn_p"), alSym("i64"), []any{alSym("+"), alSym("cur"), 24}},
						[]any{alSym("cd"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hn_p")}},
						[]any{
							alSym("cs"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{
									alSym("-"),
									[]any{
										alSym("val->i64"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
											11,
										},
									},
									5,
								},
							},
						},
						[]any{alSym("mp_new"), alSym("i64"), []any{alSym("+"), alSym("hn_p"), alSym("totb")}},
						[]any{alSym("np"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("mp_new")}},
					},
					[]any{alSym("store"), alSym("i64"), alSym("np"), 0, 6312},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("np"),
						8,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
							3,
						},
					},
					[]any{
						alSym("store"),
						alSym("val"),
						alSym("np"),
						16,
						[]any{alSym("i64->val"), []any{alSym("or"), alSym("hn_p"), 5}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("totb"), 64},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("end64"), alSym("i64"), []any{alSym("-"), alSym("mp_new"), 64}}},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{alSym("i64->ptr"), alSym("end64")},
								0,
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cs"),
									[]any{alSym("-"), alSym("totb"), 64},
								},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{alSym("i64->ptr"), alSym("end64")},
								16,
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cs"),
									[]any{alSym("-"), alSym("totb"), 48},
								},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{alSym("i64->ptr"), alSym("end64")},
								32,
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cs"),
									[]any{alSym("-"), alSym("totb"), 32},
								},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{alSym("i64->ptr"), alSym("end64")},
								48,
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cs"),
									[]any{alSym("-"), alSym("totb"), 16},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("u<"), []any{alSym("ptr->i64"), alSym("cd")}, alSym("end64")},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cd"),
									0,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 0},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cd"),
									16,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 16},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cd"),
									32,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 32},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cd"),
									48,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 48},
								},
								[]any{alSym("set!"), alSym("cd"), []any{alSym("ptr+"), alSym("cd"), 64}},
								[]any{alSym("set!"), alSym("cs"), []any{alSym("ptr+"), alSym("cs"), 64}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("totb"), 32},
							[]any{
								alSym("progn"),
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cd"),
									0,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 0},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cd"),
									16,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 16},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cd"),
									[]any{alSym("-"), alSym("totb"), 32},
									[]any{
										alSym("vload"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("cs"),
										[]any{alSym("-"), alSym("totb"), 32},
									},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cd"),
									[]any{alSym("-"), alSym("totb"), 16},
									[]any{
										alSym("vload"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("cs"),
										[]any{alSym("-"), alSym("totb"), 16},
									},
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cd"),
									0,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 0},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cd"),
									[]any{alSym("-"), alSym("totb"), 16},
									[]any{
										alSym("vload"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("cs"),
										[]any{alSym("-"), alSym("totb"), 16},
									},
								},
							},
						},
					},
					[]any{
						alSym("storex"),
						alSym("val"),
						[]any{alSym("i64->ptr"), alSym("hn_p")},
						alSym("slot_idx"),
						8,
						16,
						[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 1}},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("mp_new"), 5}}},
				},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_w1d_map_put_child_slow",
		[]any{
			[]any{alSym("m"), alSym("val")},
			[]any{alSym("k"), alSym("val")},
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("h"), alSym("i64")},
			[]any{alSym("r_slot"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("root"),
					alSym("val"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}},
						16,
					},
				},
				[]any{
					alSym("el"),
					alSym("val"),
					[]any{
						alSym("loadx"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("root")}, 5}},
						alSym("r_slot"),
						8,
						16,
					},
				},
			},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("nc"), alSym("val")}, []any{alSym("added"), alSym("i64")}},
				[]any{
					alSym("call"),
					"rt_w1d_hnode_put",
					alSym("el"),
					[]any{alSym("shr"), alSym("h"), 5},
					5,
					alSym("k"),
					alSym("v"),
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("val->i64"), alSym("nc")}, []any{alSym("val->i64"), alSym("el")}},
					[]any{alSym("ret"), alSym("m")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("root2"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}},
								16,
							},
						},
						[]any{
							alSym("nroot"),
							alSym("val"),
							[]any{alSym("call"), "rt_w1d_hnode_replace", alSym("root2"), alSym("r_slot"), alSym("nc")},
						},
						[]any{
							alSym("cnt"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}},
								8,
							},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_map_alloc",
						[]any{alSym("+"), alSym("cnt"), alSym("added")},
						alSym("nroot"),
					},
				},
			},
		},
	}, []any{alSym("routine"), "rt_w1d_map_put_lvl2_upd", []any{
		[]any{alSym("m"), alSym("val")},
		[]any{alSym("k"), alSym("val")},
		[]any{alSym("v"), alSym("val")},
		[]any{alSym("slots"), alSym("i64")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("rw"),
				alSym("i64"),
				[]any{
					alSym("val->i64"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
						11,
					},
				},
			},
			[]any{
				alSym("cw"),
				alSym("i64"),
				[]any{
					alSym("val->i64"),
					[]any{
						alSym("loadx"),
						alSym("val"),
						[]any{alSym("i64->ptr"), alSym("rw")},
						[]any{alSym("and"), alSym("slots"), 255},
						8,
						11,
					},
				},
			},
			[]any{
				alSym("need"),
				alSym("i64"),
				[]any{
					alSym("+"),
					[]any{
						alSym("+"),
						[]any{
							alSym("shr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
							8,
						},
						[]any{
							alSym("shr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, -5},
							8,
						},
					},
					48,
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("u>"),
				[]any{alSym("+"), []any{alSym("hp-get")}, alSym("need")},
				[]any{alSym("hl-get")},
			},
			[]any{alSym("tailcall"), "rt_w1d_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
				[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
			},
			[]any{alSym("hp-set"), []any{alSym("+"), alSym("cur"), alSym("need")}},
			[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
			[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("k")},
			[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("v")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ch_p"), alSym("i64"), []any{alSym("+"), alSym("cur"), 24}},
					[]any{
						alSym("c_src"),
						alSym("i64"),
						[]any{
							alSym("-"),
							[]any{
								alSym("val->i64"),
								[]any{
									alSym("loadx"),
									alSym("val"),
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("val->i64"),
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
												11,
											},
										},
									},
									[]any{alSym("and"), alSym("slots"), 255},
									8,
									11,
								},
							},
							5,
						},
					},
					[]any{
						alSym("c_totb"),
						alSym("i64"),
						[]any{
							alSym("shr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c_src")}, 0},
							8,
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("cd"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ch_p")}},
						[]any{alSym("cs"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("c_src")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("c_totb"), 32},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("rem"), alSym("i64"), alSym("c_totb")}},
							[]any{
								alSym("while"),
								[]any{alSym(">"), alSym("rem"), 32},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cd"),
									0,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 0},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cd"),
									16,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 16},
								},
								[]any{alSym("set!"), alSym("cd"), []any{alSym("ptr+"), alSym("cd"), 32}},
								[]any{alSym("set!"), alSym("cs"), []any{alSym("ptr+"), alSym("cs"), 32}},
								[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 32}},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{alSym("i64->ptr"), alSym("ch_p")},
								[]any{alSym("-"), alSym("c_totb"), 32},
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("i64->ptr"), alSym("c_src")},
									[]any{alSym("-"), alSym("c_totb"), 32},
								},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{alSym("i64->ptr"), alSym("ch_p")},
								[]any{alSym("-"), alSym("c_totb"), 16},
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("i64->ptr"), alSym("c_src")},
									[]any{alSym("-"), alSym("c_totb"), 16},
								},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("cd"),
								0,
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 0},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("cd"),
								[]any{alSym("-"), alSym("c_totb"), 16},
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cs"),
									[]any{alSym("-"), alSym("c_totb"), 16},
								},
							},
						},
					},
				},
				[]any{
					alSym("storex"),
					alSym("val"),
					[]any{alSym("i64->ptr"), alSym("ch_p")},
					[]any{alSym("shr"), alSym("slots"), 8},
					8,
					16,
					[]any{alSym("i64->val"), []any{alSym("-"), alSym("ch_p"), 23}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("rt_p"), alSym("i64"), []any{alSym("+"), alSym("ch_p"), alSym("c_totb")}},
						[]any{
							alSym("r_src"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{
									alSym("val->i64"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
										11,
									},
								},
								5,
							},
						},
						[]any{
							alSym("r_totb"),
							alSym("i64"),
							[]any{
								alSym("shr"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r_src")}, 0},
								8,
							},
						},
						[]any{alSym("mp_new"), alSym("i64"), []any{alSym("+"), alSym("rt_p"), alSym("r_totb")}},
						[]any{alSym("np"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("mp_new")}},
					},
					[]any{alSym("store"), alSym("i64"), alSym("np"), 0, 6312},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("np"),
						8,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
							3,
						},
					},
					[]any{
						alSym("store"),
						alSym("val"),
						alSym("np"),
						16,
						[]any{alSym("i64->val"), []any{alSym("+"), alSym("rt_p"), 5}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("rd"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("rt_p")}},
							[]any{alSym("rs"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("r_src")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("r_totb"), 32},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("end32"), alSym("i64"), []any{alSym("-"), alSym("mp_new"), 32}}},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("i64->ptr"), alSym("end32")},
									0,
									[]any{
										alSym("vload"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("rs"),
										[]any{alSym("-"), alSym("r_totb"), 32},
									},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("i64->ptr"), alSym("end32")},
									16,
									[]any{
										alSym("vload"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("rs"),
										[]any{alSym("-"), alSym("r_totb"), 16},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("u<"), []any{alSym("ptr->i64"), alSym("rd")}, alSym("end32")},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("rd"),
										0,
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("rs"), 0},
									},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("rd"),
										16,
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("rs"), 16},
									},
									[]any{alSym("set!"), alSym("rd"), []any{alSym("ptr+"), alSym("rd"), 32}},
									[]any{alSym("set!"), alSym("rs"), []any{alSym("ptr+"), alSym("rs"), 32}},
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("rd"),
									0,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("rs"), 0},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("rd"),
									[]any{alSym("-"), alSym("r_totb"), 16},
									[]any{
										alSym("vload"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("rs"),
										[]any{alSym("-"), alSym("r_totb"), 16},
									},
								},
							},
						},
					},
					[]any{
						alSym("storex"),
						alSym("val"),
						[]any{alSym("i64->ptr"), alSym("rt_p")},
						[]any{alSym("and"), alSym("slots"), 255},
						8,
						16,
						[]any{alSym("i64->val"), []any{alSym("+"), alSym("ch_p"), 5}},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("mp_new"), 5}}},
				},
			},
		},
	}}}
}

// Part 19 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_map_put_lvl2_ins`, verbatim in template order.
// local
func xaAirRtW1dHamtPart19() any {
	return []any{[]any{alSym("routine"), "rt_w1d_map_put_lvl2_ins", []any{
		[]any{alSym("m"), alSym("val")},
		[]any{alSym("k"), alSym("val")},
		[]any{alSym("v"), alSym("val")},
		[]any{alSym("slots"), alSym("i64")},
		[]any{alSym("nbmap"), alSym("i64")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("attrs"), alSym("noguard")}, []any{alSym("let*"), []any{
		[]any{
			alSym("rw"),
			alSym("i64"),
			[]any{
				alSym("val->i64"),
				[]any{
					alSym("load"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
					11,
				},
			},
		},
		[]any{
			alSym("cw"),
			alSym("i64"),
			[]any{
				alSym("val->i64"),
				[]any{
					alSym("loadx"),
					alSym("val"),
					[]any{alSym("i64->ptr"), alSym("rw")},
					[]any{alSym("and"), alSym("slots"), 255},
					8,
					11,
				},
			},
		},
		[]any{
			alSym("need"),
			alSym("i64"),
			[]any{
				alSym("+"),
				[]any{
					alSym("+"),
					[]any{
						alSym("shr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
						8,
					},
					[]any{
						alSym("shr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, -5},
						8,
					},
				},
				56,
			},
		},
	}, []any{
		alSym("if"),
		[]any{
			alSym("u>"),
			[]any{alSym("+"), []any{alSym("hp-get")}, alSym("need")},
			[]any{alSym("hl-get")},
		},
		[]any{alSym("tailcall"), "rt_w1d_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
	}, []any{alSym("let*"), []any{
		[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
		[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
	}, []any{alSym("hp-set"), []any{alSym("+"), alSym("cur"), alSym("need")}}, []any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152}, []any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("k")}, []any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("v")}, []any{alSym("store"), alSym("i64"), alSym("pp"), 32, alSym("nbmap")}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("ch_p"), alSym("i64"), []any{alSym("+"), alSym("cur"), 24}},
			[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ch_p")}},
			[]any{
				alSym("c_src"),
				alSym("i64"),
				[]any{
					alSym("-"),
					[]any{
						alSym("val->i64"),
						[]any{
							alSym("loadx"),
							alSym("val"),
							[]any{
								alSym("i64->ptr"),
								[]any{
									alSym("val->i64"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
										11,
									},
								},
							},
							[]any{alSym("and"), alSym("slots"), 255},
							8,
							11,
						},
					},
					5,
				},
			},
			[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("c_src")}},
			[]any{
				alSym("c_old"),
				alSym("i64"),
				[]any{alSym("shr"), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, 8},
			},
			[]any{
				alSym("pre_b"),
				alSym("i64"),
				[]any{alSym("shl"), []any{alSym("shr"), alSym("slots"), 8}, 3},
			},
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			alSym("dp"),
			0,
			[]any{alSym("or"), []any{alSym("shl"), []any{alSym("+"), alSym("c_old"), 8}, 8}, 232},
		},
		[]any{
			alSym("store"),
			alSym("val"),
			alSym("dp"),
			[]any{alSym("+"), 16, alSym("pre_b")},
			[]any{alSym("i64->val"), []any{alSym("-"), alSym("ch_p"), 23}},
		},
		[]any{
			alSym("if"),
			[]any{alSym(">"), alSym("pre_b"), 0},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("pre_b"), 32},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("cd"), alSym("ptr"), []any{alSym("ptr+"), alSym("dp"), 16}},
						[]any{alSym("cs"), alSym("ptr"), []any{alSym("ptr+"), alSym("sp"), 16}},
						[]any{alSym("rem"), alSym("i64"), alSym("pre_b")},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("rem"), 32},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("cd"),
							0,
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 0},
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("cd"),
							16,
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 16},
						},
						[]any{alSym("set!"), alSym("cd"), []any{alSym("ptr+"), alSym("cd"), 32}},
						[]any{alSym("set!"), alSym("cs"), []any{alSym("ptr+"), alSym("cs"), 32}},
						[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 32}},
					},
					[]any{
						alSym("vstore"),
						[]any{alSym("vec"), alSym("i8"), 16},
						alSym("dp"),
						[]any{alSym("-"), alSym("pre_b"), 16},
						[]any{
							alSym("vload"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("sp"),
							[]any{alSym("-"), alSym("pre_b"), 16},
						},
					},
					[]any{
						alSym("vstore"),
						[]any{alSym("vec"), alSym("i8"), 16},
						alSym("dp"),
						alSym("pre_b"),
						[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pre_b")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("pre_b"), 16},
					[]any{
						alSym("progn"),
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("dp"),
							16,
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 16},
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("dp"),
							alSym("pre_b"),
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pre_b")},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("dp"),
						16,
						[]any{alSym("load"), alSym("i64"), alSym("sp"), 16},
					},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("tail_b"),
					alSym("i64"),
					[]any{alSym("-"), []any{alSym("-"), alSym("c_old"), 16}, alSym("pre_b")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("tail_b"), 0},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("tail_b"), 32},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cd"),
								alSym("ptr"),
								[]any{alSym("ptr+"), alSym("dp"), []any{alSym("+"), 24, alSym("pre_b")}},
							},
							[]any{
								alSym("cs"),
								alSym("ptr"),
								[]any{alSym("ptr+"), alSym("sp"), []any{alSym("+"), 16, alSym("pre_b")}},
							},
							[]any{alSym("rem"), alSym("i64"), alSym("tail_b")},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("rem"), 32},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("cd"),
								0,
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 0},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("cd"),
								16,
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 16},
							},
							[]any{alSym("set!"), alSym("cd"), []any{alSym("ptr+"), alSym("cd"), 32}},
							[]any{alSym("set!"), alSym("cs"), []any{alSym("ptr+"), alSym("cs"), 32}},
							[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 32}},
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("dp"),
							[]any{alSym("-"), alSym("c_old"), 24},
							[]any{
								alSym("vload"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("sp"),
								[]any{alSym("-"), alSym("c_old"), 32},
							},
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("dp"),
							[]any{alSym("-"), alSym("c_old"), 8},
							[]any{
								alSym("vload"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("sp"),
								[]any{alSym("-"), alSym("c_old"), 16},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("tail_b"), 16},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("cd"),
									alSym("ptr"),
									[]any{alSym("ptr+"), alSym("dp"), []any{alSym("+"), 24, alSym("pre_b")}},
								},
								[]any{
									alSym("cs"),
									alSym("ptr"),
									[]any{alSym("ptr+"), alSym("sp"), []any{alSym("+"), 16, alSym("pre_b")}},
								},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("cd"),
								0,
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 0},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("cd"),
								[]any{alSym("-"), alSym("tail_b"), 16},
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("cs"),
									[]any{alSym("-"), alSym("tail_b"), 16},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("dp"),
							[]any{alSym("+"), 24, alSym("pre_b")},
							[]any{alSym("load"), alSym("i64"), alSym("sp"), []any{alSym("+"), 16, alSym("pre_b")}},
						},
					},
				},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("rt_p"),
					alSym("i64"),
					[]any{alSym("+"), alSym("ch_p"), []any{alSym("+"), alSym("c_old"), 8}},
				},
				[]any{
					alSym("r_src"),
					alSym("i64"),
					[]any{
						alSym("-"),
						[]any{
							alSym("val->i64"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
								11,
							},
						},
						5,
					},
				},
				[]any{
					alSym("r_totb"),
					alSym("i64"),
					[]any{
						alSym("shr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r_src")}, 0},
						8,
					},
				},
				[]any{alSym("mp_new"), alSym("i64"), []any{alSym("+"), alSym("rt_p"), alSym("r_totb")}},
				[]any{alSym("np"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("mp_new")}},
			},
			[]any{alSym("store"), alSym("i64"), alSym("np"), 0, 6312},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("np"),
				8,
				[]any{
					alSym("+"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
						3,
					},
					1,
				},
			},
			[]any{
				alSym("store"),
				alSym("val"),
				alSym("np"),
				16,
				[]any{alSym("i64->val"), []any{alSym("+"), alSym("rt_p"), 5}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("rd"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("rt_p")}},
					[]any{alSym("rs"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("r_src")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("r_totb"), 32},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("end32"), alSym("i64"), []any{alSym("-"), alSym("mp_new"), 32}}},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							[]any{alSym("i64->ptr"), alSym("end32")},
							0,
							[]any{
								alSym("vload"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("rs"),
								[]any{alSym("-"), alSym("r_totb"), 32},
							},
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							[]any{alSym("i64->ptr"), alSym("end32")},
							16,
							[]any{
								alSym("vload"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("rs"),
								[]any{alSym("-"), alSym("r_totb"), 16},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u<"), []any{alSym("ptr->i64"), alSym("rd")}, alSym("end32")},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("rd"),
								0,
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("rs"), 0},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("rd"),
								16,
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("rs"), 16},
							},
							[]any{alSym("set!"), alSym("rd"), []any{alSym("ptr+"), alSym("rd"), 32}},
							[]any{alSym("set!"), alSym("rs"), []any{alSym("ptr+"), alSym("rs"), 32}},
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("rd"),
							0,
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("rs"), 0},
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("rd"),
							[]any{alSym("-"), alSym("r_totb"), 16},
							[]any{
								alSym("vload"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("rs"),
								[]any{alSym("-"), alSym("r_totb"), 16},
							},
						},
					},
				},
			},
			[]any{
				alSym("storex"),
				alSym("val"),
				[]any{alSym("i64->ptr"), alSym("rt_p")},
				[]any{alSym("and"), alSym("slots"), 255},
				8,
				16,
				[]any{alSym("i64->val"), []any{alSym("+"), alSym("ch_p"), 5}},
			},
			[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("mp_new"), 5}}},
		},
	}}}}}
}

// Part 20 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_map_put_lvl2_split_do` .. `rt_w1d_map_put_lvl2_split` (2 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart20() any {
	return []any{[]any{alSym("routine"), "rt_w1d_map_put_lvl2_split_do", []any{
		[]any{alSym("m"), alSym("val")},
		[]any{alSym("k"), alSym("val")},
		[]any{alSym("v"), alSym("val")},
		[]any{alSym("slots"), alSym("i64")},
		[]any{alSym("i01"), alSym("i64")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("attrs"), alSym("noguard")}, []any{alSym("let*"), []any{
		[]any{
			alSym("rw"),
			alSym("i64"),
			[]any{
				alSym("val->i64"),
				[]any{
					alSym("load"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
					11,
				},
			},
		},
		[]any{
			alSym("cw"),
			alSym("i64"),
			[]any{
				alSym("val->i64"),
				[]any{
					alSym("loadx"),
					alSym("val"),
					[]any{alSym("i64->ptr"), alSym("rw")},
					[]any{alSym("and"), alSym("slots"), 255},
					8,
					11,
				},
			},
		},
		[]any{
			alSym("need"),
			alSym("i64"),
			[]any{
				alSym("+"),
				[]any{
					alSym("+"),
					[]any{
						alSym("shr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
						8,
					},
					[]any{
						alSym("shr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, -5},
						8,
					},
				},
				80,
			},
		},
	}, []any{
		alSym("if"),
		[]any{
			alSym("u>"),
			[]any{alSym("+"), []any{alSym("hp-get")}, alSym("need")},
			[]any{alSym("hl-get")},
		},
		[]any{alSym("tailcall"), "rt_w1d_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
	}, []any{alSym("let*"), []any{
		[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
		[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
	}, []any{alSym("hp-set"), []any{alSym("+"), alSym("cur"), alSym("need")}}, []any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152}, []any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("k")}, []any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("v")}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("i0"), alSym("i64"), []any{alSym("and"), alSym("i01"), 31}},
			[]any{alSym("i1"), alSym("i64"), []any{alSym("shr"), alSym("i01"), 8}},
			[]any{
				alSym("bt"),
				alSym("ptr"),
				[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
			},
			[]any{
				alSym("cbm"),
				alSym("i64"),
				[]any{
					alSym("or"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{alSym("loadx"), alSym("i32"), alSym("bt"), alSym("i0"), 4, 0},
					},
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{alSym("loadx"), alSym("i32"), alSym("bt"), alSym("i1"), 4, 0},
					},
				},
			},
			[]any{
				alSym("r_src"),
				alSym("i64"),
				[]any{
					alSym("-"),
					[]any{
						alSym("val->i64"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
							11,
						},
					},
					5,
				},
			},
			[]any{
				alSym("c_src"),
				alSym("i64"),
				[]any{
					alSym("-"),
					[]any{
						alSym("val->i64"),
						[]any{
							alSym("loadx"),
							alSym("val"),
							[]any{alSym("i64->ptr"), alSym("r_src")},
							[]any{alSym("and"), alSym("slots"), 255},
							8,
							16,
						},
					},
					5,
				},
			},
			[]any{
				alSym("old_cel"),
				alSym("val"),
				[]any{
					alSym("loadx"),
					alSym("val"),
					[]any{alSym("i64->ptr"), alSym("c_src")},
					[]any{alSym("shr"), alSym("slots"), 8},
					8,
					16,
				},
			},
			[]any{
				alSym("new_pr"),
				alSym("val"),
				[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 1}},
			},
		},
		[]any{alSym("store"), alSym("i64"), alSym("pp"), 24, 8424},
		[]any{alSym("store"), alSym("i64"), alSym("pp"), 32, alSym("cbm")},
		[]any{
			alSym("if"),
			[]any{alSym("<"), alSym("i0"), alSym("i1")},
			[]any{
				alSym("progn"),
				[]any{alSym("store"), alSym("val"), alSym("pp"), 40, alSym("old_cel")},
				[]any{alSym("store"), alSym("val"), alSym("pp"), 48, alSym("new_pr")},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("store"), alSym("val"), alSym("pp"), 40, alSym("new_pr")},
				[]any{alSym("store"), alSym("val"), alSym("pp"), 48, alSym("old_cel")},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("ch_p"), alSym("i64"), []any{alSym("+"), alSym("cur"), 56}},
				[]any{
					alSym("c_totb"),
					alSym("i64"),
					[]any{
						alSym("shr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c_src")}, 0},
						8,
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cd"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ch_p")}},
					[]any{alSym("cs"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("c_src")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("c_totb"), 32},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("end32"),
								alSym("i64"),
								[]any{alSym("+"), alSym("ch_p"), []any{alSym("-"), alSym("c_totb"), 32}},
							},
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							[]any{alSym("i64->ptr"), alSym("end32")},
							0,
							[]any{
								alSym("vload"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("cs"),
								[]any{alSym("-"), alSym("c_totb"), 32},
							},
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							[]any{alSym("i64->ptr"), alSym("end32")},
							16,
							[]any{
								alSym("vload"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("cs"),
								[]any{alSym("-"), alSym("c_totb"), 16},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u<"), []any{alSym("ptr->i64"), alSym("cd")}, alSym("end32")},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("cd"),
								0,
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 0},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("cd"),
								16,
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 16},
							},
							[]any{alSym("set!"), alSym("cd"), []any{alSym("ptr+"), alSym("cd"), 32}},
							[]any{alSym("set!"), alSym("cs"), []any{alSym("ptr+"), alSym("cs"), 32}},
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("cd"),
							0,
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cs"), 0},
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("cd"),
							[]any{alSym("-"), alSym("c_totb"), 16},
							[]any{
								alSym("vload"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("cs"),
								[]any{alSym("-"), alSym("c_totb"), 16},
							},
						},
					},
				},
			},
			[]any{
				alSym("storex"),
				alSym("val"),
				[]any{alSym("i64->ptr"), alSym("ch_p")},
				[]any{alSym("shr"), alSym("slots"), 8},
				8,
				16,
				[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 29}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("rt_p"), alSym("i64"), []any{alSym("+"), alSym("ch_p"), alSym("c_totb")}},
					[]any{
						alSym("r_totb"),
						alSym("i64"),
						[]any{
							alSym("shr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r_src")}, 0},
							8,
						},
					},
					[]any{alSym("mp_new"), alSym("i64"), []any{alSym("+"), alSym("rt_p"), alSym("r_totb")}},
					[]any{alSym("np"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("mp_new")}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("np"), 0, 6312},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("np"),
					8,
					[]any{
						alSym("+"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
							3,
						},
						1,
					},
				},
				[]any{
					alSym("store"),
					alSym("val"),
					alSym("np"),
					16,
					[]any{alSym("i64->val"), []any{alSym("+"), alSym("rt_p"), 5}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("rd"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("rt_p")}},
						[]any{alSym("rs"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("r_src")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("r_totb"), 32},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("end32"), alSym("i64"), []any{alSym("-"), alSym("mp_new"), 32}}},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{alSym("i64->ptr"), alSym("end32")},
								0,
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("rs"),
									[]any{alSym("-"), alSym("r_totb"), 32},
								},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{alSym("i64->ptr"), alSym("end32")},
								16,
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("rs"),
									[]any{alSym("-"), alSym("r_totb"), 16},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("u<"), []any{alSym("ptr->i64"), alSym("rd")}, alSym("end32")},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("rd"),
									0,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("rs"), 0},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("rd"),
									16,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("rs"), 16},
								},
								[]any{alSym("set!"), alSym("rd"), []any{alSym("ptr+"), alSym("rd"), 32}},
								[]any{alSym("set!"), alSym("rs"), []any{alSym("ptr+"), alSym("rs"), 32}},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("rd"),
								0,
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("rs"), 0},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("rd"),
								[]any{alSym("-"), alSym("r_totb"), 16},
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("rs"),
									[]any{alSym("-"), alSym("r_totb"), 16},
								},
							},
						},
					},
				},
				[]any{
					alSym("storex"),
					alSym("val"),
					[]any{alSym("i64->ptr"), alSym("rt_p")},
					[]any{alSym("and"), alSym("slots"), 255},
					8,
					16,
					[]any{alSym("i64->val"), []any{alSym("+"), alSym("ch_p"), 5}},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("mp_new"), 5}}},
			},
		},
	}}}}, []any{alSym("routine"), "rt_w1d_map_put_lvl2_split", []any{
		[]any{alSym("m"), alSym("val")},
		[]any{alSym("k"), alSym("val")},
		[]any{alSym("v"), alSym("val")},
		[]any{alSym("h"), alSym("i64")},
		[]any{alSym("sflag"), alSym("i64")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("r_slot"), alSym("i64"), []any{alSym("and"), alSym("sflag"), 255}},
			[]any{
				alSym("c_slot"),
				alSym("i64"),
				[]any{alSym("and"), []any{alSym("shr"), alSym("sflag"), 8}, 255},
			},
			[]any{alSym("fbip"), alSym("i64"), []any{alSym("and"), alSym("sflag"), 65536}},
			[]any{
				alSym("rw"),
				alSym("i64"),
				[]any{
					alSym("val->i64"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
						11,
					},
				},
			},
			[]any{
				alSym("cw"),
				alSym("i64"),
				[]any{
					alSym("val->i64"),
					[]any{
						alSym("loadx"),
						alSym("val"),
						[]any{alSym("i64->ptr"), alSym("rw")},
						alSym("r_slot"),
						8,
						11,
					},
				},
			},
			[]any{
				alSym("cel"),
				alSym("val"),
				[]any{
					alSym("loadx"),
					alSym("val"),
					[]any{alSym("i64->ptr"), alSym("cw")},
					alSym("c_slot"),
					8,
					11,
				},
			},
			[]any{
				alSym("pkw"),
				alSym("i64"),
				[]any{
					alSym("val->i64"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("cel")}},
						7,
					},
				},
			},
			[]any{alSym("ptg"), alSym("i64"), []any{alSym("and"), alSym("pkw"), 7}},
			[]any{alSym("h0"), alSym("i64"), 0},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ptg"), 2},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 6},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("u>"), alSym("plen"), 32},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("fbip"), 0},
						[]any{
							alSym("tailcall"),
							"rt_w1d_fbip_map_put_h",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("h"),
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_map_put_child_slow",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("h"),
							alSym("r_slot"),
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("seed"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
								0,
							},
						},
						[]any{
							alSym("sn"),
							alSym("i64"),
							[]any{alSym("*"), []any{alSym("xor"), alSym("seed"), alSym("plen")}, -1800455987208640293},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("plen"), 8},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("plen"), 16},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("a"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 14},
											alSym("seed"),
										},
									},
									[]any{
										alSym("b"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("plen"), 1, 6},
											alSym("sn"),
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("h0"),
									[]any{
										alSym("xor"),
										[]any{alSym("*"), alSym("a"), alSym("b")},
										[]any{alSym("umulh"), alSym("a"), alSym("b")},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("a0"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 14},
											alSym("seed"),
										},
									},
									[]any{
										alSym("b0"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 22},
											alSym("sn"),
										},
									},
									[]any{
										alSym("h1"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("*"), alSym("a0"), alSym("b0")},
											[]any{alSym("umulh"), alSym("a0"), alSym("b0")},
										},
									},
									[]any{
										alSym("a1"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{
												alSym("loadx"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("pkw")},
												alSym("plen"),
												1,
												-2,
											},
											alSym("h1"),
										},
									},
									[]any{
										alSym("b1"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("plen"), 1, 6},
											alSym("sn"),
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("h0"),
									[]any{
										alSym("xor"),
										[]any{alSym("*"), alSym("a1"), alSym("b1")},
										[]any{alSym("umulh"), alSym("a1"), alSym("b1")},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("plen"), 4},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("a"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pkw")}, 14},
											},
											alSym("seed"),
										},
									},
									[]any{
										alSym("b"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("loadx"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), alSym("pkw")},
													alSym("plen"),
													1,
													10,
												},
											},
											alSym("sn"),
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("h0"),
									[]any{
										alSym("xor"),
										[]any{alSym("*"), alSym("a"), alSym("b")},
										[]any{alSym("umulh"), alSym("a"), alSym("b")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("plen"), 0},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("w"),
											alSym("i64"),
											[]any{
												alSym("or"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, 14},
												},
												[]any{
													alSym("or"),
													[]any{
														alSym("shl"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, []any{alSym("shr"), alSym("plen"), 1}, 1, 14},
														},
														8,
													},
													[]any{
														alSym("shl"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("plen"), 1, 13},
														},
														16,
													},
												},
											},
										},
										[]any{alSym("a"), alSym("i64"), []any{alSym("xor"), alSym("w"), alSym("seed")}},
									},
									[]any{
										alSym("set!"),
										alSym("h0"),
										[]any{
											alSym("xor"),
											[]any{alSym("*"), alSym("a"), alSym("sn")},
											[]any{alSym("umulh"), alSym("a"), alSym("sn")},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("h0"),
									[]any{
										alSym("xor"),
										[]any{alSym("*"), alSym("seed"), alSym("sn")},
										[]any{alSym("umulh"), alSym("seed"), alSym("sn")},
									},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("ptg"), 3},
				[]any{
					alSym("set!"),
					alSym("h0"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 13},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("ptg"), 0}, []any{alSym("=="), alSym("ptg"), 7}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("seed"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
									0,
								},
							},
							[]any{alSym("x"), alSym("i64"), []any{alSym("xor"), alSym("pkw"), alSym("seed")}},
							[]any{
								alSym("y"),
								alSym("i64"),
								[]any{
									alSym("*"),
									[]any{alSym("xor"), alSym("x"), []any{alSym("shr"), alSym("x"), 30}},
									-4658895280553007687,
								},
							},
							[]any{
								alSym("z"),
								alSym("i64"),
								[]any{
									alSym("*"),
									[]any{alSym("xor"), alSym("y"), []any{alSym("shr"), alSym("y"), 27}},
									-7723592293110705685,
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("h0"),
							[]any{alSym("xor"), alSym("z"), []any{alSym("shr"), alSym("z"), 31}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("fbip"), 0},
						[]any{
							alSym("tailcall"),
							"rt_w1d_fbip_map_put_h",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("h"),
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_map_put_child_slow",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("h"),
							alSym("r_slot"),
						},
					},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("i0"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("h0"), 10}, 31}},
				[]any{alSym("i1"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("h"), 10}, 31}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("i0"), alSym("i1")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("fbip"), 0},
					[]any{
						alSym("tailcall"),
						"rt_w1d_fbip_map_put_h",
						alSym("m"),
						alSym("k"),
						alSym("v"),
						alSym("h"),
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_map_put_child_slow",
						alSym("m"),
						alSym("k"),
						alSym("v"),
						alSym("h"),
						alSym("r_slot"),
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("fbip"), 0},
				[]any{
					alSym("tailcall"),
					"rt_w1d_fbip_map_put_lvl2_split_do",
					alSym("m"),
					alSym("k"),
					alSym("v"),
					[]any{alSym("and"), alSym("sflag"), 65535},
					[]any{alSym("or"), alSym("i0"), []any{alSym("shl"), alSym("i1"), 8}},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_map_put_lvl2_split_do",
					alSym("m"),
					alSym("k"),
					alSym("v"),
					[]any{alSym("and"), alSym("sflag"), 65535},
					[]any{alSym("or"), alSym("i0"), []any{alSym("shl"), alSym("i1"), 8}},
				},
			},
		},
	}}}
}

// Part 21 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_map_put_lvl2` .. `rt_w1d_map_put_str_lvl2` (6 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart21() any {
	return []any{[]any{
		alSym("routine"),
		"rt_w1d_map_put_lvl2",
		[]any{
			[]any{alSym("m"), alSym("val")},
			[]any{alSym("k"), alSym("val")},
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("h"), alSym("i64")},
			[]any{alSym("r_slot"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("root"),
					alSym("val"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
						11,
					},
				},
				[]any{
					alSym("el"),
					alSym("val"),
					[]any{
						alSym("loadx"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("root")}},
						alSym("r_slot"),
						8,
						11,
					},
				},
				[]any{
					alSym("cp"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el")}, 5}},
				},
				[]any{alSym("bm"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
				[]any{
					alSym("bit"),
					alSym("i64"),
					[]any{alSym("shl"), 1, []any{alSym("and"), []any{alSym("shr"), alSym("h"), 5}, 31}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("c_slot"),
							alSym("i64"),
							[]any{alSym("popcnt"), []any{alSym("and"), alSym("bm"), []any{alSym("-"), alSym("bit"), 1}}},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_map_put_lvl2_ins",
						alSym("m"),
						alSym("k"),
						alSym("v"),
						[]any{alSym("or"), alSym("r_slot"), []any{alSym("shl"), alSym("c_slot"), 8}},
						[]any{alSym("or"), alSym("bm"), alSym("bit")},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("c_slot"),
						alSym("i64"),
						[]any{alSym("popcnt"), []any{alSym("and"), alSym("bm"), []any{alSym("-"), alSym("bit"), 1}}},
					},
					[]any{
						alSym("cel"),
						alSym("val"),
						[]any{alSym("loadx"), alSym("val"), alSym("cp"), alSym("c_slot"), 8, 16},
					},
					[]any{alSym("cew"), alSym("i64"), []any{alSym("val->i64"), alSym("cel")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("cew"), 4}, 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cew")}, 7},
							},
							[]any{alSym("val->i64"), alSym("k")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("val->i64"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cew")}, 15},
								},
								[]any{alSym("val->i64"), alSym("v")},
							},
							[]any{alSym("ret"), alSym("m")},
							[]any{
								alSym("tailcall"),
								"rt_w1d_map_put_lvl2_upd",
								alSym("m"),
								alSym("k"),
								alSym("v"),
								[]any{alSym("or"), alSym("r_slot"), []any{alSym("shl"), alSym("c_slot"), 8}},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_map_put_lvl2_split",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("h"),
							[]any{alSym("or"), alSym("r_slot"), []any{alSym("shl"), alSym("c_slot"), 8}},
						},
					},
				},
			},
			[]any{
				alSym("tailcall"),
				"rt_w1d_map_put_child_slow",
				alSym("m"),
				alSym("k"),
				alSym("v"),
				alSym("h"),
				alSym("r_slot"),
			},
		},
	}, []any{
		alSym("routine"),
		"rt_w1d_map_put_empty_slow",
		[]any{
			[]any{alSym("h"), alSym("i64")},
			[]any{alSym("k"), alSym("val")},
			[]any{alSym("v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("pr"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("k"), alSym("v")}},
				[]any{
					alSym("hn"),
					alSym("val"),
					[]any{
						alSym("call"),
						"rt_w1d_hnode_mk1",
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("loadx"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
								[]any{alSym("and"), alSym("h"), 31},
								4,
								0,
							},
						},
						alSym("pr"),
					},
				},
			},
			[]any{alSym("tailcall"), "rt_w1d_map_alloc", 1, alSym("hn")},
		},
	}, []any{
		alSym("routine"),
		"rt_w1d_map_put_h",
		[]any{
			[]any{alSym("m"), alSym("val")},
			[]any{alSym("k"), alSym("val")},
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("h"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("root"),
					alSym("val"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}},
						16,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("root")}, 7},
				[]any{alSym("tailcall"), "rt_w1d_map_put_empty_slow", alSym("h"), alSym("k"), alSym("v")},
			},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("nroot"), alSym("val")}, []any{alSym("added"), alSym("i64")}},
				[]any{alSym("call"), "rt_w1d_hnode_put", alSym("root"), alSym("h"), 0, alSym("k"), alSym("v")},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("val->i64"), alSym("nroot")},
						[]any{alSym("val->i64"), alSym("root")},
					},
					[]any{alSym("ret"), alSym("m")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cnt"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}},
								8,
							},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_map_alloc",
						[]any{alSym("+"), alSym("cnt"), alSym("added")},
						alSym("nroot"),
					},
				},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_w1d_map_put_slow",
		[]any{
			[]any{alSym("m"), alSym("val")},
			[]any{alSym("k"), alSym("val")},
			[]any{alSym("v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("h"), alSym("i64"), []any{alSym("call"), "rt_val_hash", alSym("k")}}},
			[]any{alSym("tailcall"), "rt_w1d_map_put_h", alSym("m"), alSym("k"), alSym("v"), alSym("h")},
		},
	}, []any{alSym("routine"), "rt_w1d_map_put_str_leaf_lvl2", []any{
		[]any{alSym("m"), alSym("val")},
		[]any{alSym("k"), alSym("val")},
		[]any{alSym("v"), alSym("val")},
		[]any{alSym("h"), alSym("i64")},
		[]any{alSym("sflag"), alSym("i64")},
		[]any{alSym("cel"), alSym("val")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("attrs"), alSym("noguard")}, []any{alSym("let*"), []any{
		[]any{alSym("cew"), alSym("i64"), []any{alSym("val->i64"), alSym("cel")}},
		[]any{
			alSym("pkw"),
			alSym("i64"),
			[]any{
				alSym("val->i64"),
				[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cew")}, 7},
			},
		},
		[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
		[]any{alSym("fbip"), alSym("i64"), []any{alSym("and"), alSym("sflag"), 65536}},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("slen"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 6},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("pkw"), 7}, 2},
				[]any{
					alSym("tailcall"),
					"rt_w1d_map_put_lvl2_split",
					alSym("m"),
					alSym("k"),
					alSym("v"),
					alSym("h"),
					alSym("sflag"),
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u<="), alSym("slen"), 32},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 6},
							alSym("slen"),
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_map_put_lvl2_split",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("h"),
							alSym("sflag"),
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("eq"), alSym("i64"), 0}},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("slen"), 8},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("slen"), 16},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("or"),
											[]any{
												alSym("xor"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 14},
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
											},
											[]any{
												alSym("xor"),
												[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("slen"), 1, 6},
												[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 6},
											},
										},
										0,
									},
									[]any{alSym("set!"), alSym("eq"), 1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{
											alSym("=="),
											[]any{
												alSym("or"),
												[]any{
													alSym("xor"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 14},
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
												},
												[]any{
													alSym("xor"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 22},
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 22},
												},
											},
											0,
										},
										[]any{
											alSym("=="),
											[]any{
												alSym("or"),
												[]any{
													alSym("xor"),
													[]any{
														alSym("loadx"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("pkw")},
														alSym("slen"),
														1,
														-2,
													},
													[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, -2},
												},
												[]any{
													alSym("xor"),
													[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("slen"), 1, 6},
													[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 6},
												},
											},
											0,
										},
									},
									[]any{alSym("set!"), alSym("eq"), 1},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("slen"), 4},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("or"),
											[]any{
												alSym("xor"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pkw")}, 14},
												},
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
												},
											},
											[]any{
												alSym("xor"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("loadx"),
														alSym("i32"),
														[]any{alSym("i64->ptr"), alSym("pkw")},
														alSym("slen"),
														1,
														10,
													},
												},
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 10},
												},
											},
										},
										0,
									},
									[]any{alSym("set!"), alSym("eq"), 1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("slen"), 0},
										[]any{
											alSym("=="),
											[]any{
												alSym("or"),
												[]any{
													alSym("xor"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, 14},
													},
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
													},
												},
												[]any{
													alSym("or"),
													[]any{
														alSym("xor"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("slen"), 1, 13}},
														[]any{alSym("zext"), alSym("i64"), []any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 13}},
													},
													[]any{
														alSym("xor"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, []any{alSym("shr"), alSym("slen"), 1}, 1, 14}},
														[]any{alSym("zext"), alSym("i64"), []any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, []any{alSym("shr"), alSym("slen"), 1}, 1, 14}},
													},
												},
											},
											0,
										},
									},
									[]any{alSym("set!"), alSym("eq"), 1},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("eq"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("val->i64"),
											[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cew")}, 15},
										},
										[]any{alSym("val->i64"), alSym("v")},
									},
									[]any{alSym("ret"), alSym("m")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("fbip"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("cel_i"), alSym("i64"), []any{alSym("-"), alSym("cew"), 1}},
											[]any{alSym("own_lo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 4}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("u>="), alSym("cel_i"), alSym("own_lo")},
												[]any{alSym("u<"), alSym("cel_i"), []any{alSym("tc-load"), alSym("nursery-end")}},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("cel_i")}, 8, alSym("k")},
												[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("cel_i")}, 16, alSym("v")},
												[]any{alSym("ret"), alSym("m")},
											},
										},
										[]any{
											alSym("tailcall"),
											"rt_w1d_fbip_map_put_lvl2_upd",
											alSym("m"),
											alSym("k"),
											alSym("v"),
											[]any{alSym("and"), alSym("sflag"), 65535},
										},
									},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_map_put_lvl2_upd",
									alSym("m"),
									alSym("k"),
									alSym("v"),
									[]any{alSym("and"), alSym("sflag"), 65535},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_map_put_lvl2_split",
								alSym("m"),
								alSym("k"),
								alSym("v"),
								alSym("h"),
								alSym("sflag"),
							},
						},
					},
				},
			},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), alSym("fbip"), 0},
		[]any{
			alSym("tailcall"),
			"rt_w1d_fbip_map_put_h",
			alSym("m"),
			alSym("k"),
			alSym("v"),
			alSym("h"),
		},
		[]any{
			alSym("tailcall"),
			"rt_w1d_map_put_child_slow",
			alSym("m"),
			alSym("k"),
			alSym("v"),
			alSym("h"),
			[]any{alSym("and"), alSym("sflag"), 255},
		},
	}}}, []any{
		alSym("routine"),
		"rt_w1d_map_put_str_lvl2",
		[]any{
			[]any{alSym("m"), alSym("val")},
			[]any{alSym("k"), alSym("val")},
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("h"), alSym("i64")},
			[]any{alSym("r_slot"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("root"),
					alSym("val"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
						11,
					},
				},
				[]any{
					alSym("el"),
					alSym("val"),
					[]any{
						alSym("loadx"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("root")}},
						alSym("r_slot"),
						8,
						11,
					},
				},
				[]any{
					alSym("cp"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el")}, 5}},
				},
				[]any{alSym("bm"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
				[]any{
					alSym("bit"),
					alSym("i64"),
					[]any{alSym("shl"), 1, []any{alSym("and"), []any{alSym("shr"), alSym("h"), 5}, 31}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("c_slot"),
							alSym("i64"),
							[]any{alSym("popcnt"), []any{alSym("and"), alSym("bm"), []any{alSym("-"), alSym("bit"), 1}}},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_map_put_lvl2_ins",
						alSym("m"),
						alSym("k"),
						alSym("v"),
						[]any{alSym("or"), alSym("r_slot"), []any{alSym("shl"), alSym("c_slot"), 8}},
						[]any{alSym("or"), alSym("bm"), alSym("bit")},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("c_slot"),
						alSym("i64"),
						[]any{alSym("popcnt"), []any{alSym("and"), alSym("bm"), []any{alSym("-"), alSym("bit"), 1}}},
					},
					[]any{
						alSym("cel"),
						alSym("val"),
						[]any{alSym("loadx"), alSym("val"), alSym("cp"), alSym("c_slot"), 8, 16},
					},
					[]any{alSym("cew"), alSym("i64"), []any{alSym("val->i64"), alSym("cel")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("cew"), 4}, 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cew")}, 7},
							},
							[]any{alSym("val->i64"), alSym("k")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("val->i64"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cew")}, 15},
								},
								[]any{alSym("val->i64"), alSym("v")},
							},
							[]any{alSym("ret"), alSym("m")},
							[]any{
								alSym("tailcall"),
								"rt_w1d_map_put_lvl2_upd",
								alSym("m"),
								alSym("k"),
								alSym("v"),
								[]any{alSym("or"), alSym("r_slot"), []any{alSym("shl"), alSym("c_slot"), 8}},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_map_put_str_leaf_lvl2",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("h"),
							[]any{alSym("or"), alSym("r_slot"), []any{alSym("shl"), alSym("c_slot"), 8}},
							alSym("cel"),
						},
					},
				},
			},
			[]any{
				alSym("tailcall"),
				"rt_w1d_map_put_child_slow",
				alSym("m"),
				alSym("k"),
				alSym("v"),
				alSym("h"),
				alSym("r_slot"),
			},
		},
	}}
}

// Part 22 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_map_put_str_leaf_root` .. `rt_w1d_map_put_str_mid` (4 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart22() any {
	return []any{[]any{alSym("routine"), "rt_w1d_map_put_str_leaf_root", []any{
		[]any{alSym("m"), alSym("val")},
		[]any{alSym("k"), alSym("val")},
		[]any{alSym("v"), alSym("val")},
		[]any{alSym("h"), alSym("i64")},
		[]any{alSym("sflag"), alSym("i64")},
		[]any{alSym("el"), alSym("val")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("attrs"), alSym("noguard")}, []any{alSym("let*"), []any{
		[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
		[]any{
			alSym("pkw"),
			alSym("i64"),
			[]any{
				alSym("val->i64"),
				[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
			},
		},
		[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
		[]any{alSym("fbip"), alSym("i64"), []any{alSym("and"), alSym("sflag"), 65536}},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("slen"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 6},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("pkw"), 7}, 2},
				[]any{
					alSym("tailcall"),
					"rt_w1d_map_put_root_split",
					alSym("m"),
					alSym("k"),
					alSym("v"),
					alSym("h"),
					alSym("sflag"),
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u<="), alSym("slen"), 32},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 6},
							alSym("slen"),
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_map_put_root_split",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("h"),
							alSym("sflag"),
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("eq"), alSym("i64"), 0}},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("slen"), 8},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("slen"), 16},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("or"),
											[]any{
												alSym("xor"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 14},
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
											},
											[]any{
												alSym("xor"),
												[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("slen"), 1, 6},
												[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 6},
											},
										},
										0,
									},
									[]any{alSym("set!"), alSym("eq"), 1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{
											alSym("=="),
											[]any{
												alSym("or"),
												[]any{
													alSym("xor"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 14},
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
												},
												[]any{
													alSym("xor"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 22},
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 22},
												},
											},
											0,
										},
										[]any{
											alSym("=="),
											[]any{
												alSym("or"),
												[]any{
													alSym("xor"),
													[]any{
														alSym("loadx"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("pkw")},
														alSym("slen"),
														1,
														-2,
													},
													[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, -2},
												},
												[]any{
													alSym("xor"),
													[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("slen"), 1, 6},
													[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 6},
												},
											},
											0,
										},
									},
									[]any{alSym("set!"), alSym("eq"), 1},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("slen"), 4},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("or"),
											[]any{
												alSym("xor"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pkw")}, 14},
												},
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
												},
											},
											[]any{
												alSym("xor"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("loadx"),
														alSym("i32"),
														[]any{alSym("i64->ptr"), alSym("pkw")},
														alSym("slen"),
														1,
														10,
													},
												},
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 10},
												},
											},
										},
										0,
									},
									[]any{alSym("set!"), alSym("eq"), 1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("slen"), 0},
										[]any{
											alSym("=="),
											[]any{
												alSym("or"),
												[]any{
													alSym("xor"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, 14},
													},
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
													},
												},
												[]any{
													alSym("or"),
													[]any{
														alSym("xor"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("slen"), 1, 13}},
														[]any{alSym("zext"), alSym("i64"), []any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 13}},
													},
													[]any{
														alSym("xor"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, []any{alSym("shr"), alSym("slen"), 1}, 1, 14}},
														[]any{alSym("zext"), alSym("i64"), []any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, []any{alSym("shr"), alSym("slen"), 1}, 1, 14}},
													},
												},
											},
											0,
										},
									},
									[]any{alSym("set!"), alSym("eq"), 1},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("eq"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("val->i64"),
											[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
										},
										[]any{alSym("val->i64"), alSym("v")},
									},
									[]any{alSym("ret"), alSym("m")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("fbip"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("el_i"), alSym("i64"), []any{alSym("-"), alSym("ew"), 1}},
											[]any{alSym("own_lo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 4}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("u>="), alSym("el_i"), alSym("own_lo")},
												[]any{alSym("u<"), alSym("el_i"), []any{alSym("tc-load"), alSym("nursery-end")}},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("el_i")}, 8, alSym("k")},
												[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("el_i")}, 16, alSym("v")},
												[]any{alSym("ret"), alSym("m")},
											},
										},
										[]any{
											alSym("tailcall"),
											"rt_w1d_fbip_map_put_root_upd",
											alSym("m"),
											alSym("k"),
											alSym("v"),
											[]any{alSym("and"), alSym("sflag"), 31},
										},
									},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_map_put_root_upd",
									alSym("m"),
									alSym("k"),
									alSym("v"),
									[]any{alSym("and"), alSym("sflag"), 31},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_map_put_root_split",
								alSym("m"),
								alSym("k"),
								alSym("v"),
								alSym("h"),
								alSym("sflag"),
							},
						},
					},
				},
			},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), alSym("fbip"), 0},
		[]any{
			alSym("tailcall"),
			"rt_w1d_fbip_map_put_h",
			alSym("m"),
			alSym("k"),
			alSym("v"),
			alSym("h"),
		},
		[]any{alSym("tailcall"), "rt_w1d_map_put_h", alSym("m"), alSym("k"), alSym("v"), alSym("h")},
	}}}, []any{
		alSym("routine"),
		"rt_w1d_map_put_str_h",
		[]any{
			[]any{alSym("m"), alSym("val")},
			[]any{alSym("k"), alSym("val")},
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("h"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("root"),
					alSym("val"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
						11,
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("bt"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("val->i64"), alSym("root")}, 7},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
							[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 72}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<="), alSym("nxt"), []any{alSym("hl-get")}},
							[]any{
								alSym("progn"),
								[]any{alSym("hp-set"), alSym("nxt")},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("p0"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
									[]any{alSym("store"), alSym("i64"), alSym("p0"), 0, 6152},
									[]any{alSym("store"), alSym("val"), alSym("p0"), 8, alSym("k")},
									[]any{alSym("store"), alSym("val"), alSym("p0"), 16, alSym("v")},
									[]any{alSym("store"), alSym("i64"), alSym("p0"), 24, 6376},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("p0"),
										32,
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
										},
									},
									[]any{
										alSym("store"),
										alSym("val"),
										alSym("p0"),
										40,
										[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 1}},
									},
									[]any{alSym("store"), alSym("i64"), alSym("p0"), 48, 6312},
									[]any{alSym("store"), alSym("i64"), alSym("p0"), 56, 1},
									[]any{
										alSym("store"),
										alSym("val"),
										alSym("p0"),
										64,
										[]any{alSym("i64->val"), []any{alSym("or"), []any{alSym("+"), alSym("cur"), 24}, 5}},
									},
									[]any{
										alSym("ret"),
										[]any{alSym("i64->val"), []any{alSym("or"), []any{alSym("+"), alSym("cur"), 48}, 5}},
									},
								},
							},
						},
						[]any{alSym("tailcall"), "rt_w1d_map_put_empty_slow", alSym("h"), alSym("k"), alSym("v")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("cp"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("root")}, 5}},
						},
						[]any{alSym("bm"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
						[]any{
							alSym("bit"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
							},
						},
						[]any{
							alSym("slot_idx"),
							alSym("i64"),
							[]any{alSym("popcnt"), []any{alSym("and"), alSym("bm"), []any{alSym("-"), alSym("bit"), 1}}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
						[]any{
							alSym("tailcall"),
							"rt_w1d_map_put_root_ins",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("slot_idx"),
							[]any{alSym("or"), alSym("bm"), alSym("bit")},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("el"),
								alSym("val"),
								[]any{alSym("loadx"), alSym("val"), alSym("cp"), alSym("slot_idx"), 8, 16},
							},
							[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("ew"), 4}, 0},
							[]any{
								alSym("tailcall"),
								"rt_w1d_map_put_str_lvl2",
								alSym("m"),
								alSym("k"),
								alSym("v"),
								alSym("h"),
								alSym("slot_idx"),
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("val->i64"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
								},
								[]any{alSym("val->i64"), alSym("k")},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("val->i64"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
									},
									[]any{alSym("val->i64"), alSym("v")},
								},
								[]any{alSym("ret"), alSym("m")},
								[]any{
									alSym("tailcall"),
									"rt_w1d_map_put_root_upd",
									alSym("m"),
									alSym("k"),
									alSym("v"),
									alSym("slot_idx"),
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_map_put_str_leaf_root",
								alSym("m"),
								alSym("k"),
								alSym("v"),
								alSym("h"),
								alSym("slot_idx"),
								alSym("el"),
							},
						},
					},
				},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_w1d_map_put_str_long",
		[]any{
			[]any{alSym("m"), alSym("val")},
			[]any{alSym("k"), alSym("val")},
			[]any{alSym("v"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
				[]any{
					alSym("h"),
					alSym("i64"),
					[]any{
						alSym("call"),
						"rt_w1d_hash_bytes",
						[]any{alSym("+"), alSym("kw"), 14},
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 6},
					},
				},
			},
			[]any{alSym("tailcall"), "rt_w1d_map_put_str_h", alSym("m"), alSym("k"), alSym("v"), alSym("h")},
		},
	}, []any{
		alSym("routine"),
		"rt_w1d_map_put_str_mid",
		[]any{
			[]any{alSym("m"), alSym("val")},
			[]any{alSym("k"), alSym("val")},
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("slen"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
				[]any{
					alSym("seed"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
						0,
					},
				},
				[]any{
					alSym("sn"),
					alSym("i64"),
					[]any{alSym("*"), []any{alSym("xor"), alSym("seed"), alSym("slen")}, -1800455987208640293},
				},
				[]any{
					alSym("a0"),
					alSym("i64"),
					[]any{
						alSym("xor"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
						alSym("seed"),
					},
				},
				[]any{
					alSym("b0"),
					alSym("i64"),
					[]any{
						alSym("xor"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 22},
						alSym("sn"),
					},
				},
				[]any{
					alSym("h0"),
					alSym("i64"),
					[]any{
						alSym("xor"),
						[]any{alSym("*"), alSym("a0"), alSym("b0")},
						[]any{alSym("umulh"), alSym("a0"), alSym("b0")},
					},
				},
				[]any{
					alSym("a1"),
					alSym("i64"),
					[]any{
						alSym("xor"),
						[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, -2},
						alSym("h0"),
					},
				},
				[]any{
					alSym("b1"),
					alSym("i64"),
					[]any{
						alSym("xor"),
						[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 6},
						alSym("sn"),
					},
				},
				[]any{
					alSym("h"),
					alSym("i64"),
					[]any{
						alSym("xor"),
						[]any{alSym("*"), alSym("a1"), alSym("b1")},
						[]any{alSym("umulh"), alSym("a1"), alSym("b1")},
					},
				},
			},
			[]any{alSym("tailcall"), "rt_w1d_map_put_str_h", alSym("m"), alSym("k"), alSym("v"), alSym("h")},
		},
	}}
}

// Part 23 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_map_put_str` .. `rt_w1d_map_put_unchecked` (2 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart23() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_map_put_str",
			[]any{
				[]any{alSym("m"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_w1d_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 6},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("slen"), 16},
					[]any{
						alSym("if"),
						[]any{alSym("u<="), alSym("slen"), 32},
						[]any{
							alSym("tailcall"),
							"rt_w1d_map_put_str_mid",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("slen"),
						},
						[]any{alSym("tailcall"), "rt_w1d_map_put_str_long", alSym("m"), alSym("k"), alSym("v")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("seed"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
								0,
							},
						},
						[]any{
							alSym("sn"),
							alSym("i64"),
							[]any{alSym("*"), []any{alSym("xor"), alSym("seed"), alSym("slen")}, -1800455987208640293},
						},
						[]any{alSym("h"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("slen"), 8},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("a"),
									alSym("i64"),
									[]any{
										alSym("xor"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
										alSym("seed"),
									},
								},
								[]any{
									alSym("b"),
									alSym("i64"),
									[]any{
										alSym("xor"),
										[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 6},
										alSym("sn"),
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("h"),
								[]any{
									alSym("xor"),
									[]any{alSym("*"), alSym("a"), alSym("b")},
									[]any{alSym("umulh"), alSym("a"), alSym("b")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("slen"), 4},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("a"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
											},
											alSym("seed"),
										},
									},
									[]any{
										alSym("b"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 10},
											},
											alSym("sn"),
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("h"),
									[]any{
										alSym("xor"),
										[]any{alSym("*"), alSym("a"), alSym("b")},
										[]any{alSym("umulh"), alSym("a"), alSym("b")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("slen"), 0},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("w"),
											alSym("i64"),
											[]any{
												alSym("or"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
												},
												[]any{
													alSym("or"),
													[]any{
														alSym("shl"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("loadx"),
																alSym("i8"),
																[]any{alSym("i64->ptr"), alSym("kw")},
																[]any{alSym("shr"), alSym("slen"), 1},
																1,
																14,
															},
														},
														8,
													},
													[]any{
														alSym("shl"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 13},
														},
														16,
													},
												},
											},
										},
										[]any{alSym("a"), alSym("i64"), []any{alSym("xor"), alSym("w"), alSym("seed")}},
									},
									[]any{
										alSym("set!"),
										alSym("h"),
										[]any{
											alSym("xor"),
											[]any{alSym("*"), alSym("a"), alSym("sn")},
											[]any{alSym("umulh"), alSym("a"), alSym("sn")},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("h"),
									[]any{
										alSym("xor"),
										[]any{alSym("*"), alSym("seed"), alSym("sn")},
										[]any{alSym("umulh"), alSym("seed"), alSym("sn")},
									},
								},
							},
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_map_put_str_h", alSym("m"), alSym("k"), alSym("v"), alSym("h")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_map_put_unchecked",
			[]any{
				[]any{alSym("m"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("mp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}},
					},
					[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("kw"), 7}},
					[]any{alSym("h"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 2},
					[]any{alSym("tailcall"), "rt_w1d_map_put_str", alSym("m"), alSym("k"), alSym("v")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("root"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("mp"), 16}}},
					[]any{
						alSym("if"),
						[]any{alSym("u<="), []any{alSym("and"), []any{alSym("+"), alSym("kw"), 1}, 7}, 1},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("seed"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
										0,
									},
								},
								[]any{alSym("x"), alSym("i64"), []any{alSym("xor"), alSym("kw"), alSym("seed")}},
								[]any{
									alSym("y"),
									alSym("i64"),
									[]any{
										alSym("*"),
										[]any{alSym("xor"), alSym("x"), []any{alSym("shr"), alSym("x"), 30}},
										-4658895280553007687,
									},
								},
								[]any{
									alSym("z"),
									alSym("i64"),
									[]any{
										alSym("*"),
										[]any{alSym("xor"), alSym("y"), []any{alSym("shr"), alSym("y"), 27}},
										-7723592293110705685,
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("h"),
								[]any{alSym("xor"), alSym("z"), []any{alSym("shr"), alSym("z"), 31}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tg"), 3},
							[]any{
								alSym("set!"),
								alSym("h"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 13},
							},
							[]any{alSym("tailcall"), "rt_w1d_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("bt"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("val->i64"), alSym("root")}, 7},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
									[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 72}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u<="), alSym("nxt"), []any{alSym("hl-get")}},
									[]any{
										alSym("progn"),
										[]any{alSym("hp-set"), alSym("nxt")},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("p0"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
											[]any{alSym("store"), alSym("i64"), alSym("p0"), 0, 6152},
											[]any{alSym("store"), alSym("val"), alSym("p0"), 8, alSym("k")},
											[]any{alSym("store"), alSym("val"), alSym("p0"), 16, alSym("v")},
											[]any{alSym("store"), alSym("i64"), alSym("p0"), 24, 6376},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("p0"),
												32,
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
												},
											},
											[]any{
												alSym("store"),
												alSym("val"),
												alSym("p0"),
												40,
												[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 1}},
											},
											[]any{alSym("store"), alSym("i64"), alSym("p0"), 48, 6312},
											[]any{alSym("store"), alSym("i64"), alSym("p0"), 56, 1},
											[]any{
												alSym("store"),
												alSym("val"),
												alSym("p0"),
												64,
												[]any{alSym("i64->val"), []any{alSym("or"), []any{alSym("+"), alSym("cur"), 24}, 5}},
											},
											[]any{
												alSym("ret"),
												[]any{alSym("i64->val"), []any{alSym("or"), []any{alSym("+"), alSym("cur"), 48}, 5}},
											},
										},
									},
								},
								[]any{alSym("tailcall"), "rt_w1d_map_put_empty_slow", alSym("h"), alSym("k"), alSym("v")},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("root")}, 5}},
								},
								[]any{alSym("bm"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
								[]any{
									alSym("bit"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
									},
								},
								[]any{
									alSym("slot_idx"),
									alSym("i64"),
									[]any{alSym("popcnt"), []any{alSym("and"), alSym("bm"), []any{alSym("-"), alSym("bit"), 1}}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
								[]any{
									alSym("tailcall"),
									"rt_w1d_map_put_root_ins",
									alSym("m"),
									alSym("k"),
									alSym("v"),
									alSym("slot_idx"),
									[]any{alSym("or"), alSym("bm"), alSym("bit")},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("el"),
										alSym("val"),
										[]any{alSym("loadx"), alSym("val"), alSym("cp"), alSym("slot_idx"), 8, 16},
									},
									[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("ew"), 4}, 0},
									[]any{
										alSym("tailcall"),
										"rt_w1d_map_put_lvl2",
										alSym("m"),
										alSym("k"),
										alSym("v"),
										alSym("h"),
										alSym("slot_idx"),
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("val->i64"),
											[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
										},
										alSym("kw"),
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{
												alSym("val->i64"),
												[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
											},
											[]any{alSym("val->i64"), alSym("v")},
										},
										[]any{alSym("ret"), alSym("m")},
										[]any{
											alSym("tailcall"),
											"rt_w1d_map_put_root_upd",
											alSym("m"),
											alSym("k"),
											alSym("v"),
											alSym("slot_idx"),
										},
									},
									[]any{
										alSym("tailcall"),
										"rt_w1d_map_put_root_split",
										alSym("m"),
										alSym("k"),
										alSym("v"),
										alSym("h"),
										alSym("slot_idx"),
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

// Part 24 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_b_map_put`, verbatim in template order.
// local
func xaAirRtW1dHamtPart24() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_map_put",
			[]any{
				[]any{alSym("m"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("m")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_map_val"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("mp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("mp"), 0}, 6312},
						[]any{alSym("tailcall"), "rt_w1d_err_not_map_val"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
							[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("kw"), 7}},
							[]any{alSym("h"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tg"), 2},
							[]any{alSym("tailcall"), "rt_w1d_map_put_str", alSym("m"), alSym("k"), alSym("v")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("root"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("mp"), 16}}},
							[]any{
								alSym("if"),
								[]any{alSym("u<="), []any{alSym("and"), []any{alSym("+"), alSym("kw"), 1}, 7}, 1},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("seed"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
												0,
											},
										},
										[]any{alSym("x"), alSym("i64"), []any{alSym("xor"), alSym("kw"), alSym("seed")}},
										[]any{
											alSym("y"),
											alSym("i64"),
											[]any{
												alSym("*"),
												[]any{alSym("xor"), alSym("x"), []any{alSym("shr"), alSym("x"), 30}},
												-4658895280553007687,
											},
										},
										[]any{
											alSym("z"),
											alSym("i64"),
											[]any{
												alSym("*"),
												[]any{alSym("xor"), alSym("y"), []any{alSym("shr"), alSym("y"), 27}},
												-7723592293110705685,
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("h"),
										[]any{alSym("xor"), alSym("z"), []any{alSym("shr"), alSym("z"), 31}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tg"), 3},
									[]any{
										alSym("set!"),
										alSym("h"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 13},
									},
									[]any{alSym("tailcall"), "rt_w1d_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("bt"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("val->i64"), alSym("root")}, 7},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
											[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 72}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("u<="), alSym("nxt"), []any{alSym("hl-get")}},
											[]any{
												alSym("progn"),
												[]any{alSym("hp-set"), alSym("nxt")},
												[]any{
													alSym("let"),
													[]any{[]any{alSym("p0"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
													[]any{alSym("store"), alSym("i64"), alSym("p0"), 0, 6152},
													[]any{alSym("store"), alSym("val"), alSym("p0"), 8, alSym("k")},
													[]any{alSym("store"), alSym("val"), alSym("p0"), 16, alSym("v")},
													[]any{alSym("store"), alSym("i64"), alSym("p0"), 24, 6376},
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("p0"),
														32,
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
														},
													},
													[]any{
														alSym("store"),
														alSym("val"),
														alSym("p0"),
														40,
														[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 1}},
													},
													[]any{alSym("store"), alSym("i64"), alSym("p0"), 48, 6312},
													[]any{alSym("store"), alSym("i64"), alSym("p0"), 56, 1},
													[]any{
														alSym("store"),
														alSym("val"),
														alSym("p0"),
														64,
														[]any{alSym("i64->val"), []any{alSym("or"), []any{alSym("+"), alSym("cur"), 24}, 5}},
													},
													[]any{
														alSym("ret"),
														[]any{alSym("i64->val"), []any{alSym("or"), []any{alSym("+"), alSym("cur"), 48}, 5}},
													},
												},
											},
										},
										[]any{alSym("tailcall"), "rt_w1d_map_put_empty_slow", alSym("h"), alSym("k"), alSym("v")},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("cp"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("root")}, 5}},
										},
										[]any{alSym("bm"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
										[]any{
											alSym("bit"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
											},
										},
										[]any{
											alSym("slot_idx"),
											alSym("i64"),
											[]any{alSym("popcnt"), []any{alSym("and"), alSym("bm"), []any{alSym("-"), alSym("bit"), 1}}},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
										[]any{
											alSym("tailcall"),
											"rt_w1d_map_put_root_ins",
											alSym("m"),
											alSym("k"),
											alSym("v"),
											alSym("slot_idx"),
											[]any{alSym("or"), alSym("bm"), alSym("bit")},
										},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("el"),
												alSym("val"),
												[]any{alSym("loadx"), alSym("val"), alSym("cp"), alSym("slot_idx"), 8, 16},
											},
											[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), alSym("ew"), 4}, 0},
											[]any{
												alSym("tailcall"),
												"rt_w1d_map_put_lvl2",
												alSym("m"),
												alSym("k"),
												alSym("v"),
												alSym("h"),
												alSym("slot_idx"),
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{
													alSym("val->i64"),
													[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
												},
												alSym("kw"),
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("=="),
													[]any{
														alSym("val->i64"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
													},
													[]any{alSym("val->i64"), alSym("v")},
												},
												[]any{alSym("ret"), alSym("m")},
												[]any{
													alSym("tailcall"),
													"rt_w1d_map_put_root_upd",
													alSym("m"),
													alSym("k"),
													alSym("v"),
													alSym("slot_idx"),
												},
											},
											[]any{
												alSym("tailcall"),
												"rt_w1d_map_put_root_split",
												alSym("m"),
												alSym("k"),
												alSym("v"),
												alSym("h"),
												alSym("slot_idx"),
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

// Cold collision-bucket helper for `rt_w1d_fbip_hnode_put` (depth 65), kept out of the hot trie-node frame.
// local
func xaAirRtW1dFbipHnodePutCollForm() any {
	return []any{
		alSym("routine"),
		"rt_w1d_fbip_hnode_put_coll",
		[]any{
			[]any{alSym("hn"), alSym("val")},
			[]any{alSym("k"), alSym("val")},
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("own_lo"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val"), alSym("i64")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("hdr"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
						0,
					},
				},
				[]any{
					alSym("ns"),
					alSym("i64"),
					[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 16}, 3},
				},
				[]any{alSym("i"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("ns")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("pr"),
							alSym("val"),
							[]any{
								alSym("loadx"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
								alSym("i"),
								8,
								16,
							},
						},
						[]any{
							alSym("pk"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pr")}, 1}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_w1d_key_eq", alSym("pk"), alSym("k")}, 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("pv"),
									alSym("val"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pr")}, 1}},
										16,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("val->i64"), alSym("pv")}, []any{alSym("val->i64"), alSym("v")}},
								[]any{alSym("ret"), alSym("hn"), 0},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("ns0"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
									[]any{alSym("ab0"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
									[]any{alSym("ne0"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
									[]any{
										alSym("lo0a"),
										alSym("i64"),
										[]any{
											alSym("select"),
											[]any{alSym("u<"), alSym("ns0"), alSym("ab0")},
											alSym("ab0"),
											alSym("ns0"),
										},
									},
									[]any{
										alSym("lo0"),
										alSym("i64"),
										[]any{
											alSym("select"),
											[]any{alSym("u<"), alSym("lo0a"), alSym("own_lo")},
											alSym("own_lo"),
											alSym("lo0a"),
										},
									},
									[]any{alSym("pr_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pr")}, 1}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("u>="), alSym("pr_i"), alSym("lo0")},
										[]any{alSym("u<"), alSym("pr_i"), alSym("ne0")},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("val->i64"), alSym("pk")}, []any{alSym("val->i64"), alSym("k")}},
											[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("pr_i")}, 8, alSym("k")},
										},
										[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("pr_i")}, 16, alSym("v")},
										[]any{alSym("ret"), alSym("hn"), 0},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("npr"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("k"), alSym("v")}},
									[]any{alSym("ns1"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
									[]any{alSym("ab1"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
									[]any{alSym("ne1"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
									[]any{
										alSym("lo1a"),
										alSym("i64"),
										[]any{
											alSym("select"),
											[]any{alSym("u<"), alSym("ns1"), alSym("ab1")},
											alSym("ab1"),
											alSym("ns1"),
										},
									},
									[]any{
										alSym("lo1"),
										alSym("i64"),
										[]any{
											alSym("select"),
											[]any{alSym("u<"), alSym("lo1a"), alSym("own_lo")},
											alSym("own_lo"),
											alSym("lo1a"),
										},
									},
									[]any{alSym("hn_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("u>="), alSym("hn_i"), alSym("lo1")},
										[]any{alSym("u<"), alSym("hn_i"), alSym("ne1")},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("storex"),
											alSym("val"),
											[]any{alSym("i64->ptr"), alSym("hn_i")},
											alSym("i"),
											8,
											16,
											alSym("npr"),
										},
										[]any{alSym("ret"), alSym("hn"), 0},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("nhn"),
											alSym("val"),
											[]any{alSym("call"), "rt_w1d_hnode_replace", alSym("hn"), alSym("i"), alSym("npr")},
										},
									},
									[]any{alSym("ret"), alSym("nhn"), 0},
								},
							},
						},
					},
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("nhn"),
						alSym("val"),
						[]any{
							alSym("call"),
							"rt_w1d_hnode_insert_kv",
							alSym("hn"),
							alSym("ns"),
							4294967296,
							alSym("k"),
							alSym("v"),
						},
					},
				},
				[]any{alSym("ret"), alSym("nhn"), 1},
			},
		},
	}
}

// Hot trie-node routine `rt_w1d_fbip_hnode_put` for depth >= 2 and non-owned FBIP updates (under 150 LOC cap).
// local
func xaAirRtW1dFbipHnodePutForm() any {
	return []any{alSym("routine"), "rt_w1d_fbip_hnode_put", []any{
		[]any{alSym("hn"), alSym("val")},
		[]any{alSym("h_rem"), alSym("i64")},
		[]any{alSym("depth"), alSym("i64")},
		[]any{alSym("k"), alSym("val")},
		[]any{alSym("v"), alSym("val")},
		[]any{alSym("own_lo"), alSym("i64")},
	}, alSym("->"), []any{alSym("val"), alSym("i64")}, []any{alSym("let"), []any{
		[]any{
			alSym("bm"),
			alSym("i64"),
			[]any{
				alSym("load"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
				8,
			},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
		[]any{
			alSym("tailcall"),
			"rt_w1d_fbip_hnode_put_coll",
			alSym("hn"),
			alSym("k"),
			alSym("v"),
			alSym("own_lo"),
		},
	}, []any{alSym("let*"), []any{
		[]any{
			alSym("bit"),
			alSym("i64"),
			[]any{
				alSym("zext"),
				alSym("i64"),
				[]any{
					alSym("loadx"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
					[]any{alSym("and"), alSym("h_rem"), 31},
					4,
					0,
				},
			},
		},
		[]any{
			alSym("slot_idx"),
			alSym("i64"),
			[]any{alSym("popcnt"), []any{alSym("and"), alSym("bm"), []any{alSym("-"), alSym("bit"), 1}}},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("nhn"),
					alSym("val"),
					[]any{
						alSym("call"),
						"rt_w1d_hnode_insert_kv",
						alSym("hn"),
						alSym("slot_idx"),
						[]any{alSym("or"), alSym("bm"), alSym("bit")},
						alSym("k"),
						alSym("v"),
					},
				},
			},
			[]any{alSym("ret"), alSym("nhn"), 1},
		},
	}, []any{alSym("let*"), []any{
		[]any{
			alSym("el"),
			alSym("val"),
			[]any{
				alSym("loadx"),
				alSym("val"),
				[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
				alSym("slot_idx"),
				8,
				16,
			},
		},
		[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), []any{alSym("and"), alSym("ew"), 4}, 0},
		[]any{
			alSym("let-mv"),
			[]any{[]any{alSym("nc"), alSym("val")}, []any{alSym("added"), alSym("i64")}},
			[]any{
				alSym("call"),
				"rt_w1d_fbip_hnode_put",
				alSym("el"),
				[]any{alSym("shr"), alSym("h_rem"), 5},
				[]any{alSym("+"), alSym("depth"), 5},
				alSym("k"),
				alSym("v"),
				alSym("own_lo"),
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("nc")}, []any{alSym("val->i64"), alSym("el")}},
				[]any{alSym("ret"), alSym("hn"), alSym("added")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ns1"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{alSym("ab1"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
					[]any{alSym("ne1"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
					[]any{
						alSym("lo1a"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("u<"), alSym("ns1"), alSym("ab1")},
							alSym("ab1"),
							alSym("ns1"),
						},
					},
					[]any{
						alSym("lo1"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("u<"), alSym("lo1a"), alSym("own_lo")},
							alSym("own_lo"),
							alSym("lo1a"),
						},
					},
					[]any{alSym("hn_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("u>="), alSym("hn_i"), alSym("lo1")},
						[]any{alSym("u<"), alSym("hn_i"), alSym("ne1")},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("storex"),
							alSym("val"),
							[]any{alSym("i64->ptr"), alSym("hn_i")},
							alSym("slot_idx"),
							8,
							16,
							alSym("nc"),
						},
						[]any{alSym("ret"), alSym("hn"), alSym("added")},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("nhn"),
						alSym("val"),
						[]any{alSym("call"), "rt_w1d_hnode_replace", alSym("hn"), alSym("slot_idx"), alSym("nc")},
					},
				},
				[]any{alSym("ret"), alSym("nhn"), alSym("added")},
			},
		},
	}, []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("pk"),
				alSym("val"),
				[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
			},
			[]any{alSym("pkw"), alSym("i64"), []any{alSym("val->i64"), alSym("pk")}},
			[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
			[]any{alSym("ktg"), alSym("i64"), []any{alSym("and"), alSym("kw"), 7}},
			[]any{alSym("matched"), alSym("i64"), 0},
			[]any{alSym("h_old"), alSym("i64"), 0},
			[]any{alSym("have_h"), alSym("i64"), 0},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("=="), alSym("ktg"), 3},
				[]any{alSym("=="), alSym("ktg"), 0},
				[]any{alSym("=="), alSym("ktg"), 7},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("pkw"), alSym("kw")},
				[]any{alSym("set!"), alSym("matched"), 1},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("ktg"), 2},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("pkw"), alSym("kw")},
					[]any{alSym("set!"), alSym("matched"), 1},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("pkw"), 7}, 2},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("kl"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 6},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 6},
									alSym("kl"),
								},
								[]any{
									alSym("set!"),
									alSym("matched"),
									[]any{
										alSym("call"),
										"rt_w1d_eq_bytes_raw",
										[]any{alSym("+"), alSym("pkw"), 14},
										alSym("kl"),
										[]any{alSym("+"), alSym("kw"), 14},
										alSym("kl"),
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("set!"),
					alSym("matched"),
					[]any{alSym("call"), "rt_w1d_key_eq_rem", alSym("pk"), alSym("k"), 1025, -1},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("matched"), 1},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("pv"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el")}, 1}},
							16,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("val->i64"), alSym("pv")}, []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("ret"), alSym("hn"), 0},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ns0"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
						[]any{alSym("ab0"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
						[]any{alSym("ne0"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
						[]any{
							alSym("lo0a"),
							alSym("i64"),
							[]any{
								alSym("select"),
								[]any{alSym("u<"), alSym("ns0"), alSym("ab0")},
								alSym("ab0"),
								alSym("ns0"),
							},
						},
						[]any{
							alSym("lo0"),
							alSym("i64"),
							[]any{
								alSym("select"),
								[]any{alSym("u<"), alSym("lo0a"), alSym("own_lo")},
								alSym("own_lo"),
								alSym("lo0a"),
							},
						},
						[]any{alSym("el_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el")}, 1}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u>="), alSym("el_i"), alSym("lo0")},
							[]any{alSym("u<"), alSym("el_i"), alSym("ne0")},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("val->i64"), alSym("pk")}, []any{alSym("val->i64"), alSym("k")}},
								[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("el_i")}, 8, alSym("k")},
							},
							[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("el_i")}, 16, alSym("v")},
							[]any{alSym("ret"), alSym("hn"), 0},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("npr"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("k"), alSym("v")}},
						[]any{alSym("ns1"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
						[]any{alSym("ab1"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
						[]any{alSym("ne1"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
						[]any{
							alSym("lo1a"),
							alSym("i64"),
							[]any{
								alSym("select"),
								[]any{alSym("u<"), alSym("ns1"), alSym("ab1")},
								alSym("ab1"),
								alSym("ns1"),
							},
						},
						[]any{
							alSym("lo1"),
							alSym("i64"),
							[]any{
								alSym("select"),
								[]any{alSym("u<"), alSym("lo1a"), alSym("own_lo")},
								alSym("own_lo"),
								alSym("lo1a"),
							},
						},
						[]any{alSym("hn_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u>="), alSym("hn_i"), alSym("lo1")},
							[]any{alSym("u<"), alSym("hn_i"), alSym("ne1")},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("storex"),
								alSym("val"),
								[]any{alSym("i64->ptr"), alSym("hn_i")},
								alSym("slot_idx"),
								8,
								16,
								alSym("npr"),
							},
							[]any{alSym("ret"), alSym("hn"), 0},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nhn"),
								alSym("val"),
								[]any{alSym("call"), "rt_w1d_hnode_replace", alSym("hn"), alSym("slot_idx"), alSym("npr")},
							},
						},
						[]any{alSym("ret"), alSym("nhn"), 0},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("matched"), 2},
			[]any{
				alSym("progn"),
				[]any{alSym("set!"), alSym("h_old"), []any{alSym("call"), "rt_val_hash", alSym("pk")}},
				[]any{alSym("set!"), alSym("have_h"), 1},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("depth"), 64},
							[]any{alSym("shr"), alSym("h_old"), alSym("depth")},
							0,
						},
						alSym("h_rem"),
					},
					[]any{alSym("call-void"), "rt_err_depth"},
				},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("npr"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("k"), alSym("v")}},
				[]any{
					alSym("pk2"),
					alSym("val"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("el")}},
						7,
					},
				},
				[]any{alSym("pk2w"), alSym("i64"), []any{alSym("val->i64"), alSym("pk2")}},
				[]any{alSym("pk2t"), alSym("i64"), []any{alSym("and"), alSym("pk2w"), 7}},
				[]any{alSym("h0"), alSym("i64"), 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("have_h"), 0},
				[]any{alSym("set!"), alSym("h0"), alSym("h_old")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("pk2t"), 3},
					[]any{
						alSym("set!"),
						alSym("h0"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pk2w")}, 13},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("pk2t"), 0}, []any{alSym("=="), alSym("pk2t"), 7}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("seed"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
										0,
									},
								},
								[]any{alSym("x"), alSym("i64"), []any{alSym("xor"), alSym("pk2w"), alSym("seed")}},
								[]any{
									alSym("y"),
									alSym("i64"),
									[]any{
										alSym("*"),
										[]any{alSym("xor"), alSym("x"), []any{alSym("shr"), alSym("x"), 30}},
										-4658895280553007687,
									},
								},
								[]any{
									alSym("z"),
									alSym("i64"),
									[]any{
										alSym("*"),
										[]any{alSym("xor"), alSym("y"), []any{alSym("shr"), alSym("y"), 27}},
										-7723592293110705685,
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("h0"),
								[]any{alSym("xor"), alSym("z"), []any{alSym("shr"), alSym("z"), 31}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("pk2t"), 2},
							[]any{
								alSym("set!"),
								alSym("h0"),
								[]any{
									alSym("call"),
									"rt_w1d_hash_bytes_raw",
									[]any{alSym("+"), alSym("pk2w"), 14},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pk2w")}, 6},
								},
							},
							[]any{alSym("set!"), alSym("h0"), []any{alSym("call"), "rt_val_hash", alSym("pk2")}},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ndepth"), alSym("i64"), []any{alSym("+"), alSym("depth"), 5}},
					[]any{
						alSym("h0_next"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("ndepth"), 64},
							[]any{alSym("shr"), alSym("h0"), alSym("ndepth")},
							0,
						},
					},
					[]any{
						alSym("sub"),
						alSym("val"),
						[]any{
							alSym("call"),
							"rt_w1d_hnode_merge2",
							alSym("el"),
							alSym("npr"),
							alSym("h0_next"),
							[]any{alSym("shr"), alSym("h_rem"), 5},
							alSym("ndepth"),
						},
					},
					[]any{alSym("ns1"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{alSym("ab1"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
					[]any{alSym("ne1"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
					[]any{
						alSym("lo1a"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("u<"), alSym("ns1"), alSym("ab1")},
							alSym("ab1"),
							alSym("ns1"),
						},
					},
					[]any{
						alSym("lo1"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("u<"), alSym("lo1a"), alSym("own_lo")},
							alSym("own_lo"),
							alSym("lo1a"),
						},
					},
					[]any{alSym("hn_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("u>="), alSym("hn_i"), alSym("lo1")},
						[]any{alSym("u<"), alSym("hn_i"), alSym("ne1")},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("storex"),
							alSym("val"),
							[]any{alSym("i64->ptr"), alSym("hn_i")},
							alSym("slot_idx"),
							8,
							16,
							alSym("sub"),
						},
						[]any{alSym("ret"), alSym("hn"), 1},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("nhn"),
							alSym("val"),
							[]any{alSym("call"), "rt_w1d_hnode_replace", alSym("hn"), alSym("slot_idx"), alSym("sub")},
						},
					},
					[]any{alSym("ret"), alSym("nhn"), 1},
				},
			},
		},
	}}}}}
}

// Part 25a of the Group B HAMT map routine bundle: frameless FBIP single-bump root insert/update/split helpers.
// local
func xaAirRtW1dHamtPart25a() any {
	return []any{[]any{
		alSym("routine"),
		"rt_w1d_fbip_map_put_root_ins",
		[]any{
			[]any{alSym("m"), alSym("val")},
			[]any{alSym("k"), alSym("val")},
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("slot_idx"), alSym("i64")},
			[]any{alSym("nbmap"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("rw"),
					alSym("i64"),
					[]any{
						alSym("val->i64"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
							11,
						},
					},
				},
				[]any{
					alSym("need"),
					alSym("i64"),
					[]any{
						alSym("+"),
						[]any{
							alSym("shr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
							8,
						},
						32,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("u>"),
					[]any{alSym("+"), []any{alSym("hp-get")}, alSym("need")},
					[]any{alSym("hl-get")},
				},
				[]any{alSym("tailcall"), "rt_w1d_fbip_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
				},
				[]any{alSym("hp-set"), []any{alSym("+"), alSym("cur"), alSym("need")}},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
				[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("k")},
				[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("v")},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 32, alSym("nbmap")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("hn_p"), alSym("i64"), []any{alSym("+"), alSym("cur"), 24}},
						[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hn_p")}},
						[]any{alSym("new_totb"), alSym("i64"), []any{alSym("-"), alSym("need"), 24}},
						[]any{alSym("pre_b"), alSym("i64"), []any{alSym("shl"), alSym("slot_idx"), 3}},
						[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("rw"), 5}}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("dp"),
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("new_totb"), 8}, 232},
					},
					[]any{
						alSym("store"),
						alSym("val"),
						alSym("dp"),
						[]any{alSym("+"), 16, alSym("pre_b")},
						[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 1}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("mp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("mp"),
							8,
							[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("mp"), 8}, 1},
						},
						[]any{
							alSym("store"),
							alSym("val"),
							alSym("mp"),
							16,
							[]any{alSym("i64->val"), []any{alSym("+"), alSym("hn_p"), 5}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("pre_b"), 0},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("pre_b"), 32},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("off"), alSym("i64"), 16}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("off"), []any{alSym("-"), alSym("pre_b"), 16}},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("dp"),
										alSym("off"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("off")},
									},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("dp"),
										[]any{alSym("+"), alSym("off"), 16},
										[]any{
											alSym("vload"),
											[]any{alSym("vec"), alSym("i8"), 16},
											alSym("sp"),
											[]any{alSym("+"), alSym("off"), 16},
										},
									},
									[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), 32}},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("dp"),
									[]any{alSym("-"), alSym("pre_b"), 16},
									[]any{
										alSym("vload"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("sp"),
										[]any{alSym("-"), alSym("pre_b"), 16},
									},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("dp"),
									alSym("pre_b"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pre_b")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("pre_b"), 16},
								[]any{
									alSym("progn"),
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("dp"),
										16,
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 16},
									},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("dp"),
										alSym("pre_b"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pre_b")},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("dp"),
									16,
									[]any{alSym("load"), alSym("i64"), alSym("sp"), 16},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("tail_b"),
								alSym("i64"),
								[]any{alSym("-"), []any{alSym("-"), alSym("new_totb"), 24}, alSym("pre_b")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("tail_b"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("dt"),
										alSym("ptr"),
										[]any{alSym("ptr+"), alSym("dp"), []any{alSym("+"), 24, alSym("pre_b")}},
									},
									[]any{
										alSym("st"),
										alSym("ptr"),
										[]any{alSym("ptr+"), alSym("sp"), []any{alSym("+"), 16, alSym("pre_b")}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("tail_b"), 32},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("off"), alSym("i64"), 0}},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("off"), []any{alSym("-"), alSym("tail_b"), 32}},
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("dt"),
												alSym("off"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("st"), alSym("off")},
											},
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("dt"),
												[]any{alSym("+"), alSym("off"), 16},
												[]any{
													alSym("vload"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("st"),
													[]any{alSym("+"), alSym("off"), 16},
												},
											},
											[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), 32}},
										},
										[]any{
											alSym("vstore"),
											[]any{alSym("vec"), alSym("i8"), 16},
											alSym("dt"),
											[]any{alSym("-"), alSym("tail_b"), 32},
											[]any{
												alSym("vload"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("st"),
												[]any{alSym("-"), alSym("tail_b"), 32},
											},
										},
										[]any{
											alSym("vstore"),
											[]any{alSym("vec"), alSym("i8"), 16},
											alSym("dt"),
											[]any{alSym("-"), alSym("tail_b"), 16},
											[]any{
												alSym("vload"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("st"),
												[]any{alSym("-"), alSym("tail_b"), 16},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("tail_b"), 16},
										[]any{
											alSym("progn"),
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("dt"),
												0,
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("st"), 0},
											},
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("dt"),
												[]any{alSym("-"), alSym("tail_b"), 16},
												[]any{
													alSym("vload"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("st"),
													[]any{alSym("-"), alSym("tail_b"), 16},
												},
											},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("dt"),
											0,
											[]any{alSym("load"), alSym("i64"), alSym("st"), 0},
										},
									},
								},
							},
						},
					},
					[]any{alSym("ret"), alSym("m")},
				},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_w1d_fbip_map_put_root_upd",
		[]any{
			[]any{alSym("m"), alSym("val")},
			[]any{alSym("k"), alSym("val")},
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("slot_idx"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("r_src"),
					alSym("i64"),
					[]any{
						alSym("-"),
						[]any{
							alSym("val->i64"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
								11,
							},
						},
						5,
					},
				},
				[]any{alSym("own_lo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 4}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("u<"), alSym("r_src"), alSym("own_lo")},
					[]any{alSym("u>="), alSym("r_src"), []any{alSym("tc-load"), alSym("nursery-end")}},
				},
				[]any{alSym("tailcall"), "rt_w1d_fbip_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 24}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
					[]any{alSym("tailcall"), "rt_w1d_fbip_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
				},
				[]any{alSym("hp-set"), alSym("nxt")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
					[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("k")},
					[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("v")},
					[]any{
						alSym("storex"),
						alSym("val"),
						[]any{alSym("i64->ptr"), alSym("r_src")},
						alSym("slot_idx"),
						8,
						16,
						[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 1}},
					},
					[]any{alSym("ret"), alSym("m")},
				},
			},
		},
	}}
}

// Part 25b of the Group B HAMT map routine bundle: frameless FBIP root/lvl2 split and lvl2 insert helpers.
// local
func xaAirRtW1dHamtPart25b() any {
	return []any{[]any{
		alSym("routine"),
		"rt_w1d_fbip_map_put_root_split_do",
		[]any{
			[]any{alSym("m"), alSym("val")},
			[]any{alSym("k"), alSym("val")},
			[]any{alSym("v"), alSym("val")},
			[]any{alSym("slot_idx"), alSym("i64")},
			[]any{alSym("i01"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("r_src"),
					alSym("i64"),
					[]any{
						alSym("-"),
						[]any{
							alSym("val->i64"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
								11,
							},
						},
						5,
					},
				},
				[]any{alSym("own_lo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 4}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("u<"), alSym("r_src"), alSym("own_lo")},
					[]any{alSym("u>="), alSym("r_src"), []any{alSym("tc-load"), alSym("nursery-end")}},
				},
				[]any{alSym("tailcall"), "rt_w1d_fbip_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 56}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
					[]any{alSym("tailcall"), "rt_w1d_fbip_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
				},
				[]any{alSym("hp-set"), alSym("nxt")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
					[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("k")},
					[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("v")},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 24, 8424},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("i0"), alSym("i64"), []any{alSym("and"), alSym("i01"), 31}},
							[]any{alSym("i1"), alSym("i64"), []any{alSym("shr"), alSym("i01"), 8}},
							[]any{
								alSym("bt"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("pp"),
							32,
							[]any{
								alSym("or"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("bt"), alSym("i0"), 4, 0},
								},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("bt"), alSym("i1"), 4, 0},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("old_el"),
									alSym("val"),
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), alSym("r_src")},
										alSym("slot_idx"),
										8,
										16,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("i0"), alSym("i1")},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("val"), alSym("pp"), 40, alSym("old_el")},
									[]any{
										alSym("store"),
										alSym("val"),
										alSym("pp"),
										48,
										[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 1}},
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("val"),
										alSym("pp"),
										40,
										[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 1}},
									},
									[]any{alSym("store"), alSym("val"), alSym("pp"), 48, alSym("old_el")},
								},
							},
						},
					},
					[]any{
						alSym("storex"),
						alSym("val"),
						[]any{alSym("i64->ptr"), alSym("r_src")},
						alSym("slot_idx"),
						8,
						16,
						[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 29}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
						3,
						[]any{
							alSym("+"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
								3,
							},
							1,
						},
					},
					[]any{alSym("ret"), alSym("m")},
				},
			},
		},
	}, []any{alSym("routine"), "rt_w1d_fbip_map_put_lvl2_ins", []any{
		[]any{alSym("m"), alSym("val")},
		[]any{alSym("k"), alSym("val")},
		[]any{alSym("v"), alSym("val")},
		[]any{alSym("slots"), alSym("i64")},
		[]any{alSym("nbmap"), alSym("i64")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("rw"),
				alSym("i64"),
				[]any{
					alSym("val->i64"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
						11,
					},
				},
			},
			[]any{
				alSym("cw"),
				alSym("i64"),
				[]any{
					alSym("val->i64"),
					[]any{
						alSym("loadx"),
						alSym("val"),
						[]any{alSym("i64->ptr"), alSym("rw")},
						[]any{alSym("and"), alSym("slots"), 255},
						8,
						11,
					},
				},
			},
			[]any{
				alSym("need"),
				alSym("i64"),
				[]any{
					alSym("+"),
					[]any{
						alSym("shr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, -5},
						8,
					},
					32,
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("u>"),
				[]any{alSym("+"), []any{alSym("hp-get")}, alSym("need")},
				[]any{alSym("hl-get")},
			},
			[]any{alSym("tailcall"), "rt_w1d_fbip_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
				[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
			},
			[]any{alSym("hp-set"), []any{alSym("+"), alSym("cur"), alSym("need")}},
			[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
			[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("k")},
			[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("v")},
			[]any{alSym("store"), alSym("i64"), alSym("pp"), 32, alSym("nbmap")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ch_p"), alSym("i64"), []any{alSym("+"), alSym("cur"), 24}},
					[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ch_p")}},
					[]any{alSym("new_totb"), alSym("i64"), []any{alSym("-"), alSym("need"), 24}},
					[]any{
						alSym("r_src"),
						alSym("i64"),
						[]any{
							alSym("-"),
							[]any{
								alSym("val->i64"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
									11,
								},
							},
							5,
						},
					},
					[]any{
						alSym("sp"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("-"),
								[]any{
									alSym("val->i64"),
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), alSym("r_src")},
										[]any{alSym("and"), alSym("slots"), 255},
										8,
										16,
									},
								},
								5,
							},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("dp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("new_totb"), 8}, 232},
				},
				[]any{
					alSym("storex"),
					alSym("val"),
					[]any{alSym("i64->ptr"), alSym("r_src")},
					[]any{alSym("and"), alSym("slots"), 255},
					8,
					16,
					[]any{alSym("i64->val"), []any{alSym("+"), alSym("ch_p"), 5}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
					3,
					[]any{
						alSym("+"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
							3,
						},
						1,
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("pre_b"),
							alSym("i64"),
							[]any{alSym("shl"), []any{alSym("shr"), alSym("slots"), 8}, 3},
						},
					},
					[]any{
						alSym("store"),
						alSym("val"),
						alSym("dp"),
						[]any{alSym("+"), 16, alSym("pre_b")},
						[]any{alSym("i64->val"), []any{alSym("-"), alSym("ch_p"), 23}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("pre_b"), 0},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("pre_b"), 32},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("off"), alSym("i64"), 16}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("off"), []any{alSym("-"), alSym("pre_b"), 16}},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("dp"),
										alSym("off"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("off")},
									},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("dp"),
										[]any{alSym("+"), alSym("off"), 16},
										[]any{
											alSym("vload"),
											[]any{alSym("vec"), alSym("i8"), 16},
											alSym("sp"),
											[]any{alSym("+"), alSym("off"), 16},
										},
									},
									[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), 32}},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("dp"),
									[]any{alSym("-"), alSym("pre_b"), 16},
									[]any{
										alSym("vload"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("sp"),
										[]any{alSym("-"), alSym("pre_b"), 16},
									},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("dp"),
									alSym("pre_b"),
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pre_b")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("pre_b"), 16},
								[]any{
									alSym("progn"),
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("dp"),
										16,
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 16},
									},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("dp"),
										alSym("pre_b"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pre_b")},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("dp"),
									16,
									[]any{alSym("load"), alSym("i64"), alSym("sp"), 16},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("tail_b"),
								alSym("i64"),
								[]any{alSym("-"), []any{alSym("-"), alSym("new_totb"), 24}, alSym("pre_b")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("tail_b"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("dt"),
										alSym("ptr"),
										[]any{alSym("ptr+"), alSym("dp"), []any{alSym("+"), 24, alSym("pre_b")}},
									},
									[]any{
										alSym("st"),
										alSym("ptr"),
										[]any{alSym("ptr+"), alSym("sp"), []any{alSym("+"), 16, alSym("pre_b")}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("tail_b"), 32},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("off"), alSym("i64"), 0}},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("off"), []any{alSym("-"), alSym("tail_b"), 32}},
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("dt"),
												alSym("off"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("st"), alSym("off")},
											},
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("dt"),
												[]any{alSym("+"), alSym("off"), 16},
												[]any{
													alSym("vload"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("st"),
													[]any{alSym("+"), alSym("off"), 16},
												},
											},
											[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), 32}},
										},
										[]any{
											alSym("vstore"),
											[]any{alSym("vec"), alSym("i8"), 16},
											alSym("dt"),
											[]any{alSym("-"), alSym("tail_b"), 32},
											[]any{
												alSym("vload"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("st"),
												[]any{alSym("-"), alSym("tail_b"), 32},
											},
										},
										[]any{
											alSym("vstore"),
											[]any{alSym("vec"), alSym("i8"), 16},
											alSym("dt"),
											[]any{alSym("-"), alSym("tail_b"), 16},
											[]any{
												alSym("vload"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("st"),
												[]any{alSym("-"), alSym("tail_b"), 16},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("tail_b"), 16},
										[]any{
											alSym("progn"),
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("dt"),
												0,
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("st"), 0},
											},
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("dt"),
												[]any{alSym("-"), alSym("tail_b"), 16},
												[]any{
													alSym("vload"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("st"),
													[]any{alSym("-"), alSym("tail_b"), 16},
												},
											},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("dt"),
											0,
											[]any{alSym("load"), alSym("i64"), alSym("st"), 0},
										},
									},
								},
							},
						},
					},
				},
				[]any{alSym("ret"), alSym("m")},
			},
		},
	}}}
}

// Part 25c of the Group B HAMT map routine bundle: frameless FBIP lvl2 split-do & lvl2 probes.
// local
func xaAirRtW1dHamtPart25c() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_fbip_map_put_lvl2_split_do",
			[]any{
				[]any{alSym("m"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("slots"), alSym("i64")},
				[]any{alSym("i01"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("rw"),
						alSym("i64"),
						[]any{
							alSym("val->i64"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
								11,
							},
						},
					},
					[]any{
						alSym("c_src"),
						alSym("i64"),
						[]any{
							alSym("-"),
							[]any{
								alSym("val->i64"),
								[]any{
									alSym("loadx"),
									alSym("val"),
									[]any{alSym("i64->ptr"), alSym("rw")},
									[]any{alSym("and"), alSym("slots"), 255},
									8,
									11,
								},
							},
							5,
						},
					},
					[]any{alSym("own_lo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 4}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u<"), alSym("c_src"), alSym("own_lo")},
						[]any{alSym("u>="), alSym("c_src"), []any{alSym("tc-load"), alSym("nursery-end")}},
					},
					[]any{alSym("tailcall"), "rt_w1d_fbip_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 56}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
						[]any{alSym("tailcall"), "rt_w1d_fbip_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
					},
					[]any{alSym("hp-set"), alSym("nxt")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
						[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("k")},
						[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("v")},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 24, 8424},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("i0"), alSym("i64"), []any{alSym("and"), alSym("i01"), 31}},
								[]any{alSym("i1"), alSym("i64"), []any{alSym("shr"), alSym("i01"), 8}},
								[]any{
									alSym("bt"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("pp"),
								32,
								[]any{
									alSym("or"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i32"), alSym("bt"), alSym("i0"), 4, 0},
									},
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i32"), alSym("bt"), alSym("i1"), 4, 0},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("c_slot"), alSym("i64"), []any{alSym("shr"), alSym("slots"), 8}},
									[]any{
										alSym("old_cel"),
										alSym("val"),
										[]any{
											alSym("loadx"),
											alSym("val"),
											[]any{alSym("i64->ptr"), alSym("c_src")},
											alSym("c_slot"),
											8,
											16,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("i0"), alSym("i1")},
									[]any{
										alSym("progn"),
										[]any{alSym("store"), alSym("val"), alSym("pp"), 40, alSym("old_cel")},
										[]any{
											alSym("store"),
											alSym("val"),
											alSym("pp"),
											48,
											[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 1}},
										},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("val"),
											alSym("pp"),
											40,
											[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 1}},
										},
										[]any{alSym("store"), alSym("val"), alSym("pp"), 48, alSym("old_cel")},
									},
								},
								[]any{
									alSym("storex"),
									alSym("val"),
									[]any{alSym("i64->ptr"), alSym("c_src")},
									alSym("c_slot"),
									8,
									16,
									[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 29}},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
							3,
							[]any{
								alSym("+"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
									3,
								},
								1,
							},
						},
						[]any{alSym("ret"), alSym("m")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_fbip_map_put_lvl2_upd",
			[]any{
				[]any{alSym("m"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("slots"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("rw"),
						alSym("i64"),
						[]any{
							alSym("val->i64"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
								11,
							},
						},
					},
					[]any{
						alSym("c_src"),
						alSym("i64"),
						[]any{
							alSym("-"),
							[]any{
								alSym("val->i64"),
								[]any{
									alSym("loadx"),
									alSym("val"),
									[]any{alSym("i64->ptr"), alSym("rw")},
									[]any{alSym("and"), alSym("slots"), 255},
									8,
									11,
								},
							},
							5,
						},
					},
					[]any{alSym("own_lo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 4}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u<"), alSym("c_src"), alSym("own_lo")},
						[]any{alSym("u>="), alSym("c_src"), []any{alSym("tc-load"), alSym("nursery-end")}},
					},
					[]any{alSym("tailcall"), "rt_w1d_fbip_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 24}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
						[]any{alSym("tailcall"), "rt_w1d_fbip_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
					},
					[]any{alSym("hp-set"), alSym("nxt")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
						[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("k")},
						[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("v")},
						[]any{
							alSym("storex"),
							alSym("val"),
							[]any{alSym("i64->ptr"), alSym("c_src")},
							[]any{alSym("shr"), alSym("slots"), 8},
							8,
							16,
							[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 1}},
						},
						[]any{alSym("ret"), alSym("m")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_fbip_map_put_lvl2",
			[]any{
				[]any{alSym("m"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("r_slot"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("c_src"),
						alSym("i64"),
						[]any{
							alSym("-"),
							[]any{
								alSym("val->i64"),
								[]any{
									alSym("loadx"),
									alSym("val"),
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("val->i64"),
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
												11,
											},
										},
									},
									alSym("r_slot"),
									8,
									11,
								},
							},
							5,
						},
					},
					[]any{
						alSym("bm"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c_src")}, 8},
					},
					[]any{
						alSym("bit"),
						alSym("i64"),
						[]any{alSym("shl"), 1, []any{alSym("and"), []any{alSym("shr"), alSym("h"), 5}, 31}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("r_src"),
								alSym("i64"),
								[]any{
									alSym("-"),
									[]any{
										alSym("val->i64"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
											11,
										},
									},
									5,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u>="), alSym("r_src"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 4}},
								[]any{alSym("u<"), alSym("r_src"), []any{alSym("tc-load"), alSym("nursery-end")}},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_fbip_map_put_lvl2_ins",
								alSym("m"),
								alSym("k"),
								alSym("v"),
								[]any{
									alSym("or"),
									alSym("r_slot"),
									[]any{
										alSym("shl"),
										[]any{alSym("popcnt"), []any{alSym("and"), alSym("bm"), []any{alSym("-"), alSym("bit"), 1}}},
										8,
									},
								},
								[]any{alSym("or"), alSym("bm"), alSym("bit")},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_fbip_map_put_h",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("h"),
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("c_slot"),
							alSym("i64"),
							[]any{alSym("popcnt"), []any{alSym("and"), alSym("bm"), []any{alSym("-"), alSym("bit"), 1}}},
						},
						[]any{
							alSym("cel"),
							alSym("val"),
							[]any{
								alSym("loadx"),
								alSym("val"),
								[]any{alSym("i64->ptr"), alSym("c_src")},
								alSym("c_slot"),
								8,
								16,
							},
						},
						[]any{alSym("cew"), alSym("i64"), []any{alSym("val->i64"), alSym("cel")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("cew"), 4}, 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("val->i64"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cew")}, 7},
								},
								[]any{alSym("val->i64"), alSym("k")},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("val->i64"),
											[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cew")}, 15},
										},
										[]any{alSym("val->i64"), alSym("v")},
									},
									[]any{alSym("ret"), alSym("m")},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("cel_i"), alSym("i64"), []any{alSym("-"), alSym("cew"), 1}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("u>="), alSym("cel_i"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 4}},
											[]any{alSym("u<"), alSym("cel_i"), []any{alSym("tc-load"), alSym("nursery-end")}},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("cel_i")}, 16, alSym("v")},
											[]any{alSym("ret"), alSym("m")},
										},
									},
									[]any{
										alSym("tailcall"),
										"rt_w1d_fbip_map_put_lvl2_upd",
										alSym("m"),
										alSym("k"),
										alSym("v"),
										[]any{alSym("or"), alSym("r_slot"), []any{alSym("shl"), alSym("c_slot"), 8}},
									},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_map_put_lvl2_split",
								alSym("m"),
								alSym("k"),
								alSym("v"),
								alSym("h"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), alSym("r_slot"), []any{alSym("shl"), alSym("c_slot"), 8}},
									65536,
								},
							},
						},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_fbip_map_put_h",
					alSym("m"),
					alSym("k"),
					alSym("v"),
					alSym("h"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_fbip_map_put_str_lvl2",
			[]any{
				[]any{alSym("m"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("r_slot"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("c_src"),
						alSym("i64"),
						[]any{
							alSym("-"),
							[]any{
								alSym("val->i64"),
								[]any{
									alSym("loadx"),
									alSym("val"),
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("val->i64"),
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
												11,
											},
										},
									},
									alSym("r_slot"),
									8,
									11,
								},
							},
							5,
						},
					},
					[]any{
						alSym("bm"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c_src")}, 8},
					},
					[]any{
						alSym("bit"),
						alSym("i64"),
						[]any{alSym("shl"), 1, []any{alSym("and"), []any{alSym("shr"), alSym("h"), 5}, 31}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("r_src"),
								alSym("i64"),
								[]any{
									alSym("-"),
									[]any{
										alSym("val->i64"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
											11,
										},
									},
									5,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u>="), alSym("r_src"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 4}},
								[]any{alSym("u<"), alSym("r_src"), []any{alSym("tc-load"), alSym("nursery-end")}},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_fbip_map_put_lvl2_ins",
								alSym("m"),
								alSym("k"),
								alSym("v"),
								[]any{
									alSym("or"),
									alSym("r_slot"),
									[]any{
										alSym("shl"),
										[]any{alSym("popcnt"), []any{alSym("and"), alSym("bm"), []any{alSym("-"), alSym("bit"), 1}}},
										8,
									},
								},
								[]any{alSym("or"), alSym("bm"), alSym("bit")},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_fbip_map_put_h",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("h"),
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("c_slot"),
							alSym("i64"),
							[]any{alSym("popcnt"), []any{alSym("and"), alSym("bm"), []any{alSym("-"), alSym("bit"), 1}}},
						},
						[]any{
							alSym("cel"),
							alSym("val"),
							[]any{
								alSym("loadx"),
								alSym("val"),
								[]any{alSym("i64->ptr"), alSym("c_src")},
								alSym("c_slot"),
								8,
								16,
							},
						},
						[]any{alSym("cew"), alSym("i64"), []any{alSym("val->i64"), alSym("cel")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("cew"), 4}, 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("val->i64"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cew")}, 7},
								},
								[]any{alSym("val->i64"), alSym("k")},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("val->i64"),
											[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cew")}, 15},
										},
										[]any{alSym("val->i64"), alSym("v")},
									},
									[]any{alSym("ret"), alSym("m")},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("cel_i"), alSym("i64"), []any{alSym("-"), alSym("cew"), 1}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("u>="), alSym("cel_i"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 4}},
											[]any{alSym("u<"), alSym("cel_i"), []any{alSym("tc-load"), alSym("nursery-end")}},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("cel_i")}, 16, alSym("v")},
											[]any{alSym("ret"), alSym("m")},
										},
									},
									[]any{
										alSym("tailcall"),
										"rt_w1d_fbip_map_put_lvl2_upd",
										alSym("m"),
										alSym("k"),
										alSym("v"),
										[]any{alSym("or"), alSym("r_slot"), []any{alSym("shl"), alSym("c_slot"), 8}},
									},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_map_put_str_leaf_lvl2",
								alSym("m"),
								alSym("k"),
								alSym("v"),
								alSym("h"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), alSym("r_slot"), []any{alSym("shl"), alSym("c_slot"), 8}},
									65536,
								},
								alSym("cel"),
							},
						},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_fbip_map_put_h",
					alSym("m"),
					alSym("k"),
					alSym("v"),
					alSym("h"),
				},
			},
		},
	}
}

// Part 25 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_fbip_map_put_h` .. `rt_w1d_fbip_map_put_str_long` (4 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart25() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_fbip_map_put_h",
			[]any{
				[]any{alSym("m"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("h"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("root"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}},
							16,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("val->i64"), alSym("root")}, 7},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("pr"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("k"), alSym("v")}},
							[]any{
								alSym("hn"),
								alSym("val"),
								[]any{
									alSym("call"),
									"rt_w1d_hnode_mk1",
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("loadx"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
											[]any{alSym("and"), alSym("h"), 31},
											4,
											0,
										},
									},
									alSym("pr"),
								},
							},
							[]any{alSym("ns1"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("ab1"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
							[]any{alSym("ne1"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
							[]any{
								alSym("lo1"),
								alSym("i64"),
								[]any{
									alSym("select"),
									[]any{alSym("u<"), alSym("ns1"), alSym("ab1")},
									alSym("ab1"),
									alSym("ns1"),
								},
							},
							[]any{alSym("m_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u>="), alSym("m_i"), alSym("lo1")},
								[]any{alSym("u<"), alSym("m_i"), alSym("ne1")},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m_i")}, 8, 1},
								[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("m_i")}, 16, alSym("hn")},
								[]any{alSym("ret"), alSym("m")},
							},
						},
						[]any{alSym("tailcall"), "rt_w1d_map_alloc", 1, alSym("hn")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("own_lo"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}, 1},
						},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("nroot"), alSym("val")}, []any{alSym("added"), alSym("i64")}},
						[]any{
							alSym("call"),
							"rt_w1d_fbip_hnode_put",
							alSym("root"),
							alSym("h"),
							0,
							alSym("k"),
							alSym("v"),
							alSym("own_lo"),
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("=="),
									[]any{alSym("val->i64"), alSym("nroot")},
									[]any{alSym("val->i64"), alSym("root")},
								},
								[]any{alSym("=="), alSym("added"), 0},
							},
							[]any{alSym("ret"), alSym("m")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("m_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}},
								[]any{
									alSym("cnt"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m_i")}, 8},
								},
								[]any{alSym("ns1"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
								[]any{alSym("ab1"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
								[]any{alSym("ne1"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
								[]any{
									alSym("lo1"),
									alSym("i64"),
									[]any{
										alSym("select"),
										[]any{alSym("u<"), alSym("ns1"), alSym("ab1")},
										alSym("ab1"),
										alSym("ns1"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("u>="), alSym("m_i"), alSym("lo1")},
									[]any{alSym("u<"), alSym("m_i"), alSym("ne1")},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("m_i")},
										8,
										[]any{alSym("+"), alSym("cnt"), alSym("added")},
									},
									[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("m_i")}, 16, alSym("nroot")},
									[]any{alSym("ret"), alSym("m")},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_map_alloc",
								[]any{alSym("+"), alSym("cnt"), alSym("added")},
								alSym("nroot"),
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_fbip_map_put_slow",
			[]any{
				[]any{alSym("m"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("h"), alSym("i64"), []any{alSym("call"), "rt_val_hash", alSym("k")}}},
				[]any{
					alSym("tailcall"),
					"rt_w1d_fbip_map_put_h",
					alSym("m"),
					alSym("k"),
					alSym("v"),
					alSym("h"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_fbip_map_put_str_h",
			[]any{
				[]any{alSym("m"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("h"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("root"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m")}},
							11,
						},
					},
					[]any{
						alSym("bt"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("val->i64"), alSym("root")}, 7},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
							[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 48}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<="), alSym("nxt"), []any{alSym("hl-get")}},
							[]any{
								alSym("progn"),
								[]any{alSym("hp-set"), alSym("nxt")},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("p0"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
										[]any{
											alSym("mp"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}},
										},
									},
									[]any{alSym("store"), alSym("i64"), alSym("p0"), 0, 6152},
									[]any{alSym("store"), alSym("val"), alSym("p0"), 8, alSym("k")},
									[]any{alSym("store"), alSym("val"), alSym("p0"), 16, alSym("v")},
									[]any{alSym("store"), alSym("i64"), alSym("p0"), 24, 6376},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("p0"),
										32,
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
										},
									},
									[]any{
										alSym("store"),
										alSym("val"),
										alSym("p0"),
										40,
										[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 1}},
									},
									[]any{alSym("store"), alSym("i64"), alSym("mp"), 8, 1},
									[]any{
										alSym("store"),
										alSym("val"),
										alSym("mp"),
										16,
										[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 29}},
									},
									[]any{alSym("ret"), alSym("m")},
								},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_fbip_map_put_h",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("h"),
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("cp"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("root")}, 5}},
						},
						[]any{alSym("bm"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
						[]any{
							alSym("bit"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
							},
						},
						[]any{
							alSym("slot_idx"),
							alSym("i64"),
							[]any{alSym("popcnt"), []any{alSym("and"), alSym("bm"), []any{alSym("-"), alSym("bit"), 1}}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
						[]any{
							alSym("tailcall"),
							"rt_w1d_fbip_map_put_root_ins",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("slot_idx"),
							[]any{alSym("or"), alSym("bm"), alSym("bit")},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("el"),
								alSym("val"),
								[]any{alSym("loadx"), alSym("val"), alSym("cp"), alSym("slot_idx"), 8, 16},
							},
							[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("ew"), 4}, 0},
							[]any{
								alSym("tailcall"),
								"rt_w1d_fbip_map_put_str_lvl2",
								alSym("m"),
								alSym("k"),
								alSym("v"),
								alSym("h"),
								alSym("slot_idx"),
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("val->i64"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
								},
								[]any{alSym("val->i64"), alSym("k")},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("val->i64"),
											[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
										},
										[]any{alSym("val->i64"), alSym("v")},
									},
									[]any{alSym("ret"), alSym("m")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("el_i"), alSym("i64"), []any{alSym("-"), alSym("ew"), 1}},
										[]any{alSym("own_lo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 4}},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("u>="), alSym("el_i"), alSym("own_lo")},
											[]any{alSym("u<"), alSym("el_i"), []any{alSym("tc-load"), alSym("nursery-end")}},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("el_i")}, 16, alSym("v")},
											[]any{alSym("ret"), alSym("m")},
										},
									},
									[]any{
										alSym("tailcall"),
										"rt_w1d_fbip_map_put_root_upd",
										alSym("m"),
										alSym("k"),
										alSym("v"),
										alSym("slot_idx"),
									},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_map_put_str_leaf_root",
								alSym("m"),
								alSym("k"),
								alSym("v"),
								alSym("h"),
								[]any{alSym("or"), alSym("slot_idx"), 65536},
								alSym("el"),
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_fbip_map_put_str_long",
			[]any{
				[]any{alSym("m"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
					[]any{
						alSym("h"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_w1d_hash_bytes_raw",
							[]any{alSym("+"), alSym("kw"), 14},
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 6},
						},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_fbip_map_put_str_h",
					alSym("m"),
					alSym("k"),
					alSym("v"),
					alSym("h"),
				},
			},
		},
	}
}

// Part 26a of the Group B HAMT map routine bundle: `rt_w1d_fbip_map_put_str_mid` and `rt_w1d_fbip_map_put_str`.
// local
func xaAirRtW1dHamtPart26a() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_fbip_map_put_str_mid",
			[]any{
				[]any{alSym("m"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("slen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
					[]any{
						alSym("seed"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
							0,
						},
					},
					[]any{
						alSym("sn"),
						alSym("i64"),
						[]any{alSym("*"), []any{alSym("xor"), alSym("seed"), alSym("slen")}, -1800455987208640293},
					},
					[]any{
						alSym("a0"),
						alSym("i64"),
						[]any{
							alSym("xor"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
							alSym("seed"),
						},
					},
					[]any{
						alSym("b0"),
						alSym("i64"),
						[]any{
							alSym("xor"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 22},
							alSym("sn"),
						},
					},
					[]any{
						alSym("h0"),
						alSym("i64"),
						[]any{
							alSym("xor"),
							[]any{alSym("*"), alSym("a0"), alSym("b0")},
							[]any{alSym("umulh"), alSym("a0"), alSym("b0")},
						},
					},
					[]any{
						alSym("a1"),
						alSym("i64"),
						[]any{
							alSym("xor"),
							[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, -2},
							alSym("h0"),
						},
					},
					[]any{
						alSym("b1"),
						alSym("i64"),
						[]any{
							alSym("xor"),
							[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 6},
							alSym("sn"),
						},
					},
					[]any{
						alSym("h"),
						alSym("i64"),
						[]any{
							alSym("xor"),
							[]any{alSym("*"), alSym("a1"), alSym("b1")},
							[]any{alSym("umulh"), alSym("a1"), alSym("b1")},
						},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_fbip_map_put_str_h",
					alSym("m"),
					alSym("k"),
					alSym("v"),
					alSym("h"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_fbip_map_put_str",
			[]any{
				[]any{alSym("m"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 6},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("slen"), 16},
					[]any{
						alSym("if"),
						[]any{alSym("u<="), alSym("slen"), 32},
						[]any{
							alSym("tailcall"),
							"rt_w1d_fbip_map_put_str_mid",
							alSym("m"),
							alSym("k"),
							alSym("v"),
							alSym("slen"),
						},
						[]any{alSym("tailcall"), "rt_w1d_fbip_map_put_str_long", alSym("m"), alSym("k"), alSym("v")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("seed"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
								0,
							},
						},
						[]any{
							alSym("sn"),
							alSym("i64"),
							[]any{alSym("*"), []any{alSym("xor"), alSym("seed"), alSym("slen")}, -1800455987208640293},
						},
						[]any{alSym("h"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("slen"), 8},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("a"),
									alSym("i64"),
									[]any{
										alSym("xor"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
										alSym("seed"),
									},
								},
								[]any{
									alSym("b"),
									alSym("i64"),
									[]any{
										alSym("xor"),
										[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 6},
										alSym("sn"),
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("h"),
								[]any{
									alSym("xor"),
									[]any{alSym("*"), alSym("a"), alSym("b")},
									[]any{alSym("umulh"), alSym("a"), alSym("b")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("slen"), 4},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("a"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
											},
											alSym("seed"),
										},
									},
									[]any{
										alSym("b"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 10},
											},
											alSym("sn"),
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("h"),
									[]any{
										alSym("xor"),
										[]any{alSym("*"), alSym("a"), alSym("b")},
										[]any{alSym("umulh"), alSym("a"), alSym("b")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("slen"), 0},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("w"),
											alSym("i64"),
											[]any{
												alSym("or"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
												},
												[]any{
													alSym("or"),
													[]any{
														alSym("shl"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("loadx"),
																alSym("i8"),
																[]any{alSym("i64->ptr"), alSym("kw")},
																[]any{alSym("shr"), alSym("slen"), 1},
																1,
																14,
															},
														},
														8,
													},
													[]any{
														alSym("shl"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 13},
														},
														16,
													},
												},
											},
										},
										[]any{alSym("a"), alSym("i64"), []any{alSym("xor"), alSym("w"), alSym("seed")}},
									},
									[]any{
										alSym("set!"),
										alSym("h"),
										[]any{
											alSym("xor"),
											[]any{alSym("*"), alSym("a"), alSym("sn")},
											[]any{alSym("umulh"), alSym("a"), alSym("sn")},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("h"),
									[]any{
										alSym("xor"),
										[]any{alSym("*"), alSym("seed"), alSym("sn")},
										[]any{alSym("umulh"), alSym("seed"), alSym("sn")},
									},
								},
							},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_fbip_map_put_str_h",
						alSym("m"),
						alSym("k"),
						alSym("v"),
						alSym("h"),
					},
				},
			},
		},
	}
}

// Part 26 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_fbip_map_put`, verbatim in template order.
// local
func xaAirRtW1dHamtPart26() any {
	return []any{[]any{alSym("routine"), "rt_fbip_map_put", []any{
		[]any{alSym("m"), alSym("val")},
		[]any{alSym("k"), alSym("val")},
		[]any{alSym("v"), alSym("val")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("if"),
		[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
		[]any{alSym("tailcall"), "rt_b_map_put", alSym("m"), alSym("k"), alSym("v")},
	}, []any{
		alSym("let"),
		[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("m")}}},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
			[]any{alSym("tailcall"), "rt_w1d_err_not_map_val"},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
				6312,
			},
			[]any{alSym("tailcall"), "rt_w1d_err_not_map_val"},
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
				[]any{alSym("tailcall"), "rt_b_map_put", alSym("m"), alSym("k"), alSym("v")},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
				[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("kw"), 7}},
				[]any{alSym("h"), alSym("i64"), 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 2},
				[]any{alSym("tailcall"), "rt_w1d_fbip_map_put_str", alSym("m"), alSym("k"), alSym("v")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("root"),
						alSym("val"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("w")}, 11},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 3},
					[]any{
						alSym("set!"),
						alSym("h"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 13},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<="), []any{alSym("and"), []any{alSym("+"), alSym("kw"), 1}, 7}, 1},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("seed"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
										0,
									},
								},
								[]any{alSym("x"), alSym("i64"), []any{alSym("xor"), alSym("kw"), alSym("seed")}},
								[]any{
									alSym("y"),
									alSym("i64"),
									[]any{
										alSym("*"),
										[]any{alSym("xor"), alSym("x"), []any{alSym("shr"), alSym("x"), 30}},
										-4658895280553007687,
									},
								},
								[]any{
									alSym("z"),
									alSym("i64"),
									[]any{
										alSym("*"),
										[]any{alSym("xor"), alSym("y"), []any{alSym("shr"), alSym("y"), 27}},
										-7723592293110705685,
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("h"),
								[]any{alSym("xor"), alSym("z"), []any{alSym("shr"), alSym("z"), 31}},
							},
						},
						[]any{alSym("tailcall"), "rt_w1d_fbip_map_put_slow", alSym("m"), alSym("k"), alSym("v")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("bt"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("val->i64"), alSym("root")}, 7},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
								[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 48}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<="), alSym("nxt"), []any{alSym("hl-get")}},
								[]any{
									alSym("progn"),
									[]any{alSym("hp-set"), alSym("nxt")},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("p0"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
										[]any{alSym("store"), alSym("i64"), alSym("p0"), 0, 6152},
										[]any{alSym("store"), alSym("val"), alSym("p0"), 8, alSym("k")},
										[]any{alSym("store"), alSym("val"), alSym("p0"), 16, alSym("v")},
										[]any{alSym("store"), alSym("i64"), alSym("p0"), 24, 6376},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("p0"),
											32,
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
											},
										},
										[]any{
											alSym("store"),
											alSym("val"),
											alSym("p0"),
											40,
											[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 1}},
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 3, 1},
										[]any{
											alSym("store"),
											alSym("val"),
											[]any{alSym("i64->ptr"), alSym("w")},
											11,
											[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 29}},
										},
										[]any{alSym("ret"), alSym("m")},
									},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_fbip_map_put_h",
								alSym("m"),
								alSym("k"),
								alSym("v"),
								alSym("h"),
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("cp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("root")}, 5}},
							},
							[]any{alSym("bm"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
							[]any{
								alSym("bit"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
								},
							},
							[]any{
								alSym("slot_idx"),
								alSym("i64"),
								[]any{alSym("popcnt"), []any{alSym("and"), alSym("bm"), []any{alSym("-"), alSym("bit"), 1}}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
							[]any{
								alSym("tailcall"),
								"rt_w1d_fbip_map_put_root_ins",
								alSym("m"),
								alSym("k"),
								alSym("v"),
								alSym("slot_idx"),
								[]any{alSym("or"), alSym("bm"), alSym("bit")},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("el"),
									alSym("val"),
									[]any{alSym("loadx"), alSym("val"), alSym("cp"), alSym("slot_idx"), 8, 16},
								},
								[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("ew"), 4}, 0},
								[]any{
									alSym("tailcall"),
									"rt_w1d_fbip_map_put_lvl2",
									alSym("m"),
									alSym("k"),
									alSym("v"),
									alSym("h"),
									alSym("slot_idx"),
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("val->i64"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
									},
									alSym("kw"),
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{
												alSym("val->i64"),
												[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
											},
											[]any{alSym("val->i64"), alSym("v")},
										},
										[]any{alSym("ret"), alSym("m")},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("el_i"), alSym("i64"), []any{alSym("-"), alSym("ew"), 1}},
											[]any{alSym("own_lo"), alSym("i64"), []any{alSym("-"), alSym("w"), 4}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("u>="), alSym("el_i"), alSym("own_lo")},
												[]any{alSym("u<"), alSym("el_i"), []any{alSym("tc-load"), alSym("nursery-end")}},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("el_i")}, 16, alSym("v")},
												[]any{alSym("ret"), alSym("m")},
											},
										},
										[]any{
											alSym("tailcall"),
											"rt_w1d_fbip_map_put_root_upd",
											alSym("m"),
											alSym("k"),
											alSym("v"),
											alSym("slot_idx"),
										},
									},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_map_put_root_split",
									alSym("m"),
									alSym("k"),
									alSym("v"),
									alSym("h"),
									[]any{alSym("or"), alSym("slot_idx"), 65536},
								},
							},
						},
					},
				},
			},
		},
	}}}
}

// Part 27 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_hnode_del` .. `rt_b_map_del` (4 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart27() any {
	return []any{[]any{alSym("routine"), "rt_w1d_hnode_del", []any{
		[]any{alSym("hn"), alSym("val")},
		[]any{alSym("h_rem"), alSym("i64")},
		[]any{alSym("depth"), alSym("i64")},
		[]any{alSym("k"), alSym("val")},
	}, alSym("->"), []any{alSym("val"), alSym("i64")}, []any{
		alSym("let"),
		[]any{
			[]any{
				alSym("bm"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
					8,
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("hdr"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
							0,
						},
					},
					[]any{
						alSym("ns"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 16}, 3},
					},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("ns")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("pr"),
								alSym("val"),
								[]any{
									alSym("loadx"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
									alSym("i"),
									8,
									16,
								},
							},
							[]any{
								alSym("pk"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pr")}, 1}},
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("call"), "rt_w1d_key_eq", alSym("pk"), alSym("k")}, 0},
							[]any{
								alSym("progn"),
								[]any{alSym("if"), []any{alSym("<="), alSym("ns"), 1}, []any{alSym("ret"), []any{nil}, 1}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("ns"), 2},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("other_idx"),
												alSym("i64"),
												[]any{alSym("if"), []any{alSym("=="), alSym("i"), 0}, 1, 0},
											},
										},
										[]any{
											alSym("ret"),
											[]any{
												alSym("loadx"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
												alSym("other_idx"),
												8,
												16,
											},
											1,
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("nhn"),
											alSym("val"),
											[]any{alSym("call"), "rt_w1d_hnode_remove", alSym("hn"), alSym("i"), 4294967296},
										},
									},
									[]any{alSym("ret"), alSym("nhn"), 1},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), alSym("hn"), 0},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("bit"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{
							alSym("loadx"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
							[]any{alSym("and"), alSym("h_rem"), 31},
							4,
							0,
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
				[]any{alSym("ret"), alSym("hn"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("slot_idx"),
						alSym("i64"),
						[]any{alSym("popcnt"), []any{alSym("and"), alSym("bm"), []any{alSym("-"), alSym("bit"), 1}}},
					},
					[]any{
						alSym("hdr"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
							0,
						},
					},
					[]any{
						alSym("ns"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 16}, 3},
					},
					[]any{
						alSym("el"),
						alSym("val"),
						[]any{
							alSym("loadx"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
							alSym("slot_idx"),
							8,
							16,
						},
					},
					[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("pk"),
								alSym("val"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
							},
							[]any{alSym("pkw"), alSym("i64"), []any{alSym("val->i64"), alSym("pk")}},
							[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
							[]any{alSym("ktg"), alSym("i64"), []any{alSym("and"), alSym("kw"), 7}},
							[]any{alSym("matched"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("ktg"), 3},
								[]any{alSym("=="), alSym("ktg"), 0},
								[]any{alSym("=="), alSym("ktg"), 7},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("pkw"), alSym("kw")},
								[]any{alSym("set!"), alSym("matched"), 1},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("ktg"), 2},
									[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("pkw"), alSym("kw")},
									[]any{alSym("set!"), alSym("matched"), 1},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("pkw"), 7}, 2},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("kl"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 6},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("=="),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 6},
													alSym("kl"),
												},
												[]any{
													alSym("set!"),
													alSym("matched"),
													[]any{
														alSym("call"),
														"rt_w1d_eq_bytes_raw",
														[]any{alSym("+"), alSym("pkw"), 14},
														alSym("kl"),
														[]any{alSym("+"), alSym("kw"), 14},
														alSym("kl"),
													},
												},
											},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("matched"),
									[]any{alSym("call"), "rt_w1d_key_eq_rem", alSym("pk"), alSym("k"), 1025, -1},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("matched"), 1},
							[]any{
								alSym("progn"),
								[]any{alSym("if"), []any{alSym("<="), alSym("ns"), 1}, []any{alSym("ret"), []any{nil}, 1}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("ns"), 2},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("other_idx"),
												alSym("i64"),
												[]any{alSym("if"), []any{alSym("=="), alSym("slot_idx"), 0}, 1, 0},
											},
											[]any{
												alSym("rem"),
												alSym("val"),
												[]any{
													alSym("loadx"),
													alSym("val"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
													alSym("other_idx"),
													8,
													16,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("rem")}, 7}, 1},
											[]any{alSym("ret"), alSym("rem"), 1},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("nhn"),
											alSym("val"),
											[]any{
												alSym("call"),
												"rt_w1d_hnode_remove",
												alSym("hn"),
												alSym("slot_idx"),
												[]any{alSym("xor"), alSym("bm"), alSym("bit")},
											},
										},
									},
									[]any{alSym("ret"), alSym("nhn"), 1},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("matched"), 2},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("depth"), 64},
										[]any{alSym("shr"), []any{alSym("call"), "rt_val_hash", alSym("pk")}, alSym("depth")},
										0,
									},
									alSym("h_rem"),
								},
								[]any{alSym("call-void"), "rt_err_depth"},
							},
						},
						[]any{alSym("ret"), alSym("hn"), 0},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("nc"), alSym("val")}, []any{alSym("deld"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_w1d_hnode_del",
						alSym("el"),
						[]any{alSym("shr"), alSym("h_rem"), 5},
						[]any{alSym("+"), alSym("depth"), 5},
						alSym("k"),
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("deld"), 0}, []any{alSym("ret"), alSym("hn"), 0}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("val->i64"), alSym("nc")}, 7},
						[]any{
							alSym("progn"),
							[]any{alSym("if"), []any{alSym("<="), alSym("ns"), 1}, []any{alSym("ret"), []any{nil}, 1}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ns"), 2},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("other_idx"),
											alSym("i64"),
											[]any{alSym("if"), []any{alSym("=="), alSym("slot_idx"), 0}, 1, 0},
										},
										[]any{
											alSym("rem"),
											alSym("val"),
											[]any{
												alSym("loadx"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
												alSym("other_idx"),
												8,
												16,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("rem")}, 7}, 1},
										[]any{alSym("ret"), alSym("rem"), 1},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("nhn"),
										alSym("val"),
										[]any{
											alSym("call"),
											"rt_w1d_hnode_remove",
											alSym("hn"),
											alSym("slot_idx"),
											[]any{alSym("xor"), alSym("bm"), alSym("bit")},
										},
									},
								},
								[]any{alSym("ret"), alSym("nhn"), 1},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("ns"), 1},
							[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("nc")}, 7}, 1},
						},
						[]any{alSym("ret"), alSym("nc"), 1},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nhn"),
								alSym("val"),
								[]any{alSym("call"), "rt_w1d_hnode_replace", alSym("hn"), alSym("slot_idx"), alSym("nc")},
							},
						},
						[]any{alSym("ret"), alSym("nhn"), 1},
					},
				},
			},
		},
	}}, []any{
		alSym("routine"),
		"rt_w1d_map_del_h",
		[]any{
			[]any{alSym("m"), alSym("val")},
			[]any{alSym("h"), alSym("i64")},
			[]any{alSym("k"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("root"),
					alSym("val"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}},
						16,
					},
				},
			},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("nroot"), alSym("val")}, []any{alSym("deld"), alSym("i64")}},
				[]any{alSym("call"), "rt_w1d_hnode_del", alSym("root"), alSym("h"), 0, alSym("k")},
				[]any{alSym("if"), []any{alSym("=="), alSym("deld"), 0}, []any{alSym("ret"), alSym("m")}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("val->i64"), alSym("nroot")}, 7},
					[]any{alSym("tailcall"), "rt_b_make_map"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("nroot")}, 7}, 1},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("hk"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_val_hash",
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nroot")}, 1}},
										8,
									},
								},
							},
							[]any{
								alSym("wrapped"),
								alSym("val"),
								[]any{
									alSym("call"),
									"rt_w1d_hnode_mk1",
									[]any{alSym("shl"), 1, []any{alSym("and"), alSym("hk"), 31}},
									alSym("nroot"),
								},
							},
							[]any{
								alSym("cnt"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}},
									8,
								},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_map_alloc",
							[]any{alSym("-"), alSym("cnt"), 1},
							alSym("wrapped"),
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cnt"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}},
								8,
							},
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_map_alloc", []any{alSym("-"), alSym("cnt"), 1}, alSym("nroot")},
				},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_w1d_map_del_slow",
		[]any{[]any{alSym("m"), alSym("val")}, []any{alSym("k"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("h"), alSym("i64"), []any{alSym("call"), "rt_val_hash", alSym("k")}}},
			[]any{alSym("tailcall"), "rt_w1d_map_del_h", alSym("m"), alSym("h"), alSym("k")},
		},
	}, []any{
		alSym("routine"),
		"rt_b_map_del",
		[]any{[]any{alSym("m"), alSym("val")}, []any{alSym("k"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("m")}}},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
				[]any{alSym("tailcall"), "rt_w1d_err_not_map_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("mp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("mp"), 0}, 6312},
					[]any{alSym("tailcall"), "rt_w1d_err_not_map_val"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("root"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("mp"), 16}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("val->i64"), alSym("root")}, 7},
						[]any{alSym("ret"), alSym("m")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
							[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("kw"), 7}},
							[]any{alSym("h"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tg"), 3},
							[]any{
								alSym("set!"),
								alSym("h"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 13},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 0}, []any{alSym("=="), alSym("tg"), 7}},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("seed"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
												0,
											},
										},
										[]any{alSym("x"), alSym("i64"), []any{alSym("xor"), alSym("kw"), alSym("seed")}},
										[]any{
											alSym("y"),
											alSym("i64"),
											[]any{
												alSym("*"),
												[]any{alSym("xor"), alSym("x"), []any{alSym("shr"), alSym("x"), 30}},
												-4658895280553007687,
											},
										},
										[]any{
											alSym("z"),
											alSym("i64"),
											[]any{
												alSym("*"),
												[]any{alSym("xor"), alSym("y"), []any{alSym("shr"), alSym("y"), 27}},
												-7723592293110705685,
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("h"),
										[]any{alSym("xor"), alSym("z"), []any{alSym("shr"), alSym("z"), 31}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("tg"), 2},
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("slen"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 6},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("u>"), alSym("slen"), 16},
											[]any{alSym("tailcall"), "rt_w1d_map_del_slow", alSym("m"), alSym("k")},
										},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("seed"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
														0,
													},
												},
												[]any{
													alSym("sn"),
													alSym("i64"),
													[]any{alSym("*"), []any{alSym("xor"), alSym("seed"), alSym("slen")}, -1800455987208640293},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">="), alSym("slen"), 8},
												[]any{
													alSym("let*"),
													[]any{
														[]any{
															alSym("a"),
															alSym("i64"),
															[]any{
																alSym("xor"),
																[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 14},
																alSym("seed"),
															},
														},
														[]any{
															alSym("b"),
															alSym("i64"),
															[]any{
																alSym("xor"),
																[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 6},
																alSym("sn"),
															},
														},
													},
													[]any{
														alSym("set!"),
														alSym("h"),
														[]any{
															alSym("xor"),
															[]any{alSym("*"), alSym("a"), alSym("b")},
															[]any{alSym("umulh"), alSym("a"), alSym("b")},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym(">="), alSym("slen"), 4},
													[]any{
														alSym("let*"),
														[]any{
															[]any{
																alSym("a"),
																alSym("i64"),
																[]any{alSym("xor"), []any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kw")}, 14}}, alSym("seed")},
															},
															[]any{
																alSym("b"),
																alSym("i64"),
																[]any{alSym("xor"), []any{alSym("zext"), alSym("i64"), []any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 10}}, alSym("sn")},
															},
														},
														[]any{
															alSym("set!"),
															alSym("h"),
															[]any{
																alSym("xor"),
																[]any{alSym("*"), alSym("a"), alSym("b")},
																[]any{alSym("umulh"), alSym("a"), alSym("b")},
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym(">"), alSym("slen"), 0},
														[]any{
															alSym("let*"),
															[]any{
																[]any{alSym("wv"), alSym("i64"), []any{alSym("or"), []any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, 14}}, []any{alSym("or"), []any{alSym("shl"), []any{alSym("zext"), alSym("i64"), []any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, []any{alSym("shr"), alSym("slen"), 1}, 1, 14}}, 8}, []any{alSym("shl"), []any{alSym("zext"), alSym("i64"), []any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 13}}, 16}}}},
																[]any{alSym("a"), alSym("i64"), []any{alSym("xor"), alSym("wv"), alSym("seed")}},
															},
															[]any{
																alSym("set!"),
																alSym("h"),
																[]any{alSym("xor"), []any{alSym("*"), alSym("a"), alSym("sn")}, []any{alSym("umulh"), alSym("a"), alSym("sn")}},
															},
														},
														[]any{
															alSym("set!"),
															alSym("h"),
															[]any{
																alSym("xor"),
																[]any{alSym("*"), alSym("seed"), alSym("sn")},
																[]any{alSym("umulh"), alSym("seed"), alSym("sn")},
															},
														},
													},
												},
											},
										},
									},
									[]any{alSym("tailcall"), "rt_w1d_map_del_slow", alSym("m"), alSym("k")},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("root")}, 5}},
								},
								[]any{alSym("bm"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
								[]any{
									alSym("bit"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("loadx"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
											[]any{alSym("and"), alSym("h"), 31},
											4,
											0,
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
								[]any{alSym("ret"), alSym("m")},
							},
							[]any{alSym("tailcall"), "rt_w1d_map_del_h", alSym("m"), alSym("h"), alSym("k")},
						},
					},
				},
			},
		},
	}}
}

// Part 28 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_key_rank` .. `rt_w1d_cmp_f64` (4 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart28() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_key_rank",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 0}, []any{alSym("=="), alSym("tg"), 6}},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 2}, []any{alSym("ret"), 2}},
				[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 3}, []any{alSym("ret"), 3}},
				[]any{alSym("if"), []any{alSym("=="), alSym("w"), 7}, []any{alSym("ret"), 4}},
				[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 1}, []any{alSym("ret"), 5}},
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
						[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 216}, []any{alSym("ret"), 1}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("sub"), 104},
								[]any{alSym("=="), alSym("sub"), 120},
								[]any{alSym("=="), alSym("sub"), 152},
							},
							[]any{alSym("ret"), 6},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 168}, []any{alSym("ret"), 7}},
						[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 200}, []any{alSym("ret"), 8}},
						[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 136}, []any{alSym("ret"), 9}},
						[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 56}, []any{alSym("ret"), 11}},
						[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 88}, []any{alSym("ret"), 12}},
						[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 184}, []any{alSym("ret"), 13}},
						[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 248}, []any{alSym("ret"), 14}},
					},
				},
				[]any{alSym("ret"), 10},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_cmp_i64",
			[]any{[]any{alSym("a"), alSym("i64")}, []any{alSym("b"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("a"), alSym("b")},
					-1,
					[]any{alSym("if"), []any{alSym(">"), alSym("a"), alSym("b")}, 1, 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_cmp_num",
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
					[]any{alSym("and"), []any{alSym("=="), alSym("ta"), 0}, []any{alSym("=="), alSym("tb"), 0}},
					[]any{
						alSym("tailcall"),
						"rt_w1d_cmp_i64",
						[]any{alSym("sar"), alSym("wa"), 3},
						[]any{alSym("sar"), alSym("wb"), 3},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("sa"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ta"), 0},
								[]any{alSym("if"), []any{alSym("<"), alSym("wa"), 0}, -1, 1},
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 6}},
									8,
								},
							},
						},
						[]any{
							alSym("sb"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("tb"), 0},
								[]any{alSym("if"), []any{alSym("<"), alSym("wb"), 0}, -1, 1},
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 6}},
									8,
								},
							},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("sa"), alSym("sb")}, []any{alSym("ret"), -1}},
					[]any{alSym("if"), []any{alSym(">"), alSym("sa"), alSym("sb")}, []any{alSym("ret"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ta"), 0},
						[]any{alSym("ret"), []any{alSym("if"), []any{alSym(">"), alSym("sa"), 0}, -1, 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("tb"), 0},
						[]any{alSym("ret"), []any{alSym("if"), []any{alSym(">"), alSym("sa"), 0}, 1, -1}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("pa"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 6}}},
							[]any{alSym("pb"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 6}}},
							[]any{alSym("la"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pa"), 16}},
							[]any{alSym("lb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pb"), 16}},
							[]any{alSym("mag_cmp"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("la"), alSym("lb")},
							[]any{alSym("set!"), alSym("mag_cmp"), -1},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("la"), alSym("lb")},
								[]any{alSym("set!"), alSym("mag_cmp"), 1},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("i"), alSym("i64"), []any{alSym("-"), alSym("la"), 1}}},
									[]any{
										alSym("while"),
										[]any{alSym(">="), alSym("i"), 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("da"),
													alSym("i64"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("loadx"), alSym("i32"), alSym("pa"), alSym("i"), 4, 24},
													},
												},
												[]any{
													alSym("db"),
													alSym("i64"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("loadx"), alSym("i32"), alSym("pb"), alSym("i"), 4, 24},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("u<"), alSym("da"), alSym("db")},
												[]any{alSym("progn"), []any{alSym("set!"), alSym("mag_cmp"), -1}, []any{alSym("break")}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("u>"), alSym("da"), alSym("db")},
												[]any{alSym("progn"), []any{alSym("set!"), alSym("mag_cmp"), 1}, []any{alSym("break")}},
											},
										},
										[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
									},
								},
							},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("sa"), 0},
								[]any{alSym("-"), 0, alSym("mag_cmp")},
								alSym("mag_cmp"),
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_cmp_f64",
			[]any{[]any{alSym("a"), alSym("f64")}, []any{alSym("b"), alSym("f64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("f<"), alSym("a"), alSym("b")}, []any{alSym("ret"), -1}},
			[]any{alSym("if"), []any{alSym("f>"), alSym("a"), alSym("b")}, []any{alSym("ret"), 1}},
			[]any{
				alSym("if"),
				[]any{alSym("f=="), alSym("a"), alSym("b")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ba"), alSym("i64"), []any{alSym("f64->bits"), alSym("a")}},
						[]any{alSym("bb"), alSym("i64"), []any{alSym("f64->bits"), alSym("b")}},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("ba"), alSym("bb")}, []any{alSym("ret"), -1}},
					[]any{alSym("if"), []any{alSym(">"), alSym("ba"), alSym("bb")}, []any{alSym("ret"), 1}},
					[]any{alSym("ret"), 0},
				},
			},
			[]any{alSym("if"), []any{alSym("f-ord"), alSym("a"), alSym("a")}, []any{alSym("ret"), -1}},
			[]any{alSym("if"), []any{alSym("f-ord"), alSym("b"), alSym("b")}, []any{alSym("ret"), 1}},
			[]any{alSym("ret"), 0},
		},
	}
}

// Part 29 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_cmp_str` .. `rt_w1d_key_cache_sync` (9 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart29() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_cmp_str",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("oa"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 2}},
					[]any{alSym("ob"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 2}},
					[]any{
						alSym("la"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oa")}, 8},
					},
					[]any{
						alSym("lb"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ob")}, 8},
					},
					[]any{
						alSym("m"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("<"), alSym("la"), alSym("lb")}, alSym("la"), alSym("lb")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym(">="), alSym("m"), 64},
					},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("shr"), alSym("m"), 6}},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_cmp_bytes",
					[]any{alSym("+"), alSym("oa"), 16},
					alSym("la"),
					[]any{alSym("+"), alSym("ob"), 16},
					alSym("lb"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_key_cmp_push",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("index"), alSym("i64")},
				[]any{alSym("pending"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("a")}, []any{alSym("val->i64"), alSym("b")}},
				[]any{alSym("ret"), alSym("pending")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("pair"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("a"), alSym("b")}},
					[]any{
						alSym("entry"),
						alSym("val"),
						[]any{
							alSym("call"),
							"rt_b_cons",
							alSym("pair"),
							[]any{alSym("fix-word"), []any{alSym("shl"), alSym("index"), 3}},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_b_cons", alSym("entry"), alSym("pending")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_key_cmp_map_push",
			[]any{
				[]any{alSym("maps"), alSym("val")},
				[]any{alSym("ka"), alSym("val")},
				[]any{alSym("kb"), alSym("val")},
				[]any{alSym("pending"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("ka")}, 7},
				[]any{alSym("ret"), alSym("pending")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("keys"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("ka"), alSym("kb")}},
					[]any{
						alSym("payload"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_cons", alSym("maps"), alSym("keys")},
					},
					[]any{
						alSym("entry"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_cons", alSym("payload"), []any{alSym("fix-word"), -8}},
					},
				},
				[]any{alSym("tailcall"), "rt_b_cons", alSym("entry"), alSym("pending")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_key_cache_new",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cache"), alSym("val"), []any{alSym("call"), "rt_w1d_alloc_nil_vec", 4}},
					[]any{alSym("table"), alSym("val"), []any{alSym("call"), "rt_w1d_alloc_nil_vec", 8}},
					[]any{
						alSym("meta"),
						alSym("i64"),
						[]any{alSym("-"), []any{alSym("val->i64"), alSym("cache")}, 5},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("meta")}, 24, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("meta")}, 40, 0},
				[]any{
					alSym("call-void"),
					"rt_w1d_key_store",
					[]any{alSym("+"), alSym("meta"), 16},
					alSym("table"),
				},
				[]any{alSym("call-void"), "rt_w1d_key_cache_reindex", alSym("cache"), alSym("table")},
				[]any{alSym("ret"), alSym("cache")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_key_store",
			[]any{[]any{alSym("addr"), alSym("i64")}, []any{alSym("v"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_rem_slot", alSym("addr"), []any{alSym("val->i64"), alSym("v")}},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_key_bucket",
			[]any{[]any{alSym("table"), alSym("val")}, []any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("word"), alSym("i64"), []any{alSym("shr"), []any{alSym("val->i64"), alSym("v")}, 3}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("table")}, 5}},
					[]any{
						alSym("mask"),
						alSym("i64"),
						[]any{
							alSym("-"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8},
							1,
						},
					},
					[]any{
						alSym("slot"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{
								alSym("*"),
								[]any{alSym("xor"), alSym("word"), []any{alSym("shr"), alSym("word"), 17}},
								-7046029254386353131,
							},
							alSym("mask"),
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("+"), alSym("p"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("slot"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_key_bucket_insert",
			[]any{[]any{alSym("table"), alSym("val")}, []any{alSym("record"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("record")}, 5}},
					[]any{
						alSym("v"),
						alSym("val"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("p")}, 16},
					},
					[]any{
						alSym("bucket"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_key_bucket", alSym("table"), alSym("v")},
					},
					[]any{
						alSym("next"),
						alSym("val"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("bucket")}, 0},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_key_store", []any{alSym("+"), alSym("p"), 32}, alSym("next")},
				[]any{alSym("call-void"), "rt_w1d_key_store", alSym("bucket"), alSym("record")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_key_cache_reindex",
			[]any{[]any{alSym("cache"), alSym("val")}, []any{alSym("table"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tp"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("table")}, 5}},
					[]any{
						alSym("cap"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tp")}, 8},
					},
					[]any{alSym("mask"), alSym("i64"), []any{alSym("-"), alSym("cap"), 1}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cache")}, 5}},
					[]any{
						alSym("count"),
						alSym("i64"),
						[]any{
							alSym("shr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 24},
							3,
						},
					},
					[]any{
						alSym("cur"),
						alSym("val"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("p")}, 40},
					},
					[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{
						alSym("nsz"),
						alSym("i64"),
						[]any{alSym("-"), []any{alSym("tc-load"), alSym("nursery-end")}, alSym("ns")},
					},
					[]any{alSym("adepth"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}},
					[]any{
						alSym("tbl_in_nurs"),
						alSym("b1"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("adepth"), 0},
							[]any{alSym("u<"), []any{alSym("-"), alSym("tp"), alSym("ns")}, alSym("nsz")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("+"), alSym("cap"), alSym("count")}, 6}},
					},
				},
				[]any{
					alSym("memset"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tp"), 16}},
					[]any{alSym("trunc"), alSym("i8"), 0},
					[]any{alSym("shl"), alSym("cap"), 3},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("p")},
					32,
					[]any{
						alSym("shl"),
						[]any{
							alSym("+"),
							[]any{alSym("tc-load"), alSym("gc-major-cnt")},
							[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
						},
						3,
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur")}, 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cw"), alSym("i64"), []any{alSym("val->i64"), alSym("cur")}},
							[]any{alSym("cp"), alSym("i64"), []any{alSym("-"), alSym("cw"), 5}},
							[]any{
								alSym("vw"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cp")}, 16},
							},
							[]any{alSym("word"), alSym("i64"), []any{alSym("shr"), alSym("vw"), 3}},
							[]any{
								alSym("slot"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{
										alSym("*"),
										[]any{alSym("xor"), alSym("word"), []any{alSym("shr"), alSym("word"), 17}},
										-7046029254386353131,
									},
									alSym("mask"),
								},
							},
							[]any{
								alSym("bucket"),
								alSym("i64"),
								[]any{alSym("+"), alSym("tp"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("slot"), 3}}},
							},
							[]any{
								alSym("next"),
								alSym("val"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("bucket")}, 0},
							},
							[]any{alSym("nw"), alSym("i64"), []any{alSym("val->i64"), alSym("next")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("adepth"), 0},
								[]any{
									alSym("or"),
									[]any{alSym("u<"), []any{alSym("-"), alSym("cp"), alSym("ns")}, alSym("nsz")},
									[]any{alSym("=="), alSym("nw"), 0},
									[]any{
										alSym("u>="),
										[]any{alSym("-"), []any{alSym("-"), alSym("nw"), 5}, alSym("ns")},
										alSym("nsz"),
									},
								},
							},
							[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("cp")}, 32, alSym("next")},
							[]any{alSym("call-void"), "rt_rem_slot", []any{alSym("+"), alSym("cp"), 32}, alSym("nw")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								alSym("tbl_in_nurs"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("adepth"), 0},
									[]any{alSym("u>="), []any{alSym("-"), alSym("cp"), alSym("ns")}, alSym("nsz")},
								},
							},
							[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("bucket")}, 0, alSym("cur")},
							[]any{alSym("call-void"), "rt_rem_slot", alSym("bucket"), alSym("cw")},
						},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cp")}, 40},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_key_cache_sync",
			[]any{[]any{alSym("cache"), alSym("val")}, []any{alSym("table"), alSym("val")}},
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
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cache")}, 5}},
						32,
					},
					[]any{
						alSym("shl"),
						[]any{
							alSym("+"),
							[]any{alSym("tc-load"), alSym("gc-major-cnt")},
							[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
						},
						3,
					},
				},
				[]any{alSym("call-void"), "rt_w1d_key_cache_reindex", alSym("cache"), alSym("table")},
			},
		},
	}
}

// Part 30 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_key_cache_visit` .. `rt_w1d_key_prepare_push` (2 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart30() any {
	return []any{[]any{alSym("routine"), "rt_w1d_key_cache_visit", []any{[]any{alSym("cache"), alSym("val")}, []any{alSym("v"), alSym("val")}}, alSym("->"), []any{alSym("val"), alSym("i64")}, []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("mp0"),
				alSym("i64"),
				[]any{alSym("-"), []any{alSym("val->i64"), alSym("cache")}, 5},
			},
			[]any{
				alSym("table"),
				alSym("val"),
				[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("mp0")}, 16},
			},
			[]any{
				alSym("epoch"),
				alSym("i64"),
				[]any{
					alSym("shl"),
					[]any{
						alSym("+"),
						[]any{alSym("tc-load"), alSym("gc-major-cnt")},
						[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
					},
					3,
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mp0")}, 32},
				alSym("epoch"),
			},
			[]any{alSym("call-void"), "rt_w1d_key_cache_reindex", alSym("cache"), alSym("table")},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("tp0"),
					alSym("i64"),
					[]any{alSym("-"), []any{alSym("val->i64"), alSym("table")}, 5},
				},
				[]any{
					alSym("cap0"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tp0")}, 8},
				},
				[]any{
					alSym("word0"),
					alSym("i64"),
					[]any{alSym("shr"), []any{alSym("val->i64"), alSym("v")}, 3},
				},
				[]any{
					alSym("slot0"),
					alSym("i64"),
					[]any{
						alSym("and"),
						[]any{
							alSym("*"),
							[]any{alSym("xor"), alSym("word0"), []any{alSym("shr"), alSym("word0"), 17}},
							-7046029254386353131,
						},
						[]any{alSym("-"), alSym("cap0"), 1},
					},
				},
				[]any{
					alSym("bucket0"),
					alSym("i64"),
					[]any{alSym("+"), alSym("tp0"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("slot0"), 3}}},
				},
				[]any{
					alSym("cur"),
					alSym("val"),
					[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("bucket0")}, 0},
				},
				[]any{alSym("steps"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur")}, 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("p"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 5}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), alSym("p"), 16},
							[]any{alSym("val->i64"), alSym("v")},
						},
						[]any{alSym("ret"), alSym("cur"), 0},
					},
					[]any{alSym("set!"), alSym("cur"), []any{alSym("load"), alSym("val"), alSym("p"), 32}},
				},
				[]any{alSym("set!"), alSym("steps"), []any{alSym("+"), alSym("steps"), 1}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("steps"), 64},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
						},
						[]any{alSym("set!"), alSym("steps"), 0},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("count0"),
						alSym("i64"),
						[]any{
							alSym("shr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mp0")}, 24},
							3,
						},
					},
					[]any{alSym("hp0"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
					[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("hp0"), 48}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("<"), alSym("count0"), alSym("cap0")},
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
								[]any{alSym("rp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp0")}},
								[]any{
									alSym("record"),
									alSym("val"),
									[]any{alSym("i64->val"), []any{alSym("or"), alSym("hp0"), 5}},
								},
								[]any{
									alSym("head"),
									alSym("val"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("mp0")}, 40},
								},
								[]any{
									alSym("bnext"),
									alSym("val"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("bucket0")}, 0},
								},
								[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
								[]any{
									alSym("nsz"),
									alSym("i64"),
									[]any{alSym("-"), []any{alSym("tc-load"), alSym("nursery-end")}, alSym("ns")},
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("rp"), 0, 12392},
							[]any{alSym("store"), alSym("i64"), alSym("rp"), 8, 4},
							[]any{alSym("store"), alSym("val"), alSym("rp"), 16, alSym("v")},
							[]any{alSym("store"), alSym("val"), alSym("rp"), 24, []any{nil}},
							[]any{alSym("store"), alSym("val"), alSym("rp"), 32, alSym("bnext")},
							[]any{alSym("store"), alSym("val"), alSym("rp"), 40, alSym("head")},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("mp0")},
								24,
								[]any{alSym("shl"), []any{alSym("+"), alSym("count0"), 1}, 3},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), []any{alSym("-"), alSym("mp0"), alSym("ns")}, alSym("nsz")},
								[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("mp0")}, 40, alSym("record")},
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									[]any{alSym("+"), alSym("mp0"), 40},
									[]any{alSym("val->i64"), alSym("record")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), []any{alSym("-"), alSym("tp0"), alSym("ns")}, alSym("nsz")},
								[]any{
									alSym("store"),
									alSym("val"),
									[]any{alSym("i64->ptr"), alSym("bucket0")},
									0,
									alSym("record"),
								},
								[]any{
									alSym("call-void"),
									"rt_rem_slot",
									alSym("bucket0"),
									[]any{alSym("val->i64"), alSym("record")},
								},
							},
							[]any{alSym("ret"), alSym("record"), 1},
						},
					},
				},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("record"), alSym("val"), []any{alSym("call"), "rt_w1d_alloc_nil_vec", 4}},
				[]any{
					alSym("count"),
					alSym("i64"),
					[]any{
						alSym("shr"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cache")}, 5}},
							24,
						},
						3,
					},
				},
				[]any{
					alSym("cap"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("table")}, 5}},
						8,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("count"), alSym("cap")},
					[]any{alSym("<"), alSym("cap"), 16777216},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ncap"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("cap"), 4194304},
								[]any{alSym("shl"), alSym("cap"), 2},
								16777216,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("ncap"), 6}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("table"),
						[]any{alSym("call"), "rt_w1d_alloc_nil_vec", alSym("ncap")},
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_key_store",
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cache")}, 5}, 16},
						alSym("table"),
					},
					[]any{alSym("call-void"), "rt_w1d_key_cache_reindex", alSym("cache"), alSym("table")},
				},
				[]any{alSym("call-void"), "rt_w1d_key_cache_sync", alSym("cache"), alSym("table")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("mp"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cache")}, 5}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("record")}, 5}},
					[]any{
						alSym("head"),
						alSym("val"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("mp")}, 40},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("mp")},
					24,
					[]any{alSym("shl"), []any{alSym("+"), alSym("count"), 1}, 3},
				},
				[]any{alSym("call-void"), "rt_w1d_key_store", []any{alSym("+"), alSym("p"), 16}, alSym("v")},
				[]any{alSym("call-void"), "rt_w1d_key_store", []any{alSym("+"), alSym("p"), 40}, alSym("head")},
				[]any{
					alSym("call-void"),
					"rt_w1d_key_store",
					[]any{alSym("+"), alSym("mp"), 40},
					alSym("record"),
				},
				[]any{alSym("call-void"), "rt_w1d_key_bucket_insert", alSym("table"), alSym("record")},
			},
			[]any{alSym("ret"), alSym("record"), 1},
		},
	}}, []any{
		alSym("routine"),
		"rt_w1d_key_prepare_push",
		[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("pending"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
				[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 1},
				[]any{alSym("tailcall"), "rt_b_cons", alSym("v"), alSym("pending")},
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
						[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 104}, []any{alSym("=="), alSym("sub"), 168}},
						[]any{alSym("tailcall"), "rt_b_cons", alSym("v"), alSym("pending")},
					},
				},
			},
			[]any{alSym("ret"), alSym("pending")},
		},
	}}
}

// Part 31 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_key_prepare`, verbatim in template order.
// local
func xaAirRtW1dHamtPart31() any {
	return []any{[]any{alSym("routine"), "rt_w1d_key_prepare", []any{[]any{alSym("m"), alSym("val")}, []any{alSym("cache"), alSym("val")}}, alSym("->"), []any{alSym("val")}, []any{alSym("let-mv"), []any{[]any{alSym("root"), alSym("val")}, []any{alSym("fresh"), alSym("i64")}}, []any{alSym("call"), "rt_w1d_key_cache_visit", alSym("cache"), alSym("m")}, []any{alSym("if"), []any{alSym("=="), alSym("fresh"), 0}, []any{alSym("ret"), alSym("root")}}, []any{alSym("let"), []any{
		[]any{alSym("pending"), alSym("val"), []any{nil}},
		[]any{alSym("cur"), alSym("val"), alSym("m")},
		[]any{alSym("has_cur"), alSym("i64"), 1},
		[]any{alSym("is_root"), alSym("i64"), 1},
	}, []any{alSym("while"), []any{
		alSym("or"),
		[]any{alSym("!="), alSym("has_cur"), 0},
		[]any{alSym("!="), []any{alSym("val->i64"), alSym("pending")}, 7},
	}, []any{
		alSym("if"),
		[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
		[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
	}, []any{
		alSym("if"),
		[]any{alSym("=="), alSym("has_cur"), 0},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("top"),
					alSym("val"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pending")}, 1}},
						8,
					},
				},
			},
			[]any{
				alSym("set!"),
				alSym("pending"),
				[]any{
					alSym("load"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pending")}, 1}},
					16,
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("top")}, 8},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("record"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pending")}, 1}},
								8,
							},
						},
						[]any{
							alSym("p1"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pending")}, 1}},
								16,
							},
						},
						[]any{
							alSym("raw"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("p1")}, 1}},
								8,
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("pending"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("p1")}, 1}},
							16,
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("map_val"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("record")}, 5}},
									16,
								},
							},
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("map_val")}, 5}},
									8,
								},
							},
							[]any{
								alSym("sorted"),
								alSym("val"),
								[]any{alSym("call"), "rt_w1d_sort_keys", alSym("raw"), alSym("n"), alSym("cache")},
							},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_key_store",
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("record")}, 5}, 24},
							alSym("sorted"),
						},
					},
					[]any{alSym("continue")},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("set!"), alSym("cur"), alSym("top")},
					[]any{alSym("set!"), alSym("has_cur"), 1},
				},
			},
		},
	}, []any{alSym("set!"), alSym("has_cur"), 0}, []any{
		alSym("let"),
		[]any{[]any{alSym("memo"), alSym("val"), alSym("root")}},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("is_root"), 0},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("record"), alSym("val")}, []any{alSym("added"), alSym("i64")}},
				[]any{alSym("call"), "rt_w1d_key_cache_visit", alSym("cache"), alSym("cur")},
				[]any{alSym("if"), []any{alSym("=="), alSym("added"), 0}, []any{alSym("continue")}},
				[]any{alSym("set!"), alSym("memo"), alSym("record")},
			},
			[]any{alSym("set!"), alSym("is_root"), 0},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("cw"), alSym("i64"), []any{alSym("val->i64"), alSym("cur")}},
				[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("cw"), 7}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 1},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("a"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cw"), 1}},
								8,
							},
						},
						[]any{
							alSym("b"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cw"), 1}},
								16,
							},
						},
						[]any{alSym("aw"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
						[]any{alSym("atg"), alSym("i64"), []any{alSym("and"), alSym("aw"), 7}},
						[]any{alSym("bw"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
						[]any{alSym("btg"), alSym("i64"), []any{alSym("and"), alSym("bw"), 7}},
						[]any{alSym("a_cont"), alSym("i64"), 0},
						[]any{alSym("b_cont"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("atg"), 1},
						[]any{alSym("set!"), alSym("a_cont"), 1},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("atg"), 5},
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
												[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("aw"), 5}},
												0,
											},
											248,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 104}, []any{alSym("=="), alSym("sub"), 168}},
									[]any{alSym("set!"), alSym("a_cont"), 1},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("btg"), 1},
						[]any{alSym("set!"), alSym("b_cont"), 1},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("btg"), 5},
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
												[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("bw"), 5}},
												0,
											},
											248,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 104}, []any{alSym("=="), alSym("sub"), 168}},
									[]any{alSym("set!"), alSym("b_cont"), 1},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("a_cont"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("b_cont"), 0},
								[]any{
									alSym("set!"),
									alSym("pending"),
									[]any{alSym("call"), "rt_b_cons", alSym("b"), alSym("pending")},
								},
							},
							[]any{alSym("set!"), alSym("cur"), alSym("a")},
							[]any{alSym("set!"), alSym("has_cur"), 1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("b_cont"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("cur"), alSym("b")},
								[]any{alSym("set!"), alSym("has_cur"), 1},
							},
						},
					},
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
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cw"), 5}},
								0,
							},
							248,
						},
						104,
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("vnode"), alSym("val"), alSym("cur")},
							[]any{
								alSym("i"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cw"), 5}},
									8,
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), alSym("i"), 0},
							[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("item"),
										alSym("val"),
										[]any{
											alSym("loadx"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("vnode")}, 5}},
											alSym("i"),
											8,
											16,
										},
									},
									[]any{alSym("iw"), alSym("i64"), []any{alSym("val->i64"), alSym("item")}},
									[]any{alSym("itg"), alSym("i64"), []any{alSym("and"), alSym("iw"), 7}},
									[]any{alSym("ic"), alSym("i64"), 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("itg"), 1},
									[]any{alSym("set!"), alSym("ic"), 1},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("itg"), 5},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("iw"), 5}}, 0}, 248}}},
											[]any{
												alSym("if"),
												[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 104}, []any{alSym("=="), alSym("sub"), 168}},
												[]any{alSym("set!"), alSym("ic"), 1},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("ic"), 0},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("has_cur"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("cur"), alSym("item")},
											[]any{alSym("set!"), alSym("has_cur"), 1},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("set!"),
												alSym("pending"),
												[]any{alSym("call"), "rt_b_cons", alSym("cur"), alSym("pending")},
											},
											[]any{alSym("set!"), alSym("cur"), alSym("item")},
										},
									},
								},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("raw"), alSym("val"), []any{alSym("call"), "rt_w1d_map_keys_raw", alSym("cur")}},
							[]any{alSym("mcur"), alSym("val"), alSym("raw")},
							[]any{alSym("mval"), alSym("val"), alSym("cur")},
						},
						[]any{
							alSym("set!"),
							alSym("pending"),
							[]any{alSym("call"), "rt_b_cons", alSym("raw"), alSym("pending")},
						},
						[]any{
							alSym("set!"),
							alSym("pending"),
							[]any{alSym("call"), "rt_b_cons", alSym("memo"), alSym("pending")},
						},
						[]any{
							alSym("set!"),
							alSym("pending"),
							[]any{alSym("call"), "rt_b_cons", []any{alSym("fix-word"), 8}, alSym("pending")},
						},
						[]any{
							alSym("while"),
							[]any{alSym("!="), []any{alSym("val->i64"), alSym("mcur")}, 7},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("k"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("mcur")}, 1}},
											8,
										},
									},
									[]any{
										alSym("value"),
										alSym("val"),
										[]any{alSym("call"), "rt_b_map_get_raw", alSym("mval"), alSym("k")},
									},
								},
								[]any{
									alSym("set!"),
									alSym("pending"),
									[]any{alSym("call"), "rt_w1d_key_prepare_push", alSym("value"), alSym("pending")},
								},
								[]any{
									alSym("set!"),
									alSym("pending"),
									[]any{alSym("call"), "rt_w1d_key_prepare_push", alSym("k"), alSym("pending")},
								},
								[]any{
									alSym("set!"),
									alSym("mcur"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("mcur")}, 1}},
										16,
									},
								},
							},
						},
					},
				},
			},
		},
	}}, []any{alSym("ret"), alSym("root")}}}}}
}

// Part 32 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_key_cmp` .. `rt_w1d_key_cmp_charge` (2 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart32() any {
	return []any{[]any{alSym("routine"), "rt_w1d_key_cmp", []any{
		[]any{alSym("a"), alSym("val")},
		[]any{alSym("b"), alSym("val")},
		[]any{alSym("initial"), alSym("val")},
	}, alSym("->"), []any{alSym("i64")}, []any{alSym("let"), []any{
		[]any{alSym("left"), alSym("val"), alSym("a")},
		[]any{alSym("right"), alSym("val"), alSym("b")},
		[]any{alSym("pending"), alSym("val"), []any{nil}},
		[]any{alSym("cache"), alSym("val"), alSym("initial")},
	}, []any{
		alSym("while"),
		[]any{alSym("=="), 1, 1},
		[]any{
			alSym("if"),
			[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
			[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{alSym("val->i64"), alSym("left")},
				[]any{alSym("val->i64"), alSym("right")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ra"), alSym("i64"), []any{alSym("call"), "rt_w1d_key_rank", alSym("left")}},
					[]any{alSym("rb"), alSym("i64"), []any{alSym("call"), "rt_w1d_key_rank", alSym("right")}},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("ra"), alSym("rb")}, []any{alSym("ret"), -1}},
				[]any{alSym("if"), []any{alSym(">"), alSym("ra"), alSym("rb")}, []any{alSym("ret"), 1}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ra"), 5},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("lt"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("left")}, 1}},
									16,
								},
							},
							[]any{
								alSym("rt"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("right")}, 1}},
									16,
								},
							},
							[]any{
								alSym("lh"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("left")}, 1}},
									8,
								},
							},
							[]any{
								alSym("rh"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("right")}, 1}},
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("val->i64"), alSym("lh")}, []any{alSym("val->i64"), alSym("rh")}},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("left"), alSym("lt")},
								[]any{alSym("set!"), alSym("right"), alSym("rt")},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("pending"),
									[]any{alSym("call"), "rt_w1d_key_cmp_push", alSym("lt"), alSym("rt"), 0, alSym("pending")},
								},
								[]any{alSym("set!"), alSym("left"), alSym("lh")},
								[]any{alSym("set!"), alSym("right"), alSym("rh")},
							},
						},
						[]any{alSym("continue")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("ra"), 6}, []any{alSym("=="), alSym("ra"), 7}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("la"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("ra"), 6},
									[]any{
										alSym("sar"),
										[]any{alSym("val->i64"), []any{alSym("call"), "rt_b_vec_len", alSym("left")}},
										3,
									},
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("left")}, 5}},
										8,
									},
								},
							},
							[]any{
								alSym("lb"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("ra"), 6},
									[]any{
										alSym("sar"),
										[]any{alSym("val->i64"), []any{alSym("call"), "rt_b_vec_len", alSym("right")}},
										3,
									},
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("right")}, 5}},
										8,
									},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("<"), alSym("la"), alSym("lb")}, []any{alSym("ret"), -1}},
						[]any{alSym("if"), []any{alSym(">"), alSym("la"), alSym("lb")}, []any{alSym("ret"), 1}},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("la"), 0},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ra"), 6},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("la"), 1},
										[]any{
											alSym("set!"),
											alSym("pending"),
											[]any{alSym("call"), "rt_w1d_key_cmp_push", alSym("left"), alSym("right"), 1, alSym("pending")},
										},
									},
									[]any{
										alSym("set!"),
										alSym("left"),
										[]any{alSym("call"), "rt_b_vec_ref", alSym("left"), []any{alSym("fix-word"), 0}},
									},
									[]any{
										alSym("set!"),
										alSym("right"),
										[]any{alSym("call"), "rt_b_vec_ref", alSym("right"), []any{alSym("fix-word"), 0}},
									},
									[]any{alSym("continue")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("ka"), alSym("val"), []any{nil}},
										[]any{alSym("kb"), alSym("val"), []any{nil}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("la"), 1},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("ka"), []any{alSym("call"), "rt_w1d_map_keys_raw", alSym("left")}},
											[]any{alSym("set!"), alSym("kb"), []any{alSym("call"), "rt_w1d_map_keys_raw", alSym("right")}},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym("=="), []any{alSym("val->i64"), alSym("cache")}, 7},
												[]any{alSym("set!"), alSym("cache"), []any{alSym("call"), "rt_w1d_key_cache_new"}},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("a_record"),
														alSym("val"),
														[]any{alSym("call"), "rt_w1d_key_prepare", alSym("left"), alSym("cache")},
													},
													[]any{
														alSym("b_record"),
														alSym("val"),
														[]any{alSym("call"), "rt_w1d_key_prepare", alSym("right"), alSym("cache")},
													},
												},
												[]any{
													alSym("set!"),
													alSym("ka"),
													[]any{
														alSym("load"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a_record")}, 5}},
														24,
													},
												},
												[]any{
													alSym("set!"),
													alSym("kb"),
													[]any{
														alSym("load"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b_record")}, 5}},
														24,
													},
												},
											},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("maps"),
												alSym("val"),
												[]any{alSym("call"), "rt_b_cons", alSym("left"), alSym("right")},
											},
										},
										[]any{
											alSym("set!"),
											alSym("pending"),
											[]any{
												alSym("call"),
												"rt_w1d_key_cmp_map_push",
												alSym("maps"),
												alSym("ka"),
												alSym("kb"),
												alSym("pending"),
											},
										},
									},
									[]any{alSym("set!"), alSym("left"), alSym("ka")},
									[]any{alSym("set!"), alSym("right"), alSym("kb")},
									[]any{alSym("continue")},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("c"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1d_key_cmp_atom", alSym("left"), alSym("right"), alSym("ra")},
							},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("c"), 0}, []any{alSym("ret"), alSym("c")}},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), []any{alSym("val->i64"), alSym("pending")}, 7},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("p"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pending")}, 1}},
				},
				[]any{alSym("item"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("p"), 8}},
				[]any{
					alSym("ip"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("item")}, 1}},
				},
				[]any{alSym("pair"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("ip"), 8}},
				[]any{
					alSym("index"),
					alSym("i64"),
					[]any{alSym("sar"), []any{alSym("load"), alSym("i64"), alSym("ip"), 16}, 3},
				},
				[]any{
					alSym("values_ptr"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pair")}, 1}},
				},
			},
			[]any{alSym("set!"), alSym("pending"), []any{alSym("load"), alSym("val"), alSym("p"), 16}},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("index"), 0},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("maps"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("values_ptr"), 8}},
						[]any{alSym("keys"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("values_ptr"), 16}},
						[]any{
							alSym("kp"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("keys")}, 1}},
						},
						[]any{alSym("ka"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("kp"), 8}},
						[]any{alSym("kb"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("kp"), 16}},
						[]any{
							alSym("ap"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ka")}, 1}},
						},
						[]any{
							alSym("bp"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("kb")}, 1}},
						},
						[]any{alSym("k_a"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("ap"), 8}},
						[]any{alSym("k_b"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("bp"), 8}},
						[]any{alSym("next_a"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("ap"), 16}},
						[]any{alSym("next_b"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("bp"), 16}},
					},
					[]any{
						alSym("set!"),
						alSym("left"),
						[]any{
							alSym("call"),
							"rt_b_map_get_raw",
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("maps")}, 1}},
								8,
							},
							alSym("k_a"),
						},
					},
					[]any{
						alSym("set!"),
						alSym("right"),
						[]any{
							alSym("call"),
							"rt_b_map_get_raw",
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("maps")}, 1}},
								16,
							},
							alSym("k_b"),
						},
					},
					[]any{
						alSym("set!"),
						alSym("pending"),
						[]any{
							alSym("call"),
							"rt_w1d_key_cmp_map_push",
							alSym("maps"),
							alSym("next_a"),
							alSym("next_b"),
							alSym("pending"),
						},
					},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("set!"), alSym("left"), []any{alSym("load"), alSym("val"), alSym("values_ptr"), 8}},
					[]any{
						alSym("set!"),
						alSym("right"),
						[]any{alSym("load"), alSym("val"), alSym("values_ptr"), 16},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("index"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{
										alSym("sar"),
										[]any{alSym("val->i64"), []any{alSym("call"), "rt_b_vec_len", alSym("left")}},
										3,
									},
								},
								[]any{
									alSym("idx"),
									alSym("val"),
									[]any{alSym("fix-word"), []any{alSym("shl"), alSym("index"), 3}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), []any{alSym("+"), alSym("index"), 1}, alSym("n")},
								[]any{
									alSym("set!"),
									alSym("pending"),
									[]any{
										alSym("call"),
										"rt_w1d_key_cmp_push",
										alSym("left"),
										alSym("right"),
										[]any{alSym("+"), alSym("index"), 1},
										alSym("pending"),
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("left"),
								[]any{alSym("call"), "rt_b_vec_ref", alSym("left"), alSym("idx")},
							},
							[]any{
								alSym("set!"),
								alSym("right"),
								[]any{alSym("call"), "rt_b_vec_ref", alSym("right"), alSym("idx")},
							},
						},
					},
				},
			},
		},
	}, []any{alSym("ret"), 0}}}, []any{
		alSym("routine"),
		"rt_w1d_key_cmp_charge",
		[]any{
			[]any{alSym("a"), alSym("val")},
			[]any{alSym("b"), alSym("val")},
			[]any{alSym("ra"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
				[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
				[]any{alSym("sh"), alSym("i64"), -1},
				[]any{alSym("m"), alSym("i64"), 0},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("ra"), 0},
					[]any{alSym("=="), []any{alSym("and"), alSym("wa"), 7}, 6},
					[]any{alSym("=="), []any{alSym("and"), alSym("wb"), 7}, 6},
				},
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
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							alSym("na"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 6}},
								16,
							},
						},
						[]any{alSym("set!"), alSym("m"), []any{alSym("shl"), alSym("na"), 2}},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("ra"), 8},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("la"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}},
								24,
							},
						},
						[]any{
							alSym("lb"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 5}},
								24,
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("m"),
						[]any{alSym("if"), []any{alSym("<"), alSym("la"), alSym("lb")}, alSym("la"), alSym("lb")},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("ra"), 9}, []any{alSym("=="), alSym("ra"), 11}},
				[]any{alSym("set!"), alSym("sh"), 3},
			},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("=="), alSym("ra"), 12}, []any{alSym("=="), alSym("ra"), 13}},
				[]any{alSym("set!"), alSym("sh"), 2},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("ra"), 14}, []any{alSym("set!"), alSym("sh"), 0}},
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("sh"), 0},
				[]any{
					alSym("let"),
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
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							alSym("na"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 5}},
								8,
							},
						},
						[]any{alSym("set!"), alSym("m"), []any{alSym("shl"), alSym("na"), alSym("sh")}},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("m"), 64},
				[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("shr"), alSym("m"), 6}},
			},
			[]any{alSym("ret")},
		},
	}}
}

// Part 33 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_key_cmp_atom` .. `rt_w1d_alloc_nil_vec` (2 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart33() any {
	return []any{[]any{
		alSym("routine"),
		"rt_w1d_key_cmp_atom",
		[]any{
			[]any{alSym("a"), alSym("val")},
			[]any{alSym("b"), alSym("val")},
			[]any{alSym("ra"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("or"), []any{alSym("=="), alSym("ra"), 0}, []any{alSym(">="), alSym("ra"), 8}},
			},
			[]any{alSym("call-void"), "rt_w1d_key_cmp_charge", alSym("a"), alSym("b"), alSym("ra")},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ra"), 0},
			[]any{alSym("tailcall"), "rt_w1d_cmp_num", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ra"), 1},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("fa"),
						alSym("f64"),
						[]any{
							alSym("load"),
							alSym("f64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}},
							8,
						},
					},
					[]any{
						alSym("fb"),
						alSym("f64"),
						[]any{
							alSym("load"),
							alSym("f64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}},
							8,
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_cmp_f64", alSym("fa"), alSym("fb")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ra"), 2},
			[]any{alSym("tailcall"), "rt_w1d_cmp_str", alSym("a"), alSym("b")},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ra"), 3},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("sa"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("a")}},
							5,
						},
					},
					[]any{
						alSym("sb"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("b")}},
							5,
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_cmp_str", alSym("sa"), alSym("sb")},
			},
		},
		[]any{alSym("if"), []any{alSym("=="), alSym("ra"), 4}, []any{alSym("ret"), 0}},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ra"), 8},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("oa"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}},
					},
					[]any{
						alSym("ob"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}},
					},
					[]any{alSym("sa"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("oa"), 8}},
					[]any{alSym("sb"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("ob"), 8}},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_cmp_bytes",
					[]any{
						alSym("+"),
						[]any{alSym("-"), []any{alSym("val->i64"), alSym("sa")}, 2},
						[]any{alSym("+"), 16, []any{alSym("load"), alSym("i64"), alSym("oa"), 16}},
					},
					[]any{alSym("load"), alSym("i64"), alSym("oa"), 24},
					[]any{
						alSym("+"),
						[]any{alSym("-"), []any{alSym("val->i64"), alSym("sb")}, 2},
						[]any{alSym("+"), 16, []any{alSym("load"), alSym("i64"), alSym("ob"), 16}},
					},
					[]any{alSym("load"), alSym("i64"), alSym("ob"), 24},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ra"), 9},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("oa"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}},
					},
					[]any{
						alSym("ob"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}},
					},
					[]any{alSym("la"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("oa"), 8}},
					[]any{alSym("lb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ob"), 8}},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("la"), alSym("lb")}, []any{alSym("ret"), -1}},
				[]any{alSym("if"), []any{alSym(">"), alSym("la"), alSym("lb")}, []any{alSym("ret"), 1}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("la")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("va"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i64"), alSym("oa"), alSym("i"), 8, 16},
								},
								[]any{
									alSym("vb"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i64"), alSym("ob"), alSym("i"), 8, 16},
								},
							},
							[]any{alSym("if"), []any{alSym("<"), alSym("va"), alSym("vb")}, []any{alSym("ret"), -1}},
							[]any{alSym("if"), []any{alSym(">"), alSym("va"), alSym("vb")}, []any{alSym("ret"), 1}},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ra"), 11},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("oa"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}},
					},
					[]any{
						alSym("ob"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}},
					},
					[]any{alSym("la"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("oa"), 8}},
					[]any{alSym("lb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ob"), 8}},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("la"), alSym("lb")}, []any{alSym("ret"), -1}},
				[]any{alSym("if"), []any{alSym(">"), alSym("la"), alSym("lb")}, []any{alSym("ret"), 1}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("la")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("fa"),
									alSym("f64"),
									[]any{alSym("loadx"), alSym("f64"), alSym("oa"), alSym("i"), 8, 16},
								},
								[]any{
									alSym("fb"),
									alSym("f64"),
									[]any{alSym("loadx"), alSym("f64"), alSym("ob"), alSym("i"), 8, 16},
								},
								[]any{
									alSym("cf"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w1d_cmp_f64", alSym("fa"), alSym("fb")},
								},
							},
							[]any{alSym("if"), []any{alSym("!="), alSym("cf"), 0}, []any{alSym("ret"), alSym("cf")}},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ra"), 12},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("oa"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}},
					},
					[]any{
						alSym("ob"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}},
					},
					[]any{alSym("la"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("oa"), 8}},
					[]any{alSym("lb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ob"), 8}},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("la"), alSym("lb")}, []any{alSym("ret"), -1}},
				[]any{alSym("if"), []any{alSym(">"), alSym("la"), alSym("lb")}, []any{alSym("ret"), 1}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("la")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("fa"),
									alSym("f64"),
									[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("oa"), alSym("i"), 4, 16}},
								},
								[]any{
									alSym("fb"),
									alSym("f64"),
									[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("ob"), alSym("i"), 4, 16}},
								},
								[]any{
									alSym("cf"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w1d_cmp_f64", alSym("fa"), alSym("fb")},
								},
							},
							[]any{alSym("if"), []any{alSym("!="), alSym("cf"), 0}, []any{alSym("ret"), alSym("cf")}},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ra"), 13},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("oa"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}},
					},
					[]any{
						alSym("ob"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}},
					},
					[]any{alSym("la"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("oa"), 8}},
					[]any{alSym("lb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ob"), 8}},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("la"), alSym("lb")}, []any{alSym("ret"), -1}},
				[]any{alSym("if"), []any{alSym(">"), alSym("la"), alSym("lb")}, []any{alSym("ret"), 1}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("la")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("va"),
									alSym("i64"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i32"), alSym("oa"), alSym("i"), 4, 16},
									},
								},
								[]any{
									alSym("vb"),
									alSym("i64"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i32"), alSym("ob"), alSym("i"), 4, 16},
									},
								},
							},
							[]any{alSym("if"), []any{alSym("<"), alSym("va"), alSym("vb")}, []any{alSym("ret"), -1}},
							[]any{alSym("if"), []any{alSym(">"), alSym("va"), alSym("vb")}, []any{alSym("ret"), 1}},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ra"), 14},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("oa"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 5}},
					},
					[]any{
						alSym("ob"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 5}},
					},
					[]any{alSym("la"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("oa"), 8}},
					[]any{alSym("lb"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ob"), 8}},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("la"), alSym("lb")}, []any{alSym("ret"), -1}},
				[]any{alSym("if"), []any{alSym(">"), alSym("la"), alSym("lb")}, []any{alSym("ret"), 1}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("la")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("va"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i8"), alSym("oa"), alSym("i"), 1, 16},
									},
								},
								[]any{
									alSym("vb"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i8"), alSym("ob"), alSym("i"), 1, 16},
									},
								},
							},
							[]any{alSym("if"), []any{alSym("<"), alSym("va"), alSym("vb")}, []any{alSym("ret"), -1}},
							[]any{alSym("if"), []any{alSym(">"), alSym("va"), alSym("vb")}, []any{alSym("ret"), 1}},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("sa"), alSym("val"), []any{alSym("call"), "rt_b_str", alSym("a")}},
				[]any{alSym("sb"), alSym("val"), []any{alSym("call"), "rt_b_str", alSym("b")}},
			},
			[]any{alSym("tailcall"), "rt_w1d_cmp_str", alSym("sa"), alSym("sb")},
		},
	}, []any{
		alSym("routine"),
		"rt_w1d_alloc_nil_vec",
		[]any{[]any{alSym("n"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("val")},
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
	}}
}

// Part 34a of the Group B HAMT map routine bundle: `rt_w1d_hnode_fill_keys`, `rt_w1d_sort_keys_vec`, `rt_w1d_sort_keys`.
// local
func xaAirRtW1dHamtPart34a() any {
	return []any{[]any{
		alSym("routine"),
		"rt_w1d_hnode_fill_keys",
		[]any{
			[]any{alSym("hn"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("idx"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("hp"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
				},
				[]any{
					alSym("ns"),
					alSym("i64"),
					[]any{
						alSym("shr"),
						[]any{
							alSym("-"),
							[]any{alSym("shr"), []any{alSym("load"), alSym("i64"), alSym("hp"), 0}, 8},
							16,
						},
						3,
					},
				},
				[]any{
					alSym("dp"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5}},
				},
				[]any{alSym("lim"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 8}},
				[]any{alSym("pos"), alSym("i64"), alSym("idx")},
				[]any{alSym("i"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("ns")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("el"),
							alSym("val"),
							[]any{alSym("loadx"), alSym("val"), alSym("hp"), alSym("i"), 8, 16},
						},
						[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("pos"), alSym("lim")},
							[]any{
								alSym("progn"),
								[]any{
									alSym("storex"),
									alSym("val"),
									alSym("dp"),
									alSym("pos"),
									8,
									16,
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
								},
								[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
							},
						},
						[]any{
							alSym("set!"),
							alSym("pos"),
							[]any{alSym("call"), "rt_w1d_hnode_fill_keys", alSym("el"), alSym("dst"), alSym("pos")},
						},
					},
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
			},
			[]any{alSym("ret"), alSym("pos")},
		},
	}, []any{alSym("routine"), "rt_w1d_sort_keys_vec", []any{
		[]any{alSym("v0"), alSym("val")},
		[]any{alSym("v1"), alSym("val")},
		[]any{alSym("n"), alSym("i64")},
		[]any{alSym("cache"), alSym("val")},
	}, alSym("->"), []any{alSym("val")}, []any{
		alSym("let"),
		[]any{
			[]any{alSym("src"), alSym("val"), alSym("v0")},
			[]any{alSym("dst"), alSym("val"), alSym("v1")},
			[]any{alSym("width"), alSym("i64"), 1},
			[]any{
				alSym("is_sb"),
				alSym("b1"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
			},
		},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("width"), alSym("n")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("lo"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("lo"), alSym("n")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("mid"), alSym("i64"), []any{alSym("+"), alSym("lo"), alSym("width")}},
							[]any{alSym("hi"), alSym("i64"), []any{alSym("+"), alSym("mid"), alSym("width")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("mid"), alSym("n")},
							[]any{alSym("set!"), alSym("mid"), alSym("n")},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("hi"), alSym("n")},
							[]any{alSym("set!"), alSym("hi"), alSym("n")},
						},
						[]any{
							alSym("if"),
							alSym("is_sb"),
							[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("-"), alSym("hi"), alSym("lo")}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("il"), alSym("i64"), alSym("lo")},
								[]any{alSym("ir"), alSym("i64"), alSym("mid")},
								[]any{alSym("ok"), alSym("i64"), alSym("lo")},
							},
							[]any{
								alSym("while"),
								[]any{
									alSym("and"),
									[]any{alSym("<"), alSym("il"), alSym("mid")},
									[]any{alSym("<"), alSym("ir"), alSym("hi")},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("el"),
											alSym("val"),
											[]any{
												alSym("loadx"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("src")}, 5}},
												alSym("il"),
												8,
												16,
											},
										},
										[]any{
											alSym("er"),
											alSym("val"),
											[]any{
												alSym("loadx"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("src")}, 5}},
												alSym("ir"),
												8,
												16,
											},
										},
										[]any{alSym("wl"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
										[]any{alSym("wr"), alSym("i64"), []any{alSym("val->i64"), alSym("er")}},
										[]any{alSym("c"), alSym("i64"), 0},
									},
									[]any{
										alSym("if"),
										alSym("is_sb"),
										[]any{
											alSym("set!"),
											alSym("c"),
											[]any{alSym("call"), "rt_w1d_key_cmp", alSym("el"), alSym("er"), alSym("cache")},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), []any{alSym("or"), alSym("wl"), alSym("wr")}, 7}, 0},
											[]any{
												alSym("set!"),
												alSym("c"),
												[]any{alSym("if"), []any{alSym("<="), alSym("wl"), alSym("wr")}, 0, 1},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("=="), []any{alSym("and"), alSym("wl"), 7}, 2},
													[]any{alSym("=="), []any{alSym("and"), alSym("wr"), 7}, 2},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("wl"), alSym("wr")},
													[]any{
														alSym("set!"),
														alSym("c"),
														[]any{
															alSym("call"),
															"rt_w1d_cmp_bytes",
															[]any{alSym("+"), alSym("wl"), 14},
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wl")}, 6},
															[]any{alSym("+"), alSym("wr"), 14},
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wr")}, 6},
														},
													},
												},
												[]any{
													alSym("set!"),
													alSym("c"),
													[]any{alSym("call"), "rt_w1d_key_cmp", alSym("el"), alSym("er"), alSym("cache")},
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("c"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("storex"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5}},
												alSym("ok"),
												8,
												16,
												alSym("el"),
											},
											[]any{alSym("set!"), alSym("il"), []any{alSym("+"), alSym("il"), 1}},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("storex"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5}},
												alSym("ok"),
												8,
												16,
												alSym("er"),
											},
											[]any{alSym("set!"), alSym("ir"), []any{alSym("+"), alSym("ir"), 1}},
										},
									},
									[]any{alSym("set!"), alSym("ok"), []any{alSym("+"), alSym("ok"), 1}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("src")}, 5}},
									},
									[]any{
										alSym("dp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5}},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("il"), alSym("mid")},
									[]any{
										alSym("storex"),
										alSym("val"),
										alSym("dp"),
										alSym("ok"),
										8,
										16,
										[]any{alSym("loadx"), alSym("val"), alSym("sp"), alSym("il"), 8, 16},
									},
									[]any{alSym("set!"), alSym("il"), []any{alSym("+"), alSym("il"), 1}},
									[]any{alSym("set!"), alSym("ok"), []any{alSym("+"), alSym("ok"), 1}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("ir"), alSym("hi")},
									[]any{
										alSym("storex"),
										alSym("val"),
										alSym("dp"),
										alSym("ok"),
										8,
										16,
										[]any{alSym("loadx"), alSym("val"), alSym("sp"), alSym("ir"), 8, 16},
									},
									[]any{alSym("set!"), alSym("ir"), []any{alSym("+"), alSym("ir"), 1}},
									[]any{alSym("set!"), alSym("ok"), []any{alSym("+"), alSym("ok"), 1}},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("lo"),
							[]any{alSym("+"), alSym("lo"), []any{alSym("shl"), alSym("width"), 1}},
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tmp"), alSym("val"), alSym("src")}},
				[]any{alSym("set!"), alSym("src"), alSym("dst")},
				[]any{alSym("set!"), alSym("dst"), alSym("tmp")},
			},
			[]any{alSym("set!"), alSym("width"), []any{alSym("shl"), alSym("width"), 1}},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("totc"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("shl"), alSym("n"), 4}, []any{alSym("shl"), alSym("n"), 3}},
				},
				[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
				[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totc")}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u<="), alSym("nxt"), []any{alSym("hl-get")}},
				[]any{
					alSym("progn"),
					[]any{alSym("hp-set"), alSym("nxt")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("src")}, 5}},
							},
							[]any{alSym("out"), alSym("val"), []any{nil}},
							[]any{alSym("p"), alSym("i64"), alSym("cur")},
							[]any{alSym("j"), alSym("i64"), []any{alSym("-"), alSym("n"), 1}},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">="), alSym("j"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}}},
								[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, 6152},
								[]any{
									alSym("store"),
									alSym("val"),
									alSym("cp"),
									8,
									[]any{alSym("loadx"), alSym("val"), alSym("sp"), alSym("j"), 8, 16},
								},
								[]any{alSym("store"), alSym("val"), alSym("cp"), 16, alSym("out")},
								[]any{alSym("set!"), alSym("out"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 1}}},
								[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 24}},
								[]any{alSym("set!"), alSym("j"), []any{alSym("-"), alSym("j"), 1}},
							},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("out"), alSym("val"), []any{nil}},
					[]any{alSym("j"), alSym("i64"), []any{alSym("-"), alSym("n"), 1}},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">="), alSym("j"), 0},
					[]any{
						alSym("set!"),
						alSym("out"),
						[]any{
							alSym("call"),
							"rt_b_cons",
							[]any{
								alSym("loadx"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("src")}, 5}},
								alSym("j"),
								8,
								16,
							},
							alSym("out"),
						},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("-"), alSym("j"), 1}},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
	}}, []any{
		alSym("routine"),
		"rt_w1d_sort_keys",
		[]any{
			[]any{alSym("ks"), alSym("val")},
			[]any{alSym("n"), alSym("i64")},
			[]any{alSym("cache"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("if"), []any{alSym("<="), alSym("n"), 1}, []any{alSym("ret"), alSym("ks")}},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("v0"), alSym("val"), []any{alSym("call"), "rt_w1d_alloc_nil_vec", alSym("n")}},
				[]any{alSym("v1"), alSym("val"), []any{alSym("call"), "rt_w1d_alloc_nil_vec", alSym("n")}},
				[]any{alSym("cur"), alSym("val"), alSym("ks")},
				[]any{alSym("idx"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("idx"), alSym("n")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("k"),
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
						alSym("storex"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v0")}, 5}},
						alSym("idx"),
						8,
						16,
						alSym("k"),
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
					[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("idx"), 1}},
				},
			},
			[]any{
				alSym("tailcall"),
				"rt_w1d_sort_keys_vec",
				alSym("v0"),
				alSym("v1"),
				alSym("n"),
				alSym("cache"),
			},
		},
	}}
}

// Part 34 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_hnode_keys` .. `rt_w1d_hnode_merge_into` (6 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart34() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_keys",
			[]any{[]any{alSym("hn"), alSym("val")}, []any{alSym("acc"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("ns"),
						alSym("i64"),
						[]any{
							alSym("shr"),
							[]any{
								alSym("-"),
								[]any{
									alSym("shr"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
										0,
									},
									8,
								},
								16,
							},
							3,
						},
					},
					[]any{alSym("cur"), alSym("val"), alSym("acc")},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("ns")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("el"),
								alSym("val"),
								[]any{
									alSym("loadx"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
									alSym("i"),
									8,
									16,
								},
							},
							[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 7}, 1},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("k"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ew"), 1}},
											8,
										},
									},
								},
								[]any{alSym("set!"), alSym("cur"), []any{alSym("call"), "rt_b_cons", alSym("k"), alSym("cur")}},
							},
							[]any{
								alSym("set!"),
								alSym("cur"),
								[]any{alSym("call"), "rt_w1d_hnode_keys", alSym("el"), alSym("cur")},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), alSym("cur")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_map_keys_raw",
			[]any{[]any{alSym("m"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("root"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}},
							16,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("val->i64"), alSym("root")}, 7},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{alSym("tailcall"), "rt_w1d_hnode_keys", alSym("root"), []any{nil}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_map_keys",
			[]any{[]any{alSym("m"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("m")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_map"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
						6312,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_map"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cnt"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("cnt"), 1},
						[]any{alSym("tailcall"), "rt_w1d_map_keys_raw", alSym("m")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("v0"), alSym("val"), []any{alSym("call"), "rt_w1d_alloc_nil_vec", alSym("cnt")}},
							[]any{alSym("v1"), alSym("val"), []any{alSym("call"), "rt_w1d_alloc_nil_vec", alSym("cnt")}},
							[]any{
								alSym("root"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("m")}, 5}},
									16,
								},
							},
							[]any{
								alSym("_n"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1d_hnode_fill_keys", alSym("root"), alSym("v0"), 0},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_sort_keys_vec",
							alSym("v0"),
							alSym("v1"),
							alSym("cnt"),
							[]any{nil},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_map_new",
			[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("argc"), 1}, 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_map_odd"}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("av"), alSym("i64"), []any{alSym("ptr->i64"), alSym("argv")}},
					[]any{alSym("acc"), alSym("val"), []any{alSym("call"), "rt_b_make_map"}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("argc")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("k"),
								alSym("val"),
								[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("av")}, alSym("i"), 8, 0},
							},
							[]any{
								alSym("v"),
								alSym("val"),
								[]any{
									alSym("loadx"),
									alSym("val"),
									[]any{alSym("i64->ptr"), alSym("av")},
									[]any{alSym("+"), alSym("i"), 1},
									8,
									0,
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("acc"),
							[]any{alSym("call"), "rt_fbip_map_put", alSym("acc"), alSym("k"), alSym("v")},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 2}},
				},
				[]any{alSym("ret"), alSym("acc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_map_from_pairs",
			[]any{[]any{alSym("pairs"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("val"), alSym("pairs")},
					[]any{alSym("acc"), alSym("val"), []any{alSym("call"), "rt_b_make_map"}},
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
							[]any{alSym("pr"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 8}},
							[]any{alSym("tl"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 16}},
							[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("pr")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 1},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("pk"),
									alSym("val"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("pw"), 1}},
										8,
									},
								},
								[]any{
									alSym("pv"),
									alSym("val"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("pw"), 1}},
										16,
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{alSym("call"), "rt_fbip_map_put", alSym("acc"), alSym("pk"), alSym("pv")},
							},
							[]any{alSym("set!"), alSym("cur"), alSym("tl")},
						},
					},
				},
				[]any{alSym("ret"), alSym("acc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_merge_into",
			[]any{[]any{alSym("hn"), alSym("val")}, []any{alSym("m"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("ns"),
						alSym("i64"),
						[]any{
							alSym("shr"),
							[]any{
								alSym("-"),
								[]any{
									alSym("shr"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
										0,
									},
									8,
								},
								16,
							},
							3,
						},
					},
					[]any{alSym("acc"), alSym("val"), alSym("m")},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("ns")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("el"),
								alSym("val"),
								[]any{
									alSym("loadx"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
									alSym("i"),
									8,
									16,
								},
							},
							[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("pk"),
										alSym("val"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
									},
									[]any{
										alSym("pv"),
										alSym("val"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
									},
								},
								[]any{
									alSym("set!"),
									alSym("acc"),
									[]any{alSym("call"), "rt_fbip_map_put", alSym("acc"), alSym("pk"), alSym("pv")},
								},
							},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{alSym("call"), "rt_w1d_hnode_merge_into", alSym("el"), alSym("acc")},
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

// Part 35 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_b_map_merge` .. `rt_map_get_str_range` (3 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart35() any {
	return []any{[]any{
		alSym("routine"),
		"rt_b_map_merge",
		[]any{[]any{alSym("m1"), alSym("val")}, []any{alSym("m2"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("w1"), alSym("i64"), []any{alSym("val->i64"), alSym("m1")}},
				[]any{alSym("w2"), alSym("i64"), []any{alSym("val->i64"), alSym("m2")}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("w1"), 7}, 5},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_map"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w1")}, -5},
					6312,
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_map"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("w2"), 7}, 5},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_map"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w2")}, -5},
					6312,
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_err_not_map"},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("r1"),
						alSym("val"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("w1")}, 11},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("val->i64"), alSym("r1")}, 7},
					[]any{alSym("ret"), alSym("m2")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("r2"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m2")}},
								11,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("val->i64"), alSym("r2")}, 7},
						[]any{alSym("ret"), alSym("m1")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("cnt1"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m1")}},
									3,
								},
							},
							[]any{
								alSym("acc"),
								alSym("val"),
								[]any{alSym("call"), "rt_w1d_map_alloc", alSym("cnt1"), alSym("r1")},
							},
							[]any{
								alSym("r2b"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("m2")}},
									11,
								},
							},
						},
						[]any{alSym("tailcall"), "rt_w1d_hnode_merge_into", alSym("r2b"), alSym("acc")},
					},
				},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_w1d_slice_eq_range",
		[]any{
			[]any{alSym("sl"), alSym("val")},
			[]any{alSym("b2"), alSym("i64")},
			[]any{alSym("len2"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("sl")}}},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 5},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("sw"), 5}}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("sp"), 0}, 248},
						200,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("sp"), 24}, alSym("len2")},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("bstr"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 8}},
						[]any{alSym("off"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
						[]any{
							alSym("b1"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bstr")}, 2}, 16},
								alSym("off"),
							},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("b1"), alSym("b2")}, []any{alSym("ret"), 1}},
					[]any{
						alSym("tailcall"),
						"rt_w1d_eq_bytes_raw",
						alSym("b1"),
						alSym("len2"),
						alSym("b2"),
						alSym("len2"),
					},
				},
			},
		},
	}, []any{alSym("routine"), "rt_map_get_str_range", []any{
		[]any{alSym("m"), alSym("val")},
		[]any{alSym("s"), alSym("val")},
		[]any{alSym("i"), alSym("val")},
		[]any{alSym("j"), alSym("val")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("attrs"), alSym("noguard")}, []any{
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
				[]any{alSym("base"), alSym("i64"), 0},
				[]any{alSym("slen"), alSym("i64"), 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("ts"), 2},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("os"), alSym("i64"), []any{alSym("-"), alSym("ws"), 2}}},
					[]any{
						alSym("set!"),
						alSym("slen"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("os")}, 8},
					},
					[]any{alSym("set!"), alSym("base"), []any{alSym("+"), alSym("os"), 16}},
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
							[]any{alSym("bstr"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 8}},
							[]any{alSym("off"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
						},
						[]any{alSym("set!"), alSym("slen"), []any{alSym("load"), alSym("i64"), alSym("sp"), 24}},
						[]any{
							alSym("set!"),
							alSym("base"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bstr")}, 2}, 16},
								alSym("off"),
							},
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
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("m")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_map_val"},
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
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wm"), 5}},
								0,
							},
							248,
						},
						168,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_map_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cur"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wm"), 5}},
								16,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("val->i64"), alSym("cur")}, 7},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("rptr"), alSym("i64"), []any{alSym("+"), alSym("base"), alSym("si")}},
							[]any{alSym("rlen"), alSym("i64"), []any{alSym("-"), alSym("sj"), alSym("si")}},
							[]any{
								alSym("h"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1d_hash_bytes", alSym("rptr"), alSym("rlen")},
							},
						},
						[]any{alSym("call-void"), "rt_w1d_sb_fuel_chk"},
						[]any{
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("cp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 5}},
									},
									[]any{alSym("bm"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("hdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
											[]any{
												alSym("ns"),
												alSym("i64"),
												[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 16}, 3},
											},
											[]any{alSym("idx"), alSym("i64"), 0},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("idx"), alSym("ns")},
											[]any{
												alSym("let*"),
												[]any{
													[]any{
														alSym("pr"),
														alSym("val"),
														[]any{alSym("loadx"), alSym("val"), alSym("cp"), alSym("idx"), 8, 16},
													},
													[]any{
														alSym("pk"),
														alSym("val"),
														[]any{
															alSym("load"),
															alSym("val"),
															[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pr")}, 1}},
															8,
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														[]any{alSym("call"), "rt_w1d_slice_eq_range", alSym("pk"), alSym("rptr"), alSym("rlen")},
														0,
													},
													[]any{
														alSym("ret"),
														[]any{
															alSym("load"),
															alSym("val"),
															[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pr")}, 1}},
															16,
														},
													},
												},
											},
											[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("idx"), 1}},
										},
										[]any{alSym("ret"), []any{nil}},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("bit"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("loadx"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
													[]any{alSym("and"), alSym("h"), 31},
													4,
													0,
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
										[]any{alSym("ret"), []any{nil}},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("slot_idx"),
												alSym("i64"),
												[]any{alSym("popcnt"), []any{alSym("and"), alSym("bm"), []any{alSym("-"), alSym("bit"), 1}}},
											},
											[]any{
												alSym("el"),
												alSym("val"),
												[]any{alSym("loadx"), alSym("val"), alSym("cp"), alSym("slot_idx"), 8, 16},
											},
											[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 7}, 1},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("pk"),
														alSym("val"),
														[]any{
															alSym("load"),
															alSym("val"),
															[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ew"), 1}},
															8,
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														[]any{alSym("call"), "rt_w1d_slice_eq_range", alSym("pk"), alSym("rptr"), alSym("rlen")},
														0,
													},
													[]any{
														alSym("ret"),
														[]any{
															alSym("load"),
															alSym("val"),
															[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ew"), 1}},
															16,
														},
													},
													[]any{alSym("ret"), []any{nil}},
												},
											},
										},
										[]any{alSym("set!"), alSym("cur"), alSym("el")},
										[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
									},
								},
							},
						},
						[]any{alSym("ret"), []any{nil}},
					},
				},
			},
		},
	}}}
}

// Part 36 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
// `rt_w1d_hnode_fold` and `rt_b_map_fold` (unordered zero-allocation HAMT traversal).
// local
func xaAirRtW1dHamtPart36() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_fold",
			[]any{
				[]any{alSym("hn"), alSym("val")},
				[]any{alSym("fn"), alSym("val")},
				[]any{alSym("acc"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("ns"),
						alSym("i64"),
						[]any{
							alSym("shr"),
							[]any{
								alSym("-"),
								[]any{
									alSym("shr"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
										0,
									},
									8,
								},
								16,
							},
							3,
						},
					},
					[]any{alSym("cur"), alSym("val"), alSym("acc")},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("ns"), 1}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("ns")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("el"),
								alSym("val"),
								[]any{
									alSym("loadx"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
									alSym("i"),
									8,
									16,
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
									[]any{alSym("k"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("pp"), 8}},
									[]any{alSym("v"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("pp"), 16}},
								},
								[]any{
									alSym("set!"),
									alSym("cur"),
									[]any{alSym("call-clo"), alSym("fn"), alSym("cur"), alSym("k"), alSym("v")},
								},
							},
							[]any{
								alSym("set!"),
								alSym("cur"),
								[]any{alSym("call"), "rt_w1d_hnode_fold", alSym("el"), alSym("fn"), alSym("cur")},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), alSym("cur")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_map_fold",
			[]any{
				[]any{alSym("fn"), alSym("val")},
				[]any{alSym("init"), alSym("val")},
				[]any{alSym("m"), alSym("val")},
			},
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
				[]any{[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("m")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 5},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_map"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("mp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("wm"), 5}}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("mp"), 0}, 248},
							168,
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_err_not_map"},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("root"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("mp"), 16}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("val->i64"), alSym("root")}, 7},
							[]any{alSym("ret"), alSym("init")},
						},
						[]any{alSym("tailcall"), "rt_w1d_hnode_fold", alSym("root"), alSym("fn"), alSym("init")},
					},
				},
			},
		},
	}
}

// Returns Wave 1 Data persistent 32-way HAMT map routines, structural hashing,
// FBIP in-place map updates, and total-order key sorting/range-lookup primitives.
func xaAirRtW1dMapRoutines() any {
	return xaAirRtW1dConcat(
		[]any{
			xaAirRtW1dHamtARoutines(),
			xaAirRtW1dHamtPart17(),
			xaAirRtW1dHamtPart18(),
			xaAirRtW1dHamtPart19(),
			xaAirRtW1dHamtPart20(),
			xaAirRtW1dHamtPart21(),
			xaAirRtW1dHamtPart22(),
			xaAirRtW1dHamtPart23(),
			xaAirRtW1dHamtPart24(),
			[]any{xaAirRtW1dFbipHnodePutCollForm(), xaAirRtW1dFbipHnodePutForm()},
			xaAirRtW1dHamtPart25a(),
			xaAirRtW1dHamtPart25b(),
			xaAirRtW1dHamtPart25c(),
			xaAirRtW1dHamtPart25(),
			xaAirRtW1dHamtPart26a(),
			xaAirRtW1dHamtPart26(),
			xaAirRtW1dHamtPart27(),
			xaAirRtW1dHamtPart28(),
			[]any{xaAirRtW1dCmpBytesRoutine(), xaAirRtW1dEqBytesRawRoutine()},
			xaAirRtW1dHamtPart29(),
			xaAirRtW1dHamtPart30(),
			xaAirRtW1dHamtPart31(),
			xaAirRtW1dHamtPart32(),
			xaAirRtW1dHamtPart33(),
			xaAirRtW1dHamtPart34a(),
			xaAirRtW1dHamtPart34(),
			xaAirRtW1dHamtPart35(),
			xaAirRtW1dHamtPart36(),
		},
	)
}

