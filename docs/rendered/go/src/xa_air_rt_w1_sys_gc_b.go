// [Alien pure view (go) | 56 fns, 0 structs | 0 effectful]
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
func alList(xs ...any) []any { return xs }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }

// Single-slot nursery copy helper for `rt_w1s_gc_scan_minor_loop` (zero spills).
// local
func xaAirRtW1sGcMinorSlotLocal(ovExpr any, dstBase any, dstOff any) any {
	return []any{
		alSym("let"),
		[]any{[]any{alSym("ov"), alSym("i64"), ovExpr}},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("u<"), []any{alSym("-"), alSym("ov"), alSym("ns")}, alSym("tagged_span")},
				[]any{alSym("u<"), []any{alSym("-"), []any{alSym("and"), alSym("ov"), 7}, 1}, 6},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("ov"), 7}},
					[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("and"), alSym("ov"), -8}}},
					[]any{alSym("chdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 0}},
				},
				xaAirRtW1sGcCopySlot(alSym("op"), alSym("chdr"), alSym("tg"), dstBase, dstOff, nil),
			},
		},
	}
}

// Pair (hdr == 6152) branch of `rt_w1s_gc_scan_minor_loop`: zero-spill 2x-MLP across car/cdr (3 copy-slot bodies).
// local
func xaAirRtW1sRtW1sGcScanMinorLoopPairScan() any {
	return []any{
		alSym("let"),
		[]any{
			[]any{alSym("ps"), alSym("i64"), alSym("scan")},
			[]any{
				alSym("ov0"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 8},
			},
			[]any{
				alSym("ov1"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 16},
			},
		},
		[]any{alSym("set!"), alSym("scan"), []any{alSym("+"), alSym("scan"), 24}},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("u<"), []any{alSym("-"), alSym("ov0"), alSym("ns")}, alSym("tagged_span")},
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
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("u<"), []any{alSym("-"), alSym("ov1"), alSym("ns")}, alSym("tagged_span")},
						[]any{alSym("u<"), []any{alSym("-"), []any{alSym("and"), alSym("ov1"), 7}, 1}, 6},
					},
					[]any{
						alSym("set!"),
						alSym("chdr1"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("and"), alSym("ov1"), -8}},
							0,
						},
					},
				},
				xaAirRtW1sGcCopySlot(alSym("op0"), alSym("chdr0"), alSym("tg0"), alSym("ps"), 8, nil),
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("chdr1"), 0},
					[]any{
						alSym("let"),
						[]any{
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
						xaAirRtW1sGcCopySlot(alSym("op1"), alSym("chdr1"), alSym("tg1"), alSym("ps"), 16, nil),
					},
				},
			},
			xaAirRtW1sGcMinorSlotLocal(alSym("ov1"), alSym("ps"), 16),
		},
	}
}

// Generic (hdr != 6152) branch of `rt_w1s_gc_scan_minor_loop`: zero-spill 1-slot loop with fast paths for strings (16),
// HAMT nodes (232), maps (168, root at +16), vectors (104), and closures (32).
// local
func xaAirRtW1sRtW1sGcScanMinorLoopGenericScan() any {
	return []any{
		alSym("let"),
		[]any{
			[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
			[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
			[]any{alSym("sb"), alSym("i64"), 0},
			[]any{alSym("se"), alSym("i64"), 0},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 16},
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
							[]any{alSym("set!"), alSym("scan"), []any{alSym("+"), alSym("scan"), alSym("totb")}},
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
		[]any{alSym("set!"), alSym("scan"), []any{alSym("+"), alSym("scan"), alSym("totb")}},
		[]any{
			alSym("while"),
			[]any{alSym("u<"), alSym("sb"), alSym("se")},
			xaAirRtW1sGcMinorSlotLocal(
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 0},
				alSym("sb"),
				0,
			),
			[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("sb"), 8}},
		},
	}
}

// Builds compact single-body minor-GC remset scanner `rt_w1s_gc_scan_remset_minor`, pausing on bit-0 entries.
// local
func xaAirRtW1sGcScanRemsetMinorForm() any {
	return []any{
		alSym("routine"),
		"rt_w1s_gc_scan_remset_minor",
		[]any{
			[]any{alSym("rbuf"), alSym("i64")},
			[]any{alSym("ri_in"), alSym("i64")},
			[]any{alSym("rcnt"), alSym("i64")},
			[]any{alSym("ns"), alSym("i64")},
			[]any{alSym("nsz"), alSym("i64")},
			[]any{alSym("to_slot"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("ri"), alSym("i64"), alSym("ri_in")},
				[]any{
					alSym("tagged_span"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("+"), alSym("nsz"), 7}, -8},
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
				[]any{alSym("<"), alSym("ri"), alSym("rcnt")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("slot_addr"),
							alSym("i64"),
							[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rbuf")}, alSym("ri"), 8, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("slot_addr"), 1}, 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("to_slot")},
								0,
								[]any{alSym("ptr->i64"), alSym("to_p")},
							},
							[]any{alSym("ret"), alSym("ri")},
						},
					},
					xaAirRtW1sGcMinorSlotLocal(
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot_addr")}, 0},
						alSym("slot_addr"),
						0,
					),
					[]any{alSym("set!"), alSym("ri"), []any{alSym("+"), alSym("ri"), 1}},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("to_slot")},
				0,
				[]any{alSym("ptr->i64"), alSym("to_p")},
			},
			[]any{alSym("ret"), alSym("ri")},
		},
	}
}

// Rebuilds the call-free leaf `rt_w1s_gc_scan_minor_loop` routine from zero-spill pair and generic branches.
// local
func xaAirRtW1sRtW1sGcScanMinorLoopForm() any {
	return []any{
		alSym("routine"),
		"rt_w1s_gc_scan_minor_loop",
		[]any{
			[]any{alSym("scan_s"), alSym("i64")},
			[]any{alSym("to_p_in"), alSym("i64")},
			[]any{alSym("ns"), alSym("i64")},
			[]any{alSym("nsz"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("scan"), alSym("i64"), alSym("scan_s")},
				[]any{alSym("to_p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("to_p_in")}},
				[]any{
					alSym("tagged_span"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("+"), alSym("nsz"), 7}, -8},
				},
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
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("hdr"), 6152},
						xaAirRtW1sRtW1sGcScanMinorLoopGenericScan(),
						xaAirRtW1sRtW1sGcScanMinorLoopPairScan(),
					},
				},
			},
			[]any{alSym("ret"), []any{alSym("ptr->i64"), alSym("to_p")}},
		},
	}
}

// Piece 1 of the oversized `rt_gc_run` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-gc-run-form.
// local
func xaAirRtW1sRtGcRunPiece1() any {
	return []any{[]any{alSym("attrs"), alSym("noguard")}}
}

// Piece 2 of the oversized `rt_gc_run` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-gc-run-form-for; constructs the top-level `(let* ...)` with same-shard sub-helpers for the Path A/B/C bodies so each `def-` stays <= 140 LOC.
// local
func xaAirRtW1sRtGcRunPiece2(acrPoolP any) any {
	return []any{
		alCons(alSym("let*"), alCons(append(
			[]any{
				[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
				[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
				[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
				[]any{alSym("sz0"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-size")}},
				[]any{
					alSym("nsz"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sz0"), 0},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("ne"), alSym("ns")},
							[]any{alSym("-"), alSym("ne"), alSym("ns")},
							65536,
						},
						alSym("sz0"),
					},
				},
				[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
				[]any{
					alSym("used_n"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("ns"), 0},
							[]any{alSym("u>="), alSym("cur_hp"), alSym("ns")},
						},
						[]any{alSym("-"), alSym("cur_hp"), alSym("ns")},
						0,
					},
				},
				[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
				[]any{alSym("oe"), alSym("i64"), []any{alSym("tc-load"), alSym("old-end")}},
				[]any{alSym("ob"), alSym("i64"), []any{alSym("tc-load"), alSym("old-bump")}},
				[]any{alSym("alt_s"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-start")}},
				[]any{alSym("alt_e"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-end")}},
				[]any{alSym("maj_req"), alSym("i64"), []any{alSym("tc-load"), alSym("is-major")}},
			},
			func() any {
				if alTruthy(acrPoolP) {
					return []any{
						[]any{
							alSym("want_sz"),
							alSym("i64"),
							[]any{
								alSym("if"),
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
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 123000}},
									0,
								},
								0,
							},
						},
					}
				} else {
					return nil
				}
			}(),
		), append(
			xaAirRtW1sRtGcRunPreambleStmts(acrPoolP),
			[]any{
				xaAirRtW1sRtGcRunPathAForm(),
				xaAirRtW1sRtGcRunPathBForm(acrPoolP),
				xaAirRtW1sRtGcRunPathCForm(acrPoolP),
			},
		))),
	}
}

// Initial old-gen lazy creation statement for `rt_gc_run`; when acr-pool-p is truthy, draws from rt_acr_old_alloc and clears TC+184.
// local
func xaAirRtW1sRtGcRunInitOldStmt(acrPoolP any) any {
	if alTruthy(acrPoolP) {
		return []any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("=="), alSym("os"), 0},
				[]any{alSym("!="), alSym("ns"), 0},
				[]any{alSym("=="), alSym("maj_req"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("init0"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{alSym("u>="), alSym("nsz"), 1048576},
							},
							[]any{alSym("shl"), alSym("nsz"), 1},
							[]any{alSym("if"), []any{alSym("u<"), alSym("nsz"), 65536}, 65536, alSym("nsz")},
						},
					},
					[]any{alSym("mcap"), alSym("i64"), []any{alSym("call"), "rt_w1s_max_heap_cap"}},
					[]any{
						alSym("init_osz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("mcap"), 0},
								[]any{alSym("u>"), alSym("init0"), alSym("mcap")},
							},
							alSym("mcap"),
							alSym("init0"),
						},
					},
					[]any{alSym("m"), alSym("i64"), []any{alSym("call"), "rt_acr_old_alloc", alSym("init_osz")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
					[]any{
						alSym("progn"),
						[]any{alSym("tc-store"), alSym("is-major"), 0},
						[]any{alSym("call-void"), "rt_gc_oom"},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("tc-store"), alSym("old-start"), alSym("m")},
				[]any{alSym("tc-store"), alSym("old-bump"), alSym("m")},
				[]any{alSym("tc-store"), alSym("old-end"), []any{alSym("+"), alSym("m"), alSym("init_osz")}},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 184}},
					0,
					0,
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("semi-size")}, 0},
					[]any{alSym("tc-store"), alSym("semi-size"), alSym("init_osz")},
				},
				[]any{alSym("set!"), alSym("os"), alSym("m")},
				[]any{alSym("set!"), alSym("ob"), alSym("m")},
				[]any{alSym("set!"), alSym("oe"), []any{alSym("+"), alSym("m"), alSym("init_osz")}},
			},
		}
	} else {
		return []any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("=="), alSym("os"), 0},
				[]any{alSym("!="), alSym("ns"), 0},
				[]any{alSym("=="), alSym("maj_req"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("init0"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{alSym("u>="), alSym("nsz"), 1048576},
							},
							[]any{alSym("shl"), alSym("nsz"), 1},
							[]any{alSym("if"), []any{alSym("u<"), alSym("nsz"), 65536}, 65536, alSym("nsz")},
						},
					},
					[]any{alSym("mcap"), alSym("i64"), []any{alSym("call"), "rt_w1s_max_heap_cap"}},
					[]any{
						alSym("init_osz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("mcap"), 0},
								[]any{alSym("u>"), alSym("init0"), alSym("mcap")},
							},
							alSym("mcap"),
							alSym("init0"),
						},
					},
					[]any{
						alSym("m"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("mmap"), 0, alSym("init_osz"), 3, 34, -1, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
					[]any{
						alSym("progn"),
						[]any{alSym("tc-store"), alSym("is-major"), 0},
						[]any{alSym("call-void"), "rt_gc_oom"},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("tc-store"), alSym("old-start"), alSym("m")},
				[]any{alSym("tc-store"), alSym("old-bump"), alSym("m")},
				[]any{alSym("tc-store"), alSym("old-end"), []any{alSym("+"), alSym("m"), alSym("init_osz")}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("semi-size")}, 0},
					[]any{alSym("tc-store"), alSym("semi-size"), alSym("init_osz")},
				},
				[]any{alSym("set!"), alSym("os"), alSym("m")},
				[]any{alSym("set!"), alSym("ob"), alSym("m")},
				[]any{alSym("set!"), alSym("oe"), []any{alSym("+"), alSym("m"), alSym("init_osz")}},
			},
		}
	}
}

// Pooled transient arena-nursery borrow expression for `rt_acr_gc_run`: when `rt_acr_nursery_grow` cannot grow
// inside `with-arena` because `acr_nur_budget` is full, borrow a warm power-of-2 slab (64 KiB..256 KiB) from
// `rt_acr_old_alloc`, track it in `acr_nur_grown`, and mark `TC+122992` bit 62 so `rt_arena_exit` returns it.
// local
func xaAirRtW1sAcrBorrowArenaForm(reqExpr any) any {
	return alQuasiquote(alList(alSym("if"), alList(alSym("and"), alList(alSym(">"), alList(alSym("tc-load"), alSym("arena-depth")), 0), alList(alSym("!="), alUnquote(reqExpr), 0), alList(alSym("u<="), alUnquote(reqExpr), 131072), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 122904)), 0), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_slab_enabled")), 0), 0), alList(alSym("or"), alList(alSym("=="), alList(alSym("tc-load"), alSym("sandbox")), 0), alList(alSym("=="), alList(alSym("tc-load"), alSym("sandbox")), 3))), alList(alSym("let*"), alList(alList(alSym("pol"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_nursery_max")), 0)), alList(alSym("cap"), alSym("i64"), alList(alSym("if"), alList(alSym("<"), alSym("pol"), 0), alList(alSym("-"), 0, alSym("pol")), alSym("pol"))), alList(alSym("act"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 122888)), 0)), alList(alSym("stk"), alSym("i64"), alList(alSym("if"), alList(alSym("=="), alSym("act"), 0), 0, alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 40))), alList(alSym("target"), alSym("i64"), alList(alSym("if"), alList(alSym("u<="), alUnquote(reqExpr), 49152), 65536, alList(alSym("if"), alList(alSym("u<="), alUnquote(reqExpr), 98304), 131072, 262144)))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("stk"), 0), alList(alSym("u>"), alSym("target"), alSym("nsz")), alList(alSym("u<="), alSym("target"), alSym("cap"))), alList(alSym("let"), alList(alList(alSym("mem"), alSym("i64"), alList(alSym("call"), "rt_acr_old_alloc", alSym("target")))), alList(alSym("if"), alList(alSym("and"), alList(alSym(">"), alSym("mem"), 0), alList(alSym("u<="), alSym("mem"), -4096)), alList(alSym("let*"), alList(alList(alSym("cns"), alSym("i64"), alList(alSym("+"), alList(alSym("+"), alSym("stk"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 48)), 3456)), alList(alSym("held"), alSym("i64"), alList(alSym("if"), alList(alSym("=="), alSym("ns"), alSym("cns")), 0, alSym("nsz")))), alList(alSym("if"), alList(alSym("!="), alSym("held"), 0), alList(alSym("if"), alList(alSym("and"), alList(alSym("u>="), alSym("nsz"), 65536), alList(alSym("u<="), alSym("nsz"), 2097152), alList(alSym("=="), alList(alSym("and"), alSym("nsz"), alList(alSym("-"), alSym("nsz"), 1)), 0)), alList(alSym("call-void"), "rt_acr_old_free", alSym("ns"), alSym("nsz"), alSym("nsz")), alList(alSym("sys-void"), alSym("munmap"), alSym("ns"), alSym("nsz")))), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_nur_grown")), 0, alList(alSym("-"), alSym("target"), alSym("held"))), alList(alSym("tc-store"), alSym("nursery-start"), alSym("mem")), alList(alSym("tc-store"), alSym("nursery-end"), alList(alSym("+"), alSym("mem"), alSym("target"))), alList(alSym("tc-store"), alSym("nursery-size"), alSym("target")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 122992)), 0, alList(alSym("or"), alSym("cap"), 4611686018427387904)), alList(alSym("set!"), alSym("ns"), alSym("mem")), alList(alSym("set!"), alSym("ne"), alList(alSym("+"), alSym("mem"), alSym("target"))))))))))
}

// Pooled transient arena-nursery return expression for `rt_acr_gc_run`: restores the in-slot slab nursery `cns`,
// decrements `acr_nur_grown`, resets `TC+122992`, and returns the emptied slab to `rt_acr_old_free`.
// local
func xaAirRtW1sAcrReturnArenaForm() any {
	return []any{
		alSym("if"),
		[]any{
			alSym("and"),
			[]any{alSym("=="), alSym("want_sz"), -1},
			[]any{alSym("!="), alSym("ns"), 0},
			[]any{alSym("=="), alSym("alt_s"), 0},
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
				alSym("!="),
				[]any{
					alSym("load-acq"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_enabled"}},
					0,
				},
				0,
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("act"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
						0,
					},
				},
				[]any{
					alSym("stk"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("act"), 0},
						0,
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 40},
					},
				},
				[]any{
					alSym("base_nsz"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nursery_bytes"}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("stk"), 0},
					[]any{alSym("u>"), alSym("nsz"), alSym("base_nsz")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cns"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									alSym("stk"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 48},
								},
								3456,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("ns"), alSym("cns")},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("old_ns"), alSym("i64"), alSym("ns")},
								[]any{alSym("old_nsz"), alSym("i64"), alSym("nsz")},
								[]any{
									alSym("pol"),
									alSym("i64"),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nursery_max"}},
										0,
									},
								},
							},
							[]any{
								alSym("xadd"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_grown"}},
								0,
								[]any{alSym("-"), 0, alSym("old_nsz")},
							},
							[]any{alSym("tc-store"), alSym("nursery-start"), alSym("cns")},
							[]any{
								alSym("tc-store"),
								alSym("nursery-end"),
								[]any{alSym("+"), alSym("cns"), alSym("base_nsz")},
							},
							[]any{alSym("tc-store"), alSym("nursery-size"), alSym("base_nsz")},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122992}},
								0,
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("pol"), 0},
									[]any{alSym("-"), 0, alSym("pol")},
									alSym("pol"),
								},
							},
							[]any{alSym("set!"), alSym("ns"), alSym("cns")},
							[]any{alSym("set!"), alSym("ne"), []any{alSym("+"), alSym("cns"), alSym("base_nsz")}},
							[]any{alSym("set!"), alSym("nsz"), alSym("base_nsz")},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("u>="), alSym("old_nsz"), 65536},
									[]any{alSym("u<="), alSym("old_nsz"), 2097152},
									[]any{
										alSym("=="),
										[]any{alSym("and"), alSym("old_nsz"), []any{alSym("-"), alSym("old_nsz"), 1}},
										0,
									},
								},
								[]any{
									alSym("call-void"),
									"rt_acr_old_free",
									alSym("old_ns"),
									alSym("old_nsz"),
									alSym("old_nsz"),
								},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("old_ns"), alSym("old_nsz")},
							},
						},
					},
				},
			},
		},
	}
}

// Preamble statements of `rt_gc_run` body: consume the pending major-GC request, clear any ACR medium-alloc hint
// (growing an empty nursery in O(1) without allocating old-gen, or borrowing/returning a pooled transient arena
// nursery under budget pressure), drop a stale ring spare, re-check escalation triggers, bump gc-bytes-alloc, and
// lazily initialize the 2-gen old-gen on the first GC.
// local
func xaAirRtW1sRtGcRunPreambleStmts(acrPoolP any) any {
	return append(
		func() any { if alTruthy(acrPoolP) { return alQuasiquote(alList(alList(alSym("if"), alList(alSym("!="), alSym("want_sz"), 0), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 123000)), 0, 0), alList(alSym("if"), alList(alSym("=="), alSym("want_sz"), -1), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 122992)), 0, alList(alSym("and"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 122992)), 0), 1048575)), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alSym("maj_req"), 0), alList(alSym("=="), alSym("used_n"), 0), alList(alSym("=="), alList(alSym("tc-load"), alSym("remset-count")), 0)), alList(alSym("progn"), alUnquote(xaAirRtW1sAcrReturnArenaForm()), alList(alSym("hp-set"), alSym("ns")), alList(alSym("hl-set"), alSym("ne")), alList(alSym("call-void"), "rt_w1s_sync_arenas", alSym("tc"), alSym("ns")), alList(alSym("ret")))))), alList(alSym("if"), alList(alSym("and"), alList(alSym(">"), alSym("want_sz"), 0), alList(alSym("!="), alSym("ns"), 0), alList(alSym("=="), alSym("maj_req"), 0), alList(alSym("=="), alSym("used_n"), 0), alList(alSym("=="), alList(alSym("tc-load"), alSym("remset-count")), 0), alList(alSym("=="), alSym("alt_s"), 0), alList(alSym("u>="), alSym("nsz"), 16384), alList(alSym("u>="), alSym("want_sz"), alList(alSym("shr"), alSym("nsz"), 1)), alList(alSym("u<="), alSym("want_sz"), 131072)), alList(alSym("let*"), alList(alList(alSym("gw"), alSym("i64"), alList(alSym("if"), alList(alSym("and"), alList(alSym(">"), alList(alSym("tc-load"), alSym("arena-depth")), 0), alList(alSym("u>="), alSym("want_sz"), 16384)), alList(alSym("if"), alList(alSym("u<="), alSym("want_sz"), 49152), 24576, alList(alSym("if"), alList(alSym("u<="), alSym("want_sz"), 98304), 49152, alSym("want_sz"))), alSym("want_sz"))), alList(alSym("tgt"), alSym("i64"), alList(alSym("if"), alList(alSym("u<="), alSym("want_sz"), 49152), 65536, alList(alSym("if"), alList(alSym("u<="), alSym("want_sz"), 98304), 131072, 262144))), alList(alSym("storm"), alSym("i64"), alList(alSym("if"), alList(alSym("and"), alList(alSym(">"), alList(alSym("tc-load"), alSym("arena-depth")), 0), alList(alSym(">"), alList(alSym("*"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_live_actors")), 0), alSym("tgt")), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_nur_budget")), 0))), 1, 0)), alList(alSym("next"), alSym("i64"), alList(alSym("if"), alList(alSym("!="), alSym("storm"), 0), 0, alList(alSym("call"), "rt_acr_nursery_grow", alSym("ns"), alSym("nsz"), alSym("gw"), 0)))), alList(alSym("if"), alList(alSym("!="), alSym("next"), 0), alList(alSym("let"), alList(alList(alSym("nne"), alSym("i64"), alList(alSym("tc-load"), alSym("nursery-end")))), alList(alSym("tc-store"), alSym("gc-minor-cnt"), alList(alSym("+"), alList(alSym("tc-load"), alSym("gc-minor-cnt")), 1)), alList(alSym("hp-set"), alSym("next")), alList(alSym("hl-set"), alSym("nne")), alList(alSym("call-void"), "rt_w1s_sync_arenas", alSym("tc"), alSym("next")), alList(alSym("ret"))), alList(alSym("progn"), alUnquote(xaAirRtW1sAcrBorrowArenaForm(alSym("want_sz"))), alList(alSym("if"), alList(alSym("!="), alSym("ns"), alList(alSym("tc-load"), alSym("nursery-start"))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 122992)), 0, alSym("nsz")), alList(alSym("if"), alList(alSym("u>"), alList(alSym("tc-load"), alSym("nursery-size")), alSym("nsz")), alList(alSym("progn"), alList(alSym("tc-store"), alSym("gc-minor-cnt"), alList(alSym("+"), alList(alSym("tc-load"), alSym("gc-minor-cnt")), 1)), alList(alSym("hp-set"), alSym("ns")), alList(alSym("hl-set"), alSym("ne")), alList(alSym("call-void"), "rt_w1s_sync_arenas", alSym("tc"), alSym("ns"))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 122992)), 0, alSym("nsz")))), alList(alSym("ret")))))))))) }; return nil }(),
		[]any{
			[]any{alSym("tc-store"), alSym("is-major"), 0},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), []any{alSym("and"), alSym("alt_s"), 1}, 0},
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("os"), 0},
						[]any{alSym("=="), []any{alSym("call"), "rt_w1s_ring_ok", alSym("ns")}, 0},
					},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_w1s_ring_leave", alSym("os"), alSym("oe")},
					[]any{alSym("set!"), alSym("alt_s"), 0},
					[]any{alSym("set!"), alSym("alt_e"), 0},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("maj_req"), 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
								0,
							},
							0,
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sb_bytes"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69704}},
										0,
									},
								},
								[]any{
									alSym("sb_cnt"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69712}},
										0,
									},
								},
								[]any{
									alSym("old_live"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("os"), 0},
											[]any{alSym("u>"), alSym("ob"), alSym("os")},
										},
										[]any{alSym("-"), alSym("ob"), alSym("os")},
										0,
									},
								},
								[]any{alSym("half_old"), alSym("i64"), []any{alSym("shr"), alSym("old_live"), 1}},
								[]any{
									alSym("t0"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("u>"), alSym("nsz"), 16777216}, alSym("nsz"), 16777216},
								},
								[]any{
									alSym("sb_thresh"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("u>"), alSym("half_old"), alSym("t0")},
										alSym("half_old"),
										alSym("t0"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("u>="), alSym("sb_bytes"), alSym("sb_thresh")},
									[]any{alSym("u>="), alSym("sb_cnt"), 128},
								},
								[]any{alSym("set!"), alSym("maj_req"), 1},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ftab"),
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
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("maj_req"), 0},
								[]any{alSym("!="), alSym("ftab"), 0},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("flen"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ftab")}, 8},
									},
									[]any{
										alSym("fhd"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ftab")}, 24},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("and"),
											[]any{alSym(">="), alSym("flen"), 64},
											[]any{alSym(">="), alSym("flen"), []any{alSym("shl"), []any{alSym("shr"), alSym("fhd"), 32}, 1}},
										},
										[]any{alSym(">="), []any{alSym("and"), alSym("fhd"), 4294967295}, 64},
									},
									[]any{alSym("set!"), alSym("maj_req"), 1},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("tc-store"),
				alSym("gc-bytes-alloc"),
				[]any{alSym("+"), []any{alSym("tc-load"), alSym("gc-bytes-alloc")}, alSym("used_n")},
			},
		},
		[]any{xaAirRtW1sRtGcRunInitOldStmt(acrPoolP)},
	)
}

// Path A of `rt_gc_run`: empty-nursery fallback when both `os == 0` and `ns == 0`; maps a fresh nursery (recycling an eligible `alt` region) and publishes it as the new to-space.
// local
func xaAirRtW1sRtGcRunPathAForm() any {
	return []any{
		alSym("if"),
		[]any{alSym("and"), []any{alSym("=="), alSym("os"), 0}, []any{alSym("=="), alSym("ns"), 0}},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("to_s"), alSym("i64"), alSym("alt_s")},
				[]any{alSym("to_e"), alSym("i64"), alSym("alt_e")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("to_s"), 0},
					[]any{alSym("u<"), []any{alSym("-"), alSym("to_e"), alSym("to_s")}, alSym("nsz")},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("tc-store"), alSym("old-alt-start"), 0},
					[]any{alSym("tc-store"), alSym("old-alt-end"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("to_s"), 0},
							[]any{alSym("u>"), alSym("to_e"), alSym("to_s")},
						},
						[]any{
							alSym("sys-void"),
							alSym("munmap"),
							alSym("to_s"),
							[]any{alSym("-"), alSym("to_e"), alSym("to_s")},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("m"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("mmap"), 0, alSym("nsz"), 3, 34, -1, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
							[]any{
								alSym("progn"),
								[]any{alSym("tc-store"), alSym("is-major"), 0},
								[]any{alSym("call-void"), "rt_gc_oom"},
								[]any{alSym("ret")},
							},
						},
						[]any{alSym("set!"), alSym("to_s"), alSym("m")},
						[]any{alSym("set!"), alSym("to_e"), []any{alSym("+"), alSym("m"), alSym("nsz")}},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("to_slot"), alSym("i64"), []any{alSym("+"), alSym("tc"), 56}}},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("to_slot")},
					0,
					alSym("to_s"),
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("new_hp"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("to_slot")}, 0},
						},
					},
					[]any{alSym("tc-store"), alSym("nursery-start"), alSym("to_s")},
					[]any{alSym("tc-store"), alSym("nursery-end"), alSym("to_e")},
					[]any{alSym("tc-store"), alSym("nursery-size"), []any{alSym("-"), alSym("to_e"), alSym("to_s")}},
					[]any{alSym("tc-store"), alSym("old-alt-start"), alSym("ns")},
					[]any{alSym("tc-store"), alSym("old-alt-end"), alSym("ne")},
					[]any{alSym("tc-store"), alSym("old-bump"), 0},
					[]any{alSym("tc-store"), alSym("remset-count"), 0},
					[]any{
						alSym("tc-store"),
						alSym("gc-minor-cnt"),
						[]any{alSym("+"), []any{alSym("tc-load"), alSym("gc-minor-cnt")}, 1},
					},
					[]any{
						alSym("tc-store"),
						alSym("gc-bytes-live"),
						[]any{alSym("-"), alSym("new_hp"), alSym("to_s")},
					},
					[]any{alSym("hp-set"), alSym("new_hp")},
					[]any{alSym("hl-set"), alSym("to_e")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 368}},
								0,
								alSym("to_e"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
								0,
								alSym("new_hp"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 416}},
								0,
								alSym("new_hp"),
							},
						},
					},
					[]any{alSym("call-void"), "rt_w1s_sync_arenas", alSym("tc"), alSym("new_hp")},
					[]any{alSym("ret")},
				},
			},
		},
	}
}

