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
func alTail(x any) any { return x.(AlPair).Tail }

// Typed Alien-S unsigned lexicographic byte comparator (`rt_w1d_cmp_bytes`, 4-i64 flattened slice ABI, noguard).
// Compares 8 bytes per step (little-endian words: the lowest differing byte is the first difference), then
// one overlapping word ending at `lim` (ranked by its first differing byte); shorter slices use the byte loop; `tie`
// (the length order) is computed first so the lengths are dead in the loops. Every `at`/`load-u64`
// is checked, and the bounds facts (`lim <= len`, loop conditions, `i >= 0`) let the expander drop all checks.
func xaAirRtW1dCmpBytesRoutine() any {
	return xaAirRtSExpand(
		[]any{
			alSym("def"),
			alSym("rt_w1d_cmp_bytes"),
			[]any{
				[]any{alSym("a"), []any{alSym("slice"), alSym("u8")}},
				[]any{alSym("b"), []any{alSym("slice"), alSym("u8")}},
			},
			alSym("->"),
			alSym("i64"),
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("la"), alSym("i64"), []any{alSym("len"), alSym("a")}},
					[]any{alSym("lb"), alSym("i64"), []any{alSym("len"), alSym("b")}},
					[]any{
						alSym("lim"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("<"), alSym("la"), alSym("lb")}, alSym("la"), alSym("lb")},
					},
					[]any{
						alSym("tie"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("la"), alSym("lb")},
							-1,
							[]any{alSym("if"), []any{alSym(">"), alSym("la"), alSym("lb")}, 1, 0},
						},
					},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("lim"), 8},
					[]any{
						alSym("let*"),
						[]any{[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("lim"), 8}}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("last")},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{alSym("load-u64"), alSym("a"), alSym("i")},
									[]any{alSym("load-u64"), alSym("b"), alSym("i")},
								},
								[]any{alSym("break")},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("i"), alSym("last")},
							[]any{alSym("set!"), alSym("i"), alSym("last")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("wa"), alSym("i64"), []any{alSym("load-u64"), alSym("a"), alSym("i")}},
								[]any{alSym("wb"), alSym("i64"), []any{alSym("load-u64"), alSym("b"), alSym("i")}},
								[]any{alSym("x"), alSym("i64"), []any{alSym("bit-xor"), alSym("wa"), alSym("wb")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("x"), 0},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("low7"), alSym("i64"), 9187201950435737471},
										[]any{
											alSym("y"),
											alSym("i64"),
											[]any{
												alSym("bit-and"),
												[]any{
													alSym("bit-or"),
													[]any{alSym("+"), []any{alSym("bit-and"), alSym("x"), alSym("low7")}, alSym("low7")},
													alSym("x"),
												},
												[]any{alSym("bit-xor"), alSym("low7"), -1},
											},
										},
										[]any{
											alSym("f"),
											alSym("i64"),
											[]any{alSym("bit-and"), alSym("y"), []any{alSym("-"), 0, alSym("y")}},
										},
										[]any{alSym("m"), alSym("i64"), []any{alSym("-"), []any{alSym("shl"), alSym("f"), 1}, 1}},
									},
									[]any{
										alSym("return"),
										[]any{
											alSym("if"),
											[]any{
												alSym("u<"),
												[]any{alSym("bit-and"), alSym("wa"), alSym("m")},
												[]any{alSym("bit-and"), alSym("wb"), alSym("m")},
											},
											-1,
											1,
										},
									},
								},
							},
						},
						[]any{alSym("return"), alSym("tie")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">="), alSym("lim"), 4},
						[]any{
							alSym("="),
							[]any{alSym("load-u32"), alSym("a"), 0},
							[]any{alSym("load-u32"), alSym("b"), 0},
						},
					},
					[]any{alSym("set!"), alSym("i"), 4},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("lim")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ca"), alSym("i64"), []any{alSym("at"), alSym("a"), alSym("i")}},
							[]any{alSym("cb"), alSym("i64"), []any{alSym("at"), alSym("b"), alSym("i")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("ca"), alSym("cb")},
							[]any{alSym("return"), []any{alSym("if"), []any{alSym("<"), alSym("ca"), alSym("cb")}, -1, 1}},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("return"), alSym("tie")},
			},
		},
	)
}

// Typed Alien-S raw byte-slice equality leaf (`rt_w1d_eq_bytes_raw`, 4-i64 flattened slice ABI, noguard).
// Equal lengths of 8+ bytes compare 8-byte words, finishing with one overlapping word ending at `n`;
// shorter slices use the checked byte loop. `n = (len a) = (len b)` and the loop conditions prove every access.
// On x86-64 it tail-calls the 16-byte SSE2 compare rt_w1x_eq_bytes (same result, same read range).
func xaAirRtW1dEqBytesRawRoutine() any {
	return xaAirRtW1dWithX64Arm(
		xaAirRtW1dEqBytesRawPortable(),
		[]any{
			[]any{
				alSym("tailcall"),
				"rt_w1x_eq_bytes",
				alSym("xa-s-base-a"),
				alSym("xa-s-len-a"),
				alSym("xa-s-base-b"),
				alSym("xa-s-len-b"),
			},
		},
	)
}

// Wraps a `(routine name params -> rets (attrs ...) stmts...)` form's statements as the portable arm of an
// `(impl ...)` whose x86-64 arm is `x86-stmts`.
func xaAirRtW1dWithX64Arm(rform any, x86Stmts any) any {
	return append(
		[]any{nth(0, rform), nth(1, rform), nth(2, rform), nth(3, rform), nth(4, rform), nth(5, rform)},
		[]any{
			[]any{
				alSym("impl"),
				alCons(alSym("x86-64"), x86Stmts),
				alCons(alSym("portable"), alTail(alTail(alTail(alTail(alTail(alTail(rform))))))),
			},
		},
	)
}

// The typed Alien-S portable body of `rt_w1d_eq_bytes_raw` (see xa-air-rt-w1d-eq-bytes-raw-routine).
func xaAirRtW1dEqBytesRawPortable() any {
	return xaAirRtSExpand(
		[]any{
			alSym("def"),
			alSym("rt_w1d_eq_bytes_raw"),
			[]any{
				[]any{alSym("a"), []any{alSym("slice"), alSym("u8")}},
				[]any{alSym("b"), []any{alSym("slice"), alSym("u8")}},
			},
			alSym("->"),
			alSym("i64"),
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("n"), alSym("i64"), []any{alSym("len"), alSym("a")}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("n"), []any{alSym("len"), alSym("b")}},
					[]any{alSym("return"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("n"), 8},
					[]any{
						alSym("let*"),
						[]any{[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("n"), 8}}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("last")},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{alSym("load-u64"), alSym("a"), alSym("i")},
									[]any{alSym("load-u64"), alSym("b"), alSym("i")},
								},
								[]any{alSym("return"), 0},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
						},
						[]any{
							alSym("return"),
							[]any{
								alSym("if"),
								[]any{
									alSym("="),
									[]any{alSym("load-u64"), alSym("a"), alSym("last")},
									[]any{alSym("load-u64"), alSym("b"), alSym("last")},
								},
								1,
								0,
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("n"), 4},
					[]any{
						alSym("return"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("="),
									[]any{alSym("load-u32"), alSym("a"), 0},
									[]any{alSym("load-u32"), alSym("b"), 0},
								},
								[]any{
									alSym("="),
									[]any{alSym("load-u32"), alSym("a"), []any{alSym("-"), alSym("n"), 4}},
									[]any{alSym("load-u32"), alSym("b"), []any{alSym("-"), alSym("n"), 4}},
								},
							},
							1,
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("n"), 2},
					[]any{
						alSym("return"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("="),
									[]any{alSym("load-u16"), alSym("a"), 0},
									[]any{alSym("load-u16"), alSym("b"), 0},
								},
								[]any{
									alSym("="),
									[]any{alSym("load-u16"), alSym("a"), []any{alSym("-"), alSym("n"), 2}},
									[]any{alSym("load-u16"), alSym("b"), []any{alSym("-"), alSym("n"), 2}},
								},
							},
							1,
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("="), alSym("n"), 1},
					[]any{
						alSym("return"),
						[]any{
							alSym("if"),
							[]any{alSym("="), []any{alSym("at"), alSym("a"), 0}, []any{alSym("at"), alSym("b"), 0}},
							1,
							0,
						},
					},
				},
				[]any{alSym("return"), 1},
			},
		},
	)
}

// Part 1 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_w1d_hash_hnode` .. `rt_w1d_hash_cost` (7 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_hash_hnode",
			[]any{[]any{alSym("hn"), alSym("val")}, []any{alSym("d"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("call"),
							"rt_w1d_sb_try_charge",
							[]any{alSym("tc-load"), alSym("base")},
							[]any{
								alSym("+"),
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
								1,
							},
						},
						0,
					},
					[]any{alSym("ret"), 0},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("op"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
					},
					[]any{alSym("hdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}},
					[]any{
						alSym("nslots"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 16}, 3},
					},
					[]any{alSym("acc"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("call"), "rt_w1d_hash_take", []any{alSym("+"), alSym("nslots"), 1}},
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("nslots")},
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
									[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("ew"), 1}}},
									[]any{alSym("ek"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("ep"), 8}},
									[]any{alSym("ev"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("ep"), 16}},
									[]any{alSym("hk"), alSym("i64"), []any{alSym("call"), "rt_w1d_hash_d", alSym("ek"), alSym("d")}},
									[]any{alSym("hv"), alSym("i64"), []any{alSym("call"), "rt_w1d_hash_d", alSym("ev"), alSym("d")}},
									[]any{
										alSym("p"),
										alSym("i64"),
										[]any{
											alSym("*"),
											[]any{alSym("xor"), []any{alSym("*"), alSym("hk"), 1099511628211}, alSym("hv")},
											1099511628211,
										},
									},
								},
								[]any{alSym("set!"), alSym("acc"), []any{alSym("+"), alSym("acc"), alSym("p")}},
							},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{
									alSym("+"),
									alSym("acc"),
									[]any{alSym("call"), "rt_w1d_hash_hnode", alSym("el"), alSym("d")},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), alSym("acc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hash_bytes_sb",
			[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("slen"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("call"),
						"rt_w1d_sb_try_charge",
						[]any{alSym("tc-load"), alSym("base")},
						[]any{alSym("+"), []any{alSym("shr"), alSym("slen"), 6}, 1},
					},
					0,
				},
				[]any{alSym("ret"), 0},
			},
			[]any{alSym("tailcall"), "rt_w1d_hash_bytes_raw", alSym("base"), alSym("slen")},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hash_bytes_raw",
			[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("slen"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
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
					[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("base")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<="), alSym("slen"), 16},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("slen"), 8},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("a"),
										alSym("i64"),
										[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("bp"), 0}, alSym("seed")},
									},
									[]any{
										alSym("b"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("load"), alSym("i64"), alSym("bp"), []any{alSym("-"), alSym("slen"), 8}},
											alSym("sn"),
										},
									},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("xor"),
										[]any{alSym("*"), alSym("a"), alSym("b")},
										[]any{alSym("umulh"), alSym("a"), alSym("b")},
									},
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
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("bp"), 0}},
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
												[]any{alSym("load"), alSym("i32"), alSym("bp"), []any{alSym("-"), alSym("slen"), 4}},
											},
											alSym("sn"),
										},
									},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("xor"),
										[]any{alSym("*"), alSym("a"), alSym("b")},
										[]any{alSym("umulh"), alSym("a"), alSym("b")},
									},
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
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("bp"), 0}},
											[]any{
												alSym("or"),
												[]any{
													alSym("shl"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), alSym("bp"), []any{alSym("shr"), alSym("slen"), 1}},
													},
													8,
												},
												[]any{
													alSym("shl"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), alSym("bp"), []any{alSym("-"), alSym("slen"), 1}},
													},
													16,
												},
											},
										},
									},
									[]any{alSym("a"), alSym("i64"), []any{alSym("xor"), alSym("w"), alSym("seed")}},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("xor"),
										[]any{alSym("*"), alSym("a"), alSym("sn")},
										[]any{alSym("umulh"), alSym("a"), alSym("sn")},
									},
								},
							},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("xor"),
								[]any{alSym("*"), alSym("seed"), alSym("sn")},
								[]any{alSym("umulh"), alSym("seed"), alSym("sn")},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("h"), alSym("i64"), alSym("sn")},
						[]any{alSym("p"), alSym("ptr"), alSym("bp")},
						[]any{alSym("rem"), alSym("i64"), alSym("slen")},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("rem"), 16},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("a"),
									alSym("i64"),
									[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("p"), 0}, alSym("seed")},
								},
								[]any{
									alSym("b"),
									alSym("i64"),
									[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("p"), 8}, alSym("h")},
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
							[]any{alSym("set!"), alSym("p"), []any{alSym("ptr+"), alSym("p"), 16}},
							[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 16}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ep"), alSym("ptr"), []any{alSym("ptr+"), alSym("p"), alSym("rem")}},
							[]any{
								alSym("a"),
								alSym("i64"),
								[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("ep"), -16}, alSym("h")},
							},
							[]any{
								alSym("b"),
								alSym("i64"),
								[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("ep"), -8}, alSym("sn")},
							},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("xor"),
								[]any{alSym("*"), alSym("a"), alSym("b")},
								[]any{alSym("umulh"), alSym("a"), alSym("b")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hash_bytes",
			[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("slen"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_w1d_hash_bytes_sb", alSym("base"), alSym("slen")},
			},
			[]any{alSym("tailcall"), "rt_w1d_hash_bytes_raw", alSym("base"), alSym("slen")},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_mix_i64",
			[]any{[]any{alSym("v"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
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
					[]any{alSym("x"), alSym("i64"), []any{alSym("xor"), alSym("v"), alSym("seed")}},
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
				[]any{alSym("ret"), []any{alSym("xor"), alSym("z"), []any{alSym("shr"), alSym("z"), 31}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hash_seed",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
					0,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hash_take",
			[]any{[]any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("b"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 63416},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("b"), alSym("n")},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 63416, -1},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("tc")},
					63416,
					[]any{alSym("-"), alSym("b"), alSym("n")},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hash_cost",
			[]any{[]any{alSym("w"), alSym("i64")}, []any{alSym("d"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 1},
					[]any{alSym("ret"), []any{alSym("if"), []any{alSym("<="), alSym("d"), 0}, 0, 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 6},
					[]any{
						alSym("ret"),
						[]any{
							alSym("+"),
							[]any{
								alSym("shr"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 6}},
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
					[]any{alSym("and"), []any{alSym("=="), alSym("tg"), 5}, []any{alSym(">"), alSym("d"), 0}},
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
								alSym("let"),
								[]any{
									[]any{
										alSym("n"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
											8,
										},
									},
								},
								[]any{
									alSym("ret"),
									[]any{alSym("+"), []any{alSym("if"), []any{alSym("<"), alSym("n"), 32}, alSym("n"), 32}, 1},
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
								},
								[]any{
									alSym("ret"),
									[]any{alSym("+"), []any{alSym("if"), []any{alSym("<"), alSym("n"), 32}, alSym("n"), 32}, 1},
								},
							},
						},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
	}
}

// Piece 1 of the oversized `rt_w1d_hash_d` routine form: consecutive child forms of one
// nested list, verbatim, spliced back in order by xa-air-rt-w1d-hash-d-form.
// local
func xaAirRtW1dHashDPiece1() any {
	return []any{
		alSym("let*"),
		[]any{
			[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
			[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tg"), 3},
			[]any{
				alSym("ret"),
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 3}},
					16,
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tg"), 2},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("os"), alSym("i64"), []any{alSym("-"), alSym("w"), 2}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("os")}, 8},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("shr"), alSym("slen"), 9}, 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_w1d_hash_take", []any{alSym("shr"), alSym("slen"), 9}},
							0,
						},
						[]any{alSym("ret"), -3750763034362895579},
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_hash_bytes", []any{alSym("+"), alSym("os"), 16}, alSym("slen")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tg"), 4},
			[]any{
				alSym("tailcall"),
				"rt_w1d_mix_i64",
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 4}},
					8,
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 0}, []any{alSym("=="), alSym("tg"), 7}},
			[]any{alSym("tailcall"), "rt_w1d_mix_i64", alSym("w")},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tg"), 6},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 6}}},
					[]any{alSym("sign"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 8}},
					[]any{alSym("nl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 16}},
					[]any{
						alSym("h"),
						alSym("i64"),
						[]any{alSym("*"), []any{alSym("xor"), -3750763034362895579, alSym("sign")}, 1099511628211},
					},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("shr"), alSym("nl"), 7}, 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_w1d_hash_take", []any{alSym("shr"), alSym("nl"), 7}},
							0,
						},
						[]any{alSym("ret"), -3750763034362895579},
					},
				},
				[]any{
					alSym("set!"),
					alSym("h"),
					[]any{alSym("*"), []any{alSym("xor"), alSym("h"), alSym("nl")}, 1099511628211},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("nl")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("limb"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("bp"), alSym("i"), 4, 24},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("h"),
							[]any{alSym("*"), []any{alSym("xor"), alSym("h"), alSym("limb")}, 1099511628211},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), alSym("h")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tg"), 1},
			[]any{
				alSym("progn"),
				[]any{alSym("if"), []any{alSym("<="), alSym("d"), 0}, []any{alSym("ret"), -3750763034362895579}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("call"), "rt_w1d_hash_take", 1}, 0},
					[]any{alSym("ret"), -3750763034362895579},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 1}}},
						[]any{alSym("a"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("pp"), 8}},
						[]any{alSym("b"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("pp"), 16}},
						[]any{
							alSym("h1"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1d_hash_d", alSym("a"), []any{alSym("-"), alSym("d"), 1}},
						},
						[]any{
							alSym("h2"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1d_hash_d", alSym("b"), []any{alSym("-"), alSym("d"), 1}},
						},
						[]any{
							alSym("m"),
							alSym("i64"),
							[]any{alSym("*"), []any{alSym("xor"), alSym("h1"), -7046029254386353131}, 1099511628211},
						},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("*"), []any{alSym("xor"), alSym("h2"), alSym("m")}, 1099511628211},
					},
				},
			},
		},
	}
}

