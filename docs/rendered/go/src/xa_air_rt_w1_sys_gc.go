// [Alien pure view (go) | 30 fns, 0 structs | 0 effectful]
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

// Shared inline Cheney copy-or-forward AST form for a moving heap pointer `op` (header `chdr`, tag `tg`) stored
// into `[dst-base + dst-off]`. When `maj-p` is non-nil, >= 256 KiB LOS-eligible leaves pause inside the `>= 40` arm.
func xaAirRtW1sGcCopySlot(op any, chdr any, tg any, dstBase any, dstOff any, majP any) any {
	return []any{
		alSym("if"),
		[]any{alSym("!="), chdr, 6152},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), chdr, 1}, 0},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), dstBase},
				dstOff,
				[]any{alSym("or"), []any{alSym("-"), chdr, 1}, tg},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ctot"), alSym("i64"), []any{alSym("shr"), chdr, 8}}},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), alSym("ctot"), 40},
					alCons(alSym("progn"), append(
						func() any {
							if alTruthy(majP) {
								return []any{
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("ctot"), 262144},
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{
													alSym("and"),
													[]any{alSym("shr"), 2156005508, []any{alSym("shr"), []any{alSym("and"), chdr, 248}, 3}},
													1,
												},
												0,
											},
											[]any{alSym("ret"), []any{alSym("ptr->i64"), alSym("to_p")}, alSym("scan")},
										},
									},
								}
							} else {
								return nil
							}
						}(),
						[]any{
							[]any{alSym("store"), alSym("i64"), alSym("to_p"), 0, chdr},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("off"), alSym("i64"), []any{alSym("-"), alSym("ctot"), 32}}},
								[]any{
									alSym("while"),
									[]any{alSym(">"), alSym("off"), 8},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("to_p"),
										alSym("off"),
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, op, alSym("off")},
									},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("to_p"),
										[]any{alSym("+"), alSym("off"), 16},
										[]any{
											alSym("vload"),
											[]any{alSym("vec"), alSym("i8"), 16},
											op,
											[]any{alSym("+"), alSym("off"), 16},
										},
									},
									[]any{alSym("set!"), alSym("off"), []any{alSym("-"), alSym("off"), 32}},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("to_p"),
									8,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, op, 8},
								},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("to_p"),
									24,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, op, 24},
								},
							},
						},
					)),
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("to_p"), 0, chdr},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ctot"), 24},
							[]any{
								alSym("vstore"),
								[]any{alSym("vec"), alSym("i8"), 16},
								alSym("to_p"),
								8,
								[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, op, 8},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ctot"), 32},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i64"), alSym("to_p"), 8, []any{alSym("load"), alSym("i64"), op, 8}},
									[]any{
										alSym("vstore"),
										[]any{alSym("vec"), alSym("i8"), 16},
										alSym("to_p"),
										16,
										[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, op, 16},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("ctot"), 16},
									[]any{alSym("store"), alSym("i64"), alSym("to_p"), 8, []any{alSym("load"), alSym("i64"), op, 8}},
								},
							},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					op,
					0,
					[]any{alSym("or"), []any{alSym("ptr->i64"), alSym("to_p")}, 1},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), dstBase},
					dstOff,
					[]any{alSym("or"), []any{alSym("ptr->i64"), alSym("to_p")}, tg},
				},
				[]any{alSym("set!"), alSym("to_p"), []any{alSym("ptr+"), alSym("to_p"), alSym("ctot")}},
			},
		},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("np"), alSym("i64"), []any{alSym("ptr->i64"), alSym("to_p")}}},
			[]any{alSym("store"), alSym("i64"), alSym("to_p"), 0, 6152},
			[]any{
				alSym("vstore"),
				[]any{alSym("vec"), alSym("i8"), 16},
				alSym("to_p"),
				8,
				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, op, 8},
			},
			[]any{alSym("store"), alSym("i64"), op, 0, []any{alSym("or"), alSym("np"), 1}},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), dstBase},
				dstOff,
				[]any{alSym("or"), alSym("np"), tg},
			},
			[]any{alSym("set!"), alSym("to_p"), []any{alSym("ptr+"), alSym("to_p"), 24}},
		},
	}
}

// Single-slot moving-pointer copy helper for zero-spill major Cheney scans (no sbin).
// local
func xaAirRtW1sGcMajorFastSlot(ovExpr any, dstBase any, dstOff any) any {
	return []any{
		alSym("let"),
		[]any{[]any{alSym("ov"), alSym("i64"), ovExpr}},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("u<"), []any{alSym("-"), alSym("ov"), alSym("os")}, alSym("tosz")},
				[]any{alSym("u<"), []any{alSym("-"), alSym("ov"), alSym("ns")}, alSym("tnsz")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("ov"), 7}}},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), []any{alSym("-"), alSym("tg"), 1}, 6},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("and"), alSym("ov"), -8}}},
							[]any{alSym("chdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}},
						},
						xaAirRtW1sGcCopySlot(alSym("op"), alSym("chdr"), alSym("tg"), dstBase, dstOff, true),
					},
				},
			},
		},
	}
}

// Pair (hdr == 6152) branch of `rt_w1s_gc_scan_major_fast`: zero-spill 2x-MLP across car/cdr (3 copy-slot bodies),
// reloading cdr from L1 after copying car, checking car/cdr aliasing, and keeping `scan` unchanged for LOS pause.
// local
func xaAirRtW1sGcMajorFastPair() any {
	return []any{
		alSym("progn"),
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("ov0"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 8},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{
						alSym("or"),
						[]any{alSym("u<"), []any{alSym("-"), alSym("ov0"), alSym("os")}, alSym("tosz")},
						[]any{alSym("u<"), []any{alSym("-"), alSym("ov0"), alSym("ns")}, alSym("tnsz")},
					},
					[]any{alSym("u<"), []any{alSym("-"), []any{alSym("and"), alSym("ov0"), 7}, 1}, 6},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("tg0"), alSym("i64"), []any{alSym("and"), alSym("ov0"), 7}},
						[]any{
							alSym("op0"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("and"), alSym("ov0"), -8}},
						},
						[]any{alSym("chdr0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op0"), 0}},
						[]any{alSym("chdr1"), alSym("i64"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ov1p"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 16},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u<"), []any{alSym("-"), alSym("ov1p"), alSym("os")}, alSym("tosz")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("ov1p"), alSym("ns")}, alSym("tnsz")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), []any{alSym("-"), []any{alSym("and"), alSym("ov1p"), 7}, 1}, 6},
								[]any{
									alSym("set!"),
									alSym("chdr1"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("and"), alSym("ov1p"), -8}},
										0,
									},
								},
							},
						},
					},
					xaAirRtW1sGcCopySlot(alSym("op0"), alSym("chdr0"), alSym("tg0"), alSym("scan"), 8, true),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("chdr1"), 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("ov1"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 16},
								},
								[]any{alSym("tg1"), alSym("i64"), []any{alSym("and"), alSym("ov1"), 7}},
								[]any{
									alSym("op1"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("and"), alSym("ov1"), -8}},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("ptr->i64"), alSym("op1")},
									[]any{alSym("ptr->i64"), alSym("op0")},
								},
								[]any{alSym("set!"), alSym("chdr1"), []any{alSym("load"), alSym("i64"), alSym("op1"), 0}},
							},
							xaAirRtW1sGcCopySlot(alSym("op1"), alSym("chdr1"), alSym("tg1"), alSym("scan"), 16, true),
						},
					},
				},
				xaAirRtW1sGcMajorFastSlot(
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 16},
					alSym("scan"),
					16,
				),
			},
		},
		[]any{alSym("set!"), alSym("scan"), []any{alSym("+"), alSym("scan"), 24}},
	}
}

// Generic (hdr != 6152) branch of `rt_w1s_gc_scan_major_fast`: zero-spill 1-slot loop with fast paths for strings (16),
// HAMT nodes (232), maps (168, root at +16), vectors (104), and closures (32).
// local
func xaAirRtW1sGcMajorFastGeneric() any {
	return []any{
		alSym("let"),
		[]any{
			[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
			[]any{alSym("sb"), alSym("i64"), 0},
			[]any{alSym("se"), alSym("i64"), 0},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 16},
			[]any{
				alSym("progn"),
				[]any{
					alSym("set!"),
					alSym("scan"),
					[]any{alSym("+"), alSym("scan"), []any{alSym("shr"), alSym("hdr"), 8}},
				},
				[]any{alSym("continue")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 232},
			[]any{
				alSym("progn"),
				[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("scan"), 16}},
				[]any{
					alSym("set!"),
					alSym("se"),
					[]any{alSym("+"), alSym("scan"), []any{alSym("shr"), alSym("hdr"), 8}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("sub"), 168},
				[]any{
					alSym("progn"),
					[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("scan"), 16}},
					[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("scan"), 24}},
				},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("and"), []any{alSym("shr"), 577282360, []any{alSym("shr"), alSym("sub"), 3}}, 1},
							0,
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("set!"),
								alSym("scan"),
								[]any{alSym("+"), alSym("scan"), []any{alSym("shr"), alSym("hdr"), 8}},
							},
							[]any{alSym("continue")},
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
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 8},
								},
							},
							[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("scan"), 16}},
							[]any{
								alSym("set!"),
								alSym("se"),
								[]any{alSym("+"), []any{alSym("+"), alSym("scan"), 16}, []any{alSym("shl"), alSym("n"), 3}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 32},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("scan"), 32}},
								[]any{
									alSym("set!"),
									alSym("se"),
									[]any{alSym("+"), alSym("scan"), []any{alSym("shr"), alSym("hdr"), 8}},
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("scan"), 8}},
								[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("scan"), 16}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("while"),
			[]any{alSym("u<"), alSym("sb"), alSym("se")},
			xaAirRtW1sGcMajorFastSlot(
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 0},
				alSym("sb"),
				0,
			),
			[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("sb"), 8}},
		},
		[]any{
			alSym("set!"),
			alSym("scan"),
			[]any{
				alSym("+"),
				alSym("scan"),
				[]any{
					alSym("shr"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 0},
					8,
				},
			},
		},
	}
}

// Slot scanner for the sbin major Cheney scanner (zero stack spills): pauses on >= 256 KiB or sbin/LOS hits.
// local
func xaAirRtW1sGcMajorSbinSlot(ovExpr any, dstBase any, dstOff any) any {
	return []any{
		alSym("let"),
		[]any{[]any{alSym("ov"), alSym("i64"), ovExpr}},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("u<"), []any{alSym("-"), alSym("ov"), alSym("os")}, alSym("tosz")},
				[]any{alSym("u<"), []any{alSym("-"), alSym("ov"), alSym("ns")}, alSym("tnsz")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("ov"), 7}}},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), []any{alSym("-"), alSym("tg"), 1}, 6},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("and"), alSym("ov"), -8}}},
							[]any{alSym("chdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}},
						},
						xaAirRtW1sGcCopySlot(alSym("op"), alSym("chdr"), alSym("tg"), dstBase, dstOff, true),
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("ov"), 7}}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 2}, []any{alSym("=="), alSym("tg"), 5}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ohdr"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("and"), alSym("ov"), -8}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("ohdr"), 4}, 0},
								[]any{alSym("=="), []any{alSym("and"), alSym("ohdr"), 248}, 144},
							},
							[]any{alSym("ret"), []any{alSym("ptr->i64"), alSym("to_p")}, alSym("scan")},
						},
					},
				},
			},
		},
	}
}

// Pair (hdr == 6152) branch of the call-free sbin major Cheney scanner (TC+69648 has unmarked entries).
func xaAirRtW1sGcMajorSbinPair() any {
	return []any{
		alSym("progn"),
		xaAirRtW1sGcMajorSbinSlot(
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 8},
			alSym("scan"),
			8,
		),
		xaAirRtW1sGcMajorSbinSlot(
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 16},
			alSym("scan"),
			16,
		),
		[]any{alSym("set!"), alSym("scan"), []any{alSym("+"), alSym("scan"), 24}},
	}
}

// Generic (hdr != 6152) branch of the call-free sbin major Cheney scanner (TC+69648 has unmarked entries).
func xaAirRtW1sGcMajorSbinGeneric() any {
	return []any{
		alSym("let"),
		[]any{
			[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
			[]any{alSym("sb"), alSym("i64"), 0},
			[]any{alSym("se"), alSym("i64"), 0},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 16},
			[]any{
				alSym("progn"),
				[]any{
					alSym("set!"),
					alSym("scan"),
					[]any{alSym("+"), alSym("scan"), []any{alSym("shr"), alSym("hdr"), 8}},
				},
				[]any{alSym("continue")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 232},
			[]any{
				alSym("progn"),
				[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("scan"), 16}},
				[]any{
					alSym("set!"),
					alSym("se"),
					[]any{alSym("+"), alSym("scan"), []any{alSym("shr"), alSym("hdr"), 8}},
				},
			},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("and"), []any{alSym("shr"), 577282360, []any{alSym("shr"), alSym("sub"), 3}}, 1},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("scan"),
							[]any{alSym("+"), alSym("scan"), []any{alSym("shr"), alSym("hdr"), 8}},
						},
						[]any{alSym("continue")},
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
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 8},
							},
						},
						[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("scan"), 16}},
						[]any{
							alSym("set!"),
							alSym("se"),
							[]any{alSym("+"), []any{alSym("+"), alSym("scan"), 16}, []any{alSym("shl"), alSym("n"), 3}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sub"), 168},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("scan"), 16}},
							[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("scan"), 24}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 32},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("scan"), 32}},
								[]any{
									alSym("set!"),
									alSym("se"),
									[]any{alSym("+"), alSym("scan"), []any{alSym("shr"), alSym("hdr"), 8}},
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("scan"), 8}},
								[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("scan"), 16}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("while"),
			[]any{alSym("u<"), alSym("sb"), alSym("se")},
			xaAirRtW1sGcMajorSbinSlot(
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 0},
				alSym("sb"),
				0,
			),
			[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("sb"), 8}},
		},
		[]any{
			alSym("set!"),
			alSym("scan"),
			[]any{
				alSym("+"),
				alSym("scan"),
				[]any{
					alSym("shr"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 0},
					8,
				},
			},
		},
	}
}

// Wraps static pair/generic branches into a call-free leaf major Cheney scanner returning (to_p, pause_obj).
// Pause-protocol invariant: to-space never overlaps [os, os+osz) or [ns, ns+nsz), and rt_w1s_los_reg(is_maj=1)
// registers newly promoted LOS objects already marked, so rescanning a paused object is 100% idempotent.
func xaAirRtW1sGcWrapMajorFast(name any, genBr any, pairBr any) any {
	return []any{
		alSym("routine"),
		name,
		[]any{
			[]any{alSym("scan_s"), alSym("i64")},
			[]any{alSym("to_p_in"), alSym("i64")},
			[]any{alSym("ns"), alSym("i64")},
			[]any{alSym("nsz"), alSym("i64")},
			[]any{alSym("os"), alSym("i64")},
			[]any{alSym("osz"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64"), alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("scan"), alSym("i64"), alSym("scan_s")},
				[]any{alSym("to_p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("to_p_in")}},
				[]any{alSym("tnsz"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("nsz"), 7}, -8}},
				[]any{alSym("tosz"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("osz"), 7}, -8}},
			},
			[]any{
				alSym("while"),
				[]any{alSym("u<"), alSym("scan"), []any{alSym("ptr->i64"), alSym("to_p")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("hdr"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 0},
						},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("hdr"), 6152}, genBr, pairBr},
				},
			},
			[]any{alSym("ret"), []any{alSym("ptr->i64"), alSym("to_p")}, 0},
		},
	}
}

// Builds `rt_w1s_gc_scan_major_fast` (zero-spill 2x-MLP pair + generic scanner) and its `rt_w1s_gc_scan_major_loop` driver.
// local
func xaAirRtW1sRtW1sGcScanMajorLoopForms() any {
	return []any{
		xaAirRtW1sGcWrapMajorFast(
			"rt_w1s_gc_scan_major_fast",
			xaAirRtW1sGcMajorFastGeneric(),
			xaAirRtW1sGcMajorFastPair(),
		),
		[]any{
			alSym("routine"),
			"rt_w1s_gc_scan_major_loop",
			[]any{
				[]any{alSym("scan_s"), alSym("i64")},
				[]any{alSym("to_p_in"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("nsz"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("osz"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("scan"), alSym("i64"), alSym("scan_s")},
					[]any{alSym("to_p"), alSym("i64"), alSym("to_p_in")},
					[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 8}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("tp"), alSym("i64")}, []any{alSym("pause"), alSym("i64")}},
						[]any{
							alSym("call"),
							"rt_w1s_gc_scan_major_fast",
							alSym("scan"),
							alSym("to_p"),
							alSym("ns"),
							alSym("nsz"),
							alSym("os"),
							alSym("osz"),
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("pause"), 0}, []any{alSym("ret"), alSym("tp")}},
						[]any{alSym("store"), alSym("i64"), alSym("tmp"), 0, alSym("tp")},
						[]any{
							alSym("set!"),
							alSym("scan"),
							[]any{
								alSym("call"),
								"rt_w1s_gc_scan_obj_2gen",
								alSym("pause"),
								alSym("ns"),
								[]any{alSym("+"), alSym("ns"), alSym("nsz")},
								alSym("os"),
								[]any{alSym("+"), alSym("os"), alSym("osz")},
								[]any{alSym("ptr->i64"), alSym("tmp")},
								1,
							},
						},
						[]any{alSym("set!"), alSym("to_p"), []any{alSym("load"), alSym("i64"), alSym("tmp"), 0}},
					},
				},
				[]any{alSym("ret"), alSym("to_p")},
			},
		},
	}
}

