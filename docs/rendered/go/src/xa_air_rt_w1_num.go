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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alList(xs ...any) []any { return xs }
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }

// Stage-0 tail-recursive helper extracting fixed-width little-endian bytes from an integer.
func xaAirRtW1nU64Bytes(v any, k any, acc any) any {
	if (k <= 0) {
		return reverse(acc)
	} else {
		q := alDiv(v, 256)
		return xaAirRtW1nU64Bytes(q, (k - 1), alCons((v - (q * 256)), acc))
	}
}

// Flattens a list of 64-bit unsigned table entries into contiguous little-endian raw bytes.
func xaAirRtW1nU64sBytes(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		bs := xaAirRtW1nU64Bytes(alHead(xs), 8, nil)
		return xaAirRtW1nU64sBytes(alTail(xs), xaRevPrepend(bs, acc))
	}
}

// Returns the Ryu compressed 128-bit positive power-of-5 base table (26 u64 words) for f64 formatting.
func xaAirRtW1nRyuBspList() any {
	return []any{
		0,
		1152921504606846976,
		0,
		1490116119384765625,
		1032610780636961552,
		1925929944387235853,
		7910200175544436838,
		1244603055572228341,
		alBigInt("16941905809032713930"),
		1608611746708759036,
		alBigInt("13024893955298202172"),
		2079081953128979843,
		6607496772837067824,
		1343575221513417750,
		alBigInt("17332926989895652603"),
		1736530273035216783,
		alBigInt("13037379183483547984"),
		2244412773384604712,
		1605989338741628675,
		1450417759929778918,
		alBigInt("9630225068416591280"),
		1874621017369538693,
		665883850346957067,
		1211445438634777304,
		alBigInt("14931890668723713708"),
		1565756531257009982,
	}
}

// Returns the Ryu compressed 128-bit inverse power-of-5 base table (30 u64 words) for f64 formatting.
func xaAirRtW1nRyuBinvList() any {
	return []any{
		1,
		2305843009213693952,
		5955668970331000884,
		1784059615882449851,
		8982663654677661702,
		1380349269358112757,
		7286864317269821294,
		2135987035920910082,
		7005857020398200553,
		1652639921975621497,
		alBigInt("17965325103354776697"),
		1278668206209430417,
		8928596168509315048,
		1978643211784836272,
		alBigInt("10075671573058298858"),
		1530901034580419511,
		597001226353042382,
		1184477304306571148,
		1527430471115325346,
		1832889850782397517,
		alBigInt("12533209867169019542"),
		1418129833677084982,
		5577825024675947042,
		2194449627517475473,
		alBigInt("11006974540203867551"),
		1697873161311732311,
		alBigInt("10313493231639821582"),
		1313665730009899186,
		alBigInt("12701016819766672773"),
		2032799256770390445,
	}
}

// Returns the Ryu carry/correction words used to reconstruct full-precision positive power-of-5 factors.
func xaAirRtW1nRyuCspList() any {
	return []any{
		0,
		0,
		6442779239488946176,
		6220972010396472661,
		4635703820235900164,
		4922510535042617669,
		4611756388334785872,
		6149196236022088768,
		4617668810500292677,
		5854773340573897045,
		261,
	}
}

// Returns the Ryu carry/correction words used to reconstruct full-precision inverse power-of-5 factors.
func xaAirRtW1nRyuCinvList() any {
	return []any{
		289731507291178324,
		18018882724040704,
		4689748411610628096,
		281767034487892,
		4899916674825715712,
		6148821228368249936,
		4611756388537161044,
		286972551626753,
		384307163839943697,
		4612811919680673024,
		84148496,
	}
}

// Generates exact 64-bit powers of 5 (5^0..5^(n-1)) for Ryu scaling and Eisel-Lemire decimal parsing.
func xaAirRtW1nP5ListLoop(n any, cur any, acc any) any {
	if (n <= 0) {
		return reverse(acc)
	} else {
		return xaAirRtW1nP5ListLoop((n - 1), (cur * 5), alCons(cur, acc))
	}
}

// Cache the first 64 exact Ryu factors per direction. e is the leading power of two in 5^q.
// Larger exponents still use the compact tables; both paths return the same 125-bit factor.
func xaAirRtW1nRyuHot(q any, p any, e any, inv any, acc any) any {
	if (q >= 64) {
		return reverse(acc)
	} else {
		v := func() any { if alTruthy(inv) { return (alDiv((e * alBigInt("42535295865117307932921825928971026432")), p) + 1) }; return alDiv((p * alBigInt("21267647932558653966460912964485513216")), e) }()
		u := alBigInt("18446744073709551616")
		next := (p * 5)
		e4 := (e * 4)
		return xaAirRtW1nRyuHot(
			(q + 1),
			next,
			func() any { if (next >= (e4 * 2)) { return (e4 * 2) }; return e4 }(),
			inv,
			alCons(alDiv(v, u), alCons(alMod(v, u), acc)),
		)
	}
}

// Multiplicative-inverse divisibility pairs for 5^p, p = 0..23: (inv(5)^p mod 2^64, floor((2^64 - 1) / 5^p)). A u64 v is
// a multiple of 5^p exactly when (v * inv) mod 2^64 <= the bound, the O(1) form of Ryu's 5^q trailing-zero loops.
func xaAirRtW1nP5divList(p any, inv any, p5 any, acc any) any {
	if (p > 23) {
		return reverse(acc)
	} else {
		return xaAirRtW1nP5divList(
			(p + 1),
			alMod((inv * alBigInt("14757395258967641293")), alBigInt("18446744073709551616")),
			(p5 * 5),
			alCons(alDiv(alBigInt("18446744073709551615"), p5), alCons(inv, acc)),
		)
	}
}

// Returns IEEE-754 bit patterns for exact f64 powers of 10 (10^0..10^22) for fast float conversion.
func xaAirRtW1nF64Pow10List() any {
	return []any{
		4607182418800017408,
		4621819117588971520,
		4636737291354636288,
		4652007308841189376,
		4666723172467343360,
		4681608360884174848,
		4696837146684686336,
		4711630319722168320,
		4726483295884279808,
		4741671816366391296,
		4756540486875873280,
		4771362005757984768,
		4786511204640096256,
		4801453603149578240,
		4816244402031689728,
		4831355200913801216,
		4846369599423283200,
		4861130398305394688,
		4876203697187506176,
		4891288408196988160,
		4906019910204099648,
		4921056587992461136,
		4936209963552724370,
	}
}

// Returns the 20 unsigned 64-bit powers of ten (10^0..10^19) emitted into `rt_d_ryu_pow10_u64`: Ryu digit counts,
// fraction splits and the floor(log10) of any u64 interval width index it directly.
func xaAirRtW1nPow10U64List() any {
	return []any{
		1,
		10,
		100,
		1000,
		10000,
		100000,
		1000000,
		10000000,
		100000000,
		1000000000,
		10000000000,
		100000000000,
		1000000000000,
		10000000000000,
		100000000000000,
		1000000000000000,
		10000000000000000,
		100000000000000000,
		1000000000000000000,
		alBigInt("10000000000000000000"),
	}
}

// Builds the raw byte table of 100 pre-allocated 24-byte Alien string heap objects ("0".."99")
// so rt_b_number_to_string returns static immutable strings with zero nursery allocation for 0..99.
func xaAirRtW1nI100StrsRev(n any, acc any) any {
	if (n < 0) {
		return acc
	} else {
		two := (n >= 10)
		q := func() any { if alTruthy(two) { return alDiv(n, 10) }; return 0 }()
		b0 := (func() any { if alTruthy(two) { return q }; return n }() + 48)
		b1 := func() any { if alTruthy(two) { return ((n - (q * 10)) + 48) }; return 0 }()
		slen := func() any { if alTruthy(two) { return 2 }; return 1 }()
		__th_1 := acc
		__th_2 := alCons(0, __th_1)
		__th_3 := alCons(0, __th_2)
		__th_4 := alCons(0, __th_3)
		__th_5 := alCons(0, __th_4)
		__th_6 := alCons(0, __th_5)
		__th_7 := alCons(0, __th_6)
		__th_8 := alCons(b1, __th_7)
		__th_9 := alCons(b0, __th_8)
		__th_10 := alCons(0, __th_9)
		__th_11 := alCons(0, __th_10)
		__th_12 := alCons(0, __th_11)
		__th_13 := alCons(0, __th_12)
		__th_14 := alCons(0, __th_13)
		__th_15 := alCons(0, __th_14)
		__th_16 := alCons(0, __th_15)
		__th_17 := alCons(slen, __th_16)
		__th_18 := alCons(0, __th_17)
		__th_19 := alCons(0, __th_18)
		__th_20 := alCons(0, __th_19)
		__th_21 := alCons(0, __th_20)
		__th_22 := alCons(0, __th_21)
		__th_23 := alCons(0, __th_22)
		__th_24 := alCons(24, __th_23)
		__th_25 := alCons(16, __th_24)
		return xaAirRtW1nI100StrsRev((n - 1), __th_25)
	}
}

// Public export returning Wave 1 Numerics static (data ...) forms: special-float/error strings,
// cached 0..99 string table, 2-digit decimal pair table, exact f64 powers of 10, and compressed Ryu tables.
func xaAirRtW1nData() any {
	return []any{
		[]any{
			alSym("data"),
			"rt_d_msg_f64_int",
			"string",
			"f64->int: value is NaN, infinite, or outside the 64-bit integer range\n",
		},
		[]any{
			alSym("data"),
			"rt_d_msg_bits_f64",
			"string",
			"bits->f64 expects an integer from 0 to 18446744073709551615\n",
		},
		[]any{alSym("data"), "rt_d_nan", "string", "nan"},
		[]any{alSym("data"), "rt_d_inf", "string", "inf"},
		[]any{alSym("data"), "rt_d_neg_inf", "string", "-inf"},
		[]any{alSym("data"), "rt_d_pos_zero", "string", "0.0"},
		[]any{alSym("data"), "rt_d_neg_zero", "string", "-0.0"},
		[]any{alSym("data"), "rt_d_zero_str", "string", "0"},
		[]any{alSym("data"), "rt_d_w1n_sb_mem", "string", "Sandbox memory limit exceeded"},
		[]any{
			alSym("data"),
			"rt_d_digits100",
			"string",
			"00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899",
		},
		[]any{alSym("data"), "rt_d_w1n_i100_strs", "raw", xaAirRtW1nI100StrsRev(99, nil)},
		[]any{
			alSym("data"),
			"rt_d_f64_pow10",
			"raw",
			xaAirRtW1nU64sBytes(xaAirRtW1nF64Pow10List(), nil),
		},
		[]any{
			alSym("data"),
			"rt_d_w1n_ryu_hot_pos",
			"raw",
			xaAirRtW1nU64sBytes(xaAirRtW1nRyuHot(0, 1, 1, nil, nil), nil),
		},
		[]any{
			alSym("data"),
			"rt_d_w1n_ryu_hot_inv",
			"raw",
			xaAirRtW1nU64sBytes(xaAirRtW1nRyuHot(0, 1, 1, true, nil), nil),
		},
		[]any{
			alSym("data"),
			"rt_d_ryu_pow10_u64",
			"raw",
			xaAirRtW1nU64sBytes(xaAirRtW1nPow10U64List(), nil),
		},
		[]any{
			alSym("data"),
			"rt_d_w1n_p5div",
			"raw",
			xaAirRtW1nU64sBytes(xaAirRtW1nP5divList(0, 1, 1, nil), nil),
		},
		[]any{
			alSym("data"),
			"rt_d_ryu_p5",
			"raw",
			xaAirRtW1nU64sBytes(xaAirRtW1nP5ListLoop(26, 1, nil), nil),
		},
		[]any{alSym("data"), "rt_d_ryu_bsp", "raw", xaAirRtW1nU64sBytes(xaAirRtW1nRyuBspList(), nil)},
		[]any{alSym("data"), "rt_d_ryu_binv", "raw", xaAirRtW1nU64sBytes(xaAirRtW1nRyuBinvList(), nil)},
		[]any{alSym("data"), "rt_d_ryu_csp", "raw", xaAirRtW1nU64sBytes(xaAirRtW1nRyuCspList(), nil)},
		[]any{alSym("data"), "rt_d_ryu_cinv", "raw", xaAirRtW1nU64sBytes(xaAirRtW1nRyuCinvList(), nil)},
	}
}

// Scan a bounded byte span once (with 8-byte SWAR chunks for long fixnums). A non-fixnum result encodes the first digit's offset and the minus flag.
func xaAirRtW1nParseFixnumFastRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1n_parse_fixnum_fast",
		[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("if"), []any{alSym("<="), alSym("n"), 0}, []any{alSym("ret"), 0}},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("buf"), alSym("n")}},
				[]any{alSym("p"), alSym("i64"), alSym("buf")},
				[]any{
					alSym("c"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p")}, 0},
					},
				},
				[]any{alSym("mask"), alSym("i64"), 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u<="), alSym("c"), 32},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("p"), alSym("end")},
					[]any{
						alSym("set!"),
						alSym("c"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p")}, 0},
						},
					},
					[]any{alSym("if"), []any{alSym("u>"), alSym("c"), 32}, []any{alSym("break")}},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("c"), 32},
							[]any{alSym("!="), alSym("c"), 10},
							[]any{alSym("!="), alSym("c"), 9},
							[]any{alSym("!="), alSym("c"), 13},
						},
						[]any{alSym("break")},
					},
					[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
				},
			},
			[]any{alSym("if"), []any{alSym("u>="), alSym("p"), alSym("end")}, []any{alSym("ret"), 0}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("c"), 45},
				[]any{
					alSym("progn"),
					[]any{alSym("set!"), alSym("mask"), -1},
					[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("c"), 43},
					[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), []any{alSym("-"), alSym("end"), alSym("p")}, 18},
				[]any{
					alSym("ret"),
					[]any{
						alSym("or"),
						[]any{alSym("shl"), []any{alSym("-"), alSym("p"), alSym("buf")}, 2},
						[]any{alSym("select"), []any{alSym("=="), alSym("mask"), 0}, 1, 3},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("acc"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("u<="), []any{alSym("+"), alSym("p"), 8}, alSym("end")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("v0"),
								alSym("i64"),
								[]any{
									alSym("xor"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
									3472328296227680304,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("or"), alSym("v0"), []any{alSym("+"), alSym("v0"), 434041037028460038}},
									-1085102592571150096,
								},
								0,
							},
							[]any{alSym("break")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("v1"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{alSym("shr"), []any{alSym("*"), alSym("v0"), 2561}, 8},
										71777214294589695,
									},
								},
								[]any{
									alSym("v2"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{alSym("shr"), []any{alSym("*"), alSym("v1"), 6553601}, 16},
										281470681808895,
									},
								},
								[]any{
									alSym("d8"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("*"), alSym("v2"), 42949672960001}, 32},
								},
							},
							[]any{
								alSym("set!"),
								alSym("acc"),
								[]any{alSym("+"), []any{alSym("*"), alSym("acc"), 100000000}, alSym("d8")},
							},
							[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 8}},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("u<"), alSym("p"), alSym("end")},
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
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("p")}, 0},
									},
									48,
								},
							},
						},
						[]any{alSym("if"), []any{alSym("u>"), alSym("d"), 9}, []any{alSym("break")}},
						[]any{
							alSym("set!"),
							alSym("acc"),
							[]any{alSym("+"), []any{alSym("*"), alSym("acc"), 10}, alSym("d")},
						},
						[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("p"), 1}},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("shl"),
						[]any{alSym("-"), []any{alSym("xor"), alSym("acc"), alSym("mask")}, alSym("mask")},
						3,
					},
				},
			},
		},
	}
}

// Typed Alien-S decimal exponent scanner leaf (`(slice u8) pos -> i64`, `noguard`, checked `at` proven in bounds).
// Shared by `rt_el_scan` and `rt_f64_parse_exact`; parses `e`/`E`, optional sign, and digits clamped once `e_val > 10^14`.
func xaAirRtW1nScanDecExpRoutine() any {
	return xaAirRtSExpand(
		[]any{
			alSym("def"),
			alSym("rt_w1n_scan_dec_exp"),
			[]any{[]any{alSym("s"), []any{alSym("slice"), alSym("u8")}}, []any{alSym("pos"), alSym("i64")}},
			alSym("->"),
			alSym("i64"),
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("n"), alSym("i64"), []any{alSym("len"), alSym("s")}},
					[]any{alSym("i"), alSym("i64"), alSym("pos")},
					[]any{alSym("e_val"), alSym("i64"), 0},
					[]any{alSym("e_neg"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<"), alSym("i"), 0}, []any{alSym(">="), alSym("i"), alSym("n")}},
					[]any{alSym("return"), 0},
				},
				[]any{
					alSym("let*"),
					[]any{[]any{alSym("ce"), alSym("i64"), []any{alSym("at"), alSym("s"), alSym("i")}}},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("!="), alSym("ce"), 101}, []any{alSym("!="), alSym("ce"), 69}},
						[]any{alSym("return"), 0},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{
							alSym("let*"),
							[]any{[]any{alSym("ce1"), alSym("i64"), []any{alSym("at"), alSym("s"), alSym("i")}}},
							[]any{
								alSym("if"),
								[]any{alSym("="), alSym("ce1"), 45},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("e_neg"), 1},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("="), alSym("ce1"), 43},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
							},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("d"),
									alSym("i64"),
									[]any{alSym("-"), []any{alSym("at"), alSym("s"), alSym("i")}, 48},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("d"), 9},
								[]any{
									alSym("return"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("e_neg"), 0},
										[]any{alSym("-"), 0, alSym("e_val")},
										alSym("e_val"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("e_val"), 100000000000000},
								[]any{
									alSym("set!"),
									alSym("e_val"),
									[]any{alSym("+"), []any{alSym("*"), alSym("e_val"), 10}, alSym("d")},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{
						alSym("return"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("e_neg"), 0},
							[]any{alSym("-"), 0, alSym("e_val")},
							alSym("e_val"),
						},
					},
				},
			},
		},
	)
}

// Alien-S let* bindings converting r (< 10^8) into its eight ASCII digits as the i64 `out`, first digit in the low byte,
// with no table loads: 4+4 digits into 32-bit lanes, 2+2 into 16-bit lanes, then tens/ones bytes plus '0'. Lane
// products stay below their lane width, so no carry crosses lanes.
func xaAirRtW1nSwar8Binds(r any, out any) any {
	return []any{
		[]any{alSym("sw_h"), alSym("i64"), []any{alSym("shr"), []any{alSym("*"), r, 109951163}, 40}},
		[]any{
			alSym("sw_v"),
			alSym("i64"),
			[]any{
				alSym("or"),
				alSym("sw_h"),
				[]any{alSym("shl"), []any{alSym("-"), r, []any{alSym("*"), alSym("sw_h"), 10000}}, 32},
			},
		},
		[]any{
			alSym("sw_t"),
			alSym("i64"),
			[]any{
				alSym("and"),
				[]any{alSym("shr"), []any{alSym("*"), alSym("sw_v"), 10486}, 20},
				545460846719,
			},
		},
		[]any{
			alSym("sw_w"),
			alSym("i64"),
			[]any{
				alSym("+"),
				[]any{alSym("shl"), alSym("sw_v"), 16},
				[]any{alSym("*"), alSym("sw_t"), -6553599},
			},
		},
		[]any{
			alSym("sw_d"),
			alSym("i64"),
			[]any{
				alSym("and"),
				[]any{alSym("shr"), []any{alSym("*"), alSym("sw_w"), 103}, 10},
				4222189076152335,
			},
		},
		[]any{
			out,
			alSym("i64"),
			[]any{
				alSym("+"),
				[]any{
					alSym("+"),
					[]any{alSym("shl"), alSym("sw_w"), 8},
					[]any{alSym("*"), alSym("sw_d"), -2559},
				},
				3472328296227680304,
			},
		},
	}
}

// Alien-S expression for exact decimal digit count (`1..8`) of `x` (`0 <= x < 10^8`) in 3 comparisons.
func xaAirRtW1nDlen8(x any) any {
	return []any{
		alSym("if"),
		[]any{alSym("u<"), x, 10000},
		[]any{
			alSym("if"),
			[]any{alSym("u<"), x, 100},
			[]any{alSym("if"), []any{alSym("u<"), x, 10}, 1, 2},
			[]any{alSym("if"), []any{alSym("u<"), x, 1000}, 3, 4},
		},
		[]any{
			alSym("if"),
			[]any{alSym("u<"), x, 1000000},
			[]any{alSym("if"), []any{alSym("u<"), x, 100000}, 5, 6},
			[]any{alSym("if"), []any{alSym("u<"), x, 10000000}, 7, 8},
		},
	}
}

// Alien-S statement storing exact `d` (`1..8`) decimal digits of `x` (`0 <= x < 10^8`) at `dst[0..d)` via SWAR8.
func xaAirRtW1nPutD8(dst any, x any, d any) any {
	return []any{
		alSym("if"),
		[]any{alSym("=="), d, 1},
		[]any{
			alSym("store"),
			alSym("i8"),
			dst,
			0,
			[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), x, 48}},
		},
		[]any{
			alSym("let*"),
			append(
				xaAirRtW1nSwar8Binds(x, alSym("sw_o")),
				[]any{
					[]any{
						alSym("sw_r"),
						alSym("i64"),
						[]any{alSym("shr"), alSym("sw_o"), []any{alSym("shl"), []any{alSym("-"), 8, d}, 3}},
					},
				},
			),
			[]any{
				alSym("if"),
				[]any{alSym("=="), d, 8},
				[]any{alSym("store"), alSym("i64"), dst, 0, alSym("sw_r")},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), d, 4},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sh4"), alSym("i64"), []any{alSym("shl"), []any{alSym("-"), d, 4}, 3}}},
						[]any{alSym("store"), alSym("i32"), dst, 0, []any{alSym("trunc"), alSym("i32"), alSym("sw_r")}},
						[]any{
							alSym("store"),
							alSym("i32"),
							dst,
							[]any{alSym("-"), d, 4},
							[]any{alSym("trunc"), alSym("i32"), []any{alSym("shr"), alSym("sw_r"), alSym("sh4")}},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sh2"), alSym("i64"), []any{alSym("shl"), []any{alSym("-"), d, 2}, 3}}},
						[]any{alSym("store"), alSym("i16"), dst, 0, []any{alSym("trunc"), alSym("i16"), alSym("sw_r")}},
						[]any{
							alSym("store"),
							alSym("i16"),
							dst,
							[]any{alSym("-"), d, 2},
							[]any{alSym("trunc"), alSym("i16"), []any{alSym("shr"), alSym("sw_r"), alSym("sh2")}},
						},
					},
				},
			},
		},
	}
}

