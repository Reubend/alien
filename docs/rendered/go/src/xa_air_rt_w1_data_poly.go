// [Alien pure view (go) | 33 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }

// Part 1 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_w1d_eq_bytes` .. `rt_w1d_eq_self_kind` (5 routines), verbatim in template order.
// local
func xaAirRtW1dPolyPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_eq_bytes",
			[]any{
				[]any{alSym("b1"), alSym("i64")},
				[]any{alSym("b2"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("b1"), alSym("b2")}, []any{alSym("ret"), 1}},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym(">"), alSym("n"), 64},
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				},
				[]any{alSym("tailcall"), "rt_w1d_eq_bytes_sb", alSym("b1"), alSym("b2"), alSym("n")},
			},
			[]any{
				alSym("tailcall"),
				"rt_w1d_eq_bytes_raw",
				alSym("b1"),
				alSym("n"),
				alSym("b2"),
				alSym("n"),
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_eq_rec_top",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("rem"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("s0"), alSym("i64"), []any{alSym("tc-load"), alSym("stack-limit")}},
					[]any{alSym("slim"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("s0"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("act"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122888}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("act"), 0},
							[]any{alSym("set!"), alSym("slim"), alSym("s0")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sb"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 40},
									},
								},
								[]any{
									alSym("set!"),
									alSym("slim"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("sb"), 0},
										[]any{alSym("+"), alSym("sb"), 20480},
										alSym("s0"),
									},
								},
							},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_eq_rec", alSym("a"), alSym("b"), alSym("rem"), alSym("slim")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_eq_cross_struct",
			[]any{
				[]any{alSym("rs"), alSym("val")},
				[]any{alSym("bv"), alSym("val")},
				[]any{alSym("is_i64"), alSym("i64")},
				[]any{alSym("nrem"), alSym("i64")},
				[]any{alSym("slim"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("rp_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("rs")}, 5}},
					[]any{alSym("bp_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bv")}, 5}},
					[]any{
						alSym("hdr"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rp_i")}, 0},
					},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 8}, 3},
					},
					[]any{
						alSym("bn"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bp_i")}, 8},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("n"), alSym("bn")}, []any{alSym("ret"), 0}},
				[]any{alSym("if"), []any{alSym("<="), alSym("n"), 0}, []any{alSym("ret"), 1}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("nrem"), 0},
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("slim"), 0},
							[]any{alSym("u<="), []any{alSym("fp-get")}, alSym("slim")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("nrem"), 1}, 0},
						[]any{alSym("ret"), 2},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_depth"}, []any{alSym("ret"), 0}},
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
						[]any{
							alSym("s0"),
							alSym("val"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("rp_i")}, 8},
						},
						[]any{
							alSym("v0"),
							alSym("val"),
							[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("bp_i")}, 0, 8, 16},
						},
						[]any{
							alSym("r"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1d_eq_rec", alSym("s0"), alSym("v0"), alSym("nrem"), alSym("slim")},
						},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("r"), 1}, []any{alSym("ret"), alSym("r")}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), 1}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("rp_c"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("rs")}, 5}},
								[]any{alSym("bp_c"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bv")}, 5}},
								[]any{
									alSym("vel"),
									alSym("val"),
									[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("bp_c")}, alSym("i"), 8, 16},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("is_i64"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("rw"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rp_c")}, alSym("i"), 8, 8},
										},
										[]any{alSym("vw"), alSym("i64"), []any{alSym("val->i64"), alSym("vel")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("vw"), 7}, 0},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("rw"), []any{alSym("sar"), alSym("vw"), 3}},
											[]any{alSym("ret"), 0},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("vw"), 7}, 6},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("qp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("vw"), 6}}},
													[]any{alSym("sn"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("qp"), 8}},
													[]any{alSym("nl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("qp"), 16}},
												},
												[]any{alSym("if"), []any{alSym("u>"), alSym("nl"), 2}, []any{alSym("ret"), 0}},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("mg"),
															alSym("i64"),
															[]any{
																alSym("if"),
																[]any{alSym(">"), alSym("nl"), 0},
																[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("qp"), 24}},
																0,
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym(">"), alSym("nl"), 1},
														[]any{
															alSym("set!"),
															alSym("mg"),
															[]any{
																alSym("or"),
																alSym("mg"),
																[]any{
																	alSym("shl"),
																	[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("qp"), 28}},
																	32,
																},
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym(">="), alSym("sn"), 0},
														[]any{
															alSym("if"),
															[]any{
																alSym("or"),
																[]any{alSym("<"), alSym("mg"), 0},
																[]any{alSym("!="), alSym("rw"), alSym("mg")},
															},
															[]any{alSym("ret"), 0},
														},
														[]any{
															alSym("if"),
															[]any{
																alSym("or"),
																[]any{alSym("u>"), alSym("mg"), -9223372036854775808},
																[]any{alSym("!="), alSym("rw"), []any{alSym("-"), 0, alSym("mg")}},
															},
															[]any{alSym("ret"), 0},
														},
													},
												},
											},
											[]any{alSym("ret"), 0},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("rf"),
											alSym("f64"),
											[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("rp_c")}, alSym("i"), 8, 8},
										},
										[]any{alSym("vw"), alSym("i64"), []any{alSym("val->i64"), alSym("vel")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("vw"), 7}, 5},
										[]any{alSym("ret"), 0},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("vp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("vw"), 5}}}},
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("vp"), 0}, 248},
												216,
											},
											[]any{alSym("ret"), 0},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("not"),
												[]any{alSym("f=="), alSym("rf"), []any{alSym("load"), alSym("f64"), alSym("vp"), 8}},
											},
											[]any{alSym("ret"), 0},
										},
									},
								},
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
			"rt_w1d_eq_ieee_obj",
			[]any{[]any{alSym("w"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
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
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("sub"), 216},
							[]any{alSym("=="), alSym("sub"), 56},
							[]any{alSym("=="), alSym("sub"), 88},
							[]any{alSym("=="), alSym("sub"), 120},
						},
						1,
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_eq_self_kind",
			[]any{[]any{alSym("w"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 1}, []any{alSym("ret"), 2}},
				[]any{alSym("if"), []any{alSym("!="), alSym("tg"), 5}, []any{alSym("ret"), 0}},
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
						[]any{alSym("ret"), 2},
					},
					[]any{alSym("tailcall"), "rt_w1d_eq_ieee_obj", alSym("w")},
				},
			},
		},
	}
}

// Part 2 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_w1d_key_eq_rem` .. `rt_w1d_has_nan_mmap` (5 routines), verbatim in template order.
// local
func xaAirRtW1dPolyPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_key_eq_rem",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("rem"), alSym("i64")},
				[]any{alSym("slim_in"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
					[]any{alSym("ta"), alSym("i64"), []any{alSym("and"), alSym("wa"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wa"), alSym("wb")},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("ta"), 1}, []any{alSym("!="), alSym("ta"), 5}},
							[]any{alSym("ret"), 1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ta"), 5},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sub"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, -5},
											248,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("sub"), 216},
										[]any{alSym("!="), alSym("sub"), 104},
										[]any{alSym("!="), alSym("sub"), 168},
										[]any{alSym("!="), alSym("sub"), 56},
										[]any{alSym("!="), alSym("sub"), 88},
										[]any{alSym("!="), alSym("sub"), 120},
									},
									[]any{alSym("ret"), 1},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("slim_in"), 0},
							[]any{alSym("tailcall"), "rt_w1d_eq_rec_top", alSym("a"), alSym("b"), alSym("rem")},
							[]any{
								alSym("tailcall"),
								"rt_w1d_eq_rec",
								alSym("a"),
								alSym("b"),
								alSym("rem"),
								alSym("slim_in"),
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("ta"), []any{alSym("and"), alSym("wb"), 7}},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ta"), 2},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("la"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 6},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									alSym("la"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 6},
								},
								[]any{alSym("ret"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<="), alSym("la"), 16},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("la"), 8},
										[]any{
											alSym("ret"),
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{
														alSym("=="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 14},
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 14},
													},
													[]any{
														alSym("=="),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), alSym("la")}},
															6,
														},
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), alSym("la")}},
															6,
														},
													},
												},
												1,
												0,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("la"), 4},
										[]any{
											alSym("ret"),
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{
														alSym("=="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("wa")}, 14},
														},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("wb")}, 14},
														},
													},
													[]any{
														alSym("=="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i32"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), alSym("la")}},
																10,
															},
														},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i32"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), alSym("la")}},
																10,
															},
														},
													},
												},
												1,
												0,
											},
										},
									},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_eq_bytes_raw",
								[]any{alSym("+"), alSym("wa"), 14},
								alSym("la"),
								[]any{alSym("+"), alSym("wb"), 14},
								alSym("la"),
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("ta"), 1},
						[]any{alSym("!="), alSym("ta"), 5},
						[]any{alSym("!="), alSym("ta"), 6},
						[]any{alSym("!="), alSym("ta"), 2},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("slim_in"), 0},
					[]any{alSym("tailcall"), "rt_w1d_eq_rec_top", alSym("a"), alSym("b"), alSym("rem")},
					[]any{
						alSym("tailcall"),
						"rt_w1d_eq_rec",
						alSym("a"),
						alSym("b"),
						alSym("rem"),
						alSym("slim_in"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_key_eq",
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
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wa"), alSym("wb")},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("ta"), 1}, []any{alSym("!="), alSym("ta"), 5}},
							[]any{alSym("ret"), 1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ta"), 5},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sub"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, -5},
											248,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("sub"), 216},
										[]any{alSym("!="), alSym("sub"), 104},
										[]any{alSym("!="), alSym("sub"), 168},
										[]any{alSym("!="), alSym("sub"), 56},
										[]any{alSym("!="), alSym("sub"), 88},
										[]any{alSym("!="), alSym("sub"), 120},
									},
									[]any{alSym("ret"), 1},
								},
							},
						},
						[]any{alSym("tailcall"), "rt_equal_bool", alSym("a"), alSym("b")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("ta"), []any{alSym("and"), alSym("wb"), 7}},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ta"), 2},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("la"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 6},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									alSym("la"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 6},
								},
								[]any{alSym("ret"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<="), alSym("la"), 16},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("la"), 8},
										[]any{
											alSym("ret"),
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{
														alSym("=="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 14},
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 14},
													},
													[]any{
														alSym("=="),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), alSym("la")}},
															6,
														},
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), alSym("la")}},
															6,
														},
													},
												},
												1,
												0,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("la"), 4},
										[]any{
											alSym("ret"),
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{
														alSym("=="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("wa")}, 14},
														},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("wb")}, 14},
														},
													},
													[]any{
														alSym("=="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i32"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), alSym("la")}},
																10,
															},
														},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i32"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), alSym("la")}},
																10,
															},
														},
													},
												},
												1,
												0,
											},
										},
									},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_eq_bytes_raw",
								[]any{alSym("+"), alSym("wa"), 14},
								alSym("la"),
								[]any{alSym("+"), alSym("wb"), 14},
								alSym("la"),
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("ta"), 1},
						[]any{alSym("!="), alSym("ta"), 5},
						[]any{alSym("!="), alSym("ta"), 6},
						[]any{alSym("!="), alSym("ta"), 2},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("tailcall"), "rt_equal_bool", alSym("a"), alSym("b")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_nan_cand",
			[]any{[]any{alSym("w"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 1}, []any{alSym("ret"), 1}},
				[]any{alSym("if"), []any{alSym("!="), alSym("tg"), 5}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}},
						[]any{
							alSym("sub"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}, 248},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), 216},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("fv"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("op"), 8}}},
							[]any{alSym("ret"), []any{alSym("if"), []any{alSym("f-ord"), alSym("fv"), alSym("fv")}, 0, 2}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("sub"), 56},
							[]any{alSym("=="), alSym("sub"), 88},
							[]any{alSym("=="), alSym("sub"), 104},
							[]any{alSym("=="), alSym("sub"), 120},
							[]any{alSym("=="), alSym("sub"), 168},
							[]any{alSym("=="), alSym("sub"), 232},
						},
						[]any{alSym("ret"), 1},
					},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sb_try_charge",
			[]any{[]any{alSym("tc"), alSym("i64")}, []any{alSym("cost"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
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
							[]any{alSym("ret"), 0},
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
			[]any{alSym("ret"), 1},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_has_nan_mmap",
			[]any{
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("nbytes"), alSym("i64")},
				[]any{alSym("other_bytes"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("sb"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 320}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("total"), alSym("i64"), []any{alSym("+"), alSym("nbytes"), alSym("other_bytes")}},
							[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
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
								alSym("used"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("cur_hp"), alSym("sbhp")},
									[]any{alSym("-"), alSym("cur_hp"), alSym("sbhp")},
									0,
								},
							},
							[]any{
								alSym("mlft"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("total"), 67108864},
								[]any{alSym("u>"), alSym("used"), alSym("mlft")},
								[]any{alSym("u>"), alSym("total"), []any{alSym("-"), alSym("mlft"), alSym("used")}},
							},
							[]any{alSym("ret"), 0, 3},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("m"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("mmap"), 0, alSym("nbytes"), 3, 34, -1, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
						[]any{alSym("ret"), 0, []any{alSym("if"), []any{alSym("=="), alSym("sb"), 2}, 3, 4}},
					},
					[]any{alSym("ret"), alSym("m"), 0},
				},
			},
		},
	}
}

// Part 3 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_w1d_has_nan_v_grow` .. `rt_w1d_eq_self_fast` (4 routines), verbatim in template order.
// local
func xaAirRtW1dPolyPart03() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_has_nan_v_grow",
			[]any{
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("v_ptr"), alSym("i64")},
				[]any{alSym("v_cap"), alSym("i64")},
				[]any{alSym("other_bytes"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u>="), alSym("v_cap"), 67108864},
				[]any{
					alSym("ret"),
					0,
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
						3,
						4,
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("ncap"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("v_cap"), 64},
							512,
							[]any{alSym("shl"), alSym("v_cap"), 1},
						},
					},
					[]any{alSym("nbytes"), alSym("i64"), []any{alSym("shl"), alSym("ncap"), 3}},
					[]any{
						alSym("old_b"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("v_cap"), 64},
							0,
							[]any{alSym("shl"), alSym("v_cap"), 3},
						},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("nv"), alSym("i64")}, []any{alSym("err"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_w1d_has_nan_mmap",
						alSym("tc"),
						alSym("nbytes"),
						[]any{alSym("+"), alSym("other_bytes"), alSym("old_b")},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("err"), 0}, []any{alSym("ret"), 0, alSym("err")}},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("nmask"), alSym("i64"), []any{alSym("-"), alSym("ncap"), 1}},
							[]any{alSym("ri"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("ri"), alSym("v_cap")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ek"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("v_ptr")}, alSym("ri"), 8, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("ek"), 0},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("rk"), alSym("i64"), []any{alSym("shr"), alSym("ek"), 3}},
											[]any{
												alSym("rj"),
												alSym("i64"),
												[]any{
													alSym("and"),
													[]any{
														alSym("*"),
														[]any{alSym("xor"), alSym("rk"), []any{alSym("shr"), alSym("rk"), 30}},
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
												[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nv")}, alSym("rj"), 8, 0},
												0,
											},
											[]any{
												alSym("set!"),
												alSym("rj"),
												[]any{alSym("and"), []any{alSym("+"), alSym("rj"), 1}, alSym("nmask")},
											},
										},
										[]any{
											alSym("storex"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("nv")},
											alSym("rj"),
											8,
											0,
											alSym("ek"),
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("ri"), []any{alSym("+"), alSym("ri"), 1}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("v_cap"), 64},
						[]any{
							alSym("sys-void"),
							alSym("munmap"),
							alSym("v_ptr"),
							[]any{alSym("shl"), alSym("v_cap"), 3},
						},
					},
					[]any{alSym("ret"), alSym("nv"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_has_nan_s_grow",
			[]any{
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("s_ptr"), alSym("i64")},
				[]any{alSym("s_cap"), alSym("i64")},
				[]any{alSym("s_len"), alSym("i64")},
				[]any{alSym("other_bytes"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u>="), alSym("s_cap"), 67108864},
				[]any{
					alSym("ret"),
					0,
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
						3,
						4,
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("ncap"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("s_cap"), 64},
							512,
							[]any{alSym("shl"), alSym("s_cap"), 1},
						},
					},
					[]any{alSym("nbytes"), alSym("i64"), []any{alSym("shl"), alSym("ncap"), 3}},
					[]any{
						alSym("old_b"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("s_cap"), 64},
							0,
							[]any{alSym("shl"), alSym("s_cap"), 3},
						},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("ns"), alSym("i64")}, []any{alSym("err"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_w1d_has_nan_mmap",
						alSym("tc"),
						alSym("nbytes"),
						[]any{alSym("+"), alSym("other_bytes"), alSym("old_b")},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("err"), 0}, []any{alSym("ret"), 0, alSym("err")}},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("ns")},
						[]any{alSym("i64->ptr"), alSym("s_ptr")},
						[]any{alSym("shl"), alSym("s_len"), 3},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("s_cap"), 64},
						[]any{
							alSym("sys-void"),
							alSym("munmap"),
							alSym("s_ptr"),
							[]any{alSym("shl"), alSym("s_cap"), 3},
						},
					},
					[]any{alSym("ret"), alSym("ns"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_has_nan_eq",
			[]any{[]any{alSym("w"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("call"), "rt_w1d_has_nan", alSym("w")}, 0},
					1,
					0,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_eq_self_fast",
			[]any{[]any{alSym("w"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_w1d_has_nan_eq", alSym("w")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 5},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}},
							[]any{
								alSym("sub"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}, 248},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 216},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("fv"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("op"), 8}}},
								[]any{alSym("ret"), []any{alSym("if"), []any{alSym("f-ord"), alSym("fv"), alSym("fv")}, 1, 0}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 104},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}}},
								[]any{alSym("if"), []any{alSym("=="), alSym("n"), 0}, []any{alSym("ret"), 1}},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("n"), 16},
									[]any{alSym("tailcall"), "rt_w1d_has_nan_eq", alSym("w")},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("k"), alSym("i64"), 0}},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("k"), alSym("n")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("el"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i64"), alSym("op"), alSym("k"), 8, 16},
												},
												[]any{alSym("et"), alSym("i64"), []any{alSym("and"), alSym("el"), 7}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("et"), 1},
												[]any{alSym("tailcall"), "rt_w1d_has_nan_eq", alSym("w")},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("et"), 5},
												[]any{
													alSym("let*"),
													[]any{
														[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("el"), 5}}},
														[]any{
															alSym("esub"),
															alSym("i64"),
															[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}, 248},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("esub"), 216},
														[]any{
															alSym("let"),
															[]any{[]any{alSym("fv"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("ep"), 8}}},
															[]any{
																alSym("if"),
																[]any{alSym("not"), []any{alSym("f-ord"), alSym("fv"), alSym("fv")}},
																[]any{alSym("ret"), 0},
															},
														},
														[]any{
															alSym("if"),
															[]any{
																alSym("or"),
																[]any{alSym("=="), alSym("esub"), 56},
																[]any{alSym("=="), alSym("esub"), 88},
																[]any{alSym("=="), alSym("esub"), 104},
																[]any{alSym("=="), alSym("esub"), 120},
																[]any{alSym("=="), alSym("esub"), 168},
																[]any{alSym("=="), alSym("esub"), 232},
															},
															[]any{alSym("tailcall"), "rt_w1d_has_nan_eq", alSym("w")},
														},
													},
												},
											},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
									},
									[]any{alSym("ret"), 1},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 168},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("op"), 8}, 0},
								[]any{alSym("ret"), 1},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("r"),
											alSym("i64"),
											[]any{alSym("call"), "rt_w1d_hnode_no_nan", []any{alSym("load"), alSym("val"), alSym("op"), 16}},
										},
									},
									[]any{alSym("if"), []any{alSym("!="), alSym("r"), 2}, []any{alSym("ret"), alSym("r")}},
									[]any{alSym("tailcall"), "rt_w1d_has_nan_eq", alSym("w")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("sub"), 56},
								[]any{alSym("=="), alSym("sub"), 88},
								[]any{alSym("=="), alSym("sub"), 120},
								[]any{alSym("=="), alSym("sub"), 232},
							},
							[]any{alSym("tailcall"), "rt_w1d_has_nan_eq", alSym("w")},
						},
						[]any{alSym("ret"), 1},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("cur"), alSym("i64"), alSym("w")}, []any{alSym("rem"), alSym("i64"), 16}},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("rem"), 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}}},
								[]any{alSym("hd"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pp"), 8}},
								[]any{alSym("ht"), alSym("i64"), []any{alSym("and"), alSym("hd"), 7}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ht"), 1},
								[]any{alSym("tailcall"), "rt_w1d_has_nan_eq", alSym("w")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ht"), 5},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("hp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("hd"), 5}}},
										[]any{
											alSym("hsub"),
											alSym("i64"),
											[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("hp"), 0}, 248},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("hsub"), 216},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("fv"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("hp"), 8}}},
											[]any{
												alSym("if"),
												[]any{alSym("not"), []any{alSym("f-ord"), alSym("fv"), alSym("fv")}},
												[]any{alSym("ret"), 0},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("=="), alSym("hsub"), 56},
												[]any{alSym("=="), alSym("hsub"), 88},
												[]any{alSym("=="), alSym("hsub"), 104},
												[]any{alSym("=="), alSym("hsub"), 120},
												[]any{alSym("=="), alSym("hsub"), 168},
												[]any{alSym("=="), alSym("hsub"), 232},
											},
											[]any{alSym("tailcall"), "rt_w1d_has_nan_eq", alSym("w")},
										},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("tl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pp"), 16}},
									[]any{alSym("tt"), alSym("i64"), []any{alSym("and"), alSym("tl"), 7}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tt"), 1},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("cur"), alSym("tl")},
										[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 1}},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("if"), []any{alSym("!="), alSym("tt"), 5}, []any{alSym("ret"), 1}},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("tp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("tl"), 5}}},
												[]any{
													alSym("tsub"),
													alSym("i64"),
													[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("tp"), 0}, 248},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("tsub"), 216},
												[]any{
													alSym("let"),
													[]any{[]any{alSym("fv"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("tp"), 8}}},
													[]any{alSym("ret"), []any{alSym("if"), []any{alSym("f-ord"), alSym("fv"), alSym("fv")}, 1, 0}},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("=="), alSym("tsub"), 56},
													[]any{alSym("=="), alSym("tsub"), 88},
													[]any{alSym("=="), alSym("tsub"), 104},
													[]any{alSym("=="), alSym("tsub"), 120},
													[]any{alSym("=="), alSym("tsub"), 168},
													[]any{alSym("=="), alSym("tsub"), 232},
												},
												[]any{alSym("tailcall"), "rt_w1d_has_nan_eq", alSym("w")},
											},
											[]any{alSym("ret"), 1},
										},
									},
								},
							},
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_has_nan_eq", alSym("w")},
				},
			},
		},
	}
}

// Piece 1 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
// nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
// local
func xaAirRtW1dHasNanPiece1() any {
	return []any{
		alSym("let*"),
		[]any{
			[]any{alSym("v_ptr"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 512}}},
			[]any{alSym("s_ptr"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 512}}},
			[]any{alSym("v_cap"), alSym("i64"), 64},
			[]any{alSym("v_len"), alSym("i64"), 0},
			[]any{alSym("s_cap"), alSym("i64"), 64},
			[]any{alSym("s_len"), alSym("i64"), 0},
			[]any{alSym("cur"), alSym("i64"), alSym("root_w")},
			[]any{alSym("res"), alSym("i64"), 0},
			[]any{alSym("zi"), alSym("i64"), 0},
		},
		[]any{
			alSym("impl"),
			[]any{
				alSym("x86-64"),
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("vz"),
							[]any{alSym("vec"), alSym("i8"), 16},
							[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 0},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("zi"), 512},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							[]any{alSym("i64->ptr"), alSym("v_ptr")},
							alSym("zi"),
							alSym("vz"),
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							[]any{alSym("i64->ptr"), alSym("v_ptr")},
							[]any{alSym("+"), alSym("zi"), 16},
							alSym("vz"),
						},
						[]any{alSym("set!"), alSym("zi"), []any{alSym("+"), alSym("zi"), 32}},
					},
				},
			},
			[]any{
				alSym("aarch64"),
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("vz"),
							[]any{alSym("vec"), alSym("i8"), 16},
							[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 0},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("zi"), 512},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							[]any{alSym("i64->ptr"), alSym("v_ptr")},
							alSym("zi"),
							alSym("vz"),
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							[]any{alSym("i64->ptr"), alSym("v_ptr")},
							[]any{alSym("+"), alSym("zi"), 16},
							alSym("vz"),
						},
						[]any{alSym("set!"), alSym("zi"), []any{alSym("+"), alSym("zi"), 32}},
					},
				},
			},
			[]any{
				alSym("portable"),
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("zi"), 64},
					[]any{
						alSym("storex"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("v_ptr")},
						alSym("zi"),
						8,
						0,
						0,
					},
					[]any{alSym("set!"), alSym("zi"), []any{alSym("+"), alSym("zi"), 1}},
				},
			},
		},
	}
}