// Part 1 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 7 routines.
// local
func xaAirRtW1sGcArenaRoutinesPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_err_arena_depth",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1s_arena_depth"}},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_fatal_sb_mem",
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
			[]any{alSym("tailcall"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1s_sb_mem"}},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_rem_try_grow",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cnt"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-count")}},
					[]any{alSym("cap"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-cap")}},
					[]any{alSym("buf"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-buf")}},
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
					[]any{alSym("ret"), 0},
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
				[]any{alSym("tc-store"), alSym("remset-buf"), alSym("m")},
				[]any{alSym("tc-store"), alSym("remset-cap"), alSym("ncap")},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_rem_grow_and_push",
			[]any{[]any{alSym("slot_addr"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1s_rem_try_grow"}, 0},
				[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret")}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cnt"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-count")}}},
				[]any{
					alSym("storex"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("tc-load"), alSym("remset-buf")}},
					alSym("cnt"),
					8,
					0,
					alSym("slot_addr"),
				},
				[]any{alSym("tc-store"), alSym("remset-count"), []any{alSym("+"), alSym("cnt"), 1}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_rem_slot",
			[]any{[]any{alSym("slot_addr"), alSym("i64")}, []any{alSym("vw"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("slot_addr")},
				0,
				alSym("vw"),
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("vw"), 7}}},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), []any{alSym("-"), alSym("tg"), 1}, 6},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
						[]any{
							alSym("nsz"),
							alSym("i64"),
							[]any{alSym("-"), []any{alSym("tc-load"), alSym("nursery-end")}, alSym("ns")},
						},
						[]any{alSym("adepth"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("adepth"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("u<"), []any{alSym("-"), alSym("slot_addr"), alSym("ns")}, alSym("nsz")},
								[]any{alSym("ret")},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("u>="),
									[]any{alSym("-"), []any{alSym("-"), alSym("vw"), alSym("tg")}, alSym("ns")},
									alSym("nsz"),
								},
								[]any{alSym("ret")},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("vw"), alSym("tg")}}},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), []any{alSym("-"), alSym("obj"), alSym("ns")}, alSym("nsz")},
								[]any{alSym("ret")},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
									[]any{
										alSym("a0_hp"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 63424}},
											0,
										},
									},
									[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("u>="), alSym("obj"), alSym("a0_hp")},
										[]any{alSym("u<"), alSym("obj"), alSym("cur_hp")},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("abase"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}}},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("u<"), alSym("slot_addr"), alSym("abase")},
												[]any{alSym("u>="), alSym("slot_addr"), alSym("cur_hp")},
											},
											[]any{
												alSym("let*"),
												[]any{
													[]any{
														alSym("top_ent"),
														alSym("i64"),
														[]any{
															alSym("+"),
															[]any{alSym("+"), alSym("tc"), 63424},
															[]any{alSym("shl"), []any{alSym("-"), alSym("adepth"), 1}, 5},
														},
													},
													[]any{
														alSym("fl"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("top_ent")}, 16},
													},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("top_ent")},
													16,
													[]any{alSym("or"), alSym("fl"), 1},
												},
											},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), []any{alSym("-"), alSym("slot_addr"), alSym("ns")}, alSym("nsz")},
								[]any{alSym("ret")},
							},
						},
					},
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
								alSym("and"),
								[]any{alSym("!="), alSym("buf"), 0},
								[]any{alSym(">"), alSym("cnt"), 0},
								[]any{
									alSym("=="),
									[]any{
										alSym("loadx"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("buf")},
										[]any{alSym("-"), alSym("cnt"), 1},
										8,
										0,
									},
									alSym("slot_addr"),
								},
							},
							[]any{alSym("ret")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("buf"), 0},
								[]any{alSym(">="), alSym("cnt"), alSym("cap")},
							},
							[]any{alSym("tailcall"), "rt_w1s_rem_grow_and_push", alSym("slot_addr")},
						},
						[]any{
							alSym("storex"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("buf")},
							alSym("cnt"),
							8,
							0,
							alSym("slot_addr"),
						},
						[]any{alSym("tc-store"), alSym("remset-count"), []any{alSym("+"), alSym("cnt"), 1}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_arena_enter",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("depth"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("depth"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("u>="), alSym("depth"), 64},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_arena_depth"}, []any{alSym("ret")}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
								[]any{
									alSym("ent"),
									alSym("ptr"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 63424}, []any{alSym("shl"), alSym("depth"), 5}},
									},
								},
								[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
								[]any{
									alSym("caller_fp"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), []any{alSym("fp-get")}}, 0},
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("ent"), 0, alSym("cur_hp")},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ent"),
								8,
								[]any{
									alSym("or"),
									[]any{
										alSym("and"),
										[]any{
											alSym("+"),
											[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
											[]any{alSym("tc-load"), alSym("gc-major-cnt")},
										},
										4294967295,
									},
									[]any{alSym("shl"), []any{alSym("tc-load"), alSym("remset-count")}, 32},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ent"),
								16,
								[]any{alSym("shl"), []any{alSym("tc-load"), alSym("catch-top")}, 1},
							},
							[]any{alSym("store"), alSym("i64"), alSym("ent"), 24, alSym("caller_fp")},
							[]any{alSym("tc-store"), alSym("arena-base"), alSym("cur_hp")},
							[]any{alSym("tc-store"), alSym("arena-depth"), []any{alSym("+"), alSym("depth"), 1}},
							[]any{
								alSym("storex"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 72192}},
								alSym("depth"),
								8,
								0,
								[]any{alSym("tc-load"), alSym("arena-epoch")},
							},
							[]any{alSym("tc-store"), alSym("arena-epoch"), 0},
							[]any{alSym("ret")},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{
							alSym("ent"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 63424}},
						},
						[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{
							alSym("caller_fp"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), []any{alSym("fp-get")}}, 0},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("ent"), 0, alSym("cur_hp")},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("ent"),
						8,
						[]any{
							alSym("or"),
							[]any{
								alSym("and"),
								[]any{
									alSym("+"),
									[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
									[]any{alSym("tc-load"), alSym("gc-major-cnt")},
								},
								4294967295,
							},
							[]any{alSym("shl"), []any{alSym("tc-load"), alSym("remset-count")}, 32},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("ent"),
						16,
						[]any{alSym("shl"), []any{alSym("tc-load"), alSym("catch-top")}, 1},
					},
					[]any{alSym("store"), alSym("i64"), alSym("ent"), 24, alSym("caller_fp")},
					[]any{alSym("tc-store"), alSym("arena-base"), alSym("cur_hp")},
					[]any{alSym("tc-store"), alSym("arena-depth"), []any{alSym("+"), alSym("depth"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-epoch")}, 0},
						[]any{alSym("tc-store"), alSym("arena-epoch"), alSym("depth")},
					},
					[]any{alSym("ret")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_arena_unwind_to",
			[]any{[]any{alSym("fp"), alSym("i64")}, []any{alSym("cb"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("orig_depth"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}},
					[]any{alSym("depth"), alSym("i64"), alSym("orig_depth")},
					[]any{
						alSym("arr"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 63424},
					},
					[]any{alSym("new_abase"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("depth"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("ent"),
								alSym("i64"),
								[]any{alSym("+"), alSym("arr"), []any{alSym("shl"), []any{alSym("-"), alSym("depth"), 1}, 5}},
							},
							[]any{
								alSym("efp"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 24},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("efp"), alSym("fp")},
							[]any{alSym("set!"), alSym("depth"), []any{alSym("-"), alSym("depth"), 1}},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("efp"), alSym("fp")},
									[]any{alSym("!="), alSym("cb"), 0},
									[]any{
										alSym("u>="),
										[]any{
											alSym("shr"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 16},
											1,
										},
										alSym("cb"),
									},
								},
								[]any{alSym("set!"), alSym("depth"), []any{alSym("-"), alSym("depth"), 1}},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("ent")},
										16,
										[]any{
											alSym("or"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 16},
											1,
										},
									},
									[]any{
										alSym("set!"),
										alSym("new_abase"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 0},
									},
									[]any{alSym("break")},
								},
							},
						},
					},
				},
				[]any{alSym("tc-store"), alSym("arena-depth"), alSym("depth")},
				[]any{alSym("tc-store"), alSym("arena-base"), alSym("new_abase")},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("<"), alSym("depth"), alSym("orig_depth")},
						[]any{alSym(">"), alSym("depth"), 0},
					},
					[]any{
						alSym("tc-store"),
						alSym("arena-epoch"),
						[]any{
							alSym("loadx"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("arr"), 8768}},
							alSym("depth"),
							8,
							0,
						},
					},
				},
			},
		},
	}
}

// Part 2 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 7 routines.
// local
func xaAirRtW1sGcArenaRoutinesPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_arena_unwind_to_depth",
			[]any{[]any{alSym("target_depth"), alSym("i64")}, []any{alSym("mark_dirty"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("depth"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}}},
				[]any{
					alSym("if"),
					[]any{alSym("u<="), alSym("depth"), alSym("target_depth")},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{alSym("arr"), alSym("i64"), []any{alSym("+"), alSym("tc"), 63424}},
						[]any{alSym("dirty"), alSym("i64"), alSym("mark_dirty")},
						[]any{alSym("k"), alSym("i64"), alSym("target_depth")},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("depth")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("fl"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("arr"), []any{alSym("shl"), alSym("k"), 5}}},
										16,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 3}, 0},
								[]any{alSym("set!"), alSym("dirty"), 1},
							},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{alSym("tc-store"), alSym("arena-depth"), alSym("target_depth")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("target_depth"), 0},
						[]any{alSym("progn"), []any{alSym("tc-store"), alSym("arena-base"), 0}, []any{alSym("ret")}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ent"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("arr"),
									[]any{alSym("shl"), []any{alSym("-"), alSym("target_depth"), 1}, 5},
								},
							},
						},
						[]any{
							alSym("tc-store"),
							alSym("arena-base"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 0},
						},
						[]any{
							alSym("tc-store"),
							alSym("arena-epoch"),
							[]any{
								alSym("loadx"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 72192}},
								alSym("target_depth"),
								8,
								0,
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("dirty"), 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("ent")},
								16,
								[]any{
									alSym("or"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 16},
									1,
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_sync_arenas",
			[]any{[]any{alSym("tc"), alSym("i64")}, []any{alSym("base_hp"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("depth"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("depth"), 0}, []any{alSym("ret")}},
				[]any{alSym("tc-store"), alSym("arena-base"), alSym("base_hp")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ent"), alSym("i64"), []any{alSym("+"), alSym("tc"), 63424}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("depth")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 0, alSym("base_hp")},
						[]any{alSym("set!"), alSym("ent"), []any{alSym("+"), alSym("ent"), 32}},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_rlim_inf",
			[]any{[]any{alSym("res"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rl"), alSym("ptr"), []any{alSym("alloca"), 16}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("sys"),
							alSym("prlimit64"),
							0,
							alSym("res"),
							0,
							[]any{alSym("ptr->i64"), alSym("rl")},
						},
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("rl"), 0}, -1},
						1,
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_thp_hint",
			[]any{
				[]any{alSym("base"), alSym("i64")},
				[]any{alSym("sz"), alSym("i64")},
				[]any{alSym("skip"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("linux-kernel"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tcb"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u>"), alSym("sz"), alSym("skip")},
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcb"), 122888}},
										0,
									},
									0,
								},
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcb"), 123000}},
										0,
									},
									0,
								},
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
							},
							[]any{
								alSym("sys-void"),
								alSym("madvise"),
								[]any{alSym("+"), alSym("base"), alSym("skip")},
								[]any{alSym("-"), alSym("sz"), alSym("skip")},
								14,
							},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_thp_hint_heap",
			[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1s_thp_hint",
				alSym("base"),
				alSym("sz"),
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("u>="), alSym("sz"), 16777216},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("non-main")}, 0},
					},
					0,
					2097152,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_map_nursery",
			[]any{[]any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym(">"), alSym("sz"), 0},
					[]any{alSym("u<="), alSym("sz"), 1073741824},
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
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), []any{alSym("call"), "rt_w1s_rlim_inf", 9}, 0},
						[]any{alSym("!="), []any{alSym("call"), "rt_w1s_rlim_inf", 2}, 0},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("rsz"), alSym("i64"), []any{alSym("shl"), alSym("sz"), 2}},
							[]any{
								alSym("m"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("mmap"), 0, alSym("rsz"), 3, 16418, -1, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("m"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w1s_thp_hint", alSym("m"), alSym("rsz"), 2097152},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_nur_rsv_base"}},
									0,
									alSym("m"),
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_nur_rsv_end"}},
									0,
									[]any{alSym("+"), alSym("m"), alSym("rsz")},
								},
								[]any{alSym("ret"), alSym("m")},
							},
						},
					},
				},
			},
			[]any{alSym("ret"), []any{alSym("sys"), alSym("mmap"), 0, alSym("sz"), 3, 34, -1, 0}},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_init_heap",
			[]any{[]any{alSym("sz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sbuf"), alSym("ptr"), []any{alSym("alloca"), 8}}},
				[]any{alSym("store"), alSym("i64"), alSym("sbuf"), 0, -7046029254386353131},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("got"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("getrandom"), []any{alSym("ptr->i64"), alSym("sbuf")}, 8, 0},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
						0,
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("got"), 8},
							[]any{alSym("load"), alSym("i64"), alSym("sbuf"), 0},
							-7046029254386353131,
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tab"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 135168, 3, 34, -1, 0}}},
				[]any{alSym("if"), []any{alSym("<="), alSym("tab"), 0}, []any{alSym("ret"), alSym("tab")}},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
					0,
					alSym("tab"),
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("nb"), alSym("i64"), []any{alSym("call"), "rt_w1s_map_nursery", alSym("sz")}}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("nb"), 0},
						[]any{alSym("call-void"), "rt_w1s_prefault_init", alSym("nb"), alSym("sz")},
					},
					[]any{alSym("ret"), alSym("nb")},
				},
			},
		},
	}
}

// Part 3 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 6 routines.
// local
func xaAirRtW1sGcArenaRoutinesPart03() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_arena_grow",
			[]any{[]any{alSym("need"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
					[]any{alSym("step"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-size")}},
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
						alSym("re0"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_nur_rsv_end"}},
							0,
						},
					},
					[]any{alSym("mcap"), alSym("i64"), []any{alSym("call"), "rt_w1s_max_heap_cap"}},
					[]any{
						alSym("re"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("mcap"), 0},
								[]any{alSym("u>"), []any{alSym("-"), alSym("re0"), alSym("ns")}, alSym("mcap")},
							},
							[]any{alSym("+"), alSym("ns"), alSym("mcap")},
							alSym("re0"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("rb"), 0},
						[]any{alSym("!="), alSym("ns"), alSym("rb")},
						[]any{alSym("!="), []any{alSym("hl-get")}, alSym("ne")},
						[]any{alSym("<="), alSym("step"), 0},
						[]any{alSym("u<="), alSym("need"), alSym("ne")},
						[]any{alSym("u>"), alSym("need"), alSym("re")},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("nne"), alSym("i64"), []any{alSym("+"), alSym("ne"), alSym("step")}}},
					[]any{
						alSym("while"),
						[]any{alSym("u<"), alSym("nne"), alSym("need")},
						[]any{alSym("set!"), alSym("nne"), []any{alSym("+"), alSym("nne"), alSym("step")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("nne"), alSym("re")},
						[]any{alSym("set!"), alSym("nne"), alSym("re")},
					},
					[]any{alSym("tc-store"), alSym("nursery-end"), alSym("nne")},
					[]any{alSym("hl-set"), alSym("nne")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tcb"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u>="), []any{alSym("-"), alSym("nne"), alSym("ne")}, 4194304},
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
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
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("non-main")}, 0},
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcb"), 122888}},
										0,
									},
									0,
								},
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcb"), 123000}},
										0,
									},
									0,
								},
								[]any{
									alSym("=="),
									[]any{alSym("call"), "rt_w1s_env_flag1", []any{alSym("data"), "rt_d_w1s_env_noprefault"}, 18},
									0,
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("hwm"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcb"), 73760}},
											0,
										},
									},
									[]any{alSym("pf_lo0"), alSym("i64"), []any{alSym("+"), alSym("need"), 262144}},
									[]any{
										alSym("pf_lo"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("u>"), alSym("hwm"), alSym("pf_lo0")},
											alSym("hwm"),
											alSym("pf_lo0"),
										},
									},
									[]any{
										alSym("pf_hi"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("u<"), []any{alSym("+"), alSym("pf_lo"), 67108864}, alSym("nne")},
											[]any{alSym("+"), alSym("pf_lo"), 67108864},
											alSym("nne"),
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("u>"), alSym("pf_lo0"), alSym("need")},
										[]any{alSym("u<"), alSym("pf_lo"), alSym("pf_hi")},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcb"), 73760}},
											0,
											alSym("pf_hi"),
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("_pid"),
													alSym("i64"),
													[]any{alSym("call"), "rt_w1s_helper_spawn", 1, alSym("pf_lo"), alSym("pf_hi")},
												},
											},
											[]any{alSym("ret"), 1},
										},
									},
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
			"rt_w1s_nursery_soft_end",
			[]any{[]any{alSym("ns"), alSym("i64")}, []any{alSym("ne"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("mcap"), alSym("i64"), []any{alSym("call"), "rt_w1s_max_heap_cap"}},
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
					[]any{alSym("nsz"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-size")}},
					[]any{
						alSym("eff"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("mcap"), 0},
								[]any{alSym("u<"), alSym("mcap"), alSym("nsz")},
							},
							alSym("mcap"),
							alSym("nsz"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("ret"), alSym("ne")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("rb"), 0},
						[]any{alSym("!="), alSym("ns"), alSym("rb")},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("mcap"), 0},
								[]any{alSym("u>"), []any{alSym("-"), alSym("ne"), alSym("ns")}, alSym("mcap")},
							},
							[]any{alSym("+"), alSym("ns"), alSym("mcap")},
							alSym("ne"),
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("se"), alSym("i64"), []any{alSym("+"), alSym("ns"), alSym("eff")}}},
					[]any{
						alSym("ret"),
						[]any{alSym("if"), []any{alSym("u<"), alSym("se"), alSym("ne")}, alSym("se"), alSym("ne")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_nursery_shrink",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
					[]any{
						alSym("se"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1s_nursery_soft_end", alSym("ns"), alSym("ne")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("u<"), alSym("se"), alSym("ne")},
						[]any{alSym("u<="), []any{alSym("hp-get")}, alSym("se")},
						[]any{alSym("=="), []any{alSym("hl-get")}, alSym("ne")},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("tc-store"), alSym("nursery-end"), alSym("se")},
						[]any{alSym("hl-set"), alSym("se")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_nursery_unmap",
			[]any{[]any{alSym("ns"), alSym("i64")}, []any{alSym("ne"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("rbp_a"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_nur_rsv_base"}},
					},
					[]any{
						alSym("rep_a"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_nur_rsv_end"}},
					},
					[]any{alSym("rb"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("rbp_a"), 0}},
					[]any{alSym("re"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("rep_a"), 0}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("rb"), 0},
						[]any{alSym("=="), alSym("ns"), alSym("rb")},
						[]any{alSym("u>"), alSym("re"), alSym("rb")},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("store-rel"), alSym("i64"), alSym("rbp_a"), 0, 0},
						[]any{alSym("store-rel"), alSym("i64"), alSym("rep_a"), 0, 0},
						[]any{
							alSym("sys-void"),
							alSym("munmap"),
							alSym("rb"),
							[]any{alSym("-"), alSym("re"), alSym("rb")},
						},
					},
					[]any{
						alSym("sys-void"),
						alSym("munmap"),
						alSym("ns"),
						[]any{alSym("-"), alSym("ne"), alSym("ns")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_arena_do_reset",
			[]any{[]any{alSym("tc"), alSym("i64")}, []any{alSym("saved_hp"), alSym("i64")}},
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
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
						0,
					},
					0,
				},
				[]any{
					alSym("call-void"),
					"rt_w1s_fut_weak_sweep",
					alSym("tc"),
					alSym("saved_hp"),
					[]any{alSym("hp-get")},
					0,
					0,
					0,
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("mode"),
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
					[]any{alSym("!="), alSym("mode"), 2},
					[]any{
						alSym("progn"),
						[]any{alSym("hp-set"), alSym("saved_hp")},
						[]any{alSym("call-void"), "rt_w1s_nursery_shrink"},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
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
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("cur_hp"), alSym("sbhp")},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("recl"), alSym("i64"), []any{alSym("-"), alSym("cur_hp"), alSym("sbhp")}},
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
								[]any{alSym("u>"), alSym("recl"), alSym("mlft")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
										0,
										0,
									},
									[]any{alSym("call-void"), "rt_w1s_fatal_sb_mem"},
									[]any{alSym("ret")},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
								0,
								[]any{alSym("-"), alSym("mlft"), alSym("recl")},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
						0,
						alSym("saved_hp"),
					},
					[]any{alSym("hp-set"), alSym("saved_hp")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sb_hl"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 368}},
									0,
								},
							},
							[]any{
								alSym("mlft2"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
									0,
								},
							},
							[]any{
								alSym("avail"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("sb_hl"), alSym("saved_hp")},
									[]any{alSym("-"), alSym("sb_hl"), alSym("saved_hp")},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("mlft2"), alSym("avail")},
							[]any{alSym("hl-set"), []any{alSym("+"), alSym("saved_hp"), alSym("mlft2")}},
							[]any{alSym("hl-set"), alSym("sb_hl")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_old_try_init",
			[]any{[]any{alSym("isz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("mcap"), alSym("i64"), []any{alSym("call"), "rt_w1s_max_heap_cap"}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("mcap"), 0},
						[]any{alSym("u>"), alSym("isz"), alSym("mcap")},
					},
					[]any{alSym("ret"), 0},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("m"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("mmap"), 0, alSym("isz"), 3, 34, -1, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("call-void"), "rt_w1s_thp_hint", alSym("m"), alSym("isz"), 2097152},
				[]any{alSym("tc-store"), alSym("old-start"), alSym("m")},
				[]any{alSym("tc-store"), alSym("old-bump"), alSym("m")},
				[]any{alSym("tc-store"), alSym("old-end"), []any{alSym("+"), alSym("m"), alSym("isz")}},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 184}},
					0,
					0,
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("semi-size")}, 0},
					[]any{alSym("tc-store"), alSym("semi-size"), alSym("isz")},
				},
				[]any{alSym("ret"), 1},
			},
		},
	}
}