// Returns both `rt_ryu_format` (call-free leaf checking ieee_exp in [872, 1292] upfront to kill abs_bits/sign immediately)
// and `rt_ryu` (general subnormal/cold-exponent path) as one static quoted bundle (>= 128 cells, zero init-prefix heap).
func xaAirRtW1nRyuFormatRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ryu_format",
			[]any{
				[]any{alSym("abs_bits"), alSym("i64")},
				[]any{alSym("sign"), alSym("i64")},
				[]any{alSym("buf"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ieee_exp"), alSym("i64"), []any{alSym("shr"), alSym("abs_bits"), 52}}},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), []any{alSym("-"), alSym("ieee_exp"), 872}, 421},
					[]any{alSym("tailcall"), "rt_ryu", alSym("abs_bits"), alSym("sign"), alSym("buf")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("ieee_mant"),
							alSym("i64"),
							[]any{alSym("and"), alSym("abs_bits"), 4503599627370495},
						},
						[]any{alSym("m2"), alSym("i64"), []any{alSym("or"), alSym("ieee_mant"), 4503599627370496}},
						[]any{alSym("e2"), alSym("i64"), []any{alSym("-"), alSym("ieee_exp"), 1077}},
						[]any{
							alSym("mm_shift"),
							alSym("i64"),
							[]any{alSym("select"), []any{alSym("!="), alSym("ieee_mant"), 0}, 1, 0},
						},
						[]any{
							alSym("even"),
							alSym("i64"),
							[]any{alSym("xor"), []any{alSym("and"), alSym("ieee_mant"), 1}, 1},
						},
						[]any{alSym("mv"), alSym("i64"), []any{alSym("shl"), alSym("m2"), 2}},
						[]any{alSym("ix"), alSym("i64"), 0},
						[]any{alSym("tbl"), alSym("i64"), 0},
						[]any{
							alSym("jf"),
							alSym("i64"),
							[]any{
								alSym("or"),
								[]any{alSym("shl"), alSym("sign"), 8},
								[]any{
									alSym("or"),
									[]any{alSym("shl"), alSym("even"), 9},
									[]any{alSym("shl"), alSym("mm_shift"), 13},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("e2"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("q"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{alSym("shr"), []any{alSym("*"), alSym("e2"), 78913}, 18},
										[]any{alSym("select"), []any{alSym(">"), alSym("e2"), 3}, 1, 0},
									},
								},
							},
							[]any{alSym("set!"), alSym("ix"), alSym("q")},
							[]any{
								alSym("set!"),
								alSym("tbl"),
								[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1n_ryu_hot_inv"}},
							},
							[]any{
								alSym("set!"),
								alSym("jf"),
								[]any{
									alSym("or"),
									alSym("jf"),
									[]any{
										alSym("or"),
										[]any{
											alSym("+"),
											[]any{
												alSym("-"),
												[]any{alSym("+"), []any{alSym("shr"), []any{alSym("*"), alSym("q"), 1217359}, 19}, alSym("q")},
												alSym("e2"),
											},
											61,
										},
										[]any{alSym("shl"), alSym("q"), 16},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("q"), 21},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("dp"),
											alSym("ptr"),
											[]any{
												alSym("ptr+"),
												[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1n_p5div"}}},
												[]any{alSym("shl"), alSym("q"), 4},
											},
										},
										[]any{alSym("inv"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 0}},
										[]any{alSym("lim"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 8}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("u<="), []any{alSym("*"), alSym("mv"), -3689348814741910323}, 3689348814741910323},
										[]any{
											alSym("if"),
											[]any{alSym("u<="), []any{alSym("*"), alSym("mv"), alSym("inv")}, alSym("lim")},
											[]any{alSym("set!"), alSym("jf"), []any{alSym("or"), alSym("jf"), 1024}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("even"), 0},
											[]any{
												alSym("if"),
												[]any{
													alSym("u<="),
													[]any{
														alSym("*"),
														[]any{alSym("-"), alSym("mv"), []any{alSym("+"), 1, alSym("mm_shift")}},
														alSym("inv"),
													},
													alSym("lim"),
												},
												[]any{alSym("set!"), alSym("jf"), []any{alSym("or"), alSym("jf"), 2048}},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("u<="),
													[]any{alSym("*"), []any{alSym("+"), alSym("mv"), 2}, alSym("inv")},
													alSym("lim"),
												},
												[]any{alSym("set!"), alSym("jf"), []any{alSym("or"), alSym("jf"), 4096}},
											},
										},
									},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("ae2"), alSym("i64"), []any{alSym("-"), 0, alSym("e2")}},
								[]any{
									alSym("q"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{alSym("shr"), []any{alSym("*"), alSym("ae2"), 732923}, 20},
										[]any{alSym("select"), []any{alSym(">"), alSym("ae2"), 1}, 1, 0},
									},
								},
								[]any{alSym("ii"), alSym("i64"), []any{alSym("-"), alSym("ae2"), alSym("q")}},
							},
							[]any{alSym("set!"), alSym("ix"), alSym("ii")},
							[]any{
								alSym("set!"),
								alSym("tbl"),
								[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1n_ryu_hot_pos"}},
							},
							[]any{
								alSym("set!"),
								alSym("jf"),
								[]any{
									alSym("or"),
									alSym("jf"),
									[]any{
										alSym("or"),
										[]any{
											alSym("+"),
											[]any{alSym("-"), alSym("q"), []any{alSym("shr"), []any{alSym("*"), alSym("ii"), 1217359}, 19}},
											60,
										},
										[]any{alSym("shl"), []any{alSym("+"), alSym("q"), alSym("e2")}, 16},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("q"), 1},
								[]any{
									alSym("set!"),
									alSym("jf"),
									[]any{
										alSym("or"),
										alSym("jf"),
										[]any{alSym("select"), []any{alSym("!="), alSym("even"), 0}, 3072, 5120},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("q"), 63},
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{alSym("and"), alSym("mv"), []any{alSym("-"), []any{alSym("shl"), 1, alSym("q")}, 1}},
											0,
										},
										[]any{alSym("set!"), alSym("jf"), []any{alSym("or"), alSym("jf"), 1024}},
									},
								},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("ep"),
								alSym("ptr"),
								[]any{
									alSym("ptr+"),
									[]any{alSym("i64->ptr"), alSym("tbl")},
									[]any{alSym("shl"), alSym("ix"), 4},
								},
							},
							[]any{alSym("elo"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
							[]any{alSym("ehi"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
							[]any{alSym("jj"), alSym("i64"), []any{alSym("and"), alSym("jf"), 63}},
							[]any{alSym("sh"), alSym("i64"), []any{alSym("-"), 64, alSym("jj")}},
							[]any{alSym("rl"), alSym("i64"), []any{alSym("*"), alSym("mv"), alSym("ehi")}},
							[]any{alSym("rh"), alSym("i64"), []any{alSym("umulh"), alSym("mv"), alSym("ehi")}},
							[]any{
								alSym("rm"),
								alSym("i64"),
								[]any{alSym("+"), alSym("rl"), []any{alSym("umulh"), alSym("mv"), alSym("elo")}},
							},
							[]any{
								alSym("vr"),
								alSym("i64"),
								[]any{
									alSym("or"),
									[]any{alSym("shr"), alSym("rm"), alSym("jj")},
									[]any{
										alSym("shl"),
										[]any{
											alSym("+"),
											alSym("rh"),
											[]any{alSym("select"), []any{alSym("u<"), alSym("rm"), alSym("rl")}, 1, 0},
										},
										alSym("sh"),
									},
								},
							},
							[]any{alSym("mp"), alSym("i64"), []any{alSym("+"), alSym("mv"), 2}},
							[]any{alSym("pl"), alSym("i64"), []any{alSym("*"), alSym("mp"), alSym("ehi")}},
							[]any{alSym("ph"), alSym("i64"), []any{alSym("umulh"), alSym("mp"), alSym("ehi")}},
							[]any{
								alSym("pm"),
								alSym("i64"),
								[]any{alSym("+"), alSym("pl"), []any{alSym("umulh"), alSym("mp"), alSym("elo")}},
							},
							[]any{
								alSym("vp"),
								alSym("i64"),
								[]any{
									alSym("-"),
									[]any{
										alSym("or"),
										[]any{alSym("shr"), alSym("pm"), alSym("jj")},
										[]any{
											alSym("shl"),
											[]any{
												alSym("+"),
												alSym("ph"),
												[]any{alSym("select"), []any{alSym("u<"), alSym("pm"), alSym("pl")}, 1, 0},
											},
											alSym("sh"),
										},
									},
									[]any{alSym("and"), []any{alSym("shr"), alSym("jf"), 12}, 1},
								},
							},
							[]any{
								alSym("mn"),
								alSym("i64"),
								[]any{
									alSym("-"),
									alSym("mv"),
									[]any{alSym("+"), 1, []any{alSym("and"), []any{alSym("shr"), alSym("jf"), 13}, 1}},
								},
							},
							[]any{alSym("nl"), alSym("i64"), []any{alSym("*"), alSym("mn"), alSym("ehi")}},
							[]any{alSym("nh"), alSym("i64"), []any{alSym("umulh"), alSym("mn"), alSym("ehi")}},
							[]any{
								alSym("nm"),
								alSym("i64"),
								[]any{alSym("+"), alSym("nl"), []any{alSym("umulh"), alSym("mn"), alSym("elo")}},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1n_ryu_shorten",
							alSym("vr"),
							alSym("vp"),
							[]any{
								alSym("or"),
								[]any{alSym("shr"), alSym("nm"), alSym("jj")},
								[]any{
									alSym("shl"),
									[]any{
										alSym("+"),
										alSym("nh"),
										[]any{alSym("select"), []any{alSym("u<"), alSym("nm"), alSym("nl")}, 1, 0},
									},
									alSym("sh"),
								},
							},
							alSym("jf"),
							alSym("buf"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ryu",
			[]any{
				[]any{alSym("abs_bits"), alSym("i64")},
				[]any{alSym("sign"), alSym("i64")},
				[]any{alSym("buf"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ieee_exp"), alSym("i64"), []any{alSym("shr"), alSym("abs_bits"), 52}},
					[]any{
						alSym("ieee_mant"),
						alSym("i64"),
						[]any{alSym("and"), alSym("abs_bits"), 4503599627370495},
					},
					[]any{
						alSym("m2"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("=="), alSym("ieee_exp"), 0},
							alSym("ieee_mant"),
							[]any{alSym("or"), alSym("ieee_mant"), 4503599627370496},
						},
					},
					[]any{
						alSym("e2"),
						alSym("i64"),
						[]any{
							alSym("-"),
							[]any{alSym("select"), []any{alSym("=="), alSym("ieee_exp"), 0}, 1, alSym("ieee_exp")},
							1077,
						},
					},
					[]any{
						alSym("mm_shift"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), alSym("ieee_mant"), 0},
								[]any{alSym("u<="), alSym("ieee_exp"), 1},
							},
							1,
							0,
						},
					},
					[]any{
						alSym("even"),
						alSym("i64"),
						[]any{alSym("xor"), []any{alSym("and"), alSym("ieee_mant"), 1}, 1},
					},
					[]any{alSym("mv"), alSym("i64"), []any{alSym("shl"), alSym("m2"), 2}},
					[]any{alSym("ix"), alSym("i64"), 0},
					[]any{
						alSym("jf"),
						alSym("i64"),
						[]any{
							alSym("or"),
							[]any{alSym("shl"), alSym("sign"), 8},
							[]any{
								alSym("or"),
								[]any{alSym("shl"), alSym("even"), 9},
								[]any{alSym("shl"), alSym("mm_shift"), 13},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("e2"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("q"),
								alSym("i64"),
								[]any{
									alSym("-"),
									[]any{alSym("shr"), []any{alSym("*"), alSym("e2"), 78913}, 18},
									[]any{alSym("select"), []any{alSym(">"), alSym("e2"), 3}, 1, 0},
								},
							},
						},
						[]any{alSym("set!"), alSym("ix"), alSym("q")},
						[]any{
							alSym("set!"),
							alSym("jf"),
							[]any{
								alSym("or"),
								alSym("jf"),
								[]any{
									alSym("or"),
									[]any{
										alSym("+"),
										[]any{
											alSym("-"),
											[]any{alSym("+"), []any{alSym("shr"), []any{alSym("*"), alSym("q"), 1217359}, 19}, alSym("q")},
											alSym("e2"),
										},
										61,
									},
									[]any{alSym("shl"), alSym("q"), 16},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("q"), 21},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("dp"),
										alSym("ptr"),
										[]any{
											alSym("ptr+"),
											[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1n_p5div"}}},
											[]any{alSym("shl"), alSym("q"), 4},
										},
									},
									[]any{alSym("inv"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 0}},
									[]any{alSym("lim"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("dp"), 8}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u<="), []any{alSym("*"), alSym("mv"), -3689348814741910323}, 3689348814741910323},
									[]any{
										alSym("if"),
										[]any{alSym("u<="), []any{alSym("*"), alSym("mv"), alSym("inv")}, alSym("lim")},
										[]any{alSym("set!"), alSym("jf"), []any{alSym("or"), alSym("jf"), 1024}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("even"), 0},
										[]any{
											alSym("if"),
											[]any{
												alSym("u<="),
												[]any{
													alSym("*"),
													[]any{alSym("-"), alSym("mv"), []any{alSym("+"), 1, alSym("mm_shift")}},
													alSym("inv"),
												},
												alSym("lim"),
											},
											[]any{alSym("set!"), alSym("jf"), []any{alSym("or"), alSym("jf"), 2048}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("u<="),
												[]any{alSym("*"), []any{alSym("+"), alSym("mv"), 2}, alSym("inv")},
												alSym("lim"),
											},
											[]any{alSym("set!"), alSym("jf"), []any{alSym("or"), alSym("jf"), 4096}},
										},
									},
								},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ae2"), alSym("i64"), []any{alSym("-"), 0, alSym("e2")}},
							[]any{
								alSym("q"),
								alSym("i64"),
								[]any{
									alSym("-"),
									[]any{alSym("shr"), []any{alSym("*"), alSym("ae2"), 732923}, 20},
									[]any{alSym("select"), []any{alSym(">"), alSym("ae2"), 1}, 1, 0},
								},
							},
							[]any{alSym("ii"), alSym("i64"), []any{alSym("-"), alSym("ae2"), alSym("q")}},
						},
						[]any{alSym("set!"), alSym("ix"), alSym("ii")},
						[]any{
							alSym("set!"),
							alSym("jf"),
							[]any{
								alSym("or"),
								alSym("jf"),
								[]any{
									alSym("or"),
									[]any{
										alSym("+"),
										[]any{alSym("-"), alSym("q"), []any{alSym("shr"), []any{alSym("*"), alSym("ii"), 1217359}, 19}},
										60,
									},
									[]any{alSym("shl"), []any{alSym("+"), alSym("q"), alSym("e2")}, 16},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("q"), 1},
							[]any{
								alSym("set!"),
								alSym("jf"),
								[]any{
									alSym("or"),
									alSym("jf"),
									[]any{alSym("select"), []any{alSym("!="), alSym("even"), 0}, 3072, 5120},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("q"), 63},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("and"), alSym("mv"), []any{alSym("-"), []any{alSym("shl"), 1, alSym("q")}, 1}},
										0,
									},
									[]any{alSym("set!"), alSym("jf"), []any{alSym("or"), alSym("jf"), 1024}},
								},
							},
						},
					},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("elo"), alSym("i64")}, []any{alSym("ehi"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_ryu_ent_mv",
						alSym("ix"),
						[]any{alSym("select"), []any{alSym(">="), alSym("e2"), 0}, 1, 0},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("jj"), alSym("i64"), []any{alSym("and"), alSym("jf"), 63}},
							[]any{alSym("sh"), alSym("i64"), []any{alSym("-"), 64, alSym("jj")}},
							[]any{alSym("rl"), alSym("i64"), []any{alSym("*"), alSym("mv"), alSym("ehi")}},
							[]any{alSym("rh"), alSym("i64"), []any{alSym("umulh"), alSym("mv"), alSym("ehi")}},
							[]any{
								alSym("rm"),
								alSym("i64"),
								[]any{alSym("+"), alSym("rl"), []any{alSym("umulh"), alSym("mv"), alSym("elo")}},
							},
							[]any{
								alSym("vr"),
								alSym("i64"),
								[]any{
									alSym("or"),
									[]any{alSym("shr"), alSym("rm"), alSym("jj")},
									[]any{
										alSym("shl"),
										[]any{
											alSym("+"),
											alSym("rh"),
											[]any{alSym("select"), []any{alSym("u<"), alSym("rm"), alSym("rl")}, 1, 0},
										},
										alSym("sh"),
									},
								},
							},
							[]any{alSym("mp"), alSym("i64"), []any{alSym("+"), alSym("mv"), 2}},
							[]any{alSym("pl"), alSym("i64"), []any{alSym("*"), alSym("mp"), alSym("ehi")}},
							[]any{alSym("ph"), alSym("i64"), []any{alSym("umulh"), alSym("mp"), alSym("ehi")}},
							[]any{
								alSym("pm"),
								alSym("i64"),
								[]any{alSym("+"), alSym("pl"), []any{alSym("umulh"), alSym("mp"), alSym("elo")}},
							},
							[]any{
								alSym("vp"),
								alSym("i64"),
								[]any{
									alSym("-"),
									[]any{
										alSym("or"),
										[]any{alSym("shr"), alSym("pm"), alSym("jj")},
										[]any{
											alSym("shl"),
											[]any{
												alSym("+"),
												alSym("ph"),
												[]any{alSym("select"), []any{alSym("u<"), alSym("pm"), alSym("pl")}, 1, 0},
											},
											alSym("sh"),
										},
									},
									[]any{alSym("and"), []any{alSym("shr"), alSym("jf"), 12}, 1},
								},
							},
							[]any{
								alSym("mn"),
								alSym("i64"),
								[]any{
									alSym("-"),
									alSym("mv"),
									[]any{alSym("+"), 1, []any{alSym("and"), []any{alSym("shr"), alSym("jf"), 13}, 1}},
								},
							},
							[]any{alSym("nl"), alSym("i64"), []any{alSym("*"), alSym("mn"), alSym("ehi")}},
							[]any{alSym("nh"), alSym("i64"), []any{alSym("umulh"), alSym("mn"), alSym("ehi")}},
							[]any{
								alSym("nm"),
								alSym("i64"),
								[]any{alSym("+"), alSym("nl"), []any{alSym("umulh"), alSym("mn"), alSym("elo")}},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1n_ryu_shorten",
							alSym("vr"),
							alSym("vp"),
							[]any{
								alSym("or"),
								[]any{alSym("shr"), alSym("nm"), alSym("jj")},
								[]any{
									alSym("shl"),
									[]any{
										alSym("+"),
										alSym("nh"),
										[]any{alSym("select"), []any{alSym("u<"), alSym("nm"), alSym("nl")}, 1, 0},
									},
									alSym("sh"),
								},
							},
							alSym("jf"),
							alSym("buf"),
						},
					},
				},
			},
		},
	}
}

// Frameless zero-divq Ryu digit emitters (vr < 10^8 positional + scientific) as one static quoted bundle (>= 128 cells).
// Buffer contract: callers supply at least 7 bytes before `buf` and 28 bytes from `buf` onward (callers give 32) and vr < 10^17.
func xaAirRtW1nRyuEmitFastRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ryu_emit_digits",
			[]any{
				[]any{alSym("vr"), alSym("i64")},
				[]any{alSym("e10_tot"), alSym("i64")},
				[]any{alSym("sign"), alSym("i64")},
				[]any{alSym("buf"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u>="), alSym("vr"), 100000000},
				[]any{
					alSym("tailcall"),
					"rt_w1n_ryu_emit_long",
					alSym("vr"),
					alSym("e10_tot"),
					alSym("sign"),
					alSym("buf"),
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("olen"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("vr"), 10000},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("vr"), 100},
								[]any{alSym("select"), []any{alSym("u<"), alSym("vr"), 10}, 1, 2},
								[]any{alSym("select"), []any{alSym("u<"), alSym("vr"), 1000}, 3, 4},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("vr"), 1000000},
								[]any{alSym("select"), []any{alSym("u<"), alSym("vr"), 100000}, 5, 6},
								[]any{alSym("select"), []any{alSym("u<"), alSym("vr"), 10000000}, 7, 8},
							},
						},
					},
					[]any{
						alSym("exp"),
						alSym("i64"),
						[]any{alSym("-"), []any{alSym("+"), alSym("e10_tot"), alSym("olen")}, 1},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), []any{alSym("+"), alSym("exp"), 4}, 19},
					[]any{
						alSym("tailcall"),
						"rt_w1n_ryu_emit_sci",
						alSym("vr"),
						alSym("olen"),
						alSym("exp"),
						alSym("sign"),
						alSym("buf"),
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("p"), alSym("ptr"), []any{alSym("ptr+"), alSym("buf"), alSym("sign")}},
						[]any{
							alSym("sw_h"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("*"), alSym("vr"), 109951163}, 40},
						},
						[]any{
							alSym("sw_v"),
							alSym("i64"),
							[]any{
								alSym("or"),
								alSym("sw_h"),
								[]any{alSym("shl"), []any{alSym("-"), alSym("vr"), []any{alSym("*"), alSym("sw_h"), 10000}}, 32},
							},
						},
						[]any{
							alSym("sw_t"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("shr"), []any{alSym("*"), alSym("sw_v"), 10486}, 20},
								545460846719,
							},
						},
						[]any{
							alSym("sw_w"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("shl"), alSym("sw_v"), 16},
								[]any{alSym("*"), alSym("sw_t"), -6553599},
							},
						},
						[]any{
							alSym("sw_d"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("shr"), []any{alSym("*"), alSym("sw_w"), 103}, 10},
								4222189076152335,
							},
						},
						[]any{
							alSym("sw_o"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{
									alSym("+"),
									[]any{alSym("shl"), alSym("sw_w"), 8},
									[]any{alSym("*"), alSym("sw_d"), -2559},
								},
								3472328296227680304,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("exp"), 15},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("int_d"), alSym("i64"), []any{alSym("+"), alSym("exp"), 1}}},
							[]any{
								alSym("if"),
								[]any{alSym("u<="), alSym("olen"), alSym("int_d")},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("p"),
										[]any{alSym("-"), alSym("olen"), 8},
										alSym("sw_o"),
									},
									[]any{alSym("store"), alSym("i64"), alSym("p"), alSym("olen"), 3472328296227680304},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("p"),
										[]any{alSym("+"), alSym("olen"), 8},
										3472328296227680304,
									},
									[]any{
										alSym("store"),
										alSym("i16"),
										alSym("p"),
										alSym("int_d"),
										[]any{alSym("trunc"), alSym("i16"), 12334},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("sign"), 0},
										[]any{alSym("store"), alSym("i8"), alSym("buf"), 0, []any{alSym("trunc"), alSym("i8"), 45}},
									},
									[]any{alSym("ret"), []any{alSym("+"), []any{alSym("+"), alSym("sign"), alSym("int_d")}, 2}},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("d0"),
											alSym("i64"),
											[]any{alSym("shr"), alSym("sw_o"), []any{alSym("shl"), []any{alSym("-"), 8, alSym("olen")}, 3}},
										},
									},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 0, alSym("d0")},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("p"),
										[]any{alSym("+"), alSym("int_d"), 1},
										[]any{alSym("shr"), alSym("d0"), []any{alSym("shl"), alSym("int_d"), 3}},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("p"),
										alSym("int_d"),
										[]any{alSym("trunc"), alSym("i8"), 46},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("sign"), 0},
										[]any{alSym("store"), alSym("i8"), alSym("buf"), 0, []any{alSym("trunc"), alSym("i8"), 45}},
									},
									[]any{alSym("ret"), []any{alSym("+"), []any{alSym("+"), alSym("sign"), alSym("olen")}, 1}},
								},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), alSym("p"), 0, 3472328296227680304},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("p"),
								[]any{alSym("-"), []any{alSym("-"), []any{alSym("+"), alSym("olen"), 1}, alSym("exp")}, 8},
								alSym("sw_o"),
							},
							[]any{alSym("store"), alSym("i16"), alSym("p"), 0, []any{alSym("trunc"), alSym("i16"), 11824}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("sign"), 0},
								[]any{alSym("store"), alSym("i8"), alSym("buf"), 0, []any{alSym("trunc"), alSym("i8"), 45}},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("-"),
									[]any{alSym("+"), []any{alSym("+"), alSym("sign"), alSym("olen")}, 1},
									alSym("exp"),
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_ryu_emit_sci",
			[]any{
				[]any{alSym("vr"), alSym("i64")},
				[]any{alSym("olen"), alSym("i64")},
				[]any{alSym("exp"), alSym("i64")},
				[]any{alSym("sign"), alSym("i64")},
				[]any{alSym("buf"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("ptr+"), alSym("buf"), alSym("sign")}},
					[]any{
						alSym("kk"),
						alSym("i64"),
						[]any{alSym("select"), []any{alSym("=="), alSym("olen"), 1}, 2, alSym("olen")},
					},
					[]any{
						alSym("xx"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("=="), alSym("olen"), 1},
							[]any{alSym("*"), alSym("vr"), 10},
							alSym("vr"),
						},
					},
					[]any{
						alSym("aexp"),
						alSym("i64"),
						[]any{
							alSym("select"),
							[]any{alSym("<"), alSym("exp"), 0},
							[]any{alSym("-"), 0, alSym("exp")},
							alSym("exp"),
						},
					},
					[]any{
						alSym("ew"),
						alSym("i64"),
						[]any{
							alSym("or"),
							101,
							[]any{alSym("shl"), []any{alSym("select"), []any{alSym("<"), alSym("exp"), 0}, 45, 43}, 8},
						},
					},
					[]any{alSym("el"), alSym("i64"), 3},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("aexp"), 10},
					[]any{
						alSym("set!"),
						alSym("ew"),
						[]any{alSym("or"), alSym("ew"), []any{alSym("shl"), []any{alSym("+"), alSym("aexp"), 48}, 16}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("aexp"), 100},
						[]any{
							alSym("let"),
							[]any{[]any{true, alSym("i64"), []any{alSym("shr"), []any{alSym("*"), alSym("aexp"), 103}, 10}}},
							[]any{
								alSym("set!"),
								alSym("ew"),
								[]any{
									alSym("or"),
									alSym("ew"),
									[]any{
										alSym("or"),
										[]any{alSym("shl"), []any{alSym("+"), true, 48}, 16},
										[]any{
											alSym("shl"),
											[]any{alSym("+"), []any{alSym("-"), alSym("aexp"), []any{alSym("*"), true, 10}}, 48},
											24,
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("el"), 4},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("h"), alSym("i64"), []any{alSym("shr"), []any{alSym("*"), alSym("aexp"), 5243}, 19}},
								[]any{
									alSym("r"),
									alSym("i64"),
									[]any{alSym("-"), alSym("aexp"), []any{alSym("*"), alSym("h"), 100}},
								},
								[]any{true, alSym("i64"), []any{alSym("shr"), []any{alSym("*"), alSym("r"), 103}, 10}},
							},
							[]any{
								alSym("set!"),
								alSym("ew"),
								[]any{
									alSym("or"),
									alSym("ew"),
									[]any{
										alSym("or"),
										[]any{alSym("shl"), []any{alSym("+"), alSym("h"), 48}, 16},
										[]any{
											alSym("or"),
											[]any{alSym("shl"), []any{alSym("+"), true, 48}, 24},
											[]any{
												alSym("shl"),
												[]any{alSym("+"), []any{alSym("-"), alSym("r"), []any{alSym("*"), true, 10}}, 48},
												32,
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("el"), 5},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("rx"), alSym("i64"), alSym("xx")},
						[]any{alSym("rk"), alSym("i64"), alSym("kk")},
						[]any{
							alSym("re"),
							alSym("ptr"),
							[]any{alSym("ptr+"), alSym("p"), []any{alSym("+"), alSym("kk"), 1}},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("rk"), 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("q"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("umulh"), alSym("rx"), -6067343680855748867}, 26},
								},
								[]any{
									alSym("rr"),
									alSym("i64"),
									[]any{alSym("-"), alSym("rx"), []any{alSym("*"), alSym("q"), 100000000}},
								},
								[]any{
									alSym("sw_h"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("*"), alSym("rr"), 109951163}, 40},
								},
								[]any{
									alSym("sw_v"),
									alSym("i64"),
									[]any{
										alSym("or"),
										alSym("sw_h"),
										[]any{alSym("shl"), []any{alSym("-"), alSym("rr"), []any{alSym("*"), alSym("sw_h"), 10000}}, 32},
									},
								},
								[]any{
									alSym("sw_t"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{alSym("shr"), []any{alSym("*"), alSym("sw_v"), 10486}, 20},
										545460846719,
									},
								},
								[]any{
									alSym("sw_w"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{alSym("shl"), alSym("sw_v"), 16},
										[]any{alSym("*"), alSym("sw_t"), -6553599},
									},
								},
								[]any{
									alSym("sw_d"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{alSym("shr"), []any{alSym("*"), alSym("sw_w"), 103}, 10},
										4222189076152335,
									},
								},
								[]any{
									alSym("dw"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{
											alSym("+"),
											[]any{alSym("shl"), alSym("sw_w"), 8},
											[]any{alSym("*"), alSym("sw_d"), -2559},
										},
										3472328296227680304,
									},
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("re"), -8, alSym("dw")},
							[]any{alSym("set!"), alSym("rx"), alSym("q")},
							[]any{alSym("set!"), alSym("re"), []any{alSym("ptr+"), alSym("re"), -8}},
							[]any{alSym("set!"), alSym("rk"), []any{alSym("-"), alSym("rk"), 8}},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i16"),
					alSym("p"),
					0,
					[]any{
						alSym("trunc"),
						alSym("i16"),
						[]any{
							alSym("or"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 1}},
							11776,
						},
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("p"), []any{alSym("+"), alSym("kk"), 1}, alSym("ew")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("sign"), 0},
					[]any{alSym("store"), alSym("i8"), alSym("buf"), 0, []any{alSym("trunc"), alSym("i8"), 45}},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("+"),
						[]any{alSym("+"), []any{alSym("+"), alSym("sign"), alSym("kk")}, 1},
						alSym("el"),
					},
				},
			},
		},
	}
}

// Loop-free, zero-divq, zero-readback positional Ryu formatters for 9..16 digit (rt_w1n_ryu_emit_long) and 17-digit
// (rt_w1n_ryu_emit_d17) values as one static quoted bundle (>= 128 cells, eliminating store-to-load forwarding stalls).
func xaAirRtW1nRyuEmitLongRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1n_ryu_emit_long",
			[]any{
				[]any{alSym("vr"), alSym("i64")},
				[]any{alSym("e10_tot"), alSym("i64")},
				[]any{alSym("sign"), alSym("i64")},
				[]any{alSym("buf"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("hi"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("umulh"), alSym("vr"), -6067343680855748867}, 26},
					},
					[]any{
						alSym("lo"),
						alSym("i64"),
						[]any{alSym("-"), alSym("vr"), []any{alSym("*"), alSym("hi"), 100000000}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), alSym("hi"), 100000000},
					[]any{
						alSym("tailcall"),
						"rt_w1n_ryu_emit_d17",
						alSym("vr"),
						alSym("hi"),
						alSym("lo"),
						alSym("e10_tot"),
						alSym("sign"),
						alSym("buf"),
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("hi_len"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("hi"), 10000},
								[]any{
									alSym("if"),
									[]any{alSym("u<"), alSym("hi"), 100},
									[]any{alSym("select"), []any{alSym("u<"), alSym("hi"), 10}, 1, 2},
									[]any{alSym("select"), []any{alSym("u<"), alSym("hi"), 1000}, 3, 4},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u<"), alSym("hi"), 1000000},
									[]any{alSym("select"), []any{alSym("u<"), alSym("hi"), 100000}, 5, 6},
									[]any{alSym("select"), []any{alSym("u<"), alSym("hi"), 10000000}, 7, 8},
								},
							},
						},
						[]any{alSym("olen"), alSym("i64"), []any{alSym("+"), alSym("hi_len"), 8}},
						[]any{
							alSym("exp"),
							alSym("i64"),
							[]any{alSym("-"), []any{alSym("+"), alSym("e10_tot"), alSym("olen")}, 1},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>="), []any{alSym("+"), alSym("exp"), 4}, 19},
						[]any{
							alSym("tailcall"),
							"rt_w1n_ryu_emit_sci",
							alSym("vr"),
							alSym("olen"),
							alSym("exp"),
							alSym("sign"),
							alSym("buf"),
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("p"), alSym("ptr"), []any{alSym("ptr+"), alSym("buf"), alSym("sign")}},
							[]any{
								alSym("h1"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("*"), alSym("hi"), 109951163}, 40},
							},
							[]any{
								alSym("hv"),
								alSym("i64"),
								[]any{
									alSym("or"),
									alSym("h1"),
									[]any{alSym("shl"), []any{alSym("-"), alSym("hi"), []any{alSym("*"), alSym("h1"), 10000}}, 32},
								},
							},
							[]any{
								alSym("ht"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("shr"), []any{alSym("*"), alSym("hv"), 10486}, 20},
									545460846719,
								},
							},
							[]any{
								alSym("hw"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("shl"), alSym("hv"), 16},
									[]any{alSym("*"), alSym("ht"), -6553599},
								},
							},
							[]any{
								alSym("hd"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("shr"), []any{alSym("*"), alSym("hw"), 103}, 10},
									4222189076152335,
								},
							},
							[]any{
								alSym("sw_hi"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("shl"), alSym("hw"), 8}, []any{alSym("*"), alSym("hd"), -2559}},
									3472328296227680304,
								},
							},
							[]any{
								alSym("d_hi"),
								alSym("i64"),
								[]any{
									alSym("shr"),
									alSym("sw_hi"),
									[]any{alSym("shl"), []any{alSym("-"), 8, alSym("hi_len")}, 3},
								},
							},
							[]any{
								alSym("l1"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("*"), alSym("lo"), 109951163}, 40},
							},
							[]any{
								alSym("lv"),
								alSym("i64"),
								[]any{
									alSym("or"),
									alSym("l1"),
									[]any{alSym("shl"), []any{alSym("-"), alSym("lo"), []any{alSym("*"), alSym("l1"), 10000}}, 32},
								},
							},
							[]any{
								alSym("lt"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("shr"), []any{alSym("*"), alSym("lv"), 10486}, 20},
									545460846719,
								},
							},
							[]any{
								alSym("lw"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("shl"), alSym("lv"), 16},
									[]any{alSym("*"), alSym("lt"), -6553599},
								},
							},
							[]any{
								alSym("ld"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("shr"), []any{alSym("*"), alSym("lw"), 103}, 10},
									4222189076152335,
								},
							},
							[]any{
								alSym("sw_lo"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("shl"), alSym("lw"), 8}, []any{alSym("*"), alSym("ld"), -2559}},
									3472328296227680304,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("exp"), 15},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("int_d"), alSym("i64"), []any{alSym("+"), alSym("exp"), 1}}},
								[]any{
									alSym("if"),
									[]any{alSym("u<="), alSym("olen"), alSym("int_d")},
									[]any{
										alSym("progn"),
										[]any{alSym("store"), alSym("i64"), alSym("p"), 0, alSym("d_hi")},
										[]any{alSym("store"), alSym("i64"), alSym("p"), alSym("hi_len"), alSym("sw_lo")},
										[]any{alSym("store"), alSym("i64"), alSym("p"), alSym("olen"), 3472328296227680304},
										[]any{
											alSym("store"),
											alSym("i16"),
											alSym("p"),
											alSym("int_d"),
											[]any{alSym("trunc"), alSym("i16"), 12334},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("sign"), 0},
											[]any{alSym("store"), alSym("i8"), alSym("buf"), 0, []any{alSym("trunc"), alSym("i8"), 45}},
										},
										[]any{alSym("ret"), []any{alSym("+"), []any{alSym("+"), alSym("sign"), alSym("int_d")}, 2}},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("store"), alSym("i64"), alSym("p"), 0, alSym("d_hi")},
										[]any{
											alSym("if"),
											[]any{alSym("u<="), alSym("int_d"), alSym("hi_len")},
											[]any{
												alSym("progn"),
												[]any{
													alSym("if"),
													[]any{alSym("u<"), alSym("int_d"), alSym("hi_len")},
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("p"),
														[]any{alSym("+"), alSym("int_d"), 1},
														[]any{alSym("shr"), alSym("d_hi"), []any{alSym("shl"), alSym("int_d"), 3}},
													},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("p"),
													[]any{alSym("+"), alSym("hi_len"), 1},
													alSym("sw_lo"),
												},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("store"), alSym("i64"), alSym("p"), alSym("hi_len"), alSym("sw_lo")},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("p"),
													[]any{alSym("+"), alSym("int_d"), 1},
													[]any{
														alSym("shr"),
														alSym("sw_lo"),
														[]any{alSym("shl"), []any{alSym("-"), alSym("int_d"), alSym("hi_len")}, 3},
													},
												},
											},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											alSym("p"),
											alSym("int_d"),
											[]any{alSym("trunc"), alSym("i8"), 46},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("sign"), 0},
											[]any{alSym("store"), alSym("i8"), alSym("buf"), 0, []any{alSym("trunc"), alSym("i8"), 45}},
										},
										[]any{alSym("ret"), []any{alSym("+"), []any{alSym("+"), alSym("sign"), alSym("olen")}, 1}},
									},
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("i64"), alSym("p"), 0, 3472328296227680304},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("p"),
									[]any{alSym("-"), 1, alSym("exp")},
									alSym("d_hi"),
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("p"),
									[]any{alSym("+"), []any{alSym("-"), 1, alSym("exp")}, alSym("hi_len")},
									alSym("sw_lo"),
								},
								[]any{alSym("store"), alSym("i16"), alSym("p"), 0, []any{alSym("trunc"), alSym("i16"), 11824}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("sign"), 0},
									[]any{alSym("store"), alSym("i8"), alSym("buf"), 0, []any{alSym("trunc"), alSym("i8"), 45}},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("-"),
										[]any{alSym("+"), []any{alSym("+"), alSym("sign"), alSym("olen")}, 1},
										alSym("exp"),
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
			"rt_w1n_ryu_emit_d17",
			[]any{
				[]any{alSym("vr"), alSym("i64")},
				[]any{alSym("q1"), alSym("i64")},
				[]any{alSym("r0"), alSym("i64")},
				[]any{alSym("e10_tot"), alSym("i64")},
				[]any{alSym("sign"), alSym("i64")},
				[]any{alSym("buf"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("exp"), alSym("i64"), []any{alSym("+"), alSym("e10_tot"), 16}}},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), []any{alSym("+"), alSym("exp"), 4}, 19},
					[]any{
						alSym("tailcall"),
						"rt_w1n_ryu_emit_sci",
						alSym("vr"),
						17,
						alSym("exp"),
						alSym("sign"),
						alSym("buf"),
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("p"), alSym("ptr"), []any{alSym("ptr+"), alSym("buf"), alSym("sign")}},
						[]any{
							alSym("d0"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("umulh"), alSym("q1"), -6067343680855748867}, 26},
						},
						[]any{
							alSym("r1"),
							alSym("i64"),
							[]any{alSym("-"), alSym("q1"), []any{alSym("*"), alSym("d0"), 100000000}},
						},
						[]any{
							alSym("m1"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("*"), alSym("r1"), 109951163}, 40},
						},
						[]any{
							alSym("mv"),
							alSym("i64"),
							[]any{
								alSym("or"),
								alSym("m1"),
								[]any{alSym("shl"), []any{alSym("-"), alSym("r1"), []any{alSym("*"), alSym("m1"), 10000}}, 32},
							},
						},
						[]any{
							alSym("mt"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("shr"), []any{alSym("*"), alSym("mv"), 10486}, 20},
								545460846719,
							},
						},
						[]any{
							alSym("mw"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("shl"), alSym("mv"), 16},
								[]any{alSym("*"), alSym("mt"), -6553599},
							},
						},
						[]any{
							alSym("md"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("shr"), []any{alSym("*"), alSym("mw"), 103}, 10},
								4222189076152335,
							},
						},
						[]any{
							alSym("sw_mid"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("shl"), alSym("mw"), 8}, []any{alSym("*"), alSym("md"), -2559}},
								3472328296227680304,
							},
						},
						[]any{
							alSym("l1"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("*"), alSym("r0"), 109951163}, 40},
						},
						[]any{
							alSym("lv"),
							alSym("i64"),
							[]any{
								alSym("or"),
								alSym("l1"),
								[]any{alSym("shl"), []any{alSym("-"), alSym("r0"), []any{alSym("*"), alSym("l1"), 10000}}, 32},
							},
						},
						[]any{
							alSym("lt"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("shr"), []any{alSym("*"), alSym("lv"), 10486}, 20},
								545460846719,
							},
						},
						[]any{
							alSym("lw"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("shl"), alSym("lv"), 16},
								[]any{alSym("*"), alSym("lt"), -6553599},
							},
						},
						[]any{
							alSym("ld"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("shr"), []any{alSym("*"), alSym("lw"), 103}, 10},
								4222189076152335,
							},
						},
						[]any{
							alSym("sw_lo"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("shl"), alSym("lw"), 8}, []any{alSym("*"), alSym("ld"), -2559}},
								3472328296227680304,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("exp"), 15},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("int_d"), alSym("i64"), []any{alSym("+"), alSym("exp"), 1}}},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("p"),
								0,
								[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), alSym("d0"), 48}},
							},
							[]any{alSym("store"), alSym("i64"), alSym("p"), 1, alSym("sw_mid")},
							[]any{
								alSym("if"),
								[]any{alSym("u<="), alSym("int_d"), 9},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("mid_k"), alSym("i64"), []any{alSym("-"), alSym("int_d"), 1}}},
									[]any{
										alSym("if"),
										[]any{alSym("u<"), alSym("mid_k"), 8},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("p"),
											[]any{alSym("+"), alSym("int_d"), 1},
											[]any{alSym("shr"), alSym("sw_mid"), []any{alSym("shl"), alSym("mid_k"), 3}},
										},
									},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 10, alSym("sw_lo")},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i64"), alSym("p"), 9, alSym("sw_lo")},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("p"),
										[]any{alSym("+"), alSym("int_d"), 1},
										[]any{
											alSym("shr"),
											alSym("sw_lo"),
											[]any{alSym("shl"), []any{alSym("-"), alSym("int_d"), 9}, 3},
										},
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("p"),
								alSym("int_d"),
								[]any{alSym("trunc"), alSym("i8"), 46},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("sign"), 0},
								[]any{alSym("store"), alSym("i8"), alSym("buf"), 0, []any{alSym("trunc"), alSym("i8"), 45}},
							},
							[]any{alSym("ret"), []any{alSym("+"), alSym("sign"), 18}},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), alSym("p"), 0, 3472328296227680304},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("p"),
								[]any{alSym("-"), 1, alSym("exp")},
								[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), alSym("d0"), 48}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("p"),
								[]any{alSym("-"), 2, alSym("exp")},
								alSym("sw_mid"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("p"),
								[]any{alSym("-"), 10, alSym("exp")},
								alSym("sw_lo"),
							},
							[]any{alSym("store"), alSym("i16"), alSym("p"), 0, []any{alSym("trunc"), alSym("i16"), 11824}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("sign"), 0},
								[]any{alSym("store"), alSym("i8"), alSym("buf"), 0, []any{alSym("trunc"), alSym("i8"), 45}},
							},
							[]any{alSym("ret"), []any{alSym("-"), []any{alSym("+"), alSym("sign"), 18}, alSym("exp")}},
						},
					},
				},
			},
		},
	}
}