// Path B of `rt_gc_run`: 2-Gen minor GC (when no major request and nursery survivors fit in old-gen); promotes nursery live set into old-gen then publishes the new bump.
// local
func xaAirRtW1sRtGcRunPathBForm(acrPoolP any) any {
	return alQuasiquote(alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alSym("maj_req"), 0), alList(alSym("!="), alSym("ns"), 0), alList(alSym("!="), alSym("os"), 0)), alList(alSym("let*"), alList(alList(alSym("b_oe"), alSym("i64"), alUnquote(func() any { if alTruthy(acrPoolP) { return []any{alSym("call"), "rt_acr_old_soft_end", alSym("tc"), alSym("os"), alSym("oe"), alSym("nsz")} }; return alSym("oe") }())), alList(alSym("mcap"), alSym("i64"), alList(alSym("call"), "rt_w1s_max_heap_cap")), alList(alSym("lim_oe"), alSym("i64"), alList(alSym("if"), alList(alSym("and"), alList(alSym(">"), alSym("mcap"), 0), alList(alSym("u>"), alList(alSym("-"), alSym("b_oe"), alSym("os")), alSym("mcap"))), alList(alSym("+"), alSym("os"), alSym("mcap")), alSym("b_oe")))), alList(alSym("if"), alList(alSym("u<="), alList(alSym("+"), alSym("ob"), alSym("used_n")), alSym("lim_oe")), alList(alSym("let"), alList(alList(alSym("to_slot"), alSym("i64"), alList(alSym("+"), alSym("tc"), 56)), alList(alSym("scan_s"), alSym("i64"), alSym("ob")), alList(alSym("nsz_cur"), alSym("i64"), alList(alSym("if"), alList(alSym("u>"), alSym("ne"), alSym("ns")), alList(alSym("-"), alSym("ne"), alSym("ns")), 0))), alList(alSym("if"), alList(alSym("=="), alSym("ob"), alSym("os")), alList(alSym("call-void"), "rt_w1s_thp_hint_heap", alSym("os"), alList(alSym("-"), alSym("oe"), alSym("os")))), alList(alSym("call-void"), "rt_w1s_gc_scan_all_roots_minor", alSym("tc"), alSym("ns"), alSym("nsz_cur"), alSym("to_slot")), alList(alSym("let"), alList(alList(alSym("new_ob"), alSym("i64"), alList(alSym("call"), "rt_w1s_gc_scan_minor_loop", alSym("scan_s"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("to_slot")), 0), alSym("ns"), alSym("nsz_cur")))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("to_slot")), 0, alSym("new_ob")), alList(alSym("call-void"), "rt_w1s_gc_sweep_syms_2gen", alSym("tc"), alSym("ns"), alSym("ne"), 0, 0, 0), alList(alSym("call-void"), "rt_w1s_fut_weak_sweep", alSym("tc"), alSym("ns"), alSym("ne"), alSym("os"), alSym("oe"), 0), alList(alSym("tc-store"), alSym("remset-count"), 0), alList(alSym("tc-store"), alSym("gc-minor-cnt"), alList(alSym("+"), alList(alSym("tc-load"), alSym("gc-minor-cnt")), 1)), alList(alSym("tc-store"), alSym("gc-bytes-live"), alList(alSym("-"), alSym("new_ob"), alSym("os"))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("alt_s"), 0), alList(alSym("=="), alList(alSym("and"), alSym("alt_s"), 1), 0), alList(alSym("!="), alSym("alt_s"), alSym("os")), alList(alSym("u>"), alSym("alt_e"), alSym("alt_s"))), alList(alSym("progn"), alList(alSym("if"), alList(alSym("u>"), alList(alSym("-"), alSym("alt_e"), alSym("alt_s")), alSym("nsz")), alList(alSym("progn"), alList(alSym("call-void"), "rt_w1s_nursery_unmap", alSym("ns"), alSym("ne")), alList(alSym("set!"), alSym("ns"), alSym("alt_s")), alList(alSym("set!"), alSym("ne"), alSym("alt_e")), alList(alSym("tc-store"), alSym("nursery-start"), alSym("alt_s")), alList(alSym("tc-store"), alSym("nursery-end"), alSym("alt_e")), alList(alSym("tc-store"), alSym("nursery-size"), alList(alSym("-"), alSym("alt_e"), alSym("alt_s")))), alList(alSym("sys-void"), alSym("munmap"), alSym("alt_s"), alList(alSym("-"), alSym("alt_e"), alSym("alt_s")))), alList(alSym("tc-store"), alSym("old-alt-start"), 0), alList(alSym("tc-store"), alSym("old-alt-end"), 0))), alUnquoteSplice(func() any { if alTruthy(acrPoolP) { return []any{xaAirRtW1sAcrGrowYoung([]any{alSym("-"), alSym("new_ob"), alSym("scan_s")})} }; return nil }()), alList(alSym("set!"), alSym("ne"), alList(alSym("call"), "rt_w1s_nursery_next_end", alSym("ns"), alSym("ne"), alList(alSym("-"), alSym("new_ob"), alSym("scan_s")))), alList(alSym("tc-store"), alSym("nursery-end"), alSym("ne")), alList(alSym("hp-set"), alSym("ns")), alList(alSym("hl-set"), alSym("ne")), alList(alSym("if"), alList(alSym("=="), alList(alSym("tc-load"), alSym("sandbox")), 2), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 368)), 0, alSym("ne")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 408)), 0, alSym("ns")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 416)), 0, alSym("ns")))), alList(alSym("call-void"), "rt_w1s_sync_arenas", alSym("tc"), alSym("ns")), alList(alSym("ret"))))))))
}

// Move an emptied ACR nursery only after all roots and weak objects have been processed; surv-expr names the bytes
// the collection promoted (a minor one's, 0 after a major one), rt_acr_nursery_grow's evidence of surviving data.
// local
func xaAirRtW1sAcrGrowYoung(survExpr any) any {
	return alQuasiquote(alList(alSym("if"), alList(alSym("=="), alSym("want_sz"), -1), alUnquote(xaAirRtW1sAcrReturnArenaForm()), alList(alSym("let*"), alList(alList(alSym("req_w"), alSym("i64"), alList(alSym("if"), alList(alSym(">"), alSym("want_sz"), 0), alSym("want_sz"), alSym("maj_req"))), alList(alSym("want"), alSym("i64"), alList(alSym("if"), alList(alSym("and"), alList(alSym("u>="), alSym("req_w"), alList(alSym("shr"), alSym("nsz"), 1)), alList(alSym("u<="), alSym("req_w"), 131072)), alSym("req_w"), 0)), alList(alSym("gw"), alSym("i64"), alList(alSym("if"), alList(alSym("and"), alList(alSym(">"), alList(alSym("tc-load"), alSym("arena-depth")), 0), alList(alSym("u>="), alSym("want"), 16384)), alList(alSym("if"), alList(alSym("u<="), alSym("want"), 49152), 24576, alList(alSym("if"), alList(alSym("u<="), alSym("want"), 98304), 49152, alSym("want"))), alSym("want"))), alList(alSym("tgt"), alSym("i64"), alList(alSym("if"), alList(alSym("u<="), alSym("want"), 49152), 65536, alList(alSym("if"), alList(alSym("u<="), alSym("want"), 98304), 131072, 262144))), alList(alSym("storm"), alSym("i64"), alList(alSym("if"), alList(alSym("and"), alList(alSym(">"), alList(alSym("tc-load"), alSym("arena-depth")), 0), alList(alSym("!="), alSym("want"), 0), alList(alSym(">"), alList(alSym("*"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_live_actors")), 0), alSym("tgt")), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_nur_budget")), 0))), 1, 0))), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alSym("alt_s"), 0), alList(alSym("u>="), alSym("nsz"), 16384), alList(alSym("or"), alList(alSym("u>="), alSym("used_n"), alList(alSym("shr"), alSym("nsz"), 1)), alList(alSym("!="), alSym("want"), 0))), alList(alSym("let"), alList(alList(alSym("next"), alSym("i64"), alList(alSym("if"), alList(alSym("!="), alSym("storm"), 0), 0, alList(alSym("call"), "rt_acr_nursery_grow", alSym("ns"), alSym("nsz"), alSym("gw"), alUnquote(survExpr))))), alList(alSym("if"), alList(alSym("!="), alSym("next"), 0), alList(alSym("progn"), alList(alSym("set!"), alSym("ns"), alSym("next")), alList(alSym("set!"), alSym("ne"), alList(alSym("tc-load"), alSym("nursery-end")))), alList(alSym("if"), alList(alSym(">"), alSym("want_sz"), 0), alList(alSym("progn"), alUnquote(xaAirRtW1sAcrBorrowArenaForm(alSym("want_sz"))), alList(alSym("if"), alList(alSym("=="), alList(alSym("tc-load"), alSym("nursery-size")), alSym("nsz")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 122992)), 0, alSym("nsz")))))))))))
}

// Path C to-space allocation statement: stock calls sys mmap verbatim; ACR rounds <= 2 MiB to a power-of-2 bucket (also clamping any non-power-of-2 doubling overshoot when need <= 2 MiB) and draws from rt_acr_old_alloc.
// local
func xaAirRtW1sRtGcRunPathCAlloc(acrPoolP any) any {
	if alTruthy(acrPoolP) {
		return []any{
			alSym("if"),
			[]any{alSym("=="), alSym("new_old"), 0},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("u<="), alSym("need"), 2097152},
						[]any{alSym("u>"), alSym("new_sz"), 2097152},
					},
					[]any{alSym("set!"), alSym("new_sz"), 2097152},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<="), alSym("new_sz"), 65536},
					[]any{alSym("set!"), alSym("new_sz"), 65536},
					[]any{
						alSym("if"),
						[]any{alSym("u<="), alSym("new_sz"), 131072},
						[]any{alSym("set!"), alSym("new_sz"), 131072},
						[]any{
							alSym("if"),
							[]any{alSym("u<="), alSym("new_sz"), 262144},
							[]any{alSym("set!"), alSym("new_sz"), 262144},
							[]any{
								alSym("if"),
								[]any{alSym("u<="), alSym("new_sz"), 524288},
								[]any{alSym("set!"), alSym("new_sz"), 524288},
								[]any{
									alSym("if"),
									[]any{alSym("u<="), alSym("new_sz"), 1048576},
									[]any{alSym("set!"), alSym("new_sz"), 1048576},
									[]any{
										alSym("if"),
										[]any{alSym("u<="), alSym("new_sz"), 2097152},
										[]any{alSym("set!"), alSym("new_sz"), 2097152},
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("set!"),
					alSym("new_old"),
					[]any{alSym("call"), "rt_acr_old_alloc", alSym("new_sz")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<="), alSym("new_old"), 0},
						[]any{alSym("u>"), alSym("new_old"), -4096},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("min_sz"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("arch-id")}, 1},
									[]any{alSym("and"), []any{alSym("+"), alSym("need0"), 16383}, -16384},
									[]any{alSym("and"), []any{alSym("+"), alSym("need0"), 4095}, -4096},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("min_sz"), alSym("new_sz")},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("new_sz"), alSym("min_sz")},
								[]any{
									alSym("set!"),
									alSym("new_old"),
									[]any{alSym("sys"), alSym("mmap"), 0, alSym("new_sz"), 3, 34, -1, 0},
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<="), alSym("new_old"), 0},
						[]any{alSym("u>"), alSym("new_old"), -4096},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("tc-store"), alSym("is-major"), 0},
						[]any{alSym("call-void"), "rt_gc_oom"},
						[]any{alSym("ret")},
					},
				},
			},
		}
	} else {
		return []any{
			alSym("if"),
			[]any{alSym("=="), alSym("new_old"), 0},
			[]any{
				alSym("progn"),
				[]any{
					alSym("set!"),
					alSym("new_old"),
					[]any{alSym("sys"), alSym("mmap"), 0, alSym("new_sz"), 3, 34, -1, 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<="), alSym("new_old"), 0},
						[]any{alSym("u>"), alSym("new_old"), -4096},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("min_sz"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("arch-id")}, 1},
									[]any{alSym("and"), []any{alSym("+"), alSym("need0"), 16383}, -16384},
									[]any{alSym("and"), []any{alSym("+"), alSym("need0"), 4095}, -4096},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("min_sz"), alSym("new_sz")},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("new_sz"), alSym("min_sz")},
								[]any{
									alSym("set!"),
									alSym("new_old"),
									[]any{alSym("sys"), alSym("mmap"), 0, alSym("new_sz"), 3, 34, -1, 0},
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<="), alSym("new_old"), 0},
						[]any{alSym("u>"), alSym("new_old"), -4096},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("tc-store"), alSym("is-major"), 0},
						[]any{alSym("call-void"), "rt_gc_oom"},
						[]any{alSym("ret")},
					},
				},
			},
		}
	}
}

// Path C of `rt_gc_run`: 2-gen major GC head (sizing, ring-region bookkeeping, to-space allocation); delegates the actual root-scan/copy/finalize sequence to `xa-air-rt-w1s-rt-gc-run-path-c-inner`.
// local
func xaAirRtW1sRtGcRunPathCForm(acrPoolP any) any {
	return alCons(alSym("let*"), alCons([]any{
		[]any{
			alSym("old_used"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{alSym("u>="), alSym("ob"), alSym("os")},
				[]any{alSym("-"), alSym("ob"), alSym("os")},
				0,
			},
		},
		[]any{
			alSym("extra_need"),
			alSym("i64"),
			[]any{alSym("if"), []any{alSym(">"), alSym("maj_req"), 1}, alSym("maj_req"), 0},
		},
		[]any{
			alSym("need0"),
			alSym("i64"),
			[]any{
				alSym("+"),
				[]any{alSym("+"), []any{alSym("+"), alSym("old_used"), alSym("used_n")}, alSym("extra_need")},
				4096,
			},
		},
		[]any{alSym("room"), alSym("i64"), []any{alSym("call"), "rt_w1s_req_room", alSym("extra_need")}},
		[]any{
			alSym("need"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("room"), alSym("need0")},
				alSym("room"),
				alSym("need0"),
			},
		},
		[]any{alSym("semi0"), alSym("i64"), []any{alSym("tc-load"), alSym("semi-size")}},
		[]any{
			alSym("new_sz0"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{alSym("u<"), []any{alSym("+"), alSym("semi0"), alSym("nsz")}, 65536},
				65536,
				[]any{alSym("+"), alSym("semi0"), alSym("nsz")},
			},
		},
		[]any{
			alSym("new_sz"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("new_sz0"), 4294967296},
				4294967296,
				alSym("new_sz0"),
			},
		},
		[]any{alSym("ring_keep"), alSym("i64"), []any{alSym("and"), alSym("alt_s"), 1}},
		[]any{alSym("ring_use"), alSym("i64"), 0},
		[]any{alSym("ring_sz"), alSym("i64"), 0},
		[]any{alSym("new_old"), alSym("i64"), 0},
	}, append(
		func() any {
			if alTruthy(acrPoolP) {
				return []any{
					[]any{
						alSym("if"),
						[]any{alSym("u<="), alSym("new_sz"), 65536},
						[]any{alSym("set!"), alSym("new_sz"), 65536},
						[]any{
							alSym("if"),
							[]any{alSym("u<="), alSym("new_sz"), 131072},
							[]any{alSym("set!"), alSym("new_sz"), 131072},
							[]any{
								alSym("if"),
								[]any{alSym("u<="), alSym("new_sz"), 262144},
								[]any{alSym("set!"), alSym("new_sz"), 262144},
								[]any{
									alSym("if"),
									[]any{alSym("u<="), alSym("new_sz"), 524288},
									[]any{alSym("set!"), alSym("new_sz"), 524288},
									[]any{
										alSym("if"),
										[]any{alSym("u<="), alSym("new_sz"), 1048576},
										[]any{alSym("set!"), alSym("new_sz"), 1048576},
										[]any{
											alSym("if"),
											[]any{alSym("u<="), alSym("new_sz"), 2097152},
											[]any{alSym("set!"), alSym("new_sz"), 2097152},
										},
									},
								},
							},
						},
					},
				}
			} else {
				return nil
			}
		}(),
		[]any{
			[]any{
				alSym("while"),
				[]any{alSym("u<"), alSym("new_sz"), alSym("need")},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), alSym("new_sz"), 4294967296},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("need"), 8589934592},
						[]any{
							alSym("progn"),
							[]any{alSym("tc-store"), alSym("is-major"), 0},
							[]any{alSym("call-void"), "rt_gc_oom"},
							[]any{alSym("ret")},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ns_need"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("arch-id")}, 1},
										[]any{alSym("and"), []any{alSym("+"), alSym("need"), 16383}, -16384},
										[]any{alSym("and"), []any{alSym("+"), alSym("need"), 4095}, -4096},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("new_sz"),
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("ns_need"), 8589934592},
									8589934592,
									alSym("ns_need"),
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("dbl"), alSym("i64"), []any{alSym("shl"), alSym("new_sz"), 1}}},
						[]any{
							alSym("set!"),
							alSym("new_sz"),
							[]any{alSym("if"), []any{alSym("u>"), alSym("dbl"), 4294967296}, 4294967296, alSym("dbl")},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("ring_keep"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cur_rsz"),
							alSym("i64"),
							[]any{alSym("-"), alSym("alt_e"), []any{alSym("and"), alSym("alt_s"), -2}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<="), alSym("new_sz"), alSym("cur_rsz")},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("new_old"), []any{alSym("and"), alSym("alt_s"), -2}},
							[]any{alSym("set!"), alSym("ring_use"), 1},
							[]any{alSym("set!"), alSym("ring_sz"), alSym("cur_rsz")},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1s_ring_leave", alSym("os"), alSym("oe")},
							[]any{alSym("set!"), alSym("ring_keep"), 0},
							[]any{alSym("set!"), alSym("alt_s"), 0},
							[]any{alSym("set!"), alSym("alt_e"), 0},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("new_old"), 0},
					[]any{alSym("=="), alSym("alt_s"), 0},
					[]any{alSym("!="), []any{alSym("call"), "rt_w1s_ring_ok", alSym("ns")}, 0},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("rcap"), alSym("i64"), []any{alSym("call"), "rt_w1s_ring_cap"}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym(">"), alSym("rcap"), 0},
							[]any{alSym("u<="), alSym("new_sz"), alSym("rcap")},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rm"),
									alSym("i64"),
									[]any{alSym("sys"), alSym("mmap"), 0, alSym("rcap"), 3, 16418, -1, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym(">"), alSym("rm"), 0}, []any{alSym("u<="), alSym("rm"), -4096}},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("new_old"), alSym("rm")},
									[]any{alSym("set!"), alSym("ring_use"), 1},
									[]any{alSym("set!"), alSym("ring_sz"), alSym("rcap")},
								},
							},
						},
					},
				},
			},
			xaAirRtW1sRtGcRunPathCAlloc(acrPoolP),
			[]any{alSym("call-void"), "rt_w1s_thp_hint_heap", alSym("new_old"), alSym("new_sz")},
			[]any{alSym("progn"), xaAirRtW1sRtGcRunPathCInner(acrPoolP)},
		},
	)))
}

// Path C old-space release statement: stock unmaps os directly; ACR checks the VMA-split flag at TC+184 and recycles unsplit slabs via rt_acr_old_free.
// local
func xaAirRtW1sRtGcRunPathCFreeOs(acrPoolP any) any {
	if alTruthy(acrPoolP) {
		return []any{
			alSym("if"),
			[]any{alSym("=="), alSym("ring_keep"), 0},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("os_split"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 184}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("os_split"), 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 184}},
						0,
						0,
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("os"), 0},
						[]any{alSym("u>"), alSym("oe"), alSym("os")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("os_split"), 0},
						[]any{
							alSym("sys-void"),
							alSym("munmap"),
							alSym("os"),
							[]any{alSym("-"), alSym("oe"), alSym("os")},
						},
						[]any{
							alSym("call-void"),
							"rt_acr_old_free",
							alSym("os"),
							[]any{alSym("-"), alSym("oe"), alSym("os")},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("ob"), alSym("os")},
								[]any{alSym("-"), alSym("ob"), alSym("os")},
								[]any{alSym("-"), alSym("oe"), alSym("os")},
							},
						},
					},
				},
			},
		}
	} else {
		return []any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("!="), alSym("os"), 0},
				[]any{alSym("u>"), alSym("oe"), alSym("os")},
				[]any{alSym("=="), alSym("ring_keep"), 0},
			},
			[]any{
				alSym("sys-void"),
				alSym("munmap"),
				alSym("os"),
				[]any{alSym("-"), alSym("oe"), alSym("os")},
			},
		}
	}
}

// Path C plain to-space trim statement: stock trims all plain old-gens; ACR leaves pooled <= 2 MiB power-of-2 slabs untrimmed so they recycle intact (rt_acr_old_soft_end then bounds what minor collections promote into one).
// local
func xaAirRtW1sRtGcRunPathCTrim(acrPoolP any) any {
	if alTruthy(acrPoolP) {
		return []any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("u>"), alSym("new_sz"), 2097152},
				[]any{alSym("u<"), alSym("new_sz"), 65536},
				[]any{
					alSym("!="),
					[]any{alSym("and"), alSym("new_sz"), []any{alSym("-"), alSym("new_sz"), 1}},
					0,
				},
			},
			[]any{
				alSym("call-void"),
				"rt_w1s_old_trim",
				alSym("new_old"),
				alSym("new_sz"),
				[]any{alSym("-"), alSym("final_to"), alSym("new_old")},
				alSym("extra_need"),
				alSym("ysz"),
			},
		}
	} else {
		return []any{
			alSym("call-void"),
			"rt_w1s_old_trim",
			alSym("new_old"),
			alSym("new_sz"),
			[]any{alSym("-"), alSym("final_to"), alSym("new_old")},
			alSym("extra_need"),
			alSym("ysz"),
		}
	}
}

// Path C inner body of `rt_gc_run`: scans roots, drives the major copy loop, sweeps syms/weaks/sbin, retunes old-gen, and either plain-trims or ring-rolls the to-space.
// local
func xaAirRtW1sRtGcRunPathCInner(acrPoolP any) any {
	return alQuasiquote(alList(alSym("let*"), alList(alList(alSym("tmp_slot"), alSym("ptr"), alList(alSym("alloca"), 8)), alList(alSym("to_slot"), alSym("i64"), alList(alSym("ptr->i64"), alSym("tmp_slot"))), alList(alSym("nsz_cur"), alSym("i64"), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("ns"), 0), alList(alSym("u>"), alSym("ne"), alSym("ns"))), alList(alSym("-"), alSym("ne"), alSym("ns")), 0)), alList(alSym("osz_cur"), alSym("i64"), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("os"), 0), alList(alSym("u>"), alSym("oe"), alSym("os"))), alList(alSym("-"), alSym("oe"), alSym("os")), 0))), alList(alSym("store"), alSym("i64"), alSym("tmp_slot"), 0, alSym("new_old")), alList(alSym("call-void"), "rt_w1s_gc_scan_all_roots", alSym("tc"), alSym("ns"), alSym("ne"), alSym("os"), alSym("oe"), alSym("to_slot"), 1, 0), alList(alSym("let*"), alList(alList(alSym("to_p0"), alSym("i64"), alUnquote(func() any { if alTruthy(acrPoolP) { return []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("to_slot")}, 0} }; return []any{alSym("load"), alSym("i64"), alSym("tmp_slot"), 0} }())), alList(alSym("final_to"), alSym("i64"), alList(alSym("if"), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 69648)), 0), 0), alList(alSym("call"), "rt_w1s_gc_scan_major_loop", alSym("new_old"), alSym("to_p0"), alSym("ns"), alSym("nsz_cur"), alSym("os"), alSym("osz_cur")), alList(alSym("call"), "rt_w1s_gc_scan_major_loop_sbin", alSym("new_old"), alSym("to_p0"), alSym("ns"), alSym("nsz_cur"), alSym("os"), alSym("osz_cur"))))), alList(alSym("call-void"), "rt_w1s_gc_sweep_syms_2gen", alSym("tc"), alSym("ns"), alSym("ne"), alSym("os"), alSym("oe"), 1), alList(alSym("call-void"), "rt_w1s_fut_weak_sweep", alSym("tc"), alSym("ns"), alSym("ne"), alSym("os"), alSym("oe"), 1), alList(alSym("call-void"), "rt_w1s_sbin_sweep", alSym("tc")), alUnquote(xaAirRtW1sRtGcRunPathCFreeOs(acrPoolP)), alList(alSym("tc-store"), alSym("old-start"), alSym("new_old")), alList(alSym("tc-store"), alSym("old-end"), alList(alSym("+"), alSym("new_old"), alSym("new_sz"))), alList(alSym("tc-store"), alSym("old-bump"), alSym("final_to")), alList(alSym("let*"), alList(alList(alSym("live_o"), alSym("i64"), alList(alSym("-"), alSym("final_to"), alSym("new_old"))), alList(alSym("s_need"), alSym("i64"), alList(alSym("shl"), alSym("live_o"), 1)), alList(alSym("s_cur0"), alSym("i64"), alList(alSym("if"), alList(alSym("u<"), alSym("nsz"), 65536), 65536, alSym("nsz"))), alList(alSym("s_cur"), alSym("i64"), alList(alSym("if"), alList(alSym("u>"), alSym("s_cur0"), 2147483648), 2147483648, alSym("s_cur0")))), alList(alSym("while"), alList(alSym("and"), alList(alSym("u<="), alSym("s_cur"), alSym("s_need")), alList(alSym("u<"), alSym("s_cur"), 2147483648)), alList(alSym("let"), alList(alList(alSym("sd"), alSym("i64"), alList(alSym("shl"), alSym("s_cur"), 1))), alList(alSym("set!"), alSym("s_cur"), alList(alSym("if"), alList(alSym("u>"), alSym("sd"), 2147483648), 2147483648, alSym("sd"))))), alList(alSym("tc-store"), alSym("semi-size"), alSym("s_cur")), alList(alSym("tc-store"), alSym("gc-bytes-live"), alSym("live_o"))), alList(alSym("tc-store"), alSym("remset-count"), 0), alList(alSym("tc-store"), alSym("gc-major-cnt"), alList(alSym("+"), alList(alSym("tc-load"), alSym("gc-major-cnt")), 1)), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("alt_s"), 0), alList(alSym("=="), alSym("ring_keep"), 0), alList(alSym("!="), alSym("alt_s"), alSym("os")), alList(alSym("u>"), alSym("alt_e"), alSym("alt_s"))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("ns"), 0), alList(alSym("u>"), alList(alSym("-"), alSym("alt_e"), alSym("alt_s")), alSym("nsz"))), alList(alSym("progn"), alList(alSym("call-void"), "rt_w1s_nursery_unmap", alSym("ns"), alSym("ne")), alList(alSym("set!"), alSym("ns"), alSym("alt_s")), alList(alSym("set!"), alSym("ne"), alSym("alt_e")), alList(alSym("tc-store"), alSym("nursery-start"), alSym("alt_s")), alList(alSym("tc-store"), alSym("nursery-end"), alSym("alt_e")), alList(alSym("tc-store"), alSym("nursery-size"), alList(alSym("-"), alSym("alt_e"), alSym("alt_s")))), alList(alSym("sys-void"), alSym("munmap"), alSym("alt_s"), alList(alSym("-"), alSym("alt_e"), alSym("alt_s"))))), alList(alSym("tc-store"), alSym("old-alt-start"), 0), alList(alSym("tc-store"), alSym("old-alt-end"), 0), alUnquoteSplice(func() any {
		if alTruthy(acrPoolP) {
			return []any{
				[]any{
					alSym("if"),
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
						alSym("let"),
						[]any{
							[]any{
								alSym("pol"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nursery_max"}},
									0,
								},
							},
							[]any{
								alSym("bfl"),
								alSym("i64"),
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
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122992}},
							0,
							[]any{
								alSym("or"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("pol"), 0},
									[]any{alSym("-"), 0, alSym("pol")},
									alSym("pol"),
								},
								alSym("bfl"),
							},
						},
					},
				},
				xaAirRtW1sAcrGrowYoung(0),
			}
		} else {
			return nil
		}
	}()), alList(alSym("if"), alList(alSym("!="), alSym("ns"), 0), alList(alSym("progn"), alList(alSym("set!"), alSym("ne"), alList(alSym("call"), "rt_w1s_nursery_soft_end", alSym("ns"), alSym("ne"))), alList(alSym("tc-store"), alSym("nursery-end"), alSym("ne")), alList(alSym("hp-set"), alSym("ns")), alList(alSym("hl-set"), alSym("ne")), alList(alSym("if"), alList(alSym("=="), alList(alSym("tc-load"), alSym("sandbox")), 2), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 368)), 0, alSym("ne")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 408)), 0, alSym("ns")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("tc"), 416)), 0, alSym("ns")))), alList(alSym("call-void"), "rt_w1s_sync_arenas", alSym("tc"), alSym("ns")))), alList(alSym("let"), alList(alList(alSym("ysz"), alSym("i64"), alList(alSym("if"), alList(alSym("!="), alSym("ns"), 0), alList(alSym("-"), alSym("ne"), alSym("ns")), 0))), alList(alSym("if"), alList(alSym("=="), alSym("ring_use"), 0), alUnquote(xaAirRtW1sRtGcRunPathCTrim(acrPoolP)), alList(alSym("progn"), alList(alSym("tc-store"), alSym("old-end"), alList(alSym("+"), alSym("new_old"), alList(alSym("call"), "rt_w1s_old_keep", alSym("new_sz"), alList(alSym("-"), alSym("final_to"), alSym("new_old")), alSym("extra_need"), alSym("ysz")))), alList(alSym("if"), alList(alSym("!="), alSym("ring_keep"), 0), alList(alSym("progn"), alList(alSym("tc-store"), alSym("old-alt-start"), alList(alSym("or"), alSym("os"), 1)), alList(alSym("tc-store"), alSym("old-alt-end"), alList(alSym("+"), alSym("os"), alSym("ring_sz")))), alList(alSym("let"), alList(alList(alSym("rm2"), alSym("i64"), alList(alSym("sys"), alSym("mmap"), 0, alSym("ring_sz"), 3, 16418, -1, 0))), alList(alSym("if"), alList(alSym("and"), alList(alSym(">"), alSym("rm2"), 0), alList(alSym("u<="), alSym("rm2"), -4096)), alList(alSym("progn"), alList(alSym("tc-store"), alSym("old-alt-start"), alList(alSym("or"), alSym("rm2"), 1)), alList(alSym("tc-store"), alSym("old-alt-end"), alList(alSym("+"), alSym("rm2"), alSym("ring_sz")))), alList(alSym("let*"), alList(alList(alSym("oe0"), alSym("i64"), alList(alSym("tc-load"), alSym("old-end"))), alList(alSym("te"), alSym("i64"), alList(alSym("+"), alSym("new_old"), alList(alSym("if"), alList(alSym("=="), alList(alSym("arch-id")), 1), alList(alSym("and"), alList(alSym("+"), alList(alSym("-"), alSym("oe0"), alSym("new_old")), 16383), -16384), alList(alSym("and"), alList(alSym("+"), alList(alSym("-"), alSym("oe0"), alSym("new_old")), 4095), -4096))))), alList(alSym("if"), alList(alSym("u<"), alSym("te"), alList(alSym("+"), alSym("new_old"), alSym("ring_sz"))), alList(alSym("sys-void"), alSym("munmap"), alSym("te"), alList(alSym("-"), alList(alSym("+"), alSym("new_old"), alSym("ring_sz")), alSym("te")))))))))), alList(alSym("let"), alList(alList(alSym("mcap"), alSym("i64"), alList(alSym("call"), "rt_w1s_max_heap_cap"))), alList(alSym("if"), alList(alSym("and"), alList(alSym(">"), alSym("mcap"), 0), alList(alSym("u>"), alList(alSym("+"), alList(alSym("-"), alSym("final_to"), alSym("new_old")), alSym("extra_need")), alSym("mcap"))), alList(alSym("call-void"), "rt_gc_oom")))))))
}