// Part 4 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 2 routines.
// local
func xaAirRtW1sGcArenaRoutinesPart04() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_old_alloc",
			[]any{[]any{alSym("nbytes"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("nbytes"), 536870912},
				[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
			},
			[]any{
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
					[]any{alSym("mcap"), alSym("i64"), []any{alSym("call"), "rt_w1s_max_heap_cap"}},
					[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("mcap"), 0},
						[]any{alSym("u>"), alSym("sz"), alSym("mcap")},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("os"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("alt_s"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-start")}},
							[]any{alSym("alt_e"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-end")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("alt_s"), 1}, 0},
							[]any{alSym("call-void"), "rt_w1s_ring_leave", 0, 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("alt_s"), 0},
									[]any{alSym("u>"), alSym("alt_e"), alSym("alt_s")},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("sys-void"),
										alSym("munmap"),
										alSym("alt_s"),
										[]any{alSym("-"), alSym("alt_e"), alSym("alt_s")},
									},
									[]any{alSym("tc-store"), alSym("old-alt-start"), 0},
									[]any{alSym("tc-store"), alSym("old-alt-end"), 0},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("isz"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1s_old_init_sz",
										alSym("sz"),
										[]any{alSym("tc-load"), alSym("nursery-size")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("call"), "rt_w1s_old_try_init", alSym("isz")}, 0},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), 0}},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ob"), alSym("i64"), []any{alSym("tc-load"), alSym("old-bump")}},
						[]any{alSym("oe"), alSym("i64"), []any{alSym("tc-load"), alSym("old-end")}},
						[]any{
							alSym("soft_oe"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_w1s_old_soft_oe",
								[]any{alSym("tc-load"), alSym("base")},
								[]any{alSym("tc-load"), alSym("old-start")},
								alSym("oe"),
								alSym("ob"),
								alSym("sz"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), []any{alSym("+"), alSym("ob"), alSym("sz")}, alSym("soft_oe")},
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
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>"), alSym("cur_hp"), alSym("sbhp")},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("used"), alSym("i64"), []any{alSym("-"), alSym("cur_hp"), alSym("sbhp")}},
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
												[]any{alSym("u>"), alSym("used"), alSym("mlft")},
												[]any{
													alSym("progn"),
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
														0,
														0,
													},
													[]any{alSym("call-void"), "rt_w1s_fatal_sb_mem"},
													[]any{alSym("ret"), 0},
												},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
												0,
												[]any{alSym("-"), alSym("mlft"), alSym("used")},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
												0,
												alSym("cur_hp"),
											},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("orig_hl"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 368}},
													0,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("orig_hl"), 0},
											[]any{alSym("hl-set"), alSym("orig_hl")},
										},
									},
								},
							},
							[]any{alSym("tc-store"), alSym("is-major"), alSym("sz")},
							[]any{alSym("call-void"), "rt_gc_entry"},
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
									alSym("let*"),
									[]any{
										[]any{alSym("nhp"), alSym("i64"), []any{alSym("hp-get")}},
										[]any{alSym("nhl"), alSym("i64"), []any{alSym("hl-get")}},
										[]any{
											alSym("mlft2"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
												0,
											},
										},
										[]any{
											alSym("avail2"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym("u>="), alSym("nhl"), alSym("nhp")},
												[]any{alSym("-"), alSym("nhl"), alSym("nhp")},
												0,
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 368}},
										0,
										alSym("nhl"),
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
										0,
										alSym("nhp"),
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 416}},
										0,
										alSym("nhp"),
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("mlft2"), alSym("avail2")},
										[]any{alSym("hl-set"), []any{alSym("+"), alSym("nhp"), alSym("mlft2")}},
									},
								},
							},
							[]any{alSym("set!"), alSym("ob"), []any{alSym("tc-load"), alSym("old-bump")}},
							[]any{alSym("set!"), alSym("oe"), []any{alSym("tc-load"), alSym("old-end")}},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), []any{alSym("+"), alSym("ob"), alSym("sz")}, alSym("oe")},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), 0}},
							},
						},
					},
					[]any{alSym("tc-store"), alSym("old-bump"), []any{alSym("+"), alSym("ob"), alSym("sz")}},
					[]any{
						alSym("tc-store"),
						alSym("gc-bytes-alloc"),
						[]any{alSym("+"), []any{alSym("tc-load"), alSym("gc-bytes-alloc")}, alSym("sz")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), []any{alSym("tc-load"), alSym("old-alt-start")}, 1}, 0},
						[]any{
							alSym("memset"),
							[]any{alSym("i64->ptr"), alSym("ob")},
							[]any{alSym("trunc"), alSym("i8"), 0},
							alSym("sz"),
						},
					},
					[]any{alSym("ret"), alSym("ob")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_arena_evac_copy",
			[]any{
				[]any{alSym("v"), alSym("i64")},
				[]any{alSym("a_s"), alSym("i64")},
				[]any{alSym("a_e"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("v"), 7}}},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), []any{alSym("-"), alSym("tg"), 1}, 6},
					[]any{alSym("ret"), alSym("v")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("v"), alSym("tg")}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("u>="),
							[]any{alSym("-"), alSym("obj"), alSym("a_s")},
							[]any{alSym("-"), alSym("a_e"), alSym("a_s")},
						},
						[]any{alSym("ret"), alSym("v")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("obj")}},
							[]any{alSym("hdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 1}, 0},
							[]any{alSym("ret"), []any{alSym("or"), []any{alSym("-"), alSym("hdr"), 1}, alSym("tg")}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
								[]any{alSym("dst"), alSym("i64"), []any{alSym("tc-load"), alSym("old-bump")}},
								[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dst")}},
							},
							[]any{alSym("tc-store"), alSym("old-bump"), []any{alSym("+"), alSym("dst"), alSym("totb")}},
							[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("hdr")},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("totb"), 24},
								[]any{
									alSym("vstore"),
									[]any{alSym("vec"), alSym("i8"), 16},
									alSym("dp"),
									8,
									[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 8},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("totb"), 56},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("end"), alSym("i64"), []any{alSym("-"), alSym("totb"), 32}},
											[]any{alSym("off"), alSym("i64"), 8},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("off"), alSym("end")},
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("dp"),
												alSym("off"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), alSym("off")},
											},
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("dp"),
												[]any{alSym("+"), alSym("off"), 16},
												[]any{
													alSym("vload"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("op"),
													[]any{alSym("+"), alSym("off"), 16},
												},
											},
											[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), 32}},
										},
										[]any{
											alSym("vstore"),
											[]any{alSym("vec"), alSym("i8"), 16},
											alSym("dp"),
											alSym("end"),
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), alSym("end")},
										},
										[]any{
											alSym("vstore"),
											[]any{alSym("vec"), alSym("i8"), 16},
											alSym("dp"),
											[]any{alSym("+"), alSym("end"), 16},
											[]any{
												alSym("vload"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("op"),
												[]any{alSym("+"), alSym("end"), 16},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("totb"), 32},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("dp"),
												8,
												[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
											},
											[]any{
												alSym("vstore"),
												[]any{alSym("vec"), alSym("i8"), 16},
												alSym("dp"),
												16,
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 16},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("totb"), 40},
											[]any{
												alSym("progn"),
												[]any{
													alSym("vstore"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("dp"),
													8,
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 8},
												},
												[]any{
													alSym("vstore"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("dp"),
													24,
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 24},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("totb"), 48},
												[]any{
													alSym("progn"),
													[]any{
														alSym("vstore"),
														[]any{alSym("vec"), alSym("i8"), 16},
														alSym("dp"),
														8,
														[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 8},
													},
													[]any{
														alSym("vstore"),
														[]any{alSym("vec"), alSym("i8"), 16},
														alSym("dp"),
														24,
														[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 24},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("dp"),
														40,
														[]any{alSym("load"), alSym("i64"), alSym("op"), 40},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("totb"), 16},
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("dp"),
														8,
														[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
													},
												},
											},
										},
									},
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("op"), 0, []any{alSym("or"), alSym("dst"), 1}},
							[]any{alSym("ret"), []any{alSym("or"), alSym("dst"), alSym("tg")}},
						},
					},
				},
			},
		},
	}
}

// Part 5 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 2 routines.
// local
func xaAirRtW1sGcArenaRoutinesPart05() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_arena_evac_val",
			[]any{
				[]any{alSym("v_i"), alSym("i64")},
				[]any{alSym("a_s"), alSym("i64")},
				[]any{alSym("a_e"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{alSym("ob0"), alSym("i64"), []any{alSym("tc-load"), alSym("old-bump")}},
					[]any{
						alSym("root_i"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1s_arena_evac_copy", alSym("v_i"), alSym("a_s"), alSym("a_e")},
					},
					[]any{alSym("asz"), alSym("i64"), []any{alSym("-"), alSym("a_e"), alSym("a_s")}},
					[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
					[]any{
						alSym("nsz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("ns"), 0},
								[]any{alSym("u>"), alSym("ne"), alSym("ns")},
							},
							[]any{alSym("-"), alSym("ne"), alSym("ns")},
							0,
						},
					},
					[]any{alSym("scan"), alSym("i64"), alSym("ob0")},
					[]any{alSym("to_p"), alSym("i64"), []any{alSym("tc-load"), alSym("old-bump")}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("scan"), alSym("to_p")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("hdr"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 0},
							},
							[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
							[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
							[]any{alSym("sb"), alSym("i64"), 0},
							[]any{alSym("se"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 8},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("scan"), 8}},
								[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("scan"), 24}},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("and"), []any{alSym("shr"), 577282360, []any{alSym("shr"), alSym("sub"), 3}}, 1},
										0,
									},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("scan"), []any{alSym("+"), alSym("scan"), alSym("totb")}},
										[]any{alSym("continue")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sub"), 232},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("scan"), 16}},
										[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("scan"), alSym("totb")}},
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
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 8},
												},
											},
											[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("scan"), 16}},
											[]any{
												alSym("set!"),
												alSym("se"),
												[]any{alSym("+"), []any{alSym("+"), alSym("scan"), 16}, []any{alSym("shl"), alSym("n"), 3}},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("sub"), 168},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("scan"), 16}},
												[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("scan"), 24}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("sub"), 32},
												[]any{
													alSym("progn"),
													[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("scan"), 32}},
													[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("scan"), alSym("totb")}},
												},
												[]any{
													alSym("progn"),
													[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("scan"), 8}},
													[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("scan"), 16}},
												},
											},
										},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("scan"), []any{alSym("+"), alSym("scan"), alSym("totb")}},
						[]any{
							alSym("while"),
							[]any{alSym("u<"), alSym("sb"), alSym("se")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("ov"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 0},
									},
									[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("ov"), 7}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u<"), []any{alSym("-"), alSym("tg"), 1}, 6},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("ov"), alSym("tg")}}},
										[]any{
											alSym("if"),
											[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("a_s")}, alSym("asz")},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("obj")}},
													[]any{alSym("chdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), []any{alSym("and"), alSym("chdr"), 1}, 0},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("sb")},
														0,
														[]any{alSym("or"), []any{alSym("-"), alSym("chdr"), 1}, alSym("tg")},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("to_p")}},
															[]any{alSym("ctot"), alSym("i64"), []any{alSym("shr"), alSym("chdr"), 8}},
														},
														[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("chdr")},
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("ctot"), 24},
															[]any{
																alSym("vstore"),
																[]any{alSym("vec"), alSym("i8"), 16},
																alSym("dp"),
																8,
																[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 8},
															},
															[]any{
																alSym("if"),
																[]any{alSym("u>="), alSym("ctot"), 56},
																[]any{
																	alSym("let"),
																	[]any{
																		[]any{alSym("end"), alSym("i64"), []any{alSym("-"), alSym("ctot"), 32}},
																		[]any{alSym("off"), alSym("i64"), 8},
																	},
																	[]any{
																		alSym("while"),
																		[]any{alSym("<"), alSym("off"), alSym("end")},
																		[]any{
																			alSym("vstore"),
																			[]any{alSym("vec"), alSym("i8"), 16},
																			alSym("dp"),
																			alSym("off"),
																			[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), alSym("off")},
																		},
																		[]any{
																			alSym("vstore"),
																			[]any{alSym("vec"), alSym("i8"), 16},
																			alSym("dp"),
																			[]any{alSym("+"), alSym("off"), 16},
																			[]any{
																				alSym("vload"),
																				[]any{alSym("vec"), alSym("i8"), 16},
																				alSym("op"),
																				[]any{alSym("+"), alSym("off"), 16},
																			},
																		},
																		[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), 32}},
																	},
																	[]any{
																		alSym("vstore"),
																		[]any{alSym("vec"), alSym("i8"), 16},
																		alSym("dp"),
																		alSym("end"),
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), alSym("end")},
																	},
																	[]any{
																		alSym("vstore"),
																		[]any{alSym("vec"), alSym("i8"), 16},
																		alSym("dp"),
																		[]any{alSym("+"), alSym("end"), 16},
																		[]any{
																			alSym("vload"),
																			[]any{alSym("vec"), alSym("i8"), 16},
																			alSym("op"),
																			[]any{alSym("+"), alSym("end"), 16},
																		},
																	},
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("=="), alSym("ctot"), 32},
																	[]any{
																		alSym("progn"),
																		[]any{
																			alSym("store"),
																			alSym("i64"),
																			alSym("dp"),
																			8,
																			[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
																		},
																		[]any{
																			alSym("vstore"),
																			[]any{alSym("vec"), alSym("i8"), 16},
																			alSym("dp"),
																			16,
																			[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 16},
																		},
																	},
																	[]any{
																		alSym("if"),
																		[]any{alSym("=="), alSym("ctot"), 40},
																		[]any{
																			alSym("progn"),
																			[]any{
																				alSym("vstore"),
																				[]any{alSym("vec"), alSym("i8"), 16},
																				alSym("dp"),
																				8,
																				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 8},
																			},
																			[]any{
																				alSym("vstore"),
																				[]any{alSym("vec"), alSym("i8"), 16},
																				alSym("dp"),
																				24,
																				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 24},
																			},
																		},
																		[]any{
																			alSym("if"),
																			[]any{alSym("=="), alSym("ctot"), 48},
																			[]any{
																				alSym("progn"),
																				[]any{
																					alSym("vstore"),
																					[]any{alSym("vec"), alSym("i8"), 16},
																					alSym("dp"),
																					8,
																					[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 8},
																				},
																				[]any{
																					alSym("vstore"),
																					[]any{alSym("vec"), alSym("i8"), 16},
																					alSym("dp"),
																					24,
																					[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 24},
																				},
																				[]any{
																					alSym("store"),
																					alSym("i64"),
																					alSym("dp"),
																					40,
																					[]any{alSym("load"), alSym("i64"), alSym("op"), 40},
																				},
																			},
																			[]any{
																				alSym("if"),
																				[]any{alSym("=="), alSym("ctot"), 16},
																				[]any{
																					alSym("store"),
																					alSym("i64"),
																					alSym("dp"),
																					8,
																					[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
																				},
																			},
																		},
																	},
																},
															},
														},
														[]any{alSym("store"), alSym("i64"), alSym("op"), 0, []any{alSym("or"), alSym("to_p"), 1}},
														[]any{
															alSym("store"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), alSym("sb")},
															0,
															[]any{alSym("or"), alSym("to_p"), alSym("tg")},
														},
														[]any{alSym("set!"), alSym("to_p"), []any{alSym("+"), alSym("to_p"), alSym("ctot")}},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("ns")}, alSym("nsz")},
												[]any{
													alSym("progn"),
													[]any{
														alSym("if"),
														[]any{
															alSym("or"),
															[]any{alSym("=="), []any{alSym("tc-load"), alSym("remset-buf")}, 0},
															[]any{
																alSym(">="),
																[]any{alSym("tc-load"), alSym("remset-count")},
																[]any{alSym("tc-load"), alSym("remset-cap")},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym("=="), []any{alSym("call"), "rt_w1s_rem_try_grow"}, 0},
															[]any{
																alSym("progn"),
																[]any{
																	alSym("call-void"),
																	"rt_w1s_arena_evac_abort",
																	alSym("v_i"),
																	alSym("ob0"),
																	alSym("to_p"),
																	alSym("a_s"),
																	alSym("asz"),
																},
																[]any{alSym("ret"), alSym("root_i")},
															},
														},
													},
													[]any{alSym("call-void"), "rt_rem_slot", alSym("sb"), alSym("ov")},
												},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("sb"), 8}},
						},
					},
				},
				[]any{alSym("tc-store"), alSym("old-bump"), alSym("to_p")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("evac_bytes"), alSym("i64"), []any{alSym("-"), alSym("to_p"), alSym("ob0")}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("let*"),
							[]any{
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
									alSym("charge"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("u>"), alSym("evac_bytes"), alSym("used")},
										alSym("evac_bytes"),
										alSym("used"),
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
								[]any{alSym("u>"), alSym("charge"), alSym("mlft")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
										0,
										0,
									},
									[]any{alSym("call-void"), "rt_w1s_fatal_sb_mem"},
									[]any{alSym("ret"), alSym("root_i")},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
								0,
								[]any{alSym("-"), alSym("mlft"), alSym("charge")},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
								0,
								alSym("cur_hp"),
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_w1s_arena_do_reset", alSym("tc"), alSym("a_s")},
				[]any{alSym("ret"), alSym("root_i")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_evac_slots",
			[]any{[]any{alSym("p"), alSym("i64")}, []any{alSym("hdr"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 8},
					[]any{alSym("ret"), []any{alSym("+"), alSym("p"), 8}, []any{alSym("+"), alSym("p"), 24}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 232}, []any{alSym("=="), alSym("sub"), 32}},
					[]any{
						alSym("ret"),
						[]any{alSym("+"), alSym("p"), []any{alSym("if"), []any{alSym("=="), alSym("sub"), 32}, 32, 16}},
						[]any{alSym("+"), alSym("p"), []any{alSym("shr"), alSym("hdr"), 8}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 104},
					[]any{
						alSym("ret"),
						[]any{alSym("+"), alSym("p"), 16},
						[]any{
							alSym("+"),
							[]any{alSym("+"), alSym("p"), 16},
							[]any{
								alSym("shl"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8},
								3,
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 168},
					[]any{alSym("ret"), []any{alSym("+"), alSym("p"), 16}, []any{alSym("+"), alSym("p"), 24}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("sub"), 24},
						[]any{alSym("=="), alSym("sub"), 40},
						[]any{alSym("=="), alSym("sub"), 64},
						[]any{alSym("=="), alSym("sub"), 120},
						[]any{alSym("=="), alSym("sub"), 152},
						[]any{alSym("=="), alSym("sub"), 176},
						[]any{alSym("=="), alSym("sub"), 200},
					},
					[]any{alSym("ret"), []any{alSym("+"), alSym("p"), 8}, []any{alSym("+"), alSym("p"), 16}},
				},
				[]any{alSym("ret"), alSym("p"), alSym("p")},
			},
		},
	}
}

// Part 6 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 5 routines.
// local
func xaAirRtW1sGcArenaRoutinesPart06() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_evac_unfwd",
			[]any{
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("a_s"), alSym("i64")},
				[]any{alSym("asz"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}}},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), []any{alSym("-"), alSym("tg"), 1}, 6},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), alSym("tg")}}},
					[]any{
						alSym("if"),
						[]any{alSym("u>="), []any{alSym("-"), alSym("obj"), alSym("a_s")}, alSym("asz")},
						[]any{alSym("ret")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("h"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("h"), 1}, 0},
							[]any{alSym("ret")},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("obj")},
							0,
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("h"), 1}},
								0,
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("h"), 1}},
							0,
							alSym("obj"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_arena_evac_abort",
			[]any{
				[]any{alSym("v_i"), alSym("i64")},
				[]any{alSym("ob0"), alSym("i64")},
				[]any{alSym("to_p"), alSym("i64")},
				[]any{alSym("a_s"), alSym("i64")},
				[]any{alSym("asz"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_w1s_evac_unfwd", alSym("v_i"), alSym("a_s"), alSym("asz")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("scan"), alSym("i64"), alSym("ob0")}},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("scan"), alSym("to_p")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("o"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), []any{alSym("-"), alSym("o"), alSym("a_s")}, alSym("asz")},
							[]any{alSym("break")},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("hdr"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("o")}, 0},
								},
							},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("se"), alSym("i64")}},
								[]any{alSym("call"), "rt_w1s_evac_slots", alSym("o"), alSym("hdr")},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("sp"), alSym("i64"), alSym("sb")}},
									[]any{
										alSym("while"),
										[]any{alSym("u<"), alSym("sp"), alSym("se")},
										[]any{
											alSym("call-void"),
											"rt_w1s_evac_unfwd",
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
											alSym("a_s"),
											alSym("asz"),
										},
										[]any{alSym("set!"), alSym("sp"), []any{alSym("+"), alSym("sp"), 8}},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("scan"),
								[]any{alSym("+"), alSym("scan"), []any{alSym("shr"), alSym("hdr"), 8}},
							},
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cnt"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-count")}},
					[]any{alSym("rbuf"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-buf")}},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("cnt"), 0},
						[]any{
							alSym("u<"),
							[]any{
								alSym("-"),
								[]any{
									alSym("loadx"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("rbuf")},
									[]any{alSym("-"), alSym("cnt"), 1},
									8,
									0,
								},
								alSym("ob0"),
							},
							[]any{alSym("-"), alSym("to_p"), alSym("ob0")},
						},
					},
					[]any{alSym("set!"), alSym("cnt"), []any{alSym("-"), alSym("cnt"), 1}},
				},
				[]any{alSym("tc-store"), alSym("remset-count"), alSym("cnt")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("to_p"), alSym("ob0")},
				[]any{
					alSym("memset"),
					[]any{alSym("i64->ptr"), alSym("ob0")},
					[]any{alSym("trunc"), alSym("i8"), 0},
					[]any{alSym("-"), alSym("to_p"), alSym("ob0")},
				},
			},
			[]any{alSym("tc-store"), alSym("old-bump"), alSym("ob0")},
			[]any{alSym("tailcall"), "rt_gc_oom"},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_remset_ptr_obj_p",
			[]any{[]any{alSym("from"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("rcnt"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-count")}},
					[]any{alSym("rbuf"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-buf")}},
					[]any{alSym("ri"), alSym("i64"), alSym("from")},
					[]any{alSym("wi"), alSym("i64"), alSym("from")},
					[]any{alSym("found"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("rbuf"), 0},
						[]any{alSym(">="), alSym("from"), alSym("rcnt")},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("ri"), alSym("rcnt")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("e"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rbuf")}, alSym("ri"), 8, 0},
							},
							[]any{alSym("keep"), alSym("i64"), 1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("e"), 1}, 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("hdr"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("e"), 1}},
											0,
										},
									},
									[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("hdr"), 1}, 0},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("sub"), 8},
											[]any{alSym("=="), alSym("sub"), 24},
											[]any{alSym("=="), alSym("sub"), 32},
											[]any{alSym("=="), alSym("sub"), 40},
											[]any{alSym("=="), alSym("sub"), 64},
											[]any{alSym("=="), alSym("sub"), 104},
											[]any{alSym("=="), alSym("sub"), 120},
											[]any{alSym("=="), alSym("sub"), 152},
											[]any{alSym("=="), alSym("sub"), 168},
											[]any{alSym("=="), alSym("sub"), 176},
											[]any{alSym("=="), alSym("sub"), 200},
											[]any{alSym("=="), alSym("sub"), 232},
										},
										[]any{alSym("set!"), alSym("found"), 1},
										[]any{alSym("set!"), alSym("keep"), 0},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("keep"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("storex"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("rbuf")},
									alSym("wi"),
									8,
									0,
									alSym("e"),
								},
								[]any{alSym("set!"), alSym("wi"), []any{alSym("+"), alSym("wi"), 1}},
							},
						},
					},
					[]any{alSym("set!"), alSym("ri"), []any{alSym("+"), alSym("ri"), 1}},
				},
				[]any{alSym("tc-store"), alSym("remset-count"), alSym("wi")},
				[]any{alSym("ret"), alSym("found")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_arena_exit_mv",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("depth"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("depth"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{alSym("new_depth"), alSym("i64"), []any{alSym("-"), alSym("depth"), 1}},
						[]any{alSym("arr"), alSym("i64"), []any{alSym("+"), alSym("tc"), 63424}},
						[]any{
							alSym("new_abase"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("new_depth"), 0},
								0,
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("+"),
											alSym("arr"),
											[]any{alSym("shl"), []any{alSym("-"), alSym("new_depth"), 1}, 5},
										},
									},
									0,
								},
							},
						},
					},
					[]any{alSym("tc-store"), alSym("arena-depth"), alSym("new_depth")},
					[]any{alSym("tc-store"), alSym("arena-base"), alSym("new_abase")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("new_depth"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("outer"),
									alSym("i64"),
									[]any{
										alSym("+"),
										alSym("arr"),
										[]any{alSym("shl"), []any{alSym("-"), alSym("new_depth"), 1}, 5},
									},
								},
							},
							[]any{
								alSym("tc-store"),
								alSym("arena-epoch"),
								[]any{
									alSym("loadx"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 72192}},
									alSym("new_depth"),
									8,
									0,
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("outer")},
								16,
								[]any{
									alSym("or"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("outer")}, 16},
									1,
								},
							},
							[]any{alSym("ret")},
						},
						[]any{alSym("tailcall"), "rt_w1s_nursery_shrink"},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_arena_reset_ret",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("saved_hp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_arena_do_reset", alSym("tc"), alSym("saved_hp")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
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
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122992}},
								0,
							},
							4611686018427387904,
						},
						0,
					},
				},
				[]any{alSym("tailcall"), "rt_w1s_arena_shrink_ret", alSym("v")},
			},
			[]any{alSym("ret"), alSym("v")},
		},
	}
}