// Emit one binary f64 operation. The common fixnum/boxed-f64 pair needs no calls
// to the coercer; cold cases still perform the original left-to-right coercions.
func xaAirRtW1nF64Binop(name any, slowName any, op any, pred any) any {
	applyOp := func() any {
		if alTruthy(pred) {
			return []any{
				alSym("ret"),
				[]any{alSym("if"), []any{op, alSym("fa"), alSym("fb")}, []any{alSym("true")}, []any{nil}},
			}
		} else {
			return []any{alSym("tailcall"), "rt_f64_box", []any{op, alSym("fa"), alSym("fb")}}
		}
	}()
	return []any{
		[]any{
			alSym("routine"),
			name,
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
					alSym("let"),
					[]any{
						[]any{alSym("fa"), alSym("f64"), []any{alSym("f"), 0.0}},
						[]any{alSym("fb"), alSym("f64"), []any{alSym("f"), 0.0}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("wa"), 7}, 0},
						[]any{alSym("set!"), alSym("fa"), []any{alSym("i64->f64"), []any{alSym("sar"), alSym("wa"), 3}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), []any{alSym("and"), alSym("wa"), 7}, 5},
								[]any{
									alSym("=="),
									[]any{
										alSym("and"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}},
											0,
										},
										248,
									},
									216,
								},
							},
							[]any{
								alSym("set!"),
								alSym("fa"),
								[]any{
									alSym("load"),
									alSym("f64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}},
									8,
								},
							},
							[]any{alSym("tailcall"), slowName, alSym("a"), alSym("b")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("wb"), 7}, 0},
						[]any{alSym("set!"), alSym("fb"), []any{alSym("i64->f64"), []any{alSym("sar"), alSym("wb"), 3}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), []any{alSym("and"), alSym("wb"), 7}, 5},
								[]any{
									alSym("=="),
									[]any{
										alSym("and"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 5}},
											0,
										},
										248,
									},
									216,
								},
							},
							[]any{
								alSym("set!"),
								alSym("fb"),
								[]any{
									alSym("load"),
									alSym("f64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 5}},
									8,
								},
							},
							[]any{alSym("tailcall"), slowName, alSym("a"), alSym("b")},
						},
					},
					applyOp,
				},
			},
		},
		[]any{
			alSym("routine"),
			slowName,
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("fa"), alSym("f64"), []any{alSym("call"), "rt_f64_unbox", alSym("a")}},
					[]any{alSym("fb"), alSym("f64"), []any{alSym("call"), "rt_f64_unbox", alSym("b")}},
				},
				applyOp,
			},
		},
	}
}

// Keep the arithmetic and ordered predicates on the same dispatch path.
func xaAirRtW1nF64Binops() any {
	return append(
		xaAirRtW1nF64Binop("rt_b_f64_add", "rt_w1n_f64_add_slow", alSym("fadd"), nil),
		append(
			xaAirRtW1nF64Binop("rt_b_f64_sub", "rt_w1n_f64_sub_slow", alSym("fsub"), nil),
			append(
				xaAirRtW1nF64Binop("rt_b_f64_mul", "rt_w1n_f64_mul_slow", alSym("fmul"), nil),
				append(
					xaAirRtW1nF64Binop("rt_b_f64_div", "rt_w1n_f64_div_slow", alSym("fdiv"), nil),
					append(
						xaAirRtW1nF64Binop("rt_b_f64_lt", "rt_w1n_f64_lt_slow", alSym("f<"), true),
						append(
							xaAirRtW1nF64Binop("rt_b_f64_gt", "rt_w1n_f64_gt_slow", alSym("f>"), true),
							xaAirRtW1nF64Binop("rt_b_f64_eq", "rt_w1n_f64_eq_slow", alSym("f=="), true),
						),
					),
				),
			),
		),
	)
}

// Alien-S statement writing the 8 decimal digits of r (< 10^8) directly to `dst` in one 8-byte SWAR8 store
// (zero table loads, zero 16-bit load-masking, zero umulh, zero spills).
func xaAirRtW1nStoreD8Stmt(r any, tbl_i any, dst any, off any) any {
	return []any{
		alSym("let*"),
		xaAirRtW1nSwar8Binds(r, alSym("d8_w")),
		[]any{alSym("store"), alSym("i64"), dst, off, alSym("d8_w")},
	}
}

// Alien-S statement writing the 1..4 decimal digits of x (1 <= x < 10000) directly to `dst` via i8/i16 table stores.
func xaAirRtW1nStoreD4Stmt(x any, tbl_i any, dst any) any {
	return []any{
		alSym("if"),
		[]any{alSym("u<"), x, 100},
		[]any{
			alSym("if"),
			[]any{alSym("u<"), x, 10},
			[]any{
				alSym("store"),
				alSym("i8"),
				dst,
				0,
				[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), x, 48}},
			},
			[]any{
				alSym("store"),
				alSym("i16"),
				dst,
				0,
				[]any{
					alSym("load"),
					alSym("i16"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), tbl_i, []any{alSym("shl"), x, 1}}},
					0,
				},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("d4_h"), alSym("i64"), []any{alSym("shr"), []any{alSym("*"), x, 5243}, 19}},
				[]any{alSym("d4_l"), alSym("i64"), []any{alSym("-"), x, []any{alSym("*"), alSym("d4_h"), 100}}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u<"), alSym("d4_h"), 10},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("i8"),
						dst,
						0,
						[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), alSym("d4_h"), 48}},
					},
					[]any{
						alSym("store"),
						alSym("i16"),
						dst,
						1,
						[]any{
							alSym("load"),
							alSym("i16"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), tbl_i, []any{alSym("shl"), alSym("d4_l"), 1}}},
							0,
						},
					},
				},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("i16"),
						dst,
						0,
						[]any{
							alSym("load"),
							alSym("i16"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), tbl_i, []any{alSym("shl"), alSym("d4_h"), 1}}},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i16"),
						dst,
						2,
						[]any{
							alSym("load"),
							alSym("i16"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), tbl_i, []any{alSym("shl"), alSym("d4_l"), 1}}},
							0,
						},
					},
				},
			},
		},
	}
}

// Frameless 5..8 digit integer formatter (positive and negative) straight into the nursery: uses the two-digit lookup
// table for 5..6 digits (u < 1,000,000, guaranteed slen <= 7) and branchless SWAR8 for 7..8 digits (static quoted >= 128 cells).
func xaAirRtW1nFmtU64D8Routine() any {
	return []any{
		alSym("routine"),
		"rt_w1n_fmt_u64_d8",
		[]any{[]any{alSym("u"), alSym("i64")}, []any{alSym("neg"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{alSym("u<"), alSym("u"), 1000000},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("tbl_i"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_digits100"}}, 14},
					},
					[]any{
						alSym("q"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("*"), alSym("u"), 109951163}, 40},
					},
					[]any{
						alSym("r"),
						alSym("i64"),
						[]any{alSym("-"), alSym("u"), []any{alSym("*"), alSym("q"), 10000}},
					},
					[]any{alSym("rhi"), alSym("i64"), []any{alSym("shr"), []any{alSym("*"), alSym("r"), 5243}, 19}},
					[]any{
						alSym("rlo"),
						alSym("i64"),
						[]any{alSym("-"), alSym("r"), []any{alSym("*"), alSym("rhi"), 100}},
					},
					[]any{
						alSym("lo4"),
						alSym("i64"),
						[]any{
							alSym("or"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i16"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), alSym("tbl_i"), []any{alSym("shl"), alSym("rhi"), 1}},
									},
									0,
								},
							},
							[]any{
								alSym("shl"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i16"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), alSym("tbl_i"), []any{alSym("shl"), alSym("rlo"), 1}},
										},
										0,
									},
								},
								16,
							},
						},
					},
					[]any{alSym("out_d"), alSym("i64"), 0},
					[]any{alSym("slen"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("q"), 10},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("out_d"),
							[]any{alSym("or"), []any{alSym("+"), alSym("q"), 48}, []any{alSym("shl"), alSym("lo4"), 8}},
						},
						[]any{alSym("set!"), alSym("slen"), 5},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("out_d"),
							[]any{
								alSym("or"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i16"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tbl_i"), []any{alSym("shl"), alSym("q"), 1}}},
										0,
									},
								},
								[]any{alSym("shl"), alSym("lo4"), 16},
							},
						},
						[]any{alSym("set!"), alSym("slen"), 6},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("neg"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("out_d"),
							[]any{alSym("or"), []any{alSym("shl"), alSym("out_d"), 8}, 45},
						},
						[]any{alSym("set!"), alSym("slen"), []any{alSym("+"), alSym("slen"), 1}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("hp"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("hp"), 24}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u<"), alSym("end"), alSym("hp")},
							[]any{alSym("u>"), alSym("end"), []any{alSym("hl-get")}},
						},
						[]any{alSym("tailcall"), "rt_w1n_fmt_short_slow", alSym("out_d"), alSym("slen")},
					},
					[]any{alSym("hp-set"), alSym("end")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp")}}},
						[]any{alSym("store"), alSym("i64"), alSym("p"), 0, 6160},
						[]any{alSym("store"), alSym("i64"), alSym("p"), 8, alSym("slen")},
						[]any{alSym("store"), alSym("i64"), alSym("p"), 16, alSym("out_d")},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("hp"), 2}}},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sw_h"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("*"), alSym("u"), 109951163}, 40},
					},
					[]any{
						alSym("sw_v"),
						alSym("i64"),
						[]any{
							alSym("or"),
							alSym("sw_h"),
							[]any{alSym("shl"), []any{alSym("-"), alSym("u"), []any{alSym("*"), alSym("sw_h"), 10000}}, 32},
						},
					},
					[]any{
						alSym("sw_t"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("shr"), []any{alSym("*"), alSym("sw_v"), 10486}, 20},
							545460846719,
						},
					},
					[]any{
						alSym("sw_w"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("shl"), alSym("sw_v"), 16},
							[]any{alSym("*"), alSym("sw_t"), -6553599},
						},
					},
					[]any{
						alSym("sw_d"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("shr"), []any{alSym("*"), alSym("sw_w"), 103}, 10},
							4222189076152335,
						},
					},
					[]any{
						alSym("sw_o"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("+"),
								[]any{alSym("shl"), alSym("sw_w"), 8},
								[]any{alSym("*"), alSym("sw_d"), -2559},
							},
							3472328296227680304,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("u"), 10000000},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("digits"), alSym("i64"), []any{alSym("shr"), alSym("sw_o"), 8}},
							[]any{alSym("hp"), alSym("i64"), []any{alSym("hp-get")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("neg"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("hp"), 24}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u<"), alSym("end"), alSym("hp")},
										[]any{alSym("u>"), alSym("end"), []any{alSym("hl-get")}},
									},
									[]any{alSym("tailcall"), "rt_w1n_fmt_short_slow", alSym("digits"), 7},
								},
								[]any{alSym("hp-set"), alSym("end")},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp")}}},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 0, 6160},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 8, 7},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 16, alSym("digits")},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("hp"), 2}}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("out_d"),
										alSym("i64"),
										[]any{alSym("or"), []any{alSym("shl"), alSym("digits"), 8}, 45},
									},
									[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("hp"), 32}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u<"), alSym("end"), alSym("hp")},
										[]any{alSym("u>"), alSym("end"), []any{alSym("hl-get")}},
									},
									[]any{alSym("tailcall"), "rt_w1n_fmt_short_slow", alSym("out_d"), 8},
								},
								[]any{alSym("hp-set"), alSym("end")},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp")}}},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 0, 8208},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 8, 8},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 16, alSym("out_d")},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 24, 0},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("hp"), 2}}},
								},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("hp"), alSym("i64"), []any{alSym("hp-get")}},
							[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("hp"), 32}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("neg"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u<"), alSym("end"), alSym("hp")},
										[]any{alSym("u>"), alSym("end"), []any{alSym("hl-get")}},
									},
									[]any{alSym("tailcall"), "rt_w1n_fmt_short_slow", alSym("sw_o"), 8},
								},
								[]any{alSym("hp-set"), alSym("end")},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp")}}},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 0, 8208},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 8, 8},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 16, alSym("sw_o")},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 24, 0},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("hp"), 2}}},
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("u<"), alSym("end"), alSym("hp")},
										[]any{alSym("u>"), alSym("end"), []any{alSym("hl-get")}},
									},
									[]any{alSym("tailcall"), "rt_w1n_fmt_neg8_slow", alSym("sw_o")},
								},
								[]any{alSym("hp-set"), alSym("end")},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp")}}},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 0, 8208},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 8, 9},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 24, 0},
									[]any{alSym("store"), alSym("i8"), alSym("p"), 16, []any{alSym("trunc"), alSym("i8"), 45}},
									[]any{alSym("store"), alSym("i64"), alSym("p"), 17, alSym("sw_o")},
									[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("hp"), 2}}},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Frameless 9..12 digit integer formatter (u in 10^8..10^12-1): tot_len is always 9..13 so totb is always 32 B
// (header 8208). Writes q1 (1..4 digits) and r0 (8 digits) directly into the nursery with zero frame and zero spills;
// values >= 10^12 tail-call rt_w1n_fmt_u64_d16 (13..16 digits) or rt_w1n_fmt_u64_d20 (17..20 digits).
func xaAirRtW1nFmtU64LongRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1n_fmt_u64_long",
		[]any{[]any{alSym("u"), alSym("i64")}, []any{alSym("neg"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("q1"),
					alSym("i64"),
					[]any{alSym("shr"), []any{alSym("umulh"), alSym("u"), -6067343680855748867}, 26},
				},
				[]any{
					alSym("r0"),
					alSym("i64"),
					[]any{alSym("-"), alSym("u"), []any{alSym("*"), alSym("q1"), 100000000}},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u>="), alSym("q1"), 10000},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("q1"), 100000000},
					[]any{alSym("tailcall"), "rt_w1n_fmt_u64_d16", alSym("q1"), alSym("r0"), alSym("neg")},
					[]any{alSym("tailcall"), "rt_w1n_fmt_u64_d20", alSym("q1"), alSym("r0"), alSym("neg")},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("hi_len"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("q1"), 100},
							[]any{alSym("select"), []any{alSym("u<"), alSym("q1"), 10}, 1, 2},
							[]any{alSym("select"), []any{alSym("u<"), alSym("q1"), 1000}, 3, 4},
						},
					},
					[]any{
						alSym("tot_len"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("+"), alSym("hi_len"), 8}, alSym("neg")},
					},
					[]any{alSym("hp"), alSym("i64"), []any{alSym("hp-get")}},
					[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("hp"), 32}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u<"), alSym("end"), alSym("hp")},
						[]any{alSym("u>"), alSym("end"), []any{alSym("hl-get")}},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1n_fmt_d16_slow",
						alSym("q1"),
						alSym("r0"),
						alSym("hi_len"),
						alSym("neg"),
					},
				},
				[]any{alSym("hp-set"), alSym("end")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp")}},
						[]any{
							alSym("p0"),
							alSym("ptr"),
							[]any{alSym("ptr+"), alSym("p"), []any{alSym("+"), 16, alSym("neg")}},
						},
						[]any{alSym("dst"), alSym("ptr"), []any{alSym("ptr+"), alSym("p0"), alSym("hi_len")}},
						[]any{
							alSym("tbl_i"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_digits100"}}, 14},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("p"), 0, 8208},
					[]any{alSym("store"), alSym("i64"), alSym("p"), 8, alSym("tot_len")},
					[]any{alSym("store"), alSym("i64"), alSym("p"), 24, 0},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("neg"), 0},
						[]any{alSym("store"), alSym("i8"), alSym("p"), 16, []any{alSym("trunc"), alSym("i8"), 45}},
					},
					xaAirRtW1nStoreD4Stmt(alSym("q1"), alSym("tbl_i"), alSym("p0")),
					xaAirRtW1nStoreD8Stmt(alSym("r0"), alSym("tbl_i"), alSym("dst"), 0),
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("hp"), 2}}},
				},
			},
		},
	}
}

// Frameless 13..16 digit integer formatter (q1 in 10^4..10^8-1, r0 = u mod 10^8): splits q1 via 32-bit imul
// (109951163 >> 40) and writes qa (1..4 digits), qb (4 digits), and r0 (8 digits) straight into the nursery (0 spills).
func xaAirRtW1nFmtU64D16Routine() any {
	return []any{
		alSym("routine"),
		"rt_w1n_fmt_u64_d16",
		[]any{
			[]any{alSym("q1"), alSym("i64")},
			[]any{alSym("r0"), alSym("i64")},
			[]any{alSym("neg"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("qa"),
					alSym("i64"),
					[]any{alSym("shr"), []any{alSym("*"), alSym("q1"), 109951163}, 40},
				},
				[]any{
					alSym("qb"),
					alSym("i64"),
					[]any{alSym("-"), alSym("q1"), []any{alSym("*"), alSym("qa"), 10000}},
				},
				[]any{
					alSym("qal"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("qa"), 100},
						[]any{alSym("select"), []any{alSym("u<"), alSym("qa"), 10}, 1, 2},
						[]any{alSym("select"), []any{alSym("u<"), alSym("qa"), 1000}, 3, 4},
					},
				},
				[]any{
					alSym("tot_len"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("+"), alSym("qal"), 12}, alSym("neg")},
				},
				[]any{
					alSym("totb"),
					alSym("i64"),
					[]any{alSym("select"), []any{alSym("u<="), alSym("tot_len"), 15}, 32, 40},
				},
				[]any{alSym("hp"), alSym("i64"), []any{alSym("hp-get")}},
				[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("hp"), alSym("totb")}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("u<"), alSym("end"), alSym("hp")},
					[]any{alSym("u>"), alSym("end"), []any{alSym("hl-get")}},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1n_fmt_d16_slow",
					alSym("q1"),
					alSym("r0"),
					[]any{alSym("+"), alSym("qal"), 4},
					alSym("neg"),
				},
			},
			[]any{alSym("hp-set"), alSym("end")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp")}},
					[]any{
						alSym("p0"),
						alSym("ptr"),
						[]any{alSym("ptr+"), alSym("p"), []any{alSym("+"), 16, alSym("neg")}},
					},
					[]any{alSym("pb"), alSym("ptr"), []any{alSym("ptr+"), alSym("p0"), alSym("qal")}},
					[]any{
						alSym("tbl_i"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_digits100"}}, 14},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("p"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 16},
				},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 8, alSym("tot_len")},
				[]any{alSym("store"), alSym("i64"), alSym("p"), []any{alSym("-"), alSym("totb"), 8}, 0},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("neg"), 0},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 16, []any{alSym("trunc"), alSym("i8"), 45}},
				},
				xaAirRtW1nStoreD4Stmt(alSym("qa"), alSym("tbl_i"), alSym("p0")),
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("qbh"), alSym("i64"), []any{alSym("shr"), []any{alSym("*"), alSym("qb"), 5243}, 19}},
						[]any{
							alSym("qbl"),
							alSym("i64"),
							[]any{alSym("-"), alSym("qb"), []any{alSym("*"), alSym("qbh"), 100}},
						},
					},
					[]any{
						alSym("store"),
						alSym("i16"),
						alSym("pb"),
						0,
						[]any{
							alSym("load"),
							alSym("i16"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("tbl_i"), []any{alSym("shl"), alSym("qbh"), 1}},
							},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i16"),
						alSym("pb"),
						2,
						[]any{
							alSym("load"),
							alSym("i16"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("tbl_i"), []any{alSym("shl"), alSym("qbl"), 1}},
							},
							0,
						},
					},
				},
				xaAirRtW1nStoreD8Stmt(alSym("r0"), alSym("tbl_i"), alSym("pb"), 4),
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("hp"), 2}}},
			},
		},
	}
}

// Frameless 17..20 digit integer formatter (q1 = u / 10^8 >= 10^8, r0 = u mod 10^8): computes tlen from q2 early,
// bumps 40-byte nursery string (header 10256), and writes top, r1, r0 directly via i8/i16 table copies (0 spills).
func xaAirRtW1nFmtU64D20Routine() any {
	return []any{
		alSym("routine"),
		"rt_w1n_fmt_u64_d20",
		[]any{
			[]any{alSym("q1"), alSym("i64")},
			[]any{alSym("r0"), alSym("i64")},
			[]any{alSym("neg"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("q2"),
					alSym("i64"),
					[]any{alSym("shr"), []any{alSym("umulh"), alSym("q1"), -6067343680855748867}, 26},
				},
				[]any{
					alSym("r1"),
					alSym("i64"),
					[]any{alSym("-"), alSym("q1"), []any{alSym("*"), alSym("q2"), 100000000}},
				},
				[]any{
					alSym("tlen"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("q2"), 100},
						[]any{alSym("select"), []any{alSym("u<"), alSym("q2"), 10}, 1, 2},
						[]any{alSym("select"), []any{alSym("u<"), alSym("q2"), 1000}, 3, 4},
					},
				},
				[]any{
					alSym("tot_len"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("+"), alSym("tlen"), 16}, alSym("neg")},
				},
				[]any{alSym("hp"), alSym("i64"), []any{alSym("hp-get")}},
				[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("hp"), 40}},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("u<"), alSym("end"), alSym("hp")},
					[]any{alSym("u>"), alSym("end"), []any{alSym("hl-get")}},
				},
				[]any{
					alSym("tailcall"),
					"rt_w1n_fmt_d20_slow",
					alSym("q2"),
					alSym("r1"),
					alSym("r0"),
					alSym("tlen"),
					alSym("neg"),
				},
			},
			[]any{alSym("hp-set"), alSym("end")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp")}},
					[]any{
						alSym("p0"),
						alSym("ptr"),
						[]any{alSym("ptr+"), alSym("p"), []any{alSym("+"), 16, alSym("neg")}},
					},
					[]any{alSym("dst"), alSym("ptr"), []any{alSym("ptr+"), alSym("p0"), alSym("tlen")}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 0, 10256},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 8, alSym("tot_len")},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 32, 0},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("neg"), 0},
					[]any{alSym("store"), alSym("i8"), alSym("p"), 16, []any{alSym("trunc"), alSym("i8"), 45}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tbl_i"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_digits100"}}, 14},
						},
					},
					xaAirRtW1nStoreD4Stmt(alSym("q2"), alSym("tbl_i"), alSym("p0")),
					xaAirRtW1nStoreD8Stmt(alSym("r1"), alSym("tbl_i"), alSym("dst"), 0),
					xaAirRtW1nStoreD8Stmt(alSym("r0"), alSym("tbl_i"), alSym("dst"), 8),
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("hp"), 2}}},
			},
		},
	}
}

// Nursery-full fallback for 9..16 digit integers: allocates via rt_str_alloc then writes q1 and r0 via table copies.
func xaAirRtW1nFmtD16SlowRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1n_fmt_d16_slow",
		[]any{
			[]any{alSym("q1"), alSym("i64")},
			[]any{alSym("r0"), alSym("i64")},
			[]any{alSym("hi_len"), alSym("i64")},
			[]any{alSym("neg"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("tot_len"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("+"), alSym("hi_len"), 8}, alSym("neg")},
				},
				[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("tot_len")}},
				[]any{
					alSym("p"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
				},
				[]any{
					alSym("p0"),
					alSym("ptr"),
					[]any{alSym("ptr+"), alSym("p"), []any{alSym("+"), 16, alSym("neg")}},
				},
				[]any{
					alSym("tbl_i"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_digits100"}}, 14},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("neg"), 0},
				[]any{alSym("store"), alSym("i8"), alSym("p"), 16, []any{alSym("trunc"), alSym("i8"), 45}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("u<"), alSym("q1"), 10000},
				xaAirRtW1nStoreD4Stmt(alSym("q1"), alSym("tbl_i"), alSym("p0")),
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("qa"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("*"), alSym("q1"), 109951163}, 40},
						},
						[]any{
							alSym("qb"),
							alSym("i64"),
							[]any{alSym("-"), alSym("q1"), []any{alSym("*"), alSym("qa"), 10000}},
						},
						[]any{alSym("qbh"), alSym("i64"), []any{alSym("shr"), []any{alSym("*"), alSym("qb"), 5243}, 19}},
						[]any{
							alSym("qbl"),
							alSym("i64"),
							[]any{alSym("-"), alSym("qb"), []any{alSym("*"), alSym("qbh"), 100}},
						},
						[]any{
							alSym("pb"),
							alSym("ptr"),
							[]any{alSym("ptr+"), alSym("p0"), []any{alSym("-"), alSym("hi_len"), 4}},
						},
					},
					xaAirRtW1nStoreD4Stmt(alSym("qa"), alSym("tbl_i"), alSym("p0")),
					[]any{
						alSym("store"),
						alSym("i16"),
						alSym("pb"),
						0,
						[]any{
							alSym("load"),
							alSym("i16"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("tbl_i"), []any{alSym("shl"), alSym("qbh"), 1}},
							},
							0,
						},
					},
					[]any{
						alSym("store"),
						alSym("i16"),
						alSym("pb"),
						2,
						[]any{
							alSym("load"),
							alSym("i16"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("tbl_i"), []any{alSym("shl"), alSym("qbl"), 1}},
							},
							0,
						},
					},
				},
			},
			xaAirRtW1nStoreD8Stmt(
				alSym("r0"),
				alSym("tbl_i"),
				[]any{alSym("ptr+"), alSym("p0"), alSym("hi_len")},
				0,
			),
			[]any{alSym("ret"), alSym("s")},
		},
	}
}

