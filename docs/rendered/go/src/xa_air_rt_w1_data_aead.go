// [Alien pure view (go) | 68 fns, 0 structs | 0 effectful]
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
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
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

// Data definitions for AEAD, Keccak and SHA-512: lazy CPUID flag words, public AES Rcon, Keccak iota constants,
// SHA-512 round constants and initial values, and error strings.
func xaAirRtW1dAeadData() any {
	return xaAppendFast(
		[]any{
			[]any{alSym("data"), "rt_d_aead_hw_flags", "raw", []any{0, 0, 0, 0, 0, 0, 0, 0}},
			[]any{alSym("data"), "rt_d_aead_bad_key", "string", "AEAD: invalid key length\n"},
			[]any{alSym("data"), "rt_d_aead_bad_nonce", "string", "AEAD: invalid nonce length\n"},
			[]any{alSym("data"), "rt_d_aead_bad_blk", "string", "AES-128-ECB: block must be 16 bytes\n"},
			[]any{
				alSym("data"),
				"rt_d_aead_too_long",
				"string",
				"AEAD: plaintext exceeds the per-nonce length limit\n",
			},
			[]any{
				alSym("data"),
				"rt_d_aes_rcon",
				"raw",
				[]any{1, 2, 4, 8, 16, 32, 64, 128, 27, 54, 0, 0, 0, 0, 0, 0},
			},
		},
		xaAppendFast(
			xaAirRtW1dKeccakData(),
			xaAppendFast(xaAirRtW1dPqData(), xaAppendFast(xaAirRtW1dSha512Data(), xaAirRtW1dEccData())),
		),
	)
}

// Keccak data: the 24 FIPS 202 iota round constants as little-endian 64-bit slots and the parameter error string.
func xaAirRtW1dKeccakData() any {
	return []any{
		[]any{alSym("data"), "rt_d_keccak_rc", "raw", xaAirRtW1dKkRcBytes(xaAirRtW1dKkRcHalves(), nil)},
		[]any{
			alSym("data"),
			"rt_d_keccak_bad",
			"string",
			"Keccak: invalid sponge rate, domain byte, output length or state\n",
		},
		[]any{alSym("data"), "rt_d_pqc_hw_flags", "raw", []any{0, 0, 0, 0, 0, 0, 0, 0}},
	}
}

// Portable AES-128/256 key expansion (16 B -> 176 B, 32 B -> 240 B) and single-block encryption with `nr` rounds.
// local
func xaAirRtW1dAeadAesSw() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_aes_gf8_mul",
			[]any{[]any{alSym("x"), alSym("i64")}, []any{alSym("y"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("a"), alSym("i64"), alSym("x")},
					[]any{alSym("b"), alSym("i64"), alSym("y")},
					[]any{alSym("p"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 8},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("lo"), alSym("i64"), []any{alSym("and"), alSym("b"), 72340172838076673}},
							[]any{
								alSym("hi"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("shr"), alSym("a"), 7}, 72340172838076673},
							},
						},
						[]any{
							alSym("set!"),
							alSym("p"),
							[]any{
								alSym("xor"),
								alSym("p"),
								[]any{alSym("and"), alSym("a"), []any{alSym("*"), alSym("lo"), 255}},
							},
						},
						[]any{
							alSym("set!"),
							alSym("a"),
							[]any{
								alSym("xor"),
								[]any{alSym("and"), []any{alSym("shl"), alSym("a"), 1}, -72340172838076674},
								[]any{alSym("*"), alSym("hi"), 27},
							},
						},
						[]any{alSym("set!"), alSym("b"), []any{alSym("shr"), alSym("b"), 1}},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), alSym("p")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_aes_byte_rot",
			[]any{
				[]any{alSym("x"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("mask"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("or"),
					[]any{alSym("and"), []any{alSym("shl"), alSym("x"), alSym("n")}, alSym("mask")},
					[]any{
						alSym("and"),
						[]any{alSym("shr"), alSym("x"), []any{alSym("-"), 8, alSym("n")}},
						[]any{alSym("xor"), alSym("mask"), -1},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_aes_sub_bytes",
			[]any{[]any{alSym("x"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("a2"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_gf8_mul", alSym("x"), alSym("x")},
					},
					[]any{
						alSym("a3"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_gf8_mul", alSym("a2"), alSym("x")},
					},
					[]any{
						alSym("a6"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_gf8_mul", alSym("a3"), alSym("a3")},
					},
					[]any{
						alSym("a12"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_gf8_mul", alSym("a6"), alSym("a6")},
					},
					[]any{
						alSym("a15"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_gf8_mul", alSym("a12"), alSym("a3")},
					},
					[]any{
						alSym("a30"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_gf8_mul", alSym("a15"), alSym("a15")},
					},
					[]any{
						alSym("a60"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_gf8_mul", alSym("a30"), alSym("a30")},
					},
					[]any{
						alSym("a120"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_gf8_mul", alSym("a60"), alSym("a60")},
					},
					[]any{
						alSym("a240"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_gf8_mul", alSym("a120"), alSym("a120")},
					},
					[]any{
						alSym("a252"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_gf8_mul", alSym("a240"), alSym("a12")},
					},
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_gf8_mul", alSym("a252"), alSym("a2")},
					},
					[]any{
						alSym("r1"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_byte_rot", alSym("a"), 1, -72340172838076674},
					},
					[]any{
						alSym("r2"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_byte_rot", alSym("a"), 2, -217020518514230020},
					},
					[]any{
						alSym("r3"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_byte_rot", alSym("a"), 3, -506381209866536712},
					},
					[]any{
						alSym("r4"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w1d_aes_byte_rot", alSym("a"), 4, -1085102592571150096},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("xor"),
						[]any{
							alSym("xor"),
							[]any{alSym("xor"), alSym("a"), alSym("r1")},
							[]any{alSym("xor"), alSym("r2"), alSym("r3")},
						},
						[]any{alSym("xor"), alSym("r4"), 7161677110969590627},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_aes128_expand_sw",
			[]any{[]any{alSym("kp"), alSym("i64")}, []any{alSym("rk"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("rc"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_aes_rcon"}}},
					},
				},
				[]any{alSym("memcpy"), alSym("rk"), []any{alSym("i64->ptr"), alSym("kp")}, 16},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("r"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("r"), 10},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("po"), alSym("i64"), []any{alSym("*"), alSym("r"), 16}},
								[]any{alSym("no"), alSym("i64"), []any{alSym("+"), alSym("po"), 16}},
								[]any{
									alSym("word"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), alSym("rk"), []any{alSym("+"), alSym("po"), 12}},
									},
								},
								[]any{
									alSym("rot"),
									alSym("i64"),
									[]any{
										alSym("or"),
										[]any{alSym("shr"), alSym("word"), 8},
										[]any{alSym("shl"), alSym("word"), 24},
									},
								},
								[]any{alSym("sb"), alSym("i64"), []any{alSym("call"), "rt_w1d_aes_sub_bytes", alSym("rot")}},
								[]any{
									alSym("first"),
									alSym("i32"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{
											alSym("xor"),
											alSym("sb"),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("rc"), alSym("r")}},
										},
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("rk"),
								alSym("no"),
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("xor"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("rk"), alSym("po")}},
										[]any{alSym("zext"), alSym("i64"), alSym("first")},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("j"), alSym("i64"), 4}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), 16},
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("rk"),
										[]any{alSym("+"), alSym("no"), alSym("j")},
										[]any{
											alSym("trunc"),
											alSym("i8"),
											[]any{
												alSym("xor"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), alSym("rk"), []any{alSym("+"), alSym("po"), alSym("j")}},
												},
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i8"),
														alSym("rk"),
														[]any{alSym("+"), alSym("no"), []any{alSym("-"), alSym("j"), 4}},
													},
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
								},
							},
						},
						[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_aes256_expand_sw",
			[]any{[]any{alSym("kp"), alSym("i64")}, []any{alSym("rk"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("rc"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_aes_rcon"}}},
					},
				},
				[]any{alSym("memcpy"), alSym("rk"), []any{alSym("i64->ptr"), alSym("kp")}, 32},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), 8}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), 60},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("prev"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i32"),
											alSym("rk"),
											[]any{alSym("*"), []any{alSym("-"), alSym("i"), 1}, 4},
										},
									},
								},
								[]any{alSym("m"), alSym("i64"), []any{alSym("and"), alSym("i"), 7}},
								[]any{
									alSym("rot"),
									alSym("i64"),
									[]any{
										alSym("or"),
										[]any{alSym("shr"), alSym("prev"), 8},
										[]any{alSym("shl"), alSym("prev"), 24},
									},
								},
								[]any{
									alSym("tw"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("m"), 0},
										[]any{
											alSym("xor"),
											[]any{alSym("call"), "rt_w1d_aes_sub_bytes", alSym("rot")},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													alSym("rc"),
													[]any{alSym("-"), []any{alSym("shr"), alSym("i"), 3}, 1},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("m"), 4},
											[]any{alSym("call"), "rt_w1d_aes_sub_bytes", alSym("prev")},
											alSym("prev"),
										},
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("rk"),
								[]any{alSym("*"), alSym("i"), 4},
								[]any{
									alSym("trunc"),
									alSym("i32"),
									[]any{
										alSym("xor"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i32"),
												alSym("rk"),
												[]any{alSym("*"), []any{alSym("-"), alSym("i"), 8}, 4},
											},
										},
										alSym("tw"),
									},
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
			"rt_w1d_aes_xtime",
			[]any{[]any{alSym("x"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("hi"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("x"), 7}, 1}},
					[]any{alSym("m"), alSym("i64"), []any{alSym("-"), 0, alSym("hi")}},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("and"),
						[]any{alSym("xor"), []any{alSym("shl"), alSym("x"), 1}, []any{alSym("and"), alSym("m"), 27}},
						255,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_aes_enc_sw",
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
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 16},
					[]any{
						alSym("store"),
						alSym("i8"),
						alSym("st"),
						alSym("i"),
						[]any{
							alSym("trunc"),
							alSym("i8"),
							[]any{
								alSym("xor"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ip"), alSym("i")}},
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("rk"), alSym("i")}},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("r"), alSym("i64"), 1}},
					[]any{
						alSym("while"),
						[]any{alSym("<="), alSym("r"), alSym("nr")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("ro"), alSym("i64"), []any{alSym("*"), alSym("r"), 16}}},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("st"),
								0,
								[]any{alSym("call"), "rt_w1d_aes_sub_bytes", []any{alSym("load"), alSym("i64"), alSym("st"), 0}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("st"),
								8,
								[]any{alSym("call"), "rt_w1d_aes_sub_bytes", []any{alSym("load"), alSym("i64"), alSym("st"), 8}},
							},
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
								[]any{alSym("load"), alSym("i8"), alSym("st"), 5},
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
								[]any{alSym("load"), alSym("i8"), alSym("st"), 15},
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
								[]any{alSym("load"), alSym("i8"), alSym("st"), 9},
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
								[]any{alSym("load"), alSym("i8"), alSym("st"), 3},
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
								[]any{alSym("load"), alSym("i8"), alSym("st"), 13},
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
								[]any{alSym("load"), alSym("i8"), alSym("st"), 7},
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
								[]any{alSym("load"), alSym("i8"), alSym("st"), 1},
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
								[]any{alSym("load"), alSym("i8"), alSym("st"), 11},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("r"), alSym("nr")},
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
													alSym("t0"),
													alSym("i64"),
													[]any{
														alSym("xor"),
														[]any{alSym("xor"), alSym("a0"), alSym("a1")},
														[]any{alSym("xor"), alSym("a2"), alSym("a3")},
													},
												},
												[]any{
													alSym("x0"),
													alSym("i64"),
													[]any{alSym("call"), "rt_w1d_aes_xtime", []any{alSym("xor"), alSym("a0"), alSym("a1")}},
												},
												[]any{
													alSym("x1"),
													alSym("i64"),
													[]any{alSym("call"), "rt_w1d_aes_xtime", []any{alSym("xor"), alSym("a1"), alSym("a2")}},
												},
												[]any{
													alSym("x2"),
													alSym("i64"),
													[]any{alSym("call"), "rt_w1d_aes_xtime", []any{alSym("xor"), alSym("a2"), alSym("a3")}},
												},
												[]any{
													alSym("x3"),
													alSym("i64"),
													[]any{alSym("call"), "rt_w1d_aes_xtime", []any{alSym("xor"), alSym("a3"), alSym("a0")}},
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
													[]any{
														alSym("xor"),
														[]any{alSym("xor"), alSym("a0"), []any{alSym("xor"), alSym("t0"), alSym("x0")}},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i8"), alSym("rk"), []any{alSym("+"), alSym("ro"), alSym("c")}},
														},
													},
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
													[]any{
														alSym("xor"),
														[]any{alSym("xor"), alSym("a1"), []any{alSym("xor"), alSym("t0"), alSym("x1")}},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i8"),
																alSym("rk"),
																[]any{alSym("+"), alSym("ro"), []any{alSym("+"), alSym("c"), 1}},
															},
														},
													},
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
													[]any{
														alSym("xor"),
														[]any{alSym("xor"), alSym("a2"), []any{alSym("xor"), alSym("t0"), alSym("x2")}},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i8"),
																alSym("rk"),
																[]any{alSym("+"), alSym("ro"), []any{alSym("+"), alSym("c"), 2}},
															},
														},
													},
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
													[]any{
														alSym("xor"),
														[]any{alSym("xor"), alSym("a3"), []any{alSym("xor"), alSym("t0"), alSym("x3")}},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{
																alSym("load"),
																alSym("i8"),
																alSym("rk"),
																[]any{alSym("+"), alSym("ro"), []any{alSym("+"), alSym("c"), 3}},
															},
														},
													},
												},
											},
										},
										[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 4}},
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("k"), alSym("i64"), 0}},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("k"), 16},
										[]any{
											alSym("store"),
											alSym("i8"),
											alSym("op"),
											alSym("k"),
											[]any{
												alSym("trunc"),
												alSym("i8"),
												[]any{
													alSym("xor"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), alSym("st"), []any{alSym("+"), 16, alSym("k")}},
													},
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), alSym("rk"), []any{alSym("+"), alSym("ro"), alSym("k")}},
													},
												},
											},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("st"), 32},
			},
		},
	}
}

// Portable GHASH helpers and buffer wipe (`rt_w1d_ghash_mul_sw`, `rt_w1d_ghash_update_sw`, `rt_w1d_gcm_tag_sw`, `rt_w1d_aead_zero_buf`).
// local
func xaAirRtW1dAeadGhashSw() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ghash_mul_sw",
			[]any{[]any{alSym("x"), alSym("ptr")}, []any{alSym("h"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("xh"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("x"), 0}},
					[]any{alSym("xl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("x"), 8}},
					[]any{alSym("vh"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("h"), 0}},
					[]any{alSym("vl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("h"), 8}},
					[]any{alSym("zh"), alSym("i64"), 0},
					[]any{alSym("zl"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 128},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("bit"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("i"), 64},
									[]any{alSym("and"), []any{alSym("shr"), alSym("xh"), []any{alSym("-"), 63, alSym("i")}}, 1},
									[]any{alSym("and"), []any{alSym("shr"), alSym("xl"), []any{alSym("-"), 127, alSym("i")}}, 1},
								},
							},
							[]any{alSym("mask"), alSym("i64"), []any{alSym("-"), 0, alSym("bit")}},
						},
						[]any{
							alSym("set!"),
							alSym("zh"),
							[]any{alSym("xor"), alSym("zh"), []any{alSym("and"), alSym("vh"), alSym("mask")}},
						},
						[]any{
							alSym("set!"),
							alSym("zl"),
							[]any{alSym("xor"), alSym("zl"), []any{alSym("and"), alSym("vl"), alSym("mask")}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("lsb"), alSym("i64"), []any{alSym("and"), alSym("vl"), 1}},
								[]any{alSym("rm"), alSym("i64"), []any{alSym("-"), 0, alSym("lsb")}},
							},
							[]any{
								alSym("set!"),
								alSym("vl"),
								[]any{alSym("or"), []any{alSym("shr"), alSym("vl"), 1}, []any{alSym("shl"), alSym("vh"), 63}},
							},
							[]any{
								alSym("set!"),
								alSym("vh"),
								[]any{
									alSym("xor"),
									[]any{alSym("shr"), alSym("vh"), 1},
									[]any{alSym("and"), alSym("rm"), -2233785415175766016},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("x"), 0, alSym("zh")},
				[]any{alSym("store"), alSym("i64"), alSym("x"), 8, alSym("zl")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ghash_update_sw",
			[]any{
				[]any{alSym("x"), alSym("ptr")},
				[]any{alSym("h"), alSym("ptr")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("blen"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("pos"), alSym("i64"), 0},
					[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 16}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("blen")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("p"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp"), alSym("pos")}},
							},
							[]any{
								alSym("bh"),
								alSym("i64"),
								[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("p"), 0}},
							},
							[]any{
								alSym("bl"),
								alSym("i64"),
								[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("p"), 8}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("x"),
							0,
							[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("x"), 0}, alSym("bh")},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("x"),
							8,
							[]any{alSym("xor"), []any{alSym("load"), alSym("i64"), alSym("x"), 8}, alSym("bl")},
						},
						[]any{alSym("call-void"), "rt_w1d_ghash_mul_sw", alSym("x"), alSym("h")},
					},
					[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 16}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("pos"), alSym("blen")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("blen"), alSym("pos")}}},
						[]any{alSym("store"), alSym("i64"), alSym("tmp"), 0, 0},
						[]any{alSym("store"), alSym("i64"), alSym("tmp"), 8, 0},
						[]any{
							alSym("memcpy"),
							alSym("tmp"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp"), alSym("pos")}},
							alSym("rem"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("x"),
							0,
							[]any{
								alSym("xor"),
								[]any{alSym("load"), alSym("i64"), alSym("x"), 0},
								[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("tmp"), 0}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("x"),
							8,
							[]any{
								alSym("xor"),
								[]any{alSym("load"), alSym("i64"), alSym("x"), 8},
								[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("tmp"), 8}},
							},
						},
						[]any{alSym("call-void"), "rt_w1d_ghash_mul_sw", alSym("x"), alSym("h")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_gcm_tag_sw",
			[]any{
				[]any{alSym("x"), alSym("ptr")},
				[]any{alSym("h"), alSym("ptr")},
				[]any{alSym("ej0"), alSym("ptr")},
				[]any{alSym("alen"), alSym("i64")},
				[]any{alSym("ilen"), alSym("i64")},
				[]any{alSym("tp"), alSym("ptr")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("x"),
				0,
				[]any{
					alSym("xor"),
					[]any{alSym("load"), alSym("i64"), alSym("x"), 0},
					[]any{alSym("shl"), alSym("alen"), 3},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("x"),
				8,
				[]any{
					alSym("xor"),
					[]any{alSym("load"), alSym("i64"), alSym("x"), 8},
					[]any{alSym("shl"), alSym("ilen"), 3},
				},
			},
			[]any{alSym("call-void"), "rt_w1d_ghash_mul_sw", alSym("x"), alSym("h")},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("tp"),
				0,
				[]any{
					alSym("xor"),
					[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("x"), 0}},
					[]any{alSym("load"), alSym("i64"), alSym("ej0"), 0},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("tp"),
				8,
				[]any{
					alSym("xor"),
					[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("x"), 8}},
					[]any{alSym("load"), alSym("i64"), alSym("ej0"), 8},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_aead_zero_buf",
			[]any{[]any{alSym("p"), alSym("ptr")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("base"), alSym("i64"), []any{alSym("ptr->i64"), alSym("p")}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), alSym("i")}},
						0,
						0,
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
				},
			},
			[]any{alSym("fence")},
		},
	}
}

// Portable AES-128/256-GCM fallback (`rt_w1d_aes_gcm_sw`), supporting 12-byte and SP 800-38D §7.1 arbitrary-length IVs.
// local
func xaAirRtW1dAeadGcmSw() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_aes_gcm_sw",
			[]any{[]any{alSym("ctx"), alSym("ptr")}, []any{alSym("nr"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("kp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 0}},
					[]any{alSym("np"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 8}},
					[]any{alSym("ap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 16}},
					[]any{alSym("alen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 24}},
					[]any{alSym("inp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 32}},
					[]any{alSym("ilen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 40}},
					[]any{alSym("outp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 48}},
					[]any{alSym("tagp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 56}},
					[]any{alSym("isdec"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 64}},
					[]any{alSym("nlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 80}},
					[]any{alSym("rk"), alSym("ptr"), []any{alSym("alloca"), 240}},
					[]any{alSym("hraw"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("h"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("x"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("j0"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("ej0"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{alSym("ks"), alSym("ptr"), []any{alSym("alloca"), 16}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("nr"), 14},
					[]any{alSym("call-void"), "rt_w1d_aes256_expand_sw", alSym("kp"), alSym("rk")},
					[]any{alSym("call-void"), "rt_w1d_aes128_expand_sw", alSym("kp"), alSym("rk")},
				},
				[]any{alSym("store"), alSym("i64"), alSym("hraw"), 0, 0},
				[]any{alSym("store"), alSym("i64"), alSym("hraw"), 8, 0},
				[]any{
					alSym("call-void"),
					"rt_w1d_aes_enc_sw",
					alSym("rk"),
					alSym("nr"),
					[]any{alSym("ptr->i64"), alSym("hraw")},
					[]any{alSym("ptr->i64"), alSym("hraw")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("h"),
					0,
					[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("hraw"), 0}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("h"),
					8,
					[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("hraw"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("nlen"), 12},
					[]any{
						alSym("progn"),
						[]any{alSym("memcpy"), alSym("j0"), []any{alSym("i64->ptr"), alSym("np")}, 12},
						[]any{
							alSym("store"),
							alSym("i32"),
							alSym("j0"),
							12,
							[]any{alSym("bswap32"), []any{alSym("trunc"), alSym("i32"), 1}},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), alSym("x"), 0, 0},
						[]any{alSym("store"), alSym("i64"), alSym("x"), 8, 0},
						[]any{
							alSym("call-void"),
							"rt_w1d_ghash_update_sw",
							alSym("x"),
							alSym("h"),
							alSym("np"),
							alSym("nlen"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("x"),
							8,
							[]any{
								alSym("xor"),
								[]any{alSym("load"), alSym("i64"), alSym("x"), 8},
								[]any{alSym("shl"), alSym("nlen"), 3},
							},
						},
						[]any{alSym("call-void"), "rt_w1d_ghash_mul_sw", alSym("x"), alSym("h")},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("j0"),
							0,
							[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("x"), 0}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("j0"),
							8,
							[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("x"), 8}},
						},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_aes_enc_sw",
					alSym("rk"),
					alSym("nr"),
					[]any{alSym("ptr->i64"), alSym("j0")},
					[]any{alSym("ptr->i64"), alSym("ej0")},
				},
				[]any{alSym("store"), alSym("i64"), alSym("x"), 0, 0},
				[]any{alSym("store"), alSym("i64"), alSym("x"), 8, 0},
				[]any{
					alSym("call-void"),
					"rt_w1d_ghash_update_sw",
					alSym("x"),
					alSym("h"),
					alSym("ap"),
					alSym("alen"),
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ok"), alSym("i64"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("isdec"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("tag"), alSym("ptr"), []any{alSym("alloca"), 16}}},
							[]any{
								alSym("call-void"),
								"rt_w1d_ghash_update_sw",
								alSym("x"),
								alSym("h"),
								alSym("inp"),
								alSym("ilen"),
							},
							[]any{
								alSym("call-void"),
								"rt_w1d_gcm_tag_sw",
								alSym("x"),
								alSym("h"),
								alSym("ej0"),
								alSym("alen"),
								alSym("ilen"),
								alSym("tag"),
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w1d_aead_tag_eq",
										[]any{alSym("ptr->i64"), alSym("tag")},
										alSym("tagp"),
									},
									1,
								},
								[]any{alSym("set!"), alSym("ok"), 0},
							},
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("tag"), 16},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ok"), 1},
						[]any{
							alSym("progn"),
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("ctr"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{
												alSym("+"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("bswap32"), []any{alSym("load"), alSym("i32"), alSym("j0"), 12}},
												},
												1,
											},
											4294967295,
										},
									},
									[]any{alSym("pos"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("pos"), alSym("ilen")},
									[]any{
										alSym("store"),
										alSym("i32"),
										alSym("j0"),
										12,
										[]any{alSym("bswap32"), []any{alSym("trunc"), alSym("i32"), alSym("ctr")}},
									},
									[]any{
										alSym("set!"),
										alSym("ctr"),
										[]any{alSym("and"), []any{alSym("+"), alSym("ctr"), 1}, 4294967295},
									},
									[]any{
										alSym("call-void"),
										"rt_w1d_aes_enc_sw",
										alSym("rk"),
										alSym("nr"),
										[]any{alSym("ptr->i64"), alSym("j0")},
										[]any{alSym("ptr->i64"), alSym("ks")},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("ilen"), alSym("pos")}}},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("rem"), 16},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("ip"),
														alSym("ptr"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("inp"), alSym("pos")}},
													},
													[]any{
														alSym("op"),
														alSym("ptr"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("outp"), alSym("pos")}},
													},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("op"),
													0,
													[]any{
														alSym("xor"),
														[]any{alSym("load"), alSym("i64"), alSym("ip"), 0},
														[]any{alSym("load"), alSym("i64"), alSym("ks"), 0},
													},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("op"),
													8,
													[]any{
														alSym("xor"),
														[]any{alSym("load"), alSym("i64"), alSym("ip"), 8},
														[]any{alSym("load"), alSym("i64"), alSym("ks"), 8},
													},
												},
												[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 16}},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("k"), alSym("i64"), 0}},
												[]any{
													alSym("while"),
													[]any{alSym("<"), alSym("k"), alSym("rem")},
													[]any{
														alSym("store"),
														alSym("i8"),
														[]any{
															alSym("i64->ptr"),
															[]any{alSym("+"), alSym("outp"), []any{alSym("+"), alSym("pos"), alSym("k")}},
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
																			[]any{alSym("+"), alSym("inp"), []any{alSym("+"), alSym("pos"), alSym("k")}},
																		},
																		0,
																	},
																},
																[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("ks"), alSym("k")}},
															},
														},
													},
													[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
												},
												[]any{alSym("set!"), alSym("pos"), alSym("ilen")},
											},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("isdec"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("call-void"),
										"rt_w1d_ghash_update_sw",
										alSym("x"),
										alSym("h"),
										alSym("outp"),
										alSym("ilen"),
									},
									[]any{
										alSym("call-void"),
										"rt_w1d_gcm_tag_sw",
										alSym("x"),
										alSym("h"),
										alSym("ej0"),
										alSym("alen"),
										alSym("ilen"),
										[]any{alSym("i64->ptr"), alSym("tagp")},
									},
								},
							},
						},
					},
					[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("rk"), 240},
					[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("hraw"), 16},
					[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("h"), 16},
					[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("j0"), 16},
					[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("ej0"), 16},
					[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("ks"), 16},
					[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("x"), 16},
					[]any{alSym("ret"), alSym("ok")},
				},
			},
		},
	}
}

