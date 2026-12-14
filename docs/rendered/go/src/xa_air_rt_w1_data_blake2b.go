// [Alien pure view (go) | 15 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
func alStr(x any) string {
	switch v := x.(type) {
	case string:
		return v
	case int64:
		if v == 0 { return "0" }
		neg := v < 0
		var u uint64
		if neg { u = uint64(-v) } else { u = uint64(v) }
		var buf [20]byte
		i := len(buf)
		for u > 0 { i--; buf[i] = byte('0' + u%10); u /= 10 }
		if neg { i--; buf[i] = '-' }
		return string(buf[i:])
	case int:
		return alStr(int64(v))
	case bool:
		if v { return "t" }
		return "nil"
	case nil:
		return "nil"
	default:
		return ""
	}
}
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Serialize a list of (low32 high32) 64-bit word pairs into little-endian bytes for static .rodata.
// local
func xaAirRtW1dB2bU64Bytes(hs any, acc any) any {
	if (hs == nil) {
		return reverse(acc)
	} else {
		p := alHead(hs)
		lo := alHead(p)
		hi := alHead(alTail(p))
		return xaAirRtW1dB2bU64Bytes(
			alTail(hs),
			alCons((alShr(hi, 24) & 255), alCons((alShr(hi, 16) & 255), alCons((alShr(hi, 8) & 255), alCons((hi & 255), alCons((alShr(lo, 24) & 255), alCons((alShr(lo, 16) & 255), alCons((alShr(lo, 8) & 255), alCons((lo & 255), acc)))))))),
		)
	}
}

// Static BLAKE2b and Argon2 data: 64-byte little-endian IV table and parameter validation error messages.
func xaAirRtW1dBlake2bData() any {
	return []any{
		[]any{
			alSym("data"),
			"rt_d_blake2b_iv",
			"raw",
			xaAirRtW1dB2bU64Bytes(xaAirRtW1dSha512IvHalves(), nil),
		},
		[]any{
			alSym("data"),
			"rt_d_blake2b_bad",
			"string",
			"bytes-blake2b: invalid out-len (1..64), key (0..64), salt (0..16), or personal (0..16)\n",
		},
		[]any{
			alSym("data"),
			"rt_d_argon2_bad",
			"string",
			"i32-vec-argon2-fill-block: invalid block vector, offset, or xor flag\n",
		},
	}
}

// RFC 7693 Section 2.7 message-word permutation rows for rounds 0..11 (rows 10 and 11 repeat 0 and 1).
// local
func xaAirRtW1dB2bSigma() any {
	return []any{
		[]any{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15},
		[]any{14, 10, 4, 8, 9, 15, 13, 6, 1, 12, 0, 2, 11, 7, 5, 3},
		[]any{11, 8, 12, 0, 5, 2, 15, 13, 10, 14, 3, 6, 7, 1, 9, 4},
		[]any{7, 9, 3, 1, 13, 12, 11, 14, 2, 6, 5, 10, 4, 0, 15, 8},
		[]any{9, 0, 5, 7, 2, 4, 10, 15, 14, 1, 11, 12, 6, 8, 3, 13},
		[]any{2, 12, 6, 10, 0, 11, 8, 3, 4, 13, 7, 5, 15, 14, 1, 9},
		[]any{12, 5, 1, 15, 14, 13, 4, 10, 0, 7, 6, 3, 9, 2, 8, 11},
		[]any{13, 11, 7, 14, 12, 1, 3, 9, 5, 0, 15, 4, 8, 6, 2, 10},
		[]any{6, 15, 14, 9, 11, 3, 0, 8, 12, 2, 13, 7, 1, 4, 10, 5},
		[]any{10, 2, 8, 4, 7, 6, 1, 5, 15, 11, 9, 14, 3, 12, 13, 0},
		[]any{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15},
		[]any{14, 10, 4, 8, 9, 15, 13, 6, 1, 12, 0, 2, 11, 7, 5, 3},
	}
}