// Nursery-full fallback for 17..20 digit integers: allocates via rt_str_alloc then writes q2, r1, r0 via table copies.
func xaAirRtW1nFmtD20SlowRoutine() any {
	return []any{
		alSym("routine"),
		"rt_w1n_fmt_d20_slow",
		[]any{
			[]any{alSym("q2"), alSym("i64")},
			[]any{alSym("r1"), alSym("i64")},
			[]any{alSym("r0"), alSym("i64")},
			[]any{alSym("tlen"), alSym("i64")},
			[]any{alSym("neg"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("tot_len"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("+"), alSym("tlen"), 16}, alSym("neg")},
				},
				[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("tot_len")}},
				[]any{
					alSym("p"),
					alSym("ptr"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
				},
				[]any{
					alSym("p0"),
					alSym("ptr"),
					[]any{alSym("ptr+"), alSym("p"), []any{alSym("+"), 16, alSym("neg")}},
				},
				[]any{alSym("dst"), alSym("ptr"), []any{alSym("ptr+"), alSym("p0"), alSym("tlen")}},
				[]any{
					alSym("tbl_i"),
					alSym("i64"),
					[]any{alSym("+"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_digits100"}}, 14},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("neg"), 0},
				[]any{alSym("store"), alSym("i8"), alSym("p"), 16, []any{alSym("trunc"), alSym("i8"), 45}},
			},
			xaAirRtW1nStoreD4Stmt(alSym("q2"), alSym("tbl_i"), alSym("p0")),
			xaAirRtW1nStoreD8Stmt(alSym("r1"), alSym("tbl_i"), alSym("dst"), 0),
			xaAirRtW1nStoreD8Stmt(alSym("r0"), alSym("tbl_i"), alSym("dst"), 8),
			[]any{alSym("ret"), alSym("s")},
		},
	}
}

// Wave 1 numeric routines rt_f64_unbox through rt_f64_pow10 (part 1 of 10 of xa-air-rt-w1n-flt-routines).
// local
func xaAirRtW1nFltPart1() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_f64_unbox",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 0},
					[]any{alSym("ret"), []any{alSym("i64->f64"), []any{alSym("sar"), alSym("w"), 3}}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 5},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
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
							216,
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("load"),
								alSym("f64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
								8,
							},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1n_f64_unbox_slow", alSym("x")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_f64_unbox_slow",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 6},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{alSym("bits->f64"), 0}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), 6}},
						[]any{
							alSym("sign"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
						},
						[]any{
							alSym("nl"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 16},
						},
						[]any{alSym("lp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 24}}},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("nl"), 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										alSym("lp"),
										[]any{alSym("*"), []any{alSym("-"), alSym("nl"), 1}, 4},
									},
								},
								0,
							},
							[]any{alSym("break")},
							[]any{alSym("set!"), alSym("nl"), []any{alSym("-"), alSym("nl"), 1}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("nl"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("zbits"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym("<"), alSym("sign"), 0}, -9223372036854775808, 0},
								},
							},
							[]any{alSym("ret"), []any{alSym("bits->f64"), alSym("zbits")}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("top_idx"), alSym("i64"), []any{alSym("-"), alSym("nl"), 1}},
							[]any{
								alSym("l0"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), alSym("lp"), []any{alSym("*"), alSym("top_idx"), 4}},
								},
							},
							[]any{alSym("hi64"), alSym("i64"), []any{alSym("shl"), alSym("l0"), 32}},
							[]any{alSym("lo32"), alSym("i64"), 0},
							[]any{alSym("sticky"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("top_idx"), 1},
							[]any{
								alSym("set!"),
								alSym("hi64"),
								[]any{
									alSym("or"),
									alSym("hi64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i32"),
											alSym("lp"),
											[]any{alSym("*"), []any{alSym("-"), alSym("top_idx"), 1}, 4},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("top_idx"), 2},
							[]any{
								alSym("set!"),
								alSym("lo32"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										alSym("lp"),
										[]any{alSym("*"), []any{alSym("-"), alSym("top_idx"), 2}, 4},
									},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("si"), alSym("i64"), []any{alSym("-"), alSym("top_idx"), 2}}},
							[]any{
								alSym("while"),
								[]any{alSym(">"), alSym("si"), 0},
								[]any{alSym("set!"), alSym("si"), []any{alSym("-"), alSym("si"), 1}},
								[]any{
									alSym("set!"),
									alSym("sticky"),
									[]any{
										alSym("or"),
										alSym("sticky"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i32"), alSym("lp"), []any{alSym("*"), alSym("si"), 4}},
										},
									},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("lz"), alSym("i64"), []any{alSym("clz"), alSym("hi64")}},
								[]any{
									alSym("norm64"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("lz"), 0},
										[]any{
											alSym("or"),
											[]any{alSym("shl"), alSym("hi64"), alSym("lz")},
											[]any{alSym("shr"), alSym("lo32"), []any{alSym("-"), 32, alSym("lz")}},
										},
										alSym("hi64"),
									},
								},
								[]any{
									alSym("rem_lo32"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("lz"), 0},
										[]any{alSym("and"), []any{alSym("shl"), alSym("lo32"), alSym("lz")}, 4294967295},
										alSym("lo32"),
									},
								},
								[]any{
									alSym("exp"),
									alSym("i64"),
									[]any{alSym("-"), []any{alSym("+"), []any{alSym("shl"), alSym("top_idx"), 5}, 31}, alSym("lz")},
								},
								[]any{alSym("mant"), alSym("i64"), []any{alSym("shr"), alSym("norm64"), 11}},
								[]any{alSym("rem11"), alSym("i64"), []any{alSym("and"), alSym("norm64"), 2047}},
								[]any{alSym("rnd"), alSym("i64"), []any{alSym("shr"), alSym("rem11"), 10}},
								[]any{
									alSym("stk"),
									alSym("i64"),
									[]any{
										alSym("or"),
										[]any{alSym("and"), alSym("rem11"), 1023},
										[]any{alSym("or"), alSym("rem_lo32"), alSym("sticky")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("rnd"), 0},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("!="), alSym("stk"), 0},
										[]any{alSym("!="), []any{alSym("and"), alSym("mant"), 1}, 0},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("mant"), []any{alSym("+"), alSym("mant"), 1}},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("shr"), alSym("mant"), 53}, 0},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("mant"), []any{alSym("shr"), alSym("mant"), 1}},
												[]any{alSym("set!"), alSym("exp"), []any{alSym("+"), alSym("exp"), 1}},
											},
										},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("bexp"), alSym("i64"), []any{alSym("+"), alSym("exp"), 1023}},
									[]any{
										alSym("fbits"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("bexp"), 2047},
											9218868437227405312,
											[]any{
												alSym("or"),
												[]any{alSym("shl"), alSym("bexp"), 52},
												[]any{alSym("and"), alSym("mant"), 4503599627370495},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("sign"), 0},
									[]any{alSym("set!"), alSym("fbits"), []any{alSym("xor"), alSym("fbits"), -9223372036854775808}},
								},
								[]any{alSym("ret"), []any{alSym("bits->f64"), alSym("fbits")}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64p",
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
					alSym("if"),
					[]any{
						alSym("=="),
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
						216,
					},
					[]any{alSym("ret"), []any{alSym("true")}},
					[]any{alSym("ret"), []any{nil}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_sqrt",
			[]any{[]any{alSym("a"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("fa"), alSym("f64"), []any{alSym("call"), "rt_f64_unbox", alSym("a")}}},
				[]any{alSym("tailcall"), "rt_f64_box", []any{alSym("fsqrt"), alSym("fa")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_floor",
			[]any{[]any{alSym("a"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("fa"), alSym("f64"), []any{alSym("call"), "rt_f64_unbox", alSym("a")}}},
				[]any{alSym("tailcall"), "rt_f64_box", []any{alSym("ffloor"), alSym("fa")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_ceil",
			[]any{[]any{alSym("a"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("fa"), alSym("f64"), []any{alSym("call"), "rt_f64_unbox", alSym("a")}}},
				[]any{alSym("tailcall"), "rt_f64_box", []any{alSym("fceil"), alSym("fa")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_trunc",
			[]any{[]any{alSym("a"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("fa"), alSym("f64"), []any{alSym("call"), "rt_f64_unbox", alSym("a")}}},
				[]any{alSym("tailcall"), "rt_f64_box", []any{alSym("ftrunc"), alSym("fa")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_to_int",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("f"), alSym("f64"), []any{alSym("call"), "rt_f64_unbox", alSym("x")}},
					[]any{alSym("bits"), alSym("i64"), []any{alSym("f64->bits"), alSym("f")}},
					[]any{alSym("abs_bits"), alSym("i64"), []any{alSym("and"), alSym("bits"), 9223372036854775807}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), alSym("abs_bits"), 4890909195324358656},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("bits"), -4332462841530417152},
							[]any{alSym("tailcall"), "rt_i64_to_val", -9223372036854775808},
						},
						[]any{alSym("call-void"), "rt_err_f64_int"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("tailcall"), "rt_i64_to_val", []any{alSym("f64->i64"), alSym("f")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_f64_pow10",
			[]any{[]any{alSym("e"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u<="), alSym("e"), 22},
				[]any{
					alSym("ret"),
					[]any{
						alSym("loadx"),
						alSym("f64"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_f64_pow10"}}},
						alSym("e"),
						8,
						0,
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("res"), alSym("f64"), []any{alSym("bits->f64"), 4607182418800017408}},
					[]any{alSym("cur"), alSym("f64"), []any{alSym("bits->f64"), 4621819117588971520}},
					[]any{alSym("n"), alSym("i64"), alSym("e")},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("n"), 0},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("n"), 1}, 0},
						[]any{alSym("set!"), alSym("res"), []any{alSym("fmul"), alSym("res"), alSym("cur")}},
					},
					[]any{alSym("set!"), alSym("n"), []any{alSym("shr"), alSym("n"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{alSym("set!"), alSym("cur"), []any{alSym("fmul"), alSym("cur"), alSym("cur")}},
					},
				},
				[]any{alSym("ret"), alSym("res")},
			},
		},
	}
}

// Wave 1 numeric routines rt_b_f64 through rt_w1n_ryu_shorten (part 2 of 10 of xa-air-rt-w1n-flt-routines).
// local
func xaAirRtW1nFltPart2() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_f64",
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
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 0},
					[]any{
						alSym("tailcall"),
						"rt_f64_box",
						[]any{alSym("i64->f64"), []any{alSym("sar"), alSym("w"), 3}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 5},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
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
								216,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_err_not_num"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("ret"), alSym("x")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 6},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("f"), alSym("f64"), []any{alSym("call"), "rt_w1d_big_to_f64", alSym("x")}}},
						[]any{alSym("tailcall"), "rt_f64_box", alSym("f")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 2},
					[]any{alSym("tailcall"), "rt_f64_parse_str", alSym("x")},
				},
				[]any{alSym("call-void"), "rt_err_not_num"},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_f64_from_i64_u",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
					[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 0},
					[]any{alSym("ret"), []any{alSym("i64->f64"), []any{alSym("sar"), alSym("w"), 3}}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 6},
					[]any{alSym("tailcall"), "rt_w1d_big_to_f64", alSym("x")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 5},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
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
							216,
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("load"),
								alSym("f64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
								8,
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_err_not_num"},
				[]any{alSym("ret"), []any{alSym("bits->f64"), 0}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_i64",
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
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 0},
					[]any{
						alSym("tailcall"),
						"rt_f64_box",
						[]any{alSym("i64->f64"), []any{alSym("sar"), alSym("w"), 3}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 6},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("f"), alSym("f64"), []any{alSym("call"), "rt_w1d_big_to_f64", alSym("x")}}},
						[]any{alSym("tailcall"), "rt_f64_box", alSym("f")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 5},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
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
								216,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_err_not_num"},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("ret"), alSym("x")},
					},
				},
				[]any{alSym("call-void"), "rt_err_not_num"},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ryu_ent_mv",
			[]any{[]any{alSym("q"), alSym("i64")}, []any{alSym("is_inv"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u<"), alSym("q"), 64},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("base"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("is_inv"), 0},
								[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1n_ryu_hot_pos"}},
								[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1n_ryu_hot_inv"}},
							},
						},
						[]any{
							alSym("p"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), []any{alSym("shl"), alSym("q"), 4}}},
						},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("load"), alSym("i64"), alSym("p"), 0},
						[]any{alSym("load"), alSym("i64"), alSym("p"), 8},
					},
				},
			},
			[]any{alSym("tailcall"), "rt_w1n_ryu_ent_cold", alSym("q"), alSym("is_inv")},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_ryu_ent_cold",
			[]any{[]any{alSym("q"), alSym("i64")}, []any{alSym("is_inv"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("rem"), alSym("i64"), 0},
					[]any{alSym("blo"), alSym("i64"), 0},
					[]any{alSym("bhi"), alSym("i64"), 0},
					[]any{alSym("delta"), alSym("i64"), 0},
					[]any{alSym("corr"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("is_inv"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("bsp_a"),
								alSym("i64"),
								[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_ryu_bsp"}},
							},
							[]any{alSym("bsp_p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("bsp_a")}},
							[]any{alSym("bi"), alSym("i64"), []any{alSym("shr"), []any{alSym("*"), alSym("q"), 2521}, 16}},
							[]any{alSym("bq"), alSym("i64"), []any{alSym("*"), alSym("bi"), 26}},
						},
						[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("q"), alSym("bq")}},
						[]any{
							alSym("set!"),
							alSym("blo"),
							[]any{alSym("load"), alSym("i64"), alSym("bsp_p"), []any{alSym("*"), alSym("bi"), 16}},
						},
						[]any{
							alSym("set!"),
							alSym("bhi"),
							[]any{
								alSym("load"),
								alSym("i64"),
								alSym("bsp_p"),
								[]any{alSym("+"), []any{alSym("*"), alSym("bi"), 16}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rem"), 0},
							[]any{alSym("ret"), alSym("blo"), alSym("bhi")},
						},
						[]any{
							alSym("set!"),
							alSym("delta"),
							[]any{
								alSym("-"),
								[]any{alSym("shr"), []any{alSym("*"), alSym("q"), 1217359}, 19},
								[]any{alSym("shr"), []any{alSym("*"), alSym("bq"), 1217359}, 19},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("csp_a"),
									alSym("i64"),
									[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_ryu_csp"}},
								},
								[]any{
									alSym("cw"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("csp_a")},
										[]any{alSym("*"), []any{alSym("shr"), alSym("q"), 5}, 8},
									},
								},
								[]any{alSym("sh"), alSym("i64"), []any{alSym("shl"), []any{alSym("and"), alSym("q"), 31}, 1}},
							},
							[]any{
								alSym("set!"),
								alSym("corr"),
								[]any{alSym("and"), []any{alSym("shr"), alSym("cw"), alSym("sh")}, 3},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("binv_a"),
								alSym("i64"),
								[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_ryu_binv"}},
							},
							[]any{alSym("binv_p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("binv_a")}},
							[]any{
								alSym("bi"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("*"), []any{alSym("+"), alSym("q"), 25}, 2521}, 16},
							},
							[]any{alSym("bq"), alSym("i64"), []any{alSym("*"), alSym("bi"), 26}},
						},
						[]any{alSym("set!"), alSym("rem"), []any{alSym("-"), alSym("bq"), alSym("q")}},
						[]any{
							alSym("set!"),
							alSym("blo"),
							[]any{alSym("load"), alSym("i64"), alSym("binv_p"), []any{alSym("*"), alSym("bi"), 16}},
						},
						[]any{
							alSym("set!"),
							alSym("bhi"),
							[]any{
								alSym("load"),
								alSym("i64"),
								alSym("binv_p"),
								[]any{alSym("+"), []any{alSym("*"), alSym("bi"), 16}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rem"), 0},
							[]any{alSym("ret"), alSym("blo"), alSym("bhi")},
						},
						[]any{
							alSym("set!"),
							alSym("delta"),
							[]any{
								alSym("-"),
								[]any{alSym("shr"), []any{alSym("*"), alSym("bq"), 1217359}, 19},
								[]any{alSym("shr"), []any{alSym("*"), alSym("q"), 1217359}, 19},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("blo"), 0},
							[]any{alSym("set!"), alSym("bhi"), []any{alSym("-"), alSym("bhi"), 1}},
						},
						[]any{alSym("set!"), alSym("blo"), []any{alSym("-"), alSym("blo"), 1}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cinv_a"),
									alSym("i64"),
									[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_ryu_cinv"}},
								},
								[]any{
									alSym("cw"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("cinv_a")},
										[]any{alSym("*"), []any{alSym("shr"), alSym("q"), 5}, 8},
									},
								},
								[]any{alSym("sh"), alSym("i64"), []any{alSym("shl"), []any{alSym("and"), alSym("q"), 31}, 1}},
							},
							[]any{
								alSym("set!"),
								alSym("corr"),
								[]any{alSym("+"), []any{alSym("and"), []any{alSym("shr"), alSym("cw"), alSym("sh")}, 3}, 1},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("p5_p"),
							alSym("ptr"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_ryu_p5"}}},
						},
						[]any{
							alSym("p5"),
							alSym("i64"),
							[]any{alSym("loadx"), alSym("i64"), alSym("p5_p"), alSym("rem"), 8, 0},
						},
						[]any{alSym("p0_lo"), alSym("i64"), []any{alSym("*"), alSym("blo"), alSym("p5")}},
						[]any{alSym("p0_hi"), alSym("i64"), []any{alSym("umulh"), alSym("blo"), alSym("p5")}},
						[]any{alSym("p1_lo"), alSym("i64"), []any{alSym("*"), alSym("bhi"), alSym("p5")}},
						[]any{alSym("p1_hi"), alSym("i64"), []any{alSym("umulh"), alSym("bhi"), alSym("p5")}},
						[]any{alSym("mid"), alSym("i64"), []any{alSym("+"), alSym("p0_hi"), alSym("p1_lo")}},
						[]any{
							alSym("carry"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("u<"), alSym("mid"), alSym("p0_hi")}, 1, 0},
						},
						[]any{alSym("top"), alSym("i64"), []any{alSym("+"), alSym("p1_hi"), alSym("carry")}},
						[]any{alSym("sh_inv"), alSym("i64"), []any{alSym("-"), 64, alSym("delta")}},
						[]any{
							alSym("r_lo"),
							alSym("i64"),
							[]any{
								alSym("or"),
								[]any{alSym("shr"), alSym("p0_lo"), alSym("delta")},
								[]any{alSym("shl"), alSym("mid"), alSym("sh_inv")},
							},
						},
						[]any{
							alSym("r_hi"),
							alSym("i64"),
							[]any{
								alSym("or"),
								[]any{alSym("shr"), alSym("mid"), alSym("delta")},
								[]any{alSym("shl"), alSym("top"), alSym("sh_inv")},
							},
						},
						[]any{alSym("f_lo"), alSym("i64"), []any{alSym("+"), alSym("r_lo"), alSym("corr")}},
						[]any{
							alSym("f_hi"),
							alSym("i64"),
							[]any{
								alSym("+"),
								alSym("r_hi"),
								[]any{alSym("if"), []any{alSym("u<"), alSym("f_lo"), alSym("r_lo")}, 1, 0},
							},
						},
					},
					[]any{alSym("ret"), alSym("f_lo"), alSym("f_hi")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_ryu_shorten",
			[]any{
				[]any{alSym("vr"), alSym("i64")},
				[]any{alSym("vp"), alSym("i64")},
				[]any{alSym("vm"), alSym("i64")},
				[]any{alSym("jf"), alSym("i64")},
				[]any{alSym("buf"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("and"), alSym("jf"), 3072}, 0},
				[]any{
					alSym("tailcall"),
					"rt_ryu_shorten_slow",
					alSym("vr"),
					alSym("vp"),
					alSym("vm"),
					alSym("jf"),
					alSym("buf"),
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("qvp0"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("umulh"), alSym("vp"), -3689348814741910323}, 3},
					},
					[]any{
						alSym("qvm0"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("umulh"), alSym("vm"), -3689348814741910323}, 3},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<="), alSym("qvp0"), alSym("qvm0")},
					[]any{
						alSym("tailcall"),
						"rt_ryu_emit_digits",
						[]any{
							alSym("+"),
							alSym("vr"),
							[]any{alSym("select"), []any{alSym("=="), alSym("vr"), alSym("vm")}, 1, 0},
						},
						[]any{alSym("sar"), alSym("jf"), 16},
						[]any{alSym("and"), []any{alSym("shr"), alSym("jf"), 8}, 1},
						alSym("buf"),
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("qvp1"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("umulh"), alSym("qvp0"), -3689348814741910323}, 3},
						},
						[]any{
							alSym("qvm1"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("umulh"), alSym("qvm0"), -3689348814741910323}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u<="), alSym("qvp1"), alSym("qvm1")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("qvr0"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("umulh"), alSym("vr"), -3689348814741910323}, 3},
								},
								[]any{
									alSym("ru0"),
									alSym("i64"),
									[]any{
										alSym("select"),
										[]any{alSym("u>="), []any{alSym("-"), alSym("vr"), []any{alSym("*"), alSym("qvr0"), 10}}, 5},
										1,
										0,
									},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_ryu_emit_digits",
								[]any{
									alSym("+"),
									alSym("qvr0"),
									[]any{alSym("select"), []any{alSym("=="), alSym("qvr0"), alSym("qvm0")}, 1, alSym("ru0")},
								},
								[]any{alSym("+"), []any{alSym("sar"), alSym("jf"), 16}, 1},
								[]any{alSym("and"), []any{alSym("shr"), alSym("jf"), 8}, 1},
								alSym("buf"),
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("qvp2"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("umulh"), alSym("qvp1"), -3689348814741910323}, 3},
							},
							[]any{
								alSym("qvm2"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("umulh"), alSym("qvm1"), -3689348814741910323}, 3},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<="), alSym("qvp2"), alSym("qvm2")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("qvr1"),
										alSym("i64"),
										[]any{
											alSym("shr"),
											[]any{alSym("umulh"), []any{alSym("shr"), alSym("vr"), 2}, 2951479051793528259},
											2,
										},
									},
									[]any{
										alSym("ru1"),
										alSym("i64"),
										[]any{
											alSym("select"),
											[]any{alSym("u>="), []any{alSym("-"), alSym("vr"), []any{alSym("*"), alSym("qvr1"), 100}}, 50},
											1,
											0,
										},
									},
								},
								[]any{
									alSym("tailcall"),
									"rt_ryu_emit_digits",
									[]any{
										alSym("+"),
										alSym("qvr1"),
										[]any{alSym("select"), []any{alSym("=="), alSym("qvr1"), alSym("qvm1")}, 1, alSym("ru1")},
									},
									[]any{alSym("+"), []any{alSym("sar"), alSym("jf"), 16}, 2},
									[]any{alSym("and"), []any{alSym("shr"), alSym("jf"), 8}, 1},
									alSym("buf"),
								},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1n_ryu_shorten_long",
							alSym("vr"),
							alSym("qvp2"),
							alSym("qvm2"),
							[]any{alSym("+"), []any{alSym("and"), alSym("jf"), -16}, 196608},
							alSym("buf"),
						},
					},
				},
			},
		},
	}
}

// Wave 1 numeric routines rt_w1n_ryu_shorten_long through rt_ryu_shorten_slow (part 3 of 10 of xa-air-rt-w1n-flt-routines).
// local
func xaAirRtW1nFltPart3() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1n_ryu_shorten_long",
			[]any{
				[]any{alSym("vr_in"), alSym("i64")},
				[]any{alSym("vp_in"), alSym("i64")},
				[]any{alSym("vm_in"), alSym("i64")},
				[]any{alSym("jf_in"), alSym("i64")},
				[]any{alSym("buf"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("vp"), alSym("i64"), alSym("vp_in")},
					[]any{alSym("vm"), alSym("i64"), alSym("vm_in")},
					[]any{alSym("jf"), alSym("i64"), alSym("jf_in")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("qvp"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("umulh"), alSym("vp"), -6067343680855748867}, 26},
						},
						[]any{
							alSym("qvm"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("umulh"), alSym("vm"), -6067343680855748867}, 26},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("qvp"), alSym("qvm")},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("vp"), alSym("qvp")},
							[]any{alSym("set!"), alSym("vm"), alSym("qvm")},
							[]any{alSym("set!"), alSym("jf"), []any{alSym("+"), alSym("jf"), 524296}},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("qvp"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("umulh"), alSym("vp"), 3777893186295716171}, 11},
						},
						[]any{
							alSym("qvm"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("umulh"), alSym("vm"), 3777893186295716171}, 11},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("qvp"), alSym("qvm")},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("vp"), alSym("qvp")},
							[]any{alSym("set!"), alSym("vm"), alSym("qvm")},
							[]any{alSym("set!"), alSym("jf"), []any{alSym("+"), alSym("jf"), 262148}},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("qvp"),
							alSym("i64"),
							[]any{
								alSym("shr"),
								[]any{alSym("umulh"), []any{alSym("shr"), alSym("vp"), 2}, 2951479051793528259},
								2,
							},
						},
						[]any{
							alSym("qvm"),
							alSym("i64"),
							[]any{
								alSym("shr"),
								[]any{alSym("umulh"), []any{alSym("shr"), alSym("vm"), 2}, 2951479051793528259},
								2,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("qvp"), alSym("qvm")},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("vp"), alSym("qvp")},
							[]any{alSym("set!"), alSym("vm"), alSym("qvm")},
							[]any{alSym("set!"), alSym("jf"), []any{alSym("+"), alSym("jf"), 131074}},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("qvp"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("umulh"), alSym("vp"), -3689348814741910323}, 3},
						},
						[]any{
							alSym("qvm"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("umulh"), alSym("vm"), -3689348814741910323}, 3},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("qvp"), alSym("qvm")},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("vp"), alSym("qvp")},
							[]any{alSym("set!"), alSym("vm"), alSym("qvm")},
							[]any{alSym("set!"), alSym("jf"), []any{alSym("+"), alSym("jf"), 65537}},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("vr"),
							alSym("i64"),
							[]any{
								alSym("shr"),
								[]any{alSym("umulh"), []any{alSym("shr"), alSym("vr_in"), 3}, 2361183241434822607},
								4,
							},
						},
						[]any{alSym("rem"), alSym("i64"), []any{alSym("and"), alSym("jf"), 15}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("rem"), 8}, 0},
						[]any{
							alSym("set!"),
							alSym("vr"),
							[]any{alSym("shr"), []any{alSym("umulh"), alSym("vr"), -6067343680855748867}, 26},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("rem"), 4}, 0},
						[]any{
							alSym("set!"),
							alSym("vr"),
							[]any{alSym("shr"), []any{alSym("umulh"), alSym("vr"), 3777893186295716171}, 11},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("rem"), 2}, 0},
						[]any{
							alSym("set!"),
							alSym("vr"),
							[]any{
								alSym("shr"),
								[]any{alSym("umulh"), []any{alSym("shr"), alSym("vr"), 2}, 2951479051793528259},
								2,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("rem"), 1}, 0},
						[]any{
							alSym("set!"),
							alSym("vr"),
							[]any{alSym("shr"), []any{alSym("umulh"), alSym("vr"), -3689348814741910323}, 3},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("p10"),
								alSym("i64"),
								[]any{
									alSym("loadx"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_ryu_pow10_u64"}}},
									[]any{alSym("+"), alSym("rem"), 3},
									8,
									0,
								},
							},
							[]any{
								alSym("ru"),
								alSym("i64"),
								[]any{
									alSym("select"),
									[]any{
										alSym("u>="),
										[]any{alSym("-"), alSym("vr_in"), []any{alSym("*"), alSym("vr"), alSym("p10")}},
										[]any{alSym("shr"), alSym("p10"), 1},
									},
									1,
									0,
								},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_ryu_emit_digits",
							[]any{
								alSym("+"),
								alSym("vr"),
								[]any{alSym("select"), []any{alSym("=="), alSym("vr"), alSym("vm")}, 1, alSym("ru")},
							},
							[]any{alSym("sar"), alSym("jf"), 16},
							[]any{alSym("and"), []any{alSym("shr"), alSym("jf"), 8}, 1},
							alSym("buf"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ryu_shorten_slow",
			[]any{
				[]any{alSym("vr_in"), alSym("i64")},
				[]any{alSym("vp_in"), alSym("i64")},
				[]any{alSym("vm_in"), alSym("i64")},
				[]any{alSym("jf"), alSym("i64")},
				[]any{alSym("buf"), alSym("ptr")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("vr"), alSym("i64"), alSym("vr_in")},
					[]any{alSym("vp"), alSym("i64"), alSym("vp_in")},
					[]any{alSym("vm"), alSym("i64"), alSym("vm_in")},
					[]any{alSym("even"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("jf"), 9}, 1}},
					[]any{
						alSym("vr_tz"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("shr"), alSym("jf"), 10}, 1},
					},
					[]any{
						alSym("vm_tz"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("shr"), alSym("jf"), 11}, 1},
					},
					[]any{alSym("removed"), alSym("i64"), 0},
					[]any{alSym("last_rem"), alSym("i64"), 0},
					[]any{alSym("m10"), alSym("i64"), -3689348814741910323},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("qvp"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("umulh"), alSym("vp"), -6067343680855748867}, 26},
							},
							[]any{
								alSym("qvm"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("umulh"), alSym("vm"), -6067343680855748867}, 26},
							},
						},
						[]any{alSym("if"), []any{alSym("u<="), alSym("qvp"), alSym("qvm")}, []any{alSym("break")}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("qvr"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("umulh"), alSym("vr"), -6067343680855748867}, 26},
								},
								[]any{
									alSym("rvr"),
									alSym("i64"),
									[]any{alSym("-"), alSym("vr"), []any{alSym("*"), alSym("qvr"), 100000000}},
								},
								[]any{
									alSym("top"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("*"), alSym("rvr"), 112589991}, 50},
								},
							},
							[]any{
								alSym("set!"),
								alSym("vm_tz"),
								[]any{
									alSym("select"),
									[]any{alSym("=="), alSym("vm"), []any{alSym("*"), alSym("qvm"), 100000000}},
									alSym("vm_tz"),
									0,
								},
							},
							[]any{
								alSym("set!"),
								alSym("vr_tz"),
								[]any{
									alSym("select"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("last_rem"), 0},
										[]any{alSym("=="), alSym("rvr"), []any{alSym("*"), alSym("top"), 10000000}},
									},
									alSym("vr_tz"),
									0,
								},
							},
							[]any{alSym("set!"), alSym("last_rem"), alSym("top")},
							[]any{alSym("set!"), alSym("vr"), alSym("qvr")},
							[]any{alSym("set!"), alSym("vp"), alSym("qvp")},
							[]any{alSym("set!"), alSym("vm"), alSym("qvm")},
							[]any{alSym("set!"), alSym("removed"), []any{alSym("+"), alSym("removed"), 8}},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("qvp4"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("umulh"), alSym("vp"), 3777893186295716171}, 11},
						},
						[]any{
							alSym("qvm4"),
							alSym("i64"),
							[]any{alSym("shr"), []any{alSym("umulh"), alSym("vm"), 3777893186295716171}, 11},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("qvp4"), alSym("qvm4")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("qvr4"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("umulh"), alSym("vr"), 3777893186295716171}, 11},
								},
								[]any{
									alSym("rvr4"),
									alSym("i64"),
									[]any{alSym("-"), alSym("vr"), []any{alSym("*"), alSym("qvr4"), 10000}},
								},
								[]any{
									alSym("top4"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("*"), alSym("rvr4"), 67109}, 26},
								},
							},
							[]any{
								alSym("set!"),
								alSym("vm_tz"),
								[]any{
									alSym("select"),
									[]any{alSym("=="), alSym("vm"), []any{alSym("*"), alSym("qvm4"), 10000}},
									alSym("vm_tz"),
									0,
								},
							},
							[]any{
								alSym("set!"),
								alSym("vr_tz"),
								[]any{
									alSym("select"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("last_rem"), 0},
										[]any{alSym("=="), alSym("rvr4"), []any{alSym("*"), alSym("top4"), 1000}},
									},
									alSym("vr_tz"),
									0,
								},
							},
							[]any{alSym("set!"), alSym("last_rem"), alSym("top4")},
							[]any{alSym("set!"), alSym("vr"), alSym("qvr4")},
							[]any{alSym("set!"), alSym("vp"), alSym("qvp4")},
							[]any{alSym("set!"), alSym("vm"), alSym("qvm4")},
							[]any{alSym("set!"), alSym("removed"), []any{alSym("+"), alSym("removed"), 4}},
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
								alSym("qvp"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("umulh"), alSym("vp"), alSym("m10")}, 3},
							},
							[]any{
								alSym("qvm"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("umulh"), alSym("vm"), alSym("m10")}, 3},
							},
						},
						[]any{alSym("if"), []any{alSym("u<="), alSym("qvp"), alSym("qvm")}, []any{alSym("break")}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("vm_rem"),
									alSym("i64"),
									[]any{alSym("-"), alSym("vm"), []any{alSym("*"), alSym("qvm"), 10}},
								},
								[]any{
									alSym("qvr"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("umulh"), alSym("vr"), alSym("m10")}, 3},
								},
								[]any{
									alSym("vr_rem"),
									alSym("i64"),
									[]any{alSym("-"), alSym("vr"), []any{alSym("*"), alSym("qvr"), 10}},
								},
							},
							[]any{
								alSym("set!"),
								alSym("vm_tz"),
								[]any{alSym("select"), []any{alSym("=="), alSym("vm_rem"), 0}, alSym("vm_tz"), 0},
							},
							[]any{
								alSym("set!"),
								alSym("vr_tz"),
								[]any{alSym("select"), []any{alSym("=="), alSym("last_rem"), 0}, alSym("vr_tz"), 0},
							},
							[]any{alSym("set!"), alSym("last_rem"), alSym("vr_rem")},
							[]any{alSym("set!"), alSym("vr"), alSym("qvr")},
							[]any{alSym("set!"), alSym("vp"), alSym("qvp")},
							[]any{alSym("set!"), alSym("vm"), alSym("qvm")},
							[]any{alSym("set!"), alSym("removed"), []any{alSym("+"), alSym("removed"), 1}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("vm_tz"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("=="), 1, 1},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("qvm"),
									alSym("i64"),
									[]any{alSym("shr"), []any{alSym("umulh"), alSym("vm"), alSym("m10")}, 3},
								},
								[]any{
									alSym("vm_rem"),
									alSym("i64"),
									[]any{alSym("-"), alSym("vm"), []any{alSym("*"), alSym("qvm"), 10}},
								},
							},
							[]any{alSym("if"), []any{alSym("!="), alSym("vm_rem"), 0}, []any{alSym("break")}},
							[]any{
								alSym("set!"),
								alSym("vr_tz"),
								[]any{alSym("select"), []any{alSym("=="), alSym("last_rem"), 0}, alSym("vr_tz"), 0},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("qvr"),
										alSym("i64"),
										[]any{alSym("shr"), []any{alSym("umulh"), alSym("vr"), alSym("m10")}, 3},
									},
									[]any{
										alSym("vr_rem"),
										alSym("i64"),
										[]any{alSym("-"), alSym("vr"), []any{alSym("*"), alSym("qvr"), 10}},
									},
									[]any{
										alSym("qvp"),
										alSym("i64"),
										[]any{alSym("shr"), []any{alSym("umulh"), alSym("vp"), alSym("m10")}, 3},
									},
								},
								[]any{alSym("set!"), alSym("last_rem"), alSym("vr_rem")},
								[]any{alSym("set!"), alSym("vr"), alSym("qvr")},
								[]any{alSym("set!"), alSym("vp"), alSym("qvp")},
								[]any{alSym("set!"), alSym("vm"), alSym("qvm")},
								[]any{alSym("set!"), alSym("removed"), []any{alSym("+"), alSym("removed"), 1}},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("vr_tz"), 0},
						[]any{alSym("=="), alSym("last_rem"), 5},
						[]any{alSym("=="), []any{alSym("and"), alSym("vr"), 1}, 0},
					},
					[]any{alSym("set!"), alSym("last_rem"), 4},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("vr"), alSym("vm")},
							[]any{alSym("or"), []any{alSym("=="), alSym("even"), 0}, []any{alSym("=="), alSym("vm_tz"), 0}},
						},
						[]any{alSym("u>="), alSym("last_rem"), 5},
					},
					[]any{alSym("set!"), alSym("vr"), []any{alSym("+"), alSym("vr"), 1}},
				},
				[]any{
					alSym("tailcall"),
					"rt_ryu_emit_digits",
					alSym("vr"),
					[]any{alSym("+"), []any{alSym("sar"), alSym("jf"), 16}, alSym("removed")},
					[]any{alSym("and"), []any{alSym("shr"), alSym("jf"), 8}, 1},
					alSym("buf"),
				},
			},
		},
	}
}