// Part 7 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 4 routines.
// local
func xaAirRtW1sGcArenaRoutinesPart07() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_arena_exit_evac",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("saved_hp"), alSym("i64")},
				[]any{alSym("cur_hp"), alSym("i64")},
				[]any{alSym("new_depth"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{alSym("arr"), alSym("i64"), []any{alSym("+"), alSym("tc"), 63424}},
					[]any{alSym("max_need"), alSym("i64"), []any{alSym("-"), alSym("cur_hp"), alSym("saved_hp")}},
					[]any{alSym("mcap"), alSym("i64"), []any{alSym("call"), "rt_w1s_max_heap_cap"}},
					[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("os"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("alt_s"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-start")}},
							[]any{alSym("alt_e"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-end")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("alt_s"), 1}, 0},
							[]any{alSym("call-void"), "rt_w1s_ring_leave", 0, 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("alt_s"), 0},
									[]any{alSym("u>"), alSym("alt_e"), alSym("alt_s")},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("sys-void"),
										alSym("munmap"),
										alSym("alt_s"),
										[]any{alSym("-"), alSym("alt_e"), alSym("alt_s")},
									},
									[]any{alSym("tc-store"), alSym("old-alt-start"), 0},
									[]any{alSym("tc-store"), alSym("old-alt-end"), 0},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("init_need"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym(">"), alSym("mcap"), 0},
											[]any{alSym("u>"), alSym("max_need"), alSym("mcap")},
										},
										alSym("mcap"),
										alSym("max_need"),
									},
								},
								[]any{
									alSym("isz"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1s_old_init_sz",
										alSym("init_need"),
										[]any{alSym("tc-load"), alSym("nursery-size")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("call"), "rt_w1s_old_try_init", alSym("isz")}, 0},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), alSym("v")}},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("os2"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
						[]any{alSym("oe2"), alSym("i64"), []any{alSym("tc-load"), alSym("old-end")}},
						[]any{
							alSym("lim_oe"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">"), alSym("mcap"), 0},
									[]any{alSym("u>"), []any{alSym("-"), alSym("oe2"), alSym("os2")}, alSym("mcap")},
								},
								[]any{alSym("+"), alSym("os2"), alSym("mcap")},
								alSym("oe2"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("u>"),
							[]any{alSym("+"), []any{alSym("tc-load"), alSym("old-bump")}, alSym("max_need")},
							alSym("lim_oe"),
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("kept"), alSym("val"), alSym("v")}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{
									alSym("let"),
									[]any{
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
									},
									[]any{
										alSym("if"),
										[]any{alSym("u>"), alSym("cur_hp"), alSym("sbhp")},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("recl"), alSym("i64"), []any{alSym("-"), alSym("cur_hp"), alSym("sbhp")}},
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
												[]any{alSym("u>"), alSym("recl"), alSym("mlft")},
												[]any{
													alSym("progn"),
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
														0,
														0,
													},
													[]any{alSym("call-void"), "rt_w1s_fatal_sb_mem"},
													[]any{alSym("ret"), alSym("kept")},
												},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
												0,
												[]any{alSym("-"), alSym("mlft"), alSym("recl")},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
												0,
												alSym("cur_hp"),
											},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("orig_hl"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 368}},
													0,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("orig_hl"), 0},
											[]any{alSym("hl-set"), alSym("orig_hl")},
										},
									},
								},
							},
							[]any{alSym("tc-store"), alSym("is-major"), 1},
							[]any{alSym("call-void"), "rt_gc_entry"},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("nhp"), alSym("i64"), []any{alSym("hp-get")}},
										[]any{alSym("nhl"), alSym("i64"), []any{alSym("hl-get")}},
										[]any{
											alSym("mlft2"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
												0,
											},
										},
										[]any{
											alSym("avail2"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym("u>="), alSym("nhl"), alSym("nhp")},
												[]any{alSym("-"), alSym("nhl"), alSym("nhp")},
												0,
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 368}},
										0,
										alSym("nhl"),
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
										0,
										alSym("nhp"),
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 416}},
										0,
										alSym("nhp"),
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("mlft2"), alSym("avail2")},
										[]any{alSym("hl-set"), []any{alSym("+"), alSym("nhp"), alSym("mlft2")}},
									},
								},
							},
							[]any{alSym("ret"), alSym("kept")},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("evac_v"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1s_arena_evac_val",
									[]any{alSym("val->i64"), alSym("v")},
									alSym("saved_hp"),
									alSym("cur_hp"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("new_depth"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("outer"),
										alSym("i64"),
										[]any{
											alSym("+"),
											alSym("arr"),
											[]any{alSym("shl"), []any{alSym("-"), alSym("new_depth"), 1}, 5},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("outer")},
									16,
									[]any{
										alSym("or"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("outer")}, 16},
										1,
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
									[]any{
										alSym("!="),
										[]any{
											alSym("and"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122992}},
												0,
											},
											4611686018427387904,
										},
										0,
									},
								},
								[]any{alSym("tailcall"), "rt_w1s_arena_shrink_ret", []any{alSym("i64->val"), alSym("evac_v")}},
							},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), alSym("evac_v")}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_arena_exit_remchk",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("depth"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}},
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{alSym("new_depth"), alSym("i64"), []any{alSym("-"), alSym("depth"), 1}},
					[]any{alSym("arr"), alSym("i64"), []any{alSym("+"), alSym("tc"), 63424}},
					[]any{
						alSym("ent"),
						alSym("i64"),
						[]any{alSym("+"), alSym("arr"), []any{alSym("shl"), alSym("new_depth"), 5}},
					},
					[]any{
						alSym("saved_hp"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 0},
					},
					[]any{
						alSym("saved_ep"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 8},
					},
					[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("call"), "rt_w1s_remset_ptr_obj_p", []any{alSym("shr"), alSym("saved_ep"), 32}},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_arena_exit_mv"},
						[]any{alSym("ret"), alSym("v")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("new_abase"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("new_depth"), 0},
								0,
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("+"),
											alSym("arr"),
											[]any{alSym("shl"), []any{alSym("-"), alSym("new_depth"), 1}, 5},
										},
									},
									0,
								},
							},
						},
					},
					[]any{alSym("tc-store"), alSym("arena-depth"), alSym("new_depth")},
					[]any{alSym("tc-store"), alSym("arena-base"), alSym("new_abase")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("new_depth"), 0},
						[]any{
							alSym("tc-store"),
							alSym("arena-epoch"),
							[]any{
								alSym("loadx"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 72192}},
								alSym("new_depth"),
								8,
								0,
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("vw"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
						[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("vw"), 7}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u<"), []any{alSym("-"), alSym("tg"), 1}, 6},
							[]any{
								alSym("u<"),
								[]any{alSym("-"), []any{alSym("-"), alSym("vw"), alSym("tg")}, alSym("saved_hp")},
								[]any{alSym("-"), alSym("cur_hp"), alSym("saved_hp")},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1s_arena_exit_evac",
							alSym("v"),
							alSym("saved_hp"),
							alSym("cur_hp"),
							alSym("new_depth"),
						},
					},
				},
				[]any{alSym("call-void"), "rt_w1s_arena_do_reset", alSym("tc"), alSym("saved_hp")},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("new_depth"), 0},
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
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122992}},
									0,
								},
								4611686018427387904,
							},
							0,
						},
					},
					[]any{alSym("tailcall"), "rt_w1s_arena_shrink_ret", alSym("v")},
				},
				[]any{alSym("ret"), alSym("v")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_arena_exit_dirty",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("depth"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}},
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{alSym("new_depth"), alSym("i64"), []any{alSym("-"), alSym("depth"), 1}},
					[]any{
						alSym("ent"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("+"), alSym("tc"), 63424},
							[]any{alSym("shl"), alSym("new_depth"), 5},
						},
					},
				},
				[]any{alSym("tc-store"), alSym("arena-depth"), alSym("new_depth")},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("new_depth"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("outer"), alSym("i64"), []any{alSym("-"), alSym("ent"), 32}}},
						[]any{
							alSym("tc-store"),
							alSym("arena-base"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("outer")}, 0},
						},
						[]any{
							alSym("tc-store"),
							alSym("arena-epoch"),
							[]any{
								alSym("loadx"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 72192}},
								alSym("new_depth"),
								8,
								0,
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("outer")},
							16,
							[]any{
								alSym("or"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("outer")}, 16},
								1,
							},
						},
						[]any{alSym("ret"), alSym("v")},
					},
				},
				[]any{alSym("tc-store"), alSym("arena-base"), 0},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("u<"),
								[]any{
									alSym("+"),
									[]any{alSym("tc-load"), alSym("nursery-start")},
									[]any{alSym("tc-load"), alSym("nursery-size")},
								},
								[]any{alSym("tc-load"), alSym("nursery-end")},
							},
						},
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
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122992}},
										0,
									},
									4611686018427387904,
								},
								0,
							},
						},
					},
					[]any{alSym("tailcall"), "rt_w1s_arena_shrink_ret", alSym("v")},
				},
				[]any{alSym("ret"), alSym("v")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_arena_shrink_ret",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_nursery_shrink"},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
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
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122992}},
									0,
								},
								4611686018427387904,
							},
							0,
						},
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
						[]any{
							alSym("or"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 3},
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 123000}},
							0,
							-1,
						},
						[]any{alSym("call-void"), "rt_gc_entry"},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 123000}},
							0,
							0,
						},
					},
				},
			},
			[]any{alSym("ret"), alSym("v")},
		},
	}
}

