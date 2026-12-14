// [Alien pure view (go) | 17 fns, 0 structs | 4 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alOr(a any, b func() any) any { if alTruthy(a) { return a }; return b() }
func alEq(a, b any) (eq bool) {
	switch a.(type) {
	case []any, map[any]any:
		return false
	}
	defer func() {
		if recover() != nil {
			eq = false
		}
	}()
	return a == b
}
func alEqual(a, b any) bool { // structural equality
	switch x := a.(type) {
	case []any:
		y, ok := b.([]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for i := range x {
			if !alEqual(x[i], y[i]) {
				return false
			}
		}
		return true
	case map[any]any:
		y, ok := b.(map[any]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for k, v := range x {
			yv, exists := y[k]
			if !exists || !alEqual(v, yv) {
				return false
			}
		}
		return true
	case AlPair:
		y, ok := b.(AlPair)
		return ok && alEqual(x.Head, y.Head) && alEqual(x.Tail, y.Tail)
	default:
		return alEq(a, b)
	}
}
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

// Lazy thread-safe no-TC hardware capability probes for AEAD (`rt_w1d_aead_hw_flags`) and SHA-256/SHA-1
// (`rt_w1d_sha256_hw_flag`), supporting static ELFs (zero libc), Linux/Android `--lib` (getauxval + getenv),
// and Apple arm64 (mandatory ARMv8.0-Crypto baseline + getenv).
// local
func xaAirRtW1dZcHwProbes() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_aead_hw_flags",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_aead_hw_flags"}}},
					},
					[]any{alSym("f"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("p"), 0}},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("f"), 0}, []any{alSym("ret"), alSym("f")}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("v"), alSym("i64"), 1}},
					[]any{
						alSym("impl"),
						[]any{alSym("wasm32"), []any{alSym("set!"), alSym("v"), 1}},
						[]any{alSym("windows"), []any{alSym("set!"), alSym("v"), 1}},
						[]any{
							alSym("x86-64-none"),
							[]any{alSym("set!"), alSym("v"), []any{alSym("call"), "rt_aead_hw_probe", 0}},
						},
						[]any{alSym("freestanding"), []any{alSym("set!"), alSym("v"), 1}},
						[]any{
							alSym("static"),
							[]any{alSym("set!"), alSym("v"), []any{alSym("call"), "rt_aead_hw_probe", 0}},
						},
						[]any{
							alSym("apple"),
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("p_no"),
										alSym("i64"),
										[]any{
											alSym("call-ext-raw"),
											"getenv",
											0,
											[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_aead_no_hw"}}, 14},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("p_no"), 0},
										[]any{
											alSym("=="),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_no")}, 0},
											},
											49,
										},
										[]any{
											alSym("=="),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_no")}, 1},
											},
											0,
										},
									},
									[]any{alSym("set!"), alSym("v"), 1},
									[]any{
										alSym("set!"),
										alSym("v"),
										[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 67, 1},
									},
								},
							},
						},
						[]any{
							alSym("aarch64"),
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
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("envp"), 0},
									[]any{alSym("set!"), alSym("v"), []any{alSym("call"), "rt_aead_hw_probe", 0}},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("p_no"),
												alSym("i64"),
												[]any{
													alSym("call-ext-raw"),
													"getenv",
													0,
													[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_aead_no_hw"}}, 14},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("p_no"), 0},
												[]any{
													alSym("=="),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_no")}, 0},
													},
													49,
												},
												[]any{
													alSym("=="),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_no")}, 1},
													},
													0,
												},
											},
											[]any{alSym("set!"), alSym("v"), 1},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("call-ext-raw"), "getauxval", 0, 16}}},
												[]any{
													alSym("set!"),
													alSym("v"),
													[]any{
														alSym("call"),
														"rt_aead_hw_probe",
														[]any{alSym("or"), []any{alSym("shl"), alSym("hw"), 1}, 1},
													},
												},
											},
										},
									},
								},
							},
						},
						[]any{
							alSym("x86-64"),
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
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("envp"), 0},
									[]any{alSym("set!"), alSym("v"), []any{alSym("call"), "rt_aead_hw_probe", 0}},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("p_no"),
												alSym("i64"),
												[]any{
													alSym("call-ext-raw"),
													"getenv",
													0,
													[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_aead_no_hw"}}, 14},
												},
											},
											[]any{
												alSym("c0"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("p_no"), 0},
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_no")}, 0},
													},
													0,
												},
											},
											[]any{
												alSym("c1"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym("and"), []any{alSym(">="), alSym("c0"), 49}, []any{alSym("<="), alSym("c0"), 52}},
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_no")}, 1},
													},
													1,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("and"), []any{alSym("=="), alSym("c0"), 49}, []any{alSym("=="), alSym("c1"), 0}},
											[]any{alSym("set!"), alSym("v"), 1},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("call"), "rt_aead_hw_probe", 0}}},
												[]any{
													alSym("if"),
													[]any{alSym("and"), []any{alSym("=="), alSym("c0"), 50}, []any{alSym("=="), alSym("c1"), 0}},
													[]any{alSym("set!"), alSym("v"), []any{alSym("and"), alSym("hw"), -217}},
													[]any{
														alSym("if"),
														[]any{alSym("and"), []any{alSym("=="), alSym("c0"), 51}, []any{alSym("=="), alSym("c1"), 0}},
														[]any{alSym("set!"), alSym("v"), []any{alSym("and"), alSym("hw"), -193}},
														[]any{
															alSym("if"),
															[]any{alSym("and"), []any{alSym("=="), alSym("c0"), 52}, []any{alSym("=="), alSym("c1"), 0}},
															[]any{alSym("set!"), alSym("v"), []any{alSym("and"), alSym("hw"), -129}},
															[]any{alSym("set!"), alSym("v"), alSym("hw")},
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
							alSym("portable"),
							[]any{alSym("set!"), alSym("v"), []any{alSym("call"), "rt_aead_hw_probe", 0}},
						},
					},
					[]any{alSym("store-rel"), alSym("i64"), alSym("p"), 0, alSym("v")},
					[]any{alSym("ret"), alSym("v")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1d_sha256_hw_flag",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("static"),
					[]any{
						alSym("ret"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sha_ni"}},
							0,
						},
					},
				},
				[]any{alSym("wasm32"), []any{alSym("ret"), 0}},
				[]any{alSym("windows"), []any{alSym("ret"), 0}},
				[]any{alSym("freestanding"), []any{alSym("ret"), 0}},
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("pp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha_hw_probed"}}},
							},
							[]any{
								alSym("sp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sha_ni"}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("load-acq"), alSym("i64"), alSym("pp"), 0}, 0},
							[]any{alSym("ret"), []any{alSym("load-acq"), alSym("i64"), alSym("sp"), 0}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("p_ns"),
									alSym("i64"),
									[]any{
										alSym("call-ext-raw"),
										"getenv",
										0,
										[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_pal_no_sha_ni"}}, 14},
									},
								},
								[]any{
									alSym("p_s2"),
									alSym("i64"),
									[]any{
										alSym("call-ext-raw"),
										"getenv",
										0,
										[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_a64_sha2"}}, 14},
									},
								},
								[]any{
									alSym("off1"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("p_ns"), 0},
											[]any{
												alSym("=="),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_ns")}, 0},
												},
												49,
											},
											[]any{
												alSym("=="),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_ns")}, 1},
												},
												0,
											},
										},
										1,
										0,
									},
								},
								[]any{
									alSym("off2"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("p_s2"), 0},
											[]any{
												alSym("=="),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_s2")}, 0},
												},
												48,
											},
											[]any{
												alSym("=="),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_s2")}, 1},
												},
												0,
											},
										},
										1,
										0,
									},
								},
								[]any{
									alSym("v"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("!="), alSym("off1"), 0}, []any{alSym("!="), alSym("off2"), 0}},
										0,
										1,
									},
								},
							},
							[]any{alSym("store-rel"), alSym("i64"), alSym("sp"), 0, alSym("v")},
							[]any{alSym("store-rel"), alSym("i64"), alSym("pp"), 0, 1},
							[]any{alSym("ret"), alSym("v")},
						},
					},
				},
				[]any{
					alSym("aarch64"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("pp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sha_hw_probed"}}},
							},
							[]any{
								alSym("sp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sha_ni"}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("load-acq"), alSym("i64"), alSym("pp"), 0}, 0},
							[]any{alSym("ret"), []any{alSym("load-acq"), alSym("i64"), alSym("sp"), 0}},
						},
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
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("envp"), 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("cur"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("sp"), 0}}},
									[]any{alSym("store-rel"), alSym("i64"), alSym("pp"), 0, 1},
									[]any{alSym("ret"), alSym("cur")},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("p_ns"),
										alSym("i64"),
										[]any{
											alSym("call-ext-raw"),
											"getenv",
											0,
											[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_pal_no_sha_ni"}}, 14},
										},
									},
									[]any{
										alSym("p_s2"),
										alSym("i64"),
										[]any{
											alSym("call-ext-raw"),
											"getenv",
											0,
											[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_a64_sha2"}}, 14},
										},
									},
									[]any{
										alSym("off1"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("p_ns"), 0},
												[]any{
													alSym("=="),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_ns")}, 0},
													},
													49,
												},
												[]any{
													alSym("=="),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_ns")}, 1},
													},
													0,
												},
											},
											1,
											0,
										},
									},
									[]any{
										alSym("off2"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("p_s2"), 0},
												[]any{
													alSym("=="),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_s2")}, 0},
													},
													48,
												},
												[]any{
													alSym("=="),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p_s2")}, 1},
													},
													0,
												},
											},
											1,
											0,
										},
									},
									[]any{alSym("v"), alSym("i64"), 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("=="), alSym("off1"), 0}, []any{alSym("=="), alSym("off2"), 0}},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("call-ext-raw"), "getauxval", 0, 16}}},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 64}, 0},
											[]any{
												alSym("set!"),
												alSym("v"),
												[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("hw"), 32}, 0}, 1, 2},
											},
										},
									},
								},
								[]any{alSym("store-rel"), alSym("i64"), alSym("sp"), 0, alSym("v")},
								[]any{alSym("store-rel"), alSym("i64"), alSym("pp"), 0, 1},
								[]any{alSym("ret"), alSym("v")},
							},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("ret"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_sha_ni"}},
							0,
						},
					},
				},
			},
		},
	}
}