// Piece 2 of the oversized `rt_w1d_hash_d` routine form: consecutive child forms of one
// nested list, verbatim, spliced back in order by xa-air-rt-w1d-hash-d-form.
// local
func xaAirRtW1dHashDPiece2() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tg"), 5},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}},
					[]any{alSym("hdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}},
					[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 216},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("bits"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("shl"), alSym("bits"), 1}, 0},
							[]any{alSym("set!"), alSym("bits"), 0},
						},
						[]any{alSym("tailcall"), "rt_w1d_mix_i64", alSym("bits")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 72},
					[]any{alSym("tailcall"), "rt_w1d_mix_i64", []any{alSym("load"), alSym("i64"), alSym("op"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 176},
					[]any{alSym("tailcall"), "rt_w1d_mix_i64", 45061},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 200},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("bstr"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("op"), 8}},
							[]any{alSym("off"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 16}},
							[]any{alSym("slen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 24}},
							[]any{alSym("bos"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bstr")}, 2}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("shr"), alSym("slen"), 9}, 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("call"), "rt_w1d_hash_take", []any{alSym("shr"), alSym("slen"), 9}},
									0,
								},
								[]any{alSym("ret"), -3750763034362895579},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_hash_bytes",
							[]any{alSym("+"), []any{alSym("+"), alSym("bos"), 16}, alSym("off")},
							alSym("slen"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 168},
					[]any{
						alSym("progn"),
						[]any{alSym("if"), []any{alSym("<="), alSym("d"), 0}, []any{alSym("ret"), -3750763034362895579}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("call"), "rt_w1d_hash_take", 1}, 0},
							[]any{alSym("ret"), -3750763034362895579},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("cnt"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}},
								[]any{alSym("root"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("op"), 16}},
								[]any{
									alSym("base_h"),
									alSym("i64"),
									[]any{alSym("xor"), []any{alSym("*"), alSym("cnt"), 1099511628211}, -7046029254386353131},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("val->i64"), alSym("root")}, 7},
								[]any{alSym("ret"), alSym("base_h")},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("eh"),
										alSym("i64"),
										[]any{alSym("call"), "rt_w1d_hash_hnode", alSym("root"), []any{alSym("-"), alSym("d"), 1}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("<"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("tc-load"), alSym("base")}},
											63416,
										},
										0,
									},
									[]any{alSym("ret"), alSym("base_h")},
								},
								[]any{alSym("ret"), []any{alSym("+"), alSym("base_h"), alSym("eh")}},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 104},
					[]any{
						alSym("progn"),
						[]any{alSym("if"), []any{alSym("<="), alSym("d"), 0}, []any{alSym("ret"), -3750763034362895579}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}},
								[]any{
									alSym("lim"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("<"), alSym("n"), 32}, alSym("n"), 32},
								},
								[]any{
									alSym("h"),
									alSym("i64"),
									[]any{alSym("*"), []any{alSym("xor"), -3750763034362895579, alSym("n")}, 1099511628211},
								},
								[]any{alSym("i"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("call"), "rt_w1d_hash_take", []any{alSym("+"), alSym("lim"), 1}},
									0,
								},
								[]any{alSym("ret"), -3750763034362895579},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("lim")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("eh"),
											alSym("i64"),
											[]any{
												alSym("call"),
												"rt_w1d_hash_d",
												[]any{
													alSym("loadx"),
													alSym("val"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("x")}, 5}},
													alSym("i"),
													8,
													16,
												},
												[]any{alSym("-"), alSym("d"), 1},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("h"),
										[]any{alSym("*"), []any{alSym("xor"), alSym("h"), alSym("eh")}, 1099511628211},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
							},
							[]any{alSym("ret"), alSym("h")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 136}, []any{alSym("=="), alSym("sub"), 56}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}},
							[]any{
								alSym("lim"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("<"), alSym("n"), 32}, alSym("n"), 32},
							},
							[]any{
								alSym("h"),
								alSym("i64"),
								[]any{alSym("*"), []any{alSym("xor"), -3750763034362895579, alSym("sub")}, 1099511628211},
							},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("set!"),
							alSym("h"),
							[]any{alSym("*"), []any{alSym("xor"), alSym("h"), alSym("n")}, 1099511628211},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("lim")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("v"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), alSym("op"), alSym("i"), 8, 16},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("sub"), 56},
										[]any{alSym("=="), []any{alSym("shl"), alSym("v"), 1}, 0},
									},
									[]any{alSym("set!"), alSym("v"), 0},
								},
								[]any{
									alSym("set!"),
									alSym("h"),
									[]any{alSym("*"), []any{alSym("xor"), alSym("h"), alSym("v")}, 1099511628211},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
						[]any{alSym("ret"), alSym("h")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("sub"), 88},
						[]any{alSym("=="), alSym("sub"), 184},
						[]any{alSym("=="), alSym("sub"), 248},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}},
							[]any{
								alSym("lim"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("<"), alSym("n"), 32}, alSym("n"), 32},
							},
							[]any{
								alSym("h"),
								alSym("i64"),
								[]any{alSym("*"), []any{alSym("xor"), -3750763034362895579, alSym("sub")}, 1099511628211},
							},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("set!"),
							alSym("h"),
							[]any{alSym("*"), []any{alSym("xor"), alSym("h"), alSym("n")}, 1099511628211},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("lim")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("ev"), alSym("i64"), 0}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sub"), 248},
									[]any{
										alSym("set!"),
										alSym("ev"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i8"), alSym("op"), alSym("i"), 1, 16},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("sub"), 184},
										[]any{
											alSym("set!"),
											alSym("ev"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("op"), alSym("i"), 4, 16},
											},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("set!"),
												alSym("ev"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i32"), alSym("op"), alSym("i"), 4, 16},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), []any{alSym("shl"), alSym("ev"), 33}, 0},
												[]any{alSym("set!"), alSym("ev"), 0},
											},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("h"),
									[]any{alSym("*"), []any{alSym("xor"), alSym("h"), alSym("ev")}, 1099511628211},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
						[]any{alSym("ret"), alSym("h")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 120}, []any{alSym("=="), alSym("sub"), 152}},
					[]any{
						alSym("progn"),
						[]any{alSym("if"), []any{alSym("<="), alSym("d"), 0}, []any{alSym("ret"), -3750763034362895579}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("op_i"), alSym("i64"), []any{alSym("-"), alSym("w"), 5}},
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 8}, 3},
								},
								[]any{
									alSym("lim"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("<"), alSym("n"), 32}, alSym("n"), 32},
								},
								[]any{
									alSym("h"),
									alSym("i64"),
									[]any{alSym("*"), []any{alSym("xor"), -3750763034362895579, alSym("n")}, 1099511628211},
								},
								[]any{alSym("i"), alSym("i64"), 1},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("call"), "rt_w1d_hash_take", []any{alSym("+"), alSym("lim"), 1}},
									0,
								},
								[]any{alSym("ret"), -3750763034362895579},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("lim"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("s0h"),
											alSym("i64"),
											[]any{
												alSym("call"),
												"rt_w1d_hash_d",
												[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("op_i")}, 8},
												[]any{alSym("-"), alSym("d"), 1},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("h"),
										[]any{alSym("*"), []any{alSym("xor"), alSym("h"), alSym("s0h")}, 1099511628211},
									},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("lim")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("rv"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("op_i")}, alSym("i"), 8, 8},
										},
										[]any{alSym("eh"), alSym("i64"), 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("sub"), 120},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("bits"), alSym("i64"), alSym("rv")}},
											[]any{
												alSym("if"),
												[]any{alSym("=="), []any{alSym("shl"), alSym("bits"), 1}, 0},
												[]any{alSym("set!"), alSym("bits"), 0},
											},
											[]any{alSym("set!"), alSym("eh"), []any{alSym("call"), "rt_w1d_mix_i64", alSym("bits")}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("sar"), []any{alSym("shl"), alSym("rv"), 3}, 3}, alSym("rv")},
											[]any{
												alSym("set!"),
												alSym("eh"),
												[]any{alSym("call"), "rt_w1d_mix_i64", []any{alSym("shl"), alSym("rv"), 3}},
											},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("sign"), alSym("i64"), []any{alSym("if"), []any{alSym(">"), alSym("rv"), 0}, 1, -1}},
													[]any{
														alSym("mag"),
														alSym("i64"),
														[]any{
															alSym("if"),
															[]any{alSym(">"), alSym("rv"), 0},
															alSym("rv"),
															[]any{alSym("-"), 0, alSym("rv")},
														},
													},
													[]any{alSym("l0"), alSym("i64"), []any{alSym("and"), alSym("mag"), 4294967295}},
													[]any{alSym("l1"), alSym("i64"), []any{alSym("shr"), alSym("mag"), 32}},
													[]any{
														alSym("bh0"),
														alSym("i64"),
														[]any{alSym("*"), []any{alSym("xor"), -3750763034362895579, alSym("sign")}, 1099511628211},
													},
													[]any{
														alSym("bh1"),
														alSym("i64"),
														[]any{alSym("*"), []any{alSym("xor"), alSym("bh0"), 2}, 1099511628211},
													},
													[]any{
														alSym("bh2"),
														alSym("i64"),
														[]any{alSym("*"), []any{alSym("xor"), alSym("bh1"), alSym("l0")}, 1099511628211},
													},
												},
												[]any{
													alSym("set!"),
													alSym("eh"),
													[]any{alSym("*"), []any{alSym("xor"), alSym("bh2"), alSym("l1")}, 1099511628211},
												},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("h"),
										[]any{alSym("*"), []any{alSym("xor"), alSym("h"), alSym("eh")}, 1099511628211},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
							},
							[]any{alSym("ret"), alSym("h")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 64}, []any{alSym("=="), alSym("sub"), 96}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_eb_nothash"}},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_mix_i64", alSym("sub")},
			},
		},
		[]any{alSym("tailcall"), "rt_w1d_mix_i64", alSym("w")},
	}
}

// Rebuilds the oversized `rt_w1d_hash_d` routine form from inline quoted heads and same-shard
// pieces so no helper exceeds the function size cap; the result is `equal` to the original.
// local
func xaAirRtW1dHashDForm() any {
	return xaAirRtW1dConcat(
		[]any{
			[]any{
				alSym("routine"),
				"rt_w1d_hash_d",
				[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("d"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cost"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1d_hash_cost", []any{alSym("val->i64"), alSym("x")}, alSym("d")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("cost"), 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("call"),
										"rt_w1d_sb_try_charge",
										[]any{alSym("tc-load"), alSym("base")},
										alSym("cost"),
									},
									0,
								},
								[]any{alSym("ret"), 0},
							},
						},
					},
				},
			},
			[]any{xaAirRtW1dConcat([]any{xaAirRtW1dHashDPiece1(), xaAirRtW1dHashDPiece2()})},
		},
	)
}

// Part 2 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_w1d_sb_fuel_chk` .. `rt_w1d_hnode_replace_slow` (9 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sb_fuel_chk",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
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
							alSym("<"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 328}},
								0,
							},
							0,
						},
					},
					[]any{alSym("call-void"), "rt_sandbox_fuel_err"},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_val_hash",
			[]any{[]any{alSym("x"), alSym("val")}},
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
					[]any{alSym("=="), alSym("tg"), 3},
					[]any{
						alSym("ret"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 13},
					},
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
							[]any{alSym("v"), alSym("i64"), []any{alSym("xor"), alSym("w"), alSym("seed")}},
							[]any{
								alSym("y"),
								alSym("i64"),
								[]any{
									alSym("*"),
									[]any{alSym("xor"), alSym("v"), []any{alSym("shr"), alSym("v"), 30}},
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
						[]any{alSym("ret"), []any{alSym("xor"), alSym("z"), []any{alSym("shr"), alSym("z"), 31}}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 2},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("os"), alSym("i64"), []any{alSym("-"), alSym("w"), 2}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("h"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_w1d_hash_bytes",
											[]any{alSym("+"), alSym("os"), 16},
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("os")}, 8},
										},
									},
								},
								[]any{alSym("call-void"), "rt_w1d_sb_fuel_chk"},
								[]any{alSym("ret"), alSym("h")},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_hash_bytes",
							[]any{alSym("+"), alSym("os"), 16},
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("os")}, 8},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 4},
					[]any{
						alSym("tailcall"),
						"rt_w1d_mix_i64",
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 4}},
							8,
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("tc-load"), alSym("base")}},
					63416,
					262144,
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("h"), alSym("i64"), []any{alSym("call"), "rt_w1d_hash_d", alSym("x"), 16}}},
					[]any{alSym("call-void"), "rt_w1d_sb_fuel_chk"},
					[]any{alSym("ret"), alSym("h")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_map_alloc_slow",
			[]any{[]any{alSym("cnt"), alSym("i64")}, []any{alSym("root"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 24}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6312},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("cnt")},
				[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("root")},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_map_alloc",
			[]any{[]any{alSym("cnt"), alSym("i64")}, []any{alSym("root"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 24}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<="), alSym("nxt"), []any{alSym("hl-get")}},
					[]any{
						alSym("progn"),
						[]any{alSym("hp-set"), alSym("nxt")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6312},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("cnt")},
							[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("root")},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_map_alloc_slow", alSym("cnt"), alSym("root")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_mk1_slow",
			[]any{[]any{alSym("bmap"), alSym("i64")}, []any{alSym("s0"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 24}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6376},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("bmap")},
				[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("s0")},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_mk1",
			[]any{[]any{alSym("bmap"), alSym("i64")}, []any{alSym("s0"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 24}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<="), alSym("nxt"), []any{alSym("hl-get")}},
					[]any{
						alSym("progn"),
						[]any{alSym("hp-set"), alSym("nxt")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6376},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("bmap")},
							[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("s0")},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_hnode_mk1_slow", alSym("bmap"), alSym("s0")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_mk2_slow",
			[]any{
				[]any{alSym("bmap"), alSym("i64")},
				[]any{alSym("s0"), alSym("val")},
				[]any{alSym("s1"), alSym("val")},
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
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 8424},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("bmap")},
				[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("s0")},
				[]any{alSym("store"), alSym("val"), alSym("pp"), 24, alSym("s1")},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_mk2",
			[]any{
				[]any{alSym("bmap"), alSym("i64")},
				[]any{alSym("s0"), alSym("val")},
				[]any{alSym("s1"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), 32}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<="), alSym("nxt"), []any{alSym("hl-get")}},
					[]any{
						alSym("progn"),
						[]any{alSym("hp-set"), alSym("nxt")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}}},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 8424},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("bmap")},
							[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("s0")},
							[]any{alSym("store"), alSym("val"), alSym("pp"), 24, alSym("s1")},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_hnode_mk2_slow", alSym("bmap"), alSym("s0"), alSym("s1")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_replace_slow",
			[]any{
				[]any{alSym("hn"), alSym("val")},
				[]any{alSym("idx"), alSym("i64")},
				[]any{alSym("newel"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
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
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
								0,
							},
							8,
						},
					},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
					[]any{alSym("src"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("p")},
					[]any{alSym("i64->ptr"), alSym("src")},
					alSym("totb"),
				},
				[]any{
					alSym("storex"),
					alSym("val"),
					[]any{alSym("i64->ptr"), alSym("p")},
					alSym("idx"),
					8,
					16,
					alSym("newel"),
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
	}
}

// Part 3 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_w1d_hnode_replace` .. `rt_w1d_hnode_insert_slow` (4 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart03() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_replace",
			[]any{
				[]any{alSym("hn"), alSym("val")},
				[]any{alSym("idx"), alSym("i64")},
				[]any{alSym("newel"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("src"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
					[]any{
						alSym("totb"),
						alSym("i64"),
						[]any{
							alSym("shr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("src")}, 0},
							8,
						},
					},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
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
								[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
								[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("src")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("totb"), 64},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("end64"), alSym("i64"), []any{alSym("-"), alSym("nxt"), 64}}},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										[]any{alSym("i64->ptr"), alSym("end64")},
										0,
										[]any{
											alSym("vload"),
											[]any{alSym("vec"), alSym("i8"), 16},
											alSym("sp"),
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
											alSym("sp"),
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
											alSym("sp"),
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
											alSym("sp"),
											[]any{alSym("-"), alSym("totb"), 16},
										},
									},
									[]any{
										alSym("while"),
										[]any{alSym("u<"), []any{alSym("ptr->i64"), alSym("dp")}, alSym("end64")},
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
											32,
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 32},
										},
										[]any{
											alSym("vstore"),
											[]any{alSym("vec"), alSym("i8"), 16},
											alSym("dp"),
											48,
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 48},
										},
										[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 64}},
										[]any{alSym("set!"), alSym("sp"), []any{alSym("ptr+"), alSym("sp"), 64}},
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
								},
							},
							[]any{
								alSym("storex"),
								alSym("val"),
								[]any{alSym("i64->ptr"), alSym("cur")},
								alSym("idx"),
								8,
								16,
								alSym("newel"),
							},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_hnode_replace_slow", alSym("hn"), alSym("idx"), alSym("newel")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_replace_kv_slow",
			[]any{
				[]any{alSym("hn"), alSym("val")},
				[]any{alSym("idx"), alSym("i64")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("npr"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("k"), alSym("v")}}},
				[]any{alSym("tailcall"), "rt_w1d_hnode_replace", alSym("hn"), alSym("idx"), alSym("npr")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_replace_kv",
			[]any{
				[]any{alSym("hn"), alSym("val")},
				[]any{alSym("idx"), alSym("i64")},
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
						alSym("totb"),
						alSym("i64"),
						[]any{
							alSym("shr"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("hn")}},
								-5,
							},
							8,
						},
					},
					[]any{alSym("need"), alSym("i64"), []any{alSym("+"), alSym("totb"), 24}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("u>"),
						[]any{alSym("+"), []any{alSym("hp-get")}, alSym("need")},
						[]any{alSym("hl-get")},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_hnode_replace_kv_slow",
						alSym("hn"),
						alSym("idx"),
						alSym("k"),
						alSym("v"),
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("need")}},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
					},
					[]any{alSym("hp-set"), alSym("nxt")},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
					[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("k")},
					[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("v")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 24}}},
							[]any{
								alSym("sp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("totb"), 64},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("end64"), alSym("i64"), []any{alSym("-"), alSym("nxt"), 64}}},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("i64->ptr"), alSym("end64")},
									0,
									[]any{
										alSym("vload"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("sp"),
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
										alSym("sp"),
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
										alSym("sp"),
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
										alSym("sp"),
										[]any{alSym("-"), alSym("totb"), 16},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("u<"), []any{alSym("ptr->i64"), alSym("dp")}, alSym("end64")},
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
										32,
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 32},
									},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("dp"),
										48,
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), 48},
									},
									[]any{alSym("set!"), alSym("dp"), []any{alSym("ptr+"), alSym("dp"), 64}},
									[]any{alSym("set!"), alSym("sp"), []any{alSym("ptr+"), alSym("sp"), 64}},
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
							},
						},
						[]any{
							alSym("storex"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 24}},
							alSym("idx"),
							8,
							16,
							[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 1}},
						},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("i64->val"), []any{alSym("or"), []any{alSym("+"), alSym("cur"), 24}, 5}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_insert_slow",
			[]any{
				[]any{alSym("hn"), alSym("val")},
				[]any{alSym("idx"), alSym("i64")},
				[]any{alSym("newel"), alSym("val")},
				[]any{alSym("nbmap"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("old_totb"),
						alSym("i64"),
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
					},
					[]any{
						alSym("nslots"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("-"), alSym("old_totb"), 16}, 3},
					},
					[]any{alSym("new_totb"), alSym("i64"), []any{alSym("+"), alSym("old_totb"), 8}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("new_totb")}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					[]any{alSym("src"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("pp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("new_totb"), 8}, 232},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("nbmap")},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("idx"), 0},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("src"), 16}},
						[]any{alSym("shl"), alSym("idx"), 3},
					},
				},
				[]any{alSym("storex"), alSym("val"), alSym("pp"), alSym("idx"), 8, 16, alSym("newel")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tail"), alSym("i64"), []any{alSym("-"), alSym("nslots"), alSym("idx")}}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("tail"), 0},
						[]any{
							alSym("memcpy"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("p"), []any{alSym("+"), 24, []any{alSym("shl"), alSym("idx"), 3}}},
							},
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("src"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("idx"), 3}}},
							},
							[]any{alSym("shl"), alSym("tail"), 3},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
	}
}