// Part 8 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 4 routines.
// local
func xaAirRtW1sGcArenaRoutinesPart08() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_arena_exit",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("depth"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("depth"), 1},
					[]any{alSym("tailcall"), "rt_w1s_arena_exit_nest", alSym("v")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{alSym("ent"), alSym("i64"), []any{alSym("+"), alSym("tc"), 63424}},
						[]any{
							alSym("flags"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 16},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 1}, 0},
						[]any{alSym("tailcall"), "rt_w1s_arena_exit_dirty", alSym("v")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 8},
								4294967295,
							},
							[]any{
								alSym("and"),
								[]any{
									alSym("+"),
									[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
									[]any{alSym("tc-load"), alSym("gc-major-cnt")},
								},
								4294967295,
							},
						},
						[]any{alSym("tailcall"), "rt_w1s_arena_exit_dirty", alSym("v")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("saved_hp"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 0},
							},
							[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<="), alSym("cur_hp"), alSym("saved_hp")},
							[]any{alSym("tailcall"), "rt_w1s_arena_exit_dirty", alSym("v")},
						},
						[]any{alSym("tc-store"), alSym("mv-roots"), 0, []any{nil}},
						[]any{alSym("tc-store"), alSym("mv-roots"), 1, []any{nil}},
						[]any{alSym("tc-store"), alSym("mv-roots"), 2, []any{nil}},
						[]any{alSym("tc-store"), alSym("mv-roots"), 3, []any{nil}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 2}, 0},
							[]any{alSym("tailcall"), "rt_w1s_arena_exit_remchk", alSym("v")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("z"), alSym("i64"), []any{alSym("-"), alSym("depth"), 1}}},
							[]any{alSym("tc-store"), alSym("arena-depth"), alSym("z")},
							[]any{alSym("tc-store"), alSym("arena-base"), alSym("z")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("vw"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
								[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("vw"), 7}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("u<"), []any{alSym("-"), alSym("tg"), 1}, 6},
									[]any{
										alSym("u<"),
										[]any{alSym("-"), []any{alSym("-"), alSym("vw"), alSym("tg")}, alSym("saved_hp")},
										[]any{alSym("-"), alSym("cur_hp"), alSym("saved_hp")},
									},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1s_arena_exit_evac",
									alSym("v"),
									alSym("saved_hp"),
									alSym("cur_hp"),
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
										0,
									},
									0,
								},
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							},
							[]any{alSym("tailcall"), "rt_w1s_arena_reset_ret", alSym("v"), alSym("tc"), alSym("saved_hp")},
						},
						[]any{alSym("hp-set"), alSym("saved_hp")},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("u<"),
									[]any{
										alSym("+"),
										[]any{alSym("tc-load"), alSym("nursery-start")},
										[]any{alSym("tc-load"), alSym("nursery-size")},
									},
									[]any{alSym("tc-load"), alSym("nursery-end")},
								},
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
									[]any{
										alSym("!="),
										[]any{
											alSym("and"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122992}},
												0,
											},
											4611686018427387904,
										},
										0,
									},
								},
							},
							[]any{alSym("tailcall"), "rt_w1s_arena_shrink_ret", alSym("v")},
						},
						[]any{alSym("ret"), alSym("v")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_arena_exit_nest",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("depth"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("depth"), 0}, []any{alSym("ret"), alSym("v")}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{alSym("new_depth"), alSym("i64"), []any{alSym("-"), alSym("depth"), 1}},
						[]any{
							alSym("ent"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), alSym("tc"), 63424},
								[]any{alSym("shl"), alSym("new_depth"), 5},
							},
						},
						[]any{
							alSym("flags"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 16},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 1}, 0},
						[]any{alSym("tailcall"), "rt_w1s_arena_exit_dirty", alSym("v")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 8},
								4294967295,
							},
							[]any{
								alSym("and"),
								[]any{
									alSym("+"),
									[]any{alSym("tc-load"), alSym("gc-minor-cnt")},
									[]any{alSym("tc-load"), alSym("gc-major-cnt")},
								},
								4294967295,
							},
						},
						[]any{alSym("tailcall"), "rt_w1s_arena_exit_dirty", alSym("v")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("saved_hp"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 0},
							},
							[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<="), alSym("cur_hp"), alSym("saved_hp")},
							[]any{alSym("tailcall"), "rt_w1s_arena_exit_dirty", alSym("v")},
						},
						[]any{alSym("tc-store"), alSym("mv-roots"), 0, []any{nil}},
						[]any{alSym("tc-store"), alSym("mv-roots"), 1, []any{nil}},
						[]any{alSym("tc-store"), alSym("mv-roots"), 2, []any{nil}},
						[]any{alSym("tc-store"), alSym("mv-roots"), 3, []any{nil}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 2}, 0},
							[]any{alSym("tailcall"), "rt_w1s_arena_exit_remchk", alSym("v")},
						},
						[]any{alSym("tc-store"), alSym("arena-depth"), alSym("new_depth")},
						[]any{
							alSym("tc-store"),
							alSym("arena-base"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ent"), 32}},
								0,
							},
						},
						[]any{
							alSym("tc-store"),
							alSym("arena-epoch"),
							[]any{
								alSym("loadx"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 72192}},
								alSym("new_depth"),
								8,
								0,
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("vw"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
								[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("vw"), 7}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("u<"), []any{alSym("-"), alSym("tg"), 1}, 6},
									[]any{
										alSym("u<"),
										[]any{alSym("-"), []any{alSym("-"), alSym("vw"), alSym("tg")}, alSym("saved_hp")},
										[]any{alSym("-"), alSym("cur_hp"), alSym("saved_hp")},
									},
								},
								[]any{
									alSym("tailcall"),
									"rt_w1s_arena_exit_evac",
									alSym("v"),
									alSym("saved_hp"),
									alSym("cur_hp"),
									alSym("new_depth"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
										0,
									},
									0,
								},
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							},
							[]any{alSym("tailcall"), "rt_w1s_arena_reset_ret", alSym("v"), alSym("tc"), alSym("saved_hp")},
						},
						[]any{alSym("hp-set"), alSym("saved_hp")},
						[]any{alSym("ret"), alSym("v")},
					},
				},
			},
		},
	}
}

// Per-TC hold table: [capacity, length], dense [mapping | mark] words, then 2*capacity buckets.
// Buckets are dense indices plus one, never addresses or owning references. Capacity is a power of two.
// local
func xaAirRtW1sSbinRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_sbin_bytes",
			[]any{[]any{alSym("cap"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("pgmask"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16383, 4095},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("and"),
						[]any{alSym("+"), []any{alSym("+"), 16, []any{alSym("*"), alSym("cap"), 24}}, alSym("pgmask")},
						[]any{alSym("xor"), alSym("pgmask"), -1},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_sbin_slot",
			[]any{[]any{alSym("tab"), alSym("i64")}, []any{alSym("m"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("cap"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 0},
					},
					[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), 16}}},
					[]any{
						alSym("buckets"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("+"), alSym("tab"), 16}, []any{alSym("shl"), alSym("cap"), 3}},
					},
					[]any{alSym("mask"), alSym("i64"), []any{alSym("-"), []any{alSym("shl"), alSym("cap"), 1}, 1}},
					[]any{
						alSym("i"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{
								alSym("shr"),
								[]any{alSym("*"), []any{alSym("shr"), alSym("m"), 12}, -7046029254386353131},
								32,
							},
							alSym("mask"),
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("slot"),
								alSym("i64"),
								[]any{alSym("+"), alSym("buckets"), []any{alSym("shl"), alSym("i"), 3}},
							},
							[]any{
								alSym("entry"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("entry"), 0},
								[]any{
									alSym("=="),
									[]any{
										alSym("and"),
										[]any{alSym("loadx"), alSym("i64"), alSym("ep"), []any{alSym("-"), alSym("entry"), 1}, 8, 0},
										-2,
									},
									alSym("m"),
								},
							},
							[]any{alSym("ret"), alSym("slot")},
						},
					},
					[]any{
						alSym("set!"),
						alSym("i"),
						[]any{alSym("and"), []any{alSym("+"), alSym("i"), 1}, alSym("mask")},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_sbin_reindex",
			[]any{[]any{alSym("tab"), alSym("i64")}, []any{alSym("len"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("cap"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 0},
					},
					[]any{alSym("ep"), alSym("i64"), []any{alSym("+"), alSym("tab"), 16}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("memset"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ep"), []any{alSym("shl"), alSym("cap"), 3}}},
					[]any{alSym("trunc"), alSym("i8"), 0},
					[]any{alSym("shl"), alSym("cap"), 4},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("len")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("m"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, alSym("i"), 8, 0},
									-2,
								},
							},
							[]any{
								alSym("slot"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1s_sbin_slot", alSym("tab"), alSym("m")},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("slot")},
							0,
							[]any{alSym("+"), alSym("i"), 1},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_sbin_mark_in",
			[]any{[]any{alSym("tab"), alSym("i64")}, []any{alSym("m"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("slot"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1s_sbin_slot", alSym("tab"), alSym("m")},
					},
					[]any{
						alSym("entry"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("entry"), 0},
					[]any{
						alSym("storex"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), 16}},
						[]any{alSym("-"), alSym("entry"), 1},
						8,
						0,
						[]any{alSym("or"), alSym("m"), 1},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_sbin_mark",
			[]any{[]any{alSym("m"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tab"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 69648}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("tab"), 0},
					[]any{alSym("call-void"), "rt_w1s_sbin_mark_in", alSym("tab"), alSym("m")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_sbin_sweep",
			[]any{[]any{alSym("tc"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tab"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tab"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("len"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8},
						},
						[]any{alSym("ep"), alSym("i64"), []any{alSym("+"), alSym("tab"), 16}},
						[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
						[]any{
							alSym("can_pool"),
							alSym("b1"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), []any{alSym("call"), "rt_w1s_max_heap_cap"}, 0},
								[]any{alSym("!="), alSym("sb"), 1},
								[]any{alSym("!="), alSym("sb"), 2},
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
										0,
									},
									0,
								},
								[]any{alSym("u>="), []any{alSym("tc-load"), alSym("nursery-size")}, 1048576},
							},
						},
						[]any{alSym("i"), alSym("i64"), 0},
						[]any{alSym("w"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("len")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("marked"),
									alSym("i64"),
									[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, alSym("i"), 8, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("marked"), 1}, 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("storex"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("ep")},
										alSym("w"),
										8,
										0,
										[]any{alSym("and"), alSym("marked"), -2},
									},
									[]any{alSym("set!"), alSym("w"), []any{alSym("+"), alSym("w"), 1}},
								},
								[]any{
									alSym("if"),
									alSym("can_pool"),
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("marked")}, 8, -1},
											1,
										},
										[]any{
											alSym("call-void"),
											"rt_w1s_slab_pool_put",
											alSym("marked"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("marked")}, 0},
										},
									},
									[]any{alSym("call-void"), "rt_w1s_los_drop", alSym("marked")},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("w"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("tbytes"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1s_sbin_bytes",
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 0},
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
								0,
								0,
							},
							[]any{
								alSym("impl"),
								[]any{
									alSym("apple"),
									[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("tab"), alSym("tbytes")},
								},
								[]any{
									alSym("portable"),
									[]any{alSym("sys-void"), alSym("munmap"), alSym("tab"), alSym("tbytes")},
								},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8, alSym("w")},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("w"), alSym("len")},
								[]any{alSym("call-void"), "rt_w1s_sbin_reindex", alSym("tab"), alSym("w")},
							},
						},
					},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69704}},
				0,
				0,
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69712}},
				0,
				0,
			},
		},
	}
}

// Bounded process-wide large-slab reuse pool (Part 1: TTAS lock, exact-size LIFO pop, and full drain).
// Layout of rt_slab_pool (536 B): [0]=lock, [8]=cnt (0..32), [16]=total_bytes (<= 33816576), [24+16*i]={addr, bytes}.
// local
func xaAirRtW1sSlabPoolPart1() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_slab_pool_lock",
			[]any{[]any{alSym("p"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("linux-kernel"),
					[]any{
						alSym("while"),
						[]any{alSym("!="), []any{alSym("xchg"), alSym("i64"), alSym("p"), 0, 1}, 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("s"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("!="), []any{alSym("load-acq"), alSym("i64"), alSym("p"), 0}, 0},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("s"), 64},
									[]any{
										alSym("progn"),
										[]any{alSym("spin-hint")},
										[]any{alSym("set!"), alSym("s"), []any{alSym("+"), alSym("s"), 1}},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("sys-void"), alSym("sched_yield")},
										[]any{alSym("set!"), alSym("s"), 0},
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
			"rt_w1s_slab_pool_get",
			[]any{[]any{alSym("bytes"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("linux-kernel"),
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u<"), alSym("bytes"), 262144},
							[]any{alSym("u>"), alSym("bytes"), 16793600},
						},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("p"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_slab_pool"}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("p"), 8}, 0},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("xchg"), alSym("i64"), alSym("p"), 0, 1}, 0},
							[]any{alSym("call-void"), "rt_w1s_slab_pool_lock", alSym("p")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("cnt"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 8}},
								[]any{alSym("i"), alSym("i64"), []any{alSym("-"), alSym("cnt"), 1}},
								[]any{alSym("found"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym(">="), alSym("i"), 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("off"), alSym("i64"), []any{alSym("+"), 24, []any{alSym("shl"), alSym("i"), 4}}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{alSym("load"), alSym("i64"), alSym("p"), []any{alSym("+"), alSym("off"), 8}},
											alSym("bytes"),
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("cnt"), 1}}},
											[]any{
												alSym("set!"),
												alSym("found"),
												[]any{alSym("load"), alSym("i64"), alSym("p"), alSym("off")},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("i"), alSym("last")},
												[]any{
													alSym("let"),
													[]any{[]any{alSym("loff"), alSym("i64"), []any{alSym("+"), 24, []any{alSym("shl"), alSym("last"), 4}}}},
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("p"),
														alSym("off"),
														[]any{alSym("load"), alSym("i64"), alSym("p"), alSym("loff")},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("p"),
														[]any{alSym("+"), alSym("off"), 8},
														[]any{alSym("load"), alSym("i64"), alSym("p"), []any{alSym("+"), alSym("loff"), 8}},
													},
												},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("loff2"),
														alSym("i64"),
														[]any{alSym("+"), 24, []any{alSym("shl"), alSym("last"), 4}},
													},
												},
												[]any{alSym("store"), alSym("i64"), alSym("p"), alSym("loff2"), 0},
												[]any{alSym("store"), alSym("i64"), alSym("p"), []any{alSym("+"), alSym("loff2"), 8}, 0},
											},
											[]any{alSym("store"), alSym("i64"), alSym("p"), 8, alSym("last")},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("p"),
												16,
												[]any{alSym("-"), []any{alSym("load"), alSym("i64"), alSym("p"), 16}, alSym("bytes")},
											},
											[]any{alSym("break")},
										},
									},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
							},
							[]any{alSym("store-rel"), alSym("i64"), alSym("p"), 0, 0},
							[]any{alSym("ret"), alSym("found")},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret"), 0}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_slab_pool_drain",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("linux-kernel"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("p"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_slab_pool"}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("p"), 8}, 0},
							[]any{alSym("ret")},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("ev"), alSym("ptr"), []any{alSym("alloca"), 512}},
								[]any{alSym("ev_n"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("xchg"), alSym("i64"), alSym("p"), 0, 1}, 0},
								[]any{alSym("call-void"), "rt_w1s_slab_pool_lock", alSym("p")},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("cnt"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 8}},
									[]any{alSym("i"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("cnt")},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("off"), alSym("i64"), []any{alSym("+"), 24, []any{alSym("shl"), alSym("i"), 4}}},
											[]any{alSym("eoff"), alSym("i64"), []any{alSym("shl"), alSym("i"), 4}},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("ev"),
											alSym("eoff"),
											[]any{alSym("load"), alSym("i64"), alSym("p"), alSym("off")},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("ev"),
											[]any{alSym("+"), alSym("eoff"), 8},
											[]any{alSym("load"), alSym("i64"), alSym("p"), []any{alSym("+"), alSym("off"), 8}},
										},
										[]any{alSym("store"), alSym("i64"), alSym("p"), alSym("off"), 0},
										[]any{alSym("store"), alSym("i64"), alSym("p"), []any{alSym("+"), alSym("off"), 8}, 0},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
								[]any{alSym("set!"), alSym("ev_n"), alSym("cnt")},
								[]any{alSym("store"), alSym("i64"), alSym("p"), 8, 0},
								[]any{alSym("store"), alSym("i64"), alSym("p"), 16, 0},
							},
							[]any{alSym("store-rel"), alSym("i64"), alSym("p"), 0, 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("j"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), alSym("ev_n")},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("eoff"), alSym("i64"), []any{alSym("shl"), alSym("j"), 4}}},
										[]any{
											alSym("sys-void"),
											alSym("munmap"),
											[]any{alSym("load"), alSym("i64"), alSym("ev"), alSym("eoff")},
											[]any{alSym("load"), alSym("i64"), alSym("ev"), []any{alSym("+"), alSym("eoff"), 8}},
										},
									},
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
								},
							},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
	}
}