// Wave 1 numeric routines rt_f64_to_str_raw through rt_el_core (part 4 of 10 of xa-air-rt-w1n-flt-routines).
// local
func xaAirRtW1nFltPart4() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_f64_to_str_raw",
			[]any{[]any{alSym("f"), alSym("f64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("bits"), alSym("i64"), []any{alSym("f64->bits"), alSym("f")}},
					[]any{alSym("sign"), alSym("i64"), []any{alSym("shr"), alSym("bits"), 63}},
					[]any{alSym("abs_bits"), alSym("i64"), []any{alSym("and"), alSym("bits"), 9223372036854775807}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>="), []any{alSym("-"), alSym("abs_bits"), 1}, 9218868437227405311},
					[]any{alSym("tailcall"), "rt_w1n_f64_str_special", alSym("abs_bits"), alSym("sign")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("cur"), alSym("i64"), []any{alSym("hp-get")}},
						[]any{alSym("chk"), alSym("i64"), []any{alSym("+"), alSym("cur"), 48}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u>="), alSym("chk"), alSym("cur")},
							[]any{alSym("u<="), alSym("chk"), []any{alSym("hl-get")}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("len"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_ryu_format",
										alSym("abs_bits"),
										alSym("sign"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 16}},
									},
								},
								[]any{alSym("totb"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("len"), 24}, -8}},
								[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cur")}},
							},
							[]any{alSym("hp-set"), []any{alSym("+"), alSym("cur"), alSym("totb")}},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("pp"),
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 16},
							},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("len")},
							[]any{alSym("store"), alSym("i64"), alSym("pp"), []any{alSym("+"), 16, alSym("len")}, 0},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 2}}},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_w1n_f64_str_slow", alSym("abs_bits"), alSym("sign")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_f64_str_special",
			[]any{[]any{alSym("abs_bits"), alSym("i64")}, []any{alSym("sign"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("abs_bits"), 9218868437227405312},
				[]any{alSym("ret"), []any{alSym("data"), "rt_d_nan"}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("abs_bits"), 9218868437227405312},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("sign"), 0},
						[]any{alSym("data"), "rt_d_neg_inf"},
						[]any{alSym("data"), "rt_d_inf"},
					},
				},
			},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("sign"), 0},
					[]any{alSym("data"), "rt_d_neg_zero"},
					[]any{alSym("data"), "rt_d_pos_zero"},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_f64_str_slow",
			[]any{[]any{alSym("abs_bits"), alSym("i64")}, []any{alSym("sign"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("buf"), alSym("ptr"), []any{alSym("ptr+"), []any{alSym("alloca"), 48}, 8}},
					[]any{alSym("buf_i"), alSym("i64"), []any{alSym("ptr->i64"), alSym("buf")}},
					[]any{
						alSym("len"),
						alSym("i64"),
						[]any{alSym("call"), "rt_ryu_format", alSym("abs_bits"), alSym("sign"), alSym("buf")},
					},
					[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("len")}},
					[]any{alSym("src"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("buf_i")}},
				},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("out")}, 14}},
					alSym("src"),
					alSym("len"),
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_to_str",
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
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 5},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("p"), 0}, 248},
								216,
							},
							[]any{alSym("tailcall"), "rt_f64_to_str_raw", []any{alSym("load"), alSym("f64"), alSym("p"), 8}},
						},
						[]any{alSym("tailcall"), "rt_w1n_fmt_bad"},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 0},
					[]any{
						alSym("tailcall"),
						"rt_f64_to_str_raw",
						[]any{alSym("i64->f64"), []any{alSym("sar"), alSym("w"), 3}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 6},
					[]any{alSym("tailcall"), "rt_w1n_f64_str_big", alSym("x")},
				},
				[]any{alSym("tailcall"), "rt_w1n_fmt_bad"},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_f64_str_big",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("tailcall"), "rt_f64_to_str_raw", []any{alSym("call"), "rt_f64_unbox", alSym("x")}},
		},
		[]any{
			alSym("routine"),
			"rt_el_core",
			[]any{[]any{alSym("w0"), alSym("i64")}, []any{alSym("q"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u>="), []any{alSym("+"), alSym("q"), 63}, 127},
				[]any{alSym("tailcall"), "rt_w1n_el_core_cold", alSym("w0"), alSym("q")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("lz"), alSym("i64"), []any{alSym("clz"), alSym("w0")}},
					[]any{alSym("w"), alSym("i64"), []any{alSym("shl"), alSym("w0"), alSym("lz")}},
					[]any{alSym("exp2_base"), alSym("i64"), 0},
					[]any{alSym("elo"), alSym("i64"), 0},
					[]any{alSym("ehi"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("q"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("k"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("shr"), []any{alSym("*"), alSym("q"), 1217359}, 19}, 1},
							},
							[]any{
								alSym("ep"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1n_ryu_hot_pos"}},
										[]any{alSym("shl"), alSym("q"), 4},
									},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("exp2_base"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("+"), alSym("k"), alSym("q")}, alSym("lz")}, 10},
						},
						[]any{alSym("set!"), alSym("elo"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
						[]any{alSym("set!"), alSym("ehi"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ae"), alSym("i64"), []any{alSym("-"), 0, alSym("q")}},
							[]any{
								alSym("k"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("shr"), []any{alSym("*"), alSym("ae"), 1217359}, 19}, 1},
							},
							[]any{
								alSym("ep"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w1n_ryu_hot_inv"}},
										[]any{alSym("shl"), alSym("ae"), 4},
									},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("exp2_base"),
							[]any{
								alSym("-"),
								[]any{alSym("-"), []any{alSym("-"), 11, alSym("lz")}, alSym("ae")},
								alSym("k"),
							},
						},
						[]any{alSym("set!"), alSym("elo"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
						[]any{alSym("set!"), alSym("ehi"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("hi_w"),
							alSym("i64"),
							[]any{alSym("or"), []any{alSym("shl"), alSym("ehi"), 3}, []any{alSym("shr"), alSym("elo"), 61}},
						},
						[]any{alSym("lo_w"), alSym("i64"), []any{alSym("shl"), alSym("elo"), 3}},
						[]any{alSym("p0_hi"), alSym("i64"), []any{alSym("umulh"), alSym("w"), alSym("lo_w")}},
						[]any{alSym("p1_lo"), alSym("i64"), []any{alSym("*"), alSym("w"), alSym("hi_w")}},
						[]any{alSym("p1_hi"), alSym("i64"), []any{alSym("umulh"), alSym("w"), alSym("hi_w")}},
						[]any{alSym("mid_sum"), alSym("i64"), []any{alSym("+"), alSym("p1_lo"), alSym("p0_hi")}},
						[]any{
							alSym("carry"),
							alSym("i64"),
							[]any{alSym("select"), []any{alSym("u<"), alSym("mid_sum"), alSym("p1_lo")}, 1, 0},
						},
						[]any{alSym("upper"), alSym("i64"), []any{alSym("+"), alSym("p1_hi"), alSym("carry")}},
						[]any{alSym("u_low9"), alSym("i64"), []any{alSym("and"), alSym("upper"), 511}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("u_low9"), 511},
							[]any{alSym("u>="), alSym("mid_sum"), -16},
						},
						[]any{alSym("ret"), -1},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("u_low9"), 0},
							[]any{alSym("u<"), alSym("mid_sum"), 16},
						},
						[]any{alSym("ret"), -1},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("msb"), alSym("i64"), []any{alSym("shr"), alSym("upper"), 63}},
							[]any{
								alSym("bexp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), alSym("exp2_base"), alSym("msb")}, 1075},
							},
						},
						[]any{alSym("if"), []any{alSym("<="), alSym("bexp"), 0}, []any{alSym("ret"), -1}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("mant"),
									alSym("i64"),
									[]any{alSym("shr"), alSym("upper"), []any{alSym("+"), 9, alSym("msb")}},
								},
								[]any{alSym("half_bit"), alSym("i64"), []any{alSym("and"), alSym("mant"), 1}},
							},
							[]any{
								alSym("set!"),
								alSym("mant"),
								[]any{alSym("shr"), []any{alSym("+"), alSym("mant"), alSym("half_bit")}, 1},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("shr"), alSym("mant"), 53}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("mant"), []any{alSym("shr"), alSym("mant"), 1}},
									[]any{alSym("set!"), alSym("bexp"), []any{alSym("+"), alSym("bexp"), 1}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("bexp"), 2047},
								[]any{alSym("ret"), 9218868437227405312},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("or"),
									[]any{alSym("shl"), alSym("bexp"), 52},
									[]any{alSym("and"), alSym("mant"), 4503599627370495},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Wave 1 numeric routines rt_el_scan through rt_big_pow (part 5 of 10 of xa-air-rt-w1n-flt-routines).
// local
func xaAirRtW1nFltPart5() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_el_scan",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("os"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("os")}, 8},
					},
					[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("os"), 16}}},
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("neg"), alSym("i64"), 0},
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
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("c"), 32},
								[]any{alSym("=="), alSym("c"), 10},
								[]any{alSym("=="), alSym("c"), 9},
								[]any{alSym("=="), alSym("c"), 13},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							[]any{alSym("break")},
						},
					},
				},
				[]any{alSym("if"), []any{alSym(">="), alSym("i"), alSym("slen")}, []any{alSym("ret"), -1}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("c0"),
							alSym("i64"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("c0"), 45},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("neg"), 1},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("c0"), 43},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("w"), alSym("i64"), 0},
						[]any{alSym("nd"), alSym("i64"), 0},
						[]any{alSym("exp_adj"), alSym("i64"), 0},
						[]any{alSym("trunc_f"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("slen")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("d"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")}},
										48,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<"), alSym("d"), 0}, []any{alSym(">"), alSym("d"), 9}},
								[]any{alSym("break")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("!="), alSym("nd"), 0}, []any{alSym("!="), alSym("d"), 0}},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("nd"), 19},
									[]any{
										alSym("progn"),
										[]any{
											alSym("set!"),
											alSym("w"),
											[]any{alSym("+"), []any{alSym("*"), alSym("w"), 10}, alSym("d")},
										},
										[]any{alSym("set!"), alSym("nd"), []any{alSym("+"), alSym("nd"), 1}},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("exp_adj"), []any{alSym("+"), alSym("exp_adj"), 1}},
										[]any{alSym("if"), []any{alSym("!="), alSym("d"), 0}, []any{alSym("set!"), alSym("trunc_f"), 1}},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("<"), alSym("i"), alSym("slen")},
							[]any{
								alSym("=="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")}},
								46,
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("slen")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("d"),
											alSym("i64"),
											[]any{
												alSym("-"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")}},
												48,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("<"), alSym("d"), 0}, []any{alSym(">"), alSym("d"), 9}},
										[]any{alSym("break")},
									},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("!="), alSym("nd"), 0}, []any{alSym("!="), alSym("d"), 0}},
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("nd"), 19},
											[]any{
												alSym("progn"),
												[]any{
													alSym("set!"),
													alSym("w"),
													[]any{alSym("+"), []any{alSym("*"), alSym("w"), 10}, alSym("d")},
												},
												[]any{alSym("set!"), alSym("nd"), []any{alSym("+"), alSym("nd"), 1}},
												[]any{alSym("set!"), alSym("exp_adj"), []any{alSym("-"), alSym("exp_adj"), 1}},
											},
											[]any{alSym("if"), []any{alSym("!="), alSym("d"), 0}, []any{alSym("set!"), alSym("trunc_f"), 1}},
										},
										[]any{alSym("set!"), alSym("exp_adj"), []any{alSym("-"), alSym("exp_adj"), 1}},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("e_val"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1n_scan_dec_exp",
									[]any{alSym("+"), alSym("os"), 16},
									alSym("slen"),
									alSym("i"),
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("q"), alSym("i64"), []any{alSym("+"), alSym("exp_adj"), alSym("e_val")}}},
							[]any{alSym("if"), []any{alSym("=="), alSym("w"), 0}, []any{alSym("ret"), -1}},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("q"), 308},
								[]any{
									alSym("ret"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("neg"), 0},
										[]any{alSym("xor"), 9218868437227405312, -9223372036854775808},
										9218868437227405312,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("q"), -342},
								[]any{
									alSym("ret"),
									[]any{alSym("if"), []any{alSym("!="), alSym("neg"), 0}, -9223372036854775808, 0},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("res"), alSym("i64"), []any{alSym("call"), "rt_el_core", alSym("w"), alSym("q")}}},
								[]any{alSym("if"), []any{alSym("=="), alSym("res"), -1}, []any{alSym("ret"), -1}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("trunc_f"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("res2"),
												alSym("i64"),
												[]any{alSym("call"), "rt_el_core", []any{alSym("+"), alSym("w"), 1}, alSym("q")},
											},
										},
										[]any{alSym("if"), []any{alSym("!="), alSym("res"), alSym("res2")}, []any{alSym("ret"), -1}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("neg"), 0},
									[]any{alSym("set!"), alSym("res"), []any{alSym("xor"), alSym("res"), -9223372036854775808}},
								},
								[]any{alSym("ret"), alSym("res")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_big_bitlen",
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
					[]any{alSym("=="), alSym("tg"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("v"), alSym("i64"), []any{alSym("sar"), alSym("w"), 3}}},
						[]any{alSym("if"), []any{alSym("<="), alSym("v"), 0}, []any{alSym("ret"), 0}},
						[]any{alSym("ret"), []any{alSym("-"), 64, []any{alSym("clz"), alSym("v")}}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), 6}},
						[]any{
							alSym("nl"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 16},
						},
						[]any{alSym("lp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 24}}},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("nl"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("top"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i32"),
											alSym("lp"),
											[]any{alSym("*"), []any{alSym("-"), alSym("nl"), 1}, 4},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("top"), 0},
								[]any{
									alSym("ret"),
									[]any{
										alSym("+"),
										[]any{alSym("shl"), []any{alSym("-"), alSym("nl"), 1}, 5},
										[]any{alSym("-"), 64, []any{alSym("clz"), alSym("top")}},
									},
								},
								[]any{alSym("set!"), alSym("nl"), []any{alSym("-"), alSym("nl"), 1}},
							},
						},
					},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_big_shl",
			[]any{[]any{alSym("x"), alSym("val")}, []any{alSym("shift"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<="), alSym("shift"), 0},
					[]any{alSym("=="), []any{alSym("val->i64"), alSym("x")}, 0},
				},
				[]any{alSym("ret"), alSym("x")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("bx"), alSym("val"), []any{alSym("call"), "rt_to_big", alSym("x")}},
					[]any{alSym("ob0"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bx")}, 6}},
					[]any{
						alSym("nx"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ob0")}, 16},
					},
					[]any{
						alSym("sx"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ob0")}, 8},
					},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("shr"), alSym("shift"), 5}},
					[]any{alSym("bs"), alSym("i64"), []any{alSym("and"), alSym("shift"), 31}},
					[]any{
						alSym("out_n"),
						alSym("i64"),
						[]any{alSym("+"), alSym("nx"), []any{alSym("+"), alSym("ws"), 1}},
					},
					[]any{
						alSym("out"),
						alSym("val"),
						[]any{alSym("call"), "rt_alloc_big", alSym("out_n"), alSym("sx")},
					},
					[]any{
						alSym("lx"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bx")}, 6}, 24},
						},
					},
					[]any{
						alSym("lo"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 6}, 24},
						},
					},
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("carry"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("bs"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("u<"), alSym("i"), alSym("nx")},
						[]any{
							alSym("store"),
							alSym("i32"),
							alSym("lo"),
							[]any{alSym("*"), []any{alSym("+"), alSym("i"), alSym("ws")}, 4},
							[]any{alSym("load"), alSym("i32"), alSym("lx"), []any{alSym("*"), alSym("i"), 4}},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("while"),
							[]any{alSym("u<"), alSym("i"), alSym("nx")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("v"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i32"), alSym("lx"), []any{alSym("*"), alSym("i"), 4}},
										},
									},
									[]any{
										alSym("nv"),
										alSym("i64"),
										[]any{alSym("or"), []any{alSym("shl"), alSym("v"), alSym("bs")}, alSym("carry")},
									},
								},
								[]any{
									alSym("store"),
									alSym("i32"),
									alSym("lo"),
									[]any{alSym("*"), []any{alSym("+"), alSym("i"), alSym("ws")}, 4},
									[]any{alSym("trunc"), alSym("i32"), alSym("nv")},
								},
								[]any{
									alSym("set!"),
									alSym("carry"),
									[]any{alSym("shr"), alSym("v"), []any{alSym("-"), 32, alSym("bs")}},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i32"),
							alSym("lo"),
							[]any{alSym("*"), []any{alSym("+"), alSym("nx"), alSym("ws")}, 4},
							[]any{alSym("trunc"), alSym("i32"), alSym("carry")},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_big_norm", alSym("out")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_big_pow",
			[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("exp"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("acc"), alSym("val"), []any{alSym("i64->val"), 8}},
					[]any{alSym("b"), alSym("val"), []any{alSym("i64->val"), []any{alSym("shl"), alSym("base"), 3}}},
					[]any{alSym("n"), alSym("i64"), alSym("exp")},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("n"), 0},
					[]any{alSym("call-void"), "rt_w1n_sb_charge", 1},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("n"), 1}, 0},
						[]any{alSym("set!"), alSym("acc"), []any{alSym("call"), "rt_mul2", alSym("acc"), alSym("b")}},
					},
					[]any{alSym("set!"), alSym("n"), []any{alSym("shr"), alSym("n"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{alSym("set!"), alSym("b"), []any{alSym("call"), "rt_mul2", alSym("b"), alSym("b")}},
					},
				},
				[]any{alSym("ret"), alSym("acc")},
			},
		},
	}
}

// Wave 1 numeric routines rt_f64_ldexp and rt_w1n_el_core_cold (part 6 of 10 of xa-air-rt-w1n-flt-routines).
// local
func xaAirRtW1nFltPart6() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1n_el_core_cold",
			[]any{[]any{alSym("w0"), alSym("i64")}, []any{alSym("q"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("lz"), alSym("i64"), []any{alSym("clz"), alSym("w0")}},
					[]any{alSym("w"), alSym("i64"), []any{alSym("shl"), alSym("w0"), alSym("lz")}},
					[]any{alSym("exp2_base"), alSym("i64"), 0},
					[]any{alSym("elo"), alSym("i64"), 0},
					[]any{alSym("ehi"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("q"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("k"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("shr"), []any{alSym("*"), alSym("q"), 1217359}, 19}, 1},
							},
						},
						[]any{
							alSym("set!"),
							alSym("exp2_base"),
							[]any{alSym("+"), []any{alSym("-"), []any{alSym("+"), alSym("k"), alSym("q")}, alSym("lz")}, 10},
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("rlo"), alSym("i64")}, []any{alSym("rhi"), alSym("i64")}},
							[]any{alSym("call"), "rt_w1n_ryu_ent_cold", alSym("q"), 0},
							[]any{alSym("set!"), alSym("elo"), alSym("rlo")},
							[]any{alSym("set!"), alSym("ehi"), alSym("rhi")},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ae"), alSym("i64"), []any{alSym("-"), 0, alSym("q")}},
							[]any{
								alSym("k"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("shr"), []any{alSym("*"), alSym("ae"), 1217359}, 19}, 1},
							},
						},
						[]any{
							alSym("set!"),
							alSym("exp2_base"),
							[]any{
								alSym("-"),
								[]any{alSym("-"), []any{alSym("-"), 11, alSym("lz")}, alSym("ae")},
								alSym("k"),
							},
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("rlo"), alSym("i64")}, []any{alSym("rhi"), alSym("i64")}},
							[]any{alSym("call"), "rt_w1n_ryu_ent_cold", alSym("ae"), 1},
							[]any{alSym("set!"), alSym("elo"), alSym("rlo")},
							[]any{alSym("set!"), alSym("ehi"), alSym("rhi")},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("hi_w"),
							alSym("i64"),
							[]any{alSym("or"), []any{alSym("shl"), alSym("ehi"), 3}, []any{alSym("shr"), alSym("elo"), 61}},
						},
						[]any{alSym("lo_w"), alSym("i64"), []any{alSym("shl"), alSym("elo"), 3}},
						[]any{alSym("p0_hi"), alSym("i64"), []any{alSym("umulh"), alSym("w"), alSym("lo_w")}},
						[]any{alSym("p1_lo"), alSym("i64"), []any{alSym("*"), alSym("w"), alSym("hi_w")}},
						[]any{alSym("p1_hi"), alSym("i64"), []any{alSym("umulh"), alSym("w"), alSym("hi_w")}},
						[]any{alSym("mid_sum"), alSym("i64"), []any{alSym("+"), alSym("p1_lo"), alSym("p0_hi")}},
						[]any{
							alSym("carry"),
							alSym("i64"),
							[]any{alSym("select"), []any{alSym("u<"), alSym("mid_sum"), alSym("p1_lo")}, 1, 0},
						},
						[]any{alSym("upper"), alSym("i64"), []any{alSym("+"), alSym("p1_hi"), alSym("carry")}},
						[]any{alSym("u_low9"), alSym("i64"), []any{alSym("and"), alSym("upper"), 511}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("u_low9"), 511},
							[]any{alSym("u>="), alSym("mid_sum"), -16},
						},
						[]any{alSym("ret"), -1},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("u_low9"), 0},
							[]any{alSym("u<"), alSym("mid_sum"), 16},
						},
						[]any{alSym("ret"), -1},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("msb"), alSym("i64"), []any{alSym("shr"), alSym("upper"), 63}},
							[]any{
								alSym("bexp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), alSym("exp2_base"), alSym("msb")}, 1075},
							},
						},
						[]any{alSym("if"), []any{alSym("<="), alSym("bexp"), 0}, []any{alSym("ret"), -1}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("mant"),
									alSym("i64"),
									[]any{alSym("shr"), alSym("upper"), []any{alSym("+"), 9, alSym("msb")}},
								},
								[]any{alSym("half_bit"), alSym("i64"), []any{alSym("and"), alSym("mant"), 1}},
							},
							[]any{
								alSym("set!"),
								alSym("mant"),
								[]any{alSym("shr"), []any{alSym("+"), alSym("mant"), alSym("half_bit")}, 1},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("shr"), alSym("mant"), 53}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("mant"), []any{alSym("shr"), alSym("mant"), 1}},
									[]any{alSym("set!"), alSym("bexp"), []any{alSym("+"), alSym("bexp"), 1}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("bexp"), 2047},
								[]any{alSym("ret"), 9218868437227405312},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("or"),
									[]any{alSym("shl"), alSym("bexp"), 52},
									[]any{alSym("and"), alSym("mant"), 4503599627370495},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_f64_ldexp",
			[]any{[]any{alSym("x_in"), alSym("f64")}, []any{alSym("k_in"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("x"), alSym("f64"), alSym("x_in")},
					[]any{alSym("k"), alSym("i64"), alSym("k_in")},
					[]any{alSym("two64"), alSym("f64"), []any{alSym("bits->f64"), 4895412794951729152}},
					[]any{alSym("two"), alSym("f64"), []any{alSym("bits->f64"), 4611686018427387904}},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">="), alSym("k"), 64},
					[]any{alSym("set!"), alSym("x"), []any{alSym("fdiv"), alSym("x"), alSym("two64")}},
					[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 64}},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">="), alSym("k"), 1},
					[]any{alSym("set!"), alSym("x"), []any{alSym("fdiv"), alSym("x"), alSym("two")}},
					[]any{alSym("set!"), alSym("k"), []any{alSym("-"), alSym("k"), 1}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<="), alSym("k"), -64},
					[]any{alSym("set!"), alSym("x"), []any{alSym("fmul"), alSym("x"), alSym("two64")}},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 64}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<="), alSym("k"), -1},
					[]any{alSym("set!"), alSym("x"), []any{alSym("fmul"), alSym("x"), alSym("two")}},
					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
				},
				[]any{alSym("ret"), alSym("x")},
			},
		},
	}
}