// Part 4 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_w1d_hnode_insert` .. `rt_w1d_hnode_insert_kv` (3 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart04() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_insert",
			[]any{
				[]any{alSym("hn"), alSym("val")},
				[]any{alSym("idx"), alSym("i64")},
				[]any{alSym("newel"), alSym("val")},
				[]any{alSym("nbmap"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("new_totb"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("shr"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("hn")}},
									-5,
								},
								8,
							},
							8,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("u>"),
						[]any{alSym("+"), []any{alSym("hp-get")}, alSym("new_totb")},
						[]any{alSym("hl-get")},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_hnode_insert_slow",
						alSym("hn"),
						alSym("idx"),
						alSym("newel"),
						alSym("nbmap"),
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
						[]any{alSym("pre_b"), alSym("i64"), []any{alSym("shl"), alSym("idx"), 3}},
					},
					[]any{alSym("hp-set"), []any{alSym("+"), alSym("cur"), alSym("new_totb")}},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("dp"),
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("new_totb"), 8}, 232},
					},
					[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("nbmap")},
					[]any{
						alSym("store"),
						alSym("val"),
						alSym("dp"),
						[]any{alSym("+"), 16, alSym("pre_b")},
						alSym("newel"),
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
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
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 5}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_insert_kv_slow",
			[]any{
				[]any{alSym("hn"), alSym("val")},
				[]any{alSym("idx"), alSym("i64")},
				[]any{alSym("nbmap"), alSym("i64")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("npr"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("k"), alSym("v")}}},
				[]any{
					alSym("tailcall"),
					"rt_w1d_hnode_insert",
					alSym("hn"),
					alSym("idx"),
					alSym("npr"),
					alSym("nbmap"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_insert_kv",
			[]any{
				[]any{alSym("hn"), alSym("val")},
				[]any{alSym("idx"), alSym("i64")},
				[]any{alSym("nbmap"), alSym("i64")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("need"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("shr"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("hn")}},
									-5,
								},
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
					[]any{
						alSym("tailcall"),
						"rt_w1d_hnode_insert_kv_slow",
						alSym("hn"),
						alSym("idx"),
						alSym("nbmap"),
						alSym("k"),
						alSym("v"),
					},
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
							[]any{alSym("pre_b"), alSym("i64"), []any{alSym("shl"), alSym("idx"), 3}},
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
									alSym("sp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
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
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("hn_p"), 5}}},
					},
				},
			},
		},
	}
}

// Part 5 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_w1d_hnode_remove_slow` .. `rt_w1d_map_str_leaf_slow` (5 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart05() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_remove_slow",
			[]any{
				[]any{alSym("hn"), alSym("val")},
				[]any{alSym("idx"), alSym("i64")},
				[]any{alSym("nbmap"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("old_totb"),
						alSym("i64"),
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
					},
					[]any{
						alSym("nslots"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("-"), alSym("old_totb"), 16}, 3},
					},
					[]any{alSym("new_totb"), alSym("i64"), []any{alSym("-"), alSym("old_totb"), 8}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("new_totb")}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					[]any{alSym("src"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("pp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("new_totb"), 8}, 232},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("nbmap")},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("idx"), 0},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("src"), 16}},
						[]any{alSym("shl"), alSym("idx"), 3},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tail"),
							alSym("i64"),
							[]any{alSym("-"), []any{alSym("-"), alSym("nslots"), alSym("idx")}, 1},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("tail"), 0},
						[]any{
							alSym("memcpy"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("p"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("idx"), 3}}},
							},
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("src"), []any{alSym("+"), 24, []any{alSym("shl"), alSym("idx"), 3}}},
							},
							[]any{alSym("shl"), alSym("tail"), 3},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_remove",
			[]any{
				[]any{alSym("hn"), alSym("val")},
				[]any{alSym("idx"), alSym("i64")},
				[]any{alSym("nbmap"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("src"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
					[]any{
						alSym("old_totb"),
						alSym("i64"),
						[]any{
							alSym("shr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("src")}, 0},
							8,
						},
					},
					[]any{alSym("new_totb"), alSym("i64"), []any{alSym("-"), alSym("old_totb"), 8}},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("cur"), alSym("new_totb")}},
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
								[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
								[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("src")}},
								[]any{alSym("pre_b"), alSym("i64"), []any{alSym("shl"), alSym("idx"), 3}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("dp"),
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("new_totb"), 8}, 232},
							},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 8, alSym("nbmap")},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("pre_b"), 0},
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("pre_b"), 64},
									[]any{
										alSym("memcpy"),
										[]any{alSym("ptr+"), alSym("dp"), 16},
										[]any{alSym("ptr+"), alSym("sp"), 16},
										alSym("pre_b"),
									},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("pre_b"), 16},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("dpre"), alSym("ptr"), []any{alSym("ptr+"), alSym("dp"), 16}},
												[]any{alSym("spre"), alSym("ptr"), []any{alSym("ptr+"), alSym("sp"), 16}},
												[]any{alSym("end"), alSym("i64"), []any{alSym("-"), alSym("pre_b"), 16}},
												[]any{alSym("off"), alSym("i64"), 0},
											},
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("dpre"),
												alSym("end"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("spre"), alSym("end")},
											},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("off"), alSym("end")},
												[]any{
													alSym("vstore"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("dpre"),
													alSym("off"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("spre"), alSym("off")},
												},
												[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), 16}},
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
										[]any{alSym("-"), []any{alSym("-"), alSym("new_totb"), 16}, alSym("pre_b")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("tail_b"), 0},
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("tail_b"), 64},
										[]any{
											alSym("memcpy"),
											[]any{alSym("ptr+"), alSym("dp"), []any{alSym("+"), 16, alSym("pre_b")}},
											[]any{alSym("ptr+"), alSym("sp"), []any{alSym("+"), 24, alSym("pre_b")}},
											alSym("tail_b"),
										},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("tail_b"), 16},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("dtail"),
														alSym("ptr"),
														[]any{alSym("ptr+"), alSym("dp"), []any{alSym("+"), 16, alSym("pre_b")}},
													},
													[]any{
														alSym("stail"),
														alSym("ptr"),
														[]any{alSym("ptr+"), alSym("sp"), []any{alSym("+"), 24, alSym("pre_b")}},
													},
													[]any{alSym("end"), alSym("i64"), []any{alSym("-"), alSym("tail_b"), 16}},
													[]any{alSym("off"), alSym("i64"), 0},
												},
												[]any{
													alSym("vstore"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("dtail"),
													alSym("end"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("stail"), alSym("end")},
												},
												[]any{
													alSym("while"),
													[]any{alSym("<"), alSym("off"), alSym("end")},
													[]any{
														alSym("vstore"),
														[]any{alSym("vec"), alSym("i8"), 16},
														alSym("dtail"),
														alSym("off"),
														[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("stail"), alSym("off")},
													},
													[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), 16}},
												},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dp"),
												[]any{alSym("+"), 16, alSym("pre_b")},
												[]any{alSym("load"), alSym("i64"), alSym("sp"), []any{alSym("+"), 24, alSym("pre_b")}},
											},
										},
									},
								},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_hnode_remove_slow", alSym("hn"), alSym("idx"), alSym("nbmap")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_merge2",
			[]any{
				[]any{alSym("p0"), alSym("val")},
				[]any{alSym("p1"), alSym("val")},
				[]any{alSym("h0_rem"), alSym("i64")},
				[]any{alSym("h1_rem"), alSym("i64")},
				[]any{alSym("depth"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("depth"), 65},
				[]any{alSym("tailcall"), "rt_w1d_hnode_mk2", 4294967296, alSym("p0"), alSym("p1")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("i0"), alSym("i64"), []any{alSym("and"), alSym("h0_rem"), 31}},
					[]any{alSym("i1"), alSym("i64"), []any{alSym("and"), alSym("h1_rem"), 31}},
					[]any{
						alSym("b0"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("loadx"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
								alSym("i0"),
								4,
								0,
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("i0"), alSym("i1")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sub"),
								alSym("val"),
								[]any{
									alSym("call"),
									"rt_w1d_hnode_merge2",
									alSym("p0"),
									alSym("p1"),
									[]any{alSym("shr"), alSym("h0_rem"), 5},
									[]any{alSym("shr"), alSym("h1_rem"), 5},
									[]any{alSym("+"), alSym("depth"), 5},
								},
							},
						},
						[]any{alSym("tailcall"), "rt_w1d_hnode_mk1", alSym("b0"), alSym("sub")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("b1"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("loadx"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
									alSym("i1"),
									4,
									0,
								},
							},
						},
						[]any{alSym("bm"), alSym("i64"), []any{alSym("or"), alSym("b0"), alSym("b1")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("i0"), alSym("i1")},
						[]any{alSym("tailcall"), "rt_w1d_hnode_mk2", alSym("bm"), alSym("p0"), alSym("p1")},
						[]any{alSym("tailcall"), "rt_w1d_hnode_mk2", alSym("bm"), alSym("p1"), alSym("p0")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_map_id_coll",
			[]any{
				[]any{alSym("hn"), alSym("val")},
				[]any{alSym("kw"), alSym("i64")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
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
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("ns")},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), []any{alSym("and"), alSym("i"), 63}, 63},
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						},
						[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
					},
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
								alSym("pp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pr")}, 1}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("pp"), 8}},
								alSym("kw"),
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("mode"), 1},
								[]any{alSym("ret"), []any{alSym("load"), alSym("val"), alSym("pp"), 16}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("mode"), 2},
									[]any{alSym("ret"), []any{alSym("true")}},
									[]any{alSym("ret"), alSym("pr")},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("mode"), 0},
						[]any{alSym("i64->val"), 0},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_map_str_leaf_slow",
			[]any{
				[]any{alSym("el"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("pkw"),
						alSym("i64"),
						[]any{
							alSym("val->i64"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el")}, 1}},
								8,
							},
						},
					},
					[]any{alSym("ko"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("k")}, 2}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ko")}, 8},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("pkw"), 7}, 2},
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 6},
							alSym("slen"),
						},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("mode"), 0},
							[]any{alSym("i64->val"), 0},
							[]any{nil},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("po"), alSym("i64"), []any{alSym("-"), alSym("pkw"), 2}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("call"),
									"rt_w1d_eq_bytes",
									[]any{alSym("+"), alSym("po"), 16},
									[]any{alSym("+"), alSym("ko"), 16},
									alSym("slen"),
								},
								0,
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("mode"), 1},
								[]any{
									alSym("ret"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el")}, 1}},
										16,
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("mode"), 2},
									[]any{alSym("ret"), []any{alSym("true")}},
									[]any{alSym("ret"), alSym("el")},
								},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("mode"), 0},
									[]any{alSym("i64->val"), 0},
									[]any{nil},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("call"),
								"rt_w1d_eq_bytes_raw",
								[]any{alSym("+"), alSym("po"), 16},
								alSym("slen"),
								[]any{alSym("+"), alSym("ko"), 16},
								alSym("slen"),
							},
							0,
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("mode"), 1},
							[]any{
								alSym("ret"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el")}, 1}},
									16,
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("mode"), 2},
								[]any{alSym("ret"), []any{alSym("true")}},
								[]any{alSym("ret"), alSym("el")},
							},
						},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("mode"), 0},
							[]any{alSym("i64->val"), 0},
							[]any{nil},
						},
					},
				},
			},
		},
	}
}

// Part 6 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_w1d_map_str_coll` .. `rt_w1d_map_str_leaf_get` (4 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart06() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_map_str_coll",
			[]any{
				[]any{alSym("hn"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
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
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("k")}, 2}},
							8,
						},
					},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("ns")},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), []any{alSym("and"), alSym("i"), 63}, 63},
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						},
						[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
					},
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
								alSym("pkw"),
								alSym("i64"),
								[]any{
									alSym("val->i64"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pr")}, 1}},
										8,
									},
								},
							},
							[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("pkw"), alSym("kw")},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("mode"), 1},
								[]any{
									alSym("ret"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pr")}, 1}},
										16,
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("mode"), 2},
									[]any{alSym("ret"), []any{alSym("true")}},
									[]any{alSym("ret"), alSym("pr")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), []any{alSym("and"), alSym("pkw"), 7}, 2},
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("pkw"), 2}},
										8,
									},
									alSym("slen"),
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("ko"), alSym("i64"), []any{alSym("-"), alSym("kw"), 2}},
									[]any{
										alSym("eq"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
											[]any{
												alSym("call"),
												"rt_w1d_eq_bytes",
												[]any{alSym("+"), []any{alSym("-"), alSym("pkw"), 2}, 16},
												[]any{alSym("+"), alSym("ko"), 16},
												alSym("slen"),
											},
											[]any{
												alSym("call"),
												"rt_w1d_eq_bytes_raw",
												[]any{alSym("+"), []any{alSym("-"), alSym("pkw"), 2}, 16},
												alSym("slen"),
												[]any{alSym("+"), alSym("ko"), 16},
												alSym("slen"),
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("eq"), 0},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("mode"), 1},
										[]any{
											alSym("ret"),
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pr")}, 1}},
												16,
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("mode"), 2},
											[]any{alSym("ret"), []any{alSym("true")}},
											[]any{alSym("ret"), alSym("pr")},
										},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("mode"), 0},
						[]any{alSym("i64->val"), 0},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_map_find_slow_eq",
			[]any{
				[]any{alSym("root"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("mode"), alSym("i64")},
				[]any{alSym("rem"), alSym("i64")},
				[]any{alSym("slim"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cur"), alSym("val"), alSym("root")},
					[]any{alSym("h_full"), alSym("i64"), []any{alSym("call"), "rt_val_hash", alSym("k")}},
					[]any{alSym("h"), alSym("i64"), alSym("h_full")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cp_i"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 5}},
							[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cp_i")}},
							[]any{alSym("bm"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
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
												[]any{alSym("shr"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}, 8},
												16,
											},
											3,
										},
									},
									[]any{alSym("i"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("ns")},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("=="), []any{alSym("and"), alSym("i"), 63}, 63},
											[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
										},
										[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("pr"),
												alSym("val"),
												[]any{
													alSym("loadx"),
													alSym("val"),
													[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 5}},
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
											[]any{
												alSym("eq"),
												alSym("i64"),
												[]any{alSym("call"), "rt_w1d_key_eq_rem", alSym("pk"), alSym("k"), alSym("rem"), alSym("slim")},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("eq"), 1},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("mode"), 1},
												[]any{
													alSym("ret"),
													[]any{
														alSym("load"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pr")}, 1}},
														16,
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("mode"), 2},
													[]any{alSym("ret"), []any{alSym("true")}},
													[]any{alSym("ret"), alSym("pr")},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("eq"), 2},
											[]any{alSym("ret"), []any{alSym("i64->val"), 2}},
										},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("mode"), 0},
										[]any{alSym("i64->val"), 0},
										[]any{nil},
									},
								},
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
								[]any{
									alSym("ret"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("mode"), 0},
										[]any{alSym("i64->val"), 0},
										[]any{nil},
									},
								},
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
										alSym("let*"),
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
											[]any{
												alSym("eq"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_w1d_key_eq_rem",
													alSym("pk"),
													alSym("k"),
													[]any{alSym("or"), alSym("rem"), 1},
													alSym("slim"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("eq"), 1},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("mode"), 1},
												[]any{
													alSym("ret"),
													[]any{
														alSym("load"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el")}, 1}},
														16,
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("mode"), 2},
													[]any{alSym("ret"), []any{alSym("true")}},
													[]any{alSym("ret"), alSym("el")},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("eq"), 2},
											[]any{
												alSym("if"),
												[]any{alSym("=="), []any{alSym("call"), "rt_val_hash", alSym("pk")}, alSym("h_full")},
												[]any{
													alSym("if"),
													[]any{alSym("!="), []any{alSym("and"), alSym("rem"), 1}, 0},
													[]any{alSym("ret"), []any{alSym("i64->val"), 2}},
													[]any{alSym("call-void"), "rt_err_depth"},
												},
											},
										},
										[]any{
											alSym("ret"),
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("mode"), 0},
												[]any{alSym("i64->val"), 0},
												[]any{nil},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("cur"), alSym("el")},
								[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
							},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("mode"), 0},
						[]any{alSym("i64->val"), 0},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_map_find_slow",
			[]any{
				[]any{alSym("root"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_map_find_slow_eq",
				alSym("root"),
				alSym("k"),
				alSym("mode"),
				1024,
				-1,
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_map_str_leaf_get",
			[]any{
				[]any{alSym("el"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("pkw"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
					[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pkw"), 7}, 2},
					[]any{alSym("ret"), []any{nil}},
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
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 6},
							alSym("slen"),
						},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("slen"), 8},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("slen"), 16},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("eq"),
										alSym("b1"),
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
									},
									[]any{
										alSym("v"),
										alSym("val"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
									},
								},
								[]any{alSym("ret"), []any{alSym("select"), alSym("eq"), alSym("v"), []any{nil}}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("d0"),
										alSym("i64"),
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
									},
									[]any{
										alSym("d1"),
										alSym("i64"),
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
									},
									[]any{
										alSym("v"),
										alSym("val"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
									},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("select"),
										[]any{alSym("=="), []any{alSym("or"), alSym("d0"), alSym("d1")}, 0},
										alSym("v"),
										[]any{nil},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("slen"), 4},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("eq"),
									alSym("b1"),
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
								},
								[]any{
									alSym("v"),
									alSym("val"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
								},
							},
							[]any{alSym("ret"), []any{alSym("select"), alSym("eq"), alSym("v"), []any{nil}}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("slen"), 0},
						[]any{
							alSym("ret"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("mid"), alSym("i64"), []any{alSym("shr"), alSym("slen"), 1}},
							[]any{
								alSym("d"),
								alSym("i64"),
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
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("slen"), 1, 13},
											},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 13},
											},
										},
										[]any{
											alSym("xor"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("mid"), 1, 14},
											},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("mid"), 1, 14},
											},
										},
									},
								},
							},
							[]any{
								alSym("v"),
								alSym("val"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
							},
						},
						[]any{
							alSym("ret"),
							[]any{alSym("select"), []any{alSym("=="), alSym("d"), 0}, alSym("v"), []any{nil}},
						},
					},
				},
			},
		},
	}
}

