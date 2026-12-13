// [Alien pure view (go) | 13 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Serialize a list of unsigned 32-bit integers into little-endian bytes for static .rodata.
// local
func xaAirRtW1dSha1U32Bytes(ws any, acc any) any {
	if (ws == nil) {
		return reverse(acc)
	} else {
		w := alHead(ws)
		return xaAirRtW1dSha1U32Bytes(
			alTail(ws),
			alCons((alShr(w, 24) & 255), alCons((alShr(w, 16) & 255), alCons((alShr(w, 8) & 255), alCons((w & 255), acc)))),
		)
	}
}

// Static FIPS 180-4 Section 5.3.1 SHA-1 initial hash values H0..H4 in native little-endian u32 order.
func xaAirRtW1dSha1Data() any {
	return []any{
		[]any{
			alSym("data"),
			"rt_d_sha1_iv",
			"raw",
			xaAirRtW1dSha1U32Bytes([]any{1732584193, 4023233417, 2562383102, 271733878, 3285377520}, nil),
		},
	}
}

// Emit the core state-update pair for one SHA-1 round `rnd` using current schedule word `w`.
// local
func xaAirRtW1dSha1Step(rnd any, va any, vb any, vc any, vd any, ve any) any {
	fexpr := func() any {
		if (rnd < 20) {
			return []any{alSym("xor"), vd, []any{alSym("and"), vb, []any{alSym("xor"), vc, vd}}}
		} else if (rnd < 40) {
			return []any{alSym("xor"), vb, []any{alSym("xor"), vc, vd}}
		} else if (rnd < 60) {
			return []any{
				alSym("or"),
				[]any{alSym("and"), vb, vc},
				[]any{alSym("and"), vd, []any{alSym("or"), vb, vc}},
			}
		} else {
			return []any{alSym("xor"), vb, []any{alSym("xor"), vc, vd}}
		}
	}()
	kconst := func() any {
		if (rnd < 20) {
			return 1518500249
		} else if (rnd < 40) {
			return 1859775393
		} else if (rnd < 60) {
			return -1894007588
		} else {
			return -899497514
		}
	}()
	return []any{
		[]any{
			alSym("set!"),
			ve,
			[]any{
				alSym("+"),
				[]any{
					alSym("+"),
					[]any{alSym("+"), ve, []any{alSym("rotr32"), va, 27}},
					[]any{alSym("+"), fexpr, kconst},
				},
				alSym("w"),
			},
		},
		[]any{alSym("set!"), vb, []any{alSym("rotr32"), vb, 2}},
	}
}

// Emit cyclic 16-word message-schedule expansion and state update for SHA-1 round `rnd` in 16..79.
// local
func xaAirRtW1dSha1SchedStep(rnd any, va any, vb any, vc any, vd any, ve any) any {
	s := (rnd & 15)
	i2 := ((s + 2) & 15)
	i8 := ((s + 8) & 15)
	i13 := ((s + 13) & 15)
	wload := []any{
		alSym("set!"),
		alSym("w"),
		[]any{
			alSym("rotr32"),
			[]any{
				alSym("xor"),
				[]any{
					alSym("xor"),
					[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("wp"), (i13 * 4)}},
					[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("wp"), (i8 * 4)}},
				},
				[]any{
					alSym("xor"),
					[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("wp"), (i2 * 4)}},
					[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("wp"), (s * 4)}},
				},
			},
			31,
		},
	}
	step := xaAirRtW1dSha1Step(rnd, va, vb, vc, vd, ve)
	if (rnd < 77) {
		return alCons(wload, alCons([]any{
			alSym("store"),
			alSym("i32"),
			alSym("wp"),
			(s * 4),
			[]any{alSym("trunc"), alSym("i32"), alSym("w")},
		}, step))
	} else {
		return alCons(wload, step)
	}
}

// Flatten all 80 unrolled SHA-1 rounds while rotating the five working variable names each step.
// local
func xaAirRtW1dSha1Rounds(rnd any, stvars any, acc any) any {
	if (rnd >= 80) {
		return acc
	} else {
		va := nth(0, stvars)
		vb := nth(1, stvars)
		vc := nth(2, stvars)
		vd := nth(3, stvars)
		ve := nth(4, stvars)
		nst := []any{ve, va, vb, vc, vd}
		stmts := func() any {
			if (rnd < 16) {
				step := xaAirRtW1dSha1Step(rnd, va, vb, vc, vd, ve)
				if ((rnd & 1) == 0) {
					return alCons([]any{
						alSym("set!"),
						alSym("qw"),
						[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("bp"), (rnd * 4)}},
					}, alCons([]any{alSym("set!"), alSym("w"), []any{alSym("shr"), alSym("qw"), 32}}, alCons([]any{
						alSym("store"),
						alSym("i32"),
						alSym("wp"),
						(rnd * 4),
						[]any{alSym("trunc"), alSym("i32"), alSym("w")},
					}, step)))
				} else {
					return alCons([]any{alSym("set!"), alSym("w"), alSym("qw")}, alCons([]any{
						alSym("store"),
						alSym("i32"),
						alSym("wp"),
						(rnd * 4),
						[]any{alSym("trunc"), alSym("i32"), alSym("w")},
					}, step))
				}
			} else {
				return xaAirRtW1dSha1SchedStep(rnd, va, vb, vc, vd, ve)
			}
		}()
		return xaAirRtW1dSha1Rounds((rnd + 1), nst, xaAppendFast(acc, stmts))
	}
}