// Portable RFC 8439 ChaCha20 1-block and XOR stream routines (`rt_w1d_chacha20_block_sw`, `rt_w1d_chacha20_xor_sw`).
// local
func xaAirRtW1dAeadChachaSw() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_chacha20_block_sw",
			[]any{
				[]any{alSym("kp"), alSym("i64")},
				[]any{alSym("np"), alSym("i64")},
				[]any{alSym("ctr"), alSym("i64")},
				[]any{alSym("out64"), alSym("ptr")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("k"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("kp")}},
					[]any{alSym("n"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("np")}},
					[]any{alSym("s0"), alSym("i64"), 1634760805},
					[]any{alSym("s1"), alSym("i64"), 857760878},
					[]any{alSym("s2"), alSym("i64"), 2036477234},
					[]any{alSym("s3"), alSym("i64"), 1797285236},
					[]any{
						alSym("s4"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("k"), 0}},
					},
					[]any{
						alSym("s5"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("k"), 4}},
					},
					[]any{
						alSym("s6"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("k"), 8}},
					},
					[]any{
						alSym("s7"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("k"), 12}},
					},
					[]any{
						alSym("s8"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("k"), 16}},
					},
					[]any{
						alSym("s9"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("k"), 20}},
					},
					[]any{
						alSym("s10"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("k"), 24}},
					},
					[]any{
						alSym("s11"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("k"), 28}},
					},
					[]any{alSym("s12"), alSym("i64"), alSym("ctr")},
					[]any{
						alSym("s13"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("n"), 0}},
					},
					[]any{
						alSym("s14"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("n"), 4}},
					},
					[]any{
						alSym("s15"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("n"), 8}},
					},
					[]any{alSym("x0"), alSym("i64"), alSym("s0")},
					[]any{alSym("x1"), alSym("i64"), alSym("s1")},
					[]any{alSym("x2"), alSym("i64"), alSym("s2")},
					[]any{alSym("x3"), alSym("i64"), alSym("s3")},
					[]any{alSym("x4"), alSym("i64"), alSym("s4")},
					[]any{alSym("x5"), alSym("i64"), alSym("s5")},
					[]any{alSym("x6"), alSym("i64"), alSym("s6")},
					[]any{alSym("x7"), alSym("i64"), alSym("s7")},
					[]any{alSym("x8"), alSym("i64"), alSym("s8")},
					[]any{alSym("x9"), alSym("i64"), alSym("s9")},
					[]any{alSym("x10"), alSym("i64"), alSym("s10")},
					[]any{alSym("x11"), alSym("i64"), alSym("s11")},
					[]any{alSym("x12"), alSym("i64"), alSym("s12")},
					[]any{alSym("x13"), alSym("i64"), alSym("s13")},
					[]any{alSym("x14"), alSym("i64"), alSym("s14")},
					[]any{alSym("x15"), alSym("i64"), alSym("s15")},
					[]any{alSym("r"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("r"), 10},
					[]any{alSym("set!"), alSym("x0"), []any{alSym("+"), alSym("x0"), alSym("x4")}},
					[]any{
						alSym("set!"),
						alSym("x12"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x12"), alSym("x0")}, 16},
					},
					[]any{alSym("set!"), alSym("x8"), []any{alSym("+"), alSym("x8"), alSym("x12")}},
					[]any{
						alSym("set!"),
						alSym("x4"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x4"), alSym("x8")}, 20},
					},
					[]any{alSym("set!"), alSym("x0"), []any{alSym("+"), alSym("x0"), alSym("x4")}},
					[]any{
						alSym("set!"),
						alSym("x12"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x12"), alSym("x0")}, 24},
					},
					[]any{alSym("set!"), alSym("x8"), []any{alSym("+"), alSym("x8"), alSym("x12")}},
					[]any{
						alSym("set!"),
						alSym("x4"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x4"), alSym("x8")}, 25},
					},
					[]any{alSym("set!"), alSym("x1"), []any{alSym("+"), alSym("x1"), alSym("x5")}},
					[]any{
						alSym("set!"),
						alSym("x13"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x13"), alSym("x1")}, 16},
					},
					[]any{alSym("set!"), alSym("x9"), []any{alSym("+"), alSym("x9"), alSym("x13")}},
					[]any{
						alSym("set!"),
						alSym("x5"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x5"), alSym("x9")}, 20},
					},
					[]any{alSym("set!"), alSym("x1"), []any{alSym("+"), alSym("x1"), alSym("x5")}},
					[]any{
						alSym("set!"),
						alSym("x13"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x13"), alSym("x1")}, 24},
					},
					[]any{alSym("set!"), alSym("x9"), []any{alSym("+"), alSym("x9"), alSym("x13")}},
					[]any{
						alSym("set!"),
						alSym("x5"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x5"), alSym("x9")}, 25},
					},
					[]any{alSym("set!"), alSym("x2"), []any{alSym("+"), alSym("x2"), alSym("x6")}},
					[]any{
						alSym("set!"),
						alSym("x14"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x14"), alSym("x2")}, 16},
					},
					[]any{alSym("set!"), alSym("x10"), []any{alSym("+"), alSym("x10"), alSym("x14")}},
					[]any{
						alSym("set!"),
						alSym("x6"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x6"), alSym("x10")}, 20},
					},
					[]any{alSym("set!"), alSym("x2"), []any{alSym("+"), alSym("x2"), alSym("x6")}},
					[]any{
						alSym("set!"),
						alSym("x14"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x14"), alSym("x2")}, 24},
					},
					[]any{alSym("set!"), alSym("x10"), []any{alSym("+"), alSym("x10"), alSym("x14")}},
					[]any{
						alSym("set!"),
						alSym("x6"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x6"), alSym("x10")}, 25},
					},
					[]any{alSym("set!"), alSym("x3"), []any{alSym("+"), alSym("x3"), alSym("x7")}},
					[]any{
						alSym("set!"),
						alSym("x15"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x15"), alSym("x3")}, 16},
					},
					[]any{alSym("set!"), alSym("x11"), []any{alSym("+"), alSym("x11"), alSym("x15")}},
					[]any{
						alSym("set!"),
						alSym("x7"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x7"), alSym("x11")}, 20},
					},
					[]any{alSym("set!"), alSym("x3"), []any{alSym("+"), alSym("x3"), alSym("x7")}},
					[]any{
						alSym("set!"),
						alSym("x15"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x15"), alSym("x3")}, 24},
					},
					[]any{alSym("set!"), alSym("x11"), []any{alSym("+"), alSym("x11"), alSym("x15")}},
					[]any{
						alSym("set!"),
						alSym("x7"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x7"), alSym("x11")}, 25},
					},
					[]any{alSym("set!"), alSym("x0"), []any{alSym("+"), alSym("x0"), alSym("x5")}},
					[]any{
						alSym("set!"),
						alSym("x15"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x15"), alSym("x0")}, 16},
					},
					[]any{alSym("set!"), alSym("x10"), []any{alSym("+"), alSym("x10"), alSym("x15")}},
					[]any{
						alSym("set!"),
						alSym("x5"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x5"), alSym("x10")}, 20},
					},
					[]any{alSym("set!"), alSym("x0"), []any{alSym("+"), alSym("x0"), alSym("x5")}},
					[]any{
						alSym("set!"),
						alSym("x15"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x15"), alSym("x0")}, 24},
					},
					[]any{alSym("set!"), alSym("x10"), []any{alSym("+"), alSym("x10"), alSym("x15")}},
					[]any{
						alSym("set!"),
						alSym("x5"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x5"), alSym("x10")}, 25},
					},
					[]any{alSym("set!"), alSym("x1"), []any{alSym("+"), alSym("x1"), alSym("x6")}},
					[]any{
						alSym("set!"),
						alSym("x12"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x12"), alSym("x1")}, 16},
					},
					[]any{alSym("set!"), alSym("x11"), []any{alSym("+"), alSym("x11"), alSym("x12")}},
					[]any{
						alSym("set!"),
						alSym("x6"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x6"), alSym("x11")}, 20},
					},
					[]any{alSym("set!"), alSym("x1"), []any{alSym("+"), alSym("x1"), alSym("x6")}},
					[]any{
						alSym("set!"),
						alSym("x12"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x12"), alSym("x1")}, 24},
					},
					[]any{alSym("set!"), alSym("x11"), []any{alSym("+"), alSym("x11"), alSym("x12")}},
					[]any{
						alSym("set!"),
						alSym("x6"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x6"), alSym("x11")}, 25},
					},
					[]any{alSym("set!"), alSym("x2"), []any{alSym("+"), alSym("x2"), alSym("x7")}},
					[]any{
						alSym("set!"),
						alSym("x13"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x13"), alSym("x2")}, 16},
					},
					[]any{alSym("set!"), alSym("x8"), []any{alSym("+"), alSym("x8"), alSym("x13")}},
					[]any{
						alSym("set!"),
						alSym("x7"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x7"), alSym("x8")}, 20},
					},
					[]any{alSym("set!"), alSym("x2"), []any{alSym("+"), alSym("x2"), alSym("x7")}},
					[]any{
						alSym("set!"),
						alSym("x13"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x13"), alSym("x2")}, 24},
					},
					[]any{alSym("set!"), alSym("x8"), []any{alSym("+"), alSym("x8"), alSym("x13")}},
					[]any{
						alSym("set!"),
						alSym("x7"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x7"), alSym("x8")}, 25},
					},
					[]any{alSym("set!"), alSym("x3"), []any{alSym("+"), alSym("x3"), alSym("x4")}},
					[]any{
						alSym("set!"),
						alSym("x14"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x14"), alSym("x3")}, 16},
					},
					[]any{alSym("set!"), alSym("x9"), []any{alSym("+"), alSym("x9"), alSym("x14")}},
					[]any{
						alSym("set!"),
						alSym("x4"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x4"), alSym("x9")}, 20},
					},
					[]any{alSym("set!"), alSym("x3"), []any{alSym("+"), alSym("x3"), alSym("x4")}},
					[]any{
						alSym("set!"),
						alSym("x14"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x14"), alSym("x3")}, 24},
					},
					[]any{alSym("set!"), alSym("x9"), []any{alSym("+"), alSym("x9"), alSym("x14")}},
					[]any{
						alSym("set!"),
						alSym("x4"),
						[]any{alSym("rotr32"), []any{alSym("xor"), alSym("x4"), alSym("x9")}, 25},
					},
					[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("out64"),
					0,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("x0"), alSym("s0")}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("out64"),
					4,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("x1"), alSym("s1")}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("out64"),
					8,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("x2"), alSym("s2")}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("out64"),
					12,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("x3"), alSym("s3")}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("out64"),
					16,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("x4"), alSym("s4")}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("out64"),
					20,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("x5"), alSym("s5")}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("out64"),
					24,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("x6"), alSym("s6")}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("out64"),
					28,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("x7"), alSym("s7")}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("out64"),
					32,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("x8"), alSym("s8")}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("out64"),
					36,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("x9"), alSym("s9")}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("out64"),
					40,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("x10"), alSym("s10")}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("out64"),
					44,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("x11"), alSym("s11")}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("out64"),
					48,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("x12"), alSym("s12")}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("out64"),
					52,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("x13"), alSym("s13")}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("out64"),
					56,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("x14"), alSym("s14")}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("out64"),
					60,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("x15"), alSym("s15")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_chacha20_xor_sw",
			[]any{
				[]any{alSym("kp"), alSym("i64")},
				[]any{alSym("np"), alSym("i64")},
				[]any{alSym("ctr"), alSym("i64")},
				[]any{alSym("inp"), alSym("i64")},
				[]any{alSym("ilen"), alSym("i64")},
				[]any{alSym("outp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ks"), alSym("ptr"), []any{alSym("alloca"), 64}},
					[]any{alSym("pos"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("pos"), alSym("ilen")},
					[]any{
						alSym("call-void"),
						"rt_w1d_chacha20_block_sw",
						alSym("kp"),
						alSym("np"),
						alSym("ctr"),
						alSym("ks"),
					},
					[]any{
						alSym("set!"),
						alSym("ctr"),
						[]any{alSym("and"), []any{alSym("+"), alSym("ctr"), 1}, 4294967295},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("ilen"), alSym("pos")}}},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("rem"), 64},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("j"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), 64},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), alSym("outp"), []any{alSym("+"), alSym("pos"), alSym("j")}},
										},
										0,
										[]any{
											alSym("xor"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{
													alSym("i64->ptr"),
													[]any{alSym("+"), alSym("inp"), []any{alSym("+"), alSym("pos"), alSym("j")}},
												},
												0,
											},
											[]any{alSym("load"), alSym("i64"), alSym("ks"), alSym("j")},
										},
									},
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
								},
								[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 64}},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("k"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("rem")},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), alSym("outp"), []any{alSym("+"), alSym("pos"), alSym("k")}},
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
															[]any{alSym("+"), alSym("inp"), []any{alSym("+"), alSym("pos"), alSym("k")}},
														},
														0,
													},
												},
												[]any{alSym("zext"), alSym("i8"), []any{alSym("load"), alSym("i8"), alSym("ks"), alSym("k")}},
											},
										},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
								[]any{alSym("set!"), alSym("pos"), alSym("ilen")},
							},
						},
					},
					[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("ks"), 64},
				},
			},
		},
	}
}

// Fast constant-time 5x26-bit Poly1305 (Donna layout) for RFC 8439 AEAD MAC.
// local
func xaAirRtW1dAeadPoly1305() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_poly1305_blk",
			[]any{
				[]any{alSym("st"), alSym("ptr")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("hibit"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("bp")}},
					[]any{
						alSym("t0"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 0}},
					},
					[]any{
						alSym("t1"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 4}},
					},
					[]any{
						alSym("t2"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 8}},
					},
					[]any{
						alSym("t3"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 12}},
					},
					[]any{
						alSym("h0"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("load"), alSym("i64"), alSym("st"), 0},
							[]any{alSym("and"), alSym("t0"), 67108863},
						},
					},
					[]any{
						alSym("h1"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("load"), alSym("i64"), alSym("st"), 8},
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("shr"), alSym("t0"), 26}, []any{alSym("shl"), alSym("t1"), 6}},
								67108863,
							},
						},
					},
					[]any{
						alSym("h2"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("load"), alSym("i64"), alSym("st"), 16},
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("shr"), alSym("t1"), 20}, []any{alSym("shl"), alSym("t2"), 12}},
								67108863,
							},
						},
					},
					[]any{
						alSym("h3"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("load"), alSym("i64"), alSym("st"), 24},
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("shr"), alSym("t2"), 14}, []any{alSym("shl"), alSym("t3"), 18}},
								67108863,
							},
						},
					},
					[]any{
						alSym("h4"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("load"), alSym("i64"), alSym("st"), 32},
							[]any{alSym("or"), []any{alSym("shr"), alSym("t3"), 8}, alSym("hibit")},
						},
					},
					[]any{alSym("r0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 40}},
					[]any{alSym("r1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 48}},
					[]any{alSym("r2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 56}},
					[]any{alSym("r3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 64}},
					[]any{alSym("r4"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 72}},
					[]any{alSym("s1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 80}},
					[]any{alSym("s2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 88}},
					[]any{alSym("s3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 96}},
					[]any{alSym("s4"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 104}},
					[]any{
						alSym("d0"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("+"),
								[]any{alSym("*"), alSym("h0"), alSym("r0")},
								[]any{alSym("*"), alSym("h1"), alSym("s4")},
							},
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									[]any{alSym("*"), alSym("h2"), alSym("s3")},
									[]any{alSym("*"), alSym("h3"), alSym("s2")},
								},
								[]any{alSym("*"), alSym("h4"), alSym("s1")},
							},
						},
					},
					[]any{
						alSym("d1"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("+"),
								[]any{alSym("*"), alSym("h0"), alSym("r1")},
								[]any{alSym("*"), alSym("h1"), alSym("r0")},
							},
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									[]any{alSym("*"), alSym("h2"), alSym("s4")},
									[]any{alSym("*"), alSym("h3"), alSym("s3")},
								},
								[]any{alSym("*"), alSym("h4"), alSym("s2")},
							},
						},
					},
					[]any{
						alSym("d2"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("+"),
								[]any{alSym("*"), alSym("h0"), alSym("r2")},
								[]any{alSym("*"), alSym("h1"), alSym("r1")},
							},
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									[]any{alSym("*"), alSym("h2"), alSym("r0")},
									[]any{alSym("*"), alSym("h3"), alSym("s4")},
								},
								[]any{alSym("*"), alSym("h4"), alSym("s3")},
							},
						},
					},
					[]any{
						alSym("d3"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("+"),
								[]any{alSym("*"), alSym("h0"), alSym("r3")},
								[]any{alSym("*"), alSym("h1"), alSym("r2")},
							},
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									[]any{alSym("*"), alSym("h2"), alSym("r1")},
									[]any{alSym("*"), alSym("h3"), alSym("r0")},
								},
								[]any{alSym("*"), alSym("h4"), alSym("s4")},
							},
						},
					},
					[]any{
						alSym("d4"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("+"),
								[]any{alSym("*"), alSym("h0"), alSym("r4")},
								[]any{alSym("*"), alSym("h1"), alSym("r3")},
							},
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									[]any{alSym("*"), alSym("h2"), alSym("r2")},
									[]any{alSym("*"), alSym("h3"), alSym("r1")},
								},
								[]any{alSym("*"), alSym("h4"), alSym("r0")},
							},
						},
					},
					[]any{alSym("c"), alSym("i64"), []any{alSym("shr"), alSym("d0"), 26}},
				},
				[]any{alSym("set!"), alSym("h0"), []any{alSym("and"), alSym("d0"), 67108863}},
				[]any{alSym("set!"), alSym("d1"), []any{alSym("+"), alSym("d1"), alSym("c")}},
				[]any{alSym("set!"), alSym("c"), []any{alSym("shr"), alSym("d1"), 26}},
				[]any{alSym("set!"), alSym("h1"), []any{alSym("and"), alSym("d1"), 67108863}},
				[]any{alSym("set!"), alSym("d2"), []any{alSym("+"), alSym("d2"), alSym("c")}},
				[]any{alSym("set!"), alSym("c"), []any{alSym("shr"), alSym("d2"), 26}},
				[]any{alSym("set!"), alSym("h2"), []any{alSym("and"), alSym("d2"), 67108863}},
				[]any{alSym("set!"), alSym("d3"), []any{alSym("+"), alSym("d3"), alSym("c")}},
				[]any{alSym("set!"), alSym("c"), []any{alSym("shr"), alSym("d3"), 26}},
				[]any{alSym("set!"), alSym("h3"), []any{alSym("and"), alSym("d3"), 67108863}},
				[]any{alSym("set!"), alSym("d4"), []any{alSym("+"), alSym("d4"), alSym("c")}},
				[]any{alSym("set!"), alSym("c"), []any{alSym("shr"), alSym("d4"), 26}},
				[]any{alSym("set!"), alSym("h4"), []any{alSym("and"), alSym("d4"), 67108863}},
				[]any{
					alSym("set!"),
					alSym("h0"),
					[]any{alSym("+"), alSym("h0"), []any{alSym("*"), alSym("c"), 5}},
				},
				[]any{alSym("set!"), alSym("c"), []any{alSym("shr"), alSym("h0"), 26}},
				[]any{alSym("set!"), alSym("h0"), []any{alSym("and"), alSym("h0"), 67108863}},
				[]any{alSym("set!"), alSym("h1"), []any{alSym("+"), alSym("h1"), alSym("c")}},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 0, alSym("h0")},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 8, alSym("h1")},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 16, alSym("h2")},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 24, alSym("h3")},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 32, alSym("h4")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_poly1305_padded",
			[]any{
				[]any{alSym("st"), alSym("ptr")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("blen"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("pos"), alSym("i64"), 0},
					[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 16}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("blen")},
					[]any{
						alSym("call-void"),
						"rt_w1d_poly1305_blk",
						alSym("st"),
						[]any{alSym("+"), alSym("bp"), alSym("pos")},
						16777216,
					},
					[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 16}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("pos"), alSym("blen")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("blen"), alSym("pos")}}},
						[]any{alSym("store"), alSym("i64"), alSym("tmp"), 0, 0},
						[]any{alSym("store"), alSym("i64"), alSym("tmp"), 8, 0},
						[]any{
							alSym("memcpy"),
							alSym("tmp"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp"), alSym("pos")}},
							alSym("rem"),
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_poly1305_blk",
							alSym("st"),
							[]any{alSym("ptr->i64"), alSym("tmp")},
							16777216,
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_poly1305_aead",
			[]any{
				[]any{alSym("otk"), alSym("ptr")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("alen"), alSym("i64")},
				[]any{alSym("cp"), alSym("i64")},
				[]any{alSym("clen"), alSym("i64")},
				[]any{alSym("tagp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 128}},
					[]any{alSym("lb"), alSym("ptr"), []any{alSym("alloca"), 16}},
					[]any{
						alSym("t0"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("otk"), 0}},
							268435455,
						},
					},
					[]any{
						alSym("t1"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("otk"), 4}},
							268435452,
						},
					},
					[]any{
						alSym("t2"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("otk"), 8}},
							268435452,
						},
					},
					[]any{
						alSym("t3"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("otk"), 12}},
							268435452,
						},
					},
					[]any{alSym("r0"), alSym("i64"), []any{alSym("and"), alSym("t0"), 67108863}},
					[]any{
						alSym("r1"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("or"), []any{alSym("shr"), alSym("t0"), 26}, []any{alSym("shl"), alSym("t1"), 6}},
							67108863,
						},
					},
					[]any{
						alSym("r2"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("or"), []any{alSym("shr"), alSym("t1"), 20}, []any{alSym("shl"), alSym("t2"), 12}},
							67108863,
						},
					},
					[]any{
						alSym("r3"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("or"), []any{alSym("shr"), alSym("t2"), 14}, []any{alSym("shl"), alSym("t3"), 18}},
							67108863,
						},
					},
					[]any{alSym("r4"), alSym("i64"), []any{alSym("shr"), alSym("t3"), 8}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 0, 0},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 8, 0},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 16, 0},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 24, 0},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 32, 0},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 40, alSym("r0")},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 48, alSym("r1")},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 56, alSym("r2")},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 64, alSym("r3")},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 72, alSym("r4")},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 80, []any{alSym("*"), alSym("r1"), 5}},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 88, []any{alSym("*"), alSym("r2"), 5}},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 96, []any{alSym("*"), alSym("r3"), 5}},
				[]any{alSym("store"), alSym("i64"), alSym("st"), 104, []any{alSym("*"), alSym("r4"), 5}},
				[]any{alSym("call-void"), "rt_w1d_poly1305_padded", alSym("st"), alSym("ap"), alSym("alen")},
				[]any{alSym("call-void"), "rt_w1d_poly1305_padded", alSym("st"), alSym("cp"), alSym("clen")},
				[]any{alSym("store"), alSym("i64"), alSym("lb"), 0, alSym("alen")},
				[]any{alSym("store"), alSym("i64"), alSym("lb"), 8, alSym("clen")},
				[]any{
					alSym("call-void"),
					"rt_w1d_poly1305_blk",
					alSym("st"),
					[]any{alSym("ptr->i64"), alSym("lb")},
					16777216,
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("h0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 0}},
						[]any{alSym("h1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 8}},
						[]any{alSym("h2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 16}},
						[]any{alSym("h3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 24}},
						[]any{alSym("h4"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 32}},
						[]any{alSym("c"), alSym("i64"), []any{alSym("shr"), alSym("h1"), 26}},
					},
					[]any{alSym("set!"), alSym("h1"), []any{alSym("and"), alSym("h1"), 67108863}},
					[]any{alSym("set!"), alSym("h2"), []any{alSym("+"), alSym("h2"), alSym("c")}},
					[]any{alSym("set!"), alSym("c"), []any{alSym("shr"), alSym("h2"), 26}},
					[]any{alSym("set!"), alSym("h2"), []any{alSym("and"), alSym("h2"), 67108863}},
					[]any{alSym("set!"), alSym("h3"), []any{alSym("+"), alSym("h3"), alSym("c")}},
					[]any{alSym("set!"), alSym("c"), []any{alSym("shr"), alSym("h3"), 26}},
					[]any{alSym("set!"), alSym("h3"), []any{alSym("and"), alSym("h3"), 67108863}},
					[]any{alSym("set!"), alSym("h4"), []any{alSym("+"), alSym("h4"), alSym("c")}},
					[]any{alSym("set!"), alSym("c"), []any{alSym("shr"), alSym("h4"), 26}},
					[]any{alSym("set!"), alSym("h4"), []any{alSym("and"), alSym("h4"), 67108863}},
					[]any{
						alSym("set!"),
						alSym("h0"),
						[]any{alSym("+"), alSym("h0"), []any{alSym("*"), alSym("c"), 5}},
					},
					[]any{alSym("set!"), alSym("c"), []any{alSym("shr"), alSym("h0"), 26}},
					[]any{alSym("set!"), alSym("h0"), []any{alSym("and"), alSym("h0"), 67108863}},
					[]any{alSym("set!"), alSym("h1"), []any{alSym("+"), alSym("h1"), alSym("c")}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("g0"), alSym("i64"), []any{alSym("+"), alSym("h0"), 5}},
							[]any{alSym("gc"), alSym("i64"), []any{alSym("shr"), alSym("g0"), 26}},
							[]any{alSym("g1"), alSym("i64"), []any{alSym("+"), alSym("h1"), alSym("gc")}},
							[]any{alSym("gc1"), alSym("i64"), []any{alSym("shr"), alSym("g1"), 26}},
							[]any{alSym("g2"), alSym("i64"), []any{alSym("+"), alSym("h2"), alSym("gc1")}},
							[]any{alSym("gc2"), alSym("i64"), []any{alSym("shr"), alSym("g2"), 26}},
							[]any{alSym("g3"), alSym("i64"), []any{alSym("+"), alSym("h3"), alSym("gc2")}},
							[]any{alSym("gc3"), alSym("i64"), []any{alSym("shr"), alSym("g3"), 26}},
							[]any{
								alSym("g4"),
								alSym("i64"),
								[]any{alSym("-"), []any{alSym("+"), alSym("h4"), alSym("gc3")}, 67108864},
							},
							[]any{alSym("mask"), alSym("i64"), []any{alSym("-"), []any{alSym("shr"), alSym("g4"), 63}, 1}},
							[]any{alSym("nmask"), alSym("i64"), []any{alSym("xor"), alSym("mask"), -1}},
						},
						[]any{
							alSym("set!"),
							alSym("h0"),
							[]any{
								alSym("or"),
								[]any{alSym("and"), alSym("h0"), alSym("nmask")},
								[]any{alSym("and"), alSym("g0"), []any{alSym("and"), alSym("mask"), 67108863}},
							},
						},
						[]any{
							alSym("set!"),
							alSym("h1"),
							[]any{
								alSym("or"),
								[]any{alSym("and"), alSym("h1"), alSym("nmask")},
								[]any{alSym("and"), alSym("g1"), []any{alSym("and"), alSym("mask"), 67108863}},
							},
						},
						[]any{
							alSym("set!"),
							alSym("h2"),
							[]any{
								alSym("or"),
								[]any{alSym("and"), alSym("h2"), alSym("nmask")},
								[]any{alSym("and"), alSym("g2"), []any{alSym("and"), alSym("mask"), 67108863}},
							},
						},
						[]any{
							alSym("set!"),
							alSym("h3"),
							[]any{
								alSym("or"),
								[]any{alSym("and"), alSym("h3"), alSym("nmask")},
								[]any{alSym("and"), alSym("g3"), []any{alSym("and"), alSym("mask"), 67108863}},
							},
						},
						[]any{
							alSym("set!"),
							alSym("h4"),
							[]any{
								alSym("or"),
								[]any{alSym("and"), alSym("h4"), alSym("nmask")},
								[]any{alSym("and"), alSym("g4"), alSym("mask")},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("f0"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{
											alSym("and"),
											[]any{alSym("or"), alSym("h0"), []any{alSym("shl"), alSym("h1"), 26}},
											4294967295,
										},
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("otk"), 16}},
									},
								},
								[]any{
									alSym("f1"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{
												alSym("and"),
												[]any{alSym("or"), []any{alSym("shr"), alSym("h1"), 6}, []any{alSym("shl"), alSym("h2"), 20}},
												4294967295,
											},
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("otk"), 20}},
										},
										[]any{alSym("shr"), alSym("f0"), 32},
									},
								},
								[]any{
									alSym("f2"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{
												alSym("and"),
												[]any{alSym("or"), []any{alSym("shr"), alSym("h2"), 12}, []any{alSym("shl"), alSym("h3"), 14}},
												4294967295,
											},
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("otk"), 24}},
										},
										[]any{alSym("shr"), alSym("f1"), 32},
									},
								},
								[]any{
									alSym("f3"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{
												alSym("and"),
												[]any{alSym("or"), []any{alSym("shr"), alSym("h3"), 18}, []any{alSym("shl"), alSym("h4"), 8}},
												4294967295,
											},
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("otk"), 28}},
										},
										[]any{alSym("shr"), alSym("f2"), 32},
									},
								},
								[]any{alSym("tp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tagp")}},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("tp"),
								0,
								[]any{alSym("trunc"), alSym("i32"), alSym("f0")},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("tp"),
								4,
								[]any{alSym("trunc"), alSym("i32"), alSym("f1")},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("tp"),
								8,
								[]any{alSym("trunc"), alSym("i32"), alSym("f2")},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("tp"),
								12,
								[]any{alSym("trunc"), alSym("i32"), alSym("f3")},
							},
						},
					},
					[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("st"), 128},
					[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("lb"), 16},
				},
			},
		},
	}
}

// Lazy HW capability fetch, CT tag compare, GCM dispatch, and AES-128 ECB builtin entrypoint.
// local
func xaAirRtW1dAeadAesDispatch() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_aead_hw_flags",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_aead_hw_flags"}}},
					},
					[]any{alSym("f"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 0}},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("f"), 0}, []any{alSym("ret"), alSym("f")}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("v"), alSym("i64"), []any{alSym("call"), "rt_aead_hw_probe", 0}}},
					[]any{alSym("store"), alSym("i64"), alSym("p"), 0, alSym("v")},
					[]any{alSym("ret"), alSym("v")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_aead_tag_eq",
			[]any{[]any{alSym("a"), alSym("i64")}, []any{alSym("b"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("pa"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("a")}},
					[]any{alSym("pb"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("b")}},
					[]any{
						alSym("d"),
						alSym("i64"),
						[]any{
							alSym("or"),
							[]any{
								alSym("xor"),
								[]any{alSym("load"), alSym("i64"), alSym("pa"), 0},
								[]any{alSym("load"), alSym("i64"), alSym("pb"), 0},
							},
							[]any{
								alSym("xor"),
								[]any{alSym("load"), alSym("i64"), alSym("pa"), 8},
								[]any{alSym("load"), alSym("i64"), alSym("pb"), 8},
							},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("if"), []any{alSym("=="), alSym("d"), 0}, 1, 0}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_aes_gcm_dispatch",
			[]any{[]any{alSym("ctx"), alSym("ptr")}, []any{alSym("nr"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("ctx"),
				72,
				[]any{alSym("call"), "rt_w1d_aead_hw_flags"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 72}, 2},
					0,
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("nr"), 14},
					[]any{
						alSym("ret"),
						[]any{alSym("call"), "rt_aead_aes256_gcm_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("call"), "rt_aead_aes128_gcm_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
					},
				},
			},
			[]any{alSym("ret"), []any{alSym("call"), "rt_w1d_aes_gcm_sw", alSym("ctx"), alSym("nr")}},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_aes128_ecb_block",
			[]any{[]any{alSym("key"), alSym("val")}, []any{alSym("blk"), alSym("val")}},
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
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, 0},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("rc"),
										alSym("i64"),
										[]any{alSym("call"), "rt_aead_aes128_ecb_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
									},
								},
								[]any{alSym("set!"), alSym("rc"), alSym("rc")},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("rk"), alSym("ptr"), []any{alSym("alloca"), 176}}},
							[]any{alSym("call-void"), "rt_w1d_aes128_expand_sw", alSym("kp"), alSym("rk")},
							[]any{alSym("call-void"), "rt_w1d_aes_enc_sw", alSym("rk"), 10, alSym("bp"), alSym("op")},
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("rk"), 176},
						},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
	}
}

// AES-128/256-GCM seal/open shared helpers and strict-12-byte plus SP 800-38D §7.1 arbitrary-IV entrypoints.
// local
func xaAirRtW1dAeadAesBuiltins() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_aes_gcm_seal_k",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("pt"), alSym("val")},
				[]any{alSym("klen"), alSym("i64")},
				[]any{alSym("anyiv"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wk"), alSym("i64"), []any{alSym("val->i64"), alSym("key")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("nonce")}},
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("aad")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pt")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wk"), 7}, 2},
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 2},
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 2},
								[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 2},
							},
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
						alSym("klen"),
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
							alSym("nlen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wn"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("anyiv"), 0},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("nlen"), 12},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_nonce"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("nlen"), 1},
								[]any{alSym(">"), alSym("nlen"), 268435456},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_nonce"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("alen"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 2}},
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
							[]any{alSym(">"), alSym("plen"), 68719476704},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_too_long"}},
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
										[]any{alSym("+"), alSym("nlen"), []any{alSym("+"), alSym("alen"), alSym("plen")}},
										4,
									},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("out"),
									alSym("val"),
									[]any{alSym("call"), "rt_str_alloc", []any{alSym("+"), alSym("plen"), 16}},
								},
								[]any{
									alSym("op"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
								},
								[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 112}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ctx"),
								0,
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("key")}, 2}, 16},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ctx"),
								8,
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nonce")}, 2}, 16},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ctx"),
								16,
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("aad")}, 2}, 16},
							},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, alSym("alen")},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ctx"),
								32,
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pt")}, 2}, 16},
							},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 40, alSym("plen")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 48, alSym("op")},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("ctx"),
								56,
								[]any{alSym("+"), alSym("op"), alSym("plen")},
							},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 64, 0},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 80, alSym("nlen")},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 88, 0},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 96, 0},
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 104, 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("call"),
										"rt_w1d_aes_gcm_dispatch",
										alSym("ctx"),
										[]any{alSym("if"), []any{alSym("=="), alSym("klen"), 32}, 14, 10},
									},
									1,
								},
								[]any{alSym("ret"), alSym("out")},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_aes_gcm_open_k",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("ct"), alSym("val")},
				[]any{alSym("klen"), alSym("i64")},
				[]any{alSym("anyiv"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wk"), alSym("i64"), []any{alSym("val->i64"), alSym("key")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("nonce")}},
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("aad")}},
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("ct")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wk"), 7}, 2},
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 2},
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 2},
								[]any{alSym("!="), []any{alSym("and"), alSym("wc"), 7}, 2},
							},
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
						alSym("klen"),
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
							alSym("nlen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wn"), 2}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("anyiv"), 0},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("nlen"), 12},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_nonce"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("nlen"), 1},
								[]any{alSym(">"), alSym("nlen"), 268435456},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_nonce"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("alen"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 2}},
									8,
								},
							},
							[]any{
								alSym("clen0"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wc"), 2}},
									8,
								},
							},
						},
						[]any{alSym("if"), []any{alSym("<"), alSym("clen0"), 16}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("clen0"), 68719476720},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("clen"), alSym("i64"), []any{alSym("-"), alSym("clen0"), 16}}},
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
											[]any{alSym("+"), alSym("nlen"), []any{alSym("+"), alSym("alen"), alSym("clen")}},
											4,
										},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("clen")}},
									[]any{
										alSym("cp"),
										alSym("i64"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ct")}, 2}, 16},
									},
									[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 112}},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("ctx"),
									0,
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("key")}, 2}, 16},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("ctx"),
									8,
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nonce")}, 2}, 16},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("ctx"),
									16,
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("aad")}, 2}, 16},
								},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, alSym("alen")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, alSym("cp")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 40, alSym("clen")},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("ctx"),
									48,
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("ctx"),
									56,
									[]any{alSym("+"), alSym("cp"), alSym("clen")},
								},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 64, 1},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 80, alSym("nlen")},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 88, 0},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 96, 0},
								[]any{alSym("store"), alSym("i64"), alSym("ctx"), 104, 0},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("call"),
											"rt_w1d_aes_gcm_dispatch",
											alSym("ctx"),
											[]any{alSym("if"), []any{alSym("=="), alSym("klen"), 32}, 14, 10},
										},
										1,
									},
									[]any{alSym("ret"), alSym("out")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_aes128_gcm_seal",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("pt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_aes_gcm_seal_k",
				alSym("key"),
				alSym("nonce"),
				alSym("aad"),
				alSym("pt"),
				16,
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_aes128_gcm_open",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("ct"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_aes_gcm_open_k",
				alSym("key"),
				alSym("nonce"),
				alSym("aad"),
				alSym("ct"),
				16,
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_aes256_gcm_seal",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("pt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_aes_gcm_seal_k",
				alSym("key"),
				alSym("nonce"),
				alSym("aad"),
				alSym("pt"),
				32,
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_aes256_gcm_open",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("ct"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_aes_gcm_open_k",
				alSym("key"),
				alSym("nonce"),
				alSym("aad"),
				alSym("ct"),
				32,
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_aes128_gcm_seal_iv",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("pt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_aes_gcm_seal_k",
				alSym("key"),
				alSym("nonce"),
				alSym("aad"),
				alSym("pt"),
				16,
				1,
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_aes128_gcm_open_iv",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("ct"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_aes_gcm_open_k",
				alSym("key"),
				alSym("nonce"),
				alSym("aad"),
				alSym("ct"),
				16,
				1,
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_aes256_gcm_seal_iv",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("pt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_aes_gcm_seal_k",
				alSym("key"),
				alSym("nonce"),
				alSym("aad"),
				alSym("pt"),
				32,
				1,
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_aes256_gcm_open_iv",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("ct"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("tailcall"),
				"rt_w1d_aes_gcm_open_k",
				alSym("key"),
				alSym("nonce"),
				alSym("aad"),
				alSym("ct"),
				32,
				1,
			},
		},
	}
}