// Build either stock `rt_gc_run` (acr-pool-p = nil, exact original form) or ACR's pooled `rt_acr_gc_run` (acr-pool-p = t).
func xaAirRtW1sRtGcRunFormFor(acrPoolP any) any {
	return append(
		[]any{
			alSym("routine"),
			func() any { if alTruthy(acrPoolP) { return "rt_acr_gc_run" }; return "rt_gc_run" }(),
			nil,
			alSym("->"),
			nil,
		},
		xaAirRtW1sRtGcRunPiece1(),
		xaAirRtW1sRtGcRunPiece2(acrPoolP),
	)
}

// Rebuilds the oversized stock `rt_gc_run` routine form from its inline head and 2 same-shard body pieces; the result is `equal` to the original.
// local
func xaAirRtW1sRtGcRunForm() any {
	return xaAirRtW1sRtGcRunFormFor(nil)
}

// Piece 1 of the oversized `rt_w1s_parse_lisp_core` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-w1s-parse-lisp-core-form.
// local
func xaAirRtW1sRtW1sParseLispCorePiece1() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("src")}, 7}, 2},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_err_not_str"},
				[]any{alSym("ret"), []any{nil}},
			},
		},
	}
}

// Piece 2 of the oversized `rt_w1s_parse_lisp_core` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-w1s-parse-lisp-core-form; constructs the top-level `(let ...)` with same-shard sub-helpers for the dispatch/while/close/atom branches so each `def-` stays <= 140 LOC.
// local
func xaAirRtW1sRtW1sParseLispCorePiece2() any {
	return []any{
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("slen"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("src")}, 2}},
						8,
					},
				},
				[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
				[]any{
					alSym("is_sb"),
					alSym("b1"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				},
			},
			[]any{
				alSym("if"),
				alSym("is_sb"),
				[]any{
					alSym("let"),
					[]any{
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
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("slim"), 0},
							[]any{alSym("u<="), []any{alSym("fp-get")}, alSym("slim")},
						},
						[]any{alSym("call-void"), "rt_sb_stack_err"},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("f"),
								alSym("i64"),
								[]any{
									alSym("-"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 328}},
										0,
									},
									[]any{alSym("+"), alSym("slen"), 1},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 328}},
							0,
							alSym("f"),
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("f"), 0},
							[]any{alSym("call-void"), "rt_sandbox_fuel_err"},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{
						alSym("=="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69752}},
							0,
						},
						0,
					},
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
				},
				[]any{alSym("call-void"), "rt_w1s_pl_cache_syms", alSym("tc")},
			},
			xaAirRtW1sRtW1sParseLispCoreMainForm(),
		},
	}
}

// Inner `(let* ...)` body of `rt_w1s_parse_lisp_core`: binds every scanner state variable, skips a shebang on line 0, drives the main scanner `while`, and tail-returns the reversed accumulator.
// local
func xaAirRtW1sRtW1sParseLispCoreMainForm() any {
	return []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("has_cache"),
				alSym("b1"),
				[]any{
					alSym("!="),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69752}},
						0,
					},
					0,
				},
			},
			[]any{
				alSym("sym_q"),
				alSym("val"),
				[]any{
					alSym("if"),
					alSym("has_cache"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69752}},
						0,
					},
					[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_quote"}},
				},
			},
			[]any{
				alSym("sym_qq"),
				alSym("val"),
				[]any{
					alSym("if"),
					alSym("has_cache"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69760}},
						0,
					},
					[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_qq"}},
				},
			},
			[]any{
				alSym("sym_unq"),
				alSym("val"),
				[]any{
					alSym("if"),
					alSym("has_cache"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69768}},
						0,
					},
					[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_unq"}},
				},
			},
			[]any{
				alSym("sym_unqs"),
				alSym("val"),
				[]any{
					alSym("if"),
					alSym("has_cache"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69776}},
						0,
					},
					[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_unqs"}},
				},
			},
			[]any{
				alSym("sym_dot"),
				alSym("val"),
				[]any{
					alSym("if"),
					alSym("has_cache"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69784}},
						0,
					},
					[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_dot"}},
				},
			},
			[]any{
				alSym("sym_veclit"),
				alSym("val"),
				[]any{
					alSym("if"),
					alSym("has_cache"),
					[]any{
						alSym("load"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69792}},
						0,
					},
					[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_veclit"}},
				},
			},
			[]any{
				alSym("delim_p"),
				alSym("i64"),
				[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1s_pl_delim"}},
			},
			[]any{alSym("kbuf_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
			[]any{alSym("kstk_ovf"), alSym("val"), []any{nil}},
			[]any{alSym("depth"), alSym("i64"), 0},
			[]any{alSym("cur_k"), alSym("i64"), 0},
			[]any{alSym("stk"), alSym("val"), []any{nil}},
			[]any{alSym("cur_items"), alSym("val"), []any{nil}},
			[]any{alSym("qstk"), alSym("val"), []any{nil}},
			[]any{alSym("cur_q"), alSym("val"), []any{nil}},
			[]any{alSym("idx"), alSym("i64"), 0},
		},
		[]any{
			alSym("if"),
			[]any{alSym(">="), alSym("slen"), 2},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("sb_p"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("src")}, 2}, 16},
					},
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
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sb_p")}, 0},
							},
							35,
						},
						[]any{
							alSym("=="),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sb_p")}, 1},
							},
							33,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("idx"), 2},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("idx"), alSym("slen")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ch"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sb_p")}, alSym("idx")},
										},
									},
								},
								[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("idx"), 1}},
								[]any{alSym("if"), []any{alSym("=="), alSym("ch"), 10}, []any{alSym("break")}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("idx"), alSym("slen")},
			[]any{alSym("if"), alSym("is_sb"), []any{alSym("call-void"), "rt_w1s_sb_tick"}},
			xaAirRtW1sRtW1sParseLispCoreScanBody(),
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), alSym("depth"), 0},
				[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur_q")}, 7},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_w1s_pl_err", []any{alSym("data"), "rt_d_w1s_pl_uncl"}},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{alSym("tailcall"), "rt_fbip_reverse", alSym("cur_items")},
	}
}

// One scan iteration of `rt_w1s_parse_lisp_core`: skips whitespace, dispatches line comment, prefix quote, open list/vec, then delegates the close-paren / string / atom parse/attach-item work to further same-shard sub-helpers.
// local
func xaAirRtW1sRtW1sParseLispCoreScanBody() any {
	return []any{
		alSym("let"),
		[]any{
			[]any{
				alSym("base_p"),
				alSym("i64"),
				[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("src")}, 2}, 16},
			},
		},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("idx"), alSym("slen")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("wc"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("base_p")}, alSym("idx")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("delim_p")}, alSym("wc")},
						},
						2,
					},
					[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("idx"), 1}},
					[]any{alSym("break")},
				},
			},
		},
		[]any{alSym("if"), []any{alSym(">="), alSym("idx"), alSym("slen")}, []any{alSym("break")}},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("c"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("base_p")}, alSym("idx")},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("c"), 59},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("nl"),
							alSym("i64"),
							[]any{
								alSym("sar"),
								[]any{
									alSym("val->i64"),
									[]any{
										alSym("call"),
										"rt_w1d_find_byte_short",
										[]any{alSym("i64->ptr"), alSym("base_p")},
										[]any{alSym("+"), alSym("idx"), 1},
										alSym("slen"),
										10,
									},
								},
								3,
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("idx"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("nl"), 0},
							alSym("slen"),
							[]any{alSym("+"), alSym("nl"), 1},
						},
					},
					[]any{alSym("continue")},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("c"), 39},
					[]any{alSym("=="), alSym("c"), 96},
					[]any{alSym("=="), alSym("c"), 44},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("qsym"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("c"), 39},
								alSym("sym_q"),
								[]any{alSym("if"), []any{alSym("=="), alSym("c"), 96}, alSym("sym_qq"), alSym("sym_unq")},
							},
						},
					},
					[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("idx"), 1}},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("c"), 44},
							[]any{alSym("<"), alSym("idx"), alSym("slen")},
							[]any{
								alSym("=="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("base_p")}, alSym("idx")},
								},
								64,
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("qsym"), alSym("sym_unqs")},
							[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("idx"), 1}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("cur_q"),
						[]any{alSym("call"), "rt_b_cons", alSym("qsym"), alSym("cur_q")},
					},
					[]any{alSym("continue")},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("is_vec_open"),
						alSym("b1"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("c"), 35},
							[]any{alSym("<"), []any{alSym("+"), alSym("idx"), 1}, alSym("slen")},
							[]any{
								alSym("=="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("base_p")},
										[]any{alSym("+"), alSym("idx"), 1},
									},
								},
								40,
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("c"), 40}, alSym("is_vec_open")},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("idx"),
							[]any{alSym("+"), alSym("idx"), []any{alSym("if"), alSym("is_vec_open"), 2, 1}},
						},
						[]any{
							alSym("set!"),
							alSym("stk"),
							[]any{alSym("call"), "rt_b_cons", alSym("cur_items"), alSym("stk")},
						},
						[]any{alSym("set!"), alSym("cur_items"), []any{nil}},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("depth"), 512},
							[]any{
								alSym("storex"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("kbuf_i")},
								alSym("depth"),
								8,
								0,
								alSym("cur_k"),
							},
							[]any{
								alSym("set!"),
								alSym("kstk_ovf"),
								[]any{
									alSym("call"),
									"rt_b_cons",
									[]any{alSym("fix-word"), []any{alSym("shl"), alSym("cur_k"), 3}},
									alSym("kstk_ovf"),
								},
							},
						},
						[]any{alSym("set!"), alSym("depth"), []any{alSym("+"), alSym("depth"), 1}},
						[]any{alSym("set!"), alSym("cur_k"), []any{alSym("if"), alSym("is_vec_open"), 2, 1}},
						[]any{
							alSym("set!"),
							alSym("qstk"),
							[]any{alSym("call"), "rt_b_cons", alSym("cur_q"), alSym("qstk")},
						},
						[]any{alSym("set!"), alSym("cur_q"), []any{nil}},
						[]any{alSym("continue")},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("item"), alSym("val"), []any{nil}},
					[]any{alSym("is_dot"), alSym("i64"), 0},
					[]any{alSym("have_item"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("c"), 41},
					xaAirRtW1sRtW1sParseLispCoreCloseParenBody(),
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("have_item"), 0},
						[]any{alSym("or"), []any{alSym("=="), alSym("c"), 34}, []any{alSym("=="), alSym("c"), 124}},
					},
					xaAirRtW1sRtW1sParseLispCoreStringBody(),
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("have_item"), 0},
					xaAirRtW1sRtW1sParseLispCoreAtomBody(),
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur_q")}, 7},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("qc"), alSym("val"), alSym("cur_q")}},
						[]any{alSym("set!"), alSym("is_dot"), 0},
						[]any{
							alSym("while"),
							[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("qc")}, 7}, 1},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("qhead"), alSym("val"), []any{alSym("call"), "rt_b_car", alSym("qc")}},
									[]any{alSym("wrap"), alSym("val"), []any{alSym("call"), "rt_b_cons", alSym("item"), []any{nil}}},
								},
								[]any{
									alSym("set!"),
									alSym("item"),
									[]any{alSym("call"), "rt_b_cons", alSym("qhead"), alSym("wrap")},
								},
								[]any{alSym("set!"), alSym("qc"), []any{alSym("call"), "rt_b_cdr", alSym("qc")}},
							},
						},
						[]any{alSym("set!"), alSym("cur_q"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("b8"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("cur_k"), 4}, 0}, 8, 0},
						},
						[]any{
							alSym("b4"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("is_dot"), 0},
									[]any{alSym("!="), []any{alSym("and"), alSym("cur_k"), 64}, 0},
								},
								4,
								0,
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("cur_k"),
						[]any{alSym("or"), []any{alSym("and"), alSym("cur_k"), 67}, alSym("b8"), alSym("b4"), 64},
					},
				},
				[]any{
					alSym("set!"),
					alSym("cur_items"),
					[]any{alSym("call"), "rt_b_cons", alSym("item"), alSym("cur_items")},
				},
			},
		},
	}
}

// Close-paren (`)`) handler body of the parse-lisp scanner: pops one list frame, validates dangling quote state, reverses the accumulated items, and materialises vectors / dotted / proper lists before marking have_item.
// local
func xaAirRtW1sRtW1sParseLispCoreCloseParenBody() any {
	return []any{
		alSym("progn"),
		[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("idx"), 1}},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("depth"), 0},
			[]any{
				alSym("progn"),
				[]any{
					alSym("call-void"),
					"rt_w1s_pl_err_suffix",
					alSym("src"),
					alSym("idx"),
					alSym("slen"),
					[]any{alSym("data"), "rt_d_w1s_pl_unexp"},
				},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur_q")}, 7},
			[]any{
				alSym("progn"),
				[]any{
					alSym("call-void"),
					"rt_w1s_pl_err_suffix",
					alSym("src"),
					alSym("idx"),
					alSym("slen"),
					[]any{alSym("data"), "rt_d_w1s_pl_dang"},
				},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("fl"), alSym("i64"), alSym("cur_k")},
				[]any{alSym("fkind"), alSym("i64"), []any{alSym("and"), alSym("fl"), 3}},
				[]any{
					alSym("dot_penult"),
					alSym("b1"),
					[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 8}, 0},
				},
				[]any{alSym("ritems"), alSym("val"), alSym("cur_items")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("stk_p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("stk")}, 1}},
					},
				},
				[]any{alSym("set!"), alSym("cur_items"), []any{alSym("load"), alSym("val"), alSym("stk_p"), 8}},
				[]any{alSym("set!"), alSym("stk"), []any{alSym("load"), alSym("val"), alSym("stk_p"), 16}},
			},
			[]any{alSym("set!"), alSym("depth"), []any{alSym("-"), alSym("depth"), 1}},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("depth"), 512},
				[]any{
					alSym("set!"),
					alSym("cur_k"),
					[]any{
						alSym("loadx"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("kbuf_i")},
						alSym("depth"),
						8,
						0,
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("kp"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("kstk_ovf")}, 1}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("cur_k"),
						[]any{
							alSym("sar"),
							[]any{alSym("val->i64"), []any{alSym("load"), alSym("val"), alSym("kp"), 8}},
							3,
						},
					},
					[]any{alSym("set!"), alSym("kstk_ovf"), []any{alSym("load"), alSym("val"), alSym("kp"), 16}},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("qstk_p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("qstk")}, 1}},
					},
				},
				[]any{alSym("set!"), alSym("cur_q"), []any{alSym("load"), alSym("val"), alSym("qstk_p"), 8}},
				[]any{alSym("set!"), alSym("qstk"), []any{alSym("load"), alSym("val"), alSym("qstk_p"), 16}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("fkind"), 2},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						alSym("dot_penult"),
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_w1s_pl_err_suffix",
								alSym("src"),
								alSym("idx"),
								alSym("slen"),
								[]any{alSym("data"), "rt_d_w1s_pl_vdot"},
							},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("as_val"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("rev"), alSym("val"), []any{alSym("call"), "rt_fbip_reverse", alSym("ritems")}}},
							[]any{
								alSym("set!"),
								alSym("item"),
								[]any{alSym("call"), "rt_b_cons", alSym("sym_veclit"), alSym("rev")},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("vcnt"), alSym("i64"), 0}, []any{alSym("vc"), alSym("val"), alSym("ritems")}},
							[]any{
								alSym("while"),
								[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("vc")}, 7}, 1},
								[]any{alSym("set!"), alSym("vcnt"), []any{alSym("+"), alSym("vcnt"), 1}},
								[]any{
									alSym("set!"),
									alSym("vc"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("vc")}, 1}},
										16,
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("*"), alSym("vcnt"), 8}}},
									[]any{alSym("vp"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
									[]any{alSym("vi"), alSym("i64"), []any{alSym("-"), alSym("vcnt"), 1}},
									[]any{alSym("vr"), alSym("val"), alSym("ritems")},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("vp")},
									0,
									[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 104},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("vp")}, 8, alSym("vcnt")},
								[]any{
									alSym("while"),
									[]any{alSym(">="), alSym("vi"), 0},
									[]any{
										alSym("storex"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("vp"), 16}},
										alSym("vi"),
										8,
										0,
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("vr")}, 1}},
											8,
										},
									},
									[]any{
										alSym("set!"),
										alSym("vr"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("vr")}, 1}},
											16,
										},
									},
									[]any{alSym("set!"), alSym("vi"), []any{alSym("-"), alSym("vi"), 1}},
								},
								[]any{
									alSym("set!"),
									alSym("item"),
									[]any{alSym("i64->val"), []any{alSym("or"), alSym("vp"), 5}},
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						alSym("dot_penult"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("ritems")}, 7}, 1},
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{alSym("val->i64"), []any{alSym("call"), "rt_b_cdr", alSym("ritems")}},
								7,
							},
							1,
						},
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{alSym("val->i64"), []any{alSym("call"), "rt_b_cddr", alSym("ritems")}},
								7,
							},
							1,
						},
						[]any{
							alSym("=="),
							[]any{alSym("val->i64"), []any{alSym("call"), "rt_b_cadr", alSym("ritems")}},
							[]any{alSym("val->i64"), alSym("sym_dot")},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("acc"), alSym("val"), []any{alSym("call"), "rt_b_car", alSym("ritems")}},
							[]any{alSym("rc"), alSym("val"), []any{alSym("call"), "rt_b_cddr", alSym("ritems")}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("rc")}, 7}, 1},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{alSym("call"), "rt_b_cons", []any{alSym("call"), "rt_b_car", alSym("rc")}, alSym("acc")},
							},
							[]any{alSym("set!"), alSym("rc"), []any{alSym("call"), "rt_b_cdr", alSym("rc")}},
						},
						[]any{alSym("set!"), alSym("item"), alSym("acc")},
					},
					[]any{alSym("set!"), alSym("item"), []any{alSym("call"), "rt_fbip_reverse", alSym("ritems")}},
				},
			},
			[]any{alSym("set!"), alSym("have_item"), 1},
		},
	}
}

// String / `|symbol|` handler body of the parse-lisp scanner: scans the terminator (escape aware), interns the token (zero-alloc short-bar fast path) or decodes a copy / unescape, and marks have_item.
// local
func xaAirRtW1sRtW1sParseLispCoreStringBody() any {
	return []any{
		alSym("let"),
		[]any{
			[]any{alSym("term"), alSym("i64"), alSym("c")},
			[]any{alSym("has_esc"), alSym("i64"), 0},
			[]any{alSym("beg"), alSym("i64"), []any{alSym("+"), alSym("idx"), 1}},
			[]any{alSym("j"), alSym("i64"), []any{alSym("+"), alSym("idx"), 1}},
		},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("j"), alSym("slen")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ch"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("base_p")}, alSym("j")},
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("ch"), alSym("term")}, []any{alSym("break")}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ch"), 92},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("has_esc"), 1},
						[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 2}},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym(">="), alSym("j"), alSym("slen")},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("term"), 34},
					[]any{alSym("call-void"), "rt_w1s_pl_err", []any{alSym("data"), "rt_d_w1s_pl_ustr"}},
					[]any{alSym("call-void"), "rt_w1s_pl_err", []any{alSym("data"), "rt_d_w1s_pl_ubar"}},
				},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("j"), 1}},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("=="), alSym("term"), 124},
				[]any{alSym("=="), alSym("has_esc"), 0},
				[]any{alSym("<="), []any{alSym("-"), alSym("j"), alSym("beg")}, 512},
			},
			[]any{
				alSym("set!"),
				alSym("item"),
				[]any{
					alSym("call"),
					"rt_intern_buf_ptr",
					[]any{alSym("+"), alSym("base_p"), alSym("beg")},
					[]any{alSym("-"), alSym("j"), alSym("beg")},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("sv"),
						alSym("val"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("has_esc"), 0},
							[]any{
								alSym("call"),
								"rt_b_substring",
								alSym("src"),
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("beg"), 3}},
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("j"), 3}},
							},
							[]any{alSym("call"), "rt_w1s_pl_unesc", alSym("src"), alSym("beg"), alSym("j")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("term"), 34},
					[]any{alSym("set!"), alSym("item"), alSym("sv")},
					[]any{alSym("set!"), alSym("item"), []any{alSym("call"), "rt_b_string_to_symbol", alSym("sv")}},
				},
			},
		},
		[]any{alSym("set!"), alSym("have_item"), 1},
	}
}

// Atom handler body of the parse-lisp scanner: scans the token to the next delimiter and classifies it as `t` / `nil` / `.` / integer / BigInt / f64 / symbol before marking have_item.
// local
func xaAirRtW1sRtW1sParseLispCoreAtomBody() any {
	return []any{
		alSym("let"),
		[]any{
			[]any{alSym("beg"), alSym("i64"), alSym("idx")},
			[]any{alSym("j"), alSym("i64"), []any{alSym("+"), alSym("idx"), 1}},
		},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("j"), alSym("slen")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ch"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("base_p")}, alSym("j")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("delim_p")}, alSym("ch")},
						},
						0,
					},
					[]any{alSym("break")},
				},
				[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
			},
		},
		[]any{alSym("set!"), alSym("idx"), alSym("j")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("alen"), alSym("i64"), []any{alSym("-"), alSym("j"), alSym("beg")}},
				[]any{alSym("ap"), alSym("i64"), []any{alSym("+"), alSym("base_p"), alSym("beg")}},
				[]any{alSym("c0"), alSym("i64"), alSym("c")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("alen"), 1},
					[]any{alSym("=="), []any{alSym("or"), alSym("c0"), 32}, 116},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("set!"), alSym("item"), []any{alSym("true")}},
					[]any{alSym("set!"), alSym("have_item"), 1},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("have_item"), 0},
					[]any{alSym("=="), alSym("alen"), 3},
					[]any{alSym("=="), []any{alSym("or"), alSym("c0"), 32}, 110},
					[]any{
						alSym("=="),
						[]any{
							alSym("or"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("ap")}, 1},
							},
							32,
						},
						105,
					},
					[]any{
						alSym("=="),
						[]any{
							alSym("or"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("ap")}, 2},
							},
							32,
						},
						108,
					},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("set!"), alSym("item"), []any{nil}},
					[]any{alSym("set!"), alSym("have_item"), 1},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("have_item"), 0},
					[]any{alSym("=="), alSym("alen"), 1},
					[]any{alSym("=="), alSym("c0"), 46},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("set!"), alSym("item"), alSym("sym_dot")},
					[]any{alSym("set!"), alSym("is_dot"), 1},
					[]any{alSym("set!"), alSym("have_item"), 1},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("have_item"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ni"), alSym("i64"), 0},
						[]any{alSym("neg"), alSym("i64"), 0},
						[]any{alSym("is_int"), alSym("i64"), 1},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("c0"), 45},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("alen"), 1},
							[]any{alSym("set!"), alSym("is_int"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("neg"), 1},
								[]any{alSym("set!"), alSym("ni"), 1},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("is_int"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("acc"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("ni"), alSym("alen")},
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
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("ap")}, alSym("ni")},
												},
												48,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("<"), alSym("d"), 0}, []any{alSym(">"), alSym("d"), 9}},
										[]any{alSym("progn"), []any{alSym("set!"), alSym("is_int"), 0}, []any{alSym("break")}},
									},
									[]any{
										alSym("set!"),
										alSym("acc"),
										[]any{alSym("+"), []any{alSym("*"), alSym("acc"), 10}, alSym("d")},
									},
									[]any{alSym("set!"), alSym("ni"), []any{alSym("+"), alSym("ni"), 1}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("is_int"), 0},
								[]any{
									alSym("if"),
									[]any{alSym("<="), alSym("alen"), 18},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("neg"), 0},
											[]any{alSym("set!"), alSym("acc"), []any{alSym("-"), 0, alSym("acc")}},
										},
										[]any{
											alSym("set!"),
											alSym("item"),
											[]any{alSym("fix-word"), []any{alSym("shl"), alSym("acc"), 3}},
										},
										[]any{alSym("set!"), alSym("have_item"), 1},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("sub"),
												alSym("val"),
												[]any{
													alSym("call"),
													"rt_b_substring",
													alSym("src"),
													[]any{alSym("fix-word"), []any{alSym("shl"), alSym("beg"), 3}},
													[]any{alSym("fix-word"), []any{alSym("shl"), alSym("j"), 3}},
												},
											},
										},
										[]any{alSym("set!"), alSym("item"), []any{alSym("call"), "rt_b_string_to_number", alSym("sub")}},
										[]any{alSym("set!"), alSym("have_item"), 1},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("have_item"), 0},
							[]any{
								alSym("or"),
								[]any{alSym("u<="), []any{alSym("-"), alSym("c0"), 48}, 9},
								[]any{alSym("=="), alSym("c0"), 45},
								[]any{alSym("=="), alSym("c0"), 43},
								[]any{alSym("=="), alSym("c0"), 46},
							},
							[]any{alSym("!="), []any{alSym("call"), "rt_w1s_pl_is_fl", alSym("ap"), alSym("alen")}, 0},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sub"),
									alSym("val"),
									[]any{
										alSym("call"),
										"rt_b_substring",
										alSym("src"),
										[]any{alSym("fix-word"), []any{alSym("shl"), alSym("beg"), 3}},
										[]any{alSym("fix-word"), []any{alSym("shl"), alSym("j"), 3}},
									},
								},
							},
							[]any{alSym("set!"), alSym("item"), []any{alSym("call-rt"), "rt_b_f64", alSym("sub")}},
							[]any{alSym("set!"), alSym("have_item"), 1},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("have_item"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("alen"), 512},
								[]any{
									alSym("set!"),
									alSym("item"),
									[]any{alSym("call"), "rt_intern_buf_ptr", alSym("ap"), alSym("alen")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("sub"),
											alSym("val"),
											[]any{
												alSym("call"),
												"rt_b_substring",
												alSym("src"),
												[]any{alSym("fix-word"), []any{alSym("shl"), alSym("beg"), 3}},
												[]any{alSym("fix-word"), []any{alSym("shl"), alSym("j"), 3}},
											},
										},
									},
									[]any{alSym("set!"), alSym("item"), []any{alSym("call"), "rt_b_string_to_symbol", alSym("sub")}},
								},
							},
							[]any{alSym("set!"), alSym("have_item"), 1},
						},
					},
				},
			},
		},
	}
}