// Emit one RFC 7693 G(v, a, b, c, d, m[mx], m[my]) quarter-round; two-step rotates match xa-air-rotl-match.
// local
func xaAirRtW1dB2bG(va any, vb any, vc any, vd any, mx any, my any) any {
	return []any{
		[]any{
			alSym("set!"),
			va,
			[]any{
				alSym("+"),
				[]any{alSym("+"), va, vb},
				[]any{alSym("load"), alSym("i64"), alSym("bp"), (mx * 8)},
			},
		},
		[]any{alSym("set!"), vd, []any{alSym("xor"), vd, va}},
		[]any{
			alSym("set!"),
			vd,
			[]any{alSym("or"), []any{alSym("shr"), vd, 32}, []any{alSym("shl"), vd, 32}},
		},
		[]any{alSym("set!"), vc, []any{alSym("+"), vc, vd}},
		[]any{alSym("set!"), vb, []any{alSym("xor"), vb, vc}},
		[]any{
			alSym("set!"),
			vb,
			[]any{alSym("or"), []any{alSym("shr"), vb, 24}, []any{alSym("shl"), vb, 40}},
		},
		[]any{
			alSym("set!"),
			va,
			[]any{
				alSym("+"),
				[]any{alSym("+"), va, vb},
				[]any{alSym("load"), alSym("i64"), alSym("bp"), (my * 8)},
			},
		},
		[]any{alSym("set!"), vd, []any{alSym("xor"), vd, va}},
		[]any{
			alSym("set!"),
			vd,
			[]any{alSym("or"), []any{alSym("shr"), vd, 16}, []any{alSym("shl"), vd, 48}},
		},
		[]any{alSym("set!"), vc, []any{alSym("+"), vc, vd}},
		[]any{alSym("set!"), vb, []any{alSym("xor"), vb, vc}},
		[]any{
			alSym("set!"),
			vb,
			[]any{alSym("or"), []any{alSym("shr"), vb, 63}, []any{alSym("shl"), vb, 1}},
		},
	}
}

// Emit all eight G quarter-rounds (four column, four diagonal) for one SIGMA row.
// local
func xaAirRtW1dB2bRound(row any) any {
	__th_1 := xaAirRtW1dB2bG(alSym("v3"), alSym("v4"), alSym("v9"), alSym("v14"), nth(14, row), nth(15, row))
	__th_2 := xaAppendFast(
		xaAirRtW1dB2bG(alSym("v2"), alSym("v7"), alSym("v8"), alSym("v13"), nth(12, row), nth(13, row)),
		__th_1,
	)
	__th_3 := xaAppendFast(
		xaAirRtW1dB2bG(alSym("v1"), alSym("v6"), alSym("v11"), alSym("v12"), nth(10, row), nth(11, row)),
		__th_2,
	)
	__th_4 := xaAppendFast(
		xaAirRtW1dB2bG(alSym("v0"), alSym("v5"), alSym("v10"), alSym("v15"), nth(8, row), nth(9, row)),
		__th_3,
	)
	__th_5 := xaAppendFast(
		xaAirRtW1dB2bG(alSym("v3"), alSym("v7"), alSym("v11"), alSym("v15"), nth(6, row), nth(7, row)),
		__th_4,
	)
	__th_6 := xaAppendFast(
		xaAirRtW1dB2bG(alSym("v2"), alSym("v6"), alSym("v10"), alSym("v14"), nth(4, row), nth(5, row)),
		__th_5,
	)
	__th_7 := xaAppendFast(
		xaAirRtW1dB2bG(alSym("v1"), alSym("v5"), alSym("v9"), alSym("v13"), nth(2, row), nth(3, row)),
		__th_6,
	)
	return xaAppendFast(
		xaAirRtW1dB2bG(alSym("v0"), alSym("v4"), alSym("v8"), alSym("v12"), nth(0, row), nth(1, row)),
		__th_7,
	)
}

// Flatten all twelve unrolled BLAKE2b rounds in order with compile-time constant message offsets.
// local
func xaAirRtW1dB2bRounds(rows any, acc any) any {
	if (rows == nil) {
		return acc
	} else {
		return xaAirRtW1dB2bRounds(alTail(rows), xaAppendFast(acc, xaAirRtW1dB2bRound(alHead(rows))))
	}
}