// ChaCha20-Poly1305 hardware-leaf adapter and seal/open builtin entrypoints.
// local
func xaAirRtW1dAeadCcBuiltins() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_cc_aead_hw",
			[]any{
				[]any{alSym("ctx"), alSym("ptr")},
				[]any{alSym("inp"), alSym("i64")},
				[]any{alSym("ilen"), alSym("i64")},
				[]any{alSym("outp"), alSym("i64")},
				[]any{alSym("isdec"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, alSym("inp")},
			[]any{alSym("store"), alSym("i64"), alSym("ctx"), 40, alSym("ilen")},
			[]any{alSym("store"), alSym("i64"), alSym("ctx"), 48, alSym("outp")},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("ctx"),
				56,
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("isdec"), 0},
					[]any{alSym("+"), alSym("outp"), alSym("ilen")},
					[]any{alSym("+"), alSym("inp"), alSym("ilen")},
				},
			},
			[]any{alSym("store"), alSym("i64"), alSym("ctx"), 64, alSym("isdec")},
			[]any{alSym("store"), alSym("i64"), alSym("ctx"), 72, 0},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}},
					[]any{alSym("rc"), alSym("i64"), -1},
				},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 80, alSym("fl")},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 16}, 0},
						[]any{alSym(">"), alSym("ilen"), 512},
					},
					[]any{
						alSym("set!"),
						alSym("rc"),
						[]any{alSym("call"), "rt_aead_chacha20_avx512", []any{alSym("ptr->i64"), alSym("ctx")}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("rc"), 0},
					[]any{
						alSym("set!"),
						alSym("rc"),
						[]any{alSym("call"), "rt_aead_chacha20_avx2", []any{alSym("ptr->i64"), alSym("ctx")}},
					},
				},
				[]any{alSym("ret"), alSym("rc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_cc_ctx_init",
			[]any{
				[]any{alSym("ctx"), alSym("ptr")},
				[]any{alSym("kp"), alSym("i64")},
				[]any{alSym("np"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("alen"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, alSym("kp")},
			[]any{alSym("store"), alSym("i64"), alSym("ctx"), 8, alSym("np")},
			[]any{alSym("store"), alSym("i64"), alSym("ctx"), 16, alSym("ap")},
			[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, alSym("alen")},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_chacha20_poly1305_seal",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("pt"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wk"), alSym("i64"), []any{alSym("val->i64"), alSym("key")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("nonce")}},
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("aad")}},
					[]any{alSym("wp"), alSym("i64"), []any{alSym("val->i64"), alSym("pt")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wk"), 7}, 2},
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 2},
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 2},
								[]any{alSym("!="), []any{alSym("and"), alSym("wp"), 7}, 2},
							},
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
						32,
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
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wn"), 2}},
							8,
						},
						12,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_nonce"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("alen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 2}},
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
						[]any{alSym(">"), alSym("plen"), 274877906880},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_too_long"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("+"), alSym("alen"), alSym("plen")}, 5}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{alSym("call"), "rt_str_alloc", []any{alSym("+"), alSym("plen"), 16}},
							},
							[]any{
								alSym("kp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("key")}, 2}, 16},
							},
							[]any{
								alSym("np"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nonce")}, 2}, 16},
							},
							[]any{
								alSym("ap"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("aad")}, 2}, 16},
							},
							[]any{
								alSym("pp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pt")}, 2}, 16},
							},
							[]any{
								alSym("op"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
							},
							[]any{alSym("otk"), alSym("ptr"), []any{alSym("alloca"), 64}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}, 68}, 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 88}}},
								[]any{
									alSym("call-void"),
									"rt_w1d_cc_ctx_init",
									alSym("ctx"),
									alSym("kp"),
									alSym("np"),
									alSym("ap"),
									alSym("alen"),
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("call"),
											"rt_w1d_cc_aead_hw",
											alSym("ctx"),
											alSym("pp"),
											alSym("plen"),
											alSym("op"),
											0,
										},
										1,
									},
									[]any{alSym("ret"), alSym("out")},
									[]any{alSym("ret"), []any{nil}},
								},
							},
						},
						[]any{alSym("call-void"), "rt_w1d_chacha20_block_sw", alSym("kp"), alSym("np"), 0, alSym("otk")},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("plen"), 0},
							[]any{
								alSym("call-void"),
								"rt_w1d_chacha20_xor_sw",
								alSym("kp"),
								alSym("np"),
								1,
								alSym("pp"),
								alSym("plen"),
								alSym("op"),
							},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_poly1305_aead",
							alSym("otk"),
							alSym("ap"),
							alSym("alen"),
							alSym("op"),
							alSym("plen"),
							[]any{alSym("+"), alSym("op"), alSym("plen")},
						},
						[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("otk"), 64},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_chacha20_poly1305_open",
			[]any{
				[]any{alSym("key"), alSym("val")},
				[]any{alSym("nonce"), alSym("val")},
				[]any{alSym("aad"), alSym("val")},
				[]any{alSym("ct"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wk"), alSym("i64"), []any{alSym("val->i64"), alSym("key")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("nonce")}},
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("aad")}},
					[]any{alSym("wc"), alSym("i64"), []any{alSym("val->i64"), alSym("ct")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wk"), 7}, 2},
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("wn"), 7}, 2},
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 2},
								[]any{alSym("!="), []any{alSym("and"), alSym("wc"), 7}, 2},
							},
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
						32,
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
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wn"), 2}},
							8,
						},
						12,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_aead_bad_nonce"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("alen"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 2}},
								8,
							},
						},
						[]any{
							alSym("clen0"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wc"), 2}},
								8,
							},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("clen0"), 16}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("clen0"), 274877906896},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("clen"), alSym("i64"), []any{alSym("-"), alSym("clen0"), 16}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{
								alSym("call-void"),
								"rt_w1d_sb_charge",
								[]any{alSym("+"), 1, []any{alSym("shr"), []any{alSym("+"), alSym("alen"), alSym("clen")}, 5}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("clen")}},
								[]any{
									alSym("kp"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("key")}, 2}, 16},
								},
								[]any{
									alSym("np"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nonce")}, 2}, 16},
								},
								[]any{
									alSym("ap"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("aad")}, 2}, 16},
								},
								[]any{
									alSym("cp"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ct")}, 2}, 16},
								},
								[]any{
									alSym("op"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
								},
								[]any{alSym("otk"), alSym("ptr"), []any{alSym("alloca"), 64}},
								[]any{alSym("tag"), alSym("ptr"), []any{alSym("alloca"), 16}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}, 68}, 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 88}}},
									[]any{
										alSym("call-void"),
										"rt_w1d_cc_ctx_init",
										alSym("ctx"),
										alSym("kp"),
										alSym("np"),
										alSym("ap"),
										alSym("alen"),
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{
												alSym("call"),
												"rt_w1d_cc_aead_hw",
												alSym("ctx"),
												alSym("cp"),
												alSym("clen"),
												alSym("op"),
												1,
											},
											1,
										},
										[]any{alSym("ret"), alSym("out")},
										[]any{alSym("ret"), []any{nil}},
									},
								},
							},
							[]any{alSym("call-void"), "rt_w1d_chacha20_block_sw", alSym("kp"), alSym("np"), 0, alSym("otk")},
							[]any{
								alSym("call-void"),
								"rt_w1d_poly1305_aead",
								alSym("otk"),
								alSym("ap"),
								alSym("alen"),
								alSym("cp"),
								alSym("clen"),
								[]any{alSym("ptr->i64"), alSym("tag")},
							},
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("otk"), 64},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_w1d_aead_tag_eq",
										[]any{alSym("ptr->i64"), alSym("tag")},
										[]any{alSym("+"), alSym("cp"), alSym("clen")},
									},
									1,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("tag"), 16},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("tag"), 16},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("clen"), 0},
								[]any{
									alSym("call-void"),
									"rt_w1d_chacha20_xor_sw",
									alSym("kp"),
									alSym("np"),
									1,
									alSym("cp"),
									alSym("clen"),
									alSym("op"),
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

// FIPS 202 iota round constants RC[0..23] as (low32 high32) halves, so Stage-0 never builds a 64-bit literal.
func xaAirRtW1dKkRcHalves() any {
	return []any{
		[]any{1, 0},
		[]any{32898, 0},
		[]any{32906, 2147483648},
		[]any{2147516416, 2147483648},
		[]any{32907, 0},
		[]any{2147483649, 0},
		[]any{2147516545, 2147483648},
		[]any{32777, 2147483648},
		[]any{138, 0},
		[]any{136, 0},
		[]any{2147516425, 0},
		[]any{2147483658, 0},
		[]any{2147516555, 0},
		[]any{139, 2147483648},
		[]any{32905, 2147483648},
		[]any{32771, 2147483648},
		[]any{32770, 2147483648},
		[]any{128, 2147483648},
		[]any{32778, 0},
		[]any{2147483658, 2147483648},
		[]any{2147516545, 2147483648},
		[]any{32896, 2147483648},
		[]any{2147483649, 0},
		[]any{2147516424, 2147483648},
	}
}

// Append the 4 little-endian bytes of the 32-bit word w to the reversed byte list acc.
func xaAirRtW1dKkU32Rev(w any, acc any) any {
	return alCons((alShr(w, 24) & 255), alCons((alShr(w, 16) & 255), alCons((alShr(w, 8) & 255), alCons((w & 255), acc))))
}

// Flatten (low high) round-constant halves into the little-endian byte list of the `rt_d_keccak_rc` table.
func xaAirRtW1dKkRcBytes(hs any, acc any) any {
	if (hs == nil) {
		return reverse(acc)
	} else {
		return xaAirRtW1dKkRcBytes(
			alTail(hs),
			xaAirRtW1dKkU32Rev(nth(1, alHead(hs)), xaAirRtW1dKkU32Rev(alHead(alHead(hs)), acc)),
		)
	}
}

// Keccak rho rotation offsets for lane i = x + 5y.
func xaAirRtW1dKkRho() any {
	return []any{
		0,
		1,
		62,
		28,
		27,
		36,
		44,
		6,
		55,
		20,
		3,
		10,
		43,
		25,
		39,
		41,
		45,
		15,
		21,
		8,
		18,
		2,
		61,
		56,
		14,
	}
}

// Local variable symbol `<p><i>` of the generated permutation.
func xaAirRtW1dKkV(p any, i any) any {
	return alSym(alCat(p, alStr(i)))
}

// 64-bit left rotation of variable v by n (0..63) in the shl/shr/or idiom the backends fuse into one rotate.
func xaAirRtW1dKkRotl(v any, n any) any {
	if (n == 0) {
		return v
	} else {
		return []any{alSym("or"), []any{alSym("shl"), v, n}, []any{alSym("shr"), v, (64 - n)}}
	}
}

// Lane loads `(kaI i64 (load i64 st 8I))` for I in i..24, appended to the reversed list acc.
func xaAirRtW1dKkLoads(i any, acc any) any {
	if (i >= 25) {
		return reverse(acc)
	} else {
		return xaAirRtW1dKkLoads(
			(i + 1),
			alCons([]any{
				xaAirRtW1dKkV("ka", i),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), alSym("st"), (8 * i)},
			}, acc),
		)
	}
}

// Lane stores `(store i64 st 8I kaI)` for I in i..24.
func xaAirRtW1dKkStores(i any, acc any) any {
	if (i >= 25) {
		return reverse(acc)
	} else {
		return xaAirRtW1dKkStores(
			(i + 1),
			alCons([]any{alSym("store"), alSym("i64"), alSym("st"), (8 * i), xaAirRtW1dKkV("ka", i)}, acc),
		)
	}
}

// Theta bindings: column parities kcX, then kdX = kc(X-1) ^ rotl(kc(X+1), 1), for X in x..4.
func xaAirRtW1dKkTheta(x any, cs any, ds any) any {
	if (x >= 5) {
		return xaAppendFast(reverse(cs), reverse(ds))
	} else {
		col := []any{
			alSym("xor"),
			xaAirRtW1dKkV("ka", x),
			xaAirRtW1dKkV("ka", (x + 5)),
			xaAirRtW1dKkV("ka", (x + 10)),
			xaAirRtW1dKkV("ka", (x + 15)),
			xaAirRtW1dKkV("ka", (x + 20)),
		}
		dx := []any{
			alSym("xor"),
			xaAirRtW1dKkV("kc", alMod((x + 4), 5)),
			xaAirRtW1dKkRotl(xaAirRtW1dKkV("kc", alMod((x + 1), 5)), 1),
		}
		return xaAirRtW1dKkTheta(
			(x + 1),
			alCons([]any{xaAirRtW1dKkV("kc", x), alSym("i64"), col}, cs),
			alCons([]any{xaAirRtW1dKkV("kd", x), alSym("i64"), dx}, ds),
		)
	}
}

// Theta-apply plus rho and pi bindings: keI = kaI ^ kdX, then kbJ = rotl(keI, rho[I]) at J = y + 5((2x + 3y) mod 5).
func xaAirRtW1dKkRhopi(i any, rho any, acc any) any {
	if (i >= 25) {
		return reverse(acc)
	} else {
		x := alMod(i, 5)
		y := alWrap(alDiv((i - x), 5))
		dst := (y + (5 * alMod(((2 * x) + (3 * y)), 5)))
		e := xaAirRtW1dKkV("ke", i)
		be := []any{xaAirRtW1dKkV("kb", dst), alSym("i64"), xaAirRtW1dKkRotl(e, alHead(rho))}
		return xaAirRtW1dKkRhopi(
			(i + 1),
			alTail(rho),
			alCons(be, alCons([]any{e, alSym("i64"), []any{alSym("xor"), xaAirRtW1dKkV("ka", i), xaAirRtW1dKkV("kd", x)}}, acc)),
		)
	}
}

// Chi updates `(set! kaI (xor kbI (and (xor kb(I+1) -1) kb(I+2))))` within each row of 5 lanes.
func xaAirRtW1dKkChi(i any, acc any) any {
	if (i >= 25) {
		return reverse(acc)
	} else {
		x := alMod(i, 5)
		row := (i - x)
		b1 := xaAirRtW1dKkV("kb", (row + alMod((x + 1), 5)))
		b2 := xaAirRtW1dKkV("kb", (row + alMod((x + 2), 5)))
		return xaAirRtW1dKkChi(
			(i + 1),
			alCons([]any{
				alSym("set!"),
				xaAirRtW1dKkV("ka", i),
				[]any{
					alSym("xor"),
					xaAirRtW1dKkV("kb", i),
					[]any{alSym("and"), []any{alSym("xor"), b1, -1}, b2},
				},
			}, acc),
		)
	}
}

// Constant-time portable `rt_w1d_keccak_f1600_sw(stp)`: 24 Keccak-f[1600] rounds in place over the 25
// little-endian lanes at address stp, one generated round per loop iteration with iota read from `rt_d_keccak_rc`.
func xaAirRtW1dKeccakF1600Routine() any {
	return []any{
		alSym("routine"),
		"rt_w1d_keccak_f1600_sw",
		[]any{[]any{alSym("stp"), alSym("i64")}},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("st"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("stp")}}},
			[]any{
				alSym("let"),
				xaAppendFast(
					xaAirRtW1dKkLoads(0, nil),
					[]any{
						[]any{
							alSym("rcp"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_keccak_rc"}}},
						},
						[]any{alSym("r"), alSym("i64"), 0},
					},
				),
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("r"), 24},
					alCons(alSym("let*"), alCons(xaAppendFast(xaAirRtW1dKkTheta(0, nil, nil), xaAirRtW1dKkRhopi(0, xaAirRtW1dKkRho(), nil)), xaAppendFast(
						xaAirRtW1dKkChi(0, nil),
						[]any{
							[]any{
								alSym("set!"),
								alSym("ka0"),
								[]any{alSym("xor"), alSym("ka0"), []any{alSym("load"), alSym("i64"), alSym("rcp"), 0}},
							},
							[]any{alSym("set!"), alSym("rcp"), []any{alSym("ptr+"), alSym("rcp"), 8}},
							[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
						},
					))),
				},
				alCons(alSym("progn"), xaAirRtW1dKkStores(0, nil)),
			},
		},
	}
}

// Keccak sponge helpers: permutation dispatch, absorb with FIPS 202 pad10*1 plus domain byte, and squeeze.
// local
func xaAirRtW1dKeccakSpongeSw() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_keccak_p",
			[]any{[]any{alSym("stp"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_keccak_p_hw", alSym("stp")}, 0},
				[]any{alSym("call-void"), "rt_w1d_keccak_f1600_sw", alSym("stp")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_keccak_absorb",
			[]any{
				[]any{alSym("stp"), alSym("i64")},
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("rate"), alSym("i64")},
				[]any{alSym("ds"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("st"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("stp")}},
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("pos"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 200},
					[]any{alSym("store"), alSym("i64"), alSym("st"), alSym("i"), 0},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
				},
				[]any{
					alSym("set!"),
					alSym("pos"),
					[]any{
						alSym("call"),
						"rt_w1d_keccak_absorb_hw",
						alSym("stp"),
						alSym("mp"),
						alSym("n"),
						alSym("rate"),
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<="), []any{alSym("+"), alSym("pos"), alSym("rate")}, alSym("n")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("j"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), alSym("rate")},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("st"),
								alSym("j"),
								[]any{
									alSym("xor"),
									[]any{alSym("load"), alSym("i64"), alSym("st"), alSym("j")},
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), alSym("mp"), []any{alSym("+"), alSym("pos"), alSym("j")}},
										},
										0,
									},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
						},
					},
					[]any{alSym("call-void"), "rt_w1d_keccak_p", alSym("stp")},
					[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), alSym("rate")}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("n"), alSym("pos")}},
						[]any{alSym("k"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("k"), alSym("rem")},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("st"),
							alSym("k"),
							[]any{
								alSym("trunc"),
								alSym("i8"),
								[]any{
									alSym("xor"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("st"), alSym("k")}},
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i8"),
											[]any{
												alSym("i64->ptr"),
												[]any{alSym("+"), alSym("mp"), []any{alSym("+"), alSym("pos"), alSym("k")}},
											},
											0,
										},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						alSym("st"),
						alSym("rem"),
						[]any{
							alSym("trunc"),
							alSym("i8"),
							[]any{
								alSym("xor"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("st"), alSym("rem")}},
								alSym("ds"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("rem"), []any{alSym("-"), alSym("rate"), 1}},
							[]any{alSym("!="), []any{alSym("and"), alSym("ds"), 128}, 0},
						},
						[]any{alSym("call-void"), "rt_w1d_keccak_p", alSym("stp")},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						alSym("st"),
						[]any{alSym("-"), alSym("rate"), 1},
						[]any{
							alSym("trunc"),
							alSym("i8"),
							[]any{
								alSym("xor"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), alSym("st"), []any{alSym("-"), alSym("rate"), 1}},
								},
								128,
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_keccak_p", alSym("stp")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_keccak_squeeze",
			[]any{
				[]any{alSym("stp"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("outlen"), alSym("i64")},
				[]any{alSym("rate"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("pos"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("pos"), alSym("outlen")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("k"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym(">"), []any{alSym("-"), alSym("outlen"), alSym("pos")}, alSym("rate")},
									alSym("rate"),
									[]any{alSym("-"), alSym("outlen"), alSym("pos")},
								},
							},
						},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("op"), alSym("pos")}},
							[]any{alSym("i64->ptr"), alSym("stp")},
							alSym("k"),
						},
						[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), alSym("k")}},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("pos"), alSym("outlen")},
							[]any{alSym("call-void"), "rt_w1d_keccak_p", alSym("stp")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_keccak_params_ok",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("d"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("u>"), []any{alSym("-"), alSym("r"), 8}, 184},
					[]any{alSym("!="), []any{alSym("and"), alSym("r"), 7}, 0},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), []any{alSym("-"), alSym("d"), 1}, 254},
				[]any{alSym("ret"), 0},
			},
			[]any{alSym("ret"), 1},
		},
	}
}

// Keccak builtin entrypoints: `bytes-keccak-f1600`, `bytes-keccak-absorb` and `bytes-keccak-sponge`.
// local
func xaAirRtW1dKeccakBuiltins() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_bytes_keccak_f1600",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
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
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 2}},
							8,
						},
						200,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_keccak_bad"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", 4},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", 200}},
						[]any{
							alSym("op"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
						},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("op")},
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
						},
						200,
					},
					[]any{alSym("call-void"), "rt_w1d_keccak_p", alSym("op")},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_keccak_absorb",
			[]any{
				[]any{alSym("msg"), alSym("val")},
				[]any{alSym("rate"), alSym("val")},
				[]any{alSym("ds"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("msg")}},
					[]any{alSym("wr"), alSym("i64"), []any{alSym("val->i64"), alSym("rate")}},
					[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("ds")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 2},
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
						[]any{alSym("or"), []any{alSym("and"), alSym("wr"), 7}, []any{alSym("and"), alSym("wd"), 7}},
						0,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("r"), alSym("i64"), []any{alSym("sar"), alSym("wr"), 3}},
						[]any{alSym("d"), alSym("i64"), []any{alSym("sar"), alSym("wd"), 3}},
						[]any{
							alSym("n"),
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
						[]any{alSym("=="), []any{alSym("call"), "rt_w1d_keccak_params_ok", alSym("r"), alSym("d")}, 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_keccak_bad"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_sb_charge",
							[]any{alSym("*"), 4, []any{alSym("+"), []any{alSym("udiv"), alSym("n"), alSym("r")}, 2}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", 200}},
							[]any{
								alSym("op"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
							},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_keccak_absorb",
							alSym("op"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("msg")}, 2}, 16},
							alSym("n"),
							alSym("r"),
							alSym("d"),
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_keccak_sponge",
			[]any{
				[]any{alSym("msg"), alSym("val")},
				[]any{alSym("rate"), alSym("val")},
				[]any{alSym("ds"), alSym("val")},
				[]any{alSym("outlen"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("msg")}},
					[]any{alSym("wr"), alSym("i64"), []any{alSym("val->i64"), alSym("rate")}},
					[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("ds")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("outlen")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 2},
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
							alSym("or"),
							[]any{alSym("and"), alSym("wr"), 7},
							[]any{alSym("or"), []any{alSym("and"), alSym("wd"), 7}, []any{alSym("and"), alSym("wo"), 7}},
						},
						0,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("r"), alSym("i64"), []any{alSym("sar"), alSym("wr"), 3}},
						[]any{alSym("d"), alSym("i64"), []any{alSym("sar"), alSym("wd"), 3}},
						[]any{alSym("o"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{
							alSym("n"),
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
							[]any{alSym("=="), []any{alSym("call"), "rt_w1d_keccak_params_ok", alSym("r"), alSym("d")}, 0},
							[]any{alSym("u>"), alSym("o"), 4294967296},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_keccak_bad"}},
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
								alSym("*"),
								4,
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("udiv"), alSym("n"), alSym("r")}, 2},
									[]any{alSym("udiv"), alSym("o"), alSym("r")},
								},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("o")}},
							[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 200}},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_keccak_absorb",
							[]any{alSym("ptr->i64"), alSym("st")},
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("msg")}, 2}, 16},
							alSym("n"),
							alSym("r"),
							alSym("d"),
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_keccak_squeeze",
							[]any{alSym("ptr->i64"), alSym("st")},
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
							alSym("o"),
							alSym("r"),
						},
						[]any{alSym("memset"), alSym("st"), []any{alSym("trunc"), alSym("i8"), 0}, 200},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// 4-way Keccak core over four interleaved 200-byte states (lane i of state j at byte 32 i + 8 j): the lazily probed
// AVX2 leaf `rt_keccak4x_hw` (x86-64, unless ALIEN_NO_HW_PQC=1), else four portable scalar permutations.
// local
func xaAirRtW1dKeccak4Sw() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_pqc_hw_flags",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_pqc_hw_flags"}}},
					},
					[]any{alSym("f"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 0}},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("f"), 0}, []any{alSym("ret"), alSym("f")}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("v"), alSym("i64"), []any{alSym("call"), "rt_pqc_hw_probe", 0}}},
					[]any{alSym("store"), alSym("i64"), alSym("p"), 0, alSym("v")},
					[]any{alSym("ret"), alSym("v")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_keccak_p4",
			[]any{[]any{alSym("stp"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 200}},
					[]any{alSym("st"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("stp")}},
					[]any{alSym("done"), alSym("i64"), 0},
					[]any{alSym("j"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1d_pqc_hw_flags"}, 2}, 0},
					[]any{
						alSym("set!"),
						alSym("done"),
						[]any{
							alSym("call"),
							"rt_keccak4x_hw",
							alSym("stp"),
							[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_keccak_rc"}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("done"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), 4},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("i"), alSym("i64"), 0}, []any{alSym("k"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), 25},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("tmp"),
										[]any{alSym("shl"), alSym("i"), 3},
										[]any{
											alSym("load"),
											alSym("i64"),
											alSym("st"),
											[]any{alSym("+"), []any{alSym("shl"), alSym("i"), 5}, []any{alSym("shl"), alSym("j"), 3}},
										},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
								[]any{alSym("call-void"), "rt_w1d_keccak_f1600_sw", []any{alSym("ptr->i64"), alSym("tmp")}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), 25},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("st"),
										[]any{alSym("+"), []any{alSym("shl"), alSym("k"), 5}, []any{alSym("shl"), alSym("j"), 3}},
										[]any{alSym("load"), alSym("i64"), alSym("tmp"), []any{alSym("shl"), alSym("k"), 3}},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
						},
						[]any{alSym("memset"), alSym("tmp"), []any{alSym("trunc"), alSym("i8"), 0}, 200},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_keccak_absorb4",
			[]any{
				[]any{alSym("stp"), alSym("i64")},
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("rate"), alSym("i64")},
				[]any{alSym("ds"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("st"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("stp")}},
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("pos"), alSym("i64"), 0},
					[]any{alSym("rem"), alSym("i64"), 0},
					[]any{alSym("j"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 800},
					[]any{alSym("store"), alSym("i64"), alSym("st"), alSym("i"), 0},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<="), []any{alSym("+"), alSym("pos"), alSym("rate")}, alSym("n")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("jb"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("jb"), 4},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("w"), alSym("i64"), 0},
									[]any{
										alSym("src"),
										alSym("i64"),
										[]any{
											alSym("+"),
											alSym("mp"),
											[]any{alSym("+"), []any{alSym("*"), alSym("jb"), alSym("n")}, alSym("pos")},
										},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("w"), alSym("rate")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("o"),
												alSym("i64"),
												[]any{alSym("+"), []any{alSym("shl"), alSym("w"), 2}, []any{alSym("shl"), alSym("jb"), 3}},
											},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("st"),
											alSym("o"),
											[]any{
												alSym("xor"),
												[]any{alSym("load"), alSym("i64"), alSym("st"), alSym("o")},
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("src"), alSym("w")}},
													0,
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("w"), []any{alSym("+"), alSym("w"), 8}},
								},
							},
							[]any{alSym("set!"), alSym("jb"), []any{alSym("+"), alSym("jb"), 1}},
						},
					},
					[]any{alSym("call-void"), "rt_w1d_keccak_p4", alSym("stp")},
					[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), alSym("rate")}},
				},
				[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("n"), alSym("pos")}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), 4},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{
								alSym("src"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("mp"),
									[]any{alSym("+"), []any{alSym("*"), alSym("j"), alSym("n")}, alSym("pos")},
								},
							},
							[]any{
								alSym("o1"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("+"),
										[]any{alSym("shl"), []any{alSym("shr"), alSym("rem"), 3}, 5},
										[]any{alSym("shl"), alSym("j"), 3},
									},
									[]any{alSym("and"), alSym("rem"), 7},
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), alSym("rem")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("o"),
										alSym("i64"),
										[]any{
											alSym("+"),
											[]any{
												alSym("+"),
												[]any{alSym("shl"), []any{alSym("shr"), alSym("k"), 3}, 5},
												[]any{alSym("shl"), alSym("j"), 3},
											},
											[]any{alSym("and"), alSym("k"), 7},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("st"),
									alSym("o"),
									[]any{
										alSym("trunc"),
										alSym("i8"),
										[]any{
											alSym("xor"),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("st"), alSym("o")}},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("src"), alSym("k")}},
													0,
												},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("st"),
							alSym("o1"),
							[]any{
								alSym("trunc"),
								alSym("i8"),
								[]any{
									alSym("xor"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("st"), alSym("o1")}},
									alSym("ds"),
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("rem"), []any{alSym("-"), alSym("rate"), 1}},
						[]any{alSym("!="), []any{alSym("and"), alSym("ds"), 128}, 0},
					},
					[]any{alSym("call-void"), "rt_w1d_keccak_p4", alSym("stp")},
				},
				[]any{alSym("set!"), alSym("j"), 0},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), 4},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("o2"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("+"),
										[]any{alSym("shl"), []any{alSym("shr"), []any{alSym("-"), alSym("rate"), 1}, 3}, 5},
										[]any{alSym("shl"), alSym("j"), 3},
									},
									7,
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("st"),
							alSym("o2"),
							[]any{
								alSym("trunc"),
								alSym("i8"),
								[]any{
									alSym("xor"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("st"), alSym("o2")}},
									128,
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
				[]any{alSym("call-void"), "rt_w1d_keccak_p4", alSym("stp")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_keccak_squeeze4",
			[]any{
				[]any{alSym("stp"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("outlen"), alSym("i64")},
				[]any{alSym("rate"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("st"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("stp")}},
					[]any{alSym("pos"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("pos"), alSym("outlen")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("k"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym(">"), []any{alSym("-"), alSym("outlen"), alSym("pos")}, alSym("rate")},
									alSym("rate"),
									[]any{alSym("-"), alSym("outlen"), alSym("pos")},
								},
							},
							[]any{alSym("j"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), 4},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("dp"),
										alSym("i64"),
										[]any{
											alSym("+"),
											alSym("op"),
											[]any{alSym("+"), []any{alSym("*"), alSym("j"), alSym("outlen")}, alSym("pos")},
										},
									},
									[]any{alSym("b"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<="), []any{alSym("+"), alSym("b"), 8}, alSym("k")},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dp"), alSym("b")}},
										0,
										[]any{
											alSym("load"),
											alSym("i64"),
											alSym("st"),
											[]any{alSym("+"), []any{alSym("shl"), alSym("b"), 2}, []any{alSym("shl"), alSym("j"), 3}},
										},
									},
									[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 8}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("b"), alSym("k")},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dp"), alSym("b")}},
										0,
										[]any{
											alSym("load"),
											alSym("i8"),
											alSym("st"),
											[]any{
												alSym("+"),
												[]any{
													alSym("+"),
													[]any{alSym("shl"), []any{alSym("shr"), alSym("b"), 3}, 5},
													[]any{alSym("shl"), alSym("j"), 3},
												},
												[]any{alSym("and"), alSym("b"), 7},
											},
										},
									},
									[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
						},
						[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), alSym("k")}},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("pos"), alSym("outlen")},
							[]any{alSym("call-void"), "rt_w1d_keccak_p4", alSym("stp")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_keccak_il4",
			[]any{
				[]any{alSym("il"), alSym("i64")},
				[]any{alSym("src"), alSym("i64")},
				[]any{alSym("dir"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ip"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("il")}},
					[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("src")}},
					[]any{alSym("j"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), 4},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("l"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("l"), 25},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("dir"), 0},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("ip"),
									[]any{alSym("+"), []any{alSym("shl"), alSym("l"), 5}, []any{alSym("shl"), alSym("j"), 3}},
									[]any{
										alSym("load"),
										alSym("i64"),
										alSym("sp"),
										[]any{alSym("+"), []any{alSym("*"), alSym("j"), 200}, []any{alSym("shl"), alSym("l"), 3}},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("sp"),
									[]any{alSym("+"), []any{alSym("*"), alSym("j"), 200}, []any{alSym("shl"), alSym("l"), 3}},
									[]any{
										alSym("load"),
										alSym("i64"),
										alSym("ip"),
										[]any{alSym("+"), []any{alSym("shl"), alSym("l"), 5}, []any{alSym("shl"), alSym("j"), 3}},
									},
								},
							},
							[]any{alSym("set!"), alSym("l"), []any{alSym("+"), alSym("l"), 1}},
						},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
			},
		},
	}
}

// 4-way Keccak builtin entrypoints: `bytes-keccak-f1600-4x` and `bytes-keccak-xof4x`.
// local
func xaAirRtW1dKeccak4Builtins() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_bytes_keccak_f1600_4x",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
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
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 2}},
							8,
						},
						800,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_keccak_bad"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("call-void"), "rt_w1d_sb_charge", 16},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", 800}},
						[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 800}},
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_keccak_il4",
						[]any{alSym("ptr->i64"), alSym("st")},
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
						0,
					},
					[]any{alSym("call-void"), "rt_w1d_keccak_p4", []any{alSym("ptr->i64"), alSym("st")}},
					[]any{
						alSym("call-void"),
						"rt_w1d_keccak_il4",
						[]any{alSym("ptr->i64"), alSym("st")},
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
						1,
					},
					[]any{alSym("memset"), alSym("st"), []any{alSym("trunc"), alSym("i8"), 0}, 800},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_keccak_xof4x",
			[]any{
				[]any{alSym("msg"), alSym("val")},
				[]any{alSym("rate"), alSym("val")},
				[]any{alSym("ds"), alSym("val")},
				[]any{alSym("outlen"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("msg")}},
					[]any{alSym("wr"), alSym("i64"), []any{alSym("val->i64"), alSym("rate")}},
					[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("ds")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("outlen")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("wm"), 7}, 2},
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
							alSym("or"),
							[]any{alSym("and"), alSym("wr"), 7},
							[]any{alSym("or"), []any{alSym("and"), alSym("wd"), 7}, []any{alSym("and"), alSym("wo"), 7}},
						},
						0,
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_num_val"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("r"), alSym("i64"), []any{alSym("sar"), alSym("wr"), 3}},
						[]any{alSym("d"), alSym("i64"), []any{alSym("sar"), alSym("wd"), 3}},
						[]any{alSym("o"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{
							alSym("n4"),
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
							[]any{alSym("=="), []any{alSym("call"), "rt_w1d_keccak_params_ok", alSym("r"), alSym("d")}, 0},
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("o"), 1073741824},
								[]any{alSym("!="), []any{alSym("and"), alSym("n4"), 3}, 0},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_keccak_bad"}},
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
								alSym("*"),
								16,
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("udiv"), []any{alSym("shr"), alSym("n4"), 2}, alSym("r")}, 2},
									[]any{alSym("udiv"), alSym("o"), alSym("r")},
								},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("out"),
								alSym("val"),
								[]any{alSym("call"), "rt_str_alloc", []any{alSym("+"), []any{alSym("shl"), alSym("o"), 2}, 800}},
							},
							[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 800}},
							[]any{
								alSym("op"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
							},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_keccak_absorb4",
							[]any{alSym("ptr->i64"), alSym("st")},
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("msg")}, 2}, 16},
							[]any{alSym("shr"), alSym("n4"), 2},
							alSym("r"),
							alSym("d"),
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_keccak_squeeze4",
							[]any{alSym("ptr->i64"), alSym("st")},
							alSym("op"),
							alSym("o"),
							alSym("r"),
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_keccak_il4",
							[]any{alSym("ptr->i64"), alSym("st")},
							[]any{alSym("+"), alSym("op"), []any{alSym("shl"), alSym("o"), 2}},
							1,
						},
						[]any{alSym("memset"), alSym("st"), []any{alSym("trunc"), alSym("i8"), 0}, 800},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// Complete Keccak routine list merged into `xa-air-rt-w1d-aead-routines`.