// Rebuilds the oversized `rt_w1s_parse_lisp_core` routine form from its inline head and 2 same-shard body pieces; the result is `equal` to the original.
// local
func xaAirRtW1sRtW1sParseLispCoreForm() any {
	return append(
		[]any{
			alSym("routine"),
			"rt_w1s_parse_lisp_core",
			[]any{[]any{alSym("src"), alSym("val")}, []any{alSym("as_val"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
		},
		xaAirRtW1sRtW1sParseLispCorePiece1(),
		xaAirRtW1sRtW1sParseLispCorePiece2(),
	)
}

// Part 1 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: call-free sbin major scanner + static-quoted driver and rt_w1s_gc_scan_obj_2gen.
// local
func xaAirRtW1sGcArenaRoutinesBPart01() any {
	return alCons(xaAirRtW1sGcWrapMajorFast(
		"rt_w1s_gc_scan_major_sbin_fast",
		xaAirRtW1sGcMajorSbinGeneric(),
		xaAirRtW1sGcMajorSbinPair(),
	), []any{
		[]any{
			alSym("routine"),
			"rt_w1s_gc_scan_major_loop_sbin",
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
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{alSym("scan_i"), alSym("i64"), 0},
					[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 8}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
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
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tab"), 0},
							[]any{
								alSym("tailcall"),
								"rt_w1s_gc_scan_major_loop",
								alSym("scan"),
								alSym("to_p"),
								alSym("ns"),
								alSym("nsz"),
								alSym("os"),
								alSym("osz"),
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("len"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8},
								},
								[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), 16}}},
							},
							[]any{
								alSym("while"),
								[]any{
									alSym("and"),
									[]any{alSym("<"), alSym("scan_i"), alSym("len")},
									[]any{
										alSym("!="),
										[]any{alSym("and"), []any{alSym("loadx"), alSym("i64"), alSym("ep"), alSym("scan_i"), 8, 0}, 1},
										0,
									},
								},
								[]any{alSym("set!"), alSym("scan_i"), []any{alSym("+"), alSym("scan_i"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("scan_i"), alSym("len")},
								[]any{
									alSym("tailcall"),
									"rt_w1s_gc_scan_major_loop",
									alSym("scan"),
									alSym("to_p"),
									alSym("ns"),
									alSym("nsz"),
									alSym("os"),
									alSym("osz"),
								},
							},
						},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("tp"), alSym("i64")}, []any{alSym("pause"), alSym("i64")}},
						[]any{
							alSym("call"),
							"rt_w1s_gc_scan_major_sbin_fast",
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
		[]any{
			alSym("routine"),
			"rt_w1s_gc_scan_obj_2gen",
			[]any{
				[]any{alSym("p"), alSym("i64")},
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
				alSym("let*"),
				[]any{
					[]any{
						alSym("hdr"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
					},
					[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
					[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 8},
					[]any{
						alSym("progn"),
						[]any{
							alSym("call-void"),
							"rt_w1s_gc_scan_range_2gen",
							[]any{alSym("+"), alSym("p"), 8},
							[]any{alSym("+"), alSym("p"), 24},
							alSym("ns"),
							alSym("ne"),
							alSym("os"),
							alSym("oe"),
							alSym("to_slot"),
							alSym("is_maj"),
						},
						[]any{alSym("ret"), []any{alSym("+"), alSym("p"), 24}},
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
						[]any{
							alSym("call-void"),
							"rt_w1s_gc_scan_range_2gen",
							[]any{alSym("+"), alSym("p"), 8},
							[]any{alSym("+"), alSym("p"), 16},
							alSym("ns"),
							alSym("ne"),
							alSym("os"),
							alSym("oe"),
							alSym("to_slot"),
							alSym("is_maj"),
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 32},
							[]any{
								alSym("call-void"),
								"rt_w1s_gc_scan_range_2gen",
								[]any{alSym("+"), alSym("p"), 32},
								[]any{alSym("+"), alSym("p"), alSym("totb")},
								alSym("ns"),
								alSym("ne"),
								alSym("os"),
								alSym("oe"),
								alSym("to_slot"),
								alSym("is_maj"),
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
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 8}},
												0,
											},
										},
									},
									[]any{
										alSym("call-void"),
										"rt_w1s_gc_scan_range_2gen",
										[]any{alSym("+"), alSym("p"), 16},
										[]any{alSym("+"), alSym("p"), []any{alSym("+"), 16, []any{alSym("*"), alSym("n"), 8}}},
										alSym("ns"),
										alSym("ne"),
										alSym("os"),
										alSym("oe"),
										alSym("to_slot"),
										alSym("is_maj"),
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sub"), 168},
									[]any{
										alSym("call-void"),
										"rt_w1s_gc_scan_range_2gen",
										[]any{alSym("+"), alSym("p"), 16},
										[]any{alSym("+"), alSym("p"), 24},
										alSym("ns"),
										alSym("ne"),
										alSym("os"),
										alSym("oe"),
										alSym("to_slot"),
										alSym("is_maj"),
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("sub"), 232},
										[]any{
											alSym("call-void"),
											"rt_w1s_gc_scan_range_2gen",
											[]any{alSym("+"), alSym("p"), 16},
											[]any{alSym("+"), alSym("p"), alSym("totb")},
											alSym("ns"),
											alSym("ne"),
											alSym("os"),
											alSym("oe"),
											alSym("to_slot"),
											alSym("is_maj"),
										},
									},
								},
							},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("+"), alSym("p"), alSym("totb")}},
			},
		},
	})
}

// Part 2a of the xa-air-rt-w1s-gc-arena-routines-b bundle: static-quoted rt_w1s_gc_copy_nursery and rt_w1s_gc_scan_range_minor (>= 128 cells).
// local
func xaAirRtW1sGcArenaRoutinesBPart02a() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_gc_copy_nursery",
			[]any{
				[]any{alSym("obj"), alSym("i64")},
				[]any{alSym("tg"), alSym("i64")},
				[]any{alSym("to_slot"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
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
						[]any{
							alSym("dst"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("to_slot")}, 0},
						},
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
						[]any{alSym("u>="), alSym("totb"), 56},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("off"), alSym("i64"), []any{alSym("-"), alSym("totb"), 32}}},
							[]any{
								alSym("while"),
								[]any{alSym(">"), alSym("off"), 8},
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
								[]any{alSym("set!"), alSym("off"), []any{alSym("-"), alSym("off"), 32}},
							},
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
		[]any{
			alSym("routine"),
			"rt_w1s_gc_scan_range_minor",
			[]any{
				[]any{alSym("s_i"), alSym("i64")},
				[]any{alSym("e_i"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("nsz"), alSym("i64")},
				[]any{alSym("to_slot"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), alSym("s_i")},
					[]any{
						alSym("tagged_span"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), alSym("nsz"), 7}, -8},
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
						alSym("let"),
						[]any{
							[]any{
								alSym("ov"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), []any{alSym("-"), alSym("ov"), alSym("ns")}, alSym("tagged_span")},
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
													alSym("progn"),
													[]any{alSym("store"), alSym("i64"), alSym("to_p"), 0, alSym("chdr")},
													[]any{
														alSym("let"),
														[]any{[]any{alSym("ctot"), alSym("i64"), []any{alSym("shr"), alSym("chdr"), 8}}},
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

// Part 2b of the xa-air-rt-w1s-gc-arena-routines-b bundle: static-quoted leaf frame-chain and remset minor scanners (>= 128 cells).
// local
func xaAirRtW1sGcArenaRoutinesBPart02b() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_gc_scan_frames_minor",
			[]any{
				[]any{alSym("start_fp"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("nsz"), alSym("i64")},
				[]any{alSym("to_slot"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur_fp"), alSym("i64"), alSym("start_fp")},
					[]any{
						alSym("tagged_span"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), alSym("nsz"), 7}, -8},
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
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("cur_fp"), 0},
						[]any{alSym("=="), []any{alSym("and"), alSym("cur_fp"), 7}, 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nslots"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur_fp"), 8}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("nslots"), 0},
								[]any{alSym("<"), alSym("nslots"), 65536},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("cur"),
										alSym("i64"),
										[]any{
											alSym("-"),
											alSym("cur_fp"),
											[]any{alSym("shl"), []any{alSym("+"), alSym("nslots"), 1}, 3},
										},
									},
									[]any{alSym("e_i"), alSym("i64"), []any{alSym("-"), alSym("cur_fp"), 8}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("u<"), alSym("cur"), alSym("e_i")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("ov"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("u<"), []any{alSym("-"), alSym("ov"), alSym("ns")}, alSym("tagged_span")},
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
																	alSym("progn"),
																	[]any{alSym("store"), alSym("i64"), alSym("to_p"), 0, alSym("chdr")},
																	[]any{
																		alSym("let"),
																		[]any{[]any{alSym("ctot"), alSym("i64"), []any{alSym("shr"), alSym("chdr"), 8}}},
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
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 8}},
								},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("cur_fp"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_fp")}, 0},
					},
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

// Part 2 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 4 leaf minor-GC root/remset/copy scanners.
// local
func xaAirRtW1sGcArenaRoutinesBPart02() any {
	return append(
		xaAirRtW1sGcArenaRoutinesBPart02a(),
		append(xaAirRtW1sGcArenaRoutinesBPart02b(), []any{xaAirRtW1sGcScanRemsetMinorForm()}),
	)
}

// Part 3 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: oversized `rt_w1s_gc_scan_minor_loop` factored via xa-air-rt-w1s-rt-w1s-gc-scan-minor-loop-form.
// local
func xaAirRtW1sGcArenaRoutinesBPart03() any {
	return []any{xaAirRtW1sRtW1sGcScanMinorLoopForm()}
}

// Part 4 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
// local
func xaAirRtW1sGcArenaRoutinesBPart04() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_gc_scan_obj_minor",
			[]any{
				[]any{alSym("p"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("nsz"), alSym("i64")},
				[]any{alSym("to_slot"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					[]any{alSym("hdr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pp"), 0}},
					[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
					[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 8},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ov0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pp"), 8}},
							[]any{alSym("tg0"), alSym("i64"), []any{alSym("and"), alSym("ov0"), 7}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("tg0"), 0}, []any{alSym("!="), alSym("ov0"), 7}},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("obj0"), alSym("i64"), []any{alSym("-"), alSym("ov0"), alSym("tg0")}}},
								[]any{
									alSym("if"),
									[]any{alSym("u<"), []any{alSym("-"), alSym("obj0"), alSym("ns")}, alSym("nsz")},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("pp"),
										8,
										[]any{alSym("call"), "rt_w1s_gc_copy_nursery", alSym("obj0"), alSym("tg0"), alSym("to_slot")},
									},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("ov1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pp"), 16}},
								[]any{alSym("tg1"), alSym("i64"), []any{alSym("and"), alSym("ov1"), 7}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym("!="), alSym("tg1"), 0}, []any{alSym("!="), alSym("ov1"), 7}},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("obj1"), alSym("i64"), []any{alSym("-"), alSym("ov1"), alSym("tg1")}}},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), []any{alSym("-"), alSym("obj1"), alSym("ns")}, alSym("nsz")},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("pp"),
											16,
											[]any{alSym("call"), "rt_w1s_gc_copy_nursery", alSym("obj1"), alSym("tg1"), alSym("to_slot")},
										},
									},
								},
							},
						},
						[]any{alSym("ret"), []any{alSym("+"), alSym("p"), 24}},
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
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("ov"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pp"), 8}},
								[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("ov"), 7}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym("!="), alSym("tg"), 0}, []any{alSym("!="), alSym("ov"), 7}},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("ov"), alSym("tg")}}},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("ns")}, alSym("nsz")},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("pp"),
											8,
											[]any{alSym("call"), "rt_w1s_gc_copy_nursery", alSym("obj"), alSym("tg"), alSym("to_slot")},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 32},
							[]any{
								alSym("call-void"),
								"rt_w1s_gc_scan_range_minor",
								[]any{alSym("+"), alSym("p"), 32},
								[]any{alSym("+"), alSym("p"), alSym("totb")},
								alSym("ns"),
								alSym("nsz"),
								alSym("to_slot"),
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 104},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pp"), 8}}},
									[]any{
										alSym("call-void"),
										"rt_w1s_gc_scan_range_minor",
										[]any{alSym("+"), alSym("p"), 16},
										[]any{alSym("+"), alSym("p"), []any{alSym("+"), 16, []any{alSym("*"), alSym("n"), 8}}},
										alSym("ns"),
										alSym("nsz"),
										alSym("to_slot"),
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sub"), 168},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("ov"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pp"), 16}},
											[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("ov"), 7}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("and"), []any{alSym("!="), alSym("tg"), 0}, []any{alSym("!="), alSym("ov"), 7}},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("ov"), alSym("tg")}}},
												[]any{
													alSym("if"),
													[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("ns")}, alSym("nsz")},
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("pp"),
														16,
														[]any{alSym("call"), "rt_w1s_gc_copy_nursery", alSym("obj"), alSym("tg"), alSym("to_slot")},
													},
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("sub"), 232},
										[]any{
											alSym("call-void"),
											"rt_w1s_gc_scan_range_minor",
											[]any{alSym("+"), alSym("p"), 16},
											[]any{alSym("+"), alSym("p"), alSym("totb")},
											alSym("ns"),
											alSym("nsz"),
											alSym("to_slot"),
										},
									},
								},
							},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("+"), alSym("p"), alSym("totb")}},
			},
		},
	}
}

// Part 5 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
// local
func xaAirRtW1sGcArenaRoutinesBPart05() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_gc_scan_all_roots_minor",
			[]any{
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("nsz"), alSym("i64")},
				[]any{alSym("to_slot"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("call-void"),
				"rt_w1s_gc_scan_frames_minor",
				[]any{alSym("fp-get")},
				alSym("ns"),
				alSym("nsz"),
				alSym("to_slot"),
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("seg"), alSym("i64"), []any{alSym("tc-load"), alSym("ffi-saved-fp")}}},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("seg"), 0},
						[]any{alSym("=="), []any{alSym("and"), alSym("seg"), 7}, 0},
					},
					[]any{
						alSym("call-void"),
						"rt_w1s_gc_scan_frames_minor",
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("seg")}, 8},
						alSym("ns"),
						alSym("nsz"),
						alSym("to_slot"),
					},
					[]any{
						alSym("set!"),
						alSym("seg"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("seg")}, 0},
					},
				},
			},
			[]any{
				alSym("call-void"),
				"rt_w1s_gc_scan_range_minor",
				[]any{alSym("+"), alSym("tc"), 232},
				[]any{alSym("+"), alSym("tc"), 264},
				alSym("ns"),
				alSym("nsz"),
				alSym("to_slot"),
			},
			[]any{
				alSym("call-void"),
				"rt_w1s_gc_scan_range_minor",
				[]any{alSym("+"), alSym("tc"), 65480},
				[]any{alSym("+"), alSym("tc"), 65488},
				alSym("ns"),
				alSym("nsz"),
				alSym("to_slot"),
			},
			[]any{
				alSym("call-void"),
				"rt_w1s_gc_scan_range_minor",
				[]any{alSym("+"), alSym("tc"), 69744},
				[]any{alSym("+"), alSym("tc"), 69800},
				alSym("ns"),
				alSym("nsz"),
				alSym("to_slot"),
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("jrs"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
							0,
						},
					},
					[]any{
						alSym("jre"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
							0,
						},
					},
					[]any{
						alSym("jrs2"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
							0,
						},
					},
					[]any{
						alSym("jre2"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 488}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("jrs"), 0},
						[]any{alSym("u<"), alSym("jrs"), alSym("jre")},
					},
					[]any{
						alSym("call-void"),
						"rt_w1s_gc_scan_range_minor",
						alSym("jrs"),
						alSym("jre"),
						alSym("ns"),
						alSym("nsz"),
						alSym("to_slot"),
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("jrs2"), 0},
						[]any{alSym("u<"), alSym("jrs2"), alSym("jre2")},
					},
					[]any{
						alSym("call-void"),
						"rt_w1s_gc_scan_range_minor",
						alSym("jrs2"),
						alSym("jre2"),
						alSym("ns"),
						alSym("nsz"),
						alSym("to_slot"),
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("jnode"),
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
						alSym("while"),
						[]any{alSym("!="), alSym("jnode"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("cs"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jnode"), 33554408}},
										0,
									},
								},
								[]any{
									alSym("ce"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jnode"), 33554416}},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("u<"), alSym("cs"), alSym("ce")},
									[]any{alSym("!="), alSym("cs"), alSym("jrs")},
									[]any{alSym("!="), alSym("cs"), alSym("jrs2")},
								},
								[]any{
									alSym("call-void"),
									"rt_w1s_gc_scan_range_minor",
									alSym("cs"),
									alSym("ce"),
									alSym("ns"),
									alSym("nsz"),
									alSym("to_slot"),
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("jnode"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jnode"), 33554424}},
								0,
							},
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("eargc"), alSym("i64"), []any{alSym("tc-load"), alSym("extra-argc")}}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("eargc"), 0},
					[]any{
						alSym("call-void"),
						"rt_w1s_gc_scan_range_minor",
						[]any{alSym("+"), alSym("tc"), 512},
						[]any{alSym("+"), alSym("tc"), []any{alSym("+"), 512, []any{alSym("*"), alSym("eargc"), 8}}},
						alSym("ns"),
						alSym("nsz"),
						alSym("to_slot"),
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("non-main")}, 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("sr_s"), alSym("i64"), []any{alSym("sym-addr"), "rt_static_roots_start"}},
							[]any{alSym("sr_e"), alSym("i64"), []any{alSym("sym-addr"), "rt_static_roots_end"}},
							[]any{alSym("mg_s"), alSym("i64"), []any{alSym("sym-addr"), "xa_mut_globals_start"}},
							[]any{alSym("mg_e"), alSym("i64"), []any{alSym("sym-addr"), "xa_mut_globals_end"}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("sr_s"), alSym("sr_e")},
							[]any{
								alSym("call-void"),
								"rt_w1s_gc_scan_range_minor",
								alSym("sr_s"),
								alSym("sr_e"),
								alSym("ns"),
								alSym("nsz"),
								alSym("to_slot"),
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("mg_s"), alSym("mg_e")},
							[]any{
								alSym("call-void"),
								"rt_w1s_gc_scan_range_minor",
								alSym("mg_s"),
								alSym("mg_e"),
								alSym("ns"),
								alSym("nsz"),
								alSym("to_slot"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_const_frozen"}},
								0,
							},
							0,
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("cg_s"), alSym("i64"), []any{alSym("sym-addr"), "xa_const_globals_start"}},
								[]any{alSym("cg_e"), alSym("i64"), []any{alSym("sym-addr"), "xa_const_globals_end"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("cg_s"), alSym("cg_e")},
								[]any{
									alSym("call-void"),
									"rt_w1s_gc_scan_range_minor",
									alSym("cg_s"),
									alSym("cg_e"),
									alSym("ns"),
									alSym("nsz"),
									alSym("to_slot"),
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
						alSym("hmask"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73696}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("hmask"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("hi"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("hi"), 62},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("shr"), alSym("hmask"), alSym("hi")}, 1}, 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("hslot"),
											alSym("i64"),
											[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 72704}, []any{alSym("shl"), alSym("hi"), 4}},
										},
									},
									[]any{
										alSym("call-void"),
										"rt_w1s_gc_scan_range_minor",
										alSym("hslot"),
										[]any{alSym("+"), alSym("hslot"), 8},
										alSym("ns"),
										alSym("nsz"),
										alSym("to_slot"),
									},
								},
							},
							[]any{alSym("set!"), alSym("hi"), []any{alSym("+"), alSym("hi"), 1}},
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("rcnt"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-count")}},
					[]any{alSym("rbuf"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-buf")}},
					[]any{alSym("ri"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("!="), alSym("rbuf"), 0}, []any{alSym(">"), alSym("rcnt"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("ri"), alSym("rcnt")},
						[]any{
							alSym("set!"),
							alSym("ri"),
							[]any{
								alSym("call"),
								"rt_w1s_gc_scan_remset_minor",
								alSym("rbuf"),
								alSym("ri"),
								alSym("rcnt"),
								alSym("ns"),
								alSym("nsz"),
								alSym("to_slot"),
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("ri"), alSym("rcnt")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("wob"),
										alSym("i64"),
										[]any{
											alSym("-"),
											[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rbuf")}, alSym("ri"), 8, 0},
											1,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("and"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wob")}, 0},
											1,
										},
										0,
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("_wnx"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_w1s_gc_scan_obj_minor",
													alSym("wob"),
													alSym("ns"),
													alSym("nsz"),
													alSym("to_slot"),
												},
											},
										},
										[]any{alSym("set!"), alSym("_wnx"), 0},
									},
								},
								[]any{alSym("set!"), alSym("ri"), []any{alSym("+"), alSym("ri"), 1}},
							},
						},
					},
				},
			},
		},
	}
}

// Part 6 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 2 routines.
// local
func xaAirRtW1sGcArenaRoutinesBPart06() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_gc_sweep_syms_2gen",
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
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("weak-sym-head")}, 0},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
								0,
							},
							0,
						},
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{alSym("tc-load"), alSym("weak-sym-dirty")},
								[]any{alSym("select"), []any{alSym("!="), alSym("is_maj"), 0}, 3, 1},
							},
							0,
						},
					},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("tailcall"),
				"rt_w1s_gc_sweep_syms_slow",
				alSym("tc"),
				alSym("ns"),
				alSym("ne"),
				alSym("os"),
				alSym("oe"),
				alSym("is_maj"),
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_gc_sweep_syms_slow",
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
					[]any{alSym("prev_addr"), alSym("i64"), []any{alSym("+"), alSym("tc"), 104}},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("tc-load"), alSym("weak-sym-head")}},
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
					alSym("while"),
					[]any{alSym("!="), alSym("cur"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nxt"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 24}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u<"), []any{alSym("-"), alSym("cur"), alSym("ns")}, alSym("nsz")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("cur"), alSym("os")}, alSym("osz")},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("hdr"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 1}, 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("moved"), alSym("i64"), []any{alSym("-"), alSym("hdr"), 1}}},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("prev_addr")},
											0,
											alSym("moved"),
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("moved"), 24}},
											0,
											alSym("nxt"),
										},
										[]any{alSym("set!"), alSym("prev_addr"), []any{alSym("+"), alSym("moved"), 24}},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("prev_addr")},
											0,
											alSym("nxt"),
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("wsp"),
													alSym("ptr"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_weak_swept"}},
												},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("wsp"),
												0,
												[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("wsp"), 0}, 1},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("prev_addr"), []any{alSym("+"), alSym("cur"), 24}},
						},
						[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
					},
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
					[]any{
						alSym("let"),
						[]any{[]any{alSym("dirty"), alSym("i64"), []any{alSym("tc-load"), alSym("weak-sym-dirty")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("dirty"), 1}, 0},
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("is_maj"), 0},
									[]any{alSym("!="), []any{alSym("and"), alSym("dirty"), 2}, 0},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("bkts"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
											0,
										},
									},
									[]any{
										alSym("bend"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("is_maj"), 0},
											[]any{alSym("+"), alSym("bkts"), 131072},
											alSym("bkts"),
										},
									},
									[]any{alSym("bp"), alSym("i64"), alSym("bkts")},
									[]any{
										alSym("any_surv"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_w2p_sym_sweep_table",
											alSym("ns"),
											alSym("nsz"),
											alSym("os"),
											alSym("osz"),
											alSym("is_maj"),
										},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("u<"), alSym("bp"), alSym("bend")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("scur"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bp")}, 0},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("scur"), 0},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("pa"), alSym("i64"), alSym("bp")}},
												[]any{
													alSym("while"),
													[]any{alSym("!="), alSym("scur"), 0},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("snxt"),
																alSym("i64"),
																[]any{
																	alSym("load"),
																	alSym("i64"),
																	[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("scur"), 24}},
																	0,
																},
															},
														},
														[]any{
															alSym("if"),
															[]any{
																alSym("or"),
																[]any{alSym("u<"), []any{alSym("-"), alSym("scur"), alSym("ns")}, alSym("nsz")},
																[]any{alSym("u<"), []any{alSym("-"), alSym("scur"), alSym("os")}, alSym("osz")},
															},
															[]any{
																alSym("let"),
																[]any{
																	[]any{
																		alSym("hdr"),
																		alSym("i64"),
																		[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scur")}, 0},
																	},
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 1}, 0},
																	[]any{
																		alSym("let"),
																		[]any{[]any{alSym("moved"), alSym("i64"), []any{alSym("-"), alSym("hdr"), 1}}},
																		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa")}, 0, alSym("moved")},
																		[]any{
																			alSym("store"),
																			alSym("i64"),
																			[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("moved"), 24}},
																			0,
																			alSym("snxt"),
																		},
																		[]any{alSym("set!"), alSym("pa"), []any{alSym("+"), alSym("moved"), 24}},
																		[]any{alSym("set!"), alSym("any_surv"), 1},
																	},
																	[]any{
																		alSym("progn"),
																		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa")}, 0, alSym("snxt")},
																		[]any{
																			alSym("let"),
																			[]any{
																				[]any{
																					alSym("wsp"),
																					alSym("ptr"),
																					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_weak_swept"}},
																				},
																			},
																			[]any{
																				alSym("store"),
																				alSym("i64"),
																				alSym("wsp"),
																				0,
																				[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("wsp"), 0}, 1},
																			},
																		},
																	},
																},
															},
															[]any{alSym("set!"), alSym("pa"), []any{alSym("+"), alSym("scur"), 24}},
														},
														[]any{alSym("set!"), alSym("scur"), alSym("snxt")},
													},
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("bp"), []any{alSym("+"), alSym("bp"), 8}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("is_maj"), 0},
									[]any{
										alSym("tc-store"),
										alSym("weak-sym-dirty"),
										[]any{alSym("if"), []any{alSym("!="), alSym("any_surv"), 0}, 2, 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("tc-load"), alSym("old-start")}, 0},
										[]any{
											alSym("tc-store"),
											alSym("weak-sym-dirty"),
											[]any{alSym("if"), []any{alSym("!="), alSym("any_surv"), 0}, 1, 0},
										},
										[]any{
											alSym("tc-store"),
											alSym("weak-sym-dirty"),
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("!="), alSym("any_surv"), 0},
													[]any{alSym("!="), []any{alSym("and"), alSym("dirty"), 2}, 0},
												},
												2,
												0,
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
		[]any{
			alSym("routine"),
			"rt_gc_scan_obj",
			[]any{
				[]any{alSym("p"), alSym("i64")},
				[]any{alSym("from_s"), alSym("i64")},
				[]any{alSym("from_e"), alSym("i64")},
				[]any{alSym("to_ptr_slot"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1s_gc_scan_obj_2gen",
				alSym("p"),
				alSym("from_s"),
				alSym("from_e"),
				0,
				0,
				alSym("to_ptr_slot"),
				0,
			},
		},
	}
}