// Piece 2 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
// nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
// local
func xaAirRtW1dHasNanPiece2() any {
	return []any{
		alSym("while"),
		[]any{alSym("=="), 1, 1},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("cur"), 0},
			[]any{
				alSym("progn"),
				[]any{alSym("if"), []any{alSym("=="), alSym("s_len"), 0}, []any{alSym("break")}},
				[]any{alSym("set!"), alSym("s_len"), []any{alSym("-"), alSym("s_len"), 1}},
				[]any{
					alSym("set!"),
					alSym("cur"),
					[]any{
						alSym("loadx"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("s_ptr")},
						alSym("s_len"),
						8,
						0,
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("is_sb"), 0},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_sb_try_charge", alSym("tc"), 1}, 0},
				[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 2}, []any{alSym("break")}},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("mask"), alSym("i64"), []any{alSym("-"), alSym("v_cap"), 1}},
				[]any{alSym("hk"), alSym("i64"), []any{alSym("shr"), alSym("cur"), 3}},
				[]any{
					alSym("idx"),
					alSym("i64"),
					[]any{
						alSym("and"),
						[]any{
							alSym("*"),
							[]any{alSym("xor"), alSym("hk"), []any{alSym("shr"), alSym("hk"), 30}},
							-7046029254386353131,
						},
						alSym("mask"),
					},
				},
				[]any{alSym("seen"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("=="), 1, 1},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ek"),
							alSym("i64"),
							[]any{
								alSym("loadx"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("v_ptr")},
								alSym("idx"),
								8,
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ek"), alSym("cur")},
						[]any{alSym("progn"), []any{alSym("set!"), alSym("seen"), 1}, []any{alSym("break")}},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("ek"), 0}, []any{alSym("break")}},
					[]any{
						alSym("set!"),
						alSym("idx"),
						[]any{alSym("and"), []any{alSym("+"), alSym("idx"), 1}, alSym("mask")},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("seen"), 0},
				[]any{alSym("progn"), []any{alSym("set!"), alSym("cur"), 0}, []any{alSym("continue")}},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">="), []any{alSym("shl"), alSym("v_len"), 1}, alSym("v_cap")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("other_b"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("s_cap"), 64},
								0,
								[]any{alSym("shl"), alSym("s_cap"), 3},
							},
						},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("nv"), alSym("i64")}, []any{alSym("err"), alSym("i64")}},
						[]any{
							alSym("call"),
							"rt_w1d_has_nan_v_grow",
							alSym("tc"),
							alSym("v_ptr"),
							alSym("v_cap"),
							alSym("other_b"),
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("err"), 0},
							[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), alSym("err")}, []any{alSym("break")}},
						},
						[]any{alSym("set!"), alSym("v_ptr"), alSym("nv")},
						[]any{
							alSym("set!"),
							alSym("v_cap"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("v_cap"), 64},
								512,
								[]any{alSym("shl"), alSym("v_cap"), 1},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("nmask"), alSym("i64"), []any{alSym("-"), alSym("v_cap"), 1}}},
							[]any{
								alSym("set!"),
								alSym("idx"),
								[]any{
									alSym("and"),
									[]any{
										alSym("*"),
										[]any{alSym("xor"), alSym("hk"), []any{alSym("shr"), alSym("hk"), 30}},
										-7046029254386353131,
									},
									alSym("nmask"),
								},
							},
							[]any{
								alSym("while"),
								[]any{
									alSym("!="),
									[]any{
										alSym("loadx"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("v_ptr")},
										alSym("idx"),
										8,
										0,
									},
									0,
								},
								[]any{
									alSym("set!"),
									alSym("idx"),
									[]any{alSym("and"), []any{alSym("+"), alSym("idx"), 1}, alSym("nmask")},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("storex"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("v_ptr")},
				alSym("idx"),
				8,
				0,
				alSym("cur"),
			},
			[]any{alSym("set!"), alSym("v_len"), []any{alSym("+"), alSym("v_len"), 1}},
		},
	}
}

// Piece 3 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
// nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
// local
func xaAirRtW1dHasNanPiece3() any {
	return []any{
		[]any{
			alSym("let"),
			[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("cur"), 7}}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 1},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}}},
						[]any{alSym("hd"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}},
						[]any{alSym("tl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 16}},
						[]any{alSym("ht"), alSym("i64"), []any{alSym("and"), alSym("hd"), 7}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("ht"), 1}, []any{alSym("=="), alSym("ht"), 5}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("hc"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("ht"), 1},
										1,
										[]any{alSym("call"), "rt_w1d_nan_cand", alSym("hd")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("hc"), 2},
								[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 1}, []any{alSym("break")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("hc"), 1},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("s_len"), alSym("s_cap")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("other_b"),
													alSym("i64"),
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("v_cap"), 64},
														0,
														[]any{alSym("shl"), alSym("v_cap"), 3},
													},
												},
											},
											[]any{
												alSym("let-mv"),
												[]any{[]any{alSym("ns"), alSym("i64")}, []any{alSym("err"), alSym("i64")}},
												[]any{
													alSym("call"),
													"rt_w1d_has_nan_s_grow",
													alSym("tc"),
													alSym("s_ptr"),
													alSym("s_cap"),
													alSym("s_len"),
													alSym("other_b"),
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("err"), 0},
													[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), alSym("err")}, []any{alSym("break")}},
												},
												[]any{alSym("set!"), alSym("s_ptr"), alSym("ns")},
												[]any{
													alSym("set!"),
													alSym("s_cap"),
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("s_cap"), 64},
														512,
														[]any{alSym("shl"), alSym("s_cap"), 1},
													},
												},
											},
										},
									},
									[]any{
										alSym("storex"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("s_ptr")},
										alSym("s_len"),
										8,
										0,
										alSym("hd"),
									},
									[]any{alSym("set!"), alSym("s_len"), []any{alSym("+"), alSym("s_len"), 1}},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tt"), alSym("i64"), []any{alSym("and"), alSym("tl"), 7}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tt"), 1},
							[]any{alSym("progn"), []any{alSym("set!"), alSym("cur"), alSym("tl")}, []any{alSym("continue")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tt"), 5},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("tc_c"), alSym("i64"), []any{alSym("call"), "rt_w1d_nan_cand", alSym("tl")}}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tc_c"), 2},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 1}, []any{alSym("break")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tc_c"), 1},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("cur"), alSym("tl")}, []any{alSym("continue")}},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("cur"), 0},
					[]any{alSym("continue")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tg"), 5},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 5}}},
						[]any{alSym("hdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}},
						[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), 216},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("fv"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("op"), 8}}},
							[]any{
								alSym("if"),
								[]any{alSym("not"), []any{alSym("f-ord"), alSym("fv"), alSym("fv")}},
								[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 1}, []any{alSym("break")}},
							},
							[]any{alSym("set!"), alSym("cur"), 0},
							[]any{alSym("continue")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), 56},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("is_sb"), 0},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("call"),
											"rt_w1d_sb_try_charge",
											alSym("tc"),
											[]any{alSym("+"), []any{alSym("shr"), alSym("n"), 3}, 1},
										},
										0,
									},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 2}, []any{alSym("break")}},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("k"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("n")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("fv"),
												alSym("f64"),
												[]any{alSym("loadx"), alSym("f64"), alSym("op"), alSym("k"), 8, 16},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("not"), []any{alSym("f-ord"), alSym("fv"), alSym("fv")}},
											[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 1}, []any{alSym("break")}},
										},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
							},
							[]any{alSym("if"), []any{alSym("!="), alSym("res"), 0}, []any{alSym("break")}},
							[]any{alSym("set!"), alSym("cur"), 0},
							[]any{alSym("continue")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), 88},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("is_sb"), 0},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("call"),
											"rt_w1d_sb_try_charge",
											alSym("tc"),
											[]any{alSym("+"), []any{alSym("shr"), alSym("n"), 3}, 1},
										},
										0,
									},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 2}, []any{alSym("break")}},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("k"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("n")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("fv"),
												alSym("f64"),
												[]any{alSym("f32->f64"), []any{alSym("loadx"), alSym("f32"), alSym("op"), alSym("k"), 4, 16}},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("not"), []any{alSym("f-ord"), alSym("fv"), alSym("fv")}},
											[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 1}, []any{alSym("break")}},
										},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
							},
							[]any{alSym("if"), []any{alSym("!="), alSym("res"), 0}, []any{alSym("break")}},
							[]any{alSym("set!"), alSym("cur"), 0},
							[]any{alSym("continue")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), 120},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 16}, 3},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("is_sb"), 0},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("call"),
											"rt_w1d_sb_try_charge",
											alSym("tc"),
											[]any{alSym("+"), []any{alSym("shr"), alSym("n"), 3}, 1},
										},
										0,
									},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 2}, []any{alSym("break")}},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("s0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}},
									[]any{alSym("sc"), alSym("i64"), []any{alSym("call"), "rt_w1d_nan_cand", alSym("s0")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sc"), 2},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 1}, []any{alSym("break")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sc"), 1},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("s_len"), alSym("s_cap")},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("other_b"),
														alSym("i64"),
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("v_cap"), 64},
															0,
															[]any{alSym("shl"), alSym("v_cap"), 3},
														},
													},
												},
												[]any{
													alSym("let-mv"),
													[]any{[]any{alSym("ns"), alSym("i64")}, []any{alSym("err"), alSym("i64")}},
													[]any{
														alSym("call"),
														"rt_w1d_has_nan_s_grow",
														alSym("tc"),
														alSym("s_ptr"),
														alSym("s_cap"),
														alSym("s_len"),
														alSym("other_b"),
													},
													[]any{
														alSym("if"),
														[]any{alSym("!="), alSym("err"), 0},
														[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), alSym("err")}, []any{alSym("break")}},
													},
													[]any{alSym("set!"), alSym("s_ptr"), alSym("ns")},
													[]any{
														alSym("set!"),
														alSym("s_cap"),
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("s_cap"), 64},
															512,
															[]any{alSym("shl"), alSym("s_cap"), 1},
														},
													},
												},
											},
										},
										[]any{
											alSym("storex"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("s_ptr")},
											alSym("s_len"),
											8,
											0,
											alSym("s0"),
										},
										[]any{alSym("set!"), alSym("s_len"), []any{alSym("+"), alSym("s_len"), 1}},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("k"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("n")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("fv"),
												alSym("f64"),
												[]any{alSym("loadx"), alSym("f64"), alSym("op"), alSym("k"), 8, 16},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("not"), []any{alSym("f-ord"), alSym("fv"), alSym("fv")}},
											[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 1}, []any{alSym("break")}},
										},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
							},
							[]any{alSym("if"), []any{alSym("!="), alSym("res"), 0}, []any{alSym("break")}},
							[]any{alSym("set!"), alSym("cur"), 0},
							[]any{alSym("continue")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), 168},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("cnt"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}}},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("cnt"), 0},
								[]any{alSym("progn"), []any{alSym("set!"), alSym("cur"), 0}, []any{alSym("continue")}},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("rh"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 16}}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("rh"), 7},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("cur"), 0}, []any{alSym("continue")}},
								},
								[]any{alSym("set!"), alSym("cur"), alSym("rh")},
								[]any{alSym("continue")},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 104}, []any{alSym("=="), alSym("sub"), 232}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("sub"), 104},
										[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
										[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 16}, 3},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("is_sb"), 0},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_w1d_sb_try_charge", alSym("tc"), []any{alSym("+"), alSym("n"), 1}},
										0,
									},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 2}, []any{alSym("break")}},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("k"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("n")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("el"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i64"), alSym("op"), alSym("k"), 8, 16},
											},
											[]any{alSym("et"), alSym("i64"), []any{alSym("and"), alSym("el"), 7}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("or"), []any{alSym("=="), alSym("et"), 1}, []any{alSym("=="), alSym("et"), 5}},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("ec"),
														alSym("i64"),
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("et"), 1},
															1,
															[]any{alSym("call"), "rt_w1d_nan_cand", alSym("el")},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("ec"), 2},
													[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), 1}, []any{alSym("break")}},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("ec"), 1},
													[]any{
														alSym("progn"),
														[]any{
															alSym("if"),
															[]any{alSym(">="), alSym("s_len"), alSym("s_cap")},
															[]any{
																alSym("let"),
																[]any{
																	[]any{
																		alSym("other_b"),
																		alSym("i64"),
																		[]any{
																			alSym("if"),
																			[]any{alSym("=="), alSym("v_cap"), 64},
																			0,
																			[]any{alSym("shl"), alSym("v_cap"), 3},
																		},
																	},
																},
																[]any{
																	alSym("let-mv"),
																	[]any{[]any{alSym("ns"), alSym("i64")}, []any{alSym("err"), alSym("i64")}},
																	[]any{
																		alSym("call"),
																		"rt_w1d_has_nan_s_grow",
																		alSym("tc"),
																		alSym("s_ptr"),
																		alSym("s_cap"),
																		alSym("s_len"),
																		alSym("other_b"),
																	},
																	[]any{
																		alSym("if"),
																		[]any{alSym("!="), alSym("err"), 0},
																		[]any{alSym("progn"), []any{alSym("set!"), alSym("res"), alSym("err")}, []any{alSym("break")}},
																	},
																	[]any{alSym("set!"), alSym("s_ptr"), alSym("ns")},
																	[]any{
																		alSym("set!"),
																		alSym("s_cap"),
																		[]any{
																			alSym("if"),
																			[]any{alSym("=="), alSym("s_cap"), 64},
																			512,
																			[]any{alSym("shl"), alSym("s_cap"), 1},
																		},
																	},
																},
															},
														},
														[]any{
															alSym("storex"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), alSym("s_ptr")},
															alSym("s_len"),
															8,
															0,
															alSym("el"),
														},
														[]any{alSym("set!"), alSym("s_len"), []any{alSym("+"), alSym("s_len"), 1}},
													},
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
							},
							[]any{alSym("if"), []any{alSym("!="), alSym("res"), 0}, []any{alSym("break")}},
							[]any{alSym("set!"), alSym("cur"), 0},
							[]any{alSym("continue")},
						},
					},
				},
			},
			[]any{alSym("set!"), alSym("cur"), 0},
		},
	}
}

// Rebuilds the oversized `rt_w1d_has_nan` routine form from inline quoted heads and same-shard
// pieces so no helper exceeds the function size cap; the result is `equal` to the original.
// local
func xaAirRtW1dHasNanForm() any {
	return xaAirRtW1dConcat(
		[]any{
			[]any{
				alSym("routine"),
				"rt_w1d_has_nan",
				[]any{[]any{alSym("root_w"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
			},
			[]any{
				xaAirRtW1dConcat(
					[]any{
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
								[]any{
									alSym("slim"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 504}},
										0,
									},
								},
								[]any{
									alSym("is_sb"),
									alSym("i64"),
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
										1,
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("slim"), 0},
									[]any{alSym("u<="), []any{alSym("fp-get")}, alSym("slim")},
								},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_sb_stack_err"}, []any{alSym("ret"), 0}},
							},
						},
						[]any{
							xaAirRtW1dConcat(
								[]any{
									xaAirRtW1dHasNanPiece1(),
									[]any{xaAirRtW1dConcat([]any{xaAirRtW1dHasNanPiece2(), xaAirRtW1dHasNanPiece3()})},
									[]any{
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("v_cap"), 64},
											[]any{
												alSym("sys-void"),
												alSym("munmap"),
												alSym("v_ptr"),
												[]any{alSym("shl"), alSym("v_cap"), 3},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("s_cap"), 64},
											[]any{
												alSym("sys-void"),
												alSym("munmap"),
												alSym("s_ptr"),
												[]any{alSym("shl"), alSym("s_cap"), 3},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("res"), 2},
											[]any{alSym("progn"), []any{alSym("call-void"), "rt_sandbox_fuel_err"}, []any{alSym("ret"), 0}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("res"), 3},
											[]any{alSym("progn"), []any{alSym("call-void"), "rt_sandbox_mem_err"}, []any{alSym("ret"), 0}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("res"), 4},
											[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), 0}},
										},
										[]any{alSym("ret"), alSym("res")},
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

// Piece 1 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
// nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
// local
func xaAirRtW1dEqRecPiece1() any {
	return []any{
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
				alSym("and"),
				[]any{alSym("=="), alSym("ta"), 1},
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("rem"), 2},
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("slim"), 0},
						[]any{alSym("u<="), []any{alSym("fp-get")}, alSym("slim")},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("rem"), 1}, 0},
				[]any{alSym("ret"), 2},
				[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_depth"}, []any{alSym("ret"), 0}},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ta"), 1},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("pa_i"), alSym("i64"), []any{alSym("-"), alSym("wa"), 1}},
					[]any{alSym("pb_i"), alSym("i64"), []any{alSym("-"), alSym("wb"), 1}},
					[]any{
						alSym("ha"),
						alSym("val"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
					},
					[]any{
						alSym("hb"),
						alSym("val"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
					},
					[]any{alSym("haw"), alSym("i64"), []any{alSym("val->i64"), alSym("ha")}},
					[]any{alSym("hbw"), alSym("i64"), []any{alSym("val->i64"), alSym("hb")}},
					[]any{alSym("ht"), alSym("i64"), []any{alSym("and"), alSym("haw"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("haw"), alSym("hbw")},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("ht"), 1}, []any{alSym("=="), alSym("ht"), 5}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("r"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
										[]any{alSym("call"), "rt_w1d_eq_self_fast", alSym("haw")},
										[]any{alSym("call"), "rt_w1d_eq_rec", alSym("ha"), alSym("hb"), alSym("nrem"), alSym("slim")},
									},
								},
							},
							[]any{alSym("if"), []any{alSym("!="), alSym("r"), 1}, []any{alSym("ret"), alSym("r")}},
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), alSym("ht"), []any{alSym("and"), alSym("hbw"), 7}},
								[]any{alSym("=="), alSym("ht"), 0},
								[]any{alSym("=="), alSym("ht"), 3},
								[]any{alSym("=="), alSym("ht"), 4},
								[]any{alSym("=="), alSym("ht"), 7},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("ht"), 2},
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("la"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("haw")}, 6},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										alSym("la"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hbw")}, 6},
									},
									[]any{alSym("ret"), 0},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("call"),
											"rt_w1d_eq_bytes_raw",
											[]any{alSym("+"), alSym("haw"), 14},
											alSym("la"),
											[]any{alSym("+"), alSym("hbw"), 14},
											alSym("la"),
										},
										0,
									},
									[]any{alSym("ret"), 0},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("r"),
										alSym("i64"),
										[]any{alSym("call"), "rt_w1d_eq_rec", alSym("ha"), alSym("hb"), alSym("nrem"), alSym("slim")},
									},
								},
								[]any{alSym("if"), []any{alSym("!="), alSym("r"), 1}, []any{alSym("ret"), alSym("r")}},
							},
						},
					},
				},
				[]any{
					alSym("set!"),
					alSym("ca"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ca")}, 1}},
						16,
					},
				},
				[]any{
					alSym("set!"),
					alSym("cb"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cb")}, 1}},
						16,
					},
				},
				[]any{alSym("set!"), alSym("wa"), []any{alSym("val->i64"), alSym("ca")}},
				[]any{alSym("set!"), alSym("wb"), []any{alSym("val->i64"), alSym("cb")}},
				[]any{alSym("set!"), alSym("ta"), []any{alSym("and"), alSym("wa"), 7}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wa"), alSym("wb")},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("ta"), 1}, []any{alSym("!="), alSym("ta"), 5}},
							[]any{alSym("ret"), 1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("tailcall"), "rt_w1d_eq_self_fast", alSym("wa")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("sk"), alSym("i64"), []any{alSym("call"), "rt_w1d_eq_self_kind", alSym("wa")}}},
							[]any{alSym("if"), []any{alSym("=="), alSym("sk"), 0}, []any{alSym("ret"), 1}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sk"), 2},
								[]any{
									alSym("ret"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("call"), "rt_w1d_has_nan", alSym("wa")}, 0},
										1,
										0,
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("ta"), []any{alSym("and"), alSym("wb"), 7}},
						[]any{alSym("=="), alSym("ta"), 0},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("continue")},
			},
		},
	}
}

// Piece 2 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
// nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
// local
func xaAirRtW1dEqRecPiece2() any {
	return []any{
		alSym("let*"),
		[]any{
			[]any{alSym("pa_i"), alSym("i64"), []any{alSym("-"), alSym("wa"), 5}},
			[]any{alSym("pb_i"), alSym("i64"), []any{alSym("-"), alSym("wb"), 5}},
			[]any{
				alSym("hdra"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 0},
			},
			[]any{
				alSym("hdrb"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 0},
			},
			[]any{alSym("suba"), alSym("i64"), []any{alSym("and"), alSym("hdra"), 248}},
			[]any{alSym("subb"), alSym("i64"), []any{alSym("and"), alSym("hdrb"), 248}},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("suba"), alSym("subb")},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("suba"), 152},
						[]any{alSym("=="), alSym("subb"), 104},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_eq_cross_struct",
						alSym("ca"),
						alSym("cb"),
						1,
						alSym("nrem"),
						alSym("slim"),
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("suba"), 104},
						[]any{alSym("=="), alSym("subb"), 152},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_eq_cross_struct",
						alSym("cb"),
						alSym("ca"),
						1,
						alSym("nrem"),
						alSym("slim"),
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("suba"), 120},
						[]any{alSym("=="), alSym("subb"), 104},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_eq_cross_struct",
						alSym("ca"),
						alSym("cb"),
						0,
						alSym("nrem"),
						alSym("slim"),
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("suba"), 104},
						[]any{alSym("=="), alSym("subb"), 120},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_eq_cross_struct",
						alSym("cb"),
						alSym("ca"),
						0,
						alSym("nrem"),
						alSym("slim"),
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("suba"), 72},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
					},
					1,
					0,
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("suba"), 216},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{
						alSym("f=="),
						[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
						[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
					},
					1,
					0,
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("suba"), 200},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("la"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 24},
					},
					[]any{
						alSym("lb"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 24},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("la"), alSym("lb")}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("bsa"),
							alSym("val"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
						},
						[]any{
							alSym("bsb"),
							alSym("val"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
						},
						[]any{
							alSym("oa"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bsa")}, 2}, 16},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 16},
							},
						},
						[]any{
							alSym("ob"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bsb")}, 2}, 16},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 16},
							},
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_eq_bytes", alSym("oa"), alSym("ob"), alSym("la")},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("suba"), 168},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ca_cnt"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
					},
					[]any{
						alSym("cb_cnt"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("ca_cnt"), alSym("cb_cnt")}, []any{alSym("ret"), 0}},
				[]any{alSym("if"), []any{alSym("=="), alSym("ca_cnt"), 0}, []any{alSym("ret"), 1}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("rem"), 2},
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("slim"), 0},
							[]any{alSym("u<="), []any{alSym("fp-get")}, alSym("slim")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("rem"), 1}, 0},
						[]any{alSym("ret"), 2},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_depth"}, []any{alSym("ret"), 0}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("tailcall"),
						"rt_w1d_hnode_eq_sb",
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("pa_i")}, 16},
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("pb_i")}, 16},
						alSym("nrem"),
						alSym("slim"),
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_hnode_eq",
					[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("pa_i")}, 16},
					[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("pb_i")}, 16},
					alSym("nrem"),
					alSym("slim"),
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("suba"), 104},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("la"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
					},
					[]any{
						alSym("lb"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("la"), alSym("lb")}, []any{alSym("ret"), 0}},
				[]any{alSym("if"), []any{alSym("=="), alSym("la"), 0}, []any{alSym("ret"), 1}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("rem"), 2},
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("slim"), 0},
							[]any{alSym("u<="), []any{alSym("fp-get")}, alSym("slim")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("rem"), 1}, 0},
						[]any{alSym("ret"), 2},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_depth"}, []any{alSym("ret"), 0}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("la"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("k"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("la")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("ea"),
									alSym("val"),
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ca")}, 5}},
										alSym("k"),
										8,
										16,
									},
								},
								[]any{
									alSym("eb"),
									alSym("val"),
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cb")}, 5}},
										alSym("k"),
										8,
										16,
									},
								},
								[]any{alSym("eaw"), alSym("i64"), []any{alSym("val->i64"), alSym("ea")}},
								[]any{alSym("ebw"), alSym("i64"), []any{alSym("val->i64"), alSym("eb")}},
								[]any{alSym("et"), alSym("i64"), []any{alSym("and"), alSym("eaw"), 7}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("eaw"), alSym("ebw")},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("et"), 1}, []any{alSym("=="), alSym("et"), 5}},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("r"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
													[]any{alSym("call"), "rt_w1d_eq_self_fast", alSym("eaw")},
													[]any{alSym("call"), "rt_w1d_eq_rec", alSym("ea"), alSym("eb"), alSym("nrem"), alSym("slim")},
												},
											},
										},
										[]any{alSym("if"), []any{alSym("!="), alSym("r"), 1}, []any{alSym("ret"), alSym("r")}},
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("!="), alSym("et"), []any{alSym("and"), alSym("ebw"), 7}},
											[]any{alSym("=="), alSym("et"), 0},
											[]any{alSym("=="), alSym("et"), 3},
											[]any{alSym("=="), alSym("et"), 4},
											[]any{alSym("=="), alSym("et"), 7},
										},
										[]any{alSym("ret"), 0},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("=="), alSym("et"), 2},
											[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("la"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("eaw")}, 6},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													alSym("la"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ebw")}, 6},
												},
												[]any{alSym("ret"), 0},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("=="),
													[]any{
														alSym("call"),
														"rt_w1d_eq_bytes_raw",
														[]any{alSym("+"), alSym("eaw"), 14},
														alSym("la"),
														[]any{alSym("+"), alSym("ebw"), 14},
														alSym("la"),
													},
													0,
												},
												[]any{alSym("ret"), 0},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("r"),
													alSym("i64"),
													[]any{alSym("call"), "rt_w1d_eq_rec", alSym("ea"), alSym("eb"), alSym("nrem"), alSym("slim")},
												},
											},
											[]any{alSym("if"), []any{alSym("!="), alSym("r"), 1}, []any{alSym("ret"), alSym("r")}},
										},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("suba"), 136},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("la"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
					},
					[]any{
						alSym("lb"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("la"), alSym("lb")}, []any{alSym("ret"), 0}},
				[]any{
					alSym("tailcall"),
					"rt_w1d_eq_bytes",
					[]any{alSym("+"), alSym("pa_i"), 16},
					[]any{alSym("+"), alSym("pb_i"), 16},
					[]any{alSym("shl"), alSym("la"), 3},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("suba"), 56},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("la"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
					},
					[]any{
						alSym("lb"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("la"), alSym("lb")}, []any{alSym("ret"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("la"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("k"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("la")},
						[]any{
							alSym("if"),
							[]any{
								alSym("not"),
								[]any{
									alSym("f=="),
									[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pa_i")}, alSym("k"), 8, 16},
									[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pb_i")}, alSym("k"), 8, 16},
								},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("suba"), 88},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("la"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
					},
					[]any{
						alSym("lb"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("la"), alSym("lb")}, []any{alSym("ret"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("la"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("k"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("la")},
						[]any{
							alSym("if"),
							[]any{
								alSym("not"),
								[]any{
									alSym("f=="),
									[]any{
										alSym("f32->f64"),
										[]any{alSym("loadx"), alSym("f32"), []any{alSym("i64->ptr"), alSym("pa_i")}, alSym("k"), 4, 16},
									},
									[]any{
										alSym("f32->f64"),
										[]any{alSym("loadx"), alSym("f32"), []any{alSym("i64->ptr"), alSym("pb_i")}, alSym("k"), 4, 16},
									},
								},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("suba"), 184},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("la"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
					},
					[]any{
						alSym("lb"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("la"), alSym("lb")}, []any{alSym("ret"), 0}},
				[]any{
					alSym("tailcall"),
					"rt_w1d_eq_bytes",
					[]any{alSym("+"), []any{alSym("-"), alSym("wa"), 5}, 16},
					[]any{alSym("+"), []any{alSym("-"), alSym("wb"), 5}, 16},
					[]any{alSym("*"), alSym("la"), 4},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("suba"), 248},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("la"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
					},
					[]any{
						alSym("lb"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("la"), alSym("lb")}, []any{alSym("ret"), 0}},
				[]any{
					alSym("tailcall"),
					"rt_w1d_eq_bytes",
					[]any{alSym("+"), []any{alSym("-"), alSym("wa"), 5}, 16},
					[]any{alSym("+"), []any{alSym("-"), alSym("wb"), 5}, 16},
					alSym("la"),
				},
			},
		},
	}
}

// Piece 3 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
// nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
// local
func xaAirRtW1dEqRecPiece3() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("=="), alSym("suba"), 120},
				[]any{alSym("=="), alSym("suba"), 152},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("if"), []any{alSym("!="), alSym("hdra"), alSym("hdrb")}, []any{alSym("ret"), 0}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("wa"), alSym("wb")},
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("rem"), 2},
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("slim"), 0},
								[]any{alSym("u<="), []any{alSym("fp-get")}, alSym("slim")},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("rem"), 1}, 0},
						[]any{alSym("ret"), 2},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_depth"}, []any{alSym("ret"), 0}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdra"), 8}, 16}, 3},
						},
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
								alSym("s0a"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ca")}, 5}},
									8,
								},
							},
							[]any{
								alSym("s0b"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cb")}, 5}},
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("val->i64"), alSym("s0a")},
								[]any{alSym("val->i64"), alSym("s0b")},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("r"),
										alSym("i64"),
										[]any{alSym("call"), "rt_w1d_eq_rec", alSym("s0a"), alSym("s0b"), alSym("nrem"), alSym("slim")},
									},
								},
								[]any{alSym("if"), []any{alSym("!="), alSym("r"), 1}, []any{alSym("ret"), alSym("r")}},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("k"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("n")},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("pa_c"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ca")}, 5}},
									[]any{alSym("pb_c"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cb")}, 5}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("suba"), 120},
									[]any{
										alSym("if"),
										[]any{
											alSym("not"),
											[]any{
												alSym("f=="),
												[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pa_c")}, alSym("k"), 8, 16},
												[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pb_c")}, alSym("k"), 8, 16},
											},
										},
										[]any{alSym("ret"), 0},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_c")}, alSym("k"), 8, 16},
											[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_c")}, alSym("k"), 8, 16},
										},
										[]any{alSym("ret"), 0},
									},
								},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), 1},
					},
				},
			},
		},
	}
}