func xaAirRtW1dKeccakRoutines() any {
	return alCons(xaAirRtW1dKeccakF1600Routine(), xaAppendFast(
		xaAirRtW1dKeccakSpongeSw(),
		xaAppendFast(
			xaAirRtW1dKeccakBuiltins(),
			xaAppendFast(xaAirRtW1dKeccak4Sw(), xaAirRtW1dKeccak4Builtins()),
		),
	))
}

// FIPS 204 centered Montgomery twiddles 1753^BitRev8(i) * 2^32 mod q (index 0 unused), as in crypto_mldsa_ntt.
func xaAirRtW1dPqMldsaZetas() any {
	return []any{
		-4186625,
		25847,
		-2608894,
		-518909,
		237124,
		-777960,
		-876248,
		466468,
		1826347,
		2353451,
		-359251,
		-2091905,
		3119733,
		-2884855,
		3111497,
		2680103,
		2725464,
		1024112,
		-1079900,
		3585928,
		-549488,
		-1119584,
		2619752,
		-2108549,
		-2118186,
		-3859737,
		-1399561,
		-3277672,
		1757237,
		-19422,
		4010497,
		280005,
		2706023,
		95776,
		3077325,
		3530437,
		-1661693,
		-3592148,
		-2537516,
		3915439,
		-3861115,
		-3043716,
		3574422,
		-2867647,
		3539968,
		-300467,
		2348700,
		-539299,
		-1699267,
		-1643818,
		3505694,
		-3821735,
		3507263,
		-2140649,
		-1600420,
		3699596,
		811944,
		531354,
		954230,
		3881043,
		3900724,
		-2556880,
		2071892,
		-2797779,
		-3930395,
		-1528703,
		-3677745,
		-3041255,
		-1452451,
		3475950,
		2176455,
		-1585221,
		-1257611,
		1939314,
		-4083598,
		-1000202,
		-3190144,
		-3157330,
		-3632928,
		126922,
		3412210,
		-983419,
		2147896,
		2715295,
		-2967645,
		-3693493,
		-411027,
		-2477047,
		-671102,
		-1228525,
		-22981,
		-1308169,
		-381987,
		1349076,
		1852771,
		-1430430,
		-3343383,
		264944,
		508951,
		3097992,
		44288,
		-1100098,
		904516,
		3958618,
		-3724342,
		-8578,
		1653064,
		-3249728,
		2389356,
		-210977,
		759969,
		-1316856,
		189548,
		-3553272,
		3159746,
		-1851402,
		-2409325,
		-177440,
		1315589,
		1341330,
		1285669,
		-1584928,
		-812732,
		-1439742,
		-3019102,
		-3881060,
		-3628969,
		3839961,
		2091667,
		3407706,
		2316500,
		3817976,
		-3342478,
		2244091,
		-2446433,
		-3562462,
		266997,
		2434439,
		-1235728,
		3513181,
		-3520352,
		-3759364,
		-1197226,
		-3193378,
		900702,
		1859098,
		909542,
		819034,
		495491,
		-1613174,
		-43260,
		-522500,
		-655327,
		-3122442,
		2031748,
		3207046,
		-3556995,
		-525098,
		-768622,
		-3595838,
		342297,
		286988,
		-2437823,
		4108315,
		3437287,
		-3342277,
		1735879,
		203044,
		2842341,
		2691481,
		-2590150,
		1265009,
		4055324,
		1247620,
		2486353,
		1595974,
		-3767016,
		1250494,
		2635921,
		-3548272,
		-2994039,
		1869119,
		1903435,
		-1050970,
		-1333058,
		1237275,
		-3318210,
		-1430225,
		-451100,
		1312455,
		3306115,
		-1962642,
		-1279661,
		1917081,
		-2546312,
		-1374803,
		1500165,
		777191,
		2235880,
		3406031,
		-542412,
		-2831860,
		-1671176,
		-1846953,
		-2584293,
		-3724270,
		594136,
		-3776993,
		-2013608,
		2432395,
		2454455,
		-164721,
		1957272,
		3369112,
		185531,
		-1207385,
		-3183426,
		162844,
		1616392,
		3014001,
		810149,
		1652634,
		-3694233,
		-1799107,
		-3038916,
		3523897,
		3866901,
		269760,
		2213111,
		-975884,
		1717735,
		472078,
		-426683,
		1723600,
		-1803090,
		1910376,
		-1667432,
		-1104333,
		-260646,
		-3833893,
		-2939036,
		-2235985,
		-420899,
		-2286327,
		183443,
		-976891,
		1612842,
		-3545687,
		-554416,
		3919660,
		-48306,
		-1362209,
		3937738,
		1400424,
		-846154,
		1976782,
	}
}

// FIPS 203 centered Montgomery twiddles 17^BitRev7(i) * 2^16 mod q, as in crypto_mlkem_ntt.
func xaAirRtW1dPqMlkemZetas() any {
	return []any{
		-1044,
		-758,
		-359,
		-1517,
		1493,
		1422,
		287,
		202,
		-171,
		622,
		1577,
		182,
		962,
		-1202,
		-1474,
		1468,
		573,
		-1325,
		264,
		383,
		-829,
		1458,
		-1602,
		-130,
		-681,
		1017,
		732,
		608,
		-1542,
		411,
		-205,
		-1571,
		1223,
		652,
		-552,
		1015,
		-1293,
		1491,
		-282,
		-1544,
		516,
		-8,
		-320,
		-666,
		-1618,
		-1162,
		126,
		1469,
		-853,
		-90,
		-271,
		830,
		107,
		-1421,
		-247,
		-951,
		-398,
		961,
		-1508,
		-725,
		448,
		-1065,
		677,
		-1275,
		-1103,
		430,
		555,
		843,
		-1251,
		871,
		1550,
		105,
		422,
		587,
		177,
		-235,
		-291,
		-460,
		1574,
		1653,
		-246,
		778,
		1159,
		-147,
		-777,
		1483,
		-602,
		1119,
		-1590,
		644,
		-872,
		349,
		418,
		329,
		-156,
		-75,
		817,
		1097,
		603,
		610,
		1322,
		-1285,
		-1465,
		384,
		-1215,
		-136,
		1218,
		-1335,
		-874,
		220,
		-1187,
		-1659,
		-1185,
		-1530,
		-1278,
		794,
		-1510,
		-854,
		-870,
		478,
		-108,
		-308,
		996,
		991,
		958,
		-1460,
		1522,
		1628,
	}
}

// Little-endian i32 bytes of the signed integers xs, appended to the reversed byte list acc.
func xaAirRtW1dPqI32Bytes(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirRtW1dPqI32Bytes(
			alTail(xs),
			xaAirRtW1dKkU32Rev(
				func() any { if (alHead(xs) < 0) { return (alHead(xs) + 4294967296) }; return alHead(xs) }(),
				acc,
			),
		)
	}
}

// The four twiddles (z0, z1, z2, z3) of one AVX2 small-step vector, appended reversed to acc.
func xaAirRtW1dPqAux4(z0 any, z1 any, z2 any, z3 any, acc any) any {
	return alCons(z3, alCons(z2, alCons(z1, alCons(z0, acc))))
}

// Signed twiddle s * zs[k] of the table zs.
func xaAirRtW1dPqZs(zs any, k any, s any) any {
	return (s * nth(k, zs))
}

// One 32-vector AVX2 small-step twiddle table (reversed onto acc): kind 0 = step 2 forward ([k k k+1 k+1] with
// k = 64 + 2m), 1 = step 1 forward ([k k+2 k+1 k+3], k = 128 + 4m), 2 = step 1 inverse ([k k-2 k-1 k-3], k = 255 - 4m),
// 3 = step 2 inverse ([k k k-1 k-1], k = 127 - 2m); s is the sign applied to every twiddle.
func xaAirRtW1dPqAuxTbl(zs any, kind any, s any, m any, acc any) any {
	if (m >= 32) {
		return acc
	} else {
		return xaAirRtW1dPqAuxTbl(
			zs,
			kind,
			s,
			(m + 1),
			func() any {
				if (kind == 0) {
					k := (64 + (2 * m))
					return xaAirRtW1dPqAux4(
						xaAirRtW1dPqZs(zs, k, s),
						xaAirRtW1dPqZs(zs, k, s),
						xaAirRtW1dPqZs(zs, (k + 1), s),
						xaAirRtW1dPqZs(zs, (k + 1), s),
						acc,
					)
				} else if (kind == 1) {
					k := (128 + (4 * m))
					return xaAirRtW1dPqAux4(
						xaAirRtW1dPqZs(zs, k, s),
						xaAirRtW1dPqZs(zs, (k + 2), s),
						xaAirRtW1dPqZs(zs, (k + 1), s),
						xaAirRtW1dPqZs(zs, (k + 3), s),
						acc,
					)
				} else if (kind == 2) {
					k := (255 - (4 * m))
					return xaAirRtW1dPqAux4(
						xaAirRtW1dPqZs(zs, k, s),
						xaAirRtW1dPqZs(zs, (k - 2), s),
						xaAirRtW1dPqZs(zs, (k - 1), s),
						xaAirRtW1dPqZs(zs, (k - 3), s),
						acc,
					)
				} else {
					k := (127 - (2 * m))
					return xaAirRtW1dPqAux4(
						xaAirRtW1dPqZs(zs, k, s),
						xaAirRtW1dPqZs(zs, k, s),
						xaAirRtW1dPqZs(zs, (k - 1), s),
						xaAirRtW1dPqZs(zs, (k - 1), s),
						acc,
					)
				}
			}(),
		)
	}
}

// The six 512-byte AVX2 small-step twiddle tables of `rt_ntt_avx2`, as i32 values in order: ML-DSA forward step 2
// and step 1, ML-DSA inverse step 1 and step 2 (negated twiddles), ML-KEM forward step 2 and inverse step 2.
func xaAirRtW1dPqAuxVals() any {
	d := xaAirRtW1dPqMldsaZetas()
	k := xaAirRtW1dPqMlkemZetas()
	__th_1 := nil
	__th_2 := xaAirRtW1dPqAuxTbl(d, 0, 1, 0, __th_1)
	__th_3 := xaAirRtW1dPqAuxTbl(d, 1, 1, 0, __th_2)
	__th_4 := xaAirRtW1dPqAuxTbl(d, 2, -1, 0, __th_3)
	__th_5 := xaAirRtW1dPqAuxTbl(d, 3, -1, 0, __th_4)
	__th_6 := xaAirRtW1dPqAuxTbl(k, 0, 1, 0, __th_5)
	__th_7 := xaAirRtW1dPqAuxTbl(k, 3, 1, 0, __th_6)
	return reverse(__th_7)
}

// The AVX2 ML-KEM BaseCaseMultiply twiddles (reversed onto acc): for each 4-coefficient vector v (pairs 2v, 2v + 1)
// the lanes [z 0 -z 0] with z = zetas[64 + v].
func xaAirRtW1dPqMulZetas(zs any, v any, acc any) any {
	if (v >= 64) {
		return acc
	} else {
		return xaAirRtW1dPqMulZetas(
			zs,
			(v + 1),
			xaAirRtW1dPqAux4(nth((64 + v), zs), 0, (0 - nth((64 + v), zs)), 0, acc),
		)
	}
}

// NTT data: both twiddle tables and the AVX2 small-step tables as little-endian i32 slots, and the error string.
func xaAirRtW1dPqData() any {
	return []any{
		[]any{
			alSym("data"),
			"rt_d_mldsa_zeta",
			"raw",
			xaAirRtW1dPqI32Bytes(xaAirRtW1dPqMldsaZetas(), nil),
		},
		[]any{
			alSym("data"),
			"rt_d_mlkem_zeta",
			"raw",
			xaAirRtW1dPqI32Bytes(xaAirRtW1dPqMlkemZetas(), nil),
		},
		[]any{alSym("data"), "rt_d_pq_ntt_aux", "raw", xaAirRtW1dPqI32Bytes(xaAirRtW1dPqAuxVals(), nil)},
		[]any{
			alSym("data"),
			"rt_d_pq_mul_zeta",
			"raw",
			xaAirRtW1dPqI32Bytes(reverse(xaAirRtW1dPqMulZetas(xaAirRtW1dPqMlkemZetas(), 0, nil)), nil),
		},
		[]any{
			alSym("data"),
			"rt_d_pq_ntt_bad",
			"string",
			"i64-vec-ntt: invalid mode, offset or polynomial count\n",
		},
		[]any{
			alSym("data"),
			"rt_d_pq_mul_bad",
			"string",
			"i64-vec-pqmul: invalid spec or polynomial index\n",
		},
	}
}

// Portable constant-time transforms over one 256-coefficient polynomial of raw i64 lanes at vp. Every loop bound,
// index and twiddle depends only on public layer counters; the arithmetic is the exact sequence of the matching
// crypto_mldsa_ntt / crypto_mlkem_ntt functions, so the results are bit-identical.
// local
func xaAirRtW1dPqNttSw() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_mldsa_ntt",
			[]any{[]any{alSym("vp"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("vp")}},
					[]any{
						alSym("zt"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_mldsa_zeta"}}},
					},
					[]any{alSym("k"), alSym("i64"), 1},
					[]any{alSym("step"), alSym("i64"), 128},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("step"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("start"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("start"), 256},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("z"),
										alSym("i64"),
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i32"), alSym("zt"), []any{alSym("shl"), alSym("k"), 2}},
										},
									},
									[]any{alSym("j"), alSym("i64"), alSym("start")},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), []any{alSym("+"), alSym("start"), alSym("step")}},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("a"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), alSym("p"), []any{alSym("shl"), alSym("j"), 3}},
											},
											[]any{
												alSym("x"),
												alSym("i64"),
												[]any{
													alSym("*"),
													alSym("z"),
													[]any{
														alSym("load"),
														alSym("i64"),
														alSym("p"),
														[]any{alSym("shl"), []any{alSym("+"), alSym("j"), alSym("step")}, 3},
													},
												},
											},
											[]any{
												alSym("t0"),
												alSym("i64"),
												[]any{
													alSym("sext"),
													alSym("i64"),
													[]any{
														alSym("trunc"),
														alSym("i32"),
														[]any{
															alSym("*"),
															[]any{alSym("sext"), alSym("i64"), []any{alSym("trunc"), alSym("i32"), alSym("x")}},
															58728449,
														},
													},
												},
											},
											[]any{
												alSym("b"),
												alSym("i64"),
												[]any{alSym("sar"), []any{alSym("-"), alSym("x"), []any{alSym("*"), alSym("t0"), 8380417}}, 32},
											},
											[]any{alSym("s"), alSym("i64"), []any{alSym("+"), alSym("a"), alSym("b")}},
											[]any{alSym("d"), alSym("i64"), []any{alSym("-"), alSym("a"), alSym("b")}},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("p"),
											[]any{alSym("shl"), alSym("j"), 3},
											[]any{
												alSym("-"),
												alSym("s"),
												[]any{alSym("*"), []any{alSym("sar"), []any{alSym("+"), alSym("s"), 4194304}, 23}, 8380417},
											},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("p"),
											[]any{alSym("shl"), []any{alSym("+"), alSym("j"), alSym("step")}, 3},
											[]any{
												alSym("-"),
												alSym("d"),
												[]any{alSym("*"), []any{alSym("sar"), []any{alSym("+"), alSym("d"), 4194304}, 23}, 8380417},
											},
										},
									},
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
								},
							},
							[]any{
								alSym("set!"),
								alSym("start"),
								[]any{alSym("+"), alSym("start"), []any{alSym("shl"), alSym("step"), 1}},
							},
						},
					},
					[]any{alSym("set!"), alSym("step"), []any{alSym("shr"), alSym("step"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_mldsa_invntt",
			[]any{[]any{alSym("vp"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("vp")}},
					[]any{
						alSym("zt"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_mldsa_zeta"}}},
					},
					[]any{alSym("k0"), alSym("i64"), 255},
					[]any{alSym("step"), alSym("i64"), 1},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("step"), 256},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("start"), alSym("i64"), 0}, []any{alSym("k"), alSym("i64"), alSym("k0")}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("start"), 256},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("z"),
										alSym("i64"),
										[]any{
											alSym("-"),
											0,
											[]any{
												alSym("sext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i32"), alSym("zt"), []any{alSym("shl"), alSym("k"), 2}},
											},
										},
									},
									[]any{alSym("j"), alSym("i64"), alSym("start")},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), []any{alSym("+"), alSym("start"), alSym("step")}},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("a"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), alSym("p"), []any{alSym("shl"), alSym("j"), 3}},
											},
											[]any{
												alSym("b"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i64"),
													alSym("p"),
													[]any{alSym("shl"), []any{alSym("+"), alSym("j"), alSym("step")}, 3},
												},
											},
											[]any{alSym("s"), alSym("i64"), []any{alSym("+"), alSym("a"), alSym("b")}},
											[]any{
												alSym("x"),
												alSym("i64"),
												[]any{alSym("*"), alSym("z"), []any{alSym("-"), alSym("a"), alSym("b")}},
											},
											[]any{
												alSym("t0"),
												alSym("i64"),
												[]any{
													alSym("sext"),
													alSym("i64"),
													[]any{
														alSym("trunc"),
														alSym("i32"),
														[]any{
															alSym("*"),
															[]any{alSym("sext"), alSym("i64"), []any{alSym("trunc"), alSym("i32"), alSym("x")}},
															58728449,
														},
													},
												},
											},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("p"),
											[]any{alSym("shl"), alSym("j"), 3},
											[]any{
												alSym("-"),
												alSym("s"),
												[]any{alSym("*"), []any{alSym("sar"), []any{alSym("+"), alSym("s"), 4194304}, 23}, 8380417},
											},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("p"),
											[]any{alSym("shl"), []any{alSym("+"), alSym("j"), alSym("step")}, 3},
											[]any{alSym("sar"), []any{alSym("-"), alSym("x"), []any{alSym("*"), alSym("t0"), 8380417}}, 32},
										},
									},
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
								},
							},
							[]any{
								alSym("set!"),
								alSym("start"),
								[]any{alSym("+"), alSym("start"), []any{alSym("shl"), alSym("step"), 1}},
							},
						},
					},
					[]any{alSym("set!"), alSym("k0"), []any{alSym("shr"), alSym("k0"), 1}},
					[]any{alSym("set!"), alSym("step"), []any{alSym("shl"), alSym("step"), 1}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 256},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("x"),
								alSym("i64"),
								[]any{
									alSym("*"),
									[]any{alSym("load"), alSym("i64"), alSym("p"), []any{alSym("shl"), alSym("i"), 3}},
									41978,
								},
							},
							[]any{
								alSym("t0"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{
											alSym("*"),
											[]any{alSym("sext"), alSym("i64"), []any{alSym("trunc"), alSym("i32"), alSym("x")}},
											58728449,
										},
									},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("p"),
							[]any{alSym("shl"), alSym("i"), 3},
							[]any{alSym("sar"), []any{alSym("-"), alSym("x"), []any{alSym("*"), alSym("t0"), 8380417}}, 32},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_mlkem_ntt",
			[]any{[]any{alSym("vp"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("vp")}},
					[]any{
						alSym("zt"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_mlkem_zeta"}}},
					},
					[]any{alSym("k"), alSym("i64"), 1},
					[]any{alSym("step"), alSym("i64"), 128},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("step"), 1},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("start"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("start"), 256},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("z"),
										alSym("i64"),
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i32"), alSym("zt"), []any{alSym("shl"), alSym("k"), 2}},
										},
									},
									[]any{alSym("j"), alSym("i64"), alSym("start")},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), []any{alSym("+"), alSym("start"), alSym("step")}},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("a"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), alSym("p"), []any{alSym("shl"), alSym("j"), 3}},
											},
											[]any{
												alSym("x"),
												alSym("i64"),
												[]any{
													alSym("*"),
													alSym("z"),
													[]any{
														alSym("load"),
														alSym("i64"),
														alSym("p"),
														[]any{alSym("shl"), []any{alSym("+"), alSym("j"), alSym("step")}, 3},
													},
												},
											},
											[]any{
												alSym("tt"),
												alSym("i64"),
												[]any{
													alSym("sar"),
													[]any{
														alSym("-"),
														alSym("x"),
														[]any{
															alSym("*"),
															[]any{
																alSym("sext"),
																alSym("i64"),
																[]any{alSym("trunc"), alSym("i16"), []any{alSym("*"), alSym("x"), 62209}},
															},
															3329,
														},
													},
													16,
												},
											},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("p"),
											[]any{alSym("shl"), alSym("j"), 3},
											[]any{alSym("+"), alSym("a"), alSym("tt")},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("p"),
											[]any{alSym("shl"), []any{alSym("+"), alSym("j"), alSym("step")}, 3},
											[]any{alSym("-"), alSym("a"), alSym("tt")},
										},
									},
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
								},
							},
							[]any{
								alSym("set!"),
								alSym("start"),
								[]any{alSym("+"), alSym("start"), []any{alSym("shl"), alSym("step"), 1}},
							},
						},
					},
					[]any{alSym("set!"), alSym("step"), []any{alSym("shr"), alSym("step"), 1}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 256},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("x"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), alSym("p"), []any{alSym("shl"), alSym("i"), 3}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("p"),
							[]any{alSym("shl"), alSym("i"), 3},
							[]any{
								alSym("-"),
								alSym("x"),
								[]any{
									alSym("*"),
									[]any{alSym("sar"), []any{alSym("+"), []any{alSym("*"), alSym("x"), 20159}, 33554432}, 26},
									3329,
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_mlkem_invntt",
			[]any{[]any{alSym("vp"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("vp")}},
					[]any{
						alSym("zt"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_mlkem_zeta"}}},
					},
					[]any{alSym("k0"), alSym("i64"), 127},
					[]any{alSym("step"), alSym("i64"), 2},
					[]any{alSym("j"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("step"), 128},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("start"), alSym("i64"), 0},
							[]any{alSym("k"), alSym("i64"), alSym("k0")},
							[]any{
								alSym("red"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("step"), 8}, []any{alSym("=="), alSym("step"), 32}},
									1,
									0,
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("start"), 256},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("z"),
										alSym("i64"),
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i32"), alSym("zt"), []any{alSym("shl"), alSym("k"), 2}},
										},
									},
									[]any{alSym("jj"), alSym("i64"), alSym("start")},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("jj"), []any{alSym("+"), alSym("start"), alSym("step")}},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("a"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), alSym("p"), []any{alSym("shl"), alSym("jj"), 3}},
											},
											[]any{
												alSym("b"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i64"),
													alSym("p"),
													[]any{alSym("shl"), []any{alSym("+"), alSym("jj"), alSym("step")}, 3},
												},
											},
											[]any{alSym("s"), alSym("i64"), []any{alSym("+"), alSym("a"), alSym("b")}},
											[]any{
												alSym("x"),
												alSym("i64"),
												[]any{alSym("*"), alSym("z"), []any{alSym("-"), alSym("b"), alSym("a")}},
											},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("p"),
											[]any{alSym("shl"), alSym("jj"), 3},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("red"), 0},
												alSym("s"),
												[]any{
													alSym("-"),
													alSym("s"),
													[]any{
														alSym("*"),
														[]any{alSym("sar"), []any{alSym("+"), []any{alSym("*"), alSym("s"), 20159}, 33554432}, 26},
														3329,
													},
												},
											},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("p"),
											[]any{alSym("shl"), []any{alSym("+"), alSym("jj"), alSym("step")}, 3},
											[]any{
												alSym("sar"),
												[]any{
													alSym("-"),
													alSym("x"),
													[]any{
														alSym("*"),
														[]any{
															alSym("sext"),
															alSym("i64"),
															[]any{alSym("trunc"), alSym("i16"), []any{alSym("*"), alSym("x"), 62209}},
														},
														3329,
													},
												},
												16,
											},
										},
									},
									[]any{alSym("set!"), alSym("jj"), []any{alSym("+"), alSym("jj"), 1}},
								},
							},
							[]any{
								alSym("set!"),
								alSym("start"),
								[]any{alSym("+"), alSym("start"), []any{alSym("shl"), alSym("step"), 1}},
							},
						},
					},
					[]any{alSym("set!"), alSym("k0"), []any{alSym("shr"), alSym("k0"), 1}},
					[]any{alSym("set!"), alSym("step"), []any{alSym("shl"), alSym("step"), 1}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), 128},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("a"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), alSym("p"), []any{alSym("shl"), alSym("j"), 3}},
							},
							[]any{
								alSym("b"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									alSym("p"),
									[]any{alSym("shl"), []any{alSym("+"), alSym("j"), 128}, 3},
								},
							},
							[]any{
								alSym("x"),
								alSym("i64"),
								[]any{alSym("*"), 1441, []any{alSym("+"), alSym("a"), alSym("b")}},
							},
							[]any{
								alSym("y"),
								alSym("i64"),
								[]any{alSym("*"), 1397, []any{alSym("-"), alSym("b"), alSym("a")}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("p"),
							[]any{alSym("shl"), alSym("j"), 3},
							[]any{
								alSym("sar"),
								[]any{
									alSym("-"),
									alSym("x"),
									[]any{
										alSym("*"),
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("trunc"), alSym("i16"), []any{alSym("*"), alSym("x"), 62209}},
										},
										3329,
									},
								},
								16,
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("p"),
							[]any{alSym("shl"), []any{alSym("+"), alSym("j"), 128}, 3},
							[]any{
								alSym("sar"),
								[]any{
									alSym("-"),
									alSym("y"),
									[]any{
										alSym("*"),
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{alSym("trunc"), alSym("i16"), []any{alSym("*"), alSym("y"), 62209}},
										},
										3329,
									},
								},
								16,
							},
						},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
			},
		},
	}
}

// AVX2 NTT dispatch: the leaf's exact 32-bit lane arithmetic matches the scalar routines bit for bit while every input
// lane x satisfies -2^b <= x < 2^b (b = 30, 29, 15, 13 for modes 0..3; valid FIPS 203 / 204 operands always do). The
// leaf checks that range itself (OR-accumulated over all lanes, one branch on the aggregate) and returns 0 untouched
// otherwise; its outputs are sign-extended in-range lanes, so they need no fixnum normalization.
// local
func xaAirRtW1dPqNttHw() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_pq_ntt_run",
			[]any{
				[]any{alSym("vp"), alSym("i64")},
				[]any{alSym("mode"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{
						alSym("hw"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("call"), "rt_w1d_pqc_hw_flags"}, 2},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("q"),
								alSym("i64"),
								[]any{alSym("+"), alSym("vp"), []any{alSym("shl"), alSym("i"), 11}},
							},
							[]any{alSym("done"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("hw"), 0},
							[]any{
								alSym("set!"),
								alSym("done"),
								[]any{alSym("call"), "rt_w1d_pq_ntt_hw", alSym("q"), alSym("mode")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("done"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("q")}},
									[]any{alSym("j"), alSym("i64"), 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("mode"), 0},
									[]any{alSym("call-void"), "rt_w1d_mldsa_ntt", alSym("q")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("mode"), 1},
									[]any{alSym("call-void"), "rt_w1d_mldsa_invntt", alSym("q")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("mode"), 2},
									[]any{alSym("call-void"), "rt_w1d_mlkem_ntt", alSym("q")},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("mode"), 3},
									[]any{alSym("call-void"), "rt_w1d_mlkem_invntt", alSym("q")},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("j"), 256},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("p"),
										[]any{alSym("shl"), alSym("j"), 3},
										[]any{
											alSym("sar"),
											[]any{
												alSym("shl"),
												[]any{alSym("load"), alSym("i64"), alSym("p"), []any{alSym("shl"), alSym("j"), 3}},
												3,
											},
											3,
										},
									},
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_pq_ntt_hw",
			[]any{[]any{alSym("q"), alSym("i64")}, []any{alSym("mode"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("call"),
					"rt_ntt_avx2",
					alSym("q"),
					alSym("mode"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("mode"), 2},
						[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_mldsa_zeta"}},
						[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_mlkem_zeta"}},
					},
					[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_pq_ntt_aux"}},
				},
			},
		},
	}
}

// `i64-vec-ntt` entrypoints: argument checks, the copying `rt_b_` form and the in-place `rt_fbip_` form.
// local
func xaAirRtW1dPqNttBuiltins() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_pq_ntt_chk",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("mode"), alSym("val")},
				[]any{alSym("o"), alSym("val")},
				[]any{alSym("n"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
					[]any{alSym("wm"), alSym("i64"), []any{alSym("val->i64"), alSym("mode")}},
					[]any{alSym("wo"), alSym("i64"), []any{alSym("val->i64"), alSym("o")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("n")}},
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
							136,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_i64v", alSym("wv")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("or"), alSym("wm"), []any{alSym("or"), alSym("wo"), alSym("wn")}},
							7,
						},
						0,
					},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_num"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("m"), alSym("i64"), []any{alSym("sar"), alSym("wm"), 3}},
						[]any{alSym("off"), alSym("i64"), []any{alSym("sar"), alSym("wo"), 3}},
						[]any{alSym("cnt"), alSym("i64"), []any{alSym("sar"), alSym("wn"), 3}},
						[]any{
							alSym("len"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("m"), 3},
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("off"), alSym("len")},
								[]any{
									alSym("u>"),
									alSym("cnt"),
									[]any{alSym("shr"), []any{alSym("-"), alSym("len"), alSym("off")}, 8},
								},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_pq_ntt_bad"}},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_i64v_inplace",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wv")}, -5},
								248,
							},
							136,
						},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("call"), "rt_w1d_vec_writable", []any{alSym("-"), alSym("wv"), 5}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i64_vec_ntt",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("mode"), alSym("val")},
				[]any{alSym("o"), alSym("val")},
				[]any{alSym("n"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("call"), "rt_w1d_pq_ntt_chk", alSym("v"), alSym("mode"), alSym("o"), alSym("n")},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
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
						[]any{alSym("shl"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("n")}, 3}, 5},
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
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("v")}},
							3,
						},
					},
					[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("cnt"), 3}}},
					[]any{alSym("pc"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("pc")},
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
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
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
							0,
						},
						-5,
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_pq_ntt_run",
					[]any{
						alSym("+"),
						[]any{alSym("+"), alSym("pc"), 16},
						[]any{alSym("shl"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("o")}, 3}, 3},
					},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("mode")}, 3},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("n")}, 3},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("pc"), 5}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_i64_vec_ntt",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("mode"), alSym("val")},
				[]any{alSym("o"), alSym("val")},
				[]any{alSym("n"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_i64v_inplace", alSym("v")}, 0},
				[]any{alSym("tailcall"), "rt_b_i64_vec_ntt", alSym("v"), alSym("mode"), alSym("o"), alSym("n")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("call"), "rt_w1d_pq_ntt_chk", alSym("v"), alSym("mode"), alSym("o"), alSym("n")},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("call-void"),
				"rt_w1d_pq_ntt_run",
				[]any{
					alSym("+"),
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("v")}, 11},
					[]any{alSym("shl"), []any{alSym("sar"), []any{alSym("val->i64"), alSym("o")}, 3}, 3},
				},
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("mode")}, 3},
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("n")}, 3},
			},
			[]any{alSym("ret"), alSym("v")},
		},
	}
}