// Part 7 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
// local
func xaAirRtW1sGcArenaRoutinesBPart07() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_gc_scan_all_roots",
			[]any{
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("ne"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("oe"), alSym("i64")},
				[]any{alSym("to_slot"), alSym("i64")},
				[]any{alSym("is_maj"), alSym("i64")},
				[]any{alSym("scan_rem"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cur_fp"), alSym("i64"), []any{alSym("fp-get")}}},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("cur_fp"), 0},
						[]any{alSym("=="), []any{alSym("and"), alSym("cur_fp"), 7}, 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nslots"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur_fp"), 8}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("nslots"), 0},
								[]any{alSym("<"), alSym("nslots"), 65536},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("s_beg"),
										alSym("i64"),
										[]any{alSym("-"), alSym("cur_fp"), []any{alSym("*"), []any{alSym("+"), alSym("nslots"), 1}, 8}},
									},
									[]any{alSym("s_end"), alSym("i64"), []any{alSym("-"), alSym("cur_fp"), 8}},
								},
								[]any{
									alSym("call-void"),
									"rt_w1s_gc_scan_range_2gen",
									alSym("s_beg"),
									alSym("s_end"),
									alSym("ns"),
									alSym("ne"),
									alSym("os"),
									alSym("oe"),
									alSym("to_slot"),
									alSym("is_maj"),
								},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("cur_fp"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_fp")}, 0},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("seg"), alSym("i64"), []any{alSym("tc-load"), alSym("ffi-saved-fp")}}},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("seg"), 0},
						[]any{alSym("=="), []any{alSym("and"), alSym("seg"), 7}, 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sfp"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("seg")}, 8},
							},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("sfp"), 0},
								[]any{alSym("=="), []any{alSym("and"), alSym("sfp"), 7}, 0},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("nslots"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("sfp"), 8}},
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">"), alSym("nslots"), 0},
										[]any{alSym("<"), alSym("nslots"), 65536},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("s_beg"),
												alSym("i64"),
												[]any{alSym("-"), alSym("sfp"), []any{alSym("*"), []any{alSym("+"), alSym("nslots"), 1}, 8}},
											},
											[]any{alSym("s_end"), alSym("i64"), []any{alSym("-"), alSym("sfp"), 8}},
										},
										[]any{
											alSym("call-void"),
											"rt_w1s_gc_scan_range_2gen",
											alSym("s_beg"),
											alSym("s_end"),
											alSym("ns"),
											alSym("ne"),
											alSym("os"),
											alSym("oe"),
											alSym("to_slot"),
											alSym("is_maj"),
										},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("sfp"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sfp")}, 0},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("seg"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("seg")}, 0},
					},
				},
			},
			[]any{
				alSym("call-void"),
				"rt_w1s_gc_scan_range_2gen",
				[]any{alSym("+"), alSym("tc"), 232},
				[]any{alSym("+"), alSym("tc"), 264},
				alSym("ns"),
				alSym("ne"),
				alSym("os"),
				alSym("oe"),
				alSym("to_slot"),
				alSym("is_maj"),
			},
			[]any{
				alSym("call-void"),
				"rt_w1s_gc_scan_range_2gen",
				[]any{alSym("+"), alSym("tc"), 65480},
				[]any{alSym("+"), alSym("tc"), 65488},
				alSym("ns"),
				alSym("ne"),
				alSym("os"),
				alSym("oe"),
				alSym("to_slot"),
				alSym("is_maj"),
			},
			[]any{
				alSym("call-void"),
				"rt_w1s_gc_scan_range_2gen",
				[]any{alSym("+"), alSym("tc"), 69744},
				[]any{alSym("+"), alSym("tc"), 69800},
				alSym("ns"),
				alSym("ne"),
				alSym("os"),
				alSym("oe"),
				alSym("to_slot"),
				alSym("is_maj"),
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("jrs"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
							0,
						},
					},
					[]any{
						alSym("jre"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
							0,
						},
					},
					[]any{
						alSym("jrs2"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
							0,
						},
					},
					[]any{
						alSym("jre2"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 488}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("jrs"), 0},
						[]any{alSym("u<"), alSym("jrs"), alSym("jre")},
					},
					[]any{
						alSym("call-void"),
						"rt_w1s_gc_scan_range_2gen",
						alSym("jrs"),
						alSym("jre"),
						alSym("ns"),
						alSym("ne"),
						alSym("os"),
						alSym("oe"),
						alSym("to_slot"),
						alSym("is_maj"),
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("jrs2"), 0},
						[]any{alSym("u<"), alSym("jrs2"), alSym("jre2")},
					},
					[]any{
						alSym("call-void"),
						"rt_w1s_gc_scan_range_2gen",
						alSym("jrs2"),
						alSym("jre2"),
						alSym("ns"),
						alSym("ne"),
						alSym("os"),
						alSym("oe"),
						alSym("to_slot"),
						alSym("is_maj"),
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("jnode"),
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
						alSym("while"),
						[]any{alSym("!="), alSym("jnode"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("cs"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jnode"), 33554408}},
										0,
									},
								},
								[]any{
									alSym("ce"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jnode"), 33554416}},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("u<"), alSym("cs"), alSym("ce")},
									[]any{alSym("!="), alSym("cs"), alSym("jrs")},
									[]any{alSym("!="), alSym("cs"), alSym("jrs2")},
								},
								[]any{
									alSym("call-void"),
									"rt_w1s_gc_scan_range_2gen",
									alSym("cs"),
									alSym("ce"),
									alSym("ns"),
									alSym("ne"),
									alSym("os"),
									alSym("oe"),
									alSym("to_slot"),
									alSym("is_maj"),
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("jnode"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jnode"), 33554424}},
								0,
							},
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("eargc"), alSym("i64"), []any{alSym("tc-load"), alSym("extra-argc")}}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("eargc"), 0},
					[]any{
						alSym("call-void"),
						"rt_w1s_gc_scan_range_2gen",
						[]any{alSym("+"), alSym("tc"), 512},
						[]any{alSym("+"), alSym("tc"), []any{alSym("+"), 512, []any{alSym("*"), alSym("eargc"), 8}}},
						alSym("ns"),
						alSym("ne"),
						alSym("os"),
						alSym("oe"),
						alSym("to_slot"),
						alSym("is_maj"),
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("non-main")}, 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("sr_s"), alSym("i64"), []any{alSym("sym-addr"), "rt_static_roots_start"}},
							[]any{alSym("sr_e"), alSym("i64"), []any{alSym("sym-addr"), "rt_static_roots_end"}},
							[]any{alSym("mg_s"), alSym("i64"), []any{alSym("sym-addr"), "xa_mut_globals_start"}},
							[]any{alSym("mg_e"), alSym("i64"), []any{alSym("sym-addr"), "xa_mut_globals_end"}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("sr_s"), alSym("sr_e")},
							[]any{
								alSym("call-void"),
								"rt_w1s_gc_scan_range_2gen",
								alSym("sr_s"),
								alSym("sr_e"),
								alSym("ns"),
								alSym("ne"),
								alSym("os"),
								alSym("oe"),
								alSym("to_slot"),
								alSym("is_maj"),
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("mg_s"), alSym("mg_e")},
							[]any{
								alSym("call-void"),
								"rt_w1s_gc_scan_range_2gen",
								alSym("mg_s"),
								alSym("mg_e"),
								alSym("ns"),
								alSym("ne"),
								alSym("os"),
								alSym("oe"),
								alSym("to_slot"),
								alSym("is_maj"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_const_frozen"}},
								0,
							},
							0,
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("cg_s"), alSym("i64"), []any{alSym("sym-addr"), "xa_const_globals_start"}},
								[]any{alSym("cg_e"), alSym("i64"), []any{alSym("sym-addr"), "xa_const_globals_end"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("cg_s"), alSym("cg_e")},
								[]any{
									alSym("call-void"),
									"rt_w1s_gc_scan_range_2gen",
									alSym("cg_s"),
									alSym("cg_e"),
									alSym("ns"),
									alSym("ne"),
									alSym("os"),
									alSym("oe"),
									alSym("to_slot"),
									alSym("is_maj"),
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("scan_rem"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("rcnt"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-count")}},
						[]any{alSym("rbuf"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-buf")}},
						[]any{alSym("ri"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("!="), alSym("rbuf"), 0}, []any{alSym(">"), alSym("rcnt"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("ri"), alSym("rcnt")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("slot_addr"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rbuf")}, alSym("ri"), 8, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("slot_addr"), 1}, 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("wob"), alSym("i64"), []any{alSym("-"), alSym("slot_addr"), 1}}},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("=="), alSym("is_maj"), 0},
												[]any{
													alSym("=="),
													[]any{
														alSym("and"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wob")}, 0},
														1,
													},
													0,
												},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("_wnx"),
														alSym("i64"),
														[]any{
															alSym("call"),
															"rt_w1s_gc_scan_obj_2gen",
															alSym("wob"),
															alSym("ns"),
															alSym("ne"),
															alSym("os"),
															alSym("oe"),
															alSym("to_slot"),
															alSym("is_maj"),
														},
													},
												},
												[]any{alSym("set!"), alSym("_wnx"), 0},
											},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("ov"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot_addr")}, 0},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), []any{alSym("and"), alSym("ov"), 7}, 0},
												[]any{alSym("!="), alSym("ov"), 7},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("nv"),
														alSym("i64"),
														[]any{
															alSym("call"),
															"rt_w1s_gc_copy_2gen",
															alSym("ov"),
															alSym("ns"),
															alSym("ne"),
															alSym("os"),
															alSym("oe"),
															alSym("to_slot"),
															alSym("is_maj"),
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("nv"), alSym("ov")},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("slot_addr")},
														0,
														alSym("nv"),
													},
												},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("ri"), []any{alSym("+"), alSym("ri"), 1}},
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("hmask"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73696}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("hmask"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("hi"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("hi"), 62},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("shr"), alSym("hmask"), alSym("hi")}, 1}, 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("hslot"),
											alSym("i64"),
											[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 72704}, []any{alSym("shl"), alSym("hi"), 4}},
										},
									},
									[]any{
										alSym("call-void"),
										"rt_w1s_gc_scan_range_2gen",
										alSym("hslot"),
										[]any{alSym("+"), alSym("hslot"), 8},
										alSym("ns"),
										alSym("ne"),
										alSym("os"),
										alSym("oe"),
										alSym("to_slot"),
										alSym("is_maj"),
									},
								},
							},
							[]any{alSym("set!"), alSym("hi"), []any{alSym("+"), alSym("hi"), 1}},
						},
					},
				},
			},
		},
	}
}

// Part 8 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: oversized `rt_gc_run` factored via xa-air-rt-w1s-rt-gc-run-form.
// local
func xaAirRtW1sGcArenaRoutinesBPart08() any {
	return []any{xaAirRtW1sRtGcRunForm()}
}

// Part 9 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 6 routines.
// local
func xaAirRtW1sGcArenaRoutinesBPart09() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_req_room",
			[]any{[]any{alSym("req"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("req"), 0}, []any{alSym("ret"), 0}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("r4"), alSym("i64"), []any{alSym("shl"), alSym("req"), 2}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 320}},
							0,
						},
						2,
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cap"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("req"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 336}},
										0,
									},
								},
							},
						},
						[]any{
							alSym("ret"),
							[]any{alSym("if"), []any{alSym("u<"), alSym("cap"), alSym("r4")}, alSym("cap"), alSym("r4")},
						},
					},
				},
				[]any{alSym("ret"), alSym("r4")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_old_keep",
			[]any{
				[]any{alSym("new_sz"), alSym("i64")},
				[]any{alSym("live_o"), alSym("i64")},
				[]any{alSym("req"), alSym("i64")},
				[]any{alSym("young"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("mcap"), alSym("i64"), []any{alSym("call"), "rt_w1s_max_heap_cap"}},
					[]any{
						alSym("req_eff"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("mcap"), 0},
								[]any{alSym("u>"), []any{alSym("+"), alSym("live_o"), alSym("req")}, alSym("mcap")},
							},
							0,
							alSym("req"),
						},
					},
					[]any{alSym("nsz"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-size")}},
					[]any{
						alSym("yz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("young"), alSym("nsz")},
							alSym("young"),
							alSym("nsz"),
						},
					},
					[]any{
						alSym("live_k"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							alSym("live_o"),
							[]any{alSym("shl"), alSym("live_o"), 1},
						},
					},
					[]any{
						alSym("k0"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("+"), alSym("live_k"), []any{alSym("call"), "rt_w1s_req_room", alSym("req_eff")}},
							4096,
						},
					},
					[]any{alSym("semi"), alSym("i64"), []any{alSym("tc-load"), alSym("semi-size")}},
					[]any{
						alSym("k1"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("if"), []any{alSym("u>"), alSym("semi"), alSym("k0")}, alSym("semi"), alSym("k0")},
							alSym("yz"),
						},
					},
					[]any{
						alSym("keep0"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("arch-id")}, 1},
							[]any{alSym("and"), []any{alSym("+"), alSym("k1"), 16383}, -16384},
							[]any{alSym("and"), []any{alSym("+"), alSym("k1"), 4095}, -4096},
						},
					},
					[]any{alSym("min_raw"), alSym("i64"), []any{alSym("+"), alSym("live_o"), alSym("req_eff")}},
					[]any{
						alSym("min_k"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("arch-id")}, 1},
							[]any{alSym("and"), []any{alSym("+"), alSym("min_raw"), 16383}, -16384},
							[]any{alSym("and"), []any{alSym("+"), alSym("min_raw"), 4095}, -4096},
						},
					},
					[]any{
						alSym("cap_raw"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("u>"), 4294967296, []any{alSym("+"), alSym("yz"), 16384}},
							[]any{alSym("-"), 4294967296, []any{alSym("+"), alSym("yz"), 16384}},
							4294967296,
						},
					},
					[]any{
						alSym("cap0"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("arch-id")}, 1},
							[]any{alSym("and"), alSym("cap_raw"), -16384},
							[]any{alSym("and"), alSym("cap_raw"), -4096},
						},
					},
					[]any{
						alSym("cap1"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("mcap"), 0},
								[]any{alSym("u<"), alSym("mcap"), alSym("cap0")},
							},
							alSym("mcap"),
							alSym("cap0"),
						},
					},
					[]any{
						alSym("cap"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("min_k"), alSym("cap1")},
							alSym("min_k"),
							alSym("cap1"),
						},
					},
					[]any{
						alSym("keep1"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("keep0"), alSym("cap")},
							alSym("keep0"),
							alSym("cap"),
						},
					},
					[]any{
						alSym("keep"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("keep1"), alSym("min_k")},
							alSym("min_k"),
							alSym("keep1"),
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("keep"), alSym("new_sz")},
						alSym("keep"),
						alSym("new_sz"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_old_trim",
			[]any{
				[]any{alSym("new_old"), alSym("i64")},
				[]any{alSym("new_sz"), alSym("i64")},
				[]any{alSym("live_o"), alSym("i64")},
				[]any{alSym("req"), alSym("i64")},
				[]any{alSym("young"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("keep"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_w1s_old_keep",
							alSym("new_sz"),
							alSym("live_o"),
							alSym("req"),
							alSym("young"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("keep"), alSym("new_sz")},
					[]any{
						alSym("progn"),
						[]any{
							alSym("sys-void"),
							alSym("munmap"),
							[]any{alSym("+"), alSym("new_old"), alSym("keep")},
							[]any{alSym("-"), alSym("new_sz"), alSym("keep")},
						},
						[]any{alSym("tc-store"), alSym("old-end"), []any{alSym("+"), alSym("new_old"), alSym("keep")}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_ring_ok",
			[]any{[]any{alSym("ns"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("ns"), 0},
					[]any{alSym("!="), []any{alSym("tc-load"), alSym("non-main")}, 0},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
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
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("rb"), 0},
							[]any{alSym("=="), alSym("rb"), alSym("ns")},
						},
						1,
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_pfree_large_alloc",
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
						[]any{alSym("u<"), alSym("sz"), 65536},
						[]any{alSym("u<"), alSym("nsz"), 4194304},
						[]any{alSym("u>"), alSym("sz"), []any{alSym("shl"), alSym("nsz"), 1}},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("gc-major-cnt")}, 0},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("old-alt-start")}, 0},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_w1s_ring_ok", []any{alSym("tc-load"), alSym("nursery-start")}},
							0,
						},
					},
					[]any{alSym("tailcall"), "rt_alloc", alSym("sz")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("old-start")}, 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("isz"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("u<="), alSym("nsz"), 12582912},
									[]any{alSym("+"), []any{alSym("shl"), alSym("nsz"), 2}, alSym("nsz")},
									67108864,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("call"), "rt_w1s_old_try_init", alSym("isz")}, 0},
							[]any{alSym("tailcall"), "rt_alloc", alSym("sz")},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ob"), alSym("i64"), []any{alSym("tc-load"), alSym("old-bump")}},
						[]any{alSym("next"), alSym("i64"), []any{alSym("+"), alSym("ob"), alSym("sz")}},
						[]any{
							alSym("budget"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("u<="), alSym("nsz"), 12582912},
								[]any{alSym("shl"), alSym("nsz"), 2},
								50331648,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("u>"),
								[]any{alSym("-"), alSym("next"), []any{alSym("tc-load"), alSym("old-start")}},
								alSym("budget"),
							},
							[]any{alSym("u>"), alSym("next"), []any{alSym("tc-load"), alSym("old-end")}},
						},
						[]any{alSym("tailcall"), "rt_alloc", alSym("sz")},
					},
					[]any{alSym("tc-store"), alSym("old-bump"), alSym("next")},
					[]any{
						alSym("tc-store"),
						alSym("gc-bytes-alloc"),
						[]any{alSym("+"), []any{alSym("tc-load"), alSym("gc-bytes-alloc")}, alSym("sz")},
					},
					[]any{alSym("ret"), alSym("ob")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_ring_leave",
			[]any{[]any{alSym("os"), alSym("i64")}, []any{alSym("oe"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("rs"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-start")}},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("and"), alSym("rs"), -2}},
					[]any{
						alSym("rr"),
						alSym("i64"),
						[]any{alSym("-"), []any{alSym("tc-load"), alSym("old-alt-end")}, alSym("sb")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("rs"), 1}, 0},
					[]any{alSym("ret")},
				},
				[]any{alSym("tc-store"), alSym("old-alt-start"), 0},
				[]any{alSym("tc-store"), alSym("old-alt-end"), 0},
				[]any{alSym("sys-void"), alSym("munmap"), alSym("sb"), alSym("rr")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("os"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("te"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("os"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("arch-id")}, 1},
										[]any{
											alSym("and"),
											[]any{alSym("+"), []any{alSym("-"), alSym("oe"), alSym("os")}, 16383},
											-16384,
										},
										[]any{alSym("and"), []any{alSym("+"), []any{alSym("-"), alSym("oe"), alSym("os")}, 4095}, -4096},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("te"), []any{alSym("+"), alSym("os"), alSym("rr")}},
							[]any{
								alSym("sys-void"),
								alSym("munmap"),
								alSym("te"),
								[]any{alSym("-"), []any{alSym("+"), alSym("os"), alSym("rr")}, alSym("te")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_gc_grow_for",
			[]any{[]any{alSym("nbytes"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("cur_s"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{alSym("cur_e"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
					[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{
						alSym("live"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("cur_s"), 0},
								[]any{alSym("u>="), alSym("cur_hp"), alSym("cur_s")},
							},
							[]any{alSym("-"), alSym("cur_hp"), alSym("cur_s")},
							0,
						},
					},
					[]any{alSym("need"), alSym("i64"), []any{alSym("+"), alSym("live"), alSym("nbytes")}},
					[]any{
						alSym("cur_sz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("cur_s"), 0},
								[]any{alSym("u>"), alSym("cur_e"), alSym("cur_s")},
							},
							[]any{alSym("-"), alSym("cur_e"), alSym("cur_s")},
							65536,
						},
					},
					[]any{alSym("mcap"), alSym("i64"), []any{alSym("call"), "rt_w1s_max_heap_cap"}},
					[]any{
						alSym("new_sz"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("u<"), alSym("cur_sz"), 65536}, 65536, alSym("cur_sz")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("mcap"), 0},
						[]any{alSym("u>"), alSym("need"), alSym("mcap")},
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret")}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("new_sz"), alSym("need")},
					[]any{
						alSym("if"),
						[]any{alSym("u>="), alSym("new_sz"), 2147483648},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret")}},
					},
					[]any{alSym("set!"), alSym("new_sz"), []any{alSym("shl"), alSym("new_sz"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("mcap"), 0},
						[]any{alSym("u>"), alSym("new_sz"), alSym("mcap")},
					},
					[]any{alSym("set!"), alSym("new_sz"), alSym("mcap")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("tc-load"), alSym("old-alt-start")}, 1}, 0},
					[]any{
						alSym("call-void"),
						"rt_w1s_ring_leave",
						[]any{alSym("tc-load"), alSym("old-start")},
						[]any{alSym("tc-load"), alSym("old-end")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("alt_s"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-start")}},
						[]any{alSym("alt_e"), alSym("i64"), []any{alSym("tc-load"), alSym("old-alt-end")}},
						[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("alt_s"), 0},
							[]any{alSym("u>"), alSym("alt_e"), alSym("alt_s")},
							[]any{alSym("!="), alSym("alt_s"), alSym("os")},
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
							alSym("m"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("mmap"), 0, alSym("new_sz"), 3, 34, -1, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("cur_s"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("tc-store"), alSym("nursery-start"), alSym("m")},
							[]any{alSym("tc-store"), alSym("nursery-end"), []any{alSym("+"), alSym("m"), alSym("new_sz")}},
							[]any{alSym("tc-store"), alSym("nursery-size"), alSym("new_sz")},
							[]any{alSym("hp-set"), alSym("m")},
							[]any{alSym("hl-set"), []any{alSym("+"), alSym("m"), alSym("new_sz")}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 368}},
										0,
										[]any{alSym("+"), alSym("m"), alSym("new_sz")},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
										0,
										alSym("m"),
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 416}},
										0,
										alSym("m"),
									},
								},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("tc-store"), alSym("old-alt-start"), alSym("m")},
							[]any{alSym("tc-store"), alSym("old-alt-end"), []any{alSym("+"), alSym("m"), alSym("new_sz")}},
							[]any{alSym("call-void"), "rt_gc_entry"},
						},
					},
				},
			},
		},
	}
}

// Part 10 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 3 routines.
// local
func xaAirRtW1sGcArenaRoutinesBPart10() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_perm_alloc",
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
				alSym("let"),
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
					[]any{
						alSym("lp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_lock"}},
					},
					[]any{
						alSym("lkp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 432}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
						[]any{alSym("cas"), alSym("i64"), alSym("lp"), 0, 0, 1},
						[]any{alSym("if"), alSym("ok"), []any{alSym("break")}},
					},
					[]any{alSym("spin-hint")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("lkp"),
					0,
					[]any{alSym("or"), []any{alSym("load"), alSym("i64"), alSym("lkp"), 0}, 1},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("pp_addr"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_ptr"}},
						},
						[]any{
							alSym("pe_addr"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_end"}},
						},
						[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pp_addr"), 0}},
						[]any{alSym("pend"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pe_addr"), 0}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), []any{alSym("+"), alSym("p"), alSym("sz")}, alSym("pend")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("need"), alSym("i64"), []any{alSym("+"), alSym("sz"), 16}},
								[]any{
									alSym("chunk"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("need"), 8388608},
										8388608,
										[]any{alSym("and"), []any{alSym("+"), alSym("need"), 4095}, -4096},
									},
								},
								[]any{
									alSym("m"),
									alSym("i64"),
									[]any{alSym("sys"), alSym("mmap"), 0, alSym("chunk"), 3, 34, -1, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("lkp"),
										0,
										[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("lkp"), 0}, -2},
									},
									[]any{alSym("store-rel"), alSym("i64"), alSym("lp"), 0, 0},
									[]any{alSym("call-void"), "rt_gc_oom"},
									[]any{alSym("ret"), 0},
								},
							},
							[]any{
								alSym("impl"),
								[]any{
									alSym("static"),
									[]any{alSym("set!"), alSym("p"), alSym("m")},
									[]any{alSym("set!"), alSym("pend"), []any{alSym("+"), alSym("m"), alSym("chunk")}},
									[]any{alSym("store"), alSym("i64"), alSym("pe_addr"), 0, alSym("pend")},
								},
								[]any{
									alSym("portable"),
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("hp_addr"),
												alSym("ptr"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_chunk_head"}},
											},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("m")},
											0,
											[]any{alSym("load"), alSym("i64"), alSym("hp_addr"), 0},
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 8, alSym("chunk")},
										[]any{alSym("store"), alSym("i64"), alSym("hp_addr"), 0, alSym("m")},
									},
									[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("m"), 16}},
									[]any{alSym("set!"), alSym("pend"), []any{alSym("+"), alSym("m"), alSym("chunk")}},
									[]any{alSym("store"), alSym("i64"), alSym("pe_addr"), 0, alSym("pend")},
								},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("pp_addr"),
						0,
						[]any{alSym("+"), alSym("p"), alSym("sz")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("lkp"),
						0,
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("lkp"), 0}, -2},
					},
					[]any{alSym("store-rel"), alSym("i64"), alSym("lp"), 0, 0},
					[]any{alSym("ret"), alSym("p")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_perm_alloc_grow_try_nolock",
			[]any{[]any{alSym("nbytes"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("u>"), alSym("nbytes"), 536870912}, []any{alSym("ret"), 0, 1}},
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
					[]any{alSym("need"), alSym("i64"), []any{alSym("+"), alSym("sz"), 16}},
					[]any{
						alSym("chunk"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("need"), 8388608},
							8388608,
							[]any{alSym("and"), []any{alSym("+"), alSym("need"), 4095}, -4096},
						},
					},
					[]any{
						alSym("m"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("mmap"), 0, alSym("chunk"), 3, 34, -1, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
					[]any{alSym("ret"), 0, 2},
				},
				[]any{
					alSym("impl"),
					[]any{
						alSym("static"),
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_end"}},
							0,
							[]any{alSym("+"), alSym("m"), alSym("chunk")},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_ptr"}},
							0,
							[]any{alSym("+"), alSym("m"), alSym("sz")},
						},
						[]any{alSym("ret"), alSym("m"), 0},
					},
					[]any{
						alSym("portable"),
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("hp_addr"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_chunk_head"}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("m")},
								0,
								[]any{alSym("load"), alSym("i64"), alSym("hp_addr"), 0},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 8, alSym("chunk")},
							[]any{alSym("store"), alSym("i64"), alSym("hp_addr"), 0, alSym("m")},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_end"}},
							0,
							[]any{alSym("+"), alSym("m"), alSym("chunk")},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_ptr"}},
							0,
							[]any{alSym("+"), []any{alSym("+"), alSym("m"), 16}, alSym("sz")},
						},
						[]any{alSym("ret"), []any{alSym("+"), alSym("m"), 16}, 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_perm_alloc_grow_nolock",
			[]any{[]any{alSym("nbytes"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("p"), alSym("i64")}, []any{alSym("err"), alSym("i64")}},
				[]any{alSym("call"), "rt_w1s_perm_alloc_grow_try_nolock", alSym("nbytes")},
				[]any{alSym("if"), []any{alSym("=="), alSym("err"), 0}, []any{alSym("ret"), alSym("p")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("lkp"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 432}},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("lkp"),
						0,
						[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("lkp"), 0}, -2},
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_lock"}},
						0,
						0,
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("err"), 1},
						[]any{alSym("call-void"), "rt_prim_oob"},
						[]any{alSym("call-void"), "rt_gc_oom"},
					},
					[]any{alSym("ret"), 0},
				},
			},
		},
	}
}