// Piece 4 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
// nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
// local
func xaAirRtW1dEqRecPiece4() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ta"), 2},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("oa"), alSym("i64"), []any{alSym("-"), alSym("wa"), 2}},
					[]any{alSym("ob"), alSym("i64"), []any{alSym("-"), alSym("wb"), 2}},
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
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("la"), alSym("lb")}, []any{alSym("ret"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("tailcall"),
						"rt_w1d_eq_bytes",
						[]any{alSym("+"), alSym("oa"), 16},
						[]any{alSym("+"), alSym("ob"), 16},
						alSym("la"),
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_eq_bytes_raw",
						[]any{alSym("+"), alSym("oa"), 16},
						alSym("la"),
						[]any{alSym("+"), alSym("ob"), 16},
						alSym("lb"),
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("ta"), 6},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("pa_i"), alSym("i64"), []any{alSym("-"), alSym("wa"), 6}},
					[]any{alSym("pb_i"), alSym("i64"), []any{alSym("-"), alSym("wb"), 6}},
					[]any{
						alSym("sa"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 8},
					},
					[]any{
						alSym("sb"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 8},
					},
					[]any{
						alSym("na"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa_i")}, 16},
					},
					[]any{
						alSym("nb"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pb_i")}, 16},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("sa"), alSym("sb")},
						[]any{alSym("!="), alSym("na"), alSym("nb")},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("na"), 8},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("shr"), alSym("na"), 3}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("k"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("na")},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pa_i")}, alSym("k"), 4, 24},
								},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pb_i")}, alSym("k"), 4, 24},
								},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
		[]any{alSym("ret"), 0},
	}
}

// Rebuilds the oversized `rt_w1d_eq_rec` routine form from inline quoted heads and same-shard
// pieces so no helper exceeds the function size cap; the result is `equal` to the original.
// local
func xaAirRtW1dEqRecForm() any {
	return xaAirRtW1dConcat(
		[]any{
			[]any{
				alSym("routine"),
				"rt_w1d_eq_rec",
				[]any{
					[]any{alSym("a"), alSym("val")},
					[]any{alSym("b"), alSym("val")},
					[]any{alSym("rem"), alSym("i64")},
					[]any{alSym("slim"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
			},
			[]any{
				xaAirRtW1dConcat(
					[]any{
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("wa0"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
								[]any{alSym("wb0"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
								[]any{alSym("ta0"), alSym("i64"), []any{alSym("and"), alSym("wa0"), 7}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("wa0"), alSym("wb0")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym("!="), alSym("ta0"), 1}, []any{alSym("!="), alSym("ta0"), 5}},
										[]any{alSym("ret"), 1},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
										[]any{alSym("tailcall"), "rt_w1d_eq_self_fast", alSym("wa0")},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("sk"), alSym("i64"), []any{alSym("call"), "rt_w1d_eq_self_kind", alSym("wa0")}}},
										[]any{alSym("if"), []any{alSym("=="), alSym("sk"), 0}, []any{alSym("ret"), 1}},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("sk"), 2},
											[]any{
												alSym("ret"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("call"), "rt_w1d_has_nan", alSym("wa0")}, 0},
													1,
													0,
												},
											},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("ta0"), []any{alSym("and"), alSym("wb0"), 7}},
									[]any{alSym("=="), alSym("ta0"), 0},
								},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{
							xaAirRtW1dConcat(
								[]any{
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("ca"), alSym("val"), alSym("a")},
											[]any{alSym("cb"), alSym("val"), alSym("b")},
											[]any{alSym("wa"), alSym("i64"), alSym("wa0")},
											[]any{alSym("wb"), alSym("i64"), alSym("wb0")},
											[]any{alSym("ta"), alSym("i64"), alSym("ta0")},
											[]any{alSym("nrem"), alSym("i64"), []any{alSym("-"), alSym("rem"), 2}},
										},
									},
									[]any{
										xaAirRtW1dConcat(
											[]any{
												xaAirRtW1dEqRecPiece1(),
												[]any{
													xaAirRtW1dConcat(
														[]any{
															[]any{alSym("if"), []any{alSym("=="), alSym("ta"), 5}},
															[]any{xaAirRtW1dConcat([]any{xaAirRtW1dEqRecPiece2(), xaAirRtW1dEqRecPiece3()})},
														},
													),
												},
												xaAirRtW1dEqRecPiece4(),
											},
										),
									},
									[]any{[]any{alSym("ret"), 0}},
								},
							),
						},
					},
				),
			},
		},
	)
}

// Part 4 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_w1d_equal_slow` .. `rt_b_put` (6 routines), verbatim in template order.
// local
func xaAirRtW1dPolyPart04() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_equal_slow",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("s0"), alSym("i64"), []any{alSym("tc-load"), alSym("stack-limit")}},
					[]any{alSym("slim"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("s0"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("act"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122888}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("act"), 0},
							[]any{alSym("set!"), alSym("slim"), alSym("s0")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sb"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 40},
									},
								},
								[]any{
									alSym("set!"),
									alSym("slim"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("sb"), 0},
										[]any{alSym("+"), alSym("sb"), 20480},
										alSym("s0"),
									},
								},
							},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_eq_rec", alSym("a"), alSym("b"), 1024, alSym("slim")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_equal_bool",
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
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wa"), alSym("wb")},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("ta"), 1}, []any{alSym("!="), alSym("ta"), 5}},
							[]any{alSym("ret"), 1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("tailcall"), "rt_w1d_eq_self_fast", alSym("wa")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ta"), 5},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sub"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, -5},
											248,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("sub"), 216},
										[]any{alSym("!="), alSym("sub"), 104},
										[]any{alSym("!="), alSym("sub"), 168},
										[]any{alSym("!="), alSym("sub"), 56},
										[]any{alSym("!="), alSym("sub"), 88},
										[]any{alSym("!="), alSym("sub"), 120},
									},
									[]any{alSym("ret"), 1},
								},
							},
						},
						[]any{alSym("tailcall"), "rt_w1d_equal_slow", alSym("a"), alSym("b")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("ta"), []any{alSym("and"), alSym("wb"), 7}},
						[]any{alSym("=="), alSym("ta"), 0},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ta"), 2},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("la"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 6},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									alSym("la"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 6},
								},
								[]any{alSym("ret"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<="), alSym("la"), 16},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("la"), 8},
										[]any{
											alSym("ret"),
											[]any{
												alSym("if"),
												[]any{
													alSym("=="),
													[]any{
														alSym("or"),
														[]any{
															alSym("xor"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 14},
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 14},
														},
														[]any{
															alSym("xor"),
															[]any{
																alSym("load"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), alSym("la")}},
																6,
															},
															[]any{
																alSym("load"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), alSym("la")}},
																6,
															},
														},
													},
													0,
												},
												1,
												0,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("la"), 4},
										[]any{
											alSym("ret"),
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
																[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("wa")}, 14},
															},
															[]any{
																alSym("zext"),
																alSym("i64"),
																[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("wb")}, 14},
															},
														},
														[]any{
															alSym("xor"),
															[]any{
																alSym("zext"),
																alSym("i64"),
																[]any{
																	alSym("load"),
																	alSym("i32"),
																	[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), alSym("la")}},
																	10,
																},
															},
															[]any{
																alSym("zext"),
																alSym("i64"),
																[]any{
																	alSym("load"),
																	alSym("i32"),
																	[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), alSym("la")}},
																	10,
																},
															},
														},
													},
													0,
												},
												1,
												0,
											},
										},
									},
									[]any{alSym("if"), []any{alSym("=="), alSym("la"), 0}, []any{alSym("ret"), 1}},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("wa")}, 14},
											},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("wb")}, 14},
											},
										},
										[]any{alSym("ret"), 0},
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
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), alSym("la")}},
													13,
												},
											},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), alSym("la")}},
													13,
												},
											},
										},
										[]any{alSym("ret"), 0},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("=="), alSym("la"), 3},
											[]any{
												alSym("!="),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("wa")}, 15},
												},
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("wb")}, 15},
												},
											},
										},
										[]any{alSym("ret"), 0},
									},
									[]any{alSym("ret"), 1},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_eq_bytes_raw",
								[]any{alSym("+"), alSym("wa"), 14},
								alSym("la"),
								[]any{alSym("+"), alSym("wb"), 14},
								alSym("la"),
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("ta"), 3},
						[]any{alSym("=="), alSym("ta"), 4},
						[]any{alSym("=="), alSym("ta"), 7},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("tailcall"), "rt_w1d_equal_slow", alSym("a"), alSym("b")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_len",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("w"), 7},
					[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 2},
					[]any{alSym("tailcall"), "rt_b_string_length", alSym("v")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 1},
					[]any{alSym("tailcall"), "rt_b_length", alSym("v")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 5},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("vp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}},
							[]any{alSym("hdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("vp"), 0}},
							[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("sub"), 104},
								[]any{alSym("=="), alSym("sub"), 168},
								[]any{alSym("=="), alSym("sub"), 136},
								[]any{alSym("=="), alSym("sub"), 56},
								[]any{alSym("=="), alSym("sub"), 88},
								[]any{alSym("=="), alSym("sub"), 184},
								[]any{alSym("=="), alSym("sub"), 248},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("fix-word"),
									[]any{alSym("shl"), []any{alSym("load"), alSym("i64"), alSym("vp"), 8}, 3},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 200},
							[]any{
								alSym("ret"),
								[]any{
									alSym("fix-word"),
									[]any{alSym("shl"), []any{alSym("load"), alSym("i64"), alSym("vp"), 24}, 3},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 120}, []any{alSym("=="), alSym("sub"), 152}},
							[]any{
								alSym("ret"),
								[]any{alSym("fix-word"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 8}},
							},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_len_type_val", alSym("v")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_raws_at",
			[]any{
				[]any{alSym("col"), alSym("val")},
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("is_i64"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("hdr"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("col")}, 5}},
							0,
						},
					},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 8}, 3},
					},
					[]any{
						alSym("i"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_idx_bounds", alSym("idx"), alSym("n")},
					},
					[]any{alSym("oc"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("col")}, 5}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("i"), 0},
					[]any{
						alSym("ret"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("oc")}, 8},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("is_i64"), 0},
					[]any{
						alSym("tailcall"),
						"rt_w1d_i64_to_val",
						[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oc")}, alSym("i"), 8, 8},
					},
					[]any{
						alSym("tailcall"),
						"rt_f64_box",
						[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("oc")}, alSym("i"), 8, 8},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_at",
			[]any{[]any{alSym("col"), alSym("val")}, []any{alSym("idx"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("col")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 2},
					[]any{alSym("tailcall"), "rt_b_char_code_at", alSym("col"), alSym("idx")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 1}, []any{alSym("=="), alSym("w"), 7}},
					[]any{alSym("tailcall"), "rt_b_nth", alSym("idx"), alSym("col")},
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
							[]any{alSym("=="), alSym("sub"), 104},
							[]any{alSym("tailcall"), "rt_b_vec_ref", alSym("col"), alSym("idx")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 120},
							[]any{alSym("tailcall"), "rt_w1d_raws_at", alSym("col"), alSym("idx"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 152},
							[]any{alSym("tailcall"), "rt_w1d_raws_at", alSym("col"), alSym("idx"), 1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 200},
							[]any{alSym("tailcall"), "rt_b_slice_ref", alSym("col"), alSym("idx")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 136},
							[]any{alSym("tailcall"), "rt_b_i64_vec_ref", alSym("col"), alSym("idx")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 56},
							[]any{alSym("tailcall"), "rt_b_f64_vec_ref", alSym("col"), alSym("idx")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 88},
							[]any{alSym("tailcall"), "rt_b_f32_vec_ref", alSym("col"), alSym("idx")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 184},
							[]any{alSym("tailcall"), "rt_b_i32_vec_ref", alSym("col"), alSym("idx")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 248},
							[]any{alSym("tailcall"), "rt_b_u8_vec_ref", alSym("col"), alSym("idx")},
						},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_err_expects_val",
					[]any{alSym("data"), "rt_d_ef_at"},
					alSym("w"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_put",
			[]any{
				[]any{alSym("col"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("col")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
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
							[]any{alSym("=="), alSym("sub"), 168},
							[]any{alSym("tailcall"), "rt_w1d_map_put_unchecked", alSym("col"), alSym("k"), alSym("v")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("sub"), 104},
								[]any{alSym("=="), alSym("sub"), 120},
								[]any{alSym("=="), alSym("sub"), 152},
							},
							[]any{alSym("tailcall"), "rt_b_vec_set", alSym("col"), alSym("k"), alSym("v")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 136},
							[]any{alSym("tailcall"), "rt_b_i64_vec_set", alSym("col"), alSym("k"), alSym("v")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 56},
							[]any{alSym("tailcall"), "rt_b_f64_vec_set", alSym("col"), alSym("k"), alSym("v")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 88},
							[]any{alSym("tailcall"), "rt_b_f32_vec_set", alSym("col"), alSym("k"), alSym("v")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 184},
							[]any{alSym("tailcall"), "rt_b_i32_vec_set", alSym("col"), alSym("k"), alSym("v")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 248},
							[]any{alSym("tailcall"), "rt_b_u8_vec_set", alSym("col"), alSym("k"), alSym("v")},
						},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_err_expects_val",
					[]any{alSym("data"), "rt_d_ef_put"},
					alSym("w"),
				},
			},
		},
	}
}

// Part 5 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_b_vec_ref` .. `rt_w1d_substring_clamp` (9 routines), verbatim in template order.
// local
func xaAirRtW1dPolyPart05() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_vec_ref",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("idx"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 5},
					[]any{
						alSym("tailcall"),
						"rt_w1d_err_expects_val",
						[]any{alSym("data"), "rt_d_ef_vref"},
						alSym("wv"),
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("sub"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, -5},
								248,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), 104},
						[]any{
							alSym("progn"),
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
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, 3},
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
									alSym("ret"),
									[]any{alSym("loadx"), alSym("val"), []any{alSym("i64->ptr"), alSym("wv")}, alSym("i"), 8, 11},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), 120},
						[]any{alSym("tailcall"), "rt_vec_ref_raw", alSym("v"), alSym("idx"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), 152},
						[]any{alSym("tailcall"), "rt_vec_ref_raw", alSym("v"), alSym("idx"), 1},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_err_expects_val",
						[]any{alSym("data"), "rt_d_ef_vref"},
						alSym("wv"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_vec_len",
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
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("hdr"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
						},
						[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), 104},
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
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 120}, []any{alSym("=="), alSym("sub"), 152}},
						[]any{
							alSym("ret"),
							[]any{alSym("fix-word"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 8}},
						},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_char_code_at",
			[]any{[]any{alSym("s"), alSym("val")}, []any{alSym("idx"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
					[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
						},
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
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("ws")},
										[]any{alSym("+"), 14, alSym("i")},
									},
								},
								3,
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_string_ref",
			[]any{[]any{alSym("s"), alSym("val")}, []any{alSym("idx"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
					[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
						},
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
						alSym("let"),
						[]any{
							[]any{
								alSym("b"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("ws")},
										[]any{alSym("+"), 14, alSym("i")},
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
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_str_copy_finish",
			[]any{
				[]any{alSym("cur"), alSym("i64")},
				[]any{alSym("src"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u>="), alSym("n"), 64},
				[]any{
					alSym("impl"),
					[]any{
						alSym("x86-64"),
						[]any{
							alSym("call-void"),
							"rt_w1f_u8_copy_avx",
							[]any{alSym("+"), alSym("cur"), 16},
							alSym("src"),
							alSym("n"),
						},
					},
					[]any{
						alSym("aarch64"),
						[]any{
							alSym("call-void"),
							"rt_w1f_u8_copy_avx",
							[]any{alSym("+"), alSym("cur"), 16},
							alSym("src"),
							alSym("n"),
						},
					},
					[]any{
						alSym("portable"),
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}},
							[]any{alSym("i64->ptr"), alSym("src")},
							alSym("n"),
						},
					},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}},
					[]any{alSym("i64->ptr"), alSym("src")},
					alSym("n"),
				},
			},
			[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_substring_slow",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("si"), alSym("i64")},
				[]any{alSym("sub_len"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc_any", alSym("sub_len")}},
					[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
					[]any{alSym("os"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), alSym("sub_len"), 64},
					[]any{
						alSym("impl"),
						[]any{
							alSym("x86-64"),
							[]any{
								alSym("call-void"),
								"rt_w1f_u8_copy_avx",
								[]any{alSym("+"), alSym("oo"), 16},
								[]any{alSym("+"), []any{alSym("+"), alSym("os"), 16}, alSym("si")},
								alSym("sub_len"),
							},
						},
						[]any{
							alSym("aarch64"),
							[]any{
								alSym("call-void"),
								"rt_w1f_u8_copy_avx",
								[]any{alSym("+"), alSym("oo"), 16},
								[]any{alSym("+"), []any{alSym("+"), alSym("os"), 16}, alSym("si")},
								alSym("sub_len"),
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("oo"), 16}},
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("os"), 16}, alSym("si")}},
								alSym("sub_len"),
							},
						},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("oo"), 16}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("os"), 16}, alSym("si")}},
						alSym("sub_len"),
					},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_substring_sb",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
				[]any{alSym("end"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
					},
					[]any{
						alSym("si"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("start")}, 3},
					},
					[]any{alSym("ei"), alSym("i64"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("end")}, 3}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("si"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("si"), []any{alSym("+"), alSym("si"), alSym("slen")}},
						[]any{alSym("if"), []any{alSym("<"), alSym("si"), 0}, []any{alSym("set!"), alSym("si"), 0}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("si"), alSym("slen")},
					[]any{alSym("set!"), alSym("si"), alSym("slen")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("ei"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("ei"), []any{alSym("+"), alSym("ei"), alSym("slen")}},
						[]any{alSym("if"), []any{alSym("<"), alSym("ei"), 0}, []any{alSym("set!"), alSym("ei"), 0}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("ei"), alSym("slen")},
					[]any{alSym("set!"), alSym("ei"), alSym("slen")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sub_len"), alSym("i64"), []any{alSym("-"), alSym("ei"), alSym("si")}}},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("sub_len"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
							[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
						},
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), 1, []any{alSym("shr"), alSym("sub_len"), 6}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub_len"), 1},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("b"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("s")}},
											[]any{alSym("+"), 14, alSym("si")},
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
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("si"), 0},
							[]any{alSym("=="), alSym("sub_len"), alSym("slen")},
						},
						[]any{alSym("ret"), alSym("s")},
					},
					[]any{alSym("tailcall"), "rt_w1d_substring_slow", alSym("s"), alSym("si"), alSym("sub_len")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_str_copy_med",
			[]any{
				[]any{alSym("cur"), alSym("i64")},
				[]any{alSym("src"), alSym("i64")},
				[]any{alSym("len"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}}},
					[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("src")}},
				},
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
				[]any{
					alSym("vstore"),
					[]any{alSym("vec"), alSym("i8"), 16},
					alSym("dp"),
					[]any{alSym("-"), alSym("len"), 32},
					[]any{
						alSym("vload"),
						[]any{alSym("vec"), alSym("i8"), 16},
						alSym("sp"),
						[]any{alSym("-"), alSym("len"), 32},
					},
				},
				[]any{
					alSym("vstore"),
					[]any{alSym("vec"), alSym("i8"), 16},
					alSym("dp"),
					[]any{alSym("-"), alSym("len"), 16},
					[]any{
						alSym("vload"),
						[]any{alSym("vec"), alSym("i8"), 16},
						alSym("sp"),
						[]any{alSym("-"), alSym("len"), 16},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_substring_clamp",
			[]any{
				[]any{alSym("ws"), alSym("i64")},
				[]any{alSym("si_in"), alSym("i64")},
				[]any{alSym("ei_in"), alSym("i64")},
				[]any{alSym("slen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("si"), alSym("i64"), alSym("si_in")},
					[]any{alSym("ei"), alSym("i64"), alSym("ei_in")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("si"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("si"), []any{alSym("+"), alSym("si"), alSym("slen")}},
						[]any{alSym("if"), []any{alSym("<"), alSym("si"), 0}, []any{alSym("set!"), alSym("si"), 0}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("si"), alSym("slen")},
					[]any{alSym("set!"), alSym("si"), alSym("slen")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("ei"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("ei"), []any{alSym("+"), alSym("ei"), alSym("slen")}},
						[]any{alSym("if"), []any{alSym("<"), alSym("ei"), 0}, []any{alSym("set!"), alSym("ei"), 0}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("ei"), alSym("slen")},
					[]any{alSym("set!"), alSym("ei"), alSym("slen")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sub_len"), alSym("i64"), []any{alSym("-"), alSym("ei"), alSym("si")}}},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("sub_len"), 0},
						[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub_len"), 1},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("b"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("ws")},
											[]any{alSym("+"), 14, alSym("si")},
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
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("si"), 0},
							[]any{alSym("=="), alSym("sub_len"), alSym("slen")},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), alSym("ws")}},
					},
					[]any{alSym("tailcall"), "rt_w1d_substring_alloc", alSym("ws"), alSym("si"), alSym("sub_len")},
				},
			},
		},
	}
}