// NTT-domain products (`i64-vec-pqmul`): every i64 product and sum is wrapped to 61 bits (sar (shl x 3) 3) before each
// shift, so the results equal the wrapping fixnum arithmetic of crypto_mldsa_ntt/product-at and the deferred
// BaseCaseMultiply of crypto_mlkem_ntt/basemul-acc-at bit for bit on every input; loop bounds, offsets and twiddles
// are public.
// local
func xaAirRtW1dPqmulSw() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_pqmul_dsa",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("acc"), alSym("i64")},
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
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 2048},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("p"),
								alSym("i64"),
								[]any{
									alSym("*"),
									[]any{alSym("load"), alSym("i64"), alSym("a"), alSym("i")},
									[]any{alSym("load"), alSym("i64"), alSym("b"), alSym("i")},
								},
							},
							[]any{
								alSym("s"),
								alSym("i64"),
								[]any{
									alSym("-"),
									[]any{alSym("xor"), []any{alSym("and"), alSym("p"), 4294967295}, 2147483648},
									2147483648,
								},
							},
							[]any{
								alSym("t0"),
								alSym("i64"),
								[]any{
									alSym("-"),
									[]any{
										alSym("xor"),
										[]any{alSym("and"), []any{alSym("*"), alSym("s"), 58728449}, 4294967295},
										2147483648,
									},
									2147483648,
								},
							},
							[]any{
								alSym("m"),
								alSym("i64"),
								[]any{
									alSym("sar"),
									[]any{
										alSym("sar"),
										[]any{alSym("shl"), []any{alSym("-"), alSym("p"), []any{alSym("*"), alSym("t0"), 8380417}}, 3},
										3,
									},
									32,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("acc"), 0},
							[]any{alSym("store"), alSym("i64"), alSym("d"), alSym("i"), alSym("m")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("x"),
										alSym("i64"),
										[]any{alSym("+"), alSym("m"), []any{alSym("load"), alSym("i64"), alSym("d"), alSym("i")}},
									},
									[]any{
										alSym("q"),
										alSym("i64"),
										[]any{
											alSym("sar"),
											[]any{alSym("sar"), []any{alSym("shl"), []any{alSym("+"), alSym("x"), 4194304}, 3}, 3},
											23,
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("d"),
									alSym("i"),
									[]any{
										alSym("sar"),
										[]any{alSym("shl"), []any{alSym("-"), alSym("x"), []any{alSym("*"), alSym("q"), 8380417}}, 3},
										3,
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_pqmul_kem",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("k"), alSym("i64")},
				[]any{alSym("asb"), alSym("i64")},
				[]any{alSym("zt"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("z"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("zt")}},
					[]any{alSym("p"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("p"), 128},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("zz"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										alSym("z"),
										[]any{alSym("shl"), []any{alSym("+"), 64, []any{alSym("shr"), alSym("p"), 1}}, 2},
									},
								},
							},
							[]any{
								alSym("zv"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("p"), 1}, 0},
									alSym("zz"),
									[]any{alSym("-"), 0, alSym("zz")},
								},
							},
							[]any{alSym("off"), alSym("i64"), []any{alSym("shl"), alSym("p"), 4}},
							[]any{alSym("s00"), alSym("i64"), 0},
							[]any{alSym("s11"), alSym("i64"), 0},
							[]any{alSym("s01"), alSym("i64"), 0},
							[]any{alSym("j"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), alSym("k")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("aj"),
										alSym("ptr"),
										[]any{
											alSym("i64->ptr"),
											[]any{
												alSym("+"),
												alSym("ap"),
												[]any{alSym("+"), []any{alSym("*"), alSym("j"), alSym("asb")}, alSym("off")},
											},
										},
									},
									[]any{
										alSym("bj"),
										alSym("ptr"),
										[]any{
											alSym("i64->ptr"),
											[]any{
												alSym("+"),
												alSym("bp"),
												[]any{alSym("+"), []any{alSym("shl"), alSym("j"), 11}, alSym("off")},
											},
										},
									},
									[]any{alSym("a0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("aj"), 0}},
									[]any{alSym("a1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("aj"), 8}},
									[]any{alSym("b0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bj"), 0}},
									[]any{alSym("b1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bj"), 8}},
								},
								[]any{
									alSym("set!"),
									alSym("s00"),
									[]any{alSym("+"), alSym("s00"), []any{alSym("*"), alSym("a0"), alSym("b0")}},
								},
								[]any{
									alSym("set!"),
									alSym("s11"),
									[]any{alSym("+"), alSym("s11"), []any{alSym("*"), alSym("a1"), alSym("b1")}},
								},
								[]any{
									alSym("set!"),
									alSym("s01"),
									[]any{
										alSym("+"),
										alSym("s01"),
										[]any{
											alSym("+"),
											[]any{alSym("*"), alSym("a0"), alSym("b1")},
											[]any{alSym("*"), alSym("a1"), alSym("b0")},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("x1"), alSym("i64"), []any{alSym("sar"), []any{alSym("shl"), alSym("s01"), 3}, 3}},
								[]any{
									alSym("t1"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{alSym("xor"), []any{alSym("and"), []any{alSym("*"), alSym("x1"), 62209}, 65535}, 32768},
										32768,
									},
								},
								[]any{alSym("y"), alSym("i64"), []any{alSym("sar"), []any{alSym("shl"), alSym("s11"), 3}, 3}},
								[]any{
									alSym("ty"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{alSym("xor"), []any{alSym("and"), []any{alSym("*"), alSym("y"), 62209}, 65535}, 32768},
										32768,
									},
								},
								[]any{
									alSym("my"),
									alSym("i64"),
									[]any{
										alSym("sar"),
										[]any{
											alSym("sar"),
											[]any{alSym("shl"), []any{alSym("-"), alSym("y"), []any{alSym("*"), alSym("ty"), 3329}}, 3},
											3,
										},
										16,
									},
								},
								[]any{
									alSym("x0"),
									alSym("i64"),
									[]any{
										alSym("sar"),
										[]any{
											alSym("shl"),
											[]any{alSym("+"), alSym("s00"), []any{alSym("*"), alSym("my"), alSym("zv")}},
											3,
										},
										3,
									},
								},
								[]any{
									alSym("t0"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{alSym("xor"), []any{alSym("and"), []any{alSym("*"), alSym("x0"), 62209}, 65535}, 32768},
										32768,
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("d"),
								alSym("off"),
								[]any{
									alSym("sar"),
									[]any{
										alSym("sar"),
										[]any{alSym("shl"), []any{alSym("-"), alSym("x0"), []any{alSym("*"), alSym("t0"), 3329}}, 3},
										3,
									},
									16,
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("d"),
								[]any{alSym("+"), alSym("off"), 8},
								[]any{
									alSym("sar"),
									[]any{
										alSym("sar"),
										[]any{alSym("shl"), []any{alSym("-"), alSym("x1"), []any{alSym("*"), alSym("t1"), 3329}}, 3},
										3,
									},
									16,
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_pqmul_run",
			[]any{
				[]any{alSym("dl"), alSym("i64")},
				[]any{alSym("al"), alSym("i64")},
				[]any{alSym("bl"), alSym("i64")},
				[]any{alSym("spec"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("mode"), alSym("i64"), []any{alSym("and"), alSym("spec"), 3}},
					[]any{alSym("k"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("spec"), 2}, 7}},
					[]any{
						alSym("asb"),
						alSym("i64"),
						[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("spec"), 21}, 255}, 11},
					},
					[]any{
						alSym("dp"),
						alSym("i64"),
						[]any{
							alSym("+"),
							alSym("dl"),
							[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("spec"), 5}, 255}, 11},
						},
					},
					[]any{
						alSym("ap"),
						alSym("i64"),
						[]any{
							alSym("+"),
							alSym("al"),
							[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("spec"), 13}, 255}, 11},
						},
					},
					[]any{
						alSym("bp"),
						alSym("i64"),
						[]any{
							alSym("+"),
							alSym("bl"),
							[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("spec"), 29}, 255}, 11},
						},
					},
					[]any{alSym("done"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_w1d_pqc_hw_flags"}, 2}, 0},
					[]any{
						alSym("set!"),
						alSym("done"),
						[]any{
							alSym("call"),
							"rt_pqmul_avx2",
							alSym("dp"),
							alSym("ap"),
							alSym("bp"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("mode"), 2},
								alSym("mode"),
								[]any{alSym("or"), 2, []any{alSym("shl"), alSym("k"), 2}},
							},
							alSym("asb"),
							[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_pq_mul_zeta"}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("done"), 0},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("mode"), 2},
						[]any{
							alSym("call-void"),
							"rt_w1d_pqmul_dsa",
							alSym("dp"),
							alSym("ap"),
							alSym("bp"),
							alSym("mode"),
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_pqmul_kem",
							alSym("dp"),
							alSym("ap"),
							alSym("bp"),
							alSym("k"),
							alSym("asb"),
							[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_mlkem_zeta"}},
						},
					},
				},
			},
		},
	}
}

// `i64-vec-pqmul` entrypoints: argument checks, the copying `rt_b_` form and the in-place `rt_fbip_` form.
// local
func xaAirRtW1dPqmulBuiltins() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_pqmul_chk",
			[]any{
				[]any{alSym("d"), alSym("val")},
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("spec"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wd"), alSym("i64"), []any{alSym("val->i64"), alSym("d")}},
					[]any{alSym("wa"), alSym("i64"), []any{alSym("val->i64"), alSym("a")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("b")}},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("spec")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wd"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wd")}, -5},
								248,
							},
							136,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_i64v", alSym("wd")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, -5},
								248,
							},
							136,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_i64v", alSym("wa")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wb"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, -5},
								248,
							},
							136,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_i64v", alSym("wb")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 0},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_not_num"}, []any{alSym("ret"), 0}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("sp"), alSym("i64"), []any{alSym("sar"), alSym("ws"), 3}},
						[]any{alSym("mode"), alSym("i64"), []any{alSym("and"), alSym("sp"), 3}},
						[]any{
							alSym("k"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("mode"), 2},
								1,
								[]any{alSym("and"), []any{alSym("shr"), alSym("sp"), 2}, 7},
							},
						},
						[]any{
							alSym("o"),
							alSym("i64"),
							[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("sp"), 5}, 255}, 8},
						},
						[]any{
							alSym("ao"),
							alSym("i64"),
							[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("sp"), 13}, 255}, 8},
						},
						[]any{
							alSym("as"),
							alSym("i64"),
							[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("sp"), 21}, 255}, 8},
						},
						[]any{
							alSym("bo"),
							alSym("i64"),
							[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("sp"), 29}, 255}, 8},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("sp"), 137438953471},
							[]any{alSym("or"), []any{alSym("=="), alSym("mode"), 3}, []any{alSym("=="), alSym("k"), 0}},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_pq_mul_bad"}},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("u>"),
								[]any{alSym("+"), alSym("o"), 256},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wd")}, 3},
							},
							[]any{
								alSym("or"),
								[]any{
									alSym("u>"),
									[]any{
										alSym("+"),
										alSym("ao"),
										[]any{alSym("+"), []any{alSym("*"), []any{alSym("-"), alSym("k"), 1}, alSym("as")}, 256},
									},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wa")}, 3},
								},
								[]any{
									alSym("u>"),
									[]any{alSym("+"), alSym("bo"), []any{alSym("shl"), alSym("k"), 8}},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wb")}, 3},
								},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_pq_mul_bad"}},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_i64_vec_pqmul",
			[]any{
				[]any{alSym("d"), alSym("val")},
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("spec"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("call"), "rt_w1d_pqmul_chk", alSym("d"), alSym("a"), alSym("b"), alSym("spec")},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("call-void"), "rt_w1d_sb_charge", 64},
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
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("d")}},
							3,
						},
					},
					[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("cnt"), 3}}},
					[]any{alSym("pc"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("pc")},
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("d")}, 5}},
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
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("d")}, 5}},
							0,
						},
						-5,
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_pqmul_run",
					[]any{alSym("+"), alSym("pc"), 16},
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("a")}, 11},
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("b")}, 11},
					[]any{alSym("sar"), []any{alSym("val->i64"), alSym("spec")}, 3},
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("pc"), 5}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_i64_vec_pqmul",
			[]any{
				[]any{alSym("d"), alSym("val")},
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("spec"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("call"), "rt_w1d_i64v_inplace", alSym("d")}, 0},
				[]any{
					alSym("tailcall"),
					"rt_b_i64_vec_pqmul",
					alSym("d"),
					alSym("a"),
					alSym("b"),
					alSym("spec"),
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("call"), "rt_w1d_pqmul_chk", alSym("d"), alSym("a"), alSym("b"), alSym("spec")},
					0,
				},
				[]any{alSym("ret"), []any{nil}},
			},
			[]any{
				alSym("call-void"),
				"rt_w1d_pqmul_run",
				[]any{alSym("+"), []any{alSym("val->i64"), alSym("d")}, 11},
				[]any{alSym("+"), []any{alSym("val->i64"), alSym("a")}, 11},
				[]any{alSym("+"), []any{alSym("val->i64"), alSym("b")}, 11},
				[]any{alSym("sar"), []any{alSym("val->i64"), alSym("spec")}, 3},
			},
			[]any{alSym("ret"), alSym("d")},
		},
	}
}

// Complete NTT and NTT-domain product routine list merged into `xa-air-rt-w1d-aead-routines`.
func xaAirRtW1dPqNttRoutines() any {
	return xaAppendFast(
		xaAirRtW1dPqNttSw(),
		xaAppendFast(
			xaAirRtW1dPqNttHw(),
			xaAppendFast(
				xaAirRtW1dPqNttBuiltins(),
				xaAppendFast(xaAirRtW1dPqmulSw(), xaAirRtW1dPqmulBuiltins()),
			),
		),
	)
}

// FIPS 180-4 SHA-512 round constants K[0..79] as (low32 high32) halves (Stage-0 never builds a 64-bit literal).
func xaAirRtW1dSha512KHalves() any {
	return []any{
		[]any{3609767458, 1116352408},
		[]any{602891725, 1899447441},
		[]any{3964484399, 3049323471},
		[]any{2173295548, 3921009573},
		[]any{4081628472, 961987163},
		[]any{3053834265, 1508970993},
		[]any{2937671579, 2453635748},
		[]any{3664609560, 2870763221},
		[]any{2734883394, 3624381080},
		[]any{1164996542, 310598401},
		[]any{1323610764, 607225278},
		[]any{3590304994, 1426881987},
		[]any{4068182383, 1925078388},
		[]any{991336113, 2162078206},
		[]any{633803317, 2614888103},
		[]any{3479774868, 3248222580},
		[]any{2666613458, 3835390401},
		[]any{944711139, 4022224774},
		[]any{2341262773, 264347078},
		[]any{2007800933, 604807628},
		[]any{1495990901, 770255983},
		[]any{1856431235, 1249150122},
		[]any{3175218132, 1555081692},
		[]any{2198950837, 1996064986},
		[]any{3999719339, 2554220882},
		[]any{766784016, 2821834349},
		[]any{2566594879, 2952996808},
		[]any{3203337956, 3210313671},
		[]any{1034457026, 3336571891},
		[]any{2466948901, 3584528711},
		[]any{3758326383, 113926993},
		[]any{168717936, 338241895},
		[]any{1188179964, 666307205},
		[]any{1546045734, 773529912},
		[]any{1522805485, 1294757372},
		[]any{2643833823, 1396182291},
		[]any{2343527390, 1695183700},
		[]any{1014477480, 1986661051},
		[]any{1206759142, 2177026350},
		[]any{344077627, 2456956037},
		[]any{1290863460, 2730485921},
		[]any{3158454273, 2820302411},
		[]any{3505952657, 3259730800},
		[]any{106217008, 3345764771},
		[]any{3606008344, 3516065817},
		[]any{1432725776, 3600352804},
		[]any{1467031594, 4094571909},
		[]any{851169720, 275423344},
		[]any{3100823752, 430227734},
		[]any{1363258195, 506948616},
		[]any{3750685593, 659060556},
		[]any{3785050280, 883997877},
		[]any{3318307427, 958139571},
		[]any{3812723403, 1322822218},
		[]any{2003034995, 1537002063},
		[]any{3602036899, 1747873779},
		[]any{1575990012, 1955562222},
		[]any{1125592928, 2024104815},
		[]any{2716904306, 2227730452},
		[]any{442776044, 2361852424},
		[]any{593698344, 2428436474},
		[]any{3733110249, 2756734187},
		[]any{2999351573, 3204031479},
		[]any{3815920427, 3329325298},
		[]any{3928383900, 3391569614},
		[]any{566280711, 3515267271},
		[]any{3454069534, 3940187606},
		[]any{4000239992, 4118630271},
		[]any{1914138554, 116418474},
		[]any{2731055270, 174292421},
		[]any{3203993006, 289380356},
		[]any{320620315, 460393269},
		[]any{587496836, 685471733},
		[]any{1086792851, 852142971},
		[]any{365543100, 1017036298},
		[]any{2618297676, 1126000580},
		[]any{3409855158, 1288033470},
		[]any{4234509866, 1501505948},
		[]any{987167468, 1607167915},
		[]any{1246189591, 1816402316},
	}
}

// SHA-512 initial hash value H(0) as (low32 high32) halves.
func xaAirRtW1dSha512IvHalves() any {
	return []any{
		[]any{4089235720, 1779033703},
		[]any{2227873595, 3144134277},
		[]any{4271175723, 1013904242},
		[]any{1595750129, 2773480762},
		[]any{2917565137, 1359893119},
		[]any{725511199, 2600822924},
		[]any{4215389547, 528734635},
		[]any{327033209, 1541459225},
	}
}

// SHA-384 initial hash value H(0) as (low32 high32) halves.
func xaAirRtW1dSha384IvHalves() any {
	return []any{
		[]any{3238371032, 3418070365},
		[]any{914150663, 1654270250},
		[]any{812702999, 2438529370},
		[]any{4144912697, 355462360},
		[]any{4290775857, 1731405415},
		[]any{1750603025, 2394180231},
		[]any{1694076839, 3675008525},
		[]any{3204075428, 1203062813},
	}
}

// SHA-512 data: round constants, both initial hash values (little-endian u64 slots) and the lazy HW flag word.
func xaAirRtW1dSha512Data() any {
	return []any{
		[]any{
			alSym("data"),
			"rt_d_sha512_k",
			"raw",
			xaAirRtW1dKkRcBytes(xaAirRtW1dSha512KHalves(), nil),
		},
		[]any{
			alSym("data"),
			"rt_d_sha512_iv",
			"raw",
			xaAirRtW1dKkRcBytes(xaAirRtW1dSha512IvHalves(), nil),
		},
		[]any{
			alSym("data"),
			"rt_d_sha384_iv",
			"raw",
			xaAirRtW1dKkRcBytes(xaAirRtW1dSha384IvHalves(), nil),
		},
		[]any{alSym("data"), "rt_d_sha512_hw_flags", "raw", []any{0, 0, 0, 0, 0, 0, 0, 0}},
	}
}

// 64-bit rotate right of the expression `x` by the constant `n`.
func xaAirRtW1dRotr64(x any, n any) any {
	return []any{alSym("or"), []any{alSym("shr"), x, n}, []any{alSym("shl"), x, (64 - n)}}
}

// Bindings producing the message word `w0` for round position `idx` (0..15): a big-endian block load, or with
// `is-sched` the schedule W[t] = s1(W[t-2]) + W[t-7] + s0(W[t-15]) + W[t-16] over the rolling 16-word buffer `wp`.
func xaAirRtW1dSha512W(idx any, isSched any) any {
	if alTruthy(isSched) {
		return []any{
			[]any{
				alSym("y15"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), alSym("wp"), (8 * alMod((idx + 1), 16))},
			},
			[]any{
				alSym("y2"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), alSym("wp"), (8 * alMod((idx + 14), 16))},
			},
			[]any{
				alSym("w0"),
				alSym("i64"),
				[]any{
					alSym("+"),
					[]any{alSym("load"), alSym("i64"), alSym("wp"), (8 * idx)},
					[]any{alSym("load"), alSym("i64"), alSym("wp"), (8 * alMod((idx + 9), 16))},
					[]any{
						alSym("xor"),
						xaAirRtW1dRotr64(alSym("y15"), 1),
						xaAirRtW1dRotr64(alSym("y15"), 8),
						[]any{alSym("shr"), alSym("y15"), 7},
					},
					[]any{
						alSym("xor"),
						xaAirRtW1dRotr64(alSym("y2"), 19),
						xaAirRtW1dRotr64(alSym("y2"), 61),
						[]any{alSym("shr"), alSym("y2"), 6},
					},
				},
			},
		}
	} else {
		return []any{
			[]any{
				alSym("w0"),
				alSym("i64"),
				[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("bp"), (8 * idx)}},
			},
		}
	}
}

// One unrolled SHA-512 round at position `idx` over the rotating state variable names `sv` (a..h).
func xaAirRtW1dSha512RoundForm(idx any, isSched any, sv any) any {
	va := nth(0, sv)
	vb := nth(1, sv)
	vc := nth(2, sv)
	vd := nth(3, sv)
	ve := nth(4, sv)
	vf := nth(5, sv)
	vg := nth(6, sv)
	vh := nth(7, sv)
	return []any{
		alSym("let*"),
		append(
			xaAirRtW1dSha512W(idx, isSched),
			[]any{
				[]any{
					alSym("t1"),
					alSym("i64"),
					[]any{
						alSym("+"),
						vh,
						[]any{
							alSym("xor"),
							xaAirRtW1dRotr64(ve, 14),
							xaAirRtW1dRotr64(ve, 18),
							xaAirRtW1dRotr64(ve, 41),
						},
					},
				},
			},
		),
		[]any{alSym("store"), alSym("i64"), alSym("wp"), (idx * 8), alSym("w0")},
		[]any{
			alSym("set!"),
			alSym("t1"),
			[]any{
				alSym("+"),
				alSym("t1"),
				[]any{alSym("xor"), vg, []any{alSym("and"), ve, []any{alSym("xor"), vf, vg}}},
				[]any{alSym("load"), alSym("i64"), alSym("kp"), (idx * 8)},
				alSym("w0"),
			},
		},
		[]any{alSym("set!"), vd, []any{alSym("+"), vd, alSym("t1")}},
		[]any{
			alSym("set!"),
			vh,
			[]any{
				alSym("+"),
				alSym("t1"),
				[]any{
					alSym("xor"),
					xaAirRtW1dRotr64(va, 28),
					xaAirRtW1dRotr64(va, 34),
					xaAirRtW1dRotr64(va, 39),
				},
				[]any{
					alSym("or"),
					[]any{alSym("and"), va, vb},
					[]any{alSym("and"), vc, []any{alSym("or"), va, vb}},
				},
			},
		},
	}
}

// 16 consecutive SHA-512 round forms from position `idx`, rotating the state variable names each round.
func xaAirRtW1dSha512Rounds(idx any, isSched any, sv any, acc any) any {
	if (idx >= 16) {
		return reverse(acc)
	} else {
		return xaAirRtW1dSha512Rounds(
			(idx + 1),
			isSched,
			[]any{
				nth(7, sv),
				nth(0, sv),
				nth(1, sv),
				nth(2, sv),
				nth(3, sv),
				nth(4, sv),
				nth(5, sv),
				nth(6, sv),
			},
			alCons(xaAirRtW1dSha512RoundForm(idx, isSched, sv), acc),
		)
	}
}

// Portable `rt_w1d_sha512_block_sw(st, blk, kp)`: one 128-byte block, rounds 0..15 from the block then 4 x 16
// scheduled rounds, with the round constants at `kp`.
func xaAirRtW1dSha512BlockRoutine() any {
	sv := []any{
		alSym("a"),
		alSym("b"),
		alSym("c"),
		alSym("d"),
		alSym("e"),
		alSym("f"),
		alSym("g"),
		alSym("h"),
	}
	return []any{
		alSym("routine"),
		"rt_w1d_sha512_block_sw",
		[]any{
			[]any{alSym("st"), alSym("ptr")},
			[]any{alSym("blk"), alSym("i64")},
			[]any{alSym("kp0"), alSym("ptr")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("wp"), alSym("ptr"), []any{alSym("alloca"), 128}},
				[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("blk")}},
				[]any{alSym("kp"), alSym("ptr"), alSym("kp0")},
				[]any{alSym("a"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 0}},
				[]any{alSym("b"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 8}},
				[]any{alSym("c"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 16}},
				[]any{alSym("d"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 24}},
				[]any{alSym("e"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 32}},
				[]any{alSym("f"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 40}},
				[]any{alSym("g"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 48}},
				[]any{alSym("h"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("st"), 56}},
				[]any{alSym("rem"), alSym("i64"), 4},
			},
			alCons(alSym("progn"), xaAirRtW1dSha512Rounds(0, nil, sv, nil)),
			[]any{
				alSym("while"),
				[]any{alSym(">"), alSym("rem"), 0},
				alCons(alSym("progn"), alCons([]any{alSym("set!"), alSym("kp"), []any{alSym("ptr+"), alSym("kp"), 128}}, append(
					xaAirRtW1dSha512Rounds(0, true, sv, nil),
					[]any{[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("rem"), 1}}},
				))),
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("st"),
				0,
				[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("st"), 0}, alSym("a")},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("st"),
				8,
				[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("st"), 8}, alSym("b")},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("st"),
				16,
				[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("st"), 16}, alSym("c")},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("st"),
				24,
				[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("st"), 24}, alSym("d")},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("st"),
				32,
				[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("st"), 32}, alSym("e")},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("st"),
				40,
				[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("st"), 40}, alSym("f")},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("st"),
				48,
				[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("st"), 48}, alSym("g")},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				alSym("st"),
				56,
				[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("st"), 56}, alSym("h")},
			},
			[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("wp"), 128},
		},
	}
}

// SHA-512 multi-block driver, padding/finalization and the `bytes-sha512` / `bytes-sha384` builtin entrypoints.
// local
func xaAirRtW1dSha512Drivers() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_sha512_hw_flags",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha512_hw_flags"}}},
					},
					[]any{alSym("f"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 0}},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("f"), 0}, []any{alSym("ret"), alSym("f")}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("v"), alSym("i64"), []any{alSym("call"), "rt_sha512_hw_probe", 0}}},
					[]any{alSym("store"), alSym("i64"), alSym("p"), 0, alSym("v")},
					[]any{alSym("ret"), alSym("v")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sha512_blocks",
			[]any{
				[]any{alSym("st"), alSym("ptr")},
				[]any{alSym("blk"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("kp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha512_k"}}},
					},
					[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1d_sha512_hw_flags"}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 4}, 0},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("call"),
								"rt_sha512_blocks_avx512",
								[]any{alSym("ptr->i64"), alSym("st")},
								alSym("blk"),
								alSym("n"),
								[]any{alSym("ptr->i64"), alSym("kp")},
							},
							1,
						},
						[]any{alSym("set!"), alSym("i"), alSym("n")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("call"),
								"rt_sha512_blocks_hw",
								[]any{alSym("ptr->i64"), alSym("st")},
								alSym("blk"),
								alSym("n"),
								[]any{alSym("ptr->i64"), alSym("kp")},
							},
							1,
						},
						[]any{alSym("set!"), alSym("i"), alSym("n")},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("call-void"),
						"rt_w1d_sha512_block_sw",
						alSym("st"),
						[]any{alSym("+"), alSym("blk"), []any{alSym("shl"), alSym("i"), 7}},
						alSym("kp"),
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sha512_raw",
			[]any{
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("mlen"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("olen"), alSym("i64")},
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
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("olen"), 48},
								[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha384_iv"}},
								[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha512_iv"}},
							},
						},
					},
					[]any{alSym("scr"), alSym("ptr"), []any{alSym("alloca"), 320}},
					[]any{alSym("st"), alSym("ptr"), alSym("scr")},
					[]any{alSym("blk"), alSym("ptr"), []any{alSym("ptr+"), alSym("scr"), 64}},
					[]any{alSym("nfull"), alSym("i64"), []any{alSym("shr"), alSym("mlen"), 7}},
					[]any{alSym("rem"), alSym("i64"), []any{alSym("and"), alSym("mlen"), 127}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{alSym("memcpy"), alSym("st"), alSym("iv"), 64},
				[]any{alSym("call-void"), "rt_w1d_sha512_blocks", alSym("st"), alSym("mp"), alSym("nfull")},
				[]any{alSym("memset"), alSym("blk"), []any{alSym("trunc"), alSym("i8"), 0}, 256},
				[]any{
					alSym("memcpy"),
					alSym("blk"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("mp"), []any{alSym("shl"), alSym("nfull"), 7}}},
					alSym("rem"),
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
					[]any{
						[]any{
							alSym("nb"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym(">="), alSym("rem"), 112}, 2, 1},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("blk"),
						[]any{alSym("-"), []any{alSym("shl"), alSym("nb"), 7}, 16},
						[]any{alSym("bswap64"), []any{alSym("shr"), alSym("mlen"), 61}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("blk"),
						[]any{alSym("-"), []any{alSym("shl"), alSym("nb"), 7}, 8},
						[]any{alSym("bswap64"), []any{alSym("shl"), alSym("mlen"), 3}},
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_sha512_blocks",
						alSym("st"),
						[]any{alSym("ptr->i64"), alSym("blk")},
						alSym("nb"),
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("o"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("op")}}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("olen")},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("o"),
							alSym("i"),
							[]any{alSym("bswap64"), []any{alSym("load"), alSym("i64"), alSym("st"), alSym("i")}},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
					},
				},
				[]any{alSym("memset"), alSym("scr"), []any{alSym("trunc"), alSym("i8"), 0}, 320},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sha512_str",
			[]any{[]any{alSym("s"), alSym("val")}, []any{alSym("olen"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 2},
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
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 2}},
									8,
								},
								7,
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("olen")}},
						[]any{alSym("os"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_sha512_raw",
						[]any{alSym("+"), alSym("os"), 16},
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("os")}, 8},
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 2}, 16},
						alSym("olen"),
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_sha512",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("tailcall"), "rt_w1d_sha512_str", alSym("s"), 64},
		},
		[]any{
			alSym("routine"),
			"rt_b_bytes_sha384",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("tailcall"), "rt_w1d_sha512_str", alSym("s"), 48},
		},
	}
}

// Complete SHA-512 / SHA-384 routine list merged into `xa-air-rt-w1d-aead-routines`.
func xaAirRtW1dSha512Routines() any {
	return alCons(xaAirRtW1dSha512BlockRoutine(), xaAirRtW1dSha512Drivers())
}

// The cached ECC HW flag word and the field VM error string.
func xaAirRtW1dEccData() any {
	return []any{
		[]any{alSym("data"), "rt_d_ecc_hw_flags", "raw", []any{0, 0, 0, 0, 0, 0, 0, 0}},
		[]any{
			alSym("data"),
			"rt_d_ecc_bad",
			"string",
			"i64-vec-ecc: invalid instruction, lane range or code range\n",
		},
	}
}

// Portable 4 x 64-bit field arithmetic (part 1): 8-word schoolbook product and GF(2^255 - 19) fold/reduce.
// local
func xaAirRtW1dEccArithLo() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_prod",
			[]any{
				[]any{alSym("tp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{true, alSym("ptr"), []any{alSym("i64->ptr"), alSym("tp")}},
					[]any{alSym("a"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ap")}},
					[]any{alSym("b"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("bp")}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{alSym("store"), alSym("i64"), true, 0, 0},
				[]any{alSym("store"), alSym("i64"), true, 8, 0},
				[]any{alSym("store"), alSym("i64"), true, 16, 0},
				[]any{alSym("store"), alSym("i64"), true, 24, 0},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 32},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("bi"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("b"), alSym("i")}},
							[]any{alSym("c"), alSym("i64"), 0},
							[]any{alSym("j"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), 32},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("aj"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), alSym("j")}},
									[]any{
										alSym("x"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), true, []any{alSym("+"), alSym("i"), alSym("j")}},
									},
									[]any{
										alSym("s"),
										alSym("i64"),
										[]any{alSym("+"), alSym("x"), []any{alSym("*"), alSym("aj"), alSym("bi")}},
									},
									[]any{alSym("s2"), alSym("i64"), []any{alSym("+"), alSym("s"), alSym("c")}},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									true,
									[]any{alSym("+"), alSym("i"), alSym("j")},
									alSym("s2"),
								},
								[]any{
									alSym("set!"),
									alSym("c"),
									[]any{
										alSym("+"),
										[]any{alSym("umulh"), alSym("aj"), alSym("bi")},
										[]any{
											alSym("+"),
											[]any{alSym("select"), []any{alSym("u<"), alSym("s"), alSym("x")}, 1, 0},
											[]any{alSym("select"), []any{alSym("u<"), alSym("s2"), alSym("s")}, 1, 0},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
						},
						[]any{alSym("store"), alSym("i64"), true, []any{alSym("+"), alSym("i"), 32}, alSym("c")},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_fold25519",
			[]any{[]any{alSym("dp"), alSym("i64")}, []any{alSym("k"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("c"), alSym("i64"), alSym("k")},
					[]any{alSym("r"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("r"), 2},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("i"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), 32},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("s"),
										alSym("i64"),
										[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("d"), alSym("i")}, alSym("c")},
									},
								},
								[]any{alSym("store"), alSym("i64"), alSym("d"), alSym("i"), alSym("s")},
								[]any{
									alSym("set!"),
									alSym("c"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("s"), alSym("c")}, 1, 0},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
						},
					},
					[]any{alSym("set!"), alSym("c"), []any{alSym("*"), alSym("c"), 38}},
					[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_unfold25519",
			[]any{[]any{alSym("dp"), alSym("i64")}, []any{alSym("k"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("c"), alSym("i64"), alSym("k")},
					[]any{alSym("r"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("r"), 2},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("i"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), 32},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("x"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("d"), alSym("i")}}},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("d"),
									alSym("i"),
									[]any{alSym("-"), alSym("x"), alSym("c")},
								},
								[]any{
									alSym("set!"),
									alSym("c"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("x"), alSym("c")}, 1, 0},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
						},
					},
					[]any{alSym("set!"), alSym("c"), []any{alSym("*"), alSym("c"), 38}},
					[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_red25519",
			[]any{[]any{alSym("dp"), alSym("i64")}, []any{alSym("tp"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{true, alSym("ptr"), []any{alSym("i64->ptr"), alSym("tp")}},
					[]any{alSym("c"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 32},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("h"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), true, []any{alSym("+"), alSym("i"), 32}},
							},
							[]any{alSym("x"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, alSym("i")}},
							[]any{
								alSym("s"),
								alSym("i64"),
								[]any{alSym("+"), alSym("x"), []any{alSym("*"), alSym("h"), 38}},
							},
							[]any{alSym("s2"), alSym("i64"), []any{alSym("+"), alSym("s"), alSym("c")}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("d"), alSym("i"), alSym("s2")},
						[]any{
							alSym("set!"),
							alSym("c"),
							[]any{
								alSym("+"),
								[]any{alSym("umulh"), alSym("h"), 38},
								[]any{
									alSym("+"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("s"), alSym("x")}, 1, 0},
									[]any{alSym("select"), []any{alSym("u<"), alSym("s2"), alSym("s")}, 1, 0},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_fold25519",
					alSym("dp"),
					[]any{alSym("*"), alSym("c"), 38},
				},
			},
		},
	}
}