// Part 11 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 2 routines.
// local
func xaAirRtW1sGcArenaRoutinesBPart11() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_freeze_xf_leaf",
			[]any{
				[]any{alSym("v"), alSym("i64")},
				[]any{alSym("obj"), alSym("i64")},
				[]any{alSym("hdr"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("sz"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
					[]any{alSym("saved"), alSym("i64"), []any{alSym("+"), alSym("obj"), alSym("sz")}},
					[]any{
						alSym("existing"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("saved")}, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("existing"), 0},
					[]any{alSym("ret"), alSym("existing"), 0},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("dst"), alSym("i64")}, []any{alSym("err"), alSym("i64")}},
					[]any{alSym("call"), "rt_w1s_perm_alloc_grow_try_nolock", alSym("sz")},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("err"), 0},
						[]any{alSym("ret"), alSym("v"), alSym("err")},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("dst")},
						[]any{alSym("i64->ptr"), alSym("obj")},
						alSym("sz"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("dst")},
						0,
						[]any{alSym("and"), alSym("hdr"), -5},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("out"),
								alSym("i64"),
								[]any{alSym("or"), alSym("dst"), []any{alSym("and"), alSym("v"), 7}},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("saved")}, 0, alSym("out")},
						[]any{alSym("ret"), alSym("out"), 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_freeze_copy_nolock",
			[]any{
				[]any{alSym("v"), alSym("i64")},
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
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("v"), 7}}},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), []any{alSym("-"), alSym("tg"), 1}, 6},
					[]any{alSym("ret"), alSym("v"), 0},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("v"), alSym("tg")}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("not"),
							[]any{
								alSym("or"),
								[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("ns")}, alSym("nsz")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("os")}, alSym("osz")},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 2}, []any{alSym("=="), alSym("tg"), 5}},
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
										[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 4}, 0},
										[]any{alSym("tailcall"), "rt_w1s_freeze_xf_leaf", alSym("v"), alSym("obj"), alSym("hdr")},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("hdr"), 248}, 144},
										[]any{
											alSym("xadd"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("obj"), 16}},
											8,
											1,
										},
									},
								},
							},
							[]any{alSym("ret"), alSym("v"), 0},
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
							[]any{alSym("ret"), []any{alSym("or"), []any{alSym("-"), alSym("hdr"), 1}, alSym("tg")}, 0},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
								[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
								[]any{
									alSym("sz"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("totb"), 0},
										8,
										[]any{alSym("and"), []any{alSym("+"), alSym("totb"), 7}, -8},
									},
								},
								[]any{alSym("pp_i"), alSym("i64"), []any{alSym("sym-addr"), "rt_perm_ptr"}},
								[]any{alSym("pe_i"), alSym("i64"), []any{alSym("sym-addr"), "rt_perm_end"}},
								[]any{
									alSym("p0"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pp_i")}, 0},
								},
								[]any{
									alSym("pend"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pe_i")}, 0},
								},
								[]any{alSym("dst"), alSym("i64"), 0},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 96}, []any{alSym("ret"), alSym("v"), 1}},
							[]any{
								alSym("if"),
								[]any{alSym("u<="), alSym("sz"), []any{alSym("-"), alSym("pend"), alSym("p0")}},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("pp_i")},
										0,
										[]any{alSym("+"), alSym("p0"), alSym("sz")},
									},
									[]any{alSym("set!"), alSym("dst"), alSym("p0")},
								},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("gdst"), alSym("i64")}, []any{alSym("gerr"), alSym("i64")}},
									[]any{alSym("call"), "rt_w1s_perm_alloc_grow_try_nolock", alSym("sz")},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("gerr"), 0},
										[]any{alSym("ret"), alSym("v"), alSym("gerr")},
									},
									[]any{alSym("set!"), alSym("dst"), alSym("gdst")},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dst")}},
									[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("obj")}},
								},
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
														[]any{alSym("u>="), alSym("totb"), 56},
														[]any{
															alSym("let"),
															[]any{[]any{alSym("off"), alSym("i64"), []any{alSym("-"), alSym("totb"), 16}}},
															[]any{
																alSym("while"),
																[]any{alSym(">="), alSym("off"), 8},
																[]any{
																	alSym("vstore"),
																	[]any{alSym("vec"), alSym("i8"), 16},
																	alSym("dp"),
																	alSym("off"),
																	[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), alSym("off")},
																},
																[]any{alSym("set!"), alSym("off"), []any{alSym("-"), alSym("off"), 16}},
															},
															[]any{
																alSym("vstore"),
																[]any{alSym("vec"), alSym("i8"), 16},
																alSym("dp"),
																8,
																[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("op"), 8},
															},
														},
													},
												},
											},
										},
									},
								},
								[]any{alSym("store"), alSym("i64"), alSym("op"), 0, []any{alSym("or"), alSym("dst"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{alSym("and"), []any{alSym("shr"), 577282362, []any{alSym("shr"), alSym("sub"), 3}}, 1},
									0,
								},
								[]any{alSym("ret"), []any{alSym("or"), alSym("dst"), alSym("tg")}, alSym("dst")},
							},
							[]any{alSym("ret"), []any{alSym("or"), alSym("dst"), alSym("tg")}, 0},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_freeze_wl_grow",
			[]any{
				[]any{alSym("wl_ptr"), alSym("i64")},
				[]any{alSym("wl_cap"), alSym("i64")},
				[]any{alSym("wl_len"), alSym("i64")},
				[]any{alSym("wl_is_mmap"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("u>="), alSym("wl_cap"), 67108864}, []any{alSym("ret"), 0, 0}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("ncap"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("wl_is_mmap"), 0},
							1024,
							[]any{alSym("shl"), alSym("wl_cap"), 1},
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
					[]any{alSym("ret"), 0, 0},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("m")},
					[]any{alSym("i64->ptr"), alSym("wl_ptr")},
					[]any{alSym("shl"), alSym("wl_len"), 3},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("wl_is_mmap"), 0},
					[]any{
						alSym("sys-void"),
						alSym("munmap"),
						alSym("wl_ptr"),
						[]any{alSym("shl"), alSym("wl_cap"), 3},
					},
				},
				[]any{alSym("ret"), alSym("m"), alSym("ncap")},
			},
		},
	}
}

// Part 12 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
// local
func xaAirRtW1sGcArenaRoutinesBPart12() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_freeze_val_nolock",
			[]any{
				[]any{alSym("v"), alSym("i64")},
				[]any{alSym("depth"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("nsz"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("osz"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("root_v"), alSym("i64")}, []any{alSym("root_st"), alSym("i64")}},
				[]any{
					alSym("call"),
					"rt_w1s_freeze_copy_nolock",
					alSym("v"),
					alSym("ns"),
					alSym("nsz"),
					alSym("os"),
					alSym("osz"),
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("root_st"), 0},
					[]any{alSym("ret"), alSym("root_v")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<="), alSym("root_st"), 2},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("lkp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 432}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("lkp"),
							0,
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("lkp"), 0}, -2},
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_lock"}},
							0,
							0,
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("root_st"), 1},
							[]any{alSym("call-void"), "rt_prim_oob"},
							[]any{alSym("call-void"), "rt_gc_oom"},
						},
						[]any{alSym("ret"), alSym("v")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("wl_ptr"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 1024}}},
						[]any{alSym("wl_cap"), alSym("i64"), 128},
						[]any{alSym("wl_len"), alSym("i64"), 0},
						[]any{alSym("wl_mmap"), alSym("i64"), 0},
						[]any{alSym("cur"), alSym("i64"), alSym("root_st")},
						[]any{alSym("err"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), 1, 1},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("hdr"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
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
									[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("cur"), 8}},
									[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("cur"), 24}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sub"), 232},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("cur"), 16}},
										[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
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
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
												},
											},
											[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("cur"), 16}},
											[]any{
												alSym("set!"),
												alSym("se"),
												[]any{alSym("+"), []any{alSym("+"), alSym("cur"), 16}, []any{alSym("shl"), alSym("n"), 3}},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("sub"), 32},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("cur"), 32}},
												[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("sub"), 168},
												[]any{
													alSym("progn"),
													[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("cur"), 16}},
													[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("cur"), 24}},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														[]any{alSym("and"), []any{alSym("shr"), 38306088, []any{alSym("shr"), alSym("sub"), 3}}, 1},
														0,
													},
													[]any{
														alSym("progn"),
														[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("cur"), 8}},
														[]any{alSym("set!"), alSym("se"), []any{alSym("+"), alSym("cur"), 16}},
													},
												},
											},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("next_cur"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{alSym("u<"), alSym("sb"), alSym("se")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("ev"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 0},
											},
											[]any{alSym("etg"), alSym("i64"), []any{alSym("and"), alSym("ev"), 7}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("u<"), []any{alSym("-"), alSym("etg"), 1}, 6},
											[]any{
												alSym("let-mv"),
												[]any{[]any{alSym("fev"), alSym("i64")}, []any{alSym("est"), alSym("i64")}},
												[]any{
													alSym("call"),
													"rt_w1s_freeze_copy_nolock",
													alSym("ev"),
													alSym("ns"),
													alSym("nsz"),
													alSym("os"),
													alSym("osz"),
												},
												[]any{
													alSym("if"),
													[]any{alSym("and"), []any{alSym("!="), alSym("est"), 0}, []any{alSym("u<="), alSym("est"), 2}},
													[]any{alSym("progn"), []any{alSym("set!"), alSym("err"), alSym("est")}, []any{alSym("break")}},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("fev"), alSym("ev")},
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 0, alSym("fev")},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("est"), 0},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("next_cur"), 0},
														[]any{alSym("set!"), alSym("next_cur"), alSym("est")},
														[]any{
															alSym("progn"),
															[]any{
																alSym("if"),
																[]any{alSym(">="), alSym("wl_len"), alSym("wl_cap")},
																[]any{
																	alSym("let-mv"),
																	[]any{[]any{alSym("np"), alSym("i64")}, []any{alSym("nc"), alSym("i64")}},
																	[]any{
																		alSym("call"),
																		"rt_w1s_freeze_wl_grow",
																		alSym("wl_ptr"),
																		alSym("wl_cap"),
																		alSym("wl_len"),
																		alSym("wl_mmap"),
																	},
																	[]any{
																		alSym("if"),
																		[]any{alSym("=="), alSym("np"), 0},
																		[]any{alSym("progn"), []any{alSym("set!"), alSym("err"), 2}, []any{alSym("break")}},
																	},
																	[]any{alSym("set!"), alSym("wl_ptr"), alSym("np")},
																	[]any{alSym("set!"), alSym("wl_cap"), alSym("nc")},
																	[]any{alSym("set!"), alSym("wl_mmap"), 1},
																},
															},
															[]any{
																alSym("storex"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), alSym("wl_ptr")},
																alSym("wl_len"),
																8,
																0,
																alSym("est"),
															},
															[]any{alSym("set!"), alSym("wl_len"), []any{alSym("+"), alSym("wl_len"), 1}},
														},
													},
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("sb"), []any{alSym("+"), alSym("sb"), 8}},
								},
								[]any{alSym("if"), []any{alSym("!="), alSym("err"), 0}, []any{alSym("break")}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("next_cur"), 0},
									[]any{alSym("set!"), alSym("cur"), alSym("next_cur")},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("wl_len"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("wl_len"), []any{alSym("-"), alSym("wl_len"), 1}},
											[]any{
												alSym("set!"),
												alSym("cur"),
												[]any{
													alSym("loadx"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("wl_ptr")},
													alSym("wl_len"),
													8,
													0,
												},
											},
										},
										[]any{alSym("break")},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("wl_mmap"), 0},
						[]any{
							alSym("sys-void"),
							alSym("munmap"),
							alSym("wl_ptr"),
							[]any{alSym("shl"), alSym("wl_cap"), 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("err"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("lkp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 432}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("lkp"),
								0,
								[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("lkp"), 0}, -2},
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_lock"}},
								0,
								0,
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("err"), 1},
								[]any{alSym("call-void"), "rt_prim_oob"},
								[]any{alSym("call-void"), "rt_gc_oom"},
							},
						},
					},
					[]any{alSym("ret"), alSym("root_v")},
				},
			},
		},
	}
}

// Part 13 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 3 routines.
// local
func xaAirRtW1sGcArenaRoutinesBPart13() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_freeze_val",
			[]any{[]any{alSym("v"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("v"), 7}}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 0}, []any{alSym("=="), alSym("v"), 7}},
					[]any{alSym("ret"), alSym("v")},
				},
				[]any{
					alSym("impl"),
					[]any{alSym("wasm32"), []any{alSym("progn")}},
					[]any{alSym("portable"), []any{alSym("call-void"), "rt_ext_bytes_prescan_no_host", alSym("v")}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("v"), alSym("tg")}},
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
						[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
						[]any{alSym("oe"), alSym("i64"), []any{alSym("tc-load"), alSym("old-end")}},
						[]any{
							alSym("osz"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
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
								[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("ns")}, alSym("nsz")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("os")}, alSym("osz")},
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
								[]any{
									alSym("not"),
									[]any{
										alSym("and"),
										[]any{alSym("or"), []any{alSym("=="), alSym("tg"), 2}, []any{alSym("=="), alSym("tg"), 5}},
										[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 4}, 0},
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("=="), alSym("tg"), 2},
											[]any{alSym("=="), []any{alSym("and"), alSym("hdr"), 248}, 144},
										},
										[]any{
											alSym("xadd"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("obj"), 16}},
											8,
											1,
										},
									},
									[]any{alSym("ret"), alSym("v")},
								},
							},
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
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("lp_i"), alSym("i64"), []any{alSym("sym-addr"), "rt_perm_lock"}},
							[]any{
								alSym("lkp_i"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 432},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
								[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lp_i")}, 0, 0, 1},
								[]any{alSym("if"), alSym("ok"), []any{alSym("break")}},
							},
							[]any{alSym("spin-hint")},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("lkp_i")},
							0,
							[]any{
								alSym("or"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lkp_i")}, 0},
								1,
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("res"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1s_freeze_val_nolock",
										alSym("v"),
										0,
										alSym("ns"),
										alSym("nsz"),
										alSym("os"),
										alSym("osz"),
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("lkp_i")},
								0,
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lkp_i")}, 0},
									-2,
								},
							},
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lp_i")}, 0, 0},
							[]any{alSym("ret"), alSym("res")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_fwd_range",
			[]any{[]any{alSym("s"), alSym("i64")}, []any{alSym("e"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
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
					[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
					[]any{alSym("oe"), alSym("i64"), []any{alSym("tc-load"), alSym("old-end")}},
					[]any{
						alSym("osz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("os"), 0},
								[]any{alSym("u>"), alSym("oe"), alSym("os")},
							},
							[]any{alSym("-"), alSym("oe"), alSym("os")},
							0,
						},
					},
					[]any{alSym("cur"), alSym("i64"), alSym("s")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("cur"), alSym("e")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("v"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
							[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("v"), 7}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("tg"), 0}, []any{alSym("!="), alSym("v"), 7}},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("v"), alSym("tg")}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("ns")}, alSym("nsz")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("obj"), alSym("os")}, alSym("osz")},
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
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("cur")},
												0,
												[]any{alSym("or"), []any{alSym("-"), alSym("hdr"), 1}, alSym("tg")},
											},
										},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 8}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_fwd_all_roots",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{alSym("cur_fp"), alSym("i64"), []any{alSym("fp-get")}},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("cur_fp"), 0},
						[]any{alSym("=="), []any{alSym("and"), alSym("cur_fp"), 7}, 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nslots"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("cur_fp"), 8}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("nslots"), 0},
								[]any{alSym("<"), alSym("nslots"), 65536},
							},
							[]any{
								alSym("call-void"),
								"rt_w1s_fwd_range",
								[]any{alSym("-"), alSym("cur_fp"), []any{alSym("*"), []any{alSym("+"), alSym("nslots"), 1}, 8}},
								[]any{alSym("-"), alSym("cur_fp"), 8},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("cur_fp"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur_fp")}, 0},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("seg"), alSym("i64"), []any{alSym("tc-load"), alSym("ffi-saved-fp")}}},
					[]any{
						alSym("while"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("seg"), 0},
							[]any{alSym("=="), []any{alSym("and"), alSym("seg"), 7}, 0},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sfp"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("seg")}, 8},
								},
							},
							[]any{
								alSym("while"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("sfp"), 0},
									[]any{alSym("=="), []any{alSym("and"), alSym("sfp"), 7}, 0},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("nslots"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("sfp"), 8}},
												0,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym(">"), alSym("nslots"), 0},
											[]any{alSym("<"), alSym("nslots"), 65536},
										},
										[]any{
											alSym("call-void"),
											"rt_w1s_fwd_range",
											[]any{alSym("-"), alSym("sfp"), []any{alSym("*"), []any{alSym("+"), alSym("nslots"), 1}, 8}},
											[]any{alSym("-"), alSym("sfp"), 8},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("sfp"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sfp")}, 0},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("seg"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("seg")}, 0},
						},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w1s_fwd_range",
					[]any{alSym("+"), alSym("tc"), 232},
					[]any{alSym("+"), alSym("tc"), 264},
				},
				[]any{
					alSym("call-void"),
					"rt_w1s_fwd_range",
					[]any{alSym("+"), alSym("tc"), 65480},
					[]any{alSym("+"), alSym("tc"), 65488},
				},
				[]any{
					alSym("call-void"),
					"rt_w1s_fwd_range",
					[]any{alSym("+"), alSym("tc"), 69744},
					[]any{alSym("+"), alSym("tc"), 69800},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("jrs"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 280}},
								0,
							},
						},
						[]any{
							alSym("jre"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 288}},
								0,
							},
						},
						[]any{
							alSym("jrs2"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 480}},
								0,
							},
						},
						[]any{
							alSym("jre2"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 488}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("jrs"), 0},
							[]any{alSym("u<"), alSym("jrs"), alSym("jre")},
						},
						[]any{alSym("call-void"), "rt_w1s_fwd_range", alSym("jrs"), alSym("jre")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("jrs2"), 0},
							[]any{alSym("u<"), alSym("jrs2"), alSym("jre2")},
						},
						[]any{alSym("call-void"), "rt_w1s_fwd_range", alSym("jrs2"), alSym("jre2")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("jnode"),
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
							alSym("while"),
							[]any{alSym("!="), alSym("jnode"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("cs"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jnode"), 33554408}},
											0,
										},
									},
									[]any{
										alSym("ce"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jnode"), 33554416}},
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("u<"), alSym("cs"), alSym("ce")},
										[]any{alSym("!="), alSym("cs"), alSym("jrs")},
										[]any{alSym("!="), alSym("cs"), alSym("jrs2")},
									},
									[]any{alSym("call-void"), "rt_w1s_fwd_range", alSym("cs"), alSym("ce")},
								},
							},
							[]any{
								alSym("set!"),
								alSym("jnode"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("jnode"), 33554424}},
									0,
								},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("eargc"), alSym("i64"), []any{alSym("tc-load"), alSym("extra-argc")}}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("eargc"), 0},
						[]any{
							alSym("call-void"),
							"rt_w1s_fwd_range",
							[]any{alSym("+"), alSym("tc"), 512},
							[]any{alSym("+"), alSym("tc"), []any{alSym("+"), 512, []any{alSym("*"), alSym("eargc"), 8}}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("non-main")}, 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("sr_s"), alSym("i64"), []any{alSym("sym-addr"), "rt_static_roots_start"}},
							[]any{alSym("sr_e"), alSym("i64"), []any{alSym("sym-addr"), "rt_static_roots_end"}},
							[]any{alSym("mg_s"), alSym("i64"), []any{alSym("sym-addr"), "xa_mut_globals_start"}},
							[]any{alSym("mg_e"), alSym("i64"), []any{alSym("sym-addr"), "xa_mut_globals_end"}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("sr_s"), alSym("sr_e")},
							[]any{alSym("call-void"), "rt_w1s_fwd_range", alSym("sr_s"), alSym("sr_e")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("mg_s"), alSym("mg_e")},
							[]any{alSym("call-void"), "rt_w1s_fwd_range", alSym("mg_s"), alSym("mg_e")},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("hmask"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73696}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("hmask"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("hi"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("hi"), 62},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("shr"), alSym("hmask"), alSym("hi")}, 1}, 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("hslot"),
												alSym("i64"),
												[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 72704}, []any{alSym("shl"), alSym("hi"), 4}},
											},
										},
										[]any{
											alSym("call-void"),
											"rt_w1s_fwd_range",
											alSym("hslot"),
											[]any{alSym("+"), alSym("hslot"), 8},
										},
									},
								},
								[]any{alSym("set!"), alSym("hi"), []any{alSym("+"), alSym("hi"), 1}},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("rcnt"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-count")}},
						[]any{alSym("rbuf"), alSym("i64"), []any{alSym("tc-load"), alSym("remset-buf")}},
						[]any{alSym("ri"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("!="), alSym("rbuf"), 0}, []any{alSym(">"), alSym("rcnt"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("ri"), alSym("rcnt")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("slot_addr"),
										alSym("i64"),
										[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rbuf")}, alSym("ri"), 8, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("slot_addr"), 1}, 0},
									[]any{alSym("call-void"), "rt_w1s_fwd_obj", []any{alSym("-"), alSym("slot_addr"), 1}},
									[]any{
										alSym("call-void"),
										"rt_w1s_fwd_range",
										alSym("slot_addr"),
										[]any{alSym("+"), alSym("slot_addr"), 8},
									},
								},
							},
							[]any{alSym("set!"), alSym("ri"), []any{alSym("+"), alSym("ri"), 1}},
						},
					},
				},
			},
		},
	}
}

// Part 14 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 2 routines.
// local
func xaAirRtW1sGcArenaRoutinesBPart14() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_fwd_obj",
			[]any{[]any{alSym("p"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("hdr"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
					},
					[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
					[]any{alSym("totb"), alSym("i64"), []any{alSym("shr"), alSym("hdr"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 1}, 0},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sub"), 8},
					[]any{
						alSym("call-void"),
						"rt_w1s_fwd_range",
						[]any{alSym("+"), alSym("p"), 8},
						[]any{alSym("+"), alSym("p"), 24},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("shr"), 38306088, []any{alSym("shr"), alSym("sub"), 3}}, 1},
							0,
						},
						[]any{
							alSym("call-void"),
							"rt_w1s_fwd_range",
							[]any{alSym("+"), alSym("p"), 8},
							[]any{alSym("+"), alSym("p"), 16},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sub"), 32},
							[]any{
								alSym("call-void"),
								"rt_w1s_fwd_range",
								[]any{alSym("+"), alSym("p"), 32},
								[]any{alSym("+"), alSym("p"), alSym("totb")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sub"), 104},
								[]any{
									alSym("call-void"),
									"rt_w1s_fwd_range",
									[]any{alSym("+"), alSym("p"), 16},
									[]any{
										alSym("+"),
										alSym("p"),
										[]any{
											alSym("+"),
											16,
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
									[]any{
										alSym("call-void"),
										"rt_w1s_fwd_range",
										[]any{alSym("+"), alSym("p"), 16},
										[]any{alSym("+"), alSym("p"), 24},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("sub"), 232},
										[]any{
											alSym("call-void"),
											"rt_w1s_fwd_range",
											[]any{alSym("+"), alSym("p"), 16},
											[]any{alSym("+"), alSym("p"), alSym("totb")},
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
			alSym("routine"),
			"rt_w1s_promote_init_prefix",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
					[]any{alSym("nsz"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-size")}},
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
						alSym("re"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_nur_rsv_end"}},
							0,
						},
					},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{
						alSym("nb"),
						alSym("i64"),
						[]any{
							alSym("+"),
							alSym("ns"),
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("cur"), alSym("ns")},
								0,
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("arch-id")}, 1},
									[]any{
										alSym("and"),
										[]any{alSym("+"), []any{alSym("-"), alSym("cur"), alSym("ns")}, 16383},
										-16384,
									},
									[]any{
										alSym("and"),
										[]any{alSym("+"), []any{alSym("-"), alSym("cur"), alSym("ns")}, 4095},
										-4096,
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
						[]any{alSym("=="), alSym("rb"), 0},
						[]any{alSym("!="), alSym("ns"), alSym("rb")},
						[]any{alSym("<"), alSym("nsz"), 65536},
						[]any{
							alSym("!="),
							[]any{alSym("tc-load"), alSym("nursery-end")},
							[]any{alSym("+"), alSym("ns"), alSym("nsz")},
						},
						[]any{alSym("!="), []any{alSym("hl-get")}, []any{alSym("+"), alSym("ns"), alSym("nsz")}},
						[]any{alSym("u<"), alSym("cur"), alSym("ns")},
						[]any{alSym("u>"), []any{alSym("+"), alSym("nb"), alSym("nsz")}, alSym("re")},
						[]any{alSym("u<"), []any{alSym("+"), alSym("nb"), alSym("nsz")}, alSym("nb")},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("old-start")}, 0},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("remset-count")}, 0},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("gc-minor-cnt")}, 0},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("gc-major-cnt")}, 0},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("!="), []any{alSym("tc-load"), alSym("non-main")}, 0},
						[]any{
							alSym("!="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
								0,
							},
							0,
						},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("tc-store"),
					alSym("gc-bytes-alloc"),
					[]any{
						alSym("+"),
						[]any{alSym("tc-load"), alSym("gc-bytes-alloc")},
						[]any{alSym("-"), alSym("cur"), alSym("ns")},
					},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_nur_rsv_base"}},
					0,
					alSym("nb"),
				},
				[]any{alSym("tc-store"), alSym("nursery-start"), alSym("nb")},
				[]any{
					alSym("tc-store"),
					alSym("nursery-end"),
					[]any{alSym("call"), "rt_w2s_nursery_soft_init", alSym("ns"), alSym("nb"), alSym("nsz")},
				},
				[]any{alSym("hp-set"), alSym("nb")},
				[]any{alSym("hl-set"), []any{alSym("tc-load"), alSym("nursery-end")}},
				[]any{alSym("call-void"), "rt_w2p_sym_young_clear"},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_freeze_soft_init",
			nil,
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
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_const_frozen"}},
						0,
					},
					0,
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("call"), "rt_w1s_promote_init_prefix"}, 0},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_const_frozen"}},
					0,
					1,
				},
			},
			[]any{alSym("ret")},
		},
	}
}