// Fully unrolled constant-time 80-round FIPS 180-4 SHA-1 multi-block compressor `rt_w1d_sha1_compress`.
// local
func xaAirRtW1dSha1CompressRoutine() any {
	rounds := xaAirRtW1dSha1Rounds(0, []any{alSym("a"), alSym("b"), alSym("c"), alSym("d"), alSym("e")}, nil)
	return []any{
		alSym("routine"),
		"rt_w1d_sha1_compress",
		[]any{
			[]any{alSym("st"), alSym("ptr")},
			[]any{alSym("blk"), alSym("i64")},
			[]any{alSym("nblks"), alSym("i64")},
			[]any{alSym("wp"), alSym("ptr")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("blk")}},
				[]any{alSym("rem"), alSym("i64"), alSym("nblks")},
				[]any{alSym("qw"), alSym("i64"), 0},
				[]any{alSym("w"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{alSym(">"), alSym("rem"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("a"),
							alSym("i64"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 0}},
						},
						[]any{
							alSym("b"),
							alSym("i64"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 4}},
						},
						[]any{
							alSym("c"),
							alSym("i64"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 8}},
						},
						[]any{
							alSym("d"),
							alSym("i64"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 12}},
						},
						[]any{
							alSym("e"),
							alSym("i64"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 16}},
						},
					},
					alCons(alSym("progn"), rounds),
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("st"),
						0,
						[]any{
							alSym("trunc"),
							alSym("i32"),
							[]any{
								alSym("+"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 0}},
								alSym("a"),
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("st"),
						4,
						[]any{
							alSym("trunc"),
							alSym("i32"),
							[]any{
								alSym("+"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 4}},
								alSym("b"),
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("st"),
						8,
						[]any{
							alSym("trunc"),
							alSym("i32"),
							[]any{
								alSym("+"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 8}},
								alSym("c"),
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("st"),
						12,
						[]any{
							alSym("trunc"),
							alSym("i32"),
							[]any{
								alSym("+"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 12}},
								alSym("d"),
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("st"),
						16,
						[]any{
							alSym("trunc"),
							alSym("i32"),
							[]any{
								alSym("+"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 16}},
								alSym("e"),
							},
						},
					},
					[]any{alSym("set!"), alSym("bp"), []any{alSym("ptr+"), alSym("bp"), 64}},
					[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 1}},
				},
			},
		},
	}
}