// Part 6 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_w1d_substring_alloc` .. `rt_w1d_str_append2_copy_long` (5 routines), verbatim in template order.
// local
func xaAirRtW1dPolyPart06() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_substring_alloc",
			[]any{
				[]any{alSym("ws"), alSym("i64")},
				[]any{alSym("si"), alSym("i64")},
				[]any{alSym("sub_len"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("totb"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), alSym("sub_len"), 24}, -8},
					},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
					[]any{
						alSym("tailcall"),
						"rt_w1d_substring_slow",
						[]any{alSym("i64->val"), alSym("ws")},
						alSym("si"),
						alSym("sub_len"),
					},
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
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8, alSym("sub_len")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("+"), alSym("ws"), alSym("si")}}},
					[]any{
						alSym("if"),
						[]any{alSym("u<="), alSym("sub_len"), 16},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), alSym("sub_len"), 8},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("cur")},
									16,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 14},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), alSym("sub_len")}},
									8,
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), alSym("sub_len")}},
										6,
									},
								},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("sub_len"), 4},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("cur")},
										16,
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("w")}, 14},
									},
									[]any{
										alSym("store"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), alSym("sub_len")}},
										12,
										[]any{
											alSym("load"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), alSym("sub_len")}},
											10,
										},
									},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i16"),
										[]any{alSym("i64->ptr"), alSym("cur")},
										16,
										[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("w")}, 14},
									},
									[]any{
										alSym("store"),
										alSym("i16"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), alSym("sub_len")}},
										14,
										[]any{
											alSym("load"),
											alSym("i16"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), alSym("sub_len")}},
											12,
										},
									},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<="), alSym("sub_len"), 32},
						[]any{
							alSym("progn"),
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{alSym("i64->ptr"), alSym("cur")},
								16,
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("i64->ptr"), alSym("w")},
									14,
								},
							},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), alSym("sub_len")}},
								0,
								[]any{
									alSym("vload"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), alSym("sub_len")}},
									-2,
								},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("sub_len"), 64},
						[]any{
							alSym("tailcall"),
							"rt_w1d_str_copy_finish",
							alSym("cur"),
							[]any{alSym("+"), alSym("w"), 14},
							alSym("sub_len"),
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_str_copy_med",
							alSym("cur"),
							[]any{alSym("+"), alSym("w"), 14},
							alSym("sub_len"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_substring",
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
					[]any{alSym("w1"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
					[]any{alSym("w2"), alSym("i64"), []any{alSym("val->i64"), alSym("end")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("xor"), alSym("ws"), 2},
								[]any{alSym("or"), alSym("w1"), alSym("w2")},
							},
							7,
						},
						0,
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
						[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
						[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("tailcall"),
						"rt_w1d_substring_sb",
						[]any{alSym("i64->val"), alSym("ws")},
						[]any{alSym("i64->val"), alSym("w1")},
						[]any{alSym("i64->val"), alSym("w2")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
						},
						[]any{alSym("si"), alSym("i64"), []any{alSym("sar"), alSym("w1"), 3}},
						[]any{alSym("ei"), alSym("i64"), []any{alSym("sar"), alSym("w2"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("si"), alSym("slen")},
							[]any{alSym("u>"), alSym("ei"), alSym("slen")},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_substring_clamp",
							alSym("ws"),
							alSym("si"),
							alSym("ei"),
							alSym("slen"),
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sub_len"), alSym("i64"), []any{alSym("-"), alSym("ei"), alSym("si")}}},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("sub_len"), 0},
							[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub_len"), 1},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("b"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i8"),
												[]any{alSym("i64->ptr"), alSym("ws")},
												[]any{alSym("+"), 14, alSym("si")},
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
							alSym("if"),
							[]any{alSym("=="), alSym("sub_len"), alSym("slen")},
							[]any{alSym("ret"), []any{alSym("i64->val"), alSym("ws")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("sub_len"), 32},
							[]any{alSym("tailcall"), "rt_w1d_substring_alloc", alSym("ws"), alSym("si"), alSym("sub_len")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("totb"),
									alSym("i64"),
									[]any{alSym("and"), []any{alSym("+"), alSym("sub_len"), 24}, -8},
								},
								[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
								[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
								[]any{
									alSym("tailcall"),
									"rt_w1d_substring_slow",
									[]any{alSym("i64->val"), alSym("ws")},
									alSym("si"),
									alSym("sub_len"),
								},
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
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8, alSym("sub_len")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("+"), alSym("ws"), alSym("si")}}},
								[]any{
									alSym("if"),
									[]any{alSym("u<="), alSym("sub_len"), 16},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("sub_len"), 8},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("cur")},
												16,
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 14},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), alSym("sub_len")}},
												8,
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), alSym("sub_len")}},
													6,
												},
											},
											[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("u>="), alSym("sub_len"), 4},
											[]any{
												alSym("progn"),
												[]any{
													alSym("store"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), alSym("cur")},
													16,
													[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("w")}, 14},
												},
												[]any{
													alSym("store"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), alSym("sub_len")}},
													12,
													[]any{
														alSym("load"),
														alSym("i32"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), alSym("sub_len")}},
														10,
													},
												},
												[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
											},
											[]any{
												alSym("progn"),
												[]any{
													alSym("store"),
													alSym("i16"),
													[]any{alSym("i64->ptr"), alSym("cur")},
													16,
													[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("w")}, 14},
												},
												[]any{
													alSym("store"),
													alSym("i16"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), alSym("sub_len")}},
													14,
													[]any{
														alSym("load"),
														alSym("i16"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), alSym("sub_len")}},
														12,
													},
												},
												[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
											},
										},
									},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("i64->ptr"), alSym("cur")},
									16,
									[]any{
										alSym("vload"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("i64->ptr"), alSym("w")},
										14,
									},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), alSym("sub_len")}},
									0,
									[]any{
										alSym("vload"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), alSym("sub_len")}},
										-2,
									},
								},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_str_append2_slow",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("la"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("a")}},
							6,
						},
					},
					[]any{
						alSym("lb"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("b")}},
							6,
						},
					},
					[]any{
						alSym("out"),
						alSym("val"),
						[]any{alSym("call"), "rt_str_alloc", []any{alSym("+"), alSym("la"), alSym("lb")}},
					},
					[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
					[]any{alSym("oa"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("a")}, 2}},
					[]any{alSym("ob"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("b")}, 2}},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("oo"), 16}},
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("oa"), 16}},
					alSym("la"),
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("oo"), 16}, alSym("la")}},
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ob"), 16}},
					alSym("lb"),
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_str_append2_sb",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("la"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("a")}},
							6,
						},
					},
					[]any{
						alSym("lb"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("b")}},
							6,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("la"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
						[]any{alSym("ret"), alSym("b")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("lb"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
						[]any{alSym("ret"), alSym("a")},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_sb_charge",
					[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("+"), alSym("la"), alSym("lb")}, 6}},
				},
				[]any{alSym("tailcall"), "rt_w1d_str_append2_slow", alSym("a"), alSym("b")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_str_append2_copy_long",
			[]any{
				[]any{alSym("cur"), alSym("i64")},
				[]any{alSym("wa"), alSym("i64")},
				[]any{alSym("wb"), alSym("i64")},
				[]any{alSym("la"), alSym("i64")},
				[]any{alSym("lb"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("memcpy"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}},
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), 14}},
				alSym("la"),
			},
			[]any{
				alSym("memcpy"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("cur"), 16}, alSym("la")}},
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), 14}},
				alSym("lb"),
			},
			[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
		},
	}
}

// Part 7 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_w1d_str_append2_fill` .. `rt_w1d_str_append_fill` (4 routines), verbatim in template order.
// local
func xaAirRtW1dPolyPart07() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_str_append2_fill",
			[]any{
				[]any{alSym("cur"), alSym("i64")},
				[]any{alSym("wa"), alSym("i64")},
				[]any{alSym("wb"), alSym("i64")},
				[]any{alSym("la"), alSym("i64")},
				[]any{alSym("lb"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("da"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}}},
					[]any{alSym("sa"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wa"), 14}}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("la"), 8},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("la"), 16},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("da"),
								0,
								[]any{alSym("load"), alSym("i64"), alSym("sa"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("da"),
								[]any{alSym("-"), alSym("la"), 8},
								[]any{alSym("load"), alSym("i64"), alSym("sa"), []any{alSym("-"), alSym("la"), 8}},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("da"),
								0,
								[]any{alSym("load"), alSym("i64"), alSym("sa"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("da"),
								8,
								[]any{alSym("load"), alSym("i64"), alSym("sa"), 8},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("da"),
								[]any{alSym("-"), alSym("la"), 16},
								[]any{alSym("load"), alSym("i64"), alSym("sa"), []any{alSym("-"), alSym("la"), 16}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("da"),
								[]any{alSym("-"), alSym("la"), 8},
								[]any{alSym("load"), alSym("i64"), alSym("sa"), []any{alSym("-"), alSym("la"), 8}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("la"), 4},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("da"),
								0,
								[]any{alSym("load"), alSym("i32"), alSym("sa"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("da"),
								[]any{alSym("-"), alSym("la"), 4},
								[]any{alSym("load"), alSym("i32"), alSym("sa"), []any{alSym("-"), alSym("la"), 4}},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("da"),
								0,
								[]any{alSym("load"), alSym("i8"), alSym("sa"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("la"), 1},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("da"),
									1,
									[]any{alSym("load"), alSym("i8"), alSym("sa"), 1},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("la"), 2},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("da"),
									2,
									[]any{alSym("load"), alSym("i8"), alSym("sa"), 2},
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
						alSym("db"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("cur"), 16}, alSym("la")}},
					},
					[]any{alSym("sb"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wb"), 14}}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("lb"), 8},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("lb"), 16},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("db"),
								0,
								[]any{alSym("load"), alSym("i64"), alSym("sb"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("db"),
								[]any{alSym("-"), alSym("lb"), 8},
								[]any{alSym("load"), alSym("i64"), alSym("sb"), []any{alSym("-"), alSym("lb"), 8}},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("db"),
								0,
								[]any{alSym("load"), alSym("i64"), alSym("sb"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("db"),
								8,
								[]any{alSym("load"), alSym("i64"), alSym("sb"), 8},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("db"),
								[]any{alSym("-"), alSym("lb"), 16},
								[]any{alSym("load"), alSym("i64"), alSym("sb"), []any{alSym("-"), alSym("lb"), 16}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("db"),
								[]any{alSym("-"), alSym("lb"), 8},
								[]any{alSym("load"), alSym("i64"), alSym("sb"), []any{alSym("-"), alSym("lb"), 8}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("lb"), 4},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("db"),
								0,
								[]any{alSym("load"), alSym("i32"), alSym("sb"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("db"),
								[]any{alSym("-"), alSym("lb"), 4},
								[]any{alSym("load"), alSym("i32"), alSym("sb"), []any{alSym("-"), alSym("lb"), 4}},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("db"),
								0,
								[]any{alSym("load"), alSym("i8"), alSym("sb"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("lb"), 1},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("db"),
									1,
									[]any{alSym("load"), alSym("i8"), alSym("sb"), 1},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("lb"), 2},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("db"),
									2,
									[]any{alSym("load"), alSym("i8"), alSym("sb"), 2},
								},
							},
						},
					},
				},
			},
			[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
		},
		[]any{
			alSym("routine"),
			"rt_str_append2",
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
						[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 2},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("tailcall"),
						"rt_w1d_str_append2_sb",
						[]any{alSym("i64->val"), alSym("wa")},
						[]any{alSym("i64->val"), alSym("wb")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("la"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 6},
						},
						[]any{
							alSym("lb"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 6},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("la"), 0},
						[]any{alSym("ret"), []any{alSym("i64->val"), alSym("wb")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("lb"), 0},
						[]any{alSym("ret"), []any{alSym("i64->val"), alSym("wa")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("la"), 67108864},
							[]any{alSym("u>"), alSym("lb"), 67108864},
						},
						[]any{alSym("tailcall"), "rt_err_str_big_val"},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tot"), alSym("i64"), []any{alSym("+"), alSym("la"), alSym("lb")}}},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("tot"), 67108864},
							[]any{alSym("tailcall"), "rt_err_str_big_val"},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("totb"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("tot"), 24}, -8}},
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
									"rt_w1d_str_append2_slow",
									[]any{alSym("i64->val"), alSym("wa")},
									[]any{alSym("i64->val"), alSym("wb")},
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
								[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("tot")},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("pp"),
									[]any{alSym("+"), 16, alSym("tot")},
									[]any{alSym("trunc"), alSym("i8"), 0},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("lb2"), alSym("i64"), []any{alSym("-"), alSym("tot"), alSym("la")}}},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("u>"), alSym("la"), 32}, []any{alSym("u>"), alSym("lb2"), 32}},
									[]any{
										alSym("tailcall"),
										"rt_w1d_str_append2_copy_long",
										alSym("cur"),
										alSym("wa"),
										alSym("wb"),
										alSym("la"),
										alSym("lb2"),
									},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_str_append2_fill",
									alSym("cur"),
									alSym("wa"),
									alSym("wb"),
									alSym("la"),
									alSym("lb2"),
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_str_append_copy_long",
			[]any{
				[]any{alSym("cur"), alSym("i64")},
				[]any{alSym("argc"), alSym("i64")},
				[]any{alSym("argv"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("dst"), alSym("i64"), []any{alSym("+"), alSym("cur"), 16}},
					[]any{alSym("j"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), alSym("argc")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("ws"),
								alSym("i64"),
								[]any{alSym("val->i64"), []any{alSym("loadx"), alSym("val"), alSym("argv"), alSym("j"), 8, 0}},
							},
							[]any{
								alSym("slen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("slen"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("dst")},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 14}},
									alSym("slen"),
								},
								[]any{alSym("set!"), alSym("dst"), []any{alSym("+"), alSym("dst"), alSym("slen")}},
							},
						},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_str_append_fill",
			[]any{
				[]any{alSym("cur"), alSym("i64")},
				[]any{alSym("argc"), alSym("i64")},
				[]any{alSym("argv"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("dst"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}}},
					[]any{alSym("j"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), alSym("argc")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("ws"),
								alSym("i64"),
								[]any{alSym("val->i64"), []any{alSym("loadx"), alSym("val"), alSym("argv"), alSym("j"), 8, 0}},
							},
							[]any{
								alSym("slen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("slen"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 14}}}},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("slen"), 8},
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("slen"), 16},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("o8"), alSym("i64"), []any{alSym("-"), alSym("slen"), 8}}},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												alSym("o8"),
												[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o8")},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("o8"), alSym("i64"), []any{alSym("-"), alSym("slen"), 8}},
												[]any{alSym("o16"), alSym("i64"), []any{alSym("-"), alSym("slen"), 16}},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												8,
												[]any{alSym("load"), alSym("i64"), alSym("sp"), 8},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												alSym("o16"),
												[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o16")},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												alSym("o8"),
												[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o8")},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("slen"), 4},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("o4"), alSym("i64"), []any{alSym("-"), alSym("slen"), 4}}},
											[]any{
												alSym("store"),
												alSym("i32"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i32"), alSym("sp"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i32"),
												alSym("dst"),
												alSym("o4"),
												[]any{alSym("load"), alSym("i32"), alSym("sp"), alSym("o4")},
											},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i8"), alSym("sp"), 0},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("slen"), 1},
												[]any{
													alSym("store"),
													alSym("i8"),
													alSym("dst"),
													1,
													[]any{alSym("load"), alSym("i8"), alSym("sp"), 1},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("slen"), 2},
												[]any{
													alSym("store"),
													alSym("i8"),
													alSym("dst"),
													2,
													[]any{alSym("load"), alSym("i8"), alSym("sp"), 2},
												},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("dst"), []any{alSym("ptr+"), alSym("dst"), alSym("slen")}},
							},
						},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
			},
		},
	}
}

// Part 8 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_b_string_append` .. `rt_w1d_join_copy_long` (4 routines), verbatim in template order.
// local
func xaAirRtW1dPolyPart08() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_string_append",
			[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("tailcall"),
					"rt_variadic_string_append",
					[]any{nil},
					alSym("argc"),
					[]any{alSym("ptr->i64"), alSym("argv")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("argc"), 0},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("argc"), 1},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("s"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("argv"), 0}},
						[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
						[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
					},
					[]any{alSym("ret"), alSym("s")},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("tot"), alSym("i64"), 0},
					[]any{alSym("big"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("argc")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ws"),
								alSym("i64"),
								[]any{alSym("val->i64"), []any{alSym("loadx"), alSym("val"), alSym("argv"), alSym("i"), 8, 0}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("argc"), 1030},
								[]any{
									alSym("tailcall"),
									"rt_w1d_err_expects_val",
									[]any{alSym("data"), "rt_d_efs_sapp"},
									alSym("ws"),
								},
								[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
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
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("slen"), 67108864},
								[]any{alSym("tailcall"), "rt_err_str_big_val"},
							},
							[]any{alSym("if"), []any{alSym("u>"), alSym("slen"), 32}, []any{alSym("set!"), alSym("big"), 1}},
							[]any{alSym("set!"), alSym("tot"), []any{alSym("+"), alSym("tot"), alSym("slen")}},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("tot"), 67108864},
								[]any{alSym("tailcall"), "rt_err_str_big_val"},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tot"), 0},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("totb"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("tot"), 24}, -8}},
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
							"rt_variadic_string_append",
							[]any{nil},
							alSym("argc"),
							[]any{alSym("ptr->i64"), alSym("argv")},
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
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("tot")},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("pp"),
							[]any{alSym("+"), 16, alSym("tot")},
							[]any{alSym("trunc"), alSym("i8"), 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("!="), alSym("big"), 0}, []any{alSym("u>"), alSym("tot"), 256}},
						[]any{
							alSym("tailcall"),
							"rt_w1d_str_append_copy_long",
							alSym("cur"),
							alSym("argc"),
							alSym("argv"),
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_str_append_fill", alSym("cur"), alSym("argc"), alSym("argv")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_string_join_slow",
			[]any{
				[]any{alSym("lst"), alSym("val")},
				[]any{alSym("sep"), alSym("val")},
				[]any{alSym("tot"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("tot")}},
					[]any{
						alSym("dst"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
					},
					[]any{alSym("c2"), alSym("val"), alSym("lst")},
					[]any{
						alSym("seplen"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("sep")}},
							6,
						},
					},
					[]any{alSym("fst"), alSym("i64"), 1},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("c2")}, 7}, 1},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("=="), alSym("fst"), 0}, []any{alSym(">"), alSym("seplen"), 0}},
						[]any{
							alSym("progn"),
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), alSym("dst")},
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("sep")}, 14}},
								alSym("seplen"),
							},
							[]any{alSym("set!"), alSym("dst"), []any{alSym("+"), alSym("dst"), alSym("seplen")}},
						},
					},
					[]any{alSym("set!"), alSym("fst"), 0},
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
							[]any{alSym("we"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
							[]any{
								alSym("elen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("we")}, 6},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("elen"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("dst")},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("we"), 14}},
									alSym("elen"),
								},
								[]any{alSym("set!"), alSym("dst"), []any{alSym("+"), alSym("dst"), alSym("elen")}},
							},
						},
						[]any{alSym("set!"), alSym("c2"), alSym("tl")},
					},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_string_join_sb",
			[]any{[]any{alSym("lst"), alSym("val")}, []any{alSym("sep"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("val"), alSym("lst")},
					[]any{alSym("cnt"), alSym("i64"), 0},
					[]any{alSym("sum"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("cp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
							},
							[]any{alSym("el"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 8}},
							[]any{alSym("we"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("we"), 7}, 2},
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
									alSym("elen"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("we")}, 6},
								},
							},
							[]any{alSym("set!"), alSym("sum"), []any{alSym("+"), alSym("sum"), alSym("elen")}},
							[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
							[]any{alSym("set!"), alSym("cur"), []any{alSym("load"), alSym("val"), alSym("cp"), 16}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur")}, 7},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("cnt"), 0},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("cnt"), 1},
					[]any{
						alSym("ret"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("lst")}, 1}},
							8,
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("seplen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("sep")}},
								6,
							},
						},
						[]any{
							alSym("tot"),
							alSym("i64"),
							[]any{
								alSym("+"),
								alSym("sum"),
								[]any{alSym("*"), []any{alSym("-"), alSym("cnt"), 1}, alSym("seplen")},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("tot"), 0},
						[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{
							alSym("shr"),
							[]any{alSym("if"), []any{alSym("u>"), alSym("tot"), 67108864}, 67108864, alSym("tot")},
							6,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_string_join_slow", alSym("lst"), alSym("sep"), alSym("tot")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_join_copy_long",
			[]any{
				[]any{alSym("cur"), alSym("i64")},
				[]any{alSym("lst"), alSym("val")},
				[]any{alSym("sep"), alSym("val")},
				[]any{alSym("seplen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("dst"), alSym("i64"), []any{alSym("+"), alSym("cur"), 16}},
					[]any{alSym("c2"), alSym("i64"), []any{alSym("val->i64"), alSym("lst")}},
					[]any{alSym("fst"), alSym("i64"), 1},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), alSym("c2"), 7}, 1},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("=="), alSym("fst"), 0}, []any{alSym(">"), alSym("seplen"), 0}},
						[]any{
							alSym("progn"),
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), alSym("dst")},
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("sep")}, 14}},
								alSym("seplen"),
							},
							[]any{alSym("set!"), alSym("dst"), []any{alSym("+"), alSym("dst"), alSym("seplen")}},
						},
					},
					[]any{alSym("set!"), alSym("fst"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("we"),
								alSym("i64"),
								[]any{
									alSym("val->i64"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c2")}, 7},
								},
							},
							[]any{
								alSym("elen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("we")}, 6},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("elen"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("dst")},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("we"), 14}},
									alSym("elen"),
								},
								[]any{alSym("set!"), alSym("dst"), []any{alSym("+"), alSym("dst"), alSym("elen")}},
							},
						},
						[]any{
							alSym("set!"),
							alSym("c2"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c2")}, 15},
							},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
			},
		},
	}
}

// Part 9 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_w1d_join_fill_nosep` .. `rt_w1d_join_nosep` (2 routines), verbatim in template order.
// local
func xaAirRtW1dPolyPart09() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_join_fill_nosep",
			[]any{[]any{alSym("cur"), alSym("i64")}, []any{alSym("lw"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("dst"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}}},
					[]any{alSym("c2"), alSym("i64"), alSym("lw")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("c2"), 7},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("we"),
								alSym("i64"),
								[]any{
									alSym("val->i64"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c2")}, 7},
								},
							},
							[]any{
								alSym("elen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("we")}, 6},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("elen"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("we"), 14}}}},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("elen"), 8},
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("elen"), 16},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("o8"), alSym("i64"), []any{alSym("-"), alSym("elen"), 8}}},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												alSym("o8"),
												[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o8")},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("o8"), alSym("i64"), []any{alSym("-"), alSym("elen"), 8}},
												[]any{alSym("o16"), alSym("i64"), []any{alSym("-"), alSym("elen"), 16}},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												8,
												[]any{alSym("load"), alSym("i64"), alSym("sp"), 8},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												alSym("o16"),
												[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o16")},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												alSym("o8"),
												[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o8")},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("elen"), 4},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("o4"), alSym("i64"), []any{alSym("-"), alSym("elen"), 4}}},
											[]any{
												alSym("store"),
												alSym("i32"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i32"), alSym("sp"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i32"),
												alSym("dst"),
												alSym("o4"),
												[]any{alSym("load"), alSym("i32"), alSym("sp"), alSym("o4")},
											},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i8"), alSym("sp"), 0},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("elen"), 1},
												[]any{
													alSym("store"),
													alSym("i8"),
													alSym("dst"),
													1,
													[]any{alSym("load"), alSym("i8"), alSym("sp"), 1},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("elen"), 2},
												[]any{
													alSym("store"),
													alSym("i8"),
													alSym("dst"),
													2,
													[]any{alSym("load"), alSym("i8"), alSym("sp"), 2},
												},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("dst"), []any{alSym("ptr+"), alSym("dst"), alSym("elen")}},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("c2"),
						[]any{
							alSym("val->i64"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c2")}, 15},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_join_nosep",
			[]any{[]any{alSym("lst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("lw"), alSym("i64"), []any{alSym("val->i64"), alSym("lst")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("lw"), 7},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("lw"), 7}, 1},
					[]any{alSym("tailcall"), "rt_err_pair_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tl0"),
							alSym("i64"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("lw")}, 15},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("tl0"), 7},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("el0"),
									alSym("val"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("lw")}, 7},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("el0")}, 7}, 2},
								[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
							},
							[]any{alSym("ret"), alSym("el0")},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("c"), alSym("i64"), alSym("lw")},
						[]any{alSym("tot"), alSym("i64"), 0},
						[]any{alSym("big"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), []any{alSym("and"), alSym("c"), 7}, 1},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("we"),
									alSym("i64"),
									[]any{
										alSym("val->i64"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c")}, 7},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("we"), 7}, 2},
								[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("elen"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("we")}, 6},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("elen"), 67108864},
									[]any{alSym("tailcall"), "rt_err_str_big_val"},
								},
								[]any{alSym("if"), []any{alSym("u>"), alSym("elen"), 32}, []any{alSym("set!"), alSym("big"), 1}},
								[]any{alSym("set!"), alSym("tot"), []any{alSym("+"), alSym("tot"), alSym("elen")}},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("tot"), 67108864},
									[]any{alSym("tailcall"), "rt_err_str_big_val"},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("c"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c")}, 15},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("c"), 7},
						[]any{alSym("tailcall"), "rt_err_pair_val"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("tot"), 0},
						[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("totb"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("tot"), 24}, -8}},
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
								"rt_w1d_string_join_slow",
								[]any{alSym("i64->val"), alSym("lw")},
								[]any{alSym("data"), "rt_d_empty"},
								alSym("tot"),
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
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("tot")},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("pp"),
								[]any{alSym("+"), 16, alSym("tot")},
								[]any{alSym("trunc"), alSym("i8"), 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("!="), alSym("big"), 0}, []any{alSym("u>"), alSym("tot"), 1024}},
							[]any{
								alSym("tailcall"),
								"rt_w1d_join_copy_long",
								alSym("cur"),
								[]any{alSym("i64->val"), alSym("lw")},
								[]any{alSym("data"), "rt_d_empty"},
								0,
							},
						},
						[]any{alSym("tailcall"), "rt_w1d_join_fill_nosep", alSym("cur"), alSym("lw")},
					},
				},
			},
		},
	}
}