// Bounded process-wide large-slab reuse pool (Part 2: metadata-scrubbing push with FIFO eviction outside the lock).
// local
func xaAirRtW1sSlabPoolPart2() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_slab_pool_put",
			[]any{[]any{alSym("m"), alSym("i64")}, []any{alSym("bytes"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("linux-kernel"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("mp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("m")}},
							[]any{alSym("hdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), 16}},
							[]any{
								alSym("semi"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_semi_size"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u>="), alSym("bytes"), 262144},
								[]any{alSym("u<="), alSym("bytes"), 16793600},
								[]any{
									alSym("or"),
									[]any{alSym("<="), alSym("semi"), 0},
									[]any{alSym("u>="), alSym("semi"), 1048576},
								},
								[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 4}, 0},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("let"),
									[]any{[]any{alSym("old_totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("u>="), alSym("old_totb"), 16},
											[]any{alSym("u<="), alSym("old_totb"), []any{alSym("-"), alSym("bytes"), 24}},
										},
										[]any{alSym("store"), alSym("i64"), alSym("mp"), []any{alSym("+"), alSym("old_totb"), 16}, 0},
									},
								},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), 0, 0},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), 8, 0},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), 16, 0},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), 24, 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("p"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_slab_pool"}},
										},
										[]any{alSym("ev"), alSym("ptr"), []any{alSym("alloca"), 512}},
										[]any{alSym("ev_n"), alSym("i64"), 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("xchg"), alSym("i64"), alSym("p"), 0, 1}, 0},
										[]any{alSym("call-void"), "rt_w1s_slab_pool_lock", alSym("p")},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("old_cnt"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 8}},
											[]any{alSym("cnt"), alSym("i64"), alSym("old_cnt")},
											[]any{alSym("tot"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 16}},
											[]any{alSym("drop"), alSym("i64"), 0},
										},
										[]any{
											alSym("while"),
											[]any{
												alSym("and"),
												[]any{alSym("<"), alSym("drop"), alSym("cnt")},
												[]any{
													alSym("or"),
													[]any{alSym(">="), []any{alSym("-"), alSym("cnt"), alSym("drop")}, 32},
													[]any{alSym("u>"), []any{alSym("+"), alSym("tot"), alSym("bytes")}, 33816576},
												},
											},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("doff"), alSym("i64"), []any{alSym("+"), 24, []any{alSym("shl"), alSym("drop"), 4}}},
													[]any{alSym("ea"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), alSym("doff")}},
													[]any{
														alSym("eb"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i64"), alSym("p"), []any{alSym("+"), alSym("doff"), 8}},
													},
													[]any{alSym("eoff"), alSym("i64"), []any{alSym("shl"), alSym("ev_n"), 4}},
												},
												[]any{alSym("store"), alSym("i64"), alSym("ev"), alSym("eoff"), alSym("ea")},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("ev"),
													[]any{alSym("+"), alSym("eoff"), 8},
													alSym("eb"),
												},
												[]any{alSym("set!"), alSym("tot"), []any{alSym("-"), alSym("tot"), alSym("eb")}},
												[]any{alSym("set!"), alSym("ev_n"), []any{alSym("+"), alSym("ev_n"), 1}},
												[]any{alSym("set!"), alSym("drop"), []any{alSym("+"), alSym("drop"), 1}},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("drop"), 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("cnt"), alSym("drop")}},
													[]any{alSym("k"), alSym("i64"), 0},
												},
												[]any{
													alSym("while"),
													[]any{alSym("<"), alSym("k"), alSym("rem")},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("src"),
																alSym("i64"),
																[]any{alSym("+"), 24, []any{alSym("shl"), []any{alSym("+"), alSym("k"), alSym("drop")}, 4}},
															},
															[]any{alSym("dst"), alSym("i64"), []any{alSym("+"), 24, []any{alSym("shl"), alSym("k"), 4}}},
														},
														[]any{
															alSym("store"),
															alSym("i64"),
															alSym("p"),
															alSym("dst"),
															[]any{alSym("load"), alSym("i64"), alSym("p"), alSym("src")},
														},
														[]any{
															alSym("store"),
															alSym("i64"),
															alSym("p"),
															[]any{alSym("+"), alSym("dst"), 8},
															[]any{alSym("load"), alSym("i64"), alSym("p"), []any{alSym("+"), alSym("src"), 8}},
														},
													},
													[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
												},
												[]any{alSym("set!"), alSym("cnt"), alSym("rem")},
											},
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("woff"), alSym("i64"), []any{alSym("+"), 24, []any{alSym("shl"), alSym("cnt"), 4}}}},
											[]any{alSym("store"), alSym("i64"), alSym("p"), alSym("woff"), alSym("m")},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("p"),
												[]any{alSym("+"), alSym("woff"), 8},
												alSym("bytes"),
											},
										},
										[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("drop"), 0},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("z"), alSym("i64"), alSym("cnt")}},
												[]any{
													alSym("while"),
													[]any{alSym("<"), alSym("z"), alSym("old_cnt")},
													[]any{
														alSym("let"),
														[]any{[]any{alSym("zoff"), alSym("i64"), []any{alSym("+"), 24, []any{alSym("shl"), alSym("z"), 4}}}},
														[]any{alSym("store"), alSym("i64"), alSym("p"), alSym("zoff"), 0},
														[]any{alSym("store"), alSym("i64"), alSym("p"), []any{alSym("+"), alSym("zoff"), 8}, 0},
													},
													[]any{alSym("set!"), alSym("z"), []any{alSym("+"), alSym("z"), 1}},
												},
											},
										},
										[]any{alSym("store"), alSym("i64"), alSym("p"), 8, alSym("cnt")},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("p"),
											16,
											[]any{alSym("+"), alSym("tot"), alSym("bytes")},
										},
									},
									[]any{alSym("store-rel"), alSym("i64"), alSym("p"), 0, 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("j"), alSym("i64"), 0}},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("j"), alSym("ev_n")},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("eoff"), alSym("i64"), []any{alSym("shl"), alSym("j"), 4}}},
												[]any{
													alSym("sys-void"),
													alSym("munmap"),
													[]any{alSym("load"), alSym("i64"), alSym("ev"), alSym("eoff")},
													[]any{alSym("load"), alSym("i64"), alSym("ev"), []any{alSym("+"), alSym("eoff"), 8}},
												},
											},
											[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
										},
									},
									[]any{alSym("ret")},
								},
							},
						},
					},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("m"), alSym("bytes")},
				},
				[]any{
					alSym("apple"),
					[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("m"), alSym("bytes")},
				},
				[]any{alSym("portable"), []any{alSym("sys-void"), alSym("munmap"), alSym("m"), alSym("bytes")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_slab_leaf_bytes",
			[]any{[]any{alSym("need"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("if"), []any{alSym("u<="), alSym("need"), 1064960}, []any{alSym("ret"), 1064960}},
			[]any{alSym("if"), []any{alSym("u<="), alSym("need"), 2113536}, []any{alSym("ret"), 2113536}},
			[]any{alSym("if"), []any{alSym("u<="), alSym("need"), 4210688}, []any{alSym("ret"), 4210688}},
			[]any{alSym("if"), []any{alSym("u<="), alSym("need"), 8404992}, []any{alSym("ret"), 8404992}},
			[]any{alSym("if"), []any{alSym("u<="), alSym("need"), 16793600}, []any{alSym("ret"), 16793600}},
			[]any{alSym("tailcall"), "rt_w1s_los_map_bytes", alSym("need")},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_worker_slab_alloc",
			[]any{
				[]any{alSym("totb"), alSym("i64")},
				[]any{alSym("sub"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("linux-kernel"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("non-main")}, 2},
								[]any{alSym("u<"), alSym("totb"), 1048576},
								[]any{alSym("u>"), alSym("totb"), 16777232},
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-base")}, 0},
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
								[]any{alSym("=="), alSym("sb"), 1},
								[]any{alSym("=="), alSym("sb"), 2},
								[]any{alSym(">"), []any{alSym("call"), "rt_w1s_max_heap_cap"}, 0},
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
								[]any{alSym("u<"), []any{alSym("tc-load"), alSym("nursery-size")}, 1048576},
								[]any{
									alSym("u>="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69704}},
										0,
									},
									16777216,
								},
							},
							[]any{alSym("ret"), 0, 0},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("bytes"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w1s_slab_leaf_bytes", []any{alSym("+"), alSym("totb"), 24}},
								},
								[]any{
									alSym("cached"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w1s_slab_pool_get", alSym("bytes")},
								},
								[]any{
									alSym("fresh"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("!="), alSym("cached"), 0}, 0, 1},
								},
								[]any{
									alSym("m"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("cached"), 0},
										alSym("cached"),
										[]any{alSym("sys"), alSym("mmap"), 0, alSym("bytes"), 3, 34, -1, 0},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1s_slab_pool_drain"},
									[]any{
										alSym("set!"),
										alSym("m"),
										[]any{alSym("sys"), alSym("mmap"), 0, alSym("bytes"), 3, 34, -1, 0},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
								[]any{alSym("ret"), 0, 0},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("mp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("m")}}},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), 0, alSym("bytes")},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), 8, 1},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("mp"),
									16,
									[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, []any{alSym("or"), alSym("sub"), 4}},
								},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), 24, alSym("n")},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), []any{alSym("+"), alSym("totb"), 16}, 0},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_w1s_los_reg", alSym("tc"), alSym("m"), alSym("totb"), 0},
										0,
									},
									[]any{
										alSym("progn"),
										[]any{alSym("sys-void"), alSym("munmap"), alSym("m"), alSym("bytes")},
										[]any{alSym("ret"), 0, 0},
									},
								},
								[]any{alSym("ret"), []any{alSym("+"), alSym("m"), 16}, alSym("fresh")},
							},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret"), 0, 0}},
			},
		},
	}
}

// Non-moving Large-Object Space (LOS) promotion helpers for pointer-free leaves (>= 256 KiB): slabs use the exact
// xf-leaf layout ([bytes, refcnt, hdr|4, payload..., freeze_memo=0]) tracked in TC+69648 so major GC marks in O(1)
// without copying, minor GC skips them, actor spawn/send shares them zero-copy, and actor/lib teardown frees them.
// local
func xaAirRtW1sLosRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_los_map_bytes",
			[]any{[]any{alSym("need"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("mask"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16383, 4095},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("and"),
						[]any{alSym("+"), alSym("need"), alSym("mask")},
						[]any{alSym("xor"), alSym("mask"), -1},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_los_reg",
			[]any{
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("m"), alSym("i64")},
				[]any{alSym("totb"), alSym("i64")},
				[]any{alSym("is_maj"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("tab"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
							0,
						},
					},
					[]any{
						alSym("cap"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tab"), 0},
							0,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 0},
						},
					},
					[]any{
						alSym("len"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tab"), 0},
							0,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("tab"), 0},
						[]any{alSym(">="), alSym("len"), alSym("cap")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("ncap"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("cap"), 0},
									128,
									[]any{alSym("shl"), alSym("cap"), 1},
								},
							},
							[]any{alSym("tsz"), alSym("i64"), []any{alSym("call"), "rt_w1s_sbin_bytes", alSym("ncap")}},
							[]any{
								alSym("ntab"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("mmap"), 0, alSym("tsz"), 3, 34, -1, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<="), alSym("ntab"), 0},
								[]any{alSym("u>"), alSym("ntab"), -4096},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ntab")}, 0, alSym("ncap")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ntab")}, 8, alSym("len")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("tab"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ntab"), 16}},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), 16}},
									[]any{alSym("shl"), alSym("len"), 3},
								},
								[]any{alSym("call-void"), "rt_w1s_sbin_reindex", alSym("ntab"), alSym("len")},
								[]any{
									alSym("impl"),
									[]any{
										alSym("apple"),
										[]any{
											alSym("call-void"),
											"rt_pal_munmap_raw",
											alSym("tab"),
											[]any{alSym("call"), "rt_w1s_sbin_bytes", alSym("cap")},
										},
									},
									[]any{
										alSym("portable"),
										[]any{
											alSym("sys-void"),
											alSym("munmap"),
											alSym("tab"),
											[]any{alSym("call"), "rt_w1s_sbin_bytes", alSym("cap")},
										},
									},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
							0,
							alSym("ntab"),
						},
						[]any{alSym("set!"), alSym("tab"), alSym("ntab")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("slot"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w1s_sbin_slot", alSym("tab"), alSym("m")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
							0,
						},
						[]any{alSym("ret"), 1},
					},
					[]any{
						alSym("storex"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), 16}},
						alSym("len"),
						8,
						0,
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("is_maj"), 0},
							[]any{alSym("or"), alSym("m"), 1},
							alSym("m"),
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("slot")},
						0,
						[]any{alSym("+"), alSym("len"), 1},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("tab")},
						8,
						[]any{alSym("+"), alSym("len"), 1},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("is_maj"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69704}},
								0,
								[]any{
									alSym("+"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69704}},
										0,
									},
									alSym("totb"),
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69712}},
								0,
								[]any{
									alSym("+"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69712}},
										0,
									},
									1,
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
			"rt_w1s_los_try_promote",
			[]any{
				[]any{alSym("op_i"), alSym("i64")},
				[]any{alSym("chdr"), alSym("i64")},
				[]any{alSym("tg"), alSym("i64")},
				[]any{alSym("is_maj"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("wasm32"), []any{alSym("ret"), 0}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("is_maj"), 0},
							[]any{alSym(">"), []any{alSym("call"), "rt_w1s_max_heap_cap"}, 0},
						},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("chdr"), 248}},
							[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("chdr"), 8}},
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("chdr"), 7}, 0},
								[]any{alSym("u<"), alSym("totb"), 262144},
								[]any{alSym("u>"), alSym("totb"), 536870912},
								[]any{alSym("=="), alSym("sb"), 1},
								[]any{alSym("=="), alSym("sb"), 2},
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122904}},
										0,
									},
									0,
								},
							},
							[]any{alSym("ret"), 0},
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
								[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 56}, []any{alSym("=="), alSym("sub"), 136}},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("not"),
								[]any{
									alSym("or"),
									[]any{alSym("and"), []any{alSym("=="), alSym("tg"), 2}, []any{alSym("=="), alSym("sub"), 16}},
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("tg"), 5},
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("sub"), 56},
											[]any{alSym("=="), alSym("sub"), 88},
											[]any{alSym("=="), alSym("sub"), 136},
											[]any{alSym("=="), alSym("sub"), 184},
											[]any{alSym("=="), alSym("sub"), 248},
										},
									},
								},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("bytes"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w1s_los_map_bytes", []any{alSym("+"), alSym("totb"), 24}},
								},
								[]any{
									alSym("cached"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w1s_slab_pool_get", alSym("bytes")},
								},
								[]any{
									alSym("m"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("cached"), 0},
										alSym("cached"),
										[]any{alSym("sys"), alSym("mmap"), 0, alSym("bytes"), 3, 34, -1, 0},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1s_slab_pool_drain"},
									[]any{
										alSym("set!"),
										alSym("m"),
										[]any{alSym("sys"), alSym("mmap"), 0, alSym("bytes"), 3, 34, -1, 0},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
								[]any{alSym("ret"), 0},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("call"), "rt_w1s_los_reg", alSym("tc"), alSym("m"), alSym("totb"), 1},
									0,
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("impl"),
										[]any{
											alSym("apple"),
											[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("m"), alSym("bytes")},
										},
										[]any{alSym("portable"), []any{alSym("sys-void"), alSym("munmap"), alSym("m"), alSym("bytes")}},
									},
									[]any{alSym("ret"), 0},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("mp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("m")}},
									[]any{alSym("nobj"), alSym("i64"), []any{alSym("+"), alSym("m"), 16}},
								},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), 0, alSym("bytes")},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), 8, 1},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), 16, []any{alSym("or"), alSym("chdr"), 4}},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("m"), 24}},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("op_i"), 8}},
									[]any{alSym("-"), alSym("totb"), 8},
								},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), []any{alSym("+"), alSym("totb"), 16}, 0},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("op_i")},
									0,
									[]any{alSym("or"), alSym("nobj"), 1},
								},
								[]any{alSym("ret"), []any{alSym("or"), alSym("nobj"), alSym("tg")}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_los_drop",
			[]any{[]any{alSym("m"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 8, -1},
					1,
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("bytes"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 0},
					},
				},
				[]any{
					alSym("impl"),
					[]any{
						alSym("apple"),
						[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("m"), alSym("bytes")},
					},
					[]any{alSym("portable"), []any{alSym("sys-void"), alSym("munmap"), alSym("m"), alSym("bytes")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_los_release_all_tc",
			[]any{[]any{alSym("tc"), alSym("i64")}, []any{alSym("unmap_tab"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69704}},
				0,
				0,
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69712}},
				0,
				0,
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tab"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tab"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("len"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8},
						},
						[]any{
							alSym("cap"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 0},
						},
						[]any{alSym("ep"), alSym("i64"), []any{alSym("+"), alSym("tab"), 16}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("len")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("m"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, alSym("i"), 8, 0},
										-2,
									},
								},
							},
							[]any{alSym("call-void"), "rt_w1s_los_drop", alSym("m")},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8, 0},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("unmap_tab"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("bytes"), alSym("i64"), []any{alSym("call"), "rt_w1s_sbin_bytes", alSym("cap")}}},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
								0,
								0,
							},
							[]any{
								alSym("impl"),
								[]any{
									alSym("apple"),
									[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("tab"), alSym("bytes")},
								},
								[]any{
									alSym("portable"),
									[]any{alSym("sys-void"), alSym("munmap"), alSym("tab"), alSym("bytes")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("len"), 0},
							[]any{alSym("call-void"), "rt_w1s_sbin_reindex", alSym("tab"), 0},
						},
					},
				},
			},
		},
	}
}

// ACR-aware initial old-gen sizing and soft-end cap for rt_old_alloc so pooled 64 KiB..2 MiB ACR actor slabs stay in
// their bucket instead of mapping 1 MiB up front or filling past 2 MiB and thrashing raw unpooled mmap/munmap pairs.
// local
func xaAirRtW1sOldSizingRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_old_init_sz",
			[]any{[]any{alSym("sz"), alSym("i64")}, []any{alSym("nsz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("pgmask"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16383, 4095},
					},
					[]any{
						alSym("need_sz"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("+"), alSym("sz"), alSym("pgmask")},
							[]any{alSym("xor"), alSym("pgmask"), -1},
						},
					},
					[]any{alSym("mcap"), alSym("i64"), []any{alSym("call"), "rt_w1s_max_heap_cap"}},
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
							0,
						},
						0,
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("base0"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("u>"), alSym("nsz"), 1048576}, alSym("nsz"), 1048576},
							},
							[]any{
								alSym("base_sz"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">"), alSym("mcap"), 0},
										[]any{alSym("u>"), alSym("base0"), alSym("mcap")},
									},
									alSym("mcap"),
									alSym("base0"),
								},
							},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("base_sz"), alSym("need_sz")},
								alSym("need_sz"),
								alSym("base_sz"),
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{
						alSym("ret"),
						[]any{alSym("if"), []any{alSym("u<"), alSym("need_sz"), 65536}, 65536, alSym("need_sz")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("need_sz"), 2097152},
					[]any{alSym("ret"), alSym("need_sz")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("want0"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("shl"), alSym("sz"), 2}, alSym("nsz")}, 4096},
						},
						[]any{
							alSym("want"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">"), alSym("mcap"), 0},
									[]any{alSym("u>"), alSym("want0"), alSym("mcap")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("need_sz"), alSym("mcap")},
									alSym("need_sz"),
									alSym("mcap"),
								},
								alSym("want0"),
							},
						},
					},
					[]any{alSym("if"), []any{alSym("u<="), alSym("want"), 65536}, []any{alSym("ret"), 65536}},
					[]any{alSym("if"), []any{alSym("u<="), alSym("want"), 131072}, []any{alSym("ret"), 131072}},
					[]any{alSym("if"), []any{alSym("u<="), alSym("want"), 262144}, []any{alSym("ret"), 262144}},
					[]any{alSym("if"), []any{alSym("u<="), alSym("want"), 524288}, []any{alSym("ret"), 524288}},
					[]any{alSym("if"), []any{alSym("u<="), alSym("want"), 1048576}, []any{alSym("ret"), 1048576}},
					[]any{alSym("ret"), 2097152},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_old_soft_oe",
			[]any{
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("oe"), alSym("i64")},
				[]any{alSym("ob"), alSym("i64")},
				[]any{alSym("sz"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("mcap"), alSym("i64"), []any{alSym("call"), "rt_w1s_max_heap_cap"}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("mcap"), 0},
						[]any{alSym("u>"), []any{alSym("-"), alSym("oe"), alSym("os")}, alSym("mcap")},
					},
					[]any{alSym("set!"), alSym("oe"), []any{alSym("+"), alSym("os"), alSym("mcap")}},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{
						alSym("=="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
							0,
						},
						0,
					},
					[]any{alSym("=="), alSym("ob"), alSym("os")},
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122904}},
							0,
						},
						0,
					},
				},
				[]any{alSym("ret"), alSym("oe")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("osz"), alSym("i64"), []any{alSym("-"), alSym("oe"), alSym("os")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u<"), alSym("osz"), 65536},
						[]any{alSym("u>"), alSym("osz"), 2097152},
						[]any{alSym("!="), []any{alSym("and"), alSym("osz"), []any{alSym("-"), alSym("osz"), 1}}, 0},
					},
					[]any{alSym("ret"), alSym("oe")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("nsz"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-size")}},
						[]any{alSym("semi"), alSym("i64"), []any{alSym("tc-load"), alSym("semi-size")}},
						[]any{
							alSym("base"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("u<"), alSym("semi"), 65536}, 65536, alSym("semi")},
						},
						[]any{alSym("r4"), alSym("i64"), []any{alSym("shl"), alSym("sz"), 2}},
						[]any{
							alSym("span"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("u<"), alSym("base"), alSym("r4")}, alSym("r4"), alSym("base")},
						},
						[]any{
							alSym("lim1"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), alSym("os"), []any{alSym("+"), alSym("span"), alSym("nsz")}},
								4096,
							},
						},
						[]any{
							alSym("margin"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), alSym("nsz"), alSym("sz")}, 8192},
						},
						[]any{
							alSym("lim2"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("osz"), alSym("margin")},
								[]any{alSym("+"), alSym("os"), []any{alSym("-"), alSym("osz"), alSym("margin")}},
								alSym("oe"),
							},
						},
						[]any{
							alSym("lim"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("lim1"), alSym("lim2")},
								alSym("lim1"),
								alSym("lim2"),
							},
						},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("if"), []any{alSym("u<"), alSym("lim"), alSym("oe")}, alSym("lim"), alSym("oe")},
					},
				},
			},
		},
	}
}

// Drop future blocks during collection without requiring a current TC.
// local
func xaAirRtW1sGcFutureRelease() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_fut_release_blk",
			[]any{[]any{alSym("blk"), alSym("i64")}, []any{alSym("tab"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("if"), []any{alSym("<="), alSym("blk"), 2}, []any{alSym("ret")}},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("old"),
						alSym("i64"),
						[]any{
							alSym("xadd"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("blk"), 56}},
							0,
							-1,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("old"), 1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("enc"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("blk"), 40}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), []any{alSym("and"), alSym("enc"), 7}, 0},
								[]any{alSym("!="), alSym("enc"), 7},
								[]any{alSym("!="), []any{alSym("and"), alSym("enc"), -8}, 0},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("em"), alSym("i64"), []any{alSym("and"), alSym("enc"), -8}},
									[]any{
										alSym("fl"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("em")}, 16},
									},
									[]any{
										alSym("eab"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("em")}, 8},
									},
									[]any{
										alSym("need_w2p"),
										alSym("b1"),
										[]any{
											alSym("or"),
											[]any{
												alSym("and"),
												[]any{alSym("=="), []any{alSym("and"), []any{alSym("shr"), alSym("fl"), 62}, 1}, 0},
												[]any{alSym("!="), []any{alSym("and"), []any{alSym("shr"), alSym("fl"), 60}, 1}, 0},
											},
											[]any{alSym("!="), []any{alSym("and"), []any{alSym("shr"), alSym("fl"), 61}, 1}, 0},
											[]any{alSym("!="), []any{alSym("and"), []any{alSym("shr"), alSym("fl"), 58}, 1}, 0},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), alSym("need_w2p"), []any{alSym("!="), alSym("tab"), 0}},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("blk")},
											0,
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 16},
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 16, alSym("blk")},
										[]any{alSym("ret")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("eab"), 0},
									[]any{
										alSym("impl"),
										[]any{alSym("apple"), []any{alSym("call-void"), "rt_pal_munmap_raw", alSym("em"), alSym("eab")}},
										[]any{alSym("portable"), []any{alSym("sys-void"), alSym("munmap"), alSym("em"), alSym("eab")}},
									},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("bsz"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16384, 4096},
								},
							},
							[]any{
								alSym("impl"),
								[]any{
									alSym("apple"),
									[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("blk"), alSym("bsz")},
								},
								[]any{alSym("portable"), []any{alSym("sys-void"), alSym("munmap"), alSym("blk"), alSym("bsz")}},
							},
						},
					},
				},
			},
		},
	}
}