// Portable 4 x 64-bit field arithmetic (part 2): P-256 Montgomery reduction (m = t[i] since -p^-1 = 1 mod 2^64)
// and portable add, sub, mul, sqr entrypoints.
// local
func xaAirRtW1dEccArithHi() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_pw",
			[]any{[]any{alSym("i"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("select"),
					[]any{alSym("=="), alSym("i"), 0},
					-1,
					[]any{
						alSym("select"),
						[]any{alSym("=="), alSym("i"), 1},
						4294967295,
						[]any{alSym("select"), []any{alSym("=="), alSym("i"), 2}, 0, -4294967295},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_csubp",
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
					[]any{alSym("u"), alSym("ptr"), []any{alSym("alloca"), 32}},
					[]any{alSym("w"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 4},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("x"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), alSym("s"), []any{alSym("shl"), alSym("i"), 3}},
							},
							[]any{alSym("pj"), alSym("i64"), []any{alSym("call"), "rt_w1d_ecc_pw", alSym("i")}},
							[]any{alSym("y"), alSym("i64"), []any{alSym("-"), alSym("x"), alSym("pj")}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("u"),
							[]any{alSym("shl"), alSym("i"), 3},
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
						[]any{alSym("<"), alSym("j"), 32},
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
			"rt_w1d_ecc_redp256",
			[]any{[]any{alSym("dp"), alSym("i64")}, []any{alSym("tp"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{true, alSym("ptr"), []any{alSym("i64->ptr"), alSym("tp")}},
					[]any{alSym("top"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 4},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("m"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), true, []any{alSym("shl"), alSym("i"), 3}},
							},
							[]any{alSym("c"), alSym("i64"), 0},
							[]any{alSym("j"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), 4},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("pj"), alSym("i64"), []any{alSym("call"), "rt_w1d_ecc_pw", alSym("j")}},
									[]any{
										alSym("o"),
										alSym("i64"),
										[]any{alSym("shl"), []any{alSym("+"), alSym("i"), alSym("j")}, 3},
									},
									[]any{alSym("x"), alSym("i64"), []any{alSym("load"), alSym("i64"), true, alSym("o")}},
									[]any{
										alSym("s"),
										alSym("i64"),
										[]any{alSym("+"), alSym("x"), []any{alSym("*"), alSym("m"), alSym("pj")}},
									},
									[]any{alSym("s2"), alSym("i64"), []any{alSym("+"), alSym("s"), alSym("c")}},
								},
								[]any{alSym("store"), alSym("i64"), true, alSym("o"), alSym("s2")},
								[]any{
									alSym("set!"),
									alSym("c"),
									[]any{
										alSym("+"),
										[]any{alSym("umulh"), alSym("m"), alSym("pj")},
										[]any{
											alSym("+"),
											[]any{alSym("select"), []any{alSym("u<"), alSym("s"), alSym("x")}, 1, 0},
											[]any{alSym("select"), []any{alSym("u<"), alSym("s2"), alSym("s")}, 1, 0},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("k"), alSym("i64"), []any{alSym("shl"), []any{alSym("+"), alSym("i"), 4}, 3}}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("k"), 64},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("s"),
											alSym("i64"),
											[]any{alSym("+"), []any{alSym("load"), alSym("i64"), true, alSym("k")}, alSym("c")},
										},
									},
									[]any{alSym("store"), alSym("i64"), true, alSym("k"), alSym("s")},
									[]any{
										alSym("set!"),
										alSym("c"),
										[]any{alSym("select"), []any{alSym("u<"), alSym("s"), alSym("c")}, 1, 0},
									},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
							},
						},
						[]any{alSym("set!"), alSym("top"), []any{alSym("+"), alSym("top"), alSym("c")}},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_csubp",
					alSym("dp"),
					[]any{alSym("+"), alSym("tp"), 32},
					alSym("top"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_add",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("f"), alSym("i64")},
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
					[]any{alSym("c"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 32},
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
						[]any{alSym("store"), alSym("i64"), alSym("d"), alSym("i"), alSym("s2")},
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
					alSym("if"),
					[]any{alSym("=="), alSym("f"), 0},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_fold25519",
						alSym("dp"),
						[]any{alSym("*"), alSym("c"), 38},
					},
					[]any{alSym("call-void"), "rt_w1d_ecc_csubp", alSym("dp"), alSym("dp"), alSym("c")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_sub",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("f"), alSym("i64")},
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
					[]any{alSym("w"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 32},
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
							alSym("d"),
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
					alSym("if"),
					[]any{alSym("=="), alSym("f"), 0},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_unfold25519",
						alSym("dp"),
						[]any{alSym("*"), alSym("w"), 38},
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
							[]any{alSym("<"), alSym("j"), 4},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("x"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), alSym("d"), []any{alSym("shl"), alSym("j"), 3}},
									},
									[]any{
										alSym("s"),
										alSym("i64"),
										[]any{
											alSym("+"),
											alSym("x"),
											[]any{alSym("and"), alSym("m"), []any{alSym("call"), "rt_w1d_ecc_pw", alSym("j")}},
										},
									},
									[]any{alSym("s2"), alSym("i64"), []any{alSym("+"), alSym("s"), alSym("c")}},
								},
								[]any{alSym("store"), alSym("i64"), alSym("d"), []any{alSym("shl"), alSym("j"), 3}, alSym("s2")},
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
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_mul",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("f"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_w1d_ecc_prod", alSym("tp"), alSym("ap"), alSym("bp")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("f"), 0},
				[]any{alSym("call-void"), "rt_w1d_ecc_red25519", alSym("dp"), alSym("tp")},
				[]any{alSym("call-void"), "rt_w1d_ecc_redp256", alSym("dp"), alSym("tp")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_sqr",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("f"), alSym("i64")},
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
					[]any{alSym("call-void"), "rt_w1d_ecc_prod", alSym("tp"), alSym("src"), alSym("src")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("f"), 0},
						[]any{alSym("call-void"), "rt_w1d_ecc_red25519", alSym("dp"), alSym("tp")},
						[]any{alSym("call-void"), "rt_w1d_ecc_redp256", alSym("dp"), alSym("tp")},
					},
					[]any{alSym("set!"), alSym("src"), alSym("dp")},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
				},
			},
		},
	}
}

// Slot moves and conversions of the field VM: masked swap / move / table scan, limb packing and canonical unpacking.
// local
func xaAirRtW1dEccMoves() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_cswap",
			[]any{
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("m"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("a"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ap")}},
					[]any{alSym("b"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("bp")}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("o"), alSym("i64"), []any{alSym("shl"), alSym("i"), 3}},
							[]any{alSym("x"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), alSym("o")}},
							[]any{alSym("y"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("b"), alSym("o")}},
							[]any{
								alSym("z"),
								alSym("i64"),
								[]any{alSym("and"), alSym("m"), []any{alSym("xor"), alSym("x"), alSym("y")}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("a"),
							alSym("o"),
							[]any{alSym("xor"), alSym("x"), alSym("z")},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("b"),
							alSym("o"),
							[]any{alSym("xor"), alSym("y"), alSym("z")},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_cmov",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("m"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("a"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ap")}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("o"), alSym("i64"), []any{alSym("shl"), alSym("i"), 3}},
							[]any{alSym("x"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("d"), alSym("o")}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("d"),
							alSym("o"),
							[]any{
								alSym("xor"),
								alSym("x"),
								[]any{
									alSym("and"),
									alSym("m"),
									[]any{alSym("xor"), alSym("x"), []any{alSym("load"), alSym("i64"), alSym("a"), alSym("o")}},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_lookup",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("e"), alSym("i64")},
				[]any{alSym("k"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("j"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), alSym("n")},
					[]any{alSym("store"), alSym("i64"), alSym("d"), []any{alSym("shl"), alSym("j"), 3}, 0},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("e")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("x"), alSym("i64"), []any{alSym("xor"), alSym("i"), alSym("k")}},
								[]any{
									alSym("m"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{alSym("shr"), []any{alSym("or"), alSym("x"), []any{alSym("-"), 0, alSym("x")}}, 63},
										1,
									},
								},
								[]any{
									alSym("a"),
									alSym("ptr"),
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("+"),
											alSym("tp"),
											[]any{alSym("shl"), []any{alSym("*"), alSym("i"), alSym("n")}, 3},
										},
									},
								},
								[]any{alSym("q"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("q"), alSym("n")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("o"), alSym("i64"), []any{alSym("shl"), alSym("q"), 3}},
										[]any{alSym("v"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("d"), alSym("o")}},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("d"),
										alSym("o"),
										[]any{
											alSym("xor"),
											alSym("v"),
											[]any{
												alSym("and"),
												alSym("m"),
												[]any{alSym("xor"), alSym("v"), []any{alSym("load"), alSym("i64"), alSym("a"), alSym("o")}},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("q"), []any{alSym("+"), alSym("q"), 1}},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_pack",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("f"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("a"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ap")}},
					[]any{alSym("w"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tp")}},
					[]any{alSym("r"), alSym("i64"), []any{alSym("+"), 51, alSym("f")}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{alSym("store"), alSym("i64"), alSym("w"), 0, 0},
				[]any{alSym("store"), alSym("i64"), alSym("w"), 8, 0},
				[]any{alSym("store"), alSym("i64"), alSym("w"), 16, 0},
				[]any{alSym("store"), alSym("i64"), alSym("w"), 24, 0},
				[]any{alSym("store"), alSym("i64"), alSym("w"), 32, 0},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 5},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("x"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), alSym("a"), []any{alSym("shl"), alSym("i"), 3}},
									4503599627370495,
								},
							},
							[]any{alSym("s"), alSym("i64"), []any{alSym("*"), alSym("i"), alSym("r")}},
							[]any{alSym("o"), alSym("i64"), []any{alSym("and"), alSym("s"), 63}},
							[]any{alSym("k"), alSym("i64"), []any{alSym("shl"), []any{alSym("shr"), alSym("s"), 6}, 3}},
							[]any{alSym("lo"), alSym("i64"), []any{alSym("shl"), alSym("x"), alSym("o")}},
							[]any{
								alSym("hi"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("shr"), alSym("x"), 1}, []any{alSym("-"), 63, alSym("o")}},
							},
							[]any{alSym("y"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("w"), alSym("k")}},
							[]any{alSym("s1"), alSym("i64"), []any{alSym("+"), alSym("y"), alSym("lo")}},
							[]any{
								alSym("c"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("hi"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("s1"), alSym("y")}, 1, 0},
								},
							},
							[]any{alSym("q"), alSym("i64"), []any{alSym("+"), alSym("k"), 8}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("w"), alSym("k"), alSym("s1")},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("q"), 40},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("z"),
										alSym("i64"),
										[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("w"), alSym("q")}, alSym("c")},
									},
								},
								[]any{alSym("store"), alSym("i64"), alSym("w"), alSym("q"), alSym("z")},
								[]any{
									alSym("set!"),
									alSym("c"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("z"), alSym("c")}, 1, 0},
								},
							},
							[]any{alSym("set!"), alSym("q"), []any{alSym("+"), alSym("q"), 8}},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("f"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("h"),
								alSym("i64"),
								[]any{
									alSym("or"),
									[]any{alSym("shr"), []any{alSym("load"), alSym("i64"), alSym("w"), 24}, 63},
									[]any{alSym("shl"), []any{alSym("load"), alSym("i64"), alSym("w"), 32}, 1},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("w"),
							24,
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("w"), 24}, 9223372036854775807},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_ecc_fold25519",
							alSym("tp"),
							[]any{alSym("*"), alSym("h"), 19},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("h"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("w"), 32}},
							[]any{alSym("c"), alSym("i64"), 0},
							[]any{alSym("j"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("j"), 4},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("pj"), alSym("i64"), []any{alSym("call"), "rt_w1d_ecc_pw", alSym("j")}},
									[]any{
										alSym("x"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), alSym("w"), []any{alSym("shl"), alSym("j"), 3}},
									},
									[]any{alSym("lo"), alSym("i64"), []any{alSym("*"), alSym("h"), alSym("pj")}},
									[]any{alSym("y"), alSym("i64"), []any{alSym("-"), alSym("x"), alSym("lo")}},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("w"),
									[]any{alSym("shl"), alSym("j"), 3},
									[]any{alSym("-"), alSym("y"), alSym("c")},
								},
								[]any{
									alSym("set!"),
									alSym("c"),
									[]any{
										alSym("+"),
										[]any{alSym("umulh"), alSym("h"), alSym("pj")},
										[]any{
											alSym("+"),
											[]any{alSym("select"), []any{alSym("u<"), alSym("x"), alSym("lo")}, 1, 0},
											[]any{alSym("select"), []any{alSym("u<"), alSym("y"), alSym("c")}, 1, 0},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_ecc_csubp",
							alSym("tp"),
							alSym("tp"),
							[]any{alSym("-"), alSym("h"), alSym("c")},
						},
					},
				},
				[]any{alSym("memcpy"), alSym("d"), alSym("w"), 32},
				[]any{alSym("store"), alSym("i64"), alSym("w"), 32, 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_unpack",
			[]any{
				[]any{alSym("dp"), alSym("i64")},
				[]any{alSym("ap"), alSym("i64")},
				[]any{alSym("f"), alSym("i64")},
				[]any{alSym("tp"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("d"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("w"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tp")}},
				},
				[]any{alSym("memcpy"), alSym("w"), []any{alSym("i64->ptr"), alSym("ap")}, 32},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("f"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("h"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("load"), alSym("i64"), alSym("w"), 24}, 63},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("w"),
							24,
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("w"), 24}, 9223372036854775807},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_ecc_fold25519",
							alSym("tp"),
							[]any{alSym("*"), alSym("h"), 19},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("v0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("w"), 0}},
								[]any{alSym("v1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("w"), 8}},
								[]any{alSym("v2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("w"), 16}},
								[]any{alSym("v3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("w"), 24}},
								[]any{alSym("s0"), alSym("i64"), []any{alSym("+"), alSym("v0"), 19}},
								[]any{
									alSym("c0"),
									alSym("i64"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("s0"), alSym("v0")}, 1, 0},
								},
								[]any{alSym("s1"), alSym("i64"), []any{alSym("+"), alSym("v1"), alSym("c0")}},
								[]any{
									alSym("c1"),
									alSym("i64"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("s1"), alSym("v1")}, 1, 0},
								},
								[]any{alSym("s2"), alSym("i64"), []any{alSym("+"), alSym("v2"), alSym("c1")}},
								[]any{
									alSym("c2"),
									alSym("i64"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("s2"), alSym("v2")}, 1, 0},
								},
								[]any{alSym("s3"), alSym("i64"), []any{alSym("+"), alSym("v3"), alSym("c2")}},
								[]any{alSym("m"), alSym("i64"), []any{alSym("-"), 0, []any{alSym("shr"), alSym("s3"), 63}}},
								[]any{
									alSym("x0"),
									alSym("i64"),
									[]any{
										alSym("xor"),
										alSym("v0"),
										[]any{alSym("and"), alSym("m"), []any{alSym("xor"), alSym("v0"), alSym("s0")}},
									},
								},
								[]any{
									alSym("x1"),
									alSym("i64"),
									[]any{
										alSym("xor"),
										alSym("v1"),
										[]any{alSym("and"), alSym("m"), []any{alSym("xor"), alSym("v1"), alSym("s1")}},
									},
								},
								[]any{
									alSym("x2"),
									alSym("i64"),
									[]any{
										alSym("xor"),
										alSym("v2"),
										[]any{alSym("and"), alSym("m"), []any{alSym("xor"), alSym("v2"), alSym("s2")}},
									},
								},
								[]any{
									alSym("x3"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{
											alSym("xor"),
											alSym("v3"),
											[]any{alSym("and"), alSym("m"), []any{alSym("xor"), alSym("v3"), alSym("s3")}},
										},
										9223372036854775807,
									},
								},
								[]any{alSym("k"), alSym("i64"), 2251799813685247},
							},
							[]any{alSym("store"), alSym("i64"), alSym("d"), 0, []any{alSym("and"), alSym("x0"), alSym("k")}},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("d"),
								8,
								[]any{
									alSym("and"),
									[]any{alSym("or"), []any{alSym("shr"), alSym("x0"), 51}, []any{alSym("shl"), alSym("x1"), 13}},
									alSym("k"),
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("d"),
								16,
								[]any{
									alSym("and"),
									[]any{alSym("or"), []any{alSym("shr"), alSym("x1"), 38}, []any{alSym("shl"), alSym("x2"), 26}},
									alSym("k"),
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("d"),
								24,
								[]any{
									alSym("and"),
									[]any{alSym("or"), []any{alSym("shr"), alSym("x2"), 25}, []any{alSym("shl"), alSym("x3"), 39}},
									alSym("k"),
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("d"), 32, []any{alSym("shr"), alSym("x3"), 12}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("v0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("w"), 0}},
							[]any{alSym("v1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("w"), 8}},
							[]any{alSym("v2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("w"), 16}},
							[]any{alSym("v3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("w"), 24}},
							[]any{alSym("k"), alSym("i64"), 4503599627370495},
						},
						[]any{alSym("store"), alSym("i64"), alSym("d"), 0, []any{alSym("and"), alSym("v0"), alSym("k")}},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("d"),
							8,
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("shr"), alSym("v0"), 52}, []any{alSym("shl"), alSym("v1"), 12}},
								alSym("k"),
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("d"),
							16,
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("shr"), alSym("v1"), 40}, []any{alSym("shl"), alSym("v2"), 24}},
								alSym("k"),
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("d"),
							24,
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("shr"), alSym("v2"), 28}, []any{alSym("shl"), alSym("v3"), 36}},
								alSym("k"),
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("d"), 32, []any{alSym("shr"), alSym("v3"), 16}},
					},
				},
			},
		},
	}
}

// Field VM HW flag cache and non-arithmetic op dispatcher (ops 4..11).
// local
func xaAirRtW1dEccVmOps() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_hw_flags",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_ecc_hw_flags"}}},
					},
					[]any{alSym("f"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 0}},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("f"), 0}, []any{alSym("ret"), alSym("f")}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("v"), alSym("i64"), []any{alSym("call"), "rt_ecc_hw_probe", 0}}},
					[]any{alSym("store"), alSym("i64"), alSym("p"), 0, alSym("v")},
					[]any{alSym("ret"), alSym("v")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_ok",
			[]any{
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("cl"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("op"), alSym("i64"), []any{alSym("and"), alSym("w"), 31}},
					[]any{alSym("d"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 6}, 8191}},
					[]any{alSym("a"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 19}, 65535}},
					[]any{alSym("b"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 35}, 8191}},
					[]any{alSym("c0"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("w"), 48}, 255}},
					[]any{alSym("e"), alSym("i64"), []any{alSym("shr"), alSym("w"), 56}},
					[]any{
						alSym("cn"),
						alSym("i64"),
						[]any{
							alSym("shl"),
							[]any{alSym("+"), alSym("c0"), []any{alSym("select"), []any{alSym("=="), alSym("c0"), 0}, 1, 0}},
							2,
						},
					},
					[]any{
						alSym("dn"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("=="), alSym("op"), 4},
							1,
							[]any{
								alSym("select"),
								[]any{alSym("=="), alSym("op"), 7},
								5,
								[]any{
									alSym("select"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("op"), 5},
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("op"), 8},
											[]any{alSym("or"), []any{alSym("=="), alSym("op"), 9}, []any{alSym("=="), alSym("op"), 10}},
										},
									},
									alSym("cn"),
									4,
								},
							},
						},
					},
					[]any{
						alSym("an"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("op"), 4},
								[]any{alSym("or"), []any{alSym("=="), alSym("op"), 5}, []any{alSym("=="), alSym("op"), 10}},
							},
							alSym("cn"),
							[]any{alSym("select"), []any{alSym("=="), alSym("op"), 6}, 5, 4},
						},
					},
					[]any{
						alSym("bn"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("=="), alSym("op"), 4},
							alSym("cn"),
							[]any{
								alSym("select"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("op"), 5},
									[]any{alSym("or"), []any{alSym("=="), alSym("op"), 9}, []any{alSym("=="), alSym("op"), 11}},
								},
								1,
								0,
							},
						},
					},
					[]any{
						alSym("cv"),
						alSym("i64"),
						[]any{
							alSym("shl"),
							[]any{
								alSym("+"),
								alSym("a"),
								[]any{
									alSym("*"),
									[]any{alSym("shr"), alSym("cn"), 2},
									[]any{alSym("select"), []any{alSym("=="), alSym("op"), 9}, alSym("e"), 1},
								},
							},
							5,
						},
					},
					[]any{
						alSym("aok"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("or"), []any{alSym("=="), alSym("op"), 8}, []any{alSym("=="), alSym("op"), 9}},
							[]any{alSym("select"), []any{alSym("u<="), alSym("cv"), alSym("cl")}, 1, 0},
							[]any{
								alSym("select"),
								[]any{alSym("u<="), []any{alSym("+"), alSym("a"), alSym("an")}, alSym("n")},
								1,
								0,
							},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("and"),
						[]any{
							alSym("select"),
							[]any{alSym("and"), []any{alSym("u<"), alSym("op"), 12}, []any{alSym("u>="), alSym("op"), 4}},
							1,
							0,
						},
						[]any{
							alSym("and"),
							[]any{
								alSym("select"),
								[]any{alSym("u<="), []any{alSym("+"), alSym("d"), alSym("dn")}, alSym("n")},
								1,
								0,
							},
							[]any{
								alSym("and"),
								alSym("aok"),
								[]any{
									alSym("select"),
									[]any{alSym("u<="), []any{alSym("+"), alSym("b"), alSym("bn")}, alSym("n")},
									1,
									0,
								},
							},
						},
					},
				},
			},
		},
	}
}

// Portable point-doubling and mixed-addition fallbacks for `pdbl` (op 12) and `pmadd` (op 13).
// local
func xaAirRtW1dEccPtSw() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p256_dbl_sw",
			[]any{[]any{alSym("pp"), alSym("i64")}, []any{alSym("cnt"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 288}},
					[]any{alSym("t0"), alSym("i64"), []any{alSym("ptr->i64"), alSym("st")}},
					[]any{alSym("t1"), alSym("i64"), []any{alSym("+"), alSym("t0"), 32}},
					[]any{alSym("t2"), alSym("i64"), []any{alSym("+"), alSym("t0"), 64}},
					[]any{alSym("t3"), alSym("i64"), []any{alSym("+"), alSym("t0"), 96}},
					[]any{alSym("t4"), alSym("i64"), []any{alSym("+"), alSym("t0"), 128}},
					[]any{alSym("t5"), alSym("i64"), []any{alSym("+"), alSym("t0"), 160}},
					[]any{alSym("t6"), alSym("i64"), []any{alSym("+"), alSym("t0"), 192}},
					[]any{alSym("tp"), alSym("i64"), []any{alSym("+"), alSym("t0"), 224}},
					[]any{alSym("px"), alSym("i64"), alSym("pp")},
					[]any{alSym("py"), alSym("i64"), []any{alSym("+"), alSym("pp"), 32}},
					[]any{alSym("pz"), alSym("i64"), []any{alSym("+"), alSym("pp"), 64}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("cnt")},
					[]any{alSym("call-void"), "rt_w1d_ecc_sqr", alSym("t0"), alSym("pz"), 1, 1, alSym("tp")},
					[]any{alSym("call-void"), "rt_w1d_ecc_sqr", alSym("t1"), alSym("py"), 1, 1, alSym("tp")},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_mul",
						alSym("t2"),
						alSym("px"),
						alSym("t1"),
						1,
						alSym("tp"),
					},
					[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("t3"), alSym("px"), alSym("t0"), 1},
					[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("t4"), alSym("px"), alSym("t0"), 1},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_mul",
						alSym("t3"),
						alSym("t3"),
						alSym("t4"),
						1,
						alSym("tp"),
					},
					[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("t4"), alSym("t3"), alSym("t3"), 1},
					[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("t3"), alSym("t4"), alSym("t3"), 1},
					[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("t4"), alSym("t2"), alSym("t2"), 1},
					[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("t4"), alSym("t4"), alSym("t4"), 1},
					[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("t5"), alSym("t4"), alSym("t4"), 1},
					[]any{alSym("call-void"), "rt_w1d_ecc_sqr", alSym("t6"), alSym("t3"), 1, 1, alSym("tp")},
					[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("px"), alSym("t6"), alSym("t5"), 1},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_mul",
						alSym("t5"),
						alSym("py"),
						alSym("pz"),
						1,
						alSym("tp"),
					},
					[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("pz"), alSym("t5"), alSym("t5"), 1},
					[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("t5"), alSym("t4"), alSym("px"), 1},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_mul",
						alSym("t5"),
						alSym("t3"),
						alSym("t5"),
						1,
						alSym("tp"),
					},
					[]any{alSym("call-void"), "rt_w1d_ecc_sqr", alSym("t6"), alSym("t1"), 1, 1, alSym("tp")},
					[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("t6"), alSym("t6"), alSym("t6"), 1},
					[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("t6"), alSym("t6"), alSym("t6"), 1},
					[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("t6"), alSym("t6"), alSym("t6"), 1},
					[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("py"), alSym("t5"), alSym("t6"), 1},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("memset"), alSym("st"), 0, 288},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p256_madd_sw",
			[]any{
				[]any{alSym("pp"), alSym("i64")},
				[]any{alSym("qp"), alSym("i64")},
				[]any{alSym("neg"), alSym("i64")},
				[]any{alSym("out_r"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 352}},
					[]any{alSym("t0"), alSym("i64"), []any{alSym("ptr->i64"), alSym("st")}},
					[]any{alSym("t1"), alSym("i64"), []any{alSym("+"), alSym("t0"), 32}},
					[]any{alSym("t2"), alSym("i64"), []any{alSym("+"), alSym("t0"), 64}},
					[]any{alSym("t3"), alSym("i64"), []any{alSym("+"), alSym("t0"), 96}},
					[]any{alSym("t4"), alSym("i64"), []any{alSym("+"), alSym("t0"), 128}},
					[]any{alSym("t5"), alSym("i64"), []any{alSym("+"), alSym("t0"), 160}},
					[]any{alSym("t6"), alSym("i64"), []any{alSym("+"), alSym("t0"), 192}},
					[]any{alSym("qye"), alSym("i64"), []any{alSym("+"), alSym("t0"), 224}},
					[]any{alSym("z0"), alSym("i64"), []any{alSym("+"), alSym("t0"), 256}},
					[]any{alSym("tp"), alSym("i64"), []any{alSym("+"), alSym("t0"), 288}},
					[]any{alSym("px"), alSym("i64"), alSym("pp")},
					[]any{alSym("py"), alSym("i64"), []any{alSym("+"), alSym("pp"), 32}},
					[]any{alSym("pz"), alSym("i64"), []any{alSym("+"), alSym("pp"), 64}},
					[]any{alSym("qx"), alSym("i64"), alSym("qp")},
					[]any{alSym("qy"), alSym("i64"), []any{alSym("+"), alSym("qp"), 32}},
					[]any{alSym("m"), alSym("i64"), []any{alSym("-"), 0, []any{alSym("and"), alSym("neg"), 1}}},
				},
				[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("z0")}, 0, 32},
				[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("t0"), alSym("z0"), alSym("qy"), 1},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("qye")},
					[]any{alSym("i64->ptr"), alSym("qy")},
					32,
				},
				[]any{alSym("call-void"), "rt_w1d_ecc_cmov", alSym("qye"), alSym("t0"), 4, alSym("m")},
				[]any{alSym("call-void"), "rt_w1d_ecc_sqr", alSym("t0"), alSym("pz"), 1, 1, alSym("tp")},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_mul",
					alSym("t1"),
					alSym("qx"),
					alSym("t0"),
					1,
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_mul",
					alSym("t2"),
					alSym("pz"),
					alSym("t0"),
					1,
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_mul",
					alSym("t2"),
					alSym("qye"),
					alSym("t2"),
					1,
					alSym("tp"),
				},
				[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("t0"), alSym("t1"), alSym("px"), 1},
				[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("t1"), alSym("t2"), alSym("py"), 1},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rnz"),
							alSym("i64"),
							[]any{
								alSym("or"),
								[]any{
									alSym("or"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("t1")}, 0},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("t1")}, 8},
								},
								[]any{
									alSym("or"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("t1")}, 16},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("t1")}, 24},
								},
							},
						},
					},
					[]any{alSym("call-void"), "rt_w1d_ecc_sqr", alSym("t2"), alSym("t0"), 1, 1, alSym("tp")},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_mul",
						alSym("t3"),
						alSym("t0"),
						alSym("t2"),
						1,
						alSym("tp"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_mul",
						alSym("t4"),
						alSym("px"),
						alSym("t2"),
						1,
						alSym("tp"),
					},
					[]any{alSym("call-void"), "rt_w1d_ecc_sqr", alSym("t5"), alSym("t1"), 1, 1, alSym("tp")},
					[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("t5"), alSym("t5"), alSym("t3"), 1},
					[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("t6"), alSym("t4"), alSym("t4"), 1},
					[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("px"), alSym("t5"), alSym("t6"), 1},
					[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("t5"), alSym("t4"), alSym("px"), 1},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_mul",
						alSym("t5"),
						alSym("t1"),
						alSym("t5"),
						1,
						alSym("tp"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_mul",
						alSym("t6"),
						alSym("py"),
						alSym("t3"),
						1,
						alSym("tp"),
					},
					[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("py"), alSym("t5"), alSym("t6"), 1},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_mul",
						alSym("pz"),
						alSym("pz"),
						alSym("t0"),
						1,
						alSym("tp"),
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("znz"),
								alSym("i64"),
								[]any{
									alSym("or"),
									[]any{
										alSym("or"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pz")}, 0},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pz")}, 8},
									},
									[]any{
										alSym("or"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pz")}, 16},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pz")}, 24},
									},
								},
							},
							[]any{
								alSym("zz"),
								alSym("i64"),
								[]any{
									alSym("xor"),
									[]any{alSym("shr"), []any{alSym("or"), alSym("znz"), []any{alSym("-"), 0, alSym("znz")}}, 63},
									1,
								},
							},
							[]any{
								alSym("rz"),
								alSym("i64"),
								[]any{
									alSym("xor"),
									[]any{alSym("shr"), []any{alSym("or"), alSym("rnz"), []any{alSym("-"), 0, alSym("rnz")}}, 63},
									1,
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("out_r")},
							0,
							[]any{alSym("or"), alSym("zz"), []any{alSym("shl"), alSym("rz"), 1}},
						},
					},
				},
				[]any{alSym("memset"), alSym("st"), 0, 352},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_ed_dbl_sw",
			[]any{
				[]any{alSym("pp"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("want_t"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 288}},
					[]any{alSym("ta"), alSym("i64"), []any{alSym("ptr->i64"), alSym("st")}},
					[]any{alSym("tb"), alSym("i64"), []any{alSym("+"), alSym("ta"), 32}},
					[]any{alSym("tc"), alSym("i64"), []any{alSym("+"), alSym("ta"), 64}},
					[]any{alSym("te"), alSym("i64"), []any{alSym("+"), alSym("ta"), 96}},
					[]any{alSym("tf"), alSym("i64"), []any{alSym("+"), alSym("ta"), 128}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("+"), alSym("ta"), 160}},
					[]any{alSym("th"), alSym("i64"), []any{alSym("+"), alSym("ta"), 192}},
					[]any{alSym("tp"), alSym("i64"), []any{alSym("+"), alSym("ta"), 224}},
					[]any{alSym("px"), alSym("i64"), alSym("pp")},
					[]any{alSym("py"), alSym("i64"), []any{alSym("+"), alSym("pp"), 32}},
					[]any{alSym("pz"), alSym("i64"), []any{alSym("+"), alSym("pp"), 64}},
					[]any{alSym("pt"), alSym("i64"), []any{alSym("+"), alSym("pp"), 96}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("cnt")},
					[]any{alSym("call-void"), "rt_w1d_ecc_sqr", alSym("ta"), alSym("px"), 1, 0, alSym("tp")},
					[]any{alSym("call-void"), "rt_w1d_ecc_sqr", alSym("tb"), alSym("py"), 1, 0, alSym("tp")},
					[]any{alSym("call-void"), "rt_w1d_ecc_sqr", alSym("tc"), alSym("pz"), 1, 0, alSym("tp")},
					[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("tc"), alSym("tc"), alSym("tc"), 0},
					[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("th"), alSym("ta"), alSym("tb"), 0},
					[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("te"), alSym("px"), alSym("py"), 0},
					[]any{alSym("call-void"), "rt_w1d_ecc_sqr", alSym("te"), alSym("te"), 1, 0, alSym("tp")},
					[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("te"), alSym("th"), alSym("te"), 0},
					[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("tg"), alSym("ta"), alSym("tb"), 0},
					[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("tf"), alSym("tc"), alSym("tg"), 0},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_mul",
						alSym("px"),
						alSym("te"),
						alSym("tf"),
						0,
						alSym("tp"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_mul",
						alSym("py"),
						alSym("tg"),
						alSym("th"),
						0,
						alSym("tp"),
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_mul",
						alSym("pz"),
						alSym("tf"),
						alSym("tg"),
						0,
						alSym("tp"),
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("want_t"), 0},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_mul",
						alSym("pt"),
						alSym("te"),
						alSym("th"),
						0,
						alSym("tp"),
					},
				},
				[]any{alSym("memset"), alSym("st"), 0, 288},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_ed_add_sw",
			[]any{
				[]any{alSym("pp"), alSym("i64")},
				[]any{alSym("qp"), alSym("i64")},
				[]any{alSym("neg"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 384}},
					[]any{alSym("ta"), alSym("i64"), []any{alSym("ptr->i64"), alSym("st")}},
					[]any{alSym("tb"), alSym("i64"), []any{alSym("+"), alSym("ta"), 32}},
					[]any{alSym("tc"), alSym("i64"), []any{alSym("+"), alSym("ta"), 64}},
					[]any{alSym("td"), alSym("i64"), []any{alSym("+"), alSym("ta"), 96}},
					[]any{alSym("te"), alSym("i64"), []any{alSym("+"), alSym("ta"), 128}},
					[]any{alSym("tf"), alSym("i64"), []any{alSym("+"), alSym("ta"), 160}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("+"), alSym("ta"), 192}},
					[]any{alSym("th"), alSym("i64"), []any{alSym("+"), alSym("ta"), 224}},
					[]any{alSym("q0"), alSym("i64"), []any{alSym("+"), alSym("ta"), 256}},
					[]any{alSym("q1"), alSym("i64"), []any{alSym("+"), alSym("ta"), 288}},
					[]any{alSym("tp"), alSym("i64"), []any{alSym("+"), alSym("ta"), 320}},
					[]any{alSym("px"), alSym("i64"), alSym("pp")},
					[]any{alSym("py"), alSym("i64"), []any{alSym("+"), alSym("pp"), 32}},
					[]any{alSym("pz"), alSym("i64"), []any{alSym("+"), alSym("pp"), 64}},
					[]any{alSym("pt"), alSym("i64"), []any{alSym("+"), alSym("pp"), 96}},
					[]any{alSym("m"), alSym("i64"), []any{alSym("-"), 0, []any{alSym("and"), alSym("neg"), 1}}},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("q0")},
					[]any{alSym("i64->ptr"), alSym("qp")},
					32,
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), alSym("q1")},
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("qp"), 32}},
					32,
				},
				[]any{alSym("call-void"), "rt_w1d_ecc_cswap", alSym("q0"), alSym("q1"), 4, alSym("m")},
				[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("ta"), alSym("py"), alSym("px"), 0},
				[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("tb"), alSym("py"), alSym("px"), 0},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_mul",
					alSym("ta"),
					alSym("ta"),
					alSym("q1"),
					0,
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_mul",
					alSym("tb"),
					alSym("tb"),
					alSym("q0"),
					0,
					alSym("tp"),
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 2}, 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("call-void"),
							"rt_w1d_ecc_mul",
							alSym("tc"),
							alSym("pt"),
							[]any{alSym("+"), alSym("qp"), 96},
							0,
							alSym("tp"),
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_ecc_mul",
							alSym("td"),
							alSym("pz"),
							[]any{alSym("+"), alSym("qp"), 64},
							0,
							alSym("tp"),
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("call-void"),
							"rt_w1d_ecc_mul",
							alSym("tc"),
							alSym("pt"),
							[]any{alSym("+"), alSym("qp"), 64},
							0,
							alSym("tp"),
						},
						[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("td"), alSym("pz"), alSym("pz"), 0},
					},
				},
				[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("te"), alSym("tb"), alSym("ta"), 0},
				[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("th"), alSym("tb"), alSym("ta"), 0},
				[]any{alSym("call-void"), "rt_w1d_ecc_sub", alSym("tf"), alSym("td"), alSym("tc"), 0},
				[]any{alSym("call-void"), "rt_w1d_ecc_add", alSym("tg"), alSym("td"), alSym("tc"), 0},
				[]any{alSym("call-void"), "rt_w1d_ecc_cswap", alSym("tf"), alSym("tg"), 4, alSym("m")},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_mul",
					alSym("px"),
					alSym("te"),
					alSym("tf"),
					0,
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_mul",
					alSym("py"),
					alSym("tg"),
					alSym("th"),
					0,
					alSym("tp"),
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_mul",
					alSym("pz"),
					alSym("tf"),
					alSym("tg"),
					0,
					alSym("tp"),
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 1}, 0},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_mul",
						alSym("pt"),
						alSym("te"),
						alSym("th"),
						0,
						alSym("tp"),
					},
				},
				[]any{alSym("memset"), alSym("st"), 0, 384},
			},
		},
	}
}