// SHA-1 block-zero helper, HW leaf stub, raw driver and `bytes-sha1` builtin entrypoint.
// local
func xaAirRtW1dSha1HashRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_sha1_blocks_shani",
			[]any{
				[]any{alSym("st"), alSym("ptr")},
				[]any{alSym("blk"), alSym("i64")},
				[]any{alSym("nblks"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("hw-sha1")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sha1_zero64",
			[]any{[]any{alSym("p"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("store"), alSym("i64"), alSym("p"), 0, 0},
			[]any{alSym("store"), alSym("i64"), alSym("p"), 8, 0},
			[]any{alSym("store"), alSym("i64"), alSym("p"), 16, 0},
			[]any{alSym("store"), alSym("i64"), alSym("p"), 24, 0},
			[]any{alSym("store"), alSym("i64"), alSym("p"), 32, 0},
			[]any{alSym("store"), alSym("i64"), alSym("p"), 40, 0},
			[]any{alSym("store"), alSym("i64"), alSym("p"), 48, 0},
			[]any{alSym("store"), alSym("i64"), alSym("p"), 56, 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sha1_raw",
			[]any{
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("mlen"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("iv"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha1_iv"}}},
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
					[]any{alSym("scr"), alSym("ptr"), []any{alSym("alloca"), 224}},
					[]any{alSym("st"), alSym("ptr"), alSym("scr")},
					[]any{alSym("wp"), alSym("ptr"), []any{alSym("ptr+"), alSym("scr"), 24}},
					[]any{alSym("blk"), alSym("ptr"), []any{alSym("ptr+"), alSym("scr"), 88}},
					[]any{alSym("nfull"), alSym("i64"), []any{alSym("shr"), alSym("mlen"), 6}},
					[]any{alSym("rem"), alSym("i64"), []any{alSym("and"), alSym("mlen"), 63}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("st"),
					0,
					[]any{alSym("load"), alSym("i64"), alSym("iv"), 0},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("st"),
					8,
					[]any{alSym("load"), alSym("i64"), alSym("iv"), 8},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("st"),
					16,
					[]any{alSym("load"), alSym("i32"), alSym("iv"), 16},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("nfull"), 0},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("shani"), 1},
						[]any{alSym("call-void"), "rt_sha1_blocks_shani", alSym("st"), alSym("mp"), alSym("nfull")},
						[]any{
							alSym("call-void"),
							"rt_w1d_sha1_compress",
							alSym("st"),
							alSym("mp"),
							alSym("nfull"),
							alSym("wp"),
						},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_sha1_zero64", alSym("blk")},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("rem"), 56},
					[]any{alSym("call-void"), "rt_w1d_sha1_zero64", []any{alSym("ptr+"), alSym("blk"), 64}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("rem"), 0},
					[]any{
						alSym("memcpy"),
						alSym("blk"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("mp"), []any{alSym("shl"), alSym("nfull"), 6}}},
						alSym("rem"),
					},
				},
				[]any{
					alSym("store"),
					alSym("i8"),
					alSym("blk"),
					alSym("rem"),
					[]any{alSym("trunc"), alSym("i8"), 128},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("nb"), alSym("i64"), []any{alSym("if"), []any{alSym(">="), alSym("rem"), 56}, 2, 1}}},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("blk"),
						[]any{alSym("-"), []any{alSym("shl"), alSym("nb"), 6}, 8},
						[]any{alSym("bswap64"), []any{alSym("shl"), alSym("mlen"), 3}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("shani"), 1},
						[]any{
							alSym("call-void"),
							"rt_sha1_blocks_shani",
							alSym("st"),
							[]any{alSym("ptr->i64"), alSym("blk")},
							alSym("nb"),
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_sha1_compress",
							alSym("st"),
							[]any{alSym("ptr->i64"), alSym("blk")},
							alSym("nb"),
							alSym("wp"),
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("o"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("op")}}},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("o"),
						0,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 0}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("o"),
						4,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 4}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("o"),
						8,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 8}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("o"),
						12,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 12}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("o"),
						16,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 16}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("shani"), 1},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("st"), 0, 0},
						[]any{alSym("store"), alSym("i64"), alSym("st"), 8, 0},
						[]any{alSym("store"), alSym("i64"), alSym("st"), 16, 0},
						[]any{alSym("call-void"), "rt_w1d_sha1_zero64", alSym("blk")},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("rem"), 56},
							[]any{alSym("call-void"), "rt_w1d_sha1_zero64", []any{alSym("ptr+"), alSym("blk"), 64}},
						},
					},
					[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("scr"), 224},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_sha1",
			[]any{[]any{alSym("data"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("data")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wd"), 7}, 2},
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
						alSym("call-void"),
						"rt_w1d_sb_charge",
						[]any{
							alSym("+"),
							1,
							[]any{
								alSym("shr"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wd"), 2}},
									8,
								},
								6,
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", 20}},
						[]any{alSym("od"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data")}, 2}},
						[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_sha1_raw",
						[]any{alSym("+"), alSym("od"), 16},
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("od")}, 8},
						[]any{alSym("+"), alSym("oo"), 16},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
	}
}

// RFC 2104 HMAC-SHA1 raw driver and `bytes-hmac-sha1` builtin entrypoint.
// local
func xaAirRtW1dHmacSha1Routines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_hmac_sha1_raw",
			[]any{
				[]any{alSym("kp"), alSym("i64")},
				[]any{alSym("klen"), alSym("i64")},
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("mlen"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("iv"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha1_iv"}}},
					},
					[]any{
						alSym("hcp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_hmac_consts"}}},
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
					[]any{alSym("ip_c"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("hcp"), 0}},
					[]any{alSym("op_c"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("hcp"), 16}},
					[]any{alSym("scr"), alSym("ptr"), []any{alSym("alloca"), 408}},
					[]any{alSym("st"), alSym("ptr"), alSym("scr")},
					[]any{alSym("wp"), alSym("ptr"), []any{alSym("ptr+"), alSym("scr"), 24}},
					[]any{alSym("ipad"), alSym("ptr"), []any{alSym("ptr+"), alSym("scr"), 88}},
					[]any{alSym("blk"), alSym("ptr"), []any{alSym("ptr+"), alSym("scr"), 152}},
					[]any{alSym("opad"), alSym("ptr"), []any{alSym("ptr+"), alSym("scr"), 280}},
					[]any{alSym("oblk"), alSym("ptr"), []any{alSym("ptr+"), alSym("scr"), 344}},
					[]any{alSym("nfull"), alSym("i64"), []any{alSym("shr"), alSym("mlen"), 6}},
					[]any{alSym("rem"), alSym("i64"), []any{alSym("and"), alSym("mlen"), 63}},
					[]any{alSym("j"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_w1d_sha1_zero64", alSym("ipad")},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("klen"), 64},
					[]any{
						alSym("call-void"),
						"rt_w1d_sha1_raw",
						alSym("kp"),
						alSym("klen"),
						[]any{alSym("ptr->i64"), alSym("ipad")},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("klen"), 0},
						[]any{alSym("memcpy"), alSym("ipad"), []any{alSym("i64->ptr"), alSym("kp")}, alSym("klen")},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), 64},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("kw"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ipad"), alSym("j")}}},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("opad"),
							alSym("j"),
							[]any{alSym("xor"), alSym("kw"), alSym("op_c")},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("ipad"),
							alSym("j"),
							[]any{alSym("xor"), alSym("kw"), alSym("ip_c")},
						},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("st"),
					0,
					[]any{alSym("load"), alSym("i64"), alSym("iv"), 0},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("st"),
					8,
					[]any{alSym("load"), alSym("i64"), alSym("iv"), 8},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("st"),
					16,
					[]any{alSym("load"), alSym("i32"), alSym("iv"), 16},
				},
				[]any{alSym("call-void"), "rt_w1d_sha1_zero64", alSym("blk")},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("rem"), 56},
					[]any{alSym("call-void"), "rt_w1d_sha1_zero64", []any{alSym("ptr+"), alSym("blk"), 64}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("rem"), 0},
					[]any{
						alSym("memcpy"),
						alSym("blk"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("mp"), []any{alSym("shl"), alSym("nfull"), 6}}},
						alSym("rem"),
					},
				},
				[]any{
					alSym("store"),
					alSym("i8"),
					alSym("blk"),
					alSym("rem"),
					[]any{alSym("trunc"), alSym("i8"), 128},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("nb"), alSym("i64"), []any{alSym("if"), []any{alSym(">="), alSym("rem"), 56}, 2, 1}}},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("blk"),
						[]any{alSym("-"), []any{alSym("shl"), alSym("nb"), 6}, 8},
						[]any{alSym("bswap64"), []any{alSym("shl"), []any{alSym("+"), alSym("mlen"), 64}, 3}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("shani"), 1},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("nfull"), 0},
							[]any{
								alSym("call-void"),
								"rt_sha1_blocks_shani",
								alSym("st"),
								[]any{alSym("ptr->i64"), alSym("ipad")},
								[]any{alSym("+"), alSym("nb"), 1},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_sha1_blocks_shani",
									alSym("st"),
									[]any{alSym("ptr->i64"), alSym("ipad")},
									1,
								},
								[]any{alSym("call-void"), "rt_sha1_blocks_shani", alSym("st"), alSym("mp"), alSym("nfull")},
								[]any{
									alSym("call-void"),
									"rt_sha1_blocks_shani",
									alSym("st"),
									[]any{alSym("ptr->i64"), alSym("blk")},
									alSym("nb"),
								},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_w1d_sha1_compress",
								alSym("st"),
								[]any{alSym("ptr->i64"), alSym("ipad")},
								1,
								alSym("wp"),
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("nfull"), 0},
								[]any{
									alSym("call-void"),
									"rt_w1d_sha1_compress",
									alSym("st"),
									alSym("mp"),
									alSym("nfull"),
									alSym("wp"),
								},
							},
							[]any{
								alSym("call-void"),
								"rt_w1d_sha1_compress",
								alSym("st"),
								[]any{alSym("ptr->i64"), alSym("blk")},
								alSym("nb"),
								alSym("wp"),
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_sha1_zero64", alSym("oblk")},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("oblk"),
					0,
					[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 0}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("oblk"),
					4,
					[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 4}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("oblk"),
					8,
					[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 8}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("oblk"),
					12,
					[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 12}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("oblk"),
					16,
					[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 16}},
				},
				[]any{alSym("store"), alSym("i8"), alSym("oblk"), 20, []any{alSym("trunc"), alSym("i8"), 128}},
				[]any{alSym("store"), alSym("i64"), alSym("oblk"), 56, []any{alSym("bswap64"), 672}},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("st"),
					0,
					[]any{alSym("load"), alSym("i64"), alSym("iv"), 0},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("st"),
					8,
					[]any{alSym("load"), alSym("i64"), alSym("iv"), 8},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("st"),
					16,
					[]any{alSym("load"), alSym("i32"), alSym("iv"), 16},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("shani"), 1},
					[]any{
						alSym("call-void"),
						"rt_sha1_blocks_shani",
						alSym("st"),
						[]any{alSym("ptr->i64"), alSym("opad")},
						2,
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_sha1_compress",
						alSym("st"),
						[]any{alSym("ptr->i64"), alSym("opad")},
						2,
						alSym("wp"),
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("o"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("op")}}},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("o"),
						0,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 0}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("o"),
						4,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 4}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("o"),
						8,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 8}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("o"),
						12,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 12}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("o"),
						16,
						[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("st"), 16}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("shani"), 1},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("st"), 0, 0},
						[]any{alSym("store"), alSym("i64"), alSym("st"), 8, 0},
						[]any{alSym("store"), alSym("i64"), alSym("st"), 16, 0},
						[]any{alSym("call-void"), "rt_w1d_sha1_zero64", alSym("ipad")},
						[]any{alSym("call-void"), "rt_w1d_sha1_zero64", alSym("blk")},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("rem"), 56},
							[]any{alSym("call-void"), "rt_w1d_sha1_zero64", []any{alSym("ptr+"), alSym("blk"), 64}},
						},
						[]any{alSym("call-void"), "rt_w1d_sha1_zero64", alSym("opad")},
						[]any{alSym("call-void"), "rt_w1d_sha1_zero64", alSym("oblk")},
					},
					[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("scr"), 408},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_hmac_sha1",
			[]any{[]any{alSym("key"), alSym("val")}, []any{alSym("msg"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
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
								[]any{alSym("select"), []any{alSym(">"), alSym("klen0"), 64}, alSym("klen0"), 0},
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
						[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", 20}},
						[]any{alSym("ok"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("key")}, 2}},
						[]any{alSym("om"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("msg")}, 2}},
						[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_hmac_sha1_raw",
						[]any{alSym("+"), alSym("ok"), 16},
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ok")}, 8},
						[]any{alSym("+"), alSym("om"), 16},
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("om")}, 8},
						[]any{alSym("+"), alSym("oo"), 16},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
	}
}