// Part 9 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 5 routines.
// local
func xaAirRtW1sGcArenaRoutinesPart09() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_fut_weak_reg_tc",
			[]any{
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("fut_obj"), alSym("i64")},
				[]any{alSym("blk"), alSym("i64")},
				[]any{alSym("free_fn"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tab"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("tab"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("len"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8},
							},
							[]any{
								alSym("cap"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("len"), alSym("cap")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("old_bytes"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{alSym("+"), []any{alSym("+"), 32, []any{alSym("*"), alSym("cap"), 24}}, 4095},
											-4096,
										},
									},
									[]any{alSym("new_bytes"), alSym("i64"), []any{alSym("shl"), alSym("old_bytes"), 1}},
									[]any{
										alSym("new_cap"),
										alSym("i64"),
										[]any{alSym("udiv"), []any{alSym("-"), alSym("new_bytes"), 32}, 24},
									},
									[]any{
										alSym("ntab"),
										alSym("i64"),
										[]any{alSym("sys"), alSym("mmap"), 0, alSym("new_bytes"), 3, 34, -1, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<="), alSym("ntab"), 0},
										[]any{alSym("u>"), alSym("ntab"), -4096},
									},
									[]any{alSym("ret"), 0},
								},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("ntab")},
									[]any{alSym("i64->ptr"), alSym("tab")},
									[]any{alSym("+"), 32, []any{alSym("*"), alSym("len"), 24}},
								},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("tab"), alSym("old_bytes")},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("ntab")},
									0,
									alSym("new_cap"),
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
									0,
									alSym("ntab"),
								},
								[]any{alSym("set!"), alSym("tab"), alSym("ntab")},
							},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("tab"), []any{alSym("sys"), alSym("mmap"), 0, 4096, 3, 34, -1, 0}},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("tab"), 0}, []any{alSym("u>"), alSym("tab"), -4096}},
							[]any{alSym("ret"), 0},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 0, 169},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 16, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 24, 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
							0,
							alSym("tab"),
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("len2"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8},
						},
						[]any{
							alSym("ep"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), []any{alSym("+"), alSym("tab"), 32}, []any{alSym("*"), alSym("len2"), 24}},
							},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("ep"), 0, alSym("fut_obj")},
					[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, alSym("blk")},
					[]any{alSym("store"), alSym("i64"), alSym("ep"), 16, 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("tab")},
						8,
						[]any{alSym("+"), alSym("len2"), 1},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_fut_weak_reg",
			[]any{
				[]any{alSym("fut_obj"), alSym("i64")},
				[]any{alSym("blk"), alSym("i64")},
				[]any{alSym("free_fn"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1s_fut_weak_reg_tc",
				[]any{alSym("tc-load"), alSym("base")},
				alSym("fut_obj"),
				alSym("blk"),
				alSym("free_fn"),
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_fut_weak_unreg",
			[]any{[]any{alSym("blk"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("tab"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tab"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("len"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8},
						},
						[]any{alSym("ep"), alSym("i64"), []any{alSym("+"), alSym("tab"), 32}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("len")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("off"), alSym("i64"), []any{alSym("*"), alSym("i"), 24}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("ep")},
										[]any{alSym("+"), alSym("off"), 8},
									},
									alSym("blk"),
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("len"), 1}}},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("i"), alSym("last")},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("loff"), alSym("i64"), []any{alSym("*"), alSym("last"), 24}}},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("ep")},
												alSym("off"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, alSym("loff")},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("ep")},
												[]any{alSym("+"), alSym("off"), 8},
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("ep")},
													[]any{alSym("+"), alSym("loff"), 8},
												},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("ep")},
												[]any{alSym("+"), alSym("off"), 16},
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("ep")},
													[]any{alSym("+"), alSym("loff"), 16},
												},
											},
										},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8, alSym("last")},
									[]any{alSym("ret")},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_fut_weak_sweep",
			[]any{
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("ne"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("oe"), alSym("i64")},
				[]any{alSym("is_maj"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tab"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tab"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("len"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8},
						},
						[]any{alSym("ep"), alSym("i64"), []any{alSym("+"), alSym("tab"), 32}},
						[]any{alSym("nsz"), alSym("i64"), []any{alSym("-"), alSym("ne"), alSym("ns")}},
						[]any{alSym("osz"), alSym("i64"), []any{alSym("-"), alSym("oe"), alSym("os")}},
						[]any{alSym("i"), alSym("i64"), 0},
						[]any{alSym("w"), alSym("i64"), 0},
						[]any{alSym("has_old"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("len")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("off"), alSym("i64"), []any{alSym("*"), alSym("i"), 24}},
								[]any{
									alSym("fobj"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, alSym("off")},
								},
								[]any{
									alSym("blk"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("ep")},
										[]any{alSym("+"), alSym("off"), 8},
									},
								},
								[]any{
									alSym("in_n"),
									alSym("b1"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("ns"), 0},
										[]any{alSym("u<"), []any{alSym("-"), alSym("fobj"), alSym("ns")}, alSym("nsz")},
									},
								},
								[]any{
									alSym("in_o"),
									alSym("b1"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("is_maj"), 0},
										[]any{alSym("!="), alSym("os"), 0},
										[]any{alSym("u<"), []any{alSym("-"), alSym("fobj"), alSym("os")}, alSym("osz")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), alSym("in_n"), alSym("in_o")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("hdr"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fobj")}, 0},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 1}, 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("moved"), alSym("i64"), []any{alSym("-"), alSym("hdr"), 1}},
												[]any{alSym("woff"), alSym("i64"), []any{alSym("*"), alSym("w"), 24}},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("ep")},
												alSym("woff"),
												alSym("moved"),
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("ep")},
												[]any{alSym("+"), alSym("woff"), 8},
												alSym("blk"),
											},
											[]any{alSym("set!"), alSym("w"), []any{alSym("+"), alSym("w"), 1}},
										},
										[]any{alSym("call-void"), "rt_w1s_fut_release_blk", alSym("blk"), alSym("tab")},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("woff"), alSym("i64"), []any{alSym("*"), alSym("w"), 24}}},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("w"), alSym("i")},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("ep")},
												alSym("woff"),
												alSym("fobj"),
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("ep")},
												[]any{alSym("+"), alSym("woff"), 8},
												alSym("blk"),
											},
										},
									},
									[]any{alSym("set!"), alSym("w"), []any{alSym("+"), alSym("w"), 1}},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("os"), 0},
											[]any{alSym("u<"), []any{alSym("-"), alSym("fobj"), alSym("os")}, alSym("osz")},
										},
										[]any{alSym("set!"), alSym("has_old"), 1},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8, alSym("w")},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("is_maj"), 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("tab")},
							24,
							[]any{alSym("shl"), alSym("w"), 32},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("os"), 0}, []any{alSym("!="), alSym("has_old"), 0}},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("tab")},
								24,
								[]any{
									alSym("+"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 24},
									1,
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_fut_drain_final",
			[]any{[]any{alSym("tab"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("tp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tab")}},
					[]any{
						alSym("bsz"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16384, 4096},
					},
					[]any{
						alSym("blk"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 16},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("blk"), 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("tp"),
						16,
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("m"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("blk")}, 40},
									-8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("m"), 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("mp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("m")}},
									[]any{alSym("bytes"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), 8}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("mp"), 16}, 288230376151711744},
										0,
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("rp"),
												alSym("i64"),
												[]any{
													alSym("+"),
													alSym("m"),
													[]any{alSym("+"), 48, []any{alSym("load"), alSym("i64"), alSym("mp"), 32}},
												},
											},
											[]any{alSym("nr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), 40}},
											[]any{alSym("i"), alSym("i64"), 0},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("i"), alSym("nr")},
											[]any{
												alSym("let*"),
												[]any{
													[]any{
														alSym("r"),
														alSym("i64"),
														[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rp")}, alSym("i"), 8, 0},
													},
													[]any{alSym("k"), alSym("i64"), []any{alSym("and"), alSym("r"), 7}},
												},
												[]any{
													alSym("if"),
													[]any{alSym("or"), []any{alSym("=="), alSym("k"), 1}, []any{alSym("=="), alSym("k"), 3}},
													[]any{alSym("call-void"), "rt_w2p_sbin_drop", []any{alSym("-"), alSym("r"), alSym("k")}},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("k"), 2},
														[]any{
															alSym("call-void"),
															"rt_w1s_fut_release_blk",
															[]any{alSym("-"), alSym("r"), 2},
															alSym("tab"),
														},
													},
												},
											},
											[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
										},
									},
								},
								[]any{
									alSym("impl"),
									[]any{
										alSym("apple"),
										[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("m"), alSym("bytes")},
									},
									[]any{alSym("portable"), []any{alSym("sys-void"), alSym("munmap"), alSym("m"), alSym("bytes")}},
								},
							},
						},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("apple"),
							[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("blk"), alSym("bsz")},
						},
						[]any{alSym("portable"), []any{alSym("sys-void"), alSym("munmap"), alSym("blk"), alSym("bsz")}},
					},
					[]any{
						alSym("set!"),
						alSym("blk"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 16},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_fut_weak_release_all",
			[]any{[]any{alSym("tc"), alSym("i64")}, []any{alSym("unmap_tab"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tab"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tab"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("len"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8},
						},
						[]any{
							alSym("cap"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 0},
						},
						[]any{alSym("ep"), alSym("i64"), []any{alSym("+"), alSym("tab"), 32}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("len")},
						[]any{
							alSym("call-void"),
							"rt_w1s_fut_release_blk",
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("ep")},
								[]any{alSym("+"), []any{alSym("*"), alSym("i"), 24}, 8},
							},
							alSym("tab"),
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 24, 0},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("unmap_tab"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("bytes"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{alSym("+"), []any{alSym("+"), 32, []any{alSym("*"), alSym("cap"), 24}}, 4095},
										-4096,
									},
								},
							},
							[]any{alSym("call-void"), "rt_w1s_fut_drain_final", alSym("tab")},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
								0,
								0,
							},
							[]any{
								alSym("impl"),
								[]any{
									alSym("apple"),
									[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("tab"), alSym("bytes")},
								},
								[]any{
									alSym("portable"),
									[]any{alSym("sys-void"), alSym("munmap"), alSym("tab"), alSym("bytes")},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Part 10 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 2 routines.
// local
func xaAirRtW1sGcArenaRoutinesPart10() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_fut_weak_unmap_tab",
			[]any{[]any{alSym("tc"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tab"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tab"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("cap"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 0},
						},
						[]any{
							alSym("bytes"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("+"), []any{alSym("+"), 32, []any{alSym("*"), alSym("cap"), 24}}, 4095},
								-4096,
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
						0,
						0,
					},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("tab"), alSym("bytes")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_gc_copy_2gen",
			[]any{
				[]any{alSym("v"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("ne"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("oe"), alSym("i64")},
				[]any{alSym("to_slot"), alSym("i64")},
				[]any{alSym("is_maj"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("v"), 7}}},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), []any{alSym("-"), alSym("tg"), 1}, 6},
					[]any{alSym("ret"), alSym("v")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("v"), alSym("tg")}},
						[]any{
							alSym("nsz"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("ns"), 0},
									[]any{alSym("u>"), alSym("ne"), alSym("ns")},
								},
								[]any{alSym("-"), alSym("ne"), alSym("ns")},
								0,
							},
						},
						[]any{
							alSym("osz"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("is_maj"), 0},
									[]any{alSym("!="), alSym("os"), 0},
									[]any{alSym("u>"), alSym("oe"), alSym("os")},
								},
								[]any{alSym("-"), alSym("oe"), alSym("os")},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("not"),
							[]any{
								alSym("or"),
								[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("os")}, alSym("osz")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("ns")}, alSym("nsz")},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 2}, []any{alSym("=="), alSym("tg"), 5}},
									[]any{alSym("or"), []any{alSym("!="), alSym("is_maj"), 0}, []any{alSym("=="), alSym("os"), 0}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 69648}},
											0,
										},
										0,
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("hdr"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 4}, 0},
												[]any{alSym("=="), []any{alSym("and"), alSym("hdr"), 248}, 144},
											},
											[]any{alSym("call-void"), "rt_w1s_sbin_mark", []any{alSym("-"), alSym("obj"), 16}},
										},
									},
								},
							},
							[]any{alSym("ret"), alSym("v")},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("hdr"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 1}, 0},
							[]any{alSym("ret"), []any{alSym("or"), []any{alSym("-"), alSym("hdr"), 1}, alSym("tg")}},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("is_maj"), 0},
									[]any{alSym("u>="), alSym("totb"), 262144},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("lv"),
											alSym("i64"),
											[]any{alSym("call"), "rt_w1s_los_try_promote", alSym("obj"), alSym("hdr"), alSym("tg"), 1},
										},
									},
									[]any{alSym("if"), []any{alSym("!="), alSym("lv"), 0}, []any{alSym("ret"), alSym("lv")}},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("dst"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("to_slot")}, 0},
									},
									[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("obj")}},
									[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dst")}},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("to_slot")},
									0,
									[]any{alSym("+"), alSym("dst"), alSym("totb")},
								},
								[]any{alSym("store"), alSym("i64"), alSym("dp"), 0, alSym("hdr")},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("totb"), 24},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("dp"),
											8,
											[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("dp"),
											16,
											[]any{alSym("load"), alSym("i64"), alSym("op"), 16},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("totb"), 16},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("dp"),
											8,
											[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("totb"), 32},
											[]any{
												alSym("progn"),
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("dp"),
													8,
													[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("dp"),
													16,
													[]any{alSym("load"), alSym("i64"), alSym("op"), 16},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("dp"),
													24,
													[]any{alSym("load"), alSym("i64"), alSym("op"), 24},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("totb"), 40},
												[]any{
													alSym("progn"),
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("dp"),
														8,
														[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("dp"),
														16,
														[]any{alSym("load"), alSym("i64"), alSym("op"), 16},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("dp"),
														24,
														[]any{alSym("load"), alSym("i64"), alSym("op"), 24},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("dp"),
														32,
														[]any{alSym("load"), alSym("i64"), alSym("op"), 32},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("totb"), 48},
													[]any{
														alSym("progn"),
														[]any{
															alSym("store"),
															alSym("i64"),
															alSym("dp"),
															8,
															[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
														},
														[]any{
															alSym("store"),
															alSym("i64"),
															alSym("dp"),
															16,
															[]any{alSym("load"), alSym("i64"), alSym("op"), 16},
														},
														[]any{
															alSym("store"),
															alSym("i64"),
															alSym("dp"),
															24,
															[]any{alSym("load"), alSym("i64"), alSym("op"), 24},
														},
														[]any{
															alSym("store"),
															alSym("i64"),
															alSym("dp"),
															32,
															[]any{alSym("load"), alSym("i64"), alSym("op"), 32},
														},
														[]any{
															alSym("store"),
															alSym("i64"),
															alSym("dp"),
															40,
															[]any{alSym("load"), alSym("i64"), alSym("op"), 40},
														},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{alSym("sp"), alSym("i64"), []any{alSym("+"), alSym("obj"), 8}},
															[]any{alSym("wp"), alSym("i64"), []any{alSym("+"), alSym("dst"), 8}},
															[]any{alSym("end_p"), alSym("i64"), []any{alSym("+"), alSym("dst"), alSym("totb")}},
														},
														[]any{
															alSym("while"),
															[]any{alSym("u<="), []any{alSym("+"), alSym("wp"), 16}, alSym("end_p")},
															[]any{
																alSym("store"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), alSym("wp")},
																0,
																[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
															},
															[]any{
																alSym("store"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), alSym("wp")},
																8,
																[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 8},
															},
															[]any{alSym("set!"), alSym("sp"), []any{alSym("+"), alSym("sp"), 16}},
															[]any{alSym("set!"), alSym("wp"), []any{alSym("+"), alSym("wp"), 16}},
														},
														[]any{
															alSym("if"),
															[]any{alSym("u<"), alSym("wp"), alSym("end_p")},
															[]any{
																alSym("store"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), alSym("wp")},
																0,
																[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
															},
														},
													},
												},
											},
										},
									},
								},
								[]any{alSym("store"), alSym("i64"), alSym("op"), 0, []any{alSym("or"), alSym("dst"), 1}},
								[]any{alSym("ret"), []any{alSym("or"), alSym("dst"), alSym("tg")}},
							},
						},
					},
				},
			},
		},
	}
}