// Apple arm64 AEAD HW leaf stubs: mandatory ARMv8.0-Crypto AES/PMULL/NEON leaves use `a64-aead-hw` replacement,
// while optional ARMv8.2 SHA-512/SHA3 and x64-only leaves remain portable stubs for full minos compatibility.
func xaAirRtW1dAeadAppleStubs() any {
	return xaAppendFast(
		xaAppendFast(xaAirRtW1dSimdX64Stubs(), xaAirRtW1dAesBlkStubs(true)),
		[]any{
			[]any{
				alSym("routine"),
				"rt_sha512_hw_probe",
				[]any{[]any{alSym("dummy"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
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
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_aead_hw_probe",
				[]any{[]any{alSym("dummy"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
				[]any{alSym("ret"), 67},
			},
			[]any{
				alSym("routine"),
				"rt_aead_aes128_ecb_hw",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_aead_aes128_gcm_hw",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_aead_aes256_gcm_hw",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_aead_chacha20_avx2",
				[]any{[]any{alSym("ctx"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc"), alSym("noinline"), alSym("a64-aead-hw")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_pqc_hw_probe",
				[]any{[]any{alSym("dummy"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("routine"),
				"rt_keccak4x_hw",
				[]any{[]any{alSym("stp"), alSym("i64")}, []any{alSym("rcp"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_keccak1x_hw",
				[]any{[]any{alSym("stp"), alSym("i64")}, []any{alSym("rcp"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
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
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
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
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_ecc_hw_probe",
				[]any{[]any{alSym("dummy"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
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
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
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
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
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
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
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
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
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
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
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
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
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
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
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
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("routine"),
				"rt_p256_dbl_hw",
				[]any{[]any{alSym("pp"), alSym("i64")}, []any{alSym("cnt"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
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
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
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
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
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
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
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
				[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
				[]any{alSym("ret"), 0},
			},
		},
	)
}

// Validation, overlap, and DSE-immune zeroing helpers for borrowed-buffer zero-copy crypto kernels.
// local
func xaAirRtW1dZcHelpers() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_zc_span_bad",
			[]any{
				[]any{alSym("p"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("max_n"), alSym("i64")},
				[]any{alSym("req_nonnull"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("n"), 0},
					[]any{alSym(">"), alSym("n"), alSym("max_n")},
				},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("req_nonnull"), 0},
						[]any{alSym(">"), alSym("n"), 0},
					},
				},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym(">"), alSym("n"), 0},
					[]any{alSym("u<"), []any{alSym("+"), alSym("p"), alSym("n")}, alSym("p")},
				},
				[]any{alSym("ret"), 1},
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_zc_overlaps",
			[]any{
				[]any{alSym("a"), alSym("i64")},
				[]any{alSym("alen"), alSym("i64")},
				[]any{alSym("b"), alSym("i64")},
				[]any{alSym("blen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym(">"), alSym("alen"), 0},
					[]any{alSym(">"), alSym("blen"), 0},
					[]any{alSym("u<"), alSym("a"), []any{alSym("+"), alSym("b"), alSym("blen")}},
					[]any{alSym("u<"), alSym("b"), []any{alSym("+"), alSym("a"), alSym("alen")}},
				},
				[]any{alSym("ret"), 1},
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_zc_zero_bytes",
			[]any{[]any{alSym("p"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc"), alSym("noinline")},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<="), alSym("n"), 0}, []any{alSym("=="), alSym("p"), 0}},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("i"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{alSym("!="), []any{alSym("and"), []any{alSym("+"), alSym("p"), alSym("i")}, 7}, 0},
					},
					[]any{
						alSym("store-rel"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("i")}},
						0,
						[]any{alSym("trunc"), alSym("i8"), 0},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("n")},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("i")}},
						0,
						0,
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("store-rel"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("i")}},
						0,
						[]any{alSym("trunc"), alSym("i8"), 0},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
			[]any{alSym("fence")},
		},
		[]any{
			alSym("routine"),
			"rt_zc_aead_check_seal",
			[]any{
				[]any{alSym("args"), alSym("ptr")},
				[]any{alSym("req_klen"), alSym("i64")},
				[]any{alSym("ctx"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("ptr->i64"), alSym("args")}, 0},
				[]any{alSym("ret"), -1},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("kp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 0}},
					[]any{alSym("klen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 8}},
					[]any{alSym("np"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 16}},
					[]any{alSym("nlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 24}},
					[]any{alSym("ap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 32}},
					[]any{alSym("alen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 40}},
					[]any{alSym("sp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 48}},
					[]any{alSym("slen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 56}},
					[]any{alSym("dp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 64}},
					[]any{alSym("dcap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 72}},
					[]any{alSym("tp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 80}},
					[]any{alSym("tlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 88}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("klen"), alSym("req_klen")},
						[]any{alSym("!="), alSym("nlen"), 12},
						[]any{alSym("!="), alSym("tlen"), 16},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("call"), "rt_zc_span_bad", alSym("kp"), alSym("klen"), 32, 1}, 0},
						[]any{alSym("!="), []any{alSym("call"), "rt_zc_span_bad", alSym("np"), alSym("nlen"), 12, 1}, 0},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_span_bad", alSym("ap"), alSym("alen"), 1073741824, 0},
							0,
						},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_span_bad", alSym("sp"), alSym("slen"), 1073741824, 0},
							0,
						},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_span_bad", alSym("dp"), alSym("dcap"), 1073741824, 0},
							0,
						},
						[]any{alSym("<"), alSym("dcap"), alSym("slen")},
						[]any{alSym("!="), []any{alSym("call"), "rt_zc_span_bad", alSym("tp"), alSym("tlen"), 16, 1}, 0},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("dp"), alSym("sp")},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_overlaps", alSym("dp"), alSym("slen"), alSym("sp"), alSym("slen")},
							0,
						},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_overlaps", alSym("dp"), alSym("slen"), alSym("kp"), alSym("klen")},
							0,
						},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_overlaps", alSym("dp"), alSym("slen"), alSym("np"), 12},
							0,
						},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_overlaps", alSym("dp"), alSym("slen"), alSym("ap"), alSym("alen")},
							0,
						},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_overlaps", alSym("dp"), alSym("slen"), alSym("tp"), 16},
							0,
						},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_overlaps", alSym("tp"), 16, alSym("sp"), alSym("slen")},
							0,
						},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_overlaps", alSym("tp"), 16, alSym("kp"), alSym("klen")},
							0,
						},
						[]any{alSym("!="), []any{alSym("call"), "rt_zc_overlaps", alSym("tp"), 16, alSym("np"), 12}, 0},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_overlaps", alSym("tp"), 16, alSym("ap"), alSym("alen")},
							0,
						},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, alSym("kp")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 8, alSym("np")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 16, alSym("ap")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, alSym("alen")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, alSym("sp")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 40, alSym("slen")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 48, alSym("dp")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 56, alSym("tp")},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_zc_aead_check_open",
			[]any{
				[]any{alSym("args"), alSym("ptr")},
				[]any{alSym("req_klen"), alSym("i64")},
				[]any{alSym("ctx"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("ptr->i64"), alSym("args")}, 0},
				[]any{alSym("ret"), -1},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("kp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 0}},
					[]any{alSym("klen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 8}},
					[]any{alSym("np"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 16}},
					[]any{alSym("nlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 24}},
					[]any{alSym("ap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 32}},
					[]any{alSym("alen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 40}},
					[]any{alSym("sp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 48}},
					[]any{alSym("slen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 56}},
					[]any{alSym("tp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 64}},
					[]any{alSym("tlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 72}},
					[]any{alSym("dp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 80}},
					[]any{alSym("dcap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("args"), 88}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("klen"), alSym("req_klen")},
						[]any{alSym("!="), alSym("nlen"), 12},
						[]any{alSym("!="), alSym("tlen"), 16},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("call"), "rt_zc_span_bad", alSym("kp"), alSym("klen"), 32, 1}, 0},
						[]any{alSym("!="), []any{alSym("call"), "rt_zc_span_bad", alSym("np"), alSym("nlen"), 12, 1}, 0},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_span_bad", alSym("ap"), alSym("alen"), 1073741824, 0},
							0,
						},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_span_bad", alSym("sp"), alSym("slen"), 1073741824, 0},
							0,
						},
						[]any{alSym("!="), []any{alSym("call"), "rt_zc_span_bad", alSym("tp"), alSym("tlen"), 16, 1}, 0},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_span_bad", alSym("dp"), alSym("dcap"), 1073741824, 0},
							0,
						},
						[]any{alSym("<"), alSym("dcap"), alSym("slen")},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("dp"), alSym("sp")},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_overlaps", alSym("dp"), alSym("slen"), alSym("sp"), alSym("slen")},
							0,
						},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_overlaps", alSym("dp"), alSym("slen"), alSym("kp"), alSym("klen")},
							0,
						},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_overlaps", alSym("dp"), alSym("slen"), alSym("np"), 12},
							0,
						},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_overlaps", alSym("dp"), alSym("slen"), alSym("ap"), alSym("alen")},
							0,
						},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_overlaps", alSym("dp"), alSym("slen"), alSym("tp"), 16},
							0,
						},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 0, alSym("kp")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 8, alSym("np")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 16, alSym("ap")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 24, alSym("alen")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 32, alSym("sp")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 40, alSym("slen")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 48, alSym("dp")},
				[]any{alSym("store"), alSym("i64"), alSym("ctx"), 56, alSym("tp")},
				[]any{alSym("ret"), 0},
			},
		},
	}
}

// Borrowed-buffer zero-copy AES-128/256-GCM seal and open kernels (zero GC/TC/alloc).
// local
func xaAirRtW1dZcGcmKernels() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_zc_aes_gcm_seal_k",
			[]any{
				[]any{alSym("args"), alSym("ptr")},
				[]any{alSym("klen"), alSym("i64")},
				[]any{alSym("nr"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 112}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("call"), "rt_zc_aead_check_seal", alSym("args"), alSym("klen"), alSym("ctx")},
						0,
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("slen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 40}}},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 64, 0},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 80, 12},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 88, 0},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 96, 0},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 104, 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ok"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1d_aes_gcm_dispatch", alSym("ctx"), alSym("nr")},
							},
						},
						[]any{
							alSym("ret"),
							[]any{alSym("select"), []any{alSym("=="), alSym("ok"), 1}, alSym("slen"), -1},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_zc_aes_gcm_open_k",
			[]any{
				[]any{alSym("args"), alSym("ptr")},
				[]any{alSym("klen"), alSym("i64")},
				[]any{alSym("nr"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 112}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("call"), "rt_zc_aead_check_open", alSym("args"), alSym("klen"), alSym("ctx")},
						0,
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("slen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 40}},
						[]any{alSym("dp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 48}},
						[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}},
					},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 64, 1},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 72, alSym("fl")},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 80, 12},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 88, 0},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 96, 0},
					[]any{alSym("store"), alSym("i64"), alSym("ctx"), 104, 0},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 2}, 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ok"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("nr"), 14},
										[]any{alSym("call"), "rt_aead_aes256_gcm_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
										[]any{alSym("call"), "rt_aead_aes128_gcm_hw", []any{alSym("ptr->i64"), alSym("ctx")}},
									},
								},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("ok"), 1}, []any{alSym("ret"), alSym("slen")}},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("slen"), 0},
								[]any{alSym("call-void"), "rt_zc_zero_bytes", alSym("dp"), alSym("slen")},
							},
							[]any{alSym("ret"), -2},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ok"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w1d_aes_gcm_sw", alSym("ctx"), alSym("nr")},
								},
							},
							[]any{
								alSym("ret"),
								[]any{alSym("select"), []any{alSym("=="), alSym("ok"), 1}, alSym("slen"), -2},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_zc_aes128_gcm_seal_ctx",
			[]any{[]any{alSym("args"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("tailcall"), "rt_zc_aes_gcm_seal_k", alSym("args"), 16, 10},
		},
		[]any{
			alSym("routine"),
			"rt_zc_aes128_gcm_open_ctx",
			[]any{[]any{alSym("args"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("tailcall"), "rt_zc_aes_gcm_open_k", alSym("args"), 16, 10},
		},
		[]any{
			alSym("routine"),
			"rt_zc_aes256_gcm_seal_ctx",
			[]any{[]any{alSym("args"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("tailcall"), "rt_zc_aes_gcm_seal_k", alSym("args"), 32, 14},
		},
		[]any{
			alSym("routine"),
			"rt_zc_aes256_gcm_open_ctx",
			[]any{[]any{alSym("args"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("tailcall"), "rt_zc_aes_gcm_open_k", alSym("args"), 32, 14},
		},
	}
}

// Borrowed-buffer zero-copy ChaCha20-Poly1305 seal and open kernels (zero GC/TC/alloc).
// local
func xaAirRtW1dZcChachaKernels() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_zc_cc_aead_hw",
			[]any{[]any{alSym("ctx"), alSym("ptr")}, []any{alSym("isdec"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("store"), alSym("i64"), alSym("ctx"), 64, alSym("isdec")},
			[]any{alSym("store"), alSym("i64"), alSym("ctx"), 72, 0},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("fl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 80}},
					[]any{alSym("ilen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 40}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 16}, 0},
						[]any{alSym(">"), alSym("ilen"), 512},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("call"), "rt_aead_chacha20_avx512", []any{alSym("ptr->i64"), alSym("ctx")}},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("call"), "rt_aead_chacha20_avx2", []any{alSym("ptr->i64"), alSym("ctx")}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_zc_chacha20_poly1305_seal_ctx",
			[]any{[]any{alSym("args"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 88}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("call"), "rt_zc_aead_check_seal", alSym("args"), 32, alSym("ctx")},
						0,
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("slen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 40}},
						[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 68}, 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 80, alSym("fl")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("ok"), alSym("i64"), []any{alSym("call"), "rt_zc_cc_aead_hw", alSym("ctx"), 0}}},
								[]any{
									alSym("ret"),
									[]any{alSym("select"), []any{alSym("=="), alSym("ok"), 1}, alSym("slen"), -1},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("otk"), alSym("ptr"), []any{alSym("alloca"), 64}},
							[]any{alSym("kp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 0}},
							[]any{alSym("np"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 8}},
							[]any{alSym("dp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 48}},
						},
						[]any{alSym("call-void"), "rt_w1d_chacha20_block_sw", alSym("kp"), alSym("np"), 0, alSym("otk")},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("slen"), 0},
							[]any{
								alSym("call-void"),
								"rt_w1d_chacha20_xor_sw",
								alSym("kp"),
								alSym("np"),
								1,
								[]any{alSym("load"), alSym("i64"), alSym("ctx"), 32},
								alSym("slen"),
								alSym("dp"),
							},
						},
						[]any{
							alSym("call-void"),
							"rt_w1d_poly1305_aead",
							alSym("otk"),
							[]any{alSym("load"), alSym("i64"), alSym("ctx"), 16},
							[]any{alSym("load"), alSym("i64"), alSym("ctx"), 24},
							alSym("dp"),
							alSym("slen"),
							[]any{alSym("load"), alSym("i64"), alSym("ctx"), 56},
						},
						[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("otk"), 64},
						[]any{alSym("ret"), alSym("slen")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_zc_chacha20_poly1305_open_ctx",
			[]any{[]any{alSym("args"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ctx"), alSym("ptr"), []any{alSym("alloca"), 88}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("call"), "rt_zc_aead_check_open", alSym("args"), 32, alSym("ctx")},
						0,
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("slen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 40}},
						[]any{alSym("dp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 48}},
						[]any{alSym("fl"), alSym("i64"), []any{alSym("call"), "rt_w1d_aead_hw_flags"}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 68}, 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), alSym("ctx"), 80, alSym("fl")},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("call"), "rt_zc_cc_aead_hw", alSym("ctx"), 1}, 1},
								[]any{alSym("ret"), alSym("slen")},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("slen"), 0},
								[]any{alSym("call-void"), "rt_zc_zero_bytes", alSym("dp"), alSym("slen")},
							},
							[]any{alSym("ret"), -2},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("otk"), alSym("ptr"), []any{alSym("alloca"), 64}},
							[]any{alSym("ctag"), alSym("ptr"), []any{alSym("alloca"), 16}},
							[]any{alSym("kp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 0}},
							[]any{alSym("np"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 8}},
							[]any{alSym("sp"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ctx"), 32}},
						},
						[]any{alSym("call-void"), "rt_w1d_chacha20_block_sw", alSym("kp"), alSym("np"), 0, alSym("otk")},
						[]any{
							alSym("call-void"),
							"rt_w1d_poly1305_aead",
							alSym("otk"),
							[]any{alSym("load"), alSym("i64"), alSym("ctx"), 16},
							[]any{alSym("load"), alSym("i64"), alSym("ctx"), 24},
							alSym("sp"),
							alSym("slen"),
							[]any{alSym("ptr->i64"), alSym("ctag")},
						},
						[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("otk"), 64},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("ok"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w1d_aead_tag_eq",
										[]any{alSym("ptr->i64"), alSym("ctag")},
										[]any{alSym("load"), alSym("i64"), alSym("ctx"), 56},
									},
								},
								[]any{alSym("mask"), alSym("i64"), []any{alSym("-"), 0, alSym("ok")}},
							},
							[]any{alSym("call-void"), "rt_w1d_aead_zero_buf", alSym("ctag"), 16},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("slen"), 0},
								[]any{
									alSym("call-void"),
									"rt_w1d_chacha20_xor_open_sw",
									alSym("kp"),
									alSym("np"),
									alSym("sp"),
									alSym("slen"),
									alSym("dp"),
									alSym("mask"),
								},
							},
							[]any{
								alSym("ret"),
								[]any{alSym("select"), []any{alSym("=="), alSym("ok"), 1}, alSym("slen"), -2},
							},
						},
					},
				},
			},
		},
	}
}

// Borrowed-buffer zero-copy SHA-256 and HMAC-SHA256 kernels (register-arg no-TC entries, zero GC/alloc).
// local
func xaAirRtW1dZcHashKernels() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_zc_sha256_raw",
			[]any{
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("mlen"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("ocap"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{
						alSym("!="),
						[]any{alSym("call"), "rt_zc_span_bad", alSym("mp"), alSym("mlen"), 1073741824, 0},
						0,
					},
					[]any{
						alSym("!="),
						[]any{alSym("call"), "rt_zc_span_bad", alSym("op"), alSym("ocap"), 1073741824, 1},
						0,
					},
					[]any{alSym("<"), alSym("ocap"), 32},
				},
				[]any{alSym("ret"), -1},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("op"), alSym("mp")},
					[]any{
						alSym("!="),
						[]any{alSym("call"), "rt_zc_overlaps", alSym("op"), 32, alSym("mp"), alSym("mlen")},
						0,
					},
				},
				[]any{alSym("ret"), -1},
			},
			[]any{alSym("call-void"), "rt_sha256_raw", alSym("mp"), alSym("mlen"), alSym("op")},
			[]any{alSym("ret"), 32},
		},
		[]any{
			alSym("routine"),
			"rt_zc_hmac_sha256_raw",
			[]any{
				[]any{alSym("kp"), alSym("i64")},
				[]any{alSym("klen"), alSym("i64")},
				[]any{alSym("mp"), alSym("i64")},
				[]any{alSym("mlen"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("ocap"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{
						alSym("!="),
						[]any{alSym("call"), "rt_zc_span_bad", alSym("kp"), alSym("klen"), 1073741824, 0},
						0,
					},
					[]any{
						alSym("!="),
						[]any{alSym("call"), "rt_zc_span_bad", alSym("mp"), alSym("mlen"), 1073741824, 0},
						0,
					},
					[]any{
						alSym("!="),
						[]any{alSym("call"), "rt_zc_span_bad", alSym("op"), alSym("ocap"), 1073741824, 1},
						0,
					},
					[]any{alSym("<"), alSym("ocap"), 32},
				},
				[]any{alSym("ret"), -1},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("op"), alSym("mp")},
						[]any{
							alSym("!="),
							[]any{alSym("call"), "rt_zc_overlaps", alSym("op"), 32, alSym("mp"), alSym("mlen")},
							0,
						},
					},
					[]any{
						alSym("!="),
						[]any{alSym("call"), "rt_zc_overlaps", alSym("op"), 32, alSym("kp"), alSym("klen")},
						0,
					},
				},
				[]any{alSym("ret"), -1},
			},
			[]any{
				alSym("call-void"),
				"rt_hmac_sha256_raw",
				alSym("kp"),
				alSym("klen"),
				alSym("mp"),
				alSym("mlen"),
				alSym("op"),
			},
			[]any{alSym("ret"), 32},
		},
	}
}

// Boxed !ffi fallback helpers and hash wrappers (`rt_ffi_zc_sha256`, `rt_ffi_zc_hmac_sha256`), with Tier-1 sandbox -3
// denial and live Wasm32 linear-memory bounds validation.
// local
func xaAirRtW1dZcFfiHashWrappers() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_zc_wasm_span_ok",
			[]any{[]any{alSym("p"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("wasm32"),
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<"), alSym("n"), 0}, []any{alSym(">"), alSym("n"), 1073741824}},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("top"),
								alSym("i64"),
								[]any{alSym("shl"), []any{alSym("call"), "rt_wasm_memory_size"}, 16},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("n"), 0},
							[]any{alSym("ret"), []any{alSym("if"), []any{alSym("u<="), alSym("p"), alSym("top")}, 1, 0}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("p"), 0},
								[]any{alSym("u>"), alSym("p"), alSym("top")},
								[]any{alSym("u>"), alSym("n"), []any{alSym("-"), alSym("top"), alSym("p")}},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{alSym("ret"), 1},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret"), 1}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_zc_pack2",
			[]any{
				[]any{alSym("args"), alSym("ptr")},
				[]any{alSym("off"), alSym("i64")},
				[]any{alSym("pv"), alSym("val")},
				[]any{alSym("nv"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("pv")}},
					[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("nv")}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("args"), alSym("off"), alSym("p")},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("args"),
					[]any{alSym("+"), alSym("off"), 8},
					alSym("n"),
				},
				[]any{alSym("tailcall"), "rt_ffi_zc_wasm_span_ok", alSym("p"), alSym("n")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_zc_sha256",
			[]any{
				[]any{alSym("mp"), alSym("val")},
				[]any{alSym("ml"), alSym("val")},
				[]any{alSym("op"), alSym("val")},
				[]any{alSym("oc"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("m"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("mp")}},
					[]any{alSym("mn"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("ml")}},
					[]any{alSym("o"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("op")}},
					[]any{alSym("on"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("oc")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("call"), "rt_ffi_zc_wasm_span_ok", alSym("m"), alSym("mn")}, 0},
						[]any{alSym("=="), []any{alSym("call"), "rt_ffi_zc_wasm_span_ok", alSym("o"), alSym("on")}, 0},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -1, 3}}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{alSym("call"), "rt_zc_sha256_raw", alSym("m"), alSym("mn"), alSym("o"), alSym("on")},
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_zc_hmac_sha256",
			[]any{
				[]any{alSym("kp"), alSym("val")},
				[]any{alSym("kl"), alSym("val")},
				[]any{alSym("mp"), alSym("val")},
				[]any{alSym("ml"), alSym("val")},
				[]any{alSym("op"), alSym("val")},
				[]any{alSym("oc"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("k"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("kp")}},
					[]any{alSym("kn"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("kl")}},
					[]any{alSym("m"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("mp")}},
					[]any{alSym("mn"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("ml")}},
					[]any{alSym("o"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_u64", alSym("op")}},
					[]any{alSym("on"), alSym("i64"), []any{alSym("call"), "rt_ffi_val_to_i64", alSym("oc")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("call"), "rt_ffi_zc_wasm_span_ok", alSym("k"), alSym("kn")}, 0},
						[]any{alSym("=="), []any{alSym("call"), "rt_ffi_zc_wasm_span_ok", alSym("m"), alSym("mn")}, 0},
						[]any{alSym("=="), []any{alSym("call"), "rt_ffi_zc_wasm_span_ok", alSym("o"), alSym("on")}, 0},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -1, 3}}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_zc_hmac_sha256_raw",
								alSym("k"),
								alSym("kn"),
								alSym("m"),
								alSym("mn"),
								alSym("o"),
								alSym("on"),
							},
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
				},
			},
		},
	}
}

// Boxed !ffi fallback wrappers for the 6 zero-copy 12-arg AEAD builtins (per-algorithm direct dispatch for shaking).
// local
func xaAirRtW1dZcFfiAeadWrappers() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_zc_aes128_gcm_seal",
			[]any{
				[]any{alSym("kp"), alSym("val")},
				[]any{alSym("kl"), alSym("val")},
				[]any{alSym("np"), alSym("val")},
				[]any{alSym("nl"), alSym("val")},
				[]any{alSym("ap"), alSym("val")},
				[]any{alSym("al"), alSym("val")},
				[]any{alSym("sp"), alSym("val")},
				[]any{alSym("sl"), alSym("val")},
				[]any{alSym("dp"), alSym("val")},
				[]any{alSym("dc"), alSym("val")},
				[]any{alSym("tp"), alSym("val")},
				[]any{alSym("tl"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("args"), alSym("ptr"), []any{alSym("alloca"), 96}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 0, alSym("kp"), alSym("kl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 16, alSym("np"), alSym("nl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 32, alSym("ap"), alSym("al")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 48, alSym("sp"), alSym("sl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 64, alSym("dp"), alSym("dc")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 80, alSym("tp"), alSym("tl")},
							0,
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -1, 3}}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{alSym("call"), "rt_zc_aes128_gcm_seal_ctx", alSym("args")},
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_zc_aes128_gcm_open",
			[]any{
				[]any{alSym("kp"), alSym("val")},
				[]any{alSym("kl"), alSym("val")},
				[]any{alSym("np"), alSym("val")},
				[]any{alSym("nl"), alSym("val")},
				[]any{alSym("ap"), alSym("val")},
				[]any{alSym("al"), alSym("val")},
				[]any{alSym("sp"), alSym("val")},
				[]any{alSym("sl"), alSym("val")},
				[]any{alSym("tp"), alSym("val")},
				[]any{alSym("tl"), alSym("val")},
				[]any{alSym("dp"), alSym("val")},
				[]any{alSym("dc"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("args"), alSym("ptr"), []any{alSym("alloca"), 96}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 0, alSym("kp"), alSym("kl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 16, alSym("np"), alSym("nl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 32, alSym("ap"), alSym("al")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 48, alSym("sp"), alSym("sl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 64, alSym("tp"), alSym("tl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 80, alSym("dp"), alSym("dc")},
							0,
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -1, 3}}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{alSym("call"), "rt_zc_aes128_gcm_open_ctx", alSym("args")},
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_zc_aes256_gcm_seal",
			[]any{
				[]any{alSym("kp"), alSym("val")},
				[]any{alSym("kl"), alSym("val")},
				[]any{alSym("np"), alSym("val")},
				[]any{alSym("nl"), alSym("val")},
				[]any{alSym("ap"), alSym("val")},
				[]any{alSym("al"), alSym("val")},
				[]any{alSym("sp"), alSym("val")},
				[]any{alSym("sl"), alSym("val")},
				[]any{alSym("dp"), alSym("val")},
				[]any{alSym("dc"), alSym("val")},
				[]any{alSym("tp"), alSym("val")},
				[]any{alSym("tl"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("args"), alSym("ptr"), []any{alSym("alloca"), 96}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 0, alSym("kp"), alSym("kl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 16, alSym("np"), alSym("nl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 32, alSym("ap"), alSym("al")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 48, alSym("sp"), alSym("sl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 64, alSym("dp"), alSym("dc")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 80, alSym("tp"), alSym("tl")},
							0,
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -1, 3}}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{alSym("call"), "rt_zc_aes256_gcm_seal_ctx", alSym("args")},
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_zc_aes256_gcm_open",
			[]any{
				[]any{alSym("kp"), alSym("val")},
				[]any{alSym("kl"), alSym("val")},
				[]any{alSym("np"), alSym("val")},
				[]any{alSym("nl"), alSym("val")},
				[]any{alSym("ap"), alSym("val")},
				[]any{alSym("al"), alSym("val")},
				[]any{alSym("sp"), alSym("val")},
				[]any{alSym("sl"), alSym("val")},
				[]any{alSym("tp"), alSym("val")},
				[]any{alSym("tl"), alSym("val")},
				[]any{alSym("dp"), alSym("val")},
				[]any{alSym("dc"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("args"), alSym("ptr"), []any{alSym("alloca"), 96}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 0, alSym("kp"), alSym("kl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 16, alSym("np"), alSym("nl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 32, alSym("ap"), alSym("al")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 48, alSym("sp"), alSym("sl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 64, alSym("tp"), alSym("tl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 80, alSym("dp"), alSym("dc")},
							0,
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -1, 3}}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{alSym("call"), "rt_zc_aes256_gcm_open_ctx", alSym("args")},
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_zc_chacha20_poly1305_seal",
			[]any{
				[]any{alSym("kp"), alSym("val")},
				[]any{alSym("kl"), alSym("val")},
				[]any{alSym("np"), alSym("val")},
				[]any{alSym("nl"), alSym("val")},
				[]any{alSym("ap"), alSym("val")},
				[]any{alSym("al"), alSym("val")},
				[]any{alSym("sp"), alSym("val")},
				[]any{alSym("sl"), alSym("val")},
				[]any{alSym("dp"), alSym("val")},
				[]any{alSym("dc"), alSym("val")},
				[]any{alSym("tp"), alSym("val")},
				[]any{alSym("tl"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("args"), alSym("ptr"), []any{alSym("alloca"), 96}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 0, alSym("kp"), alSym("kl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 16, alSym("np"), alSym("nl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 32, alSym("ap"), alSym("al")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 48, alSym("sp"), alSym("sl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 64, alSym("dp"), alSym("dc")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 80, alSym("tp"), alSym("tl")},
							0,
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -1, 3}}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{alSym("call"), "rt_zc_chacha20_poly1305_seal_ctx", alSym("args")},
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_zc_chacha20_poly1305_open",
			[]any{
				[]any{alSym("kp"), alSym("val")},
				[]any{alSym("kl"), alSym("val")},
				[]any{alSym("np"), alSym("val")},
				[]any{alSym("nl"), alSym("val")},
				[]any{alSym("ap"), alSym("val")},
				[]any{alSym("al"), alSym("val")},
				[]any{alSym("sp"), alSym("val")},
				[]any{alSym("sl"), alSym("val")},
				[]any{alSym("tp"), alSym("val")},
				[]any{alSym("tl"), alSym("val")},
				[]any{alSym("dp"), alSym("val")},
				[]any{alSym("dc"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("args"), alSym("ptr"), []any{alSym("alloca"), 96}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 0, alSym("kp"), alSym("kl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 16, alSym("np"), alSym("nl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 32, alSym("ap"), alSym("al")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 48, alSym("sp"), alSym("sl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 64, alSym("tp"), alSym("tl")},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_ffi_zc_pack2", alSym("args"), 80, alSym("dp"), alSym("dc")},
							0,
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), -1, 3}}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{alSym("call"), "rt_zc_chacha20_poly1305_open_ctx", alSym("args")},
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}}},
				},
			},
		},
	}
}

// Exported Wave 1 Data zero-copy borrowed-buffer crypto and lazy HW probe routines.
func xaAirRtW1dZcCryptoRoutines() any {
	return xaAirRtW1dConcat(
		[]any{
			xaAirRtW1dZcHwProbes(),
			xaAirRtW1dZcHelpers(),
			xaAirRtW1dZcGcmKernels(),
			xaAirRtW1dZcChachaKernels(),
			xaAirRtW1dZcHashKernels(),
			xaAirRtW1dZcFfiHashWrappers(),
			xaAirRtW1dZcFfiAeadWrappers(),
		},
	)
}

// Runtime symbols rooted and exported by the zero-copy crypto verification `.o` emitter.
// local
func xaAirRtW1dZcTestRoots() any {
	return []any{
		"rt_zc_aes128_gcm_seal_ctx",
		"rt_zc_aes128_gcm_open_ctx",
		"rt_zc_aes256_gcm_seal_ctx",
		"rt_zc_aes256_gcm_open_ctx",
		"rt_zc_chacha20_poly1305_seal_ctx",
		"rt_zc_chacha20_poly1305_open_ctx",
		"rt_zc_sha256_raw",
		"rt_zc_hmac_sha256_raw",
		"rt_zc_zero_bytes",
		"rt_w1d_aead_hw_flags",
		"rt_w1d_sha256_hw_flag",
		"rt_w1d_aead_tag_eq",
	}
}

// Emit a standalone verified x86-64 ELF64 `.o` containing only the `rt_zc_*` no-TC call tree and HW leaves.
// local
// !caps: (!io !fs-rw)
func xaAirRtW1dZcEmitX64(td any, lmod any, rtLmap any, cmod1 any, o2P any, outPath any) any {
	cr := xaBeX64CompileModFullOpts(lmod, rtLmap, cmod1, (!alTruthy(o2P)), true, true, true)
	_chk := func() any { if alTruthy(xaAirErrP(cr)) { return func() any { panic(alCat("zc-emit-x64: ", alStr(alTail(cr)))) }() }; return true }()
	irs := alHead(alTail(cr))
	cmod2 := alHead(alTail(alTail(cr)))
	hwIr := xaAppendFast(
		xaRtAeadX64Ir(),
		xaAppendFast(reverse(xaAirM4bTrampShaniOnlyIr(nil)), reverse(xaRtX64DetectSse41Onto(nil))),
	)
	code := xaNormInsts(xaAppendFast(hwIr, xaObjFlattenIrsRev(irs, nil)))
	rtd := reverse(
		xaAsm(
			xaRtDataQ("rt_has_sse41", 0, xaRtDataQ("rt_has_sha_ni", 0, xaRtDataQ("rt_cli_envp", 0, nil))),
			align16(),
			label("m4b_shani_shuf"),
			xaRtActEmitU32sOnto([]any{66051, 67438087, 134810123, 202182159}),
			align16(),
			label("m4b_shani_k32"),
			xaRtActEmitU32sOnto(xaRtActShaKList()),
			align8(),
		),
	)
	dat := xaNormInsts(xaAppendFast(rtd, xaBuildUserData(cmod2)))
	gdefs := alCons("rt_x64_detect_sha_ni", alCons("rt_has_sha_ni", xaAirRtW1dZcTestRoots()))
	defs := xaObjX64CollectDefs(dat, xaObjX64CollectDefs(code, map[any]any{}))
	exts := xaObjX64CollectExts(code, defs, map[any]any{}, nil)
	bundle := xaEmitX64ObjBundle(code, dat, 0, gdefs, exts, []any{alCons(alSym("target"), td)})
	return xaObjWriteFile(outPath, xaObjElfEmit(bundle))
}

// Emit a standalone verified AArch64 ELF64 or Apple Mach-O `.o` containing only the `rt_zc_*` no-TC call tree.
// local
// !caps: (!io !fs-rw)
func xaAirRtW1dZcEmitA64(td any, lmod any, rtLmap any, cmod1 any, o2P any, outPath any) any {
	cr := xaBeA64CompileModFullOpts(lmod, rtLmap, cmod1, (!alTruthy(o2P)), true, true, true)
	_chk := func() any { if alTruthy(xaAirErrP(cr)) { return func() any { panic(alCat("zc-emit-a64: ", alStr(alTail(cr)))) }() }; return true }()
	irs := alHead(alTail(cr))
	cmod2 := alHead(alTail(alTail(cr)))
	code := xaAppendFast(xaBeA64TrampSbRawIr(nil, true, nil, nil), xaObjFlattenIrsRev(irs, nil))
	udata := xaBeA64X86dataToA64Loop(xaBuildUserData(cmod2), nil)
	refs := xaObjA64CollectRefLbls(udata, xaObjA64CollectRefLbls(code, map[any]any{}))
	rtd := xaObjA64ShakeRtDataLoop(xaBeA64RtDataGlobalsBaseTgt(td, nil), refs, nil, nil, nil, nil)
	dat := xaAppendFast(rtd, udata)
	gdefs := alCons("rt_has_sha_ni", xaAirRtW1dZcTestRoots())
	bundle := xaBeA64EmitObjBundle(code, dat, 0, gdefs, nil, td, []any{alCons(alSym("lib-p"), true)})
	return xaObjWriteFile(
		outPath,
		func() any { if alTruthy(xaTgtAppleP(td)) { return xaObjMachoEmit(bundle) }; return xaObjElfEmit(bundle) }(),
	)
}

// Shake `forms` to ONLY the transitive call tree of `roots` (zero GC/PAL/error roots), returning `(lmod . lmap)`.
// local
func xaAirRtW1dZcShakeMod(td any, roots any) any {
	forms := xaAirRtFullMergedFormsFor(td)
	maps := xaAirRtRawBuildMapsAndLbls(
		forms,
		map[any]any{},
		map[any]any{},
		xaAirRtDefaultSigs(),
		nil,
		map[any]any{},
	)
	bodyM := nth(0, maps)
	aliasM := nth(1, maps)
	sigs := nth(2, maps)
	lmap := xaAirRtAddTrampLbls(nth(4, maps))
	visited := xaAirRtRawWorklistIndexed(roots, map[any]any{}, aliasM, bodyM, td, xaAirRtBcloTable(), nil)
	kept := xaAirRtRawFilterForms(forms, visited, nil)
	dr := xaAirRtSplitModItems(kept, nil, nil)
	data := xaAirRtRawLiveData(alHead(dr), visited, nil)
	fns := xaAirLFixEffectsOpts(xaAirRtLowerRoutines(alTail(dr), td, sigs), true)
	return alCons(xaAirMkMod("xa_rt_zc_test", data, fns, []any{"privileged"}), lmap)
}

// Compiler CLI entry (`--call xa-air-rt-w1d-zc-emit-test-obj-cli -- <target> <-O1|-O2> <out.o>`) for Wave 1 runtime tests.
// !caps: (!io !fs-rw)
func xaAirRtW1dZcEmitTestObjCli() any {
	args := xaObjCliAfterDd(sysArgv())
	tname := alHead(args)
	o2P := alEqual(alHead(alTail(args)), "-O2")
	outPath := nth(2, args)
	td := xaTgtLookup(tname)
	_tchk := func() any { if (td == nil) { return func() any { panic(alCat("zc-emit: unknown target ", tname)) }() }; return true }()
	shk := xaAirRtW1dZcShakeMod(td, xaAirRtW1dZcTestRoots())
	lmod0 := alHead(shk)
	lmodr := func() any { if alTruthy(o2P) { return xaAirOptLMod(lmod0) }; return xaAirOk(lmod0) }()
	lmod := func() any { if alTruthy(xaAirErrP(lmodr)) { return func() any { panic(alCat("zc-emit opt: ", alStr(alTail(lmodr)))) }() }; return alTail(lmodr) }()
	cmod0 := func() any { if alTruthy(o2P) { return xaCmodSetO2(xaCmodNew(), []any{true, nil, nil, nil}) }; return xaCmodNew() }()
	cmod1 := xaAirPreinternDataLoop(xaAirModData(lmod), cmod0)
	if alTruthy(xaTgtX64P(td)) {
		xaAirRtW1dZcEmitX64(td, lmod, alTail(shk), cmod1, o2P, outPath)
	} else {
		xaAirRtW1dZcEmitA64(td, lmod, alTail(shk), cmod1, o2P, outPath)
	}
	return 0
}

// True when AIR-L routine `afn` is a hand-emitted HW leaf stub (replaced by native asm at link time) to keep external
// in CT dumps so `alien-ir-verify --ct-check --ct-rt` applies the audited HW leaf summaries instead of dummy `(ret 0)`.
// local
func xaAirRtW1dZcHwStubP(afn any) any {
	nm := alStr(xaAirFnName(afn))
	return alOr(
		xaAirVHasAttrP(xaAirFnAttrs(afn), "a64-aead-hw"),
		func() any {
			return (alEqual(nm, "rt_aead_hw_probe") ||
				alEqual(nm, "rt_aead_aes128_gcm_hw") ||
				alEqual(nm, "rt_aead_aes256_gcm_hw") ||
				alEqual(nm, "rt_aead_chacha20_avx2") ||
				alEqual(nm, "rt_aead_chacha20_avx512") ||
				alEqual(nm, "rt_sha256_blocks_shani"))
		},
	)
}

// Filter out HW leaf stub functions from `fns` in order so CT dumps keep HW leaves external.
// local
func xaAirRtW1dZcFilterStubs(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else if alTruthy(xaAirRtW1dZcHwStubP(alHead(fns))) {
		return xaAirRtW1dZcFilterStubs(alTail(fns), acc)
	} else {
		return xaAirRtW1dZcFilterStubs(alTail(fns), alCons(alHead(fns), acc))
	}
}

// Compiler CLI entry (`--call xa-air-rt-w1d-zc-dump-mir-cli -- <target> <-O1|-O2> <out.airdump>`) dumping the exact
// shaken `rt_zc_*` AIR-L and post-RA x86-64/AArch64 MIR for `alien-ir-verify --ct-check --ct-rt`.
// !caps: (!io !fs-rw !try)
func xaAirRtW1dZcDumpMirCli() any {
	args := xaObjCliAfterDd(sysArgv())
	tname := alHead(args)
	o2P := alEqual(alHead(alTail(args)), "-O2")
	outPath := nth(2, args)
	td := xaTgtLookup(tname)
	_tchk := func() any { if (td == nil) { return func() any { panic(alCat("zc-dump: unknown target ", tname)) }() }; return true }()
	shk := xaAirRtW1dZcShakeMod(td, xaAirRtW1dZcTestRoots())
	lmod0 := alHead(shk)
	lmod1 := xaAirMkMod(
		xaAirModName(lmod0),
		xaAirModData(lmod0),
		xaAirRtW1dZcFilterStubs(xaAirModFuncs(lmod0), nil),
		xaAirModAttrs(lmod0),
	)
	lmodr := func() any { if alTruthy(o2P) { return xaAirOptLMod(lmod1) }; return xaAirOk(lmod1) }()
	lmod := func() any { if alTruthy(xaAirErrP(lmodr)) { return func() any { panic(alCat("zc-dump opt: ", alStr(alTail(lmodr)))) }() }; return alTail(lmodr) }()
	vres := xaAirVerifyModOpts(lmod, true)
	_vchk := func() any { if (nth(0, vres) == nil) { return func() any { panic(alCat("zc-dump verify: ", alStr(nth(1, vres)))) }() }; return true }()
	cmod0 := func() any { if alTruthy(o2P) { return xaCmodSetO2(xaCmodNew(), []any{true, nil, nil, nil}) }; return xaCmodNew() }()
	cmod1 := xaAirPreinternDataLoop(xaAirModData(lmod), cmod0)
	dm := xaBeX64BuildDataMapLoop(xaAirModData(lmod), map[any]any{})
	lfuncs := xaAirModFuncs(lmod)
	lmap := alTail(shk)
	sl := xaAirPrintMod(lmod)
	x64P := xaTgtX64P(td)
	root := func() any { if alTruthy(x64P) { return xaBeX64MirDumpRoot() }; return xaBeA64MirDumpRoot() }()
	mstr := func() any {
		if alTruthy(x64P) {
			if alTruthy(o2P) {
				return "\"rt-zc-o2\""
			} else {
				return "\"rt-zc-o1\""
			}
		} else if alTruthy(o2P) {
			return "\"rt-zc-a64-o2\""
		} else {
			return "\"rt-zc-a64-o1\""
		}
	}()
	smir := func() any {
		if alTruthy(x64P) {
			return xaDumpAirMirFnsLoop(lfuncs, lmap, dm, cmod1, nil, nil, alCons("(\n", nil))
		} else {
			return xaDumpAirA64FnsLoop(
				lfuncs,
				lmap,
				dm,
				cmod1,
				xaAirRaTargetA64(),
				map[any]any{},
				nil,
				alCons("(\n", nil),
			)
		}
	}()
	xaDumpAirA64Write(
		outPath,
		[]any{xaCat5("(", root, " ", mstr, "\nnil\n"), sl, "\n", smir, ")\n"},
	)
	return 0
}