// Portable constant-time AES-128/256 inverse block cipher, AES-128 CBC-MAC, and AES-128 CTR32BE routines.
// local
func xaAirRtW1dAesBlkSw() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_aes_inv_aff",
			[]any{[]any{alSym("x"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("r1"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_byte_rot", alSym("x"), 1, -72340172838076674},
					},
					[]any{
						alSym("r3"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_byte_rot", alSym("x"), 3, -506381209866536712},
					},
					[]any{
						alSym("r6"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_byte_rot", alSym("x"), 6, -4557430888798830400},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("xor"),
						[]any{alSym("xor"), alSym("r1"), alSym("r3")},
						[]any{alSym("xor"), alSym("r6"), 361700864190383365},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_aes_inv_sub_bytes",
			[]any{[]any{alSym("x"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("a"), alSym("i64"), []any{alSym("call"), "rt_w1d_aes_inv_aff", alSym("x")}},
					[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_w1d_aes_sub_bytes", alSym("a")}},
				},
				[]any{alSym("ret"), []any{alSym("call"), "rt_w1d_aes_inv_aff", alSym("s")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_aes_dec_sw",
			[]any{
				[]any{alSym("rk"), alSym("ptr")},
				[]any{alSym("nr"), alSym("i64")},
				[]any{alSym("inp"), alSym("i64")},
				[]any{alSym("outp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 32}},
					[]any{alSym("ip"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("inp")}},
					[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("outp")}},
					[]any{alSym("top"), alSym("i64"), []any{alSym("*"), alSym("nr"), 16}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("st"),
					0,
					[]any{
						alSym("xor"),
						[]any{alSym("load"), alSym("i64"), alSym("ip"), 0},
						[]any{alSym("load"), alSym("i64"), alSym("rk"), alSym("top")},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("st"),
					8,
					[]any{
						alSym("xor"),
						[]any{alSym("load"), alSym("i64"), alSym("ip"), 8},
						[]any{alSym("load"), alSym("i64"), alSym("rk"), []any{alSym("+"), alSym("top"), 8}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("r"), alSym("i64"), []any{alSym("-"), alSym("nr"), 1}}},
					[]any{
						alSym("while"),
						[]any{alSym(">="), alSym("r"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("ro"), alSym("i64"), []any{alSym("*"), alSym("r"), 16}}},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("st"),
								16,
								[]any{alSym("load"), alSym("i8"), alSym("st"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("st"),
								17,
								[]any{alSym("load"), alSym("i8"), alSym("st"), 13},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("st"),
								18,
								[]any{alSym("load"), alSym("i8"), alSym("st"), 10},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("st"),
								19,
								[]any{alSym("load"), alSym("i8"), alSym("st"), 7},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("st"),
								20,
								[]any{alSym("load"), alSym("i8"), alSym("st"), 4},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("st"),
								21,
								[]any{alSym("load"), alSym("i8"), alSym("st"), 1},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("st"),
								22,
								[]any{alSym("load"), alSym("i8"), alSym("st"), 14},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("st"),
								23,
								[]any{alSym("load"), alSym("i8"), alSym("st"), 11},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("st"),
								24,
								[]any{alSym("load"), alSym("i8"), alSym("st"), 8},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("st"),
								25,
								[]any{alSym("load"), alSym("i8"), alSym("st"), 5},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("st"),
								26,
								[]any{alSym("load"), alSym("i8"), alSym("st"), 2},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("st"),
								27,
								[]any{alSym("load"), alSym("i8"), alSym("st"), 15},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("st"),
								28,
								[]any{alSym("load"), alSym("i8"), alSym("st"), 12},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("st"),
								29,
								[]any{alSym("load"), alSym("i8"), alSym("st"), 9},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("st"),
								30,
								[]any{alSym("load"), alSym("i8"), alSym("st"), 6},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("st"),
								31,
								[]any{alSym("load"), alSym("i8"), alSym("st"), 3},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("st"),
								16,
								[]any{
									alSym("xor"),
									[]any{
										alSym("call"),
										"rt_w1d_aes_inv_sub_bytes",
										[]any{alSym("load"), alSym("i64"), alSym("st"), 16},
									},
									[]any{alSym("load"), alSym("i64"), alSym("rk"), alSym("ro")},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("st"),
								24,
								[]any{
									alSym("xor"),
									[]any{
										alSym("call"),
										"rt_w1d_aes_inv_sub_bytes",
										[]any{alSym("load"), alSym("i64"), alSym("st"), 24},
									},
									[]any{alSym("load"), alSym("i64"), alSym("rk"), []any{alSym("+"), alSym("ro"), 8}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("r"), 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("c"), alSym("i64"), 0}},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("c"), 16},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("a0"),
													alSym("i64"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), alSym("st"), []any{alSym("+"), 16, alSym("c")}},
													},
												},
												[]any{
													alSym("a1"),
													alSym("i64"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), alSym("st"), []any{alSym("+"), 17, alSym("c")}},
													},
												},
												[]any{
													alSym("a2"),
													alSym("i64"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), alSym("st"), []any{alSym("+"), 18, alSym("c")}},
													},
												},
												[]any{
													alSym("a3"),
													alSym("i64"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), alSym("st"), []any{alSym("+"), 19, alSym("c")}},
													},
												},
												[]any{
													alSym("u"),
													alSym("i64"),
													[]any{
														alSym("call"),
														"rt_w1d_aes_xtime",
														[]any{alSym("call"), "rt_w1d_aes_xtime", []any{alSym("xor"), alSym("a0"), alSym("a2")}},
													},
												},
												[]any{
													alSym("v"),
													alSym("i64"),
													[]any{
														alSym("call"),
														"rt_w1d_aes_xtime",
														[]any{alSym("call"), "rt_w1d_aes_xtime", []any{alSym("xor"), alSym("a1"), alSym("a3")}},
													},
												},
												[]any{alSym("b0"), alSym("i64"), []any{alSym("xor"), alSym("a0"), alSym("u")}},
												[]any{alSym("b1"), alSym("i64"), []any{alSym("xor"), alSym("a1"), alSym("v")}},
												[]any{alSym("b2"), alSym("i64"), []any{alSym("xor"), alSym("a2"), alSym("u")}},
												[]any{alSym("b3"), alSym("i64"), []any{alSym("xor"), alSym("a3"), alSym("v")}},
												[]any{
													alSym("t0"),
													alSym("i64"),
													[]any{
														alSym("xor"),
														[]any{alSym("xor"), alSym("b0"), alSym("b1")},
														[]any{alSym("xor"), alSym("b2"), alSym("b3")},
													},
												},
												[]any{
													alSym("x0"),
													alSym("i64"),
													[]any{alSym("call"), "rt_w1d_aes_xtime", []any{alSym("xor"), alSym("b0"), alSym("b1")}},
												},
												[]any{
													alSym("x1"),
													alSym("i64"),
													[]any{alSym("call"), "rt_w1d_aes_xtime", []any{alSym("xor"), alSym("b1"), alSym("b2")}},
												},
												[]any{
													alSym("x2"),
													alSym("i64"),
													[]any{alSym("call"), "rt_w1d_aes_xtime", []any{alSym("xor"), alSym("b2"), alSym("b3")}},
												},
												[]any{
													alSym("x3"),
													alSym("i64"),
													[]any{alSym("call"), "rt_w1d_aes_xtime", []any{alSym("xor"), alSym("b3"), alSym("b0")}},
												},
											},
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("st"),
												alSym("c"),
												[]any{
													alSym("trunc"),
													alSym("i8"),
													[]any{alSym("xor"), alSym("b0"), []any{alSym("xor"), alSym("t0"), alSym("x0")}},
												},
											},
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("st"),
												[]any{alSym("+"), alSym("c"), 1},
												[]any{
													alSym("trunc"),
													alSym("i8"),
													[]any{alSym("xor"), alSym("b1"), []any{alSym("xor"), alSym("t0"), alSym("x1")}},
												},
											},
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("st"),
												[]any{alSym("+"), alSym("c"), 2},
												[]any{
													alSym("trunc"),
													alSym("i8"),
													[]any{alSym("xor"), alSym("b2"), []any{alSym("xor"), alSym("t0"), alSym("x2")}},
												},
											},
											[]any{
												alSym("store"),
												alSym("i8"),
												alSym("st"),
												[]any{alSym("+"), alSym("c"), 3},
												[]any{
													alSym("trunc"),
													alSym("i8"),
													[]any{alSym("xor"), alSym("b3"), []any{alSym("xor"), alSym("t0"), alSym("x3")}},
												},
											},
										},
										[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 4}},
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("op"),
										0,
										[]any{alSym("load"), alSym("i64"), alSym("st"), 16},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("op"),
										8,
										[]any{alSym("load"), alSym("i64"), alSym("st"), 24},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("r"), []any{alSym("-"), alSym("r"), 1}},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("st"), 32},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_aes_ecb_op",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("blk"), alSym("val")},
				[]any{alSym("klen"), alSym("i64")},
				[]any{alSym("isdec"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wk"), alSym("i64"), []any{alSym("val->i64"), alSym("key")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("blk")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wk"), 7}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 2},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wk"), 2}},
							8,
						},
						alSym("klen"),
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_key"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 2}},
							8,
						},
						16,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_blk"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", 1},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", 16}},
						[]any{
							alSym("kp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("key")}, 2}, 16},
						},
						[]any{
							alSym("bp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("blk")}, 2}, 16},
						},
						[]any{
							alSym("op"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
						},
						[]any{
							alSym("nr"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("=="), alSym("klen"), 32}, 14, 10},
						},
						[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 40}}},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, alSym("kp")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 8, alSym("bp")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 16, alSym("op")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, alSym("nr")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, alSym("isdec")},
							[]any{alSym("call"), "rt_aead_aes_ecb_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("rk"), alSym("ptr"), []any{alSym("alloca"), 240}}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("nr"), 14},
								[]any{alSym("call-void"), "rt_w1d_aes256_expand_sw", alSym("kp"), alSym("rk")},
								[]any{alSym("call-void"), "rt_w1d_aes128_expand_sw", alSym("kp"), alSym("rk")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("isdec"), 0},
								[]any{
									alSym("call-void"),
									"rt_w1d_aes_dec_sw",
									alSym("rk"),
									alSym("nr"),
									alSym("bp"),
									alSym("op"),
								},
								[]any{
									alSym("call-void"),
									"rt_w1d_aes_enc_sw",
									alSym("rk"),
									alSym("nr"),
									alSym("bp"),
									alSym("op"),
								},
							},
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("rk"), 240},
						},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_aes256_ecb_block",
			[]any{[]any{alSym("key"), alSym("val")}, []any{alSym("blk"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("tailcall"), "rt_w1d_aes_ecb_op", alSym("key"), alSym("blk"), 32, 0},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_aes128_ecb_decrypt_block",
			[]any{[]any{alSym("key"), alSym("val")}, []any{alSym("blk"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("tailcall"), "rt_w1d_aes_ecb_op", alSym("key"), alSym("blk"), 16, 1},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_aes256_ecb_decrypt_block",
			[]any{[]any{alSym("key"), alSym("val")}, []any{alSym("blk"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("tailcall"), "rt_w1d_aes_ecb_op", alSym("key"), alSym("blk"), 32, 1},
		},
	}
}

// AES-128 CBC-MAC and AES-128 CTR32BE runtime builtins (`bytes-aes128-cbc-mac`, `bytes-aes128-ctr32be`).
// local
func xaAirRtW1dAesModeBuiltins() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_bytes_aes128_cbc_mac",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("iv"), alSym("val")},
				[]any{alSym("blks"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wk"), alSym("i64"), []any{alSym("val->i64"), alSym("key")}},
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("iv")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("blks")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wk"), 7}, 2},
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 2},
							[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 2},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wk"), 2}},
							8,
						},
						16,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_key"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ilen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wi"), 2}},
								8,
							},
						},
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
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("ilen"), 16},
							[]any{alSym("!="), []any{alSym("and"), alSym("blen"), 15}, 0},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_blk"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("nblks"), alSym("i64"), []any{alSym("shr"), alSym("blen"), 4}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), 1, alSym("nblks")}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", 16}},
								[]any{
									alSym("kp"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("key")}, 2}, 16},
								},
								[]any{
									alSym("ivp"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("iv")}, 2}, 16},
								},
								[]any{
									alSym("bp"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("blks")}, 2}, 16},
								},
								[]any{
									alSym("op"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
								},
								[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 40}}},
									[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, alSym("kp")},
									[]any{alSym("store"), alSym("i64"), alSym("ctx"), 8, alSym("ivp")},
									[]any{alSym("store"), alSym("i64"), alSym("ctx"), 16, alSym("bp")},
									[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, alSym("nblks")},
									[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, alSym("op")},
									[]any{alSym("call"), "rt_aead_aes128_cbcmac_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("optr"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("op")}}},
									[]any{alSym("memcpy"), alSym("optr"), []any{alSym("i64->ptr"), alSym("ivp")}, 16},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("nblks"), 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("rk"), alSym("ptr"), []any{alSym("alloca"), 176}},
												[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 16}},
												[]any{alSym("pos"), alSym("i64"), 0},
											},
											[]any{alSym("call-void"), "rt_w1d_aes128_expand_sw", alSym("kp"), alSym("rk")},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("pos"), alSym("blen")},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("cur"),
															alSym("ptr"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp"), alSym("pos")}},
														},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("tmp"),
														0,
														[]any{
															alSym("xor"),
															[]any{alSym("load"), alSym("i64"), alSym("optr"), 0},
															[]any{alSym("load"), alSym("i64"), alSym("cur"), 0},
														},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("tmp"),
														8,
														[]any{
															alSym("xor"),
															[]any{alSym("load"), alSym("i64"), alSym("optr"), 8},
															[]any{alSym("load"), alSym("i64"), alSym("cur"), 8},
														},
													},
													[]any{
														alSym("call-void"),
														"rt_w1d_aes_enc_sw",
														alSym("rk"),
														10,
														[]any{alSym("ptr->i64"), alSym("tmp")},
														alSym("op"),
													},
												},
												[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 16}},
											},
											[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("tmp"), 16},
											[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("rk"), 176},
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
		[]any{
			alSym("routine"),
			"rt_b_bytes_aes128_ctr32be",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("iv"), alSym("val")},
				[]any{alSym("data"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wk"), alSym("i64"), []any{alSym("val->i64"), alSym("key")}},
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("iv")}},
					[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("data")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wk"), 7}, 2},
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 2},
							[]any{alSym("!="), []any{alSym("and"), alSym("wd"), 7}, 2},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wk"), 2}},
							8,
						},
						16,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_key"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wi"), 2}},
							8,
						},
						16,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_blk"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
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
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), alSym("dlen"), 4}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("dlen"), 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_str_alloc", 0}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("dlen")}},
							[]any{
								alSym("kp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("key")}, 2}, 16},
							},
							[]any{
								alSym("ivp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("iv")}, 2}, 16},
							},
							[]any{
								alSym("dp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data")}, 2}, 16},
							},
							[]any{
								alSym("op"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
							},
							[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 40}}},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, alSym("kp")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 8, alSym("ivp")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 16, alSym("dp")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, alSym("dlen")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, alSym("op")},
								[]any{alSym("call"), "rt_aead_aes128_ctr_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("rk"), alSym("ptr"), []any{alSym("alloca"), 176}},
									[]any{alSym("ctr"), alSym("ptr"), []any{alSym("alloca"), 16}},
									[]any{alSym("ks"), alSym("ptr"), []any{alSym("alloca"), 16}},
									[]any{alSym("pos"), alSym("i64"), 0},
								},
								[]any{alSym("call-void"), "rt_w1d_aes128_expand_sw", alSym("kp"), alSym("rk")},
								[]any{alSym("memcpy"), alSym("ctr"), []any{alSym("i64->ptr"), alSym("ivp")}, 16},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("pos"), alSym("dlen")},
									[]any{
										alSym("call-void"),
										"rt_w1d_aes_enc_sw",
										alSym("rk"),
										10,
										[]any{alSym("ptr->i64"), alSym("ctr")},
										[]any{alSym("ptr->i64"), alSym("ks")},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("dlen"), alSym("pos")}},
											[]any{alSym("j"), alSym("i64"), 0},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("rem"), 16},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("sp"),
														alSym("ptr"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dp"), alSym("pos")}},
													},
													[]any{
														alSym("tp"),
														alSym("ptr"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("op"), alSym("pos")}},
													},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("tp"),
													0,
													[]any{
														alSym("xor"),
														[]any{alSym("load"), alSym("i64"), alSym("sp"), 0},
														[]any{alSym("load"), alSym("i64"), alSym("ks"), 0},
													},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("tp"),
													8,
													[]any{
														alSym("xor"),
														[]any{alSym("load"), alSym("i64"), alSym("sp"), 8},
														[]any{alSym("load"), alSym("i64"), alSym("ks"), 8},
													},
												},
												[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 16}},
											},
											[]any{
												alSym("progn"),
												[]any{
													alSym("while"),
													[]any{alSym("<"), alSym("j"), alSym("rem")},
													[]any{
														alSym("store"),
														alSym("i8"),
														[]any{
															alSym("i64->ptr"),
															[]any{alSym("+"), alSym("op"), []any{alSym("+"), alSym("pos"), alSym("j")}},
														},
														0,
														[]any{
															alSym("trunc"),
															alSym("i8"),
															[]any{
																alSym("xor"),
																[]any{
																	alSym("zext"),
																	alSym("i64"),
																	[]any{
																		alSym("load"),
																		alSym("i8"),
																		[]any{
																			alSym("i64->ptr"),
																			[]any{alSym("+"), alSym("dp"), []any{alSym("+"), alSym("pos"), alSym("j")}},
																		},
																		0,
																	},
																},
																[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ks"), alSym("j")}},
															},
														},
													},
													[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
												},
												[]any{alSym("set!"), alSym("pos"), alSym("dlen")},
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("ctr"),
										12,
										[]any{
											alSym("bswap32"),
											[]any{
												alSym("trunc"),
												alSym("i32"),
												[]any{
													alSym("+"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("ctr"), 12}},
													},
													1,
												},
											},
										},
									},
								},
								[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("ctr"), 16},
								[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("ks"), 16},
								[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("rk"), 176},
							},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// Variable-base 4-bit odd-signed-window P-256 scalar multiplication helper for `i64-vec-ecc` op 16 (e=1).