// Constant-time safegcd scalar inversion mod P-256 group order N (op 14).
// local
func xaAirRtW1dEccInv() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_inv_n",
			[]any{[]any{alSym("dp"), alSym("i64")}, []any{alSym("ap"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("st"), alSym("ptr"), []any{alSym("alloca"), 400}},
					[]any{alSym("fp"), alSym("ptr"), alSym("st")},
					[]any{alSym("gp"), alSym("ptr"), []any{alSym("ptr+"), alSym("st"), 80}},
					[]any{alSym("dv"), alSym("ptr"), []any{alSym("ptr+"), alSym("st"), 160}},
					[]any{alSym("ev"), alSym("ptr"), []any{alSym("ptr+"), alSym("st"), 240}},
					[]any{alSym("mp"), alSym("ptr"), []any{alSym("ptr+"), alSym("st"), 320}},
					[]any{alSym("src"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ap")}},
					[]any{alSym("dst"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("mask"), alSym("i64"), 67108863},
					[]any{alSym("delta"), alSym("i64"), 1},
					[]any{alSym("k"), alSym("i64"), 0},
				},
				[]any{alSym("memset"), alSym("st"), 0, 400},
				[]any{alSym("store"), alSym("i64"), alSym("mp"), 0, 6497617},
				[]any{alSym("store"), alSym("i64"), alSym("mp"), 8, 41070783},
				[]any{alSym("store"), alSym("i64"), alSym("mp"), 16, 32001851},
				[]any{alSym("store"), alSym("i64"), alSym("mp"), 24, 45522014},
				[]any{alSym("store"), alSym("i64"), alSym("mp"), 32, 62711546},
				[]any{alSym("store"), alSym("i64"), alSym("mp"), 40, alSym("mask")},
				[]any{alSym("store"), alSym("i64"), alSym("mp"), 48, alSym("mask")},
				[]any{alSym("store"), alSym("i64"), alSym("mp"), 56, 1023},
				[]any{alSym("store"), alSym("i64"), alSym("mp"), 64, 67043328},
				[]any{alSym("store"), alSym("i64"), alSym("mp"), 72, 4194303},
				[]any{alSym("memcpy"), alSym("fp"), alSym("mp"), 80},
				[]any{alSym("store"), alSym("i64"), alSym("ev"), 0, 1},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("j"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("j"), 5},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("w"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), alSym("src"), []any{alSym("shl"), alSym("j"), 3}},
								},
								[]any{alSym("o"), alSym("i64"), []any{alSym("shl"), alSym("j"), 4}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("gp"),
								alSym("o"),
								[]any{alSym("and"), alSym("w"), alSym("mask")},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("gp"),
								[]any{alSym("+"), alSym("o"), 8},
								[]any{alSym("and"), []any{alSym("shr"), alSym("w"), 26}, alSym("mask")},
							},
						},
						[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("k"), 23},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("f0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fp"), 0}},
							[]any{alSym("g0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("gp"), 0}},
							[]any{alSym("u"), alSym("i64"), 1},
							[]any{alSym("v"), alSym("i64"), 0},
							[]any{alSym("q"), alSym("i64"), 0},
							[]any{alSym("r"), alSym("i64"), 1},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), 26},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("x"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{alSym("sar"), []any{alSym("-"), 0, alSym("delta")}, 63},
											[]any{alSym("-"), 0, []any{alSym("and"), alSym("g0"), 1}},
										},
									},
									[]any{
										alSym("nf"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											alSym("f0"),
											[]any{alSym("and"), alSym("x"), []any{alSym("xor"), alSym("f0"), alSym("g0")}},
										},
									},
									[]any{
										alSym("ng"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											alSym("g0"),
											[]any{
												alSym("and"),
												alSym("x"),
												[]any{alSym("xor"), alSym("g0"), []any{alSym("-"), 0, alSym("f0")}},
											},
										},
									},
									[]any{
										alSym("nu"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											alSym("u"),
											[]any{alSym("and"), alSym("x"), []any{alSym("xor"), alSym("u"), alSym("q")}},
										},
									},
									[]any{
										alSym("nv"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											alSym("v"),
											[]any{alSym("and"), alSym("x"), []any{alSym("xor"), alSym("v"), alSym("r")}},
										},
									},
									[]any{
										alSym("nq"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											alSym("q"),
											[]any{
												alSym("and"),
												alSym("x"),
												[]any{alSym("xor"), alSym("q"), []any{alSym("-"), 0, alSym("u")}},
											},
										},
									},
									[]any{
										alSym("nr"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											alSym("r"),
											[]any{
												alSym("and"),
												alSym("x"),
												[]any{alSym("xor"), alSym("r"), []any{alSym("-"), 0, alSym("v")}},
											},
										},
									},
									[]any{alSym("c"), alSym("i64"), []any{alSym("-"), 0, []any{alSym("and"), alSym("ng"), 1}}},
								},
								[]any{
									alSym("set!"),
									alSym("delta"),
									[]any{
										alSym("+"),
										[]any{
											alSym("xor"),
											alSym("delta"),
											[]any{
												alSym("and"),
												alSym("x"),
												[]any{alSym("xor"), alSym("delta"), []any{alSym("-"), 0, alSym("delta")}},
											},
										},
										2,
									},
								},
								[]any{alSym("set!"), alSym("f0"), alSym("nf")},
								[]any{
									alSym("set!"),
									alSym("g0"),
									[]any{
										alSym("sar"),
										[]any{alSym("+"), alSym("ng"), []any{alSym("and"), alSym("nf"), alSym("c")}},
										1,
									},
								},
								[]any{alSym("set!"), alSym("u"), []any{alSym("shl"), alSym("nu"), 1}},
								[]any{alSym("set!"), alSym("v"), []any{alSym("shl"), alSym("nv"), 1}},
								[]any{
									alSym("set!"),
									alSym("q"),
									[]any{alSym("+"), alSym("nq"), []any{alSym("and"), alSym("nu"), alSym("c")}},
								},
								[]any{
									alSym("set!"),
									alSym("r"),
									[]any{alSym("+"), alSym("nr"), []any{alSym("and"), alSym("nv"), alSym("c")}},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cf"),
									alSym("i64"),
									[]any{
										alSym("sar"),
										[]any{
											alSym("+"),
											[]any{alSym("*"), alSym("u"), []any{alSym("load"), alSym("i64"), alSym("fp"), 0}},
											[]any{alSym("*"), alSym("v"), []any{alSym("load"), alSym("i64"), alSym("gp"), 0}},
										},
										26,
									},
								},
								[]any{
									alSym("cg"),
									alSym("i64"),
									[]any{
										alSym("sar"),
										[]any{
											alSym("+"),
											[]any{alSym("*"), alSym("q"), []any{alSym("load"), alSym("i64"), alSym("fp"), 0}},
											[]any{alSym("*"), alSym("r"), []any{alSym("load"), alSym("i64"), alSym("gp"), 0}},
										},
										26,
									},
								},
								[]any{alSym("j"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("j"), 9},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("o"), alSym("i64"), []any{alSym("shl"), alSym("j"), 3}},
										[]any{alSym("o1"), alSym("i64"), []any{alSym("+"), alSym("o"), 8}},
										[]any{alSym("fj"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fp"), alSym("o1")}},
										[]any{alSym("gj"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("gp"), alSym("o1")}},
										[]any{
											alSym("af"),
											alSym("i64"),
											[]any{
												alSym("+"),
												[]any{
													alSym("+"),
													[]any{alSym("*"), alSym("u"), alSym("fj")},
													[]any{alSym("*"), alSym("v"), alSym("gj")},
												},
												alSym("cf"),
											},
										},
										[]any{
											alSym("ag"),
											alSym("i64"),
											[]any{
												alSym("+"),
												[]any{
													alSym("+"),
													[]any{alSym("*"), alSym("q"), alSym("fj")},
													[]any{alSym("*"), alSym("r"), alSym("gj")},
												},
												alSym("cg"),
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("fp"),
										alSym("o"),
										[]any{alSym("and"), alSym("af"), alSym("mask")},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("gp"),
										alSym("o"),
										[]any{alSym("and"), alSym("ag"), alSym("mask")},
									},
									[]any{alSym("set!"), alSym("cf"), []any{alSym("sar"), alSym("af"), 26}},
									[]any{alSym("set!"), alSym("cg"), []any{alSym("sar"), alSym("ag"), 26}},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							},
							[]any{alSym("store"), alSym("i64"), alSym("fp"), 72, alSym("cf")},
							[]any{alSym("store"), alSym("i64"), alSym("gp"), 72, alSym("cg")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sd"),
									alSym("i64"),
									[]any{alSym("sar"), []any{alSym("load"), alSym("i64"), alSym("dv"), 72}, 63},
								},
								[]any{
									alSym("se"),
									alSym("i64"),
									[]any{alSym("sar"), []any{alSym("load"), alSym("i64"), alSym("ev"), 72}, 63},
								},
								[]any{alSym("d0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dv"), 0}},
								[]any{alSym("e0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ev"), 0}},
								[]any{
									alSym("md0"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("and"), alSym("u"), alSym("sd")},
										[]any{alSym("and"), alSym("v"), alSym("se")},
									},
								},
								[]any{
									alSym("me0"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("and"), alSym("q"), alSym("sd")},
										[]any{alSym("and"), alSym("r"), alSym("se")},
									},
								},
								[]any{
									alSym("ud0"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("*"), alSym("u"), alSym("d0")},
										[]any{alSym("*"), alSym("v"), alSym("e0")},
									},
								},
								[]any{
									alSym("qd0"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("*"), alSym("q"), alSym("d0")},
										[]any{alSym("*"), alSym("r"), alSym("e0")},
									},
								},
								[]any{
									alSym("md"),
									alSym("i64"),
									[]any{
										alSym("-"),
										alSym("md0"),
										[]any{
											alSym("and"),
											[]any{
												alSym("+"),
												[]any{alSym("*"), 33506225, []any{alSym("and"), alSym("ud0"), alSym("mask")}},
												alSym("md0"),
											},
											alSym("mask"),
										},
									},
								},
								[]any{
									alSym("me"),
									alSym("i64"),
									[]any{
										alSym("-"),
										alSym("me0"),
										[]any{
											alSym("and"),
											[]any{
												alSym("+"),
												[]any{alSym("*"), 33506225, []any{alSym("and"), alSym("qd0"), alSym("mask")}},
												alSym("me0"),
											},
											alSym("mask"),
										},
									},
								},
								[]any{
									alSym("cd"),
									alSym("i64"),
									[]any{
										alSym("sar"),
										[]any{alSym("+"), alSym("ud0"), []any{alSym("*"), alSym("md"), 6497617}},
										26,
									},
								},
								[]any{
									alSym("ce"),
									alSym("i64"),
									[]any{
										alSym("sar"),
										[]any{alSym("+"), alSym("qd0"), []any{alSym("*"), alSym("me"), 6497617}},
										26,
									},
								},
								[]any{alSym("j"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("j"), 9},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("o"), alSym("i64"), []any{alSym("shl"), alSym("j"), 3}},
										[]any{alSym("o1"), alSym("i64"), []any{alSym("+"), alSym("o"), 8}},
										[]any{alSym("dj"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dv"), alSym("o1")}},
										[]any{alSym("ej"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ev"), alSym("o1")}},
										[]any{alSym("mj"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), alSym("o1")}},
										[]any{
											alSym("ad"),
											alSym("i64"),
											[]any{
												alSym("+"),
												[]any{
													alSym("+"),
													[]any{alSym("*"), alSym("u"), alSym("dj")},
													[]any{alSym("*"), alSym("v"), alSym("ej")},
												},
												[]any{alSym("+"), []any{alSym("*"), alSym("md"), alSym("mj")}, alSym("cd")},
											},
										},
										[]any{
											alSym("ae"),
											alSym("i64"),
											[]any{
												alSym("+"),
												[]any{
													alSym("+"),
													[]any{alSym("*"), alSym("q"), alSym("dj")},
													[]any{alSym("*"), alSym("r"), alSym("ej")},
												},
												[]any{alSym("+"), []any{alSym("*"), alSym("me"), alSym("mj")}, alSym("ce")},
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dv"),
										alSym("o"),
										[]any{alSym("and"), alSym("ad"), alSym("mask")},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("ev"),
										alSym("o"),
										[]any{alSym("and"), alSym("ae"), alSym("mask")},
									},
									[]any{alSym("set!"), alSym("cd"), []any{alSym("sar"), alSym("ad"), 26}},
									[]any{alSym("set!"), alSym("ce"), []any{alSym("sar"), alSym("ae"), 26}},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							},
							[]any{alSym("store"), alSym("i64"), alSym("dv"), 72, alSym("cd")},
							[]any{alSym("store"), alSym("i64"), alSym("ev"), 72, alSym("ce")},
						},
					},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("sf"),
							alSym("i64"),
							[]any{alSym("sar"), []any{alSym("load"), alSym("i64"), alSym("fp"), 72}, 63},
						},
						[]any{alSym("pass"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("pass"), 3},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("m"),
									alSym("i64"),
									[]any{
										alSym("select"),
										[]any{alSym("=="), alSym("pass"), 1},
										alSym("sf"),
										[]any{alSym("sar"), []any{alSym("load"), alSym("i64"), alSym("dv"), 72}, 63},
									},
								},
								[]any{alSym("c"), alSym("i64"), 0},
								[]any{alSym("j"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("j"), 10},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("o"), alSym("i64"), []any{alSym("shl"), alSym("j"), 3}},
										[]any{alSym("dj"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dv"), alSym("o")}},
										[]any{
											alSym("tv"),
											alSym("i64"),
											[]any{
												alSym("+"),
												alSym("c"),
												[]any{
													alSym("select"),
													[]any{alSym("=="), alSym("pass"), 1},
													[]any{alSym("-"), []any{alSym("xor"), alSym("dj"), alSym("m")}, alSym("m")},
													[]any{
														alSym("+"),
														alSym("dj"),
														[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("mp"), alSym("o")}, alSym("m")},
													},
												},
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dv"),
										alSym("o"),
										[]any{
											alSym("select"),
											[]any{alSym("=="), alSym("j"), 9},
											alSym("tv"),
											[]any{alSym("and"), alSym("tv"), alSym("mask")},
										},
									},
									[]any{alSym("set!"), alSym("c"), []any{alSym("sar"), alSym("tv"), 26}},
								},
								[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							},
						},
						[]any{alSym("set!"), alSym("pass"), []any{alSym("+"), alSym("pass"), 1}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("j"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("j"), 5},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("o"), alSym("i64"), []any{alSym("shl"), alSym("j"), 4}}},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("dst"),
								[]any{alSym("shl"), alSym("j"), 3},
								[]any{
									alSym("or"),
									[]any{alSym("load"), alSym("i64"), alSym("dv"), alSym("o")},
									[]any{
										alSym("shl"),
										[]any{alSym("load"), alSym("i64"), alSym("dv"), []any{alSym("+"), alSym("o"), 8}},
										26,
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
					},
				},
				[]any{alSym("memset"), alSym("st"), 0, 400},
			},
		},
	}
}