// Wave 1 numeric routines rt_f64_parse_exact (part 7 of 10 of xa-air-rt-w1n-flt-routines).
// local
func xaAirRtW1nFltPart7() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_f64_parse_exact",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("os0"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("os0")}, 8},
					},
					[]any{alSym("sp0"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("os0"), 16}}},
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("neg"), alSym("i64"), 0},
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
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp0"), alSym("i")}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("c"), 32},
								[]any{alSym("=="), alSym("c"), 10},
								[]any{alSym("=="), alSym("c"), 9},
								[]any{alSym("=="), alSym("c"), 13},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							[]any{alSym("break")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("i"), alSym("slen")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("c0"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp0"), alSym("i")}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("c0"), 45},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("neg"), 1},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("c0"), 43},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("sig"), alSym("i64"), 0},
						[]any{alSym("frac_len"), alSym("i64"), 0},
						[]any{alSym("saw_nz"), alSym("i64"), 0},
						[]any{alSym("saw_digit"), alSym("i64"), 0},
						[]any{alSym("sticky_800"), alSym("i64"), 0},
						[]any{alSym("j"), alSym("i64"), alSym("i")},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("j"), alSym("slen")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("d"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp0"), alSym("j")}},
										48,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<"), alSym("d"), 0}, []any{alSym(">"), alSym("d"), 9}},
								[]any{alSym("break")},
							},
							[]any{alSym("set!"), alSym("saw_digit"), 1},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("!="), alSym("saw_nz"), 0}, []any{alSym("!="), alSym("d"), 0}},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("saw_nz"), 1},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("sig"), 800},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("d"), 0},
											[]any{alSym("set!"), alSym("sticky_800"), 1},
										},
									},
									[]any{alSym("set!"), alSym("sig"), []any{alSym("+"), alSym("sig"), 1}},
								},
							},
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("<"), alSym("j"), alSym("slen")},
							[]any{
								alSym("=="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp0"), alSym("j")}},
								46,
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("j"), alSym("slen")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("d"),
											alSym("i64"),
											[]any{
												alSym("-"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp0"), alSym("j")}},
												48,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("<"), alSym("d"), 0}, []any{alSym(">"), alSym("d"), 9}},
										[]any{alSym("break")},
									},
									[]any{alSym("set!"), alSym("saw_digit"), 1},
									[]any{alSym("set!"), alSym("frac_len"), []any{alSym("+"), alSym("frac_len"), 1}},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("!="), alSym("saw_nz"), 0}, []any{alSym("!="), alSym("d"), 0}},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("saw_nz"), 1},
											[]any{
												alSym("if"),
												[]any{alSym(">="), alSym("sig"), 800},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("d"), 0},
													[]any{alSym("set!"), alSym("sticky_800"), 1},
												},
											},
											[]any{alSym("set!"), alSym("sig"), []any{alSym("+"), alSym("sig"), 1}},
										},
									},
									[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("e_val"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_w1n_scan_dec_exp",
									[]any{alSym("+"), alSym("os0"), 16},
									alSym("slen"),
									alSym("j"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("saw_nz"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("z_neg"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("neg"), 0},
												[]any{alSym("!="), alSym("saw_digit"), 0},
											},
											1,
											0,
										},
									},
								},
								[]any{
									alSym("tailcall"),
									"rt_f64_box",
									[]any{
										alSym("bits->f64"),
										[]any{alSym("if"), []any{alSym("!="), alSym("z_neg"), 0}, -9223372036854775808, 0},
									},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("keep_sig"),
									alSym("i64"),
									[]any{alSym("if"), []any{alSym(">"), alSym("sig"), 800}, 801, alSym("sig")},
								},
								[]any{alSym("e"), alSym("i64"), []any{alSym("-"), alSym("e_val"), alSym("frac_len")}},
								[]any{
									alSym("e_adj"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("sig"), 800},
										[]any{alSym("+"), alSym("e"), []any{alSym("-"), alSym("sig"), 801}},
										alSym("e"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym(">="),
									[]any{alSym("+"), []any{alSym("-"), alSym("keep_sig"), 1}, alSym("e_adj")},
									309,
								},
								[]any{
									alSym("tailcall"),
									"rt_f64_box",
									[]any{
										alSym("bits->f64"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("neg"), 0},
											[]any{alSym("xor"), 9218868437227405312, -9223372036854775808},
											9218868437227405312,
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<="), []any{alSym("+"), alSym("keep_sig"), alSym("e_adj")}, -326},
								[]any{
									alSym("tailcall"),
									"rt_f64_box",
									[]any{
										alSym("bits->f64"),
										[]any{alSym("if"), []any{alSym("!="), alSym("neg"), 0}, -9223372036854775808, 0},
									},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("digbuf"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("keep_sig")}},
									[]any{
										alSym("sp"),
										alSym("ptr"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
										},
									},
									[]any{
										alSym("dp"),
										alSym("ptr"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("digbuf")}, 2}, 16},
										},
									},
									[]any{alSym("k"), alSym("i64"), alSym("i")},
									[]any{alSym("wp"), alSym("i64"), 0},
									[]any{alSym("nz2"), alSym("i64"), 0},
									[]any{
										alSym("max_fill"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym(">"), alSym("sig"), 800}, 800, alSym("sig")},
									},
								},
								[]any{
									alSym("while"),
									[]any{
										alSym("and"),
										[]any{alSym("<"), alSym("k"), alSym("slen")},
										[]any{alSym("<"), alSym("wp"), alSym("max_fill")},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("d"),
												alSym("i64"),
												[]any{
													alSym("-"),
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("k")}},
													48,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("or"), []any{alSym("<"), alSym("d"), 0}, []any{alSym(">"), alSym("d"), 9}},
											[]any{alSym("break")},
										},
										[]any{
											alSym("if"),
											[]any{alSym("or"), []any{alSym("!="), alSym("nz2"), 0}, []any{alSym("!="), alSym("d"), 0}},
											[]any{
												alSym("progn"),
												[]any{alSym("set!"), alSym("nz2"), 1},
												[]any{
													alSym("store"),
													alSym("i8"),
													alSym("dp"),
													alSym("wp"),
													[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), alSym("d"), 48}},
												},
												[]any{alSym("set!"), alSym("wp"), []any{alSym("+"), alSym("wp"), 1}},
											},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("<"), alSym("k"), alSym("slen")},
										[]any{
											alSym("=="),
											[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("k")}},
											46,
										},
										[]any{alSym("<"), alSym("wp"), alSym("max_fill")},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
										[]any{
											alSym("while"),
											[]any{
												alSym("and"),
												[]any{alSym("<"), alSym("k"), alSym("slen")},
												[]any{alSym("<"), alSym("wp"), alSym("max_fill")},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("d"),
														alSym("i64"),
														[]any{
															alSym("-"),
															[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("k")}},
															48,
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("or"), []any{alSym("<"), alSym("d"), 0}, []any{alSym(">"), alSym("d"), 9}},
													[]any{alSym("break")},
												},
												[]any{
													alSym("if"),
													[]any{alSym("or"), []any{alSym("!="), alSym("nz2"), 0}, []any{alSym("!="), alSym("d"), 0}},
													[]any{
														alSym("progn"),
														[]any{alSym("set!"), alSym("nz2"), 1},
														[]any{
															alSym("store"),
															alSym("i8"),
															alSym("dp"),
															alSym("wp"),
															[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), alSym("d"), 48}},
														},
														[]any{alSym("set!"), alSym("wp"), []any{alSym("+"), alSym("wp"), 1}},
													},
												},
												[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("sig"), 800},
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("dp"),
										800,
										[]any{
											alSym("trunc"),
											alSym("i8"),
											[]any{alSym("if"), []any{alSym("!="), alSym("sticky_800"), 0}, 49, 48},
										},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("dval"),
											alSym("val"),
											[]any{alSym("call"), "rt_b_string_to_number", alSym("digbuf")},
										},
										[]any{alSym("num"), alSym("val"), alSym("dval")},
										[]any{alSym("den"), alSym("val"), []any{alSym("i64->val"), 8}},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("e_adj"), 0},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("p10"), alSym("val"), []any{alSym("call"), "rt_big_pow", 10, alSym("e_adj")}}},
											[]any{alSym("set!"), alSym("num"), []any{alSym("call"), "rt_mul2", alSym("dval"), alSym("p10")}},
										},
										[]any{
											alSym("set!"),
											alSym("den"),
											[]any{alSym("call"), "rt_big_pow", 10, []any{alSym("-"), 0, alSym("e_adj")}},
										},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("bl_n"), alSym("i64"), []any{alSym("call"), "rt_big_bitlen", alSym("num")}},
											[]any{alSym("bl_d"), alSym("i64"), []any{alSym("call"), "rt_big_bitlen", alSym("den")}},
											[]any{
												alSym("k0"),
												alSym("i64"),
												[]any{alSym("-"), 52, []any{alSym("-"), alSym("bl_n"), alSym("bl_d")}},
											},
											[]any{alSym("nn"), alSym("val"), alSym("num")},
											[]any{alSym("dd"), alSym("val"), alSym("den")},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("k0"), 0},
											[]any{alSym("set!"), alSym("nn"), []any{alSym("call"), "rt_big_shl", alSym("num"), alSym("k0")}},
											[]any{
												alSym("set!"),
												alSym("dd"),
												[]any{alSym("call"), "rt_big_shl", alSym("den"), []any{alSym("-"), 0, alSym("k0")}},
											},
										},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("q0"), alSym("val"), []any{alSym("call"), "rt_div2", alSym("nn"), alSym("dd")}},
												[]any{
													alSym("k1"),
													alSym("i64"),
													[]any{
														alSym("if"),
														[]any{
															alSym("<"),
															[]any{
																alSym("call"),
																"rt_cmp",
																alSym("q0"),
																[]any{alSym("i64->val"), []any{alSym("shl"), 4503599627370496, 3}},
															},
															0,
														},
														[]any{alSym("+"), alSym("k0"), 1},
														alSym("k0"),
													},
												},
												[]any{
													alSym("kf"),
													alSym("i64"),
													[]any{alSym("if"), []any{alSym(">"), alSym("k1"), 1074}, 1074, alSym("k1")},
												},
												[]any{alSym("nn2"), alSym("val"), alSym("num")},
												[]any{alSym("dd2"), alSym("val"), alSym("den")},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">="), alSym("kf"), 0},
												[]any{
													alSym("set!"),
													alSym("nn2"),
													[]any{alSym("call"), "rt_big_shl", alSym("num"), alSym("kf")},
												},
												[]any{
													alSym("set!"),
													alSym("dd2"),
													[]any{alSym("call"), "rt_big_shl", alSym("den"), []any{alSym("-"), 0, alSym("kf")}},
												},
											},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("q"), alSym("val"), []any{alSym("call"), "rt_div2", alSym("nn2"), alSym("dd2")}},
													[]any{alSym("rem"), alSym("val"), []any{alSym("call"), "rt_mod2", alSym("nn2"), alSym("dd2")}},
													[]any{
														alSym("r2"),
														alSym("val"),
														[]any{alSym("call"), "rt_mul2", alSym("rem"), []any{alSym("i64->val"), 16}},
													},
													[]any{alSym("c"), alSym("i64"), []any{alSym("call"), "rt_cmp", alSym("r2"), alSym("dd2")}},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("or"),
														[]any{alSym(">"), alSym("c"), 0},
														[]any{
															alSym("and"),
															[]any{alSym("=="), alSym("c"), 0},
															[]any{alSym("!="), []any{alSym("and"), []any{alSym("call"), "rt_val_to_i64", alSym("q")}, 1}, 0},
														},
													},
													[]any{
														alSym("set!"),
														alSym("q"),
														[]any{alSym("call"), "rt_add2", alSym("q"), []any{alSym("i64->val"), 8}},
													},
												},
												[]any{
													alSym("let*"),
													[]any{
														[]any{alSym("qi"), alSym("i64"), []any{alSym("call"), "rt_val_to_i64", alSym("q")}},
														[]any{alSym("bl_q"), alSym("i64"), []any{alSym("-"), 64, []any{alSym("clz"), alSym("qi")}}},
														[]any{
															alSym("res"),
															alSym("f64"),
															[]any{
																alSym("if"),
																[]any{alSym(">"), []any{alSym("-"), alSym("bl_q"), alSym("kf")}, 1024},
																[]any{alSym("bits->f64"), 9218868437227405312},
																[]any{alSym("call"), "rt_f64_ldexp", []any{alSym("i64->f64"), alSym("qi")}, alSym("kf")},
															},
														},
														[]any{alSym("rbits"), alSym("i64"), []any{alSym("f64->bits"), alSym("res")}},
													},
													[]any{
														alSym("if"),
														[]any{alSym("!="), alSym("neg"), 0},
														[]any{alSym("set!"), alSym("rbits"), []any{alSym("xor"), alSym("rbits"), -9223372036854775808}},
													},
													[]any{alSym("tailcall"), "rt_f64_box", []any{alSym("bits->f64"), alSym("rbits")}},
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

// Returns the optional e/E exponent step of rt_f64_parse_fast_raw, spliced into it: at most four exponent digits, else tailcall general.
// local
func xaAirRtW1nParseFastExpStep() any {
	return []any{
		alSym("if"),
		[]any{alSym("<"), alSym("i"), alSym("slen")},
		[]any{
			alSym("if"),
			[]any{
				alSym("=="),
				[]any{
					alSym("or"),
					[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), alSym("i")}},
					32,
				},
				101,
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("e_neg"), alSym("i64"), 0},
					[]any{alSym("e_val"), alSym("i64"), 0},
					[]any{alSym("e_dig"), alSym("i64"), 0},
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("i"), alSym("slen")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ce1"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), alSym("i")}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ce1"), 45},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("e_neg"), 1},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ce1"), 43},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("slen")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("d"),
								alSym("i64"),
								[]any{
									alSym("-"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), alSym("i")}},
									48,
								},
							},
						},
						[]any{alSym("if"), []any{alSym("u>="), alSym("d"), 10}, []any{alSym("break")}},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("e_dig"), 4},
							[]any{alSym("tailcall"), "rt_w1n_f64_parse_general", alSym("s"), alSym("slen")},
						},
						[]any{
							alSym("set!"),
							alSym("e_val"),
							[]any{alSym("+"), []any{alSym("*"), alSym("e_val"), 10}, alSym("d")},
						},
						[]any{alSym("set!"), alSym("e_dig"), []any{alSym("+"), alSym("e_dig"), 1}},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("e_dig"), 0},
					[]any{alSym("tailcall"), "rt_w1n_f64_parse_general", alSym("s"), alSym("slen")},
					[]any{
						alSym("set!"),
						alSym("exp"),
						[]any{
							alSym("+"),
							alSym("exp"),
							[]any{
								alSym("select"),
								[]any{alSym("!="), alSym("e_neg"), 0},
								[]any{alSym("-"), 0, alSym("e_val")},
								alSym("e_val"),
							},
						},
					},
				},
			},
		},
	}
}

// Wave 1 numeric routines rt_f64_parse_fast_raw (part 8 of 10 of xa-air-rt-w1n-flt-routines).
// local
func xaAirRtW1nFltPart8() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_f64_parse_fast_raw", alList(alList(alSym("s"), alSym("val")), alList(alSym("slen"), alSym("i64"))), alSym("->"), alList(alSym("val")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("if"), alList(alSym("or"), alList(alSym("<="), alSym("slen"), 0), alList(alSym(">"), alSym("slen"), 32)), alList(alSym("tailcall"), "rt_w1n_f64_parse_general", alSym("s"), alSym("slen"))), alList(alSym("let*"), alList(alList(alSym("p"), alSym("ptr"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("val->i64"), alSym("s")), 14))), alList(alSym("first"), alSym("i64"), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i8"), alSym("p"), 0))), alList(alSym("is_d0"), alSym("i64"), alList(alSym("select"), alList(alSym("u<"), alList(alSym("-"), alSym("first"), 48), 10), 1, 0))), alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alSym("is_d0"), 0), alList(alSym("=="), alSym("first"), 45), alList(alSym("=="), alSym("first"), 43)), alList(alSym("let"), alList(alList(alSym("i"), alSym("i64"), alList(alSym("select"), alList(alSym("!="), alSym("is_d0"), 0), 0, 1)), alList(alSym("w"), alSym("i64"), 0), alList(alSym("sig"), alSym("i64"), 0), alList(alSym("saw_digit"), alSym("i64"), 0), alList(alSym("exp"), alSym("i64"), 0), alList(alSym("in_frac"), alSym("i64"), 0)), alList(alSym("if"), alList(alSym("<"), alSym("i"), alSym("slen")), alList(alSym("progn"), alList(alSym("let"), alList(alList(alSym("d0"), alSym("i64"), alList(alSym("-"), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i8"), alSym("p"), alSym("i"))), 48))), alList(alSym("if"), alList(alSym("and"), alList(alSym("u<"), alSym("d0"), 10), alList(alSym("<"), alList(alSym("+"), alSym("i"), 1), alSym("slen")), alList(alSym("=="), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i8"), alSym("p"), alList(alSym("+"), alSym("i"), 1))), 46)), alList(alSym("progn"), alList(alSym("set!"), alSym("saw_digit"), 1), alList(alSym("set!"), alSym("w"), alSym("d0")), alList(alSym("set!"), alSym("sig"), alList(alSym("select"), alList(alSym("!="), alSym("d0"), 0), 1, 0)), alList(alSym("set!"), alSym("i"), alList(alSym("+"), alSym("i"), 2)), alList(alSym("set!"), alSym("in_frac"), 1)), alList(alSym("progn"), alList(alSym("while"), alList(alSym("and"), alList(alSym("<"), alSym("i"), alSym("slen")), alList(alSym("=="), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i8"), alSym("p"), alSym("i"))), 48)), alList(alSym("set!"), alSym("saw_digit"), 1), alList(alSym("set!"), alSym("i"), alList(alSym("+"), alSym("i"), 1))), alList(alSym("while"), alList(alSym("and"), alList(alSym("<="), alList(alSym("+"), alSym("i"), 8), alSym("slen")), alList(alSym("<="), alSym("sig"), 11)), alList(alSym("let"), alList(alList(alSym("v0"), alSym("i64"), alList(alSym("xor"), alList(alSym("load"), alSym("i64"), alSym("p"), alSym("i")), 3472328296227680304))), alList(alSym("if"), alList(alSym("!="), alList(alSym("and"), alList(alSym("or"), alSym("v0"), alList(alSym("+"), alSym("v0"), 434041037028460038)), -1085102592571150096), 0), alList(alSym("break"))), alList(alSym("let*"), alList(alList(alSym("v1"), alSym("i64"), alList(alSym("and"), alList(alSym("shr"), alList(alSym("*"), alSym("v0"), 2561), 8), 71777214294589695)), alList(alSym("v2"), alSym("i64"), alList(alSym("and"), alList(alSym("shr"), alList(alSym("*"), alSym("v1"), 6553601), 16), 281470681808895)), alList(alSym("d8"), alSym("i64"), alList(alSym("shr"), alList(alSym("*"), alSym("v2"), 42949672960001), 32))), alList(alSym("set!"), alSym("saw_digit"), 1), alList(alSym("set!"), alSym("w"), alList(alSym("+"), alList(alSym("*"), alSym("w"), 100000000), alSym("d8"))), alList(alSym("set!"), alSym("sig"), alList(alSym("+"), alSym("sig"), 8)), alList(alSym("set!"), alSym("i"), alList(alSym("+"), alSym("i"), 8))))), alList(alSym("while"), alList(alSym("<"), alSym("i"), alSym("slen")), alList(alSym("let"), alList(alList(alSym("d"), alSym("i64"), alList(alSym("-"), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i8"), alSym("p"), alSym("i"))), 48))), alList(alSym("if"), alList(alSym("u>="), alSym("d"), 10), alList(alSym("break"))), alList(alSym("set!"), alSym("saw_digit"), 1), alList(alSym("if"), alList(alSym(">="), alSym("sig"), 19), alList(alSym("tailcall"), "rt_w1n_f64_parse_general", alSym("s"), alSym("slen"))), alList(alSym("set!"), alSym("w"), alList(alSym("+"), alList(alSym("*"), alSym("w"), 10), alSym("d"))), alList(alSym("set!"), alSym("sig"), alList(alSym("+"), alSym("sig"), 1)), alList(alSym("set!"), alSym("i"), alList(alSym("+"), alSym("i"), 1)))), alList(alSym("if"), alList(alSym("and"), alList(alSym("<"), alSym("i"), alSym("slen")), alList(alSym("=="), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i8"), alSym("p"), alSym("i"))), 46)), alList(alSym("progn"), alList(alSym("set!"), alSym("i"), alList(alSym("+"), alSym("i"), 1)), alList(alSym("set!"), alSym("in_frac"), 1)))))), alList(alSym("if"), alList(alSym("!="), alSym("in_frac"), 0), alList(alSym("let"), alList(alList(alSym("frac_start"), alSym("i64"), alSym("i"))), alList(alSym("if"), alList(alSym("=="), alSym("sig"), 0), alList(alSym("while"), alList(alSym("and"), alList(alSym("<"), alSym("i"), alSym("slen")), alList(alSym("=="), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i8"), alSym("p"), alSym("i"))), 48)), alList(alSym("set!"), alSym("saw_digit"), 1), alList(alSym("set!"), alSym("i"), alList(alSym("+"), alSym("i"), 1)))), alList(alSym("let"), alList(alList(alSym("sig_rem"), alSym("i64"), alList(alSym("-"), 19, alSym("sig")))), alList(alSym("while"), alList(alSym("and"), alList(alSym("<="), alList(alSym("+"), alSym("i"), 8), alSym("slen")), alList(alSym(">="), alSym("sig_rem"), 8)), alList(alSym("let"), alList(alList(alSym("v0"), alSym("i64"), alList(alSym("xor"), alList(alSym("load"), alSym("i64"), alSym("p"), alSym("i")), 3472328296227680304))), alList(alSym("if"), alList(alSym("!="), alList(alSym("and"), alList(alSym("or"), alSym("v0"), alList(alSym("+"), alSym("v0"), 434041037028460038)), -1085102592571150096), 0), alList(alSym("break"))), alList(alSym("let*"), alList(alList(alSym("v1"), alSym("i64"), alList(alSym("and"), alList(alSym("shr"), alList(alSym("*"), alSym("v0"), 2561), 8), 71777214294589695)), alList(alSym("v2"), alSym("i64"), alList(alSym("and"), alList(alSym("shr"), alList(alSym("*"), alSym("v1"), 6553601), 16), 281470681808895)), alList(alSym("d8"), alSym("i64"), alList(alSym("shr"), alList(alSym("*"), alSym("v2"), 42949672960001), 32))), alList(alSym("set!"), alSym("saw_digit"), 1), alList(alSym("set!"), alSym("w"), alList(alSym("+"), alList(alSym("*"), alSym("w"), 100000000), alSym("d8"))), alList(alSym("set!"), alSym("i"), alList(alSym("+"), alSym("i"), 8)), alList(alSym("set!"), alSym("sig_rem"), alList(alSym("-"), alSym("sig_rem"), 8))))), alList(alSym("if"), alList(alSym("and"), alList(alSym("<="), alList(alSym("+"), alSym("i"), 4), alSym("slen")), alList(alSym(">="), alSym("sig_rem"), 4)), alList(alSym("let*"), alList(alList(alSym("ch4"), alSym("i64"), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alSym("p"), alSym("i")))), alList(alSym("mask4"), alSym("i64"), 4042322160), alList(alSym("ascii4"), alSym("i64"), 808464432)), alList(alSym("if"), alList(alSym("=="), alList(alSym("or"), alList(alSym("xor"), alList(alSym("and"), alSym("ch4"), alSym("mask4")), alSym("ascii4")), alList(alSym("xor"), alList(alSym("and"), alList(alSym("+"), alSym("ch4"), 101058054), alSym("mask4")), alSym("ascii4"))), 0), alList(alSym("let*"), alList(alList(alSym("v0"), alSym("i64"), alList(alSym("and"), alSym("ch4"), 252645135)), alList(alSym("v1"), alSym("i64"), alList(alSym("+"), alList(alSym("*"), alList(alSym("and"), alSym("v0"), 16711935), 10), alList(alSym("and"), alList(alSym("shr"), alSym("v0"), 8), 16711935))), alList(alSym("d4"), alSym("i64"), alList(alSym("+"), alList(alSym("*"), alList(alSym("and"), alSym("v1"), 65535), 100), alList(alSym("shr"), alSym("v1"), 16)))), alList(alSym("set!"), alSym("saw_digit"), 1), alList(alSym("set!"), alSym("w"), alList(alSym("+"), alList(alSym("*"), alSym("w"), 10000), alSym("d4"))), alList(alSym("set!"), alSym("i"), alList(alSym("+"), alSym("i"), 4)), alList(alSym("set!"), alSym("sig_rem"), alList(alSym("-"), alSym("sig_rem"), 4)))))), alList(alSym("while"), alList(alSym("<"), alSym("i"), alSym("slen")), alList(alSym("let"), alList(alList(alSym("d"), alSym("i64"), alList(alSym("-"), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i8"), alSym("p"), alSym("i"))), 48))), alList(alSym("if"), alList(alSym("u>="), alSym("d"), 10), alList(alSym("break"))), alList(alSym("set!"), alSym("saw_digit"), 1), alList(alSym("if"), alList(alSym("<="), alSym("sig_rem"), 0), alList(alSym("tailcall"), "rt_w1n_f64_parse_general", alSym("s"), alSym("slen"))), alList(alSym("set!"), alSym("w"), alList(alSym("+"), alList(alSym("*"), alSym("w"), 10), alSym("d"))), alList(alSym("set!"), alSym("i"), alList(alSym("+"), alSym("i"), 1)), alList(alSym("set!"), alSym("sig_rem"), alList(alSym("-"), alSym("sig_rem"), 1)))), alList(alSym("set!"), alSym("exp"), alList(alSym("-"), alSym("frac_start"), alSym("i")))))), alUnquote(xaAirRtW1nParseFastExpStep()), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alSym("i"), alSym("slen")), alList(alSym("!="), alSym("saw_digit"), 0)), alList(alSym("let"), alList(alList(alSym("neg"), alSym("i64"), alList(alSym("select"), alList(alSym("=="), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i8"), alSym("p"), 0)), 45), -9223372036854775808, 0))), alList(alSym("if"), alList(alSym("=="), alSym("w"), 0), alList(alSym("tailcall"), "rt_f64_box", alList(alSym("bits->f64"), alSym("neg")))), alList(alSym("if"), alList(alSym("and"), alList(alSym("u<="), alSym("w"), 9007199254740992), alList(alSym("u<="), alList(alSym("+"), alSym("exp"), 22), 44)), alList(alSym("let"), alList(alList(alSym("f"), alSym("f64"), alList(alSym("i64->f64"), alSym("w")))), alList(alSym("if"), alList(alSym(">"), alSym("exp"), 0), alList(alSym("set!"), alSym("f"), alList(alSym("fmul"), alSym("f"), alList(alSym("loadx"), alSym("f64"), alList(alSym("i64->ptr"), alList(alSym("val->i64"), alList(alSym("data"), "rt_d_f64_pow10"))), alSym("exp"), 8, 0))), alList(alSym("if"), alList(alSym("<"), alSym("exp"), 0), alList(alSym("set!"), alSym("f"), alList(alSym("fdiv"), alSym("f"), alList(alSym("loadx"), alSym("f64"), alList(alSym("i64->ptr"), alList(alSym("val->i64"), alList(alSym("data"), "rt_d_f64_pow10"))), alList(alSym("-"), 0, alSym("exp")), 8, 0))))), alList(alSym("tailcall"), "rt_f64_box", alList(alSym("bits->f64"), alList(alSym("or"), alList(alSym("f64->bits"), alSym("f")), alSym("neg")))))), alList(alSym("if"), alList(alSym("and"), alList(alSym(">="), alSym("exp"), -342), alList(alSym("<="), alSym("exp"), 308)), alList(alSym("tailcall"), "rt_w1n_f64_parse_el", alSym("s"), alSym("w"), alSym("exp"), alSym("neg")))))))))), alList(alSym("tailcall"), "rt_w1n_f64_parse_general", alSym("s"), alSym("slen")))))
}

// Wave 1 numeric routines rt_w1n_f64_parse_general (part 9 of 10 of xa-air-rt-w1n-flt-routines).
// local
func xaAirRtW1nFltPart9() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1n_f64_parse_general",
			[]any{[]any{alSym("s"), alSym("val")}, []any{alSym("slen"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("sp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("val->i64"), alSym("s")}, 14}},
					},
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("neg"), alSym("i64"), 0},
					[]any{alSym("saw_digit"), alSym("i64"), 0},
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
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")}},
							},
						},
						[]any{alSym("if"), []any{alSym(">"), alSym("c"), 32}, []any{alSym("break")}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("c"), 32},
								[]any{alSym("=="), alSym("c"), 10},
								[]any{alSym("=="), alSym("c"), 9},
								[]any{alSym("=="), alSym("c"), 13},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							[]any{alSym("break")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("i"), alSym("slen")},
					[]any{alSym("tailcall"), "rt_f64_box", []any{alSym("bits->f64"), 0}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("c0"),
							alSym("i64"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("c0"), 45},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("neg"), 1},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("c0"), 43},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), []any{alSym("-"), alSym("slen"), alSym("i")}, 3},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("c0n"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u>="), []any{alSym("-"), alSym("c0n"), 48}, 10},
								[]any{alSym("!="), alSym("c0n"), 46},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("c1"), alSym("i64"), []any{alSym("or"), alSym("c0n"), 32}},
									[]any{
										alSym("c2"),
										alSym("i64"),
										[]any{
											alSym("or"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), alSym("sp"), []any{alSym("+"), alSym("i"), 1}},
											},
											32,
										},
									},
									[]any{
										alSym("c3"),
										alSym("i64"),
										[]any{
											alSym("or"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), alSym("sp"), []any{alSym("+"), alSym("i"), 2}},
											},
											32,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("c1"), 110},
										[]any{alSym("=="), alSym("c2"), 97},
										[]any{alSym("=="), alSym("c3"), 110},
									},
									[]any{alSym("tailcall"), "rt_f64_box", []any{alSym("bits->f64"), 9221120237041090560}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("c1"), 105},
										[]any{alSym("=="), alSym("c2"), 110},
										[]any{alSym("=="), alSym("c3"), 102},
									},
									[]any{
										alSym("tailcall"),
										"rt_f64_box",
										[]any{
											alSym("bits->f64"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("neg"), 0},
												[]any{alSym("xor"), 9218868437227405312, -9223372036854775808},
												9218868437227405312,
											},
										},
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("mant"), alSym("i64"), 0},
						[]any{alSym("sig_cnt"), alSym("i64"), 0},
						[]any{alSym("dec_exp"), alSym("i64"), 0},
						[]any{alSym("trunc_f"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("slen")},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("sig_cnt"), 0},
								[]any{alSym("<="), alSym("sig_cnt"), 11},
								[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("slen")},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("v0"),
										alSym("i64"),
										[]any{
											alSym("xor"),
											[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("i")},
											3472328296227680304,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("and"),
											[]any{alSym("or"), alSym("v0"), []any{alSym("+"), alSym("v0"), 434041037028460038}},
											-1085102592571150096,
										},
										0,
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("v1"),
												alSym("i64"),
												[]any{
													alSym("and"),
													[]any{alSym("shr"), []any{alSym("*"), alSym("v0"), 2561}, 8},
													71777214294589695,
												},
											},
											[]any{
												alSym("v2"),
												alSym("i64"),
												[]any{
													alSym("and"),
													[]any{alSym("shr"), []any{alSym("*"), alSym("v1"), 6553601}, 16},
													281470681808895,
												},
											},
											[]any{
												alSym("d8"),
												alSym("i64"),
												[]any{alSym("shr"), []any{alSym("*"), alSym("v2"), 42949672960001}, 32},
											},
										},
										[]any{
											alSym("set!"),
											alSym("mant"),
											[]any{alSym("+"), []any{alSym("*"), alSym("mant"), 100000000}, alSym("d8")},
										},
										[]any{alSym("set!"), alSym("sig_cnt"), []any{alSym("+"), alSym("sig_cnt"), 8}},
										[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
										[]any{alSym("continue")},
									},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("d"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")}},
										48,
									},
								},
							},
							[]any{alSym("if"), []any{alSym("u>="), alSym("d"), 10}, []any{alSym("break")}},
							[]any{alSym("set!"), alSym("saw_digit"), 1},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("!="), alSym("sig_cnt"), 0}, []any{alSym("!="), alSym("d"), 0}},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("sig_cnt"), 19},
									[]any{
										alSym("progn"),
										[]any{
											alSym("set!"),
											alSym("mant"),
											[]any{alSym("+"), []any{alSym("*"), alSym("mant"), 10}, alSym("d")},
										},
										[]any{alSym("set!"), alSym("sig_cnt"), []any{alSym("+"), alSym("sig_cnt"), 1}},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("set!"), alSym("dec_exp"), []any{alSym("+"), alSym("dec_exp"), 1}},
										[]any{alSym("if"), []any{alSym("!="), alSym("d"), 0}, []any{alSym("set!"), alSym("trunc_f"), 1}},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("<"), alSym("i"), alSym("slen")},
							[]any{
								alSym("=="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")}},
								46,
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("slen")},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym(">"), alSym("sig_cnt"), 0},
										[]any{alSym("<="), alSym("sig_cnt"), 11},
										[]any{alSym("<="), []any{alSym("+"), alSym("i"), 8}, alSym("slen")},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("v0"),
												alSym("i64"),
												[]any{
													alSym("xor"),
													[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("i")},
													3472328296227680304,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{
													alSym("and"),
													[]any{alSym("or"), alSym("v0"), []any{alSym("+"), alSym("v0"), 434041037028460038}},
													-1085102592571150096,
												},
												0,
											},
											[]any{
												alSym("let*"),
												[]any{
													[]any{
														alSym("v1"),
														alSym("i64"),
														[]any{
															alSym("and"),
															[]any{alSym("shr"), []any{alSym("*"), alSym("v0"), 2561}, 8},
															71777214294589695,
														},
													},
													[]any{
														alSym("v2"),
														alSym("i64"),
														[]any{
															alSym("and"),
															[]any{alSym("shr"), []any{alSym("*"), alSym("v1"), 6553601}, 16},
															281470681808895,
														},
													},
													[]any{
														alSym("d8"),
														alSym("i64"),
														[]any{alSym("shr"), []any{alSym("*"), alSym("v2"), 42949672960001}, 32},
													},
												},
												[]any{alSym("set!"), alSym("saw_digit"), 1},
												[]any{
													alSym("set!"),
													alSym("mant"),
													[]any{alSym("+"), []any{alSym("*"), alSym("mant"), 100000000}, alSym("d8")},
												},
												[]any{alSym("set!"), alSym("sig_cnt"), []any{alSym("+"), alSym("sig_cnt"), 8}},
												[]any{alSym("set!"), alSym("dec_exp"), []any{alSym("-"), alSym("dec_exp"), 8}},
												[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
												[]any{alSym("continue")},
											},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("d"),
											alSym("i64"),
											[]any{
												alSym("-"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")}},
												48,
											},
										},
									},
									[]any{alSym("if"), []any{alSym("u>="), alSym("d"), 10}, []any{alSym("break")}},
									[]any{alSym("set!"), alSym("saw_digit"), 1},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("!="), alSym("sig_cnt"), 0}, []any{alSym("!="), alSym("d"), 0}},
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("sig_cnt"), 19},
											[]any{
												alSym("progn"),
												[]any{
													alSym("set!"),
													alSym("mant"),
													[]any{alSym("+"), []any{alSym("*"), alSym("mant"), 10}, alSym("d")},
												},
												[]any{alSym("set!"), alSym("sig_cnt"), []any{alSym("+"), alSym("sig_cnt"), 1}},
												[]any{alSym("set!"), alSym("dec_exp"), []any{alSym("-"), alSym("dec_exp"), 1}},
											},
											[]any{alSym("if"), []any{alSym("!="), alSym("d"), 0}, []any{alSym("set!"), alSym("trunc_f"), 1}},
										},
										[]any{alSym("set!"), alSym("dec_exp"), []any{alSym("-"), alSym("dec_exp"), 1}},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("i"), alSym("slen")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ce"),
									alSym("i64"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("ce"), 101}, []any{alSym("=="), alSym("ce"), 69}},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("e_neg"), alSym("i64"), 0}, []any{alSym("e_val"), alSym("i64"), 0}},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("i"), alSym("slen")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("ce1"),
													alSym("i64"),
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")}},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("ce1"), 45},
												[]any{
													alSym("progn"),
													[]any{alSym("set!"), alSym("e_neg"), 1},
													[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("ce1"), 43},
													[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
												},
											},
										},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("i"), alSym("slen")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("d"),
													alSym("i64"),
													[]any{
														alSym("-"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("i")}},
														48,
													},
												},
											},
											[]any{alSym("if"), []any{alSym("u>="), alSym("d"), 10}, []any{alSym("break")}},
											[]any{
												alSym("if"),
												[]any{alSym("<="), alSym("e_val"), 100000000000000},
												[]any{
													alSym("set!"),
													alSym("e_val"),
													[]any{alSym("+"), []any{alSym("*"), alSym("e_val"), 10}, alSym("d")},
												},
											},
											[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("e_neg"), 0},
										[]any{alSym("set!"), alSym("e_val"), []any{alSym("-"), 0, alSym("e_val")}},
									},
									[]any{alSym("set!"), alSym("dec_exp"), []any{alSym("+"), alSym("dec_exp"), alSym("e_val")}},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("mant"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("z_neg"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("neg"), 0},
											[]any{alSym("!="), alSym("saw_digit"), 0},
										},
										1,
										0,
									},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_f64_box",
								[]any{
									alSym("bits->f64"),
									[]any{alSym("if"), []any{alSym("!="), alSym("z_neg"), 0}, -9223372036854775808, 0},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("<="), alSym("sig_cnt"), 15},
							[]any{alSym("<="), alSym("dec_exp"), 22},
							[]any{alSym(">="), alSym("dec_exp"), -22},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("f"), alSym("f64"), []any{alSym("i64->f64"), alSym("mant")}}},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("dec_exp"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("p"),
											alSym("f64"),
											[]any{
												alSym("loadx"),
												alSym("f64"),
												[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_f64_pow10"}}},
												alSym("dec_exp"),
												8,
												0,
											},
										},
									},
									[]any{alSym("set!"), alSym("f"), []any{alSym("fmul"), alSym("f"), alSym("p")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("dec_exp"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("p"),
												alSym("f64"),
												[]any{
													alSym("loadx"),
													alSym("f64"),
													[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_f64_pow10"}}},
													[]any{alSym("-"), 0, alSym("dec_exp")},
													8,
													0,
												},
											},
										},
										[]any{alSym("set!"), alSym("f"), []any{alSym("fdiv"), alSym("f"), alSym("p")}},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("fb"), alSym("i64"), []any{alSym("f64->bits"), alSym("f")}}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("neg"), 0},
									[]any{alSym("set!"), alSym("fb"), []any{alSym("xor"), alSym("fb"), -9223372036854775808}},
								},
								[]any{alSym("tailcall"), "rt_f64_box", []any{alSym("bits->f64"), alSym("fb")}},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("dec_exp"), 308},
						[]any{
							alSym("tailcall"),
							"rt_f64_box",
							[]any{
								alSym("bits->f64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("neg"), 0},
									[]any{alSym("xor"), 9218868437227405312, -9223372036854775808},
									9218868437227405312,
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("dec_exp"), -342},
						[]any{
							alSym("tailcall"),
							"rt_f64_box",
							[]any{
								alSym("bits->f64"),
								[]any{alSym("if"), []any{alSym("!="), alSym("neg"), 0}, -9223372036854775808, 0},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("res"),
								alSym("i64"),
								[]any{alSym("call"), "rt_el_core", alSym("mant"), alSym("dec_exp")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("res"), -1},
							[]any{alSym("tailcall"), "rt_f64_parse_exact", alSym("s")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("trunc_f"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("res2"),
										alSym("i64"),
										[]any{alSym("call"), "rt_el_core", []any{alSym("+"), alSym("mant"), 1}, alSym("dec_exp")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("res"), alSym("res2")},
									[]any{alSym("tailcall"), "rt_f64_parse_exact", alSym("s")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("neg"), 0},
							[]any{alSym("set!"), alSym("res"), []any{alSym("xor"), alSym("res"), -9223372036854775808}},
						},
						[]any{alSym("tailcall"), "rt_f64_box", []any{alSym("bits->f64"), alSym("res")}},
					},
				},
			},
		},
	}
}

