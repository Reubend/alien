// [Alien pure view (go) | 60 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alList(xs ...any) []any { return xs }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }

// Map natural 8x8 index (0..63) to JPEG zigzag index (0..63) for the read-only FDCT table.
// local
func xaAirRtW1r5N2zOne(nat any) any {
	r := alShr(nat, 3)
	c := (nat & 7)
	s := alWrap((r + c))
	if (s <= 7) {
		tri := alShr(alWrap((s * alWrap((s + 1)))), 1)
		if ((s & 1) == 0) {
			return alWrap((tri + c))
		} else {
			return alWrap((tri + r))
		}
	} else {
		s2 := alWrap((14 - s))
		tri := alWrap((64 - alShr(alWrap((alWrap((s2 + 1)) * alWrap((s2 + 2)))), 1)))
		if ((s & 1) == 0) {
			return alWrap((tri + alWrap((c - alWrap((s - 7))))))
		} else {
			return alWrap((tri + alWrap((r - alWrap((s - 7))))))
		}
	}
}

// Append 64-byte nat->zz table onto reversed accumulator acc (occupies bytes 1024..1087 of rt_d_w1r5_qrecip).
// local
func xaAirRtW1r5N2zLoop(i any, acc any) any {
	if (i >= 64) {
		return reverse(acc)
	} else {
		return xaAirRtW1r5N2zLoop(alWrap((i + 1)), alCons(xaAirRtW1r5N2zOne(i), acc))
	}
}

// Build 256-entry LE u32 table of exact 24-bit reciprocals ((1 << 24) + q - 1) / q for q=1..255 (entry 0 = 0),
// followed by 64-byte nat->zz lookup table at byte offset 1024.
// local
func xaAirRtW1r5QrecipLoop(q any, acc any) any {
	if (q >= 256) {
		return xaAirRtW1r5N2zLoop(0, acc)
	} else {
		r := func() any { if (q == 0) { return 0 }; return alDiv(alWrap((16777215 + q)), q) }()
		return xaAirRtW1r5QrecipLoop(alWrap((q + 1)), xaMachoPushU32(r, acc))
	}
}

// Returns the 1088-byte read-only FDCT table (1024B 24-bit reciprocals + 64B nat->zz at offset 1024).
func xaAirRtW1r5QrecipBytes() any {
	return xaAirRtW1r5QrecipLoop(0, nil)
}

// Clone an i64-vec (charging sandbox copy fuel when sb == 2) keeping dst GC-rooted across rt_alloc.
// local
func xaAirRtW1r5CloneI64vRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1f_clone_i64v",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("dlen"), alSym("i64")},
			[]any{alSym("sb"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("total"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("+"), []any{alSym("shl"), alSym("dlen"), 3}, 23}, -8},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("sb"), 2},
				[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("shr"), alSym("total"), 6}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("obj"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("total")}},
					[]any{alSym("dsrc"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5}},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 8}},
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dsrc"), 8}},
					[]any{alSym("-"), alSym("total"), 8},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("obj")},
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("total"), 8}, 136},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("obj"), 5}}},
			},
		},
	}
}

// Hardware leaf stubs for all 5 R5 codec builtins (return 0 when not overridden by target SIMD leaf).
// local
func xaAirRtW1r5HwStubs() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_r5_png_unfilter_hw",
			[]any{
				[]any{alSym("fbm"), alSym("i64")},
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("rp"), alSym("i64")},
				[]any{alSym("pp"), alSym("i64")},
				[]any{alSym("rb"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("attrs"),
				alSym("noguard"),
				alSym("noinline"),
				alSym("x64-hw-leaf"),
				alSym("a64-media-hw"),
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_r5_media_ext_hw",
			[]any{
				[]any{alSym("fbm"), alSym("i64")},
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("rp"), alSym("i64")},
				[]any{alSym("pp"), alSym("i64")},
				[]any{alSym("rb"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-media-hw")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_r5_inflate_hw",
			[]any{
				[]any{alSym("fbm"), alSym("i64")},
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("rp"), alSym("i64")},
				[]any{alSym("pp"), alSym("i64")},
				[]any{alSym("rb"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-media-hw")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_r5_color_hw",
			[]any{
				[]any{alSym("fbm"), alSym("i64")},
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("rp"), alSym("i64")},
				[]any{alSym("pp"), alSym("i64")},
				[]any{alSym("rb"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-media-hw")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_r5_jdec_hw",
			[]any{
				[]any{alSym("fbm"), alSym("i64")},
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("rp"), alSym("i64")},
				[]any{alSym("pp"), alSym("i64")},
				[]any{alSym("rb"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-media-hw")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_r5_jenc_hw",
			[]any{
				[]any{alSym("fbm"), alSym("i64")},
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("rp"), alSym("i64")},
				[]any{alSym("pp"), alSym("i64")},
				[]any{alSym("rb"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-media-hw")},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_r5_vp8l_xform_hw",
			[]any{
				[]any{alSym("opm"), alSym("i64")},
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("pp"), alSym("i64")},
				[]any{alSym("px"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("attrs"),
				alSym("noguard"),
				alSym("noinline"),
				alSym("x64-hw-leaf"),
				alSym("a64-media-hw"),
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_r5_idct8x8_hw",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("stride4"), alSym("i64")},
				[]any{alSym("cp"), alSym("i64")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("attrs"),
				alSym("noguard"),
				alSym("noinline"),
				alSym("x64-hw-leaf"),
				alSym("a64-media-hw"),
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_r5_fdct8x8_hw",
			[]any{
				[]any{alSym("wsp"), alSym("i64")},
				[]any{alSym("coff"), alSym("i64")},
				[]any{alSym("sp"), alSym("i64")},
				[]any{alSym("stride"), alSym("i64")},
				[]any{alSym("qp"), alSym("i64")},
				[]any{alSym("rtab"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("attrs"),
				alSym("noguard"),
				alSym("noinline"),
				alSym("x64-hw-leaf"),
				alSym("a64-media-hw"),
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_r5_vp8_lpf_hw",
			[]any{
				[]any{alSym("mcm"), alSym("i64")},
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("stride"), alSym("i64")},
				[]any{alSym("blh"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("attrs"),
				alSym("noguard"),
				alSym("noinline"),
				alSym("x64-hw-leaf"),
				alSym("a64-media-hw"),
			},
			[]any{alSym("ret"), 0},
		},
	}
}

// Portable exact scalar PNG row unfilter starting at byte index `start` (filter 0/1/5/6 never touch pp).
// local
func xaAirRtW1r5PngSwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_png_unfilter_sw",
		[]any{
			[]any{alSym("flt"), alSym("i64")},
			[]any{alSym("bpp"), alSym("i64")},
			[]any{alSym("dp"), alSym("i64")},
			[]any{alSym("rp"), alSym("i64")},
			[]any{alSym("pp"), alSym("i64")},
			[]any{alSym("rb"), alSym("i64")},
			[]any{alSym("start"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("i"), alSym("i64"), alSym("start")}},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("rb")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("x"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, alSym("i")},
							},
						},
						[]any{alSym("r"), alSym("i64"), alSym("x")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("flt"), 1}, []any{alSym("=="), alSym("flt"), 6}},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("i"), alSym("bpp")},
							[]any{
								alSym("set!"),
								alSym("r"),
								[]any{
									alSym("+"),
									alSym("x"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											[]any{alSym("-"), alSym("i"), alSym("bpp")},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("flt"), 2},
							[]any{
								alSym("set!"),
								alSym("r"),
								[]any{
									alSym("+"),
									alSym("x"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pp")}, alSym("i")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("flt"), 3},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("lf"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym(">="), alSym("i"), alSym("bpp")},
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("dp")},
														[]any{alSym("-"), alSym("i"), alSym("bpp")},
													},
												},
												0,
											},
										},
										[]any{
											alSym("up"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pp")}, alSym("i")},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("r"),
										[]any{
											alSym("+"),
											alSym("x"),
											[]any{alSym("shr"), []any{alSym("+"), alSym("lf"), alSym("up")}, 1},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("flt"), 5},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("i"), alSym("bpp")},
										[]any{
											alSym("set!"),
											alSym("r"),
											[]any{
												alSym("+"),
												alSym("x"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i8"),
															[]any{alSym("i64->ptr"), alSym("dp")},
															[]any{alSym("-"), alSym("i"), alSym("bpp")},
														},
													},
													1,
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("flt"), 4},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("lf"),
													alSym("i64"),
													[]any{
														alSym("if"),
														[]any{alSym(">="), alSym("i"), alSym("bpp")},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i8"),
																[]any{alSym("i64->ptr"), alSym("dp")},
																[]any{alSym("-"), alSym("i"), alSym("bpp")},
															},
														},
														0,
													},
												},
												[]any{
													alSym("up"),
													alSym("i64"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pp")}, alSym("i")},
													},
												},
												[]any{
													alSym("ul"),
													alSym("i64"),
													[]any{
														alSym("if"),
														[]any{alSym(">="), alSym("i"), alSym("bpp")},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i8"),
																[]any{alSym("i64->ptr"), alSym("pp")},
																[]any{alSym("-"), alSym("i"), alSym("bpp")},
															},
														},
														0,
													},
												},
												[]any{
													alSym("p"),
													alSym("i64"),
													[]any{alSym("-"), []any{alSym("+"), alSym("lf"), alSym("up")}, alSym("ul")},
												},
												[]any{alSym("da"), alSym("i64"), []any{alSym("-"), alSym("p"), alSym("lf")}},
												[]any{
													alSym("pa"),
													alSym("i64"),
													[]any{
														alSym("if"),
														[]any{alSym("<"), alSym("da"), 0},
														[]any{alSym("-"), 0, alSym("da")},
														alSym("da"),
													},
												},
												[]any{alSym("db"), alSym("i64"), []any{alSym("-"), alSym("p"), alSym("up")}},
												[]any{
													alSym("pb"),
													alSym("i64"),
													[]any{
														alSym("if"),
														[]any{alSym("<"), alSym("db"), 0},
														[]any{alSym("-"), 0, alSym("db")},
														alSym("db"),
													},
												},
												[]any{alSym("dc"), alSym("i64"), []any{alSym("-"), alSym("p"), alSym("ul")}},
												[]any{
													alSym("pc"),
													alSym("i64"),
													[]any{
														alSym("if"),
														[]any{alSym("<"), alSym("dc"), 0},
														[]any{alSym("-"), 0, alSym("dc")},
														alSym("dc"),
													},
												},
												[]any{
													alSym("pr"),
													alSym("i64"),
													[]any{
														alSym("if"),
														[]any{
															alSym("and"),
															[]any{alSym("<="), alSym("pa"), alSym("pb")},
															[]any{alSym("<="), alSym("pa"), alSym("pc")},
														},
														alSym("lf"),
														[]any{alSym("if"), []any{alSym("<="), alSym("pb"), alSym("pc")}, alSym("up"), alSym("ul")},
													},
												},
											},
											[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("x"), alSym("pr")}},
										},
									},
								},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), alSym("dp")},
						alSym("i"),
						[]any{alSym("trunc"), alSym("i8"), alSym("r")},
					},
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
			},
		},
	}
}

// Portable fallback for extended media ops flt 7..8 (pal8 RGB/RGBA LUT expand) and flt 12 (i32-vec -> u8-vec pack).
// Returns 0 on success or -1 if flt 7 encountered a negative (out-of-range) LUT entry.
// local
func xaAirRtW1r5MediaExtSwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_media_ext_sw",
		[]any{
			[]any{alSym("flt"), alSym("i64")},
			[]any{alSym("bpp"), alSym("i64")},
			[]any{alSym("dp"), alSym("i64")},
			[]any{alSym("rp"), alSym("i64")},
			[]any{alSym("pp"), alSym("i64")},
			[]any{alSym("rb"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("i"), alSym("i64"), 0}, []any{alSym("bad"), alSym("i64"), 0}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("flt"), 7},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("rb")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("idx"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, alSym("i")},
								},
							},
							[]any{
								alSym("v"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("pp")},
										[]any{alSym("shl"), alSym("idx"), 2},
									},
								},
							},
							[]any{alSym("o"), alSym("i64"), []any{alSym("*"), alSym("i"), 3}},
						},
						[]any{alSym("set!"), alSym("bad"), []any{alSym("or"), alSym("bad"), alSym("v")}},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("dp")},
							alSym("o"),
							[]any{alSym("trunc"), alSym("i8"), alSym("v")},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("dp")},
							[]any{alSym("+"), alSym("o"), 1},
							[]any{alSym("trunc"), alSym("i8"), []any{alSym("shr"), alSym("v"), 8}},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("dp")},
							[]any{alSym("+"), alSym("o"), 2},
							[]any{alSym("trunc"), alSym("i8"), []any{alSym("shr"), alSym("v"), 16}},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("flt"), 8},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("rb")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("idx"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, alSym("i")},
									},
								},
								[]any{
									alSym("v"),
									alSym("i32"),
									[]any{
										alSym("load"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("pp")},
										[]any{alSym("shl"), alSym("idx"), 2},
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("shl"), alSym("i"), 2},
								alSym("v"),
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("flt"), 12},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("bpp"), 0}, []any{alSym("=="), alSym("bpp"), 3}},
							[]any{
								alSym("progn"),
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("dp")},
									[]any{alSym("i64->ptr"), alSym("rp")},
									[]any{alSym("shl"), alSym("rb"), 2},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("bpp"), 3},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("j"), alSym("i64"), 2047}},
										[]any{
											alSym("while"),
											[]any{alSym(">="), alSym("j"), 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("e0"),
														alSym("i64"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i32"),
																[]any{alSym("i64->ptr"), alSym("dp")},
																[]any{alSym("shl"), alSym("j"), 2},
															},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym(">="), alSym("e0"), 16777216},
														[]any{alSym("<"), alSym("e0"), 33554432},
													},
													[]any{
														alSym("let"),
														[]any{[]any{alSym("l0"), alSym("i64"), []any{alSym("and"), alSym("e0"), 15}}},
														[]any{
															alSym("if"),
															[]any{alSym("<="), alSym("l0"), 10},
															[]any{
																alSym("let"),
																[]any{
																	[]any{
																		alSym("e1"),
																		alSym("i64"),
																		[]any{
																			alSym("zext"),
																			alSym("i64"),
																			[]any{
																				alSym("load"),
																				alSym("i32"),
																				[]any{alSym("i64->ptr"), alSym("dp")},
																				[]any{alSym("shl"), []any{alSym("shr"), alSym("j"), alSym("l0")}, 2},
																			},
																		},
																	},
																},
																[]any{
																	alSym("if"),
																	[]any{
																		alSym("and"),
																		[]any{alSym(">="), alSym("e1"), 16777216},
																		[]any{alSym("<"), alSym("e1"), 33554432},
																	},
																	[]any{
																		alSym("let"),
																		[]any{
																			[]any{
																				alSym("tot"),
																				alSym("i64"),
																				[]any{alSym("+"), alSym("l0"), []any{alSym("and"), alSym("e1"), 15}},
																			},
																		},
																		[]any{
																			alSym("if"),
																			[]any{alSym("<="), alSym("tot"), 11},
																			[]any{
																				alSym("let"),
																				[]any{
																					[]any{
																						alSym("v"),
																						alSym("i64"),
																						[]any{
																							alSym("or"),
																							33554432,
																							[]any{
																								alSym("or"),
																								[]any{alSym("shl"), []any{alSym("and"), alSym("e1"), 65280}, 8},
																								[]any{alSym("or"), []any{alSym("and"), alSym("e0"), 65280}, alSym("tot")},
																							},
																						},
																					},
																				},
																				[]any{
																					alSym("store"),
																					alSym("i32"),
																					[]any{alSym("i64->ptr"), alSym("dp")},
																					[]any{alSym("shl"), alSym("j"), 2},
																					[]any{alSym("trunc"), alSym("i32"), alSym("v")},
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
											[]any{alSym("set!"), alSym("j"), []any{alSym("-"), alSym("j"), 1}},
										},
									},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("rb")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("w"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), alSym("rp")},
													[]any{alSym("shl"), alSym("i"), 2},
												},
											},
										},
										[]any{alSym("b0"), alSym("i64"), []any{alSym("and"), alSym("w"), 255}},
										[]any{alSym("g0"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 8}, 255}},
										[]any{alSym("r0"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 16}, 255}},
										[]any{alSym("a0"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 24}, 255}},
										[]any{
											alSym("b1"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("bpp"), 2},
												[]any{alSym("and"), []any{alSym("+"), alSym("b0"), alSym("g0")}, 255},
												alSym("b0"),
											},
										},
										[]any{
											alSym("r1"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("bpp"), 2},
												[]any{alSym("and"), []any{alSym("+"), alSym("r0"), alSym("g0")}, 255},
												alSym("r0"),
											},
										},
										[]any{
											alSym("px"),
											alSym("i64"),
											[]any{
												alSym("or"),
												alSym("r1"),
												[]any{
													alSym("or"),
													[]any{alSym("shl"), alSym("g0"), 8},
													[]any{alSym("or"), []any{alSym("shl"), alSym("b1"), 16}, []any{alSym("shl"), alSym("a0"), 24}},
												},
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("dp")},
										[]any{alSym("shl"), alSym("i"), 2},
										[]any{alSym("trunc"), alSym("i32"), alSym("px")},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
							},
						},
					},
				},
			},
			[]any{alSym("ret"), []any{alSym("if"), []any{alSym("<"), alSym("bad"), 0}, -1, 0}},
		},
	}
}

// Checked extended media-pack dispatcher (flt 7=pal8 RGB24, 8=pal8 RGBA32, 12=i32-vec->u8-vec copy/swizzle/green).
// Multi-row ft==0 pal8 RGB24 expander (flt=7 bpp=11): expands nrows rows in ONE call (replaces 630 Alien calls!).
// local
func xaAirRtW1r5Pal8RowsRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_pal8_rows",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff"), alSym("i64")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff"), alSym("i64")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("nrows"), alSym("i64")},
			[]any{alSym("rb"), alSym("i64")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_err_type_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("rlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
					},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					[]any{alSym("rstep"), alSym("i64"), []any{alSym("+"), alSym("rb"), 1}},
					[]any{alSym("dstep"), alSym("i64"), []any{alSym("*"), alSym("rb"), 3}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("rb"), 1},
						[]any{alSym("u>"), alSym("rb"), 65536},
						[]any{alSym("<"), alSym("nrows"), 0},
						[]any{alSym("u>"), alSym("nrows"), 65536},
						[]any{alSym("<"), alSym("plen"), 1024},
						[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
						[]any{
							alSym("u>"),
							[]any{alSym("*"), alSym("nrows"), alSym("dstep")},
							[]any{alSym("-"), alSym("dlen"), alSym("doff")},
						},
						[]any{alSym("u>"), alSym("roff"), alSym("rlen")},
						[]any{
							alSym("u>"),
							[]any{alSym("*"), alSym("nrows"), alSym("rstep")},
							[]any{alSym("-"), alSym("rlen"), alSym("roff")},
						},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("nrows"), 0}, []any{alSym("ret"), alSym("dst")}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("*"), alSym("nrows"), alSym("rb")}, 4}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("in_p"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("affine"), 0},
									[]any{alSym("!="), alSym("sb"), 2},
									[]any{alSym("!="), alSym("dw"), alSym("rw")},
									[]any{alSym("!="), alSym("dw"), alSym("pw")},
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
										1,
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("in_p"), 0},
								alSym("dst"),
								[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
							},
						},
						[]any{
							alSym("dp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
						},
						[]any{
							alSym("rp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 11}, alSym("roff")},
						},
						[]any{alSym("pp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11}},
						[]any{alSym("use_hw"), alSym("i64"), 0},
						[]any{alSym("r"), alSym("i64"), 0},
						[]any{alSym("ok"), alSym("i64"), 1},
					},
					[]any{
						alSym("impl"),
						[]any{alSym("wasm32"), []any{alSym("progn")}},
						[]any{alSym("windows"), []any{alSym("progn")}},
						[]any{
							alSym("aarch64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
								[]any{alSym("set!"), alSym("use_hw"), 1},
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 12}, 0},
								[]any{alSym("set!"), alSym("use_hw"), 1},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("use_hw"), 1},
							[]any{alSym("<="), alSym("nrows"), 65535},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("hd"), alSym("i64"), 0}},
							[]any{
								alSym("impl"),
								[]any{alSym("wasm32"), []any{alSym("progn")}},
								[]any{alSym("windows"), []any{alSym("progn")}},
								[]any{
									alSym("aarch64"),
									[]any{
										alSym("set!"),
										alSym("hd"),
										[]any{
											alSym("call"),
											"rt_r5_media_ext_hw",
											[]any{alSym("or"), 55, []any{alSym("shl"), alSym("nrows"), 12}},
											alSym("dp"),
											alSym("rp"),
											alSym("pp"),
											alSym("rb"),
										},
									},
								},
								[]any{
									alSym("portable"),
									[]any{
										alSym("set!"),
										alSym("hd"),
										[]any{
											alSym("call"),
											"rt_r5_png_unfilter_hw",
											[]any{alSym("or"), 55, []any{alSym("shl"), alSym("nrows"), 12}},
											alSym("dp"),
											alSym("rp"),
											alSym("pp"),
											alSym("rb"),
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("hd"), alSym("rb")},
								[]any{alSym("ret"), alSym("out")},
								[]any{
									alSym("ret"),
									[]any{
										alSym("call"),
										"rt_b_u8_vec_make",
										[]any{alSym("i64->val"), 0},
										[]any{alSym("i64->val"), 0},
									},
								},
							},
						},
					},
					[]any{
						alSym("while"),
						[]any{
							alSym("and"),
							[]any{alSym("<"), alSym("r"), alSym("nrows")},
							[]any{alSym("=="), alSym("ok"), 1},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, 0},
								},
								0,
							},
							[]any{alSym("set!"), alSym("ok"), 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("<"),
									[]any{
										alSym("call"),
										"rt_w1r5_media_ext_sw",
										7,
										3,
										alSym("dp"),
										[]any{alSym("+"), alSym("rp"), 1},
										alSym("pp"),
										alSym("rb"),
									},
									0,
								},
								[]any{alSym("set!"), alSym("ok"), 0},
							},
						},
						[]any{alSym("set!"), alSym("dp"), []any{alSym("+"), alSym("dp"), alSym("dstep")}},
						[]any{alSym("set!"), alSym("rp"), []any{alSym("+"), alSym("rp"), alSym("rstep")}},
						[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ok"), 0},
						[]any{
							alSym("ret"),
							[]any{
								alSym("call"),
								"rt_b_u8_vec_make",
								[]any{alSym("i64->val"), 0},
								[]any{alSym("i64->val"), 0},
							},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// Direct checked entrypoint for flt=7 bpp=11 multi-row pal8 expansion (tree-shakes independent of media_row).
// local
func xaAirRtW1r5Pal8RowsExtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_pal8_rows_ext",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("pw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("flt_v")},
							[]any{alSym("val->i64"), alSym("bpp_v")},
						},
						7,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("doff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("roff_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("poff_v")},
									[]any{alSym("val->i64"), alSym("rb_v")},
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
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("sar"), []any{alSym("val->i64"), alSym("flt_v")}, 3}, 7},
					[]any{alSym("!="), []any{alSym("sar"), []any{alSym("val->i64"), alSym("bpp_v")}, 3}, 11},
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("tailcall"),
				"rt_w1r5_pal8_rows",
				alSym("dst"),
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
				alSym("raw"),
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("roff_v")}, 3},
				alSym("prev"),
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("poff_v")}, 3},
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rb_v")}, 3},
				alSym("affine"),
			},
		},
	}
}

// Direct checked alpha-splice entrypoint for flt=12 bpp=4 (tree-shakes free of rt_r5_media_ext_hw on WebP-only builds).
// local
func xaAirRtW1r5AlphaSpliceExtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_alpha_splice_ext",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("pw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("flt_v")},
							[]any{alSym("val->i64"), alSym("bpp_v")},
						},
						7,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("doff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("roff_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("poff_v")},
									[]any{alSym("val->i64"), alSym("rb_v")},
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
				alSym("let*"),
				[]any{
					[]any{
						alSym("flt"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("flt_v")}, 3},
					},
					[]any{
						alSym("bpp"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bpp_v")}, 3},
					},
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("roff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("roff_v")}, 3},
					},
					[]any{
						alSym("rb"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rb_v")}, 3},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("flt"), 12},
						[]any{alSym("!="), alSym("bpp"), 4},
						[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
						[]any{alSym("<"), alSym("rb"), 0},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
								248,
							},
							248,
						},
					},
					[]any{alSym("tailcall"), "rt_err_type_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("roff"), alSym("rlen")},
							[]any{alSym("u>"), alSym("rb"), []any{alSym("-"), alSym("rlen"), alSym("roff")}},
							[]any{
								alSym("u>"),
								alSym("rb"),
								[]any{alSym("shr"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, 2},
							},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("rb"), 0}, []any{alSym("ret"), alSym("dst")}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sb"), 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("rb"), 4}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("dbytes"), alSym("i64"), []any{alSym("shl"), alSym("rb"), 2}},
							[]any{
								alSym("r_ov"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("dw"), alSym("rw")},
										[]any{
											alSym("or"),
											[]any{
												alSym("and"),
												[]any{alSym("u<"), alSym("roff"), alSym("doff")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("roff")}, alSym("rb")},
											},
											[]any{
												alSym("and"),
												[]any{alSym("u<="), alSym("doff"), alSym("roff")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("roff"), alSym("doff")}, alSym("dbytes")},
											},
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("in_p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("affine"), 0},
										[]any{alSym("!="), alSym("sb"), 2},
										[]any{alSym("=="), alSym("r_ov"), 0},
										[]any{
											alSym("=="),
											[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
											1,
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("in_p"), 0},
									alSym("dst"),
									[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
								},
							},
							[]any{
								alSym("dp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
							},
							[]any{
								alSym("rp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 11}, alSym("roff")},
							},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("rb")},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), []any{alSym("shl"), alSym("i"), 2}, 3},
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, alSym("i")},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// Contract for flt 7: LUT entries are 32-bit LE RGB24 with bit 31 = 1 (negative s32) as OOB sentinel; on any OOB
// entry both HW and SW return an empty 0-byte u8-vec sentinel (pure callers check len==0 without requiring !try).
// Single-row media-pack core (flt 7/8/12, excluding flt=7 bpp=11 pal8_rows so JPEG/WebP drop pal8_rows).
// local
func xaAirRtW1r5MediaRowExtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_media_row_ext",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("flt_v")}, 96},
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("bpp_v")}, 32},
			},
			[]any{
				alSym("tailcall"),
				"rt_w1r5_alpha_splice_ext",
				alSym("flt_v"),
				alSym("bpp_v"),
				alSym("dst"),
				alSym("doff_v"),
				alSym("raw"),
				alSym("roff_v"),
				alSym("prev"),
				alSym("poff_v"),
				alSym("rb_v"),
				alSym("affine"),
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("pw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("flt_v")},
							[]any{alSym("val->i64"), alSym("bpp_v")},
						},
						7,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("doff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("roff_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("poff_v")},
									[]any{alSym("val->i64"), alSym("rb_v")},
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
				alSym("let*"),
				[]any{
					[]any{
						alSym("flt"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("flt_v")}, 3},
					},
					[]any{
						alSym("bpp"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bpp_v")}, 3},
					},
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("roff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("roff_v")}, 3},
					},
					[]any{
						alSym("poff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("poff_v")}, 3},
					},
					[]any{
						alSym("rb"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rb_v")}, 3},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
					},
					[]any{alSym("rtg"), alSym("i64"), []any{alSym("and"), alSym("rw"), 7}},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("flt"), 7},
							[]any{alSym("!="), alSym("flt"), 8},
							[]any{alSym("!="), alSym("flt"), 12},
						},
						[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
						[]any{alSym("<"), alSym("rb"), 0},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("rlen"), alSym("i64"), 0},
						[]any{alSym("rbase"), alSym("i64"), 11},
						[]any{alSym("rsh"), alSym("i64"), 0},
						[]any{alSym("dbpp"), alSym("i64"), 4},
						[]any{alSym("use_p"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("flt"), 12},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("rtg"), 5},
									[]any{
										alSym("and"),
										[]any{
											alSym("!="),
											[]any{
												alSym("and"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
												248,
											},
											184,
										},
										[]any{
											alSym("!="),
											[]any{
												alSym("and"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
												248,
											},
											248,
										},
									},
								},
								[]any{alSym("tailcall"), "rt_err_type_val"},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("u>"), alSym("bpp"), 3},
									[]any{alSym("and"), []any{alSym("=="), alSym("bpp"), 3}, []any{alSym("<"), alSym("rb"), 2048}},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
										248,
									},
									248,
								},
								[]any{
									alSym("set!"),
									alSym("rlen"),
									[]any{
										alSym("shr"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
										2,
									},
								},
								[]any{
									alSym("set!"),
									alSym("rlen"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
								},
							},
							[]any{alSym("set!"), alSym("rsh"), 2},
							[]any{alSym("set!"), alSym("dbpp"), 4},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("rtg"), 2},
									[]any{
										alSym("or"),
										[]any{alSym("!="), alSym("rtg"), 5},
										[]any{
											alSym("!="),
											[]any{
												alSym("and"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
												248,
											},
											248,
										},
									},
								},
								[]any{alSym("tailcall"), "rt_err_type_val"},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("and"), []any{alSym("=="), alSym("flt"), 7}, []any{alSym("!="), alSym("bpp"), 3}},
									[]any{alSym("and"), []any{alSym("=="), alSym("flt"), 8}, []any{alSym("!="), alSym("bpp"), 4}},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("set!"),
								alSym("rlen"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("rtg"), 2},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 6},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
								},
							},
							[]any{
								alSym("set!"),
								alSym("rbase"),
								[]any{alSym("if"), []any{alSym("=="), alSym("rtg"), 2}, 14, 11},
							},
							[]any{alSym("set!"), alSym("dbpp"), alSym("bpp")},
							[]any{alSym("set!"), alSym("use_p"), 1},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("roff"), alSym("rlen")},
							[]any{alSym("u>"), alSym("rb"), []any{alSym("-"), alSym("rlen"), alSym("roff")}},
							[]any{
								alSym("u>"),
								alSym("rb"),
								[]any{alSym("udiv"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, alSym("dbpp")},
							},
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("use_p"), 0},
								[]any{
									alSym("or"),
									[]any{alSym("u>"), alSym("poff"), alSym("plen")},
									[]any{alSym("<"), []any{alSym("-"), alSym("plen"), alSym("poff")}, 1024},
								},
							},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("rb"), 0}, []any{alSym("ret"), alSym("dst")}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sb"), 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("rb"), 4}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("dbytes"), alSym("i64"), []any{alSym("*"), alSym("rb"), alSym("dbpp")}},
							[]any{alSym("rboff"), alSym("i64"), []any{alSym("shl"), alSym("roff"), alSym("rsh")}},
							[]any{alSym("rbytes"), alSym("i64"), []any{alSym("shl"), alSym("rb"), alSym("rsh")}},
							[]any{
								alSym("p_ov"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("use_p"), 0},
										[]any{alSym("=="), alSym("dw"), alSym("pw")},
										[]any{
											alSym("or"),
											[]any{
												alSym("and"),
												[]any{alSym("u<"), alSym("poff"), alSym("doff")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("poff")}, 1024},
											},
											[]any{
												alSym("and"),
												[]any{alSym("u<="), alSym("doff"), alSym("poff")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("poff"), alSym("doff")}, alSym("dbytes")},
											},
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("r_ov"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("rtg"), 5},
										[]any{alSym("=="), alSym("dw"), alSym("rw")},
										[]any{
											alSym("or"),
											[]any{
												alSym("and"),
												[]any{alSym("u<"), alSym("rboff"), alSym("doff")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("rboff")}, alSym("rbytes")},
											},
											[]any{
												alSym("and"),
												[]any{alSym("u<="), alSym("doff"), alSym("rboff")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("rboff"), alSym("doff")}, alSym("dbytes")},
											},
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("in_p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("affine"), 0},
										[]any{alSym("!="), alSym("sb"), 2},
										[]any{alSym("=="), alSym("p_ov"), 0},
										[]any{alSym("=="), alSym("r_ov"), 0},
										[]any{
											alSym("=="),
											[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
											1,
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("in_p"), 0},
									alSym("dst"),
									[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
								},
							},
							[]any{
								alSym("dp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
							},
							[]any{
								alSym("rp"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, alSym("rbase")},
									[]any{alSym("shl"), alSym("roff"), alSym("rsh")},
								},
							},
							[]any{
								alSym("pp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11}, alSym("poff")},
							},
							[]any{alSym("done"), alSym("i64"), 0},
						},
						[]any{
							alSym("impl"),
							[]any{alSym("wasm32"), []any{alSym("progn")}},
							[]any{alSym("windows"), []any{alSym("progn")}},
							[]any{
								alSym("aarch64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("fbm"),
												alSym("i64"),
												[]any{alSym("or"), alSym("flt"), []any{alSym("shl"), alSym("bpp"), 4}},
											},
											[]any{
												alSym("hd"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_r5_media_ext_hw",
													alSym("fbm"),
													alSym("dp"),
													alSym("rp"),
													alSym("pp"),
													alSym("rb"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("hd"), 0},
											[]any{
												alSym("tailcall"),
												"rt_b_u8_vec_make",
												[]any{alSym("i64->val"), 0},
												[]any{alSym("i64->val"), 0},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("hd"), 0},
											[]any{alSym("set!"), alSym("done"), alSym("hd")},
										},
									},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("let"),
									[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 12}, 0},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("hm"),
													alSym("i64"),
													[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0}, 2, 1},
												},
												[]any{
													alSym("fbm"),
													alSym("i64"),
													[]any{
														alSym("or"),
														alSym("flt"),
														[]any{alSym("or"), []any{alSym("shl"), alSym("bpp"), 4}, []any{alSym("shl"), alSym("hm"), 8}},
													},
												},
												[]any{
													alSym("hd"),
													alSym("i64"),
													[]any{
														alSym("call"),
														"rt_r5_png_unfilter_hw",
														alSym("fbm"),
														alSym("dp"),
														alSym("rp"),
														alSym("pp"),
														alSym("rb"),
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("<"), alSym("hd"), 0},
												[]any{
													alSym("tailcall"),
													"rt_b_u8_vec_make",
													[]any{alSym("i64->val"), 0},
													[]any{alSym("i64->val"), 0},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("hd"), 0},
												[]any{alSym("set!"), alSym("done"), alSym("hd")},
											},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("done"), 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("<"),
									[]any{
										alSym("call"),
										"rt_w1r5_media_ext_sw",
										alSym("flt"),
										alSym("bpp"),
										alSym("dp"),
										alSym("rp"),
										alSym("pp"),
										alSym("rb"),
									},
									0,
								},
								[]any{
									alSym("tailcall"),
									"rt_b_u8_vec_make",
									[]any{alSym("i64->val"), 0},
									[]any{alSym("i64->val"), 0},
								},
							},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// General media-ext dispatcher (routes flt=7 bpp=11 to pal8_rows_ext, else media_row_ext).
// local
func xaAirRtW1r5MediaExtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_media_ext",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("flt_v")}, 56},
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("bpp_v")}, 88},
			},
			[]any{
				alSym("tailcall"),
				"rt_w1r5_pal8_rows_ext",
				alSym("flt_v"),
				alSym("bpp_v"),
				alSym("dst"),
				alSym("doff_v"),
				alSym("raw"),
				alSym("roff_v"),
				alSym("prev"),
				alSym("poff_v"),
				alSym("rb_v"),
				alSym("affine"),
			},
		},
		[]any{
			alSym("tailcall"),
			"rt_w1r5_media_row_ext",
			alSym("flt_v"),
			alSym("bpp_v"),
			alSym("dst"),
			alSym("doff_v"),
			alSym("raw"),
			alSym("roff_v"),
			alSym("prev"),
			alSym("poff_v"),
			alSym("rb_v"),
			alSym("affine"),
		},
	}
}

// Portable exact scalar YCbCr<->RGB/RGBA fallback for flt 9 (4:4:4 IJG/VP8), flt 10 (4:2:0 fancy h2v2 IJG),
// and flt 11 (RGB24 pair -> Y0, Y1, h2v2 Cb, h2v2 Cr). Runs on [x0..x1) so AVX2 handles interior and SW handles edges.
// local
func xaAirRtW1r5ColorSwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_color_sw",
		[]any{
			[]any{alSym("flt"), alSym("i64")},
			[]any{alSym("bpp"), alSym("i64")},
			[]any{alSym("dp"), alSym("i64")},
			[]any{alSym("rp"), alSym("i64")},
			[]any{alSym("pp"), alSym("i64")},
			[]any{alSym("rb"), alSym("i64")},
			[]any{alSym("x0"), alSym("i64")},
			[]any{alSym("x1"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("x"), alSym("i64"), alSym("x0")}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("flt"), 9},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("x"), alSym("x1")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("y"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, alSym("x")},
								},
							},
							[]any{
								alSym("u"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pp")}, alSym("x")},
								},
							},
							[]any{
								alSym("v"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("pp")},
										[]any{alSym("+"), alSym("rb"), alSym("x")},
									},
								},
							},
							[]any{alSym("r"), alSym("i64"), 0},
							[]any{alSym("g"), alSym("i64"), 0},
							[]any{alSym("b"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("bpp"), 5},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("ym"), alSym("i64"), []any{alSym("shr"), []any{alSym("*"), 19077, alSym("y")}, 8}}},
								[]any{
									alSym("set!"),
									alSym("r"),
									[]any{
										alSym("call"),
										"rt_w1r5_clamp255",
										[]any{
											alSym("sar"),
											[]any{
												alSym("-"),
												[]any{alSym("+"), alSym("ym"), []any{alSym("shr"), []any{alSym("*"), 26149, alSym("v")}, 8}},
												14234,
											},
											6,
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("g"),
									[]any{
										alSym("call"),
										"rt_w1r5_clamp255",
										[]any{
											alSym("sar"),
											[]any{
												alSym("+"),
												[]any{
													alSym("-"),
													[]any{alSym("-"), alSym("ym"), []any{alSym("shr"), []any{alSym("*"), 6419, alSym("u")}, 8}},
													[]any{alSym("shr"), []any{alSym("*"), 13320, alSym("v")}, 8},
												},
												8708,
											},
											6,
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("b"),
									[]any{
										alSym("call"),
										"rt_w1r5_clamp255",
										[]any{
											alSym("sar"),
											[]any{
												alSym("-"),
												[]any{alSym("+"), alSym("ym"), []any{alSym("shr"), []any{alSym("*"), 33050, alSym("u")}, 8}},
												17685,
											},
											6,
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("du"), alSym("i64"), []any{alSym("-"), alSym("u"), 128}},
									[]any{alSym("dv"), alSym("i64"), []any{alSym("-"), alSym("v"), 128}},
								},
								[]any{
									alSym("set!"),
									alSym("r"),
									[]any{
										alSym("call"),
										"rt_w1r5_clamp255",
										[]any{
											alSym("+"),
											alSym("y"),
											[]any{alSym("sar"), []any{alSym("+"), []any{alSym("*"), 91881, alSym("dv")}, 32768}, 16},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("g"),
									[]any{
										alSym("call"),
										"rt_w1r5_clamp255",
										[]any{
											alSym("+"),
											alSym("y"),
											[]any{
												alSym("sar"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{alSym("*"), -22554, alSym("du")},
														[]any{alSym("*"), -46802, alSym("dv")},
													},
													32768,
												},
												16,
											},
										},
									},
								},
								[]any{
									alSym("set!"),
									alSym("b"),
									[]any{
										alSym("call"),
										"rt_w1r5_clamp255",
										[]any{
											alSym("+"),
											alSym("y"),
											[]any{alSym("sar"), []any{alSym("+"), []any{alSym("*"), 116130, alSym("du")}, 32768}, 16},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("bpp"), 3},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("o"), alSym("i64"), []any{alSym("*"), alSym("x"), 3}}},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("dp")},
									alSym("o"),
									[]any{alSym("trunc"), alSym("i8"), alSym("r")},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("dp")},
									[]any{alSym("+"), alSym("o"), 1},
									[]any{alSym("trunc"), alSym("i8"), alSym("g")},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), alSym("dp")},
									[]any{alSym("+"), alSym("o"), 2},
									[]any{alSym("trunc"), alSym("i8"), alSym("b")},
								},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("shl"), alSym("x"), 2},
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("or"),
										alSym("r"),
										[]any{
											alSym("or"),
											[]any{alSym("shl"), alSym("g"), 8},
											[]any{alSym("or"), []any{alSym("shl"), alSym("b"), 16}, -16777216},
										},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("x"), []any{alSym("+"), alSym("x"), 1}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("flt"), 10},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("cw"), alSym("i64"), []any{alSym("shr"), []any{alSym("+"), alSym("rb"), 1}, 1}}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("x"), alSym("x1")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("y"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, alSym("x")},
										},
									},
									[]any{alSym("cx"), alSym("i64"), []any{alSym("shr"), alSym("x"), 1}},
									[]any{alSym("odd"), alSym("i64"), []any{alSym("and"), alSym("x"), 1}},
									[]any{
										alSym("nx"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("odd"), 0},
											[]any{alSym("if"), []any{alSym(">"), alSym("cx"), 0}, []any{alSym("-"), alSym("cx"), 1}, 0},
											[]any{
												alSym("if"),
												[]any{alSym("<"), []any{alSym("+"), alSym("cx"), 1}, alSym("cw")},
												[]any{alSym("+"), alSym("cx"), 1},
												alSym("cx"),
											},
										},
									},
									[]any{
										alSym("cb0"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pp")}, alSym("cx")},
										},
									},
									[]any{
										alSym("cb1"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i8"),
												[]any{alSym("i64->ptr"), alSym("pp")},
												[]any{alSym("+"), alSym("cw"), alSym("cx")},
											},
										},
									},
									[]any{
										alSym("cbn0"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pp")}, alSym("nx")},
										},
									},
									[]any{
										alSym("cbn1"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i8"),
												[]any{alSym("i64->ptr"), alSym("pp")},
												[]any{alSym("+"), alSym("cw"), alSym("nx")},
											},
										},
									},
									[]any{
										alSym("bias"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("bpp"), 5},
											8,
											[]any{alSym("if"), []any{alSym("=="), alSym("odd"), 0}, 8, 7},
										},
									},
									[]any{
										alSym("u"),
										alSym("i64"),
										[]any{
											alSym("shr"),
											[]any{
												alSym("+"),
												[]any{
													alSym("+"),
													[]any{alSym("*"), 3, []any{alSym("+"), []any{alSym("*"), 3, alSym("cb0")}, alSym("cb1")}},
													[]any{alSym("+"), []any{alSym("*"), 3, alSym("cbn0")}, alSym("cbn1")},
												},
												alSym("bias"),
											},
											4,
										},
									},
									[]any{
										alSym("cr0"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i8"),
												[]any{alSym("i64->ptr"), alSym("pp")},
												[]any{alSym("+"), []any{alSym("shl"), alSym("cw"), 1}, alSym("cx")},
											},
										},
									},
									[]any{
										alSym("cr1"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i8"),
												[]any{alSym("i64->ptr"), alSym("pp")},
												[]any{alSym("+"), []any{alSym("*"), 3, alSym("cw")}, alSym("cx")},
											},
										},
									},
									[]any{
										alSym("crn0"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i8"),
												[]any{alSym("i64->ptr"), alSym("pp")},
												[]any{alSym("+"), []any{alSym("shl"), alSym("cw"), 1}, alSym("nx")},
											},
										},
									},
									[]any{
										alSym("crn1"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i8"),
												[]any{alSym("i64->ptr"), alSym("pp")},
												[]any{alSym("+"), []any{alSym("*"), 3, alSym("cw")}, alSym("nx")},
											},
										},
									},
									[]any{
										alSym("v"),
										alSym("i64"),
										[]any{
											alSym("shr"),
											[]any{
												alSym("+"),
												[]any{
													alSym("+"),
													[]any{alSym("*"), 3, []any{alSym("+"), []any{alSym("*"), 3, alSym("cr0")}, alSym("cr1")}},
													[]any{alSym("+"), []any{alSym("*"), 3, alSym("crn0")}, alSym("crn1")},
												},
												alSym("bias"),
											},
											4,
										},
									},
									[]any{alSym("du"), alSym("i64"), []any{alSym("-"), alSym("u"), 128}},
									[]any{alSym("dv"), alSym("i64"), []any{alSym("-"), alSym("v"), 128}},
									[]any{alSym("r"), alSym("i64"), 0},
									[]any{alSym("g"), alSym("i64"), 0},
									[]any{alSym("b"), alSym("i64"), 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("bpp"), 5},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("y0"), alSym("i64"), []any{alSym("shr"), []any{alSym("*"), alSym("y"), 19077}, 8}}},
										[]any{
											alSym("set!"),
											alSym("r"),
											[]any{
												alSym("call"),
												"rt_w1r5_clamp255",
												[]any{
													alSym("sar"),
													[]any{
														alSym("+"),
														[]any{alSym("+"), alSym("y0"), []any{alSym("shr"), []any{alSym("*"), alSym("v"), 26149}, 8}},
														-14234,
													},
													6,
												},
											},
										},
										[]any{
											alSym("set!"),
											alSym("g"),
											[]any{
												alSym("call"),
												"rt_w1r5_clamp255",
												[]any{
													alSym("sar"),
													[]any{
														alSym("+"),
														[]any{
															alSym("-"),
															[]any{alSym("-"), alSym("y0"), []any{alSym("shr"), []any{alSym("*"), alSym("u"), 6419}, 8}},
															[]any{alSym("shr"), []any{alSym("*"), alSym("v"), 13320}, 8},
														},
														8708,
													},
													6,
												},
											},
										},
										[]any{
											alSym("set!"),
											alSym("b"),
											[]any{
												alSym("call"),
												"rt_w1r5_clamp255",
												[]any{
													alSym("sar"),
													[]any{
														alSym("+"),
														[]any{alSym("+"), alSym("y0"), []any{alSym("shr"), []any{alSym("*"), alSym("u"), 33050}, 8}},
														-17685,
													},
													6,
												},
											},
										},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("set!"),
											alSym("r"),
											[]any{
												alSym("call"),
												"rt_w1r5_clamp255",
												[]any{
													alSym("+"),
													alSym("y"),
													[]any{alSym("sar"), []any{alSym("+"), []any{alSym("*"), 91881, alSym("dv")}, 32768}, 16},
												},
											},
										},
										[]any{
											alSym("set!"),
											alSym("g"),
											[]any{
												alSym("call"),
												"rt_w1r5_clamp255",
												[]any{
													alSym("+"),
													alSym("y"),
													[]any{
														alSym("sar"),
														[]any{
															alSym("+"),
															[]any{
																alSym("+"),
																[]any{alSym("*"), -22554, alSym("du")},
																[]any{alSym("*"), -46802, alSym("dv")},
															},
															32768,
														},
														16,
													},
												},
											},
										},
										[]any{
											alSym("set!"),
											alSym("b"),
											[]any{
												alSym("call"),
												"rt_w1r5_clamp255",
												[]any{
													alSym("+"),
													alSym("y"),
													[]any{alSym("sar"), []any{alSym("+"), []any{alSym("*"), 116130, alSym("du")}, 32768}, 16},
												},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("bpp"), 3},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("o"), alSym("i64"), []any{alSym("*"), alSym("x"), 3}}},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											alSym("o"),
											[]any{alSym("trunc"), alSym("i8"), alSym("r")},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											[]any{alSym("+"), alSym("o"), 1},
											[]any{alSym("trunc"), alSym("i8"), alSym("g")},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											[]any{alSym("+"), alSym("o"), 2},
											[]any{alSym("trunc"), alSym("i8"), alSym("b")},
										},
									},
									[]any{
										alSym("store"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("dp")},
										[]any{alSym("shl"), alSym("x"), 2},
										[]any{
											alSym("trunc"),
											alSym("i32"),
											[]any{
												alSym("or"),
												alSym("r"),
												[]any{
													alSym("or"),
													[]any{alSym("shl"), alSym("g"), 8},
													[]any{alSym("or"), []any{alSym("shl"), alSym("b"), 16}, -16777216},
												},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("x"), []any{alSym("+"), alSym("x"), 1}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("flt"), 11},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("w2"), alSym("i64"), []any{alSym("shr"), alSym("rb"), 1}},
								[]any{alSym("cx"), alSym("i64"), []any{alSym("shr"), alSym("x0"), 1}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("cx"), alSym("w2")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("px"), alSym("i64"), []any{alSym("shl"), alSym("cx"), 1}},
										[]any{alSym("p0"), alSym("i64"), []any{alSym("*"), alSym("px"), 3}},
										[]any{
											alSym("r00"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, alSym("p0")},
											},
										},
										[]any{
											alSym("g00"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("rp")},
													[]any{alSym("+"), alSym("p0"), 1},
												},
											},
										},
										[]any{
											alSym("b00"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("rp")},
													[]any{alSym("+"), alSym("p0"), 2},
												},
											},
										},
										[]any{
											alSym("r01"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("rp")},
													[]any{alSym("+"), alSym("p0"), 3},
												},
											},
										},
										[]any{
											alSym("g01"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("rp")},
													[]any{alSym("+"), alSym("p0"), 4},
												},
											},
										},
										[]any{
											alSym("b01"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("rp")},
													[]any{alSym("+"), alSym("p0"), 5},
												},
											},
										},
										[]any{
											alSym("r10"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pp")}, alSym("p0")},
											},
										},
										[]any{
											alSym("g10"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("pp")},
													[]any{alSym("+"), alSym("p0"), 1},
												},
											},
										},
										[]any{
											alSym("b10"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("pp")},
													[]any{alSym("+"), alSym("p0"), 2},
												},
											},
										},
										[]any{
											alSym("r11"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("pp")},
													[]any{alSym("+"), alSym("p0"), 3},
												},
											},
										},
										[]any{
											alSym("g11"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("pp")},
													[]any{alSym("+"), alSym("p0"), 4},
												},
											},
										},
										[]any{
											alSym("b11"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("pp")},
													[]any{alSym("+"), alSym("p0"), 5},
												},
											},
										},
										[]any{
											alSym("cb00"),
											alSym("i64"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{alSym("*"), -11059, alSym("r00")},
															[]any{alSym("*"), -21709, alSym("g00")},
														},
														[]any{alSym("shl"), alSym("b00"), 15},
													},
													8421375,
												},
												16,
											},
										},
										[]any{
											alSym("cb01"),
											alSym("i64"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{alSym("*"), -11059, alSym("r01")},
															[]any{alSym("*"), -21709, alSym("g01")},
														},
														[]any{alSym("shl"), alSym("b01"), 15},
													},
													8421375,
												},
												16,
											},
										},
										[]any{
											alSym("cb10"),
											alSym("i64"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{alSym("*"), -11059, alSym("r10")},
															[]any{alSym("*"), -21709, alSym("g10")},
														},
														[]any{alSym("shl"), alSym("b10"), 15},
													},
													8421375,
												},
												16,
											},
										},
										[]any{
											alSym("cb11"),
											alSym("i64"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{alSym("*"), -11059, alSym("r11")},
															[]any{alSym("*"), -21709, alSym("g11")},
														},
														[]any{alSym("shl"), alSym("b11"), 15},
													},
													8421375,
												},
												16,
											},
										},
										[]any{
											alSym("cr00"),
											alSym("i64"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{alSym("shl"), alSym("r00"), 15},
															[]any{alSym("*"), -27439, alSym("g00")},
														},
														[]any{alSym("*"), -5329, alSym("b00")},
													},
													8421375,
												},
												16,
											},
										},
										[]any{
											alSym("cr01"),
											alSym("i64"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{alSym("shl"), alSym("r01"), 15},
															[]any{alSym("*"), -27439, alSym("g01")},
														},
														[]any{alSym("*"), -5329, alSym("b01")},
													},
													8421375,
												},
												16,
											},
										},
										[]any{
											alSym("cr10"),
											alSym("i64"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{alSym("shl"), alSym("r10"), 15},
															[]any{alSym("*"), -27439, alSym("g10")},
														},
														[]any{alSym("*"), -5329, alSym("b10")},
													},
													8421375,
												},
												16,
											},
										},
										[]any{
											alSym("cr11"),
											alSym("i64"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{alSym("shl"), alSym("r11"), 15},
															[]any{alSym("*"), -27439, alSym("g11")},
														},
														[]any{alSym("*"), -5329, alSym("b11")},
													},
													8421375,
												},
												16,
											},
										},
										[]any{alSym("bias"), alSym("i64"), []any{alSym("+"), 1, []any{alSym("and"), alSym("cx"), 1}}},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("dp")},
										alSym("px"),
										[]any{
											alSym("trunc"),
											alSym("i8"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{alSym("*"), 19595, alSym("r00")},
															[]any{alSym("*"), 38470, alSym("g00")},
														},
														[]any{alSym("*"), 7471, alSym("b00")},
													},
													32768,
												},
												16,
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("dp")},
										[]any{alSym("+"), alSym("px"), 1},
										[]any{
											alSym("trunc"),
											alSym("i8"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{alSym("*"), 19595, alSym("r01")},
															[]any{alSym("*"), 38470, alSym("g01")},
														},
														[]any{alSym("*"), 7471, alSym("b01")},
													},
													32768,
												},
												16,
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("dp")},
										[]any{alSym("+"), alSym("rb"), alSym("px")},
										[]any{
											alSym("trunc"),
											alSym("i8"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{alSym("*"), 19595, alSym("r10")},
															[]any{alSym("*"), 38470, alSym("g10")},
														},
														[]any{alSym("*"), 7471, alSym("b10")},
													},
													32768,
												},
												16,
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("dp")},
										[]any{alSym("+"), []any{alSym("+"), alSym("rb"), alSym("px")}, 1},
										[]any{
											alSym("trunc"),
											alSym("i8"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{alSym("*"), 19595, alSym("r11")},
															[]any{alSym("*"), 38470, alSym("g11")},
														},
														[]any{alSym("*"), 7471, alSym("b11")},
													},
													32768,
												},
												16,
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("dp")},
										[]any{alSym("+"), []any{alSym("shl"), alSym("rb"), 1}, alSym("cx")},
										[]any{
											alSym("trunc"),
											alSym("i8"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{alSym("+"), alSym("cb00"), alSym("cb01")},
														[]any{alSym("+"), alSym("cb10"), alSym("cb11")},
													},
													alSym("bias"),
												},
												2,
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("dp")},
										[]any{
											alSym("+"),
											[]any{alSym("+"), []any{alSym("shl"), alSym("rb"), 1}, alSym("w2")},
											alSym("cx"),
										},
										[]any{
											alSym("trunc"),
											alSym("i8"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{alSym("+"), alSym("cr00"), alSym("cr01")},
														[]any{alSym("+"), alSym("cr10"), alSym("cr11")},
													},
													alSym("bias"),
												},
												2,
											},
										},
									},
									[]any{alSym("set!"), alSym("cx"), []any{alSym("+"), alSym("cx"), 1}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("rb"), 1}, 1},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("lx"), alSym("i64"), []any{alSym("-"), alSym("rb"), 1}},
										[]any{alSym("p0"), alSym("i64"), []any{alSym("*"), alSym("lx"), 3}},
										[]any{
											alSym("r0"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, alSym("p0")},
											},
										},
										[]any{
											alSym("g0"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("rp")},
													[]any{alSym("+"), alSym("p0"), 1},
												},
											},
										},
										[]any{
											alSym("b0"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("rp")},
													[]any{alSym("+"), alSym("p0"), 2},
												},
											},
										},
										[]any{
											alSym("r1"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("pp")}, alSym("p0")},
											},
										},
										[]any{
											alSym("g1"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("pp")},
													[]any{alSym("+"), alSym("p0"), 1},
												},
											},
										},
										[]any{
											alSym("b1"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("pp")},
													[]any{alSym("+"), alSym("p0"), 2},
												},
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("dp")},
										alSym("lx"),
										[]any{
											alSym("trunc"),
											alSym("i8"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{alSym("+"), []any{alSym("*"), 19595, alSym("r0")}, []any{alSym("*"), 38470, alSym("g0")}},
														[]any{alSym("*"), 7471, alSym("b0")},
													},
													32768,
												},
												16,
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), alSym("dp")},
										[]any{alSym("+"), alSym("rb"), alSym("lx")},
										[]any{
											alSym("trunc"),
											alSym("i8"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{alSym("+"), []any{alSym("*"), 19595, alSym("r1")}, []any{alSym("*"), 38470, alSym("g1")}},
														[]any{alSym("*"), 7471, alSym("b1")},
													},
													32768,
												},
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
	}
}

// Portable 4:2:0 fancy RGB24 fallback for direct-strip pointers (cb0, cb1, cr0, cr1) over x in [x0 .. x1).
// local
func xaAirRtW1r5Color420DirSwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_color420_dir_sw",
		[]any{
			[]any{alSym("dp"), alSym("i64")},
			[]any{alSym("yp"), alSym("i64")},
			[]any{alSym("cb0p"), alSym("i64")},
			[]any{alSym("cb1p"), alSym("i64")},
			[]any{alSym("cr0p"), alSym("i64")},
			[]any{alSym("cr1p"), alSym("i64")},
			[]any{alSym("rb"), alSym("i64")},
			[]any{alSym("x0"), alSym("i64")},
			[]any{alSym("x1"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("cw"), alSym("i64"), []any{alSym("shr"), []any{alSym("+"), alSym("rb"), 1}, 1}},
				[]any{alSym("x"), alSym("i64"), alSym("x0")},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("x"), alSym("x1")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("y"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("yp")}, alSym("x")},
							},
						},
						[]any{alSym("cx"), alSym("i64"), []any{alSym("shr"), alSym("x"), 1}},
						[]any{
							alSym("nx"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("x"), 1}, 0},
								[]any{alSym("if"), []any{alSym(">"), alSym("cx"), 0}, []any{alSym("-"), alSym("cx"), 1}, 0},
								[]any{
									alSym("if"),
									[]any{alSym("<"), []any{alSym("+"), alSym("cx"), 1}, alSym("cw")},
									[]any{alSym("+"), alSym("cx"), 1},
									[]any{alSym("-"), alSym("cw"), 1},
								},
							},
						},
						[]any{
							alSym("bias"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("=="), []any{alSym("and"), alSym("x"), 1}, 0}, 8, 7},
						},
						[]any{
							alSym("cb_c"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{
									alSym("*"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("cb0p")}, alSym("cx")},
									},
									3,
								},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("cb1p")}, alSym("cx")},
								},
							},
						},
						[]any{
							alSym("cb_n"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{
									alSym("*"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("cb0p")}, alSym("nx")},
									},
									3,
								},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("cb1p")}, alSym("nx")},
								},
							},
						},
						[]any{
							alSym("cb"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{
									alSym("shr"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("*"), alSym("cb_c"), 3}, alSym("cb_n")},
										alSym("bias"),
									},
									4,
								},
								128,
							},
						},
						[]any{
							alSym("cr_c"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{
									alSym("*"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("cr0p")}, alSym("cx")},
									},
									3,
								},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("cr1p")}, alSym("cx")},
								},
							},
						},
						[]any{
							alSym("cr_n"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{
									alSym("*"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("cr0p")}, alSym("nx")},
									},
									3,
								},
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("cr1p")}, alSym("nx")},
								},
							},
						},
						[]any{
							alSym("cr"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{
									alSym("shr"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("*"), alSym("cr_c"), 3}, alSym("cr_n")},
										alSym("bias"),
									},
									4,
								},
								128,
							},
						},
						[]any{
							alSym("r"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_w1r5_clamp255",
								[]any{
									alSym("+"),
									alSym("y"),
									[]any{alSym("sar"), []any{alSym("+"), []any{alSym("*"), 91881, alSym("cr")}, 32768}, 16},
								},
							},
						},
						[]any{
							alSym("g"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_w1r5_clamp255",
								[]any{
									alSym("+"),
									alSym("y"),
									[]any{
										alSym("sar"),
										[]any{
											alSym("+"),
											[]any{
												alSym("+"),
												[]any{alSym("*"), -22554, alSym("cb")},
												[]any{alSym("*"), -46802, alSym("cr")},
											},
											32768,
										},
										16,
									},
								},
							},
						},
						[]any{
							alSym("b"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_w1r5_clamp255",
								[]any{
									alSym("+"),
									alSym("y"),
									[]any{alSym("sar"), []any{alSym("+"), []any{alSym("*"), 116130, alSym("cb")}, 32768}, 16},
								},
							},
						},
						[]any{alSym("do"), alSym("i64"), []any{alSym("*"), alSym("x"), 3}},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), alSym("dp")},
						alSym("do"),
						[]any{alSym("trunc"), alSym("i8"), alSym("r")},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), alSym("dp")},
						[]any{alSym("+"), alSym("do"), 1},
						[]any{alSym("trunc"), alSym("i8"), alSym("g")},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), alSym("dp")},
						[]any{alSym("+"), alSym("do"), 2},
						[]any{alSym("trunc"), alSym("i8"), alSym("b")},
					},
					[]any{alSym("set!"), alSym("x"), []any{alSym("+"), alSym("x"), 1}},
				},
			},
		},
		[]any{alSym("ret")},
	}
}

// Portable SW helper for direct-strip VP8 fancy/nearest YUV420->RGBA8 (edge pixels x=0..1 and x=d2+2..rb-1, or full row on SW).
// local
func xaAirRtW1r5Vp8FancyDirSwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_vp8_fancy_dir_sw",
		[]any{
			[]any{alSym("dp"), alSym("i64")},
			[]any{alSym("yp"), alSym("i64")},
			[]any{alSym("u0p"), alSym("i64")},
			[]any{alSym("u1p"), alSym("i64")},
			[]any{alSym("v0p"), alSym("i64")},
			[]any{alSym("v1p"), alSym("i64")},
			[]any{alSym("rb"), alSym("i64")},
			[]any{alSym("x0"), alSym("i64")},
			[]any{alSym("x1"), alSym("i64")},
			[]any{alSym("nf"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("cw"), alSym("i64"), []any{alSym("shr"), []any{alSym("+"), alSym("rb"), 1}, 1}},
				[]any{alSym("x"), alSym("i64"), alSym("x0")},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("x"), alSym("x1")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("y"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("yp")}, alSym("x")},
							},
						},
						[]any{alSym("cx"), alSym("i64"), []any{alSym("shr"), alSym("x"), 1}},
						[]any{
							alSym("u0"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("u0p")}, alSym("cx")},
							},
						},
						[]any{
							alSym("v0"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("v0p")}, alSym("cx")},
							},
						},
						[]any{alSym("u"), alSym("i64"), alSym("u0")},
						[]any{alSym("v"), alSym("i64"), alSym("v0")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("nf"), 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("odd"), alSym("i64"), []any{alSym("and"), alSym("x"), 1}},
								[]any{
									alSym("nx"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("odd"), 0},
										[]any{alSym("if"), []any{alSym(">"), alSym("cx"), 0}, []any{alSym("-"), alSym("cx"), 1}, 0},
										[]any{
											alSym("if"),
											[]any{alSym("<"), []any{alSym("+"), alSym("cx"), 1}, alSym("cw")},
											[]any{alSym("+"), alSym("cx"), 1},
											alSym("cx"),
										},
									},
								},
								[]any{
									alSym("u1"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("u1p")}, alSym("cx")},
									},
								},
								[]any{
									alSym("un0"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("u0p")}, alSym("nx")},
									},
								},
								[]any{
									alSym("un1"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("u1p")}, alSym("nx")},
									},
								},
								[]any{
									alSym("v1"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("v1p")}, alSym("cx")},
									},
								},
								[]any{
									alSym("vn0"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("v0p")}, alSym("nx")},
									},
								},
								[]any{
									alSym("vn1"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("v1p")}, alSym("nx")},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("u"),
								[]any{
									alSym("shr"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{alSym("*"), 3, []any{alSym("+"), []any{alSym("*"), 3, alSym("u0")}, alSym("u1")}},
											[]any{alSym("+"), []any{alSym("*"), 3, alSym("un0")}, alSym("un1")},
										},
										8,
									},
									4,
								},
							},
							[]any{
								alSym("set!"),
								alSym("v"),
								[]any{
									alSym("shr"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{alSym("*"), 3, []any{alSym("+"), []any{alSym("*"), 3, alSym("v0")}, alSym("v1")}},
											[]any{alSym("+"), []any{alSym("*"), 3, alSym("vn0")}, alSym("vn1")},
										},
										8,
									},
									4,
								},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ym"), alSym("i64"), []any{alSym("shr"), []any{alSym("*"), alSym("y"), 19077}, 8}},
							[]any{
								alSym("r"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1r5_clamp255",
									[]any{
										alSym("sar"),
										[]any{
											alSym("+"),
											[]any{alSym("+"), alSym("ym"), []any{alSym("shr"), []any{alSym("*"), alSym("v"), 26149}, 8}},
											-14234,
										},
										6,
									},
								},
							},
							[]any{
								alSym("g"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1r5_clamp255",
									[]any{
										alSym("sar"),
										[]any{
											alSym("+"),
											[]any{
												alSym("-"),
												[]any{alSym("-"), alSym("ym"), []any{alSym("shr"), []any{alSym("*"), alSym("u"), 6419}, 8}},
												[]any{alSym("shr"), []any{alSym("*"), alSym("v"), 13320}, 8},
											},
											8708,
										},
										6,
									},
								},
							},
							[]any{
								alSym("b"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1r5_clamp255",
									[]any{
										alSym("sar"),
										[]any{
											alSym("+"),
											[]any{alSym("+"), alSym("ym"), []any{alSym("shr"), []any{alSym("*"), alSym("u"), 33050}, 8}},
											-17685,
										},
										6,
									},
								},
							},
							[]any{alSym("do"), alSym("i64"), []any{alSym("shl"), alSym("x"), 2}},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("dp")},
							alSym("do"),
							[]any{alSym("trunc"), alSym("i8"), alSym("r")},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("dp")},
							[]any{alSym("+"), alSym("do"), 1},
							[]any{alSym("trunc"), alSym("i8"), alSym("g")},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("dp")},
							[]any{alSym("+"), alSym("do"), 2},
							[]any{alSym("trunc"), alSym("i8"), alSym("b")},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("dp")},
							[]any{alSym("+"), alSym("do"), 3},
							[]any{alSym("trunc"), alSym("i8"), 255},
						},
					},
					[]any{alSym("set!"), alSym("x"), []any{alSym("+"), alSym("x"), 1}},
				},
			},
		},
		[]any{alSym("ret")},
	}
}

// Direct 16-row VP8 fancy/nearest YUV420->RGBA8 strip helper (flt=10 bpp=15): 68 calls vs 5,400 calls/frame!
// roff = (y_st << 24) | (no_fancy << 18) | (has_top << 17) | (has_next << 16) | (rend << 8) | slot_idx; prev = 20*uv_st; poff = uv_st.
// local
func xaAirRtW1r5Vp8FancyStripRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_vp8_fancy_strip",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff"), alSym("i64")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff"), alSym("i64")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff"), alSym("i64")},
			[]any{alSym("rb"), alSym("i64")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
				[]any{
					alSym("dlen"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
				},
				[]any{
					alSym("rlen"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
				},
				[]any{
					alSym("plen"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
				},
				[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				[]any{alSym("slot"), alSym("i64"), []any{alSym("and"), alSym("roff"), 255}},
				[]any{
					alSym("rend"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("shr"), alSym("roff"), 8}, 255},
				},
				[]any{
					alSym("hnext"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("shr"), alSym("roff"), 16}, 1},
				},
				[]any{
					alSym("htop"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("shr"), alSym("roff"), 17}, 1},
				},
				[]any{alSym("nf"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("roff"), 18}, 1}},
				[]any{alSym("yst"), alSym("i64"), []any{alSym("shr"), alSym("roff"), 24}},
				[]any{alSym("uvst"), alSym("i64"), alSym("poff")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("rb"), 1},
					[]any{alSym(">"), alSym("rb"), 16384},
					[]any{alSym("<"), alSym("yst"), alSym("rb")},
					[]any{alSym(">"), alSym("yst"), 32768},
					[]any{alSym("<"), alSym("uvst"), []any{alSym("shr"), []any{alSym("+"), alSym("rb"), 1}, 1}},
					[]any{alSym(">"), alSym("uvst"), 16384},
					[]any{alSym("<"), alSym("slot"), 0},
					[]any{alSym(">"), alSym("slot"), 1},
					[]any{alSym("<"), alSym("rend"), 1},
					[]any{alSym(">"), alSym("rend"), 16},
					[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
					[]any{
						alSym("u>"),
						[]any{alSym("*"), alSym("rend"), []any{alSym("shl"), alSym("rb"), 2}},
						[]any{alSym("-"), alSym("dlen"), alSym("doff")},
					},
					[]any{
						alSym("u>"),
						[]any{
							alSym("*"),
							[]any{alSym("+"), []any{alSym("shl"), alSym("slot"), 4}, alSym("rend")},
							alSym("yst"),
						},
						alSym("rlen"),
					},
					[]any{alSym("u>"), []any{alSym("*"), 20, alSym("uvst")}, alSym("plen")},
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("sb"), 2},
				[]any{
					alSym("call-void"),
					"rt_w1d_sb_charge",
					[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("*"), alSym("rend"), alSym("rb")}, 4}},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("in_p"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("affine"), 0},
								[]any{alSym("!="), alSym("sb"), 2},
								[]any{alSym("!="), alSym("dw"), alSym("rw")},
								[]any{alSym("!="), alSym("dw"), alSym("pw")},
								[]any{
									alSym("=="),
									[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
									1,
								},
							},
							1,
							0,
						},
					},
					[]any{
						alSym("out"),
						alSym("val"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("in_p"), 0},
							alSym("dst"),
							[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
						},
					},
					[]any{
						alSym("dp_b"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
					},
					[]any{
						alSym("yp_b"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 11},
							[]any{alSym("*"), []any{alSym("shl"), alSym("slot"), 4}, alSym("yst")},
						},
					},
					[]any{
						alSym("uv_b"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11},
					},
					[]any{alSym("v_off"), alSym("i64"), []any{alSym("*"), 10, alSym("uvst")}},
					[]any{alSym("use_avx"), alSym("i64"), 0},
					[]any{alSym("r"), alSym("i64"), 0},
				},
				[]any{
					alSym("impl"),
					[]any{alSym("wasm32"), []any{alSym("progn")}},
					[]any{alSym("windows"), []any{alSym("progn")}},
					[]any{
						alSym("aarch64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
							[]any{alSym("set!"), alSym("use_avx"), 1},
						},
					},
					[]any{
						alSym("portable"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
							[]any{alSym("set!"), alSym("use_avx"), 1},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("r"), alSym("rend")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("dp_r"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("dp_b"),
									[]any{alSym("*"), alSym("r"), []any{alSym("shl"), alSym("rb"), 2}},
								},
							},
							[]any{
								alSym("yp_r"),
								alSym("i64"),
								[]any{alSym("+"), alSym("yp_b"), []any{alSym("*"), alSym("r"), alSym("yst")}},
							},
							[]any{alSym("cy"), alSym("i64"), []any{alSym("shr"), alSym("r"), 1}},
							[]any{
								alSym("u0p"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("uv_b"),
									[]any{alSym("*"), []any{alSym("+"), 1, alSym("cy")}, alSym("uvst")},
								},
							},
							[]any{
								alSym("dmode"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("nf"), 0},
									3,
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("r"), 1}, 0},
										[]any{
											alSym("if"),
											[]any{alSym("or"), []any{alSym(">"), alSym("r"), 0}, []any{alSym("!="), alSym("htop"), 0}},
											2,
											0,
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("<"), []any{alSym("+"), alSym("r"), 1}, alSym("rend")},
												[]any{alSym("!="), alSym("hnext"), 0},
											},
											1,
											0,
										},
									},
								},
							},
							[]any{
								alSym("u1p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("dmode"), 1},
									[]any{alSym("+"), alSym("u0p"), alSym("uvst")},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("dmode"), 2},
										[]any{alSym("-"), alSym("u0p"), alSym("uvst")},
										alSym("u0p"),
									},
								},
							},
							[]any{alSym("v0p"), alSym("i64"), []any{alSym("+"), alSym("u0p"), alSym("v_off")}},
							[]any{alSym("v1p"), alSym("i64"), []any{alSym("+"), alSym("u1p"), alSym("v_off")}},
							[]any{alSym("done"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("use_avx"), 1},
							[]any{
								alSym("impl"),
								[]any{alSym("wasm32"), []any{alSym("progn")}},
								[]any{alSym("windows"), []any{alSym("progn")}},
								[]any{
									alSym("aarch64"),
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("fbm"),
												alSym("i64"),
												[]any{
													alSym("or"),
													10,
													[]any{
														alSym("or"),
														[]any{alSym("shl"), 15, 4},
														[]any{
															alSym("or"),
															512,
															[]any{
																alSym("or"),
																[]any{alSym("shl"), alSym("dmode"), 12},
																[]any{alSym("shl"), alSym("uvst"), 16},
															},
														},
													},
												},
											},
											[]any{
												alSym("hd"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_r5_color_hw",
													alSym("fbm"),
													alSym("dp_r"),
													alSym("yp_r"),
													alSym("u0p"),
													alSym("rb"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("hd"), 0},
											[]any{alSym("set!"), alSym("done"), alSym("hd")},
										},
									},
								},
								[]any{
									alSym("portable"),
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("fbm"),
												alSym("i64"),
												[]any{
													alSym("or"),
													10,
													[]any{
														alSym("or"),
														[]any{alSym("shl"), 15, 4},
														[]any{
															alSym("or"),
															512,
															[]any{
																alSym("or"),
																[]any{alSym("shl"), alSym("dmode"), 12},
																[]any{alSym("shl"), alSym("uvst"), 16},
															},
														},
													},
												},
											},
											[]any{
												alSym("hd"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_r5_png_unfilter_hw",
													alSym("fbm"),
													alSym("dp_r"),
													alSym("yp_r"),
													alSym("u0p"),
													alSym("rb"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("hd"), 0},
											[]any{alSym("set!"), alSym("done"), alSym("hd")},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("done"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("d2"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym(">"), []any{alSym("+"), alSym("done"), 2}, alSym("rb")},
											[]any{alSym("-"), alSym("rb"), 2},
											alSym("done"),
										},
									},
								},
								[]any{
									alSym("call-void"),
									"rt_w1r5_vp8_fancy_dir_sw",
									alSym("dp_r"),
									alSym("yp_r"),
									alSym("u0p"),
									alSym("u1p"),
									alSym("v0p"),
									alSym("v1p"),
									alSym("rb"),
									0,
									2,
									alSym("nf"),
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), []any{alSym("+"), alSym("d2"), 2}, alSym("rb")},
									[]any{
										alSym("call-void"),
										"rt_w1r5_vp8_fancy_dir_sw",
										alSym("dp_r"),
										alSym("yp_r"),
										alSym("u0p"),
										alSym("u1p"),
										alSym("v0p"),
										alSym("v1p"),
										alSym("rb"),
										[]any{alSym("+"), alSym("d2"), 2},
										alSym("rb"),
										alSym("nf"),
									},
								},
							},
							[]any{
								alSym("call-void"),
								"rt_w1r5_vp8_fancy_dir_sw",
								alSym("dp_r"),
								alSym("yp_r"),
								alSym("u0p"),
								alSym("u1p"),
								alSym("v0p"),
								alSym("v1p"),
								alSym("rb"),
								0,
								alSym("rb"),
								alSym("nf"),
							},
						},
					},
					[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
	}
}

// Direct 16-row 4:2:0 strip YCbCr->RGB24 helper (flt=10 bpp=11): ZERO pack-420-cpack copy!
// local
func xaAirRtW1r5ColorStrip420Routine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_color_strip420",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff"), alSym("i64")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff"), alSym("i64")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff"), alSym("i64")},
			[]any{alSym("rb"), alSym("i64")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
				[]any{
					alSym("dlen"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
				},
				[]any{
					alSym("rlen"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
				},
				[]any{
					alSym("plen"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
				},
				[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				[]any{alSym("r0"), alSym("i64"), []any{alSym("and"), alSym("roff"), 255}},
				[]any{
					alSym("r1"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("shr"), alSym("roff"), 8}, 255},
				},
				[]any{
					alSym("hprev"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("shr"), alSym("roff"), 16}, 1},
				},
				[]any{alSym("pw_s"), alSym("i64"), []any{alSym("shr"), alSym("roff"), 24}},
				[]any{alSym("cw_s"), alSym("i64"), alSym("poff")},
				[]any{alSym("nr"), alSym("i64"), []any{alSym("-"), alSym("r1"), alSym("r0")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("rb"), 1},
					[]any{alSym(">"), alSym("rb"), 65536},
					[]any{alSym("<"), alSym("pw_s"), alSym("rb")},
					[]any{alSym(">"), alSym("pw_s"), 65536},
					[]any{alSym("<"), alSym("cw_s"), []any{alSym("shr"), []any{alSym("+"), alSym("rb"), 1}, 1}},
					[]any{alSym(">"), alSym("cw_s"), 32768},
					[]any{alSym("<"), alSym("r0"), 0},
					[]any{alSym(">"), alSym("r1"), 16},
					[]any{alSym("<"), alSym("nr"), 0},
					[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
					[]any{
						alSym("u>"),
						[]any{alSym("*"), alSym("nr"), []any{alSym("*"), alSym("rb"), 3}},
						[]any{alSym("-"), alSym("dlen"), alSym("doff")},
					},
					[]any{
						alSym("u>"),
						[]any{alSym("+"), []any{alSym("shl"), alSym("pw_s"), 4}, []any{alSym("shl"), alSym("cw_s"), 4}},
						alSym("rlen"),
					},
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("hprev"), 0},
						[]any{
							alSym("u>"),
							[]any{alSym("+"), alSym("pw_s"), []any{alSym("shl"), alSym("cw_s"), 1}},
							alSym("plen"),
						},
					},
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("nr"), 0}, []any{alSym("ret"), alSym("dst")}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("sb"), 2},
				[]any{
					alSym("call-void"),
					"rt_w1d_sb_charge",
					[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("*"), alSym("nr"), alSym("rb")}, 4}},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("in_p"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("affine"), 0},
								[]any{alSym("!="), alSym("sb"), 2},
								[]any{alSym("!="), alSym("dw"), alSym("rw")},
								[]any{alSym("!="), alSym("dw"), alSym("pw")},
								[]any{
									alSym("=="),
									[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
									1,
								},
							},
							1,
							0,
						},
					},
					[]any{
						alSym("out"),
						alSym("val"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("in_p"), 0},
							alSym("dst"),
							[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
						},
					},
					[]any{
						alSym("dp_b"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
					},
					[]any{
						alSym("rp_b"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 11},
					},
					[]any{
						alSym("cb_b"),
						alSym("i64"),
						[]any{alSym("+"), alSym("rp_b"), []any{alSym("shl"), alSym("pw_s"), 4}},
					},
					[]any{
						alSym("cr_b"),
						alSym("i64"),
						[]any{alSym("+"), alSym("cb_b"), []any{alSym("shl"), alSym("cw_s"), 3}},
					},
					[]any{
						alSym("pp_b"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11},
					},
					[]any{alSym("use_avx"), alSym("i64"), 0},
					[]any{alSym("r"), alSym("i64"), alSym("r0")},
				},
				[]any{
					alSym("impl"),
					[]any{alSym("wasm32"), []any{alSym("progn")}},
					[]any{alSym("windows"), []any{alSym("progn")}},
					[]any{
						alSym("aarch64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
							[]any{alSym("set!"), alSym("use_avx"), 1},
						},
					},
					[]any{
						alSym("portable"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
							[]any{alSym("set!"), alSym("use_avx"), 1},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("r"), alSym("r1")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("dp_r"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("dp_b"),
									[]any{alSym("*"), []any{alSym("-"), alSym("r"), alSym("r0")}, []any{alSym("*"), alSym("rb"), 3}},
								},
							},
							[]any{
								alSym("yp_r"),
								alSym("i64"),
								[]any{alSym("+"), alSym("rp_b"), []any{alSym("*"), alSym("r"), alSym("pw_s")}},
							},
							[]any{alSym("cy"), alSym("i64"), []any{alSym("shr"), alSym("r"), 1}},
							[]any{
								alSym("cb0p"),
								alSym("i64"),
								[]any{alSym("+"), alSym("cb_b"), []any{alSym("*"), alSym("cy"), alSym("cw_s")}},
							},
							[]any{
								alSym("cr0p"),
								alSym("i64"),
								[]any{alSym("+"), alSym("cr_b"), []any{alSym("*"), alSym("cy"), alSym("cw_s")}},
							},
							[]any{
								alSym("is_r0p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("=="), alSym("r"), 0}, []any{alSym("!="), alSym("hprev"), 0}},
									1,
									0,
								},
							},
							[]any{
								alSym("dmode"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("is_r0p"), 0},
									3,
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("r"), 1}, 0},
										[]any{alSym("if"), []any{alSym(">"), alSym("r"), 0}, 2, 0},
										[]any{alSym("if"), []any{alSym("<"), []any{alSym("+"), alSym("r"), 1}, alSym("r1")}, 1, 0},
									},
								},
							},
							[]any{
								alSym("cb1p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("is_r0p"), 1},
									[]any{alSym("+"), alSym("pp_b"), alSym("pw_s")},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("dmode"), 1},
										[]any{alSym("+"), alSym("cb0p"), alSym("cw_s")},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("dmode"), 2},
											[]any{alSym("-"), alSym("cb0p"), alSym("cw_s")},
											alSym("cb0p"),
										},
									},
								},
							},
							[]any{
								alSym("cr1p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("is_r0p"), 1},
									[]any{alSym("+"), []any{alSym("+"), alSym("pp_b"), alSym("pw_s")}, alSym("cw_s")},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("dmode"), 1},
										[]any{alSym("+"), alSym("cr0p"), alSym("cw_s")},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("dmode"), 2},
											[]any{alSym("-"), alSym("cr0p"), alSym("cw_s")},
											alSym("cr0p"),
										},
									},
								},
							},
							[]any{alSym("done"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("use_avx"), 1},
								[]any{alSym("<"), alSym("dmode"), 3},
							},
							[]any{
								alSym("impl"),
								[]any{alSym("wasm32"), []any{alSym("progn")}},
								[]any{alSym("windows"), []any{alSym("progn")}},
								[]any{
									alSym("aarch64"),
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("fbm"),
												alSym("i64"),
												[]any{
													alSym("or"),
													10,
													[]any{
														alSym("or"),
														[]any{alSym("shl"), 11, 4},
														[]any{
															alSym("or"),
															512,
															[]any{
																alSym("or"),
																[]any{alSym("shl"), alSym("dmode"), 12},
																[]any{alSym("shl"), alSym("cw_s"), 16},
															},
														},
													},
												},
											},
											[]any{
												alSym("hd"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_r5_color_hw",
													alSym("fbm"),
													alSym("dp_r"),
													alSym("yp_r"),
													alSym("cb0p"),
													alSym("rb"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("hd"), 0},
											[]any{alSym("set!"), alSym("done"), alSym("hd")},
										},
									},
								},
								[]any{
									alSym("portable"),
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("fbm"),
												alSym("i64"),
												[]any{
													alSym("or"),
													10,
													[]any{
														alSym("or"),
														[]any{alSym("shl"), 11, 4},
														[]any{
															alSym("or"),
															512,
															[]any{
																alSym("or"),
																[]any{alSym("shl"), alSym("dmode"), 12},
																[]any{alSym("shl"), alSym("cw_s"), 16},
															},
														},
													},
												},
											},
											[]any{
												alSym("hd"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_r5_png_unfilter_hw",
													alSym("fbm"),
													alSym("dp_r"),
													alSym("yp_r"),
													alSym("cb0p"),
													alSym("rb"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("hd"), 0},
											[]any{alSym("set!"), alSym("done"), alSym("hd")},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("done"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("d2"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym(">"), []any{alSym("+"), alSym("done"), 2}, alSym("rb")},
											[]any{alSym("-"), alSym("rb"), 2},
											alSym("done"),
										},
									},
								},
								[]any{
									alSym("call-void"),
									"rt_w1r5_color420_dir_sw",
									alSym("dp_r"),
									alSym("yp_r"),
									alSym("cb0p"),
									alSym("cb1p"),
									alSym("cr0p"),
									alSym("cr1p"),
									alSym("rb"),
									0,
									2,
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), []any{alSym("+"), alSym("d2"), 2}, alSym("rb")},
									[]any{
										alSym("call-void"),
										"rt_w1r5_color420_dir_sw",
										alSym("dp_r"),
										alSym("yp_r"),
										alSym("cb0p"),
										alSym("cb1p"),
										alSym("cr0p"),
										alSym("cr1p"),
										alSym("rb"),
										[]any{alSym("+"), alSym("d2"), 2},
										alSym("rb"),
									},
								},
							},
							[]any{
								alSym("call-void"),
								"rt_w1r5_color420_dir_sw",
								alSym("dp_r"),
								alSym("yp_r"),
								alSym("cb0p"),
								alSym("cb1p"),
								alSym("cr0p"),
								alSym("cr1p"),
								alSym("rb"),
								0,
								alSym("rb"),
							},
						},
					},
					[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
	}
}

// Direct 16-row RGB24->Y420 strip helper (flt=11 bpp=11): ZERO temp alloc, ZERO u8-vec-copy!
// local
func xaAirRtW1r5ColorStripRgb420Routine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_color_strip_rgb420",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("pw_s"), alSym("i64")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff"), alSym("i64")},
			[]any{alSym("row_b"), alSym("i64")},
			[]any{alSym("rb"), alSym("i64")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{
					alSym("dlen"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
				},
				[]any{
					alSym("rlen"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
				},
				[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("rb"), 8},
					[]any{alSym(">"), alSym("rb"), 65536},
					[]any{alSym("!="), []any{alSym("and"), alSym("rb"), 7}, 0},
					[]any{alSym("!="), alSym("pw_s"), alSym("rb")},
					[]any{alSym("<"), alSym("row_b"), []any{alSym("*"), alSym("rb"), 3}},
					[]any{alSym(">"), alSym("row_b"), 262144},
					[]any{alSym("u>"), []any{alSym("*"), alSym("pw_s"), 24}, alSym("dlen")},
					[]any{alSym("u>"), alSym("roff"), alSym("rlen")},
					[]any{
						alSym("u>"),
						[]any{alSym("*"), 16, alSym("row_b")},
						[]any{alSym("-"), alSym("rlen"), alSym("roff")},
					},
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("sb"), 2},
				[]any{
					alSym("call-void"),
					"rt_w1d_sb_charge",
					[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("*"), 16, alSym("rb")}, 4}},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("in_p"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("affine"), 0},
								[]any{alSym("!="), alSym("sb"), 2},
								[]any{alSym("!="), alSym("dw"), alSym("rw")},
								[]any{
									alSym("=="),
									[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
									1,
								},
							},
							1,
							0,
						},
					},
					[]any{
						alSym("out"),
						alSym("val"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("in_p"), 0},
							alSym("dst"),
							[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
						},
					},
					[]any{
						alSym("dp_b"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11},
					},
					[]any{
						alSym("rp_b"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 11}, alSym("roff")},
					},
					[]any{alSym("cw_s"), alSym("i64"), []any{alSym("shr"), alSym("pw_s"), 1}},
					[]any{alSym("use_avx"), alSym("i64"), 0},
					[]any{alSym("cr"), alSym("i64"), 0},
				},
				[]any{
					alSym("impl"),
					[]any{alSym("wasm32"), []any{alSym("progn")}},
					[]any{alSym("windows"), []any{alSym("progn")}},
					[]any{alSym("aarch64"), []any{alSym("progn")}},
					[]any{
						alSym("portable"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
							[]any{alSym("set!"), alSym("use_avx"), 1},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("cr"), 8},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("y0p"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("dp_b"),
									[]any{alSym("*"), []any{alSym("shl"), alSym("cr"), 1}, alSym("pw_s")},
								},
							},
							[]any{
								alSym("s0p"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("rp_b"),
									[]any{alSym("*"), []any{alSym("shl"), alSym("cr"), 1}, alSym("row_b")},
								},
							},
							[]any{alSym("s1p"), alSym("i64"), []any{alSym("+"), alSym("s0p"), alSym("row_b")}},
							[]any{alSym("done"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("use_avx"), 1},
							[]any{
								alSym("impl"),
								[]any{alSym("wasm32"), []any{alSym("progn")}},
								[]any{alSym("windows"), []any{alSym("progn")}},
								[]any{alSym("aarch64"), []any{alSym("progn")}},
								[]any{
									alSym("portable"),
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("fbm"),
												alSym("i64"),
												[]any{
													alSym("or"),
													11,
													[]any{
														alSym("or"),
														[]any{alSym("shl"), 11, 4},
														[]any{
															alSym("or"),
															512,
															[]any{alSym("or"), []any{alSym("shl"), alSym("cr"), 12}, []any{alSym("shl"), alSym("pw_s"), 16}},
														},
													},
												},
											},
											[]any{
												alSym("hd"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_r5_png_unfilter_hw",
													alSym("fbm"),
													alSym("y0p"),
													alSym("s0p"),
													alSym("s1p"),
													alSym("rb"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("hd"), 0},
											[]any{alSym("set!"), alSym("done"), alSym("hd")},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("done"), alSym("rb")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("y1p"), alSym("i64"), []any{alSym("+"), alSym("y0p"), alSym("pw_s")}},
									[]any{
										alSym("cbp"),
										alSym("i64"),
										[]any{
											alSym("+"),
											[]any{alSym("+"), alSym("dp_b"), []any{alSym("shl"), alSym("pw_s"), 4}},
											[]any{alSym("*"), alSym("cr"), alSym("cw_s")},
										},
									},
									[]any{
										alSym("crp"),
										alSym("i64"),
										[]any{alSym("+"), alSym("cbp"), []any{alSym("shl"), alSym("pw_s"), 2}},
									},
									[]any{alSym("x"), alSym("i64"), alSym("done")},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("x"), alSym("rb")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("so0"), alSym("i64"), []any{alSym("*"), alSym("x"), 3}},
											[]any{alSym("so1"), alSym("i64"), []any{alSym("+"), alSym("so0"), 3}},
											[]any{
												alSym("r00"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s0p")}, alSym("so0")},
												},
											},
											[]any{
												alSym("g00"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("s0p")},
														[]any{alSym("+"), alSym("so0"), 1},
													},
												},
											},
											[]any{
												alSym("b00"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("s0p")},
														[]any{alSym("+"), alSym("so0"), 2},
													},
												},
											},
											[]any{
												alSym("r01"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s0p")}, alSym("so1")},
												},
											},
											[]any{
												alSym("g01"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("s0p")},
														[]any{alSym("+"), alSym("so1"), 1},
													},
												},
											},
											[]any{
												alSym("b01"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("s0p")},
														[]any{alSym("+"), alSym("so1"), 2},
													},
												},
											},
											[]any{
												alSym("r10"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s1p")}, alSym("so0")},
												},
											},
											[]any{
												alSym("g10"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("s1p")},
														[]any{alSym("+"), alSym("so0"), 1},
													},
												},
											},
											[]any{
												alSym("b10"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("s1p")},
														[]any{alSym("+"), alSym("so0"), 2},
													},
												},
											},
											[]any{
												alSym("r11"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("s1p")}, alSym("so1")},
												},
											},
											[]any{
												alSym("g11"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("s1p")},
														[]any{alSym("+"), alSym("so1"), 1},
													},
												},
											},
											[]any{
												alSym("b11"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("s1p")},
														[]any{alSym("+"), alSym("so1"), 2},
													},
												},
											},
											[]any{
												alSym("cb00"),
												alSym("i64"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{
																alSym("+"),
																[]any{alSym("*"), -11059, alSym("r00")},
																[]any{alSym("*"), -21709, alSym("g00")},
															},
															[]any{alSym("shl"), alSym("b00"), 15},
														},
														8421375,
													},
													16,
												},
											},
											[]any{
												alSym("cb01"),
												alSym("i64"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{
																alSym("+"),
																[]any{alSym("*"), -11059, alSym("r01")},
																[]any{alSym("*"), -21709, alSym("g01")},
															},
															[]any{alSym("shl"), alSym("b01"), 15},
														},
														8421375,
													},
													16,
												},
											},
											[]any{
												alSym("cb10"),
												alSym("i64"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{
																alSym("+"),
																[]any{alSym("*"), -11059, alSym("r10")},
																[]any{alSym("*"), -21709, alSym("g10")},
															},
															[]any{alSym("shl"), alSym("b10"), 15},
														},
														8421375,
													},
													16,
												},
											},
											[]any{
												alSym("cb11"),
												alSym("i64"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{
																alSym("+"),
																[]any{alSym("*"), -11059, alSym("r11")},
																[]any{alSym("*"), -21709, alSym("g11")},
															},
															[]any{alSym("shl"), alSym("b11"), 15},
														},
														8421375,
													},
													16,
												},
											},
											[]any{
												alSym("cr00"),
												alSym("i64"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{
																alSym("+"),
																[]any{alSym("shl"), alSym("r00"), 15},
																[]any{alSym("*"), -27439, alSym("g00")},
															},
															[]any{alSym("*"), -5329, alSym("b00")},
														},
														8421375,
													},
													16,
												},
											},
											[]any{
												alSym("cr01"),
												alSym("i64"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{
																alSym("+"),
																[]any{alSym("shl"), alSym("r01"), 15},
																[]any{alSym("*"), -27439, alSym("g01")},
															},
															[]any{alSym("*"), -5329, alSym("b01")},
														},
														8421375,
													},
													16,
												},
											},
											[]any{
												alSym("cr10"),
												alSym("i64"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{
																alSym("+"),
																[]any{alSym("shl"), alSym("r10"), 15},
																[]any{alSym("*"), -27439, alSym("g10")},
															},
															[]any{alSym("*"), -5329, alSym("b10")},
														},
														8421375,
													},
													16,
												},
											},
											[]any{
												alSym("cr11"),
												alSym("i64"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{
																alSym("+"),
																[]any{alSym("shl"), alSym("r11"), 15},
																[]any{alSym("*"), -27439, alSym("g11")},
															},
															[]any{alSym("*"), -5329, alSym("b11")},
														},
														8421375,
													},
													16,
												},
											},
											[]any{alSym("cx"), alSym("i64"), []any{alSym("shr"), alSym("x"), 1}},
											[]any{alSym("bias"), alSym("i64"), []any{alSym("+"), 1, []any{alSym("and"), alSym("cx"), 1}}},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("y0p")},
											alSym("x"),
											[]any{
												alSym("trunc"),
												alSym("i8"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{
																alSym("+"),
																[]any{alSym("*"), 19595, alSym("r00")},
																[]any{alSym("*"), 38470, alSym("g00")},
															},
															[]any{alSym("*"), 7471, alSym("b00")},
														},
														32768,
													},
													16,
												},
											},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("y0p")},
											[]any{alSym("+"), alSym("x"), 1},
											[]any{
												alSym("trunc"),
												alSym("i8"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{
																alSym("+"),
																[]any{alSym("*"), 19595, alSym("r01")},
																[]any{alSym("*"), 38470, alSym("g01")},
															},
															[]any{alSym("*"), 7471, alSym("b01")},
														},
														32768,
													},
													16,
												},
											},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("y1p")},
											alSym("x"),
											[]any{
												alSym("trunc"),
												alSym("i8"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{
																alSym("+"),
																[]any{alSym("*"), 19595, alSym("r10")},
																[]any{alSym("*"), 38470, alSym("g10")},
															},
															[]any{alSym("*"), 7471, alSym("b10")},
														},
														32768,
													},
													16,
												},
											},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("y1p")},
											[]any{alSym("+"), alSym("x"), 1},
											[]any{
												alSym("trunc"),
												alSym("i8"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{
																alSym("+"),
																[]any{alSym("*"), 19595, alSym("r11")},
																[]any{alSym("*"), 38470, alSym("g11")},
															},
															[]any{alSym("*"), 7471, alSym("b11")},
														},
														32768,
													},
													16,
												},
											},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("cbp")},
											alSym("cx"),
											[]any{
												alSym("trunc"),
												alSym("i8"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{alSym("+"), []any{alSym("+"), alSym("cb00"), alSym("cb01")}, alSym("cb10")},
															alSym("cb11"),
														},
														alSym("bias"),
													},
													2,
												},
											},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("crp")},
											alSym("cx"),
											[]any{
												alSym("trunc"),
												alSym("i8"),
												[]any{
													alSym("shr"),
													[]any{
														alSym("+"),
														[]any{
															alSym("+"),
															[]any{alSym("+"), []any{alSym("+"), alSym("cr00"), alSym("cr01")}, alSym("cr10")},
															alSym("cr11"),
														},
														alSym("bias"),
													},
													2,
												},
											},
										},
										[]any{alSym("set!"), alSym("x"), []any{alSym("+"), alSym("x"), 2}},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("cr"), []any{alSym("+"), alSym("cr"), 1}},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
	}
}

// Direct checked strip color entrypoints (each tree-shakes independently per codec).
// local
func xaAirRtW1r5ColorStripExtRoutine(rname any, target any, wantFlt any, wantBpp any, passPrevP any) any {
	return alQuasiquote(alList(alSym("routine"), alUnquote(rname), alList(alList(alSym("flt_v"), alSym("val")), alList(alSym("bpp_v"), alSym("val")), alList(alSym("dst"), alSym("val")), alList(alSym("doff_v"), alSym("val")), alList(alSym("raw"), alSym("val")), alList(alSym("roff_v"), alSym("val")), alList(alSym("prev"), alSym("val")), alList(alSym("poff_v"), alSym("val")), alList(alSym("rb_v"), alSym("val")), alList(alSym("affine"), alSym("i64"))), alSym("->"), alList(alSym("val")), alList(alSym("let"), alList(alList(alSym("dw"), alSym("i64"), alList(alSym("val->i64"), alSym("dst"))), alList(alSym("rw"), alSym("i64"), alList(alSym("val->i64"), alSym("raw"))), alList(alSym("pw"), alSym("i64"), alList(alSym("val->i64"), alSym("prev")))), alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alList(alSym("and"), alSym("dw"), 7), 5), alList(alSym("!="), alList(alSym("and"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("dw")), -5), 248), 248)), alList(alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw"))), alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alList(alSym("and"), alSym("rw"), 7), 5), alList(alSym("!="), alList(alSym("and"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("rw")), -5), 248), 248)), alList(alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("rw"))), alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alList(alSym("and"), alSym("pw"), 7), 5), alList(alSym("!="), alList(alSym("and"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("pw")), -5), 248), 248)), alList(alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("pw"))), alList(alSym("if"), alList(alSym("!="), alList(alSym("and"), alList(alSym("or"), alList(alSym("val->i64"), alSym("flt_v")), alList(alSym("val->i64"), alSym("bpp_v"))), 7), 0), alList(alSym("tailcall"), "rt_w1d_err_not_num_val")), alList(alSym("if"), alList(alSym("!="), alList(alSym("and"), alList(alSym("or"), alList(alSym("val->i64"), alSym("doff_v")), alList(alSym("or"), alList(alSym("val->i64"), alSym("roff_v")), alList(alSym("or"), alList(alSym("val->i64"), alSym("poff_v")), alList(alSym("val->i64"), alSym("rb_v"))))), 7), 0), alList(alSym("tailcall"), "rt_prim_oob_val")), alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alList(alSym("sar"), alList(alSym("val->i64"), alSym("flt_v")), 3), alUnquote(wantFlt)), alList(alSym("!="), alList(alSym("sar"), alList(alSym("val->i64"), alSym("bpp_v")), 3), alUnquote(wantBpp))), alList(alSym("tailcall"), "rt_prim_oob_val")), alUnquote(func() any { if alTruthy(passPrevP) { return alQuasiquote(alList(alSym("tailcall"), alUnquote(target), alSym("dst"), alList(alSym("sar"), alList(alSym("val->i64"), alSym("doff_v")), 3), alSym("raw"), alList(alSym("sar"), alList(alSym("val->i64"), alSym("roff_v")), 3), alSym("prev"), alList(alSym("sar"), alList(alSym("val->i64"), alSym("poff_v")), 3), alList(alSym("sar"), alList(alSym("val->i64"), alSym("rb_v")), 3), alSym("affine"))) }; return alQuasiquote(alList(alSym("tailcall"), alUnquote(target), alSym("dst"), alList(alSym("sar"), alList(alSym("val->i64"), alSym("doff_v")), 3), alSym("raw"), alList(alSym("sar"), alList(alSym("val->i64"), alSym("roff_v")), 3), alList(alSym("sar"), alList(alSym("val->i64"), alSym("poff_v")), 3), alList(alSym("sar"), alList(alSym("val->i64"), alSym("rb_v")), 3), alSym("affine"))) }()))))
}

// Checked row-only extended color kernel (flt 9/10/11, bpp 3/4/5; zero references to strip420/vp8_fancy/rgb420).
// local
func xaAirRtW1r5ColorRowExtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_color_row_ext",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("rw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("pw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("flt_v")},
							[]any{alSym("val->i64"), alSym("bpp_v")},
						},
						7,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("doff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("roff_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("poff_v")},
									[]any{alSym("val->i64"), alSym("rb_v")},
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
				alSym("let*"),
				[]any{
					[]any{
						alSym("flt"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("flt_v")}, 3},
					},
					[]any{
						alSym("bpp"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bpp_v")}, 3},
					},
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("roff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("roff_v")}, 3},
					},
					[]any{
						alSym("poff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("poff_v")}, 3},
					},
					[]any{
						alSym("rb"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rb_v")}, 3},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("rlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
					},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("rb"), 0},
						[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
						[]any{alSym("u>"), alSym("roff"), alSym("rlen")},
						[]any{alSym("u>"), alSym("poff"), alSym("plen")},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("dreq"), alSym("i64"), 0},
						[]any{alSym("rreq"), alSym("i64"), 0},
						[]any{alSym("preq"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("flt"), 9},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("bpp"), 3},
									[]any{alSym("!="), alSym("bpp"), 4},
									[]any{alSym("!="), alSym("bpp"), 5},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("db"), alSym("i64"), []any{alSym("if"), []any{alSym("=="), alSym("bpp"), 3}, 3, 4}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("u>"),
											alSym("rb"),
											[]any{alSym("udiv"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, alSym("db")},
										},
										[]any{alSym("u>"), alSym("rb"), []any{alSym("-"), alSym("rlen"), alSym("roff")}},
										[]any{
											alSym("u>"),
											alSym("rb"),
											[]any{alSym("shr"), []any{alSym("-"), alSym("plen"), alSym("poff")}, 1},
										},
									},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
								[]any{alSym("set!"), alSym("dreq"), []any{alSym("*"), alSym("rb"), alSym("db")}},
								[]any{alSym("set!"), alSym("rreq"), alSym("rb")},
								[]any{alSym("set!"), alSym("preq"), []any{alSym("shl"), alSym("rb"), 1}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("flt"), 10},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("bpp"), 3},
										[]any{alSym("!="), alSym("bpp"), 4},
										[]any{alSym("!="), alSym("bpp"), 5},
									},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("cw"), alSym("i64"), []any{alSym("shr"), []any{alSym("+"), alSym("rb"), 1}, 1}},
										[]any{alSym("db"), alSym("i64"), []any{alSym("if"), []any{alSym("=="), alSym("bpp"), 3}, 3, 4}},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{
												alSym("u>"),
												alSym("rb"),
												[]any{alSym("udiv"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, alSym("db")},
											},
											[]any{alSym("u>"), alSym("rb"), []any{alSym("-"), alSym("rlen"), alSym("roff")}},
											[]any{
												alSym("u>"),
												alSym("cw"),
												[]any{alSym("shr"), []any{alSym("-"), alSym("plen"), alSym("poff")}, 2},
											},
										},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
									[]any{alSym("set!"), alSym("dreq"), []any{alSym("*"), alSym("rb"), alSym("db")}},
									[]any{alSym("set!"), alSym("rreq"), alSym("rb")},
									[]any{alSym("set!"), alSym("preq"), []any{alSym("shl"), alSym("cw"), 2}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("flt"), 11},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("bpp"), 3},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("w2"), alSym("i64"), []any{alSym("shr"), alSym("rb"), 1}}},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{
													alSym("u>"),
													alSym("rb"),
													[]any{alSym("udiv"), []any{alSym("-"), alSym("rlen"), alSym("roff")}, 3},
												},
												[]any{
													alSym("u>"),
													alSym("rb"),
													[]any{alSym("udiv"), []any{alSym("-"), alSym("plen"), alSym("poff")}, 3},
												},
												[]any{
													alSym("u>"),
													[]any{alSym("+"), []any{alSym("shl"), alSym("rb"), 1}, []any{alSym("shl"), alSym("w2"), 1}},
													[]any{alSym("-"), alSym("dlen"), alSym("doff")},
												},
											},
											[]any{alSym("tailcall"), "rt_prim_oob_val"},
										},
										[]any{
											alSym("set!"),
											alSym("dreq"),
											[]any{alSym("+"), []any{alSym("shl"), alSym("rb"), 1}, []any{alSym("shl"), alSym("w2"), 1}},
										},
										[]any{alSym("set!"), alSym("rreq"), []any{alSym("*"), alSym("rb"), 3}},
										[]any{alSym("set!"), alSym("preq"), []any{alSym("*"), alSym("rb"), 3}},
									},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("rb"), 0}, []any{alSym("ret"), alSym("dst")}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sb"), 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("rb"), 4}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("r_ov"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("dw"), alSym("rw")},
										[]any{
											alSym("or"),
											[]any{
												alSym("and"),
												[]any{alSym("u<"), alSym("roff"), alSym("doff")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("roff")}, alSym("rreq")},
											},
											[]any{
												alSym("and"),
												[]any{alSym("u<="), alSym("doff"), alSym("roff")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("roff"), alSym("doff")}, alSym("dreq")},
											},
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("p_ov"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("dw"), alSym("pw")},
										[]any{
											alSym("or"),
											[]any{
												alSym("and"),
												[]any{alSym("u<"), alSym("poff"), alSym("doff")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("poff")}, alSym("preq")},
											},
											[]any{
												alSym("and"),
												[]any{alSym("u<="), alSym("doff"), alSym("poff")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("poff"), alSym("doff")}, alSym("dreq")},
											},
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("in_p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("affine"), 0},
										[]any{alSym("!="), alSym("sb"), 2},
										[]any{alSym("=="), alSym("r_ov"), 0},
										[]any{alSym("=="), alSym("p_ov"), 0},
										[]any{
											alSym("=="),
											[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
											1,
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("in_p"), 0},
									alSym("dst"),
									[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
								},
							},
							[]any{
								alSym("dp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
							},
							[]any{
								alSym("rp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 11}, alSym("roff")},
							},
							[]any{
								alSym("pp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11}, alSym("poff")},
							},
							[]any{alSym("done"), alSym("i64"), 0},
						},
						[]any{
							alSym("impl"),
							[]any{alSym("wasm32"), []any{alSym("progn")}},
							[]any{alSym("windows"), []any{alSym("progn")}},
							[]any{alSym("aarch64"), []any{alSym("progn")}},
							[]any{
								alSym("portable"),
								[]any{
									alSym("let"),
									[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("fbm"),
													alSym("i64"),
													[]any{alSym("or"), alSym("flt"), []any{alSym("or"), []any{alSym("shl"), alSym("bpp"), 4}, 512}},
												},
												[]any{
													alSym("hd"),
													alSym("i64"),
													[]any{
														alSym("call"),
														"rt_r5_png_unfilter_hw",
														alSym("fbm"),
														alSym("dp"),
														alSym("rp"),
														alSym("pp"),
														alSym("rb"),
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("hd"), 0},
												[]any{alSym("set!"), alSym("done"), alSym("hd")},
											},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("=="), alSym("flt"), 10}, []any{alSym(">"), alSym("done"), 0}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("d2"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym(">"), []any{alSym("+"), alSym("done"), 2}, alSym("rb")},
											[]any{alSym("-"), alSym("rb"), 2},
											alSym("done"),
										},
									},
								},
								[]any{
									alSym("call-void"),
									"rt_w1r5_color_sw",
									alSym("flt"),
									alSym("bpp"),
									alSym("dp"),
									alSym("rp"),
									alSym("pp"),
									alSym("rb"),
									0,
									2,
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), []any{alSym("+"), alSym("d2"), 2}, alSym("rb")},
									[]any{
										alSym("call-void"),
										"rt_w1r5_color_sw",
										alSym("flt"),
										alSym("bpp"),
										alSym("dp"),
										alSym("rp"),
										alSym("pp"),
										alSym("rb"),
										[]any{alSym("+"), alSym("d2"), 2},
										alSym("rb"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("done"), alSym("rb")},
								[]any{
									alSym("call-void"),
									"rt_w1r5_color_sw",
									alSym("flt"),
									alSym("bpp"),
									alSym("dp"),
									alSym("rp"),
									alSym("pp"),
									alSym("rb"),
									alSym("done"),
									alSym("rb"),
								},
							},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// General color dispatcher (routes strip modes to their specialized *_ext routines, else color_row_ext).
// local
func xaAirRtW1r5ColorExtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_color_ext",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("flt_v")}, 80},
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("bpp_v")}, 88},
			},
			[]any{
				alSym("tailcall"),
				"rt_w1r5_color_strip420_ext",
				alSym("flt_v"),
				alSym("bpp_v"),
				alSym("dst"),
				alSym("doff_v"),
				alSym("raw"),
				alSym("roff_v"),
				alSym("prev"),
				alSym("poff_v"),
				alSym("rb_v"),
				alSym("affine"),
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("flt_v")}, 80},
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("bpp_v")}, 120},
			},
			[]any{
				alSym("tailcall"),
				"rt_w1r5_vp8_fancy_strip_ext",
				alSym("flt_v"),
				alSym("bpp_v"),
				alSym("dst"),
				alSym("doff_v"),
				alSym("raw"),
				alSym("roff_v"),
				alSym("prev"),
				alSym("poff_v"),
				alSym("rb_v"),
				alSym("affine"),
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("flt_v")}, 88},
				[]any{alSym("=="), []any{alSym("val->i64"), alSym("bpp_v")}, 88},
			},
			[]any{
				alSym("tailcall"),
				"rt_w1r5_color_strip_rgb420_ext",
				alSym("flt_v"),
				alSym("bpp_v"),
				alSym("dst"),
				alSym("doff_v"),
				alSym("raw"),
				alSym("roff_v"),
				alSym("prev"),
				alSym("poff_v"),
				alSym("rb_v"),
				alSym("affine"),
			},
		},
		[]any{
			alSym("tailcall"),
			"rt_w1r5_color_row_ext",
			alSym("flt_v"),
			alSym("bpp_v"),
			alSym("dst"),
			alSym("doff_v"),
			alSym("raw"),
			alSym("roff_v"),
			alSym("prev"),
			alSym("poff_v"),
			alSym("rb_v"),
			alSym("affine"),
		},
	}
}

// Checked DEFLATE fast-inflate entrypoint (flt 13): validates bounds/aliasing, clamps lim_bits/olen_lim, and calls HW.
// State layout at dst[out_cap..out_cap+40): five i64 words [bp, olen, lim_bits, olen_lim, ran_hw].
// local
func xaAirRtW1r5InflateExtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_inflate_ext",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("pw")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rtg"), alSym("i64"), []any{alSym("and"), alSym("rw"), 7}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("rtg"), 2},
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("rtg"), 5},
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
									248,
								},
								248,
							},
						},
					},
					[]any{alSym("tailcall"), "rt_err_type_val"},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("flt_v")},
								[]any{alSym("val->i64"), alSym("bpp_v")},
							},
							7,
						},
						0,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("doff_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("roff_v")},
									[]any{
										alSym("or"),
										[]any{alSym("val->i64"), alSym("poff_v")},
										[]any{alSym("val->i64"), alSym("rb_v")},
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
					alSym("let*"),
					[]any{
						[]any{
							alSym("bpp"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bpp_v")}, 3},
						},
						[]any{
							alSym("ocap"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
						},
						[]any{
							alSym("send"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("roff_v")}, 3},
						},
						[]any{
							alSym("poff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("poff_v")}, 3},
						},
						[]any{
							alSym("rb"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rb_v")}, 3},
						},
						[]any{
							alSym("dlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
						},
						[]any{
							alSym("plen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
						},
						[]any{
							alSym("rlen"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("rtg"), 2},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 6},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
							},
						},
						[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("bpp"), 0},
							[]any{alSym("!="), alSym("rb"), 0},
							[]any{alSym("u>"), alSym("ocap"), alSym("dlen")},
							[]any{alSym("u<"), []any{alSym("-"), alSym("dlen"), alSym("ocap")}, 40},
							[]any{alSym("u>"), alSym("send"), alSym("rlen")},
							[]any{alSym("u>"), alSym("poff"), alSym("plen")},
							[]any{alSym("u<"), []any{alSym("-"), alSym("plen"), alSym("poff")}, 16384},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sb"), 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("ocap"), 5}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("in_p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("affine"), 0},
										[]any{alSym("!="), alSym("sb"), 2},
										[]any{alSym("!="), alSym("dw"), alSym("pw")},
										[]any{
											alSym("or"),
											[]any{alSym("!="), alSym("rtg"), 5},
											[]any{alSym("!="), alSym("dw"), alSym("rw")},
										},
										[]any{
											alSym("=="),
											[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
											1,
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("in_p"), 0},
									alSym("dst"),
									[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
								},
							},
							[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}},
							[]any{
								alSym("rp"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("val->i64"), alSym("raw")},
									[]any{alSym("if"), []any{alSym("=="), alSym("rtg"), 2}, 14, 11},
								},
							},
							[]any{
								alSym("pp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11}, alSym("poff")},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("dp")},
							[]any{alSym("+"), alSym("ocap"), 32},
							0,
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("send"), 8},
								[]any{alSym(">="), alSym("ocap"), 288},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("bp"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dp")}, alSym("ocap")},
									},
									[]any{
										alSym("olen"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											[]any{alSym("+"), alSym("ocap"), 8},
										},
									},
									[]any{
										alSym("lb0"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											[]any{alSym("+"), alSym("ocap"), 16},
										},
									},
									[]any{
										alSym("ol0"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											[]any{alSym("+"), alSym("ocap"), 24},
										},
									},
									[]any{alSym("mlb"), alSym("i64"), []any{alSym("shl"), []any{alSym("-"), alSym("send"), 8}, 3}},
									[]any{alSym("mol"), alSym("i64"), []any{alSym("-"), alSym("ocap"), 288}},
									[]any{
										alSym("lb"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym(">"), alSym("lb0"), alSym("mlb")}, alSym("mlb"), alSym("lb0")},
									},
									[]any{
										alSym("ol"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym(">"), alSym("ol0"), alSym("mol")}, alSym("mol"), alSym("ol0")},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">="), alSym("bp"), 0},
										[]any{alSym(">="), alSym("olen"), 0},
										[]any{alSym(">="), alSym("lb"), 0},
										[]any{alSym(">="), alSym("ol"), 0},
										[]any{alSym("<="), alSym("bp"), alSym("lb")},
										[]any{alSym("<="), alSym("olen"), alSym("ol")},
									},
									[]any{
										alSym("impl"),
										[]any{alSym("wasm32"), []any{alSym("progn")}},
										[]any{alSym("windows"), []any{alSym("progn")}},
										[]any{
											alSym("aarch64"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
												[]any{
													alSym("progn"),
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("dp")},
														[]any{alSym("+"), alSym("ocap"), 16},
														alSym("lb"),
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("dp")},
														[]any{alSym("+"), alSym("ocap"), 24},
														alSym("ol"),
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("hd"),
																alSym("i64"),
																[]any{
																	alSym("call"),
																	"rt_r5_inflate_hw",
																	13,
																	alSym("dp"),
																	alSym("rp"),
																	alSym("pp"),
																	alSym("ocap"),
																},
															},
														},
														[]any{
															alSym("store"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), alSym("dp")},
															[]any{alSym("+"), alSym("ocap"), 32},
															alSym("hd"),
														},
													},
												},
											},
										},
										[]any{
											alSym("portable"),
											[]any{
												alSym("let"),
												[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
												[]any{
													alSym("if"),
													[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 12}, 0},
													[]any{
														alSym("progn"),
														[]any{
															alSym("store"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), alSym("dp")},
															[]any{alSym("+"), alSym("ocap"), 16},
															alSym("lb"),
														},
														[]any{
															alSym("store"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), alSym("dp")},
															[]any{alSym("+"), alSym("ocap"), 24},
															alSym("ol"),
														},
														[]any{
															alSym("let"),
															[]any{
																[]any{
																	alSym("hd"),
																	alSym("i64"),
																	[]any{
																		alSym("call"),
																		"rt_r5_png_unfilter_hw",
																		13,
																		alSym("dp"),
																		alSym("rp"),
																		alSym("pp"),
																		alSym("ocap"),
																	},
																},
															},
															[]any{
																alSym("store"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), alSym("dp")},
																[]any{alSym("+"), alSym("ocap"), 32},
																alSym("hd"),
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
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// Checked JPEG SWAR token bitstream emitter entrypoint (flt 14): emits toks[soff..soff+n) via 4 KiB htab into out.
// Writes emitted token count to out[56..59] (0 when HW unavailable or buffer needs growth); preserves all invariants.
// local
func xaAirRtW1r5JpegEmitExtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_jpeg_emit_ext",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("pw")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rtg"), alSym("i64"), []any{alSym("and"), alSym("rw"), 7}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("rtg"), 5},
						[]any{
							alSym("and"),
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
									248,
								},
								184,
							},
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
									248,
								},
								248,
							},
						},
					},
					[]any{alSym("tailcall"), "rt_err_type_val"},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("flt_v")},
								[]any{alSym("val->i64"), alSym("bpp_v")},
							},
							7,
						},
						0,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("doff_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("roff_v")},
									[]any{
										alSym("or"),
										[]any{alSym("val->i64"), alSym("poff_v")},
										[]any{alSym("val->i64"), alSym("rb_v")},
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
					alSym("let*"),
					[]any{
						[]any{
							alSym("bpp"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bpp_v")}, 3},
						},
						[]any{
							alSym("doff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
						},
						[]any{
							alSym("roff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("roff_v")}, 3},
						},
						[]any{
							alSym("poff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("poff_v")}, 3},
						},
						[]any{
							alSym("cnt"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rb_v")}, 3},
						},
						[]any{
							alSym("dlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
						},
						[]any{
							alSym("rlen"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
										248,
									},
									248,
								},
								[]any{
									alSym("shr"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
									2,
								},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
							},
						},
						[]any{
							alSym("plen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
						},
						[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("bpp"), 0},
							[]any{alSym("!="), alSym("doff"), 0},
							[]any{alSym("<"), alSym("dlen"), 64},
							[]any{alSym("<"), alSym("cnt"), 0},
							[]any{alSym("u>"), alSym("roff"), alSym("rlen")},
							[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("rlen"), alSym("roff")}},
							[]any{alSym("u>"), alSym("poff"), alSym("plen")},
							[]any{alSym("u<"), []any{alSym("-"), alSym("plen"), alSym("poff")}, 4096},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sb"), 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("cnt"), 4}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("in_p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("affine"), 0},
										[]any{alSym("!="), alSym("sb"), 2},
										[]any{alSym("!="), alSym("dw"), alSym("pw")},
										[]any{alSym("!="), alSym("dw"), alSym("rw")},
										[]any{
											alSym("=="),
											[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
											1,
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("in_p"), 0},
									alSym("dst"),
									[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
								},
							},
							[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}},
							[]any{
								alSym("rp"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 11},
									[]any{alSym("shl"), alSym("roff"), 2},
								},
							},
							[]any{
								alSym("pp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11}, alSym("poff")},
							},
							[]any{
								alSym("pos"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, 0},
								},
							},
							[]any{
								alSym("cap"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, 4},
								},
							},
							[]any{
								alSym("bc"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, 20},
								},
							},
							[]any{
								alSym("err"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, 24},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("dp")},
							56,
							[]any{alSym("trunc"), alSym("i32"), 0},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("hok"), alSym("i64"), 1}, []any{alSym("hi"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("hi"), 1024},
								[]any{
									alSym("if"),
									[]any{
										alSym("u>"),
										[]any{
											alSym("shr"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), alSym("pp")},
													[]any{alSym("shl"), alSym("hi"), 2},
												},
											},
											16,
										},
										16,
									},
									[]any{alSym("set!"), alSym("hok"), 0},
								},
								[]any{alSym("set!"), alSym("hi"), []any{alSym("+"), alSym("hi"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("hok"), 1},
									[]any{alSym(">"), alSym("cnt"), 0},
									[]any{alSym("=="), alSym("err"), 0},
									[]any{alSym("<="), alSym("cap"), alSym("dlen")},
									[]any{alSym(">="), alSym("pos"), 64},
									[]any{alSym("<="), alSym("pos"), alSym("cap")},
									[]any{alSym(">="), []any{alSym("-"), alSym("cap"), alSym("pos")}, 16},
									[]any{alSym("<="), alSym("bc"), 31},
								},
								[]any{
									alSym("impl"),
									[]any{alSym("wasm32"), []any{alSym("progn")}},
									[]any{alSym("windows"), []any{alSym("progn")}},
									[]any{alSym("aarch64"), []any{alSym("progn")}},
									[]any{
										alSym("portable"),
										[]any{
											alSym("let"),
											[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 12}, 0},
												[]any{
													alSym("call-void"),
													"rt_r5_png_unfilter_hw",
													14,
													alSym("dp"),
													alSym("rp"),
													alSym("pp"),
													alSym("cnt"),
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
			},
		},
	}
}

// Checked fused 1-pass MCU-row AVX2 FDCT + Quant + Direct Huffman encoder entrypoint (flt 15).
// mode (bpp): 0=Gray8 (n 8x8 blocks), 1=Y420 (n MCUs = 6*n blocks). Validates all quant/zz tables once per row.
// local
func xaAirRtW1r5JpegEncRowExtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_jpeg_enc_row_ext",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw_v"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("rtag"), alSym("i64"), []any{alSym("and"), alSym("rw"), 7}},
					[]any{
						alSym("rstr"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("rtag"), 2},
								[]any{
									alSym("=="),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -2},
										248,
									},
									16,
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
						[]any{alSym("=="), alSym("rstr"), 0},
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("rtag"), 5},
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
									248,
								},
								248,
							},
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("rw")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("pw_v"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw_v")}, -5},
								248,
							},
							248,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("pw_v")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("flt_v")},
								[]any{alSym("val->i64"), alSym("bpp_v")},
							},
							7,
						},
						0,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("doff_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("roff_v")},
									[]any{
										alSym("or"),
										[]any{alSym("val->i64"), alSym("poff_v")},
										[]any{alSym("val->i64"), alSym("rb_v")},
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
					alSym("let*"),
					[]any{
						[]any{
							alSym("mode"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bpp_v")}, 3},
						},
						[]any{
							alSym("stride"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
						},
						[]any{
							alSym("roff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("roff_v")}, 3},
						},
						[]any{
							alSym("poff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("poff_v")}, 3},
						},
						[]any{
							alSym("nmcu"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rb_v")}, 3},
						},
						[]any{
							alSym("dlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
						},
						[]any{
							alSym("rlen"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("rstr"), 0},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 6},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
							},
						},
						[]any{
							alSym("plen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw_v")}, 3},
						},
						[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("mode"), 0},
								[]any{alSym("!="), alSym("mode"), 1},
								[]any{alSym("!="), alSym("mode"), 4},
								[]any{alSym("!="), alSym("mode"), 5},
								[]any{alSym("!="), alSym("mode"), 11},
								[]any{alSym("!="), alSym("mode"), 15},
							},
							[]any{alSym("<"), alSym("dlen"), 64},
							[]any{alSym("<"), alSym("nmcu"), 0},
							[]any{alSym("<"), alSym("stride"), 8},
							[]any{alSym(">"), alSym("stride"), 1048576},
							[]any{alSym("<"), alSym("roff"), 0},
							[]any{alSym("u>"), alSym("roff"), alSym("rlen")},
							[]any{alSym("<"), alSym("poff"), 0},
							[]any{alSym(">"), alSym("poff"), 4096},
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("poff"), 0},
								[]any{alSym("!="), alSym("mode"), 0},
								[]any{alSym("!="), alSym("mode"), 11},
							},
							[]any{alSym("<"), alSym("plen"), 6144},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nrows"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym(">"), alSym("poff"), 0}, alSym("poff"), 1},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("mode"), 8}, 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("u>"), alSym("nmcu"), []any{alSym("udiv"), alSym("stride"), 48}},
									[]any{
										alSym("<"),
										[]any{alSym("-"), alSym("rlen"), alSym("roff")},
										[]any{alSym("*"), alSym("nrows"), []any{alSym("shl"), alSym("stride"), 4}},
									},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("mode"), 1}, 0},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u>"), alSym("nmcu"), []any{alSym("shr"), alSym("stride"), 3}},
										[]any{
											alSym("<"),
											[]any{alSym("-"), alSym("rlen"), alSym("roff")},
											[]any{alSym("*"), alSym("nrows"), []any{alSym("shl"), alSym("stride"), 3}},
										},
									},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("!="), []any{alSym("and"), alSym("stride"), 1}, 0},
										[]any{alSym("u>"), alSym("nmcu"), []any{alSym("shr"), alSym("stride"), 4}},
										[]any{
											alSym("<"),
											[]any{alSym("-"), alSym("rlen"), alSym("roff")},
											[]any{alSym("*"), alSym("stride"), 24},
										},
									},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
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
										alSym("*"),
										alSym("nrows"),
										[]any{
											alSym("*"),
											alSym("nmcu"),
											[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("mode"), 1}, 0}, 12, 2},
										},
									},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("in_p"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("affine"), 0},
											[]any{alSym("!="), alSym("sb"), 2},
											[]any{alSym("!="), alSym("dw"), alSym("rw")},
											[]any{alSym("!="), alSym("dw"), alSym("pw_v")},
											[]any{
												alSym("=="),
												[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
												1,
											},
										},
										1,
										0,
									},
								},
								[]any{
									alSym("out"),
									alSym("val"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("in_p"), 0},
										alSym("dst"),
										[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
									},
								},
								[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}},
								[]any{
									alSym("rp"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{alSym("val->i64"), alSym("raw")},
											[]any{alSym("if"), []any{alSym("!="), alSym("rstr"), 0}, 14, 11},
										},
										alSym("roff"),
									},
								},
								[]any{alSym("pp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11}},
								[]any{
									alSym("pos"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, 0},
									},
								},
								[]any{
									alSym("cap"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, 4},
									},
								},
								[]any{
									alSym("bc"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, 20},
									},
								},
								[]any{
									alSym("err"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, 24},
									},
								},
								[]any{
									alSym("is_opt"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("mode"), 4}, 0}, 1, 0},
								},
								[]any{
									alSym("min_pos"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("!="), alSym("is_opt"), 0}, 4160, 64},
								},
								[]any{
									alSym("min_rsv"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("!="), alSym("is_opt"), 0}, 1600, 3072},
								},
								[]any{
									alSym("row_step"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("mode"), 8}, 0},
										[]any{alSym("shl"), alSym("stride"), 4},
										[]any{alSym("shl"), alSym("stride"), 3},
									},
								},
								[]any{alSym("ok"), alSym("i64"), 1},
								[]any{alSym("k"), alSym("i64"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								56,
								[]any{alSym("trunc"), alSym("i32"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								60,
								[]any{alSym("trunc"), alSym("i32"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("k"), 64},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("zz"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("pp")},
													[]any{alSym("+"), 1536, alSym("k")},
												},
											},
										},
										[]any{
											alSym("nz"),
											alSym("i64"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("pp")},
													[]any{alSym("+"), 1600, alSym("k")},
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym(">"), alSym("zz"), 63}, []any{alSym(">"), alSym("nz"), 63}},
										[]any{alSym("set!"), alSym("ok"), 0},
									},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("is_opt"), 0},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("plen"), 18432},
									[]any{alSym("set!"), alSym("ok"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("k"), 0},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("k"), 1024},
											[]any{
												alSym("if"),
												[]any{
													alSym("u>"),
													[]any{
														alSym("shr"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i32"),
																[]any{alSym("i64->ptr"), alSym("pp")},
																[]any{alSym("+"), 2048, []any{alSym("shl"), alSym("k"), 2}},
															},
														},
														16,
													},
													16,
												},
												[]any{alSym("set!"), alSym("ok"), 0},
											},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
										},
										[]any{alSym("set!"), alSym("k"), 0},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("k"), 2048},
											[]any{
												alSym("if"),
												[]any{
													alSym("u>"),
													[]any{
														alSym("shr"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i32"),
																[]any{alSym("i64->ptr"), alSym("pp")},
																[]any{alSym("+"), 6144, []any{alSym("shl"), alSym("k"), 2}},
															},
														},
														16,
													},
													10,
												},
												[]any{alSym("set!"), alSym("ok"), 0},
											},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
										},
										[]any{alSym("set!"), alSym("k"), 0},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("k"), 512},
											[]any{
												alSym("if"),
												[]any{
													alSym("u>"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i32"),
															[]any{alSym("i64->ptr"), alSym("pp")},
															[]any{alSym("+"), 14340, []any{alSym("shl"), alSym("k"), 3}},
														},
													},
													26,
												},
												[]any{alSym("set!"), alSym("ok"), 0},
											},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
										},
										[]any{alSym("set!"), alSym("k"), 0},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("k"), 32},
											[]any{
												alSym("if"),
												[]any{
													alSym("u>"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i32"),
															[]any{alSym("i64->ptr"), alSym("pp")},
															[]any{alSym("+"), 1796, []any{alSym("shl"), alSym("k"), 3}},
														},
													},
													27,
												},
												[]any{alSym("set!"), alSym("ok"), 0},
											},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("ok"), 1},
									[]any{alSym(">"), alSym("nmcu"), 0},
									[]any{alSym("=="), alSym("err"), 0},
									[]any{alSym("<="), alSym("cap"), alSym("dlen")},
									[]any{alSym(">="), alSym("pos"), alSym("min_pos")},
									[]any{alSym("<="), alSym("pos"), alSym("cap")},
									[]any{alSym(">="), []any{alSym("-"), alSym("cap"), alSym("pos")}, alSym("min_rsv")},
									[]any{alSym("<="), alSym("bc"), 31},
								},
								[]any{
									alSym("impl"),
									[]any{alSym("wasm32"), []any{alSym("progn")}},
									[]any{alSym("windows"), []any{alSym("progn")}},
									[]any{
										alSym("aarch64"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
												[]any{
													alSym("or"),
													[]any{alSym("=="), alSym("mode"), 0},
													[]any{alSym("=="), alSym("mode"), 1},
													[]any{alSym("=="), alSym("mode"), 11},
												},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("fbm"),
														alSym("i64"),
														[]any{
															alSym("or"),
															15,
															[]any{
																alSym("or"),
																[]any{alSym("shl"), alSym("mode"), 4},
																[]any{alSym("shl"), alSym("stride"), 16},
															},
														},
													},
													[]any{alSym("ry"), alSym("i64"), 0},
												},
												[]any{
													alSym("while"),
													[]any{alSym("<"), alSym("ry"), alSym("nrows")},
													[]any{
														alSym("store"),
														alSym("i32"),
														[]any{alSym("i64->ptr"), alSym("dp")},
														56,
														[]any{alSym("trunc"), alSym("i32"), 0},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("cp"),
																alSym("i64"),
																[]any{
																	alSym("zext"),
																	alSym("i64"),
																	[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, 0},
																},
															},
															[]any{
																alSym("ce"),
																alSym("i64"),
																[]any{
																	alSym("zext"),
																	alSym("i64"),
																	[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, 24},
																},
															},
														},
														[]any{
															alSym("if"),
															[]any{
																alSym("or"),
																[]any{alSym("!="), alSym("ce"), 0},
																[]any{alSym("<"), []any{alSym("-"), alSym("cap"), alSym("cp")}, alSym("min_rsv")},
															},
															[]any{alSym("break")},
														},
													},
													[]any{
														alSym("call-void"),
														"rt_r5_jenc_hw",
														alSym("fbm"),
														alSym("dp"),
														[]any{alSym("+"), alSym("rp"), []any{alSym("*"), alSym("ry"), alSym("row_step")}},
														alSym("pp"),
														alSym("nmcu"),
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
																	[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, 24},
																},
																0,
															},
															[]any{
																alSym("<"),
																[]any{
																	alSym("zext"),
																	alSym("i64"),
																	[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, 56},
																},
																alSym("nmcu"),
															},
														},
														[]any{alSym("break")},
													},
													[]any{alSym("set!"), alSym("ry"), []any{alSym("+"), alSym("ry"), 1}},
												},
												[]any{
													alSym("store"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), alSym("dp")},
													60,
													[]any{alSym("trunc"), alSym("i32"), alSym("ry")},
												},
											},
										},
									},
									[]any{
										alSym("portable"),
										[]any{
											alSym("let"),
											[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("fbm"),
															alSym("i64"),
															[]any{
																alSym("or"),
																15,
																[]any{
																	alSym("or"),
																	[]any{alSym("shl"), alSym("mode"), 4},
																	[]any{alSym("shl"), alSym("stride"), 16},
																},
															},
														},
														[]any{alSym("ry"), alSym("i64"), 0},
													},
													[]any{
														alSym("while"),
														[]any{alSym("<"), alSym("ry"), alSym("nrows")},
														[]any{
															alSym("store"),
															alSym("i32"),
															[]any{alSym("i64->ptr"), alSym("dp")},
															56,
															[]any{alSym("trunc"), alSym("i32"), 0},
														},
														[]any{
															alSym("let"),
															[]any{
																[]any{
																	alSym("cp"),
																	alSym("i64"),
																	[]any{
																		alSym("zext"),
																		alSym("i64"),
																		[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, 0},
																	},
																},
																[]any{
																	alSym("ce"),
																	alSym("i64"),
																	[]any{
																		alSym("zext"),
																		alSym("i64"),
																		[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, 24},
																	},
																},
															},
															[]any{
																alSym("if"),
																[]any{
																	alSym("or"),
																	[]any{alSym("!="), alSym("ce"), 0},
																	[]any{alSym("<"), []any{alSym("-"), alSym("cap"), alSym("cp")}, alSym("min_rsv")},
																},
																[]any{alSym("break")},
															},
														},
														[]any{
															alSym("call-void"),
															"rt_r5_png_unfilter_hw",
															alSym("fbm"),
															alSym("dp"),
															[]any{alSym("+"), alSym("rp"), []any{alSym("*"), alSym("ry"), alSym("row_step")}},
															alSym("pp"),
															alSym("nmcu"),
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
																		[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, 24},
																	},
																	0,
																},
																[]any{
																	alSym("<"),
																	[]any{
																		alSym("zext"),
																		alSym("i64"),
																		[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, 56},
																	},
																	alSym("nmcu"),
																},
															},
															[]any{alSym("break")},
														},
														[]any{alSym("set!"), alSym("ry"), []any{alSym("+"), alSym("ry"), 1}},
													},
													[]any{
														alSym("store"),
														alSym("i32"),
														[]any{alSym("i64->ptr"), alSym("dp")},
														60,
														[]any{alSym("trunc"), alSym("i32"), alSym("ry")},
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
				},
			},
		},
	}
}

// Checked fused Baseline 4:2:0 JPEG Huffman + pure-VEX AVX2 IDCT MCU-row decoder (flt 16).
// Writes Y(16*pw) | Cb(8*cw) | Cr(8*cw) directly into dst[doff..] and updates 64B state at dst[poff..poff+64).
// Rolls back cleanly to exact MCU boundary on markers, EOF, invalid codes, or |c|>1023 so Alien fallback is bit-exact.
// local
func xaAirRtW1r5JpegDecExtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_jpeg_dec_ext",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw_v"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw_v"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw_v")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("pw_v")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rtg"), alSym("i64"), []any{alSym("and"), alSym("rw"), 7}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("rtg"), 2},
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("rtg"), 5},
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
									248,
								},
								248,
							},
						},
					},
					[]any{alSym("tailcall"), "rt_err_type_val"},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("flt_v")},
								[]any{alSym("val->i64"), alSym("bpp_v")},
							},
							7,
						},
						0,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("doff_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("roff_v")},
									[]any{
										alSym("or"),
										[]any{alSym("val->i64"), alSym("poff_v")},
										[]any{alSym("val->i64"), alSym("rb_v")},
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
					alSym("let*"),
					[]any{
						[]any{
							alSym("mode"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bpp_v")}, 3},
						},
						[]any{
							alSym("pw"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
						},
						[]any{
							alSym("send"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("roff_v")}, 3},
						},
						[]any{
							alSym("st_off"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("poff_v")}, 3},
						},
						[]any{
							alSym("nmcu"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rb_v")}, 3},
						},
						[]any{
							alSym("dlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
						},
						[]any{
							alSym("plen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw_v")}, 3},
						},
						[]any{
							alSym("rlen"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("rtg"), 2},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 6},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
							},
						},
						[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("mode"), 3},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("sh"), alSym("i64"), []any{alSym("-"), 4, alSym("mode")}},
							[]any{alSym("ms"), alSym("i64"), []any{alSym("shl"), 1, alSym("sh")}},
							[]any{
								alSym("min_st"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("mode"), 0},
									[]any{alSym("*"), alSym("pw"), 24},
									[]any{alSym("*"), alSym("pw"), []any{alSym("*"), 3, alSym("ms")}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("pw"), alSym("ms")},
								[]any{alSym(">"), alSym("pw"), 1048576},
								[]any{alSym("!="), []any{alSym("and"), alSym("pw"), []any{alSym("-"), alSym("ms"), 1}}, 0},
								[]any{alSym("<"), alSym("nmcu"), 0},
								[]any{alSym("u>"), alSym("nmcu"), []any{alSym("shr"), alSym("pw"), alSym("sh")}},
								[]any{alSym("u>"), alSym("send"), alSym("rlen")},
								[]any{alSym("u>"), alSym("st_off"), alSym("dlen")},
								[]any{alSym("u<"), []any{alSym("-"), alSym("dlen"), alSym("st_off")}, 64},
								[]any{alSym("<"), alSym("st_off"), alSym("min_st")},
								[]any{alSym("<"), alSym("plen"), 19456},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sb"), 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("*"), alSym("nmcu"), 12}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("in_p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("affine"), 0},
										[]any{alSym("!="), alSym("sb"), 2},
										[]any{alSym("!="), alSym("dw"), alSym("pw_v")},
										[]any{
											alSym("or"),
											[]any{alSym("!="), alSym("rtg"), 5},
											[]any{alSym("!="), alSym("dw"), alSym("rw")},
										},
										[]any{
											alSym("=="),
											[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
											1,
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("in_p"), 0},
									alSym("dst"),
									[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
								},
							},
							[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}},
							[]any{
								alSym("rp"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("val->i64"), alSym("raw")},
									[]any{alSym("if"), []any{alSym("=="), alSym("rtg"), 2}, 14, 11},
								},
							},
							[]any{alSym("pp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11}},
							[]any{
								alSym("pos"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dp")}, alSym("st_off")},
							},
							[]any{
								alSym("bc"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("dp")},
									[]any{alSym("+"), alSym("st_off"), 16},
								},
							},
							[]any{alSym("ok"), alSym("i64"), 1},
							[]any{alSym("k"), alSym("i64"), 0},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("dp")},
							[]any{alSym("+"), alSym("st_off"), 48},
							0,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("dp")},
							[]any{alSym("+"), alSym("st_off"), 56},
							0,
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), 128},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("bo"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), alSym("pp")},
													[]any{alSym("+"), 16384, []any{alSym("shl"), alSym("k"), 2}},
												},
											},
											65535,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym(">"), alSym("bo"), 126},
										[]any{alSym("!="), []any{alSym("and"), alSym("bo"), 1}, 0},
									},
									[]any{alSym("set!"), alSym("ok"), 0},
								},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("ok"), 1},
								[]any{alSym(">"), alSym("nmcu"), 0},
								[]any{alSym(">="), alSym("pos"), 0},
								[]any{alSym("<="), alSym("pos"), alSym("send")},
								[]any{alSym(">="), alSym("bc"), 0},
								[]any{alSym("<="), alSym("bc"), 63},
							},
							[]any{
								alSym("impl"),
								[]any{alSym("wasm32"), []any{alSym("progn")}},
								[]any{alSym("windows"), []any{alSym("progn")}},
								[]any{
									alSym("aarch64"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("dp")},
												[]any{alSym("+"), alSym("st_off"), 56},
												alSym("send"),
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("fbm"),
														alSym("i64"),
														[]any{
															alSym("or"),
															15,
															[]any{
																alSym("or"),
																32,
																[]any{
																	alSym("or"),
																	[]any{alSym("shl"), alSym("mode"), 12},
																	[]any{alSym("or"), []any{alSym("shl"), alSym("pw"), 16}, []any{alSym("shl"), alSym("nmcu"), 40}},
																},
															},
														},
													},
												},
												[]any{
													alSym("call-void"),
													"rt_r5_jdec_hw",
													alSym("fbm"),
													alSym("dp"),
													alSym("rp"),
													alSym("pp"),
													alSym("st_off"),
												},
											},
										},
									},
								},
								[]any{
									alSym("portable"),
									[]any{
										alSym("let"),
										[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("dp")},
													[]any{alSym("+"), alSym("st_off"), 56},
													alSym("send"),
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("fbm"),
															alSym("i64"),
															[]any{
																alSym("or"),
																15,
																[]any{
																	alSym("or"),
																	32,
																	[]any{
																		alSym("or"),
																		[]any{alSym("shl"), alSym("mode"), 12},
																		[]any{alSym("or"), []any{alSym("shl"), alSym("pw"), 16}, []any{alSym("shl"), alSym("nmcu"), 40}},
																	},
																},
															},
														},
													},
													[]any{
														alSym("call-void"),
														"rt_r5_png_unfilter_hw",
														alSym("fbm"),
														alSym("dp"),
														alSym("rp"),
														alSym("pp"),
														alSym("st_off"),
													},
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
			},
		},
	}
}

// Checked R5 VP8L whole-image zero-copy pixel-stream decoder entrypoint (flt=17):
// dst=pix_u8 (!u8-vec, pixels|cc|80B state at doff), raw=s (str), roff=send, prev=all_vtabs (u8-vec), poff=vtabs_off.
// local
func xaAirRtW1r5Vp8lDecExtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_vp8l_dec_ext",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("pw")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 2},
				[]any{alSym("tailcall"), "rt_err_type_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("bpp_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("doff_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("roff_v")},
									[]any{alSym("val->i64"), alSym("poff_v")},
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
				alSym("let*"),
				[]any{
					[]any{
						alSym("st_off"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("send"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("roff_v")}, 3},
					},
					[]any{
						alSym("vtabs_off"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("poff_v")}, 3},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("rlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 6},
					},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("dlen"), 80},
						[]any{alSym("u>"), alSym("st_off"), []any{alSym("-"), alSym("dlen"), 80}},
						[]any{alSym("<"), alSym("send"), 16},
						[]any{alSym("u>"), alSym("send"), alSym("rlen")},
						[]any{alSym("u>"), alSym("send"), 134217728},
						[]any{alSym("<"), alSym("plen"), 128},
						[]any{alSym("u>"), alSym("vtabs_off"), alSym("plen")},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", 32},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("in_p"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("affine"), 0},
									[]any{alSym("!="), alSym("sb"), 2},
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
										1,
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("in_p"), 0},
								alSym("dst"),
								[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
							},
						},
						[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}},
						[]any{alSym("rp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 14}},
						[]any{alSym("pp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11}},
						[]any{
							alSym("p0"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dp")}, alSym("st_off")},
						},
						[]any{
							alSym("i0"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("st_off"), 8},
							},
						},
						[]any{
							alSym("x0"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("st_off"), 16},
							},
						},
						[]any{
							alSym("y0"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("st_off"), 24},
							},
						},
						[]any{
							alSym("n0"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("st_off"), 32},
							},
						},
						[]any{
							alSym("cb0"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("st_off"), 40},
							},
						},
						[]any{
							alSym("w0"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("st_off"), 48},
							},
						},
						[]any{
							alSym("sh0"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("st_off"), 56},
							},
						},
						[]any{
							alSym("str0"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("st_off"), 64},
							},
						},
						[]any{
							alSym("cnt"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pp")}, 120},
							},
						},
						[]any{
							alSym("moff"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pp")}, 124},
							},
						},
						[]any{
							alSym("cc_sz"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym(">"), alSym("cb0"), 0}, []any{alSym("shl"), 1, alSym("cb0")}, 0},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("dp")},
						[]any{alSym("+"), alSym("st_off"), 72},
						0,
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("cnt"), 1},
							[]any{alSym("u>"), alSym("cnt"), 512},
							[]any{alSym("u>"), alSym("cb0"), 11},
							[]any{alSym("u>"), alSym("n0"), 16777216},
							[]any{alSym("<"), alSym("w0"), 1},
							[]any{alSym("u>"), alSym("w0"), 16384},
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("sh0"), 0},
								[]any{alSym("or"), []any{alSym("<"), alSym("sh0"), 2}, []any{alSym("u>"), alSym("sh0"), 9}},
							},
							[]any{
								alSym("u>"),
								[]any{alSym("+"), alSym("n0"), alSym("cc_sz")},
								[]any{alSym("shr"), alSym("st_off"), 2},
							},
							[]any{alSym("u>"), alSym("i0"), alSym("n0")},
							[]any{alSym("u>="), alSym("x0"), alSym("w0")},
							[]any{alSym("<"), alSym("y0"), 0},
							[]any{alSym("u>"), alSym("y0"), []any{alSym("udiv"), alSym("n0"), alSym("w0")}},
							[]any{
								alSym("!="),
								[]any{alSym("+"), []any{alSym("*"), alSym("y0"), alSym("w0")}, alSym("x0")},
								alSym("i0"),
							},
							[]any{alSym("<"), alSym("p0"), 0},
							[]any{alSym("u>"), alSym("p0"), []any{alSym("shl"), []any{alSym("-"), alSym("send"), 16}, 3}},
							[]any{alSym("!="), alSym("moff"), []any{alSym("+"), 128, []any{alSym("shl"), alSym("cnt"), 3}}},
							[]any{alSym("u>"), alSym("moff"), alSym("vtabs_off")},
							[]any{
								alSym("u>"),
								[]any{alSym("*"), alSym("cnt"), 20480},
								[]any{alSym("-"), alSym("plen"), alSym("vtabs_off")},
							},
						},
						[]any{alSym("ret"), alSym("out")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("sh0"), 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("h0"), alSym("i64"), []any{alSym("udiv"), alSym("n0"), alSym("w0")}},
								[]any{
									alSym("ew"),
									alSym("i64"),
									[]any{
										alSym("shr"),
										[]any{alSym("+"), alSym("w0"), []any{alSym("-"), []any{alSym("shl"), 1, alSym("sh0")}, 1}},
										alSym("sh0"),
									},
								},
								[]any{
									alSym("eh"),
									alSym("i64"),
									[]any{
										alSym("shr"),
										[]any{alSym("+"), alSym("h0"), []any{alSym("-"), []any{alSym("shl"), 1, alSym("sh0")}, 1}},
										alSym("sh0"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("str0"), alSym("ew")},
									[]any{alSym("!="), []any{alSym("*"), alSym("h0"), alSym("w0")}, alSym("n0")},
									[]any{
										alSym("u>"),
										[]any{alSym("shl"), []any{alSym("*"), alSym("ew"), alSym("eh")}, 2},
										[]any{alSym("-"), alSym("vtabs_off"), alSym("moff")},
									},
								},
								[]any{alSym("ret"), alSym("out")},
							},
						},
					},
					[]any{
						alSym("impl"),
						[]any{alSym("wasm32"), []any{alSym("progn")}},
						[]any{alSym("windows"), []any{alSym("progn")}},
						[]any{alSym("aarch64"), []any{alSym("progn")}},
						[]any{
							alSym("portable"),
							[]any{
								alSym("let"),
								[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 12}, 0},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("sec_off"),
												alSym("i64"),
												[]any{alSym("+"), alSym("vtabs_off"), []any{alSym("*"), alSym("cnt"), 20480}},
											},
											[]any{
												alSym("sec_len"),
												alSym("i64"),
												[]any{alSym("shr"), []any{alSym("-"), alSym("plen"), alSym("sec_off")}, 2},
											},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											[]any{alSym("+"), alSym("st_off"), 72},
											[]any{alSym("or"), alSym("vtabs_off"), []any{alSym("shl"), alSym("sec_len"), 32}},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("fbm"),
													alSym("i64"),
													[]any{alSym("or"), 15, []any{alSym("or"), 48, []any{alSym("shl"), alSym("send"), 8}}},
												},
											},
											[]any{
												alSym("call-void"),
												"rt_r5_png_unfilter_hw",
												alSym("fbm"),
												alSym("dp"),
												alSym("rp"),
												alSym("pp"),
												alSym("st_off"),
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
		},
	}
}

// Checked in-place VP8L inverse transform on !u8-vec (flt=18, bpp=op 0..14): reuses rt_r5_vp8l_xform_hw directly.
// dst=!u8-vec (4B/px), doff=px_off, prev=u8-vec or i32-vec (4B/px), poff=px_off, rb=px_count.
// local
func xaAirRtW1r5Vp8lXformU8Routine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_vp8l_xform_u8_ext",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rtg"), alSym("i64"), []any{alSym("and"), alSym("rw"), 7}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("rtg"), 5},
						[]any{
							alSym("and"),
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
									248,
								},
								184,
							},
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
									248,
								},
								248,
							},
						},
					},
					[]any{alSym("tailcall"), "rt_err_type_val"},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("bpp_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("doff_v")},
									[]any{
										alSym("or"),
										[]any{alSym("val->i64"), alSym("roff_v")},
										[]any{alSym("val->i64"), alSym("rb_v")},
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
					alSym("let*"),
					[]any{
						[]any{
							alSym("op"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bpp_v")}, 3},
						},
						[]any{
							alSym("doff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
						},
						[]any{
							alSym("poff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("roff_v")}, 3},
						},
						[]any{
							alSym("px"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rb_v")}, 3},
						},
						[]any{
							alSym("dlen"),
							alSym("i64"),
							[]any{
								alSym("shr"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
								2,
							},
						},
						[]any{
							alSym("plen"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
										248,
									},
									248,
								},
								[]any{
									alSym("shr"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
									2,
								},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
							},
						},
						[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("op"), 14},
							[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
							[]any{alSym("u>"), alSym("px"), []any{alSym("-"), alSym("dlen"), alSym("doff")}},
							[]any{alSym("u>"), alSym("poff"), alSym("plen")},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("px"), 0}, []any{alSym("ret"), alSym("dst")}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rd_l"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("op"), 1},
										[]any{alSym("=="), alSym("op"), 5},
										[]any{alSym("=="), alSym("op"), 6},
										[]any{alSym("=="), alSym("op"), 7},
										[]any{alSym("=="), alSym("op"), 10},
										[]any{alSym("=="), alSym("op"), 11},
										[]any{alSym("=="), alSym("op"), 12},
										[]any{alSym("=="), alSym("op"), 13},
									},
									1,
									0,
								},
							},
							[]any{alSym("pspan"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("rd_l"), 0}, []any{alSym("<"), alSym("doff"), 1}},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("op"), 14},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("u>="), alSym("poff"), alSym("plen")},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
								[]any{alSym("set!"), alSym("pspan"), 1},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("op"), 4}, []any{alSym("=="), alSym("op"), 6}},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("u>"), alSym("px"), []any{alSym("-"), alSym("plen"), alSym("poff")}},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
									[]any{alSym("set!"), alSym("pspan"), alSym("px")},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("op"), 2},
										[]any{alSym("=="), alSym("op"), 7},
										[]any{alSym("=="), alSym("op"), 8},
										[]any{alSym("=="), alSym("op"), 11},
										[]any{alSym("=="), alSym("op"), 12},
										[]any{alSym("=="), alSym("op"), 13},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("u>="), alSym("poff"), alSym("plen")},
												[]any{
													alSym("u>"),
													alSym("px"),
													[]any{alSym("-"), []any{alSym("-"), alSym("plen"), alSym("poff")}, 1},
												},
											},
											[]any{alSym("tailcall"), "rt_prim_oob_val"},
										},
										[]any{alSym("set!"), alSym("pspan"), []any{alSym("+"), alSym("px"), 1}},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("op"), 3},
											[]any{alSym("=="), alSym("op"), 5},
											[]any{alSym("=="), alSym("op"), 9},
											[]any{alSym("=="), alSym("op"), 10},
										},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("<"), alSym("plen"), 2},
													[]any{alSym("u>"), alSym("poff"), []any{alSym("-"), alSym("plen"), 2}},
													[]any{
														alSym("u>"),
														alSym("px"),
														[]any{alSym("-"), []any{alSym("-"), alSym("plen"), 2}, alSym("poff")},
													},
												},
												[]any{alSym("tailcall"), "rt_prim_oob_val"},
											},
											[]any{alSym("set!"), alSym("pspan"), []any{alSym("+"), alSym("px"), 2}},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sb"), 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{alSym("+"), 1, []any{alSym("shr"), alSym("px"), 4}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("p_ov"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym(">"), alSym("pspan"), 0},
											[]any{alSym("=="), alSym("dw"), alSym("rw")},
											[]any{
												alSym("or"),
												[]any{
													alSym("and"),
													[]any{alSym("u<"), alSym("poff"), alSym("doff")},
													[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("poff")}, alSym("pspan")},
												},
												[]any{
													alSym("and"),
													[]any{alSym("u<="), alSym("doff"), alSym("poff")},
													[]any{alSym("u<"), []any{alSym("-"), alSym("poff"), alSym("doff")}, alSym("px")},
												},
											},
										},
										1,
										0,
									},
								},
								[]any{
									alSym("in_p"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("affine"), 0},
											[]any{alSym("!="), alSym("sb"), 2},
											[]any{alSym("=="), alSym("p_ov"), 0},
											[]any{
												alSym("=="),
												[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
												1,
											},
										},
										1,
										0,
									},
								},
								[]any{
									alSym("out"),
									alSym("val"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("in_p"), 0},
										alSym("dst"),
										[]any{
											alSym("call"),
											"rt_w1f_clone_u8v",
											alSym("dst"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
											alSym("sb"),
										},
									},
								},
								[]any{
									alSym("dp"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11},
										[]any{alSym("shl"), alSym("doff"), 2},
									},
								},
								[]any{
									alSym("pp"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 11},
										[]any{alSym("shl"), alSym("poff"), 2},
									},
								},
								[]any{alSym("done"), alSym("i64"), 0},
							},
							[]any{
								alSym("impl"),
								[]any{alSym("wasm32"), []any{alSym("progn")}},
								[]any{alSym("windows"), []any{alSym("progn")}},
								[]any{
									alSym("aarch64"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("hd"),
													alSym("i64"),
													[]any{
														alSym("call"),
														"rt_r5_vp8l_xform_hw",
														[]any{alSym("or"), alSym("op"), 256},
														alSym("dp"),
														alSym("pp"),
														alSym("px"),
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("hd"), 0},
												[]any{alSym("set!"), alSym("done"), alSym("hd")},
											},
										},
									},
								},
								[]any{
									alSym("portable"),
									[]any{
										alSym("let"),
										[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 12}, 0},
											[]any{
												alSym("let*"),
												[]any{
													[]any{
														alSym("hm"),
														alSym("i64"),
														[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0}, 2, 1},
													},
													[]any{
														alSym("hd"),
														alSym("i64"),
														[]any{
															alSym("call"),
															"rt_r5_vp8l_xform_hw",
															[]any{alSym("or"), alSym("op"), []any{alSym("shl"), alSym("hm"), 8}},
															alSym("dp"),
															alSym("pp"),
															alSym("px"),
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym(">"), alSym("hd"), 0},
													[]any{alSym("set!"), alSym("done"), alSym("hd")},
												},
											},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("done"), alSym("px")},
								[]any{
									alSym("call-void"),
									"rt_w1r5_vp8l_xform_sw",
									alSym("op"),
									[]any{alSym("+"), alSym("dp"), []any{alSym("shl"), alSym("done"), 2}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("op"), 14},
										alSym("pp"),
										[]any{alSym("+"), alSym("pp"), []any{alSym("shl"), alSym("done"), 2}},
									},
									[]any{alSym("-"), alSym("px"), alSym("done")},
								},
							},
							[]any{alSym("ret"), alSym("out")},
						},
					},
				},
			},
		},
	}
}

// Progressive 4:2:0 interleaved DC First/Refine helper (flt 19 mode 3).
// local
func xaAirRtW1r5JpegProgDcRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_jpeg_prog_dc",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff"), alSym("i64")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff"), alSym("i64")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff"), alSym("i64")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 2},
				[]any{alSym("tailcall"), "rt_err_type_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("rlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 6},
					},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("dlen"), 64},
						[]any{alSym("u>"), alSym("doff"), []any{alSym("-"), alSym("dlen"), 64}},
						[]any{alSym("<"), alSym("roff"), 0},
						[]any{alSym("u>"), alSym("roff"), alSym("rlen")},
						[]any{alSym("u>"), alSym("roff"), 134217728},
						[]any{alSym("!="), alSym("poff"), 0},
						[]any{alSym("<"), alSym("plen"), 9216},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", 64},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("in_p"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("affine"), 0},
									[]any{alSym("!="), alSym("sb"), 2},
									[]any{alSym("!="), alSym("dw"), alSym("pw")},
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
										1,
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("in_p"), 0},
								alSym("dst"),
								[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
							},
						},
						[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}},
						[]any{alSym("rp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 14}},
						[]any{alSym("pp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11}},
						[]any{
							alSym("pos0"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dp")}, alSym("doff")},
						},
						[]any{
							alSym("al0"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("doff"), 16},
							},
						},
						[]any{
							alSym("gm"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("doff"), 24},
							},
						},
						[]any{alSym("mc"), alSym("i64"), []any{alSym("and"), alSym("gm"), 65535}},
						[]any{
							alSym("mr"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("shr"), alSym("gm"), 16}, 65535},
						},
						[]any{
							alSym("bw0"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("shr"), alSym("gm"), 32}, 65535},
						},
						[]any{
							alSym("bw1"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("shr"), alSym("gm"), 48}, 65535},
						},
						[]any{
							alSym("off1"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("doff"), 32},
							},
						},
						[]any{
							alSym("off2"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("doff"), 40},
							},
						},
						[]any{
							alSym("ny_b"),
							alSym("i64"),
							[]any{alSym("shl"), []any{alSym("*"), []any{alSym("*"), alSym("mr"), 2}, alSym("bw0")}, 1},
						},
						[]any{
							alSym("nc_b"),
							alSym("i64"),
							[]any{alSym("shl"), []any{alSym("*"), alSym("mr"), alSym("bw1")}, 1},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("dp")},
						[]any{alSym("+"), alSym("doff"), 56},
						0,
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym(">="), alSym("pos0"), 0},
							[]any{alSym("<="), alSym("pos0"), alSym("roff")},
							[]any{alSym(">="), alSym("al0"), 0},
							[]any{alSym("<="), alSym("al0"), 13},
							[]any{alSym(">="), alSym("mc"), 1},
							[]any{alSym(">="), alSym("mr"), 1},
							[]any{alSym(">="), alSym("bw0"), []any{alSym("shl"), alSym("mc"), 1}},
							[]any{alSym(">="), alSym("bw1"), alSym("mc")},
							[]any{alSym("u<="), alSym("ny_b"), alSym("off1")},
							[]any{alSym("u<="), alSym("off1"), alSym("off2")},
							[]any{alSym("u<="), alSym("nc_b"), []any{alSym("-"), alSym("off2"), alSym("off1")}},
							[]any{alSym("u<="), alSym("off2"), alSym("doff")},
							[]any{alSym("u<="), alSym("nc_b"), []any{alSym("-"), alSym("doff"), alSym("off2")}},
						},
						[]any{
							alSym("impl"),
							[]any{alSym("wasm32"), []any{alSym("progn")}},
							[]any{alSym("windows"), []any{alSym("progn")}},
							[]any{alSym("aarch64"), []any{alSym("progn")}},
							[]any{
								alSym("portable"),
								[]any{
									alSym("let"),
									[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 12}, 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("dp")},
												[]any{alSym("+"), alSym("doff"), 56},
												alSym("roff"),
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("fbm"), alSym("i64"), []any{alSym("or"), 15, []any{alSym("shl"), 9, 4}}}},
												[]any{
													alSym("call-void"),
													"rt_r5_png_unfilter_hw",
													alSym("fbm"),
													alSym("dp"),
													alSym("rp"),
													alSym("pp"),
													alSym("doff"),
												},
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
		},
	}
}

// Progressive DC scatter helper (flt 19 mode 4): scatters s16[rb] from raw[roff..] into dst[0,128,...].
// local
func xaAirRtW1r5JpegProgDcScRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_jpeg_prog_dc_sc",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff"), alSym("i64")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff"), alSym("i64")},
			[]any{alSym("poff"), alSym("i64")},
			[]any{alSym("rb"), alSym("i64")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_err_type_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("rlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("doff"), 0},
						[]any{alSym("<"), alSym("rb"), 0},
						[]any{alSym("u>"), alSym("rb"), 1048576},
						[]any{alSym("u>"), alSym("roff"), alSym("rlen")},
						[]any{
							alSym("u>"),
							[]any{alSym("shl"), alSym("rb"), 1},
							[]any{alSym("-"), alSym("rlen"), alSym("roff")},
						},
						[]any{alSym("u>"), []any{alSym("shl"), alSym("rb"), 7}, alSym("dlen")},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), 1, []any{alSym("shr"), alSym("rb"), 6}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("in_p"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("affine"), 0},
									[]any{alSym("!="), alSym("sb"), 2},
									[]any{alSym("!="), alSym("dw"), alSym("rw")},
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
										1,
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("in_p"), 0},
								alSym("dst"),
								[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
							},
						},
						[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}},
						[]any{
							alSym("rp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 11}, alSym("roff")},
						},
						[]any{alSym("k"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("poff"), 0},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("rb")},
							[]any{
								alSym("store"),
								alSym("i16"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("shl"), alSym("k"), 7},
								[]any{
									alSym("load"),
									alSym("i16"),
									[]any{alSym("i64->ptr"), alSym("rp")},
									[]any{alSym("shl"), alSym("k"), 1},
								},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("rb")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("o"), alSym("i64"), []any{alSym("shl"), alSym("k"), 7}},
									[]any{
										alSym("cur"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("dp")}, alSym("o")},
										},
									},
									[]any{
										alSym("add"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i16"),
												[]any{alSym("i64->ptr"), alSym("rp")},
												[]any{alSym("shl"), alSym("k"), 1},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("add"), 0},
									[]any{
										alSym("store"),
										alSym("i16"),
										[]any{alSym("i64->ptr"), alSym("dp")},
										alSym("o"),
										[]any{alSym("trunc"), alSym("i16"), []any{alSym("or"), alSym("cur"), alSym("add")}},
									},
								},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
	}
}

// Progressive s16 dequant range checker helper (flt 19 mode 5): verifies -1024 <= c*q <= 1023 on all non-DC-only blocks in AVX2!
// local
func xaAirRtW1r5JpegProgSafeRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_jpeg_prog_safe",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("nblks"), alSym("i64")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_err_type_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("rlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
					},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("dlen"), 8},
						[]any{alSym("<"), alSym("plen"), 128},
						[]any{alSym("<"), alSym("nblks"), 0},
						[]any{alSym("u>"), alSym("nblks"), 1048576},
						[]any{alSym("u>"), []any{alSym("shl"), alSym("nblks"), 7}, alSym("rlen")},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), 1, []any{alSym("shr"), alSym("nblks"), 5}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("in_p"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("affine"), 0},
									[]any{alSym("!="), alSym("sb"), 2},
									[]any{alSym("!="), alSym("dw"), alSym("rw")},
									[]any{alSym("!="), alSym("dw"), alSym("pw")},
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
										1,
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("in_p"), 0},
								alSym("dst"),
								[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
							},
						},
						[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}},
						[]any{alSym("rp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 11}},
						[]any{alSym("pp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11}},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), alSym("dp")},
						0,
						[]any{alSym("trunc"), alSym("i8"), 0},
					},
					[]any{
						alSym("impl"),
						[]any{alSym("wasm32"), []any{alSym("progn")}},
						[]any{alSym("windows"), []any{alSym("progn")}},
						[]any{alSym("aarch64"), []any{alSym("progn")}},
						[]any{
							alSym("portable"),
							[]any{
								alSym("let"),
								[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0},
									[]any{
										alSym("call-void"),
										"rt_r5_png_unfilter_hw",
										[]any{alSym("or"), 15, []any{alSym("shl"), 10, 4}},
										alSym("dp"),
										alSym("rp"),
										alSym("pp"),
										alSym("nblks"),
									},
								},
							},
						},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
	}
}

// Checked R5 Progressive JPEG AC First (mode 0), AC Refine (mode 1), Strip IDCT (mode 2), DC (mode 3/4), SafeChk (mode 5) (flt 19).
// local
func xaAirRtW1r5JpegProgExtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_jpeg_prog_ext",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("pw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("bpp_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("doff_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("roff_v")},
									[]any{
										alSym("or"),
										[]any{alSym("val->i64"), alSym("poff_v")},
										[]any{alSym("val->i64"), alSym("rb_v")},
									},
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
				alSym("let*"),
				[]any{
					[]any{
						alSym("mode"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bpp_v")}, 3},
					},
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("roff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("roff_v")}, 3},
					},
					[]any{
						alSym("poff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("poff_v")}, 3},
					},
					[]any{
						alSym("rb"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rb_v")}, 3},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("mode"), 5},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("mode"), 5},
					[]any{
						alSym("tailcall"),
						"rt_w1r5_jpeg_prog_safe",
						alSym("dst"),
						alSym("raw"),
						alSym("prev"),
						alSym("rb"),
						alSym("affine"),
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("mode"), 3},
					[]any{
						alSym("tailcall"),
						"rt_w1r5_jpeg_prog_dc",
						alSym("dst"),
						alSym("doff"),
						alSym("raw"),
						alSym("roff"),
						alSym("prev"),
						alSym("poff"),
						alSym("affine"),
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("mode"), 4},
					[]any{
						alSym("tailcall"),
						"rt_w1r5_jpeg_prog_dc_sc",
						alSym("dst"),
						alSym("doff"),
						alSym("raw"),
						alSym("roff"),
						alSym("poff"),
						alSym("rb"),
						alSym("affine"),
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("mode"), 2},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("rtg"), alSym("i64"), []any{alSym("and"), alSym("rw"), 7}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), alSym("rtg"), 5},
								[]any{
									alSym("and"),
									[]any{
										alSym("!="),
										[]any{
											alSym("and"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
											248,
										},
										248,
									},
									[]any{
										alSym("!="),
										[]any{
											alSym("and"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
											248,
										},
										184,
									},
								},
							},
							[]any{alSym("tailcall"), "rt_err_type_val"},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("rbytes"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{
												alSym("and"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
												248,
											},
											248,
										},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
										[]any{
											alSym("shl"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
											2,
										},
									},
								},
								[]any{alSym("bw"), alSym("i64"), alSym("doff")},
								[]any{alSym("by0"), alSym("i64"), alSym("roff")},
								[]any{alSym("nrows"), alSym("i64"), alSym("rb")},
								[]any{alSym("dst_off"), alSym("i64"), alSym("poff")},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("bw"), 1},
									[]any{alSym("u>"), alSym("bw"), 4096},
									[]any{alSym("<"), alSym("nrows"), 1},
									[]any{alSym("u>"), alSym("nrows"), 4096},
									[]any{alSym("<"), alSym("by0"), 0},
									[]any{alSym("u>"), alSym("by0"), 65536},
									[]any{alSym("<"), alSym("plen"), 192},
									[]any{alSym("<"), alSym("dst_off"), 0},
									[]any{alSym("u>"), alSym("dst_off"), alSym("dlen")},
									[]any{
										alSym("u>"),
										[]any{alSym("*"), []any{alSym("*"), alSym("bw"), alSym("nrows")}, 64},
										[]any{alSym("-"), alSym("dlen"), alSym("dst_off")},
									},
									[]any{
										alSym("u>"),
										[]any{
											alSym("*"),
											[]any{alSym("*"), []any{alSym("+"), alSym("by0"), alSym("nrows")}, alSym("bw")},
											128,
										},
										alSym("rbytes"),
									},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("k"), alSym("i64"), 0}, []any{alSym("ok"), alSym("i64"), 1}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), 64},
									[]any{
										alSym("if"),
										[]any{
											alSym("u>"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pw"), 11}},
													[]any{alSym("+"), 128, alSym("k")},
												},
											},
											63,
										},
										[]any{alSym("set!"), alSym("ok"), 0},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("ok"), 0},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sb"), 2},
								[]any{
									alSym("call-void"),
									"rt_w1d_sb_charge",
									[]any{alSym("+"), 1, []any{alSym("*"), alSym("bw"), alSym("nrows")}},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("in_p"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("affine"), 0},
												[]any{alSym("!="), alSym("sb"), 2},
												[]any{alSym("!="), alSym("dw"), alSym("rw")},
												[]any{alSym("!="), alSym("dw"), alSym("pw")},
												[]any{
													alSym("=="),
													[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
													1,
												},
											},
											1,
											0,
										},
									},
									[]any{
										alSym("out"),
										alSym("val"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("in_p"), 0},
											alSym("dst"),
											[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
										},
									},
									[]any{
										alSym("dp"),
										alSym("i64"),
										[]any{
											alSym("+"),
											[]any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11},
											alSym("dst_off"),
										},
									},
									[]any{
										alSym("rp"),
										alSym("i64"),
										[]any{
											alSym("+"),
											[]any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 11},
											[]any{alSym("shl"), []any{alSym("*"), alSym("by0"), alSym("bw")}, 7},
										},
									},
									[]any{alSym("pp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11}},
								},
								[]any{
									alSym("impl"),
									[]any{alSym("wasm32"), []any{alSym("progn")}},
									[]any{alSym("windows"), []any{alSym("progn")}},
									[]any{alSym("aarch64"), []any{alSym("progn")}},
									[]any{
										alSym("portable"),
										[]any{
											alSym("let"),
											[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("fbm"),
															alSym("i64"),
															[]any{alSym("or"), 15, []any{alSym("or"), 128, []any{alSym("shl"), alSym("bw"), 8}}},
														},
													},
													[]any{
														alSym("call-void"),
														"rt_r5_png_unfilter_hw",
														alSym("fbm"),
														alSym("dp"),
														alSym("rp"),
														alSym("pp"),
														alSym("nrows"),
													},
												},
											},
										},
									},
								},
								[]any{alSym("ret"), alSym("out")},
							},
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 2},
							[]any{alSym("tailcall"), "rt_err_type_val"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rlen"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 6},
								},
								[]any{alSym("st_off"), alSym("i64"), alSym("doff")},
								[]any{alSym("send"), alSym("i64"), alSym("roff")},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("dlen"), 64},
									[]any{alSym("u>"), alSym("st_off"), []any{alSym("-"), alSym("dlen"), 64}},
									[]any{alSym("<"), alSym("send"), 0},
									[]any{alSym("u>"), alSym("send"), alSym("rlen")},
									[]any{alSym("u>"), alSym("send"), 134217728},
									[]any{alSym("!="), alSym("poff"), 0},
									[]any{alSym("<"), alSym("plen"), 4608},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sb"), 2},
								[]any{alSym("call-void"), "rt_w1d_sb_charge", 32},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("in_p"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("affine"), 0},
												[]any{alSym("!="), alSym("sb"), 2},
												[]any{alSym("!="), alSym("dw"), alSym("pw")},
												[]any{
													alSym("=="),
													[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
													1,
												},
											},
											1,
											0,
										},
									},
									[]any{
										alSym("out"),
										alSym("val"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("in_p"), 0},
											alSym("dst"),
											[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
										},
									},
									[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}},
									[]any{alSym("rp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 14}},
									[]any{alSym("pp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11}},
									[]any{
										alSym("pos0"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dp")}, alSym("st_off")},
									},
									[]any{
										alSym("bc0"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											[]any{alSym("+"), alSym("st_off"), 16},
										},
									},
									[]any{
										alSym("blk0"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											[]any{alSym("+"), alSym("st_off"), 24},
										},
									},
									[]any{
										alSym("nblks"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											[]any{alSym("+"), alSym("st_off"), 32},
										},
									},
									[]any{
										alSym("eb0"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											[]any{alSym("+"), alSym("st_off"), 40},
										},
									},
									[]any{
										alSym("prm"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											[]any{alSym("+"), alSym("st_off"), 48},
										},
									},
									[]any{alSym("ss"), alSym("i64"), []any{alSym("and"), alSym("prm"), 63}},
									[]any{alSym("se"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("prm"), 8}, 63}},
									[]any{alSym("al"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("prm"), 16}, 15}},
									[]any{
										alSym("bw"),
										alSym("i64"),
										[]any{alSym("and"), []any{alSym("shr"), alSym("prm"), 24}, 65535},
									},
									[]any{
										alSym("cbw"),
										alSym("i64"),
										[]any{alSym("and"), []any{alSym("shr"), alSym("prm"), 40}, 65535},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("dp")},
									[]any{alSym("+"), alSym("st_off"), 56},
									0,
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("pos0"), 0},
										[]any{alSym("u>"), alSym("pos0"), alSym("send")},
										[]any{alSym("u>"), alSym("bc0"), 63},
										[]any{alSym("<"), alSym("nblks"), 1},
										[]any{alSym("u>"), alSym("nblks"), 16777216},
										[]any{alSym("<"), alSym("blk0"), 0},
										[]any{alSym("u>"), alSym("blk0"), alSym("nblks")},
										[]any{alSym("<"), alSym("eb0"), 0},
										[]any{alSym("<"), alSym("ss"), 1},
										[]any{alSym(">"), alSym("ss"), alSym("se")},
										[]any{alSym(">"), alSym("se"), 63},
										[]any{alSym(">"), alSym("al"), 13},
										[]any{alSym("<"), alSym("bw"), 1},
										[]any{alSym("<"), alSym("cbw"), 1},
										[]any{alSym(">"), alSym("cbw"), alSym("bw")},
									},
									[]any{alSym("ret"), alSym("out")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("cbh"),
											alSym("i64"),
											[]any{
												alSym("udiv"),
												[]any{alSym("+"), alSym("nblks"), []any{alSym("-"), alSym("cbw"), 1}},
												alSym("cbw"),
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("u>"),
											[]any{alSym("*"), alSym("cbh"), alSym("bw")},
											[]any{alSym("shr"), alSym("st_off"), 7},
										},
										[]any{alSym("ret"), alSym("out")},
									},
								},
								[]any{
									alSym("impl"),
									[]any{alSym("wasm32"), []any{alSym("progn")}},
									[]any{alSym("windows"), []any{alSym("progn")}},
									[]any{alSym("aarch64"), []any{alSym("progn")}},
									[]any{
										alSym("portable"),
										[]any{
											alSym("let"),
											[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 12}, 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("fbm"),
															alSym("i64"),
															[]any{
																alSym("or"),
																15,
																[]any{
																	alSym("or"),
																	[]any{alSym("shl"), []any{alSym("+"), 6, alSym("mode")}, 4},
																	[]any{alSym("shl"), alSym("send"), 8},
																},
															},
														},
													},
													[]any{
														alSym("call-void"),
														"rt_r5_png_unfilter_hw",
														alSym("fbm"),
														alSym("dp"),
														alSym("rp"),
														alSym("pp"),
														alSym("st_off"),
													},
												},
											},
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
	}
}

// Whole-plane (rb==0) or single-row sliding-window (rb==1 no-top, rb==2 has-top at slot 1) normal VP8 loop filter (flt=20 mode=7).
// local
func xaAirRtW1r5Vp8LpfPlaneRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_vp8_lpf_plane",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("is_y"), alSym("i64")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("mbw"), alSym("i64")},
			[]any{alSym("mbh"), alSym("i64")},
			[]any{alSym("rb"), alSym("i64")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_err_type_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("rlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
					[]any{
						alSym("paired"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym(">="), alSym("is_y"), 2}, 1, 0},
					},
					[]any{
						alSym("uv_in_yuv"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("is_y"), 3}, 1, 0},
					},
					[]any{
						alSym("sz"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("is_y"), 1}, 16, 8},
					},
					[]any{alSym("st"), alSym("i64"), []any{alSym("*"), alSym("mbw"), alSym("sz")}},
					[]any{alSym("s4"), alSym("i64"), []any{alSym("shl"), alSym("st"), 2}},
					[]any{
						alSym("sl_mode"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("!="), alSym("rb"), 0}, 1, 0},
					},
					[]any{
						alSym("rows"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("!="), alSym("sl_mode"), 0}, 1, alSym("mbh")},
					},
					[]any{
						alSym("base_off"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("uv_in_yuv"), 0},
							[]any{alSym("*"), 96, alSym("st")},
							0,
						},
					},
					[]any{
						alSym("need_rows"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("paired"), 0},
							6,
							[]any{alSym("if"), []any{alSym("!="), alSym("sl_mode"), 0}, 2, alSym("mbh")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u>"), alSym("rb"), 2},
						[]any{alSym("u>"), alSym("is_y"), 3},
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("paired"), 0},
							[]any{alSym("=="), alSym("sl_mode"), 0},
						},
						[]any{alSym("<"), alSym("mbw"), 1},
						[]any{alSym("u>"), alSym("mbw"), 1024},
						[]any{alSym("<"), alSym("rows"), 1},
						[]any{alSym("u>"), alSym("rows"), 1024},
						[]any{
							alSym("u>"),
							[]any{alSym("shl"), []any{alSym("*"), alSym("mbw"), alSym("rows")}, 2},
							alSym("rlen"),
						},
						[]any{
							alSym("u>"),
							[]any{
								alSym("+"),
								alSym("base_off"),
								[]any{alSym("*"), []any{alSym("*"), alSym("need_rows"), alSym("sz")}, alSym("st")},
							},
							alSym("dlen"),
						},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{alSym("+"), 1, []any{alSym("*"), alSym("mbw"), alSym("rows")}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("in_p"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("affine"), 0},
									[]any{alSym("!="), alSym("sb"), 2},
									[]any{alSym("!="), alSym("dw"), alSym("rw")},
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
										1,
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("in_p"), 0},
								alSym("dst"),
								[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
							},
						},
						[]any{
							alSym("dp_b"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11},
								alSym("base_off"),
							},
						},
						[]any{
							alSym("mp_b"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 11},
						},
						[]any{alSym("use_hw"), alSym("i64"), 0},
						[]any{alSym("pl_i"), alSym("i64"), 0},
						[]any{
							alSym("n_pl"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("!="), alSym("paired"), 0}, 2, 1},
						},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("wasm32"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 1}, 0},
								[]any{alSym("set!"), alSym("use_hw"), 1},
							},
						},
						[]any{alSym("windows"), []any{alSym("progn")}},
						[]any{
							alSym("aarch64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
								[]any{alSym("set!"), alSym("use_hw"), 1},
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("let"),
								[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0},
									[]any{alSym("set!"), alSym("use_hw"), 2},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 8}, 0},
										[]any{alSym("set!"), alSym("use_hw"), 1},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("use_hw"), 0},
						[]any{
							alSym("impl"),
							[]any{alSym("wasm32"), []any{alSym("progn")}},
							[]any{alSym("windows"), []any{alSym("progn")}},
							[]any{
								alSym("aarch64"),
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("ft"), alSym("i64"), []any{alSym("if"), []any{alSym("=="), alSym("rb"), 2}, 1, 0}},
										[]any{
											alSym("base_p"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("sl_mode"), 0},
												[]any{alSym("+"), alSym("dp_b"), []any{alSym("*"), alSym("sz"), alSym("st")}},
												alSym("dp_b"),
											},
										},
										[]any{
											alSym("cmd"),
											alSym("i64"),
											[]any{
												alSym("or"),
												720896,
												[]any{
													alSym("or"),
													[]any{alSym("shl"), []any{alSym("if"), []any{alSym("=="), alSym("is_y"), 1}, 1, 0}, 20},
													[]any{
														alSym("or"),
														[]any{alSym("shl"), alSym("mbw"), 21},
														[]any{
															alSym("or"),
															[]any{alSym("shl"), alSym("rows"), 32},
															[]any{
																alSym("or"),
																[]any{alSym("shl"), alSym("ft"), 43},
																[]any{alSym("shl"), alSym("paired"), 44},
															},
														},
													},
												},
											},
										},
									},
									[]any{
										alSym("call-void"),
										"rt_r5_vp8_lpf_hw",
										alSym("cmd"),
										alSym("base_p"),
										alSym("st"),
										alSym("mp_b"),
									},
									[]any{alSym("ret"), alSym("out")},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("ft"), alSym("i64"), []any{alSym("if"), []any{alSym("=="), alSym("rb"), 2}, 1, 0}},
										[]any{
											alSym("base_p"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("sl_mode"), 0},
												[]any{alSym("+"), alSym("dp_b"), []any{alSym("*"), alSym("sz"), alSym("st")}},
												alSym("dp_b"),
											},
										},
										[]any{
											alSym("cmd"),
											alSym("i64"),
											[]any{
												alSym("or"),
												720896,
												[]any{
													alSym("or"),
													[]any{alSym("shl"), []any{alSym("if"), []any{alSym("=="), alSym("is_y"), 1}, 1, 0}, 20},
													[]any{
														alSym("or"),
														[]any{alSym("shl"), alSym("mbw"), 21},
														[]any{
															alSym("or"),
															[]any{alSym("shl"), alSym("rows"), 32},
															[]any{
																alSym("or"),
																[]any{alSym("shl"), alSym("ft"), 43},
																[]any{alSym("shl"), alSym("paired"), 44},
															},
														},
													},
												},
											},
										},
									},
									[]any{
										alSym("call-void"),
										"rt_r5_vp8_lpf_hw",
										alSym("cmd"),
										alSym("base_p"),
										alSym("st"),
										alSym("mp_b"),
									},
									[]any{alSym("ret"), alSym("out")},
								},
							},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("pl_i"), alSym("n_pl")},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("mby"), alSym("i64"), 0},
								[]any{
									alSym("pl_off"),
									alSym("i64"),
									[]any{
										alSym("*"),
										[]any{alSym("*"), []any{alSym("*"), alSym("pl_i"), 3}, alSym("sz")},
										alSym("st"),
									},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("mby"), alSym("rows")},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("mbx"), alSym("i64"), 0},
										[]any{
											alSym("row_p"),
											alSym("i64"),
											[]any{
												alSym("+"),
												[]any{alSym("+"), alSym("dp_b"), alSym("pl_off")},
												[]any{
													alSym("*"),
													[]any{
														alSym("*"),
														[]any{alSym("if"), []any{alSym("!="), alSym("sl_mode"), 0}, 1, alSym("mby")},
														alSym("sz"),
													},
													alSym("st"),
												},
											},
										},
										[]any{
											alSym("do_top"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("sl_mode"), 0},
												[]any{alSym("if"), []any{alSym("=="), alSym("rb"), 2}, 1, 0},
												[]any{alSym("if"), []any{alSym(">"), alSym("mby"), 0}, 1, 0},
											},
										},
										[]any{alSym("hm"), alSym("i64"), []any{alSym("shl"), alSym("use_hw"), 12}},
										[]any{alSym("sc"), alSym("i64"), []any{alSym("shl"), alSym("sz"), 4}},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("mbx"), alSym("mbw")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("mi"),
													alSym("i64"),
													[]any{
														alSym("shl"),
														[]any{alSym("+"), []any{alSym("*"), alSym("mby"), alSym("mbw")}, alSym("mbx")},
														2,
													},
												},
												[]any{
													alSym("lvl"),
													alSym("i64"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("mp_b")}, alSym("mi")},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("lvl"), 0},
												[]any{
													alSym("let*"),
													[]any{
														[]any{
															alSym("il"),
															alSym("i64"),
															[]any{
																alSym("zext"),
																alSym("i64"),
																[]any{
																	alSym("load"),
																	alSym("i8"),
																	[]any{alSym("i64->ptr"), alSym("mp_b")},
																	[]any{alSym("+"), alSym("mi"), 1},
																},
															},
														},
														[]any{
															alSym("hev"),
															alSym("i64"),
															[]any{
																alSym("zext"),
																alSym("i64"),
																[]any{
																	alSym("load"),
																	alSym("i8"),
																	[]any{alSym("i64->ptr"), alSym("mp_b")},
																	[]any{alSym("+"), alSym("mi"), 2},
																},
															},
														},
														[]any{
															alSym("sk"),
															alSym("i64"),
															[]any{
																alSym("zext"),
																alSym("i64"),
																[]any{
																	alSym("load"),
																	alSym("i8"),
																	[]any{alSym("i64->ptr"), alSym("mp_b")},
																	[]any{alSym("+"), alSym("mi"), 3},
																},
															},
														},
														[]any{
															alSym("blim"),
															alSym("i64"),
															[]any{alSym("+"), []any{alSym("shl"), alSym("lvl"), 1}, alSym("il")},
														},
														[]any{
															alSym("mb_blh"),
															alSym("i64"),
															[]any{
																alSym("or"),
																[]any{alSym("shl"), []any{alSym("+"), alSym("blim"), 4}, 16},
																[]any{alSym("or"), []any{alSym("shl"), alSym("il"), 8}, alSym("hev")},
															},
														},
														[]any{
															alSym("in_blh"),
															alSym("i64"),
															[]any{
																alSym("or"),
																[]any{alSym("shl"), alSym("blim"), 16},
																[]any{alSym("or"), []any{alSym("shl"), alSym("il"), 8}, alSym("hev")},
															},
														},
														[]any{
															alSym("p"),
															alSym("i64"),
															[]any{alSym("+"), alSym("row_p"), []any{alSym("*"), alSym("mbx"), alSym("sz")}},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("!="), alSym("use_hw"), 0},
														[]any{
															alSym("progn"),
															[]any{
																alSym("if"),
																[]any{alSym(">"), alSym("mbx"), 0},
																[]any{
																	alSym("call-void"),
																	"rt_r5_vp8_lpf_hw",
																	[]any{alSym("or"), alSym("hm"), []any{alSym("or"), 1, alSym("sc")}},
																	alSym("p"),
																	alSym("st"),
																	alSym("mb_blh"),
																},
															},
															[]any{
																alSym("if"),
																[]any{alSym("=="), alSym("sk"), 0},
																[]any{
																	alSym("progn"),
																	[]any{
																		alSym("call-void"),
																		"rt_r5_vp8_lpf_hw",
																		[]any{alSym("or"), alSym("hm"), []any{alSym("or"), 3, alSym("sc")}},
																		[]any{alSym("+"), alSym("p"), 4},
																		alSym("st"),
																		alSym("in_blh"),
																	},
																	[]any{
																		alSym("if"),
																		[]any{alSym("=="), alSym("sz"), 16},
																		[]any{
																			alSym("progn"),
																			[]any{
																				alSym("call-void"),
																				"rt_r5_vp8_lpf_hw",
																				[]any{alSym("or"), alSym("hm"), []any{alSym("or"), 3, alSym("sc")}},
																				[]any{alSym("+"), alSym("p"), 8},
																				alSym("st"),
																				alSym("in_blh"),
																			},
																			[]any{
																				alSym("call-void"),
																				"rt_r5_vp8_lpf_hw",
																				[]any{alSym("or"), alSym("hm"), []any{alSym("or"), 3, alSym("sc")}},
																				[]any{alSym("+"), alSym("p"), 12},
																				alSym("st"),
																				alSym("in_blh"),
																			},
																		},
																	},
																},
															},
															[]any{
																alSym("if"),
																[]any{alSym("!="), alSym("do_top"), 0},
																[]any{
																	alSym("call-void"),
																	"rt_r5_vp8_lpf_hw",
																	[]any{alSym("or"), alSym("hm"), []any{alSym("or"), 0, alSym("sc")}},
																	alSym("p"),
																	alSym("st"),
																	alSym("mb_blh"),
																},
															},
															[]any{
																alSym("if"),
																[]any{alSym("=="), alSym("sk"), 0},
																[]any{
																	alSym("progn"),
																	[]any{
																		alSym("call-void"),
																		"rt_r5_vp8_lpf_hw",
																		[]any{alSym("or"), alSym("hm"), []any{alSym("or"), 2, alSym("sc")}},
																		[]any{alSym("+"), alSym("p"), alSym("s4")},
																		alSym("st"),
																		alSym("in_blh"),
																	},
																	[]any{
																		alSym("if"),
																		[]any{alSym("=="), alSym("sz"), 16},
																		[]any{
																			alSym("progn"),
																			[]any{
																				alSym("call-void"),
																				"rt_r5_vp8_lpf_hw",
																				[]any{alSym("or"), alSym("hm"), []any{alSym("or"), 2, alSym("sc")}},
																				[]any{alSym("+"), alSym("p"), []any{alSym("shl"), alSym("s4"), 1}},
																				alSym("st"),
																				alSym("in_blh"),
																			},
																			[]any{
																				alSym("call-void"),
																				"rt_r5_vp8_lpf_hw",
																				[]any{alSym("or"), alSym("hm"), []any{alSym("or"), 2, alSym("sc")}},
																				[]any{alSym("+"), alSym("p"), []any{alSym("*"), 3, alSym("s4")}},
																				alSym("st"),
																				alSym("in_blh"),
																			},
																		},
																	},
																},
															},
														},
														[]any{
															alSym("progn"),
															[]any{
																alSym("if"),
																[]any{alSym(">"), alSym("mbx"), 0},
																[]any{
																	alSym("call-void"),
																	"rt_w1r5_vp8_lpf_sw",
																	1,
																	alSym("p"),
																	alSym("st"),
																	alSym("sz"),
																	alSym("mb_blh"),
																},
															},
															[]any{
																alSym("if"),
																[]any{alSym("=="), alSym("sk"), 0},
																[]any{
																	alSym("progn"),
																	[]any{
																		alSym("call-void"),
																		"rt_w1r5_vp8_lpf_sw",
																		3,
																		[]any{alSym("+"), alSym("p"), 4},
																		alSym("st"),
																		alSym("sz"),
																		alSym("in_blh"),
																	},
																	[]any{
																		alSym("if"),
																		[]any{alSym("=="), alSym("sz"), 16},
																		[]any{
																			alSym("progn"),
																			[]any{
																				alSym("call-void"),
																				"rt_w1r5_vp8_lpf_sw",
																				3,
																				[]any{alSym("+"), alSym("p"), 8},
																				alSym("st"),
																				16,
																				alSym("in_blh"),
																			},
																			[]any{
																				alSym("call-void"),
																				"rt_w1r5_vp8_lpf_sw",
																				3,
																				[]any{alSym("+"), alSym("p"), 12},
																				alSym("st"),
																				16,
																				alSym("in_blh"),
																			},
																		},
																	},
																},
															},
															[]any{
																alSym("if"),
																[]any{alSym("!="), alSym("do_top"), 0},
																[]any{
																	alSym("call-void"),
																	"rt_w1r5_vp8_lpf_sw",
																	0,
																	alSym("p"),
																	alSym("st"),
																	alSym("sz"),
																	alSym("mb_blh"),
																},
															},
															[]any{
																alSym("if"),
																[]any{alSym("=="), alSym("sk"), 0},
																[]any{
																	alSym("progn"),
																	[]any{
																		alSym("call-void"),
																		"rt_w1r5_vp8_lpf_sw",
																		2,
																		[]any{alSym("+"), alSym("p"), alSym("s4")},
																		alSym("st"),
																		alSym("sz"),
																		alSym("in_blh"),
																	},
																	[]any{
																		alSym("if"),
																		[]any{alSym("=="), alSym("sz"), 16},
																		[]any{
																			alSym("progn"),
																			[]any{
																				alSym("call-void"),
																				"rt_w1r5_vp8_lpf_sw",
																				2,
																				[]any{alSym("+"), alSym("p"), []any{alSym("shl"), alSym("s4"), 1}},
																				alSym("st"),
																				16,
																				alSym("in_blh"),
																			},
																			[]any{
																				alSym("call-void"),
																				"rt_w1r5_vp8_lpf_sw",
																				2,
																				[]any{alSym("+"), alSym("p"), []any{alSym("*"), 3, alSym("s4")}},
																				alSym("st"),
																				16,
																				alSym("in_blh"),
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
										[]any{alSym("set!"), alSym("mbx"), []any{alSym("+"), alSym("mbx"), 1}},
									},
								},
								[]any{alSym("set!"), alSym("mby"), []any{alSym("+"), alSym("mby"), 1}},
							},
						},
						[]any{alSym("set!"), alSym("pl_i"), []any{alSym("+"), alSym("pl_i"), 1}},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
	}
}

// Whole-row VP8 Partition 0 intra-mode bool-decoder helper (flt=20 mode=8): writes meta[mb_w*20] directly into v8tab[1456..]!
// local
func xaAirRtW1r5Vp8P0RowRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_vp8_p0_row",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("p0_off"), alSym("i64")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("send"), alSym("i64")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 2},
				[]any{alSym("tailcall"), "rt_err_type_val"},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("rlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 6},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("dlen"), 2440},
						[]any{alSym("<"), alSym("p0_off"), 1456},
						[]any{alSym("u>"), alSym("p0_off"), []any{alSym("-"), alSym("dlen"), 984}},
						[]any{alSym("<"), alSym("send"), 0},
						[]any{alSym("u>"), alSym("send"), alSym("rlen")},
						[]any{alSym("u>"), alSym("send"), 134217728},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", 64},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("in_p"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("affine"), 0},
									[]any{alSym("!="), alSym("sb"), 2},
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
										1,
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("in_p"), 0},
								alSym("dst"),
								[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
							},
						},
						[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}},
						[]any{alSym("rp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 14}},
						[]any{
							alSym("pos0"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dp")}, alSym("p0_off")},
						},
						[]any{
							alSym("rng0"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("p0_off"), 16},
							},
						},
						[]any{
							alSym("bits0"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("p0_off"), 24},
							},
						},
						[]any{
							alSym("mbw"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("p0_off"), 40},
							},
						},
						[]any{alSym("ok"), alSym("i64"), 1},
						[]any{alSym("k"), alSym("i64"), 0},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("dp")},
						[]any{alSym("+"), alSym("p0_off"), 56},
						0,
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("pos0"), 0},
							[]any{alSym("u>"), alSym("pos0"), alSym("send")},
							[]any{alSym("<"), alSym("rng0"), 128},
							[]any{alSym("u>"), alSym("rng0"), 256},
							[]any{alSym("<"), alSym("bits0"), -8},
							[]any{alSym(">"), alSym("bits0"), 52},
							[]any{alSym("<"), alSym("mbw"), 1},
							[]any{alSym("u>"), alSym("mbw"), 1024},
							[]any{
								alSym("u>"),
								[]any{alSym("+"), 1456, []any{alSym("*"), alSym("mbw"), 20}},
								alSym("p0_off"),
							},
							[]any{
								alSym("u>"),
								[]any{alSym("+"), []any{alSym("+"), alSym("p0_off"), 984}, []any{alSym("shl"), alSym("mbw"), 2}},
								alSym("dlen"),
							},
						},
						[]any{alSym("set!"), alSym("ok"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ok"), 1},
						[]any{
							alSym("progn"),
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("k"), 18},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("tv"),
											alSym("i64"),
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("dp")},
													[]any{alSym("+"), []any{alSym("+"), alSym("p0_off"), 964}, alSym("k")},
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("<"), alSym("tv"), -9}, []any{alSym(">"), alSym("tv"), 8}},
										[]any{alSym("set!"), alSym("ok"), 0},
									},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
							},
							[]any{alSym("set!"), alSym("k"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("nt"), alSym("i64"), []any{alSym("shl"), alSym("mbw"), 2}}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("nt")},
									[]any{
										alSym("if"),
										[]any{
											alSym("u>"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), alSym("dp")},
													[]any{alSym("+"), []any{alSym("+"), alSym("p0_off"), 984}, alSym("k")},
												},
											},
											9,
										},
										[]any{alSym("set!"), alSym("ok"), 0},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ok"), 1},
						[]any{
							alSym("impl"),
							[]any{alSym("wasm32"), []any{alSym("progn")}},
							[]any{alSym("windows"), []any{alSym("progn")}},
							[]any{
								alSym("aarch64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("fbm"),
												alSym("i64"),
												[]any{alSym("or"), 589824, []any{alSym("shl"), alSym("send"), 20}},
											},
										},
										[]any{
											alSym("call-void"),
											"rt_r5_vp8_lpf_hw",
											alSym("fbm"),
											alSym("dp"),
											alSym("rp"),
											alSym("p0_off"),
										},
									},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("let"),
									[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 12}, 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("fbm"),
													alSym("i64"),
													[]any{alSym("or"), 589824, []any{alSym("shl"), alSym("send"), 20}},
												},
											},
											[]any{
												alSym("call-void"),
												"rt_r5_vp8_lpf_hw",
												alSym("fbm"),
												alSym("dp"),
												alSym("rp"),
												alSym("p0_off"),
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
		},
	}
}

// Checked R5 VP8 Lossy Macroblock Token Bool-Decoder (mode 0) + 4x4 IDCT Add (mode 1/2/3) + Row/Plane (mode 4..8) (flt 20).
// local
func xaAirRtW1r5Vp8ExtRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_vp8_ext",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("pw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("bpp_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("doff_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("roff_v")},
									[]any{
										alSym("or"),
										[]any{alSym("val->i64"), alSym("poff_v")},
										[]any{alSym("val->i64"), alSym("rb_v")},
									},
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
				alSym("let*"),
				[]any{
					[]any{
						alSym("mode"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bpp_v")}, 3},
					},
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("roff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("roff_v")}, 3},
					},
					[]any{
						alSym("poff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("poff_v")}, 3},
					},
					[]any{
						alSym("rb"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rb_v")}, 3},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("mode"), 8},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("mode"), 8},
					[]any{
						alSym("tailcall"),
						"rt_w1r5_vp8_p0_row",
						alSym("dst"),
						alSym("doff"),
						alSym("raw"),
						alSym("roff"),
						alSym("affine"),
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("mode"), 7},
					[]any{
						alSym("tailcall"),
						"rt_w1r5_vp8_lpf_plane",
						alSym("dst"),
						alSym("doff"),
						alSym("raw"),
						alSym("roff"),
						alSym("poff"),
						alSym("rb"),
						alSym("affine"),
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("mode"), 5}, []any{alSym("=="), alSym("mode"), 6}},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 5},
								[]any{
									alSym("!="),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
										248,
									},
									248,
								},
							},
							[]any{alSym("tailcall"), "rt_err_type_val"},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("rlen"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
								},
								[]any{alSym("kind"), alSym("i64"), []any{alSym("and"), alSym("poff"), 3}},
								[]any{alSym("ht"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("poff"), 2}, 1}},
								[]any{alSym("mbw"), alSym("i64"), []any{alSym("shr"), alSym("poff"), 4}},
								[]any{alSym("dn"), alSym("i64"), alSym("rb")},
								[]any{alSym("stride"), alSym("i64"), alSym("roff")},
								[]any{
									alSym("pxh"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("=="), alSym("kind"), 0}, 16, 8},
								},
								[]any{
									alSym("mbb"),
									alSym("i64"),
									[]any{alSym("and"), []any{alSym("+"), 71, []any{alSym("shl"), alSym("mbw"), 1}}, -8},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym(">"), alSym("kind"), 2},
									[]any{alSym("<"), alSym("mbw"), 1},
									[]any{alSym("u>"), alSym("mbw"), 1024},
									[]any{alSym("<"), alSym("dn"), 0},
									[]any{alSym("u>"), alSym("dn"), alSym("mbw")},
									[]any{alSym("<"), alSym("stride"), []any{alSym("*"), alSym("mbw"), alSym("pxh")}},
									[]any{alSym("u>"), alSym("stride"), 32767},
									[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("ht"), 0},
										[]any{alSym("u<"), alSym("doff"), alSym("stride")},
									},
									[]any{
										alSym("u>"),
										[]any{
											alSym("+"),
											[]any{alSym("*"), []any{alSym("-"), alSym("pxh"), 1}, alSym("stride")},
											[]any{alSym("*"), alSym("mbw"), alSym("pxh")},
										},
										[]any{alSym("-"), alSym("dlen"), alSym("doff")},
									},
									[]any{alSym("u>"), []any{alSym("+"), 1456, []any{alSym("*"), alSym("mbw"), 20}}, alSym("plen")},
									[]any{
										alSym("u>"),
										[]any{alSym("+"), alSym("mbb"), []any{alSym("*"), alSym("dn"), 896}},
										alSym("rlen"),
									},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("dn"), 0}, []any{alSym("ret"), alSym("dst")}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sb"), 2},
								[]any{
									alSym("call-void"),
									"rt_w1d_sb_charge",
									[]any{alSym("+"), 1, []any{alSym("*"), alSym("dn"), 4}},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("in_p"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("affine"), 0},
												[]any{alSym("!="), alSym("sb"), 2},
												[]any{alSym("!="), alSym("dw"), alSym("rw")},
												[]any{alSym("!="), alSym("dw"), alSym("pw")},
												[]any{
													alSym("=="),
													[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
													1,
												},
											},
											1,
											0,
										},
									},
									[]any{
										alSym("out"),
										alSym("val"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("in_p"), 0},
											alSym("dst"),
											[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
										},
									},
									[]any{
										alSym("dp"),
										alSym("i64"),
										[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
									},
									[]any{alSym("rp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 11}},
									[]any{alSym("pp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11}},
								},
								[]any{
									alSym("impl"),
									[]any{alSym("wasm32"), []any{alSym("progn")}},
									[]any{alSym("windows"), []any{alSym("progn")}},
									[]any{alSym("aarch64"), []any{alSym("progn")}},
									[]any{
										alSym("portable"),
										[]any{
											alSym("let"),
											[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 12}, 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("arg"),
															alSym("i64"),
															[]any{
																alSym("or"),
																alSym("kind"),
																[]any{
																	alSym("or"),
																	[]any{alSym("shl"), alSym("ht"), 2},
																	[]any{
																		alSym("or"),
																		[]any{alSym("shl"), alSym("mbw"), 4},
																		[]any{
																			alSym("or"),
																			[]any{alSym("shl"), alSym("dn"), 16},
																			[]any{alSym("shl"), alSym("stride"), 28},
																		},
																	},
																},
															},
														},
													},
													[]any{
														alSym("call-void"),
														"rt_r5_vp8_lpf_hw",
														[]any{alSym("or"), 458752, []any{alSym("shl"), alSym("arg"), 19}},
														alSym("dp"),
														alSym("rp"),
														alSym("pp"),
													},
												},
											},
										},
									},
								},
								[]any{alSym("ret"), alSym("out")},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("mode"), 0}, []any{alSym("=="), alSym("mode"), 4}},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 2},
							[]any{alSym("tailcall"), "rt_err_type_val"},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("rlen"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 6},
								},
								[]any{
									alSym("mbw0"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("=="), alSym("mode"), 0}, alSym("rb"), 1},
								},
								[]any{
									alSym("st_off"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("mode"), 0},
										[]any{alSym("*"), 1152, alSym("mbw0")},
										0,
									},
								},
								[]any{
									alSym("lf_off"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("mode"), 0},
										[]any{
											alSym("+"),
											[]any{alSym("+"), alSym("st_off"), 96},
											[]any{alSym("and"), []any{alSym("+"), []any{alSym("shl"), alSym("mbw0"), 1}, 7}, -8},
										},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("poff"), 0},
									[]any{alSym("<"), alSym("roff"), 0},
									[]any{alSym("u>"), alSym("roff"), alSym("rlen")},
									[]any{alSym("u>"), alSym("roff"), 134217728},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("mode"), 0},
										[]any{
											alSym("or"),
											[]any{alSym("u>"), alSym("doff"), 1},
											[]any{alSym("<"), alSym("mbw0"), 1},
											[]any{alSym("u>"), alSym("mbw0"), 1024},
											[]any{
												alSym("u>"),
												[]any{alSym("+"), alSym("lf_off"), []any{alSym("shl"), alSym("mbw0"), 2}},
												alSym("dlen"),
											},
											[]any{alSym("u>"), []any{alSym("+"), 1456, []any{alSym("*"), alSym("mbw0"), 20}}, alSym("plen")},
										},
										[]any{
											alSym("or"),
											[]any{alSym("!="), alSym("doff"), 0},
											[]any{alSym("<"), alSym("dlen"), 64},
											[]any{alSym("<"), alSym("plen"), 1456},
										},
									},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sb"), 2},
								[]any{alSym("call-void"), "rt_w1d_sb_charge", 128},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("in_p"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("affine"), 0},
												[]any{alSym("!="), alSym("sb"), 2},
												[]any{alSym("!="), alSym("dw"), alSym("pw")},
												[]any{
													alSym("=="),
													[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
													1,
												},
											},
											1,
											0,
										},
									},
									[]any{
										alSym("out"),
										alSym("val"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("in_p"), 0},
											alSym("dst"),
											[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
										},
									},
									[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}},
									[]any{alSym("sp"), alSym("i64"), []any{alSym("+"), alSym("dp"), alSym("st_off")}},
									[]any{alSym("rp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 14}},
									[]any{alSym("pp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11}},
									[]any{
										alSym("pos0"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
									},
									[]any{
										alSym("rng0"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 16},
									},
									[]any{
										alSym("bits0"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 24},
									},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 56, 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("ok"), alSym("i64"), 1}, []any{alSym("k"), alSym("i64"), 0}},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("<"), alSym("pos0"), 0},
											[]any{alSym("u>"), alSym("pos0"), alSym("roff")},
											[]any{alSym("<"), alSym("rng0"), 128},
											[]any{alSym("u>"), alSym("rng0"), 256},
											[]any{alSym("<"), alSym("bits0"), -8},
											[]any{alSym(">"), alSym("bits0"), 52},
										},
										[]any{alSym("set!"), alSym("ok"), 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("mode"), 4},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("mbw"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dp")}, 32},
												},
												[]any{
													alSym("mbb"),
													alSym("i64"),
													[]any{alSym("and"), []any{alSym("+"), 71, []any{alSym("shl"), alSym("mbw"), 1}}, -8},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("<"), alSym("mbw"), 1},
													[]any{alSym("u>"), alSym("mbw"), 1024},
													[]any{alSym("u>"), []any{alSym("+"), 1456, []any{alSym("*"), alSym("mbw"), 20}}, alSym("plen")},
													[]any{
														alSym("u>"),
														[]any{alSym("+"), alSym("mbb"), []any{alSym("*"), alSym("mbw"), 896}},
														alSym("dlen"),
													},
												},
												[]any{alSym("set!"), alSym("ok"), 0},
											},
										},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("k"), 16},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{
													alSym("u>"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i8"),
															[]any{alSym("i64->ptr"), alSym("pp")},
															[]any{alSym("+"), 1312, alSym("k")},
														},
													},
													15,
												},
												[]any{
													alSym("u>"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i8"),
															[]any{alSym("i64->ptr"), alSym("pp")},
															[]any{alSym("+"), 1328, alSym("k")},
														},
													},
													231,
												},
											},
											[]any{alSym("set!"), alSym("ok"), 0},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
									},
									[]any{alSym("set!"), alSym("k"), 0},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("k"), 25},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("nzb"),
													alSym("i64"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{
															alSym("load"),
															alSym("i8"),
															[]any{alSym("i64->ptr"), alSym("pp")},
															[]any{alSym("+"), 1344, alSym("k")},
														},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("u>"), []any{alSym("and"), alSym("nzb"), 15}, 8},
													[]any{alSym("u>"), []any{alSym("shr"), alSym("nzb"), 4}, 8},
												},
												[]any{alSym("set!"), alSym("ok"), 0},
											},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("ok"), 1},
										[]any{
											alSym("impl"),
											[]any{alSym("wasm32"), []any{alSym("progn")}},
											[]any{alSym("windows"), []any{alSym("progn")}},
											[]any{
												alSym("aarch64"),
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("=="), alSym("mode"), 0},
														[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("fbm"),
																alSym("i64"),
																[]any{
																	alSym("or"),
																	65536,
																	[]any{
																		alSym("or"),
																		[]any{alSym("shl"), alSym("doff"), 20},
																		[]any{
																			alSym("or"),
																			[]any{alSym("shl"), alSym("mbw0"), 21},
																			[]any{alSym("shl"), alSym("roff"), 32},
																		},
																	},
																},
															},
														},
														[]any{
															alSym("call-void"),
															"rt_r5_vp8_lpf_hw",
															alSym("fbm"),
															alSym("dp"),
															alSym("rp"),
															alSym("pp"),
														},
													},
												},
											},
											[]any{
												alSym("portable"),
												[]any{
													alSym("let"),
													[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
													[]any{
														alSym("if"),
														[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 12}, 0},
														[]any{
															alSym("let"),
															[]any{
																[]any{
																	alSym("fbm"),
																	alSym("i64"),
																	[]any{
																		alSym("if"),
																		[]any{alSym("=="), alSym("mode"), 4},
																		[]any{alSym("or"), 327680, []any{alSym("shl"), alSym("roff"), 19}},
																		[]any{
																			alSym("or"),
																			65536,
																			[]any{
																				alSym("or"),
																				[]any{alSym("shl"), alSym("doff"), 20},
																				[]any{
																					alSym("or"),
																					[]any{alSym("shl"), alSym("mbw0"), 21},
																					[]any{alSym("shl"), alSym("roff"), 32},
																				},
																			},
																		},
																	},
																},
															},
															[]any{
																alSym("call-void"),
																"rt_r5_vp8_lpf_hw",
																alSym("fbm"),
																alSym("dp"),
																alSym("rp"),
																alSym("pp"),
															},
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
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 5},
								[]any{
									alSym("!="),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
										248,
									},
									248,
								},
							},
							[]any{alSym("tailcall"), "rt_err_type_val"},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("rlen"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
								},
								[]any{alSym("stride"), alSym("i64"), alSym("roff")},
								[]any{
									alSym("hpx"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("mode"), 1},
										16,
										[]any{alSym("if"), []any{alSym("=="), alSym("mode"), 2}, 8, 4},
									},
								},
								[]any{alSym("wpx"), alSym("i64"), alSym("hpx")},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("rlen"), 896},
									[]any{alSym("u>"), alSym("poff"), []any{alSym("-"), alSym("rlen"), 896}},
									[]any{alSym("<"), alSym("stride"), alSym("wpx")},
									[]any{alSym("u>"), alSym("stride"), 65536},
									[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
									[]any{
										alSym("u>"),
										[]any{
											alSym("+"),
											[]any{alSym("*"), []any{alSym("-"), alSym("hpx"), 1}, alSym("stride")},
											alSym("wpx"),
										},
										[]any{alSym("-"), alSym("dlen"), alSym("doff")},
									},
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("mode"), 2},
										[]any{alSym("and"), []any{alSym("!="), alSym("rb"), 16}, []any{alSym("!="), alSym("rb"), 20}},
									},
									[]any{alSym("and"), []any{alSym("=="), alSym("mode"), 3}, []any{alSym("u>"), alSym("rb"), 23}},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("sb"), 2},
								[]any{alSym("call-void"), "rt_w1d_sb_charge", 16},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("in_p"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("affine"), 0},
												[]any{alSym("!="), alSym("sb"), 2},
												[]any{alSym("!="), alSym("dw"), alSym("rw")},
												[]any{
													alSym("=="),
													[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
													1,
												},
											},
											1,
											0,
										},
									},
									[]any{
										alSym("out"),
										alSym("val"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("in_p"), 0},
											alSym("dst"),
											[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
										},
									},
									[]any{
										alSym("dp"),
										alSym("i64"),
										[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
									},
									[]any{
										alSym("rp"),
										alSym("i64"),
										[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("raw")}, 11}, alSym("poff")},
									},
								},
								[]any{
									alSym("impl"),
									[]any{alSym("wasm32"), []any{alSym("progn")}},
									[]any{alSym("windows"), []any{alSym("progn")}},
									[]any{alSym("aarch64"), []any{alSym("progn")}},
									[]any{
										alSym("portable"),
										[]any{
											alSym("let"),
											[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 12}, 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("fbm"),
															alSym("i64"),
															[]any{
																alSym("or"),
																196608,
																[]any{
																	alSym("or"),
																	[]any{alSym("shl"), alSym("mode"), 20},
																	[]any{
																		alSym("shl"),
																		[]any{alSym("if"), []any{alSym("=="), alSym("mode"), 1}, 0, alSym("rb")},
																		23,
																	},
																},
															},
														},
													},
													[]any{
														alSym("call-void"),
														"rt_r5_vp8_lpf_hw",
														alSym("fbm"),
														alSym("dp"),
														alSym("rp"),
														alSym("stride"),
													},
												},
											},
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
	}
}

// Checked PNG row unfilter core (flt 0..6 ONLY; zero references to JPEG/WebP/color/inflate extensions).
// local
func xaAirRtW1r5PngCoreRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_png_core",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("raw")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("pw")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rtg"), alSym("i64"), []any{alSym("and"), alSym("rw"), 7}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("rtg"), 2},
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("rtg"), 5},
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
									248,
								},
								248,
							},
						},
					},
					[]any{alSym("tailcall"), "rt_err_type_val"},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("flt_v")},
								[]any{alSym("val->i64"), alSym("bpp_v")},
							},
							7,
						},
						0,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("doff_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("roff_v")},
									[]any{
										alSym("or"),
										[]any{alSym("val->i64"), alSym("poff_v")},
										[]any{alSym("val->i64"), alSym("rb_v")},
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
					alSym("let*"),
					[]any{
						[]any{
							alSym("flt"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("flt_v")}, 3},
						},
						[]any{
							alSym("bpp"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("bpp_v")}, 3},
						},
						[]any{
							alSym("doff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
						},
						[]any{
							alSym("roff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("roff_v")}, 3},
						},
						[]any{
							alSym("poff"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("poff_v")}, 3},
						},
						[]any{
							alSym("rb"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("rb_v")}, 3},
						},
						[]any{
							alSym("dlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
						},
						[]any{
							alSym("plen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
						},
						[]any{
							alSym("rlen"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("rtg"), 2},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 6},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, 3},
							},
						},
						[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
						[]any{
							alSym("bpp_ok"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("bpp"), 1},
									[]any{alSym("=="), alSym("bpp"), 2},
									[]any{alSym("=="), alSym("bpp"), 3},
									[]any{alSym("=="), alSym("bpp"), 4},
									[]any{alSym("=="), alSym("bpp"), 6},
									[]any{alSym("=="), alSym("bpp"), 8},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("uprev"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym(">="), alSym("flt"), 2}, []any{alSym("<="), alSym("flt"), 4}},
								1,
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("flt"), 6},
							[]any{alSym("=="), alSym("bpp_ok"), 0},
							[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
							[]any{alSym("u>"), alSym("rb"), []any{alSym("-"), alSym("dlen"), alSym("doff")}},
							[]any{alSym("u>"), alSym("roff"), alSym("rlen")},
							[]any{alSym("u>"), alSym("rb"), []any{alSym("-"), alSym("rlen"), alSym("roff")}},
							[]any{alSym("u>"), alSym("poff"), alSym("plen")},
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("uprev"), 0},
								[]any{alSym("u>"), alSym("rb"), []any{alSym("-"), alSym("plen"), alSym("poff")}},
							},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("rb"), 0}, []any{alSym("ret"), alSym("dst")}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sb"), 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("rb"), 5}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("p_ov"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("uprev"), 0},
										[]any{alSym("=="), alSym("dw"), alSym("pw")},
										[]any{
											alSym("or"),
											[]any{
												alSym("and"),
												[]any{alSym("u<"), alSym("poff"), alSym("doff")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("poff")}, alSym("rb")},
											},
											[]any{
												alSym("and"),
												[]any{alSym("u<="), alSym("doff"), alSym("poff")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("poff"), alSym("doff")}, alSym("rb")},
											},
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("r_bwd"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("rtg"), 5},
										[]any{alSym("=="), alSym("dw"), alSym("rw")},
										[]any{alSym("u<"), alSym("roff"), alSym("doff")},
										[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("roff")}, alSym("rb")},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("in_p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("affine"), 0},
										[]any{alSym("!="), alSym("sb"), 2},
										[]any{alSym("=="), alSym("p_ov"), 0},
										[]any{alSym("=="), alSym("r_bwd"), 0},
										[]any{
											alSym("=="),
											[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
											1,
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("in_p"), 0},
									alSym("dst"),
									[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
								},
							},
							[]any{
								alSym("dp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
							},
							[]any{
								alSym("rp"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("+"),
										[]any{alSym("val->i64"), alSym("raw")},
										[]any{alSym("if"), []any{alSym("=="), alSym("rtg"), 2}, 14, 11},
									},
									alSym("roff"),
								},
							},
							[]any{
								alSym("pp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11}, alSym("poff")},
							},
							[]any{alSym("done"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("flt"), 0},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("dp"), alSym("rp")},
								[]any{alSym("set!"), alSym("done"), alSym("rb")},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("!="),
											[]any{alSym("val->i64"), alSym("out")},
											[]any{alSym("val->i64"), alSym("raw")},
										},
										[]any{alSym("u<="), []any{alSym("+"), alSym("doff"), alSym("rb")}, alSym("roff")},
										[]any{alSym("u<="), []any{alSym("+"), alSym("roff"), alSym("rb")}, alSym("doff")},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("memcpy"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											[]any{alSym("i64->ptr"), alSym("rp")},
											alSym("rb"),
										},
										[]any{alSym("set!"), alSym("done"), alSym("rb")},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("disj"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("=="), alSym("rtg"), 2},
												[]any{
													alSym("!="),
													[]any{alSym("val->i64"), alSym("out")},
													[]any{alSym("val->i64"), alSym("raw")},
												},
												[]any{alSym("u<="), []any{alSym("+"), alSym("doff"), alSym("rb")}, alSym("roff")},
												[]any{alSym("u<="), []any{alSym("+"), alSym("roff"), alSym("rb")}, alSym("doff")},
											},
											4096,
											0,
										},
									},
									[]any{
										alSym("fb"),
										alSym("i64"),
										[]any{
											alSym("or"),
											alSym("flt"),
											[]any{alSym("or"), []any{alSym("shl"), alSym("bpp"), 4}, alSym("disj")},
										},
									},
								},
								[]any{
									alSym("impl"),
									[]any{
										alSym("wasm32"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 1}, 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("hd"),
														alSym("i64"),
														[]any{
															alSym("call"),
															"rt_r5_png_unfilter_hw",
															[]any{alSym("or"), alSym("fb"), 256},
															alSym("dp"),
															alSym("rp"),
															alSym("pp"),
															alSym("rb"),
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym(">"), alSym("hd"), 0},
													[]any{alSym("set!"), alSym("done"), alSym("hd")},
												},
											},
										},
									},
									[]any{alSym("windows"), []any{alSym("progn")}},
									[]any{
										alSym("aarch64"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("hd"),
														alSym("i64"),
														[]any{
															alSym("call"),
															"rt_r5_png_unfilter_hw",
															[]any{alSym("or"), alSym("fb"), 256},
															alSym("dp"),
															alSym("rp"),
															alSym("pp"),
															alSym("rb"),
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym(">"), alSym("hd"), 0},
													[]any{alSym("set!"), alSym("done"), alSym("hd")},
												},
											},
										},
									},
									[]any{
										alSym("portable"),
										[]any{
											alSym("let"),
											[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 12}, 0},
												[]any{
													alSym("let*"),
													[]any{
														[]any{
															alSym("hm"),
															alSym("i64"),
															[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0}, 2, 1},
														},
														[]any{
															alSym("hd"),
															alSym("i64"),
															[]any{
																alSym("call"),
																"rt_r5_png_unfilter_hw",
																[]any{alSym("or"), alSym("fb"), []any{alSym("shl"), alSym("hm"), 8}},
																alSym("dp"),
																alSym("rp"),
																alSym("pp"),
																alSym("rb"),
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym(">"), alSym("hd"), 0},
														[]any{alSym("set!"), alSym("done"), alSym("hd")},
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
							[]any{alSym("<"), alSym("done"), alSym("rb")},
							[]any{
								alSym("call-void"),
								"rt_w1r5_png_unfilter_sw",
								alSym("flt"),
								alSym("bpp"),
								alSym("dp"),
								alSym("rp"),
								alSym("pp"),
								alSym("rb"),
								alSym("done"),
							},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// General fallback R5 dispatcher (used only when flt is unknown at compile time or via `apply`).
// local
func xaAirRtW1r5PngRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_png_unfilter",
		[]any{
			[]any{alSym("flt_v"), alSym("val")},
			[]any{alSym("bpp_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("raw"), alSym("val")},
			[]any{alSym("roff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("rb_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("flt_v")}, 7}, 0},
				[]any{alSym("u>"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("flt_v")}, 3}, 6},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("f0"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("flt_v")}, 3},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("f0"), 13},
					[]any{
						alSym("tailcall"),
						"rt_w1r5_inflate_ext",
						alSym("flt_v"),
						alSym("bpp_v"),
						alSym("dst"),
						alSym("doff_v"),
						alSym("raw"),
						alSym("roff_v"),
						alSym("prev"),
						alSym("poff_v"),
						alSym("rb_v"),
						alSym("affine"),
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("f0"), 14},
						[]any{
							alSym("tailcall"),
							"rt_w1r5_jpeg_emit_ext",
							alSym("flt_v"),
							alSym("bpp_v"),
							alSym("dst"),
							alSym("doff_v"),
							alSym("raw"),
							alSym("roff_v"),
							alSym("prev"),
							alSym("poff_v"),
							alSym("rb_v"),
							alSym("affine"),
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("f0"), 15},
							[]any{
								alSym("tailcall"),
								"rt_w1r5_jpeg_enc_row_ext",
								alSym("flt_v"),
								alSym("bpp_v"),
								alSym("dst"),
								alSym("doff_v"),
								alSym("raw"),
								alSym("roff_v"),
								alSym("prev"),
								alSym("poff_v"),
								alSym("rb_v"),
								alSym("affine"),
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("f0"), 16},
								[]any{
									alSym("tailcall"),
									"rt_w1r5_jpeg_dec_ext",
									alSym("flt_v"),
									alSym("bpp_v"),
									alSym("dst"),
									alSym("doff_v"),
									alSym("raw"),
									alSym("roff_v"),
									alSym("prev"),
									alSym("poff_v"),
									alSym("rb_v"),
									alSym("affine"),
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("f0"), 17},
									[]any{
										alSym("tailcall"),
										"rt_w1r5_vp8l_dec_ext",
										alSym("flt_v"),
										alSym("bpp_v"),
										alSym("dst"),
										alSym("doff_v"),
										alSym("raw"),
										alSym("roff_v"),
										alSym("prev"),
										alSym("poff_v"),
										alSym("rb_v"),
										alSym("affine"),
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("f0"), 18},
										[]any{
											alSym("tailcall"),
											"rt_w1r5_vp8l_xform_u8_ext",
											alSym("flt_v"),
											alSym("bpp_v"),
											alSym("dst"),
											alSym("doff_v"),
											alSym("raw"),
											alSym("roff_v"),
											alSym("prev"),
											alSym("poff_v"),
											alSym("rb_v"),
											alSym("affine"),
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("f0"), 19},
											[]any{
												alSym("tailcall"),
												"rt_w1r5_jpeg_prog_ext",
												alSym("flt_v"),
												alSym("bpp_v"),
												alSym("dst"),
												alSym("doff_v"),
												alSym("raw"),
												alSym("roff_v"),
												alSym("prev"),
												alSym("poff_v"),
												alSym("rb_v"),
												alSym("affine"),
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("f0"), 20},
												[]any{
													alSym("tailcall"),
													"rt_w1r5_vp8_ext",
													alSym("flt_v"),
													alSym("bpp_v"),
													alSym("dst"),
													alSym("doff_v"),
													alSym("raw"),
													alSym("roff_v"),
													alSym("prev"),
													alSym("poff_v"),
													alSym("rb_v"),
													alSym("affine"),
												},
												[]any{
													alSym("if"),
													[]any{alSym("and"), []any{alSym(">="), alSym("f0"), 9}, []any{alSym("<="), alSym("f0"), 11}},
													[]any{
														alSym("tailcall"),
														"rt_w1r5_color_ext",
														alSym("flt_v"),
														alSym("bpp_v"),
														alSym("dst"),
														alSym("doff_v"),
														alSym("raw"),
														alSym("roff_v"),
														alSym("prev"),
														alSym("poff_v"),
														alSym("rb_v"),
														alSym("affine"),
													},
													[]any{
														alSym("tailcall"),
														"rt_w1r5_media_ext",
														alSym("flt_v"),
														alSym("bpp_v"),
														alSym("dst"),
														alSym("doff_v"),
														alSym("raw"),
														alSym("roff_v"),
														alSym("prev"),
														alSym("poff_v"),
														alSym("rb_v"),
														alSym("affine"),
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
		[]any{
			alSym("tailcall"),
			"rt_w1r5_png_core",
			alSym("flt_v"),
			alSym("bpp_v"),
			alSym("dst"),
			alSym("doff_v"),
			alSym("raw"),
			alSym("roff_v"),
			alSym("prev"),
			alSym("poff_v"),
			alSym("rb_v"),
			alSym("affine"),
		},
	}
}

// Portable helper: byte-wise floor average of two packed u32 ARGB words.
// local
func xaAirRtW1r5Vp8lAvg2Routine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_vp8l_avg2",
		[]any{[]any{alSym("a"), alSym("i64")}, []any{alSym("b"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("ret"),
			[]any{
				alSym("+"),
				[]any{alSym("and"), alSym("a"), alSym("b")},
				[]any{
					alSym("and"),
					[]any{alSym("shr"), []any{alSym("xor"), alSym("a"), alSym("b")}, 1},
					2139062143,
				},
			},
		},
	}
}

// Portable helper: byte-wise modular add of two packed u32 ARGB words.
// local
func xaAirRtW1r5Vp8lAddRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_vp8l_add",
		[]any{[]any{alSym("a"), alSym("i64")}, []any{alSym("b"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("ret"),
			[]any{
				alSym("and"),
				[]any{
					alSym("xor"),
					[]any{
						alSym("+"),
						[]any{alSym("and"), alSym("a"), 2139062143},
						[]any{alSym("and"), alSym("b"), 2139062143},
					},
					[]any{alSym("and"), []any{alSym("xor"), alSym("a"), alSym("b")}, 2155905152},
				},
				4294967295,
			},
		},
	}
}

// Portable helper: sum of absolute channel differences between two packed u32 ARGB words.
// local
func xaAirRtW1r5Vp8lSadRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_vp8l_sad",
		[]any{[]any{alSym("a"), alSym("i64")}, []any{alSym("b"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("d0"),
					alSym("i64"),
					[]any{alSym("-"), []any{alSym("and"), alSym("a"), 255}, []any{alSym("and"), alSym("b"), 255}},
				},
				[]any{
					alSym("d1"),
					alSym("i64"),
					[]any{
						alSym("-"),
						[]any{alSym("and"), []any{alSym("shr"), alSym("a"), 8}, 255},
						[]any{alSym("and"), []any{alSym("shr"), alSym("b"), 8}, 255},
					},
				},
				[]any{
					alSym("d2"),
					alSym("i64"),
					[]any{
						alSym("-"),
						[]any{alSym("and"), []any{alSym("shr"), alSym("a"), 16}, 255},
						[]any{alSym("and"), []any{alSym("shr"), alSym("b"), 16}, 255},
					},
				},
				[]any{
					alSym("d3"),
					alSym("i64"),
					[]any{
						alSym("-"),
						[]any{alSym("and"), []any{alSym("shr"), alSym("a"), 24}, 255},
						[]any{alSym("and"), []any{alSym("shr"), alSym("b"), 24}, 255},
					},
				},
				[]any{
					alSym("s0"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("d0"), 0},
						[]any{alSym("-"), 0, alSym("d0")},
						alSym("d0"),
					},
				},
				[]any{
					alSym("s1"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("d1"), 0},
						[]any{alSym("-"), 0, alSym("d1")},
						alSym("d1"),
					},
				},
				[]any{
					alSym("s2"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("d2"), 0},
						[]any{alSym("-"), 0, alSym("d2")},
						alSym("d2"),
					},
				},
				[]any{
					alSym("s3"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("d3"), 0},
						[]any{alSym("-"), 0, alSym("d3")},
						alSym("d3"),
					},
				},
			},
			[]any{
				alSym("ret"),
				[]any{
					alSym("+"),
					[]any{alSym("+"), alSym("s0"), alSym("s1")},
					[]any{alSym("+"), alSym("s2"), alSym("s3")},
				},
			},
		},
	}
}

// Portable helper: ClampAddSubtractFull (mode 12) or ClampAddSubtractHalf (mode 13) per channel.
// local
func xaAirRtW1r5Vp8lClampRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_vp8l_clamp",
		[]any{
			[]any{alSym("mode"), alSym("i64")},
			[]any{alSym("l"), alSym("i64")},
			[]any{alSym("tp"), alSym("i64")},
			[]any{alSym("tl"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("out"), alSym("i64"), 0}, []any{alSym("sh"), alSym("i64"), 0}},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("sh"), 32},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("lc"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("shr"), alSym("l"), alSym("sh")}, 255},
						},
						[]any{
							alSym("tc"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("shr"), alSym("tp"), alSym("sh")}, 255},
						},
						[]any{
							alSym("tlc"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("shr"), alSym("tl"), alSym("sh")}, 255},
						},
						[]any{alSym("v"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("mode"), 12},
						[]any{
							alSym("set!"),
							alSym("v"),
							[]any{alSym("-"), []any{alSym("+"), alSym("lc"), alSym("tc")}, alSym("tlc")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("av"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("+"), alSym("lc"), alSym("tc")}, 1},
								},
								[]any{alSym("df"), alSym("i64"), []any{alSym("-"), alSym("av"), alSym("tlc")}},
								[]any{
									alSym("tr"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("df"), 0},
										[]any{alSym("-"), 0, []any{alSym("shr"), []any{alSym("-"), 0, alSym("df")}, 1}},
										[]any{alSym("shr"), alSym("df"), 1},
									},
								},
							},
							[]any{alSym("set!"), alSym("v"), []any{alSym("+"), alSym("av"), alSym("tr")}},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("v"), 0}, []any{alSym("set!"), alSym("v"), 0}},
					[]any{alSym("if"), []any{alSym(">"), alSym("v"), 255}, []any{alSym("set!"), alSym("v"), 255}},
					[]any{
						alSym("set!"),
						alSym("out"),
						[]any{alSym("or"), alSym("out"), []any{alSym("shl"), alSym("v"), alSym("sh")}},
					},
				},
				[]any{alSym("set!"), alSym("sh"), []any{alSym("+"), alSym("sh"), 8}},
			},
			[]any{alSym("ret"), alSym("out")},
		},
	}
}

// Portable exact scalar VP8L inverse transform (op 0..14) on live LE 0xAARRGGBB i32-vec payload.
// local
func xaAirRtW1r5Vp8lSwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_vp8l_xform_sw",
		[]any{
			[]any{alSym("op"), alSym("i64")},
			[]any{alSym("dp"), alSym("i64")},
			[]any{alSym("pp"), alSym("i64")},
			[]any{alSym("px"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("i"), alSym("i64"), 0}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("op"), 0},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("px")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("off"), alSym("i64"), []any{alSym("shl"), alSym("i"), 2}},
							[]any{
								alSym("w"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, alSym("off")},
								},
							},
							[]any{alSym("g"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 8}, 255}},
							[]any{
								alSym("b"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("+"), []any{alSym("and"), alSym("w"), 255}, alSym("g")}, 255},
							},
							[]any{
								alSym("r"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("+"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 16}, 255}, alSym("g")},
									255,
								},
							},
							[]any{
								alSym("nw"),
								alSym("i64"),
								[]any{
									alSym("or"),
									[]any{alSym("and"), alSym("w"), 4278255360},
									[]any{alSym("or"), alSym("b"), []any{alSym("shl"), alSym("r"), 16}},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("dp")},
							alSym("off"),
							[]any{alSym("trunc"), alSym("i32"), alSym("nw")},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 14},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("k"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pp")}, 0},
								},
							},
							[]any{
								alSym("g2r"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("shl"), []any{alSym("and"), alSym("k"), 255}, 56}, 56},
							},
							[]any{
								alSym("g2b"),
								alSym("i64"),
								[]any{
									alSym("sar"),
									[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("k"), 8}, 255}, 56},
									56,
								},
							},
							[]any{
								alSym("r2b"),
								alSym("i64"),
								[]any{
									alSym("sar"),
									[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("k"), 16}, 255}, 56},
									56,
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("px")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("off"), alSym("i64"), []any{alSym("shl"), alSym("i"), 2}},
									[]any{
										alSym("w"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, alSym("off")},
										},
									},
									[]any{
										alSym("gs"),
										alSym("i64"),
										[]any{
											alSym("sar"),
											[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 8}, 255}, 56},
											56,
										},
									},
									[]any{
										alSym("r"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{
												alSym("+"),
												[]any{alSym("and"), []any{alSym("shr"), alSym("w"), 16}, 255},
												[]any{alSym("sar"), []any{alSym("*"), alSym("g2r"), alSym("gs")}, 5},
											},
											255,
										},
									},
									[]any{alSym("rs"), alSym("i64"), []any{alSym("sar"), []any{alSym("shl"), alSym("r"), 56}, 56}},
									[]any{
										alSym("b"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{
												alSym("+"),
												[]any{alSym("and"), alSym("w"), 255},
												[]any{
													alSym("+"),
													[]any{alSym("sar"), []any{alSym("*"), alSym("g2b"), alSym("gs")}, 5},
													[]any{alSym("sar"), []any{alSym("*"), alSym("r2b"), alSym("rs")}, 5},
												},
											},
											255,
										},
									},
									[]any{
										alSym("nw"),
										alSym("i64"),
										[]any{
											alSym("or"),
											[]any{alSym("and"), alSym("w"), 4278255360},
											[]any{alSym("or"), alSym("b"), []any{alSym("shl"), alSym("r"), 16}},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), alSym("dp")},
									alSym("off"),
									[]any{alSym("trunc"), alSym("i32"), alSym("nw")},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("px")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("off"), alSym("i64"), []any{alSym("shl"), alSym("i"), 2}},
								[]any{
									alSym("res"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("dp")}, alSym("off")},
									},
								},
								[]any{alSym("p"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("op"), 1},
								[]any{
									alSym("set!"),
									alSym("p"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i32"),
											[]any{alSym("i64->ptr"), alSym("dp")},
											[]any{alSym("-"), alSym("off"), 4},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("op"), 2},
									[]any{
										alSym("set!"),
										alSym("p"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i32"),
												[]any{alSym("i64->ptr"), alSym("pp")},
												[]any{alSym("+"), alSym("off"), 4},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("op"), 3},
										[]any{
											alSym("set!"),
											alSym("p"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), alSym("pp")},
													[]any{alSym("+"), alSym("off"), 8},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("op"), 4},
											[]any{
												alSym("set!"),
												alSym("p"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pp")}, alSym("off")},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("op"), 5},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("l"),
															alSym("i64"),
															[]any{
																alSym("zext"),
																alSym("i64"),
																[]any{
																	alSym("load"),
																	alSym("i32"),
																	[]any{alSym("i64->ptr"), alSym("dp")},
																	[]any{alSym("-"), alSym("off"), 4},
																},
															},
														},
														[]any{
															alSym("tp"),
															alSym("i64"),
															[]any{
																alSym("zext"),
																alSym("i64"),
																[]any{
																	alSym("load"),
																	alSym("i32"),
																	[]any{alSym("i64->ptr"), alSym("pp")},
																	[]any{alSym("+"), alSym("off"), 4},
																},
															},
														},
														[]any{
															alSym("tr"),
															alSym("i64"),
															[]any{
																alSym("zext"),
																alSym("i64"),
																[]any{
																	alSym("load"),
																	alSym("i32"),
																	[]any{alSym("i64->ptr"), alSym("pp")},
																	[]any{alSym("+"), alSym("off"), 8},
																},
															},
														},
													},
													[]any{
														alSym("set!"),
														alSym("p"),
														[]any{
															alSym("call"),
															"rt_w1r5_vp8l_avg2",
															[]any{alSym("call"), "rt_w1r5_vp8l_avg2", alSym("l"), alSym("tr")},
															alSym("tp"),
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("op"), 6},
													[]any{
														alSym("set!"),
														alSym("p"),
														[]any{
															alSym("call"),
															"rt_w1r5_vp8l_avg2",
															[]any{
																alSym("zext"),
																alSym("i64"),
																[]any{
																	alSym("load"),
																	alSym("i32"),
																	[]any{alSym("i64->ptr"), alSym("dp")},
																	[]any{alSym("-"), alSym("off"), 4},
																},
															},
															[]any{
																alSym("zext"),
																alSym("i64"),
																[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pp")}, alSym("off")},
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("op"), 7},
														[]any{
															alSym("set!"),
															alSym("p"),
															[]any{
																alSym("call"),
																"rt_w1r5_vp8l_avg2",
																[]any{
																	alSym("zext"),
																	alSym("i64"),
																	[]any{
																		alSym("load"),
																		alSym("i32"),
																		[]any{alSym("i64->ptr"), alSym("dp")},
																		[]any{alSym("-"), alSym("off"), 4},
																	},
																},
																[]any{
																	alSym("zext"),
																	alSym("i64"),
																	[]any{
																		alSym("load"),
																		alSym("i32"),
																		[]any{alSym("i64->ptr"), alSym("pp")},
																		[]any{alSym("+"), alSym("off"), 4},
																	},
																},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("op"), 8},
															[]any{
																alSym("set!"),
																alSym("p"),
																[]any{
																	alSym("call"),
																	"rt_w1r5_vp8l_avg2",
																	[]any{
																		alSym("zext"),
																		alSym("i64"),
																		[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pp")}, alSym("off")},
																	},
																	[]any{
																		alSym("zext"),
																		alSym("i64"),
																		[]any{
																			alSym("load"),
																			alSym("i32"),
																			[]any{alSym("i64->ptr"), alSym("pp")},
																			[]any{alSym("+"), alSym("off"), 4},
																		},
																	},
																},
															},
															[]any{
																alSym("if"),
																[]any{alSym("=="), alSym("op"), 9},
																[]any{
																	alSym("set!"),
																	alSym("p"),
																	[]any{
																		alSym("call"),
																		"rt_w1r5_vp8l_avg2",
																		[]any{
																			alSym("zext"),
																			alSym("i64"),
																			[]any{
																				alSym("load"),
																				alSym("i32"),
																				[]any{alSym("i64->ptr"), alSym("pp")},
																				[]any{alSym("+"), alSym("off"), 4},
																			},
																		},
																		[]any{
																			alSym("zext"),
																			alSym("i64"),
																			[]any{
																				alSym("load"),
																				alSym("i32"),
																				[]any{alSym("i64->ptr"), alSym("pp")},
																				[]any{alSym("+"), alSym("off"), 8},
																			},
																		},
																	},
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("=="), alSym("op"), 10},
																	[]any{
																		alSym("let"),
																		[]any{
																			[]any{
																				alSym("a1"),
																				alSym("i64"),
																				[]any{
																					alSym("call"),
																					"rt_w1r5_vp8l_avg2",
																					[]any{
																						alSym("zext"),
																						alSym("i64"),
																						[]any{
																							alSym("load"),
																							alSym("i32"),
																							[]any{alSym("i64->ptr"), alSym("dp")},
																							[]any{alSym("-"), alSym("off"), 4},
																						},
																					},
																					[]any{
																						alSym("zext"),
																						alSym("i64"),
																						[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pp")}, alSym("off")},
																					},
																				},
																			},
																			[]any{
																				alSym("a2"),
																				alSym("i64"),
																				[]any{
																					alSym("call"),
																					"rt_w1r5_vp8l_avg2",
																					[]any{
																						alSym("zext"),
																						alSym("i64"),
																						[]any{
																							alSym("load"),
																							alSym("i32"),
																							[]any{alSym("i64->ptr"), alSym("pp")},
																							[]any{alSym("+"), alSym("off"), 4},
																						},
																					},
																					[]any{
																						alSym("zext"),
																						alSym("i64"),
																						[]any{
																							alSym("load"),
																							alSym("i32"),
																							[]any{alSym("i64->ptr"), alSym("pp")},
																							[]any{alSym("+"), alSym("off"), 8},
																						},
																					},
																				},
																			},
																		},
																		[]any{
																			alSym("set!"),
																			alSym("p"),
																			[]any{alSym("call"), "rt_w1r5_vp8l_avg2", alSym("a1"), alSym("a2")},
																		},
																	},
																	[]any{
																		alSym("if"),
																		[]any{alSym("=="), alSym("op"), 11},
																		[]any{
																			alSym("let*"),
																			[]any{
																				[]any{
																					alSym("l"),
																					alSym("i64"),
																					[]any{
																						alSym("zext"),
																						alSym("i64"),
																						[]any{
																							alSym("load"),
																							alSym("i32"),
																							[]any{alSym("i64->ptr"), alSym("dp")},
																							[]any{alSym("-"), alSym("off"), 4},
																						},
																					},
																				},
																				[]any{
																					alSym("tl"),
																					alSym("i64"),
																					[]any{
																						alSym("zext"),
																						alSym("i64"),
																						[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pp")}, alSym("off")},
																					},
																				},
																				[]any{
																					alSym("tp"),
																					alSym("i64"),
																					[]any{
																						alSym("zext"),
																						alSym("i64"),
																						[]any{
																							alSym("load"),
																							alSym("i32"),
																							[]any{alSym("i64->ptr"), alSym("pp")},
																							[]any{alSym("+"), alSym("off"), 4},
																						},
																					},
																				},
																				[]any{
																					alSym("pl"),
																					alSym("i64"),
																					[]any{alSym("call"), "rt_w1r5_vp8l_sad", alSym("tp"), alSym("tl")},
																				},
																				[]any{
																					alSym("pt"),
																					alSym("i64"),
																					[]any{alSym("call"), "rt_w1r5_vp8l_sad", alSym("l"), alSym("tl")},
																				},
																			},
																			[]any{
																				alSym("set!"),
																				alSym("p"),
																				[]any{alSym("if"), []any{alSym("<"), alSym("pl"), alSym("pt")}, alSym("l"), alSym("tp")},
																			},
																		},
																		[]any{
																			alSym("let"),
																			[]any{
																				[]any{
																					alSym("l"),
																					alSym("i64"),
																					[]any{
																						alSym("zext"),
																						alSym("i64"),
																						[]any{
																							alSym("load"),
																							alSym("i32"),
																							[]any{alSym("i64->ptr"), alSym("dp")},
																							[]any{alSym("-"), alSym("off"), 4},
																						},
																					},
																				},
																				[]any{
																					alSym("tl"),
																					alSym("i64"),
																					[]any{
																						alSym("zext"),
																						alSym("i64"),
																						[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pp")}, alSym("off")},
																					},
																				},
																				[]any{
																					alSym("tp"),
																					alSym("i64"),
																					[]any{
																						alSym("zext"),
																						alSym("i64"),
																						[]any{
																							alSym("load"),
																							alSym("i32"),
																							[]any{alSym("i64->ptr"), alSym("pp")},
																							[]any{alSym("+"), alSym("off"), 4},
																						},
																					},
																				},
																			},
																			[]any{
																				alSym("set!"),
																				alSym("p"),
																				[]any{alSym("call"), "rt_w1r5_vp8l_clamp", alSym("op"), alSym("l"), alSym("tp"), alSym("tl")},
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
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								alSym("off"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{alSym("call"), "rt_w1r5_vp8l_add", alSym("res"), alSym("p")},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
			},
		},
	}
}

// Checked VP8L inverse transform entrypoint: validates tags, wrap-free bounds, aliasing, fuel, and dispatches HW.
// local
func xaAirRtW1r5Vp8lRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_vp8l_xform",
		[]any{
			[]any{alSym("op_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("prev"), alSym("val")},
			[]any{alSym("poff_v"), alSym("val")},
			[]any{alSym("px_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						184,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
							248,
						},
						184,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("pw")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("op_v")}, 7}, 0},
				[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("doff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("poff_v")},
								[]any{alSym("val->i64"), alSym("px_v")},
							},
						},
						7,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("op"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("op_v")}, 3},
					},
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("poff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("poff_v")}, 3},
					},
					[]any{
						alSym("px"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("px_v")}, 3},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u>"), alSym("op"), 14},
						[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
						[]any{alSym("u>"), alSym("px"), []any{alSym("-"), alSym("dlen"), alSym("doff")}},
						[]any{alSym("u>"), alSym("poff"), alSym("plen")},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("px"), 0}, []any{alSym("ret"), alSym("dst")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rd_l"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("op"), 1},
									[]any{alSym("=="), alSym("op"), 5},
									[]any{alSym("=="), alSym("op"), 6},
									[]any{alSym("=="), alSym("op"), 7},
									[]any{alSym("=="), alSym("op"), 10},
									[]any{alSym("=="), alSym("op"), 11},
									[]any{alSym("=="), alSym("op"), 12},
									[]any{alSym("=="), alSym("op"), 13},
								},
								1,
								0,
							},
						},
						[]any{alSym("pspan"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("!="), alSym("rd_l"), 0}, []any{alSym("<"), alSym("doff"), 1}},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("op"), 14},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("poff"), alSym("plen")},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
							[]any{alSym("set!"), alSym("pspan"), 1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("op"), 4}, []any{alSym("=="), alSym("op"), 6}},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("px"), []any{alSym("-"), alSym("plen"), alSym("poff")}},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
								[]any{alSym("set!"), alSym("pspan"), alSym("px")},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("op"), 2},
									[]any{alSym("=="), alSym("op"), 7},
									[]any{alSym("=="), alSym("op"), 8},
									[]any{alSym("=="), alSym("op"), 11},
									[]any{alSym("=="), alSym("op"), 12},
									[]any{alSym("=="), alSym("op"), 13},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("u>="), alSym("poff"), alSym("plen")},
											[]any{
												alSym("u>"),
												alSym("px"),
												[]any{alSym("-"), []any{alSym("-"), alSym("plen"), alSym("poff")}, 1},
											},
										},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
									[]any{alSym("set!"), alSym("pspan"), []any{alSym("+"), alSym("px"), 1}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("op"), 3},
										[]any{alSym("=="), alSym("op"), 5},
										[]any{alSym("=="), alSym("op"), 9},
										[]any{alSym("=="), alSym("op"), 10},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("<"), alSym("plen"), 2},
												[]any{alSym("u>"), alSym("poff"), []any{alSym("-"), alSym("plen"), 2}},
												[]any{
													alSym("u>"),
													alSym("px"),
													[]any{alSym("-"), []any{alSym("-"), alSym("plen"), 2}, alSym("poff")},
												},
											},
											[]any{alSym("tailcall"), "rt_prim_oob_val"},
										},
										[]any{alSym("set!"), alSym("pspan"), []any{alSym("+"), alSym("px"), 2}},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sb"), 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("px"), 4}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("p_ov"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">"), alSym("pspan"), 0},
										[]any{alSym("=="), alSym("dw"), alSym("pw")},
										[]any{
											alSym("or"),
											[]any{
												alSym("and"),
												[]any{alSym("u<"), alSym("poff"), alSym("doff")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("doff"), alSym("poff")}, alSym("pspan")},
											},
											[]any{
												alSym("and"),
												[]any{alSym("u<="), alSym("doff"), alSym("poff")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("poff"), alSym("doff")}, alSym("px")},
											},
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("in_p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("affine"), 0},
										[]any{alSym("!="), alSym("sb"), 2},
										[]any{alSym("=="), alSym("p_ov"), 0},
										[]any{
											alSym("=="),
											[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
											1,
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("in_p"), 0},
									alSym("dst"),
									[]any{alSym("call"), "rt_w1f_clone_i32v", alSym("dst"), alSym("dlen"), alSym("sb")},
								},
							},
							[]any{
								alSym("dp"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11},
									[]any{alSym("shl"), alSym("doff"), 2},
								},
							},
							[]any{
								alSym("pp"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("val->i64"), alSym("prev")}, 11},
									[]any{alSym("shl"), alSym("poff"), 2},
								},
							},
							[]any{alSym("done"), alSym("i64"), 0},
						},
						[]any{
							alSym("impl"),
							[]any{
								alSym("wasm32"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 1}, 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("hd"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_r5_vp8l_xform_hw",
													[]any{alSym("or"), alSym("op"), 256},
													alSym("dp"),
													alSym("pp"),
													alSym("px"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("hd"), 0},
											[]any{alSym("set!"), alSym("done"), alSym("hd")},
										},
									},
								},
							},
							[]any{alSym("windows"), []any{alSym("progn")}},
							[]any{
								alSym("aarch64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("hd"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_r5_vp8l_xform_hw",
													[]any{alSym("or"), alSym("op"), 256},
													alSym("dp"),
													alSym("pp"),
													alSym("px"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("hd"), 0},
											[]any{alSym("set!"), alSym("done"), alSym("hd")},
										},
									},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("let"),
									[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 12}, 0},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("hm"),
													alSym("i64"),
													[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0}, 2, 1},
												},
												[]any{
													alSym("hd"),
													alSym("i64"),
													[]any{
														alSym("call"),
														"rt_r5_vp8l_xform_hw",
														[]any{alSym("or"), alSym("op"), []any{alSym("shl"), alSym("hm"), 8}},
														alSym("dp"),
														alSym("pp"),
														alSym("px"),
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("hd"), 0},
												[]any{alSym("set!"), alSym("done"), alSym("hd")},
											},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("done"), alSym("px")},
							[]any{
								alSym("call-void"),
								"rt_w1r5_vp8l_xform_sw",
								alSym("op"),
								[]any{alSym("+"), alSym("dp"), []any{alSym("shl"), alSym("done"), 2}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("op"), 14},
									alSym("pp"),
									[]any{alSym("+"), alSym("pp"), []any{alSym("shl"), alSym("done"), 2}},
								},
								[]any{alSym("-"), alSym("px"), alSym("done")},
							},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// Helper: clamp a signed i64 sample to [0, 255].
// local
func xaAirRtW1r5Clamp255Routine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_clamp255",
		[]any{[]any{alSym("v"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("if"), []any{alSym("<"), alSym("v"), 0}, []any{alSym("ret"), 0}},
		[]any{alSym("if"), []any{alSym(">"), alSym("v"), 255}, []any{alSym("ret"), 255}},
		[]any{alSym("ret"), alSym("v")},
	}
}

// Exact 64-bit scalar Loeffler 8x8 IDCT (Pass 1 cols into stack scratch, Pass 2 rows into packed i32 dst).
// local
func xaAirRtW1r5IdctSwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_idct8x8_sw",
		[]any{
			[]any{alSym("dp"), alSym("i64")},
			[]any{alSym("stride4"), alSym("i64")},
			[]any{alSym("cp"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("ws"), alSym("ptr"), []any{alSym("alloca"), 512}},
				[]any{alSym("c"), alSym("i64"), 0},
				[]any{alSym("r"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("c"), 8},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("b"), alSym("i64"), []any{alSym("shl"), alSym("c"), 3}},
						[]any{
							alSym("d0"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cp")}, alSym("b")},
						},
						[]any{
							alSym("d1"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("cp")},
								[]any{alSym("+"), alSym("b"), 64},
							},
						},
						[]any{
							alSym("d2"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("cp")},
								[]any{alSym("+"), alSym("b"), 128},
							},
						},
						[]any{
							alSym("d3"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("cp")},
								[]any{alSym("+"), alSym("b"), 192},
							},
						},
						[]any{
							alSym("d4"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("cp")},
								[]any{alSym("+"), alSym("b"), 256},
							},
						},
						[]any{
							alSym("d5"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("cp")},
								[]any{alSym("+"), alSym("b"), 320},
							},
						},
						[]any{
							alSym("d6"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("cp")},
								[]any{alSym("+"), alSym("b"), 384},
							},
						},
						[]any{
							alSym("d7"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("cp")},
								[]any{alSym("+"), alSym("b"), 448},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("or"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), alSym("d1"), alSym("d2")},
									[]any{alSym("or"), alSym("d3"), alSym("d4")},
								},
								[]any{alSym("or"), []any{alSym("or"), alSym("d5"), alSym("d6")}, alSym("d7")},
							},
							0,
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("dc"), alSym("i64"), []any{alSym("shl"), alSym("d0"), 2}}},
							[]any{alSym("store"), alSym("i64"), alSym("ws"), alSym("b"), alSym("dc")},
							[]any{alSym("store"), alSym("i64"), alSym("ws"), []any{alSym("+"), alSym("b"), 64}, alSym("dc")},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ws"),
								[]any{alSym("+"), alSym("b"), 128},
								alSym("dc"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ws"),
								[]any{alSym("+"), alSym("b"), 192},
								alSym("dc"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ws"),
								[]any{alSym("+"), alSym("b"), 256},
								alSym("dc"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ws"),
								[]any{alSym("+"), alSym("b"), 320},
								alSym("dc"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ws"),
								[]any{alSym("+"), alSym("b"), 384},
								alSym("dc"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ws"),
								[]any{alSym("+"), alSym("b"), 448},
								alSym("dc"),
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("z1"),
									alSym("i64"),
									[]any{alSym("*"), []any{alSym("+"), alSym("d2"), alSym("d6")}, 4433},
								},
								[]any{
									alSym("tmp2"),
									alSym("i64"),
									[]any{alSym("+"), alSym("z1"), []any{alSym("*"), alSym("d6"), -15137}},
								},
								[]any{
									alSym("tmp3"),
									alSym("i64"),
									[]any{alSym("+"), alSym("z1"), []any{alSym("*"), alSym("d2"), 6270}},
								},
								[]any{
									alSym("tmp0"),
									alSym("i64"),
									[]any{alSym("shl"), []any{alSym("+"), alSym("d0"), alSym("d4")}, 13},
								},
								[]any{
									alSym("tmp1"),
									alSym("i64"),
									[]any{alSym("shl"), []any{alSym("-"), alSym("d0"), alSym("d4")}, 13},
								},
								[]any{alSym("t10"), alSym("i64"), []any{alSym("+"), alSym("tmp0"), alSym("tmp3")}},
								[]any{alSym("t13"), alSym("i64"), []any{alSym("-"), alSym("tmp0"), alSym("tmp3")}},
								[]any{alSym("t11"), alSym("i64"), []any{alSym("+"), alSym("tmp1"), alSym("tmp2")}},
								[]any{alSym("t12"), alSym("i64"), []any{alSym("-"), alSym("tmp1"), alSym("tmp2")}},
								[]any{alSym("oz1"), alSym("i64"), []any{alSym("+"), alSym("d7"), alSym("d1")}},
								[]any{alSym("oz2"), alSym("i64"), []any{alSym("+"), alSym("d5"), alSym("d3")}},
								[]any{alSym("oz3"), alSym("i64"), []any{alSym("+"), alSym("d7"), alSym("d3")}},
								[]any{alSym("oz4"), alSym("i64"), []any{alSym("+"), alSym("d5"), alSym("d1")}},
								[]any{
									alSym("oz5"),
									alSym("i64"),
									[]any{alSym("*"), []any{alSym("+"), alSym("oz3"), alSym("oz4")}, 9633},
								},
								[]any{alSym("mz1"), alSym("i64"), []any{alSym("*"), alSym("oz1"), -7373}},
								[]any{alSym("mz2"), alSym("i64"), []any{alSym("*"), alSym("oz2"), -20995}},
								[]any{
									alSym("mz3"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("*"), alSym("oz3"), -16069}, alSym("oz5")},
								},
								[]any{
									alSym("mz4"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("*"), alSym("oz4"), -3196}, alSym("oz5")},
								},
								[]any{
									alSym("s0"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("*"), alSym("d7"), 2446},
										[]any{alSym("+"), alSym("mz1"), alSym("mz3")},
									},
								},
								[]any{
									alSym("s1"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("*"), alSym("d5"), 16819},
										[]any{alSym("+"), alSym("mz2"), alSym("mz4")},
									},
								},
								[]any{
									alSym("s2"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("*"), alSym("d3"), 25172},
										[]any{alSym("+"), alSym("mz2"), alSym("mz3")},
									},
								},
								[]any{
									alSym("s3"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("*"), alSym("d1"), 12299},
										[]any{alSym("+"), alSym("mz1"), alSym("mz4")},
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ws"),
								alSym("b"),
								[]any{alSym("sar"), []any{alSym("+"), []any{alSym("+"), alSym("t10"), alSym("s3")}, 1024}, 11},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ws"),
								[]any{alSym("+"), alSym("b"), 64},
								[]any{alSym("sar"), []any{alSym("+"), []any{alSym("+"), alSym("t11"), alSym("s2")}, 1024}, 11},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ws"),
								[]any{alSym("+"), alSym("b"), 128},
								[]any{alSym("sar"), []any{alSym("+"), []any{alSym("+"), alSym("t12"), alSym("s1")}, 1024}, 11},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ws"),
								[]any{alSym("+"), alSym("b"), 192},
								[]any{alSym("sar"), []any{alSym("+"), []any{alSym("+"), alSym("t13"), alSym("s0")}, 1024}, 11},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ws"),
								[]any{alSym("+"), alSym("b"), 256},
								[]any{alSym("sar"), []any{alSym("+"), []any{alSym("-"), alSym("t13"), alSym("s0")}, 1024}, 11},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ws"),
								[]any{alSym("+"), alSym("b"), 320},
								[]any{alSym("sar"), []any{alSym("+"), []any{alSym("-"), alSym("t12"), alSym("s1")}, 1024}, 11},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ws"),
								[]any{alSym("+"), alSym("b"), 384},
								[]any{alSym("sar"), []any{alSym("+"), []any{alSym("-"), alSym("t11"), alSym("s2")}, 1024}, 11},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ws"),
								[]any{alSym("+"), alSym("b"), 448},
								[]any{alSym("sar"), []any{alSym("+"), []any{alSym("-"), alSym("t10"), alSym("s3")}, 1024}, 11},
							},
						},
					},
				},
				[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("r"), 8},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("rb"), alSym("i64"), []any{alSym("shl"), alSym("r"), 6}},
						[]any{
							alSym("doff"),
							alSym("i64"),
							[]any{alSym("shl"), []any{alSym("*"), alSym("r"), alSym("stride4")}, 2},
						},
						[]any{alSym("w0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ws"), alSym("rb")}},
						[]any{
							alSym("w1"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), alSym("ws"), []any{alSym("+"), alSym("rb"), 8}},
						},
						[]any{
							alSym("w2"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), alSym("ws"), []any{alSym("+"), alSym("rb"), 16}},
						},
						[]any{
							alSym("w3"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), alSym("ws"), []any{alSym("+"), alSym("rb"), 24}},
						},
						[]any{
							alSym("w4"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), alSym("ws"), []any{alSym("+"), alSym("rb"), 32}},
						},
						[]any{
							alSym("w5"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), alSym("ws"), []any{alSym("+"), alSym("rb"), 40}},
						},
						[]any{
							alSym("w6"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), alSym("ws"), []any{alSym("+"), alSym("rb"), 48}},
						},
						[]any{
							alSym("w7"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), alSym("ws"), []any{alSym("+"), alSym("rb"), 56}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("or"),
								[]any{
									alSym("or"),
									[]any{alSym("or"), alSym("w1"), alSym("w2")},
									[]any{alSym("or"), alSym("w3"), alSym("w4")},
								},
								[]any{alSym("or"), []any{alSym("or"), alSym("w5"), alSym("w6")}, alSym("w7")},
							},
							0,
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("v"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1r5_clamp255",
										[]any{alSym("+"), 128, []any{alSym("sar"), []any{alSym("+"), alSym("w0"), 16}, 5}},
									},
								},
								[]any{
									alSym("pw"),
									alSym("i64"),
									[]any{
										alSym("or"),
										alSym("v"),
										[]any{
											alSym("or"),
											[]any{alSym("shl"), alSym("v"), 8},
											[]any{alSym("or"), []any{alSym("shl"), alSym("v"), 16}, []any{alSym("shl"), alSym("v"), 24}},
										},
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								alSym("doff"),
								[]any{alSym("trunc"), alSym("i32"), alSym("pw")},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("doff"), 4},
								[]any{alSym("trunc"), alSym("i32"), alSym("pw")},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("z1"),
									alSym("i64"),
									[]any{alSym("*"), []any{alSym("+"), alSym("w2"), alSym("w6")}, 4433},
								},
								[]any{
									alSym("tmp2"),
									alSym("i64"),
									[]any{alSym("+"), alSym("z1"), []any{alSym("*"), alSym("w6"), -15137}},
								},
								[]any{
									alSym("tmp3"),
									alSym("i64"),
									[]any{alSym("+"), alSym("z1"), []any{alSym("*"), alSym("w2"), 6270}},
								},
								[]any{
									alSym("tmp0"),
									alSym("i64"),
									[]any{alSym("shl"), []any{alSym("+"), alSym("w0"), alSym("w4")}, 13},
								},
								[]any{
									alSym("tmp1"),
									alSym("i64"),
									[]any{alSym("shl"), []any{alSym("-"), alSym("w0"), alSym("w4")}, 13},
								},
								[]any{alSym("t10"), alSym("i64"), []any{alSym("+"), alSym("tmp0"), alSym("tmp3")}},
								[]any{alSym("t13"), alSym("i64"), []any{alSym("-"), alSym("tmp0"), alSym("tmp3")}},
								[]any{alSym("t11"), alSym("i64"), []any{alSym("+"), alSym("tmp1"), alSym("tmp2")}},
								[]any{alSym("t12"), alSym("i64"), []any{alSym("-"), alSym("tmp1"), alSym("tmp2")}},
								[]any{alSym("oz1"), alSym("i64"), []any{alSym("+"), alSym("w7"), alSym("w1")}},
								[]any{alSym("oz2"), alSym("i64"), []any{alSym("+"), alSym("w5"), alSym("w3")}},
								[]any{alSym("oz3"), alSym("i64"), []any{alSym("+"), alSym("w7"), alSym("w3")}},
								[]any{alSym("oz4"), alSym("i64"), []any{alSym("+"), alSym("w5"), alSym("w1")}},
								[]any{
									alSym("oz5"),
									alSym("i64"),
									[]any{alSym("*"), []any{alSym("+"), alSym("oz3"), alSym("oz4")}, 9633},
								},
								[]any{alSym("mz1"), alSym("i64"), []any{alSym("*"), alSym("oz1"), -7373}},
								[]any{alSym("mz2"), alSym("i64"), []any{alSym("*"), alSym("oz2"), -20995}},
								[]any{
									alSym("mz3"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("*"), alSym("oz3"), -16069}, alSym("oz5")},
								},
								[]any{
									alSym("mz4"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("*"), alSym("oz4"), -3196}, alSym("oz5")},
								},
								[]any{
									alSym("s0"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("*"), alSym("w7"), 2446},
										[]any{alSym("+"), alSym("mz1"), alSym("mz3")},
									},
								},
								[]any{
									alSym("s1"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("*"), alSym("w5"), 16819},
										[]any{alSym("+"), alSym("mz2"), alSym("mz4")},
									},
								},
								[]any{
									alSym("s2"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("*"), alSym("w3"), 25172},
										[]any{alSym("+"), alSym("mz2"), alSym("mz3")},
									},
								},
								[]any{
									alSym("s3"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("*"), alSym("w1"), 12299},
										[]any{alSym("+"), alSym("mz1"), alSym("mz4")},
									},
								},
								[]any{
									alSym("p0"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1r5_clamp255",
										[]any{
											alSym("+"),
											128,
											[]any{alSym("sar"), []any{alSym("+"), []any{alSym("+"), alSym("t10"), alSym("s3")}, 131072}, 18},
										},
									},
								},
								[]any{
									alSym("p1"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1r5_clamp255",
										[]any{
											alSym("+"),
											128,
											[]any{alSym("sar"), []any{alSym("+"), []any{alSym("+"), alSym("t11"), alSym("s2")}, 131072}, 18},
										},
									},
								},
								[]any{
									alSym("p2"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1r5_clamp255",
										[]any{
											alSym("+"),
											128,
											[]any{alSym("sar"), []any{alSym("+"), []any{alSym("+"), alSym("t12"), alSym("s1")}, 131072}, 18},
										},
									},
								},
								[]any{
									alSym("p3"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1r5_clamp255",
										[]any{
											alSym("+"),
											128,
											[]any{alSym("sar"), []any{alSym("+"), []any{alSym("+"), alSym("t13"), alSym("s0")}, 131072}, 18},
										},
									},
								},
								[]any{
									alSym("p4"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1r5_clamp255",
										[]any{
											alSym("+"),
											128,
											[]any{alSym("sar"), []any{alSym("+"), []any{alSym("-"), alSym("t13"), alSym("s0")}, 131072}, 18},
										},
									},
								},
								[]any{
									alSym("p5"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1r5_clamp255",
										[]any{
											alSym("+"),
											128,
											[]any{alSym("sar"), []any{alSym("+"), []any{alSym("-"), alSym("t12"), alSym("s1")}, 131072}, 18},
										},
									},
								},
								[]any{
									alSym("p6"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1r5_clamp255",
										[]any{
											alSym("+"),
											128,
											[]any{alSym("sar"), []any{alSym("+"), []any{alSym("-"), alSym("t11"), alSym("s2")}, 131072}, 18},
										},
									},
								},
								[]any{
									alSym("p7"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1r5_clamp255",
										[]any{
											alSym("+"),
											128,
											[]any{alSym("sar"), []any{alSym("+"), []any{alSym("-"), alSym("t10"), alSym("s3")}, 131072}, 18},
										},
									},
								},
								[]any{
									alSym("pw0"),
									alSym("i64"),
									[]any{
										alSym("or"),
										alSym("p0"),
										[]any{
											alSym("or"),
											[]any{alSym("shl"), alSym("p1"), 8},
											[]any{alSym("or"), []any{alSym("shl"), alSym("p2"), 16}, []any{alSym("shl"), alSym("p3"), 24}},
										},
									},
								},
								[]any{
									alSym("pw1"),
									alSym("i64"),
									[]any{
										alSym("or"),
										alSym("p4"),
										[]any{
											alSym("or"),
											[]any{alSym("shl"), alSym("p5"), 8},
											[]any{alSym("or"), []any{alSym("shl"), alSym("p6"), 16}, []any{alSym("shl"), alSym("p7"), 24}},
										},
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								alSym("doff"),
								[]any{alSym("trunc"), alSym("i32"), alSym("pw0")},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("dp")},
								[]any{alSym("+"), alSym("doff"), 4},
								[]any{alSym("trunc"), alSym("i32"), alSym("pw1")},
							},
						},
					},
				},
				[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
			},
		},
	}
}

// Checked JPEG 8x8 IDCT entrypoint: validates tags (i64-vec=136), bounds, [-2147483647,2147483647] domain, fuel.
// local
func xaAirRtW1r5IdctRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_idct8x8",
		[]any{
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("stride4_v"), alSym("val")},
			[]any{alSym("coeffs"), alSym("val")},
			[]any{alSym("coff_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
				[]any{alSym("cw"), alSym("i64"), []any{alSym("val->i64"), alSym("coeffs")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						184,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("cw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, -5},
							248,
						},
						136,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("cw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("doff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("stride4_v")},
								[]any{alSym("val->i64"), alSym("coff_v")},
							},
						},
						7,
					},
					0,
				},
				[]any{alSym("tailcall"), "rt_prim_oob_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("stride4"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("stride4_v")}, 3},
					},
					[]any{
						alSym("coff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("coff_v")}, 3},
					},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{
						alSym("clen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
						[]any{alSym("<"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, 2},
						[]any{alSym("<"), alSym("stride4"), 2},
						[]any{
							alSym("u>"),
							alSym("stride4"),
							[]any{alSym("udiv"), []any{alSym("-"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, 2}, 7},
						},
						[]any{alSym("u>"), alSym("coff"), alSym("clen")},
						[]any{alSym("<"), []any{alSym("-"), alSym("clen"), alSym("coff")}, 64},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", 8},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("in_p"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("affine"), 0},
									[]any{alSym("!="), alSym("sb"), 2},
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
										1,
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("in_p"), 0},
								alSym("dst"),
								[]any{alSym("call"), "rt_w1f_clone_i32v", alSym("dst"), alSym("dlen"), alSym("sb")},
							},
						},
						[]any{
							alSym("dp"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11},
								[]any{alSym("shl"), alSym("doff"), 2},
							},
						},
						[]any{
							alSym("cp"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("val->i64"), alSym("coeffs")}, 11},
								[]any{alSym("shl"), alSym("coff"), 3},
							},
						},
						[]any{alSym("done"), alSym("i64"), 0},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("wasm32"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 1}, 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("hd"),
											alSym("i64"),
											[]any{alSym("call"), "rt_r5_idct8x8_hw", alSym("dp"), alSym("stride4"), alSym("cp"), 1},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("hd"), 0},
										[]any{alSym("set!"), alSym("done"), alSym("hd")},
									},
								},
							},
						},
						[]any{alSym("windows"), []any{alSym("progn")}},
						[]any{
							alSym("aarch64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("hd"),
											alSym("i64"),
											[]any{alSym("call"), "rt_r5_idct8x8_hw", alSym("dp"), alSym("stride4"), alSym("cp"), 1},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("hd"), 0},
										[]any{alSym("set!"), alSym("done"), alSym("hd")},
									},
								},
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("let"),
								[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 12}, 0},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("hm"),
												alSym("i64"),
												[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0}, 2, 1},
											},
											[]any{
												alSym("hd"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_r5_idct8x8_hw",
													alSym("dp"),
													alSym("stride4"),
													alSym("cp"),
													alSym("hm"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("hd"), 0},
											[]any{alSym("set!"), alSym("done"), alSym("hd")},
										},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("done"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("k"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("k"), 64},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("cv"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("cp")},
												[]any{alSym("shl"), alSym("k"), 3},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("<"), alSym("cv"), -2147483647},
											[]any{alSym(">"), alSym("cv"), 2147483647},
										},
										[]any{alSym("tailcall"), "rt_prim_oob_val"},
									},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
							},
							[]any{alSym("call-void"), "rt_w1r5_idct8x8_sw", alSym("dp"), alSym("stride4"), alSym("cp")},
						},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
	}
}

// Helper: quantize one Pass-2 FDCT value v with raw quantizer q in 1..255 using exact 24-bit reciprocal table.
// local
func xaAirRtW1r5Quant1Routine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_quant1",
		[]any{
			[]any{alSym("v"), alSym("i64")},
			[]any{alSym("q"), alSym("i64")},
			[]any{alSym("rtab"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("h"), alSym("i64"), []any{alSym("shl"), alSym("q"), 2}},
				[]any{
					alSym("rec"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("rtab")},
							[]any{alSym("shl"), alSym("q"), 2},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("v"), 0},
				[]any{
					alSym("ret"),
					[]any{
						alSym("shr"),
						[]any{
							alSym("*"),
							[]any{alSym("shr"), []any{alSym("+"), alSym("v"), alSym("h")}, 3},
							alSym("rec"),
						},
						24,
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("-"),
						0,
						[]any{
							alSym("shr"),
							[]any{
								alSym("*"),
								[]any{alSym("shr"), []any{alSym("+"), []any{alSym("-"), 0, alSym("v")}, alSym("h")}, 3},
								alSym("rec"),
							},
							24,
						},
					},
				},
			},
		},
	}
}

// Helper: map natural index (0..63) to JPEG zigzag index (0..63).
// local
func xaAirRtW1r5NatToZzRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_nat_to_zz",
		[]any{[]any{alSym("nat"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("r"), alSym("i64"), []any{alSym("shr"), alSym("nat"), 3}},
				[]any{alSym("c"), alSym("i64"), []any{alSym("and"), alSym("nat"), 7}},
				[]any{
					alSym("s"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("shr"), alSym("nat"), 3}, []any{alSym("and"), alSym("nat"), 7}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("s"), 7},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tri"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("*"), alSym("s"), []any{alSym("+"), alSym("s"), 1}}, 1},
						},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("s"), 1}, 0},
							[]any{alSym("+"), alSym("tri"), alSym("c")},
							[]any{alSym("+"), alSym("tri"), alSym("r")},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("s2"), alSym("i64"), []any{alSym("-"), 14, alSym("s")}},
						[]any{
							alSym("tri"),
							alSym("i64"),
							[]any{
								alSym("-"),
								64,
								[]any{
									alSym("shr"),
									[]any{alSym("*"), []any{alSym("+"), alSym("s2"), 1}, []any{alSym("+"), alSym("s2"), 2}},
									1,
								},
							},
						},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("s"), 1}, 0},
							[]any{alSym("+"), alSym("tri"), []any{alSym("-"), alSym("c"), []any{alSym("-"), alSym("s"), 7}}},
							[]any{alSym("+"), alSym("tri"), []any{alSym("-"), alSym("r"), []any{alSym("-"), alSym("s"), 7}}},
						},
					},
				},
			},
		},
	}
}

// Portable exact scalar JPEG 8x8 FDCT + quantization + zigzag store using private stack scratch.
// local
func xaAirRtW1r5FdctSwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_fdct8x8_sw",
		[]any{
			[]any{alSym("wsp"), alSym("i64")},
			[]any{alSym("coff"), alSym("i64")},
			[]any{alSym("sp"), alSym("i64")},
			[]any{alSym("stride"), alSym("i64")},
			[]any{alSym("qp"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("scr"), alSym("ptr"), []any{alSym("alloca"), 512}},
				[]any{alSym("r"), alSym("i64"), 0},
				[]any{alSym("c"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("r"), 8},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("rp"),
							alSym("i64"),
							[]any{alSym("+"), alSym("sp"), []any{alSym("*"), alSym("r"), alSym("stride")}},
						},
						[]any{
							alSym("d0"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, 0},
								},
								128,
							},
						},
						[]any{
							alSym("d1"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, 1},
								},
								128,
							},
						},
						[]any{
							alSym("d2"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, 2},
								},
								128,
							},
						},
						[]any{
							alSym("d3"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, 3},
								},
								128,
							},
						},
						[]any{
							alSym("d4"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, 4},
								},
								128,
							},
						},
						[]any{
							alSym("d5"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, 5},
								},
								128,
							},
						},
						[]any{
							alSym("d6"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, 6},
								},
								128,
							},
						},
						[]any{
							alSym("d7"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("rp")}, 7},
								},
								128,
							},
						},
						[]any{alSym("t0"), alSym("i64"), []any{alSym("+"), alSym("d0"), alSym("d7")}},
						[]any{alSym("t7"), alSym("i64"), []any{alSym("-"), alSym("d0"), alSym("d7")}},
						[]any{alSym("t1"), alSym("i64"), []any{alSym("+"), alSym("d1"), alSym("d6")}},
						[]any{alSym("t6"), alSym("i64"), []any{alSym("-"), alSym("d1"), alSym("d6")}},
						[]any{alSym("t2"), alSym("i64"), []any{alSym("+"), alSym("d2"), alSym("d5")}},
						[]any{alSym("t5"), alSym("i64"), []any{alSym("-"), alSym("d2"), alSym("d5")}},
						[]any{alSym("t3"), alSym("i64"), []any{alSym("+"), alSym("d3"), alSym("d4")}},
						[]any{alSym("t4"), alSym("i64"), []any{alSym("-"), alSym("d3"), alSym("d4")}},
						[]any{alSym("t10"), alSym("i64"), []any{alSym("+"), alSym("t0"), alSym("t3")}},
						[]any{alSym("t13"), alSym("i64"), []any{alSym("-"), alSym("t0"), alSym("t3")}},
						[]any{alSym("t11"), alSym("i64"), []any{alSym("+"), alSym("t1"), alSym("t2")}},
						[]any{alSym("t12"), alSym("i64"), []any{alSym("-"), alSym("t1"), alSym("t2")}},
						[]any{
							alSym("ez1"),
							alSym("i64"),
							[]any{alSym("*"), []any{alSym("+"), alSym("t12"), alSym("t13")}, 4433},
						},
						[]any{alSym("oz1"), alSym("i64"), []any{alSym("+"), alSym("t4"), alSym("t7")}},
						[]any{alSym("oz2"), alSym("i64"), []any{alSym("+"), alSym("t5"), alSym("t6")}},
						[]any{alSym("oz3"), alSym("i64"), []any{alSym("+"), alSym("t4"), alSym("t6")}},
						[]any{alSym("oz4"), alSym("i64"), []any{alSym("+"), alSym("t5"), alSym("t7")}},
						[]any{
							alSym("oz5"),
							alSym("i64"),
							[]any{alSym("*"), []any{alSym("+"), alSym("oz3"), alSym("oz4")}, 9633},
						},
						[]any{alSym("mz1"), alSym("i64"), []any{alSym("*"), alSym("oz1"), -7373}},
						[]any{alSym("mz2"), alSym("i64"), []any{alSym("*"), alSym("oz2"), -20995}},
						[]any{
							alSym("mz3"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("*"), alSym("oz3"), -16069}, alSym("oz5")},
						},
						[]any{
							alSym("mz4"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("*"), alSym("oz4"), -3196}, alSym("oz5")},
						},
						[]any{alSym("rb"), alSym("i64"), []any{alSym("shl"), alSym("r"), 6}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("scr"),
						alSym("rb"),
						[]any{alSym("shl"), []any{alSym("+"), alSym("t10"), alSym("t11")}, 2},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("scr"),
						[]any{alSym("+"), alSym("rb"), 32},
						[]any{alSym("shl"), []any{alSym("-"), alSym("t10"), alSym("t11")}, 2},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("scr"),
						[]any{alSym("+"), alSym("rb"), 16},
						[]any{
							alSym("sar"),
							[]any{alSym("+"), []any{alSym("+"), alSym("ez1"), []any{alSym("*"), alSym("t13"), 6270}}, 1024},
							11,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("scr"),
						[]any{alSym("+"), alSym("rb"), 48},
						[]any{
							alSym("sar"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), alSym("ez1"), []any{alSym("*"), alSym("t12"), -15137}},
								1024,
							},
							11,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("scr"),
						[]any{alSym("+"), alSym("rb"), 56},
						[]any{
							alSym("sar"),
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									[]any{alSym("*"), alSym("t4"), 2446},
									[]any{alSym("+"), alSym("mz1"), alSym("mz3")},
								},
								1024,
							},
							11,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("scr"),
						[]any{alSym("+"), alSym("rb"), 40},
						[]any{
							alSym("sar"),
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									[]any{alSym("*"), alSym("t5"), 16819},
									[]any{alSym("+"), alSym("mz2"), alSym("mz4")},
								},
								1024,
							},
							11,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("scr"),
						[]any{alSym("+"), alSym("rb"), 24},
						[]any{
							alSym("sar"),
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									[]any{alSym("*"), alSym("t6"), 25172},
									[]any{alSym("+"), alSym("mz2"), alSym("mz3")},
								},
								1024,
							},
							11,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("scr"),
						[]any{alSym("+"), alSym("rb"), 8},
						[]any{
							alSym("sar"),
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									[]any{alSym("*"), alSym("t7"), 12299},
									[]any{alSym("+"), alSym("mz1"), alSym("mz4")},
								},
								1024,
							},
							11,
						},
					},
				},
				[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lnz"), alSym("i64"), 0},
					[]any{
						alSym("outp"),
						alSym("i64"),
						[]any{alSym("+"), alSym("wsp"), []any{alSym("shl"), alSym("coff"), 3}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("c"), 8},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cb"), alSym("i64"), []any{alSym("shl"), alSym("c"), 3}},
							[]any{alSym("d0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("scr"), alSym("cb")}},
							[]any{
								alSym("d1"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), alSym("scr"), []any{alSym("+"), alSym("cb"), 64}},
							},
							[]any{
								alSym("d2"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), alSym("scr"), []any{alSym("+"), alSym("cb"), 128}},
							},
							[]any{
								alSym("d3"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), alSym("scr"), []any{alSym("+"), alSym("cb"), 192}},
							},
							[]any{
								alSym("d4"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), alSym("scr"), []any{alSym("+"), alSym("cb"), 256}},
							},
							[]any{
								alSym("d5"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), alSym("scr"), []any{alSym("+"), alSym("cb"), 320}},
							},
							[]any{
								alSym("d6"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), alSym("scr"), []any{alSym("+"), alSym("cb"), 384}},
							},
							[]any{
								alSym("d7"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), alSym("scr"), []any{alSym("+"), alSym("cb"), 448}},
							},
							[]any{alSym("t0"), alSym("i64"), []any{alSym("+"), alSym("d0"), alSym("d7")}},
							[]any{alSym("t7"), alSym("i64"), []any{alSym("-"), alSym("d0"), alSym("d7")}},
							[]any{alSym("t1"), alSym("i64"), []any{alSym("+"), alSym("d1"), alSym("d6")}},
							[]any{alSym("t6"), alSym("i64"), []any{alSym("-"), alSym("d1"), alSym("d6")}},
							[]any{alSym("t2"), alSym("i64"), []any{alSym("+"), alSym("d2"), alSym("d5")}},
							[]any{alSym("t5"), alSym("i64"), []any{alSym("-"), alSym("d2"), alSym("d5")}},
							[]any{alSym("t3"), alSym("i64"), []any{alSym("+"), alSym("d3"), alSym("d4")}},
							[]any{alSym("t4"), alSym("i64"), []any{alSym("-"), alSym("d3"), alSym("d4")}},
							[]any{alSym("t10"), alSym("i64"), []any{alSym("+"), alSym("t0"), alSym("t3")}},
							[]any{alSym("t13"), alSym("i64"), []any{alSym("-"), alSym("t0"), alSym("t3")}},
							[]any{alSym("t11"), alSym("i64"), []any{alSym("+"), alSym("t1"), alSym("t2")}},
							[]any{alSym("t12"), alSym("i64"), []any{alSym("-"), alSym("t1"), alSym("t2")}},
							[]any{
								alSym("ez1"),
								alSym("i64"),
								[]any{alSym("*"), []any{alSym("+"), alSym("t12"), alSym("t13")}, 4433},
							},
							[]any{alSym("oz1"), alSym("i64"), []any{alSym("+"), alSym("t4"), alSym("t7")}},
							[]any{alSym("oz2"), alSym("i64"), []any{alSym("+"), alSym("t5"), alSym("t6")}},
							[]any{alSym("oz3"), alSym("i64"), []any{alSym("+"), alSym("t4"), alSym("t6")}},
							[]any{alSym("oz4"), alSym("i64"), []any{alSym("+"), alSym("t5"), alSym("t7")}},
							[]any{
								alSym("oz5"),
								alSym("i64"),
								[]any{alSym("*"), []any{alSym("+"), alSym("oz3"), alSym("oz4")}, 9633},
							},
							[]any{alSym("mz1"), alSym("i64"), []any{alSym("*"), alSym("oz1"), -7373}},
							[]any{alSym("mz2"), alSym("i64"), []any{alSym("*"), alSym("oz2"), -20995}},
							[]any{
								alSym("mz3"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("*"), alSym("oz3"), -16069}, alSym("oz5")},
							},
							[]any{
								alSym("mz4"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("*"), alSym("oz4"), -3196}, alSym("oz5")},
							},
							[]any{
								alSym("y0"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("+"), []any{alSym("+"), alSym("t10"), alSym("t11")}, 2}, 2},
							},
							[]any{
								alSym("y4"),
								alSym("i64"),
								[]any{alSym("sar"), []any{alSym("+"), []any{alSym("-"), alSym("t10"), alSym("t11")}, 2}, 2},
							},
							[]any{
								alSym("y2"),
								alSym("i64"),
								[]any{
									alSym("sar"),
									[]any{alSym("+"), []any{alSym("+"), alSym("ez1"), []any{alSym("*"), alSym("t13"), 6270}}, 16384},
									15,
								},
							},
							[]any{
								alSym("y6"),
								alSym("i64"),
								[]any{
									alSym("sar"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), alSym("ez1"), []any{alSym("*"), alSym("t12"), -15137}},
										16384,
									},
									15,
								},
							},
							[]any{
								alSym("y7"),
								alSym("i64"),
								[]any{
									alSym("sar"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{alSym("*"), alSym("t4"), 2446},
											[]any{alSym("+"), alSym("mz1"), alSym("mz3")},
										},
										16384,
									},
									15,
								},
							},
							[]any{
								alSym("y5"),
								alSym("i64"),
								[]any{
									alSym("sar"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{alSym("*"), alSym("t5"), 16819},
											[]any{alSym("+"), alSym("mz2"), alSym("mz4")},
										},
										16384,
									},
									15,
								},
							},
							[]any{
								alSym("y3"),
								alSym("i64"),
								[]any{
									alSym("sar"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{alSym("*"), alSym("t6"), 25172},
											[]any{alSym("+"), alSym("mz2"), alSym("mz3")},
										},
										16384,
									},
									15,
								},
							},
							[]any{
								alSym("y1"),
								alSym("i64"),
								[]any{
									alSym("sar"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{alSym("*"), alSym("t7"), 12299},
											[]any{alSym("+"), alSym("mz1"), alSym("mz4")},
										},
										16384,
									},
									15,
								},
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("scr"), alSym("cb"), alSym("y0")},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scr"),
							[]any{alSym("+"), alSym("cb"), 64},
							alSym("y1"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scr"),
							[]any{alSym("+"), alSym("cb"), 128},
							alSym("y2"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scr"),
							[]any{alSym("+"), alSym("cb"), 192},
							alSym("y3"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scr"),
							[]any{alSym("+"), alSym("cb"), 256},
							alSym("y4"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scr"),
							[]any{alSym("+"), alSym("cb"), 320},
							alSym("y5"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scr"),
							[]any{alSym("+"), alSym("cb"), 384},
							alSym("y6"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("scr"),
							[]any{alSym("+"), alSym("cb"), 448},
							alSym("y7"),
						},
					},
					[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("nat"), alSym("i64"), 0},
						[]any{
							alSym("rtab"),
							alSym("i64"),
							[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1r5_qrecip"}},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("nat"), 64},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("v"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), alSym("scr"), []any{alSym("shl"), alSym("nat"), 3}},
								},
								[]any{
									alSym("q"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("qp")},
										[]any{alSym("shl"), alSym("nat"), 3},
									},
								},
								[]any{
									alSym("qv"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w1r5_quant1", alSym("v"), alSym("q"), alSym("rtab")},
								},
								[]any{alSym("zz"), alSym("i64"), []any{alSym("call"), "rt_w1r5_nat_to_zz", alSym("nat")}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("outp")},
								[]any{alSym("shl"), alSym("zz"), 3},
								alSym("qv"),
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("qv"), 0},
									[]any{alSym(">"), alSym("zz"), alSym("lnz")},
								},
								[]any{alSym("set!"), alSym("lnz"), alSym("zz")},
							},
						},
						[]any{alSym("set!"), alSym("nat"), []any{alSym("+"), alSym("nat"), 1}},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wsp")}, 0, alSym("lnz")},
			},
		},
	}
}

// Portable scalar range validation for 64-entry JPEG quantization table (1 <= q[0..63] <= 255).
// local
func xaAirRtW1r5FdctChkqSwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_fdct_chkq_sw",
		[]any{[]any{alSym("qp0"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("k"), alSym("i64"), 0}, []any{alSym("qacc"), alSym("i64"), 0}},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("k"), 512},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("q0"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qp0")}, alSym("k")},
						},
						[]any{
							alSym("q1"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("qp0")},
								[]any{alSym("+"), alSym("k"), 8},
							},
						},
						[]any{
							alSym("q2"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("qp0")},
								[]any{alSym("+"), alSym("k"), 16},
							},
						},
						[]any{
							alSym("q3"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("qp0")},
								[]any{alSym("+"), alSym("k"), 24},
							},
						},
						[]any{
							alSym("m0"),
							alSym("i64"),
							[]any{alSym("or"), []any{alSym("-"), alSym("q0"), 1}, []any{alSym("-"), 255, alSym("q0")}},
						},
						[]any{
							alSym("m1"),
							alSym("i64"),
							[]any{alSym("or"), []any{alSym("-"), alSym("q1"), 1}, []any{alSym("-"), 255, alSym("q1")}},
						},
						[]any{
							alSym("m2"),
							alSym("i64"),
							[]any{alSym("or"), []any{alSym("-"), alSym("q2"), 1}, []any{alSym("-"), 255, alSym("q2")}},
						},
						[]any{
							alSym("m3"),
							alSym("i64"),
							[]any{alSym("or"), []any{alSym("-"), alSym("q3"), 1}, []any{alSym("-"), 255, alSym("q3")}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("qacc"),
						[]any{
							alSym("or"),
							alSym("qacc"),
							[]any{
								alSym("or"),
								[]any{alSym("or"), alSym("m0"), alSym("m1")},
								[]any{alSym("or"), alSym("m2"), alSym("m3")},
							},
						},
					},
				},
				[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 32}},
			},
			[]any{alSym("ret"), []any{alSym("if"), []any{alSym("<"), alSym("qacc"), 0}, -1, 0}},
		},
	}
}

// Checked JPEG 8x8 FDCT entrypoint: validates tags (i64-vec=136), bounds, q in 1..255, aliasing, fuel.
// local
func xaAirRtW1r5FdctRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_fdct8x8",
		[]any{
			[]any{alSym("ws"), alSym("val")},
			[]any{alSym("coff_v"), alSym("val")},
			[]any{alSym("src"), alSym("val")},
			[]any{alSym("soff_v"), alSym("val")},
			[]any{alSym("stride_v"), alSym("val")},
			[]any{alSym("quant"), alSym("val")},
			[]any{alSym("qoff_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("ww"), alSym("i64"), []any{alSym("val->i64"), alSym("ws")}},
				[]any{alSym("sw"), alSym("i64"), []any{alSym("val->i64"), alSym("src")}},
				[]any{alSym("qw"), alSym("i64"), []any{alSym("val->i64"), alSym("quant")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ww"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ww")}, -5},
							248,
						},
						136,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("ww")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("sw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("sw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("qw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qw")}, -5},
							248,
						},
						136,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_i64v_val", alSym("qw")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("coff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("soff_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("stride_v")},
									[]any{alSym("val->i64"), alSym("qoff_v")},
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
				alSym("let*"),
				[]any{
					[]any{
						alSym("coff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("coff_v")}, 3},
					},
					[]any{
						alSym("soff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("soff_v")}, 3},
					},
					[]any{
						alSym("stride"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("stride_v")}, 3},
					},
					[]any{
						alSym("qoff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("qoff_v")}, 3},
					},
					[]any{
						alSym("wlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ww")}, 3},
					},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sw")}, 3},
					},
					[]any{
						alSym("qlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("wlen"), 1},
						[]any{alSym("<"), alSym("coff"), 1},
						[]any{alSym("u>"), alSym("coff"), alSym("wlen")},
						[]any{alSym("<"), []any{alSym("-"), alSym("wlen"), alSym("coff")}, 64},
						[]any{alSym("u>"), alSym("soff"), alSym("slen")},
						[]any{alSym("<"), []any{alSym("-"), alSym("slen"), alSym("soff")}, 8},
						[]any{alSym("<"), alSym("stride"), 8},
						[]any{
							alSym("u>"),
							alSym("stride"),
							[]any{alSym("udiv"), []any{alSym("-"), []any{alSym("-"), alSym("slen"), alSym("soff")}, 8}, 7},
						},
						[]any{alSym("u>"), alSym("qoff"), alSym("qlen")},
						[]any{alSym("<"), []any{alSym("-"), alSym("qlen"), alSym("qoff")}, 64},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", 8},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("fl0"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}},
						[]any{alSym("avx_q"), alSym("i64"), 0},
					},
					[]any{
						alSym("impl"),
						[]any{alSym("wasm32"), []any{alSym("progn")}},
						[]any{alSym("windows"), []any{alSym("progn")}},
						[]any{alSym("aarch64"), []any{alSym("progn")}},
						[]any{
							alSym("portable"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), []any{alSym("and"), alSym("fl0"), 4}, 0},
									[]any{alSym(">="), alSym("coff"), 0},
									[]any{alSym("<"), alSym("coff"), 4294967296},
								},
								[]any{alSym("set!"), alSym("avx_q"), 1},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("avx_q"), 0},
							[]any{
								alSym("<"),
								[]any{
									alSym("call"),
									"rt_w1r5_fdct_chkq_sw",
									[]any{alSym("+"), []any{alSym("+"), alSym("qw"), 11}, []any{alSym("shl"), alSym("qoff"), 3}},
								},
								0,
							},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("q_ov"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("ww"), alSym("qw")},
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("qoff"), 0},
											[]any{
												alSym("and"),
												[]any{alSym("u<"), alSym("qoff"), alSym("coff")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("coff"), alSym("qoff")}, 64},
											},
											[]any{
												alSym("and"),
												[]any{alSym("u<="), alSym("coff"), alSym("qoff")},
												[]any{alSym("u<"), []any{alSym("-"), alSym("qoff"), alSym("coff")}, 64},
											},
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("in_p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("affine"), 0},
										[]any{alSym("!="), alSym("sb"), 2},
										[]any{alSym("=="), alSym("q_ov"), 0},
										[]any{
											alSym("=="),
											[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("ww"), 5}},
											1,
										},
									},
									1,
									0,
								},
							},
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("in_p"), 0},
									alSym("ws"),
									[]any{alSym("call"), "rt_w1f_clone_i64v", alSym("ws"), alSym("wlen"), alSym("sb")},
								},
							},
							[]any{alSym("wsp"), alSym("i64"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}},
							[]any{
								alSym("sp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("src")}, 11}, alSym("soff")},
							},
							[]any{
								alSym("qp"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("val->i64"), alSym("quant")}, 11},
									[]any{alSym("shl"), alSym("qoff"), 3},
								},
							},
							[]any{
								alSym("rtab"),
								alSym("i64"),
								[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1r5_qrecip"}},
							},
							[]any{alSym("done"), alSym("i64"), 0},
						},
						[]any{
							alSym("impl"),
							[]any{
								alSym("wasm32"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("fl0"), 1}, 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("hd"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_r5_fdct8x8_hw",
													alSym("wsp"),
													alSym("coff"),
													alSym("sp"),
													alSym("stride"),
													alSym("qp"),
													alSym("rtab"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("hd"), 0},
											[]any{alSym("set!"), alSym("done"), alSym("hd")},
										},
									},
								},
							},
							[]any{alSym("windows"), []any{alSym("progn")}},
							[]any{
								alSym("aarch64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("fl0"), 4}, 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("hd"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_r5_fdct8x8_hw",
													alSym("wsp"),
													alSym("coff"),
													alSym("sp"),
													alSym("stride"),
													alSym("qp"),
													alSym("rtab"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("hd"), 0},
											[]any{alSym("set!"), alSym("done"), alSym("hd")},
										},
									},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), []any{alSym("and"), alSym("fl0"), 12}, 0},
										[]any{alSym(">="), alSym("coff"), 0},
										[]any{alSym("<"), alSym("coff"), 4294967296},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("coff_m"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("!="), []any{alSym("and"), alSym("fl0"), 4}, 0},
													[]any{alSym("or"), alSym("coff"), 4294967296},
													alSym("coff"),
												},
											},
											[]any{
												alSym("hd"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_r5_fdct8x8_hw",
													alSym("wsp"),
													alSym("coff_m"),
													alSym("sp"),
													alSym("stride"),
													alSym("qp"),
													alSym("rtab"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("hd"), 0},
											[]any{alSym("tailcall"), "rt_prim_oob_val"},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("hd"), 0},
											[]any{alSym("set!"), alSym("done"), alSym("hd")},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("done"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("avx_q"), 0},
										[]any{alSym("<"), []any{alSym("call"), "rt_w1r5_fdct_chkq_sw", alSym("qp")}, 0},
									},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
								[]any{
									alSym("call-void"),
									"rt_w1r5_fdct8x8_sw",
									alSym("wsp"),
									alSym("coff"),
									alSym("sp"),
									alSym("stride"),
									alSym("qp"),
								},
							},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// Helper: clamp signed i64 to [-128, 127].
// local
func xaAirRtW1r5ClampS8Routine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_clamp_s8",
		[]any{[]any{alSym("v"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("if"), []any{alSym("<"), alSym("v"), -128}, []any{alSym("ret"), -128}},
		[]any{alSym("if"), []any{alSym(">"), alSym("v"), 127}, []any{alSym("ret"), 127}},
		[]any{alSym("ret"), alSym("v")},
	}
}

// Helper: absolute difference |a - b|.
// local
func xaAirRtW1r5AdiffRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_adiff",
		[]any{[]any{alSym("a"), alSym("i64")}, []any{alSym("b"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("ret"),
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("a"), alSym("b")},
				[]any{alSym("-"), alSym("a"), alSym("b")},
				[]any{alSym("-"), alSym("b"), alSym("a")},
			},
		},
	}
}

// Helper: filter one 8-tap VP8 normal edge line at base `p` with tap step `step` (writes ONLY modified taps).
// local
func xaAirRtW1r5Vp8LpfLineRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_vp8_lpf_line",
		[]any{
			[]any{alSym("is_mb"), alSym("i64")},
			[]any{alSym("p"), alSym("i64")},
			[]any{alSym("step"), alSym("i64")},
			[]any{alSym("thresh2"), alSym("i64")},
			[]any{alSym("lim"), alSym("i64")},
			[]any{alSym("hev"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("s2"), alSym("i64"), []any{alSym("+"), alSym("step"), alSym("step")}},
				[]any{alSym("s3"), alSym("i64"), []any{alSym("+"), alSym("s2"), alSym("step")}},
				[]any{alSym("s4"), alSym("i64"), []any{alSym("+"), alSym("s2"), alSym("s2")}},
				[]any{
					alSym("p0"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("p"), alSym("step")}},
							0,
						},
					},
				},
				[]any{
					alSym("q0"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p")}, 0},
					},
				},
				[]any{
					alSym("p1"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("p"), alSym("s2")}},
							0,
						},
					},
				},
				[]any{
					alSym("q1"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("step")}},
							0,
						},
					},
				},
				[]any{
					alSym("p2"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("p"), alSym("s3")}},
							0,
						},
					},
				},
				[]any{
					alSym("q2"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("s2")}},
							0,
						},
					},
				},
				[]any{
					alSym("p3"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("p"), alSym("s4")}},
							0,
						},
					},
				},
				[]any{
					alSym("q3"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("s3")}},
							0,
						},
					},
				},
				[]any{alSym("dq0"), alSym("i64"), []any{alSym("-"), alSym("q0"), alSym("p0")}},
				[]any{alSym("dp1"), alSym("i64"), []any{alSym("-"), alSym("p1"), alSym("q1")}},
				[]any{
					alSym("adq0"),
					alSym("i64"),
					[]any{alSym("call"), "rt_w1r5_adiff", alSym("q0"), alSym("p0")},
				},
				[]any{
					alSym("adp1"),
					alSym("i64"),
					[]any{alSym("call"), "rt_w1r5_adiff", alSym("p1"), alSym("q1")},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym(">"),
					[]any{alSym("+"), []any{alSym("shl"), alSym("adq0"), 2}, alSym("adp1")},
					alSym("thresh2"),
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym(">"), []any{alSym("call"), "rt_w1r5_adiff", alSym("p1"), alSym("p0")}, alSym("lim")},
					[]any{alSym(">"), []any{alSym("call"), "rt_w1r5_adiff", alSym("q1"), alSym("q0")}, alSym("lim")},
					[]any{alSym(">"), []any{alSym("call"), "rt_w1r5_adiff", alSym("p2"), alSym("p1")}, alSym("lim")},
					[]any{alSym(">"), []any{alSym("call"), "rt_w1r5_adiff", alSym("q2"), alSym("q1")}, alSym("lim")},
					[]any{alSym(">"), []any{alSym("call"), "rt_w1r5_adiff", alSym("p3"), alSym("p2")}, alSym("lim")},
					[]any{alSym(">"), []any{alSym("call"), "rt_w1r5_adiff", alSym("q3"), alSym("q2")}, alSym("lim")},
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("is_hev"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym(">"), []any{alSym("call"), "rt_w1r5_adiff", alSym("p1"), alSym("p0")}, alSym("hev")},
								[]any{alSym(">"), []any{alSym("call"), "rt_w1r5_adiff", alSym("q1"), alSym("q0")}, alSym("hev")},
							},
							1,
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("is_hev"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("a"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1r5_clamp_s8",
									[]any{
										alSym("+"),
										[]any{alSym("*"), 3, alSym("dq0")},
										[]any{alSym("call"), "rt_w1r5_clamp_s8", alSym("dp1")},
									},
								},
							},
							[]any{
								alSym("a1"),
								alSym("i64"),
								[]any{
									alSym("sar"),
									[]any{alSym("call"), "rt_w1r5_clamp_s8", []any{alSym("+"), alSym("a"), 4}},
									3,
								},
							},
							[]any{
								alSym("a2"),
								alSym("i64"),
								[]any{
									alSym("sar"),
									[]any{alSym("call"), "rt_w1r5_clamp_s8", []any{alSym("+"), alSym("a"), 3}},
									3,
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("p"), alSym("step")}},
							0,
							[]any{
								alSym("trunc"),
								alSym("i8"),
								[]any{alSym("call"), "rt_w1r5_clamp255", []any{alSym("+"), alSym("p0"), alSym("a2")}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("p")},
							0,
							[]any{
								alSym("trunc"),
								alSym("i8"),
								[]any{alSym("call"), "rt_w1r5_clamp255", []any{alSym("-"), alSym("q0"), alSym("a1")}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("is_mb"), 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("a"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1r5_clamp_s8",
										[]any{
											alSym("+"),
											[]any{alSym("*"), 3, alSym("dq0")},
											[]any{alSym("call"), "rt_w1r5_clamp_s8", alSym("dp1")},
										},
									},
								},
								[]any{
									alSym("a1"),
									alSym("i64"),
									[]any{alSym("sar"), []any{alSym("+"), []any{alSym("*"), 27, alSym("a")}, 63}, 7},
								},
								[]any{
									alSym("a2"),
									alSym("i64"),
									[]any{alSym("sar"), []any{alSym("+"), []any{alSym("*"), 18, alSym("a")}, 63}, 7},
								},
								[]any{
									alSym("a3"),
									alSym("i64"),
									[]any{alSym("sar"), []any{alSym("+"), []any{alSym("*"), 9, alSym("a")}, 63}, 7},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("p"), alSym("s3")}},
								0,
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("call"), "rt_w1r5_clamp255", []any{alSym("+"), alSym("p2"), alSym("a3")}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("p"), alSym("s2")}},
								0,
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("call"), "rt_w1r5_clamp255", []any{alSym("+"), alSym("p1"), alSym("a2")}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("p"), alSym("step")}},
								0,
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("call"), "rt_w1r5_clamp255", []any{alSym("+"), alSym("p0"), alSym("a1")}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("p")},
								0,
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("call"), "rt_w1r5_clamp255", []any{alSym("-"), alSym("q0"), alSym("a1")}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("step")}},
								0,
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("call"), "rt_w1r5_clamp255", []any{alSym("-"), alSym("q1"), alSym("a2")}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("s2")}},
								0,
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("call"), "rt_w1r5_clamp255", []any{alSym("-"), alSym("q2"), alSym("a3")}},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("fw"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w1r5_clamp_s8", []any{alSym("*"), 3, alSym("dq0")}},
								},
								[]any{
									alSym("a1"),
									alSym("i64"),
									[]any{
										alSym("sar"),
										[]any{alSym("call"), "rt_w1r5_clamp_s8", []any{alSym("+"), alSym("fw"), 4}},
										3,
									},
								},
								[]any{
									alSym("a2"),
									alSym("i64"),
									[]any{
										alSym("sar"),
										[]any{alSym("call"), "rt_w1r5_clamp_s8", []any{alSym("+"), alSym("fw"), 3}},
										3,
									},
								},
								[]any{alSym("a3"), alSym("i64"), []any{alSym("sar"), []any{alSym("+"), alSym("a1"), 1}, 1}},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("p"), alSym("s2")}},
								0,
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("call"), "rt_w1r5_clamp255", []any{alSym("+"), alSym("p1"), alSym("a3")}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("p"), alSym("step")}},
								0,
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("call"), "rt_w1r5_clamp255", []any{alSym("+"), alSym("p0"), alSym("a2")}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), alSym("p")},
								0,
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("call"), "rt_w1r5_clamp255", []any{alSym("-"), alSym("q0"), alSym("a1")}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("step")}},
								0,
								[]any{
									alSym("trunc"),
									alSym("i8"),
									[]any{alSym("call"), "rt_w1r5_clamp255", []any{alSym("-"), alSym("q1"), alSym("a3")}},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Portable exact scalar VP8 normal loop filter across `count` (8 or 16) lines.
// local
func xaAirRtW1r5Vp8LpfSwRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_vp8_lpf_sw",
		[]any{
			[]any{alSym("mode"), alSym("i64")},
			[]any{alSym("dp"), alSym("i64")},
			[]any{alSym("stride"), alSym("i64")},
			[]any{alSym("cnt"), alSym("i64")},
			[]any{alSym("blh"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("is_mb"),
					alSym("i64"),
					[]any{alSym("if"), []any{alSym("<"), alSym("mode"), 2}, 1, 0},
				},
				[]any{alSym("is_v"), alSym("i64"), []any{alSym("and"), alSym("mode"), 1}},
				[]any{
					alSym("tap_step"),
					alSym("i64"),
					[]any{alSym("if"), []any{alSym("!="), alSym("is_v"), 0}, 1, alSym("stride")},
				},
				[]any{
					alSym("line_step"),
					alSym("i64"),
					[]any{alSym("if"), []any{alSym("!="), alSym("is_v"), 0}, alSym("stride"), 1},
				},
				[]any{
					alSym("blim"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("shr"), alSym("blh"), 16}, 255},
				},
				[]any{
					alSym("thresh2"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("shl"), alSym("blim"), 1}, 1},
				},
				[]any{
					alSym("lim"),
					alSym("i64"),
					[]any{alSym("and"), []any{alSym("shr"), alSym("blh"), 8}, 255},
				},
				[]any{alSym("hev"), alSym("i64"), []any{alSym("and"), alSym("blh"), 255}},
				[]any{alSym("i"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("cnt")},
				[]any{
					alSym("call-void"),
					"rt_w1r5_vp8_lpf_line",
					alSym("is_mb"),
					[]any{alSym("+"), alSym("dp"), []any{alSym("*"), alSym("i"), alSym("line_step")}},
					alSym("tap_step"),
					alSym("thresh2"),
					alSym("lim"),
					alSym("hev"),
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
			},
		},
	}
}

// Checked VP8 normal loop filter entrypoint: validates tags, H/V row-local column bounds, fuel, and dispatches HW.
// local
func xaAirRtW1r5Vp8LpfRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1r5_vp8_lpf",
		[]any{
			[]any{alSym("mode_v"), alSym("val")},
			[]any{alSym("dst"), alSym("val")},
			[]any{alSym("doff_v"), alSym("val")},
			[]any{alSym("stride_v"), alSym("val")},
			[]any{alSym("cnt_v"), alSym("val")},
			[]any{alSym("blh_v"), alSym("val")},
			[]any{alSym("affine"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}}},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						248,
					},
				},
				[]any{alSym("tailcall"), "rt_w1d_err_not_u8v_val", alSym("dw")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("mode_v")}, 7}, 0},
				[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{
							alSym("or"),
							[]any{alSym("val->i64"), alSym("doff_v")},
							[]any{
								alSym("or"),
								[]any{alSym("val->i64"), alSym("stride_v")},
								[]any{
									alSym("or"),
									[]any{alSym("val->i64"), alSym("cnt_v")},
									[]any{alSym("val->i64"), alSym("blh_v")},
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
				alSym("let*"),
				[]any{
					[]any{
						alSym("mode"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("mode_v")}, 3},
					},
					[]any{
						alSym("doff"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("doff_v")}, 3},
					},
					[]any{
						alSym("stride"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("stride_v")}, 3},
					},
					[]any{
						alSym("cnt"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("cnt_v")}, 3},
					},
					[]any{
						alSym("blh"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("blh_v")}, 3},
					},
					[]any{
						alSym("blim"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("shr"), alSym("blh"), 16}, 255},
					},
					[]any{
						alSym("lim"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("shr"), alSym("blh"), 8}, 255},
					},
					[]any{alSym("hev"), alSym("i64"), []any{alSym("and"), alSym("blh"), 255}},
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
					},
					[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u>"), alSym("mode"), 3},
						[]any{alSym("and"), []any{alSym("!="), alSym("cnt"), 8}, []any{alSym("!="), alSym("cnt"), 16}},
						[]any{alSym("u>"), alSym("blim"), 193},
						[]any{alSym("u>"), alSym("lim"), 63},
						[]any{alSym("u>"), alSym("hev"), 2},
						[]any{
							alSym("!="),
							alSym("blh"),
							[]any{
								alSym("or"),
								[]any{alSym("shl"), alSym("blim"), 16},
								[]any{alSym("or"), []any{alSym("shl"), alSym("lim"), 8}, alSym("hev")},
							},
						},
						[]any{alSym("u>"), alSym("doff"), alSym("dlen")},
					},
					[]any{alSym("tailcall"), "rt_prim_oob_val"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("mode"), 1}, 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("stride"), alSym("cnt")},
							[]any{alSym("u>"), alSym("stride"), []any{alSym("shr"), alSym("dlen"), 2}},
							[]any{alSym("u<"), alSym("doff"), []any{alSym("shl"), alSym("stride"), 2}},
							[]any{alSym("<"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, alSym("cnt")},
							[]any{
								alSym("u>"),
								[]any{alSym("*"), 3, alSym("stride")},
								[]any{alSym("-"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, alSym("cnt")},
							},
							[]any{
								alSym("u>"),
								[]any{alSym("urem"), alSym("doff"), alSym("stride")},
								[]any{alSym("-"), alSym("stride"), alSym("cnt")},
							},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("dlen"), 8},
								[]any{alSym("<"), alSym("stride"), 8},
								[]any{
									alSym("u>"),
									alSym("stride"),
									[]any{alSym("udiv"), []any{alSym("-"), alSym("dlen"), 4}, []any{alSym("-"), alSym("cnt"), 1}},
								},
								[]any{alSym("<"), alSym("doff"), 4},
								[]any{alSym("<"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, 4},
								[]any{
									alSym("u>"),
									[]any{alSym("*"), []any{alSym("-"), alSym("cnt"), 1}, alSym("stride")},
									[]any{alSym("-"), []any{alSym("-"), alSym("dlen"), alSym("doff")}, 4},
								},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("col"), alSym("i64"), []any{alSym("urem"), alSym("doff"), alSym("stride")}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("col"), 4},
									[]any{alSym("u>"), alSym("col"), []any{alSym("-"), alSym("stride"), 4}},
								},
								[]any{alSym("tailcall"), "rt_prim_oob_val"},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", 4},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("in_p"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("affine"), 0},
									[]any{alSym("!="), alSym("sb"), 2},
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("dw"), 5}},
										1,
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("in_p"), 0},
								alSym("dst"),
								[]any{alSym("call"), "rt_w1f_clone_u8v", alSym("dst"), alSym("dlen"), alSym("sb")},
							},
						},
						[]any{
							alSym("dp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 11}, alSym("doff")},
						},
						[]any{alSym("done"), alSym("i64"), 0},
						[]any{
							alSym("mc"),
							alSym("i64"),
							[]any{alSym("or"), alSym("mode"), []any{alSym("shl"), alSym("cnt"), 4}},
						},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("wasm32"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 1}, 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("hd"),
											alSym("i64"),
											[]any{
												alSym("call"),
												"rt_r5_vp8_lpf_hw",
												[]any{alSym("or"), alSym("mc"), 4096},
												alSym("dp"),
												alSym("stride"),
												alSym("blh"),
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("hd"), 0},
										[]any{alSym("set!"), alSym("done"), alSym("hd")},
									},
								},
							},
						},
						[]any{alSym("windows"), []any{alSym("progn")}},
						[]any{
							alSym("aarch64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1f_media_hw_flags"}, 4}, 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("hd"),
											alSym("i64"),
											[]any{
												alSym("call"),
												"rt_r5_vp8_lpf_hw",
												[]any{alSym("or"), alSym("mc"), 4096},
												alSym("dp"),
												alSym("stride"),
												alSym("blh"),
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("hd"), 0},
										[]any{alSym("set!"), alSym("done"), alSym("hd")},
									},
								},
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("let"),
								[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1f_media_hw_flags"}}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 12}, 0},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("hm"),
												alSym("i64"),
												[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0}, 2, 1},
											},
											[]any{
												alSym("hd"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_r5_vp8_lpf_hw",
													[]any{alSym("or"), alSym("mc"), []any{alSym("shl"), alSym("hm"), 12}},
													alSym("dp"),
													alSym("stride"),
													alSym("blh"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("hd"), 0},
											[]any{alSym("set!"), alSym("done"), alSym("hd")},
										},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("done"), 0},
						[]any{
							alSym("call-void"),
							"rt_w1r5_vp8_lpf_sw",
							alSym("mode"),
							alSym("dp"),
							alSym("stride"),
							alSym("cnt"),
							alSym("blh"),
						},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
	}
}

// Build one shared/affine pair of 9-arg R5 codec entrypoints tailcalling `target` with affine 0 or 1.
// local
func xaAirRtW1r5MkPair(sfx any, target any) any {
	return []any{
		alQuasiquote(alList(alSym("routine"), alUnquote(alCat("rt_b_r5_", sfx)), alList(alList(alSym("flt"), alSym("val")), alList(alSym("bpp"), alSym("val")), alList(alSym("dst"), alSym("val")), alList(alSym("doff"), alSym("val")), alList(alSym("raw"), alSym("val")), alList(alSym("roff"), alSym("val")), alList(alSym("prev"), alSym("val")), alList(alSym("poff"), alSym("val")), alList(alSym("rb"), alSym("val"))), alSym("->"), alList(alSym("val")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("tailcall"), alUnquote(target), alSym("flt"), alSym("bpp"), alSym("dst"), alSym("doff"), alSym("raw"), alSym("roff"), alSym("prev"), alSym("poff"), alSym("rb"), 0))),
		alQuasiquote(alList(alSym("routine"), alUnquote(alCat("rt_fbip_r5_", sfx)), alList(alList(alSym("flt"), alSym("val")), alList(alSym("bpp"), alSym("val")), alList(alSym("dst"), alSym("val")), alList(alSym("doff"), alSym("val")), alList(alSym("raw"), alSym("val")), alList(alSym("roff"), alSym("val")), alList(alSym("prev"), alSym("val")), alList(alSym("poff"), alSym("val")), alList(alSym("rb"), alSym("val"))), alSym("->"), alList(alSym("val")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("tailcall"), alUnquote(target), alSym("flt"), alSym("bpp"), alSym("dst"), alSym("doff"), alSym("raw"), alSym("roff"), alSym("prev"), alSym("poff"), alSym("rb"), 1))),
	}
}

// Build all per-codec specialized R5 entrypoints for automatic dead-code tree-shaking.
// local
func xaAirRtW1r5SplitEntries(specs any, acc any) any {
	if (specs == nil) {
		return acc
	} else {
		return xaAirRtW1r5SplitEntries(
			alTail(specs),
			append(xaAirRtW1r5MkPair(alHead(alHead(specs)), alTail(alHead(specs))), acc),
		)
	}
}

// Shared and affine FBIP entrypoints for all 5 R5 codec builtins plus per-codec tree-shaken entrypoints.
// local
func xaAirRtW1r5Entries() any {
	return append(
		xaAirRtW1r5SplitEntries(
			[]any{
				alCons("png_core", "rt_w1r5_png_core"),
				alCons("pal8_rows", "rt_w1r5_pal8_rows_ext"),
				alCons("alpha_splice", "rt_w1r5_alpha_splice_ext"),
				alCons("media_row", "rt_w1r5_media_row_ext"),
				alCons("media_ext", "rt_w1r5_media_ext"),
				alCons("color_row", "rt_w1r5_color_row_ext"),
				alCons("color_strip420", "rt_w1r5_color_strip420_ext"),
				alCons("vp8_fancy_strip", "rt_w1r5_vp8_fancy_strip_ext"),
				alCons("color_strip_rgb420", "rt_w1r5_color_strip_rgb420_ext"),
				alCons("color_ext", "rt_w1r5_color_ext"),
				alCons("inflate_ext", "rt_w1r5_inflate_ext"),
				alCons("jpeg_emit_ext", "rt_w1r5_jpeg_emit_ext"),
				alCons("jpeg_enc_row_ext", "rt_w1r5_jpeg_enc_row_ext"),
				alCons("jpeg_dec_ext", "rt_w1r5_jpeg_dec_ext"),
				alCons("vp8l_dec_ext", "rt_w1r5_vp8l_dec_ext"),
				alCons("vp8l_xform_u8_ext", "rt_w1r5_vp8l_xform_u8_ext"),
				alCons("jpeg_prog_ext", "rt_w1r5_jpeg_prog_ext"),
				alCons("vp8_ext", "rt_w1r5_vp8_ext"),
			},
			nil,
		),
		[]any{
			[]any{
				alSym("routine"),
				"rt_b_u8_vec_png_unfilter_row",
				[]any{
					[]any{alSym("flt"), alSym("val")},
					[]any{alSym("bpp"), alSym("val")},
					[]any{alSym("dst"), alSym("val")},
					[]any{alSym("doff"), alSym("val")},
					[]any{alSym("raw"), alSym("val")},
					[]any{alSym("roff"), alSym("val")},
					[]any{alSym("prev"), alSym("val")},
					[]any{alSym("poff"), alSym("val")},
					[]any{alSym("rb"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("tailcall"),
					"rt_w1r5_png_unfilter",
					alSym("flt"),
					alSym("bpp"),
					alSym("dst"),
					alSym("doff"),
					alSym("raw"),
					alSym("roff"),
					alSym("prev"),
					alSym("poff"),
					alSym("rb"),
					0,
				},
			},
			[]any{
				alSym("routine"),
				"rt_fbip_u8_vec_png_unfilter_row",
				[]any{
					[]any{alSym("flt"), alSym("val")},
					[]any{alSym("bpp"), alSym("val")},
					[]any{alSym("dst"), alSym("val")},
					[]any{alSym("doff"), alSym("val")},
					[]any{alSym("raw"), alSym("val")},
					[]any{alSym("roff"), alSym("val")},
					[]any{alSym("prev"), alSym("val")},
					[]any{alSym("poff"), alSym("val")},
					[]any{alSym("rb"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("tailcall"),
					"rt_w1r5_png_unfilter",
					alSym("flt"),
					alSym("bpp"),
					alSym("dst"),
					alSym("doff"),
					alSym("raw"),
					alSym("roff"),
					alSym("prev"),
					alSym("poff"),
					alSym("rb"),
					1,
				},
			},
			[]any{
				alSym("routine"),
				"rt_b_i32_vec_vp8l_xform",
				[]any{
					[]any{alSym("op"), alSym("val")},
					[]any{alSym("dst"), alSym("val")},
					[]any{alSym("doff"), alSym("val")},
					[]any{alSym("prev"), alSym("val")},
					[]any{alSym("poff"), alSym("val")},
					[]any{alSym("px"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("tailcall"),
					"rt_w1r5_vp8l_xform",
					alSym("op"),
					alSym("dst"),
					alSym("doff"),
					alSym("prev"),
					alSym("poff"),
					alSym("px"),
					0,
				},
			},
			[]any{
				alSym("routine"),
				"rt_fbip_i32_vec_vp8l_xform",
				[]any{
					[]any{alSym("op"), alSym("val")},
					[]any{alSym("dst"), alSym("val")},
					[]any{alSym("doff"), alSym("val")},
					[]any{alSym("prev"), alSym("val")},
					[]any{alSym("poff"), alSym("val")},
					[]any{alSym("px"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("tailcall"),
					"rt_w1r5_vp8l_xform",
					alSym("op"),
					alSym("dst"),
					alSym("doff"),
					alSym("prev"),
					alSym("poff"),
					alSym("px"),
					1,
				},
			},
			[]any{
				alSym("routine"),
				"rt_b_i32_vec_jpeg_idct8x8",
				[]any{
					[]any{alSym("dst"), alSym("val")},
					[]any{alSym("doff"), alSym("val")},
					[]any{alSym("stride4"), alSym("val")},
					[]any{alSym("coeffs"), alSym("val")},
					[]any{alSym("coff"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("tailcall"),
					"rt_w1r5_idct8x8",
					alSym("dst"),
					alSym("doff"),
					alSym("stride4"),
					alSym("coeffs"),
					alSym("coff"),
					0,
				},
			},
			[]any{
				alSym("routine"),
				"rt_fbip_i32_vec_jpeg_idct8x8",
				[]any{
					[]any{alSym("dst"), alSym("val")},
					[]any{alSym("doff"), alSym("val")},
					[]any{alSym("stride4"), alSym("val")},
					[]any{alSym("coeffs"), alSym("val")},
					[]any{alSym("coff"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("tailcall"),
					"rt_w1r5_idct8x8",
					alSym("dst"),
					alSym("doff"),
					alSym("stride4"),
					alSym("coeffs"),
					alSym("coff"),
					1,
				},
			},
			[]any{
				alSym("routine"),
				"rt_b_i64_vec_jpeg_fdct8x8",
				[]any{
					[]any{alSym("ws"), alSym("val")},
					[]any{alSym("coff"), alSym("val")},
					[]any{alSym("src"), alSym("val")},
					[]any{alSym("soff"), alSym("val")},
					[]any{alSym("stride"), alSym("val")},
					[]any{alSym("quant"), alSym("val")},
					[]any{alSym("qoff"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("tailcall"),
					"rt_w1r5_fdct8x8",
					alSym("ws"),
					alSym("coff"),
					alSym("src"),
					alSym("soff"),
					alSym("stride"),
					alSym("quant"),
					alSym("qoff"),
					0,
				},
			},
			[]any{
				alSym("routine"),
				"rt_fbip_i64_vec_jpeg_fdct8x8",
				[]any{
					[]any{alSym("ws"), alSym("val")},
					[]any{alSym("coff"), alSym("val")},
					[]any{alSym("src"), alSym("val")},
					[]any{alSym("soff"), alSym("val")},
					[]any{alSym("stride"), alSym("val")},
					[]any{alSym("quant"), alSym("val")},
					[]any{alSym("qoff"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("tailcall"),
					"rt_w1r5_fdct8x8",
					alSym("ws"),
					alSym("coff"),
					alSym("src"),
					alSym("soff"),
					alSym("stride"),
					alSym("quant"),
					alSym("qoff"),
					1,
				},
			},
			[]any{
				alSym("routine"),
				"rt_b_u8_vec_vp8_lpf",
				[]any{
					[]any{alSym("mode"), alSym("val")},
					[]any{alSym("dst"), alSym("val")},
					[]any{alSym("doff"), alSym("val")},
					[]any{alSym("stride"), alSym("val")},
					[]any{alSym("cnt"), alSym("val")},
					[]any{alSym("blh"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("tailcall"),
					"rt_w1r5_vp8_lpf",
					alSym("mode"),
					alSym("dst"),
					alSym("doff"),
					alSym("stride"),
					alSym("cnt"),
					alSym("blh"),
					0,
				},
			},
			[]any{
				alSym("routine"),
				"rt_fbip_u8_vec_vp8_lpf",
				[]any{
					[]any{alSym("mode"), alSym("val")},
					[]any{alSym("dst"), alSym("val")},
					[]any{alSym("doff"), alSym("val")},
					[]any{alSym("stride"), alSym("val")},
					[]any{alSym("cnt"), alSym("val")},
					[]any{alSym("blh"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("tailcall"),
					"rt_w1r5_vp8_lpf",
					alSym("mode"),
					alSym("dst"),
					alSym("doff"),
					alSym("stride"),
					alSym("cnt"),
					alSym("blh"),
					1,
				},
			},
		},
	)
}

// Assemble all Wave 13 R5 runtime routines into one flat list appended to xa-air-rt-w1f-routines.
func xaAirRtW1r5Routines() any {
	return append(
		[]any{xaAirRtW1r5CloneI64vRoutine()},
		append(
			xaAirRtW1r5HwStubs(),
			append(
				[]any{
					xaAirRtW1r5PngSwRoutine(),
					xaAirRtW1r5MediaExtSwRoutine(),
					xaAirRtW1r5Pal8RowsRoutine(),
					xaAirRtW1r5Pal8RowsExtRoutine(),
					xaAirRtW1r5AlphaSpliceExtRoutine(),
					xaAirRtW1r5MediaRowExtRoutine(),
					xaAirRtW1r5MediaExtRoutine(),
					xaAirRtW1r5ColorSwRoutine(),
					xaAirRtW1r5Color420DirSwRoutine(),
					xaAirRtW1r5ColorStrip420Routine(),
					xaAirRtW1r5Vp8FancyDirSwRoutine(),
					xaAirRtW1r5Vp8FancyStripRoutine(),
					xaAirRtW1r5ColorStripRgb420Routine(),
					xaAirRtW1r5ColorStripExtRoutine(
						"rt_w1r5_color_strip420_ext",
						"rt_w1r5_color_strip420",
						10,
						11,
						true,
					),
					xaAirRtW1r5ColorStripExtRoutine(
						"rt_w1r5_vp8_fancy_strip_ext",
						"rt_w1r5_vp8_fancy_strip",
						10,
						15,
						true,
					),
					xaAirRtW1r5ColorStripExtRoutine(
						"rt_w1r5_color_strip_rgb420_ext",
						"rt_w1r5_color_strip_rgb420",
						11,
						11,
						nil,
					),
					xaAirRtW1r5ColorRowExtRoutine(),
					xaAirRtW1r5ColorExtRoutine(),
					xaAirRtW1r5InflateExtRoutine(),
					xaAirRtW1r5JpegEmitExtRoutine(),
					xaAirRtW1r5JpegEncRowExtRoutine(),
					xaAirRtW1r5JpegDecExtRoutine(),
					xaAirRtW1r5Vp8lDecExtRoutine(),
					xaAirRtW1r5Vp8lXformU8Routine(),
					xaAirRtW1r5JpegProgDcRoutine(),
					xaAirRtW1r5JpegProgDcScRoutine(),
					xaAirRtW1r5JpegProgSafeRoutine(),
					xaAirRtW1r5JpegProgExtRoutine(),
					xaAirRtW1r5Vp8LpfPlaneRoutine(),
					xaAirRtW1r5Vp8P0RowRoutine(),
					xaAirRtW1r5Vp8ExtRoutine(),
					xaAirRtW1r5PngCoreRoutine(),
					xaAirRtW1r5PngRoutine(),
					xaAirRtW1r5Vp8lAvg2Routine(),
					xaAirRtW1r5Vp8lAddRoutine(),
					xaAirRtW1r5Vp8lSadRoutine(),
					xaAirRtW1r5Vp8lClampRoutine(),
					xaAirRtW1r5Vp8lSwRoutine(),
					xaAirRtW1r5Vp8lRoutine(),
					xaAirRtW1r5Clamp255Routine(),
					xaAirRtW1r5IdctSwRoutine(),
					xaAirRtW1r5IdctRoutine(),
					xaAirRtW1r5Quant1Routine(),
					xaAirRtW1r5NatToZzRoutine(),
					xaAirRtW1r5FdctSwRoutine(),
					xaAirRtW1r5FdctChkqSwRoutine(),
					xaAirRtW1r5FdctRoutine(),
					xaAirRtW1r5ClampS8Routine(),
					xaAirRtW1r5AdiffRoutine(),
					xaAirRtW1r5Vp8LpfLineRoutine(),
					xaAirRtW1r5Vp8LpfSwRoutine(),
					xaAirRtW1r5Vp8LpfRoutine(),
				},
				xaAirRtW1r5Entries(),
			),
		),
	)
}