// Part 15 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 1 routines.
// local
func xaAirRtW1sGcArenaRoutinesBPart15() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_freeze_const_globals",
			nil,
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
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_const_frozen"}},
						0,
					},
					0,
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("call"), "rt_w1s_promote_init_prefix"}, 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_const_frozen"}},
						0,
						1,
					},
					[]any{alSym("call-void"), "rt_w1s_prefault_nursery"},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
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
					[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
					[]any{alSym("oe"), alSym("i64"), []any{alSym("tc-load"), alSym("old-end")}},
					[]any{
						alSym("osz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("os"), 0},
								[]any{alSym("u>"), alSym("oe"), alSym("os")},
							},
							[]any{alSym("-"), alSym("oe"), alSym("os")},
							0,
						},
					},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("sym-addr"), "xa_const_globals_start"}},
					[]any{alSym("end"), alSym("i64"), []any{alSym("sym-addr"), "xa_const_globals_end"}},
					[]any{alSym("sr_cur"), alSym("i64"), []any{alSym("sym-addr"), "rt_static_roots_start"}},
					[]any{alSym("sr_end"), alSym("i64"), []any{alSym("sym-addr"), "rt_static_roots_end"}},
					[]any{alSym("tv_addr"), alSym("i64"), []any{alSym("sym-addr"), "rt_val_t"}},
					[]any{
						alSym("tv"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tv_addr")}, 0},
					},
					[]any{
						alSym("has_tv"),
						alSym("b1"),
						[]any{alSym("and"), []any{alSym("!="), alSym("tv"), 0}, []any{alSym("!="), alSym("tv"), 7}},
					},
					[]any{
						alSym("bkts0"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u<"), alSym("cur"), alSym("end")},
						[]any{alSym("u<"), alSym("sr_cur"), alSym("sr_end")},
						alSym("has_tv"),
						[]any{alSym("!="), alSym("bkts0"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("lp_i"), alSym("i64"), []any{alSym("sym-addr"), "rt_perm_lock"}},
							[]any{alSym("lkp_i"), alSym("i64"), []any{alSym("+"), alSym("tc"), 432}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
								[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lp_i")}, 0, 0, 1},
								[]any{alSym("if"), alSym("ok"), []any{alSym("break")}},
							},
							[]any{alSym("spin-hint")},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("lkp_i")},
							0,
							[]any{
								alSym("or"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lkp_i")}, 0},
								1,
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u<"), alSym("cur"), alSym("end")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("v"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
									},
									[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("v"), 7}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("!="), alSym("tg"), 0}, []any{alSym("!="), alSym("v"), 7}},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("fv"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_w1s_freeze_val_nolock",
													alSym("v"),
													0,
													alSym("ns"),
													alSym("nsz"),
													alSym("os"),
													alSym("osz"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("fv"), alSym("v")},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0, alSym("fv")},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 8}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u<"), alSym("sr_cur"), alSym("sr_end")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("sv"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sr_cur")}, 0},
									},
									[]any{alSym("stg"), alSym("i64"), []any{alSym("and"), alSym("sv"), 7}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("!="), alSym("stg"), 0}, []any{alSym("!="), alSym("sv"), 7}},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("fsv"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_w1s_freeze_val_nolock",
													alSym("sv"),
													0,
													alSym("ns"),
													alSym("nsz"),
													alSym("os"),
													alSym("osz"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("fsv"), alSym("sv")},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sr_cur")}, 0, alSym("fsv")},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("sr_cur"), []any{alSym("+"), alSym("sr_cur"), 8}},
						},
						[]any{
							alSym("if"),
							alSym("has_tv"),
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ftv"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_w1s_freeze_val_nolock",
											alSym("tv"),
											0,
											alSym("ns"),
											alSym("nsz"),
											alSym("os"),
											alSym("osz"),
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("ftv"), alSym("tv")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tv_addr")}, 0, alSym("ftv")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("bkts0"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("bend0"), alSym("i64"), []any{alSym("+"), alSym("bkts0"), 131072}},
									[]any{alSym("bp0"), alSym("i64"), alSym("bkts0")},
								},
								[]any{
									alSym("while"),
									[]any{alSym("u<"), alSym("bp0"), alSym("bend0")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("sc0"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bp0")}, 0},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("sc0"), 0},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("pa0"), alSym("i64"), alSym("bp0")}},
												[]any{
													alSym("while"),
													[]any{alSym("!="), alSym("sc0"), 0},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("snxt0"),
																alSym("i64"),
																[]any{
																	alSym("load"),
																	alSym("i64"),
																	[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sc0"), 24}},
																	0,
																},
															},
														},
														[]any{
															alSym("if"),
															[]any{
																alSym("or"),
																[]any{alSym("u<"), []any{alSym("-"), alSym("sc0"), alSym("ns")}, alSym("nsz")},
																[]any{alSym("u<"), []any{alSym("-"), alSym("sc0"), alSym("os")}, alSym("osz")},
															},
															[]any{
																alSym("let*"),
																[]any{
																	[]any{
																		alSym("fv0"),
																		alSym("i64"),
																		[]any{
																			alSym("call"),
																			"rt_w1s_freeze_val_nolock",
																			[]any{alSym("or"), alSym("sc0"), 5},
																			0,
																			alSym("ns"),
																			alSym("nsz"),
																			alSym("os"),
																			alSym("osz"),
																		},
																	},
																	[]any{alSym("mv0"), alSym("i64"), []any{alSym("and"), alSym("fv0"), -8}},
																},
																[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa0")}, 0, alSym("mv0")},
																[]any{
																	alSym("store"),
																	alSym("i64"),
																	[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("mv0"), 24}},
																	0,
																	alSym("snxt0"),
																},
																[]any{alSym("set!"), alSym("pa0"), []any{alSym("+"), alSym("mv0"), 24}},
															},
															[]any{alSym("set!"), alSym("pa0"), []any{alSym("+"), alSym("sc0"), 24}},
														},
														[]any{alSym("set!"), alSym("sc0"), alSym("snxt0")},
													},
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("bp0"), []any{alSym("+"), alSym("bp0"), 8}},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("lkp_i")},
							0,
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lkp_i")}, 0},
								-2,
							},
						},
						[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lp_i")}, 0, 0},
					},
				},
				[]any{alSym("call-void"), "rt_w1s_fwd_all_roots"},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("has_heap_sym"), alSym("i64"), 0},
						[]any{alSym("prev_addr"), alSym("i64"), []any{alSym("+"), alSym("tc"), 104}},
						[]any{alSym("sym_cur"), alSym("i64"), []any{alSym("tc-load"), alSym("weak-sym-head")}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("sym_cur"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nxt"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sym_cur"), 24}},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("u<"), []any{alSym("-"), alSym("sym_cur"), alSym("ns")}, alSym("nsz")},
									[]any{alSym("u<"), []any{alSym("-"), alSym("sym_cur"), alSym("os")}, alSym("osz")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("hdr"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sym_cur")}, 0},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 1}, 0},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("moved"), alSym("i64"), []any{alSym("-"), alSym("hdr"), 1}}},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("prev_addr")},
												0,
												alSym("moved"),
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("moved"), 24}},
												0,
												alSym("nxt"),
											},
											[]any{alSym("set!"), alSym("prev_addr"), []any{alSym("+"), alSym("moved"), 24}},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("has_heap_sym"), 1},
											[]any{alSym("set!"), alSym("prev_addr"), []any{alSym("+"), alSym("sym_cur"), 24}},
										},
									},
								},
								[]any{alSym("set!"), alSym("prev_addr"), []any{alSym("+"), alSym("sym_cur"), 24}},
							},
							[]any{alSym("set!"), alSym("sym_cur"), alSym("nxt")},
						},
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
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("bkts"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
										0,
									},
								},
								[]any{alSym("bend"), alSym("i64"), []any{alSym("+"), alSym("bkts"), 131072}},
								[]any{alSym("bp"), alSym("i64"), alSym("bkts")},
							},
							[]any{
								alSym("while"),
								[]any{alSym("u<"), alSym("bp"), alSym("bend")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("sc"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bp")}, 0},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("sc"), 0},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("pa"), alSym("i64"), alSym("bp")}},
											[]any{
												alSym("while"),
												[]any{alSym("!="), alSym("sc"), 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("snxt"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sc"), 24}},
																0,
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("or"),
															[]any{alSym("u<"), []any{alSym("-"), alSym("sc"), alSym("ns")}, alSym("nsz")},
															[]any{alSym("u<"), []any{alSym("-"), alSym("sc"), alSym("os")}, alSym("osz")},
														},
														[]any{
															alSym("let"),
															[]any{
																[]any{
																	alSym("hdr"),
																	alSym("i64"),
																	[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sc")}, 0},
																},
															},
															[]any{
																alSym("if"),
																[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 1}, 0},
																[]any{
																	alSym("let"),
																	[]any{[]any{alSym("moved"), alSym("i64"), []any{alSym("-"), alSym("hdr"), 1}}},
																	[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa")}, 0, alSym("moved")},
																	[]any{
																		alSym("store"),
																		alSym("i64"),
																		[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("moved"), 24}},
																		0,
																		alSym("snxt"),
																	},
																	[]any{alSym("set!"), alSym("pa"), []any{alSym("+"), alSym("moved"), 24}},
																},
																[]any{
																	alSym("progn"),
																	[]any{alSym("set!"), alSym("has_heap_sym"), 1},
																	[]any{alSym("set!"), alSym("pa"), []any{alSym("+"), alSym("sc"), 24}},
																},
															},
														},
														[]any{alSym("set!"), alSym("pa"), []any{alSym("+"), alSym("sc"), 24}},
													},
													[]any{alSym("set!"), alSym("sc"), alSym("snxt")},
												},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("bp"), []any{alSym("+"), alSym("bp"), 8}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("has_heap_sym"), 0},
								[]any{alSym("call-void"), "rt_w2p_sym_young_clear"},
							},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_const_frozen"}},
					0,
					1,
				},
			},
		},
	}
}

// Part 16 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: 6 routines.
// local
func xaAirRtW1sGcArenaRoutinesBPart16() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_sigaction_ign_pipe",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sa"), alSym("ptr"), []any{alSym("alloca"), 32}}},
				[]any{alSym("memset"), alSym("sa"), 0, 32},
				[]any{alSym("store"), alSym("i64"), alSym("sa"), 0, 1},
				[]any{alSym("sys-void"), alSym("rt_sigaction"), 13, []any{alSym("ptr->i64"), alSym("sa")}, 0, 8},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_sig_dfl_child",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("apple"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sa"), alSym("ptr"), []any{alSym("alloca"), 32}}},
						[]any{alSym("memset"), alSym("sa"), 0, 32},
						[]any{alSym("sys-void"), alSym("rt_sigaction"), 13, []any{alSym("ptr->i64"), alSym("sa")}, 0, 8},
						[]any{alSym("sys-void"), alSym("rt_sigaction"), 25, []any{alSym("ptr->i64"), alSym("sa")}, 0, 8},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_init_main_stk",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("lim"), alSym("i64"), []any{alSym("call"), "rt_pal_stack_limit"}}},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_main_stk_limit"}},
							0,
							alSym("lim"),
						},
						[]any{alSym("tc-store"), alSym("stack-limit"), alSym("lim")},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("rlim"), alSym("ptr"), []any{alSym("alloca"), 16}},
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("getrlimit"), 3, []any{alSym("ptr->i64"), alSym("rlim")}},
							},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("rc"), 0}, []any{alSym("ret")}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("slim0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("rlim"), 0}},
								[]any{
									alSym("slim"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("u>"), alSym("slim0"), 1073741824}, 1073741824, alSym("slim0")},
								},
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
							},
							[]any{
								alSym("while"),
								[]any{
									alSym("!="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("envp")}, 0},
									0,
								},
								[]any{alSym("set!"), alSym("envp"), []any{alSym("+"), alSym("envp"), 8}},
							},
							[]any{alSym("set!"), alSym("envp"), []any{alSym("+"), alSym("envp"), 8}},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("execfn"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{alSym("=="), 1, 1},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("atype"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("envp")}, 0},
											},
											[]any{
												alSym("aval"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("envp")}, 8},
											},
										},
										[]any{alSym("set!"), alSym("envp"), []any{alSym("+"), alSym("envp"), 16}},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("atype"), 31},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("execfn"), alSym("aval")},
												[]any{alSym("break")},
											},
										},
										[]any{alSym("if"), []any{alSym("=="), alSym("atype"), 0}, []any{alSym("break")}},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("top"), alSym("i64"), 0}},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("execfn"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("let"),
												[]any{[]any{alSym("p"), alSym("i64"), alSym("execfn")}},
												[]any{
													alSym("while"),
													[]any{
														alSym("!="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p")}, 0},
														},
														0,
													},
													[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
												},
												[]any{alSym("set!"), alSym("top"), []any{alSym("+"), alSym("p"), 1}},
											},
										},
										[]any{
											alSym("set!"),
											alSym("top"),
											[]any{
												alSym("+"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_cli_argv"}},
													0,
												},
												[]any{alSym("+"), []any{alSym("shr"), alSym("slim"), 2}, 16384},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("top"),
										[]any{alSym("and"), []any{alSym("+"), alSym("top"), 4103}, -4096},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("bot"), alSym("i64"), []any{alSym("-"), alSym("top"), alSym("slim")}},
											[]any{
												alSym("rsv"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("u<"), alSym("slim"), 1048576},
													[]any{alSym("shr"), alSym("slim"), 2},
													262144,
												},
											},
											[]any{alSym("lim"), alSym("i64"), []any{alSym("+"), alSym("bot"), alSym("rsv")}},
											[]any{
												alSym("argv0"),
												alSym("i64"),
												[]any{
													alSym("-"),
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_cli_argv"}},
														0,
													},
													8,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("u<"), alSym("lim"), alSym("argv0")},
											[]any{
												alSym("progn"),
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_main_stk_limit"}},
													0,
													alSym("lim"),
												},
												[]any{alSym("tc-store"), alSym("stack-limit"), alSym("lim")},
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
		[]any{
			alSym("routine"),
			"rt_b_cli_args",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 1},
			[]any{
				alSym("ret"),
				[]any{
					alSym("load"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_user_cli_list"}},
					0,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_sys_argv",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 1},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("argc"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_cli_argc"}},
							0,
						},
					},
					[]any{
						alSym("argv_base"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_cli_argv"}},
							0,
						},
					},
					[]any{alSym("i"), alSym("i64"), []any{alSym("-"), alSym("argc"), 1}},
					[]any{alSym("acc"), alSym("val"), []any{nil}},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">="), alSym("i"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("cstr"),
								alSym("i64"),
								[]any{
									alSym("loadx"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("argv_base")},
									alSym("i"),
									8,
									0,
								},
							},
							[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_w1s_str_from_cstr", alSym("cstr")}},
						},
						[]any{alSym("set!"), alSym("acc"), []any{alSym("call"), "rt_b_cons", alSym("s"), alSym("acc")}},
						[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), alSym("acc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_sys_time_ns",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 1},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tot"), alSym("i64"), []any{alSym("call"), "rt_pal_clock_ns"}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("tot"), 0},
								[]any{alSym("=="), []any{alSym("sar"), []any{alSym("shl"), alSym("tot"), 3}, 3}, alSym("tot")},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("tot"), 3}}},
						},
						[]any{alSym("ret"), []any{alSym("call-rt"), "rt_u64_to_val", alSym("tot")}},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ts"), alSym("ptr"), []any{alSym("alloca"), 16}},
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("clock_gettime"), 1, []any{alSym("ptr->i64"), alSym("ts")}},
							},
							[]any{alSym("sec"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ts"), 0}},
							[]any{alSym("nsec"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ts"), 8}},
							[]any{
								alSym("tot"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("*"), alSym("sec"), 1000000000}, alSym("nsec")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("tot"), 0},
								[]any{alSym("=="), []any{alSym("sar"), []any{alSym("shl"), alSym("tot"), 3}, 3}, alSym("tot")},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("tot"), 3}}},
						},
						[]any{alSym("ret"), []any{alSym("call-rt"), "rt_u64_to_val", alSym("tot")}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_sys_wall_seconds",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 1},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ts"), alSym("ptr"), []any{alSym("alloca"), 16}}},
				[]any{alSym("store"), alSym("i64"), alSym("ts"), 0, 0},
				[]any{alSym("store"), alSym("i64"), alSym("ts"), 8, 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("clock_gettime"), 0, []any{alSym("ptr->i64"), alSym("ts")}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rc"), 0},
						[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sec"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ts"), 0}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("sec"), 0},
								[]any{alSym("=="), []any{alSym("sar"), []any{alSym("shl"), alSym("sec"), 3}, 3}, alSym("sec")},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("sec"), 3}}},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
					},
				},
			},
		},
	}
}

// Part 17 of the xa-air-rt-w1s-gc-arena-routines-b Alien-S routine bundle: bounded old-gen VA ring cap helpers.
// local
func xaAirRtW1sGcArenaRoutinesBPart17() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_env_old_va_cap",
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
										79,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 7}},
										76,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 8}},
										68,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 9}},
										95,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 10}},
										86,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 11}},
										65,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 12}},
										95,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 13}},
										67,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 14}},
										65,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 15}},
										80,
									},
									[]any{
										alSym("=="),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ep"), 16}},
										61,
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("k"), alSym("i64"), 17},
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
												[]any{alSym("u<"), alSym("v"), 1073741824},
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
														[]any{alSym("if"), []any{alSym("u>"), alSym("nv"), 1073741824}, 1073741824, alSym("nv")},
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
													[]any{alSym("if"), []any{alSym("u>"), alSym("v1"), 1073741824}, 1073741824, alSym("v1")},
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
			"rt_w1s_ring_cap",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym(">"), []any{alSym("call"), "rt_w1s_max_heap_cap"}, 0},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("rl"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{
						alSym("as_inf"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("sys"), alSym("prlimit64"), 0, 9, 0, []any{alSym("ptr->i64"), alSym("rl")}},
								0,
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("rl"), 0}, -1},
								1,
								0,
							},
							0,
						},
					},
					[]any{
						alSym("da_inf"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("as_inf"), 0},
								[]any{
									alSym("=="),
									[]any{alSym("sys"), alSym("prlimit64"), 0, 2, 0, []any{alSym("ptr->i64"), alSym("rl")}},
									0,
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("rl"), 0}, -1},
								1,
								0,
							},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("da_inf"), 0}, []any{alSym("ret"), 0}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ev"), alSym("i64"), []any{alSym("call"), "rt_w1s_env_old_va_cap"}}},
				[]any{alSym("if"), []any{alSym(">="), alSym("ev"), 0}, []any{alSym("ret"), alSym("ev")}},
			},
			[]any{
				alSym("let"),
				[]any{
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
						alSym("or"),
						[]any{alSym("<="), alSym("semi"), 0},
						[]any{alSym("u>="), alSym("semi"), 33554432},
					},
					[]any{alSym("ret"), 1073741824},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("scaled"), alSym("i64"), []any{alSym("shl"), alSym("semi"), 4}},
						[]any{
							alSym("c0"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("u<"), alSym("scaled"), 4194304}, 4194304, alSym("scaled")},
						},
						[]any{
							alSym("c1"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("arch-id")}, 1},
								[]any{alSym("and"), []any{alSym("+"), alSym("c0"), 16383}, -16384},
								[]any{alSym("and"), []any{alSym("+"), alSym("c0"), 4095}, -4096},
							},
						},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("if"), []any{alSym("u>"), alSym("c1"), 1073741824}, 1073741824, alSym("c1")},
					},
				},
			},
		},
	}
}

// Assembles the gc-arena-routines-b Alien-S v2 routine bundle by appending its 17 decomposed parts.
func xaAirRtW1sGcArenaRoutinesB() any {
	return append(
		xaAirRtW1sGcArenaRoutinesBPart01(),
		xaAirRtW1sGcArenaRoutinesBPart02(),
		xaAirRtW1sGcArenaRoutinesBPart03(),
		xaAirRtW1sGcArenaRoutinesBPart04(),
		xaAirRtW1sGcArenaRoutinesBPart05(),
		xaAirRtW1sGcArenaRoutinesBPart06(),
		xaAirRtW1sGcArenaRoutinesBPart07(),
		xaAirRtW1sGcArenaRoutinesBPart08(),
		xaAirRtW1sGcArenaRoutinesBPart09(),
		xaAirRtW1sGcArenaRoutinesBPart10(),
		xaAirRtW1sGcArenaRoutinesBPart11(),
		xaAirRtW1sGcArenaRoutinesBPart12(),
		xaAirRtW1sGcArenaRoutinesBPart13(),
		xaAirRtW1sGcArenaRoutinesBPart14(),
		xaAirRtW1sGcArenaRoutinesBPart15(),
		xaAirRtW1sGcArenaRoutinesBPart16(),
		xaAirRtW1sGcArenaRoutinesBPart17(),
	)
}

// Part 1 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 5 routines.
// local
func xaAirRtW1sLispIoRoutinesPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_str_join_rev",
			[]any{[]any{alSym("rchunks"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("rchunks")}, 7},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("tot"), alSym("i64"), 0},
					[]any{alSym("cnt"), alSym("i64"), 0},
					[]any{alSym("cur"), alSym("val"), alSym("rchunks")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("s"),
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
						[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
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
					alSym("if"),
					[]any{alSym("=="), alSym("cnt"), 1},
					[]any{
						alSym("ret"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("rchunks")}, 1}},
							8,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<="), alSym("tot"), 0},
					[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("tot")}},
						[]any{alSym("wp"), alSym("i64"), alSym("tot")},
						[]any{alSym("c2"), alSym("val"), alSym("rchunks")},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("c2")}, 7}, 1},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("s"),
									alSym("val"),
									[]any{
										alSym("load"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c2")}, 1}},
										8,
									},
								},
								[]any{alSym("so"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
								[]any{
									alSym("slen"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 8},
								},
							},
							[]any{alSym("set!"), alSym("wp"), []any{alSym("-"), alSym("wp"), alSym("slen")}},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("slen"), 0},
								[]any{
									alSym("memcpy"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16, alSym("wp")},
									},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("so"), 16}},
									alSym("slen"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("c2"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("c2")}, 1}},
									16,
								},
							},
						},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_pl_unesc",
			[]any{
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("beg"), alSym("i64")},
				[]any{alSym("end_i"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("raw_len"), alSym("i64"), []any{alSym("-"), alSym("end_i"), alSym("beg")}},
					[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("raw_len")}},
					[]any{
						alSym("si"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("src")}, 2}, 16},
					},
					[]any{
						alSym("di"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
					},
					[]any{alSym("i"), alSym("i64"), alSym("beg")},
					[]any{alSym("wp"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("end_i")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("c"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("si")}, alSym("i")},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("c"), 92},
								[]any{alSym("<"), alSym("i"), alSym("end_i")},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ec"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("si")}, alSym("i")},
										},
									},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("ec"), 110},
									[]any{alSym("set!"), alSym("c"), 10},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("ec"), 116},
										[]any{alSym("set!"), alSym("c"), 9},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("ec"), 114},
											[]any{alSym("set!"), alSym("c"), 13},
											[]any{alSym("set!"), alSym("c"), alSym("ec")},
										},
									},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("di")},
							alSym("wp"),
							[]any{alSym("trunc"), alSym("i8"), alSym("c")},
						},
						[]any{alSym("set!"), alSym("wp"), []any{alSym("+"), alSym("wp"), 1}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}}},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oo")}, 8, alSym("wp")},
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("oo"), 16}},
						alSym("wp"),
						[]any{alSym("trunc"), alSym("i8"), 0},
					},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_pl_is_fl",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<="), alSym("n"), 0}, []any{alSym("ret"), 0}},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{
						alSym("c0"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("buf")}, 0},
						},
					},
					[]any{alSym("has_dot_exp"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("c0"), 45}, []any{alSym("=="), alSym("c0"), 43}},
					[]any{alSym("set!"), alSym("i"), 1},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("d0"), alSym("i64"), alSym("i")}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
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
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("buf")}, alSym("i")},
										},
										48,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<"), alSym("d"), 0}, []any{alSym(">"), alSym("d"), 9}},
								[]any{alSym("break")},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("i"), alSym("d0")}, []any{alSym("ret"), 0}},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("<"), alSym("i"), alSym("n")},
							[]any{
								alSym("=="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("buf")}, alSym("i")},
								},
								46,
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("d1"), alSym("i64"), alSym("i")}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("n")},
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
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("buf")}, alSym("i")},
													},
													48,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("or"), []any{alSym("<"), alSym("d"), 0}, []any{alSym(">"), alSym("d"), 9}},
											[]any{alSym("break")},
										},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
									},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("i"), alSym("d1")}, []any{alSym("ret"), 0}},
								[]any{alSym("set!"), alSym("has_dot_exp"), 1},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("<"), alSym("i"), alSym("n")},
							[]any{
								alSym("=="),
								[]any{
									alSym("or"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("buf")}, alSym("i")},
									},
									32,
								},
								101,
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							[]any{alSym("if"), []any{alSym(">="), alSym("i"), alSym("n")}, []any{alSym("ret"), 0}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ec"),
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
									[]any{alSym("or"), []any{alSym("=="), alSym("ec"), 45}, []any{alSym("=="), alSym("ec"), 43}},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("d2"), alSym("i64"), alSym("i")}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("n")},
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
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("buf")}, alSym("i")},
													},
													48,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("or"), []any{alSym("<"), alSym("d"), 0}, []any{alSym(">"), alSym("d"), 9}},
											[]any{alSym("break")},
										},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
									},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("i"), alSym("d2")}, []any{alSym("ret"), 0}},
								[]any{alSym("set!"), alSym("has_dot_exp"), 1},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("i"), alSym("n")},
							[]any{alSym("!="), alSym("has_dot_exp"), 0},
						},
						[]any{alSym("ret"), 1},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_pl_cache_syms",
			[]any{[]any{alSym("tc"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("s0"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_quote"}},
					},
					[]any{
						alSym("s1"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_qq"}},
					},
					[]any{
						alSym("s2"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_unq"}},
					},
					[]any{
						alSym("s3"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_unqs"}},
					},
					[]any{
						alSym("s4"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_dot"}},
					},
					[]any{
						alSym("s5"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_veclit"}},
					},
				},
				[]any{
					alSym("store"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69752}},
					0,
					alSym("s0"),
				},
				[]any{
					alSym("store"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69760}},
					0,
					alSym("s1"),
				},
				[]any{
					alSym("store"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69768}},
					0,
					alSym("s2"),
				},
				[]any{
					alSym("store"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69776}},
					0,
					alSym("s3"),
				},
				[]any{
					alSym("store"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69784}},
					0,
					alSym("s4"),
				},
				[]any{
					alSym("store"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69792}},
					0,
					alSym("s5"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_pl_err",
			[]any{[]any{alSym("msg"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("av"), alSym("ptr"), []any{alSym("alloca"), 8}}},
				[]any{alSym("store"), alSym("val"), alSym("av"), 0, alSym("msg")},
				[]any{alSym("call-void"), "rt_b_error", 1, alSym("av")},
				[]any{alSym("ret")},
			},
		},
	}
}

// Part 2 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 1 routines.
// local
func xaAirRtW1sLispIoRoutinesPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_pl_err_suffix",
			[]any{
				[]any{alSym("src"), alSym("val")},
				[]any{alSym("idx_in"), alSym("i64")},
				[]any{alSym("slen"), alSym("i64")},
				[]any{alSym("msg"), alSym("val")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("idx"), alSym("i64"), alSym("idx_in")},
					[]any{
						alSym("delim_p"),
						alSym("i64"),
						[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1s_pl_delim"}},
					},
					[]any{
						alSym("is_sb"),
						alSym("b1"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("idx"), alSym("slen")},
					[]any{alSym("if"), alSym("is_sb"), []any{alSym("call-void"), "rt_w1s_sb_tick"}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("base_p"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("src")}, 2}, 16},
							},
							[]any{
								alSym("c"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("base_p")}, alSym("idx")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("c"), 59},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("nl"),
										alSym("i64"),
										[]any{
											alSym("sar"),
											[]any{
												alSym("val->i64"),
												[]any{
													alSym("call"),
													"rt_w1d_find_byte_short",
													[]any{alSym("i64->ptr"), alSym("base_p")},
													[]any{alSym("+"), alSym("idx"), 1},
													alSym("slen"),
													10,
												},
											},
											3,
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("idx"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("nl"), 0},
										alSym("slen"),
										[]any{alSym("+"), alSym("nl"), 1},
									},
								},
								[]any{alSym("continue")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("c"), 34}, []any{alSym("=="), alSym("c"), 124}},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("term"), alSym("i64"), alSym("c")},
									[]any{alSym("j"), alSym("i64"), []any{alSym("+"), alSym("idx"), 1}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), alSym("slen")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("ch"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("base_p")}, alSym("j")},
												},
											},
										},
										[]any{alSym("if"), []any{alSym("=="), alSym("ch"), alSym("term")}, []any{alSym("break")}},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("ch"), 92},
											[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 2}},
											[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("j"), alSym("slen")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("term"), 34},
											[]any{alSym("call-void"), "rt_w1s_pl_err", []any{alSym("data"), "rt_d_w1s_pl_ustr"}},
											[]any{alSym("call-void"), "rt_w1s_pl_err", []any{alSym("data"), "rt_d_w1s_pl_ubar"}},
										},
										[]any{alSym("ret")},
									},
								},
								[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("j"), 1}},
								[]any{alSym("continue")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("c"), 44},
								[]any{alSym("<"), []any{alSym("+"), alSym("idx"), 1}, alSym("slen")},
								[]any{
									alSym("=="),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("base_p")},
											[]any{alSym("+"), alSym("idx"), 1},
										},
									},
									64,
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("idx"), 2}},
								[]any{alSym("continue")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("delim_p")}, alSym("c")},
								},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("idx"), 1}},
								[]any{alSym("continue")},
							},
						},
						[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("idx"), 1}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("idx"), alSym("slen")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ch"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("base_p")}, alSym("idx")},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("delim_p")}, alSym("ch")},
										},
										0,
									},
									[]any{alSym("break")},
								},
								[]any{alSym("set!"), alSym("idx"), []any{alSym("+"), alSym("idx"), 1}},
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_w1s_pl_err", alSym("msg")},
				[]any{alSym("ret")},
			},
		},
	}
}

// Part 3 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: oversized `rt_w1s_parse_lisp_core` factored via xa-air-rt-w1s-rt-w1s-parse-lisp-core-form.
// local
func xaAirRtW1sLispIoRoutinesPart03() any {
	return []any{xaAirRtW1sRtW1sParseLispCoreForm()}
}