// Part 7 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_w1d_map_str_leaf_has` .. `rt_w1d_map_str_long` (4 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart07() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_map_str_leaf_has",
			[]any{[]any{alSym("k"), alSym("val")}, []any{alSym("pkw"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pkw"), 7}, 2},
					[]any{alSym("ret"), []any{nil}},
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
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 6},
							alSym("slen"),
						},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("slen"), 8},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("slen"), 16},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("eq"),
										alSym("b1"),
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
									},
								},
								[]any{alSym("ret"), []any{alSym("select"), alSym("eq"), []any{alSym("true")}, []any{nil}}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("d0"),
										alSym("i64"),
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
									},
									[]any{
										alSym("d1"),
										alSym("i64"),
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
									},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("select"),
										[]any{alSym("=="), []any{alSym("or"), alSym("d0"), alSym("d1")}, 0},
										[]any{alSym("true")},
										[]any{nil},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("slen"), 4},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("eq"),
									alSym("b1"),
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
								},
							},
							[]any{alSym("ret"), []any{alSym("select"), alSym("eq"), []any{alSym("true")}, []any{nil}}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("slen"), 0},
						[]any{alSym("ret"), []any{alSym("true")}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("mid"), alSym("i64"), []any{alSym("shr"), alSym("slen"), 1}},
							[]any{
								alSym("d"),
								alSym("i64"),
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
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("slen"), 1, 13},
											},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 13},
											},
										},
										[]any{
											alSym("xor"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("mid"), 1, 14},
											},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("mid"), 1, 14},
											},
										},
									},
								},
							},
						},
						[]any{
							alSym("ret"),
							[]any{alSym("select"), []any{alSym("=="), alSym("d"), 0}, []any{alSym("true")}, []any{nil}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_map_str_leaf_pair",
			[]any{
				[]any{alSym("el"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("pkw"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
					[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pkw"), 7}, 2},
					[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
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
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 6},
							alSym("slen"),
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("slen"), 8},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("slen"), 16},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("eq"),
										alSym("b1"),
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
									},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("select"),
										alSym("eq"),
										[]any{alSym("i64->val"), alSym("ew")},
										[]any{alSym("i64->val"), 0},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("d0"),
										alSym("i64"),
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
									},
									[]any{
										alSym("d1"),
										alSym("i64"),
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
									},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("select"),
										[]any{alSym("=="), []any{alSym("or"), alSym("d0"), alSym("d1")}, 0},
										[]any{alSym("i64->val"), alSym("ew")},
										[]any{alSym("i64->val"), 0},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("slen"), 4},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("eq"),
									alSym("b1"),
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
								},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("select"),
									alSym("eq"),
									[]any{alSym("i64->val"), alSym("ew")},
									[]any{alSym("i64->val"), 0},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("slen"), 0},
						[]any{alSym("ret"), []any{alSym("i64->val"), alSym("ew")}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("mid"), alSym("i64"), []any{alSym("shr"), alSym("slen"), 1}},
							[]any{
								alSym("d"),
								alSym("i64"),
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
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("slen"), 1, 13},
											},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("slen"), 1, 13},
											},
										},
										[]any{
											alSym("xor"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("mid"), 1, 14},
											},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("mid"), 1, 14},
											},
										},
									},
								},
							},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("select"),
								[]any{alSym("=="), alSym("d"), 0},
								[]any{alSym("i64->val"), alSym("ew")},
								[]any{alSym("i64->val"), 0},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_map_str_probe_h",
			[]any{
				[]any{alSym("root"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("h_in"), alSym("i64")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cur_w"), alSym("i64"), []any{alSym("val->i64"), alSym("root")}},
					[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
					[]any{alSym("h"), alSym("i64"), alSym("h_in")},
					[]any{
						alSym("bm"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("trunc"), alSym("i32"), alSym("bm")}, -1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ew"),
								alSym("i64"),
								[]any{
									alSym("val->i64"),
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), alSym("cur_w")},
										[]any{alSym("and"), alSym("h"), 31},
										8,
										11,
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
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
									[]any{alSym("=="), alSym("mode"), 1},
									[]any{
										alSym("ret"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
									},
									[]any{
										alSym("ret"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("mode"), 2},
											[]any{alSym("true")},
											[]any{alSym("i64->val"), alSym("ew")},
										},
									},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_map_str_leaf_slow",
									[]any{alSym("i64->val"), alSym("ew")},
									alSym("k"),
									alSym("mode"),
								},
							},
						},
						[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
						[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
						[]any{
							alSym("set!"),
							alSym("bm"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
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
						alSym("while"),
						[]any{alSym("=="), 1, 1},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("bit"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
									[]any{
										alSym("tailcall"),
										"rt_w1d_map_str_coll",
										[]any{alSym("i64->val"), alSym("cur_w")},
										alSym("k"),
										alSym("mode"),
									},
									[]any{
										alSym("ret"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("mode"), 0},
											[]any{alSym("i64->val"), 0},
											[]any{nil},
										},
									},
								},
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
										alSym("ew"),
										alSym("i64"),
										[]any{
											alSym("val->i64"),
											[]any{
												alSym("loadx"),
												alSym("val"),
												[]any{alSym("i64->ptr"), alSym("cur_w")},
												alSym("slot_idx"),
												8,
												11,
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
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
											[]any{alSym("=="), alSym("mode"), 1},
											[]any{
												alSym("ret"),
												[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
											},
											[]any{
												alSym("ret"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("mode"), 2},
													[]any{alSym("true")},
													[]any{alSym("i64->val"), alSym("ew")},
												},
											},
										},
										[]any{
											alSym("tailcall"),
											"rt_w1d_map_str_leaf_slow",
											[]any{alSym("i64->val"), alSym("ew")},
											alSym("k"),
											alSym("mode"),
										},
									},
								},
								[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
								[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
								[]any{
									alSym("set!"),
									alSym("bm"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
								},
							},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("mode"), 0},
						[]any{alSym("i64->val"), 0},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_map_str_long",
			[]any{
				[]any{alSym("root"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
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
				[]any{
					alSym("tailcall"),
					"rt_w1d_map_str_probe_h",
					alSym("root"),
					alSym("k"),
					alSym("h"),
					alSym("mode"),
				},
			},
		},
	}
}

// Part 8 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_w1d_map_get_str`, verbatim in template order.
// local
func xaAirRtW1dHamtPart08() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_map_get_str",
			[]any{[]any{alSym("root"), alSym("val")}, []any{alSym("k"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_w1d_map_find_slow", alSym("root"), alSym("k"), 1},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("root")}},
					[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 6},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("slen"), 32},
					[]any{
						alSym("tailcall"),
						"rt_w1d_map_str_long",
						[]any{alSym("i64->val"), alSym("rw")},
						[]any{alSym("i64->val"), alSym("kw")},
						1,
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("bm"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
						},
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
							alSym("if"),
							[]any{alSym("<="), alSym("slen"), 16},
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
								alSym("let*"),
								[]any{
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
								},
								[]any{
									alSym("set!"),
									alSym("h"),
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
						alSym("let"),
						[]any{
							[]any{alSym("cur_w"), alSym("i64"), alSym("rw")},
							[]any{
								alSym("bt"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("trunc"), alSym("i32"), alSym("bm")}, -1},
							[]any{
								alSym("while"),
								[]any{alSym("=="), []any{alSym("trunc"), alSym("i32"), alSym("bm")}, -1},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("ew"),
											alSym("i64"),
											[]any{
												alSym("val->i64"),
												[]any{
													alSym("loadx"),
													alSym("val"),
													[]any{alSym("i64->ptr"), alSym("cur_w")},
													[]any{alSym("and"), alSym("h"), 31},
													8,
													11,
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("pkw"),
													alSym("i64"),
													[]any{
														alSym("val->i64"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("pkw"), alSym("kw")},
												[]any{
													alSym("ret"),
													[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
												},
												[]any{
													alSym("tailcall"),
													"rt_w1d_map_str_leaf_get",
													[]any{alSym("i64->val"), alSym("ew")},
													[]any{alSym("i64->val"), alSym("kw")},
													alSym("pkw"),
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
									[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
									[]any{
										alSym("set!"),
										alSym("bm"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
									},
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
											[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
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
											alSym("ew"),
											alSym("i64"),
											[]any{
												alSym("val->i64"),
												[]any{
													alSym("loadx"),
													alSym("val"),
													[]any{alSym("i64->ptr"), alSym("cur_w")},
													alSym("slot_idx"),
													8,
													11,
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("ew"), 4}, 0},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
											[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
											[]any{
												alSym("set!"),
												alSym("bm"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("pkw"),
													alSym("i64"),
													[]any{
														alSym("val->i64"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("pkw"), alSym("kw")},
												[]any{
													alSym("ret"),
													[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), alSym("pkw"), 7}, 2},
												[]any{alSym("ret"), []any{nil}},
											},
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
														alSym("!="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 6},
														alSym("kl"),
													},
													[]any{alSym("ret"), []any{nil}},
												},
												[]any{
													alSym("if"),
													[]any{alSym("u>"), alSym("kl"), 16},
													[]any{
														alSym("tailcall"),
														"rt_w1d_map_str_leaf_get",
														[]any{alSym("i64->val"), alSym("ew")},
														[]any{alSym("i64->val"), alSym("kw")},
														alSym("pkw"),
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym(">="), alSym("kl"), 8},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("eq"),
																alSym("b1"),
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
																			[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 6},
																			[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 6},
																		},
																	},
																	0,
																},
															},
														},
														[]any{
															alSym("ret"),
															[]any{
																alSym("select"),
																alSym("eq"),
																[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
																[]any{nil},
															},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym(">="), alSym("kl"), 4},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("eq"),
																alSym("b1"),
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
																				[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 10},
																			},
																			[]any{
																				alSym("zext"),
																				alSym("i64"),
																				[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 10},
																			},
																		},
																	},
																	0,
																},
															},
														},
														[]any{
															alSym("ret"),
															[]any{
																alSym("select"),
																alSym("eq"),
																[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
																[]any{nil},
															},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("kl"), 0},
													[]any{
														alSym("ret"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
													},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("d"),
															alSym("i64"),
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
																		[]any{
																			alSym("zext"),
																			alSym("i64"),
																			[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 13},
																		},
																		[]any{
																			alSym("zext"),
																			alSym("i64"),
																			[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 13},
																		},
																	},
																	[]any{
																		alSym("xor"),
																		[]any{
																			alSym("zext"),
																			alSym("i64"),
																			[]any{
																				alSym("loadx"),
																				alSym("i8"),
																				[]any{alSym("i64->ptr"), alSym("pkw")},
																				[]any{alSym("shr"), alSym("kl"), 1},
																				1,
																				14,
																			},
																		},
																		[]any{
																			alSym("zext"),
																			alSym("i64"),
																			[]any{
																				alSym("loadx"),
																				alSym("i8"),
																				[]any{alSym("i64->ptr"), alSym("kw")},
																				[]any{alSym("shr"), alSym("kl"), 1},
																				1,
																				14,
																			},
																		},
																	},
																},
															},
														},
													},
													[]any{
														alSym("ret"),
														[]any{
															alSym("select"),
															[]any{alSym("=="), alSym("d"), 0},
															[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
															[]any{nil},
														},
													},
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
								[]any{
									[]any{
										alSym("bit"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
										[]any{
											alSym("tailcall"),
											"rt_w1d_map_str_coll",
											[]any{alSym("i64->val"), alSym("cur_w")},
											[]any{alSym("i64->val"), alSym("kw")},
											1,
										},
										[]any{alSym("ret"), []any{nil}},
									},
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
											alSym("ew"),
											alSym("i64"),
											[]any{
												alSym("val->i64"),
												[]any{
													alSym("loadx"),
													alSym("val"),
													[]any{alSym("i64->ptr"), alSym("cur_w")},
													alSym("slot_idx"),
													8,
													11,
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
										[]any{alSym("progn"), []any{alSym("set!"), alSym("cur_w"), alSym("ew")}, []any{alSym("break")}},
									},
									[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
									[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
									[]any{
										alSym("set!"),
										alSym("bm"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
									},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("pkw"),
									alSym("i64"),
									[]any{
										alSym("val->i64"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur_w")}, 7},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("pkw"), alSym("kw")},
								[]any{
									alSym("ret"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur_w")}, 15},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("pkw"), 7}, 2},
								[]any{alSym("ret"), []any{nil}},
							},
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
										alSym("!="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 6},
										alSym("kl"),
									},
									[]any{alSym("ret"), []any{nil}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("kl"), 16},
									[]any{
										alSym("tailcall"),
										"rt_w1d_map_str_leaf_get",
										[]any{alSym("i64->val"), alSym("cur_w")},
										[]any{alSym("i64->val"), alSym("kw")},
										alSym("pkw"),
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("kl"), 8},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("eq"),
												alSym("b1"),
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
															[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 6},
															[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 6},
														},
													},
													0,
												},
											},
										},
										[]any{
											alSym("ret"),
											[]any{
												alSym("select"),
												alSym("eq"),
												[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur_w")}, 15},
												[]any{nil},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("kl"), 4},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("eq"),
												alSym("b1"),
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
																[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 10},
															},
															[]any{
																alSym("zext"),
																alSym("i64"),
																[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 10},
															},
														},
													},
													0,
												},
											},
										},
										[]any{
											alSym("ret"),
											[]any{
												alSym("select"),
												alSym("eq"),
												[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur_w")}, 15},
												[]any{nil},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("kl"), 0},
									[]any{
										alSym("ret"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur_w")}, 15},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("d"),
											alSym("i64"),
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
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 13},
														},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 13},
														},
													},
													[]any{
														alSym("xor"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("loadx"),
																alSym("i8"),
																[]any{alSym("i64->ptr"), alSym("pkw")},
																[]any{alSym("shr"), alSym("kl"), 1},
																1,
																14,
															},
														},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("loadx"),
																alSym("i8"),
																[]any{alSym("i64->ptr"), alSym("kw")},
																[]any{alSym("shr"), alSym("kl"), 1},
																1,
																14,
															},
														},
													},
												},
											},
										},
									},
									[]any{
										alSym("ret"),
										[]any{
											alSym("select"),
											[]any{alSym("=="), alSym("d"), 0},
											[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur_w")}, 15},
											[]any{nil},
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

// Part 9 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_w1d_map_has_str`, verbatim in template order.
// local
func xaAirRtW1dHamtPart09() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_map_has_str",
			[]any{[]any{alSym("root"), alSym("val")}, []any{alSym("k"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_w1d_map_find_slow", alSym("root"), alSym("k"), 2},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("root")}},
					[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 6},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("slen"), 32},
					[]any{
						alSym("tailcall"),
						"rt_w1d_map_str_long",
						[]any{alSym("i64->val"), alSym("rw")},
						[]any{alSym("i64->val"), alSym("kw")},
						2,
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("bm"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
						},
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
							alSym("if"),
							[]any{alSym("<="), alSym("slen"), 16},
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
								alSym("let*"),
								[]any{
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
								},
								[]any{
									alSym("set!"),
									alSym("h"),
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
						alSym("let"),
						[]any{
							[]any{alSym("cur_w"), alSym("i64"), alSym("rw")},
							[]any{
								alSym("bt"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("trunc"), alSym("i32"), alSym("bm")}, -1},
							[]any{
								alSym("while"),
								[]any{alSym("=="), []any{alSym("trunc"), alSym("i32"), alSym("bm")}, -1},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("ew"),
											alSym("i64"),
											[]any{
												alSym("val->i64"),
												[]any{
													alSym("loadx"),
													alSym("val"),
													[]any{alSym("i64->ptr"), alSym("cur_w")},
													[]any{alSym("and"), alSym("h"), 31},
													8,
													11,
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("pkw"),
													alSym("i64"),
													[]any{
														alSym("val->i64"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("pkw"), alSym("kw")},
												[]any{alSym("ret"), []any{alSym("true")}},
												[]any{
													alSym("tailcall"),
													"rt_w1d_map_str_leaf_has",
													[]any{alSym("i64->val"), alSym("kw")},
													alSym("pkw"),
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
									[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
									[]any{
										alSym("set!"),
										alSym("bm"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
									},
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
											[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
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
											alSym("ew"),
											alSym("i64"),
											[]any{
												alSym("val->i64"),
												[]any{
													alSym("loadx"),
													alSym("val"),
													[]any{alSym("i64->ptr"), alSym("cur_w")},
													alSym("slot_idx"),
													8,
													11,
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("ew"), 4}, 0},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
											[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
											[]any{
												alSym("set!"),
												alSym("bm"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("pkw"),
													alSym("i64"),
													[]any{
														alSym("val->i64"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("pkw"), alSym("kw")},
												[]any{alSym("ret"), []any{alSym("true")}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), alSym("pkw"), 7}, 2},
												[]any{alSym("ret"), []any{nil}},
											},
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
														alSym("!="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 6},
														alSym("kl"),
													},
													[]any{alSym("ret"), []any{nil}},
												},
												[]any{
													alSym("if"),
													[]any{alSym("u>"), alSym("kl"), 16},
													[]any{
														alSym("tailcall"),
														"rt_w1d_map_str_leaf_has",
														[]any{alSym("i64->val"), alSym("kw")},
														alSym("pkw"),
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym(">="), alSym("kl"), 8},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("eq"),
																alSym("b1"),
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
																			[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 6},
																			[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 6},
																		},
																	},
																	0,
																},
															},
														},
														[]any{alSym("ret"), []any{alSym("select"), alSym("eq"), []any{alSym("true")}, []any{nil}}},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym(">="), alSym("kl"), 4},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("eq"),
																alSym("b1"),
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
																				[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 10},
																			},
																			[]any{
																				alSym("zext"),
																				alSym("i64"),
																				[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 10},
																			},
																		},
																	},
																	0,
																},
															},
														},
														[]any{alSym("ret"), []any{alSym("select"), alSym("eq"), []any{alSym("true")}, []any{nil}}},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("kl"), 0},
													[]any{alSym("ret"), []any{alSym("true")}},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("d"),
															alSym("i64"),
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
																		[]any{
																			alSym("zext"),
																			alSym("i64"),
																			[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 13},
																		},
																		[]any{
																			alSym("zext"),
																			alSym("i64"),
																			[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 13},
																		},
																	},
																	[]any{
																		alSym("xor"),
																		[]any{
																			alSym("zext"),
																			alSym("i64"),
																			[]any{
																				alSym("loadx"),
																				alSym("i8"),
																				[]any{alSym("i64->ptr"), alSym("pkw")},
																				[]any{alSym("shr"), alSym("kl"), 1},
																				1,
																				14,
																			},
																		},
																		[]any{
																			alSym("zext"),
																			alSym("i64"),
																			[]any{
																				alSym("loadx"),
																				alSym("i8"),
																				[]any{alSym("i64->ptr"), alSym("kw")},
																				[]any{alSym("shr"), alSym("kl"), 1},
																				1,
																				14,
																			},
																		},
																	},
																},
															},
														},
													},
													[]any{
														alSym("ret"),
														[]any{alSym("select"), []any{alSym("=="), alSym("d"), 0}, []any{alSym("true")}, []any{nil}},
													},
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
								[]any{
									[]any{
										alSym("bit"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
										[]any{
											alSym("tailcall"),
											"rt_w1d_map_str_coll",
											[]any{alSym("i64->val"), alSym("cur_w")},
											[]any{alSym("i64->val"), alSym("kw")},
											2,
										},
										[]any{alSym("ret"), []any{nil}},
									},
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
											alSym("ew"),
											alSym("i64"),
											[]any{
												alSym("val->i64"),
												[]any{
													alSym("loadx"),
													alSym("val"),
													[]any{alSym("i64->ptr"), alSym("cur_w")},
													alSym("slot_idx"),
													8,
													11,
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
										[]any{alSym("progn"), []any{alSym("set!"), alSym("cur_w"), alSym("ew")}, []any{alSym("break")}},
									},
									[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
									[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
									[]any{
										alSym("set!"),
										alSym("bm"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
									},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("pkw"),
									alSym("i64"),
									[]any{
										alSym("val->i64"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur_w")}, 7},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("pkw"), alSym("kw")},
								[]any{alSym("ret"), []any{alSym("true")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("pkw"), 7}, 2},
								[]any{alSym("ret"), []any{nil}},
							},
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
										alSym("!="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 6},
										alSym("kl"),
									},
									[]any{alSym("ret"), []any{nil}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("kl"), 16},
									[]any{
										alSym("tailcall"),
										"rt_w1d_map_str_leaf_has",
										[]any{alSym("i64->val"), alSym("kw")},
										alSym("pkw"),
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("kl"), 8},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("eq"),
												alSym("b1"),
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
															[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 6},
															[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 6},
														},
													},
													0,
												},
											},
										},
										[]any{alSym("ret"), []any{alSym("select"), alSym("eq"), []any{alSym("true")}, []any{nil}}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("kl"), 4},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("eq"),
												alSym("b1"),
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
																[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 10},
															},
															[]any{
																alSym("zext"),
																alSym("i64"),
																[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 10},
															},
														},
													},
													0,
												},
											},
										},
										[]any{alSym("ret"), []any{alSym("select"), alSym("eq"), []any{alSym("true")}, []any{nil}}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("kl"), 0},
									[]any{alSym("ret"), []any{alSym("true")}},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("d"),
											alSym("i64"),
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
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 13},
														},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 13},
														},
													},
													[]any{
														alSym("xor"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("loadx"),
																alSym("i8"),
																[]any{alSym("i64->ptr"), alSym("pkw")},
																[]any{alSym("shr"), alSym("kl"), 1},
																1,
																14,
															},
														},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("loadx"),
																alSym("i8"),
																[]any{alSym("i64->ptr"), alSym("kw")},
																[]any{alSym("shr"), alSym("kl"), 1},
																1,
																14,
															},
														},
													},
												},
											},
										},
									},
									[]any{
										alSym("ret"),
										[]any{alSym("select"), []any{alSym("=="), alSym("d"), 0}, []any{alSym("true")}, []any{nil}},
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

// Part 10 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_w1d_map_find_str` .. `rt_w1d_map_find_pair` (2 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart10() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_map_find_str",
			[]any{[]any{alSym("root"), alSym("val")}, []any{alSym("k"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_w1d_map_find_slow", alSym("root"), alSym("k"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("root")}},
					[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 6},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("slen"), 32},
					[]any{
						alSym("tailcall"),
						"rt_w1d_map_str_long",
						[]any{alSym("i64->val"), alSym("rw")},
						[]any{alSym("i64->val"), alSym("kw")},
						0,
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
							alSym("if"),
							[]any{alSym("<="), alSym("slen"), 16},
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
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("kw"), alSym("slen")}},
												6,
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
								alSym("let*"),
								[]any{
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
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("kw"), alSym("slen")}},
												-2,
											},
											alSym("h0"),
										},
									},
									[]any{
										alSym("b1"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("kw"), alSym("slen")}},
												6,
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
										[]any{alSym("*"), alSym("a1"), alSym("b1")},
										[]any{alSym("umulh"), alSym("a1"), alSym("b1")},
									},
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
												[]any{
													alSym("load"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("kw"), alSym("slen")}},
													10,
												},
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
																alSym("load"),
																alSym("i8"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("kw"), []any{alSym("shr"), alSym("slen"), 1}}},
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
															[]any{
																alSym("load"),
																alSym("i8"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("kw"), alSym("slen")}},
																13,
															},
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
						alSym("let*"),
						[]any{
							[]any{alSym("cur_w"), alSym("i64"), alSym("rw")},
							[]any{
								alSym("bm"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("=="), []any{alSym("trunc"), alSym("i32"), alSym("bm")}, -1},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ew"),
										alSym("i64"),
										[]any{
											alSym("val->i64"),
											[]any{
												alSym("loadx"),
												alSym("val"),
												[]any{alSym("i64->ptr"), alSym("cur_w")},
												[]any{alSym("and"), alSym("h"), 31},
												8,
												11,
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("pkw"),
												alSym("i64"),
												[]any{
													alSym("val->i64"),
													[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("pkw"), alSym("kw")},
											[]any{alSym("ret"), []any{alSym("i64->val"), alSym("ew")}},
											[]any{
												alSym("tailcall"),
												"rt_w1d_map_str_leaf_pair",
												[]any{alSym("i64->val"), alSym("ew")},
												[]any{alSym("i64->val"), alSym("kw")},
												alSym("pkw"),
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
								[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
								[]any{
									alSym("set!"),
									alSym("bm"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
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
								alSym("while"),
								[]any{alSym("=="), 1, 1},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_w")}},
										[]any{
											alSym("bit"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
											[]any{
												alSym("tailcall"),
												"rt_w1d_map_str_coll",
												[]any{alSym("i64->val"), alSym("cur_w")},
												[]any{alSym("i64->val"), alSym("kw")},
												0,
											},
											[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
										},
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
												alSym("ew"),
												alSym("i64"),
												[]any{
													alSym("val->i64"),
													[]any{alSym("loadx"), alSym("val"), alSym("cp"), alSym("slot_idx"), 8, 11},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("pkw"),
														alSym("i64"),
														[]any{
															alSym("val->i64"),
															[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("pkw"), alSym("kw")},
													[]any{alSym("ret"), []any{alSym("i64->val"), alSym("ew")}},
													[]any{
														alSym("tailcall"),
														"rt_w1d_map_str_leaf_pair",
														[]any{alSym("i64->val"), alSym("ew")},
														[]any{alSym("i64->val"), alSym("kw")},
														alSym("pkw"),
													},
												},
											},
										},
										[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
										[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
										[]any{
											alSym("set!"),
											alSym("bm"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
										},
									},
								},
							},
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_map_find_pair",
			[]any{[]any{alSym("m"), alSym("val")}, []any{alSym("k"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("cur_w"),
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
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("cur_w"), 7},
					[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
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
								[]any{alSym("=="), alSym("tg"), 2},
								[]any{
									alSym("tailcall"),
									"rt_w1d_map_find_str",
									[]any{alSym("i64->val"), alSym("cur_w")},
									alSym("k"),
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_map_find_slow",
									[]any{alSym("i64->val"), alSym("cur_w")},
									alSym("k"),
									0,
								},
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
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur_w")}},
									[]any{alSym("bm"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 3}},
									[]any{
										alSym("bit"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
										[]any{
											alSym("tailcall"),
											"rt_w1d_map_id_coll",
											[]any{alSym("i64->val"), alSym("cur_w")},
											alSym("kw"),
											0,
										},
										[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
									},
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
											alSym("ew"),
											alSym("i64"),
											[]any{
												alSym("val->i64"),
												[]any{alSym("loadx"), alSym("val"), alSym("cp"), alSym("slot_idx"), 8, 11},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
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
											[]any{alSym("ret"), []any{alSym("i64->val"), alSym("ew")}},
											[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
										},
									},
									[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
									[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
								},
							},
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
				},
			},
		},
	}
}

// Part 11 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_w1d_hnode_no_nan` .. `rt_b_map_len` (5 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart11() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_no_nan",
			[]any{[]any{alSym("hn"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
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
									[]any{
										alSym("kw"),
										alSym("i64"),
										[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("pp"), 8}},
									},
									[]any{
										alSym("vw"),
										alSym("i64"),
										[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("pp"), 16}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("kw"), 3}, 1},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("kw"), 7}, 1},
										[]any{alSym("ret"), 2},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("kp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("kw"), 5}}},
												[]any{
													alSym("ksub"),
													alSym("i64"),
													[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("kp"), 0}, 248},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("ksub"), 216},
												[]any{
													alSym("let"),
													[]any{[]any{alSym("fv"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("kp"), 8}}},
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
														[]any{alSym("=="), alSym("ksub"), 56},
														[]any{alSym("=="), alSym("ksub"), 88},
														[]any{alSym("=="), alSym("ksub"), 104},
														[]any{alSym("=="), alSym("ksub"), 120},
														[]any{alSym("=="), alSym("ksub"), 168},
														[]any{alSym("=="), alSym("ksub"), 232},
													},
													[]any{alSym("ret"), 2},
												},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("vw"), 3}, 1},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("vw"), 7}, 1},
										[]any{alSym("ret"), 2},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("vp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("vw"), 5}}},
												[]any{
													alSym("vsub"),
													alSym("i64"),
													[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("vp"), 0}, 248},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("vsub"), 216},
												[]any{
													alSym("let"),
													[]any{[]any{alSym("fv"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("vp"), 8}}},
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
														[]any{alSym("=="), alSym("vsub"), 56},
														[]any{alSym("=="), alSym("vsub"), 88},
														[]any{alSym("=="), alSym("vsub"), 104},
														[]any{alSym("=="), alSym("vsub"), 120},
														[]any{alSym("=="), alSym("vsub"), 168},
														[]any{alSym("=="), alSym("vsub"), 232},
													},
													[]any{alSym("ret"), 2},
												},
											},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("r"), alSym("i64"), []any{alSym("call"), "rt_w1d_hnode_no_nan", alSym("el")}}},
								[]any{alSym("if"), []any{alSym("!="), alSym("r"), 1}, []any{alSym("ret"), alSym("r")}},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_no_nan_sb",
			[]any{[]any{alSym("hn"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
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
					[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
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
									[]any{
										alSym("kw"),
										alSym("i64"),
										[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("pp"), 8}},
									},
									[]any{
										alSym("vw"),
										alSym("i64"),
										[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("pp"), 16}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("kw"), 3}, 1},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("kw"), 7}, 1},
										[]any{alSym("ret"), 2},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("kp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("kw"), 5}}},
												[]any{
													alSym("ksub"),
													alSym("i64"),
													[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("kp"), 0}, 248},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("ksub"), 216},
												[]any{
													alSym("let"),
													[]any{[]any{alSym("fv"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("kp"), 8}}},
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
														[]any{alSym("=="), alSym("ksub"), 56},
														[]any{alSym("=="), alSym("ksub"), 88},
														[]any{alSym("=="), alSym("ksub"), 104},
														[]any{alSym("=="), alSym("ksub"), 120},
														[]any{alSym("=="), alSym("ksub"), 168},
														[]any{alSym("=="), alSym("ksub"), 232},
													},
													[]any{alSym("ret"), 2},
												},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("vw"), 3}, 1},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("vw"), 7}, 1},
										[]any{alSym("ret"), 2},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("vp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("vw"), 5}}},
												[]any{
													alSym("vsub"),
													alSym("i64"),
													[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("vp"), 0}, 248},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("vsub"), 216},
												[]any{
													alSym("let"),
													[]any{[]any{alSym("fv"), alSym("f64"), []any{alSym("load"), alSym("f64"), alSym("vp"), 8}}},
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
														[]any{alSym("=="), alSym("vsub"), 56},
														[]any{alSym("=="), alSym("vsub"), 88},
														[]any{alSym("=="), alSym("vsub"), 104},
														[]any{alSym("=="), alSym("vsub"), 120},
														[]any{alSym("=="), alSym("vsub"), 168},
														[]any{alSym("=="), alSym("vsub"), 232},
													},
													[]any{alSym("ret"), 2},
												},
											},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("r"), alSym("i64"), []any{alSym("call"), "rt_w1d_hnode_no_nan_sb", alSym("el")}}},
								[]any{alSym("if"), []any{alSym("!="), alSym("r"), 1}, []any{alSym("ret"), alSym("r")}},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_make_map",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("i64->val"),
					[]any{alSym("or"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_empty_map_raw"}}, 5},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_mapp",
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
						alSym("select"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
							6312,
						},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_map_len",
			[]any{[]any{alSym("m"), alSym("val")}},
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
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
						6312,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_map_val"},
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
	}
}