// Part 10 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_w1d_join_fill_sep1` .. `rt_w1d_join_sep1` (2 routines), verbatim in template order.
// local
func xaAirRtW1dPolyPart10() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_join_fill_sep1",
			[]any{
				[]any{alSym("cur"), alSym("i64")},
				[]any{alSym("lw"), alSym("i64")},
				[]any{alSym("sepb"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("dst"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}}},
					[]any{
						alSym("w0"),
						alSym("i64"),
						[]any{
							alSym("val->i64"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("lw")}, 7},
						},
					},
					[]any{
						alSym("e0"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w0")}, 6},
					},
					[]any{
						alSym("c2"),
						alSym("i64"),
						[]any{
							alSym("val->i64"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("lw")}, 15},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("e0"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("w0"), 14}}}},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("e0"), 8},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("e0"), 16},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("o8"), alSym("i64"), []any{alSym("-"), alSym("e0"), 8}}},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dst"),
										0,
										[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dst"),
										alSym("o8"),
										[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o8")},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("o8"), alSym("i64"), []any{alSym("-"), alSym("e0"), 8}},
										[]any{alSym("o16"), alSym("i64"), []any{alSym("-"), alSym("e0"), 16}},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dst"),
										0,
										[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dst"),
										8,
										[]any{alSym("load"), alSym("i64"), alSym("sp"), 8},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dst"),
										alSym("o16"),
										[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o16")},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dst"),
										alSym("o8"),
										[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o8")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("e0"), 4},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("o4"), alSym("i64"), []any{alSym("-"), alSym("e0"), 4}}},
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("dst"),
										0,
										[]any{alSym("load"), alSym("i32"), alSym("sp"), 0},
									},
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("dst"),
										alSym("o4"),
										[]any{alSym("load"), alSym("i32"), alSym("sp"), alSym("o4")},
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("dst"),
										0,
										[]any{alSym("load"), alSym("i8"), alSym("sp"), 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("e0"), 1},
										[]any{
											alSym("store"),
											alSym("i8"),
											alSym("dst"),
											1,
											[]any{alSym("load"), alSym("i8"), alSym("sp"), 1},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("e0"), 2},
										[]any{
											alSym("store"),
											alSym("i8"),
											alSym("dst"),
											2,
											[]any{alSym("load"), alSym("i8"), alSym("sp"), 2},
										},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("dst"), []any{alSym("ptr+"), alSym("dst"), alSym("e0")}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("c2"), 7},
					[]any{
						alSym("store"),
						alSym("i8"),
						alSym("dst"),
						0,
						[]any{alSym("trunc"), alSym("i8"), alSym("sepb")},
					},
					[]any{alSym("set!"), alSym("dst"), []any{alSym("ptr+"), alSym("dst"), 1}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("we"),
								alSym("i64"),
								[]any{
									alSym("val->i64"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c2")}, 7},
								},
							},
							[]any{
								alSym("elen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("we")}, 6},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("elen"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("we"), 14}}}},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("elen"), 8},
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("elen"), 16},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("o8"), alSym("i64"), []any{alSym("-"), alSym("elen"), 8}}},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												alSym("o8"),
												[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o8")},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("o8"), alSym("i64"), []any{alSym("-"), alSym("elen"), 8}},
												[]any{alSym("o16"), alSym("i64"), []any{alSym("-"), alSym("elen"), 16}},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												8,
												[]any{alSym("load"), alSym("i64"), alSym("sp"), 8},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												alSym("o16"),
												[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o16")},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												alSym("o8"),
												[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o8")},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("elen"), 4},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("o4"), alSym("i64"), []any{alSym("-"), alSym("elen"), 4}}},
											[]any{
												alSym("store"),
												alSym("i32"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i32"), alSym("sp"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i32"),
												alSym("dst"),
												alSym("o4"),
												[]any{alSym("load"), alSym("i32"), alSym("sp"), alSym("o4")},
											},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i8"), alSym("sp"), 0},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("elen"), 1},
												[]any{
													alSym("store"),
													alSym("i8"),
													alSym("dst"),
													1,
													[]any{alSym("load"), alSym("i8"), alSym("sp"), 1},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("elen"), 2},
												[]any{
													alSym("store"),
													alSym("i8"),
													alSym("dst"),
													2,
													[]any{alSym("load"), alSym("i8"), alSym("sp"), 2},
												},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("dst"), []any{alSym("ptr+"), alSym("dst"), alSym("elen")}},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("c2"),
						[]any{
							alSym("val->i64"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c2")}, 15},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_join_sep1",
			[]any{[]any{alSym("lst"), alSym("val")}, []any{alSym("sepb"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("lw"), alSym("i64"), []any{alSym("val->i64"), alSym("lst")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("lw"), 7},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("lw"), 7}, 1},
					[]any{alSym("tailcall"), "rt_err_pair_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tl0"),
							alSym("i64"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("lw")}, 15},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("tl0"), 7},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("el0"),
									alSym("val"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("lw")}, 7},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("el0")}, 7}, 2},
								[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
							},
							[]any{alSym("ret"), alSym("el0")},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("c"), alSym("i64"), alSym("lw")},
						[]any{alSym("tot"), alSym("i64"), -1},
						[]any{alSym("big"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), []any{alSym("and"), alSym("c"), 7}, 1},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("we"),
									alSym("i64"),
									[]any{
										alSym("val->i64"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c")}, 7},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("we"), 7}, 2},
								[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("elen"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("we")}, 6},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("elen"), 67108864},
									[]any{alSym("tailcall"), "rt_err_str_big_val"},
								},
								[]any{alSym("if"), []any{alSym("u>"), alSym("elen"), 32}, []any{alSym("set!"), alSym("big"), 1}},
								[]any{
									alSym("set!"),
									alSym("tot"),
									[]any{alSym("+"), []any{alSym("+"), alSym("tot"), alSym("elen")}, 1},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("tot"), 67108864},
									[]any{alSym("tailcall"), "rt_err_str_big_val"},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("c"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c")}, 15},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("c"), 7},
						[]any{alSym("tailcall"), "rt_err_pair_val"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("totb"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("tot"), 24}, -8}},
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
								alSym("let"),
								[]any{
									[]any{
										alSym("sep1"),
										alSym("val"),
										[]any{
											alSym("i64->val"),
											[]any{
												alSym("or"),
												[]any{
													alSym("+"),
													[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_byte_strs"}},
													[]any{alSym("*"), alSym("sepb"), 24},
												},
												2,
											},
										},
									},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_string_join_slow",
									[]any{alSym("i64->val"), alSym("lw")},
									alSym("sep1"),
									alSym("tot"),
								},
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
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("tot")},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("pp"),
								[]any{alSym("+"), 16, alSym("tot")},
								[]any{alSym("trunc"), alSym("i8"), 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("!="), alSym("big"), 0}, []any{alSym("u>"), alSym("tot"), 1024}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sep1"),
										alSym("val"),
										[]any{
											alSym("i64->val"),
											[]any{
												alSym("or"),
												[]any{
													alSym("+"),
													[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_byte_strs"}},
													[]any{alSym("*"), alSym("sepb"), 24},
												},
												2,
											},
										},
									},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_join_copy_long",
									alSym("cur"),
									[]any{alSym("i64->val"), alSym("lw")},
									alSym("sep1"),
									1,
								},
							},
						},
						[]any{alSym("tailcall"), "rt_w1d_join_fill_sep1", alSym("cur"), alSym("lw"), alSym("sepb")},
					},
				},
			},
		},
	}
}

// Part 11 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_w1d_join_fill_sepN` .. `rt_b_string_join` (3 routines), verbatim in template order.
// local
func xaAirRtW1dPolyPart11() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_join_fill_sepN",
			[]any{
				[]any{alSym("cur"), alSym("i64")},
				[]any{alSym("lw"), alSym("i64")},
				[]any{alSym("wsep"), alSym("i64")},
				[]any{alSym("seplen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("dst"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}}},
					[]any{
						alSym("w0"),
						alSym("i64"),
						[]any{
							alSym("val->i64"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("lw")}, 7},
						},
					},
					[]any{
						alSym("e0"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w0")}, 6},
					},
					[]any{
						alSym("c2"),
						alSym("i64"),
						[]any{
							alSym("val->i64"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("lw")}, 15},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("e0"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("w0"), 14}}}},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("e0"), 8},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("e0"), 16},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("o8"), alSym("i64"), []any{alSym("-"), alSym("e0"), 8}}},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dst"),
										0,
										[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dst"),
										alSym("o8"),
										[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o8")},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("o8"), alSym("i64"), []any{alSym("-"), alSym("e0"), 8}},
										[]any{alSym("o16"), alSym("i64"), []any{alSym("-"), alSym("e0"), 16}},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dst"),
										0,
										[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dst"),
										8,
										[]any{alSym("load"), alSym("i64"), alSym("sp"), 8},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dst"),
										alSym("o16"),
										[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o16")},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dst"),
										alSym("o8"),
										[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o8")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("e0"), 4},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("o4"), alSym("i64"), []any{alSym("-"), alSym("e0"), 4}}},
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("dst"),
										0,
										[]any{alSym("load"), alSym("i32"), alSym("sp"), 0},
									},
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("dst"),
										alSym("o4"),
										[]any{alSym("load"), alSym("i32"), alSym("sp"), alSym("o4")},
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("dst"),
										0,
										[]any{alSym("load"), alSym("i8"), alSym("sp"), 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("e0"), 1},
										[]any{
											alSym("store"),
											alSym("i8"),
											alSym("dst"),
											1,
											[]any{alSym("load"), alSym("i8"), alSym("sp"), 1},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("e0"), 2},
										[]any{
											alSym("store"),
											alSym("i8"),
											alSym("dst"),
											2,
											[]any{alSym("load"), alSym("i8"), alSym("sp"), 2},
										},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("dst"), []any{alSym("ptr+"), alSym("dst"), alSym("e0")}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("c2"), 7},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ssp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wsep"), 14}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("seplen"), 8},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("so8"), alSym("i64"), []any{alSym("-"), alSym("seplen"), 8}}},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("dst"),
									0,
									[]any{alSym("load"), alSym("i64"), alSym("ssp"), 0},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("dst"),
									alSym("so8"),
									[]any{alSym("load"), alSym("i64"), alSym("ssp"), alSym("so8")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("seplen"), 4},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("so4"), alSym("i64"), []any{alSym("-"), alSym("seplen"), 4}}},
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("dst"),
										0,
										[]any{alSym("load"), alSym("i32"), alSym("ssp"), 0},
									},
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("dst"),
										alSym("so4"),
										[]any{alSym("load"), alSym("i32"), alSym("ssp"), alSym("so4")},
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("dst"),
										0,
										[]any{alSym("load"), alSym("i8"), alSym("ssp"), 0},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("dst"),
										1,
										[]any{alSym("load"), alSym("i8"), alSym("ssp"), 1},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("seplen"), 2},
										[]any{
											alSym("store"),
											alSym("i8"),
											alSym("dst"),
											2,
											[]any{alSym("load"), alSym("i8"), alSym("ssp"), 2},
										},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("dst"), []any{alSym("ptr+"), alSym("dst"), alSym("seplen")}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("we"),
								alSym("i64"),
								[]any{
									alSym("val->i64"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c2")}, 7},
								},
							},
							[]any{
								alSym("elen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("we")}, 6},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("elen"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("we"), 14}}}},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("elen"), 8},
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("elen"), 16},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("o8"), alSym("i64"), []any{alSym("-"), alSym("elen"), 8}}},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												alSym("o8"),
												[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o8")},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("o8"), alSym("i64"), []any{alSym("-"), alSym("elen"), 8}},
												[]any{alSym("o16"), alSym("i64"), []any{alSym("-"), alSym("elen"), 16}},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												8,
												[]any{alSym("load"), alSym("i64"), alSym("sp"), 8},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												alSym("o16"),
												[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o16")},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dst"),
												alSym("o8"),
												[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("o8")},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("elen"), 4},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("o4"), alSym("i64"), []any{alSym("-"), alSym("elen"), 4}}},
											[]any{
												alSym("store"),
												alSym("i32"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i32"), alSym("sp"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i32"),
												alSym("dst"),
												alSym("o4"),
												[]any{alSym("load"), alSym("i32"), alSym("sp"), alSym("o4")},
											},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("dst"),
												0,
												[]any{alSym("load"), alSym("i8"), alSym("sp"), 0},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("elen"), 1},
												[]any{
													alSym("store"),
													alSym("i8"),
													alSym("dst"),
													1,
													[]any{alSym("load"), alSym("i8"), alSym("sp"), 1},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("elen"), 2},
												[]any{
													alSym("store"),
													alSym("i8"),
													alSym("dst"),
													2,
													[]any{alSym("load"), alSym("i8"), alSym("sp"), 2},
												},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("dst"), []any{alSym("ptr+"), alSym("dst"), alSym("elen")}},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("c2"),
						[]any{
							alSym("val->i64"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c2")}, 15},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_join_sepN",
			[]any{
				[]any{alSym("lst"), alSym("val")},
				[]any{alSym("sep"), alSym("val")},
				[]any{alSym("seplen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lw"), alSym("i64"), []any{alSym("val->i64"), alSym("lst")}},
					[]any{alSym("wsep"), alSym("i64"), []any{alSym("val->i64"), alSym("sep")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("lw"), 7},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("lw"), 7}, 1},
					[]any{alSym("tailcall"), "rt_err_pair_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tl0"),
							alSym("i64"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("lw")}, 15},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("tl0"), 7},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("el0"),
									alSym("val"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("lw")}, 7},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("el0")}, 7}, 2},
								[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
							},
							[]any{alSym("ret"), alSym("el0")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("seplen"), 67108864},
					[]any{alSym("tailcall"), "rt_err_str_big_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("c"), alSym("i64"), alSym("lw")},
						[]any{alSym("tot"), alSym("i64"), []any{alSym("-"), 0, alSym("seplen")}},
						[]any{alSym("big"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), []any{alSym("and"), alSym("c"), 7}, 1},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("we"),
									alSym("i64"),
									[]any{
										alSym("val->i64"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c")}, 7},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("we"), 7}, 2},
								[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("elen"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("we")}, 6},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("elen"), 67108864},
									[]any{alSym("tailcall"), "rt_err_str_big_val"},
								},
								[]any{alSym("if"), []any{alSym("u>"), alSym("elen"), 32}, []any{alSym("set!"), alSym("big"), 1}},
								[]any{
									alSym("set!"),
									alSym("tot"),
									[]any{alSym("+"), []any{alSym("+"), alSym("tot"), alSym("elen")}, alSym("seplen")},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("tot"), 67108864},
									[]any{alSym("tailcall"), "rt_err_str_big_val"},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("c"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c")}, 15},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("c"), 7},
						[]any{alSym("tailcall"), "rt_err_pair_val"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("totb"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("tot"), 24}, -8}},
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
								"rt_w1d_string_join_slow",
								[]any{alSym("i64->val"), alSym("lw")},
								[]any{alSym("i64->val"), alSym("wsep")},
								alSym("tot"),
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
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("tot")},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("pp"),
								[]any{alSym("+"), 16, alSym("tot")},
								[]any{alSym("trunc"), alSym("i8"), 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), alSym("big"), 0},
								[]any{alSym("u>"), alSym("tot"), 1024},
								[]any{alSym("u>"), alSym("seplen"), 16},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_join_copy_long",
								alSym("cur"),
								[]any{alSym("i64->val"), alSym("lw")},
								[]any{alSym("i64->val"), alSym("wsep")},
								alSym("seplen"),
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_join_fill_sepN",
							alSym("cur"),
							alSym("lw"),
							alSym("wsep"),
							alSym("seplen"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_string_join",
			[]any{[]any{alSym("lst"), alSym("val")}, []any{alSym("sep"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wsep"), alSym("i64"), []any{alSym("val->i64"), alSym("sep")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wsep"), 7}, 2},
					[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("tailcall"), "rt_w1d_string_join_sb", alSym("lst"), alSym("sep")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("seplen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wsep")}, 6},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("seplen"), 0},
						[]any{alSym("tailcall"), "rt_w1d_join_nosep", alSym("lst")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("seplen"), 1},
						[]any{
							alSym("tailcall"),
							"rt_w1d_join_sep1",
							alSym("lst"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("wsep")}, 14},
							},
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_join_sepN", alSym("lst"), alSym("sep"), alSym("seplen")},
				},
			},
		},
	}
}

// Part 12 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_w1d_vec_set_slow` .. `rt_w1d_nth_sb` (5 routines), verbatim in template order.
// local
func xaAirRtW1dPolyPart12() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_vec_set_slow",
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
					[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
					[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("p")},
					[]any{alSym("i64->ptr"), alSym("ov")},
					alSym("totb"),
				},
				[]any{
					alSym("storex"),
					alSym("val"),
					[]any{alSym("i64->ptr"), alSym("p")},
					alSym("i"),
					8,
					16,
					alSym("val_v"),
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_vec_set_long",
			[]any{
				[]any{alSym("cur"), alSym("i64")},
				[]any{alSym("ov"), alSym("i64")},
				[]any{alSym("totb"), alSym("i64")},
				[]any{alSym("i"), alSym("i64")},
				[]any{alSym("val_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("memcpy"),
				[]any{alSym("i64->ptr"), alSym("cur")},
				[]any{alSym("i64->ptr"), alSym("ov")},
				alSym("totb"),
			},
			[]any{
				alSym("storex"),
				alSym("val"),
				[]any{alSym("i64->ptr"), alSym("cur")},
				alSym("i"),
				8,
				16,
				alSym("val_v"),
			},
			[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
		},
		[]any{
			alSym("routine"),
			"rt_b_vec_set",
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
				[]any{
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 5},
					[]any{
						alSym("tailcall"),
						"rt_w1d_err_expects_val",
						[]any{alSym("data"), "rt_d_ef_vset"},
						alSym("wv"),
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ov"), alSym("i64"), []any{alSym("-"), alSym("wv"), 5}},
						[]any{
							alSym("sub"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 0},
								248,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 120}, []any{alSym("=="), alSym("sub"), 152}},
						[]any{
							alSym("tailcall"),
							"rt_vec_set_raw",
							alSym("v"),
							alSym("idx"),
							alSym("val_v"),
							alSym("sub"),
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("sub"), 104},
						[]any{
							alSym("tailcall"),
							"rt_w1d_err_expects_val",
							[]any{alSym("data"), "rt_d_ef_vset"},
							alSym("wv"),
						},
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
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ov")}, 8},
							},
							[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
						},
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
						[]any{
							alSym("let"),
							[]any{[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("u>"),
									[]any{alSym("+"), []any{alSym("hp-get")}, alSym("totb")},
									[]any{alSym("hl-get")},
								},
								[]any{alSym("tailcall"), "rt_w1d_vec_set_slow", alSym("v"), alSym("i"), alSym("val_v")},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}}},
								[]any{alSym("hp-set"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("totb"), 64},
									[]any{
										alSym("tailcall"),
										"rt_w1d_vec_set_long",
										alSym("cur"),
										[]any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5},
										alSym("totb"),
										alSym("i"),
										alSym("val_v"),
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
										[]any{
											alSym("sp"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<="), alSym("totb"), 32},
										[]any{
											alSym("progn"),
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
												[]any{alSym("-"), alSym("totb"), 16},
												[]any{
													alSym("vload"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("sp"),
													[]any{alSym("-"), alSym("totb"), 16},
												},
											},
										},
										[]any{
											alSym("progn"),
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
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("dp"),
												[]any{alSym("-"), alSym("totb"), 32},
												[]any{
													alSym("vload"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("sp"),
													[]any{alSym("-"), alSym("totb"), 32},
												},
											},
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("dp"),
												[]any{alSym("-"), alSym("totb"), 16},
												[]any{
													alSym("vload"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("sp"),
													[]any{alSym("-"), alSym("totb"), 16},
												},
											},
										},
									},
								},
								[]any{
									alSym("storex"),
									alSym("val"),
									[]any{alSym("i64->ptr"), alSym("cur")},
									alSym("i"),
									8,
									16,
									alSym("val_v"),
								},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 5}}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_append",
			[]any{[]any{alSym("argc"), alSym("i64")}, []any{alSym("argv"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<="), alSym("argc"), 0}, []any{alSym("ret"), []any{nil}}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("argc"), 1},
				[]any{alSym("ret"), []any{alSym("load"), alSym("val"), alSym("argv"), 0}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("argc"), 2},
					[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("a"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("argv"), 0}},
						[]any{alSym("b"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("argv"), 8}},
						[]any{alSym("c0"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("c0"), 7}, 1},
						[]any{alSym("ret"), alSym("b")},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("n"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), []any{alSym("and"), alSym("c0"), 7}, 1},
								[]any{alSym("<="), alSym("n"), 33554432},
							},
							[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
							[]any{
								alSym("set!"),
								alSym("c0"),
								[]any{
									alSym("val->i64"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("c0"), 1}},
										16,
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("n"), 33554432},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("totb"), alSym("i64"), []any{alSym("*"), alSym("n"), 24}},
									[]any{alSym("hp0"), alSym("i64"), []any{alSym("hp-get")}},
									[]any{alSym("hlim"), alSym("i64"), []any{alSym("hl-get")}},
									[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("hp0"), alSym("totb")}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("u>="), alSym("nxt"), alSym("hp0")},
										[]any{alSym("u<="), alSym("nxt"), alSym("hlim")},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("hp-set"), alSym("nxt")},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("wp"), alSym("i64"), alSym("hp0")},
												[]any{alSym("c1"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
											},
											[]any{
												alSym("while"),
												[]any{alSym("u<"), alSym("wp"), alSym("nxt")},
												[]any{
													alSym("let*"),
													[]any{
														[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("c1"), 1}}},
														[]any{alSym("hd"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 8}},
														[]any{
															alSym("tl"),
															alSym("i64"),
															[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("cp"), 16}},
														},
														[]any{alSym("wpp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("wp")}},
														[]any{alSym("nwp"), alSym("i64"), []any{alSym("+"), alSym("wp"), 24}},
													},
													[]any{alSym("store"), alSym("i64"), alSym("wpp"), 0, 6152},
													[]any{alSym("store"), alSym("val"), alSym("wpp"), 8, alSym("hd")},
													[]any{
														alSym("store"),
														alSym("val"),
														alSym("wpp"),
														16,
														[]any{alSym("i64->val"), []any{alSym("or"), alSym("nwp"), 1}},
													},
													[]any{alSym("set!"), alSym("wp"), alSym("nwp")},
													[]any{alSym("set!"), alSym("c1"), alSym("tl")},
												},
											},
											[]any{
												alSym("store"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 24}},
												16,
												alSym("b"),
											},
											[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("hp0"), 1}}},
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
				"rt_variadic_append",
				[]any{nil},
				alSym("argc"),
				[]any{alSym("ptr->i64"), alSym("argv")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_nth_sb",
			[]any{[]any{alSym("i"), alSym("i64")}, []any{alSym("lst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), []any{alSym("val->i64"), alSym("lst")}},
					[]any{alSym("rem"), alSym("i64"), alSym("i")},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("rem"), 0},
						[]any{alSym("=="), []any{alSym("and"), alSym("cur"), 7}, 1},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("rem"), 63}, 0},
						[]any{alSym("call-void"), "rt_sb_charge", 1},
					},
					[]any{
						alSym("set!"),
						alSym("cur"),
						[]any{
							alSym("val->i64"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
								16,
							},
						},
					},
					[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("cur"), 7}, 1},
					[]any{
						alSym("ret"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
							8,
						},
					},
					[]any{alSym("ret"), []any{nil}},
				},
			},
		},
	}
}

// Part 13 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_b_nth` .. `rt_b_length` (3 routines), verbatim in template order.
// local
func xaAirRtW1dPolyPart13() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_nth",
			[]any{[]any{alSym("idx"), alSym("val")}, []any{alSym("lst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("val->i64"), alSym("lst")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), alSym("wi"), 512},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("wi"), 0},
						[]any{alSym("ret"), []any{nil}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("tailcall"), "rt_w1d_nth_sb", []any{alSym("sar"), alSym("wi"), 3}, alSym("lst")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("cur"), 1}, 7}, 0},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wi"), 0},
					[]any{
						alSym("ret"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 7},
					},
				},
				[]any{
					alSym("set!"),
					alSym("cur"),
					[]any{
						alSym("val->i64"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 15},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("cur"), 1}, 7}, 0},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wi"), 8},
					[]any{
						alSym("ret"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 7},
					},
				},
				[]any{
					alSym("set!"),
					alSym("cur"),
					[]any{
						alSym("val->i64"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 15},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("cur"), 1}, 7}, 0},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wi"), 16},
					[]any{
						alSym("ret"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 7},
					},
				},
				[]any{
					alSym("set!"),
					alSym("cur"),
					[]any{
						alSym("val->i64"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 15},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("cur"), 1}, 7}, 0},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wi"), 24},
					[]any{
						alSym("ret"),
						[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 7},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), []any{alSym("-"), []any{alSym("sar"), alSym("wi"), 3}, 3}}},
					[]any{
						alSym("while"),
						[]any{
							alSym("and"),
							[]any{alSym(">="), alSym("i"), 4},
							[]any{alSym("=="), []any{alSym("and"), []any{alSym("-"), alSym("cur"), 1}, 7}, 0},
						},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 15},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("cur"), 1}, 7}, 0},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 15},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("cur"), 1}, 7}, 0},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 15},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("cur"), 1}, 7}, 0},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 15},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 4}},
					},
					[]any{
						alSym("while"),
						[]any{
							alSym("and"),
							[]any{alSym(">"), alSym("i"), 0},
							[]any{alSym("=="), []any{alSym("and"), []any{alSym("-"), alSym("cur"), 1}, 7}, 0},
						},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 15},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("-"), alSym("cur"), 1}, 7}, 0},
						[]any{
							alSym("ret"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 7},
						},
						[]any{alSym("ret"), []any{nil}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_length_sb",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("cnt"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), alSym("cur"), 7}, 1},
					[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("cnt"), 63}, 0},
						[]any{alSym("call-void"), "rt_sb_charge", 1},
					},
					[]any{
						alSym("set!"),
						alSym("cur"),
						[]any{
							alSym("val->i64"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur"), 1}},
								16,
							},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("cnt"), 3}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_length",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 2},
					[]any{
						alSym("ret"),
						[]any{
							alSym("fix-word"),
							[]any{
								alSym("shl"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 2}},
									8,
								},
								3,
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 5},
					[]any{
						alSym("let*"),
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
							[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 104},
							[]any{
								alSym("ret"),
								[]any{
									alSym("fix-word"),
									[]any{
										alSym("shl"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
											8,
										},
										3,
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 120}, []any{alSym("=="), alSym("sub"), 152}},
							[]any{
								alSym("ret"),
								[]any{alSym("fix-word"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 8}},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("tailcall"), "rt_w1d_length_sb", alSym("v")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("cur"), alSym("i64"), alSym("w")}, []any{alSym("cnt"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("-"), alSym("cur"), 1}, 7}, 0},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 15},
							},
						},
						[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("cur"), 1}, 7}, 0},
							[]any{alSym("break")},
						},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 15},
							},
						},
						[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("cur"), 1}, 7}, 0},
							[]any{alSym("break")},
						},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 15},
							},
						},
						[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("cur"), 1}, 7}, 0},
							[]any{alSym("break")},
						},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 15},
							},
						},
						[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("cnt"), 3}}},
				},
			},
		},
	}
}