// Wave 1 numeric routines rt_w1n_f64_parse_sb through rt_vref_i64s (part 10 of 10 of xa-air-rt-w1n-flt-routines).
// local
func xaAirRtW1nFltPart10() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1n_f64_parse_el",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("exp"), alSym("i64")},
				[]any{alSym("neg"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("res"), alSym("i64"), []any{alSym("call"), "rt_el_core", alSym("w"), alSym("exp")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("res"), -1},
					[]any{alSym("tailcall"), "rt_f64_parse_exact", alSym("s")},
				},
				[]any{
					alSym("tailcall"),
					"rt_f64_box",
					[]any{alSym("bits->f64"), []any{alSym("or"), alSym("res"), alSym("neg")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_f64_parse_sb",
			[]any{[]any{alSym("s"), alSym("val")}, []any{alSym("slen"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("call-void"),
				"rt_w1n_sb_charge",
				[]any{alSym("+"), []any{alSym("shr"), alSym("slen"), 4}, 1},
			},
			[]any{alSym("tailcall"), "rt_f64_parse_fast_raw", alSym("s"), alSym("slen")},
		},
		[]any{
			alSym("routine"),
			"rt_f64_parse_str",
			[]any{[]any{alSym("s"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("s")}},
							6,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("tailcall"), "rt_w1n_f64_parse_sb", alSym("s"), alSym("slen")},
				},
				[]any{alSym("tailcall"), "rt_f64_parse_fast_raw", alSym("s"), alSym("slen")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_vref_f64s",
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
					[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 5},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("hdr"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 5}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 248}, 120},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 8}, 3},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("i"), 0},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<"), alSym("i"), 0}, []any{alSym(">="), alSym("i"), alSym("n")}},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("i"), 0},
							[]any{
								alSym("ret"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 5}},
									8,
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("f"),
									alSym("f64"),
									[]any{
										alSym("load"),
										alSym("f64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 5}},
										[]any{alSym("+"), 8, []any{alSym("*"), alSym("i"), 8}},
									},
								},
							},
							[]any{alSym("tailcall"), "rt_f64_box", alSym("f")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_vref_i64s",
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
					[]any{alSym("!="), []any{alSym("and"), alSym("wi"), 7}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_num"},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("ws"), 7}, 5},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), []any{nil}}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("hdr"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 5}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("hdr"), 248}, 152},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_err_type"}, []any{alSym("ret"), []any{nil}}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 8}, 3},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("i"), 0},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), alSym("n")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<"), alSym("i"), 0}, []any{alSym(">="), alSym("i"), alSym("n")}},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), []any{nil}}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("i"), 0},
							[]any{
								alSym("ret"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 5}},
									8,
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("v"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ws"), 5}},
										[]any{alSym("+"), 8, []any{alSym("*"), alSym("i"), 8}},
									},
								},
							},
							[]any{alSym("tailcall"), "rt_i64_to_val", alSym("v")},
						},
					},
				},
			},
		},
	}
}

// Wave 1 IEEE-754 bit casts, both pure: `f64->bits` returns the unsigned 64-bit pattern of an f64 exactly (a fixnum
// below 2^60, else a two-limb BigInt) and `bits->f64` takes any exact integer in [0, 2^64 - 1] back to the f64 with that
// pattern, so every pattern (signed zeros, subnormals, infinities, NaN payloads) round-trips bit for bit.
// local
func xaAirRtW1nBitsRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_f64_to_bits",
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
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_f64", alSym("w")},
						[]any{alSym("ret"), []any{nil}},
					},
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
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
								0,
							},
							248,
						},
						216,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_err_not_f64", alSym("w")},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("u"),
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
						alSym("if"),
						[]any{alSym("=="), []any{alSym("shr"), alSym("u"), 60}, 0},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("u"), 3}}},
					},
					[]any{alSym("tailcall"), "rt_w1d_alloc_big2", 1, alSym("u")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_bits_to_f64",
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
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("w"), 0},
							[]any{alSym("tailcall"), "rt_w1n_err_bits_f64"},
						},
						[]any{
							alSym("tailcall"),
							"rt_f64_box",
							[]any{alSym("bits->f64"), []any{alSym("sar"), alSym("w"), 3}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tg"), 6},
					[]any{alSym("tailcall"), "rt_w1n_bits_f64_big", alSym("x")},
				},
				[]any{alSym("call-void"), "rt_err_not_num"},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_bits_f64_big",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("x")}, 6}},
					[]any{
						alSym("sign"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
					},
					[]any{
						alSym("nl"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 16},
					},
					[]any{alSym("lp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj"), 24}}},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("nl"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i32"),
									alSym("lp"),
									[]any{alSym("*"), []any{alSym("-"), alSym("nl"), 1}, 4},
								},
							},
							0,
						},
						[]any{alSym("break")},
						[]any{alSym("set!"), alSym("nl"), []any{alSym("-"), alSym("nl"), 1}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("nl"), 2},
					[]any{alSym("tailcall"), "rt_w1n_err_bits_f64"},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("sign"), 0},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("nl"), 0},
						[]any{alSym("tailcall"), "rt_w1n_err_bits_f64"},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("lo"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("nl"), 1},
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("lp"), 0}},
								0,
							},
						},
						[]any{
							alSym("hi"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("nl"), 2},
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("lp"), 4}},
								0,
							},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_f64_box",
						[]any{alSym("bits->f64"), []any{alSym("or"), alSym("lo"), []any{alSym("shl"), alSym("hi"), 32}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_err_bits_f64",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_msg_bits_f64"}},
			[]any{alSym("ret"), []any{nil}},
		},
	}
}

// Build the integer accumulator helpers for a single round-to-nearest-even FMA.
// local
func xaAirRtW1nFmxAccRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_fmx_src_word",
			[]any{
				[]any{alSym("lo"), alSym("i64")},
				[]any{alSym("hi"), alSym("i64")},
				[]any{alSym("i"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("i"), 0},
					alSym("lo"),
					[]any{alSym("if"), []any{alSym("=="), alSym("i"), 1}, alSym("hi"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fmx_align",
			[]any{
				[]any{alSym("dst"), alSym("ptr")},
				[]any{alSym("lo"), alSym("i64")},
				[]any{alSym("hi"), alSym("i64")},
				[]any{alSym("shift"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("words"), alSym("i64"), []any{alSym("sar"), alSym("shift"), 6}},
					[]any{alSym("bits"), alSym("i64"), []any{alSym("and"), alSym("shift"), 63}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 3},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("k"), alSym("i64"), []any{alSym("-"), alSym("i"), alSym("words")}},
							[]any{
								alSym("here"),
								alSym("i64"),
								[]any{
									alSym("shl"),
									[]any{alSym("call"), "rt_fmx_src_word", alSym("lo"), alSym("hi"), alSym("k")},
									alSym("bits"),
								},
							},
							[]any{
								alSym("prev"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("bits"), 0},
									0,
									[]any{
										alSym("shr"),
										[]any{
											alSym("call"),
											"rt_fmx_src_word",
											alSym("lo"),
											alSym("hi"),
											[]any{alSym("-"), alSym("k"), 1},
										},
										[]any{alSym("-"), 64, alSym("bits")},
									},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("dst"),
							[]any{alSym("shl"), alSym("i"), 3},
							[]any{alSym("or"), alSym("here"), alSym("prev")},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("shift"), 0},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("d"), alSym("i64"), []any{alSym("-"), 0, alSym("shift")}},
						[]any{
							alSym("lost"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("d"), 128},
								[]any{alSym("or"), alSym("lo"), alSym("hi")},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("d"), 64},
									[]any{
										alSym("or"),
										alSym("lo"),
										[]any{alSym("shl"), alSym("hi"), []any{alSym("-"), 128, alSym("d")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("d"), 64},
										alSym("lo"),
										[]any{alSym("shl"), alSym("lo"), []any{alSym("-"), 64, alSym("d")}},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("lost"), 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("dst"),
							0,
							[]any{alSym("or"), []any{alSym("load"), alSym("i64"), alSym("dst"), 0}, 1},
						},
					},
				},
			},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_fmx_combine",
			[]any{
				[]any{alSym("x"), alSym("ptr")},
				[]any{alSym("y"), alSym("ptr")},
				[]any{alSym("sub"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("i"), alSym("i64"), 0}, []any{alSym("carry"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 24},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("a"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("x"), alSym("i")}},
							[]any{alSym("b"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("y"), alSym("i")}},
							[]any{
								alSym("mid"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sub"), 0},
									[]any{alSym("+"), alSym("a"), alSym("b")},
									[]any{alSym("-"), alSym("a"), alSym("b")},
								},
							},
							[]any{
								alSym("out"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sub"), 0},
									[]any{alSym("+"), alSym("mid"), alSym("carry")},
									[]any{alSym("-"), alSym("mid"), alSym("carry")},
								},
							},
							[]any{
								alSym("wrap"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("sub"), 0},
									[]any{
										alSym("select"),
										[]any{
											alSym("or"),
											[]any{alSym("u<"), alSym("mid"), alSym("a")},
											[]any{alSym("u<"), alSym("out"), alSym("mid")},
										},
										1,
										0,
									},
									[]any{
										alSym("select"),
										[]any{
											alSym("or"),
											[]any{alSym("u<"), alSym("a"), alSym("b")},
											[]any{alSym("u<"), alSym("mid"), alSym("carry")},
										},
										1,
										0,
									},
								},
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("x"), alSym("i"), alSym("out")},
						[]any{alSym("set!"), alSym("carry"), alSym("wrap")},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
					},
				},
			},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_fmx_round",
			[]any{
				[]any{alSym("x"), alSym("ptr")},
				[]any{alSym("top_exp"), alSym("i64")},
				[]any{alSym("frac"), alSym("i64")},
				[]any{alSym("bias"), alSym("i64")},
				[]any{alSym("sign"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("lo"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("x"), 0}},
					[]any{alSym("mid"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("x"), 8}},
					[]any{alSym("hi"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("x"), 16}},
					[]any{
						alSym("lead"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("hi"), 0},
							[]any{alSym("-"), 191, []any{alSym("clz"), alSym("hi")}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("mid"), 0},
								[]any{alSym("-"), 127, []any{alSym("clz"), alSym("mid")}},
								[]any{alSym("-"), 63, []any{alSym("clz"), alSym("lo")}},
							},
						},
					},
					[]any{
						alSym("exp"),
						alSym("i64"),
						[]any{alSym("+"), alSym("top_exp"), []any{alSym("-"), alSym("lead"), 190}},
					},
					[]any{alSym("emin"), alSym("i64"), []any{alSym("-"), 1, alSym("bias")}},
					[]any{
						alSym("e"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("<"), alSym("exp"), alSym("emin")}, alSym("emin"), alSym("exp")},
					},
					[]any{
						alSym("shift"),
						alSym("i64"),
						[]any{
							alSym("-"),
							[]any{alSym("+"), 190, []any{alSym("-"), alSym("e"), alSym("top_exp")}},
							alSym("frac"),
						},
					},
					[]any{alSym("hidden"), alSym("i64"), []any{alSym("shl"), 1, alSym("frac")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("exp"), alSym("bias")},
					[]any{
						alSym("ret"),
						[]any{
							alSym("or"),
							alSym("sign"),
							[]any{alSym("shl"), []any{alSym("+"), []any{alSym("*"), alSym("bias"), 2}, 1}, alSym("frac")},
						},
					},
				},
				[]any{alSym("if"), []any{alSym(">"), alSym("shift"), 192}, []any{alSym("ret"), alSym("sign")}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("gidx"), alSym("i64"), []any{alSym("-"), alSym("shift"), 1}},
						[]any{alSym("word"), alSym("i64"), []any{alSym("sar"), alSym("gidx"), 6}},
						[]any{alSym("k"), alSym("i64"), []any{alSym("and"), alSym("gidx"), 63}},
						[]any{
							alSym("cur"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), alSym("x"), []any{alSym("shl"), alSym("word"), 3}},
						},
						[]any{
							alSym("above"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("word"), 2},
								[]any{
									alSym("load"),
									alSym("i64"),
									alSym("x"),
									[]any{alSym("shl"), []any{alSym("+"), alSym("word"), 1}, 3},
								},
								0,
							},
						},
						[]any{
							alSym("q"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("k"), 63},
								alSym("above"),
								[]any{
									alSym("or"),
									[]any{alSym("shr"), alSym("cur"), []any{alSym("+"), alSym("k"), 1}},
									[]any{alSym("shl"), alSym("above"), []any{alSym("-"), 63, alSym("k")}},
								},
							},
						},
						[]any{
							alSym("guard"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("shr"), alSym("cur"), alSym("k")}, 1},
						},
						[]any{
							alSym("sticky"),
							alSym("i64"),
							[]any{
								alSym("or"),
								[]any{alSym("and"), alSym("cur"), []any{alSym("-"), []any{alSym("shl"), 1, alSym("k")}, 1}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("word"), 2},
									[]any{alSym("or"), alSym("lo"), alSym("mid")},
									[]any{alSym("if"), []any{alSym("=="), alSym("word"), 1}, alSym("lo"), 0},
								},
							},
						},
						[]any{
							alSym("r"),
							alSym("i64"),
							[]any{
								alSym("+"),
								alSym("q"),
								[]any{
									alSym("and"),
									alSym("guard"),
									[]any{
										alSym("select"),
										[]any{
											alSym("or"),
											[]any{alSym("!="), alSym("sticky"), 0},
											[]any{alSym("!="), []any{alSym("and"), alSym("q"), 1}, 0},
										},
										1,
										0,
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>="), alSym("r"), []any{alSym("shl"), alSym("hidden"), 1}},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("r"), []any{alSym("shr"), alSym("r"), 1}},
							[]any{alSym("set!"), alSym("e"), []any{alSym("+"), alSym("e"), 1}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("e"), alSym("bias")},
						[]any{
							alSym("ret"),
							[]any{
								alSym("or"),
								alSym("sign"),
								[]any{alSym("shl"), []any{alSym("+"), []any{alSym("*"), alSym("bias"), 2}, 1}, alSym("frac")},
							},
						},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("or"),
							alSym("sign"),
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("r"), alSym("hidden")},
								alSym("r"),
								[]any{
									alSym("or"),
									[]any{alSym("shl"), []any{alSym("+"), alSym("e"), alSym("bias")}, alSym("frac")},
									[]any{alSym("and"), alSym("r"), []any{alSym("-"), alSym("hidden"), 1}},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Build the binary32/binary64 core, handling special values before changing a product sign.
// local
func xaAirRtW1nFmxCoreRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_fmx_nan",
			[]any{
				[]any{alSym("a"), alSym("i64")},
				[]any{alSym("b"), alSym("i64")},
				[]any{alSym("c"), alSym("i64")},
				[]any{alSym("inf"), alSym("i64")},
				[]any{alSym("quiet"), alSym("i64")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("mode"), 2},
				[]any{alSym("ret"), []any{alSym("or"), alSym("inf"), alSym("quiet")}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sign"),
						alSym("i64"),
						[]any{alSym("+"), alSym("inf"), []any{alSym("shl"), alSym("quiet"), 1}},
					},
					[]any{alSym("abs"), alSym("i64"), []any{alSym("-"), alSym("sign"), 1}},
					[]any{alSym("aa"), alSym("i64"), []any{alSym("and"), alSym("a"), alSym("abs")}},
					[]any{alSym("bb"), alSym("i64"), []any{alSym("and"), alSym("b"), alSym("abs")}},
					[]any{alSym("cc"), alSym("i64"), []any{alSym("and"), alSym("c"), alSym("abs")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("mode"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("aa"), alSym("inf")},
							[]any{alSym("ret"), []any{alSym("or"), alSym("a"), alSym("quiet")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("bb"), alSym("inf")},
							[]any{alSym("ret"), []any{alSym("or"), alSym("b"), alSym("quiet")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("cc"), alSym("inf")},
							[]any{alSym("ret"), []any{alSym("or"), alSym("c"), alSym("quiet")}},
						},
						[]any{
							alSym("ret"),
							[]any{alSym("or"), alSym("sign"), []any{alSym("or"), alSym("inf"), alSym("quiet")}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("u>"), alSym("cc"), alSym("inf")},
						[]any{alSym("=="), []any{alSym("and"), alSym("c"), alSym("quiet")}, 0},
					},
					[]any{alSym("ret"), []any{alSym("or"), alSym("c"), alSym("quiet")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("u>"), alSym("aa"), alSym("inf")},
						[]any{alSym("=="), []any{alSym("and"), alSym("a"), alSym("quiet")}, 0},
					},
					[]any{alSym("ret"), []any{alSym("or"), alSym("a"), alSym("quiet")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("u>"), alSym("bb"), alSym("inf")},
						[]any{alSym("=="), []any{alSym("and"), alSym("b"), alSym("quiet")}, 0},
					},
					[]any{alSym("ret"), []any{alSym("or"), alSym("b"), alSym("quiet")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("aa"), alSym("inf")},
							[]any{alSym("=="), alSym("bb"), 0},
						},
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("aa"), 0},
							[]any{alSym("=="), alSym("bb"), alSym("inf")},
						},
					},
					[]any{alSym("ret"), []any{alSym("or"), alSym("inf"), alSym("quiet")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("cc"), alSym("inf")},
					[]any{alSym("ret"), alSym("c")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("aa"), alSym("inf")},
					[]any{alSym("ret"), alSym("a")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("bb"), alSym("inf")},
					[]any{alSym("ret"), alSym("b")},
				},
				[]any{alSym("ret"), []any{alSym("or"), alSym("inf"), alSym("quiet")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fmx_soft_core",
			[]any{
				[]any{alSym("a"), alSym("i64")},
				[]any{alSym("b"), alSym("i64")},
				[]any{alSym("c"), alSym("i64")},
				[]any{alSym("frac"), alSym("i64")},
				[]any{alSym("neg"), alSym("i64")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("bias"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("frac"), 52}, 1023, 127},
					},
					[]any{alSym("expmask"), alSym("i64"), []any{alSym("+"), []any{alSym("*"), alSym("bias"), 2}, 1}},
					[]any{alSym("one"), alSym("i64"), []any{alSym("shl"), 1, alSym("frac")}},
					[]any{alSym("fm"), alSym("i64"), []any{alSym("-"), alSym("one"), 1}},
					[]any{alSym("inf"), alSym("i64"), []any{alSym("shl"), alSym("expmask"), alSym("frac")}},
					[]any{alSym("signbit"), alSym("i64"), []any{alSym("+"), alSym("inf"), alSym("one")}},
					[]any{
						alSym("aa"),
						alSym("i64"),
						[]any{alSym("and"), alSym("a"), []any{alSym("-"), alSym("signbit"), 1}},
					},
					[]any{
						alSym("bb"),
						alSym("i64"),
						[]any{alSym("and"), alSym("b"), []any{alSym("-"), alSym("signbit"), 1}},
					},
					[]any{
						alSym("cc"),
						alSym("i64"),
						[]any{alSym("and"), alSym("c"), []any{alSym("-"), alSym("signbit"), 1}},
					},
					[]any{
						alSym("ps"),
						alSym("i64"),
						[]any{
							alSym("xor"),
							[]any{alSym("and"), []any{alSym("xor"), alSym("a"), alSym("b")}, alSym("signbit")},
							[]any{alSym("if"), []any{alSym("=="), alSym("neg"), 0}, 0, alSym("signbit")},
						},
					},
					[]any{alSym("cs"), alSym("i64"), []any{alSym("and"), alSym("c"), alSym("signbit")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("u>"), alSym("aa"), alSym("inf")},
						[]any{alSym("u>"), alSym("bb"), alSym("inf")},
						[]any{alSym("u>"), alSym("cc"), alSym("inf")},
					},
					[]any{
						alSym("tailcall"),
						"rt_fmx_nan",
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("=="), alSym("mode"), 1}, []any{alSym("!="), alSym("neg"), 0}},
							[]any{alSym("xor"), alSym("a"), alSym("signbit")},
							alSym("a"),
						},
						alSym("b"),
						alSym("c"),
						alSym("inf"),
						[]any{alSym("shr"), alSym("one"), 1},
						alSym("mode"),
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("aa"), alSym("inf")},
						[]any{alSym("=="), alSym("bb"), alSym("inf")},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("aa"), 0},
								[]any{alSym("=="), alSym("bb"), 0},
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("cc"), alSym("inf")},
									[]any{alSym("!="), alSym("ps"), alSym("cs")},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_fmx_nan",
								alSym("a"),
								alSym("b"),
								alSym("c"),
								alSym("inf"),
								[]any{alSym("shr"), alSym("one"), 1},
								alSym("mode"),
							},
						},
						[]any{alSym("ret"), []any{alSym("or"), alSym("ps"), alSym("inf")}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("cc"), alSym("inf")},
					[]any{alSym("ret"), alSym("c")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("aa"), 0}, []any{alSym("=="), alSym("bb"), 0}},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("cc"), 0},
							[]any{alSym("and"), alSym("ps"), alSym("cs")},
							alSym("c"),
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ae"), alSym("i64"), []any{alSym("shr"), alSym("aa"), alSym("frac")}},
						[]any{alSym("be"), alSym("i64"), []any{alSym("shr"), alSym("bb"), alSym("frac")}},
						[]any{alSym("ce"), alSym("i64"), []any{alSym("shr"), alSym("cc"), alSym("frac")}},
						[]any{
							alSym("as"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ae"), 0},
								alSym("aa"),
								[]any{alSym("or"), alSym("one"), []any{alSym("and"), alSym("aa"), alSym("fm")}},
							},
						},
						[]any{
							alSym("bs"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("be"), 0},
								alSym("bb"),
								[]any{alSym("or"), alSym("one"), []any{alSym("and"), alSym("bb"), alSym("fm")}},
							},
						},
						[]any{
							alSym("cm"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ce"), 0},
								alSym("cc"),
								[]any{alSym("or"), alSym("one"), []any{alSym("and"), alSym("cc"), alSym("fm")}},
							},
						},
						[]any{alSym("plo"), alSym("i64"), []any{alSym("*"), alSym("as"), alSym("bs")}},
						[]any{
							alSym("phi"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("frac"), 52},
								[]any{alSym("umulh"), alSym("as"), alSym("bs")},
								0,
							},
						},
						[]any{
							alSym("pbit"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("phi"), 0},
								[]any{alSym("-"), 63, []any{alSym("clz"), alSym("plo")}},
								[]any{alSym("-"), 127, []any{alSym("clz"), alSym("phi")}},
							},
						},
						[]any{
							alSym("cbit"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("cm"), 0},
								0,
								[]any{alSym("-"), 63, []any{alSym("clz"), alSym("cm")}},
							},
						},
						[]any{
							alSym("pe"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{
									alSym("+"),
									[]any{alSym("if"), []any{alSym("=="), alSym("ae"), 0}, 1, alSym("ae")},
									[]any{alSym("if"), []any{alSym("=="), alSym("be"), 0}, 1, alSym("be")},
								},
								[]any{alSym("*"), 2, []any{alSym("+"), alSym("bias"), alSym("frac")}},
							},
						},
						[]any{
							alSym("qe"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{alSym("if"), []any{alSym("=="), alSym("ce"), 0}, 1, alSym("ce")},
								[]any{alSym("+"), alSym("bias"), alSym("frac")},
							},
						},
						[]any{alSym("pt"), alSym("i64"), []any{alSym("+"), alSym("pe"), alSym("pbit")}},
						[]any{alSym("ct"), alSym("i64"), []any{alSym("+"), alSym("qe"), alSym("cbit")}},
						[]any{
							alSym("top_exp"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("cm"), 0},
									[]any{alSym(">="), alSym("pt"), alSym("ct")},
								},
								alSym("pt"),
								alSym("ct"),
							},
						},
						[]any{alSym("x"), alSym("ptr"), []any{alSym("alloca"), 24}},
						[]any{alSym("y"), alSym("ptr"), []any{alSym("alloca"), 24}},
					},
					[]any{
						alSym("call-void"),
						"rt_fmx_align",
						alSym("x"),
						alSym("plo"),
						alSym("phi"),
						[]any{alSym("+"), 190, []any{alSym("-"), alSym("pe"), alSym("top_exp")}},
					},
					[]any{
						alSym("call-void"),
						"rt_fmx_align",
						alSym("y"),
						alSym("cm"),
						0,
						[]any{alSym("+"), 190, []any{alSym("-"), alSym("qe"), alSym("top_exp")}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("xh"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("x"), 16}},
							[]any{alSym("yh"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("y"), 16}},
							[]any{alSym("xm"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("x"), 8}},
							[]any{alSym("ym"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("y"), 8}},
							[]any{alSym("xl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("x"), 0}},
							[]any{alSym("yl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("y"), 0}},
							[]any{
								alSym("other"),
								alSym("i64"),
								[]any{alSym("select"), []any{alSym("!="), alSym("ps"), alSym("cs")}, 1, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("other"), 0},
								[]any{alSym("=="), alSym("xh"), alSym("yh")},
								[]any{alSym("=="), alSym("xm"), alSym("ym")},
								[]any{alSym("=="), alSym("xl"), alSym("yl")},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("other"), 0},
								[]any{
									alSym("or"),
									[]any{alSym("u<"), alSym("xh"), alSym("yh")},
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("xh"), alSym("yh")},
										[]any{
											alSym("or"),
											[]any{alSym("u<"), alSym("xm"), alSym("ym")},
											[]any{
												alSym("and"),
												[]any{alSym("=="), alSym("xm"), alSym("ym")},
												[]any{alSym("u<"), alSym("xl"), alSym("yl")},
											},
										},
									},
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fmx_combine", alSym("y"), alSym("x"), 1},
								[]any{
									alSym("ret"),
									[]any{
										alSym("call"),
										"rt_fmx_round",
										alSym("y"),
										alSym("top_exp"),
										alSym("frac"),
										alSym("bias"),
										alSym("cs"),
									},
								},
							},
						},
						[]any{alSym("call-void"), "rt_fmx_combine", alSym("x"), alSym("y"), alSym("other")},
						[]any{
							alSym("ret"),
							[]any{
								alSym("call"),
								"rt_fmx_round",
								alSym("x"),
								alSym("top_exp"),
								alSym("frac"),
								alSym("bias"),
								alSym("ps"),
							},
						},
					},
				},
			},
		},
	}
}