// Fully unrolled constant-time 12-round RFC 7693 compression function `rt_w1d_blake2b_compress`.
// local
func xaAirRtW1dBlake2bCompressRoutine() any {
	rounds := xaAirRtW1dB2bRounds(xaAirRtW1dB2bSigma(), nil)
	return []any{
		alSym("routine"),
		"rt_w1d_blake2b_compress",
		[]any{
			[]any{alSym("st"), alSym("ptr")},
			[]any{alSym("blk"), alSym("i64")},
			[]any{alSym("t0"), alSym("i64")},
			[]any{alSym("t1"), alSym("i64")},
			[]any{alSym("f0"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("blk")}},
				[]any{
					alSym("iv"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_blake2b_iv"}}},
				},
				[]any{alSym("v0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 0}},
				[]any{alSym("v1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 8}},
				[]any{alSym("v2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 16}},
				[]any{alSym("v3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 24}},
				[]any{alSym("v4"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 32}},
				[]any{alSym("v5"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 40}},
				[]any{alSym("v6"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 48}},
				[]any{alSym("v7"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 56}},
				[]any{alSym("v8"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("iv"), 0}},
				[]any{alSym("v9"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("iv"), 8}},
				[]any{alSym("v10"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("iv"), 16}},
				[]any{alSym("v11"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("iv"), 24}},
				[]any{
					alSym("v12"),
					alSym("i64"),
					[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("iv"), 32}, alSym("t0")},
				},
				[]any{
					alSym("v13"),
					alSym("i64"),
					[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("iv"), 40}, alSym("t1")},
				},
				[]any{
					alSym("v14"),
					alSym("i64"),
					[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("iv"), 48}, alSym("f0")},
				},
				[]any{alSym("v15"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("iv"), 56}},
			},
			alCons(alSym("progn"), rounds),
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("st"),
				0,
				[]any{
					alSym("xor"),
					[]any{alSym("load"), alSym("i64"), alSym("st"), 0},
					[]any{alSym("xor"), alSym("v0"), alSym("v8")},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("st"),
				8,
				[]any{
					alSym("xor"),
					[]any{alSym("load"), alSym("i64"), alSym("st"), 8},
					[]any{alSym("xor"), alSym("v1"), alSym("v9")},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("st"),
				16,
				[]any{
					alSym("xor"),
					[]any{alSym("load"), alSym("i64"), alSym("st"), 16},
					[]any{alSym("xor"), alSym("v2"), alSym("v10")},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("st"),
				24,
				[]any{
					alSym("xor"),
					[]any{alSym("load"), alSym("i64"), alSym("st"), 24},
					[]any{alSym("xor"), alSym("v3"), alSym("v11")},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("st"),
				32,
				[]any{
					alSym("xor"),
					[]any{alSym("load"), alSym("i64"), alSym("st"), 32},
					[]any{alSym("xor"), alSym("v4"), alSym("v12")},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("st"),
				40,
				[]any{
					alSym("xor"),
					[]any{alSym("load"), alSym("i64"), alSym("st"), 40},
					[]any{alSym("xor"), alSym("v5"), alSym("v13")},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("st"),
				48,
				[]any{
					alSym("xor"),
					[]any{alSym("load"), alSym("i64"), alSym("st"), 48},
					[]any{alSym("xor"), alSym("v6"), alSym("v14")},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("st"),
				56,
				[]any{
					alSym("xor"),
					[]any{alSym("load"), alSym("i64"), alSym("st"), 56},
					[]any{alSym("xor"), alSym("v7"), alSym("v15")},
				},
			},
		},
	}
}

// BLAKE2b multi-block driver and builtin entrypoints (`bytes-blake2b` and `bytes-blake2b-param`).
// local
func xaAirRtW1dBlake2bDrivers() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_blake2b_zero128",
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
			[]any{alSym("store"), alSym("i64"), alSym("p"), 64, 0},
			[]any{alSym("store"), alSym("i64"), alSym("p"), 72, 0},
			[]any{alSym("store"), alSym("i64"), alSym("p"), 80, 0},
			[]any{alSym("store"), alSym("i64"), alSym("p"), 88, 0},
			[]any{alSym("store"), alSym("i64"), alSym("p"), 96, 0},
			[]any{alSym("store"), alSym("i64"), alSym("p"), 104, 0},
			[]any{alSym("store"), alSym("i64"), alSym("p"), 112, 0},
			[]any{alSym("store"), alSym("i64"), alSym("p"), 120, 0},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_blake2b_raw",
			[]any{
				[]any{alSym("od"), alSym("i64")},
				[]any{alSym("ok"), alSym("i64")},
				[]any{alSym("os"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("oo"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("dlen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("od")}, 8},
					},
					[]any{
						alSym("klen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ok")}, 8},
					},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("os")}, 8},
					},
					[]any{
						alSym("plen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("op")}, 8},
					},
					[]any{
						alSym("olen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oo")}, 8},
					},
					[]any{
						alSym("iv"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_blake2b_iv"}}},
					},
					[]any{alSym("scr"), alSym("ptr"), []any{alSym("alloca"), 192}},
					[]any{alSym("st"), alSym("ptr"), alSym("scr")},
					[]any{alSym("blk"), alSym("ptr"), []any{alSym("ptr+"), alSym("scr"), 64}},
					[]any{alSym("t0"), alSym("i64"), 0},
					[]any{alSym("t1"), alSym("i64"), 0},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("st"),
					0,
					[]any{
						alSym("xor"),
						[]any{alSym("load"), alSym("i64"), alSym("iv"), 0},
						[]any{
							alSym("or"),
							[]any{alSym("or"), alSym("olen"), []any{alSym("shl"), alSym("klen"), 8}},
							16842752,
						},
					},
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
					alSym("i64"),
					alSym("st"),
					16,
					[]any{alSym("load"), alSym("i64"), alSym("iv"), 16},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("st"),
					24,
					[]any{alSym("load"), alSym("i64"), alSym("iv"), 24},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("st"),
					32,
					[]any{alSym("load"), alSym("i64"), alSym("iv"), 32},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("st"),
					40,
					[]any{alSym("load"), alSym("i64"), alSym("iv"), 40},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("st"),
					48,
					[]any{alSym("load"), alSym("i64"), alSym("iv"), 48},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("st"),
					56,
					[]any{alSym("load"), alSym("i64"), alSym("iv"), 56},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("slen"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("blk"), 0, 0},
						[]any{alSym("store"), alSym("i64"), alSym("blk"), 8, 0},
						[]any{
							alSym("memcpy"),
							alSym("blk"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("os"), 16}},
							alSym("slen"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("st"),
							32,
							[]any{
								alSym("xor"),
								[]any{alSym("load"), alSym("i64"), alSym("st"), 32},
								[]any{alSym("load"), alSym("i64"), alSym("blk"), 0},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("st"),
							40,
							[]any{
								alSym("xor"),
								[]any{alSym("load"), alSym("i64"), alSym("st"), 40},
								[]any{alSym("load"), alSym("i64"), alSym("blk"), 8},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("plen"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("blk"), 0, 0},
						[]any{alSym("store"), alSym("i64"), alSym("blk"), 8, 0},
						[]any{
							alSym("memcpy"),
							alSym("blk"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("op"), 16}},
							alSym("plen"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("st"),
							48,
							[]any{
								alSym("xor"),
								[]any{alSym("load"), alSym("i64"), alSym("st"), 48},
								[]any{alSym("load"), alSym("i64"), alSym("blk"), 0},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("st"),
							56,
							[]any{
								alSym("xor"),
								[]any{alSym("load"), alSym("i64"), alSym("st"), 56},
								[]any{alSym("load"), alSym("i64"), alSym("blk"), 8},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("klen"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w1d_blake2b_zero128", alSym("blk")},
						[]any{
							alSym("memcpy"),
							alSym("blk"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ok"), 16}},
							alSym("klen"),
						},
						[]any{alSym("set!"), alSym("t0"), 128},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("dlen"), 0},
							[]any{
								alSym("call-void"),
								"rt_w1d_blake2b_compress",
								alSym("st"),
								[]any{alSym("ptr->i64"), alSym("blk")},
								128,
								0,
								-1,
							},
							[]any{
								alSym("call-void"),
								"rt_w1d_blake2b_compress",
								alSym("st"),
								[]any{alSym("ptr->i64"), alSym("blk")},
								128,
								0,
								0,
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym(">"), alSym("dlen"), 0}, []any{alSym("=="), alSym("klen"), 0}},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("pos"), alSym("i64"), 0},
							[]any{alSym("dp"), alSym("i64"), []any{alSym("+"), alSym("od"), 16}},
						},
						[]any{
							alSym("while"),
							[]any{alSym(">"), []any{alSym("-"), alSym("dlen"), alSym("pos")}, 128},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("nt0"), alSym("i64"), []any{alSym("+"), alSym("t0"), 128}}},
								[]any{
									alSym("set!"),
									alSym("t1"),
									[]any{
										alSym("+"),
										alSym("t1"),
										[]any{alSym("select"), []any{alSym("u<"), alSym("nt0"), alSym("t0")}, 1, 0},
									},
								},
								[]any{alSym("set!"), alSym("t0"), alSym("nt0")},
							},
							[]any{
								alSym("call-void"),
								"rt_w1d_blake2b_compress",
								alSym("st"),
								[]any{alSym("+"), alSym("dp"), alSym("pos")},
								alSym("t0"),
								alSym("t1"),
								0,
							},
							[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 128}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("dlen"), alSym("pos")}},
								[]any{alSym("nt0"), alSym("i64"), []any{alSym("+"), alSym("t0"), alSym("rem")}},
							},
							[]any{
								alSym("set!"),
								alSym("t1"),
								[]any{
									alSym("+"),
									alSym("t1"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("nt0"), alSym("t0")}, 1, 0},
								},
							},
							[]any{alSym("set!"), alSym("t0"), alSym("nt0")},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("rem"), 128},
								[]any{
									alSym("call-void"),
									"rt_w1d_blake2b_compress",
									alSym("st"),
									[]any{alSym("+"), alSym("dp"), alSym("pos")},
									alSym("t0"),
									alSym("t1"),
									-1,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1d_blake2b_zero128", alSym("blk")},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("rem"), 0},
										[]any{
											alSym("memcpy"),
											alSym("blk"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dp"), alSym("pos")}},
											alSym("rem"),
										},
									},
									[]any{
										alSym("call-void"),
										"rt_w1d_blake2b_compress",
										alSym("st"),
										[]any{alSym("ptr->i64"), alSym("blk")},
										alSym("t0"),
										alSym("t1"),
										-1,
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("oo"), 16}},
					alSym("st"),
					alSym("olen"),
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("scr"), 192},
				[]any{
					alSym("call-void"),
					"rt_w1d_blake2b_compress",
					alSym("st"),
					[]any{alSym("ptr->i64"), alSym("blk")},
					0,
					0,
					0,
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("st"), 64},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_blake2b_param",
			[]any{
				[]any{alSym("data"), alSym("val")},
				[]any{alSym("olen_v"), alSym("val")},
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("salt"), alSym("val")},
				[]any{alSym("pers"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("data")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("olen_v")}},
					[]any{alSym("wk"), alSym("i64"), []any{alSym("val->i64"), alSym("key")}},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("salt")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pers")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wd"), 7}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("wk"), 7}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 2},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_str"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wo"), 7}, 0},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("olen"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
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
						[]any{
							alSym("klen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wk"), 2}},
								8,
							},
						},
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
							alSym("plen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wp"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), []any{alSym("-"), alSym("olen"), 1}, 63},
							[]any{alSym("u>"), alSym("klen"), 64},
							[]any{alSym("u>"), alSym("slen"), 16},
							[]any{alSym("u>"), alSym("plen"), 16},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_blake2b_bad"}},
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
								[]any{alSym("+"), 1, []any{alSym("select"), []any{alSym(">"), alSym("klen"), 0}, 1, 0}},
								[]any{alSym("shr"), alSym("dlen"), 7},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("olen")}},
							[]any{alSym("od"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data")}, 2}},
							[]any{alSym("ok"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("key")}, 2}},
							[]any{alSym("os"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("salt")}, 2}},
							[]any{alSym("op"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pers")}, 2}},
							[]any{alSym("oo"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_blake2b_raw",
							alSym("od"),
							alSym("ok"),
							alSym("os"),
							alSym("op"),
							alSym("oo"),
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_blake2b",
			[]any{
				[]any{alSym("data"), alSym("val")},
				[]any{alSym("olen_v"), alSym("val")},
				[]any{alSym("key"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("tailcall"),
				"rt_b_bytes_blake2b_param",
				alSym("data"),
				alSym("olen_v"),
				alSym("key"),
				[]any{alSym("data"), "rt_d_empty"},
				[]any{alSym("data"), "rt_d_empty"},
			},
		},
	}
}

// Emit one RFC 9106 Argon2 GB(va, vb, vc, vd) quarter-round in native 64-bit i64 arithmetic.
// local
func xaAirRtW1dA2Gb(va any, vb any, vc any, vd any) any {
	return []any{
		[]any{
			alSym("set!"),
			va,
			[]any{
				alSym("+"),
				[]any{alSym("+"), va, vb},
				[]any{
					alSym("shl"),
					[]any{alSym("*"), []any{alSym("and"), va, 4294967295}, []any{alSym("and"), vb, 4294967295}},
					1,
				},
			},
		},
		[]any{alSym("set!"), vd, []any{alSym("xor"), vd, va}},
		[]any{
			alSym("set!"),
			vd,
			[]any{alSym("or"), []any{alSym("shr"), vd, 32}, []any{alSym("shl"), vd, 32}},
		},
		[]any{
			alSym("set!"),
			vc,
			[]any{
				alSym("+"),
				[]any{alSym("+"), vc, vd},
				[]any{
					alSym("shl"),
					[]any{alSym("*"), []any{alSym("and"), vc, 4294967295}, []any{alSym("and"), vd, 4294967295}},
					1,
				},
			},
		},
		[]any{alSym("set!"), vb, []any{alSym("xor"), vb, vc}},
		[]any{
			alSym("set!"),
			vb,
			[]any{alSym("or"), []any{alSym("shr"), vb, 24}, []any{alSym("shl"), vb, 40}},
		},
		[]any{
			alSym("set!"),
			va,
			[]any{
				alSym("+"),
				[]any{alSym("+"), va, vb},
				[]any{
					alSym("shl"),
					[]any{alSym("*"), []any{alSym("and"), va, 4294967295}, []any{alSym("and"), vb, 4294967295}},
					1,
				},
			},
		},
		[]any{alSym("set!"), vd, []any{alSym("xor"), vd, va}},
		[]any{
			alSym("set!"),
			vd,
			[]any{alSym("or"), []any{alSym("shr"), vd, 16}, []any{alSym("shl"), vd, 48}},
		},
		[]any{
			alSym("set!"),
			vc,
			[]any{
				alSym("+"),
				[]any{alSym("+"), vc, vd},
				[]any{
					alSym("shl"),
					[]any{alSym("*"), []any{alSym("and"), vc, 4294967295}, []any{alSym("and"), vd, 4294967295}},
					1,
				},
			},
		},
		[]any{alSym("set!"), vb, []any{alSym("xor"), vb, vc}},
		[]any{
			alSym("set!"),
			vb,
			[]any{alSym("or"), []any{alSym("shr"), vb, 63}, []any{alSym("shl"), vb, 1}},
		},
	}
}

// Flatten all eight RFC 9106 Argon2 P quarter-rounds (four column, four diagonal) over v0..v15.
// local
func xaAirRtW1dA2POps() any {
	__th_1 := xaAirRtW1dA2Gb(alSym("v3"), alSym("v4"), alSym("v9"), alSym("v14"))
	__th_2 := xaAppendFast(xaAirRtW1dA2Gb(alSym("v2"), alSym("v7"), alSym("v8"), alSym("v13")), __th_1)
	__th_3 := xaAppendFast(xaAirRtW1dA2Gb(alSym("v1"), alSym("v6"), alSym("v11"), alSym("v12")), __th_2)
	__th_4 := xaAppendFast(xaAirRtW1dA2Gb(alSym("v0"), alSym("v5"), alSym("v10"), alSym("v15")), __th_3)
	__th_5 := xaAppendFast(xaAirRtW1dA2Gb(alSym("v3"), alSym("v7"), alSym("v11"), alSym("v15")), __th_4)
	__th_6 := xaAppendFast(xaAirRtW1dA2Gb(alSym("v2"), alSym("v6"), alSym("v10"), alSym("v14")), __th_5)
	__th_7 := xaAppendFast(xaAirRtW1dA2Gb(alSym("v1"), alSym("v5"), alSym("v9"), alSym("v13")), __th_6)
	return xaAppendFast(xaAirRtW1dA2Gb(alSym("v0"), alSym("v4"), alSym("v8"), alSym("v12")), __th_7)
}

// Build `let*` bindings loading v0..v15 from `base` with 128-bit pair stride `pstep` (16 for row, 128 for col).
// local
func xaAirRtW1dA2Loads(i any, pstep any, acc any) any {
	if (i == 16) {
		return reverse(acc)
	} else {
		pair := alDiv(i, 2)
		word := alMod(i, 2)
		off := ((pair * pstep) + (word * 8))
		nm := alSym(alCat("v", alStr(i)))
		return xaAirRtW1dA2Loads(
			(i + 1),
			pstep,
			alCons([]any{nm, alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("base"), off}}, acc),
		)
	}
}

// Build stores writing v0..v15 back to `base` with 128-bit pair stride `pstep` (16 for row, 128 for col).
// local
func xaAirRtW1dA2Stores(i any, pstep any, acc any) any {
	if (i == 16) {
		return reverse(acc)
	} else {
		pair := alDiv(i, 2)
		word := alMod(i, 2)
		off := ((pair * pstep) + (word * 8))
		nm := alSym(alCat("v", alStr(i)))
		return xaAirRtW1dA2Stores(
			(i + 1),
			pstep,
			alCons([]any{alSym("store"), alSym("i64"), alSym("base"), off, nm}, acc),
		)
	}
}

// Build one portable 64-bit RFC 9106 Argon2 permutation routine (`rt_w1d_argon2_p_row` or `rt_w1d_argon2_p_col`).
// local
func xaAirRtW1dA2PRoutine(rname any, pstep any) any {
	return []any{
		alSym("routine"),
		rname,
		[]any{[]any{alSym("base"), alSym("ptr")}},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			xaAirRtW1dA2Loads(0, pstep, nil),
			alCons(alSym("progn"), xaAppendFast(xaAirRtW1dA2POps(), xaAirRtW1dA2Stores(0, pstep, nil))),
		},
	}
}

// Portable 64-bit Argon2 block compression driver, SIMD dispatch, and pure/FBIP `i32-vec-argon2-fill-block` entries.
// local
func xaAirRtW1dArgon2Drivers() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_argon2_fill_block_sw",
			[]any{
				[]any{alSym("dstp"), alSym("i64")},
				[]any{alSym("prevp"), alSym("i64")},
				[]any{alSym("refp"), alSym("i64")},
				[]any{alSym("xorp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("scr"), alSym("ptr"), []any{alSym("alloca"), 2048}},
					[]any{alSym("rbuf"), alSym("ptr"), alSym("scr")},
					[]any{alSym("zbuf"), alSym("ptr"), []any{alSym("ptr+"), alSym("scr"), 1024}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 1024},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("w"), alSym("i64"), 0}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("prevp"), 0},
							[]any{
								alSym("set!"),
								alSym("w"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("prevp"), alSym("i")}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("refp"), 0},
							[]any{
								alSym("set!"),
								alSym("w"),
								[]any{
									alSym("xor"),
									alSym("w"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("refp"), alSym("i")}},
										0,
									},
								},
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("rbuf"), alSym("i"), alSym("w")},
						[]any{alSym("store"), alSym("i64"), alSym("zbuf"), alSym("i"), alSym("w")},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("r"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("r"), 8},
						[]any{
							alSym("call-void"),
							"rt_w1d_argon2_p_row",
							[]any{alSym("ptr+"), alSym("zbuf"), []any{alSym("shl"), alSym("r"), 7}},
						},
						[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("c"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("c"), 8},
						[]any{
							alSym("call-void"),
							"rt_w1d_argon2_p_col",
							[]any{alSym("ptr+"), alSym("zbuf"), []any{alSym("shl"), alSym("c"), 4}},
						},
						[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
					},
				},
				[]any{alSym("set!"), alSym("i"), 0},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 1024},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("o"),
								alSym("i64"),
								[]any{
									alSym("xor"),
									[]any{alSym("load"), alSym("i64"), alSym("rbuf"), alSym("i")},
									[]any{alSym("load"), alSym("i64"), alSym("zbuf"), alSym("i")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("xorp"), 0},
							[]any{
								alSym("set!"),
								alSym("o"),
								[]any{
									alSym("xor"),
									alSym("o"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dstp"), alSym("i")}},
										0,
									},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dstp"), alSym("i")}},
							0,
							alSym("o"),
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("scr"), 2048},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_argon2_fill_block_raw",
			[]any{
				[]any{alSym("dstp"), alSym("i64")},
				[]any{alSym("prevp"), alSym("i64")},
				[]any{alSym("refp"), alSym("i64")},
				[]any{alSym("xorp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("and"), []any{alSym("!="), alSym("prevp"), 0}, []any{alSym("!="), alSym("refp"), 0}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 16}, 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("call"),
									"rt_argon2_fill_block_avx512",
									alSym("dstp"),
									alSym("prevp"),
									alSym("refp"),
									alSym("xorp"),
								},
								1,
							},
							[]any{alSym("ret")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("call"),
									"rt_argon2_fill_block_avx2",
									alSym("dstp"),
									alSym("prevp"),
									alSym("refp"),
									alSym("xorp"),
								},
								1,
							},
							[]any{alSym("ret")},
						},
					},
				},
			},
			[]any{
				alSym("call-void"),
				"rt_w1d_argon2_fill_block_sw",
				alSym("dstp"),
				alSym("prevp"),
				alSym("refp"),
				alSym("xorp"),
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_argon2_fill_block",
			[]any{
				[]any{alSym("affine"), alSym("i64")},
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doffv"), alSym("val")},
				[]any{alSym("prev"), alSym("val")},
				[]any{alSym("poffv"), alSym("val")},
				[]any{alSym("ref"), alSym("val")},
				[]any{alSym("roffv"), alSym("val")},
				[]any{alSym("xorpv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("dw"), alSym("i64"), []any{alSym("val->i64"), alSym("dst")}},
					[]any{alSym("pw"), alSym("i64"), []any{alSym("val->i64"), alSym("prev")}},
					[]any{alSym("rw"), alSym("i64"), []any{alSym("val->i64"), alSym("ref")}},
					[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("doffv")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("poffv")}},
					[]any{alSym("wr"), alSym("i64"), []any{alSym("val->i64"), alSym("roffv")}},
					[]any{alSym("wx"), alSym("i64"), []any{alSym("val->i64"), alSym("xorpv")}},
					[]any{alSym("nilw"), alSym("i64"), []any{alSym("val->i64"), []any{nil}}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("dw"), 7}, 5},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("dw")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, -5},
							248,
						},
						184,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("dw")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("or"), alSym("wd"), alSym("wp")},
								[]any{alSym("or"), alSym("wr"), alSym("wx")},
							},
							7,
						},
						0,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("doff"), alSym("i64"), []any{alSym("sar"), alSym("wd"), 3}},
						[]any{alSym("poff"), alSym("i64"), []any{alSym("sar"), alSym("wp"), 3}},
						[]any{alSym("roff"), alSym("i64"), []any{alSym("sar"), alSym("wr"), 3}},
						[]any{alSym("xorp"), alSym("i64"), []any{alSym("sar"), alSym("wx"), 3}},
						[]any{
							alSym("dlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dw")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("xorp"), 0}, []any{alSym(">"), alSym("xorp"), 1}},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_argon2_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("doff"), 0},
							[]any{alSym(">"), alSym("doff"), []any{alSym("-"), alSym("dlen"), 256}},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("pw"), alSym("nilw")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("poff"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_argon2_bad"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("pw"), 7}, 5},
								[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("pw")},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, -5},
										248,
									},
									184,
								},
								[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("pw")},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("plen"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pw")}, 3},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("poff"), 0},
										[]any{alSym(">"), alSym("poff"), []any{alSym("-"), alSym("plen"), 256}},
									},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("rw"), alSym("nilw")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("roff"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_argon2_bad"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("rw"), 7}, 5},
								[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("rw")},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rw")}, -5},
										248,
									},
									184,
								},
								[]any{alSym("tailcall"), "rt_w1d_err_not_i32v_val", alSym("rw")},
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
										[]any{alSym("<"), alSym("roff"), 0},
										[]any{alSym(">"), alSym("roff"), []any{alSym("-"), alSym("rlen"), 256}},
									},
									[]any{alSym("tailcall"), "rt_prim_oob_val"},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("sb"), alSym("i64"), []any{alSym("tc-load"), alSym("sandbox")}},
							[]any{alSym("reuse"), alSym("i64"), 0},
							[]any{alSym("obj"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("affine"), 0},
								[]any{alSym("!="), alSym("sb"), 2},
								[]any{
									alSym("=="),
									[]any{
										alSym("call"),
										"rt_w1d_vec_writable",
										[]any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5},
									},
									1,
								},
							},
							[]any{alSym("set!"), alSym("reuse"), 1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sb"), 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{
									alSym("+"),
									16,
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("reuse"), 0},
										[]any{
											alSym("shr"),
											[]any{alSym("and"), []any{alSym("+"), []any{alSym("shl"), alSym("dlen"), 2}, 23}, -8},
											6,
										},
										0,
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("reuse"), 1},
							[]any{alSym("set!"), alSym("obj"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("total"),
										alSym("i64"),
										[]any{alSym("and"), []any{alSym("+"), []any{alSym("shl"), alSym("dlen"), 2}, 23}, -8},
									},
								},
								[]any{alSym("set!"), alSym("obj"), []any{alSym("call"), "rt_alloc", alSym("total")}},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("dsrc"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("dst")}, 5}}},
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
										[]any{
											alSym("and"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dsrc")}, 0},
											-5,
										},
									},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("res"), alSym("val"), []any{alSym("i64->val"), []any{alSym("or"), alSym("obj"), 5}}},
								[]any{
									alSym("dstp"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), alSym("obj"), 16}, []any{alSym("shl"), alSym("doff"), 2}},
								},
								[]any{
									alSym("prevp"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("val->i64"), alSym("prev")}, alSym("nilw")},
										0,
										[]any{
											alSym("+"),
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("prev")}, 5}, 16},
											[]any{alSym("shl"), alSym("poff"), 2},
										},
									},
								},
								[]any{
									alSym("refp"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("val->i64"), alSym("ref")}, alSym("nilw")},
										0,
										[]any{
											alSym("+"),
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ref")}, 5}, 16},
											[]any{alSym("shl"), alSym("roff"), 2},
										},
									},
								},
							},
							[]any{
								alSym("call-void"),
								"rt_w1d_argon2_fill_block_raw",
								alSym("dstp"),
								alSym("prevp"),
								alSym("refp"),
								alSym("xorp"),
							},
							[]any{alSym("ret"), alSym("res")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i32_vec_argon2_fill_block",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("prev"), alSym("val")},
				[]any{alSym("poff"), alSym("val")},
				[]any{alSym("ref"), alSym("val")},
				[]any{alSym("roff"), alSym("val")},
				[]any{alSym("xorp"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_argon2_fill_block",
				0,
				alSym("dst"),
				alSym("doff"),
				alSym("prev"),
				alSym("poff"),
				alSym("ref"),
				alSym("roff"),
				alSym("xorp"),
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_i32_vec_argon2_fill_block",
			[]any{
				[]any{alSym("dst"), alSym("val")},
				[]any{alSym("doff"), alSym("val")},
				[]any{alSym("prev"), alSym("val")},
				[]any{alSym("poff"), alSym("val")},
				[]any{alSym("ref"), alSym("val")},
				[]any{alSym("roff"), alSym("val")},
				[]any{alSym("xorp"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_argon2_fill_block",
				1,
				alSym("dst"),
				alSym("doff"),
				alSym("prev"),
				alSym("poff"),
				alSym("ref"),
				alSym("roff"),
				alSym("xorp"),
			},
		},
	}
}

// Complete BLAKE2b and Argon2 routine list merged into `xa-air-rt-w1d-routines`.
func xaAirRtW1dBlake2bRoutines() any {
	return alCons(xaAirRtW1dBlake2bCompressRoutine(), xaAppendFast(
		xaAirRtW1dBlake2bDrivers(),
		alCons(xaAirRtW1dA2PRoutine("rt_w1d_argon2_p_row", 16), alCons(xaAirRtW1dA2PRoutine("rt_w1d_argon2_p_col", 128), xaAirRtW1dArgon2Drivers())),
	))
}