// Part 14 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_b_reverse`, verbatim in template order.
// local
func xaAirRtW1dPolyPart14() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_reverse",
			[]any{[]any{alSym("lst"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_reverse_onto", alSym("lst"), []any{nil}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("c1"), alSym("i64"), []any{alSym("val->i64"), alSym("lst")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("c1"), 1}, 7}, 0},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("t1"),
							alSym("i64"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c1")}, 15},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("t1"), 1}, 7}, 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("hp0"), alSym("i64"), []any{alSym("hp-get")}},
								[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("hp0"), 24}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
								[]any{alSym("tailcall"), "rt_reverse_onto", alSym("lst"), []any{nil}},
							},
							[]any{alSym("hp-set"), alSym("nxt")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("wpp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp0")}}},
								[]any{alSym("store"), alSym("i64"), alSym("wpp"), 0, 6152},
								[]any{
									alSym("store"),
									alSym("val"),
									alSym("wpp"),
									8,
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c1")}, 7},
								},
								[]any{alSym("store"), alSym("i64"), alSym("wpp"), 16, 7},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("hp0"), 1}}},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("t2"),
								alSym("i64"),
								[]any{
									alSym("val->i64"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("t1")}, 15},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("t2"), 1}, 7}, 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("hp0"), alSym("i64"), []any{alSym("hp-get")}},
									[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("hp0"), 48}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("nxt"), []any{alSym("hl-get")}},
									[]any{alSym("tailcall"), "rt_reverse_onto", alSym("lst"), []any{nil}},
								},
								[]any{alSym("hp-set"), alSym("nxt")},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("wpp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp0")}}},
									[]any{alSym("store"), alSym("i64"), alSym("wpp"), 0, 6152},
									[]any{
										alSym("store"),
										alSym("val"),
										alSym("wpp"),
										8,
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c1")}, 7},
									},
									[]any{alSym("store"), alSym("i64"), alSym("wpp"), 16, 7},
									[]any{alSym("store"), alSym("i64"), alSym("wpp"), 24, 6152},
									[]any{
										alSym("store"),
										alSym("val"),
										alSym("wpp"),
										32,
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("t1")}, 7},
									},
									[]any{alSym("store"), alSym("i64"), alSym("wpp"), 40, []any{alSym("+"), alSym("hp0"), 1}},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("hp0"), 25}}},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("hp0"), alSym("i64"), []any{alSym("hp-get")}},
								[]any{alSym("lim"), alSym("i64"), []any{alSym("hl-get")}},
								[]any{alSym("wp"), alSym("i64"), []any{alSym("+"), alSym("hp0"), 48}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("wp"), alSym("lim")},
								[]any{alSym("tailcall"), "rt_reverse_onto", alSym("lst"), []any{nil}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("wpp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp0")}},
									[]any{alSym("hdr"), alSym("i64"), 6152},
								},
								[]any{alSym("store"), alSym("i64"), alSym("wpp"), 0, alSym("hdr")},
								[]any{
									alSym("store"),
									alSym("val"),
									alSym("wpp"),
									8,
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c1")}, 7},
								},
								[]any{alSym("store"), alSym("i64"), alSym("wpp"), 16, 7},
								[]any{alSym("store"), alSym("i64"), alSym("wpp"), 24, alSym("hdr")},
								[]any{
									alSym("store"),
									alSym("val"),
									alSym("wpp"),
									32,
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("t1")}, 7},
								},
								[]any{alSym("store"), alSym("i64"), alSym("wpp"), 40, []any{alSym("+"), alSym("hp0"), 1}},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("c"), alSym("i64"), alSym("t2")}},
									[]any{
										alSym("while"),
										[]any{alSym("u<="), []any{alSym("+"), alSym("wp"), 96}, alSym("lim")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("w"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("wp")}},
												[]any{
													alSym("cn1"),
													alSym("i64"),
													[]any{
														alSym("val->i64"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c")}, 15},
													},
												},
												[]any{
													alSym("v0"),
													alSym("val"),
													[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c")}, 7},
												},
											},
											[]any{alSym("store"), alSym("i64"), alSym("w"), 0, alSym("hdr")},
											[]any{alSym("store"), alSym("val"), alSym("w"), 8, alSym("v0")},
											[]any{alSym("store"), alSym("i64"), alSym("w"), 16, []any{alSym("-"), alSym("wp"), 23}},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("cn1"), 1}, 7}, 0},
												[]any{
													alSym("progn"),
													[]any{alSym("hp-set"), []any{alSym("+"), alSym("wp"), 24}},
													[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("wp"), 1}}},
												},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("cn2"),
														alSym("i64"),
														[]any{
															alSym("val->i64"),
															[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cn1")}, 15},
														},
													},
													[]any{
														alSym("v1"),
														alSym("val"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cn1")}, 7},
													},
												},
												[]any{alSym("store"), alSym("i64"), alSym("w"), 24, alSym("hdr")},
												[]any{alSym("store"), alSym("val"), alSym("w"), 32, alSym("v1")},
												[]any{alSym("store"), alSym("i64"), alSym("w"), 40, []any{alSym("+"), alSym("wp"), 1}},
												[]any{
													alSym("if"),
													[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("cn2"), 1}, 7}, 0},
													[]any{
														alSym("progn"),
														[]any{alSym("hp-set"), []any{alSym("+"), alSym("wp"), 48}},
														[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("wp"), 25}}},
													},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("cn3"),
															alSym("i64"),
															[]any{
																alSym("val->i64"),
																[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cn2")}, 15},
															},
														},
														[]any{
															alSym("v2"),
															alSym("val"),
															[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cn2")}, 7},
														},
													},
													[]any{alSym("store"), alSym("i64"), alSym("w"), 48, alSym("hdr")},
													[]any{alSym("store"), alSym("val"), alSym("w"), 56, alSym("v2")},
													[]any{alSym("store"), alSym("i64"), alSym("w"), 64, []any{alSym("+"), alSym("wp"), 25}},
													[]any{
														alSym("if"),
														[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("cn3"), 1}, 7}, 0},
														[]any{
															alSym("progn"),
															[]any{alSym("hp-set"), []any{alSym("+"), alSym("wp"), 72}},
															[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("wp"), 49}}},
														},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("cn4"),
																alSym("i64"),
																[]any{
																	alSym("val->i64"),
																	[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cn3")}, 15},
																},
															},
															[]any{
																alSym("v3"),
																alSym("val"),
																[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cn3")}, 7},
															},
														},
														[]any{alSym("store"), alSym("i64"), alSym("w"), 72, alSym("hdr")},
														[]any{alSym("store"), alSym("val"), alSym("w"), 80, alSym("v3")},
														[]any{alSym("store"), alSym("i64"), alSym("w"), 88, []any{alSym("+"), alSym("wp"), 49}},
														[]any{alSym("set!"), alSym("wp"), []any{alSym("+"), alSym("wp"), 96}},
														[]any{alSym("set!"), alSym("c"), alSym("cn4")},
														[]any{
															alSym("if"),
															[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("c"), 1}, 7}, 0},
															[]any{
																alSym("progn"),
																[]any{alSym("hp-set"), alSym("wp")},
																[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("-"), alSym("wp"), 23}}},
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
											alSym("let"),
											[]any{[]any{alSym("nxt1"), alSym("i64"), []any{alSym("+"), alSym("wp"), 24}}},
											[]any{
												alSym("if"),
												[]any{alSym("u>"), alSym("nxt1"), alSym("lim")},
												[]any{
													alSym("progn"),
													[]any{alSym("hp-set"), alSym("wp")},
													[]any{
														alSym("tailcall"),
														"rt_reverse_onto",
														[]any{alSym("i64->val"), alSym("c")},
														[]any{alSym("i64->val"), []any{alSym("-"), alSym("wp"), 23}},
													},
												},
											},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("w"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("wp")}},
													[]any{
														alSym("cn"),
														alSym("i64"),
														[]any{
															alSym("val->i64"),
															[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c")}, 15},
														},
													},
													[]any{
														alSym("v"),
														alSym("val"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("c")}, 7},
													},
												},
												[]any{alSym("store"), alSym("i64"), alSym("w"), 0, alSym("hdr")},
												[]any{alSym("store"), alSym("val"), alSym("w"), 8, alSym("v")},
												[]any{alSym("store"), alSym("i64"), alSym("w"), 16, []any{alSym("-"), alSym("wp"), 23}},
												[]any{alSym("set!"), alSym("wp"), alSym("nxt1")},
												[]any{alSym("set!"), alSym("c"), alSym("cn")},
												[]any{
													alSym("if"),
													[]any{alSym("!="), []any{alSym("and"), []any{alSym("-"), alSym("c"), 1}, 7}, 0},
													[]any{
														alSym("progn"),
														[]any{alSym("hp-set"), alSym("wp")},
														[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("-"), alSym("wp"), 23}}},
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

// Part 15 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_w1d_big_to_str` .. `rt_w1d_quote_bytes` (2 routines), verbatim in template order.
// local
func xaAirRtW1dPolyPart15() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_big_to_str",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("nl"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("x")}, 6}},
							16,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<="), alSym("nl"), 0},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("max_dig"), alSym("i64"), []any{alSym("+"), []any{alSym("*"), alSym("nl"), 10}, 2}},
						[]any{
							alSym("wstr"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("nl"), 256},
								[]any{alSym("call"), "rt_str_alloc", []any{alSym("shl"), alSym("nl"), 2}},
								[]any{nil},
							},
						},
						[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("max_dig")}},
						[]any{
							alSym("sbuf"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("nl"), 256},
								[]any{alSym("ptr->i64"), []any{alSym("alloca"), 1024}},
								0,
							},
						},
						[]any{
							alSym("wbuf_i"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("nl"), 256},
								alSym("sbuf"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("wstr")}, 2}, 16},
							},
						},
						[]any{alSym("src_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("x")}, 6}},
						[]any{
							alSym("sign2"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("src_i")}, 8},
						},
						[]any{alSym("wp"), alSym("i64"), alSym("max_dig")},
						[]any{alSym("rem_nl"), alSym("i64"), alSym("nl")},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("rem_nl")},
						[]any{
							alSym("storex"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("wbuf_i")},
							alSym("i"),
							4,
							0,
							[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("src_i")}, alSym("i"), 4, 24},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("rem_nl"), 0},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("rem_nl"), 64},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("shr"), alSym("rem_nl"), 5}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("rem"), alSym("i64"), 0},
								[]any{alSym("k"), alSym("i64"), []any{alSym("-"), alSym("rem_nl"), 1}},
							},
							[]any{
								alSym("while"),
								[]any{alSym(">="), alSym("k"), 0},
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
													[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("wbuf_i")}, alSym("k"), 4, 0},
												},
											},
										},
										[]any{alSym("q"), alSym("i64"), []any{alSym("udiv"), alSym("cur"), 10}},
									},
									[]any{alSym("set!"), alSym("rem"), []any{alSym("urem"), alSym("cur"), 10}},
									[]any{
										alSym("storex"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("wbuf_i")},
										alSym("k"),
										4,
										0,
										[]any{alSym("trunc"), alSym("i32"), alSym("q")},
									},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
							},
							[]any{
								alSym("while"),
								[]any{
									alSym("and"),
									[]any{alSym(">"), alSym("rem_nl"), 0},
									[]any{
										alSym("=="),
										[]any{
											alSym("loadx"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), alSym("wbuf_i")},
											[]any{alSym("-"), alSym("rem_nl"), 1},
											4,
											0,
										},
										0,
									},
								},
								[]any{alSym("set!"), alSym("rem_nl"), []any{alSym("-"), alSym("rem_nl"), 1}},
							},
							[]any{alSym("set!"), alSym("wp"), []any{alSym("-"), alSym("wp"), 1}},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
								},
								alSym("wp"),
								[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), alSym("rem"), 48}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("sign2"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("wp"), []any{alSym("-"), alSym("wp"), 1}},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
								},
								alSym("wp"),
								[]any{alSym("trunc"), alSym("i8"), 45},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("dlen"), alSym("i64"), []any{alSym("-"), alSym("max_dig"), alSym("wp")}},
							[]any{alSym("res"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("dlen")}},
							[]any{alSym("ro"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("res")}, 2}},
							[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
						},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ro"), 16}},
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("oo"), 16}, alSym("wp")}},
							alSym("dlen"),
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_quote_bytes",
			[]any{[]any{alSym("s_or_sl"), alSym("val")}, []any{alSym("is_slice"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("is_slice"), 0},
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s_or_sl")}, 2}},
								8,
							},
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s_or_sl")}, 5}},
								24,
							},
						},
					},
					[]any{alSym("extra"), alSym("i64"), 2},
					[]any{alSym("src0"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("is_slice"), 0},
					[]any{
						alSym("set!"),
						alSym("src0"),
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s_or_sl")}, 2}, 16},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s_or_sl")}, 5}},
							},
							[]any{alSym("bs"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 8}},
						},
						[]any{
							alSym("set!"),
							alSym("src0"),
							[]any{
								alSym("+"),
								[]any{alSym("-"), []any{alSym("val->i64"), alSym("bs")}, 2},
								[]any{alSym("+"), 16, []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("p0"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("src0")}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("slen")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("c"),
									alSym("i64"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p0"), alSym("i")}},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("c"), 34},
									[]any{alSym("=="), alSym("c"), 92},
									[]any{alSym("=="), alSym("c"), 10},
									[]any{alSym("=="), alSym("c"), 9},
									[]any{alSym("=="), alSym("c"), 13},
								},
								[]any{alSym("set!"), alSym("extra"), []any{alSym("+"), alSym("extra"), 1}},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{alSym("call"), "rt_str_alloc", []any{alSym("+"), alSym("slen"), alSym("extra")}},
						},
						[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
						[]any{alSym("src1"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("is_slice"), 0},
						[]any{
							alSym("set!"),
							alSym("src1"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s_or_sl")}, 2}, 16},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s_or_sl")}, 5}},
								},
								[]any{alSym("bs"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("sp"), 8}},
							},
							[]any{
								alSym("set!"),
								alSym("src1"),
								[]any{
									alSym("+"),
									[]any{alSym("-"), []any{alSym("val->i64"), alSym("bs")}, 2},
									[]any{alSym("+"), 16, []any{alSym("load"), alSym("i64"), alSym("sp"), 16}},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("p1"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("src1")}},
							[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("oo"), 16}}},
							[]any{alSym("wp"), alSym("i64"), 1},
							[]any{alSym("j"), alSym("i64"), 0},
						},
						[]any{alSym("store"), alSym("i8"), alSym("op"), 0, []any{alSym("trunc"), alSym("i8"), 34}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), alSym("slen")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("c"),
										alSym("i64"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p1"), alSym("j")}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("c"), 34}, []any{alSym("=="), alSym("c"), 92}},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i8"),
											alSym("op"),
											alSym("wp"),
											[]any{alSym("trunc"), alSym("i8"), 92},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											alSym("op"),
											[]any{alSym("+"), alSym("wp"), 1},
											[]any{alSym("trunc"), alSym("i8"), alSym("c")},
										},
										[]any{alSym("set!"), alSym("wp"), []any{alSym("+"), alSym("wp"), 2}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("c"), 10},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("op"),
												alSym("wp"),
												[]any{alSym("trunc"), alSym("i8"), 92},
											},
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("op"),
												[]any{alSym("+"), alSym("wp"), 1},
												[]any{alSym("trunc"), alSym("i8"), 110},
											},
											[]any{alSym("set!"), alSym("wp"), []any{alSym("+"), alSym("wp"), 2}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("c"), 9},
											[]any{
												alSym("progn"),
												[]any{
													alSym("store"),
													alSym("i8"),
													alSym("op"),
													alSym("wp"),
													[]any{alSym("trunc"), alSym("i8"), 92},
												},
												[]any{
													alSym("store"),
													alSym("i8"),
													alSym("op"),
													[]any{alSym("+"), alSym("wp"), 1},
													[]any{alSym("trunc"), alSym("i8"), 116},
												},
												[]any{alSym("set!"), alSym("wp"), []any{alSym("+"), alSym("wp"), 2}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("c"), 13},
												[]any{
													alSym("progn"),
													[]any{
														alSym("store"),
														alSym("i8"),
														alSym("op"),
														alSym("wp"),
														[]any{alSym("trunc"), alSym("i8"), 92},
													},
													[]any{
														alSym("store"),
														alSym("i8"),
														alSym("op"),
														[]any{alSym("+"), alSym("wp"), 1},
														[]any{alSym("trunc"), alSym("i8"), 114},
													},
													[]any{alSym("set!"), alSym("wp"), []any{alSym("+"), alSym("wp"), 2}},
												},
												[]any{
													alSym("progn"),
													[]any{
														alSym("store"),
														alSym("i8"),
														alSym("op"),
														alSym("wp"),
														[]any{alSym("trunc"), alSym("i8"), alSym("c")},
													},
													[]any{alSym("set!"), alSym("wp"), []any{alSym("+"), alSym("wp"), 1}},
												},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("op"),
							alSym("wp"),
							[]any{alSym("trunc"), alSym("i8"), 34},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// Part 16 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_w1d_fmt_sym` .. `rt_w1d_join_rev_chunks` (3 routines), verbatim in template order.
// local
func xaAirRtW1dPolyPart16() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_fmt_sym",
			[]any{[]any{alSym("sym"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("sn"), alSym("val"), []any{alSym("call"), "rt_b_symbol_to_string", alSym("sym")}},
					[]any{alSym("os"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("sn")}, 2}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("os")}, 8},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("slen"), 0},
					[]any{
						alSym("ret"),
						[]any{
							alSym("call"),
							"rt_str_append2",
							[]any{alSym("data"), "rt_d_fmt_bar"},
							[]any{alSym("data"), "rt_d_fmt_bar"},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("sp_i"), alSym("i64"), []any{alSym("+"), alSym("os"), 16}},
						[]any{
							alSym("lut_i"),
							alSym("i64"),
							[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_lut_delim"}},
						},
						[]any{alSym("needs_bar"), alSym("i64"), 0},
						[]any{alSym("esc_extra"), alSym("i64"), 0},
						[]any{
							alSym("c0"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sp_i")}, 0},
							},
						},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("c0"), 35},
						[]any{alSym("set!"), alSym("needs_bar"), 1},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("=="), alSym("slen"), 1}, []any{alSym("=="), alSym("c0"), 46}},
						[]any{alSym("set!"), alSym("needs_bar"), 1},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("slen"), 3},
							[]any{alSym("=="), alSym("c0"), 110},
							[]any{
								alSym("=="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sp_i")}, 1},
								},
								105,
							},
							[]any{
								alSym("=="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sp_i")}, 2},
								},
								108,
							},
						},
						[]any{alSym("set!"), alSym("needs_bar"), 1},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("slen")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("c"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sp_i")}, alSym("i")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("c"), 124}, []any{alSym("=="), alSym("c"), 92}},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("needs_bar"), 1},
									[]any{alSym("set!"), alSym("esc_extra"), []any{alSym("+"), alSym("esc_extra"), 1}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("!="),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("lut_i")}, alSym("c")},
											},
											0,
										},
										[]any{alSym("and"), []any{alSym(">="), alSym("c"), 65}, []any{alSym("<="), alSym("c"), 90}},
									},
									[]any{alSym("set!"), alSym("needs_bar"), 1},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("needs_bar"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("k0"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym("=="), alSym("c0"), 45}, []any{alSym(">"), alSym("slen"), 1}},
										1,
										0,
									},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("k0"), alSym("slen")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("dk"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sp_i")}, alSym("k0")},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("<"), alSym("dk"), 48}, []any{alSym(">"), alSym("dk"), 57}},
										[]any{alSym("break")},
									},
								},
								[]any{alSym("set!"), alSym("k0"), []any{alSym("+"), alSym("k0"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("k0"), alSym("slen")},
								[]any{alSym("set!"), alSym("needs_bar"), 1},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("p1"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym("or"), []any{alSym("=="), alSym("c0"), 45}, []any{alSym("=="), alSym("c0"), 43}},
												1,
												0,
											},
										},
										[]any{alSym("e1"), alSym("i64"), 0},
									},
									[]any{alSym("set!"), alSym("e1"), alSym("p1")},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("e1"), alSym("slen")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("d1"),
													alSym("i64"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sp_i")}, alSym("e1")},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("or"), []any{alSym("<"), alSym("d1"), 48}, []any{alSym(">"), alSym("d1"), 57}},
												[]any{alSym("break")},
											},
										},
										[]any{alSym("set!"), alSym("e1"), []any{alSym("+"), alSym("e1"), 1}},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("e1"), alSym("p1")},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("e2"), alSym("i64"), alSym("e1")},
												[]any{alSym("has_dot"), alSym("i64"), 0},
												[]any{alSym("bad_dot"), alSym("i64"), 0},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("<"), alSym("e1"), alSym("slen")},
													[]any{
														alSym("=="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sp_i")}, alSym("e1")},
														},
														46,
													},
												},
												[]any{
													alSym("progn"),
													[]any{alSym("set!"), alSym("e2"), []any{alSym("+"), alSym("e1"), 1}},
													[]any{
														alSym("while"),
														[]any{alSym("<"), alSym("e2"), alSym("slen")},
														[]any{
															alSym("let"),
															[]any{
																[]any{
																	alSym("d2"),
																	alSym("i64"),
																	[]any{
																		alSym("zext"),
																		alSym("i64"),
																		[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sp_i")}, alSym("e2")},
																	},
																},
															},
															[]any{
																alSym("if"),
																[]any{alSym("or"), []any{alSym("<"), alSym("d2"), 48}, []any{alSym(">"), alSym("d2"), 57}},
																[]any{alSym("break")},
															},
														},
														[]any{alSym("set!"), alSym("e2"), []any{alSym("+"), alSym("e2"), 1}},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("e2"), []any{alSym("+"), alSym("e1"), 1}},
														[]any{alSym("set!"), alSym("bad_dot"), 1},
														[]any{alSym("set!"), alSym("has_dot"), 1},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("bad_dot"), 0},
												[]any{
													alSym("let"),
													[]any{[]any{alSym("e3"), alSym("i64"), alSym("e2")}, []any{alSym("has_exp"), alSym("i64"), 0}},
													[]any{
														alSym("if"),
														[]any{alSym("<"), alSym("e2"), alSym("slen")},
														[]any{
															alSym("let"),
															[]any{
																[]any{
																	alSym("ce"),
																	alSym("i64"),
																	[]any{
																		alSym("zext"),
																		alSym("i64"),
																		[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sp_i")}, alSym("e2")},
																	},
																},
															},
															[]any{
																alSym("if"),
																[]any{alSym("or"), []any{alSym("=="), alSym("ce"), 101}, []any{alSym("=="), alSym("ce"), 69}},
																[]any{
																	alSym("let"),
																	[]any{[]any{alSym("j"), alSym("i64"), []any{alSym("+"), alSym("e2"), 1}}},
																	[]any{
																		alSym("if"),
																		[]any{alSym("<"), alSym("j"), alSym("slen")},
																		[]any{
																			alSym("let"),
																			[]any{
																				[]any{
																					alSym("cs"),
																					alSym("i64"),
																					[]any{
																						alSym("zext"),
																						alSym("i64"),
																						[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sp_i")}, alSym("j")},
																					},
																				},
																			},
																			[]any{
																				alSym("if"),
																				[]any{alSym("or"), []any{alSym("=="), alSym("cs"), 45}, []any{alSym("=="), alSym("cs"), 43}},
																				[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
																			},
																		},
																	},
																	[]any{alSym("set!"), alSym("e3"), alSym("j")},
																	[]any{
																		alSym("while"),
																		[]any{alSym("<"), alSym("e3"), alSym("slen")},
																		[]any{
																			alSym("let"),
																			[]any{
																				[]any{
																					alSym("d3"),
																					alSym("i64"),
																					[]any{
																						alSym("zext"),
																						alSym("i64"),
																						[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sp_i")}, alSym("e3")},
																					},
																				},
																			},
																			[]any{
																				alSym("if"),
																				[]any{alSym("or"), []any{alSym("<"), alSym("d3"), 48}, []any{alSym(">"), alSym("d3"), 57}},
																				[]any{alSym("break")},
																			},
																		},
																		[]any{alSym("set!"), alSym("e3"), []any{alSym("+"), alSym("e3"), 1}},
																	},
																	[]any{
																		alSym("if"),
																		[]any{alSym(">"), alSym("e3"), alSym("j")},
																		[]any{alSym("set!"), alSym("has_exp"), 1},
																		[]any{alSym("set!"), alSym("e3"), -1},
																	},
																},
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("and"),
															[]any{alSym("=="), alSym("e3"), alSym("slen")},
															[]any{
																alSym("or"),
																[]any{alSym("!="), alSym("has_dot"), 0},
																[]any{alSym("!="), alSym("has_exp"), 0},
															},
														},
														[]any{alSym("set!"), alSym("needs_bar"), 1},
													},
												},
											},
										},
									},
								},
							},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("needs_bar"), 0}, []any{alSym("ret"), alSym("sn")}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{
									alSym("call"),
									"rt_str_alloc",
									[]any{alSym("+"), []any{alSym("+"), alSym("slen"), alSym("esc_extra")}, 2},
								},
							},
							[]any{
								alSym("sp2"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("sn")}, 2}, 16},
							},
							[]any{
								alSym("op2"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
							},
							[]any{alSym("wp"), alSym("i64"), 1},
							[]any{alSym("j"), alSym("i64"), 0},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("op2")},
							0,
							[]any{alSym("trunc"), alSym("i8"), 124},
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
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sp2")}, alSym("j")},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("c"), 124}, []any{alSym("=="), alSym("c"), 92}},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("op2")},
											alSym("wp"),
											[]any{alSym("trunc"), alSym("i8"), 92},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("op2")},
											[]any{alSym("+"), alSym("wp"), 1},
											[]any{alSym("trunc"), alSym("i8"), alSym("c")},
										},
										[]any{alSym("set!"), alSym("wp"), []any{alSym("+"), alSym("wp"), 2}},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("op2")},
											alSym("wp"),
											[]any{alSym("trunc"), alSym("i8"), alSym("c")},
										},
										[]any{alSym("set!"), alSym("wp"), []any{alSym("+"), alSym("wp"), 1}},
									},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("op2")},
							alSym("wp"),
							[]any{alSym("trunc"), alSym("i8"), 124},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_fmt_tag_len",
			[]any{[]any{alSym("pfx"), alSym("val")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ns"), alSym("val"), []any{alSym("call"), "rt_w1d_u64_to_str", alSym("n")}},
					[]any{
						alSym("s1"),
						alSym("val"),
						[]any{alSym("call"), "rt_str_append2", alSym("pfx"), alSym("ns")},
					},
				},
				[]any{alSym("tailcall"), "rt_str_append2", alSym("s1"), []any{alSym("data"), "rt_d_fmt_gt"}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_join_rev_chunks",
			[]any{[]any{alSym("rchunks"), alSym("val")}, []any{alSym("tot_len"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("tot_len"), 0},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("tot_len")}},
					[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
					[]any{alSym("pos"), alSym("i64"), alSym("tot_len")},
					[]any{alSym("cur"), alSym("val"), alSym("rchunks")},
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
							[]any{alSym("s"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 8}},
							[]any{alSym("tl"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 16}},
							[]any{alSym("os"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
							[]any{
								alSym("slen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("os")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("slen"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("pos"), []any{alSym("-"), alSym("pos"), alSym("slen")}},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("oo"), 16}, alSym("pos")}},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("os"), 16}},
									alSym("slen"),
								},
							},
						},
						[]any{alSym("set!"), alSym("cur"), alSym("tl")},
					},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
	}
}

// Part 17 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_w1d_fmt_list`, verbatim in template order.
// local
func xaAirRtW1dPolyPart17() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_fmt_list",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("stk"),
						alSym("val"),
						[]any{
							alSym("call"),
							"rt_b_cons",
							[]any{alSym("call"), "rt_b_cons", []any{alSym("fix-word"), 8}, alSym("x")},
							[]any{nil},
						},
					},
					[]any{alSym("out"), alSym("val"), []any{nil}},
					[]any{alSym("tot"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("stk")}, 7}, 1},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("ent"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("stk")}, 1}},
									8,
								},
							},
							[]any{
								alSym("rest"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("stk")}, 1}},
									16,
								},
							},
							[]any{
								alSym("tag"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ent")}, 1}},
									8,
								},
							},
							[]any{
								alSym("item"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ent")}, 1}},
									16,
								},
							},
						},
						[]any{alSym("set!"), alSym("stk"), alSym("rest")},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tag"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("out"),
									[]any{alSym("call"), "rt_b_cons", alSym("item"), alSym("out")},
								},
								[]any{
									alSym("set!"),
									alSym("tot"),
									[]any{
										alSym("+"),
										alSym("tot"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("item")}, 2}},
											8,
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("item")}, 7}, 1},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_w1d_fmt_inner", alSym("item")}}},
									[]any{alSym("set!"), alSym("out"), []any{alSym("call"), "rt_b_cons", alSym("s"), alSym("out")}},
									[]any{
										alSym("set!"),
										alSym("tot"),
										[]any{
											alSym("+"),
											alSym("tot"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
												8,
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
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("item")}, 1}},
												8,
											},
										},
										[]any{
											alSym("tl"),
											alSym("val"),
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("item")}, 1}},
												16,
											},
										},
										[]any{alSym("isq"), alSym("i64"), 0},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("hd")}, 7}, 3},
											[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("tl")}, 7}, 1},
											[]any{
												alSym("=="),
												[]any{
													alSym("val->i64"),
													[]any{
														alSym("load"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("tl")}, 1}},
														16,
													},
												},
												7,
											},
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
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hd")}, 3}},
														8,
													},
												},
												[]any{alSym("sn_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("sn")}, 2}},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{
														alSym("=="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sn_i")}, 8},
														5,
													},
													[]any{
														alSym("=="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i8"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sn_i"), 16}},
																0,
															},
														},
														113,
													},
													[]any{
														alSym("=="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i8"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sn_i"), 16}},
																1,
															},
														},
														117,
													},
													[]any{
														alSym("=="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i8"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sn_i"), 16}},
																2,
															},
														},
														111,
													},
													[]any{
														alSym("=="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i8"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sn_i"), 16}},
																3,
															},
														},
														116,
													},
													[]any{
														alSym("=="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i8"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sn_i"), 16}},
																4,
															},
														},
														101,
													},
												},
												[]any{alSym("set!"), alSym("isq"), 1},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("isq"), 1},
										[]any{
											alSym("progn"),
											[]any{
												alSym("set!"),
												alSym("out"),
												[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_fmt_squote"}, alSym("out")},
											},
											[]any{alSym("set!"), alSym("tot"), []any{alSym("+"), alSym("tot"), 1}},
											[]any{
												alSym("set!"),
												alSym("stk"),
												[]any{
													alSym("call"),
													"rt_b_cons",
													[]any{
														alSym("call"),
														"rt_b_cons",
														[]any{alSym("fix-word"), 8},
														[]any{
															alSym("load"),
															alSym("val"),
															[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("tl")}, 1}},
															8,
														},
													},
													alSym("stk"),
												},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("rl"), alSym("val"), []any{nil}},
												[]any{alSym("cur"), alSym("val"), alSym("item")},
												[]any{alSym("fst"), alSym("i64"), 1},
											},
											[]any{
												alSym("set!"),
												alSym("out"),
												[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_lparen"}, alSym("out")},
											},
											[]any{alSym("set!"), alSym("tot"), []any{alSym("+"), alSym("tot"), 1}},
											[]any{
												alSym("while"),
												[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
												[]any{
													alSym("let"),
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
													},
													[]any{alSym("set!"), alSym("rl"), []any{alSym("call"), "rt_b_cons", alSym("el"), alSym("rl")}},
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
												alSym("set!"),
												alSym("stk"),
												[]any{
													alSym("call"),
													"rt_b_cons",
													[]any{
														alSym("call"),
														"rt_b_cons",
														[]any{alSym("fix-word"), 0},
														[]any{alSym("data"), "rt_d_rparen"},
													},
													alSym("stk"),
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur")}, 7},
												[]any{
													alSym("progn"),
													[]any{
														alSym("set!"),
														alSym("stk"),
														[]any{
															alSym("call"),
															"rt_b_cons",
															[]any{alSym("call"), "rt_b_cons", []any{alSym("fix-word"), 8}, alSym("cur")},
															alSym("stk"),
														},
													},
													[]any{
														alSym("set!"),
														alSym("stk"),
														[]any{
															alSym("call"),
															"rt_b_cons",
															[]any{alSym("call"), "rt_b_cons", []any{alSym("fix-word"), 0}, []any{alSym("data"), "rt_d_dot"}},
															alSym("stk"),
														},
													},
												},
											},
											[]any{
												alSym("while"),
												[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("rl")}, 7}, 1},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("fst"), 0},
													[]any{
														alSym("set!"),
														alSym("stk"),
														[]any{
															alSym("call"),
															"rt_b_cons",
															[]any{alSym("call"), "rt_b_cons", []any{alSym("fix-word"), 0}, []any{alSym("data"), "rt_d_sp"}},
															alSym("stk"),
														},
													},
												},
												[]any{
													alSym("set!"),
													alSym("stk"),
													[]any{
														alSym("call"),
														"rt_b_cons",
														[]any{
															alSym("call"),
															"rt_b_cons",
															[]any{alSym("fix-word"), 8},
															[]any{
																alSym("load"),
																alSym("val"),
																[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("rl")}, 1}},
																8,
															},
														},
														alSym("stk"),
													},
												},
												[]any{alSym("set!"), alSym("fst"), 0},
												[]any{
													alSym("set!"),
													alSym("rl"),
													[]any{
														alSym("load"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("rl")}, 1}},
														16,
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
				[]any{alSym("tailcall"), "rt_w1d_join_rev_chunks", alSym("out"), alSym("tot")},
			},
		},
	}
}