// Part 11b of the Group B HAMT map routine bundle: lockstep leaf and collision-node equality helpers
// (`rt_w1d_hnode_eq_leaf`, `rt_w1d_hnode_eq_coll`).
// local
func xaAirRtW1dHamtPart11b() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_eq_leaf",
			[]any{
				[]any{alSym("el1"), alSym("val")},
				[]any{alSym("el2"), alSym("val")},
				[]any{alSym("rem"), alSym("i64")},
				[]any{alSym("slim"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("k1"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el1")}, 1}},
							8,
						},
					},
					[]any{
						alSym("k2"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el2")}, 1}},
							8,
						},
					},
					[]any{alSym("kw1"), alSym("i64"), []any{alSym("val->i64"), alSym("k1")}},
					[]any{alSym("kw2"), alSym("i64"), []any{alSym("val->i64"), alSym("k2")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("kw1"), alSym("kw2")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("kw1"), 3}, 1},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("call"), "rt_w1d_eq_self_fast", alSym("kw1")}, 0},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tk1"), alSym("i64"), []any{alSym("and"), alSym("kw1"), 7}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), alSym("tk1"), []any{alSym("and"), alSym("kw2"), 7}},
								[]any{alSym("=="), alSym("tk1"), 0},
								[]any{alSym("=="), alSym("tk1"), 3},
								[]any{alSym("=="), alSym("tk1"), 4},
								[]any{alSym("=="), alSym("tk1"), 7},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("eq"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w1d_key_eq_rem", alSym("k1"), alSym("k2"), 1025, alSym("slim")},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("eq"), 0}, []any{alSym("ret"), 0}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("eq"), 2},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{alSym("call"), "rt_val_hash", alSym("k1")},
										[]any{alSym("call"), "rt_val_hash", alSym("k2")},
									},
									[]any{alSym("ret"), 0},
									[]any{alSym("ret"), 2},
								},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("v1"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el1")}, 1}},
								16,
							},
						},
						[]any{
							alSym("v2"),
							alSym("val"),
							[]any{
								alSym("load"),
								alSym("val"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el2")}, 1}},
								16,
							},
						},
						[]any{alSym("vw1"), alSym("i64"), []any{alSym("val->i64"), alSym("v1")}},
						[]any{alSym("vw2"), alSym("i64"), []any{alSym("val->i64"), alSym("v2")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("vw1"), alSym("vw2")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("vw1"), 3}, 1},
							[]any{alSym("ret"), 1},
							[]any{alSym("tailcall"), "rt_w1d_eq_self_fast", alSym("vw1")},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tv1"), alSym("i64"), []any{alSym("and"), alSym("vw1"), 7}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), alSym("tv1"), []any{alSym("and"), alSym("vw2"), 7}},
								[]any{alSym("=="), alSym("tv1"), 0},
								[]any{alSym("=="), alSym("tv1"), 3},
								[]any{alSym("=="), alSym("tv1"), 4},
								[]any{alSym("=="), alSym("tv1"), 7},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("tv1"), 2},
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("la"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vw1")}, 6},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										alSym("la"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vw2")}, 6},
									},
									[]any{alSym("ret"), 0},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_eq_bytes_raw",
									[]any{alSym("+"), alSym("vw1"), 14},
									alSym("la"),
									[]any{alSym("+"), alSym("vw2"), 14},
									alSym("la"),
								},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_eq_rec",
							alSym("v1"),
							alSym("v2"),
							[]any{alSym("or"), alSym("rem"), 1},
							alSym("slim"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_eq_coll",
			[]any{
				[]any{alSym("hn1"), alSym("val")},
				[]any{alSym("hn2"), alSym("val")},
				[]any{alSym("rem"), alSym("i64")},
				[]any{alSym("slim"), alSym("i64")},
				[]any{alSym("sb"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("ns1"),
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
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn1")}, 5}},
										0,
									},
									8,
								},
								16,
							},
							3,
						},
					},
					[]any{
						alSym("ns2"),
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
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn2")}, 5}},
										0,
									},
									8,
								},
								16,
							},
							3,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("ns1"), alSym("ns2")}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("und"), alSym("i64"), 0}, []any{alSym("i"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("ns1")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("sb"), 0},
							[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("el1"),
									alSym("val"),
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn1")}, 5}},
										alSym("i"),
										8,
										16,
									},
								},
								[]any{
									alSym("k1"),
									alSym("val"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el1")}, 1}},
										8,
									},
								},
								[]any{
									alSym("v1"),
									alSym("val"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el1")}, 1}},
										16,
									},
								},
								[]any{alSym("found"), alSym("i64"), 0},
								[]any{alSym("saw_u"), alSym("i64"), 0},
								[]any{alSym("j"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("j"), alSym("ns2")},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("sb"), 0},
										[]any{alSym("=="), []any{alSym("and"), alSym("j"), 63}, 63},
									},
									[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("el2"),
											alSym("val"),
											[]any{
												alSym("loadx"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn2")}, 5}},
												alSym("j"),
												8,
												16,
											},
										},
										[]any{
											alSym("k2"),
											alSym("val"),
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el2")}, 1}},
												8,
											},
										},
										[]any{
											alSym("eq"),
											alSym("i64"),
											[]any{alSym("call"), "rt_w1d_key_eq_rem", alSym("k1"), alSym("k2"), 1025, alSym("slim")},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("eq"), 1},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("v2"),
													alSym("val"),
													[]any{
														alSym("load"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("el2")}, 1}},
														16,
													},
												},
												[]any{
													alSym("vr"),
													alSym("i64"),
													[]any{
														alSym("call"),
														"rt_w1d_eq_rec",
														alSym("v1"),
														alSym("v2"),
														[]any{alSym("or"), alSym("rem"), 1},
														alSym("slim"),
													},
												},
											},
											[]any{alSym("if"), []any{alSym("=="), alSym("vr"), 0}, []any{alSym("ret"), 0}},
											[]any{alSym("if"), []any{alSym("=="), alSym("vr"), 2}, []any{alSym("set!"), alSym("und"), 1}},
											[]any{alSym("set!"), alSym("found"), 1},
											[]any{alSym("break")},
										},
									},
									[]any{alSym("if"), []any{alSym("=="), alSym("eq"), 2}, []any{alSym("set!"), alSym("saw_u"), 1}},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("found"), 0},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("saw_u"), 0},
									[]any{alSym("set!"), alSym("und"), 1},
									[]any{alSym("ret"), 0},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("und"), 0}, []any{alSym("ret"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("rem"), 1}, 0},
						[]any{alSym("ret"), 2},
					},
					[]any{alSym("call-void"), "rt_err_depth"},
					[]any{alSym("ret"), 0},
				},
			},
		},
	}
}

