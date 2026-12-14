// [Alien pure view (go) | 20 fns, 0 structs | 15 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }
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
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alAt(v any, i int64) any {
	switch x := v.(type) {
	case string:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []any:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []int64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float32:
		if i < 0 { i += int64(len(x)) }
		return float64(x[i])
	case []int32:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []uint8:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	default:
		return nil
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
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}

// Run the guarded optimizer on a source text with an explicit certifying mode and literal-get switch, returning
// `(vec ok out rewritten verified)`; `ok` is nil when the text does not parse.
// local
// !caps: (!fs-ro !try)
func xaoStT15Run(src string, laws any, rlc bool, litget bool) []any {
	pres := xaoParseLisp(src)
	if (alHead(pres) == nil) {
		return []any{nil, alTail(pres), 0, 0}
	} else {
		forms := alTail(pres)
		oforms, sv, _ := xaoOptimizeProgramGuardedResLg(forms, laws, 4, 250, rlc, xaoMgResolve(forms, ".", nil), litget)
		return []any{true, xaoFormatOut(oforms), alAt(sv, 1), alAt(sv, 2)}
	}
}

// Text assertion over one guarded run: every `present` needle survives, no `absent` needle appears, and exactly
// `rc` defs are rewritten (`vc` of them verified, the rest using trusted custom laws).
// local
// !caps: (!io !fs-ro !try)
func xaoStT15Check(name string, src string, present []string, absent []string, rc int64, vc int64, laws any, rlc bool, litget bool) bool {
	r := xaoStT15Run(src, laws, rlc, litget)
	out := alAt(r, 1)
	pass := alAnd(
		alAt(r, 0),
		func() any {
			return alAnd(
				xaoStT12AllInP(out, present),
				func() any {
					return alAnd(
						xaoStT12NoneInP(out, absent),
						func() any {
							return ((alAt(r, 2) == rc) && (alAt(r, 3) == vc))
						},
					)
				},
			)
		},
	)
	return xaoStReport(
		name,
		pass,
		alCat(out, " (rewritten=", alStr(alAt(r, 2)), " verified=", alStr(alAt(r, 3)), ")"),
	)
}

// Default-mode shorthand of xao-st-t15-check (literal-get law on, no Lean certificate).
// local
// !caps: (!io !fs-ro !try)
func xaoStT15Chk(name string, src string, present []string, absent []string, rc int64, laws any) bool {
	return xaoStT15Check(name, src, present, absent, rc, rc, laws, nil, true)
}

// The builtin laws plus one trusted custom law, `(- (+ x 1) 1) -> x`, which is wrong for floats: it fires on
// untyped values and must never fire on an `int`/`num`-tainted operand.
// local
func xaoStT15Claws(laws any) any {
	r := xaoParseLawForms(
		[]any{
			[]any{
				alSym("law"),
				alSym("t15-addsub1"),
				[]any{alSym("x")},
				[]any{alSym("-"), []any{alSym("+"), alSym("x"), 1}, 1},
				alSym("x"),
			},
		},
	)
	if (alHead(r) == nil) {
		return laws
	} else {
		return xaoAppendFast(laws, alTail(r))
	}
}

// A sibling def that always folds, so a kept-verbatim def is told apart from a program kept whole.
// local
func xaoStT15Sib() string {
	return "(def sib ((x i64)) -> i64 (fx+ 3 4))\n"
}

// Source of the accepted trait program: an N-ary trait and impls, a parameterized impl binding an associated type,
// `:where` constraints including an equality, and impl members that still fold.
// local
func xaoStT15TraitSrc() string {
	return alCat("(trait (Convert a b) (convert ((x a)) -> b))\n", "(impl (Convert i64 str) (def convert ((x i64)) -> str (number-to-string (fx+ x (fx+ 1 2)))))\n", "(trait (Seq c) (:type Elem Show) (seq-len ((xs c)) -> i64) (seq-head ((xs c)) -> (? Elem)))\n", "(impl (a) (Seq (list a)) (:type Elem a) (def seq-len ((xs (list a))) -> i64 (fx* (fx+ 1 1) 1)) ", "(def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs))))\n", "(impl ((a Show) (b Show)) (Convert (pair a b) str) (def convert ((x (pair a b))) -> str (number-to-string (fx+ 2 2))))\n", "(impl (Seq str) (:type Elem i64) (def seq-len ((xs str)) -> i64 (fx- 9 1)) (def seq-head ((xs str)) -> (? i64) nil))\n", "(def (to-pair a b :where (Convert a b)) ((x a)) -> (pair a b) (cons x (convert x)))\n", "(def (first-or c :where (Seq c)) ((xs c) (d (Elem c))) -> (Elem c) (let ((h (seq-head xs))) (if (null h) d h)))\n", "(def (sum-seq c :where (Seq c) (= (Elem c) i64)) ((xs c)) -> i64 (fx+ (seq-len xs) (fx* 2 3)))\n", xaoStT15Sib())
}

// Wave-T15 trait acceptance: every new form is kept verbatim while the defs and impl members around it optimize.
// local
// !caps: (!io !fs-ro !try)
func xaoStT15TraitsOk(laws any) bool {
	return xaoAllPass(
		xaoStT15Chk(
			"t15-nary-trait-impl-where-accepted",
			xaoStT15TraitSrc(),
			[]any{
				"(trait (convert a b) (convert ((x a)) -> b))",
				"(number-to-string (fx+ x 3))",
				"(impl (a) (seq (list a)) (:type elem a)",
				"(def seq-len ((xs (list a))) -> i64 2)",
				"(impl ((a show) (b show)) (convert (pair a b) str) (def convert ((x (pair a b))) -> str (number-to-string 4)))",
				"(def seq-len ((xs str)) -> i64 8)",
				"(def (sum-seq c :where (seq c) (= (elem c) i64)) ((xs c)) -> i64 (fx+ (seq-len xs) 6))",
				"(def (to-pair a b :where (convert a b))",
				"(def sib ((x i64)) -> i64 7)",
			},
			nil,
			6,
			laws,
		),
		xaoStReport(
			"t15-shared-pimpl-rule",
			alAnd(
				xaoOptParamImplFormP(
					[]any{
						alSym("impl"),
						[]any{alSym("a")},
						[]any{alSym("seq"), []any{alSym("list"), alSym("a")}},
						[]any{
							alSym("def"),
							alSym("f"),
							[]any{[]any{alSym("x"), alSym("i64")}},
							alSym("->"),
							alSym("i64"),
							alSym("x"),
						},
					},
				),
				func() any {
					return alAnd(
						xaoOptImplFormP(
							[]any{
								alSym("impl"),
								[]any{alSym("seq"), alSym("str")},
								[]any{alSym(":type"), alSym("elem"), alSym("i64")},
								[]any{
									alSym("def"),
									alSym("f"),
									[]any{[]any{alSym("x"), alSym("i64")}},
									alSym("->"),
									alSym("i64"),
									alSym("x"),
								},
							},
						),
						func() any {
							return alAnd(
								xaoOptImplFormP(
									[]any{
										alSym("impl"),
										[]any{alSym("tr"), alSym("i64")},
										[]any{
											alSym("def-"),
											alSym("f"),
											[]any{[]any{alSym("x"), alSym("i64")}},
											alSym("->"),
											alSym("i64"),
											alSym("x"),
										},
									},
								),
								func() any {
									return alAnd(
										xaoOptImplFormP(
											[]any{
												alSym("impl"),
												[]any{alSym("tr"), alSym("i64")},
												[]any{
													alSym("defun-local"),
													alSym("f"),
													[]any{[]any{alSym("x"), alSym("i64")}},
													alSym("->"),
													alSym("i64"),
													alSym("x"),
												},
											},
										),
										func() any {
											return alAnd(
												xaoOptImplFormP([]any{alSym("impl"), []any{alSym("convert"), alSym("i64"), alSym("str")}}),
												func() any {
													return ((xaoOptImplFormP(
															[]any{
																alSym("impl"),
																[]any{alSym("a")},
																[]any{alSym("seq"), []any{alSym("list"), alSym("a")}},
																[]any{
																	alSym("def"),
																	alSym("f"),
																	[]any{[]any{alSym("x"), alSym("i64")}},
																	alSym("->"),
																	alSym("i64"),
																	alSym("x"),
																},
															},
														) == nil) &&
														(xaoOptParamImplFormP(
															[]any{
																alSym("impl"),
																[]any{alSym("tr"), alSym("i64")},
																[]any{
																	alSym("def-"),
																	alSym("f"),
																	[]any{[]any{alSym("x"), alSym("i64")}},
																	alSym("->"),
																	alSym("i64"),
																	alSym("x"),
																},
															},
														) == nil) &&
														(xaoOptParamImplFormP(
															[]any{
																alSym("impl"),
																[]any{alSym("a"), alSym("a")},
																[]any{alSym("seq"), []any{alSym("pair"), alSym("a"), alSym("a")}},
																[]any{
																	alSym("def"),
																	alSym("f"),
																	[]any{[]any{alSym("x"), alSym("i64")}},
																	alSym("->"),
																	alSym("i64"),
																	alSym("x"),
																},
															},
														) == nil))
												},
											)
										},
									)
								},
							)
						},
					)
				},
			),
			"parameterized iff the third element is a non-def, non-keyword headed list",
		),
		xaoStReport(
			"t15-header-where-grammar",
			alAnd(
				xaoFnHdrValidP(
					[]any{
						alSym("f"),
						alSym("a"),
						alSym("b"),
						alSym(":where"),
						[]any{alSym("convert"), alSym("a"), alSym("b")},
					},
				),
				func() any {
					return alAnd(
						xaoFnHdrValidP(
							[]any{
								alSym("f"),
								alSym("c"),
								alSym(":where"),
								[]any{alSym("seq"), alSym("c")},
								[]any{alSym("="), []any{alSym("elem"), alSym("c")}, alSym("i64")},
							},
						),
						func() any {
							return (alEqual(xaoFnHdrTparams(
									[]any{
										alSym("f"),
										alSym("a"),
										alSym("b"),
										alSym(":where"),
										[]any{alSym("convert"), alSym("a"), alSym("b")},
									},
								), []any{alSym("a"), alSym("b")}) &&
								(xaoFnHdrValidP([]any{alSym("f"), alSym("a"), alSym(":where")}) == nil) &&
								(xaoFnHdrValidP([]any{alSym("f"), alSym(":where"), []any{alSym("seq"), alSym("c")}}) == nil) &&
								(xaoFnHdrValidP([]any{alSym("f"), alSym("a"), alSym(":foo")}) == nil) &&
								(xaoFnHdrValidP([]any{alSym("f"), alSym("a"), alSym(":where"), []any{alSym("seq"), alSym("c")}, 3}) == nil) &&
								(xaoFnHdrValidP([]any{alSym("f"), alSym("a"), alSym(":where"), []any{alSym("="), alSym("elem"), alSym("i64")}}) == nil) &&
								(xaoFnHdrValidP([]any{alSym("f"), alSym("a"), alSym(":where"), []any{alSym(":seq"), alSym("a")}}) == nil))
						},
					)
				},
			),
			":where needs a constraint, keywords are never type parameters",
		),
	)
}

// Wave-T15 trait rejections: a def with a malformed header is kept verbatim while its sibling folds; an unreadable
// trait or impl, or a reserved space-led declaration, keeps the whole program verbatim.
// local
// !caps: (!io !fs-ro !try)
func xaoStT15TraitsRej(laws any) bool {
	return xaoAllPass(
		xaoStT15Chk(
			"t15-where-empty-and-keyword-param-def-kept",
			alCat("(def (f a :where) ((x a)) -> i64 (fx+ 1 2))\n(def (g a :foo) ((x a)) -> i64 (fx+ 1 2))\n", xaoStT15Sib()),
			[]any{
				"(def (f a :where) ((x a)) -> i64 (fx+ 1 2))",
				"(def (g a :foo) ((x a)) -> i64 (fx+ 1 2))",
				"(def sib ((x i64)) -> i64 7)",
			},
			nil,
			1,
			laws,
		),
		xaoStT15Chk(
			"t15-dup-trait-param-program-kept",
			alCat("(trait (C a a) (foo ((x a)) -> a))\n", xaoStT15Sib()),
			[]any{"(fx+ 3 4)"},
			nil,
			0,
			laws,
		),
		xaoStT15Chk(
			"t15-space-led-trait-program-kept",
			alCat("(trait (| c| a) (foo ((x a)) -> a))\n", xaoStT15Sib()),
			[]any{"(fx+ 3 4)"},
			nil,
			0,
			laws,
		),
		xaoStT15Chk(
			"t15-space-led-assoc-program-kept",
			alCat("(trait (C a) (:type | e|) (foo ((x a)) -> a))\n", xaoStT15Sib()),
			[]any{"(fx+ 3 4)"},
			nil,
			0,
			laws,
		),
		xaoStT15Chk(
			"t15-space-led-struct-program-kept",
			alCat("(struct | rec:c| (x i64))\n", xaoStT15Sib()),
			[]any{"(fx+ 3 4)"},
			nil,
			0,
			laws,
		),
		xaoStT15Chk(
			"t15-space-led-impl-target-program-kept",
			alCat("(impl (Show | rec:c|) (def shw ((v i64)) -> str \"x\"))\n", xaoStT15Sib()),
			[]any{"(fx+ 3 4)"},
			nil,
			0,
			laws,
		),
		xaoStT15Chk(
			"t15-record-impl-target-program-kept",
			alCat("(impl (Show (record (:a i64))) (def shw ((v i64)) -> str \"x\"))\n", xaoStT15Sib()),
			[]any{"(fx+ 3 4)"},
			nil,
			0,
			laws,
		),
		xaoStT15Chk(
			"t15-keyword-trait-param-program-kept",
			alCat("(trait (C :a) (foo ((x i64)) -> i64))\n", xaoStT15Sib()),
			[]any{"(fx+ 3 4)"},
			nil,
			0,
			laws,
		),
		xaoStT15Chk(
			"t15-nary-trait-method-shadows-builtin",
			alCat("(trait (C a b) (car ((x a)) -> b))\n(def h () (car (cons 1 2)))\n", xaoStT15Sib()),
			[]any{"(def h nil (car (cons 1 2)))", "(def sib ((x i64)) -> i64 7)"},
			nil,
			1,
			laws,
		),
		xaoStT15Chk(
			"t15-nary-impl-member-shadows-builtin",
			alCat("(trait (C a b) (foo ((x a)) -> b))\n(impl (C i64 str) (def car ((x i64)) -> str \"c\"))\n", "(def h () (car (cons 1 2)))\n", xaoStT15Sib()),
			[]any{"(def h nil (car (cons 1 2)))", "(def sib ((x i64)) -> i64 7)"},
			nil,
			1,
			laws,
		),
	)
}

// Wave-T15 record grammar at the type-expression level.
// local
// !caps: !io
func xaoStT15RecGrammar() bool {
	rs := alPut(map[any]any{}, "r", true)
	return xaoStReport(
		"t15-record-type-grammar",
		alAnd(
			xaoTypeExprPWith(
				[]any{
					alSym("record"),
					[]any{alSym(":host"), alSym("str")},
					[]any{alSym(":port"), alSym("i64")},
					[]any{alSym(":timeout"), alSym(":opt"), alSym("i64")},
				},
				nil,
				true,
			),
			func() any {
				return alAnd(
					xaoTypeExprPWith([]any{alSym("record")}, nil, true),
					func() any {
						return alAnd(
							xaoTypeExprPWith([]any{alSym("record"), alSym("&open")}, nil, true),
							func() any {
								return alAnd(
									xaoTypeExprPWith(
										[]any{alSym("record"), []any{alSym(":host"), alSym("str")}, alSym("&open"), alSym("r")},
										rs,
										true,
									),
									func() any {
										return alAnd(
											xaoTypeExprPWith([]any{alSym("!record"), []any{alSym(":n"), alSym("i64")}}, nil, true),
											func() any {
												return alAnd(
													xaoTypeExprPWith(
														[]any{
															alSym("record"),
															[]any{
																alSym(":inner"),
																[]any{alSym("record"), []any{alSym(":z"), []any{alSym("?"), alSym("bool")}}},
															},
														},
														nil,
														true,
													),
													func() any {
														return alAnd(
															(xaoTypeExprPWith(
																[]any{alSym("record"), []any{alSym(":host"), alSym("str")}, alSym("&open"), alSym("r")},
																nil,
																true,
															) == nil),
															func() any {
																return alAnd(
																	(xaoTypeExprPWith(
																		[]any{alSym("record"), []any{alSym(":a"), alSym("i64")}, []any{alSym(":a"), alSym("str")}},
																		nil,
																		true,
																	) == nil),
																	func() any {
																		return alAnd(
																			(xaoTypeExprPWith(
																				[]any{alSym("record"), []any{alSym(":a"), alSym("i64")}, []any{alSym(":a"), alSym("str")}},
																				nil,
																				true,
																			) == nil),
																			func() any {
																				return alAnd(
																					(xaoTypeExprPWith([]any{alSym("record"), []any{alSym("host"), alSym("str")}}, nil, true) == nil),
																					func() any {
																						return alAnd(
																							(xaoTypeExprPWith([]any{alSym("record"), []any{alSym(":host")}}, nil, true) == nil),
																							func() any {
																								return alAnd(
																									(xaoTypeExprPWith([]any{alSym("record"), []any{alSym(":host"), alSym(":opt")}}, nil, true) == nil),
																									func() any {
																										return alAnd(
																											(xaoTypeExprPWith(
																												[]any{alSym("record"), []any{alSym(":host"), alSym("str"), alSym("i64")}},
																												nil,
																												true,
																											) == nil),
																											func() any {
																												return alAnd(
																													(xaoTypeExprPWith(
																														[]any{alSym("record"), alSym("&open"), []any{alSym(":host"), alSym("str")}},
																														nil,
																														true,
																													) == nil),
																													func() any {
																														return alAnd(
																															(xaoTypeExprPWith([]any{alSym("record"), []any{alSym(":"), alSym("str")}}, nil, true) == nil),
																															func() any {
																																return alAnd(
																																	(xaoTypeExprPWith(
																																		[]any{alSym("list"), []any{alSym("!record"), []any{alSym(":a"), alSym("i64")}}},
																																		nil,
																																		true,
																																	) == nil),
																																	func() any {
																																		return alAnd(
																																			(xaoTypeExprPWith(alSym("record"), nil, true) == nil),
																																			func() any {
																																				return alAnd(
																																					(xaoTypeExprPWith(alSym(" rec:c"), nil, true) == nil),
																																					func() any {
																																						return alAnd(
																																							(xaoTypeExprPWith(xaoStT15Nest(17), nil, true) == nil),
																																							func() any {
																																								return alAnd(
																																									xaoTypeExprPWith(xaoStT15Nest(16), nil, true),
																																									func() any {
																																										return alAnd(
																																											xaoReservedTypeAliasNameP("record"),
																																											func() any {
																																												return xaoReservedTypeAliasNameP(" rec:c")
																																											},
																																										)
																																									},
																																								)
																																							},
																																						)
																																					},
																																				)
																																			},
																																		)
																																	},
																																)
																															},
																														)
																													},
																												)
																											},
																										)
																									},
																								)
																							},
																						)
																					},
																				)
																			},
																		)
																	},
																)
															},
														)
													},
												)
											},
										)
									},
								)
							},
						)
					},
				)
			},
		),
		"fields, optional keys, rows, uniqueness, nesting cap and reserved names",
	)
}

// A record type nested `n` deep through one field.
// local
func xaoStT15Nest(n int64) any {
	if (n <= 1) {
		return []any{alSym("record"), []any{alSym(":z"), alSym("i64")}}
	} else {
		return []any{alSym("record"), []any{alSym(":z"), xaoStT15Nest(alWrap((n - 1)))}}
	}
}

// Wave-T15 record acceptance: aliases of records, refined fields, optional keys and rows are accepted and bodies
// still fold; malformed record annotations keep only their own def.
// local
// !caps: (!io !fs-ro !try)
func xaoStT15Records(laws any) bool {
	return xaoAllPass(
		xaoStT15Chk(
			"t15-record-alias-program-optimizes",
			alCat("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n", "(type Config (record (:host str) (:port Port) (:tls (? bool)) (:timeout :opt i64)))\n", "(def endpoint ((c Config)) -> str (cat (get c ':host) (number-to-string (fx+ 1 2))))\n", "(def (get-host r) ((cfg (record (:host str) &open r))) -> str (cat (get cfg ':host) (number-to-string (fx+ 1 2))))\n", "(def bump ((c (!record (:n i64)))) -> (!record (:n i64)) (put c ':n (fx* 2 3)))\n", xaoStT15Sib()),
			[]any{
				"(type config (record (:host str) (:port port) (:tls (? bool)) (:timeout :opt i64)))",
				"(number-to-string 3)",
				"-> str (cat (get cfg ':host) (number-to-string 3)))",
				"(put c ':n 6)",
				"(def sib ((x i64)) -> i64 7)",
			},
			nil,
			4,
			laws,
		),
		xaoStT15Chk(
			"t15-malformed-record-def-kept",
			alCat("(def f ((c (record (:a i64) (:a i64)))) -> i64 (fx+ 1 2))\n", "(def g ((c (record (:a i64) &open r))) -> i64 (fx+ 1 2))\n", "(def h ((c (list (!record (:a i64))))) -> i64 (fx+ 1 2))\n", "(def k ((c record)) -> i64 (fx+ 1 2))\n", xaoStT15Sib()),
			[]any{
				"(def f ((c (record (:a i64) (:a i64)))) -> i64 (fx+ 1 2))",
				"(def g ((c (record (:a i64) &open r))) -> i64 (fx+ 1 2))",
				"(def h ((c (list (!record (:a i64))))) -> i64 (fx+ 1 2))",
				"(def k ((c record)) -> i64 (fx+ 1 2))",
				"(def sib ((x i64)) -> i64 7)",
			},
			nil,
			1,
			laws,
		),
		xaoStT15Chk(
			"t15-type-named-record-program-kept",
			alCat("(type record i64)\n", xaoStT15Sib()),
			[]any{"(fx+ 3 4)"},
			nil,
			0,
			laws,
		),
	)
}

// Source of the taint program: every `t*` def reads a value that may be a BigInt or float through a record field or
// an associated type projection, every `u*` def reads only fixnum-or-untyped values.
// local
func xaoStT15TaintSrc() string {
	return alCat("(type Config (record (:host str) (:port i64) (:n :opt int)))\n", "(type Deep (record (:j (record (:z num)))))\n", "(type Plain (record (:host str) (:port i64)))\n", "(struct Box (cfg (record (:v int))))\n", "(trait (Seq c) (:type Elem) (seq-head ((xs c)) -> (? Elem)))\n", "(impl (Seq str) (:type Elem int) (def seq-head ((xs str)) -> (? int) nil) ", "(def peek ((e Elem)) -> any (- (+ e 1) 1)))\n", "(def t1 ((c Config)) -> any (- (+ (get c ':n) 1) 1))\n", "(def t2 ((c Deep)) -> any (- (+ (get (get c ':j) ':z) 1) 1))\n", "(def (t3 c :where (Seq c)) ((xs c) (d (Elem c))) -> any (- (+ d 1) 1))\n", "(def t4 ((c (? Config))) -> any (- (+ (get c ':n) 1) 1))\n", "(def t5 ((b Box)) -> any (- (+ (get (box-cfg b) ':v) 1) 1))\n", "(def mk () -> (record (:v num)) (map ':v 1.5))\n", "(def t6 () -> any (- (+ (get (mk) ':v) 1) 1))\n", "(def t7 ((c Config)) -> any (let ((d c)) (- (+ (get d ':n) 1) 1)))\n", "(def t8 ((c (list (record (:k int))))) -> any (- (+ (get (car c) ':k) 1) 1))\n", "(def u1 ((c Plain)) -> any (- (+ (get c ':port) 1) 1))\n", "(def u2 (x) (- (+ x 1) 1))\n")
}

// Wave-T15 taint safety: the trusted float-unsound custom law fires on the `u*` defs and never on a `t*` def or the
// impl member reading an associated type.
// local
// !caps: (!io !fs-ro !try)
func xaoStT15Taint(laws any) bool {
	return xaoStT15Check(
		"t15-int-num-taint-through-records-and-assoc",
		xaoStT15TaintSrc(),
		[]any{
			"(def peek ((e elem)) -> any (- (+ e 1) 1))",
			"(def t1 ((c config)) -> any (- (+ (get c ':n) 1) 1))",
			"(def t2 ((c deep)) -> any (- (+ (get (get c ':j) ':z) 1) 1))",
			"(def (t3 c :where (seq c)) ((xs c) (d (elem c))) -> any (- (+ d 1) 1))",
			"(def t4 ((c (? config))) -> any (- (+ (get c ':n) 1) 1))",
			"(def t5 ((b box)) -> any (- (+ (get (box-cfg b) ':v) 1) 1))",
			"(def t6 nil -> any (- (+ (get (mk) ':v) 1) 1))",
			"(let ((d c)) (- (+ (get d ':n) 1) 1))",
			"(def t8 ((c (list (record (:k int))))) -> any (- (+ (get (car c) ':k) 1) 1))",
			"(def u1 ((c plain)) -> any (get c ':port))",
			"(def u2 (x) x)",
		},
		nil,
		2,
		0,
		xaoStT15Claws(laws),
		nil,
		true,
	)
}

// Wave-T15 taint classification at the declared-kind level.
// local
// !caps: !io
func xaoStT15TaintKinds() bool {
	al := alPut(alPut(map[any]any{}, "cfg", []any{alSym("alias"), nil, []any{alSym("record"), []any{alSym(":n"), alSym("int")}}}), xaoT15AssocKey("elem"), []any{alSym("alias"), nil, alSym("num")})
	return xaoStReport(
		"t15-declared-kind-taint",
		(alEq(xaoDeclaredTypeKindAl([]any{alSym("record"), []any{alSym(":n"), alSym("int")}}, al), alSym("num")) &&
			alEq(xaoDeclaredTypeKindAl(
				[]any{alSym("record"), []any{alSym(":n"), alSym(":opt"), alSym("number")}},
				al,
			), alSym("num")) &&
			alEq(xaoDeclaredTypeKindAl(alSym("cfg"), al), alSym("num")) &&
			alEq(xaoDeclaredTypeKindAl([]any{alSym("?"), alSym("cfg")}, al), alSym("num")) &&
			alEq(xaoDeclaredTypeKindAl([]any{alSym("elem"), alSym("c")}, al), alSym("num")) &&
			alEq(xaoDeclaredTypeKindAl([]any{alSym("m/elem"), alSym("c")}, al), alSym("num")) &&
			alEq(xaoDeclaredTypeKindAl(alSym("elem"), al), alSym("num")) &&
			alEq(xaoDeclaredTypeKind(
				[]any{
					alSym("!record"),
					[]any{alSym(":a"), []any{alSym("record"), []any{alSym(":b"), alSym("int")}}},
				},
			), alSym("num")) &&
			(xaoDeclaredTypeKindAl(
				[]any{alSym("record"), []any{alSym(":n"), alSym("i64")}, []any{alSym(":s"), alSym("str")}},
				al,
			) == nil) &&
			(xaoDeclaredTypeKindAl([]any{alSym("list"), alSym("i64")}, al) == nil) &&
			alEq(xaoDeclResultTaintKindAl([]any{alSym("record"), []any{alSym(":v"), alSym("int")}}, al), alSym("ret-num"))),
		"records reaching int/num and every projection fail closed; fixnum-only records do not",
	)
}

// Wave-T15 literal-get positives: map literals, make-map and put chains and map-get fold when every discarded value
// is pure and total; an impure selected value is kept (its effect still runs).
// local
// !caps: (!io !fs-ro !try)
func xaoStT15LitgetOk(laws any) bool {
	return xaoStT15Chk(
		"t15-litget-folds",
		alCat("(def a1 () -> i64 (get (map ':a 1 ':b 2) ':b))\n", "(def a2 ((x i64)) -> i64 (map-get (map-put (map-put (make-map) ':a x) ':b 3) ':a))\n", "(def a3 ((x i64) (y i64)) -> i64 (get (put (map ':a y) ':b x) ':b))\n", "(def a4 ((x i64)) -> any (get (map ':a (print x) ':b \"s\") ':a))\n", "(def a5 ((x i64)) -> any (get (map 'p x 'q nil) 'p))\n"),
		[]any{
			"(def a1 nil -> i64 2)",
			"(def a2 ((x i64)) -> i64 x)",
			"(def a3 ((x i64) (y i64)) -> i64 x)",
			"(def a4 ((x i64)) -> any (print x))",
			"(def a5 ((x i64)) -> any x)",
		},
		nil,
		5,
		laws,
	)
}

// Wave-T15 literal-get negatives: duplicate and case-folded duplicate keys, non-literal keys, absent keys, impure or
// trapping discarded values and every kind of shadowing keep the get untouched.
// local
// !caps: (!io !fs-ro !try)
func xaoStT15LitgetRej(laws any) bool {
	return xaoStT15Chk(
		"t15-litget-totality-and-shadow-safety",
		alCat("(def n1 ((x i64)) -> any (get (map ':a x ':a 2) ':a))\n", "(def n2 ((x i64)) -> any (get (map '|K| x 'k 2 ':b 3) ':b))\n", "(def n3 ((x i64) (k sym)) -> any (get (map k x ':b 2) ':b))\n", "(def n4 ((x i64)) -> any (get (map ':a x) ':zz))\n", "(def n5 ((x i64)) -> any (get (map ':a (print x) ':b 2) ':b))\n", "(def n6 ((x any)) -> any (get (map ':a (car x) ':b 2) ':b))\n", "(def n7 ((x i64) (get any)) -> any (get (map ':a x) ':a))\n", "(def n8 ((x i64)) -> any (let ((map (lambda (k v) 5))) (get (map ':a x) ':a)))\n", "(def n9 ((x i64)) -> any (get (map ':a x ':b (sys-time-ns)) ':a))\n", "(def n10 ((x i64)) -> any (get (map ':a x ':b 2) (quote :a) 7))\n", "(def n11 ((x i64)) -> any (quote (get (map ':a x) ':a)))\n"),
		[]any{
			"(get (map ':a x ':a 2) ':a)",
			"(get (map 'k x 'k 2 ':b 3) ':b)",
			"(get (map k x ':b 2) ':b)",
			"(get (map ':a x) ':zz)",
			"(get (map ':a (print x) ':b 2) ':b)",
			"(get (map ':a (car x) ':b 2) ':b)",
			"(def n7 ((x i64) (get any)) -> any (get (map ':a x) ':a))",
			"(let ((map (lambda (k v) 5))) (get (map ':a x) ':a))",
			"(get (map ':a x ':b (sys-time-ns)) ':a)",
			"(get (map ':a x ':b 2) ':a 7)",
			"'(get (map ':a x) ':a)",
		},
		nil,
		0,
		laws,
	)
}

// Wave-T15 literal-get under the certifying paths and against a top-level shadow: the law never fires under the
// Lean-certificate mode, under `--equiv-orig`, or when a program redefines a builtin it relies on.
// local
// !caps: (!io !fs-ro !try)
func xaoStT15LitgetModes(laws any) bool {
	src := "(def a1 () -> i64 (get (map ':a 1 ':b 2) ':b))\n"
	return xaoAllPass(
		xaoStT15Check(
			"t15-litget-off-under-lean-cert",
			src,
			[]any{"(get (map ':a 1 ':b 2) ':b)"},
			nil,
			0,
			0,
			laws,
			true,
			true,
		),
		xaoStT15Check(
			"t15-litget-off-under-equiv-orig",
			src,
			[]any{"(get (map ':a 1 ':b 2) ':b)"},
			nil,
			0,
			0,
			laws,
			nil,
			nil,
		),
		xaoStT15Chk(
			"t15-litget-off-when-top-level-shadowed",
			alCat("(def make-map () 7)\n", src),
			[]any{"(get (map ':a 1 ':b 2) ':b)"},
			nil,
			0,
			laws,
		),
		xaoStReport(
			"t15-equiv-orig-flag-parsed",
			func() any {
				r := xaoParseArgsLoop([]any{"--file", "x.aln", "--equiv-orig"}, xaoDefaultOpts())
				return alAnd(alHead(r), func() any { return alEq(alGet(alTail(r), "equiv-orig"), true) })
			}(),
			"--equiv-orig is a boolean alien-opt flag",
		),
		xaoStReport(
			"t15-litget-flag-reserved",
			alAnd(
				(alHead(xaoParseLawForms(
					[]any{
						[]any{
							alSym("law"),
							xaoT15LitgetFlag(),
							[]any{alSym("x")},
							[]any{alSym("fx+"), alSym("x"), 0},
							alSym("x"),
						},
					},
				)) == nil),
				func() any {
					return alAnd(
						xaoT15LitgetOnP(nil, alPut(map[any]any{}, xaoT15LitgetFlag(), true)),
						func() any {
							return ((xaoT15LitgetOnP(true, alPut(map[any]any{}, xaoT15LitgetFlag(), true)) == nil) &&
								(xaoT15LitgetOnP(nil, map[any]any{}) == nil))
						},
					)
				},
			),
			"the enabling sentinel cannot be forged by a custom law and is ignored under the Lean mode",
		),
	)
}

// Wave-T15 literal-get verifier: it accepts the rewrites the law makes and rejects forged ones.
// local
// !caps: !io
func xaoStT15LitgetVerifier() bool {
	sh := alPut(map[any]any{}, alSym("x"), true)
	iv := alPut(map[any]any{}, alSym("x"), alSym("fix"))
	return xaoStReport(
		"t15-litget-verifier",
		alAnd(
			xaoLitgetVerify(
				[]any{
					alSym("get"),
					[]any{
						alSym("map"),
						[]any{alSym("quote"), alSym(":a")},
						1,
						[]any{alSym("quote"), alSym(":b")},
						2,
					},
					[]any{alSym("quote"), alSym(":b")},
				},
				2,
				map[any]any{},
				map[any]any{},
				nil,
			),
			func() any {
				return alAnd(
					xaoLitgetVerify(
						[]any{
							alSym("f"),
							[]any{
								alSym("get"),
								[]any{alSym("map"), []any{alSym("quote"), alSym(":a")}, alSym("x")},
								[]any{alSym("quote"), alSym(":a")},
							},
						},
						[]any{alSym("f"), alSym("x")},
						sh,
						iv,
						nil,
					),
					func() any {
						return ((xaoLitgetVerify(
								[]any{
									alSym("get"),
									[]any{
										alSym("map"),
										[]any{alSym("quote"), alSym(":a")},
										1,
										[]any{alSym("quote"), alSym(":b")},
										2,
									},
									[]any{alSym("quote"), alSym(":b")},
								},
								1,
								map[any]any{},
								map[any]any{},
								nil,
							) == nil) &&
							(xaoLitgetVerify(
								[]any{
									alSym("get"),
									[]any{
										alSym("map"),
										[]any{alSym("quote"), alSym(":a")},
										1,
										[]any{alSym("quote"), alSym(":a")},
										2,
									},
									[]any{alSym("quote"), alSym(":a")},
								},
								1,
								map[any]any{},
								map[any]any{},
								nil,
							) == nil) &&
							(xaoLitgetVerify(
								[]any{
									alSym("get"),
									[]any{
										alSym("map"),
										[]any{alSym("quote"), alSym(":a")},
										1,
										[]any{alSym("quote"), alSym(":b")},
										[]any{alSym("car"), alSym("y")},
									},
									[]any{alSym("quote"), alSym(":a")},
								},
								1,
								map[any]any{},
								map[any]any{},
								nil,
							) == nil) &&
							(xaoLitgetVerify(
								[]any{
									alSym("quote"),
									[]any{
										alSym("get"),
										[]any{alSym("map"), []any{alSym("quote"), alSym(":a")}, 1},
										[]any{alSym("quote"), alSym(":a")},
									},
								},
								[]any{alSym("quote"), 1},
								map[any]any{},
								map[any]any{},
								nil,
							) == nil) &&
							(xaoLitgetVerify(
								[]any{
									alSym("let"),
									[]any{[]any{alSym("get"), alSym("car")}},
									[]any{
										alSym("get"),
										[]any{alSym("map"), []any{alSym("quote"), alSym(":a")}, 1},
										[]any{alSym("quote"), alSym(":a")},
									},
								},
								[]any{alSym("let"), []any{[]any{alSym("get"), alSym("car")}}, 1},
								map[any]any{},
								map[any]any{},
								nil,
							) == nil) &&
							(xaoLitgetVerify(
								[]any{alSym("g"), 1, 2},
								[]any{alSym("g"), 1},
								map[any]any{},
								map[any]any{},
								nil,
							) == nil))
					},
				)
			},
		),
		"independent re-check of every literal-get rewrite",
	)
}

// Adversarial-review regressions (T15-VLO red team): binder scoping of the literal-get law (a rebound i64 name, a
// `bind` producer, lambda type annotations), a module-qualified `:where` header shadowing builtins, and taint through
// nested associated types, module-scoped record aliases and generic structs holding records.
// local
// !caps: (!io !fs-ro !try)
func xaoStT15Review(laws any) bool {
	return xaoAllPass(
		xaoStT15Chk(
			"t15-review-litget-binder-scope",
			alCat("(def boom ((x i64)) -> i64 (let ((x \"nf\")) (get (map ':a (fx+ x 1) ':b 42) ':b)))\n", "(def f () (bind (a b) (values (get (map ':k a ':m 1) ':m) 2) (+ a b)))\n", "(def g () (lambda ((x i64)) (get (map ':a i64 ':b 2) ':b)))\n", xaoStT15Sib()),
			[]any{
				"(get (map ':a (fx+ x 1) ':b 42) ':b)",
				"(values (get (map ':k a ':m 1) ':m) 2)",
				"(get (map ':a i64 ':b 2) ':b)",
				"(def sib ((x i64)) -> i64 7)",
			},
			nil,
			1,
			laws,
		),
		xaoStT15Chk(
			"t15-review-qualified-where-shadow",
			alCat("(module M (export Seq seq-len) (trait (Seq c) (seq-len ((xs c)) -> i64)) (impl (Seq str) (def seq-len ((xs str)) -> i64 (len xs))))\n", "(def (get c :where (M/Seq c)) ((m any) (k any)) -> i64 99)\n(def (fx+ c :where (M/Seq c)) ((a i64) (b i64)) -> i64 777)\n", "(def f () -> i64 (get (map ':a 1 ':b 2) ':b))\n(def g () -> i64 (fx+ 1 2))\n"),
			[]any{"(def f nil -> i64 (get (map ':a 1 ':b 2) ':b))", "(def g nil -> i64 (fx+ 1 2))"},
			nil,
			0,
			laws,
		),
		xaoStT15Check(
			"t15-review-taint-nested-assoc-scoped-alias-generic-struct",
			alCat("(trait (Seq c) (:type Elem) (seq-head ((xs c)) -> (? Elem)))\n", "(impl (Seq str) (:type Elem num) (def seq-head ((xs str)) -> (? num) 1.5))\n", "(def (f c :where (Seq c)) ((xs c) (d (? (Elem c)))) -> any (- (+ d 1) 1))\n", "(def (g c :where (Seq c)) ((xs c)) -> any (- (+ (seq-head xs) 1) 1))\n", "(module M (export Cfg) (type Inner num) (type Cfg (record (:n Inner))))\n(type Outer (record (:c M/Cfg)))\n", "(def h ((o Outer)) -> any (- (+ (get (get o ':c) ':n) 1) 1))\n", "(struct (Box a) (r (record (:v a))))\n(def k ((b (Box num))) -> any (- (+ (get (box-r b) ':v) 1) 1))\n", "(def u2 (x) (- (+ x 1) 1))\n"),
			[]any{
				"(def (f c :where (seq c)) ((xs c) (d (? (elem c)))) -> any (- (+ d 1) 1))",
				"(def (g c :where (seq c)) ((xs c)) -> any (- (+ (seq-head xs) 1) 1))",
				"(def h ((o outer)) -> any (- (+ (get (get o ':c) ':n) 1) 1))",
				"(def k ((b (box num))) -> any (- (+ (get (box-r b) ':v) 1) 1))",
				"(def u2 (x) x)",
			},
			nil,
			1,
			0,
			xaoStT15Claws(laws),
			nil,
			true,
		),
	)
}

// Wave-T15 gate for alien-opt: acceptance, rejection, taint safety and literal-get totality/mode safety.
// !caps: (!io !fs-ro !try)
func xaoStTestT15(laws any) bool {
	return xaoAllPass(
		xaoStT15TraitsOk(laws),
		xaoStT15TraitsRej(laws),
		xaoStT15RecGrammar(),
		xaoStT15Records(laws),
		xaoStT15Taint(laws),
		xaoStT15TaintKinds(),
		xaoStT15LitgetOk(laws),
		xaoStT15LitgetRej(laws),
		xaoStT15LitgetModes(laws),
		xaoStT15LitgetVerifier(),
		xaoStT15Review(laws),
	)
}