// Part 18 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
// `rt_w1d_fmt_inner` .. `rt_b_sym` (4 routines), verbatim in template order.
// local
func xaAirRtW1dPolyPart18() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_fmt_inner",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("w"), 7},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_nil"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("w"), []any{alSym("val->i64"), []any{alSym("true")}}},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_t"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 0},
					[]any{alSym("tailcall"), "rt_b_number_to_string", alSym("x")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 6},
					[]any{alSym("tailcall"), "rt_b_number_to_string", alSym("x")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 2},
					[]any{alSym("tailcall"), "rt_w1d_quote_bytes", alSym("x"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 3},
					[]any{alSym("tailcall"), "rt_w1d_fmt_sym", alSym("x")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 4},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_clo_str"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 1},
					[]any{alSym("tailcall"), "rt_w1d_fmt_list", alSym("x")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 5},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("op_i"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}},
							[]any{
								alSym("hdr"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("op_i")}, 0},
							},
							[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 216},
							[]any{alSym("ret"), []any{alSym("call-rt"), "rt_b_f64_to_str", alSym("x")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 200},
							[]any{alSym("tailcall"), "rt_w1d_quote_bytes", alSym("x"), 1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 168},
							[]any{
								alSym("tailcall"),
								"rt_w1d_fmt_tag_len",
								[]any{alSym("data"), "rt_d_fmt_map_pfx"},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("op_i")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 136},
							[]any{
								alSym("tailcall"),
								"rt_w1d_fmt_tag_len",
								[]any{alSym("data"), "rt_d_fmt_i64v_pfx"},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("op_i")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 56},
							[]any{
								alSym("tailcall"),
								"rt_w1d_fmt_tag_len",
								[]any{alSym("data"), "rt_d_fmt_f64v_pfx"},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("op_i")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 88},
							[]any{
								alSym("tailcall"),
								"rt_w1d_fmt_tag_len",
								[]any{alSym("data"), "rt_d_fmt_f32v_pfx"},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("op_i")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 184},
							[]any{
								alSym("tailcall"),
								"rt_w1d_fmt_tag_len",
								[]any{alSym("data"), "rt_d_fmt_i32v_pfx"},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("op_i")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 248},
							[]any{
								alSym("tailcall"),
								"rt_w1d_fmt_tag_len",
								[]any{alSym("data"), "rt_d_fmt_u8v_pfx"},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("op_i")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 176},
							[]any{alSym("ret"), []any{alSym("data"), "rt_d_fmt_fut"}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 64},
							[]any{
								alSym("tailcall"),
								"rt_w1d_fmt_tag_len",
								[]any{alSym("data"), "rt_d_fmt_eb_pfx"},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("op_i")}, 24},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 96},
							[]any{alSym("ret"), []any{alSym("data"), "rt_d_fmt_mb"}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 72},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("pv"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("op_i")}, 8},
									},
									[]any{
										alSym("ns"),
										alSym("val"),
										[]any{alSym("call"), "rt_w1d_u64_to_str", []any{alSym("shr"), alSym("pv"), 32}},
									},
									[]any{
										alSym("ls"),
										alSym("val"),
										[]any{alSym("call"), "rt_w1d_u64_to_str", []any{alSym("and"), alSym("pv"), 4294967295}},
									},
									[]any{
										alSym("s1"),
										alSym("val"),
										[]any{alSym("call"), "rt_str_append2", []any{alSym("data"), "rt_d_fmt_pid_pfx"}, alSym("ns")},
									},
									[]any{
										alSym("s2"),
										alSym("val"),
										[]any{alSym("call"), "rt_str_append2", alSym("s1"), []any{alSym("data"), "rt_d_fmt_dotch"}},
									},
									[]any{
										alSym("s3"),
										alSym("val"),
										[]any{alSym("call"), "rt_str_append2", alSym("s2"), alSym("ls")},
									},
								},
								[]any{alSym("tailcall"), "rt_str_append2", alSym("s3"), []any{alSym("data"), "rt_d_fmt_gt"}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 104},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("n"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("op_i")}, 8},
									},
									[]any{
										alSym("rchunks"),
										alSym("val"),
										[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_vec_open"}, []any{nil}},
									},
									[]any{alSym("tot"), alSym("i64"), 2},
									[]any{alSym("i"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("n")},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("i"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("set!"),
												alSym("rchunks"),
												[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_sp"}, alSym("rchunks")},
											},
											[]any{alSym("set!"), alSym("tot"), []any{alSym("+"), alSym("tot"), 1}},
										},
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
													[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("x")}, 5}},
													alSym("i"),
													8,
													16,
												},
											},
											[]any{alSym("es"), alSym("val"), []any{alSym("call"), "rt_b_format_sexp", alSym("el")}},
										},
										[]any{
											alSym("set!"),
											alSym("rchunks"),
											[]any{alSym("call"), "rt_b_cons", alSym("es"), alSym("rchunks")},
										},
										[]any{
											alSym("set!"),
											alSym("tot"),
											[]any{
												alSym("+"),
												alSym("tot"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("es")}, 2}},
													8,
												},
											},
										},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
									},
								},
								[]any{
									alSym("set!"),
									alSym("rchunks"),
									[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_rparen"}, alSym("rchunks")},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_join_rev_chunks",
									alSym("rchunks"),
									[]any{alSym("+"), alSym("tot"), 1},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 120}, []any{alSym("=="), alSym("sub"), 152}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("n"),
										alSym("i64"),
										[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 8}, 3},
									},
									[]any{
										alSym("rchunks"),
										alSym("val"),
										[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_vec_open"}, []any{nil}},
									},
									[]any{alSym("tot"), alSym("i64"), 2},
									[]any{alSym("i"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("n")},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("i"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("set!"),
												alSym("rchunks"),
												[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_sp"}, alSym("rchunks")},
											},
											[]any{alSym("set!"), alSym("tot"), []any{alSym("+"), alSym("tot"), 1}},
										},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("oc"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("x")}, 5}},
											[]any{
												alSym("el"),
												alSym("val"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("i"), 0},
													[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("oc")}, 8},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("sub"), 120},
														[]any{
															alSym("call"),
															"rt_f64_box",
															[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("oc")}, alSym("i"), 8, 8},
														},
														[]any{
															alSym("call"),
															"rt_w1d_i64_to_val",
															[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oc")}, alSym("i"), 8, 8},
														},
													},
												},
											},
											[]any{alSym("es"), alSym("val"), []any{alSym("call"), "rt_b_format_sexp", alSym("el")}},
										},
										[]any{
											alSym("set!"),
											alSym("rchunks"),
											[]any{alSym("call"), "rt_b_cons", alSym("es"), alSym("rchunks")},
										},
										[]any{
											alSym("set!"),
											alSym("tot"),
											[]any{
												alSym("+"),
												alSym("tot"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("es")}, 2}},
													8,
												},
											},
										},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
									},
								},
								[]any{
									alSym("set!"),
									alSym("rchunks"),
									[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_rparen"}, alSym("rchunks")},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_join_rev_chunks",
									alSym("rchunks"),
									[]any{alSym("+"), alSym("tot"), 1},
								},
							},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_obj_str"}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_format_sexp",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("x")}, 7}, 1},
				[]any{alSym("tailcall"), "rt_w1d_fmt_list", alSym("x")},
			},
			[]any{alSym("tailcall"), "rt_w1d_fmt_inner", alSym("x")},
		},
		[]any{
			alSym("routine"),
			"rt_b_str",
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
				[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 2}, []any{alSym("ret"), alSym("x")}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 0},
					[]any{alSym("tailcall"), "rt_b_number_to_string", alSym("x")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 6},
					[]any{alSym("tailcall"), "rt_b_number_to_string", alSym("x")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 3}, []any{alSym("=="), alSym("w"), 7}},
					[]any{alSym("tailcall"), "rt_b_symbol_to_string", alSym("x")},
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
							[]any{alSym("=="), alSym("sub"), 200},
							[]any{alSym("tailcall"), "rt_b_slice_to_string", alSym("x")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 216},
							[]any{alSym("tailcall"), "rt_b_f64_to_str", alSym("x")},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_b_format_sexp", alSym("x")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_sym",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), []any{alSym("val->i64"), alSym("x")}, 7}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 3}, []any{alSym("ret"), alSym("x")}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 2},
					[]any{alSym("tailcall"), "rt_b_string_to_symbol", alSym("x")},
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
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("x")}, 5}},
										0,
									},
									248,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 200},
							[]any{alSym("tailcall"), "rt_b_slice_to_symbol", alSym("x")},
						},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1d_err_expects_val",
					[]any{alSym("data"), "rt_d_ef_sym"},
					[]any{alSym("val->i64"), alSym("x")},
				},
			},
		},
	}
}

// Part 19 of the Group G polymorphic routine bundle: frameless strbuf copy/clear/to-str and sandboxed byte-eq helpers.
// local
func xaAirRtW1dPolyPart19() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_eq_bytes_sb",
			[]any{
				[]any{alSym("b1"), alSym("i64")},
				[]any{alSym("b2"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("shr"), alSym("n"), 6}},
			[]any{
				alSym("tailcall"),
				"rt_w1d_eq_bytes_raw",
				alSym("b1"),
				alSym("n"),
				alSym("b2"),
				alSym("n"),
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_copy_long",
			[]any{
				[]any{alSym("sb"), alSym("val")},
				[]any{alSym("src_i"), alSym("i64")},
				[]any{alSym("dst_i"), alSym("i64")},
				[]any{alSym("count"), alSym("i64")},
				[]any{alSym("new_n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dst_i")}},
					[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("src_i")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), alSym("count"), 2048},
					[]any{
						alSym("impl"),
						[]any{
							alSym("x86-64"),
							[]any{alSym("call-void"), "rt_w1f_u8_copy_avx", alSym("dst_i"), alSym("src_i"), alSym("count")},
						},
						[]any{
							alSym("aarch64"),
							[]any{alSym("call-void"), "rt_w1f_u8_copy_avx", alSym("dst_i"), alSym("src_i"), alSym("count")},
						},
						[]any{alSym("portable"), []any{alSym("memcpy"), alSym("dp"), alSym("sp"), alSym("count")}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("off"), alSym("i64"), 0},
							[]any{alSym("lim"), alSym("i64"), []any{alSym("-"), alSym("count"), 32}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u<"), alSym("off"), alSym("lim")},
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
							alSym("lim"),
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("lim")},
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("dp"),
							[]any{alSym("-"), alSym("count"), 16},
							[]any{
								alSym("vload"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("sp"),
								[]any{alSym("-"), alSym("count"), 16},
							},
						},
					},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("sb")}},
				3,
				alSym("new_n"),
			},
			[]any{alSym("ret"), alSym("sb")},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_to_str_slow",
			[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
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
				alSym("if"),
				[]any{alSym("=="), alSym("n"), 0},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc_any", alSym("n")}},
					[]any{
						alSym("dst"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 14}},
					},
					[]any{
						alSym("src"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("sb")}, 19}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), alSym("n"), 512},
					[]any{alSym("memcpy"), alSym("dst"), alSym("src"), alSym("n")},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("n"), 32},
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
						[]any{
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
					},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_str_fill_long",
			[]any{
				[]any{alSym("dst"), alSym("i64")},
				[]any{alSym("src_i"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("dst"), 16}}},
					[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("src_i")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), alSym("n"), 512},
					[]any{alSym("memcpy"), alSym("dp"), alSym("sp"), alSym("n")},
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
							alSym("lim"),
							[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("lim")},
						},
						[]any{
							alSym("vstore"),
							[]any{alSym("vec"), alSym("i8"), 16},
							alSym("dp"),
							[]any{alSym("-"), alSym("n"), 16},
							[]any{
								alSym("vload"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("sp"),
								[]any{alSym("-"), alSym("n"), 16},
							},
						},
					},
				},
			},
			[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("dst"), 2}}},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_clear_slow",
			[]any{[]any{alSym("sb"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("call"), "rt_w1d_strbuf_writable", alSym("sb")}, 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("sb")}},
						3,
						0,
					},
					[]any{alSym("ret"), alSym("sb")},
				},
			},
			[]any{alSym("tailcall"), "rt_b_strbuf_clear", alSym("sb")},
		},
	}
}

// Part 20 of the Group G polymorphic routine bundle: bounded byte scan (`rt_w1d_bounded_scan`, `rt_b_bytes_find_byte_in`)
// and `rt_w1d_sfind_tail8` (placed here so data_bytes and data_str stay under the 3000 LOC shard cap).
// local
func xaAirRtW1dPolyPart20() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_bounded_scan",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
				[]any{alSym("end"), alSym("val")},
				[]any{alSym("mode"), alSym("i64")},
				[]any{alSym("target"), alSym("i64")},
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
						[]any{[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 14}}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("mode"), 0},
							[]any{
								alSym("tailcall"),
								"rt_w1d_find_byte_words",
								alSym("sp"),
								alSym("lo"),
								alSym("hi"),
								alSym("target"),
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("mode"), 1},
							[]any{
								alSym("tailcall"),
								"rt_w1d_json_special",
								[]any{alSym("+"), alSym("ws"), 14},
								alSym("lo"),
								alSym("hi"),
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_skip_ws_rest",
							[]any{alSym("+"), alSym("ws"), 14},
							alSym("lo"),
							alSym("hi"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_find_byte_in",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
				[]any{alSym("end"), alSym("val")},
				[]any{alSym("ch"), alSym("val")},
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
					[]any{alSym("wch"), alSym("i64"), []any{alSym("val->i64"), alSym("ch")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("or"), []any{alSym("xor"), alSym("ws"), 2}, alSym("a")},
								[]any{alSym("or"), alSym("b"), alSym("wch")},
							},
							7,
						},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wch"), 7}, 0},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
							[]any{alSym("tailcall"), "rt_w1d_err_not_str_val"},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("target"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("sar"), alSym("wch"), 3}, 255},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("tailcall"),
							"rt_w1d_bounded_scan",
							alSym("s"),
							alSym("start"),
							alSym("end"),
							0,
							alSym("target"),
						},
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
							[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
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
													alSym("vt"),
													[]any{alSym("vec"), alSym("i8"), 16},
													[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, alSym("target")},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym(">="), []any{alSym("-"), alSym("hi"), alSym("lo")}, 64},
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
													alSym("lo"),
													alSym("hi"),
													alSym("target"),
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("<="), []any{alSym("+"), alSym("lo"), 16}, alSym("hi")},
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
																	[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("lo")},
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
																[]any{alSym("shl"), []any{alSym("+"), alSym("lo"), []any{alSym("ctz"), alSym("m0")}}, 3},
															},
														},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{alSym("p"), alSym("i64"), []any{alSym("+"), alSym("lo"), 16}},
															[]any{alSym("cap"), alSym("i64"), []any{alSym("+"), alSym("lo"), 272}},
														},
														[]any{
															alSym("if"),
															[]any{alSym(">"), alSym("cap"), alSym("hi")},
															[]any{alSym("set!"), alSym("cap"), alSym("hi")},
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
															[]any{alSym("=="), alSym("p"), alSym("hi")},
															[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
														},
														[]any{
															alSym("if"),
															[]any{alSym("<"), []any{alSym("-"), alSym("hi"), alSym("p")}, 16},
															[]any{
																alSym("let*"),
																[]any{
																	[]any{
																		alSym("base"),
																		alSym("i64"),
																		[]any{
																			alSym("select"),
																			[]any{alSym("<="), []any{alSym("+"), alSym("p"), 16}, alSym("n")},
																			alSym("p"),
																			[]any{alSym("-"), alSym("n"), 16},
																		},
																	},
																	[]any{
																		alSym("mt"),
																		alSym("i64"),
																		[]any{
																			alSym("shr"),
																			[]any{
																				alSym("vmask"),
																				[]any{
																					alSym("veq"),
																					[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("base")},
																					alSym("vt"),
																				},
																			},
																			[]any{alSym("-"), alSym("p"), alSym("base")},
																		},
																	},
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("!="), alSym("mt"), 0},
																	[]any{
																		alSym("let"),
																		[]any{
																			[]any{
																				alSym("idx"),
																				alSym("i64"),
																				[]any{alSym("+"), alSym("p"), []any{alSym("ctz"), alSym("mt")}},
																			},
																		},
																		[]any{
																			alSym("if"),
																			[]any{alSym("<"), alSym("idx"), alSym("hi")},
																			[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("idx"), 3}}},
																		},
																	},
																},
																[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
															},
														},
														[]any{
															alSym("tailcall"),
															"rt_w1d_find_byte_words",
															alSym("sp"),
															alSym("p"),
															alSym("hi"),
															alSym("target"),
														},
													},
												},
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
														alSym("mt"),
														alSym("i64"),
														[]any{
															alSym("shr"),
															[]any{
																alSym("vmask"),
																[]any{
																	alSym("veq"),
																	[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("base")},
																	alSym("vt"),
																},
															},
															[]any{alSym("-"), alSym("lo"), alSym("base")},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("mt"), 0},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("idx"),
																alSym("i64"),
																[]any{alSym("+"), alSym("lo"), []any{alSym("ctz"), alSym("mt")}},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym("<"), alSym("idx"), alSym("hi")},
															[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("idx"), 3}}},
														},
													},
												},
												[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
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
											"rt_w1d_find_byte_words",
											alSym("sp"),
											alSym("lo"),
											alSym("hi"),
											alSym("target"),
										},
									},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("lo"), alSym("hi")},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("lo")}},
										alSym("target"),
									},
									[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("lo"), 3}}},
								},
								[]any{alSym("set!"), alSym("lo"), []any{alSym("+"), alSym("lo"), 1}},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sfind_tail8",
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
					[]any{alSym("ones"), alSym("i64"), 72340172838076673},
					[]any{alSym("highs"), alSym("i64"), -9187201950435737472},
					[]any{
						alSym("pat0"),
						alSym("i64"),
						[]any{
							alSym("*"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("np"), 0}},
							alSym("ones"),
						},
					},
					[]any{
						alSym("x0"),
						alSym("i64"),
						[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("hp"), alSym("si")}, alSym("pat0")},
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
						alSym("tailcall"),
						"rt_w1d_sfind_tail",
						alSym("hp"),
						alSym("np"),
						[]any{alSym("+"), alSym("si"), []any{alSym("shr"), []any{alSym("ctz"), alSym("hz0")}, 3}},
						alSym("lim"),
						alSym("nlen"),
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("last8"), alSym("i64"), []any{alSym("-"), alSym("lim"), 7}},
						[]any{
							alSym("y0"),
							alSym("i64"),
							[]any{
								alSym("xor"),
								[]any{alSym("load"), alSym("i64"), alSym("hp"), alSym("last8")},
								alSym("pat0"),
							},
						},
						[]any{
							alSym("hy0"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{
									alSym("and"),
									[]any{alSym("-"), alSym("y0"), alSym("ones")},
									[]any{alSym("xor"), alSym("y0"), -1},
								},
								alSym("highs"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("hy0"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("cand"),
									alSym("i64"),
									[]any{alSym("+"), alSym("last8"), []any{alSym("shr"), []any{alSym("ctz"), alSym("hy0")}, 3}},
								},
								[]any{alSym("lo"), alSym("i64"), []any{alSym("+"), alSym("si"), 8}},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_sfind_tail",
								alSym("hp"),
								alSym("np"),
								[]any{
									alSym("select"),
									[]any{alSym("<"), alSym("cand"), alSym("lo")},
									alSym("lo"),
									alSym("cand"),
								},
								alSym("lim"),
								alSym("nlen"),
							},
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
				},
			},
		},
	}
}