// Public-data binary extended GCD mod P-256 order N (op 14, f = 0; verify only).
// local
func xaAirRtW1dEccInvPub() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_halve_n",
			[]any{[]any{alSym("p"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("x0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 0}},
					[]any{alSym("x1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 8}},
					[]any{alSym("x2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 16}},
					[]any{alSym("x3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 24}},
					[]any{alSym("odd"), alSym("i64"), []any{alSym("and"), alSym("x0"), 1}},
					[]any{
						alSym("r0"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shr"), alSym("x0"), 1}, []any{alSym("shl"), alSym("x1"), 63}},
					},
					[]any{
						alSym("r1"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shr"), alSym("x1"), 1}, []any{alSym("shl"), alSym("x2"), 63}},
					},
					[]any{
						alSym("r2"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shr"), alSym("x2"), 1}, []any{alSym("shl"), alSym("x3"), 63}},
					},
					[]any{alSym("r3"), alSym("i64"), []any{alSym("shr"), alSym("x3"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("odd"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("t0"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("r0"),
									[]any{alSym("or"), []any{alSym("shl"), 2044519777, 32}, 2117178025},
								},
							},
							[]any{
								alSym("c0"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("t0"), alSym("r0")}, 1, 0},
							},
							[]any{
								alSym("t1a"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("r1"),
									[]any{alSym("or"), []any{alSym("shl"), 3732110678, 32}, 3549155138},
								},
							},
							[]any{alSym("t1"), alSym("i64"), []any{alSym("+"), alSym("t1a"), alSym("c0")}},
							[]any{
								alSym("c1"),
								alSym("i64"),
								[]any{
									alSym("or"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("t1a"), alSym("r1")}, 1, 0},
									[]any{alSym("select"), []any{alSym("u<"), alSym("t1"), alSym("c0")}, 1, 0},
								},
							},
							[]any{alSym("t2a"), alSym("i64"), []any{alSym("+"), alSym("r2"), []any{alSym("shr"), -1, 1}}},
							[]any{alSym("t2"), alSym("i64"), []any{alSym("+"), alSym("t2a"), alSym("c1")}},
							[]any{
								alSym("c2"),
								alSym("i64"),
								[]any{
									alSym("or"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("t2a"), alSym("r2")}, 1, 0},
									[]any{alSym("select"), []any{alSym("u<"), alSym("t2"), alSym("c1")}, 1, 0},
								},
							},
						},
						[]any{alSym("set!"), alSym("r0"), alSym("t0")},
						[]any{alSym("set!"), alSym("r1"), alSym("t1")},
						[]any{alSym("set!"), alSym("r2"), alSym("t2")},
						[]any{
							alSym("set!"),
							alSym("r3"),
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									alSym("r3"),
									[]any{alSym("or"), []any{alSym("shl"), 2147483647, 32}, 2147483648},
								},
								alSym("c2"),
							},
						},
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 0, alSym("r0")},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 8, alSym("r1")},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 16, alSym("r2")},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 24, alSym("r3")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_sub_n",
			[]any{[]any{alSym("a"), alSym("ptr")}, []any{alSym("b"), alSym("ptr")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("a0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), 0}},
					[]any{alSym("a1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), 8}},
					[]any{alSym("a2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), 16}},
					[]any{alSym("a3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("a"), 24}},
					[]any{alSym("b0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("b"), 0}},
					[]any{alSym("b1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("b"), 8}},
					[]any{alSym("b2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("b"), 16}},
					[]any{alSym("b3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("b"), 24}},
					[]any{
						alSym("e0"),
						alSym("i64"),
						[]any{alSym("select"), []any{alSym("u<"), alSym("a0"), alSym("b0")}, 1, 0},
					},
					[]any{alSym("r0"), alSym("i64"), []any{alSym("-"), alSym("a0"), alSym("b0")}},
					[]any{alSym("r1a"), alSym("i64"), []any{alSym("-"), alSym("a1"), alSym("b1")}},
					[]any{
						alSym("e1"),
						alSym("i64"),
						[]any{
							alSym("or"),
							[]any{alSym("select"), []any{alSym("u<"), alSym("a1"), alSym("b1")}, 1, 0},
							[]any{alSym("select"), []any{alSym("u<"), alSym("r1a"), alSym("e0")}, 1, 0},
						},
					},
					[]any{alSym("r1"), alSym("i64"), []any{alSym("-"), alSym("r1a"), alSym("e0")}},
					[]any{alSym("r2a"), alSym("i64"), []any{alSym("-"), alSym("a2"), alSym("b2")}},
					[]any{
						alSym("e2"),
						alSym("i64"),
						[]any{
							alSym("or"),
							[]any{alSym("select"), []any{alSym("u<"), alSym("a2"), alSym("b2")}, 1, 0},
							[]any{alSym("select"), []any{alSym("u<"), alSym("r2a"), alSym("e1")}, 1, 0},
						},
					},
					[]any{alSym("r2"), alSym("i64"), []any{alSym("-"), alSym("r2a"), alSym("e1")}},
					[]any{alSym("r3a"), alSym("i64"), []any{alSym("-"), alSym("a3"), alSym("b3")}},
					[]any{
						alSym("e3"),
						alSym("i64"),
						[]any{
							alSym("or"),
							[]any{alSym("select"), []any{alSym("u<"), alSym("a3"), alSym("b3")}, 1, 0},
							[]any{alSym("select"), []any{alSym("u<"), alSym("r3a"), alSym("e2")}, 1, 0},
						},
					},
					[]any{alSym("r3"), alSym("i64"), []any{alSym("-"), alSym("r3a"), alSym("e2")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("e3"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("t0"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("r0"),
									[]any{alSym("or"), []any{alSym("shl"), 4089039554, 32}, 4234356049},
								},
							},
							[]any{
								alSym("c0"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("u<"), alSym("t0"), alSym("r0")}, 1, 0},
							},
							[]any{
								alSym("t1a"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("r1"),
									[]any{alSym("or"), []any{alSym("shl"), 3169254061, 32}, 2803342980},
								},
							},
							[]any{alSym("t1"), alSym("i64"), []any{alSym("+"), alSym("t1a"), alSym("c0")}},
							[]any{
								alSym("c1"),
								alSym("i64"),
								[]any{
									alSym("or"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("t1a"), alSym("r1")}, 1, 0},
									[]any{alSym("select"), []any{alSym("u<"), alSym("t1"), alSym("c0")}, 1, 0},
								},
							},
							[]any{alSym("t2a"), alSym("i64"), []any{alSym("+"), alSym("r2"), -1}},
							[]any{alSym("t2"), alSym("i64"), []any{alSym("+"), alSym("t2a"), alSym("c1")}},
							[]any{
								alSym("c2"),
								alSym("i64"),
								[]any{
									alSym("or"),
									[]any{alSym("select"), []any{alSym("u<"), alSym("t2a"), alSym("r2")}, 1, 0},
									[]any{alSym("select"), []any{alSym("u<"), alSym("t2"), alSym("c1")}, 1, 0},
								},
							},
						},
						[]any{alSym("set!"), alSym("r0"), alSym("t0")},
						[]any{alSym("set!"), alSym("r1"), alSym("t1")},
						[]any{alSym("set!"), alSym("r2"), alSym("t2")},
						[]any{
							alSym("set!"),
							alSym("r3"),
							[]any{alSym("+"), []any{alSym("+"), alSym("r3"), -4294967296}, alSym("c2")},
						},
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("a"), 0, alSym("r0")},
				[]any{alSym("store"), alSym("i64"), alSym("a"), 8, alSym("r1")},
				[]any{alSym("store"), alSym("i64"), alSym("a"), 16, alSym("r2")},
				[]any{alSym("store"), alSym("i64"), alSym("a"), 24, alSym("r3")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_inv_n_pub",
			[]any{[]any{alSym("dp"), alSym("i64")}, []any{alSym("ap"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("xy"), alSym("ptr"), []any{alSym("alloca"), 64}},
					[]any{alSym("xp"), alSym("ptr"), alSym("xy")},
					[]any{alSym("yp"), alSym("ptr"), []any{alSym("ptr+"), alSym("xy"), 32}},
					[]any{alSym("s"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ap")}},
					[]any{alSym("dst"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dp")}},
					[]any{alSym("a0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("s"), 0}},
					[]any{alSym("a1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("s"), 8}},
					[]any{alSym("a2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("s"), 16}},
					[]any{alSym("a3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("s"), 24}},
					[]any{alSym("a4"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("s"), 32}},
					[]any{
						alSym("u0"),
						alSym("i64"),
						[]any{alSym("or"), alSym("a0"), []any{alSym("shl"), alSym("a1"), 52}},
					},
					[]any{
						alSym("u1"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shr"), alSym("a1"), 12}, []any{alSym("shl"), alSym("a2"), 40}},
					},
					[]any{
						alSym("u2"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shr"), alSym("a2"), 24}, []any{alSym("shl"), alSym("a3"), 28}},
					},
					[]any{
						alSym("u3"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shr"), alSym("a3"), 36}, []any{alSym("shl"), alSym("a4"), 16}},
					},
					[]any{
						alSym("v0"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shl"), 4089039554, 32}, 4234356049},
					},
					[]any{
						alSym("v1"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shl"), 3169254061, 32}, 2803342980},
					},
					[]any{alSym("v2"), alSym("i64"), -1},
					[]any{alSym("v3"), alSym("i64"), -4294967296},
				},
				[]any{alSym("memset"), alSym("xy"), 0, 64},
				[]any{alSym("store"), alSym("i64"), alSym("xp"), 0, 1},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("or"),
							alSym("u0"),
							[]any{alSym("or"), alSym("u1"), []any{alSym("or"), alSym("u2"), alSym("u3")}},
						},
						0,
					},
					[]any{
						alSym("while"),
						[]any{
							alSym("and"),
							[]any{
								alSym("and"),
								[]any{
									alSym("!="),
									[]any{
										alSym("or"),
										alSym("u0"),
										[]any{alSym("or"), alSym("u1"), []any{alSym("or"), alSym("u2"), alSym("u3")}},
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("or"),
										alSym("v0"),
										[]any{alSym("or"), alSym("v1"), []any{alSym("or"), alSym("v2"), alSym("v3")}},
									},
									0,
								},
							},
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("u0"), 1},
									[]any{
										alSym("!="),
										[]any{alSym("or"), alSym("u1"), []any{alSym("or"), alSym("u2"), alSym("u3")}},
										0,
									},
								},
								[]any{
									alSym("or"),
									[]any{alSym("!="), alSym("v0"), 1},
									[]any{
										alSym("!="),
										[]any{alSym("or"), alSym("v1"), []any{alSym("or"), alSym("v2"), alSym("v3")}},
										0,
									},
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), []any{alSym("and"), alSym("u0"), 1}, 0},
								[]any{
									alSym("!="),
									[]any{
										alSym("or"),
										alSym("u0"),
										[]any{alSym("or"), alSym("u1"), []any{alSym("or"), alSym("u2"), alSym("u3")}},
									},
									0,
								},
							},
							[]any{
								alSym("set!"),
								alSym("u0"),
								[]any{alSym("or"), []any{alSym("shr"), alSym("u0"), 1}, []any{alSym("shl"), alSym("u1"), 63}},
							},
							[]any{
								alSym("set!"),
								alSym("u1"),
								[]any{alSym("or"), []any{alSym("shr"), alSym("u1"), 1}, []any{alSym("shl"), alSym("u2"), 63}},
							},
							[]any{
								alSym("set!"),
								alSym("u2"),
								[]any{alSym("or"), []any{alSym("shr"), alSym("u2"), 1}, []any{alSym("shl"), alSym("u3"), 63}},
							},
							[]any{alSym("set!"), alSym("u3"), []any{alSym("shr"), alSym("u3"), 1}},
							[]any{alSym("call-void"), "rt_w1d_ecc_halve_n", alSym("xp")},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), []any{alSym("and"), alSym("v0"), 1}, 0},
								[]any{
									alSym("!="),
									[]any{
										alSym("or"),
										alSym("v0"),
										[]any{alSym("or"), alSym("v1"), []any{alSym("or"), alSym("v2"), alSym("v3")}},
									},
									0,
								},
							},
							[]any{
								alSym("set!"),
								alSym("v0"),
								[]any{alSym("or"), []any{alSym("shr"), alSym("v0"), 1}, []any{alSym("shl"), alSym("v1"), 63}},
							},
							[]any{
								alSym("set!"),
								alSym("v1"),
								[]any{alSym("or"), []any{alSym("shr"), alSym("v1"), 1}, []any{alSym("shl"), alSym("v2"), 63}},
							},
							[]any{
								alSym("set!"),
								alSym("v2"),
								[]any{alSym("or"), []any{alSym("shr"), alSym("v2"), 1}, []any{alSym("shl"), alSym("v3"), 63}},
							},
							[]any{alSym("set!"), alSym("v3"), []any{alSym("shr"), alSym("v3"), 1}},
							[]any{alSym("call-void"), "rt_w1d_ecc_halve_n", alSym("yp")},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ge"),
									alSym("i64"),
									[]any{
										alSym("select"),
										[]any{alSym("!="), alSym("u3"), alSym("v3")},
										[]any{alSym("select"), []any{alSym("u>"), alSym("u3"), alSym("v3")}, 1, 0},
										[]any{
											alSym("select"),
											[]any{alSym("!="), alSym("u2"), alSym("v2")},
											[]any{alSym("select"), []any{alSym("u>"), alSym("u2"), alSym("v2")}, 1, 0},
											[]any{
												alSym("select"),
												[]any{alSym("!="), alSym("u1"), alSym("v1")},
												[]any{alSym("select"), []any{alSym("u>"), alSym("u1"), alSym("v1")}, 1, 0},
												[]any{alSym("select"), []any{alSym("u>="), alSym("u0"), alSym("v0")}, 1, 0},
											},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("ge"), 0},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("b0"),
											alSym("i64"),
											[]any{alSym("select"), []any{alSym("u<"), alSym("u0"), alSym("v0")}, 1, 0},
										},
										[]any{alSym("d0"), alSym("i64"), []any{alSym("-"), alSym("u0"), alSym("v0")}},
										[]any{alSym("d1a"), alSym("i64"), []any{alSym("-"), alSym("u1"), alSym("v1")}},
										[]any{
											alSym("b1"),
											alSym("i64"),
											[]any{
												alSym("or"),
												[]any{alSym("select"), []any{alSym("u<"), alSym("u1"), alSym("v1")}, 1, 0},
												[]any{alSym("select"), []any{alSym("u<"), alSym("d1a"), alSym("b0")}, 1, 0},
											},
										},
										[]any{alSym("d1"), alSym("i64"), []any{alSym("-"), alSym("d1a"), alSym("b0")}},
										[]any{alSym("d2a"), alSym("i64"), []any{alSym("-"), alSym("u2"), alSym("v2")}},
										[]any{
											alSym("b2"),
											alSym("i64"),
											[]any{
												alSym("or"),
												[]any{alSym("select"), []any{alSym("u<"), alSym("u2"), alSym("v2")}, 1, 0},
												[]any{alSym("select"), []any{alSym("u<"), alSym("d2a"), alSym("b1")}, 1, 0},
											},
										},
										[]any{alSym("d2"), alSym("i64"), []any{alSym("-"), alSym("d2a"), alSym("b1")}},
									},
									[]any{alSym("set!"), alSym("u0"), alSym("d0")},
									[]any{alSym("set!"), alSym("u1"), alSym("d1")},
									[]any{alSym("set!"), alSym("u2"), alSym("d2")},
									[]any{
										alSym("set!"),
										alSym("u3"),
										[]any{alSym("-"), []any{alSym("-"), alSym("u3"), alSym("v3")}, alSym("b2")},
									},
									[]any{alSym("call-void"), "rt_w1d_ecc_sub_n", alSym("xp"), alSym("yp")},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("b0"),
											alSym("i64"),
											[]any{alSym("select"), []any{alSym("u<"), alSym("v0"), alSym("u0")}, 1, 0},
										},
										[]any{alSym("d0"), alSym("i64"), []any{alSym("-"), alSym("v0"), alSym("u0")}},
										[]any{alSym("d1a"), alSym("i64"), []any{alSym("-"), alSym("v1"), alSym("u1")}},
										[]any{
											alSym("b1"),
											alSym("i64"),
											[]any{
												alSym("or"),
												[]any{alSym("select"), []any{alSym("u<"), alSym("v1"), alSym("u1")}, 1, 0},
												[]any{alSym("select"), []any{alSym("u<"), alSym("d1a"), alSym("b0")}, 1, 0},
											},
										},
										[]any{alSym("d1"), alSym("i64"), []any{alSym("-"), alSym("d1a"), alSym("b0")}},
										[]any{alSym("d2a"), alSym("i64"), []any{alSym("-"), alSym("v2"), alSym("u2")}},
										[]any{
											alSym("b2"),
											alSym("i64"),
											[]any{
												alSym("or"),
												[]any{alSym("select"), []any{alSym("u<"), alSym("v2"), alSym("u2")}, 1, 0},
												[]any{alSym("select"), []any{alSym("u<"), alSym("d2a"), alSym("b1")}, 1, 0},
											},
										},
										[]any{alSym("d2"), alSym("i64"), []any{alSym("-"), alSym("d2a"), alSym("b1")}},
									},
									[]any{alSym("set!"), alSym("v0"), alSym("d0")},
									[]any{alSym("set!"), alSym("v1"), alSym("d1")},
									[]any{alSym("set!"), alSym("v2"), alSym("d2")},
									[]any{
										alSym("set!"),
										alSym("v3"),
										[]any{alSym("-"), []any{alSym("-"), alSym("v3"), alSym("u3")}, alSym("b2")},
									},
									[]any{alSym("call-void"), "rt_w1d_ecc_sub_n", alSym("yp"), alSym("xp")},
								},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("rp"),
							alSym("ptr"),
							[]any{
								alSym("select"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("u0"), 1},
									[]any{
										alSym("=="),
										[]any{alSym("or"), alSym("u1"), []any{alSym("or"), alSym("u2"), alSym("u3")}},
										0,
									},
								},
								alSym("xp"),
								alSym("yp"),
							},
						},
						[]any{alSym("r0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("rp"), 0}},
						[]any{alSym("r1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("rp"), 8}},
						[]any{alSym("r2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("rp"), 16}},
						[]any{alSym("r3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("rp"), 24}},
						[]any{alSym("m52"), alSym("i64"), 4503599627370495},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("dst"),
						0,
						[]any{alSym("and"), alSym("r0"), alSym("m52")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("dst"),
						8,
						[]any{
							alSym("and"),
							[]any{alSym("or"), []any{alSym("shr"), alSym("r0"), 52}, []any{alSym("shl"), alSym("r1"), 12}},
							alSym("m52"),
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("dst"),
						16,
						[]any{
							alSym("and"),
							[]any{alSym("or"), []any{alSym("shr"), alSym("r1"), 40}, []any{alSym("shl"), alSym("r2"), 24}},
							alSym("m52"),
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("dst"),
						24,
						[]any{
							alSym("and"),
							[]any{alSym("or"), []any{alSym("shr"), alSym("r2"), 28}, []any{alSym("shl"), alSym("r3"), 36}},
							alSym("m52"),
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("dst"), 32, []any{alSym("shr"), alSym("r3"), 16}},
				},
			},
		},
	}
}

// Public-data P-256 and Ed25519 double-scalar Straus loops (op 15).
// local
func xaAirRtW1dEccStraus() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_wnaf52",
			[]any{
				[]any{alSym("out"), alSym("ptr")},
				[]any{alSym("lp"), alSym("ptr")},
				[]any{alSym("w"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("l0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("lp"), 0}},
					[]any{alSym("l1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("lp"), 8}},
					[]any{alSym("l2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("lp"), 16}},
					[]any{alSym("l3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("lp"), 24}},
					[]any{alSym("l4"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("lp"), 32}},
					[]any{alSym("m52"), alSym("i64"), 4503599627370495},
					[]any{alSym("full"), alSym("i64"), []any{alSym("shl"), 1, alSym("w")}},
					[]any{alSym("half"), alSym("i64"), []any{alSym("shl"), 1, []any{alSym("-"), alSym("w"), 1}}},
					[]any{alSym("mask"), alSym("i64"), []any{alSym("-"), []any{alSym("shl"), 1, alSym("w")}, 1}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{alSym("memset"), alSym("out"), 0, 2064},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("<="), alSym("i"), 256},
						[]any{
							alSym("!="),
							[]any{
								alSym("or"),
								[]any{alSym("or"), alSym("l0"), alSym("l1")},
								[]any{alSym("or"), alSym("l2"), []any{alSym("or"), alSym("l3"), alSym("l4")}},
							},
							0,
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("l0"), 1}, 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("u"), alSym("i64"), []any{alSym("and"), alSym("l0"), alSym("mask")}}},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("u"), alSym("half")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("t0"),
											alSym("i64"),
											[]any{alSym("+"), alSym("l0"), []any{alSym("-"), alSym("full"), alSym("u")}},
										},
										[]any{alSym("c0"), alSym("i64"), []any{alSym("shr"), alSym("t0"), 52}},
										[]any{alSym("t1"), alSym("i64"), []any{alSym("+"), alSym("l1"), alSym("c0")}},
										[]any{alSym("c1"), alSym("i64"), []any{alSym("shr"), alSym("t1"), 52}},
										[]any{alSym("t2"), alSym("i64"), []any{alSym("+"), alSym("l2"), alSym("c1")}},
										[]any{alSym("c2"), alSym("i64"), []any{alSym("shr"), alSym("t2"), 52}},
										[]any{alSym("t3"), alSym("i64"), []any{alSym("+"), alSym("l3"), alSym("c2")}},
										[]any{alSym("c3"), alSym("i64"), []any{alSym("shr"), alSym("t3"), 52}},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("out"),
										[]any{alSym("shl"), alSym("i"), 3},
										[]any{alSym("-"), alSym("u"), alSym("full")},
									},
									[]any{alSym("set!"), alSym("l0"), []any{alSym("and"), alSym("t0"), alSym("m52")}},
									[]any{alSym("set!"), alSym("l1"), []any{alSym("and"), alSym("t1"), alSym("m52")}},
									[]any{alSym("set!"), alSym("l2"), []any{alSym("and"), alSym("t2"), alSym("m52")}},
									[]any{alSym("set!"), alSym("l3"), []any{alSym("and"), alSym("t3"), alSym("m52")}},
									[]any{alSym("set!"), alSym("l4"), []any{alSym("+"), alSym("l4"), alSym("c3")}},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("out"),
										[]any{alSym("shl"), alSym("i"), 3},
										alSym("u"),
									},
									[]any{alSym("set!"), alSym("l0"), []any{alSym("-"), alSym("l0"), alSym("u")}},
								},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("l0"),
						[]any{
							alSym("or"),
							[]any{alSym("shr"), alSym("l0"), 1},
							[]any{alSym("shl"), []any{alSym("and"), alSym("l1"), 1}, 51},
						},
					},
					[]any{
						alSym("set!"),
						alSym("l1"),
						[]any{
							alSym("or"),
							[]any{alSym("shr"), alSym("l1"), 1},
							[]any{alSym("shl"), []any{alSym("and"), alSym("l2"), 1}, 51},
						},
					},
					[]any{
						alSym("set!"),
						alSym("l2"),
						[]any{
							alSym("or"),
							[]any{alSym("shr"), alSym("l2"), 1},
							[]any{alSym("shl"), []any{alSym("and"), alSym("l3"), 1}, 51},
						},
					},
					[]any{
						alSym("set!"),
						alSym("l3"),
						[]any{
							alSym("or"),
							[]any{alSym("shr"), alSym("l3"), 1},
							[]any{alSym("shl"), []any{alSym("and"), alSym("l4"), 1}, 51},
						},
					},
					[]any{alSym("set!"), alSym("l4"), []any{alSym("shr"), alSym("l4"), 1}},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p256_set",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("qp"), alSym("i64")},
				[]any{alSym("neg"), alSym("i64")},
				[]any{alSym("z0"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("memcpy"),
				[]any{alSym("i64->ptr"), alSym("sb")},
				[]any{alSym("i64->ptr"), alSym("qp")},
				64,
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("neg"), 0},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("hw"), 0},
					[]any{
						alSym("call-void"),
						"rt_p256_sub_hw",
						[]any{alSym("+"), alSym("sb"), 32},
						alSym("z0"),
						[]any{alSym("+"), alSym("sb"), 32},
					},
					[]any{
						alSym("call-void"),
						"rt_w1d_ecc_sub",
						[]any{alSym("+"), alSym("sb"), 32},
						alSym("z0"),
						[]any{alSym("+"), alSym("sb"), 32},
						1,
					},
				},
			},
			[]any{
				alSym("memcpy"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), 64}},
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), 672}},
				32,
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_p256_straus",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("gp"), alSym("i64")},
				[]any{alSym("u2p"), alSym("i64")},
				[]any{alSym("u1p"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("wq"), alSym("ptr"), []any{alSym("alloca"), 2064}},
					[]any{alSym("wg"), alSym("ptr"), []any{alSym("alloca"), 2064}},
					[]any{alSym("z0"), alSym("ptr"), []any{alSym("alloca"), 32}},
					[]any{alSym("z0i"), alSym("i64"), []any{alSym("ptr->i64"), alSym("z0")}},
					[]any{alSym("stf"), alSym("i64"), []any{alSym("+"), alSym("sb"), 320}},
					[]any{alSym("inf"), alSym("i64"), 1},
					[]any{alSym("drun"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 256},
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_wnaf52",
					alSym("wq"),
					[]any{alSym("i64->ptr"), alSym("u2p")},
					5,
				},
				[]any{
					alSym("call-void"),
					"rt_w1d_ecc_wnaf52",
					alSym("wg"),
					[]any{alSym("i64->ptr"), alSym("u1p")},
					8,
				},
				[]any{alSym("memset"), alSym("z0"), 0, 32},
				[]any{
					alSym("while"),
					[]any{alSym(">="), alSym("i"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("dq"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), alSym("wq"), []any{alSym("shl"), alSym("i"), 3}},
							},
							[]any{
								alSym("dg"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), alSym("wg"), []any{alSym("shl"), alSym("i"), 3}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("=="), alSym("dq"), 0}, []any{alSym("=="), alSym("dg"), 0}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("inf"), 0},
								[]any{alSym("set!"), alSym("drun"), []any{alSym("+"), alSym("drun"), 1}},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("inf"), 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("dn"), alSym("i64"), []any{alSym("+"), alSym("drun"), 1}}},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("hw"), 0},
											[]any{alSym("call-void"), "rt_p256_dbl_hw", alSym("sb"), alSym("dn")},
											[]any{alSym("call-void"), "rt_w1d_ecc_p256_dbl_sw", alSym("sb"), alSym("dn")},
										},
									},
								},
								[]any{alSym("set!"), alSym("drun"), 0},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("dq"), 0},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("neg"),
												alSym("i64"),
												[]any{alSym("select"), []any{alSym("<"), alSym("dq"), 0}, 1, 0},
											},
											[]any{
												alSym("idx"),
												alSym("i64"),
												[]any{
													alSym("and"),
													[]any{
														alSym("shr"),
														[]any{
															alSym("select"),
															[]any{alSym("<"), alSym("dq"), 0},
															[]any{alSym("-"), 0, alSym("dq")},
															alSym("dq"),
														},
														1,
													},
													7,
												},
											},
											[]any{
												alSym("qp"),
												alSym("i64"),
												[]any{
													alSym("+"),
													alSym("sb"),
													[]any{alSym("shl"), []any{alSym("+"), 100, []any{alSym("*"), 12, alSym("idx")}}, 3},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("inf"), 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("call-void"),
													"rt_w1d_ecc_p256_set",
													alSym("sb"),
													alSym("qp"),
													alSym("neg"),
													alSym("z0i"),
													alSym("hw"),
												},
												[]any{alSym("set!"), alSym("inf"), 0},
											},
											[]any{
												alSym("progn"),
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("hw"), 0},
													[]any{
														alSym("call-void"),
														"rt_p256_madd_hw",
														alSym("sb"),
														alSym("qp"),
														alSym("neg"),
														alSym("stf"),
													},
													[]any{
														alSym("call-void"),
														"rt_w1d_ecc_p256_madd_sw",
														alSym("sb"),
														alSym("qp"),
														alSym("neg"),
														alSym("stf"),
													},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("s"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stf")}, 0},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("!="), []any{alSym("and"), alSym("s"), 1}, 0},
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("s"), 3},
															[]any{
																alSym("progn"),
																[]any{
																	alSym("call-void"),
																	"rt_w1d_ecc_p256_set",
																	alSym("sb"),
																	alSym("qp"),
																	alSym("neg"),
																	alSym("z0i"),
																	alSym("hw"),
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("!="), alSym("hw"), 0},
																	[]any{alSym("call-void"), "rt_p256_dbl_hw", alSym("sb"), 1},
																	[]any{alSym("call-void"), "rt_w1d_ecc_p256_dbl_sw", alSym("sb"), 1},
																},
															},
															[]any{alSym("set!"), alSym("inf"), 1},
														},
													},
												},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("dg"), 0},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("neg"),
												alSym("i64"),
												[]any{alSym("select"), []any{alSym("<"), alSym("dg"), 0}, 1, 0},
											},
											[]any{
												alSym("idx"),
												alSym("i64"),
												[]any{
													alSym("and"),
													[]any{
														alSym("shr"),
														[]any{
															alSym("select"),
															[]any{alSym("<"), alSym("dg"), 0},
															[]any{alSym("-"), 0, alSym("dg")},
															alSym("dg"),
														},
														1,
													},
													63,
												},
											},
											[]any{
												alSym("qp"),
												alSym("i64"),
												[]any{alSym("+"), alSym("gp"), []any{alSym("shl"), alSym("idx"), 6}},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("inf"), 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("call-void"),
													"rt_w1d_ecc_p256_set",
													alSym("sb"),
													alSym("qp"),
													alSym("neg"),
													alSym("z0i"),
													alSym("hw"),
												},
												[]any{alSym("set!"), alSym("inf"), 0},
											},
											[]any{
												alSym("progn"),
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("hw"), 0},
													[]any{
														alSym("call-void"),
														"rt_p256_madd_hw",
														alSym("sb"),
														alSym("qp"),
														alSym("neg"),
														alSym("stf"),
													},
													[]any{
														alSym("call-void"),
														"rt_w1d_ecc_p256_madd_sw",
														alSym("sb"),
														alSym("qp"),
														alSym("neg"),
														alSym("stf"),
													},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("s"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stf")}, 0},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("!="), []any{alSym("and"), alSym("s"), 1}, 0},
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("s"), 3},
															[]any{
																alSym("progn"),
																[]any{
																	alSym("call-void"),
																	"rt_w1d_ecc_p256_set",
																	alSym("sb"),
																	alSym("qp"),
																	alSym("neg"),
																	alSym("z0i"),
																	alSym("hw"),
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("!="), alSym("hw"), 0},
																	[]any{alSym("call-void"), "rt_p256_dbl_hw", alSym("sb"), 1},
																	[]any{alSym("call-void"), "rt_w1d_ecc_p256_dbl_sw", alSym("sb"), 1},
																},
															},
															[]any{alSym("set!"), alSym("inf"), 1},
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
					[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("=="), alSym("inf"), 0}, []any{alSym(">"), alSym("drun"), 0}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("hw"), 0},
						[]any{alSym("call-void"), "rt_p256_dbl_hw", alSym("sb"), alSym("drun")},
						[]any{alSym("call-void"), "rt_w1d_ecc_p256_dbl_sw", alSym("sb"), alSym("drun")},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 2024, alSym("inf")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_ecc_ed_straus",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("bp"), alSym("i64")},
				[]any{alSym("nsp"), alSym("i64")},
				[]any{alSym("nkp"), alSym("i64")},
				[]any{alSym("hw"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ns"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("nsp")}},
					[]any{alSym("nk"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("nkp")}},
					[]any{alSym("first"), alSym("i64"), 1},
					[]any{alSym("drun"), alSym("i64"), 0},
					[]any{alSym("i"), alSym("i64"), 255},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">="), alSym("i"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ds"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), alSym("ns"), []any{alSym("shl"), alSym("i"), 3}},
							},
							[]any{
								alSym("dk"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), alSym("nk"), []any{alSym("shl"), alSym("i"), 3}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("=="), alSym("ds"), 0}, []any{alSym("=="), alSym("dk"), 0}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("first"), 0},
								[]any{alSym("set!"), alSym("drun"), []any{alSym("+"), alSym("drun"), 1}},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("first"), 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("dn"), alSym("i64"), []any{alSym("+"), alSym("drun"), 1}}},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("hw"), 0},
											[]any{alSym("call-void"), "rt_fe25519_ed_dbl_hw", alSym("sb"), alSym("dn"), 1},
											[]any{alSym("call-void"), "rt_w1d_ecc_ed_dbl_sw", alSym("sb"), alSym("dn"), 1},
										},
									},
								},
								[]any{alSym("set!"), alSym("first"), 0},
								[]any{alSym("set!"), alSym("drun"), 0},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("ds"), 0},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("neg"),
												alSym("i64"),
												[]any{alSym("select"), []any{alSym("<"), alSym("ds"), 0}, 1, 0},
											},
											[]any{
												alSym("idx"),
												alSym("i64"),
												[]any{
													alSym("and"),
													[]any{
														alSym("shr"),
														[]any{
															alSym("select"),
															[]any{alSym("<"), alSym("ds"), 0},
															[]any{alSym("-"), 0, alSym("ds")},
															alSym("ds"),
														},
														1,
													},
													31,
												},
											},
											[]any{
												alSym("qp"),
												alSym("i64"),
												[]any{alSym("+"), alSym("bp"), []any{alSym("*"), alSym("idx"), 96}},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("hw"), 0},
											[]any{alSym("call-void"), "rt_fe25519_ed_add_hw", alSym("sb"), alSym("qp"), alSym("neg"), 1},
											[]any{alSym("call-void"), "rt_w1d_ecc_ed_add_sw", alSym("sb"), alSym("qp"), alSym("neg"), 1},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("dk"), 0},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("neg"),
												alSym("i64"),
												[]any{alSym("select"), []any{alSym("<"), alSym("dk"), 0}, 1, 0},
											},
											[]any{
												alSym("idx"),
												alSym("i64"),
												[]any{
													alSym("and"),
													[]any{
														alSym("shr"),
														[]any{
															alSym("select"),
															[]any{alSym("<"), alSym("dk"), 0},
															[]any{alSym("-"), 0, alSym("dk")},
															alSym("dk"),
														},
														1,
													},
													7,
												},
											},
											[]any{
												alSym("qp"),
												alSym("i64"),
												[]any{
													alSym("+"),
													alSym("sb"),
													[]any{alSym("shl"), []any{alSym("+"), 120, []any{alSym("shl"), alSym("idx"), 4}}, 3},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("hw"), 0},
											[]any{alSym("call-void"), "rt_fe25519_ed_add_hw", alSym("sb"), alSym("qp"), alSym("neg"), 2},
											[]any{alSym("call-void"), "rt_w1d_ecc_ed_add_sw", alSym("sb"), alSym("qp"), alSym("neg"), 2},
										},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("=="), alSym("first"), 0}, []any{alSym(">"), alSym("drun"), 0}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("hw"), 0},
						[]any{alSym("call-void"), "rt_fe25519_ed_dbl_hw", alSym("sb"), alSym("drun"), 0},
						[]any{alSym("call-void"), "rt_w1d_ecc_ed_dbl_sw", alSym("sb"), alSym("drun"), 0},
					},
				},
			},
		},
	}
}

// Field VM non-arithmetic op dispatcher (ops 4..15).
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

// Field VM main interpreter loop and the `i64-vec-ecc` entrypoints.
// local
func xaAirRtW1dEccVmEntry() any {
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
						alSym("u_hi"),
						alSym("i64"),
						[]any{alSym("sar"), []any{alSym("val->i64"), alSym("hi")}, 3},
					},
					[]any{alSym("r_hi"), alSym("i64"), []any{alSym("and"), alSym("u_hi"), 4095}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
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
							[]any{alSym("sar"), []any{alSym("val->i64"), alSym("lo")}, 3},
							alSym("r_hi"),
						},
						0,
					},
					[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_ecc_bad"}},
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

// Complete field VM routine list merged into `xa-air-rt-w1d-aead-routines`.
func xaAirRtW1dEccRoutines() any {
	return xaAppendFast(
		xaAirRtW1dEccArithLo(),
		xaAppendFast(
			xaAirRtW1dEccArithHi(),
			xaAppendFast(
				xaAirRtW1dEccMoves(),
				xaAppendFast(
					xaAirRtW1dEccVmOps(),
					xaAppendFast(
						xaAirRtW1dEccPtSw(),
						xaAppendFast(
							xaAirRtW1dEccInv(),
							xaAppendFast(
								xaAirRtW1dEccInvPub(),
								xaAppendFast(
									xaAirRtW1dEccStraus(),
									xaAppendFast(xaAirRtW1dEccDispatch(), xaAirRtW1dEccVmEntry()),
								),
							),
						),
					),
				),
			),
		),
	)
}

// Portable stubs for the 24 x86-64 HW leaf labels on targets without hand-written leaves (Apple, WASM, Windows).
func xaAirRtW1dAeadNonx64Stubs() any {
	return xaAppendFast(
		xaAppendFast(xaAirRtW1dSimdX64Stubs(), xaAirRtW1dAesBlkStubs(nil)),
		[]any{
			[]any{
				alSym("routine"),
				"rt_sha512_hw_probe",
				[]any{[]any{alSym("dummy"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("routine"),
				"rt_sha512_blocks_hw",
				[]any{
					[]any{alSym("st"), alSym("i64")},
					[]any{alSym("blk"), alSym("i64")},
					[]any{alSym("n"), alSym("i64")},
					[]any{alSym("kp"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_aead_hw_probe",
				[]any{[]any{alSym("dummy"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("routine"),
				"rt_aead_aes128_ecb_hw",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_aead_aes128_gcm_hw",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_aead_aes256_gcm_hw",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_aead_chacha20_avx2",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_pqc_hw_probe",
				[]any{[]any{alSym("dummy"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("routine"),
				"rt_keccak4x_hw",
				[]any{[]any{alSym("stp"), alSym("i64")}, []any{alSym("rcp"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_keccak1x_hw",
				[]any{[]any{alSym("stp"), alSym("i64")}, []any{alSym("rcp"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_ntt_avx2",
				[]any{
					[]any{alSym("vp"), alSym("i64")},
					[]any{alSym("mode"), alSym("i64")},
					[]any{alSym("zt"), alSym("i64")},
					[]any{alSym("aux"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_pqmul_avx2",
				[]any{
					[]any{alSym("dp"), alSym("i64")},
					[]any{alSym("ap"), alSym("i64")},
					[]any{alSym("bp"), alSym("i64")},
					[]any{alSym("ctl"), alSym("i64")},
					[]any{alSym("asb"), alSym("i64")},
					[]any{alSym("zt"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_ecc_hw_probe",
				[]any{[]any{alSym("dummy"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("routine"),
				"rt_fe25519_mul_hw",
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
				"rt_fe25519_sq_hw",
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
				"rt_p256_mont_mul_hw",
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
				"rt_p256_mont_sq_hw",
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
				"rt_fe25519_add_hw",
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
				"rt_fe25519_sub_hw",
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
				"rt_p256_add_hw",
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
				"rt_p256_sub_hw",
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
				"rt_p256_dbl_hw",
				[]any{[]any{alSym("pp"), alSym("i64")}, []any{alSym("cnt"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_p256_madd_hw",
				[]any{
					[]any{alSym("pp"), alSym("i64")},
					[]any{alSym("qp"), alSym("i64")},
					[]any{alSym("neg"), alSym("i64")},
					[]any{alSym("rp"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_fe25519_ed_dbl_hw",
				[]any{
					[]any{alSym("pp"), alSym("i64")},
					[]any{alSym("cnt"), alSym("i64")},
					[]any{alSym("wt"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_fe25519_ed_add_hw",
				[]any{
					[]any{alSym("pp"), alSym("i64")},
					[]any{alSym("qp"), alSym("i64")},
					[]any{alSym("neg"), alSym("i64")},
					[]any{alSym("fl"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_ecc_lookup_hw",
				[]any{
					[]any{alSym("dp"), alSym("i64")},
					[]any{alSym("tp"), alSym("i64")},
					[]any{alSym("c"), alSym("i64")},
					[]any{alSym("e"), alSym("i64")},
					[]any{alSym("k"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
		},
	)
}

// Linux AArch64 HW leaf stubs: the `a64-aead-hw` attribute makes the AArch64 backend replace each body with the
// hand-written AESE/AESMC + PMULL/PMULL2, NEON ChaCha20 or SHA512H leaf from `xa_comp_aead_a64.aln` (tree-shaken
// with the builtins that call them).
func xaAirRtW1dAeadA64Stubs() any {
	return xaAppendFast(
		xaAppendFast(xaAirRtW1dSimdX64Stubs(), xaAirRtW1dAesBlkStubs(true)),
		[]any{
			[]any{
				alSym("routine"),
				"rt_sha512_hw_probe",
				[]any{[]any{alSym("dummy"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("routine"),
				"rt_sha512_blocks_hw",
				[]any{
					[]any{alSym("st"), alSym("i64")},
					[]any{alSym("blk"), alSym("i64")},
					[]any{alSym("n"), alSym("i64")},
					[]any{alSym("kp"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_aead_hw_probe",
				[]any{[]any{alSym("dummy"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("routine"),
				"rt_aead_aes128_ecb_hw",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_aead_aes128_gcm_hw",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_aead_aes256_gcm_hw",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_aead_chacha20_avx2",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_pqc_hw_probe",
				[]any{[]any{alSym("dummy"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("routine"),
				"rt_keccak4x_hw",
				[]any{[]any{alSym("stp"), alSym("i64")}, []any{alSym("rcp"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_keccak1x_hw",
				[]any{[]any{alSym("stp"), alSym("i64")}, []any{alSym("rcp"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_ntt_avx2",
				[]any{
					[]any{alSym("vp"), alSym("i64")},
					[]any{alSym("mode"), alSym("i64")},
					[]any{alSym("zt"), alSym("i64")},
					[]any{alSym("aux"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_pqmul_avx2",
				[]any{
					[]any{alSym("dp"), alSym("i64")},
					[]any{alSym("ap"), alSym("i64")},
					[]any{alSym("bp"), alSym("i64")},
					[]any{alSym("ctl"), alSym("i64")},
					[]any{alSym("asb"), alSym("i64")},
					[]any{alSym("zt"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_ecc_hw_probe",
				[]any{[]any{alSym("dummy"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("routine"),
				"rt_fe25519_mul_hw",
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
				"rt_fe25519_sq_hw",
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
				"rt_p256_mont_mul_hw",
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
				"rt_p256_mont_sq_hw",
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
				"rt_fe25519_add_hw",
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
				"rt_fe25519_sub_hw",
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
				"rt_p256_add_hw",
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
				"rt_p256_sub_hw",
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
				"rt_p256_dbl_hw",
				[]any{[]any{alSym("pp"), alSym("i64")}, []any{alSym("cnt"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_p256_madd_hw",
				[]any{
					[]any{alSym("pp"), alSym("i64")},
					[]any{alSym("qp"), alSym("i64")},
					[]any{alSym("neg"), alSym("i64")},
					[]any{alSym("rp"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_fe25519_ed_dbl_hw",
				[]any{
					[]any{alSym("pp"), alSym("i64")},
					[]any{alSym("cnt"), alSym("i64")},
					[]any{alSym("wt"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_fe25519_ed_add_hw",
				[]any{
					[]any{alSym("pp"), alSym("i64")},
					[]any{alSym("qp"), alSym("i64")},
					[]any{alSym("neg"), alSym("i64")},
					[]any{alSym("fl"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_ecc_lookup_hw",
				[]any{
					[]any{alSym("dp"), alSym("i64")},
					[]any{alSym("tp"), alSym("i64")},
					[]any{alSym("c"), alSym("i64")},
					[]any{alSym("e"), alSym("i64")},
					[]any{alSym("k"), alSym("i64")},
				},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{alSym("ret"), 0},
			},
		},
	)
}

// Complete AEAD routine list merged into `xa-air-rt-w1d-routines`.
func xaAirRtW1dAeadRoutines() any {
	return xaAppendFast(
		xaAirRtW1dAeadAesSw(),
		xaAppendFast(
			xaAirRtW1dAeadGhashSw(),
			xaAppendFast(
				xaAirRtW1dAeadGcmSw(),
				xaAppendFast(
					xaAirRtW1dAeadChachaSw(),
					xaAppendFast(
						xaAirRtW1dAeadPoly1305(),
						xaAppendFast(
							xaAirRtW1dAeadAesDispatch(),
							xaAppendFast(
								xaAirRtW1dAeadAesBuiltins(),
								xaAppendFast(
									xaAirRtW1dAeadCcBuiltins(),
									xaAppendFast(
										xaAirRtW1dKeccakRoutines(),
										xaAppendFast(
											xaAirRtW1dPqNttRoutines(),
											xaAppendFast(xaAirRtW1dSha512Routines(), xaAirRtW1dEccRoutines()),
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