// Part 11 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: static-quoted rt_w1s_gc_scan_range_2gen (>= 128 cells).
// local
func xaAirRtW1sGcArenaRoutinesPart11() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_gc_scan_range_2gen",
			[]any{
				[]any{alSym("s_i"), alSym("i64")},
				[]any{alSym("e_i"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("ne"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("oe"), alSym("i64")},
				[]any{alSym("to_slot"), alSym("i64")},
				[]any{alSym("is_maj"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), alSym("s_i")},
					[]any{
						alSym("nsz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("ns"), 0},
								[]any{alSym("u>"), alSym("ne"), alSym("ns")},
							},
							[]any{alSym("-"), alSym("ne"), alSym("ns")},
							0,
						},
					},
					[]any{
						alSym("osz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("is_maj"), 0},
								[]any{alSym("!="), alSym("os"), 0},
								[]any{alSym("u>"), alSym("oe"), alSym("os")},
							},
							[]any{alSym("-"), alSym("oe"), alSym("os")},
							0,
						},
					},
					[]any{
						alSym("sbin_tab"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("!="), alSym("is_maj"), 0}, []any{alSym("=="), alSym("os"), 0}},
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 69648}},
								0,
							},
							0,
						},
					},
					[]any{
						alSym("to_p"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("to_slot")}, 0},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("cur"), alSym("e_i")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("ov"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
							[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("ov"), 7}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), []any{alSym("-"), alSym("tg"), 1}, 6},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("ov"), alSym("tg")}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("os")}, alSym("osz")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("ns")}, alSym("nsz")},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("obj")}},
											[]any{alSym("chdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("chdr"), 6152},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), alSym("chdr"), 1}, 0},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("cur")},
													0,
													[]any{alSym("or"), []any{alSym("-"), alSym("chdr"), 1}, alSym("tg")},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{alSym("ctot"), alSym("i64"), []any{alSym("shr"), alSym("chdr"), 8}},
														[]any{alSym("lv"), alSym("i64"), 0},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("and"),
															[]any{alSym("!="), alSym("is_maj"), 0},
															[]any{alSym("u>="), alSym("ctot"), 262144},
														},
														[]any{
															alSym("set!"),
															alSym("lv"),
															[]any{alSym("call"), "rt_w1s_los_try_promote", alSym("obj"), alSym("chdr"), alSym("tg"), 1},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("!="), alSym("lv"), 0},
														[]any{
															alSym("progn"),
															[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0, alSym("lv")},
															[]any{
																alSym("if"),
																[]any{alSym("or"), []any{alSym("!="), alSym("is_maj"), 0}, []any{alSym("=="), alSym("os"), 0}},
																[]any{
																	alSym("set!"),
																	alSym("sbin_tab"),
																	[]any{
																		alSym("load"),
																		alSym("i64"),
																		[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 69648}},
																		0,
																	},
																},
															},
														},
														[]any{
															alSym("progn"),
															[]any{alSym("store"), alSym("i64"), alSym("to_p"), 0, alSym("chdr")},
															[]any{
																alSym("if"),
																[]any{alSym("u>="), alSym("ctot"), 56},
																[]any{
																	alSym("let"),
																	[]any{[]any{alSym("off"), alSym("i64"), []any{alSym("-"), alSym("ctot"), 32}}},
																	[]any{
																		alSym("while"),
																		[]any{alSym(">"), alSym("off"), 8},
																		[]any{
																			alSym("vstore"),
																			[]any{alSym("vec"), alSym("i8"), 16},
																			alSym("to_p"),
																			alSym("off"),
																			[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), alSym("off")},
																		},
																		[]any{
																			alSym("vstore"),
																			[]any{alSym("vec"), alSym("i8"), 16},
																			alSym("to_p"),
																			[]any{alSym("+"), alSym("off"), 16},
																			[]any{
																				alSym("vload"),
																				[]any{alSym("vec"), alSym("i8"), 16},
																				alSym("op"),
																				[]any{alSym("+"), alSym("off"), 16},
																			},
																		},
																		[]any{alSym("set!"), alSym("off"), []any{alSym("-"), alSym("off"), 32}},
																	},
																	[]any{
																		alSym("vstore"),
																		[]any{alSym("vec"), alSym("i8"), 16},
																		alSym("to_p"),
																		8,
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 8},
																	},
																	[]any{
																		alSym("vstore"),
																		[]any{alSym("vec"), alSym("i8"), 16},
																		alSym("to_p"),
																		24,
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 24},
																	},
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("=="), alSym("ctot"), 24},
																	[]any{
																		alSym("vstore"),
																		[]any{alSym("vec"), alSym("i8"), 16},
																		alSym("to_p"),
																		8,
																		[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 8},
																	},
																	[]any{
																		alSym("if"),
																		[]any{alSym("=="), alSym("ctot"), 32},
																		[]any{
																			alSym("progn"),
																			[]any{
																				alSym("store"),
																				alSym("i64"),
																				alSym("to_p"),
																				8,
																				[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
																			},
																			[]any{
																				alSym("vstore"),
																				[]any{alSym("vec"), alSym("i8"), 16},
																				alSym("to_p"),
																				16,
																				[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 16},
																			},
																		},
																		[]any{
																			alSym("if"),
																			[]any{alSym("=="), alSym("ctot"), 40},
																			[]any{
																				alSym("progn"),
																				[]any{
																					alSym("vstore"),
																					[]any{alSym("vec"), alSym("i8"), 16},
																					alSym("to_p"),
																					8,
																					[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 8},
																				},
																				[]any{
																					alSym("vstore"),
																					[]any{alSym("vec"), alSym("i8"), 16},
																					alSym("to_p"),
																					24,
																					[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 24},
																				},
																			},
																			[]any{
																				alSym("if"),
																				[]any{alSym("=="), alSym("ctot"), 48},
																				[]any{
																					alSym("progn"),
																					[]any{
																						alSym("vstore"),
																						[]any{alSym("vec"), alSym("i8"), 16},
																						alSym("to_p"),
																						8,
																						[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 8},
																					},
																					[]any{
																						alSym("vstore"),
																						[]any{alSym("vec"), alSym("i8"), 16},
																						alSym("to_p"),
																						24,
																						[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 24},
																					},
																					[]any{
																						alSym("store"),
																						alSym("i64"),
																						alSym("to_p"),
																						40,
																						[]any{alSym("load"), alSym("i64"), alSym("op"), 40},
																					},
																				},
																				[]any{
																					alSym("if"),
																					[]any{alSym("=="), alSym("ctot"), 16},
																					[]any{
																						alSym("store"),
																						alSym("i64"),
																						alSym("to_p"),
																						8,
																						[]any{alSym("load"), alSym("i64"), alSym("op"), 8},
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
																alSym("op"),
																0,
																[]any{alSym("or"), []any{alSym("ptr->i64"), alSym("to_p")}, 1},
															},
															[]any{
																alSym("store"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), alSym("cur")},
																0,
																[]any{alSym("or"), []any{alSym("ptr->i64"), alSym("to_p")}, alSym("tg")},
															},
															[]any{alSym("set!"), alSym("to_p"), []any{alSym("ptr+"), alSym("to_p"), alSym("ctot")}},
														},
													},
												},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("np"), alSym("i64"), []any{alSym("ptr->i64"), alSym("to_p")}}},
												[]any{alSym("store"), alSym("i64"), alSym("to_p"), 0, 6152},
												[]any{
													alSym("vstore"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("to_p"),
													8,
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 8},
												},
												[]any{alSym("store"), alSym("i64"), alSym("op"), 0, []any{alSym("or"), alSym("np"), 1}},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("cur")},
													0,
													[]any{alSym("or"), alSym("np"), alSym("tg")},
												},
												[]any{alSym("set!"), alSym("to_p"), []any{alSym("ptr+"), alSym("to_p"), 24}},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("sbin_tab"), 0},
											[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 2}, []any{alSym("=="), alSym("tg"), 5}},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("hdr"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 4}, 0},
													[]any{alSym("=="), []any{alSym("and"), alSym("hdr"), 248}, 144},
												},
												[]any{
													alSym("call-void"),
													"rt_w1s_sbin_mark_in",
													alSym("sbin_tab"),
													[]any{alSym("-"), alSym("obj"), 16},
												},
											},
										},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 8}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("to_slot")},
					0,
					[]any{alSym("ptr->i64"), alSym("to_p")},
				},
			},
		},
	}
}

// Part 12 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: `rt_w1s_gc_scan_major_fast` and its `rt_w1s_gc_scan_major_loop` driver.
// local
func xaAirRtW1sGcArenaRoutinesPart12() any {
	return xaAirRtW1sRtW1sGcScanMajorLoopForms()
}

// Assembles the gc-arena-routines Alien-S v2 routine bundle by appending its 12 decomposed parts.
func xaAirRtW1sGcArenaRoutines() any {
	return append(
		xaAirRtW1sGcArenaRoutinesPart01(),
		xaAirRtW1sGcArenaRoutinesPart02(),
		xaAirRtW1sGcArenaRoutinesPart03(),
		xaAirRtW1sGcArenaRoutinesPart04(),
		xaAirRtW1sGcArenaRoutinesPart05(),
		xaAirRtW1sGcArenaRoutinesPart06(),
		xaAirRtW1sGcArenaRoutinesPart07(),
		xaAirRtW1sGcArenaRoutinesPart08(),
		xaAirRtW1sSbinRoutines(),
		xaAirRtW1sSlabPoolPart1(),
		xaAirRtW1sSlabPoolPart2(),
		xaAirRtW1sLosRoutines(),
		xaAirRtW1sOldSizingRoutines(),
		append(xaAirRtW1sGcFutureRelease(), xaAirRtW1sMaxHeapRoutines()),
		xaAirRtW1sGcArenaRoutinesPart09(),
		xaAirRtW1sGcArenaRoutinesPart10(),
		xaAirRtW1sGcArenaRoutinesPart11(),
		xaAirRtW1sGcArenaRoutinesPart12(),
		xaAirRtW1sGcArenaRoutinesB(),
	)
}

// Returns the adaptive main-nursery routines: once the init prefix retires (rt_w1s_promote_init_prefix) the main
// thread allocates in a soft prefix [ns, ns + soft) of its nursery that minor collections grow toward nursery-size
// when they find enough survivors or stack roots, so a program that allocates little keeps a small resident set.
func xaAirRtW1sNurseryRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_nursery_soft0",
			[]any{[]any{alSym("nsz"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("mcap"), alSym("i64"), []any{alSym("call"), "rt_w1s_max_heap_cap"}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("mcap"), 0},
						[]any{alSym("u<"), alSym("mcap"), alSym("nsz")},
					},
					[]any{alSym("ret"), alSym("mcap")},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("u<"), alSym("nsz"), 1048576},
					[]any{alSym("!="), []any{alSym("call"), "rt_w1s_compile_run_p"}, 0},
				},
				[]any{alSym("ret"), alSym("nsz")},
			},
			[]any{alSym("ret"), 1048576},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_nursery_next_end",
			[]any{
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("ne"), alSym("i64")},
				[]any{alSym("surv"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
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
					[]any{alSym("mcap"), alSym("i64"), []any{alSym("call"), "rt_w1s_max_heap_cap"}},
					[]any{alSym("nsz0"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-size")}},
					[]any{
						alSym("nsz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("mcap"), 0},
								[]any{alSym("u<"), alSym("mcap"), alSym("nsz0")},
							},
							alSym("mcap"),
							alSym("nsz0"),
						},
					},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("-"), alSym("ne"), alSym("ns")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("rb"), 0},
						[]any{alSym("!="), alSym("ns"), alSym("rb")},
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("u>="), alSym("cur"), alSym("nsz")},
					},
					[]any{alSym("tailcall"), "rt_w1s_nursery_soft_end", alSym("ns"), alSym("ne")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("top"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_cli_argv"}},
								0,
							},
						},
						[]any{alSym("fp"), alSym("i64"), []any{alSym("fp-get")}},
						[]any{
							alSym("s0"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("u<"), alSym("nsz"), 1048576}, alSym("nsz"), 1048576},
						},
						[]any{
							alSym("work"),
							alSym("i64"),
							[]any{
								alSym("+"),
								alSym("surv"),
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("top"), alSym("fp")},
									[]any{alSym("shr"), []any{alSym("-"), alSym("top"), alSym("fp")}, 3},
									0,
								},
							},
						},
						[]any{
							alSym("nxt"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("u>="), []any{alSym("*"), alSym("work"), 6}, alSym("cur")},
								alSym("nsz"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("u>="), []any{alSym("shl"), alSym("work"), 4}, alSym("cur")},
										[]any{alSym("u>="), []any{alSym("tc-load"), alSym("gc-bytes-live")}, alSym("cur")},
									},
									[]any{alSym("shl"), alSym("cur"), 1},
									alSym("cur"),
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("nxt"), alSym("nsz")},
						[]any{alSym("set!"), alSym("nxt"), alSym("nsz")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u<"), alSym("cur"), alSym("s0")},
							[]any{alSym("u<"), alSym("nxt"), alSym("nsz")},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_w2s_thp_advise",
								[]any{alSym("+"), alSym("ns"), alSym("cur")},
								[]any{
									alSym("and"),
									[]any{alSym("+"), []any{alSym("+"), alSym("ns"), alSym("s0")}, 2097151},
									-2097152,
								},
								15,
							},
							[]any{alSym("ret"), []any{alSym("+"), alSym("ns"), alSym("s0")}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("nxt"), alSym("cur")},
						[]any{
							alSym("call-void"),
							"rt_w1s_nursery_grow_pf",
							[]any{alSym("+"), alSym("ns"), alSym("cur")},
							[]any{alSym("+"), alSym("ns"), alSym("nxt")},
						},
					},
					[]any{alSym("ret"), []any{alSym("+"), alSym("ns"), alSym("nxt")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_nursery_lift",
			[]any{[]any{alSym("need"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
					[]any{alSym("mcap"), alSym("i64"), []any{alSym("call"), "rt_w1s_max_heap_cap"}},
					[]any{alSym("nsz0"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-size")}},
					[]any{
						alSym("nsz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("mcap"), 0},
								[]any{alSym("u<"), alSym("mcap"), alSym("nsz0")},
							},
							alSym("mcap"),
							alSym("nsz0"),
						},
					},
					[]any{alSym("full"), alSym("i64"), []any{alSym("+"), alSym("ns"), alSym("nsz")}},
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
					[]any{alSym("tgt"), alSym("i64"), []any{alSym("-"), alSym("ne"), alSym("ns")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("rb"), 0},
						[]any{alSym("!="), alSym("ns"), alSym("rb")},
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("!="), []any{alSym("hl-get")}, alSym("ne")},
						[]any{alSym("u>="), alSym("ne"), alSym("full")},
						[]any{alSym("u<="), alSym("need"), alSym("ne")},
						[]any{alSym("u>"), alSym("need"), alSym("full")},
						[]any{alSym("=="), alSym("tgt"), 0},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), []any{alSym("+"), alSym("ns"), alSym("tgt")}, alSym("need")},
					[]any{alSym("set!"), alSym("tgt"), []any{alSym("shl"), alSym("tgt"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("tgt"), alSym("nsz")},
					[]any{alSym("set!"), alSym("tgt"), alSym("nsz")},
				},
				[]any{alSym("tc-store"), alSym("nursery-end"), []any{alSym("+"), alSym("ns"), alSym("tgt")}},
				[]any{alSym("hl-set"), []any{alSym("+"), alSym("ns"), alSym("tgt")}},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_nursery_unsoft",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
					[]any{
						alSym("full"),
						alSym("i64"),
						[]any{alSym("+"), alSym("ns"), []any{alSym("tc-load"), alSym("nursery-size")}},
					},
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
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("rb"), 0},
						[]any{alSym("=="), alSym("ns"), alSym("rb")},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("=="), []any{alSym("hl-get")}, alSym("ne")},
						[]any{alSym("u<"), alSym("ne"), alSym("full")},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("tc-store"), alSym("nursery-end"), alSym("full")},
						[]any{alSym("hl-set"), alSym("full")},
					},
				},
				[]any{alSym("ret"), []any{alSym("hl-get")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_nursery_grow_pf",
			[]any{[]any{alSym("lo"), alSym("i64")}, []any{alSym("hi"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tcb"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u<"), alSym("hi"), []any{alSym("+"), alSym("lo"), 4194304}},
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcb"), 176}},
								0,
							},
							0,
						},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_opt_sbworker"}},
								0,
							},
							0,
						},
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("non-main")}, 0},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcb"), 123000}},
								0,
							},
							0,
						},
					},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("call"), "rt_w1s_env_flag1", []any{alSym("data"), "rt_d_w1s_env_noprefault"}, 18},
					0,
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("end"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("u<"), []any{alSym("+"), alSym("lo"), 67108864}, alSym("hi")},
							[]any{alSym("+"), alSym("lo"), 67108864},
							alSym("hi"),
						},
					},
					[]any{
						alSym("_pid"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1s_helper_spawn", 1, alSym("lo"), alSym("end")},
					},
				},
				[]any{alSym("ret")},
			},
		},
	}
}

// Opt-in hard old-gen heap cap helpers (compile-time `--gc-max-heap` baked constant + `ALIEN_MAX_HEAP=<bytes>` env).
// local
func xaAirRtW1sMaxHeapRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_baked_max_heap",
			[]any{[]any{alSym("probe"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("m"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("probe"), 1},
							744023336510881794,
							744023336510881793,
						},
					},
					[]any{alSym("raw"), alSym("i64"), []any{alSym("and"), alSym("m"), 4294967295}},
				},
				[]any{alSym("if"), []any{alSym("u>"), alSym("raw"), 1048576}, []any{alSym("ret"), 0}},
				[]any{alSym("ret"), []any{alSym("shl"), alSym("raw"), 12}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_env_max_heap",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("envp"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_cli_envp"}},
							0,
						},
					},
					[]any{alSym("idx"), alSym("i64"), 0},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("envp"), 0}, []any{alSym("ret"), -1}},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ent"),
								alSym("i64"),
								[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("envp")}, alSym("idx"), 8, 0},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("ent"), 0}, []any{alSym("ret"), -1}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ent")}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 0}},
										65,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 1}},
										76,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 2}},
										73,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 3}},
										69,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 4}},
										78,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 5}},
										95,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 6}},
										77,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 7}},
										65,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 8}},
										88,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 9}},
										95,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 10}},
										72,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 11}},
										69,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 12}},
										65,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 13}},
										80,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 14}},
										61,
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("k"), alSym("i64"), 15},
										[]any{alSym("v"), alSym("i64"), 0},
										[]any{alSym("ndig"), alSym("i64"), 0},
									},
									[]any{
										alSym("while"),
										[]any{alSym("=="), 1, 1},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("ch"),
													alSym("i64"),
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), alSym("k")}},
												},
											},
											[]any{alSym("if"), []any{alSym("=="), alSym("ch"), 0}, []any{alSym("break")}},
											[]any{
												alSym("if"),
												[]any{alSym("or"), []any{alSym("<"), alSym("ch"), 48}, []any{alSym(">"), alSym("ch"), 57}},
												[]any{alSym("progn"), []any{alSym("set!"), alSym("ndig"), 0}, []any{alSym("break")}},
											},
											[]any{alSym("set!"), alSym("ndig"), []any{alSym("+"), alSym("ndig"), 1}},
											[]any{
												alSym("if"),
												[]any{alSym("u<"), alSym("v"), 4294967296},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("nv"),
															alSym("i64"),
															[]any{
																alSym("+"),
																[]any{alSym("+"), []any{alSym("shl"), alSym("v"), 3}, []any{alSym("shl"), alSym("v"), 1}},
																[]any{alSym("-"), alSym("ch"), 48},
															},
														},
													},
													[]any{
														alSym("set!"),
														alSym("v"),
														[]any{alSym("if"), []any{alSym("u>"), alSym("nv"), 4294967296}, 4294967296, alSym("nv")},
													},
												},
											},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("ndig"), 0},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("v"), 0},
											[]any{alSym("ret"), 0},
											[]any{
												alSym("let*"),
												[]any{
													[]any{
														alSym("v0"),
														alSym("i64"),
														[]any{alSym("if"), []any{alSym("u<"), alSym("v"), 65536}, 65536, alSym("v")},
													},
													[]any{
														alSym("v1"),
														alSym("i64"),
														[]any{
															alSym("if"),
															[]any{alSym("=="), []any{alSym("arch-id")}, 1},
															[]any{alSym("and"), []any{alSym("+"), alSym("v0"), 16383}, -16384},
															[]any{alSym("and"), []any{alSym("+"), alSym("v0"), 4095}, -4096},
														},
													},
												},
												[]any{
													alSym("ret"),
													[]any{alSym("if"), []any{alSym("u>"), alSym("v1"), 4294967296}, 4294967296, alSym("v1")},
												},
											},
										},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("idx"), 1}},
					},
				},
				[]any{alSym("ret"), -1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_max_heap_cap",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("tc"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cached"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70128}},
								0,
							},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("cached"), 0}, []any{alSym("ret"), 0}},
					[]any{alSym("if"), []any{alSym(">"), alSym("cached"), 0}, []any{alSym("ret"), alSym("cached")}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ev"), alSym("i64"), []any{alSym("call"), "rt_w1s_env_max_heap"}},
							[]any{
								alSym("cap"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("ev"), 0},
									alSym("ev"),
									[]any{alSym("call"), "rt_w1s_baked_max_heap", alSym("tc")},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70128}},
							0,
							[]any{alSym("if"), []any{alSym(">"), alSym("cap"), 0}, alSym("cap"), -1},
						},
						[]any{alSym("ret"), alSym("cap")},
					},
				},
			},
		},
	}
}