// Build an ABI adapter that only bitcasts FP operands before entering the integer core.
// local
func xaAirRtW1nFmxScalar(name any, ty any, frac any, neg any, fromBits any, toBits any) any {
	a := []any{toBits, alSym("a")}
	b := []any{toBits, alSym("b")}
	c := []any{toBits, alSym("c")}
	aa := func() any { if alEq(ty, alSym("f32")) { return []any{alSym("zext"), alSym("i64"), a} }; return a }()
	bb := func() any { if alEq(ty, alSym("f32")) { return []any{alSym("zext"), alSym("i64"), b} }; return b }()
	cc := func() any { if alEq(ty, alSym("f32")) { return []any{alSym("zext"), alSym("i64"), c} }; return c }()
	return []any{
		alSym("routine"),
		name,
		[]any{[]any{alSym("a"), ty}, []any{alSym("b"), ty}, []any{alSym("c"), ty}},
		alSym("->"),
		[]any{ty},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("impl"),
			[]any{alSym("x86-64"), xaAirRtW1nFmxRet(ty, fromBits, aa, bb, cc, frac, neg, 0)},
			[]any{alSym("wasm32"), xaAirRtW1nFmxRet(ty, fromBits, aa, bb, cc, frac, neg, 2)},
			[]any{alSym("portable"), xaAirRtW1nFmxRet(ty, fromBits, aa, bb, cc, frac, neg, 1)},
		},
	}
}

// Build the bitcast and call for the target-specific NaN policy of an ABI adapter.
// local
func xaAirRtW1nFmxRet(ty any, fromBits any, a any, b any, c any, frac any, neg any, mode any) any {
	bits := []any{alSym("call"), "rt_fmx_soft_core", a, b, c, frac, neg, mode}
	return []any{
		alSym("ret"),
		[]any{
			fromBits,
			func() any { if alEq(ty, alSym("f32")) { return []any{alSym("trunc"), alSym("i32"), bits} }; return bits }(),
		},
	}
}

// Build vector fallback adapters over three 16-byte input chunks, replacing the first chunk in place and returning
// `buf`, which the x86-64 caller reloads the result through (it keeps no frame address live across the call).
// local
func xaAirRtW1nFmxVector(name any, helper any, ty any, lanes any, width any) any {
	return []any{
		alSym("routine"),
		name,
		[]any{[]any{alSym("buf"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("i"), alSym("i64"), 0}},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), lanes},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("off"), alSym("i64"), []any{alSym("*"), alSym("i"), width}}},
					[]any{
						alSym("store"),
						ty,
						[]any{alSym("i64->ptr"), alSym("buf")},
						alSym("off"),
						[]any{
							alSym("call"),
							helper,
							[]any{alSym("load"), ty, []any{alSym("i64->ptr"), alSym("buf")}, alSym("off")},
							[]any{
								alSym("load"),
								ty,
								[]any{alSym("i64->ptr"), alSym("buf")},
								[]any{alSym("+"), alSym("off"), 16},
							},
							[]any{
								alSym("load"),
								ty,
								[]any{alSym("i64->ptr"), alSym("buf")},
								[]any{alSym("+"), alSym("off"), 32},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
		[]any{alSym("ret"), alSym("buf")},
	}
}

// Collect the scalar and vector ABI adapters and the shared integer FMA routines.
// local
func xaAirRtW1nFmxRoutines() any {
	return xaAppendFast(
		xaAirRtW1nFmxAccRoutines(),
		xaAppendFast(
			xaAirRtW1nFmxCoreRoutines(),
			[]any{
				xaAirRtW1nFmxScalar(
					"rt_fma_soft_f64",
					alSym("f64"),
					52,
					0,
					alSym("bits->f64"),
					alSym("f64->bits"),
				),
				xaAirRtW1nFmxScalar(
					"rt_fma_soft_f32",
					alSym("f32"),
					23,
					0,
					alSym("bits->f32"),
					alSym("f32->bits"),
				),
				xaAirRtW1nFmxScalar(
					"rt_fmsub_soft_f64",
					alSym("f64"),
					52,
					1,
					alSym("bits->f64"),
					alSym("f64->bits"),
				),
				xaAirRtW1nFmxScalar(
					"rt_fmsub_soft_f32",
					alSym("f32"),
					23,
					1,
					alSym("bits->f32"),
					alSym("f32->bits"),
				),
				xaAirRtW1nFmxVector("rt_fma_soft_v2f64", "rt_fma_soft_f64", alSym("f64"), 2, 8),
				xaAirRtW1nFmxVector("rt_fma_soft_v4f32", "rt_fma_soft_f32", alSym("f32"), 4, 4),
			},
		),
	)
}

// Build scalar bit conversions and in-place vector adapters without FP arithmetic or heap allocation.
// local
func xaAirRtW1nF16Routines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_f16_widen_bits",
			[]any{[]any{alSym("bits"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sign"),
						alSym("i64"),
						[]any{alSym("shl"), []any{alSym("and"), alSym("bits"), 32768}, 16},
					},
					[]any{
						alSym("exp"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("shr"), alSym("bits"), 10}, 31},
					},
					[]any{alSym("frac"), alSym("i64"), []any{alSym("and"), alSym("bits"), 1023}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("exp"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("if"), []any{alSym("=="), alSym("frac"), 0}, []any{alSym("ret"), alSym("sign")}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("shift"), alSym("i64"), []any{alSym("-"), []any{alSym("clz"), alSym("frac")}, 53}}},
							[]any{
								alSym("ret"),
								[]any{
									alSym("or"),
									alSym("sign"),
									[]any{
										alSym("or"),
										[]any{alSym("shl"), []any{alSym("-"), 113, alSym("shift")}, 23},
										[]any{
											alSym("shl"),
											[]any{alSym("and"), []any{alSym("shl"), alSym("frac"), alSym("shift")}, 1023},
											13,
										},
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("exp"), 31},
					[]any{
						alSym("ret"),
						[]any{
							alSym("or"),
							alSym("sign"),
							[]any{
								alSym("or"),
								2139095040,
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("frac"), 0},
									0,
									[]any{alSym("or"), []any{alSym("shl"), alSym("frac"), 13}, 4194304},
								},
							},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("or"),
						alSym("sign"),
						[]any{
							alSym("or"),
							[]any{alSym("shl"), []any{alSym("+"), alSym("exp"), 112}, 23},
							[]any{alSym("shl"), alSym("frac"), 13},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_f16_narrow_bits",
			[]any{[]any{alSym("bits"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sign"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("shr"), alSym("bits"), 16}, 32768},
					},
					[]any{
						alSym("exp"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("shr"), alSym("bits"), 23}, 255},
					},
					[]any{alSym("frac"), alSym("i64"), []any{alSym("and"), alSym("bits"), 8388607}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("=="), alSym("exp"), 255}, []any{alSym("!="), alSym("frac"), 0}},
					[]any{alSym("ret"), 32256},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("exp"), 143},
					[]any{alSym("ret"), []any{alSym("or"), alSym("sign"), 31744}},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("exp"), 102}, []any{alSym("ret"), alSym("sign")}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("he"), alSym("i64"), []any{alSym("-"), alSym("exp"), 112}},
						[]any{
							alSym("shift"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym(">"), alSym("he"), 0}, 13, []any{alSym("-"), 14, alSym("he")}},
						},
						[]any{alSym("sig"), alSym("i64"), []any{alSym("or"), alSym("frac"), 8388608}},
						[]any{alSym("q"), alSym("i64"), []any{alSym("shr"), alSym("sig"), alSym("shift")}},
						[]any{alSym("half"), alSym("i64"), []any{alSym("shl"), 1, []any{alSym("-"), alSym("shift"), 1}}},
						[]any{
							alSym("rem"),
							alSym("i64"),
							[]any{alSym("and"), alSym("sig"), []any{alSym("-"), []any{alSym("shl"), alSym("half"), 1}, 1}},
						},
						[]any{
							alSym("inc"),
							alSym("i64"),
							[]any{
								alSym("select"),
								[]any{
									alSym("or"),
									[]any{alSym(">"), alSym("rem"), alSym("half")},
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("rem"), alSym("half")},
										[]any{alSym("!="), []any{alSym("and"), alSym("q"), 1}, 0},
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("base"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("he"), 0},
								[]any{alSym("shl"), []any{alSym("-"), alSym("he"), 1}, 10},
								0,
							},
						},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("or"),
							alSym("sign"),
							[]any{alSym("+"), alSym("base"), []any{alSym("+"), alSym("q"), alSym("inc")}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_f16_to_f32",
			[]any{[]any{alSym("bits"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("f32")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("bits->f32"),
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("call"), "rt_f16_widen_bits", alSym("bits")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_f32_to_f16",
			[]any{[]any{alSym("x"), alSym("f32")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_f16_narrow_bits",
				[]any{alSym("zext"), alSym("i64"), []any{alSym("f32->bits"), alSym("x")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_f16_widen_v",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("half"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("n"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("n"), 4},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("i"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("half"), 0},
									[]any{alSym("-"), 3, alSym("n")},
									alSym("n"),
								},
							},
							[]any{
								alSym("src"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("shl"), alSym("half"), 3}, []any{alSym("shl"), alSym("i"), 1}},
							},
							[]any{
								alSym("h"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("buf")}, alSym("src")},
								},
							},
							[]any{alSym("f"), alSym("i64"), []any{alSym("call"), "rt_f16_widen_bits", alSym("h")}},
						},
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("buf")},
							[]any{alSym("shl"), alSym("i"), 2},
							[]any{alSym("trunc"), alSym("i32"), alSym("f")},
						},
						[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
					},
				},
			},
			[]any{alSym("ret"), alSym("buf")},
		},
		[]any{
			alSym("routine"),
			"rt_f16_narrow_v",
			[]any{[]any{alSym("buf"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("i"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 8},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("f"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("buf")},
										[]any{alSym("shl"), alSym("i"), 2},
									},
								},
							},
							[]any{alSym("h"), alSym("i64"), []any{alSym("call"), "rt_f16_narrow_bits", alSym("f")}},
						},
						[]any{
							alSym("store"),
							alSym("i16"),
							[]any{alSym("i64->ptr"), alSym("buf")},
							[]any{alSym("shl"), alSym("i"), 1},
							[]any{alSym("trunc"), alSym("i16"), alSym("h")},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
			},
			[]any{alSym("ret"), alSym("buf")},
		},
	}
}

// Provide boxed entry points for callers that cannot inline the raw numeric operations.
// local
func xaAirRtW1nFpxBuiltins() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_f64_fma",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("c"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("x"), alSym("f64"), []any{alSym("call"), "rt_f64_unbox", alSym("a")}},
					[]any{alSym("y"), alSym("f64"), []any{alSym("call"), "rt_f64_unbox", alSym("b")}},
					[]any{alSym("z"), alSym("f64"), []any{alSym("call"), "rt_f64_unbox", alSym("c")}},
				},
				[]any{alSym("tailcall"), "rt_f64_box", []any{alSym("fma"), alSym("x"), alSym("y"), alSym("z")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f32_fma",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("c"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("x"),
						alSym("f32"),
						[]any{alSym("f64->f32"), []any{alSym("call"), "rt_f64_unbox", alSym("a")}},
					},
					[]any{
						alSym("y"),
						alSym("f32"),
						[]any{alSym("f64->f32"), []any{alSym("call"), "rt_f64_unbox", alSym("b")}},
					},
					[]any{
						alSym("z"),
						alSym("f32"),
						[]any{alSym("f64->f32"), []any{alSym("call"), "rt_f64_unbox", alSym("c")}},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_f64_box",
					[]any{alSym("f32->f64"), []any{alSym("f32-fma"), alSym("x"), alSym("y"), alSym("z")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f16_bits_to_f32",
			[]any{[]any{alSym("h"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("bits"), alSym("i64"), []any{alSym("call"), "rt_val_to_i64", alSym("h")}}},
				[]any{
					alSym("tailcall"),
					"rt_f64_box",
					[]any{alSym("f32->f64"), []any{alSym("call"), "rt_f16_to_f32", alSym("bits")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_soft_f64_round",
			[]any{[]any{alSym("x"), alSym("f64")}, []any{alSym("mode"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("bx"), alSym("i64"), []any{alSym("f64->bits"), alSym("x")}},
					[]any{
						alSym("exp"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("shr"), alSym("bx"), 52}, 2047},
					},
					[]any{alSym("frac"), alSym("i64"), []any{alSym("and"), alSym("bx"), 4503599627370495}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("exp"), 2047},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("frac"), 0},
							[]any{alSym("bits->f64"), []any{alSym("or"), alSym("bx"), 2251799813685248}},
							alSym("x"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym(">="), alSym("exp"), 1075},
						[]any{alSym("and"), []any{alSym("=="), alSym("exp"), 0}, []any{alSym("=="), alSym("frac"), 0}},
					},
					[]any{alSym("ret"), alSym("x")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("sgn"), alSym("i64"), []any{alSym("and"), alSym("bx"), []any{alSym("shl"), 1, 63}}},
						[]any{
							alSym("m"),
							alSym("f64"),
							[]any{alSym("bits->f64"), []any{alSym("or"), alSym("sgn"), []any{alSym("shl"), 1075, 52}}},
						},
						[]any{
							alSym("r"),
							alSym("f64"),
							[]any{alSym("fsub"), []any{alSym("fadd"), alSym("x"), alSym("m")}, alSym("m")},
						},
						[]any{
							alSym("down"),
							alSym("b1"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("mode"), 0},
								[]any{alSym("and"), []any{alSym("=="), alSym("mode"), 2}, []any{alSym("=="), alSym("sgn"), 0}},
							},
						},
						[]any{
							alSym("res"),
							alSym("f64"),
							[]any{
								alSym("if"),
								alSym("down"),
								[]any{
									alSym("if"),
									[]any{alSym("f>"), alSym("r"), alSym("x")},
									[]any{alSym("fsub"), alSym("r"), []any{alSym("f"), 1.0}},
									alSym("r"),
								},
								[]any{
									alSym("if"),
									[]any{alSym("f<"), alSym("r"), alSym("x")},
									[]any{alSym("fadd"), alSym("r"), []any{alSym("f"), 1.0}},
									alSym("r"),
								},
							},
						},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("bits->f64"),
							[]any{alSym("or"), []any{alSym("f64->bits"), alSym("res")}, alSym("sgn")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_soft_f64_floor",
			[]any{[]any{alSym("x"), alSym("f64")}},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_soft_f64_round", alSym("x"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_soft_f64_ceil",
			[]any{[]any{alSym("x"), alSym("f64")}},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_soft_f64_round", alSym("x"), 1},
		},
		[]any{
			alSym("routine"),
			"rt_soft_f64_trunc",
			[]any{[]any{alSym("x"), alSym("f64")}},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_soft_f64_round", alSym("x"), 2},
		},
		[]any{
			alSym("routine"),
			"rt_b_f32_to_f16_bits",
			[]any{[]any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("f"),
						alSym("f32"),
						[]any{alSym("f64->f32"), []any{alSym("call"), "rt_f64_unbox", alSym("x")}},
					},
					[]any{alSym("h"), alSym("i64"), []any{alSym("call"), "rt_f32_to_f16", alSym("f")}},
				},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("h"), 3}}},
			},
		},
	}
}

// Returns the f64 half of xa-air-rt-w1n-routines: f64 box/unbox and comparisons, the shared power-of-5 table,
// the Eisel-Lemire and exact decimal parsers, raw struct field accessors and the IEEE-754 bit casts, in their
// canonical runtime order.
// local
func xaAirRtW1nFltRoutines() any {
	__th_1 := xaAppendFast(xaAirRtW1nFmxRoutines(), xaAirRtW1nFpxBuiltins())
	__th_2 := xaAppendFast(xaAirRtW1nF16Routines(), __th_1)
	__th_3 := xaAppendFast(xaAirRtW1nBitsRoutines(), __th_2)
	__th_4 := xaAppendFast(xaAirRtW1nFltPart10(), __th_3)
	__th_5 := xaAppendFast(xaAirRtW1nFltPart9(), __th_4)
	__th_6 := xaAppendFast(xaAirRtW1nFltPart8(), __th_5)
	__th_7 := xaAppendFast(xaAirRtW1nFltPart7(), __th_6)
	__th_8 := xaAppendFast(xaAirRtW1nFltPart6(), __th_7)
	__th_9 := xaAppendFast(xaAirRtW1nFltPart5(), __th_8)
	__th_10 := xaAppendFast(xaAirRtW1nFltPart4(), __th_9)
	__th_11 := xaAppendFast(xaAirRtW1nFltPart3(), __th_10)
	__th_12 := xaAppendFast(xaAirRtW1nFltPart2(), __th_11)
	return xaAppendFast(xaAirRtW1nFltPart1(), __th_12)
}

// Raw-f64 reductions of `f64-vec-sum` and `f64-vec-dot` (the boxed rt_b_f64_vec_sum / rt_b_f64_vec_dot box these
// results), returned in an f64 register. The entries do the exact kind and length checks, then tail-call the chunk
// kernel for a vector below 16384 lanes outside sandbox mode 2, so they need no frame; a larger or sandboxed vector
// takes the `_big` routine (sandbox charge, then the same kernel or the fixed 4-chunk AVX2/FMA reduction). H2L calls
// the entries directly, and both backends treat them as non-collecting call sites (only their raising paths allocate),
// so a result that feeds unboxed f64 arithmetic is never boxed and the caller needs no GC frame for the call.
func xaAirRtW1nF64vRedRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_sum_u",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("w"), 7}, 5},
						[]any{
							alSym("!="),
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
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1n_err_not_f64v_f64", alSym("w")},
				},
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
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym(">="), alSym("n"), 16384},
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						},
						[]any{alSym("tailcall"), "rt_w1n_f64_sum_u_big", alSym("v"), alSym("n")},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_f64_sum_chunk",
						alSym("v"),
						0,
						alSym("n"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
							0,
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_f64_sum_u_big",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("n"), 1}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("has_avx"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("n"), 16384},
					[]any{alSym("tailcall"), "rt_w1d_f64_sum_chunk", alSym("v"), 0, alSym("n"), alSym("has_avx")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ch"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("n"), 2}, -8}},
						[]any{
							alSym("c0"),
							alSym("f64"),
							[]any{alSym("call"), "rt_w1d_f64_sum_chunk", alSym("v"), 0, alSym("ch"), alSym("has_avx")},
						},
						[]any{
							alSym("c1"),
							alSym("f64"),
							[]any{
								alSym("call"),
								"rt_w1d_f64_sum_chunk",
								alSym("v"),
								alSym("ch"),
								alSym("ch"),
								alSym("has_avx"),
							},
						},
						[]any{
							alSym("c2"),
							alSym("f64"),
							[]any{
								alSym("call"),
								"rt_w1d_f64_sum_chunk",
								alSym("v"),
								[]any{alSym("*"), alSym("ch"), 2},
								alSym("ch"),
								alSym("has_avx"),
							},
						},
						[]any{alSym("s3"), alSym("i64"), []any{alSym("*"), alSym("ch"), 3}},
						[]any{
							alSym("c3"),
							alSym("f64"),
							[]any{
								alSym("call"),
								"rt_w1d_f64_sum_chunk",
								alSym("v"),
								alSym("s3"),
								[]any{alSym("-"), alSym("n"), alSym("s3")},
								alSym("has_avx"),
							},
						},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("fadd"),
							[]any{alSym("fadd"), alSym("c0"), alSym("c1")},
							[]any{alSym("fadd"), alSym("c2"), alSym("c3")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_dot_u",
			[]any{[]any{alSym("a"), alSym("val")}, []any{alSym("b"), alSym("val")}},
			alSym("->"),
			[]any{alSym("f64")},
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
						[]any{alSym("!="), []any{alSym("and"), alSym("wa"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}},
									0,
								},
								248,
							},
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1n_err_not_f64v_f64", alSym("wa")},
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
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 5}},
									0,
								},
								248,
							},
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1n_err_not_f64v_f64", alSym("wb")},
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
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wa"), 5}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							alSym("na"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wb"), 5}},
								8,
							},
						},
						[]any{alSym("tailcall"), "rt_w1n_prim_oob_f64"},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym(">="), alSym("na"), 16384},
							[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						},
						[]any{alSym("tailcall"), "rt_w1n_f64_dot_u_big", alSym("a"), alSym("b"), alSym("na")},
					},
					[]any{
						alSym("tailcall"),
						"rt_w1d_f64_dot_chunk",
						alSym("a"),
						alSym("b"),
						0,
						alSym("na"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
							0,
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_f64_dot_u_big",
			[]any{
				[]any{alSym("a"), alSym("val")},
				[]any{alSym("b"), alSym("val")},
				[]any{alSym("na"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("na"), 1}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("has_avx"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("na"), 16384},
					[]any{
						alSym("tailcall"),
						"rt_w1d_f64_dot_chunk",
						alSym("a"),
						alSym("b"),
						0,
						alSym("na"),
						alSym("has_avx"),
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ch"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("na"), 2}, -8}},
						[]any{
							alSym("c0"),
							alSym("f64"),
							[]any{
								alSym("call"),
								"rt_w1d_f64_dot_chunk",
								alSym("a"),
								alSym("b"),
								0,
								alSym("ch"),
								alSym("has_avx"),
							},
						},
						[]any{
							alSym("c1"),
							alSym("f64"),
							[]any{
								alSym("call"),
								"rt_w1d_f64_dot_chunk",
								alSym("a"),
								alSym("b"),
								alSym("ch"),
								alSym("ch"),
								alSym("has_avx"),
							},
						},
						[]any{
							alSym("c2"),
							alSym("f64"),
							[]any{
								alSym("call"),
								"rt_w1d_f64_dot_chunk",
								alSym("a"),
								alSym("b"),
								[]any{alSym("*"), alSym("ch"), 2},
								alSym("ch"),
								alSym("has_avx"),
							},
						},
						[]any{alSym("s3"), alSym("i64"), []any{alSym("*"), alSym("ch"), 3}},
						[]any{
							alSym("c3"),
							alSym("f64"),
							[]any{
								alSym("call"),
								"rt_w1d_f64_dot_chunk",
								alSym("a"),
								alSym("b"),
								alSym("s3"),
								[]any{alSym("-"), alSym("na"), alSym("s3")},
								alSym("has_avx"),
							},
						},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("fadd"),
							[]any{alSym("fadd"), alSym("c0"), alSym("c1")},
							[]any{alSym("fadd"), alSym("c2"), alSym("c3")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_err_not_f64v_f64",
			[]any{[]any{alSym("w"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_err_not_f64v", alSym("w")},
			[]any{alSym("ret"), []any{alSym("f"), 0.0}},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_prim_oob_f64",
			nil,
			alSym("->"),
			[]any{alSym("f64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_prim_oob"},
			[]any{alSym("ret"), []any{alSym("f"), 0.0}},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_err_not_f64_val",
			[]any{[]any{alSym("w"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("noreturn")},
			[]any{alSym("call-void"), "rt_err_not_f64", alSym("w")},
			[]any{alSym("ret"), []any{nil}},
		},
	}
}

// Unboxed-scalar `f64-vec-axpy` and `f64-vec-scale` entries. H2L calls them when the scalar operand is a proven or
// unboxed f64, so the boxed routines' scalar check could not fail and the caller never boxes it; the boxed routines
// check their scalar in their own order, then tail-call these. The lane kernels hand back the result vector, so the
// in-place axpy needs no frame on its in-place path.
func xaAirRtW1nF64vBlasRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_axpy_u",
			[]any{
				[]any{alSym("sc"), alSym("f64")},
				[]any{alSym("x"), alSym("val")},
				[]any{alSym("y"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wx"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
					[]any{alSym("wy"), alSym("i64"), []any{alSym("val->i64"), alSym("y")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wx"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wx"), 5}},
									0,
								},
								248,
							},
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wx")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wy"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wy"), 5}},
									0,
								},
								248,
							},
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wy")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("nx"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wx"), 5}},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							alSym("nx"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wy"), 5}},
								8,
							},
						},
						[]any{alSym("tailcall"), "rt_prim_oob_val"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{
							alSym("tailcall"),
							"rt_w1n_f64_vec_axpy_u_slow",
							alSym("sc"),
							alSym("x"),
							alSym("y"),
							alSym("nx"),
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("nx"), 3}}},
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
								"rt_w1n_f64_vec_axpy_u_slow",
								alSym("sc"),
								alSym("x"),
								alSym("y"),
								alSym("nx"),
							},
						},
						[]any{alSym("hp-set"), alSym("nxt")},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("cur")},
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8, alSym("nx")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("has_avx"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
										0,
									},
								},
							},
							[]any{
								alSym("tailcall"),
								"rt_w1d_f64_axpy_lanes",
								[]any{alSym("+"), alSym("cur"), 16},
								[]any{alSym("+"), alSym("wx"), 11},
								[]any{alSym("+"), alSym("wy"), 11},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("has_avx"), 0},
									[]any{alSym("shr"), alSym("nx"), 2},
									0,
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("has_avx"), 0},
									[]any{alSym("and"), alSym("nx"), 3},
									alSym("nx"),
								},
								alSym("sc"),
								[]any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_f64_vec_axpy_u_slow",
			[]any{
				[]any{alSym("sc"), alSym("f64")},
				[]any{alSym("x"), alSym("val")},
				[]any{alSym("y"), alSym("val")},
				[]any{alSym("nx"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("nx"), 1}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("*"), alSym("nx"), 8}}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
					[]any{
						alSym("has_avx"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
							0,
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("pp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("nx")},
				[]any{
					alSym("tailcall"),
					"rt_w1d_f64_axpy_lanes",
					[]any{alSym("+"), alSym("p"), 16},
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("x")}, 11},
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("y")}, 11},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("has_avx"), 0},
						[]any{alSym("shr"), alSym("nx"), 2},
						0,
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("has_avx"), 0},
						[]any{alSym("and"), alSym("nx"), 3},
						alSym("nx"),
					},
					alSym("sc"),
					[]any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_f64_vec_axpy_u",
			[]any{
				[]any{alSym("sc"), alSym("f64")},
				[]any{alSym("x"), alSym("val")},
				[]any{alSym("y"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_b_f64_vec_axpy_u", alSym("sc"), alSym("x"), alSym("y")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wx"), alSym("i64"), []any{alSym("val->i64"), alSym("x")}},
					[]any{alSym("wy"), alSym("i64"), []any{alSym("val->i64"), alSym("y")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wx"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wx"), 5}},
									0,
								},
								248,
							},
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wx")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wy"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wy"), 5}},
									0,
								},
								248,
							},
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wy")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("oy"), alSym("i64"), []any{alSym("-"), alSym("wy"), 5}},
						[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
						[]any{alSym("ab"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-base")}},
						[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
						[]any{
							alSym("lo"),
							alSym("i64"),
							[]any{alSym("select"), []any{alSym("u<"), alSym("ns"), alSym("ab")}, alSym("ab"), alSym("ns")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("u<"), alSym("oy"), alSym("lo")},
								[]any{alSym("u>="), alSym("oy"), alSym("ne")},
							},
							[]any{
								alSym("or"),
								[]any{alSym("!="), alSym("ab"), 0},
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
								[]any{
									alSym("and"),
									[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 0},
									[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 3},
								},
								[]any{alSym("u<"), alSym("oy"), []any{alSym("tc-load"), alSym("old-start")}},
								[]any{alSym("u>="), alSym("oy"), []any{alSym("tc-load"), alSym("old-bump")}},
							},
						},
						[]any{alSym("tailcall"), "rt_b_f64_vec_axpy_u", alSym("sc"), alSym("x"), alSym("y")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nx"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wx"), 5}},
									8,
								},
							},
							[]any{
								alSym("has_avx"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_has_avx2_fma"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								alSym("nx"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("oy")}, 8},
							},
							[]any{alSym("tailcall"), "rt_prim_oob_val"},
						},
						[]any{
							alSym("tailcall"),
							"rt_w1d_f64_axpy_lanes",
							[]any{alSym("+"), alSym("wy"), 11},
							[]any{alSym("+"), alSym("wx"), 11},
							[]any{alSym("+"), alSym("wy"), 11},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("has_avx"), 0},
								[]any{alSym("shr"), alSym("nx"), 2},
								0,
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("has_avx"), 0},
								[]any{alSym("and"), alSym("nx"), 3},
								alSym("nx"),
							},
							alSym("sc"),
							alSym("y"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_b_f64_vec_scale_u",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("sc"), alSym("f64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wv"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("and"), alSym("wv"), 7}, 5},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wv"), 5}},
									0,
								},
								248,
							},
							56,
						},
					},
					[]any{alSym("tailcall"), "rt_w1d_err_not_f64v_val", alSym("wv")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("wv"), 5}},
								8,
							},
						},
						[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("n"), 3}}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
						[]any{alSym("tailcall"), "rt_w1n_f64_vec_scale_u_slow", alSym("v"), alSym("sc"), alSym("n")},
					},
					[]any{
						alSym("let*"),
						[]any{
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
							[]any{alSym("tailcall"), "rt_w1n_f64_vec_scale_u_slow", alSym("v"), alSym("sc"), alSym("n")},
						},
						[]any{alSym("hp-set"), alSym("nxt")},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("cur")},
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8, alSym("n")},
						[]any{
							alSym("call-void"),
							"rt_w1d_f64_scale_lanes",
							[]any{alSym("+"), alSym("cur"), 16},
							[]any{alSym("+"), alSym("wv"), 11},
							alSym("n"),
							alSym("sc"),
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 5}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w1n_f64_vec_scale_u_slow",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("sc"), alSym("f64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("call-void"), "rt_w1d_sb_charge", []any{alSym("+"), alSym("n"), 1}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, []any{alSym("*"), alSym("n"), 8}}},
					[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
					[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("pp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 56},
				},
				[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("n")},
				[]any{
					alSym("call-void"),
					"rt_w1d_f64_scale_lanes",
					[]any{alSym("+"), alSym("p"), 16},
					[]any{alSym("+"), []any{alSym("val->i64"), alSym("v")}, 11},
					alSym("n"),
					alSym("sc"),
				},
				[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
			},
		},
	}
}

// The f64 binary-op routines followed by the raw-f64 f64-vec reductions and unboxed-scalar BLAS-1 entries.
func xaAirRtW1nF64Ops() any {
	return append(xaAirRtW1nF64Binops(), append(xaAirRtW1nF64vRedRoutines(), xaAirRtW1nF64vBlasRoutines()))
}

// Public export returning Wave 1 Numerics Alien-S v2 routines: arbitrary-precision BigInt ops,
// fixnum/f64 arithmetic, Ryu shortest-decimal f64->str, and Eisel-Lemire/exact str->f64 parsing.
func xaAirRtW1nRoutines() any {
	return append(
		xaAirRtW1nF64Ops(),
		alCons(xaAirRtW1nFmtU64D8Routine(), alCons(xaAirRtW1nFmtU64LongRoutine(), alCons(xaAirRtW1nFmtU64D16Routine(), alCons(xaAirRtW1nFmtU64D20Routine(), alCons(xaAirRtW1nFmtD16SlowRoutine(), alCons(xaAirRtW1nFmtD20SlowRoutine(), alCons(xaAirRtW1nParseFixnumFastRoutine(), alCons(xaAirRtW1nScanDecExpRoutine(), append(
			xaAirRtW1nRyuFormatRoutines(),
			append(
				xaAirRtW1nRyuEmitFastRoutines(),
				append(
					xaAirRtW1nRyuEmitLongRoutines(),
					append(xaAirRtW1nBigRoutines(), xaAirRtW1nFltRoutines()),
				),
			),
		))))))))),
	)
}