// Returns Wave 1 Data upgraded polymorphic routines (equal, len, at, put, format-sexp, str, sym)
// that override M4a core stubs to handle maps, slices, packed vectors, and BigInts.
func xaAirRtW1dPolyRoutines() any {
	return xaAirRtW1dConcat(
		[]any{
			xaAirRtW1dPolyPart01(),
			xaAirRtW1dPolyPart02(),
			xaAirRtW1dPolyPart03(),
			[]any{xaAirRtW1dHasNanForm()},
			[]any{xaAirRtW1dEqRecForm()},
			xaAirRtW1dPolyPart04(),
			xaAirRtW1dPolyPart05(),
			xaAirRtW1dPolyPart06(),
			xaAirRtW1dPolyPart07(),
			xaAirRtW1dPolyPart08(),
			xaAirRtW1dPolyPart09(),
			xaAirRtW1dPolyPart10(),
			xaAirRtW1dPolyPart11(),
			xaAirRtW1dPolyPart12(),
			xaAirRtW1dPolyPart13(),
			xaAirRtW1dPolyPart14(),
			xaAirRtW1dPolyPart15(),
			xaAirRtW1dPolyPart16(),
			xaAirRtW1dPolyPart17(),
			xaAirRtW1dPolyPart18(),
			xaAirRtW1dPolyPart19(),
			xaAirRtW1dPolyPart20(),
		},
	)
}

// The beam result sort kernels shared by f64-beam-sort and the pool walk of f32-beam-search.
func xaAirRtW1dBeamSort() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_pairs_order",
			[]any{
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("wh"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("pe"),
						alSym("i64"),
						[]any{alSym("+"), alSym("h"), []any{alSym("shl"), alSym("n"), 4}},
					},
					[]any{alSym("p"), alSym("i64"), []any{alSym("+"), alSym("h"), 16}},
					[]any{alSym("q"), alSym("i64"), alSym("h")},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("<"), alSym("p"), alSym("pe")},
						[]any{
							alSym("f<"),
							[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
							[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("p")}, -16},
						},
					},
					[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 16}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym(">="), alSym("p"), alSym("pe")},
						[]any{alSym("=="), alSym("wh"), 0},
					},
					[]any{alSym("ret"), []any{alSym("select"), []any{alSym(">="), alSym("p"), alSym("pe")}, 2, 0}},
				},
				[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("h"), 16}},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("<"), alSym("p"), alSym("pe")},
						[]any{
							alSym("f<"),
							[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
							[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("q")}, 0},
						},
						[]any{
							alSym("or"),
							[]any{alSym(">="), []any{alSym("+"), alSym("p"), 16}, alSym("pe")},
							[]any{
								alSym("f<"),
								[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("p")}, 16},
								[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("q")}, 0},
							},
						},
					},
					[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 32}},
					[]any{alSym("set!"), alSym("q"), []any{alSym("+"), alSym("q"), 16}},
				},
				[]any{alSym("ret"), []any{alSym("select"), []any{alSym(">="), alSym("p"), alSym("pe")}, 1, 0}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_pairs_select",
			[]any{
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("m"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("pe"),
						alSym("i64"),
						[]any{alSym("+"), alSym("h"), []any{alSym("shl"), alSym("n"), 4}},
					},
					[]any{
						alSym("pm"),
						alSym("i64"),
						[]any{
							alSym("+"),
							alSym("h"),
							[]any{
								alSym("shl"),
								[]any{
									alSym("-"),
									[]any{alSym("select"), []any{alSym("<"), alSym("m"), alSym("n")}, alSym("m"), alSym("n")},
									1,
								},
								4,
							},
						},
					},
					[]any{alSym("pt"), alSym("i64"), []any{alSym("+"), alSym("h"), 16}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("pt"), alSym("pe")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("key"),
								alSym("f64"),
								[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pt")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<="), alSym("pt"), alSym("pm")},
								[]any{
									alSym("f<"),
									alSym("key"),
									[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pm")}, 0},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("pay"),
										alSym("f64"),
										[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pt")}, 8},
									},
									[]any{
										alSym("pj"),
										alSym("i64"),
										[]any{alSym("select"), []any{alSym("<="), alSym("pt"), alSym("pm")}, alSym("pt"), alSym("pm")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("pt"), alSym("pm")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("f64"),
											[]any{alSym("i64->ptr"), alSym("pt")},
											0,
											[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pm")}, 0},
										},
										[]any{
											alSym("store"),
											alSym("f64"),
											[]any{alSym("i64->ptr"), alSym("pt")},
											8,
											[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pm")}, 8},
										},
									},
								},
								[]any{
									alSym("while"),
									[]any{
										alSym("and"),
										[]any{alSym(">"), alSym("pj"), alSym("h")},
										[]any{
											alSym("f<"),
											alSym("key"),
											[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pj")}, -16},
										},
									},
									[]any{
										alSym("store"),
										alSym("f64"),
										[]any{alSym("i64->ptr"), alSym("pj")},
										0,
										[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pj")}, -16},
									},
									[]any{
										alSym("store"),
										alSym("f64"),
										[]any{alSym("i64->ptr"), alSym("pj")},
										8,
										[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pj")}, -8},
									},
									[]any{alSym("set!"), alSym("pj"), []any{alSym("-"), alSym("pj"), 16}},
								},
								[]any{alSym("store"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pj")}, 0, alSym("key")},
								[]any{alSym("store"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pj")}, 8, alSym("pay")},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">"), alSym("pj"), alSym("h")},
										[]any{
											alSym("not"),
											[]any{
												alSym("f<"),
												[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pj")}, -16},
												alSym("key"),
											},
										},
									},
									[]any{alSym("ret"), 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("not"),
									[]any{
										alSym("f<"),
										[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("pm")}, 0},
										alSym("key"),
									},
								},
								[]any{alSym("ret"), 0},
							},
						},
					},
					[]any{alSym("set!"), alSym("pt"), []any{alSym("+"), alSym("pt"), 16}},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_beam_sort_run",
			[]any{
				[]any{alSym("ws"), alSym("i64")},
				[]any{alSym("b"), alSym("i64")},
				[]any{alSym("m"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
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
						alSym("rn0"),
						alSym("i64"),
						[]any{alSym("f64->i64"), []any{alSym("loadx"), alSym("f64"), alSym("sp"), alSym("b"), 8, 24}},
					},
					[]any{
						alSym("rn"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("rn0"), 0},
								[]any{alSym("<="), alSym("rn0"), alSym("k")},
							},
							alSym("rn0"),
							alSym("k"),
						},
					},
					[]any{
						alSym("rb"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("+"), alSym("ws"), 11},
							[]any{alSym("shl"), []any{alSym("+"), alSym("b"), 4}, 3},
						},
					},
					[]any{
						alSym("sel"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("m"), 0},
								[]any{alSym("<="), []any{alSym("shl"), alSym("m"), 2}, alSym("k")},
							},
							1,
							0,
						},
					},
					[]any{
						alSym("o"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_w1d_pairs_order",
							alSym("rb"),
							alSym("rn"),
							[]any{alSym("-"), 1, alSym("sel")},
						},
					},
					[]any{alSym("j"), alSym("i64"), []any{alSym("-"), []any{alSym("shr"), alSym("rn"), 1}, 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("o"), 2}, []any{alSym("!="), alSym("sel"), 0}},
					[]any{alSym("call-void"), "rt_w1d_pairs_reverse", alSym("rb"), alSym("rn")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("o"), 2},
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("sel"), 0},
							[]any{
								alSym("!="),
								[]any{alSym("call"), "rt_w1d_pairs_select", alSym("rb"), alSym("rn"), alSym("m")},
								0,
							},
						},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("o"), 0},
					[]any{
						alSym("while"),
						[]any{alSym(">="), alSym("j"), 0},
						[]any{
							alSym("call-void"),
							"rt_w1d_heap_down_max",
							alSym("rb"),
							alSym("rn"),
							alSym("j"),
							[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("rb")}, alSym("j"), 16, 0},
							[]any{alSym("loadx"), alSym("f64"), []any{alSym("i64->ptr"), alSym("rb")}, alSym("j"), 16, 8},
							0,
						},
						[]any{alSym("set!"), alSym("j"), []any{alSym("-"), alSym("j"), 1}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("rn"), 1},
					[]any{
						alSym("call-void"),
						"rt_w1d_heap_down_max",
						alSym("rb"),
						alSym("rn"),
						0,
						[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("rb")}, 0},
						[]any{alSym("load"), alSym("f64"), []any{alSym("i64->ptr"), alSym("rb")}, 8},
						[]any{alSym("-"), alSym("rn"), 1},
					},
				},
				[]any{alSym("ret")},
			},
		},
	}
}

// Public beam builtins: copying rt_b_* forms and in-place rt_fbip_* forms (unique s in mutable memory).
func xaAirRtW1dBeamPub() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_f64_beam_reset",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("beam_v"), alSym("val")},
				[]any{alSym("k_v"), alSym("val")},
				[]any{alSym("a_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("call"),
						"rt_w1d_beam_reset_chk",
						alSym("s"),
						alSym("beam_v"),
						alSym("k_v"),
						alSym("a_v"),
					},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("c"), alSym("val"), []any{alSym("call"), "rt_w1d_f64v_copy", alSym("s")}}},
				[]any{
					alSym("call-void"),
					"rt_w1d_beam_reset_run",
					[]any{alSym("val->i64"), alSym("c")},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("beam_v")}, 3},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("k_v")}, 3},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("a_v")}, 3},
				},
				[]any{alSym("ret"), alSym("c")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_f64_beam_reset",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("beam_v"), alSym("val")},
				[]any{alSym("k_v"), alSym("val")},
				[]any{alSym("a_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("s")}, 0},
				[]any{
					alSym("tailcall"),
					"rt_b_f64_beam_reset",
					alSym("s"),
					alSym("beam_v"),
					alSym("k_v"),
					alSym("a_v"),
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("call"),
						"rt_w1d_beam_reset_chk",
						alSym("s"),
						alSym("beam_v"),
						alSym("k_v"),
						alSym("a_v"),
					},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("call-void"),
				"rt_w1d_beam_reset_run",
				[]any{alSym("val->i64"), alSym("s")},
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("beam_v")}, 3},
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("k_v")}, 3},
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("a_v")}, 3},
			},
			[]any{alSym("ret"), alSym("s")},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_beam_merge",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("ko_v"), alSym("val")},
				[]any{alSym("ids"), alSym("val")},
				[]any{alSym("io_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
				[]any{alSym("beam_v"), alSym("val")},
				[]any{alSym("skip"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("call"),
						"rt_w1d_beam_merge_chk",
						alSym("s"),
						alSym("ko_v"),
						alSym("ids"),
						alSym("io_v"),
						alSym("cnt_v"),
						alSym("beam_v"),
						alSym("skip"),
					},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("c"), alSym("val"), []any{alSym("call"), "rt_w1d_f64v_copy", alSym("s")}}},
				[]any{
					alSym("call-void"),
					"rt_w1d_beam_merge_run",
					[]any{alSym("val->i64"), alSym("c")},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("ko_v")}, 3},
					[]any{alSym("val->i64"), alSym("ids")},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("io_v")}, 3},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("beam_v")}, 3},
					[]any{alSym("val->i64"), alSym("skip")},
				},
				[]any{alSym("ret"), alSym("c")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_f64_beam_merge",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("ko_v"), alSym("val")},
				[]any{alSym("ids"), alSym("val")},
				[]any{alSym("io_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
				[]any{alSym("beam_v"), alSym("val")},
				[]any{alSym("skip"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("s")}, 0},
				[]any{
					alSym("tailcall"),
					"rt_b_f64_beam_merge",
					alSym("s"),
					alSym("ko_v"),
					alSym("ids"),
					alSym("io_v"),
					alSym("cnt_v"),
					alSym("beam_v"),
					alSym("skip"),
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("call"),
						"rt_w1d_beam_merge_chk",
						alSym("s"),
						alSym("ko_v"),
						alSym("ids"),
						alSym("io_v"),
						alSym("cnt_v"),
						alSym("beam_v"),
						alSym("skip"),
					},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("call-void"),
				"rt_w1d_beam_merge_run",
				[]any{alSym("val->i64"), alSym("s")},
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("ko_v")}, 3},
				[]any{alSym("val->i64"), alSym("ids")},
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("io_v")}, 3},
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("beam_v")}, 3},
				[]any{alSym("val->i64"), alSym("skip")},
			},
			[]any{alSym("ret"), alSym("s")},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_beam_pop",
			[]any{[]any{alSym("s"), alSym("val")}, []any{alSym("beam_v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_beam_chk", alSym("s"), alSym("beam_v")}, 0},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("c"), alSym("val"), []any{alSym("call"), "rt_w1d_f64v_copy", alSym("s")}}},
				[]any{
					alSym("call-void"),
					"rt_w1d_beam_pop_run",
					[]any{alSym("val->i64"), alSym("c")},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("beam_v")}, 3},
				},
				[]any{alSym("ret"), alSym("c")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_f64_beam_pop",
			[]any{[]any{alSym("s"), alSym("val")}, []any{alSym("beam_v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("s")}, 0},
				[]any{alSym("tailcall"), "rt_b_f64_beam_pop", alSym("s"), alSym("beam_v")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_beam_chk", alSym("s"), alSym("beam_v")}, 0},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("call-void"),
				"rt_w1d_beam_pop_run",
				[]any{alSym("val->i64"), alSym("s")},
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("beam_v")}, 3},
			},
			[]any{alSym("ret"), alSym("s")},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_beam_sort",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("beam_v"), alSym("val")},
				[]any{alSym("m_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_beam_chk", alSym("s"), alSym("beam_v")}, 0},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("m_v")}, 7}, 0},
					[]any{alSym("<"), []any{alSym("val->i64"), alSym("m_v")}, 0},
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("c"), alSym("val"), []any{alSym("call"), "rt_w1d_f64v_copy", alSym("s")}}},
				[]any{
					alSym("call-void"),
					"rt_w1d_beam_sort_run",
					[]any{alSym("val->i64"), alSym("c")},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("beam_v")}, 3},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("m_v")}, 3},
				},
				[]any{alSym("ret"), alSym("c")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_f64_beam_sort",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("beam_v"), alSym("val")},
				[]any{alSym("m_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("s")}, 0},
				[]any{alSym("tailcall"), "rt_b_f64_beam_sort", alSym("s"), alSym("beam_v"), alSym("m_v")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_beam_chk", alSym("s"), alSym("beam_v")}, 0},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("m_v")}, 7}, 0},
					[]any{alSym("<"), []any{alSym("val->i64"), alSym("m_v")}, 0},
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("call-void"),
				"rt_w1d_beam_sort_run",
				[]any{alSym("val->i64"), alSym("s")},
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("beam_v")}, 3},
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("m_v")}, 3},
			},
			[]any{alSym("ret"), alSym("s")},
		},
	}
}

// One best-first expansion step over a beam block (visited filter + score + merge + pop) and its builtin forms.
func xaAirRtW1dBeamStep() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_beam_step_chk",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("b_v"), alSym("val")},
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("fl"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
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
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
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
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_i32v", alSym("wv")},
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
									[]any{alSym("val->i64"), alSym("off_v")},
									[]any{
										alSym("or"),
										[]any{alSym("val->i64"), alSym("cnt_v")},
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
							alSym("off"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
						},
						[]any{
							alSym("cnt"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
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
							alSym("nv"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, 3},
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
							alSym("bk"),
							alSym("i64"),
							[]any{alSym("f64->i64"), []any{alSym("loadx"), alSym("f64"), alSym("sp"), alSym("b"), 8, 0}},
						},
						[]any{
							alSym("ba"),
							alSym("i64"),
							[]any{alSym("f64->i64"), []any{alSym("loadx"), alSym("f64"), alSym("sp"), alSym("b"), 8, 16}},
						},
						[]any{
							alSym("bend"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), alSym("b"), 4},
								[]any{alSym("shl"), []any{alSym("+"), alSym("bk"), alSym("ba")}, 1},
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
							[]any{alSym("<"), alSym("off"), 0},
							[]any{alSym("<"), alSym("cnt"), 0},
							[]any{alSym(">"), alSym("cnt"), 512},
							[]any{alSym(">"), alSym("off"), alSym("nv")},
							[]any{alSym(">"), []any{alSym("+"), alSym("off"), alSym("cnt")}, alSym("nv")},
							[]any{alSym("<="), alSym("sl"), alSym("bend")},
							[]any{alSym(">"), alSym("sl"), alSym("ns")},
						},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), -1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("*"), alSym("cnt"), []any{alSym("+"), alSym("rs"), 1}}},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ip"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("v")}, 11}},
							},
							[]any{alSym("nrow"), alSym("i64"), []any{alSym("udiv"), alSym("nf"), alSym("rs")}},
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
										[]any{alSym("<"), alSym("x"), 0},
										[]any{alSym(">="), alSym("x"), alSym("nrow")},
										[]any{
											alSym(">="),
											alSym("x"),
											[]any{alSym("shl"), []any{alSym("-"), alSym("ns"), alSym("sl")}, 1},
										},
										[]any{
											alSym("and"),
											[]any{alSym(">"), alSym("nk"), 0},
											[]any{alSym(">="), alSym("x"), alSym("nk")},
										},
									},
									[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), -1}},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("ret"), 1},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_beam_step_run",
			[]any{
				[]any{alSym("ws"), alSym("i64")},
				[]any{alSym("b"), alSym("i64")},
				[]any{alSym("wq"), alSym("i64")},
				[]any{alSym("wf"), alSym("i64")},
				[]any{alSym("rs"), alSym("i64")},
				[]any{alSym("wv"), alSym("i64")},
				[]any{alSym("off"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("wk"), alSym("i64")},
				[]any{alSym("sl"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 4096}},
					[]any{alSym("ids"), alSym("ptr"), []any{alSym("alloca"), 2048}},
					[]any{
						alSym("vp"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("+"), alSym("wv"), 11}, []any{alSym("shl"), alSym("off"), 2}},
						},
					},
					[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 11}}},
					[]any{
						alSym("st"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("+"), alSym("ws"), 11}, []any{alSym("shl"), alSym("sl"), 3}},
						},
					},
					[]any{
						alSym("gen"),
						alSym("i64"),
						[]any{
							alSym("f64->i64"),
							[]any{alSym("loadx"), alSym("f64"), alSym("sp"), []any{alSym("-"), alSym("sl"), 1}, 8, 0},
						},
					},
					[]any{alSym("g32"), alSym("i32"), []any{alSym("trunc"), alSym("i32"), alSym("gen")}},
					[]any{alSym("w"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("cnt")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("x"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("vp"), alSym("i"), 4, 0},
								},
							},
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
											[]any{alSym("loadx"), alSym("i32"), alSym("st"), alSym("x"), 4, 0},
										},
										[]any{alSym("sext"), alSym("i64"), alSym("g32")},
									},
									1,
									0,
								},
							},
						},
						[]any{alSym("storex"), alSym("i32"), alSym("st"), alSym("x"), 4, 0, alSym("g32")},
						[]any{
							alSym("storex"),
							alSym("i32"),
							alSym("ids"),
							alSym("w"),
							4,
							0,
							[]any{alSym("trunc"), alSym("i32"), alSym("x")},
						},
						[]any{alSym("set!"), alSym("w"), []any{alSym("+"), alSym("w"), alSym("nw")}},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("w"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("call-void"),
							"rt_w1d_f32_dots",
							[]any{alSym("+"), alSym("wq"), 11},
							[]any{alSym("+"), alSym("wf"), 11},
							alSym("rs"),
							alSym("rs"),
							[]any{alSym("ptr->i64"), alSym("ids")},
							0,
							alSym("w"),
							[]any{alSym("ptr->i64"), alSym("buf")},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_beam_merge_core",
							alSym("ws"),
							[]any{alSym("ptr->i64"), alSym("buf")},
							[]any{alSym("ptr->i64"), alSym("ids")},
							0,
							alSym("w"),
							alSym("b"),
							alSym("wk"),
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("k"),
							alSym("i64"),
							[]any{alSym("f64->i64"), []any{alSym("loadx"), alSym("f64"), alSym("sp"), alSym("b"), 8, 0}},
						},
						[]any{
							alSym("cn"),
							alSym("i64"),
							[]any{alSym("f64->i64"), []any{alSym("loadx"), alSym("f64"), alSym("sp"), alSym("b"), 8, 8}},
						},
						[]any{
							alSym("rn"),
							alSym("i64"),
							[]any{alSym("f64->i64"), []any{alSym("loadx"), alSym("f64"), alSym("sp"), alSym("b"), 8, 24}},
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
						[]any{
							alSym("cp"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), alSym("ws"), 11},
									[]any{
										alSym("shl"),
										[]any{alSym("+"), []any{alSym("+"), alSym("b"), 4}, []any{alSym("shl"), alSym("k"), 1}},
										3,
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<="), alSym("cn"), 0},
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("rn"), alSym("k")},
								[]any{alSym(">"), alSym("k"), 0},
								[]any{
									alSym("f>"),
									[]any{alSym("load"), alSym("f64"), alSym("cp"), 0},
									[]any{alSym("load"), alSym("f64"), alSym("rp"), 0},
								},
							},
						},
						[]any{
							alSym("storex"),
							alSym("f64"),
							alSym("sp"),
							[]any{alSym("-"), alSym("b"), 1},
							8,
							0,
							[]any{alSym("f"), -1.0},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("storex"),
								alSym("f64"),
								alSym("sp"),
								[]any{alSym("-"), alSym("b"), 1},
								8,
								0,
								[]any{alSym("load"), alSym("f64"), alSym("cp"), 8},
							},
							[]any{alSym("call-void"), "rt_w1d_beam_pop_run", alSym("ws"), alSym("b")},
						},
					},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f32_beam_step",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("b_v"), alSym("val")},
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("fl"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
				[]any{alSym("skip"), alSym("val")},
				[]any{alSym("sl_v"), alSym("val")},
			},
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
							"rt_w1d_beam_step_chk",
							alSym("s"),
							alSym("b_v"),
							alSym("q"),
							alSym("fl"),
							alSym("rs_v"),
							alSym("v"),
							alSym("off_v"),
							alSym("cnt_v"),
							alSym("skip"),
							alSym("sl_v"),
						},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("lim"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("c"), alSym("val"), []any{alSym("call"), "rt_w1d_f64v_copy", alSym("s")}}},
					[]any{
						alSym("call-void"),
						"rt_w1d_beam_step_run",
						[]any{alSym("val->i64"), alSym("c")},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("b_v")}, 3},
						[]any{alSym("val->i64"), alSym("q")},
						[]any{alSym("val->i64"), alSym("fl")},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rs_v")}, 3},
						[]any{alSym("val->i64"), alSym("v")},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
						[]any{alSym("val->i64"), alSym("skip")},
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("sl_v")}, 3},
					},
					[]any{alSym("ret"), alSym("c")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_f32_beam_step",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("b_v"), alSym("val")},
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("fl"), alSym("val")},
				[]any{alSym("rs_v"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("off_v"), alSym("val")},
				[]any{alSym("cnt_v"), alSym("val")},
				[]any{alSym("skip"), alSym("val")},
				[]any{alSym("sl_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("s")}, 0},
				[]any{
					alSym("tailcall"),
					"rt_b_f32_beam_step",
					alSym("s"),
					alSym("b_v"),
					alSym("q"),
					alSym("fl"),
					alSym("rs_v"),
					alSym("v"),
					alSym("off_v"),
					alSym("cnt_v"),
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
							"rt_w1d_beam_step_chk",
							alSym("s"),
							alSym("b_v"),
							alSym("q"),
							alSym("fl"),
							alSym("rs_v"),
							alSym("v"),
							alSym("off_v"),
							alSym("cnt_v"),
							alSym("skip"),
							alSym("sl_v"),
						},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("lim"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("call-void"),
					"rt_w1d_beam_step_run",
					[]any{alSym("val->i64"), alSym("s")},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("b_v")}, 3},
					[]any{alSym("val->i64"), alSym("q")},
					[]any{alSym("val->i64"), alSym("fl")},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rs_v")}, 3},
					[]any{alSym("val->i64"), alSym("v")},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("off_v")}, 3},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
					[]any{alSym("val->i64"), alSym("skip")},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("sl_v")}, 3},
				},
				[]any{alSym("ret"), alSym("s")},
			},
		},
	}
}