// local
func xaAirRtW1dEccVmulRoutine() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p256_vmul",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("kp"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("k"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("kp")}},
					[]any{alSym("k0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("k"), 0}},
					[]any{alSym("k1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("k"), 8}},
					[]any{alSym("k2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("k"), 16}},
					[]any{alSym("k3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("k"), 24}},
					[]any{alSym("k4"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("k"), 32}},
					[]any{
						alSym("w0"),
						alSym("i64"),
						[]any{alSym("or"), alSym("k0"), []any{alSym("shl"), alSym("k1"), 52}},
					},
					[]any{
						alSym("w1"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shr"), alSym("k1"), 12}, []any{alSym("shl"), alSym("k2"), 40}},
					},
					[]any{
						alSym("w2"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shr"), alSym("k2"), 24}, []any{alSym("shl"), alSym("k3"), 28}},
					},
					[]any{
						alSym("w3"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shr"), alSym("k3"), 36}, []any{alSym("shl"), alSym("k4"), 16}},
					},
					[]any{alSym("qt"), alSym("ptr"), []any{alSym("alloca"), 512}},
					[]any{alSym("qti"), alSym("i64"), []any{alSym("ptr->i64"), alSym("qt")}},
					[]any{alSym("u"), alSym("ptr"), []any{alSym("alloca"), 32}},
					[]any{alSym("z0"), alSym("ptr"), []any{alSym("alloca"), 32}},
					[]any{alSym("ny"), alSym("ptr"), []any{alSym("alloca"), 32}},
					[]any{alSym("z0i"), alSym("i64"), []any{alSym("ptr->i64"), alSym("z0")}},
					[]any{alSym("nyi"), alSym("i64"), []any{alSym("ptr->i64"), alSym("ny")}},
					[]any{alSym("m"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("m"), 8},
					[]any{
						alSym("memcpy"),
						[]any{alSym("ptr+"), alSym("qt"), []any{alSym("shl"), alSym("m"), 6}},
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("+"), alSym("sb"), 800}, []any{alSym("*"), alSym("m"), 96}},
						},
						64,
					},
					[]any{alSym("set!"), alSym("m"), []any{alSym("+"), alSym("m"), 1}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("u"),
					0,
					[]any{alSym("or"), []any{alSym("shr"), alSym("w0"), 1}, []any{alSym("shl"), alSym("w1"), 63}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("u"),
					8,
					[]any{alSym("or"), []any{alSym("shr"), alSym("w1"), 1}, []any{alSym("shl"), alSym("w2"), 63}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("u"),
					16,
					[]any{alSym("or"), []any{alSym("shr"), alSym("w2"), 1}, []any{alSym("shl"), alSym("w3"), 63}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("u"), 24, []any{alSym("shr"), alSym("w3"), 1}},
				[]any{alSym("memset"), alSym("z0"), 0, 32},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("idx63"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("shr"), []any{alSym("load"), alSym("i64"), alSym("u"), 24}, 60},
								7,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("hw"), 0},
						[]any{alSym("call-void"), "rt_ecc_lookup_hw", alSym("sb"), alSym("qti"), 2, 8, alSym("idx63")},
						[]any{alSym("call-void"), "rt_w1d_ecc_lookup", alSym("sb"), alSym("qti"), 8, 8, alSym("idx63")},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), 64}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), 672}},
						32,
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("j"), alSym("i64"), 62}},
					[]any{
						alSym("while"),
						[]any{alSym(">="), alSym("j"), 1},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("wj"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										alSym("u"),
										[]any{alSym("shl"), []any{alSym("shr"), alSym("j"), 4}, 3},
									},
								},
								[]any{
									alSym("vj"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{alSym("shr"), alSym("wj"), []any{alSym("shl"), []any{alSym("and"), alSym("j"), 15}, 2}},
										15,
									},
								},
								[]any{alSym("neg"), alSym("i64"), []any{alSym("xor"), []any{alSym("shr"), alSym("vj"), 3}, 1}},
								[]any{
									alSym("idx"),
									alSym("i64"),
									[]any{alSym("and"), []any{alSym("xor"), alSym("vj"), []any{alSym("-"), 0, alSym("neg")}}, 7},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("hw"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_p256_dbl_hw", alSym("sb"), 4},
									[]any{
										alSym("call-void"),
										"rt_ecc_lookup_hw",
										[]any{alSym("+"), alSym("sb"), 96},
										alSym("qti"),
										2,
										8,
										alSym("idx"),
									},
									[]any{
										alSym("call-void"),
										"rt_p256_madd_hw",
										alSym("sb"),
										[]any{alSym("+"), alSym("sb"), 96},
										alSym("neg"),
										[]any{alSym("+"), alSym("sb"), 320},
									},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1d_ecc_p256_dbl_sw", alSym("sb"), 4},
									[]any{
										alSym("call-void"),
										"rt_w1d_ecc_lookup",
										[]any{alSym("+"), alSym("sb"), 96},
										alSym("qti"),
										8,
										8,
										alSym("idx"),
									},
									[]any{
										alSym("call-void"),
										"rt_w1d_ecc_p256_madd_sw",
										alSym("sb"),
										[]any{alSym("+"), alSym("sb"), 96},
										alSym("neg"),
										[]any{alSym("+"), alSym("sb"), 320},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("j"), []any{alSym("-"), alSym("j"), 1}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("v0"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("u"), 0}, 15},
						},
						[]any{alSym("neg0"), alSym("i64"), []any{alSym("xor"), []any{alSym("shr"), alSym("v0"), 3}, 1}},
						[]any{
							alSym("idx0"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("xor"), alSym("v0"), []any{alSym("-"), 0, alSym("neg0")}}, 7},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("hw"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_p256_dbl_hw", alSym("sb"), 4},
							[]any{
								alSym("call-void"),
								"rt_ecc_lookup_hw",
								[]any{alSym("+"), alSym("sb"), 192},
								alSym("qti"),
								2,
								8,
								alSym("idx0"),
							},
							[]any{
								alSym("call-void"),
								"rt_p256_sub_hw",
								alSym("nyi"),
								alSym("z0i"),
								[]any{alSym("+"), alSym("sb"), 224},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w1d_ecc_p256_dbl_sw", alSym("sb"), 4},
							[]any{
								alSym("call-void"),
								"rt_w1d_ecc_lookup",
								[]any{alSym("+"), alSym("sb"), 192},
								alSym("qti"),
								8,
								8,
								alSym("idx0"),
							},
							[]any{
								alSym("call-void"),
								"rt_w1d_ecc_sub",
								alSym("nyi"),
								alSym("z0i"),
								[]any{alSym("+"), alSym("sb"), 224},
								1,
							},
						},
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_cmov",
						[]any{alSym("+"), alSym("sb"), 224},
						alSym("nyi"),
						4,
						[]any{alSym("-"), 0, alSym("neg0")},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), 256}},
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), 672}},
						32,
					},
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("qt"), 512},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("u"), 32},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("ny"), 32},
			},
		},
	}
}