// Part 4 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 8 routines.
// local
func xaAirRtW1sLispIoRoutinesPart04() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_parse_lisp",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), []any{alSym("entry"), "rt_parse_lisp_val"}},
			[]any{alSym("tailcall"), "rt_w1s_parse_lisp_core", alSym("s"), 1},
		},
		[]any{
			alSym("routine"),
			"rt_parse_lisp",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("tailcall"), "rt_w1s_parse_lisp_core", alSym("s"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_spaces",
			[]any{[]any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("n"), 0},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("n")}}},
				[]any{
					alSym("memset"),
					[]any{
						alSym("i64->ptr"),
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
					},
					32,
					alSym("n"),
				},
				[]any{alSym("ret"), alSym("s")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_list_len",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("n"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), alSym("cur"), 7}, 1},
					[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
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
				[]any{alSym("ret"), alSym("n")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_proper_list_p",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cur"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), alSym("cur"), 7}, 1},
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
				[]any{alSym("ret"), []any{alSym("if"), []any{alSym("=="), alSym("cur"), 7}, 1, 0}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_cli_args_list",
			[]any{[]any{alSym("forms"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("forms")}, 7},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("args"), alSym("val"), []any{alSym("call"), "rt_b_car", alSym("forms")}},
					[]any{alSym("rest"), alSym("val"), []any{alSym("call"), "rt_b_cdr", alSym("forms")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("val->i64"), alSym("rest")}, 7},
						[]any{alSym("=="), []any{alSym("call"), "rt_w1s_proper_list_p", alSym("args")}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w1s_cli_args"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("ret"), alSym("args")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_fmt_prog_push_rev",
			[]any{
				[]any{alSym("items"), alSym("val")},
				[]any{alSym("ind"), alSym("i64")},
				[]any{alSym("sep"), alSym("val")},
				[]any{alSym("stk"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("r"), alSym("val"), []any{alSym("call"), "rt_b_reverse", alSym("items")}},
					[]any{alSym("acc"), alSym("val"), alSym("stk")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("r")}, 7}, 1},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("itm"), alSym("val"), []any{alSym("call"), "rt_b_car", alSym("r")}},
							[]any{
								alSym("job_val"),
								alSym("val"),
								[]any{
									alSym("call"),
									"rt_b_cons",
									alSym("itm"),
									[]any{alSym("fix-word"), []any{alSym("shl"), alSym("ind"), 3}},
								},
							},
							[]any{
								alSym("job"),
								alSym("val"),
								[]any{alSym("call"), "rt_b_cons", []any{alSym("i64->val"), 8}, alSym("job_val")},
							},
							[]any{
								alSym("sep_val"),
								alSym("val"),
								[]any{alSym("call"), "rt_b_cons", alSym("sep"), []any{alSym("i64->val"), 0}},
							},
							[]any{
								alSym("sep_job"),
								alSym("val"),
								[]any{alSym("call"), "rt_b_cons", []any{alSym("i64->val"), 0}, alSym("sep_val")},
							},
						},
						[]any{
							alSym("set!"),
							alSym("acc"),
							[]any{
								alSym("call"),
								"rt_b_cons",
								alSym("sep_job"),
								[]any{alSym("call"), "rt_b_cons", alSym("job"), alSym("acc")},
							},
						},
						[]any{alSym("set!"), alSym("r"), []any{alSym("call"), "rt_b_cdr", alSym("r")}},
					},
				},
				[]any{alSym("ret"), alSym("acc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1s_fmt_flat_list",
			[]any{[]any{alSym("xs"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("acc"), alSym("val"), []any{nil}},
					[]any{alSym("cur"), alSym("val"), alSym("xs")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("el"), alSym("val"), []any{alSym("call"), "rt_b_car", alSym("cur")}},
							[]any{alSym("s"), alSym("val"), []any{alSym("call-rt"), "rt_b_format_sexp", alSym("el")}},
							[]any{alSym("nxt"), alSym("val"), []any{alSym("call"), "rt_b_cdr", alSym("cur")}},
						},
						[]any{alSym("set!"), alSym("acc"), []any{alSym("call"), "rt_b_cons", alSym("s"), alSym("acc")}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("nxt")}, 7}, 1},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_sp"}, alSym("acc")},
							},
						},
						[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
					},
				},
				[]any{alSym("tailcall"), "rt_w1s_str_join_rev", alSym("acc")},
			},
		},
	}
}

// Part 5 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 1 routines.
// local
func xaAirRtW1sLispIoRoutinesPart05() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1s_fmt_one_form",
			[]any{[]any{alSym("form"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("k_defun"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_defun_k"}},
					},
					[]any{
						alSym("k_let"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_let_k"}},
					},
					[]any{
						alSym("k_if"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_if_k"}},
					},
					[]any{
						alSym("k_list"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_list_k"}},
					},
					[]any{
						alSym("k_catch"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_catch_k"}},
					},
					[]any{
						alSym("k_while"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_while_k"}},
					},
					[]any{
						alSym("k_progn"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_progn_k"}},
					},
					[]any{
						alSym("k_and"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_and_k"}},
					},
					[]any{
						alSym("k_or"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_string_to_symbol", []any{alSym("data"), "rt_d_w1s_or_k"}},
					},
					[]any{
						alSym("init_pair"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_cons", alSym("form"), []any{alSym("i64->val"), 0}},
					},
					[]any{
						alSym("init_job"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_cons", []any{alSym("i64->val"), 8}, alSym("init_pair")},
					},
					[]any{
						alSym("stk"),
						alSym("val"),
						[]any{alSym("call"), "rt_b_cons", alSym("init_job"), []any{nil}},
					},
					[]any{alSym("out"), alSym("val"), []any{nil}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("stk")}, 7}, 1},
					[]any{alSym("call-void"), "rt_w1s_sb_tick"},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("top"), alSym("val"), []any{alSym("call"), "rt_b_car", alSym("stk")}},
							[]any{alSym("rem"), alSym("val"), []any{alSym("call"), "rt_b_cdr", alSym("stk")}},
							[]any{
								alSym("tag"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("val->i64"), []any{alSym("call"), "rt_b_car", alSym("top")}}, 3},
							},
							[]any{alSym("payload"), alSym("val"), []any{alSym("call"), "rt_b_cdr", alSym("top")}},
							[]any{alSym("v"), alSym("val"), []any{alSym("call"), "rt_b_car", alSym("payload")}},
							[]any{
								alSym("ind"),
								alSym("i64"),
								[]any{
									alSym("sar"),
									[]any{alSym("val->i64"), []any{alSym("call"), "rt_b_cdr", alSym("payload")}},
									3,
								},
							},
						},
						[]any{alSym("set!"), alSym("stk"), alSym("rem")},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tag"), 0},
							[]any{alSym("set!"), alSym("out"), []any{alSym("call"), "rt_b_cons", alSym("v"), alSym("out")}},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("v")}, 7}, 1},
									[]any{alSym("=="), []any{alSym("call"), "rt_w1s_proper_list_p", alSym("v")}, 0},
								},
								[]any{
									alSym("set!"),
									alSym("out"),
									[]any{
										alSym("call"),
										"rt_b_cons",
										[]any{alSym("call-rt"), "rt_b_format_sexp", alSym("v")},
										alSym("out"),
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("hd"), alSym("val"), []any{alSym("call"), "rt_b_car", alSym("v")}},
										[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_w1s_list_len", alSym("v")}},
										[]any{alSym("handled"), alSym("i64"), 0},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{
												alSym("=="),
												[]any{alSym("val->i64"), alSym("hd")},
												[]any{alSym("val->i64"), alSym("k_defun")},
											},
											[]any{alSym(">="), alSym("n"), 4},
										},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("nm"),
													alSym("val"),
													[]any{alSym("call-rt"), "rt_b_format_sexp", []any{alSym("call"), "rt_b_cadr", alSym("v")}},
												},
												[]any{
													alSym("ps"),
													alSym("val"),
													[]any{alSym("call"), "rt_b_cadr", []any{alSym("call"), "rt_b_cdr", alSym("v")}},
												},
												[]any{
													alSym("body"),
													alSym("val"),
													[]any{alSym("call"), "rt_b_cddr", []any{alSym("call"), "rt_b_cdr", alSym("v")}},
												},
												[]any{
													alSym("pstr"),
													alSym("val"),
													[]any{
														alSym("if"),
														[]any{alSym("=="), []any{alSym("val->i64"), alSym("ps")}, 7},
														[]any{alSym("data"), "rt_d_w1s_fp_empty_p"},
														[]any{alSym("call-rt"), "rt_b_format_sexp", alSym("ps")},
													},
												},
												[]any{
													alSym("hdr"),
													alSym("val"),
													[]any{
														alSym("call"),
														"rt_str_append2",
														[]any{
															alSym("call"),
															"rt_str_append2",
															[]any{alSym("data"), "rt_d_lparen"},
															[]any{alSym("data"), "rt_d_w1s_fp_defun_p"},
														},
														[]any{
															alSym("call"),
															"rt_str_append2",
															alSym("nm"),
															[]any{alSym("call"), "rt_str_append2", []any{alSym("data"), "rt_d_sp"}, alSym("pstr")},
														},
													},
												},
												[]any{alSym("bflat"), alSym("val"), []any{alSym("call"), "rt_w1s_fmt_flat_list", alSym("body")}},
												[]any{
													alSym("flat"),
													alSym("val"),
													[]any{
														alSym("call"),
														"rt_str_append2",
														alSym("hdr"),
														[]any{
															alSym("call"),
															"rt_str_append2",
															[]any{alSym("data"), "rt_d_sp"},
															[]any{alSym("call"), "rt_str_append2", alSym("bflat"), []any{alSym("data"), "rt_d_rparen"}},
														},
													},
												},
												[]any{
													alSym("flen"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("flat")}, 2}},
														8,
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("<="), []any{alSym("+"), alSym("flen"), alSym("ind")}, 88},
												[]any{
													alSym("set!"),
													alSym("out"),
													[]any{alSym("call"), "rt_b_cons", alSym("flat"), alSym("out")},
												},
												[]any{
													alSym("let*"),
													[]any{
														[]any{alSym("nind"), alSym("i64"), []any{alSym("+"), alSym("ind"), 2}},
														[]any{
															alSym("pad"),
															alSym("val"),
															[]any{
																alSym("call"),
																"rt_str_append2",
																[]any{alSym("data"), "rt_d_nl"},
																[]any{alSym("call"), "rt_w1s_spaces", alSym("nind")},
															},
														},
														[]any{
															alSym("rp_job"),
															alSym("val"),
															[]any{
																alSym("call"),
																"rt_b_cons",
																[]any{alSym("i64->val"), 0},
																[]any{
																	alSym("call"),
																	"rt_b_cons",
																	[]any{alSym("data"), "rt_d_rparen"},
																	[]any{alSym("i64->val"), 0},
																},
															},
														},
													},
													[]any{
														alSym("set!"),
														alSym("stk"),
														[]any{
															alSym("call"),
															"rt_w1s_fmt_prog_push_rev",
															alSym("body"),
															alSym("nind"),
															alSym("pad"),
															[]any{alSym("call"), "rt_b_cons", alSym("rp_job"), alSym("stk")},
														},
													},
													[]any{
														alSym("set!"),
														alSym("out"),
														[]any{alSym("call"), "rt_b_cons", alSym("hdr"), alSym("out")},
													},
												},
											},
											[]any{alSym("set!"), alSym("handled"), 1},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("handled"), 0},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("flat"), alSym("val"), []any{alSym("call-rt"), "rt_b_format_sexp", alSym("v")}},
												[]any{
													alSym("flen"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("flat")}, 2}},
														8,
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("<="), []any{alSym("+"), alSym("flen"), alSym("ind")}, 88},
												[]any{
													alSym("set!"),
													alSym("out"),
													[]any{alSym("call"), "rt_b_cons", alSym("flat"), alSym("out")},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("rp_job"),
															alSym("val"),
															[]any{
																alSym("call"),
																"rt_b_cons",
																[]any{alSym("i64->val"), 0},
																[]any{
																	alSym("call"),
																	"rt_b_cons",
																	[]any{alSym("data"), "rt_d_rparen"},
																	[]any{alSym("i64->val"), 0},
																},
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("and"),
															[]any{
																alSym("=="),
																[]any{alSym("val->i64"), alSym("hd")},
																[]any{alSym("val->i64"), alSym("k_let")},
															},
															[]any{alSym(">="), alSym("n"), 3},
															[]any{
																alSym("=="),
																[]any{alSym("and"), []any{alSym("val->i64"), []any{alSym("call"), "rt_b_cadr", alSym("v")}}, 7},
																1,
															},
														},
														[]any{
															alSym("let*"),
															[]any{
																[]any{alSym("bnds"), alSym("val"), []any{alSym("call"), "rt_b_cadr", alSym("v")}},
																[]any{alSym("body"), alSym("val"), []any{alSym("call"), "rt_b_cddr", alSym("v")}},
																[]any{alSym("bindind"), alSym("i64"), []any{alSym("+"), alSym("ind"), 6}},
																[]any{alSym("bodyind"), alSym("i64"), []any{alSym("+"), alSym("ind"), 2}},
																[]any{
																	alSym("bpad"),
																	alSym("val"),
																	[]any{
																		alSym("call"),
																		"rt_str_append2",
																		[]any{alSym("data"), "rt_d_nl"},
																		[]any{alSym("call"), "rt_w1s_spaces", alSym("bindind")},
																	},
																},
																[]any{
																	alSym("pad"),
																	alSym("val"),
																	[]any{
																		alSym("call"),
																		"rt_str_append2",
																		[]any{alSym("data"), "rt_d_nl"},
																		[]any{alSym("call"), "rt_w1s_spaces", alSym("bodyind")},
																	},
																},
																[]any{
																	alSym("s1"),
																	alSym("val"),
																	[]any{alSym("call"), "rt_b_cons", alSym("rp_job"), alSym("stk")},
																},
																[]any{
																	alSym("s2"),
																	alSym("val"),
																	[]any{
																		alSym("call"),
																		"rt_w1s_fmt_prog_push_rev",
																		alSym("body"),
																		alSym("bodyind"),
																		alSym("pad"),
																		alSym("s1"),
																	},
																},
																[]any{
																	alSym("s3"),
																	alSym("val"),
																	[]any{alSym("call"), "rt_b_cons", alSym("rp_job"), alSym("s2")},
																},
																[]any{
																	alSym("s4"),
																	alSym("val"),
																	[]any{
																		alSym("call"),
																		"rt_w1s_fmt_prog_push_rev",
																		[]any{alSym("call"), "rt_b_cdr", alSym("bnds")},
																		alSym("bindind"),
																		alSym("bpad"),
																		alSym("s3"),
																	},
																},
																[]any{
																	alSym("b0"),
																	alSym("val"),
																	[]any{
																		alSym("call"),
																		"rt_b_cons",
																		[]any{alSym("call"), "rt_b_car", alSym("bnds")},
																		[]any{alSym("fix-word"), []any{alSym("shl"), alSym("bindind"), 3}},
																	},
																},
																[]any{
																	alSym("b0_job"),
																	alSym("val"),
																	[]any{alSym("call"), "rt_b_cons", []any{alSym("i64->val"), 8}, alSym("b0")},
																},
															},
															[]any{
																alSym("set!"),
																alSym("stk"),
																[]any{alSym("call"), "rt_b_cons", alSym("b0_job"), alSym("s4")},
															},
															[]any{
																alSym("set!"),
																alSym("out"),
																[]any{
																	alSym("call"),
																	"rt_b_cons",
																	[]any{
																		alSym("call"),
																		"rt_str_append2",
																		[]any{alSym("data"), "rt_d_lparen"},
																		[]any{alSym("data"), "rt_d_w1s_fp_let_p"},
																	},
																	alSym("out"),
																},
															},
															[]any{alSym("set!"), alSym("handled"), 1},
														},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("and"),
															[]any{alSym("=="), alSym("handled"), 0},
															[]any{
																alSym("=="),
																[]any{alSym("val->i64"), alSym("hd")},
																[]any{alSym("val->i64"), alSym("k_if")},
															},
															[]any{alSym("or"), []any{alSym("=="), alSym("n"), 3}, []any{alSym("=="), alSym("n"), 4}},
														},
														[]any{
															alSym("let*"),
															[]any{
																[]any{alSym("tst"), alSym("val"), []any{alSym("call"), "rt_b_cadr", alSym("v")}},
																[]any{
																	alSym("thn"),
																	alSym("val"),
																	[]any{alSym("call"), "rt_b_cadr", []any{alSym("call"), "rt_b_cdr", alSym("v")}},
																},
																[]any{
																	alSym("r3"),
																	alSym("val"),
																	[]any{alSym("call"), "rt_b_cddr", []any{alSym("call"), "rt_b_cdr", alSym("v")}},
																},
																[]any{
																	alSym("pad"),
																	alSym("val"),
																	[]any{
																		alSym("call"),
																		"rt_str_append2",
																		[]any{alSym("data"), "rt_d_nl"},
																		[]any{alSym("call"), "rt_w1s_spaces", []any{alSym("+"), alSym("ind"), 2}},
																	},
																},
																[]any{
																	alSym("s1"),
																	alSym("val"),
																	[]any{alSym("call"), "rt_b_cons", alSym("rp_job"), alSym("stk")},
																},
																[]any{alSym("s2"), alSym("val"), alSym("s1")},
															},
															[]any{
																alSym("if"),
																[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("r3")}, 7}, 1},
																[]any{
																	alSym("let*"),
																	[]any{
																		[]any{
																			alSym("alt_job"),
																			alSym("val"),
																			[]any{
																				alSym("call"),
																				"rt_b_cons",
																				[]any{alSym("i64->val"), 8},
																				[]any{
																					alSym("call"),
																					"rt_b_cons",
																					[]any{alSym("call"), "rt_b_car", alSym("r3")},
																					[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("ind"), 2}, 3}},
																				},
																			},
																		},
																		[]any{
																			alSym("pad_job"),
																			alSym("val"),
																			[]any{
																				alSym("call"),
																				"rt_b_cons",
																				[]any{alSym("i64->val"), 0},
																				[]any{alSym("call"), "rt_b_cons", alSym("pad"), []any{alSym("i64->val"), 0}},
																			},
																		},
																	},
																	[]any{
																		alSym("set!"),
																		alSym("s2"),
																		[]any{
																			alSym("call"),
																			"rt_b_cons",
																			alSym("pad_job"),
																			[]any{alSym("call"), "rt_b_cons", alSym("alt_job"), alSym("s1")},
																		},
																	},
																},
															},
															[]any{
																alSym("let*"),
																[]any{
																	[]any{
																		alSym("thn_job"),
																		alSym("val"),
																		[]any{
																			alSym("call"),
																			"rt_b_cons",
																			[]any{alSym("i64->val"), 8},
																			[]any{
																				alSym("call"),
																				"rt_b_cons",
																				alSym("thn"),
																				[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("ind"), 2}, 3}},
																			},
																		},
																	},
																	[]any{
																		alSym("pad_job"),
																		alSym("val"),
																		[]any{
																			alSym("call"),
																			"rt_b_cons",
																			[]any{alSym("i64->val"), 0},
																			[]any{alSym("call"), "rt_b_cons", alSym("pad"), []any{alSym("i64->val"), 0}},
																		},
																	},
																	[]any{
																		alSym("tst_job"),
																		alSym("val"),
																		[]any{
																			alSym("call"),
																			"rt_b_cons",
																			[]any{alSym("i64->val"), 8},
																			[]any{
																				alSym("call"),
																				"rt_b_cons",
																				alSym("tst"),
																				[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("ind"), 4}, 3}},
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
																		alSym("tst_job"),
																		[]any{
																			alSym("call"),
																			"rt_b_cons",
																			alSym("pad_job"),
																			[]any{alSym("call"), "rt_b_cons", alSym("thn_job"), alSym("s2")},
																		},
																	},
																},
																[]any{
																	alSym("set!"),
																	alSym("out"),
																	[]any{
																		alSym("call"),
																		"rt_b_cons",
																		[]any{
																			alSym("call"),
																			"rt_str_append2",
																			[]any{alSym("data"), "rt_d_lparen"},
																			[]any{alSym("data"), "rt_d_w1s_fp_if_p"},
																		},
																		alSym("out"),
																	},
																},
																[]any{alSym("set!"), alSym("handled"), 1},
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("and"),
															[]any{alSym("=="), alSym("handled"), 0},
															[]any{
																alSym("=="),
																[]any{alSym("val->i64"), alSym("hd")},
																[]any{alSym("val->i64"), alSym("k_while")},
															},
															[]any{alSym(">="), alSym("n"), 3},
														},
														[]any{
															alSym("let*"),
															[]any{
																[]any{alSym("wcond"), alSym("val"), []any{alSym("call"), "rt_b_cadr", alSym("v")}},
																[]any{alSym("body"), alSym("val"), []any{alSym("call"), "rt_b_cddr", alSym("v")}},
																[]any{alSym("nind"), alSym("i64"), []any{alSym("+"), alSym("ind"), 2}},
																[]any{
																	alSym("pad"),
																	alSym("val"),
																	[]any{
																		alSym("call"),
																		"rt_str_append2",
																		[]any{alSym("data"), "rt_d_nl"},
																		[]any{alSym("call"), "rt_w1s_spaces", alSym("nind")},
																	},
																},
																[]any{
																	alSym("s1"),
																	alSym("val"),
																	[]any{alSym("call"), "rt_b_cons", alSym("rp_job"), alSym("stk")},
																},
																[]any{
																	alSym("s2"),
																	alSym("val"),
																	[]any{
																		alSym("call"),
																		"rt_w1s_fmt_prog_push_rev",
																		alSym("body"),
																		alSym("nind"),
																		alSym("pad"),
																		alSym("s1"),
																	},
																},
																[]any{
																	alSym("cjob"),
																	alSym("val"),
																	[]any{
																		alSym("call"),
																		"rt_b_cons",
																		[]any{alSym("i64->val"), 8},
																		[]any{
																			alSym("call"),
																			"rt_b_cons",
																			alSym("wcond"),
																			[]any{alSym("fix-word"), []any{alSym("shl"), []any{alSym("+"), alSym("ind"), 7}, 3}},
																		},
																	},
																},
															},
															[]any{
																alSym("set!"),
																alSym("stk"),
																[]any{alSym("call"), "rt_b_cons", alSym("cjob"), alSym("s2")},
															},
															[]any{
																alSym("set!"),
																alSym("out"),
																[]any{
																	alSym("call"),
																	"rt_b_cons",
																	[]any{
																		alSym("call"),
																		"rt_str_append2",
																		[]any{alSym("data"), "rt_d_lparen"},
																		[]any{alSym("data"), "rt_d_w1s_fp_while_p"},
																	},
																	alSym("out"),
																},
															},
															[]any{alSym("set!"), alSym("handled"), 1},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("handled"), 0},
														[]any{
															alSym("let"),
															[]any{[]any{alSym("is_blk"), alSym("i64"), 0}},
															[]any{
																alSym("if"),
																[]any{
																	alSym("or"),
																	[]any{
																		alSym("and"),
																		[]any{
																			alSym("=="),
																			[]any{alSym("val->i64"), alSym("hd")},
																			[]any{alSym("val->i64"), alSym("k_list")},
																		},
																		[]any{alSym(">="), alSym("n"), 4},
																	},
																	[]any{
																		alSym("and"),
																		[]any{
																			alSym("=="),
																			[]any{alSym("val->i64"), alSym("hd")},
																			[]any{alSym("val->i64"), alSym("k_catch")},
																		},
																		[]any{alSym(">="), alSym("n"), 2},
																	},
																	[]any{
																		alSym("and"),
																		[]any{
																			alSym("=="),
																			[]any{alSym("val->i64"), alSym("hd")},
																			[]any{alSym("val->i64"), alSym("k_progn")},
																		},
																		[]any{alSym(">="), alSym("n"), 2},
																	},
																	[]any{
																		alSym("and"),
																		[]any{
																			alSym("=="),
																			[]any{alSym("val->i64"), alSym("hd")},
																			[]any{alSym("val->i64"), alSym("k_and")},
																		},
																		[]any{alSym(">="), alSym("n"), 3},
																	},
																	[]any{
																		alSym("and"),
																		[]any{
																			alSym("=="),
																			[]any{alSym("val->i64"), alSym("hd")},
																			[]any{alSym("val->i64"), alSym("k_or")},
																		},
																		[]any{alSym(">="), alSym("n"), 3},
																	},
																},
																[]any{alSym("set!"), alSym("is_blk"), 1},
															},
															[]any{
																alSym("if"),
																[]any{alSym("!="), alSym("is_blk"), 0},
																[]any{
																	alSym("let*"),
																	[]any{
																		[]any{alSym("nind"), alSym("i64"), []any{alSym("+"), alSym("ind"), 2}},
																		[]any{
																			alSym("pad"),
																			alSym("val"),
																			[]any{
																				alSym("call"),
																				"rt_str_append2",
																				[]any{alSym("data"), "rt_d_nl"},
																				[]any{alSym("call"), "rt_w1s_spaces", alSym("nind")},
																			},
																		},
																		[]any{
																			alSym("s1"),
																			alSym("val"),
																			[]any{alSym("call"), "rt_b_cons", alSym("rp_job"), alSym("stk")},
																		},
																		[]any{alSym("bname"), alSym("val"), []any{alSym("call"), "rt_b_symbol_to_string", alSym("hd")}},
																	},
																	[]any{
																		alSym("set!"),
																		alSym("stk"),
																		[]any{
																			alSym("call"),
																			"rt_w1s_fmt_prog_push_rev",
																			[]any{alSym("call"), "rt_b_cdr", alSym("v")},
																			alSym("nind"),
																			alSym("pad"),
																			alSym("s1"),
																		},
																	},
																	[]any{
																		alSym("set!"),
																		alSym("out"),
																		[]any{
																			alSym("call"),
																			"rt_b_cons",
																			[]any{alSym("call"), "rt_str_append2", []any{alSym("data"), "rt_d_lparen"}, alSym("bname")},
																			alSym("out"),
																		},
																	},
																},
																[]any{
																	alSym("set!"),
																	alSym("out"),
																	[]any{alSym("call"), "rt_b_cons", alSym("flat"), alSym("out")},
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
				},
				[]any{alSym("tailcall"), "rt_w1s_str_join_rev", alSym("out")},
			},
		},
	}
}

// Part 6 of the xa-air-rt-w1s-lisp-io-routines Alien-S routine bundle: 1 routines.
// local
func xaAirRtW1sLispIoRoutinesPart06() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_format_program",
			[]any{[]any{alSym("forms"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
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
			[]any{alSym("call-void"), "rt_w1s_sb_tick"},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("forms")}, 7},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_empty"}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("val"), alSym("forms")},
					[]any{alSym("acc"), alSym("val"), []any{nil}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
					[]any{alSym("call-void"), "rt_w1s_sb_tick"},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("f"), alSym("val"), []any{alSym("call"), "rt_b_car", alSym("cur")}},
							[]any{alSym("nxt"), alSym("val"), []any{alSym("call"), "rt_b_cdr", alSym("cur")}},
							[]any{alSym("fstr"), alSym("val"), []any{alSym("call"), "rt_w1s_fmt_one_form", alSym("f")}},
						},
						[]any{
							alSym("set!"),
							alSym("acc"),
							[]any{alSym("call"), "rt_b_cons", alSym("fstr"), alSym("acc")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("nxt")}, 7}, 1},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_w1s_fp_nl2"}, alSym("acc")},
							},
						},
						[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("val->i64"), alSym("cur")}, 7},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_pair"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("set!"),
					alSym("acc"),
					[]any{alSym("call"), "rt_b_cons", []any{alSym("data"), "rt_d_w1s_fp_nl"}, alSym("acc")},
				},
				[]any{alSym("tailcall"), "rt_w1s_str_join_rev", alSym("acc")},
			},
		},
	}
}

// Assembles the lisp-io-routines Alien-S v2 routine bundle by appending its 6 decomposed parts.
func xaAirRtW1sLispIoRoutines() any {
	return append(
		xaAirRtW1sLispIoRoutinesPart01(),
		xaAirRtW1sLispIoRoutinesPart02(),
		xaAirRtW1sLispIoRoutinesPart03(),
		xaAirRtW1sLispIoRoutinesPart04(),
		xaAirRtW1sLispIoRoutinesPart05(),
		xaAirRtW1sLispIoRoutinesPart06(),
	)
}