// Part 11c of the Group B HAMT map routine bundle: single-pass lockstep structural HAMT equality
// (`rt_w1d_hnode_eq`, `rt_w1d_hnode_eq_sb`).
// local
func xaAirRtW1dHamtPart11c() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_eq",
			[]any{
				[]any{alSym("hn1"), alSym("val")},
				[]any{alSym("hn2"), alSym("val")},
				[]any{alSym("rem"), alSym("i64")},
				[]any{alSym("slim"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("val->i64"), alSym("hn1")},
					[]any{alSym("val->i64"), alSym("hn2")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("r"), alSym("i64"), []any{alSym("call"), "rt_w1d_hnode_no_nan", alSym("hn1")}}},
					[]any{alSym("if"), []any{alSym("!="), alSym("r"), 2}, []any{alSym("ret"), alSym("r")}},
					[]any{alSym("tailcall"), "rt_w1d_has_nan_eq", []any{alSym("val->i64"), alSym("hn1")}},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("p1"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn1")}, 5}},
					},
					[]any{
						alSym("p2"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn2")}, 5}},
					},
					[]any{alSym("bm1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p1"), 8}},
					[]any{alSym("bm2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p2"), 8}},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("bm1"), alSym("bm2")}, []any{alSym("ret"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("shr"), alSym("bm1"), 32}, 0},
					[]any{
						alSym("tailcall"),
						"rt_w1d_hnode_eq_coll",
						alSym("hn1"),
						alSym("hn2"),
						alSym("rem"),
						alSym("slim"),
						0,
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ns"),
							alSym("i64"),
							[]any{
								alSym("shr"),
								[]any{
									alSym("-"),
									[]any{alSym("shr"), []any{alSym("load"), alSym("i64"), alSym("p1"), 0}, 8},
									16,
								},
								3,
							},
						},
						[]any{alSym("has_same"), alSym("i64"), 0},
						[]any{alSym("und"), alSym("i64"), 0},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("ns")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("el1"),
									alSym("val"),
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn1")}, 5}},
										alSym("i"),
										8,
										16,
									},
								},
								[]any{
									alSym("el2"),
									alSym("val"),
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn2")}, 5}},
										alSym("i"),
										8,
										16,
									},
								},
								[]any{alSym("ew1"), alSym("i64"), []any{alSym("val->i64"), alSym("el1")}},
								[]any{alSym("ew2"), alSym("i64"), []any{alSym("val->i64"), alSym("el2")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ew1"), alSym("ew2")},
								[]any{alSym("set!"), alSym("has_same"), 1},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("t1"), alSym("i64"), []any{alSym("and"), alSym("ew1"), 7}}},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("t1"), []any{alSym("and"), alSym("ew2"), 7}},
										[]any{alSym("ret"), 0},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("r"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("t1"), 1},
													[]any{
														alSym("call"),
														"rt_w1d_hnode_eq_leaf",
														alSym("el1"),
														alSym("el2"),
														alSym("rem"),
														alSym("slim"),
													},
													[]any{
														alSym("call"),
														"rt_w1d_hnode_eq",
														alSym("el1"),
														alSym("el2"),
														[]any{alSym("or"), alSym("rem"), 1},
														alSym("slim"),
													},
												},
											},
										},
										[]any{alSym("if"), []any{alSym("=="), alSym("r"), 0}, []any{alSym("ret"), 0}},
										[]any{alSym("if"), []any{alSym("=="), alSym("r"), 2}, []any{alSym("set!"), alSym("und"), 1}},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("has_same"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("j"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("j"), alSym("ns")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("el1"),
											alSym("val"),
											[]any{
												alSym("loadx"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn1")}, 5}},
												alSym("j"),
												8,
												16,
											},
										},
										[]any{
											alSym("el2"),
											alSym("val"),
											[]any{
												alSym("loadx"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn2")}, 5}},
												alSym("j"),
												8,
												16,
											},
										},
										[]any{alSym("ew1"), alSym("i64"), []any{alSym("val->i64"), alSym("el1")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("ew1"), []any{alSym("val->i64"), alSym("el2")}},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("ew1"), 7}, 1},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("ew1"), 1}}},
													[]any{
														alSym("kw"),
														alSym("i64"),
														[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("pp"), 8}},
													},
													[]any{
														alSym("vw"),
														alSym("i64"),
														[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("pp"), 16}},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("and"), alSym("kw"), 3}, 1},
													[]any{
														alSym("if"),
														[]any{alSym("=="), []any{alSym("call"), "rt_w1d_eq_self_fast", alSym("kw")}, 0},
														[]any{alSym("ret"), 0},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("and"), alSym("vw"), 3}, 1},
													[]any{
														alSym("if"),
														[]any{alSym("=="), []any{alSym("call"), "rt_w1d_eq_self_fast", alSym("vw")}, 0},
														[]any{alSym("ret"), 0},
													},
												},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("r"), alSym("i64"), []any{alSym("call"), "rt_w1d_hnode_no_nan", alSym("el1")}}},
												[]any{alSym("if"), []any{alSym("=="), alSym("r"), 0}, []any{alSym("ret"), 0}},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("r"), 2},
													[]any{
														alSym("if"),
														[]any{alSym("=="), []any{alSym("call"), "rt_w1d_has_nan_eq", alSym("ew1")}, 0},
														[]any{alSym("ret"), 0},
													},
												},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("und"), 0}, []any{alSym("ret"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("rem"), 1}, 0},
						[]any{alSym("ret"), 2},
					},
					[]any{alSym("call-void"), "rt_err_depth"},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_eq_sb",
			[]any{
				[]any{alSym("hn1"), alSym("val")},
				[]any{alSym("hn2"), alSym("val")},
				[]any{alSym("rem"), alSym("i64")},
				[]any{alSym("slim"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("val->i64"), alSym("hn1")},
					[]any{alSym("val->i64"), alSym("hn2")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("r"), alSym("i64"), []any{alSym("call"), "rt_w1d_hnode_no_nan_sb", alSym("hn1")}}},
					[]any{alSym("if"), []any{alSym("!="), alSym("r"), 2}, []any{alSym("ret"), alSym("r")}},
					[]any{alSym("tailcall"), "rt_w1d_has_nan_eq", []any{alSym("val->i64"), alSym("hn1")}},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("p1"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn1")}, 5}},
					},
					[]any{
						alSym("p2"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn2")}, 5}},
					},
					[]any{alSym("bm1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p1"), 8}},
					[]any{alSym("bm2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p2"), 8}},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("bm1"), alSym("bm2")}, []any{alSym("ret"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("shr"), alSym("bm1"), 32}, 0},
					[]any{
						alSym("tailcall"),
						"rt_w1d_hnode_eq_coll",
						alSym("hn1"),
						alSym("hn2"),
						alSym("rem"),
						alSym("slim"),
						1,
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ns"),
							alSym("i64"),
							[]any{
								alSym("shr"),
								[]any{
									alSym("-"),
									[]any{alSym("shr"), []any{alSym("load"), alSym("i64"), alSym("p1"), 0}, 8},
									16,
								},
								3,
							},
						},
						[]any{alSym("has_same"), alSym("i64"), 0},
						[]any{alSym("und"), alSym("i64"), 0},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("ns")},
						[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("el1"),
									alSym("val"),
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn1")}, 5}},
										alSym("i"),
										8,
										16,
									},
								},
								[]any{
									alSym("el2"),
									alSym("val"),
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn2")}, 5}},
										alSym("i"),
										8,
										16,
									},
								},
								[]any{alSym("ew1"), alSym("i64"), []any{alSym("val->i64"), alSym("el1")}},
								[]any{alSym("ew2"), alSym("i64"), []any{alSym("val->i64"), alSym("el2")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ew1"), alSym("ew2")},
								[]any{alSym("set!"), alSym("has_same"), 1},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("t1"), alSym("i64"), []any{alSym("and"), alSym("ew1"), 7}}},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("t1"), []any{alSym("and"), alSym("ew2"), 7}},
										[]any{alSym("ret"), 0},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("r"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("t1"), 1},
													[]any{
														alSym("call"),
														"rt_w1d_hnode_eq_leaf",
														alSym("el1"),
														alSym("el2"),
														alSym("rem"),
														alSym("slim"),
													},
													[]any{
														alSym("call"),
														"rt_w1d_hnode_eq_sb",
														alSym("el1"),
														alSym("el2"),
														[]any{alSym("or"), alSym("rem"), 1},
														alSym("slim"),
													},
												},
											},
										},
										[]any{alSym("if"), []any{alSym("=="), alSym("r"), 0}, []any{alSym("ret"), 0}},
										[]any{alSym("if"), []any{alSym("=="), alSym("r"), 2}, []any{alSym("set!"), alSym("und"), 1}},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("has_same"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("j"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("j"), alSym("ns")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("el1"),
											alSym("val"),
											[]any{
												alSym("loadx"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn1")}, 5}},
												alSym("j"),
												8,
												16,
											},
										},
										[]any{
											alSym("el2"),
											alSym("val"),
											[]any{
												alSym("loadx"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn2")}, 5}},
												alSym("j"),
												8,
												16,
											},
										},
										[]any{alSym("ew1"), alSym("i64"), []any{alSym("val->i64"), alSym("el1")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("ew1"), []any{alSym("val->i64"), alSym("el2")}},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("ew1"), 7}, 1},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("ew1"), 1}}},
													[]any{
														alSym("kw"),
														alSym("i64"),
														[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("pp"), 8}},
													},
													[]any{
														alSym("vw"),
														alSym("i64"),
														[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("pp"), 16}},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("and"), alSym("kw"), 3}, 1},
													[]any{
														alSym("if"),
														[]any{alSym("=="), []any{alSym("call"), "rt_w1d_eq_self_fast", alSym("kw")}, 0},
														[]any{alSym("ret"), 0},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("and"), alSym("vw"), 3}, 1},
													[]any{
														alSym("if"),
														[]any{alSym("=="), []any{alSym("call"), "rt_w1d_eq_self_fast", alSym("vw")}, 0},
														[]any{alSym("ret"), 0},
													},
												},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("r"), alSym("i64"), []any{alSym("call"), "rt_w1d_hnode_no_nan_sb", alSym("el1")}}},
												[]any{alSym("if"), []any{alSym("=="), alSym("r"), 0}, []any{alSym("ret"), 0}},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("r"), 2},
													[]any{
														alSym("if"),
														[]any{alSym("=="), []any{alSym("call"), "rt_w1d_has_nan_eq", alSym("ew1")}, 0},
														[]any{alSym("ret"), 0},
													},
												},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("und"), 0}, []any{alSym("ret"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("rem"), 1}, 0},
						[]any{alSym("ret"), 2},
					},
					[]any{alSym("call-void"), "rt_err_depth"},
					[]any{alSym("ret"), 0},
				},
			},
		},
	}
}