// Target stubs for the AES ECB/CBC-MAC/CTR leaves (`a64-p` selects `a64-aead-hw` replacement on Linux AArch64).
func xaAirRtW1dAesBlkStubs(a64P any) any {
	if alTruthy(a64P) {
		return []any{
			[]any{
				alSym("routine"),
				"rt_aead_aes_ecb_hw",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_aead_aes128_cbcmac_hw",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_aead_aes128_ctr_hw",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 0},
			},
		}
	} else {
		return []any{
			[]any{
				alSym("routine"),
				"rt_aead_aes_ecb_hw",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_aead_aes128_cbcmac_hw",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_aead_aes128_ctr_hw",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
		}
	}
}

// Complete SHA-1, HMAC-SHA1, and AES block-mode routine list merged into `xa-air-rt-w1d-routines`.
func xaAirRtW1dSha1Routines() any {
	return alCons(xaAirRtW1dSha1CompressRoutine(), xaAppendFast(
		xaAirRtW1dSha1HashRoutines(),
		xaAppendFast(
			xaAirRtW1dHmacSha1Routines(),
			xaAppendFast(
				xaAirRtW1dAesBlkSw(),
				xaAppendFast(xaAirRtW1dAesModeBuiltins(), xaAirRtW1dEccVmulRoutine()),
			),
		),
	))
}