// Part 12 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_b_map_get_raw` .. `rt_b_map_has_raw` (2 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart12() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_map_get_raw",
			[]any{[]any{alSym("m"), alSym("val")}, []any{alSym("k"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("cur_w"),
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
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("cur_w"), 7}, []any{alSym("ret"), []any{nil}}},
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
						[]any{
							alSym("tailcall"),
							"rt_w1d_map_get_str",
							[]any{alSym("i64->val"), alSym("cur_w")},
							alSym("k"),
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("bm"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
							},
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
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("tg"), 3},
								[]any{
									alSym("set!"),
									alSym("h"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 13},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_map_find_slow",
									[]any{alSym("i64->val"), alSym("cur_w")},
									alSym("k"),
									1,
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
								[]any{alSym("=="), []any{alSym("trunc"), alSym("i32"), alSym("bm")}, -1},
								[]any{
									alSym("while"),
									[]any{alSym("=="), []any{alSym("trunc"), alSym("i32"), alSym("bm")}, -1},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("ew"),
												alSym("i64"),
												[]any{
													alSym("val->i64"),
													[]any{
														alSym("loadx"),
														alSym("val"),
														[]any{alSym("i64->ptr"), alSym("cur_w")},
														[]any{alSym("and"), alSym("h"), 31},
														8,
														11,
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("hit"),
														alSym("b1"),
														[]any{
															alSym("=="),
															[]any{
																alSym("val->i64"),
																[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
															},
															alSym("kw"),
														},
													},
													[]any{
														alSym("v"),
														alSym("val"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
													},
												},
												[]any{alSym("ret"), []any{alSym("select"), alSym("hit"), alSym("v"), []any{nil}}},
											},
										},
										[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
										[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
										[]any{
											alSym("set!"),
											alSym("bm"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
										},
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
												[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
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
												alSym("ew"),
												alSym("i64"),
												[]any{
													alSym("val->i64"),
													[]any{
														alSym("loadx"),
														alSym("val"),
														[]any{alSym("i64->ptr"), alSym("cur_w")},
														alSym("slot_idx"),
														8,
														11,
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), alSym("ew"), 4}, 0},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
												[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
												[]any{
													alSym("set!"),
													alSym("bm"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
												},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("hit"),
														alSym("b1"),
														[]any{
															alSym("=="),
															[]any{
																alSym("val->i64"),
																[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
															},
															alSym("kw"),
														},
													},
													[]any{
														alSym("v"),
														alSym("val"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
													},
												},
												[]any{alSym("ret"), []any{alSym("select"), alSym("hit"), alSym("v"), []any{nil}}},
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
									[]any{
										[]any{
											alSym("bit"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
											[]any{
												alSym("tailcall"),
												"rt_w1d_map_id_coll",
												[]any{alSym("i64->val"), alSym("cur_w")},
												alSym("kw"),
												1,
											},
											[]any{alSym("ret"), []any{nil}},
										},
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
												alSym("ew"),
												alSym("i64"),
												[]any{
													alSym("val->i64"),
													[]any{
														alSym("loadx"),
														alSym("val"),
														[]any{alSym("i64->ptr"), alSym("cur_w")},
														alSym("slot_idx"),
														8,
														11,
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("hit"),
														alSym("b1"),
														[]any{
															alSym("=="),
															[]any{
																alSym("val->i64"),
																[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
															},
															alSym("kw"),
														},
													},
													[]any{
														alSym("v"),
														alSym("val"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
													},
												},
												[]any{alSym("ret"), []any{alSym("select"), alSym("hit"), alSym("v"), []any{nil}}},
											},
										},
										[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
										[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
										[]any{
											alSym("set!"),
											alSym("bm"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
										},
									},
								},
							},
						},
						[]any{alSym("ret"), []any{nil}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_map_has_raw",
			[]any{[]any{alSym("m"), alSym("val")}, []any{alSym("k"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("cur_w"),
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
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("cur_w"), 7}, []any{alSym("ret"), []any{nil}}},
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
						[]any{
							alSym("tailcall"),
							"rt_w1d_map_has_str",
							[]any{alSym("i64->val"), alSym("cur_w")},
							alSym("k"),
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("bm"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
							},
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
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("tg"), 3},
								[]any{
									alSym("set!"),
									alSym("h"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 13},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1d_map_find_slow",
									[]any{alSym("i64->val"), alSym("cur_w")},
									alSym("k"),
									2,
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
								[]any{alSym("=="), []any{alSym("trunc"), alSym("i32"), alSym("bm")}, -1},
								[]any{
									alSym("while"),
									[]any{alSym("=="), []any{alSym("trunc"), alSym("i32"), alSym("bm")}, -1},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("ew"),
												alSym("i64"),
												[]any{
													alSym("val->i64"),
													[]any{
														alSym("loadx"),
														alSym("val"),
														[]any{alSym("i64->ptr"), alSym("cur_w")},
														[]any{alSym("and"), alSym("h"), 31},
														8,
														11,
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
											[]any{
												alSym("ret"),
												[]any{
													alSym("select"),
													[]any{
														alSym("=="),
														[]any{
															alSym("val->i64"),
															[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
														},
														alSym("kw"),
													},
													[]any{alSym("true")},
													[]any{nil},
												},
											},
										},
										[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
										[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
										[]any{
											alSym("set!"),
											alSym("bm"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
										},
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
												[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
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
												alSym("ew"),
												alSym("i64"),
												[]any{
													alSym("val->i64"),
													[]any{
														alSym("loadx"),
														alSym("val"),
														[]any{alSym("i64->ptr"), alSym("cur_w")},
														alSym("slot_idx"),
														8,
														11,
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), alSym("ew"), 4}, 0},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
												[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
												[]any{
													alSym("set!"),
													alSym("bm"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
												},
											},
											[]any{
												alSym("ret"),
												[]any{
													alSym("select"),
													[]any{
														alSym("=="),
														[]any{
															alSym("val->i64"),
															[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
														},
														alSym("kw"),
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
								alSym("while"),
								[]any{alSym("=="), 1, 1},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("bit"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
											[]any{
												alSym("tailcall"),
												"rt_w1d_map_id_coll",
												[]any{alSym("i64->val"), alSym("cur_w")},
												alSym("kw"),
												2,
											},
											[]any{alSym("ret"), []any{nil}},
										},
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
												alSym("ew"),
												alSym("i64"),
												[]any{
													alSym("val->i64"),
													[]any{
														alSym("loadx"),
														alSym("val"),
														[]any{alSym("i64->ptr"), alSym("cur_w")},
														alSym("slot_idx"),
														8,
														11,
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
											[]any{
												alSym("ret"),
												[]any{
													alSym("select"),
													[]any{
														alSym("=="),
														[]any{
															alSym("val->i64"),
															[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
														},
														alSym("kw"),
													},
													[]any{alSym("true")},
													[]any{nil},
												},
											},
										},
										[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
										[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
										[]any{
											alSym("set!"),
											alSym("bm"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
										},
									},
								},
							},
						},
						[]any{alSym("ret"), []any{nil}},
					},
				},
			},
		},
	}
}

// Part 13 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_b_map_get`, verbatim in template order.
// local
func xaAirRtW1dHamtPart13() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_map_get",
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
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
						6312,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_map_val"},
				},
				[]any{alSym("tailcall"), "rt_b_map_get_raw", alSym("m"), alSym("k")},
			},
		},
	}
}

// Part 14 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_b_map_has` .. `rt_w1d_map_sym_find` (2 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart14() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_map_has",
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
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, -5},
						6312,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_map_val"},
				},
				[]any{alSym("tailcall"), "rt_b_map_has_raw", alSym("m"), alSym("k")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_map_sym_find",
			[]any{[]any{alSym("m"), alSym("val")}, []any{alSym("symk"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("symk")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("kw"), 7}, 3},
					[]any{
						alSym("tailcall"),
						"rt_w1d_map_find_pair",
						alSym("m"),
						[]any{alSym("i64->val"), alSym("kw")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cur_w"),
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
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("cur_w"), 7},
						[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("h"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 13},
							},
							[]any{
								alSym("bm"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("=="), []any{alSym("trunc"), alSym("i32"), alSym("bm")}, -1},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ew"),
										alSym("i64"),
										[]any{
											alSym("val->i64"),
											[]any{
												alSym("loadx"),
												alSym("val"),
												[]any{alSym("i64->ptr"), alSym("cur_w")},
												[]any{alSym("and"), alSym("h"), 31},
												8,
												11,
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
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
										[]any{alSym("ret"), []any{alSym("i64->val"), alSym("ew")}},
										[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
									},
								},
								[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
								[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
								[]any{
									alSym("set!"),
									alSym("bm"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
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
								alSym("while"),
								[]any{alSym("=="), 1, 1},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("bit"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
											[]any{
												alSym("tailcall"),
												"rt_w1d_map_id_coll",
												[]any{alSym("i64->val"), alSym("cur_w")},
												alSym("kw"),
												0,
											},
											[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
										},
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
												alSym("ew"),
												alSym("i64"),
												[]any{
													alSym("val->i64"),
													[]any{
														alSym("loadx"),
														alSym("val"),
														[]any{alSym("i64->ptr"), alSym("cur_w")},
														alSym("slot_idx"),
														8,
														11,
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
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
												[]any{alSym("ret"), []any{alSym("i64->val"), alSym("ew")}},
												[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
											},
										},
										[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
										[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
										[]any{
											alSym("set!"),
											alSym("bm"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
										},
									},
								},
							},
						},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), 0}},
				},
			},
		},
	}
}

// Part 15 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_b_map_get_sym_raw` .. `rt_b_map_has_sym_raw` (2 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart15() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_map_get_sym_raw",
			[]any{[]any{alSym("m"), alSym("val")}, []any{alSym("k"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("kw"), 7}, 3},
					[]any{alSym("tailcall"), "rt_b_map_get_raw", alSym("m"), []any{alSym("i64->val"), alSym("kw")}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cur_w"),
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
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("cur_w"), 7}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("h"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 13},
							},
							[]any{
								alSym("bm"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
							},
							[]any{
								alSym("bt"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("trunc"), alSym("i32"), alSym("bm")}, -1},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("bit"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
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
											alSym("ew"),
											alSym("i64"),
											[]any{
												alSym("val->i64"),
												[]any{
													alSym("loadx"),
													alSym("val"),
													[]any{alSym("i64->ptr"), alSym("cur_w")},
													alSym("slot_idx"),
													8,
													11,
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("ew"), 4}, 0},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
											[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
											[]any{
												alSym("set!"),
												alSym("bm"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("hit"),
													alSym("b1"),
													[]any{
														alSym("=="),
														[]any{
															alSym("val->i64"),
															[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
														},
														alSym("kw"),
													},
												},
												[]any{
													alSym("v"),
													alSym("val"),
													[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
												},
											},
											[]any{alSym("ret"), []any{alSym("select"), alSym("hit"), alSym("v"), []any{nil}}},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ew"),
										alSym("i64"),
										[]any{
											alSym("val->i64"),
											[]any{
												alSym("loadx"),
												alSym("val"),
												[]any{alSym("i64->ptr"), alSym("cur_w")},
												[]any{alSym("and"), alSym("h"), 31},
												8,
												11,
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("hit"),
												alSym("b1"),
												[]any{
													alSym("=="),
													[]any{
														alSym("val->i64"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
													},
													alSym("kw"),
												},
											},
											[]any{
												alSym("v"),
												alSym("val"),
												[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
											},
										},
										[]any{alSym("ret"), []any{alSym("select"), alSym("hit"), alSym("v"), []any{nil}}},
									},
								},
								[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
								[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
								[]any{
									alSym("set!"),
									alSym("bm"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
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
										alSym("bit"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
										[]any{
											alSym("tailcall"),
											"rt_w1d_map_id_coll",
											[]any{alSym("i64->val"), alSym("cur_w")},
											alSym("kw"),
											1,
										},
										[]any{alSym("ret"), []any{nil}},
									},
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
											alSym("ew"),
											alSym("i64"),
											[]any{
												alSym("val->i64"),
												[]any{
													alSym("loadx"),
													alSym("val"),
													[]any{alSym("i64->ptr"), alSym("cur_w")},
													alSym("slot_idx"),
													8,
													11,
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("hit"),
													alSym("b1"),
													[]any{
														alSym("=="),
														[]any{
															alSym("val->i64"),
															[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
														},
														alSym("kw"),
													},
												},
												[]any{
													alSym("v"),
													alSym("val"),
													[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
												},
											},
											[]any{alSym("ret"), []any{alSym("select"), alSym("hit"), alSym("v"), []any{nil}}},
										},
									},
									[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
									[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
									[]any{
										alSym("set!"),
										alSym("bm"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
									},
								},
							},
						},
						[]any{alSym("ret"), []any{nil}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_map_has_sym_raw",
			[]any{[]any{alSym("m"), alSym("val")}, []any{alSym("k"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("kw"), 7}, 3},
					[]any{alSym("tailcall"), "rt_b_map_has_raw", alSym("m"), []any{alSym("i64->val"), alSym("kw")}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cur_w"),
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
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("cur_w"), 7}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("h"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, 13},
							},
							[]any{
								alSym("bm"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
							},
							[]any{
								alSym("bt"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("trunc"), alSym("i32"), alSym("bm")}, -1},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("bit"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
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
											alSym("ew"),
											alSym("i64"),
											[]any{
												alSym("val->i64"),
												[]any{
													alSym("loadx"),
													alSym("val"),
													[]any{alSym("i64->ptr"), alSym("cur_w")},
													alSym("slot_idx"),
													8,
													11,
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("ew"), 4}, 0},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
											[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
											[]any{
												alSym("set!"),
												alSym("bm"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
											},
										},
										[]any{
											alSym("ret"),
											[]any{
												alSym("select"),
												[]any{
													alSym("=="),
													[]any{
														alSym("val->i64"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
													},
													alSym("kw"),
												},
												[]any{alSym("true")},
												[]any{nil},
											},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ew"),
										alSym("i64"),
										[]any{
											alSym("val->i64"),
											[]any{
												alSym("loadx"),
												alSym("val"),
												[]any{alSym("i64->ptr"), alSym("cur_w")},
												[]any{alSym("and"), alSym("h"), 31},
												8,
												11,
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
									[]any{
										alSym("ret"),
										[]any{
											alSym("select"),
											[]any{
												alSym("=="),
												[]any{
													alSym("val->i64"),
													[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
												},
												alSym("kw"),
											},
											[]any{alSym("true")},
											[]any{nil},
										},
									},
								},
								[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
								[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
								[]any{
									alSym("set!"),
									alSym("bm"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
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
										alSym("bit"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
										[]any{
											alSym("tailcall"),
											"rt_w1d_map_id_coll",
											[]any{alSym("i64->val"), alSym("cur_w")},
											alSym("kw"),
											2,
										},
										[]any{alSym("ret"), []any{nil}},
									},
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
											alSym("ew"),
											alSym("i64"),
											[]any{
												alSym("val->i64"),
												[]any{
													alSym("loadx"),
													alSym("val"),
													[]any{alSym("i64->ptr"), alSym("cur_w")},
													alSym("slot_idx"),
													8,
													11,
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
										[]any{
											alSym("ret"),
											[]any{
												alSym("select"),
												[]any{
													alSym("=="),
													[]any{
														alSym("val->i64"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
													},
													alSym("kw"),
												},
												[]any{alSym("true")},
												[]any{nil},
											},
										},
									},
									[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
									[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
									[]any{
										alSym("set!"),
										alSym("bm"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
									},
								},
							},
						},
						[]any{alSym("ret"), []any{nil}},
					},
				},
			},
		},
	}
}

// Part 15b of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_b_map_get_id_sub` (1 non-cold sub-node continuation for inline identity-key root probes).
// local
func xaAirRtW1dHamtPart15b() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_map_get_id_sub",
			[]any{
				[]any{alSym("node"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("h0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cur_w"), alSym("i64"), []any{alSym("val->i64"), alSym("node")}},
					[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
					[]any{alSym("h"), alSym("i64"), []any{alSym("shr"), alSym("h0"), 5}},
					[]any{
						alSym("bm"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
					},
					[]any{
						alSym("bt"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("trunc"), alSym("i32"), alSym("bm")}, -1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("bit"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
								[]any{
									alSym("tailcall"),
									"rt_w1d_map_id_coll",
									[]any{alSym("i64->val"), alSym("cur_w")},
									alSym("kw"),
									1,
								},
								[]any{alSym("ret"), []any{nil}},
							},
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
									alSym("ew"),
									alSym("i64"),
									[]any{
										alSym("val->i64"),
										[]any{
											alSym("loadx"),
											alSym("val"),
											[]any{alSym("i64->ptr"), alSym("cur_w")},
											alSym("slot_idx"),
											8,
											11,
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("ew"), 4}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
									[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
									[]any{
										alSym("set!"),
										alSym("bm"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("hit"),
											alSym("b1"),
											[]any{
												alSym("=="),
												[]any{
													alSym("val->i64"),
													[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
												},
												alSym("kw"),
											},
										},
										[]any{
											alSym("v"),
											alSym("val"),
											[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
										},
									},
									[]any{alSym("ret"), []any{alSym("select"), alSym("hit"), alSym("v"), []any{nil}}},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ew"),
								alSym("i64"),
								[]any{
									alSym("val->i64"),
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), alSym("cur_w")},
										[]any{alSym("and"), alSym("h"), 31},
										8,
										11,
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("hit"),
										alSym("b1"),
										[]any{
											alSym("=="),
											[]any{
												alSym("val->i64"),
												[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
											},
											alSym("kw"),
										},
									},
									[]any{
										alSym("v"),
										alSym("val"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
									},
								},
								[]any{alSym("ret"), []any{alSym("select"), alSym("hit"), alSym("v"), []any{nil}}},
							},
						},
						[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
						[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
						[]any{
							alSym("set!"),
							alSym("bm"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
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
								alSym("bit"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
								[]any{
									alSym("tailcall"),
									"rt_w1d_map_id_coll",
									[]any{alSym("i64->val"), alSym("cur_w")},
									alSym("kw"),
									1,
								},
								[]any{alSym("ret"), []any{nil}},
							},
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
									alSym("ew"),
									alSym("i64"),
									[]any{
										alSym("val->i64"),
										[]any{
											alSym("loadx"),
											alSym("val"),
											[]any{alSym("i64->ptr"), alSym("cur_w")},
											alSym("slot_idx"),
											8,
											11,
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("hit"),
											alSym("b1"),
											[]any{
												alSym("=="),
												[]any{
													alSym("val->i64"),
													[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
												},
												alSym("kw"),
											},
										},
										[]any{
											alSym("v"),
											alSym("val"),
											[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
										},
									},
									[]any{alSym("ret"), []any{alSym("select"), alSym("hit"), alSym("v"), []any{nil}}},
								},
							},
							[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
							[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
							[]any{
								alSym("set!"),
								alSym("bm"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
							},
						},
					},
				},
				[]any{alSym("ret"), []any{nil}},
			},
		},
	}
}

// Part 15c of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_b_map_get_str_sub` (1 non-cold sub-node continuation for inline short-string root probes).
// local
func xaAirRtW1dHamtPart15c() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_map_get_str_sub",
			[]any{
				[]any{alSym("node"), alSym("val")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("h0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cur_w"), alSym("i64"), []any{alSym("val->i64"), alSym("node")}},
					[]any{alSym("kw"), alSym("i64"), []any{alSym("val->i64"), alSym("k")}},
					[]any{alSym("h"), alSym("i64"), []any{alSym("shr"), alSym("h0"), 5}},
					[]any{
						alSym("bm"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
					},
					[]any{
						alSym("bt"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_bit32"}}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("trunc"), alSym("i32"), alSym("bm")}, -1},
					[]any{
						alSym("while"),
						[]any{alSym("=="), []any{alSym("trunc"), alSym("i32"), alSym("bm")}, -1},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ew"),
									alSym("i64"),
									[]any{
										alSym("val->i64"),
										[]any{
											alSym("loadx"),
											alSym("val"),
											[]any{alSym("i64->ptr"), alSym("cur_w")},
											[]any{alSym("and"), alSym("h"), 31},
											8,
											11,
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("pkw"),
											alSym("i64"),
											[]any{
												alSym("val->i64"),
												[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("pkw"), alSym("kw")},
										[]any{
											alSym("ret"),
											[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
										},
										[]any{
											alSym("tailcall"),
											"rt_w1d_map_str_leaf_get",
											[]any{alSym("i64->val"), alSym("ew")},
											[]any{alSym("i64->val"), alSym("kw")},
											alSym("pkw"),
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
							[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
							[]any{
								alSym("set!"),
								alSym("bm"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
							},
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
									[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
								[]any{
									alSym("tailcall"),
									"rt_w1d_map_str_coll",
									[]any{alSym("i64->val"), alSym("cur_w")},
									[]any{alSym("i64->val"), alSym("kw")},
									1,
								},
								[]any{alSym("ret"), []any{nil}},
							},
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
									alSym("ew"),
									alSym("i64"),
									[]any{
										alSym("val->i64"),
										[]any{
											alSym("loadx"),
											alSym("val"),
											[]any{alSym("i64->ptr"), alSym("cur_w")},
											alSym("slot_idx"),
											8,
											11,
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("ew"), 4}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
									[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
									[]any{
										alSym("set!"),
										alSym("bm"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("pkw"),
											alSym("i64"),
											[]any{
												alSym("val->i64"),
												[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 7},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("pkw"), alSym("kw")},
										[]any{
											alSym("ret"),
											[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("pkw"), 7}, 2},
										[]any{alSym("ret"), []any{nil}},
									},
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
												alSym("!="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 6},
												alSym("kl"),
											},
											[]any{alSym("ret"), []any{nil}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("u>"), alSym("kl"), 16},
											[]any{
												alSym("tailcall"),
												"rt_w1d_map_str_leaf_get",
												[]any{alSym("i64->val"), alSym("ew")},
												[]any{alSym("i64->val"), alSym("kw")},
												alSym("pkw"),
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("kl"), 8},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("eq"),
														alSym("b1"),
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
																	[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 6},
																	[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 6},
																},
															},
															0,
														},
													},
												},
												[]any{
													alSym("ret"),
													[]any{
														alSym("select"),
														alSym("eq"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
														[]any{nil},
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("kl"), 4},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("eq"),
														alSym("b1"),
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
																		[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 10},
																	},
																	[]any{
																		alSym("zext"),
																		alSym("i64"),
																		[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 10},
																	},
																},
															},
															0,
														},
													},
												},
												[]any{
													alSym("ret"),
													[]any{
														alSym("select"),
														alSym("eq"),
														[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
														[]any{nil},
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("kl"), 0},
											[]any{
												alSym("ret"),
												[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("d"),
													alSym("i64"),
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
																[]any{
																	alSym("zext"),
																	alSym("i64"),
																	[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 13},
																},
																[]any{
																	alSym("zext"),
																	alSym("i64"),
																	[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 13},
																},
															},
															[]any{
																alSym("xor"),
																[]any{
																	alSym("zext"),
																	alSym("i64"),
																	[]any{
																		alSym("loadx"),
																		alSym("i8"),
																		[]any{alSym("i64->ptr"), alSym("pkw")},
																		[]any{alSym("shr"), alSym("kl"), 1},
																		1,
																		14,
																	},
																},
																[]any{
																	alSym("zext"),
																	alSym("i64"),
																	[]any{
																		alSym("loadx"),
																		alSym("i8"),
																		[]any{alSym("i64->ptr"), alSym("kw")},
																		[]any{alSym("shr"), alSym("kl"), 1},
																		1,
																		14,
																	},
																},
															},
														},
													},
												},
											},
											[]any{
												alSym("ret"),
												[]any{
													alSym("select"),
													[]any{alSym("=="), alSym("d"), 0},
													[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("ew")}, 15},
													[]any{nil},
												},
											},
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
						[]any{
							[]any{
								alSym("bit"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i32"), alSym("bt"), []any{alSym("and"), alSym("h"), 31}, 4, 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("bm"), alSym("bit")}, 0},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("shr"), alSym("bm"), 32}, 0},
								[]any{
									alSym("tailcall"),
									"rt_w1d_map_str_coll",
									[]any{alSym("i64->val"), alSym("cur_w")},
									[]any{alSym("i64->val"), alSym("kw")},
									1,
								},
								[]any{alSym("ret"), []any{nil}},
							},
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
									alSym("ew"),
									alSym("i64"),
									[]any{
										alSym("val->i64"),
										[]any{
											alSym("loadx"),
											alSym("val"),
											[]any{alSym("i64->ptr"), alSym("cur_w")},
											alSym("slot_idx"),
											8,
											11,
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 4}, 0},
								[]any{alSym("progn"), []any{alSym("set!"), alSym("cur_w"), alSym("ew")}, []any{alSym("break")}},
							},
							[]any{alSym("set!"), alSym("cur_w"), alSym("ew")},
							[]any{alSym("set!"), alSym("h"), []any{alSym("shr"), alSym("h"), 5}},
							[]any{
								alSym("set!"),
								alSym("bm"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_w")}, 3},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("pkw"),
							alSym("i64"),
							[]any{
								alSym("val->i64"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur_w")}, 7},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("pkw"), alSym("kw")},
						[]any{
							alSym("ret"),
							[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur_w")}, 15},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("pkw"), 7}, 2},
						[]any{alSym("ret"), []any{nil}},
					},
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
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, 6},
								alSym("kl"),
							},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("kl"), 16},
							[]any{
								alSym("tailcall"),
								"rt_w1d_map_str_leaf_get",
								[]any{alSym("i64->val"), alSym("cur_w")},
								[]any{alSym("i64->val"), alSym("kw")},
								alSym("pkw"),
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("kl"), 8},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("eq"),
										alSym("b1"),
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
													[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 6},
													[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 6},
												},
											},
											0,
										},
									},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("select"),
										alSym("eq"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur_w")}, 15},
										[]any{nil},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("kl"), 4},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("eq"),
										alSym("b1"),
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
														[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 10},
													},
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("loadx"), alSym("i32"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 10},
													},
												},
											},
											0,
										},
									},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("select"),
										alSym("eq"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur_w")}, 15},
										[]any{nil},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("kl"), 0},
							[]any{
								alSym("ret"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur_w")}, 15},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("d"),
									alSym("i64"),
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
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pkw")}, alSym("kl"), 1, 13},
												},
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("loadx"), alSym("i8"), []any{alSym("i64->ptr"), alSym("kw")}, alSym("kl"), 1, 13},
												},
											},
											[]any{
												alSym("xor"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("loadx"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("pkw")},
														[]any{alSym("shr"), alSym("kl"), 1},
														1,
														14,
													},
												},
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("loadx"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("kw")},
														[]any{alSym("shr"), alSym("kl"), 1},
														1,
														14,
													},
												},
											},
										},
									},
								},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("select"),
									[]any{alSym("=="), alSym("d"), 0},
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur_w")}, 15},
									[]any{nil},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Part 16 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
// `rt_w1d_hnode_put` .. `rt_w1d_map_put_root_split_do` (2 routines), verbatim in template order.
// local
func xaAirRtW1dHamtPart16() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_hnode_put",
			[]any{
				[]any{alSym("hn"), alSym("val")},
				[]any{alSym("h_rem"), alSym("i64")},
				[]any{alSym("depth"), alSym("i64")},
				[]any{alSym("k"), alSym("val")},
				[]any{alSym("v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val"), alSym("i64")},
			[]any{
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
											alSym("let"),
											[]any{
												[]any{
													alSym("nhn"),
													alSym("val"),
													[]any{alSym("call"), "rt_w1d_hnode_replace_kv", alSym("hn"), alSym("i"), alSym("k"), alSym("v")},
												},
											},
											[]any{alSym("ret"), alSym("nhn"), 0},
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
				},
				[]any{
					alSym("let*"),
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
							[]any{alSym("!="), []any{alSym("and"), alSym("ew"), 4}, 0},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("nc"), alSym("val")}, []any{alSym("added"), alSym("i64")}},
								[]any{
									alSym("call"),
									"rt_w1d_hnode_put",
									alSym("el"),
									[]any{alSym("shr"), alSym("h_rem"), 5},
									[]any{alSym("+"), alSym("depth"), 5},
									alSym("k"),
									alSym("v"),
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("val->i64"), alSym("nc")}, []any{alSym("val->i64"), alSym("el")}},
									[]any{alSym("ret"), alSym("hn"), 0},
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
						},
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
									alSym("let"),
									[]any{
										[]any{
											alSym("pv"),
											alSym("val"),
											[]any{
												alSym("load"),
												alSym("val"),
												[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("el")}},
												15,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("val->i64"), alSym("pv")}, []any{alSym("val->i64"), alSym("v")}},
										[]any{alSym("ret"), alSym("hn"), 0},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("nhn"),
												alSym("val"),
												[]any{
													alSym("call"),
													"rt_w1d_hnode_replace_kv",
													alSym("hn"),
													alSym("slot_idx"),
													alSym("k"),
													alSym("v"),
												},
											},
										},
										[]any{alSym("ret"), alSym("nhn"), 0},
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
												[]any{
													alSym("and"),
													[]any{alSym("=="), alSym("pk2t"), 2},
													[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
												},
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
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_map_put_root_split_do",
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
						[]any{alSym("+"), []any{alSym("hp-get")}, []any{alSym("+"), alSym("totb"), 80}},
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
					[]any{alSym("hp-set"), []any{alSym("+"), alSym("cur"), []any{alSym("+"), alSym("totb"), 80}}},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
					[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("k")},
					[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("v")},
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
								[]any{alSym("store"), alSym("val"), alSym("pp"), 40, alSym("old_el")},
								[]any{alSym("store"), alSym("val"), alSym("pp"), 48, alSym("new_pr")},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("val"), alSym("pp"), 40, alSym("new_pr")},
								[]any{alSym("store"), alSym("val"), alSym("pp"), 48, alSym("old_el")},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("rt_p"), alSym("i64"), []any{alSym("+"), alSym("cur"), 56}},
								[]any{alSym("mp_new"), alSym("i64"), []any{alSym("+"), alSym("rt_p"), alSym("totb")}},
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
									[]any{alSym("cd"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("rt_p")}},
									[]any{alSym("cs"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("r_src")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("totb"), 32},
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
												alSym("cs"),
												[]any{alSym("-"), alSym("totb"), 32},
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
												[]any{alSym("-"), alSym("totb"), 16},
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
								[]any{alSym("i64->ptr"), alSym("rt_p")},
								alSym("slot_idx"),
								8,
								16,
								[]any{alSym("i64->val"), []any{alSym("+"), alSym("cur"), 29}},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("+"), alSym("mp_new"), 5}}},
						},
					},
				},
			},
		},
	}
}

// Returns the first half of the Group B persistent HAMT map routine bundle, in template order;
// xa-air-rt-w1d-map-routines (xa_air_rt_w1_data_hamt_b.aln) appends the second half.
func xaAirRtW1dHamtARoutines() any {
	return xaAirRtW1dConcat(
		[]any{
			xaAirRtW1dHamtPart01(),
			[]any{xaAirRtW1dHashDForm()},
			xaAirRtW1dHamtPart02(),
			xaAirRtW1dHamtPart03(),
			xaAirRtW1dHamtPart04(),
			xaAirRtW1dHamtPart05(),
			xaAirRtW1dHamtPart06(),
			xaAirRtW1dHamtPart07(),
			xaAirRtW1dHamtPart08(),
			xaAirRtW1dHamtPart09(),
			xaAirRtW1dHamtPart10(),
			xaAirRtW1dHamtPart11(),
			xaAirRtW1dHamtPart11b(),
			xaAirRtW1dHamtPart11c(),
			xaAirRtW1dHamtPart12(),
			xaAirRtW1dHamtPart13(),
			xaAirRtW1dHamtPart14(),
			xaAirRtW1dHamtPart15(),
			xaAirRtW1dHamtPart15b(),
			xaAirRtW1dHamtPart15c(),
			xaAirRtW1dHamtPart16(),
		},
	)
}

// Pure 4-arg `(ext-bytes-f32-beam-search q eb meta s)` copying & FBIP in-place builtin entrypoints.
func xaAirRtW1dExtBytesF32BeamApi() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_eb_beam_chk",
			[]any{
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("eb"), alSym("val")},
				[]any{alSym("meta"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wq"), alSym("i64"), []any{alSym("val->i64"), alSym("q")}},
					[]any{alSym("we"), alSym("i64"), []any{alSym("val->i64"), alSym("eb")}},
					[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("meta")}},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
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
						[]any{alSym("!="), []any{alSym("and"), alSym("we"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("we")}, -5},
								248,
							},
							64,
						},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), 0}},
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
							136,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_i64v", alSym("wm")},
						[]any{alSym("ret"), 0},
					},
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
							56,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_f64v", alSym("ws")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("_base"), alSym("i64")}, []any{alSym("blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("eb")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("mlen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wm")}, 3},
							},
							[]any{
								alSym("slen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 3},
							},
							[]any{
								alSym("qlen"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wq")}, 3},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<"), alSym("mlen"), 9}, []any{alSym("<"), alSym("slen"), 4}},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("mp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("wm"), 11}}},
								[]any{alSym("vec_off"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), 0}},
								[]any{alSym("dim"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), 8}},
								[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), 16}},
								[]any{alSym("opos"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), 24}},
								[]any{alSym("npos"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), 32}},
								[]any{alSym("e0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), 40}},
								[]any{alSym("pk_off"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), 48}},
								[]any{alSym("su"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), 56}},
								[]any{alSym("ef"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), 64}},
								[]any{
									alSym("ccap"),
									alSym("i64"),
									[]any{
										alSym("f64->i64"),
										[]any{
											alSym("load"),
											alSym("f64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), 11}},
											16,
										},
									},
								},
								[]any{alSym("vw"), alSym("i64"), []any{alSym("shr"), []any{alSym("+"), alSym("n"), 63}, 6}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("dim"), 1},
									[]any{alSym(">"), alSym("dim"), alSym("qlen")},
									[]any{alSym(">"), alSym("dim"), 268435456},
									[]any{alSym("<"), alSym("n"), 1},
									[]any{alSym(">"), alSym("n"), 2147483647},
									[]any{alSym("<"), alSym("su"), 0},
									[]any{alSym(">="), alSym("su"), alSym("n")},
									[]any{alSym("<"), alSym("ef"), 1},
									[]any{alSym(">"), alSym("ef"), alSym("n")},
									[]any{alSym(">"), alSym("ef"), 4096},
									[]any{alSym("<"), alSym("ccap"), 1},
									[]any{alSym(">"), alSym("ccap"), 1048576},
									[]any{alSym("<"), alSym("e0"), 0},
									[]any{alSym(">"), alSym("e0"), 268435456},
									[]any{alSym("<"), alSym("vec_off"), 0},
									[]any{alSym(">"), alSym("vec_off"), alSym("blen")},
									[]any{
										alSym(">"),
										alSym("n"),
										[]any{
											alSym("udiv"),
											[]any{alSym("-"), alSym("blen"), alSym("vec_off")},
											[]any{alSym("shl"), alSym("dim"), 2},
										},
									},
									[]any{alSym("<"), alSym("opos"), 0},
									[]any{alSym(">"), alSym("opos"), alSym("blen")},
									[]any{
										alSym(">"),
										[]any{alSym("+"), alSym("n"), 1},
										[]any{alSym("udiv"), []any{alSym("-"), alSym("blen"), alSym("opos")}, 4},
									},
									[]any{alSym("<"), alSym("npos"), 0},
									[]any{alSym(">"), alSym("npos"), alSym("blen")},
									[]any{
										alSym(">"),
										alSym("e0"),
										[]any{alSym("udiv"), []any{alSym("-"), alSym("blen"), alSym("npos")}, 4},
									},
									[]any{alSym("<"), alSym("pk_off"), 0},
									[]any{alSym(">"), alSym("pk_off"), alSym("blen")},
									[]any{
										alSym(">"),
										alSym("n"),
										[]any{alSym("udiv"), []any{alSym("-"), alSym("blen"), alSym("pk_off")}, 24},
									},
									[]any{
										alSym(">"),
										[]any{
											alSym("+"),
											[]any{alSym("+"), 4, []any{alSym("shl"), []any{alSym("+"), alSym("ef"), alSym("ccap")}, 1}},
											alSym("vw"),
										},
										alSym("slen"),
									},
								},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
							},
							[]any{alSym("ret"), 1},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_ext_bytes_f32_beam_search",
			[]any{
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("eb"), alSym("val")},
				[]any{alSym("meta"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("call"), "rt_w1d_eb_beam_chk", alSym("q"), alSym("eb"), alSym("meta"), alSym("s")},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("c"), alSym("val"), []any{alSym("call"), "rt_w1d_f64v_copy", alSym("s")}}},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("_blen"), alSym("i64")}},
					[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("eb")},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("call"),
								"rt_w1d_eb_beam_run",
								[]any{alSym("val->i64"), alSym("q")},
								alSym("base"),
								[]any{alSym("val->i64"), alSym("meta")},
								[]any{alSym("val->i64"), alSym("c")},
							},
							0,
						},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("ret"), alSym("c")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_ext_bytes_f32_beam_search",
			[]any{
				[]any{alSym("q"), alSym("val")},
				[]any{alSym("eb"), alSym("val")},
				[]any{alSym("meta"), alSym("val")},
				[]any{alSym("s"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_f64v_inplace", alSym("s")}, 0},
				[]any{
					alSym("tailcall"),
					"rt_b_ext_bytes_f32_beam_search",
					alSym("q"),
					alSym("eb"),
					alSym("meta"),
					alSym("s"),
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("call"), "rt_w1d_eb_beam_chk", alSym("q"), alSym("eb"), alSym("meta"), alSym("s")},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("_blen"), alSym("i64")}},
				[]any{alSym("call"), "rt_ext_bytes_resolve", alSym("eb")},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("call"),
							"rt_w1d_eb_beam_run",
							[]any{alSym("val->i64"), alSym("q")},
							alSym("base"),
							[]any{alSym("val->i64"), alSym("meta")},
							[]any{alSym("val->i64"), alSym("s")},
						},
						0,
					},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{alSym("ret"), alSym("s")},
		},
	}
}

