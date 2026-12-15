// [Alien pure view (go) | 39 fns, 0 structs | 37 effectful]
// effects: sys-exec=3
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
func alVecFromList(xs any) []any {
	if s, ok := xs.([]any); ok {
		out := make([]any, len(s))
		copy(out, s)
		return out
	}
	var out []any
	for p, ok := xs.(AlPair); ok; p, ok = xs.(AlPair) {
		out = append(out, p.Head)
		xs = p.Tail
	}
	return out
}
func alLen(v any) int64 {
	switch x := v.(type) {
	case string:
		return int64(len(x))
	case []any:
		return int64(len(x))
	case []float64:
		return int64(len(x))
	case []int64:
		return int64(len(x))
	case []float32:
		return int64(len(x))
	case []int32:
		return int64(len(x))
	case []uint8:
		return int64(len(x))
	case map[any]any:
		return int64(len(x))
	case AlPair:
		var n int64
		cur := v
		for p, ok := cur.(AlPair); ok; p, ok = cur.(AlPair) {
			n++
			cur = p.Tail
		}
		if s, ok := cur.([]any); ok {
			n += int64(len(s))
		}
		return n
	default:
		return 0
	}
}
func alSub(s any, i, j int64) any {
	switch x := s.(type) {
	case string:
		return x[i:j]
	case []any:
		return x[i:j]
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
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Dispatches a single built-in self-test suite by short name across all 18 verification suites.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeRunSuiteByName(nm any) any {
	if alEqual(nm, "vec") {
		return xaeTestVec()
	} else if alEqual(nm, "mv") {
		return xaeTestMv()
	} else if alEqual(nm, "fx") {
		return xaeTestFx()
	} else if alEqual(nm, "case") {
		return xaeTestCase()
	} else if alEqual(nm, "pmap") {
		return xaeTestPmap()
	} else if alEqual(nm, "bytes") {
		return xaeTestBytes()
	} else if alEqual(nm, "str") {
		return xaeTestStr()
	} else if alEqual(nm, "vis") {
		return xaeTestVis()
	} else if alEqual(nm, "jit") {
		return xaeTestJit()
	} else if alEqual(nm, "actor") {
		return xaeTestActor()
	} else if alEqual(nm, "dist") {
		return xaeTestDist()
	} else if alEqual(nm, "sys") {
		return xaeTestSys()
	} else if alEqual(nm, "v2") {
		return xaeTestV2()
	} else if alEqual(nm, "sprint234") {
		return xaeTestSprint234()
	} else if alEqual(nm, "t9c") {
		return xaeTestT9c()
	} else if alEqual(nm, "t11") {
		return xaeTestT11()
	} else if alEqual(nm, "t12") {
		return xaeTestT12()
	} else if alEqual(nm, "t15") {
		return xaeTestT15()
	} else if alEqual(nm, "t18") {
		return xaeTestT18()
	} else if alEqual(nm, "t18c") {
		return xaeTestT18c()
	} else if alEqual(nm, "t18b") {
		return xaeTestT18b()
	} else if alEqual(nm, "t21c") {
		return xaeTestT21c()
	} else if alEqual(nm, "t21a") {
		return xaeTestT21a()
	} else if alEqual(nm, "parity") {
		return xaeTestParity()
	} else {
		return nil
	}
}

// An error (or return-val unwinding) must not leave stale recursion-depth /
// pending-return-check state behind in a reused environment.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityStateReuse() any {
	ok, _, env := xaeTryRunEx(
	"(def deep (n) (if (= n 0) 0 (+ 1 (deep (- n 1))))) (def tt ((n i64)) -> i64 (if (= n 0) 0 (+ 1 (tt (- n 1)))))",
	xaeMakeEnv(),
)
	return alAnd(
		ok,
		func() any {
			return alAnd(
				xaeAssertErr("par-state-1", "(deep 1000000)", env),
				func() any {
					return alAnd(
						xaeAssertErr("par-state-2", "(tt 1000000)", env),
						func() any {
							return alAnd(
								xaeAssertErr("par-state-3", "(tt \"x\")", env),
								func() any {
									return xaeAssertRun(
										"par-state-4",
										"(list (deep 3000) (tt 3000) (catch-return (+ 1 (return-val 5))))",
										[]any{3000, 3000, 5},
										env,
									)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Suite 15: compiled-runtime parity regressions (reference evaluator must agree with AOT)
// Error-message wording parity with the compiled runtime (DF-7 / DF-11 / apply limit / arity / string-append).
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityErrorWording() any {
	return xaeCheckEval(
		"par-err-wording",
		"(def id (x) x)\n     (def two (a b) (+ a b))\n     (def ti ((x i64)) (+ x 1))\n     (def il (n acc) (if (<= n 0) acc (il (- n 1) (cons n acc))))\n     (def rt-msg (e) (if (and (vecp e) (eq (at e 0) 'err)) (at e 1) e))\n     (list\n       (rt-msg (xa-try (lambda () (parse-lisp (id nil)))))\n       (rt-msg (xa-try (lambda () (apply two (il 1031 nil)))))\n       (rt-msg (xa-try (lambda () (apply (lambda (x) x) 1 (il 1031 nil)))))\n       (rt-msg (xa-try (lambda () (apply (id car) (il 1031 nil)))))\n       (rt-msg (xa-try (lambda () (apply string-append (il 1100 nil)))))\n       (rt-msg (xa-try (lambda () (apply cat (il 1100 nil)))))\n       (rt-msg (xa-try (lambda () (apply append (il 1 nil) (il 1100 nil)))))\n       (rt-msg (xa-try (lambda () (string-append (id 5) \"a\"))))\n       (rt-msg (xa-try (lambda () (cat (id 5)))))\n       (rt-msg (xa-try (lambda () (funcall (id two) 1))))\n       (rt-msg (xa-try (lambda () (funcall (id two) 1 2 3))))\n       (rt-msg (xa-try (lambda () (funcall (lambda (a) a)))))\n       (rt-msg (xa-try (lambda () ((id (lambda (a) a)) 1 2))))\n       (rt-msg (xa-try (lambda () (apply (id two) (cons 1 2)))))\n       (rt-msg (xa-try (lambda () ((id 5) 1))))\n       (rt-msg (xa-try (lambda () (ti (id \"s\")))))\n       (rt-msg (xa-try (lambda () (vec-ref (vec 1 2) (id 5)))))\n       (rt-msg (xa-try (lambda () (+ 1 (id \"a\")))))\n       (rt-msg (xa-try (lambda () (map-get (id 5) 1))))\n       (rt-msg (xa-try (lambda () (i64-vec-make (id -1) 0))))\n       (rt-msg (xa-try (lambda () (u8-vec-make (id 999999999) 0))))\n       (rt-msg (xa-try (lambda () (i64-vec-ref (id (vec 1)) 0))))\n       (rt-msg (xa-try (lambda () (f64-vec-sum (id 5)))))\n       (rt-msg (xa-try (lambda () (u8-vec-ref (id \"s\") 0))))\n       (rt-msg (xa-try (lambda () (f64-vec-scale (f64-vec-from-list (list 1.5)) (id 2)))))\n       (rt-msg (xa-try (lambda () (f64-vec-axpy (id \"s\") (f64-vec-from-list (list 1.5)) (f64-vec-from-list (list 1.5))))))\n       (rt-msg (xa-try (lambda () (len (id 5)))))\n       (rt-msg (xa-try (lambda () (error \"user boom\")))))",
		[]any{
			"Expected string\n",
			"Arity mismatch: apply of two with more than 1030 arguments exceeds the apply argument limit of 1030 (only +, *, list, vec, append and string-append accept longer lists)\n",
			"Arity mismatch: apply of function with more than 1030 arguments exceeds the apply argument limit of 1030 (only +, *, list, vec, append and string-append accept longer lists)\n",
			"Arity mismatch: apply of function with more than 1030 arguments exceeds the apply argument limit of 1030 (only +, *, list, vec, append and string-append accept longer lists)\n",
			"string-append expects strings, got integer\n",
			"string-append expects strings, got integer\n",
			"append expects lists, got integer\n",
			"Expected string\n",
			"Expected string\n",
			"Arity mismatch: two expects 2 arguments, got 1\n",
			"Arity mismatch: two expects 2 arguments, got 3\n",
			"Arity mismatch: function expects 1 argument, got 0\n",
			"Arity mismatch: function expects 1 argument, got 2\n",
			"apply expects a proper list as its last argument, got integer\n",
			"Not callable\n",
			"Type error: expected i64, got string\n",
			"Index out of bounds\n",
			"Expected integer\n",
			"Expected map\n",
			"Vector size out of range (valid sizes are 0 to 33554432 elements)\n",
			"Vector size out of range (valid sizes are 0 to 268435456 elements)\n",
			"i64-vec operation expects an i64-vec, got vec\n",
			"f64-vec operation expects an f64-vec, got integer\n",
			"u8-vec operation expects a u8-vec, got string\n",
			"expected an f64 value, got integer\n",
			"expected an f64 value, got string\n",
			"len expects str, vec, map, slice, or list, got integer\n",
			"user boom",
		},
	)
}

// Protect the runtime twins across def/struct/data/defmacro spellings, including mixed-case generic headers.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeTestReservedTwins() any {
	env := xaeMakeEnv()
	return alAnd(
		xaeAssertErrMsg(
			"reserved-pvec-p",
			"(def xa-pvec-ok-p (x) nil)",
			"Reserved internal name: xa-pvec-ok-p",
			env,
		),
		func() any {
			return alAnd(
				xaeAssertErrMsg(
					"reserved-pvec-len",
					"(defun xa-pvec-len (x) nil)",
					"Reserved internal name: xa-pvec-len",
					env,
				),
				func() any {
					return alAnd(
						xaeAssertErrMsg(
							"reserved-pvec-ref",
							"(def- xa-pvec-ref (x i) nil)",
							"Reserved internal name: xa-pvec-ref",
							env,
						),
						func() any {
							return alAnd(
								xaeAssertErrMsg(
									"reserved-parse",
									"(defun-local (|XA-Std-Parse-Lisp-Try| a) ((x a)) x)",
									"Reserved internal name:",
									env,
								),
								func() any {
									return alAnd(
										xaeAssertErrMsg(
											"reserved-data-parse",
											"(data Fake (xa-std-parse-lisp-try (x any)))",
											"Reserved internal name: xa-std-parse-lisp-try",
											env,
										),
										func() any {
											return alAnd(
												xaeAssertErrMsg(
													"reserved-data-pvec-len",
													"(data Fake (xa-pvec-len (x any)))",
													"Reserved internal name: xa-pvec-len",
													env,
												),
												func() any {
													return alAnd(
														xaeAssertErrMsg(
															"reserved-data-pvec-pred",
															"(data xa-pvec-ok (V))",
															"Reserved internal name: xa-pvec-ok-p",
															env,
														),
														func() any {
															return alAnd(
																xaeAssertErrMsg(
																	"reserved-data-var-pred",
																	"(data Fake (xa-pvec-ok (x any)))",
																	"Reserved internal name: xa-pvec-ok-p",
																	env,
																),
																func() any {
																	return alAnd(
																		xaeAssertErrMsg(
																			"reserved-data-field-acc",
																			"(data Fake (xa-pvec (ref any)))",
																			"Reserved internal name: xa-pvec-ref",
																			env,
																		),
																		func() any {
																			return alAnd(
																				xaeAssertErrMsg(
																					"reserved-struct-pred",
																					"(struct xa-pvec-ok (v i64))",
																					"Reserved internal name: xa-pvec-ok-p",
																					env,
																				),
																				func() any {
																					return alAnd(
																						xaeAssertErrMsg(
																							"reserved-struct-pvec-acc",
																							"(struct xa-pvec (len i64) (ref i64))",
																							"Reserved internal name: xa-pvec-len",
																							env,
																						),
																						func() any {
																							return alAnd(
																								xaeAssertErrMsg(
																									"reserved-struct-parse-acc",
																									"(struct xa-std-parse-lisp (try i64))",
																									"Reserved internal name: xa-std-parse-lisp-try",
																									env,
																								),
																								func() any {
																									return alAnd(
																										xaeAssertErrMsg(
																											"reserved-defmacro-pvec",
																											"(defmacro xa-pvec-len (x) 999) (xa-pvec-len (pvec-empty))",
																											"reserved name",
																											env,
																										),
																										func() any {
																											return xaeAssertRun(
																												"public-pvec-override",
																												"(def pvec-len (pv) 987) (list (pvec-len (pvec-empty)) (xa-pvec-len (pvec-empty)))",
																												[]any{987, 0},
																												env,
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
}

// Check reserved names, lenient conversions, integer index guards, and packed arithmetic.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeTestParityBuiltins() any {
	return alAnd(
		xaeTestReservedTwins(),
		func() any {
			return alAnd(
				xaeCheckEval(
					"par-seq-nonlist",
					"(list (at \"abc\" 0) (at \"abc\" -1) (at (list 1 2 3) -1) (at (list 1 2 3) 1) (length (cons 1 2)) (length 5) (length \"abc\") (length nil) (append 1 (list 2)) (append (cons 1 2) (list 3)) (reverse (cons 1 2)) (reverse 5) (char-code \"\") (char-code \"A\") (len (cons 1 2)))",
					[]any{97, 99, nil, 2, 1, 0, 3, 0, []any{2}, []any{1, 3}, []any{1}, nil, 0, 65, 1},
				),
				func() any {
					return alAnd(
						xaeCheckEval(
							"par-int-lenient",
							"(list (int \"12\") (int \"abc\") (int \"\") (int \"12abc\") (int \" 12\") (int \"-\") (int \"1.5\") (int \"+5\") (int \"-0\") (int \"00012\") (int \"--5\") (int \"99999999999999999999999\") (int \"-123456789012345678901234567890x\") (string-to-number \"12\") (string-to-number \"abc\") (string-to-number \"-5\") (string-to-number \"+5\") (string-to-number \"1e3\") (string-to-number \"\"))",
							[]any{
								12,
								0,
								0,
								12,
								12,
								0,
								1,
								5,
								0,
								12,
								0,
								alBigInt("99999999999999999999999"),
								alBigInt("-123456789012345678901234567890"),
								12,
								0,
								-5,
								5,
								1,
								0,
							},
						),
						func() any {
							return alAnd(
								xaeCheckEval(
									"par-lenient-lists",
									"(list (f64->str 1) (f64->int 7) (f64-vec-ref (f64-vec-from-list (list 1 2 3)) -1) (mapp (map-from-pairs 5)) (eq \"ab\" \"ab\") (eq 100000000000000000000 100000000000000000000) (eq (cat \"a\" \"b\") \"ab\"))",
									[]any{"1.0", 7, f64("3.0"), true, true, true, nil},
								),
								func() any {
									return alAnd(
										xaeCheckError("par-df10-bytes-concat-nonlist", "(bytes-concat 5)"),
										func() any {
											return alAnd(
												xaeCheckError("par-df10-bytes-concat-improper", "(bytes-concat (cons \"a\" 5))"),
												func() any {
													return alAnd(
														xaeCheckErrorMsg("w3-f64-vec-make-size", "(f64-vec-make -1 0.0)", "Vector size out of range"),
														func() any {
															return alAnd(
																xaeCheckErrorMsg(
																	"w3-f64-vec-make-fill",
																	"(f64-vec-make 3 \"x\")",
																	"expected an f64 value, got string",
																),
																func() any {
																	return alAnd(
																		xaeCheckErrorMsg("w3-xxh32-not-str", "(bytes-xxh32 7 0 0 0)", "Expected string"),
																		func() any {
																			return alAnd(
																				xaeCheckErrorMsg("w3-xxh64-not-int", "(bytes-xxh64 \"abc\" 0 1.5 0)", "Expected integer"),
																				func() any {
																					return alAnd(
																						xaeCheckErrorMsg("w3-xxh64-low-oob", "(bytes-xxh64-low \"abc\" 2 1 0)", "Index out of bounds"),
																						func() any {
																							return alAnd(
																								xaeCheckEval("r2-crc32-ieee-str", "(crc32-ieee-str 0 \"123456789\" 0 9)", 3421780262),
																								func() any {
																									return alAnd(
																										xaeCheckEval(
																											"r2-crc32-ieee-u8",
																											"(crc32-ieee-u8-vec 0 (u8-vec-from-list '(49 50 51 52 53 54 55 56 57)) 0 9)",
																											3421780262,
																										),
																										func() any {
																											return alAnd(
																												xaeCheckEval(
																													"r3-adler32-update",
																													"(list (adler32-update 1 \"Wikipedia\" 0 9) (adler32-update 1 (u8-vec-from-list '(87 105 107 105 112 101 100 105 97)) 0 9))",
																													[]any{300286872, 300286872},
																												),
																												func() any {
																													return alAnd(
																														xaeCheckEval(
																															"r3-adler32-combine",
																															"(adler32-combine (adler32-update 1 \"Wiki\" 0 4) (adler32-update 1 \"pedia\" 0 5) 5)",
																															300286872,
																														),
																														func() any {
																															return alAnd(
																																xaeCheckErrorMsg("r2-crc32-ieee-oob", "(crc32-ieee-str 0 \"abc\" 2 2)", "Index out of bounds"),
																																func() any {
																																	return alAnd(
																																		xaeCheckErrorMsg("r3-adler32-bad-seed", "(adler32-update 65521 \"\" 0 0)", "non-canonical"),
																																		func() any {
																																			return alAnd(
																																				xaeCheckErrorMsg("r3-adler32-neg-len2", "(adler32-combine 1 1 -1)", "non-negative"),
																																				func() any {
																																					return alAnd(
																																						xaeCheckEval(
																																							"r1-u8-word-roundtrip",
																																							"(let* ((v0 (u8-vec-make 16 0)) (v1 (u8-vec-set-u16 v0 0 -1)) (v2 (u8-vec-set-u32 v1 2 305419896)) (v3 (u8-vec-set-u56 v2 9 -1)) (v4 (u8-vec-fill v3 6 3 -86)) (v5 (u8-vec-copy v4 1 v4 0 5))) (list (u8-vec-u16-at v3 0) (u8-vec-u32-at v3 2) (u8-vec-u56-at v3 9) (u8-vec-ref v4 6) (u8-vec-ref v5 2) (u8-vec-ref v0 0)))",
																																							[]any{65535, 305419896, 72057594037927935, 170, 255, 0},
																																						),
																																						func() any {
																																							return alAnd(
																																								xaeCheckErrorMsg("r1-u8-u56-oob", "(u8-vec-u56-at (u8-vec-make 7 0) 1)", "Index out of bounds"),
																																								func() any {
																																									return alAnd(
																																										xaeCheckErrorMsg(
																																											"r1-u8-set-bad-val",
																																											"(u8-vec-set-u32 (u8-vec-make 8 0) 0 \"bad\")",
																																											"Expected integer",
																																										),
																																										func() any {
																																											return alAnd(
																																												xaeCheckErrorMsg(
																																													"r1-u8-copy-neg",
																																													"(u8-vec-copy (u8-vec-make 4 0) 0 (u8-vec-make 4 0) 0 -1)",
																																													"Index out of bounds",
																																												),
																																												func() any {
																																													return alAnd(
																																														xaeCheckErrorMsg(
																																															"r1-u8-fill-bad-byte",
																																															"(u8-vec-fill (u8-vec-make 4 0) 0 0 \"x\")",
																																															"Expected integer",
																																														),
																																														func() any {
																																															return alAnd(
																																																xaeCheckError("par-df10-string-join-nonlist", "(string-join 5 \",\")"),
																																																func() any {
																																																	return alAnd(
																																																		xaeCheckError("par-df10-string-join-improper", "(string-join (cons \"a\" 5) \",\")"),
																																																		func() any {
																																																			return alAnd(
																																																				xaeCheckError("par-df10-slice-eq-nonstring-a", "(slice-eq 1 \"a\")"),
																																																				func() any {
																																																					return alAnd(
																																																						xaeCheckError("par-df10-slice-eq-nonstring-b", "(slice-eq \"a\" 1)"),
																																																						func() any {
																																																							return alAnd(
																																																								xaeCheckError("par-bigidx-nth", "(nth 100000000000000000000 (list 1 2))"),
																																																								func() any {
																																																									return alAnd(
																																																										xaeCheckError("par-bigidx-sub", "(sub \"hello\" 0 100000000000000000000)"),
																																																										func() any {
																																																											return alAnd(
																																																												xaeCheckError("par-bigidx-substring", "(substring \"hello\" 100000000000000000000 2)"),
																																																												func() any {
																																																													return alAnd(
																																																														xaeCheckError("par-bigidx-string-find", "(string-find \"hello\" \"l\" 100000000000000000000)"),
																																																														func() any {
																																																															return alAnd(
																																																																xaeCheckError("par-bigidx-elt", "(elt (list 1) 100000000000000000000)"),
																																																																func() any {
																																																																	return alAnd(
																																																																		xaeCheckError("par-bigidx-at", "(at (list 1) 100000000000000000000)"),
																																																																		func() any {
																																																																			return alAnd(
																																																																				xaeCheckError("par-bigidx-fx+", "(fx+ 1 100000000000000000000)"),
																																																																				func() any {
																																																																					return alAnd(
																																																																						xaeCheckError("par-bigidx-fxshl-dynamic", "(let ((n 100000000000000000000)) (fxshl 1 n))"),
																																																																						func() any {
																																																																							return alAnd(
																																																																								xaeCheckEval("par-bigidx-fxshl-literal-masked", "(fxshl 1 100000000000000000003)", 8),
																																																																								func() any {
																																																																									return alAnd(
																																																																										xaeCheckEval("par-bigidx-fxshr-literal-neg-masked", "(fxshr -1024 -100000000000000000001)", -1),
																																																																										func() any {
																																																																											return alAnd(
																																																																												xaeCheckError("par-bigidx-fx<", "(fx< 0 100000000000000000000)"),
																																																																												func() any {
																																																																													return alAnd(
																																																																														xaeCheckError(
																																																																															"par-bigidx-bytes-find-byte",
																																																																															"(bytes-find-byte \"hello\" 100000000000000000000 1)",
																																																																														),
																																																																														func() any {
																																																																															return alAnd(
																																																																																xaeCheckError("par-bigidx-bytes-skip-ws", "(bytes-skip-ws \"hello\" 100000000000000000000)"),
																																																																																func() any {
																																																																																	return alAnd(
																																																																																		xaeCheckError("par-f64-vec-scale-int", "(f64-vec-scale (f64-vec-from-list (list (f64 1))) 5)"),
																																																																																		func() any {
																																																																																			return alAnd(
																																																																																				xaeCheckError(
																																																																																					"par-f64-vec-axpy-int",
																																																																																					"(f64-vec-axpy 1 (f64-vec-from-list (list (f64 1))) (f64-vec-from-list (list (f64 1))))",
																																																																																				),
																																																																																				func() any {
																																																																																					return xaeCheckEval(
																																																																																						"par-i32-dot-exact",
																																																																																						"(list (i32-vec-dot (i32-vec-from-list (list 2147483647 2147483647 2147483647)) (i32-vec-from-list (list 2147483647 2147483647 2147483647))) (i32-vec-dot (i32-vec-from-list (list -2147483648 -2147483648)) (i32-vec-from-list (list -2147483648 -2147483648))))",
																																																																																						[]any{alBigInt("13835058042397261827"), alBigInt("9223372036854775808")},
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
					)
				},
			)
		},
	)
}

// Check runtime type guards, tail calls, and evaluator depth and error handling.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeTestParityGuardsAndDepth() any {
	return alAnd(
		xaeCheckEval(
			"par-typed-ok",
			"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (list (lit-n (Lit 5)) (lit-n (add-l (Add (Lit 1) (Lit 2)))) (nm-s (Nm \"a\")) (fl-f (Fl (f64 2))) (ls-x (Ls nil)) (ls-x (Ls (list 1))) (pt-x (make-pt 3 \"a\")) (pt-s (pt-with-s (make-pt 3 \"a\") \"b\")) (iq-a (make-iq 1152921504606846976)) (fv-v (make-fv (f64-vec-from-list nil))) (zero-p (Zero)))",
			[]any{
				5,
				1,
				"a",
				f64("2.0"),
				nil,
				[]any{1},
				3,
				"b",
				1152921504606846976,
				alVecFromList(nil),
				true,
			},
		),
		func() any {
			return alAnd(
				xaeCheckError(
					"par-typed-data-ctor-str",
					"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (Lit (id \"s\"))",
				),
				func() any {
					return alAnd(
						xaeCheckError(
							"par-typed-data-ctor-nil",
							"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (Lit (id nil))",
						),
						func() any {
							return alAnd(
								xaeCheckError(
									"par-typed-data-ctor-big",
									"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (Lit (id 1152921504606846976))",
								),
								func() any {
									return alAnd(
										xaeCheckError(
											"par-typed-data-ctor-nested",
											"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (Add (Lit 1) (id 2))",
										),
										func() any {
											return alAnd(
												xaeCheckError(
													"par-typed-data-ctor-str-field",
													"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (Nm (id 5))",
												),
												func() any {
													return alAnd(
														xaeCheckError(
															"par-typed-data-ctor-f64",
															"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (Fl (id 5))",
														),
														func() any {
															return alAnd(
																xaeCheckError(
																	"par-typed-data-ctor-list",
																	"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (Ls (id 1))",
																),
																func() any {
																	return alAnd(
																		xaeCheckError(
																			"par-typed-struct-ctor",
																			"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (make-pt (id \"x\") \"a\")",
																		),
																		func() any {
																			return alAnd(
																				xaeCheckError(
																					"par-typed-struct-ctor2",
																					"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (make-pt 1 (id 2))",
																				),
																				func() any {
																					return alAnd(
																						xaeCheckError(
																							"par-typed-struct-with",
																							"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (pt-with-x (make-pt 1 \"a\") (id \"z\"))",
																						),
																						func() any {
																							return alAnd(
																								xaeCheckError(
																									"par-typed-raw-i64-big",
																									"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (make-iq (id 100000000000000000000))",
																								),
																								func() any {
																									return alAnd(
																										xaeCheckError(
																											"par-typed-f64vec-field",
																											"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (make-fv (id \"hello\"))",
																										),
																										func() any {
																											return alAnd(
																												xaeCheckError(
																													"par-typed-forged-accessor",
																													"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (lit-n (id (vec-set (Lit 5) 1 \"evil\")))",
																												),
																												func() any {
																													return alAnd(
																														xaeCheckError(
																															"par-typed-forged-add",
																															"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (add-l (id (vec-set (Add (Lit 1) (Lit 2)) 1 5)))",
																														),
																														func() any {
																															return alAnd(
																																xaeCheckError(
																																	"par-typed-forged-struct",
																																	"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (pt-x (id (vec-set (make-pt 1 \"a\") 1 \"evil\")))",
																																),
																																func() any {
																																	return alAnd(
																																		xaeCheckError(
																																			"par-typed-wrong-struct",
																																			"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (pt-x (id (Lit 1)))",
																																		),
																																		func() any {
																																			return alAnd(
																																				xaeCheckError(
																																					"par-typed-wrong-data",
																																					"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (lit-n (id 5))",
																																				),
																																				func() any {
																																					return alAnd(
																																						xaeCheckError(
																																							"par-typed-param",
																																							"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (def f1 ((x i64)) x) (f1 (id \"a\"))",
																																						),
																																						func() any {
																																							return alAnd(
																																								xaeCheckError(
																																									"par-typed-param-struct",
																																									"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (def f2 ((p Pt)) 1) (f2 (id (Lit 1)))",
																																								),
																																								func() any {
																																									return alAnd(
																																										xaeCheckError(
																																											"par-typed-param-data",
																																											"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (def f3 ((e Expr)) 1) (f3 (id nil))",
																																										),
																																										func() any {
																																											return alAnd(
																																												xaeCheckError(
																																													"par-typed-return",
																																													"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (def f4 (x) -> i64 x) (f4 (id \"a\"))",
																																												),
																																												func() any {
																																													return alAnd(
																																														xaeCheckError(
																																															"par-typed-return-tail",
																																															"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (def f5 (x) -> i64 (f6 x)) (def f6 (x) -> str x) (f5 (id 5))",
																																														),
																																														func() any {
																																															return alAnd(
																																																xaeCheckEval(
																																																	"par-typed-match-unchecked",
																																																	"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (list (match (id (vec-set (Lit 5) 1 \"evil\")) ((Lit n) n) (_ 0)) (let ((p (id 7))) p))",
																																																	[]any{"evil", 7},
																																																),
																																																func() any {
																																																	return alAnd(
																																																		xaeCheckEval(
																																																			"par-typed-tco",
																																																			"(data Expr (Lit (n i64)) (Add (l Expr) (r Expr)) (Nm (s str)) (Fl (f f64)) (Ls (x list)) (Zero)) (struct Pt (x i64) (s str)) (struct Iq (a i64)) (struct Fv (v f64-vec)) (def id (x) x) (def lp ((n i64) (acc i64)) -> i64 (if (= n 0) acc (lp (- n 1) (+ acc 1)))) (def ev1 ((n i64)) -> i64 (if (= n 0) 0 (od1 (- n 1)))) (def od1 ((n i64)) -> i64 (if (= n 0) 1 (ev1 (- n 1)))) (list (lp 300000 0) (ev1 300001))",
																																																			[]any{300000, 1},
																																																		),
																																																		func() any {
																																																			return alAnd(
																																																				xaeCheckEval(
																																																					"par-deep-ok",
																																																					"(def deep (n) (if (= n 0) 0 (+ 1 (deep (- n 1))))) (deep 3000)",
																																																					3000,
																																																				),
																																																				func() any {
																																																					return alAnd(
																																																						xaeCheckError(
																																																							"par-deep-overflow",
																																																							"(def deep (n) (if (= n 0) 0 (+ 1 (deep (- n 1))))) (deep 1000000)",
																																																						),
																																																						func() any {
																																																							return alAnd(
																																																								xaeCheckError("par-unary-sub-f64", "(- (f64 \"1.5\"))"),
																																																								func() any {
																																																									return alAnd(
																																																										xaeCheckError("par-if-extra-args", "(if t 1 2 3)"),
																																																										func() any {
																																																											return alAnd(
																																																												xaeCheckError(
																																																													"par-deep-overflow-let",
																																																													"(def deep (n) (if (= n 0) 0 (let ((r (deep (- n 1)))) (+ r 1)))) (deep 1000000)",
																																																												),
																																																												func() any {
																																																													return alAnd(
																																																														xaeCheckError(
																																																															"par-deep-overflow-typed",
																																																															"(def deep ((n i64)) -> i64 (if (= n 0) 0 (+ 1 (deep (- n 1))))) (deep 1000000)",
																																																														),
																																																														func() any {
																																																															return alAnd(
																																																																xaeCheckError(
																																																																	"par-deep-overflow-pmap",
																																																																	"(def deep (n) (if (= n 0) 0 (+ 1 (car (pmap deep (list (- n 1))))))) (deep 1000000)",
																																																																),
																																																																func() any {
																																																																	return alAnd(
																																																																		xaeCheckEval(
																																																																			"par-deep-recovers",
																																																																			"(def deep (n) (if (= n 0) 0 (+ 1 (deep (- n 1))))) (list (vec-ref (xa-try (lambda () (deep 1000000))) 0) (deep 100))",
																																																																			[]any{alSym("err"), 100},
																																																																		),
																																																																		func() any {
																																																																			return xaeCheckEval(
																																																																				"par-xa-try",
																																																																				"(list (vec-ref (xa-try (lambda () (car 5))) 0) (xa-try (lambda () 7)) (vec-ref (xa-try (lambda () (vec-ref (vec 1) 5))) 0) (vec-ref (xa-try (lambda () (nth 100000000000000000000 (list 1)))) 0))",
																																																																				[]any{alSym("err"), []any{alSym("ok"), 7}, alSym("err"), alSym("err")},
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
}

// Check macros, module rewrites, quasiquotes, and validation of unused code.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeTestParityMacroExpansion() any {
	return alAnd(
		xaeCheckError("par-mod-9seg", "(module a.b.c.d.e.f.g.h.i (export f) (def f () 1))"),
		func() any {
			return alAnd(
				xaeCheckError("par-mac-vec-out-mtop", "(defmacro bad () (vec (sym \"__xa_mod_top\"))) (bad)"),
				func() any {
					return alAnd(
						xaeCheckError("par-mac-vec-out-vlit", "(defmacro bad2 () (vec (sym \"__xa_vec_lit\"))) (bad2)"),
						func() any {
							return alAnd(
								xaeCheckEval(
									"par-mac-vec-rw-gs",
									"(defmacro m (v) `(let ((a# 10)) (list #(a# ,v) a#))) (let ((r (m 20))) (list (vecp (car r)) (symbolp (vec-ref (car r) 0)) (not (equal (vec-ref (car r) 0) 'a#)) (vec-ref (car r) 1) (cadr r)))",
									[]any{true, true, true, 20, 10},
								),
								func() any {
									return alAnd(
										xaeCheckEval(
											"par-mac-max-mg-bigint",
											"(defmacro m () `(let ((a# 99)) (list 'a# a#))) (let ((__mg_1000000000000000_a 42) (v #(__mg_1000000000000000_a)) (r (m))) (list __mg_1000000000000000_a (not (eq (car r) (vec-ref v 0))) (cadr r)))",
											[]any{42, true, 99},
										),
										func() any {
											return alAnd(
												xaeCheckEval(
													"par-mac-uses-code-qq-vec",
													"(defmacro m1 (x) `(+ ,x 1)) (defmacro m2 (y) `#(,(m1 y))) (m2 41)",
													[]any{42},
												),
												func() any {
													return alAnd(
														xaeCheckEval(
															"par-mac-uses-any-vec",
															"(defmacro inc (x) `(+ ,x 1)) `#(1 ,(inc 41) ,@(list (inc 2)))",
															[]any{1, 42, 3},
														),
														func() any {
															return alAnd(
																xaeCheckEval(
																	"par-mod-rw-qq-vec",
																	"(module m (export f) (def- h () 42) (def f () `#(,(h)))) (import m) (m/f)",
																	[]any{42},
																),
																func() any {
																	return alAnd(
																		xaeCheckError("par-preval-unused-mac", "(defmacro unused () __xa_raw_i64_ref) 42"),
																		func() any {
																			return alAnd(
																				xaeCheckError("par-preval-drop-mac", "(defmacro drop (x) 42) (drop __xa_raw_i64_ref)"),
																				func() any {
																					return alAnd(
																						xaeCheckError("par-preval-qq-vec", "(defmacro id (x) x) `#(,__xa_raw_i64_ref)"),
																						func() any {
																							return alAnd(
																								xaeCheckError("par-preval-def-xam", "(def __xam_bad () 1) 42"),
																								func() any {
																									return alAnd(
																										xaeCheckError("par-preval-defminus-xam", "(def- __xam_bad () 1) 42"),
																										func() any {
																											return alAnd(
																												xaeCheckError("par-preval-vec-xam", "(defmacro id (x) x) #(__xam_bad)"),
																												func() any {
																													return alAnd(
																														xaeCheckError("par-mac-param-quote", "(defmacro m (quote) 1) 42"),
																														func() any {
																															return alAnd(
																																xaeCheckError("par-mac-param-rest-quote", "(defmacro m (&rest quote) 1) 42"),
																																func() any {
																																	return alAnd(
																																		xaeCheckError("par-mac-param-dot-quote", "(defmacro m (a . quote) 1) 42"),
																																		func() any {
																																			return alAnd(
																																				xaeCheckEval(
																																					"par-mac-f64-ast",
																																					"(defmacro m (x) (f64p x)) (list (m 2.0) (m '2.0))",
																																					[]any{nil, nil},
																																				),
																																				func() any {
																																					return xaeCheckEval(
																																						"par-qq-f64",
																																						"(list (f64p (car `(2.0))) (f64p (car `(,2.0))) (f64p (vec-ref `#(2.0) 0)) (f64p `2.0) (f64p (vec-ref (cdr `(a . #(1.5))) 0)) `#(a unquote 1) `#(1 `#(2 ,,(+ 1 2))))",
																																						[]any{
																																							true,
																																							true,
																																							true,
																																							true,
																																							true,
																																							[]any{alSym("a"), alSym("unquote"), 1},
																																							[]any{1, []any{alSym("quasiquote"), []any{2, []any{alSym("unquote"), 3}}}},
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
}

// Check safe standard-library lookups and nested error traps.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeTestParitySafeLookupsAndTraps() any {
	return alAnd(
		xaeAssertRun(
			"par-stdlib-get-or",
			"(let ((m (map 'a 1 'b nil)) (v #(10 20 30)) (pv (pvec-push (pvec-push (pvec-empty) 7) 8)))\n         (list\n           (map-get-or m 'a 99)\n           (map-get-or m 'b 99)\n           (map-get-or m 'c 99)\n           (get-or m 'a 99)\n           (get-or m 'b 99)\n           (get-or m 'c 99)\n           (vec-get-or v 0 -1)\n           (vec-get-or v -1 -1)\n           (vec-get-or v 3 -1)\n           (vec-get-or v -4 -1)\n           (vec-get-or v 100000000000000000000 -1)\n           (vec-get-or #() 0 -1)\n           (pvec-get-or pv 0 -1)\n           (pvec-get-or pv -1 -1)\n           (pvec-get-or pv 2 -1)\n           (pvec-get-or pv -3 -1)\n           (pvec-get-or (pvec-empty) 0 -1)\n           (list-head-or '(5 6) -1)\n           (list-head-or nil -1)\n           (list-head-or (cons 9 10) -1)\n           (try-parse-lisp \"(+ 1 2) 3\")\n           (vec-ref (try-parse-lisp \"(1 2\") 0)))",
			[]any{
				1,
				nil,
				99,
				1,
				nil,
				99,
				10,
				30,
				-1,
				-1,
				-1,
				-1,
				7,
				8,
				-1,
				-1,
				-1,
				5,
				-1,
				9,
				[]any{alSym("ok"), []any{[]any{alSym("+"), 1, 2}, 3}},
				alSym("err"),
			},
			xaeMakePureEnv(),
		),
		func() any {
			return alAnd(
				xaeCheckEval(
					"par-stdlib-get-or-errs",
					"(list\n         (xa-try (lambda () (map-get-or 5 'a 0)))\n         (xa-try (lambda () (get-or 5 'a 0)))\n         (xa-try (lambda () (vec-get-or '(1) 0 0)))\n         (xa-try (lambda () (vec-get-or #(1) \"x\" 0)))\n         (xa-try (lambda () (pvec-get-or #(1) 0 0)))\n         (xa-try (lambda () (pvec-get-or (pvec-empty) \"x\" 0)))\n         (xa-try (lambda () (list-head-or 42 0)))\n         (xa-try (lambda () (try-parse-lisp 123)))\n         (equal (vec-ref (try-parse-lisp \"(a b\") 1)\n                (vec-ref (xa-try (lambda () (parse-lisp \"(a b\"))) 1)))",
					[]any{
						[]any{alSym("err"), "map-get-or: expected map"},
						[]any{alSym("err"), "map-get-or: expected map"},
						[]any{alSym("err"), "vec-get-or: expected vec"},
						[]any{alSym("err"), "vec-get-or: expected integer index"},
						[]any{alSym("err"), "pvec-get-or: expected pvec"},
						[]any{alSym("err"), "pvec-get-or: expected integer index"},
						[]any{alSym("err"), "list-head-or: expected list"},
						[]any{alSym("err"), "Expected string\n"},
						true,
					},
				),
				func() any {
					return xaeCheckEval(
						"par-xa-try-nested",
						"(list\n         (xa-try (lambda () (xa-try (lambda () (error \"inner\")))))\n         (xa-try (lambda () (xa-try (lambda () (xa-try (lambda () 42))))))\n         (xa-try (lambda ()\n                   (let ((r1 (xa-try (lambda () (error \"e1\"))))\n                         (r2 (xa-try (lambda () 7))))\n                     (list r1 r2))))\n         (xa-try (lambda ()\n                   (let ((_ (xa-try (lambda () 1))))\n                     (error \"outer\"))))\n         (catch-return\n           (xa-try (lambda ()\n                     (xa-try (lambda () (return-val 99)))))))",
						[]any{
							[]any{alSym("ok"), []any{alSym("err"), "inner"}},
							[]any{alSym("ok"), []any{alSym("ok"), []any{alSym("ok"), 42}}},
							[]any{alSym("ok"), []any{[]any{alSym("err"), "e1"}, []any{alSym("ok"), 7}}},
							[]any{alSym("err"), "outer"},
							[]any{alSym("ok"), []any{alSym("err"), "return-val outside catch-return\n"}},
						},
					)
				},
			)
		},
	)
}

// Check parameterized containers and module and JIT integration.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeTestParityContainersAndIntegration() any {
	return alAnd(
		xaeCheckEval(
			"par-param-containers",
			"(struct Box (vs (vec i64)) (pv (pvec i64)) (mp (map str i64)) (pr (pair str i64)) (ls (list i64)))\n       (data Cont (CV (v (!vec i64))) (CM (m (!map str i64))) (CP (pv (pvec i64))))\n       (def f-uv ((v (!vec i64))) -> (!vec i64) (vec-set v 0 99))\n       (def f-um ((m (!map str i64))) -> (!map str i64) (map-put m \"k\" 7))\n       (def f-pv ((p (pvec i64))) -> (pvec i64) (pvec-push p 5))\n       (def f-ls ((xs (list i64)) (pr (pair str i64))) -> (pair str i64) (cons (car pr) (list-head-or xs 0)))\n       (let* (((v (!vec i64)) #(1 2))\n              ((m (!map str i64)) (map \"a\" 1))\n              ((p (pvec i64)) (pvec-push (pvec-empty) 3))\n              (b (make-box v p m (cons \"x\" 4) '(10 20))))\n         (list (vec-ref (f-uv v) 0)\n               (map-get (f-um m) \"k\")\n               (pvec-len (f-pv p))\n               (f-ls (box-ls b) (box-pr b))\n               (cv-p (CV v))\n               (cm-p (CM m))\n               (cp-p (CP p))))",
			[]any{99, 7, 2, alCons("x", 10), true, true, true},
		),
		func() any {
			return alAnd(
				xaeCheckError(
					"par-param-container-bad-uv",
					"(def f ((v (!vec i64))) -> (!vec i64) v) (f '(1 2))",
				),
				func() any {
					return alAnd(
						xaeCheckError(
							"par-param-container-bad-um",
							"(def f ((m (!map str i64))) -> (!map str i64) m) (f #(1))",
						),
						func() any {
							return alAnd(
								xaeCheckError(
									"par-param-container-bad-pv",
									"(def f ((p (pvec i64))) -> (pvec i64) p) (f #(1 2))",
								),
								func() any {
									return alAnd(
										xaeCheckError("par-param-container-bad-bang-list", "(def f ((xs (!list i64))) xs) (f '(1))"),
										func() any {
											return alAnd(
												xaeCheckError("par-param-container-bad-arity-uvec", "(def f ((v (!vec i64 str))) v) (f #(1 2))"),
												func() any {
													return alAnd(
														xaeCheckError("par-param-container-bad-arity-umap", "(def f ((m (!map i64))) m) (f (map 'a 1))"),
														func() any {
															return alAnd(
																xaeCheckError(
																	"par-param-container-bad-bang-i64vec",
																	"(def f ((v (!i64-vec i64))) v) (f \"bad\")",
																),
																func() any {
																	return alAnd(
																		xaeCheckError("par-param-container-bad-arity-vec", "(def f ((v (vec i64 str))) v) (f #(1 2))"),
																		func() any {
																			return alAnd(
																				xaeCheckError("par-param-container-bad-arity-map", "(struct S (m (map i64))) 1"),
																				func() any {
																					return alAnd(
																						xaeCheckError("par-param-function-type-check", "(def f ((g (function (i64) i64))) g) (f 123)"),
																						func() any {
																							return alAnd(
																								xaeCheckEval(
																									"par-mod-mac-map-get-or-default",
																									"(module M\n         (def helper (x) (+ x 10))\n         (def- mk (x) `(helper ,x))\n         (defmacro m1 (x) (map-get-or (map 'a 1) 'missing `(helper ,x)))\n         (defmacro m2 (x) (get-or (map 'a 1) 'missing (mk x)))\n         (export helper m1 m2))\n       (import M :only (m1 m2))\n       (list (m1 5) (m2 7))",
																									[]any{15, 17},
																								),
																								func() any {
																									return xaeCheckEval(
																										"par-xa-try-nested-jit-call",
																										"(xa-try (lambda ()\n         (xa-jit-call '((def f () !try (xa-try (lambda () (error \"inner\"))))) \"f\" nil)))",
																										[]any{alSym("ok"), []any{alSym("err"), "inner"}},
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
}

// Suite 15 self-test covering compiled-runtime parity: non-list tolerance, lenient int, BigInt indices, typed guards, TCO, macros, and error wording.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeTestParity() any {
	return alAnd(
		xaeTestParityBuiltins(),
		func() any {
			return alAnd(
				xaeTestParityGuardsAndDepth(),
				func() any {
					return alAnd(
						xaeTestParityMacroExpansion(),
						func() any {
							return alAnd(
								xaeTestParitySafeLookupsAndTraps(),
								func() any {
									return alAnd(
										xaeTestParityContainersAndIntegration(),
										func() any {
											return alAnd(
												xaeParityStateReuse(),
												func() any {
													return alAnd(
														xaeParityErrorWording(),
														func() any {
															return alAnd(xaeParityWave2Typing(), func() any { return xaeParityT7Types() })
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
}

// Check generic def syntax, scoped type parameters, and invalid headers.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityWave2TypingTypeParameters() any {
	return alAnd(
		xaeCheckEval(
			"w2-generic-defs",
			"(def (swap a b) ((p (pair a b))) -> (pair b a)\n         (let (((fst a) (car p))\n               ((snd b) (cdr p)))\n           (cons snd fst)))\n       (def- (id a) ((x a)) -> a x)\n       (defun (wrap-pair a b) ((x a) (y b)) -> (pair a b) (cons x y))\n       (defun-local (second-of a b) ((p (pair a b))) -> b (cdr p))\n       (list\n         (swap (cons 1 \"hi\"))\n         (id 42)\n         (id \"ok\")\n         (wrap-pair 'k 9)\n         (second-of (cons \"a\" 7)))",
			[]any{alCons("hi", 1), 42, "ok", alCons(alSym("k"), 9), 7},
		),
		func() any {
			return alAnd(
				xaeCheckError(
					"w2-generic-swap-param-guard",
					"(def (swap a b) ((p (pair a b))) -> (pair b a) (cons (cdr p) (car p)))\n       (swap 42)",
				),
				func() any {
					return alAnd(
						xaeCheckErrorMsg(
							"w2-tparam-no-leak-param",
							"(def (fn1 a) ((x a)) -> a x)\n       (def fn2 ((x a)) -> a x)\n       (fn2 1)",
							"Type error:",
						),
						func() any {
							return alAnd(
								xaeCheckErrorMsg(
									"w2-tparam-no-leak-ret",
									"(def (fn1 a) ((x a)) -> a x)\n       (def fn2 (x) -> a x)\n       (fn2 1)",
									"Type error:",
								),
								func() any {
									return alAnd(
										xaeCheckErrorMsg(
											"w2-tparam-no-leak-body-let",
											"(def (fn1 a) ((x a)) -> a (let (((y a) x)) y))\n       (def fn2 (x) (let (((y a) x)) y))\n       (fn1 1)",
											"Type error:",
										),
										func() any {
											return alAnd(
												xaeCheckErrorMsg(
													"w2-tparam-unbound-in-own-let",
													"(def (fn1 a) ((x a)) -> a (let (((y b) x)) y))\n       (fn1 1)",
													"Type error:",
												),
												func() any {
													return alAnd(
														xaeCheckErrorMsg(
															"w2-tparam-no-leak-top-let",
															"(def (fn1 a) ((x a)) -> a x)\n       (let (((y a) 1)) y)",
															"Type error:",
														),
														func() any {
															return alAnd(
																xaeCheckErrorMsg("w2-bad-hdr-empty", "(def (f) (x) x)", "Type error:"),
																func() any {
																	return alAnd(
																		xaeCheckErrorMsg("w2-bad-hdr-dup", "(def (f a a) ((x a)) x)", "Type error:"),
																		func() any {
																			return alAnd(
																				xaeCheckErrorMsg("w2-bad-hdr-dup-case", "(def (f a A) ((x a)) x)", "Type error:"),
																				func() any {
																					return alAnd(
																						xaeCheckErrorMsg("w2-bad-hdr-builtin-i64", "(def (f i64) ((x i64)) x)", "Type error:"),
																						func() any {
																							return alAnd(
																								xaeCheckErrorMsg("w2-bad-hdr-builtin-type", "(def (f type) ((x type)) x)", "Type error:"),
																								func() any {
																									return alAnd(
																										xaeCheckErrorMsg("w2-bad-hdr-bang", "(def (f !vec) (x) x)", "Type error:"),
																										func() any {
																											return alAnd(
																												xaeCheckErrorMsg("w2-bad-hdr-slash", "(def (f m/a) (x) x)", "Type error:"),
																												func() any {
																													return alAnd(
																														xaeCheckErrorMsg("w2-bad-hdr-nonsym", "(def (f 123) (x) x)", "Type error:"),
																														func() any {
																															return xaeCheckErrorMsg("w2-bad-hdr-improper", "(def (f a . b) (x) x)", "Type error:")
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
}

// Check alias expansion, runtime guards, arity, and cycle detection.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityWave2TypingTypeAliases() any {
	return alAnd(
		xaeCheckEval("w2-type-alias-noop", "(type Score i64)", nil),
		func() any {
			return alAnd(
				xaeCheckEval(
					"w2-type-aliases-core",
					"(type Score i64)\n       (type Env (map str Score))\n       (type (Table v) (map str v))\n       (type (Pair2 a) (pair a a))\n       (type Quad (Pair2 (Pair2 Score)))\n       (type (Multi a b) (values a b))\n       (struct RecordT (hi Score) (env Env))\n       (data Entry (EScore (s Score)) (EEmpty))\n       (def add-score ((a Score) (b Score)) -> Score (+ a b))\n       (def (tbl-get v) ((t (Table v)) (k str)) -> v (map-get t k))\n       (def (mk-pair2 a) ((x a)) -> (Pair2 a) (cons x x))\n       (def (dup2 a) ((x a)) -> (Multi a a) (values x x))\n       (let* (((e Env) (map \"x\" 10))\n              ((q Quad) (cons (cons 1 2) (cons 3 4)))\n              (r (make-recordt 99 e))\n              (en (EScore 7)))\n         (bind (u v) (dup2 5)\n           (list (add-score 3 4)\n                 (tbl-get e \"x\")\n                 (mk-pair2 8)\n                 (car (car q))\n                 (recordt-hi r)\n                 (escore-s en)\n                 (+ u v))))",
					[]any{7, 10, alCons(8, 8), 1, 99, 7, 10},
				),
				func() any {
					return alAnd(
						xaeCheckErrorMsg(
							"w2-alias-param-guard",
							"(type Score i64)\n       (def inc-score ((s Score)) -> Score (+ s 1))\n       (inc-score \"bad\")",
							"Type error: expected i64",
						),
						func() any {
							return alAnd(
								xaeCheckErrorMsg(
									"w2-alias-ret-guard",
									"(type Score i64)\n       (def bad-ret (x) -> Score x)\n       (bad-ret \"nope\")",
									"Type error: expected i64",
								),
								func() any {
									return alAnd(
										xaeCheckError(
											"w2-alias-env-param-guard",
											"(type Env (map str i64))\n       (def f ((e Env)) -> Env e)\n       (f '(1 2))",
										),
										func() any {
											return alAnd(
												xaeCheckErrorMsg(
													"w2-alias-struct-field-guard",
													"(type Score i64)\n       (struct S (x Score))\n       (make-s \"bad\")",
													"Type error: expected i64",
												),
												func() any {
													return alAnd(
														xaeCheckErrorMsg(
															"w2-alias-data-field-guard",
															"(type Score i64)\n       (data D (DS (x Score)))\n       (DS \"bad\")",
															"Type error: expected i64",
														),
														func() any {
															return alAnd(
																xaeCheckErrorMsg(
																	"w2-alias-cycle-direct",
																	"(type Loop (list Loop))\n       1",
																	"Type error: cyclic type alias",
																),
																func() any {
																	return alAnd(
																		xaeCheckErrorMsg("w2-alias-cycle-self", "(type A A)\n       1", "Type error: cyclic type alias"),
																		func() any {
																			return alAnd(
																				xaeCheckErrorMsg(
																					"w2-alias-cycle-mutual",
																					"(type A (vec B))\n       (type B (map str A))\n       1",
																					"Type error: cyclic type alias",
																				),
																				func() any {
																					return alAnd(
																						xaeCheckErrorMsg(
																							"w2-alias-cycle-param",
																							"(type (F a) (G a))\n       (type (G b) (pair b (F b)))\n       1",
																							"Type error: cyclic type alias",
																						),
																						func() any {
																							return alAnd(
																								xaeCheckErrorMsg(
																									"w2-alias-arity-too-many",
																									"(type (Table v) (map str v))\n       (def f ((t (Table i64 str))) t)\n       1",
																									"Type error:",
																								),
																								func() any {
																									return alAnd(
																										xaeCheckErrorMsg(
																											"w2-alias-arity-bare",
																											"(type (Table v) (map str v))\n       (def f ((t Table)) t)\n       1",
																											"Type error:",
																										),
																										func() any {
																											return alAnd(
																												xaeCheckErrorMsg(
																													"w2-alias-arity-on-zero",
																													"(type Score i64)\n       (def f ((s (Score i64))) s)\n       1",
																													"Type error:",
																												),
																												func() any {
																													return alAnd(
																														xaeCheckErrorMsg("w2-alias-unbound-rhs", "(type (Bad a) (pair a b))\n       1", "Type error:"),
																														func() any {
																															return alAnd(
																																xaeCheckErrorMsg("w2-alias-malformed-arity", "(type OnlyName)\n       1", "Type error:"),
																																func() any {
																																	return alAnd(
																																		xaeCheckErrorMsg("w2-alias-empty-tparams", "(type (Bad) i64)\n       1", "Type error:"),
																																		func() any {
																																			return xaeCheckErrorMsg("w2-alias-builtin-name", "(type i64 str)\n       1", "Type error:")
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
}

// Check module-scoped types and aliases inside function signatures.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityWave2TypingModulesAndFnTypes() any {
	return alAnd(
		xaeCheckEval(
			"w2-module-aliases-and-generic-defs",
			"(module M\n         (export Env Table Score swap put-tbl bump)\n         (type PrivInt i64)\n         (type Score PrivInt)\n         (type Env (map str Score))\n         (type (Table v) (map str v))\n         (def (swap a b) ((p (pair a b))) -> (pair b a)\n           (cons (cdr p) (car p)))\n         (def (put-tbl v) ((t (Table v)) (k str) (x v)) -> (Table v)\n           (map-put t k x))\n         (def bump ((s PrivInt)) -> Score (+ s 1)))\n       (import M :as m)\n       (import M :only (Env swap))\n       (def read-env ((e m/Env) (k str)) -> m/Score (map-get e k))\n       (let* (((e Env) (m/put-tbl (map) \"a\" 10))\n              (sw1 (m/swap (cons 1 \"x\")))\n              (sw2 (swap (cons \"y\" 2))))\n         (list (read-env e \"a\") (m/bump 41) sw1 sw2))",
			[]any{10, 42, alCons("x", 1), alCons(2, "y")},
		),
		func() any {
			return alAnd(
				xaeCheckErrorMsg(
					"w2-module-alias-guard",
					"(module M\n         (export Score bump)\n         (type Score i64)\n         (def bump ((s Score)) -> Score (+ s 1)))\n       (import M :as m)\n       (m/bump \"bad\")",
					"Type error: expected i64",
				),
				func() any {
					return alAnd(
						xaeCheckErrorMsg(
							"w2-module-private-alias-blocked",
							"(module M\n         (export pub)\n         (type Priv i64)\n         (def pub () 1))\n       (import M :as m)\n       (def f ((x m/Priv)) x)\n       1",
							"Module error:",
						),
						func() any {
							return alAnd(
								xaeCheckEval(
									"w2-fn-types-with-tparams-and-aliases",
									"(type Score i64)\n       (type (Mapper a b) (fn (a) b))\n       (type (Thunk a) (fn () a))\n       (def (apply-fn a b) ((f (fn (a) b)) (x a)) -> b (f x))\n       (def (apply-mapper a b) ((f (Mapper a b)) (x a)) -> b (f x))\n       (def (run-thunk a) ((f (fn () a))) -> a (f))\n       (def (run-thunk-alias a) ((f (Thunk a))) -> a (f))\n       (def (combine a b c) ((f (fn (a b) c)) (x a) (y b)) -> c (f x y))\n       (def apply-nested ((f (fn ((pair Score str)) (list Score))) (p (pair Score str))) -> (list Score)\n         (f p))\n       (list\n         (apply-fn (lambda (n) (+ n 1)) 41)\n         (apply-mapper (lambda (s) (len s)) \"hello\")\n         (run-thunk (lambda () 99))\n         (run-thunk-alias (lambda () \"ok\"))\n         (combine (lambda (x y) (cons y x)) 1 \"a\")\n         (apply-nested (lambda (p) (list (car p) (+ (car p) 1))) (cons 10 \"k\")))",
									[]any{42, 5, 99, "ok", alCons("a", 1), []any{10, 11}},
								),
								func() any {
									return alAnd(
										xaeCheckError(
											"w2-fn-type-param-guard",
											"(def (apply-fn a b) ((f (fn (a) b)) (x a)) -> b (f x))\n       (apply-fn 123 1)",
										),
										func() any {
											return alAnd(
												xaeCheckError(
													"w2-fn-thunk-param-guard",
													"(def (run-thunk a) ((f (fn () a))) -> a (f))\n       (run-thunk 123)",
												),
												func() any {
													return alAnd(
														xaeCheckErrorMsg(
															"w2-fn-type-malformed-noparen",
															"(def f ((g (fn i64 i64))) g)\n       1",
															"Type error:",
														),
														func() any {
															return xaeCheckErrorMsg(
																"w2-fn-type-malformed-arity",
																"(def f ((g (fn (i64)))) g)\n       1",
																"Type error:",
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
}

// Check malformed annotations, uniqueness, and return refinement handling.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityWave2TypingContainerTypes() any {
	return alAnd(
		xaeCheckErrorMsg(
			"w2-m5-nested-bang-uvec-umap",
			"(def f ((v (!vec (!map str i64)))) v) 1",
			"Type error:",
		),
		func() any {
			return alAnd(
				xaeCheckErrorMsg(
					"w2-m5-nested-bang-vec-uvec",
					"(def f ((v (vec (!vec i64)))) v) 1",
					"Type error:",
				),
				func() any {
					return alAnd(
						xaeCheckErrorMsg("w2-m5-nested-bang-vec-bare", "(def f ((v (vec !vec))) v) 1", "Type error:"),
						func() any {
							return alAnd(
								xaeCheckErrorMsg("w2-m5-nested-bang-let", "(let (((v (vec !vec)) #(1))) v)", "Type error:"),
								func() any {
									return alAnd(
										xaeCheckErrorMsg(
											"w2-m5-nested-bang-via-alias",
											"(type UVec (!vec i64)) (def f ((xs (list UVec))) xs) 1",
											"Type error:",
										),
										func() any {
											return alAnd(
												xaeCheckErrorMsg("w2-m5-container-arg-int", "(def f ((v (vec 1))) v) 1", "Type error:"),
												func() any {
													return alAnd(
														xaeCheckErrorMsg("w2-m5-container-arg-str", "(def f ((xs (list \"foo\"))) xs) 1", "Type error:"),
														func() any {
															return alAnd(
																xaeCheckErrorMsg("w2-m5-container-arg-values", "(def f ((v (vec values))) v) 1", "Type error:"),
																func() any {
																	return alAnd(
																		xaeCheckErrorMsg("w2-m5-container-arg-wild", "(def f ((xs (list _))) xs) 1", "Type error:"),
																		func() any {
																			return alAnd(
																				xaeCheckErrorMsg("w2-m5-container-arg-nil", "(def f ((p (pair nil i64))) p) 1", "Type error:"),
																				func() any {
																					return alAnd(
																						xaeCheckErrorMsg("w2-m5-container-arg-t", "(def f ((v (vec t))) v) 1", "Type error:"),
																						func() any {
																							return alAnd(
																								xaeCheckErrorMsg("w2-m5-ret-vec-bogus", "(def f () -> (vec (Bogus)) #(1)) (f)", "Type error:"),
																								func() any {
																									return alAnd(
																										xaeCheckErrorMsg(
																											"w2-m5-ret-vec-bad-arity",
																											"(def f () -> (vec (vec i64 str)) #(1)) (f)",
																											"Type error:",
																										),
																										func() any {
																											return alAnd(
																												xaeCheckErrorMsg(
																													"w2-m5-ret-pvec-bogus",
																													"(def f () -> (pvec (Bogus)) (pvec-empty)) (f)",
																													"Type error:",
																												),
																												func() any {
																													return alAnd(
																														xaeCheckErrorMsg("w2-m5-ret-uvec-bogus", "(def f () -> (!vec (Bogus)) #(1)) (f)", "Type error:"),
																														func() any {
																															return alAnd(
																																xaeCheckErrorMsg(
																																	"w2-m5-mod-ret-vec-bogus",
																																	"(module M (export f) (def f () -> (vec (Bogus)) #(1))) (import M) (M/f)",
																																	"Type error:",
																																),
																																func() any {
																																	return alAnd(
																																		xaeAssertRun(
																																			"w2-m5-ret-refinement-still-works",
																																			"(def f ((x i64)) -> (list (= x 5)) (list x))\n       (def g () -> (vec (> (vec-len result) 0)) #(1 2))\n       (list (f 5) (vec-len (g)))",
																																			[]any{[]any{5}, 2},
																																			xaeMakeEnvCt(),
																																		),
																																		func() any {
																																			return alAnd(
																																				xaeAssertErr(
																																					"w2-m5-ret-refinement-enforced",
																																					"(def f ((x i64)) -> (list (= x 5)) (list x)) (f 6)",
																																					xaeMakeEnvCt(),
																																				),
																																				func() any {
																																					return xaeCheckEval(
																																						"w2-macro-emitted-alias",
																																						"(defmacro mk-alias (n ty) `(type ,n ,ty))\n       (mk-alias Score i64)\n       (def (id a) ((x a)) -> a x)\n       (def f ((s Score)) -> Score (+ (id s) 1))\n       (f 41)",
																																						42,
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
}

// Check macro-generated type scopes and map and pair return guards.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityWave2TypingMacroHygieneAndGuards() any {
	return alAnd(
		xaeAssertRun(
			"w2-h1-tparam-named-result",
			"(struct (Box a) (val a))\n       (def (f result) ((x (Box (vec result)))) -> (Box (vec result)) x)\n       (def (g result) ((x (list result))) -> (list result) x)\n       (list (vec-ref (box-val (f (make-box #(10 20)))) 1) (car (g '(7 8))))",
			[]any{20, 7},
			xaeMakeEnvCt(),
		),
		func() any {
			return alAnd(
				xaeAssertRun(
					"w2-h1-mod-tparam-named-result",
					"(module M\n         (export Box make-box box-val f g)\n         (struct (Box a) (val a))\n         (def (f result) ((x (Box (vec result)))) -> (Box (vec result)) x)\n         (def (g result) ((x (list result))) -> (list result) x))\n       (import M)\n       (list (vec-ref (box-val (f (make-box #(3 4)))) 0) (cadr (g '(5 6))))",
					[]any{3, 6},
					xaeMakeEnvCt(),
				),
				func() any {
					return alAnd(
						xaeCheckEval(
							"w2-h2-mod-macro-generic-def-hygiene",
							"(module M\n         (export Score helper mk-swap)\n         (type Score i64)\n         (type a str)\n         (def helper ((x i64)) -> i64 (+ x 1))\n         (defmacro mk-swap (nm)\n           `(def (,nm a b) ((p (pair a b)) (s Score)) -> (pair b Score)\n              (let (((fst a) (car p))\n                    ((snd b) (cdr p))\n                    ((n Score) (helper s)))\n                (cons snd n)))))\n       (import M :only (mk-swap))\n       (mk-swap do-swap)\n       (do-swap (cons 99 \"ok\") 41)",
							alCons("ok", 42),
						),
						func() any {
							return alAnd(
								xaeCheckErrorMsg(
									"w2-h2-mod-macro-generic-def-alias-guard",
									"(module M\n         (export Score helper mk-swap)\n         (type Score i64)\n         (def helper ((x i64)) -> i64 (+ x 1))\n         (defmacro mk-swap (nm)\n           `(def (,nm a b) ((p (pair a b)) (s Score)) -> (pair b Score)\n              (cons (cdr p) (helper s)))))\n       (import M :only (mk-swap))\n       (mk-swap do-swap)\n       (do-swap (cons 1 \"ok\") \"bad\")",
									"Type error: expected i64",
								),
								func() any {
									return alAnd(
										xaeCheckErrorMsg("w2-m1-ret-map-bogus", "(def f () -> (map (Bogus)) (map)) (f)", "Type error:"),
										func() any {
											return alAnd(
												xaeCheckErrorMsg(
													"w2-m1-ret-pair-bogus",
													"(def f () -> (pair (Bogus)) (cons 1 2)) (f)",
													"Type error:",
												),
												func() any {
													return alAnd(
														xaeCheckErrorMsg(
															"w2-m1-ret-umap-bogus",
															"(def f () -> (!map (Bogus)) (map)) (f)",
															"Type error:",
														),
														func() any {
															return alAnd(
																xaeCheckErrorMsg(
																	"w2-m1-mod-ret-map-bogus",
																	"(module M (export f) (def f () -> (map (Bogus)) (map))) (import M) (M/f)",
																	"Type error:",
																),
																func() any {
																	return alAnd(
																		xaeAssertRun(
																			"w2-m1-ret-map-refinement-ok",
																			"(def f () -> (map (> (len result) 0)) (map \"k\" 1)) (map-get (f) \"k\")",
																			1,
																			xaeMakeEnvCt(),
																		),
																		func() any {
																			return xaeAssertErr(
																				"w2-m1-ret-map-refinement-enforced",
																				"(def f () -> (map (> (len result) 0)) (map)) (f)",
																				xaeMakeEnvCt(),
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
}

// Check top-level type scope, return predicates, and bounded alias expansion.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityWave2TypingTypeScopeAndExpansion() any {
	return alAnd(
		xaeCheckErrorMsg(
			"w2-m2-nontop-type-in-def",
			"(def f () (type Bad i64) 1) (f)",
			"Unbound symbol: type",
		),
		func() any {
			return alAnd(
				xaeCheckErrorMsg(
					"w2-m2-nontop-type-in-let",
					"(let ((x 1)) (type Bad i64) x)",
					"Unbound symbol: type",
				),
				func() any {
					return alAnd(
						xaeCheckErrorMsg(
							"w2-m2-nontop-type-in-mod-def",
							"(module M (export f) (def f () (type Bad i64) 1)) (import M) (M/f)",
							"Unbound symbol: type",
						),
						func() any {
							return alAnd(
								xaeCheckEval(
									"w2-m2-def-and-shadow-type-ok",
									"(type Score i64)\n       (def type ((x Score)) -> Score (+ x 1))\n       (def f () -> (list i64)\n         (list (type 10)\n               (->> 10 type)\n               (let ((type (lambda (a b) (+ a b)))) (type 10 20))))\n       (f)",
									[]any{11, 11, 30},
								),
								func() any {
									return alAnd(
										xaeCheckEval(
											"w2-m2-mod-def-type-ok",
											"(module M\n         (export type call-t)\n         (def type ((x i64)) -> i64 (+ x 1))\n         (def call-t () -> i64 (type 10)))\n       (import M)\n       (+ (M/call-t) (M/type 20))",
											32,
										),
										func() any {
											return alAnd(
												xaeCheckErrorMsg(
													"w2-m2-progn-struct-type-collision",
													"(progn (struct Foo (x i64)) (type Foo str)) 1",
													"Unbound variable: struct",
												),
												func() any {
													return alAnd(
														xaeCheckErrorMsg(
															"w2-m2-progn-top-type-rej",
															"(progn (type Score i64) (let (((x Score) 42)) x))",
															"Unbound variable: type",
														),
														func() any {
															return alAnd(
																xaeCheckErrorMsg(
																	"w2-m2-progn-def-rej",
																	"(progn 1 (progn (def f () 41))) (f)",
																	"Unbound variable: def",
																),
																func() any {
																	return alAnd(
																		xaeCheckEval(
																			"w2-m2-progn-macro-spliced-ok",
																			"(defmacro one () '(def f () 40)) (progn (one) (def g () 2) (progn (def h () 0))) (+ (f) (g) (h))",
																			42,
																		),
																		func() any {
																			return alAnd(
																				xaeCheckErrorMsg(
																					"w2-m2-progn-no-macro-in-macro-program-rej",
																					"(defmacro one () '(def f () 40)) (one) (progn (def g () 2)) (+ (f) (g))",
																					"Unbound variable: def",
																				),
																				func() any {
																					return alAnd(
																						xaeCheckEval(
																							"w2-m2-progn-macro-nested-output-ok",
																							"(defmacro two () '(progn (def f () 40) (progn (def g () 2)))) (two) (+ (f) (g))",
																							42,
																						),
																						func() any {
																							return alAnd(
																								xaeCheckErrorMsg(
																									"w2-m2-progn-macro-spliced-priv",
																									"(module mb (export s b-get) (def s () 0) (def make-s (x) 1) (def b-get () (make-s 0))) (import mb)\n       (defmacro one () 1) (progn (one) (struct mb/s (x i64))) (b-get)",
																									"Module error: identifier cannot contain '/': mb/s",
																								),
																								func() any {
																									return alAnd(
																										xaeCheckErrorMsg(
																											"w2-m2-progn-import-msg",
																											"(progn (import macros)) 1",
																											"Module error: (import ...) is only allowed at top level or inside (module ...)",
																										),
																										func() any {
																											return alAnd(
																												xaeCheckErrorMsg(
																													"w2-m3-cond-def-clause-type",
																													"(let ((def t)) (cond (def (let (((y UnknownType) 1)) y))))",
																													"Type error:",
																												),
																												func() any {
																													return alAnd(
																														xaeCheckErrorMsg(
																															"w2-m3-qq-vec-unquote-type",
																															"`#(,(let (((y UnknownType) 1)) y))",
																															"Type error:",
																														),
																														func() any {
																															return alAnd(
																																xaeCheckEval(
																																	"w2-m3-qq-vec-generic-tparam-ok",
																																	"(def (f a) ((x a)) `#(,(let (((y a) x)) y))) (f 7)",
																																	[]any{7},
																																),
																																func() any {
																																	return alAnd(
																																		xaeAssertRun(
																																			"w2-l1-ret-pred-f64-le-ge",
																																			"(def f64<= (a b) (or (f64< a b) (f64= a b)))\n       (def f64>= (a b) (or (f64> a b) (f64= a b)))\n       (def f () -> (list (f64<= (f64 1) (f64 2))) '(1))\n       (def g () -> (list (f64>= (f64 2) (f64 1))) '(2))\n       (list (car (f)) (car (g)))",
																																			[]any{1, 2},
																																			xaeMakeEnvCt(),
																																		),
																																		func() any {
																																			return alAnd(
																																				xaeAssertErr(
																																					"w2-l1-ret-pred-f64-le-enforced",
																																					"(def f64<= (a b) (or (f64< a b) (f64= a b)))\n       (def f () -> (list (f64<= (f64 3) (f64 2))) '(1))\n       (f)",
																																					xaeMakeEnvCt(),
																																				),
																																				func() any {
																																					return alAnd(
																																						xaeCheckErrorMsg(
																																							"w2-alias-exp-blowup-budget",
																																							"(type (D0 a) (pair a a))\n       (type (D1 a) (D0 (D0 a)))\n       (type (D2 a) (D1 (D1 a)))\n       (type (D3 a) (D2 (D2 a)))\n       (type (D4 a) (D3 (D3 a)))\n       (type (D5 a) (D4 (D4 a)))\n       (def f ((x (D5 i64))) x)\n       1",
																																							"Type error: type alias expansion limit exceeded",
																																						),
																																						func() any {
																																							return xaeCheckEval(
																																								"thread-compound-head-macro-parity",
																																								"(defmacro add10 (x) `(+ ,x 10))\n       (defmacro get-adder (k) `(lambda (x) (+ ,k x)))\n       (list\n         (->> 1 ((lambda (a b) (add10 (+ a b))) (add10 2)))\n         (->> 10 ((get-adder 5))))",
																																								[]any{23, 15},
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
}

// Verifies Wave 2 Haskell-style typing parity: generic fn tparams, scoped tparams, type aliases, cycles, modules, and fn types.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityWave2Typing() any {
	return alAnd(
		xaeParityWave2TypingTypeParameters(),
		func() any {
			return alAnd(
				xaeParityWave2TypingTypeAliases(),
				func() any {
					return alAnd(
						xaeParityWave2TypingModulesAndFnTypes(),
						func() any {
							return alAnd(
								xaeParityWave2TypingContainerTypes(),
								func() any {
									return alAnd(
										xaeParityWave2TypingMacroHygieneAndGuards(),
										func() any {
											return xaeParityWave2TypingTypeScopeAndExpansion()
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
}

// Check nullable, tuple, and future type syntax and runtime guards.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityT7TypesNullableTupleFuture() any {
	return alAnd(
		xaeCheckEval(
			"t7-opt-core",
			"(struct Pt (x i64) (y i64))\n       (struct OptBox (v (? i64)))\n       (data Maybe (Just (v i64)) Nothing)\n       (type OptInt (? i64))\n       (type OptOptInt (? OptInt))\n       (def inc-opt ((x (? i64))) -> (? i64) (if (null x) nil (+ x 1)))\n       (def get-opt2 ((x OptOptInt)) -> (? (? i64)) x)\n       (def opt-str ((s (? str))) -> (? str) s)\n       (def opt-pt ((p (? Pt))) -> (? Pt) p)\n       (def opt-adt ((m (? Maybe))) -> (? Maybe) m)\n       (def opt-list ((xs (? (list i64)))) -> (? (list i64)) xs)\n       (def opt-any ((x (? any))) -> (? any) x)\n       (def opt-bool ((b (? bool))) -> (? bool) b)\n       (list\n         (inc-opt nil)\n         (inc-opt 41)\n         (get-opt2 nil)\n         (get-opt2 9)\n         (opt-str nil)\n         (opt-str \"ok\")\n         (opt-pt nil)\n         (pt-x (opt-pt (make-pt 7 8)))\n         (opt-adt nil)\n         (just-v (opt-adt (Just 5)))\n         (opt-list nil)\n         (opt-list '(1 2))\n         (opt-any \"anything\")\n         (opt-bool nil)\n         (optbox-v (make-optbox nil))\n         (optbox-v (make-optbox 99)))",
			[]any{nil, 42, nil, 9, nil, "ok", nil, 7, nil, 5, nil, []any{1, 2}, "anything", nil, nil, 99},
		),
		func() any {
			return alAnd(
				xaeCheckError("t7-opt-param-guard", "(def f ((x (? i64))) -> (? i64) x) (f \"bad\")"),
				func() any {
					return alAnd(
						xaeCheckError("t7-opt-ret-guard", "(def f (x) -> (? str) x) (f 123)"),
						func() any {
							return alAnd(
								xaeCheckError("t7-opt-struct-field-guard", "(struct OptBox (v (? i64))) (make-optbox \"bad\")"),
								func() any {
									return alAnd(
										xaeCheckError("t7-opt-struct-ref-guard", "(struct Pt (x i64)) (def f ((p (? Pt))) p) (f 42)"),
										func() any {
											return alAnd(
												xaeCheckErrorMsg("t7-opt-bare-rejected", "(def f ((x ?)) x) 1", "Type error:"),
												func() any {
													return alAnd(
														xaeCheckErrorMsg("t7-opt-arity-rejected", "(def f ((x (? i64 str))) x) 1", "Type error:"),
														func() any {
															return alAnd(
																xaeCheckErrorMsg("t7-opt-nested-bang-rejected", "(def f ((x (? !vec))) x) 1", "Type error:"),
																func() any {
																	return alAnd(
																		xaeCheckEval(
																			"t7-tuple-core",
																			"(type Pair2 (tuple i64 str))\n       (struct WrapT (t (tuple i64 str bool)))\n       (def mk-t ((n i64) (s str)) -> Pair2 (vec n s))\n       (def fst-t ((t (tuple i64 str))) -> i64 (vec-ref t 0))\n       (def opt-t ((t (? (tuple i64 str)))) -> (? (tuple i64 str)) t)\n       (let ((p (mk-t 10 \"hi\"))\n             (w (make-wrapt (vec 1 \"a\" t))))\n         (list (fst-t p) (vec-ref (wrapt-t w) 1) (opt-t nil) (vec-len (opt-t p))))",
																			[]any{10, "a", nil, 2},
																		),
																		func() any {
																			return alAnd(
																				xaeCheckError("t7-tuple-wrong-len-param", "(def f ((t (tuple i64 str))) t) (f #(1 2 3))"),
																				func() any {
																					return alAnd(
																						xaeCheckError("t7-tuple-non-vec-param", "(def f ((t (tuple i64 str))) t) (f '(1 \"a\"))"),
																						func() any {
																							return alAnd(
																								xaeCheckError("t7-tuple-wrong-len-ret", "(def f () -> (tuple i64 str) #(1)) (f)"),
																								func() any {
																									return alAnd(
																										xaeCheckErrorMsg("t7-tuple-empty-rejected", "(def f ((t (tuple))) t) 1", "Type error:"),
																										func() any {
																											return alAnd(
																												xaeCheckErrorMsg("t7-tuple-bare-rejected", "(def f ((t tuple)) t) 1", "Type error:"),
																												func() any {
																													return alAnd(
																														xaeCheckErrorMsg(
																															"t7-tuple-nested-bang-rejected",
																															"(def f ((t (tuple !vec i64))) t) 1",
																															"Type error:",
																														),
																														func() any {
																															return alAnd(
																																xaeCheckEval(
																																	"t7-future-core",
																																	"(type IntFut (future i64))\n       (def mk-fut ((x i64)) -> (future i64) (future (+ x 1)))\n       (def run-fut ((f IntFut)) -> i64 (force f))\n       (def run-bare ((f future)) -> i64 (force f))\n       (def opt-fut ((f (? (future i64)))) -> (? i64) (if (null f) nil (force f)))\n       (list (run-fut (mk-fut 41)) (run-bare (future 7)) (opt-fut nil) (opt-fut (future 9)))",
																																	[]any{42, 7, nil, 9},
																																),
																																func() any {
																																	return alAnd(
																																		xaeCheckError("t7-future-param-guard-int", "(def f ((x (future i64))) (force x)) (f 42)"),
																																		func() any {
																																			return alAnd(
																																				xaeCheckError("t7-future-param-guard-clo", "(def f ((x future)) (force x)) (f (lambda () 42))"),
																																				func() any {
																																					return alAnd(
																																						xaeCheckError("t7-future-ret-guard", "(def f () -> (future i64) 42) (f)"),
																																						func() any {
																																							return alAnd(
																																								xaeCheckErrorMsg(
																																									"t7-future-arity-rejected",
																																									"(def f ((x (future i64 str))) x) 1",
																																									"Type error:",
																																								),
																																								func() any {
																																									return xaeCheckErrorMsg(
																																										"t7-future-nested-bang-rejected",
																																										"(def f ((x (future !vec))) x) 1",
																																										"Type error:",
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
	)
}

// Check effect-polymorphic defs and validate effect arguments in signatures.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityT7TypesEffects() any {
	return alAnd(
		xaeCheckEval(
			"t7-eff-poly-and-fn-eff",
			"(type (PureFn a b) (fn (a) b !pure))\n       (type (EmptyEffFn a b) (fn (a) b ()))\n       (type (IoFn a b) (fn (a) b !io))\n       (def (apply-eff a b !e) ((f (fn (a) b !e)) (x a)) -> b !e (f x))\n       (def (apply-io-eff a b !e) ((f (fn (a) b (!io !e))) (x a)) -> b (!io !e) (f x))\n       (def (run-only-eff !e) ((f (fn () i64 !e))) -> i64 !e (f))\n       (def (use-pure a b) ((f (PureFn a b)) (g (EmptyEffFn a b)) (x a)) -> (pair b b) (cons (f x) (g x)))\n       (module M\n         (export Box make-box box-v map-box)\n         (struct (Box a) (v a))\n         (def (map-box a b !e) ((bx (Box a)) (f (fn (a) b !e))) -> (Box b) !e\n           (make-box (f (box-v bx)))))\n       (import M :as m)\n       (list\n         (apply-eff (lambda ((n i64)) -> i64 (+ n 1)) 41)\n         (apply-io-eff (lambda ((n i64)) -> i64 (* n 2)) 21)\n         (run-only-eff (lambda () -> i64 99))\n         (use-pure (lambda (x) (+ x 1)) (lambda (x) (+ x 2)) 10)\n         (m/box-v (m/map-box (m/make-box 5) (lambda ((k i64)) -> i64 (* k 3)))))",
			[]any{42, 42, 99, alCons(11, 12), 15},
		),
		func() any {
			return alAnd(
				xaeCheckErrorMsg(
					"t7-undeclared-eff-in-fn",
					"(def (f a) ((g (fn (a) a !e)) (x a)) -> a (g x)) 1",
					"Type error:",
				),
				func() any {
					return alAnd(
						xaeCheckErrorMsg(
							"t7-undeclared-eff-in-cap",
							"(def (f a) ((x a)) -> a !e x) 1",
							"Unknown capability annotation:",
						),
						func() any {
							return alAnd(
								xaeCheckErrorMsg("t7-eff-param-builtin-cap-rejected", "(def (f !io) (x) x) 1", "Type error:"),
								func() any {
									return alAnd(
										xaeCheckErrorMsg("t7-eff-param-pure-rejected", "(def (f !pure) (x) x) 1", "Type error:"),
										func() any {
											return alAnd(
												xaeCheckErrorMsg("t7-eff-param-dup-rejected", "(def (f !e !E) (x) x) 1", "Type error:"),
												func() any {
													return alAnd(
														xaeCheckEval(
															"t9b-eff-param-headers-accepted",
															"(struct (S !e) (x i64))\n       (data (D !e) (Mk (x i64)))\n       (type (TA !e) i64)\n       (def f ((s (S !io)) (d (D !pure)) (n (TA !io))) -> i64 (+ (s-x s) (+ (mk-x d) n)))\n       (f (make-s 2) (Mk 1) 39)",
															42,
														),
														func() any {
															return alAnd(
																xaeCheckErrorMsg(
																	"t7-fn-bad-eff-spec-rejected",
																	"(def f ((g (fn (i64) i64 io))) g) 1",
																	"Type error:",
																),
																func() any {
																	return xaeCheckErrorMsg(
																		"t7-fn-pure-in-eff-list-rejected",
																		"(def f ((g (fn (i64) i64 (!pure)))) g) 1",
																		"Type error:",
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
}

// Check typed lambda and multi-value binders, including nested and generic scopes.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityT7TypesTypedBinders() any {
	return alAnd(
		xaeCheckEval(
			"t7-typed-lambda-core",
			"(type Score i64)\n       (module LM\n         (export Pt make-pt pt-x mk-adder)\n         (struct Pt (x i64))\n         (def mk-adder () -> (fn (Pt) Pt)\n           (lambda ((p Pt)) -> Pt (make-pt (+ (pt-x p) 1)))))\n       (import LM :as lm)\n       (def (wrap-lam a !e) ((x a) (f (fn (a) a !e))) -> a !e\n         (let ((g (lambda ((y a)) -> a (f y))))\n           (g x)))\n       (let* ((f1 (lambda ((x Score) y) -> Score (+ x y)))\n              (f2 (lambda ((x i64)) -> (values i64 str) (values (+ x 1) \"ok\")))\n              (f3 (lambda ((x (? i64))) -> (? i64) x))\n              (adder (lm/mk-adder)))\n         (bind ((a i64) (b str)) (f2 41)\n           (list (f1 10 20) a b (f3 nil) (f3 7) (lm/pt-x (adder (lm/make-pt 9)))\n                 (wrap-lam 5 (lambda ((n i64)) -> i64 (* n 4))))))",
			[]any{30, 42, "ok", nil, 7, 10, 20},
		),
		func() any {
			return alAnd(
				xaeCheckErrorMsg(
					"t7-typed-lambda-param-guard",
					"(let ((f (lambda ((x i64)) -> i64 (+ x 1)))) (f \"bad\"))",
					"Type error: lambda parameter x failed runtime type check",
				),
				func() any {
					return alAnd(
						xaeCheckErrorMsg(
							"t7-typed-lambda-ret-guard",
							"(let ((f (lambda (x) -> i64 x))) (f \"bad\"))",
							"Type error: expected i64, got string",
						),
						func() any {
							return alAnd(
								xaeCheckError(
									"t7-typed-lambda-tuple-guard",
									"(let ((f (lambda ((t (tuple i64 str))) (vec-ref t 0)))) (f #(1)))",
								),
								func() any {
									return alAnd(
										xaeCheckErrorMsg(
											"t7-typed-lambda-bang-param-rejected",
											"(lambda ((v !vec)) v)",
											"Type error: uniqueness annotation ! is not supported in lambda/bind",
										),
										func() any {
											return alAnd(
												xaeCheckErrorMsg(
													"t7-typed-lambda-bang-uvec-param-rejected",
													"(lambda ((v (!vec i64))) v)",
													"Type error: uniqueness annotation ! is not supported in lambda/bind",
												),
												func() any {
													return alAnd(
														xaeCheckErrorMsg(
															"t7-typed-lambda-bang-ret-rejected",
															"(lambda (v) -> !vec v)",
															"Type error: uniqueness annotation ! is not supported in lambda/bind",
														),
														func() any {
															return alAnd(
																xaeCheckErrorMsg(
																	"t7-typed-lambda-bang-alias-rejected",
																	"(type UV (!vec i64)) (lambda ((v UV)) v)",
																	"Type error: uniqueness annotation ! is not supported in lambda/bind",
																),
																func() any {
																	return alAnd(
																		xaeCheckErrorMsg(
																			"t7-typed-lambda-empty-body-after-arrow",
																			"(lambda ((x i64)) -> i64)",
																			"lambda -> requires return type and body",
																		),
																		func() any {
																			return alAnd(
																				xaeCheckErrorMsg(
																					"t7-typed-lambda-dup-param",
																					"(lambda ((x i64) (X str)) x)",
																					"Duplicate parameter",
																				),
																				func() any {
																					return alAnd(
																						xaeCheckError("t7-typed-lambda-malformed-param", "(lambda ((x i64 extra)) x)"),
																						func() any {
																							return alAnd(
																								xaeCheckErrorMsg("t7-typed-lambda-unknown-type", "(lambda ((x UnknownT)) x)", "Type error:"),
																								func() any {
																									return alAnd(
																										xaeCheckEval(
																											"t7-typed-bind-core",
																											"(module BM\n         (export PairBox make-pairbox pairbox-a run-bm)\n         (struct PairBox (a i64))\n         (def run-bm () -> (tuple i64 str)\n           (bind ((p PairBox) (s str)) (values (make-pairbox 11) \"hi\")\n             (mv-let ((n i64) tag) (values (pairbox-a p) s)\n               (vec n tag)))))\n       (import BM :as bm)\n       (def (swap-mv a b) ((x a) (y b)) -> (pair b a)\n         (bind ((u a) (v b)) (values x y)\n           (cons v u)))\n       (list (bm/run-bm) (swap-mv 1 \"z\"))",
																											[]any{[]any{11, "hi"}, alCons("z", 1)},
																										),
																										func() any {
																											return alAnd(
																												xaeCheckErrorMsg(
																													"t7-typed-bind-bang-rejected",
																													"(bind ((v !vec)) (values #(1)) v)",
																													"Type error: uniqueness annotation ! is not supported in lambda/bind",
																												),
																												func() any {
																													return alAnd(
																														xaeCheckErrorMsg(
																															"t7-typed-mvlet-bang-uvec-rejected",
																															"(mv-let ((v (!vec i64))) (values #(1)) v)",
																															"Type error: uniqueness annotation ! is not supported in lambda/bind",
																														),
																														func() any {
																															return alAnd(
																																xaeCheckErrorMsg(
																																	"t7-typed-bind-bang-alias-rejected",
																																	"(type UV (!vec i64)) (bind ((v UV)) (values #(1)) v)",
																																	"Type error: uniqueness annotation ! is not supported in lambda/bind",
																																),
																																func() any {
																																	return alAnd(
																																		xaeCheckErrorMsg(
																																			"t7-typed-bind-dup-var",
																																			"(bind ((a i64) (A str)) (values 1 \"x\") a)",
																																			"Duplicate variable",
																																		),
																																		func() any {
																																			return alAnd(
																																				xaeCheckError("t7-typed-bind-malformed", "(bind ((a)) (values 1) a)"),
																																				func() any {
																																					return xaeCheckErrorMsg(
																																						"t7-typed-bind-unknown-type",
																																						"(bind ((a UnknownT)) (values 1) a)",
																																						"Type error:",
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
}

// Check type-name shadowing and multi-value return guards.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityT7TypesTypedReturnRegressions() any {
	return alAnd(
		xaeCheckEval(
			"t7-adv-mod-4param-fn-starting-with-fn",
			"(module M\n         (export Pt make-pt pt-x call4 mk)\n         (struct Pt (x i64))\n         (def (call4 !e) ((f (fn (fn i64 i64 Pt) i64 !e)) (g fn) (a i64) (b i64) (p Pt)) -> i64 !e\n           (f g a b p))\n         (defmacro mk ()\n           `(lambda ((f (fn (fn i64 i64 Pt) i64)) (g fn) (a i64) (b i64) (p Pt)) -> i64\n              (f g a b p))))\n       (import M :as m)\n       (let ((h (m/mk)))\n         (list\n           (m/call4 (lambda (g a b p) (+ a b (m/pt-x p))) (lambda (x) x) 10 20 (m/make-pt 12))\n           (h (lambda (g a b p) (+ a b (m/pt-x p))) (lambda (x) x) 1 2 (m/make-pt 3))))",
			[]any{42, 6},
		),
		func() any {
			return alAnd(
				xaeAssertRun(
					"t7-adv-user-type-named-result",
					"(data Result (Ok (v i64)) Err)\n       (def f ((x i64)) -> (? Result) (if (> x 0) (Ok x) nil))\n       (def g ((x i64)) -> (tuple Result) (vec (Ok x)))\n       (def h ((x i64)) -> (future Result) (future (Ok x)))\n       (module RM\n         (export Result make-result result-v mk)\n         (struct Result (v i64))\n         (def mk ((x i64)) -> (? Result) (if (> x 0) (make-result x) nil)))\n       (import RM :as rm)\n       (list (f 0) (ok-v (f 42)) (ok-v (vec-ref (g 7) 0)) (ok-v (force (h 9))) (rm/result-v (rm/mk 11)))",
					[]any{nil, 42, 7, 9, 11},
					xaeMakeEnvCt(),
				),
				func() any {
					return alAnd(
						xaeCheckEval(
							"t7-adv-macro-named-tuple-in-ret-type",
							"(defmacro tuple (&rest xs) `(vec ,@xs))\n       (def f () -> (? (tuple i64 str)) (tuple 1 \"a\"))\n       (vec-ref (f) 0)",
							1,
						),
						func() any {
							return alAnd(
								xaeCheckErrorMsg(
									"t7-h1-lam-mv-ret-slot0",
									"(def mk (x y) (funcall (lambda () -> (values i64 str) (values x y))))\n       (bind (a b) (mk \"bad\" 123) a)",
									"Type error: lambda return slot 0 failed runtime type check",
								),
								func() any {
									return alAnd(
										xaeCheckErrorMsg(
											"t7-h1-lam-mv-ret-slot1",
											"(def mk (x y) (funcall (lambda () -> (values i64 str) (values x y))))\n       (bind (a b) (mk 42 123) a)",
											"Type error: lambda return slot 1 failed runtime type check",
										),
										func() any {
											return alAnd(
												xaeCheckErrorMsg(
													"t7-h1-lam-mv-ret-missing-slot",
													"(def mk (x) (funcall (lambda () -> (values i64 str) x)))\n       (bind (a b) (mk 42) a)",
													"Type error: lambda return slot 1 failed runtime type check",
												),
												func() any {
													return alAnd(
														xaeCheckErrorMsg(
															"t7-h1-lam-mv-1slot-bad",
															"(def mk (x) (funcall (lambda () -> (values i64) x)))\n       (mk \"bad\")",
															"Type error: expected i64, got string",
														),
														func() any {
															return alAnd(
																xaeCheckErrorMsg(
																	"t7-h1-lam-mv-tail-in-def",
																	"(def f (x y) -> i64 (funcall (lambda () -> (values i64 str) (values x y))))\n       (f 42 123)",
																	"Type error: lambda return slot 1 failed runtime type check",
																),
																func() any {
																	return xaeCheckEval(
																		"t7-h1-lam-mv-ret-ok-and-def-no-mv-guard",
																		"(def mk-ok (x y) (funcall (lambda () -> (values i64 str) (values x y))))\n       (def mk-opt (x) (funcall (lambda () -> (values i64 (? str)) x)))\n       (def mk-1 (x) (funcall (lambda () -> (values i64) x)))\n       (def mk-def (x y) -> (values i64 str) (values x y))\n       (def tail-ok (x y) -> i64 (funcall (lambda () -> (values i64 str) (values x y))))\n       (bind (a b) (mk-ok 42 \"ok\")\n         (bind (c d) (mk-opt 7)\n           (bind (e f) (mk-def \"raw\" 99)\n             (list a b c d (mk-1 11) e f (tail-ok 5 \"z\")))))",
																		[]any{42, "ok", 7, nil, 11, "raw", 99, 5},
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
}

// Check forged raw representations, tuples, and nullable i64 overflow.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityT7TypesTypedRepresentationGuards() any {
	return alAnd(
		xaeCheckErrorMsg(
			"t7-h2-raw-i64-forged-str",
			"(struct Pt (x i64) (y i64))\n       (def f ((p Pt)) -> i64 42)\n       (f (vec '__struct_pt \"bad\" 2))",
			"Runtime type error",
		),
		func() any {
			return alAnd(
				xaeCheckErrorMsg(
					"t7-h2-raw-i64-forged-ovf",
					"(struct Pt (x i64) (y i64))\n       (def f ((p Pt)) -> i64 42)\n       (f (vec '__struct_pt 99999999999999999999 2))",
					"Runtime type error",
				),
				func() any {
					return alAnd(
						xaeCheckErrorMsg(
							"t7-h2-raw-i64-opt-forged",
							"(struct Pt (x i64) (y i64))\n       (def f ((p (? Pt))) -> i64 42)\n       (f (vec '__struct_pt '(1) 2))",
							"Runtime type error",
						),
						func() any {
							return alAnd(
								xaeCheckErrorMsg(
									"t7-h2-raw-f64-forged-int",
									"(struct V2 (x f64) (y f64))\n       (def f ((v V2)) -> i64 42)\n       (f (vec '__struct_v2 1 2))",
									"Runtime type error",
								),
								func() any {
									return alAnd(
										xaeCheckErrorMsg(
											"t7-h2-tup-rejects-raw-i64-struct",
											"(struct Pt (x i64) (y i64))\n       (def f ((t (tuple any any any))) -> i64 (vec-len t))\n       (f (make-pt 1 2))",
											"Runtime type error",
										),
										func() any {
											return alAnd(
												xaeCheckErrorMsg(
													"t7-h2-tup-rejects-raw-f64-struct",
													"(struct V2 (x f64) (y f64))\n       (def f ((t (tuple any any any))) -> i64 (vec-len t))\n       (f (make-v2 1.0 2.0))",
													"Runtime type error",
												),
												func() any {
													return alAnd(
														xaeCheckEval(
															"t7-h2-raw-struct-and-tup-valid",
															"(struct Pt (x i64) (y i64))\n       (struct V2 (x f64) (y f64))\n       (struct Boxed (s str) (n i64))\n       (def fp ((p Pt)) -> i64 (pt-y p))\n       (def fv ((v V2)) -> f64 (v2-x v))\n       (def ft ((t (tuple any any any))) -> i64 (vec-len t))\n       (list (fp (make-pt 2000000000000000000 7))\n             (f64->int (fv (make-v2 3.0 4.0)))\n             (ft (vec 'tag 1 2))\n             (ft (make-boxed \"a\" 1)))",
															[]any{7, 3, 3, 3},
														),
														func() any {
															return alAnd(
																xaeCheckErrorMsg(
																	"t7-l2-opt-i64-param-bigint-ovf",
																	"(def f ((x (? i64))) -> (? i64) x)\n       (f 2000000000000000000)",
																	"Runtime type error",
																),
																func() any {
																	return alAnd(
																		xaeCheckErrorMsg(
																			"t7-l2-opt-i64-ret-bigint-ovf",
																			"(def f (x) -> (? i64) x)\n       (f 2000000000000000000)",
																			"i64 overflow:",
																		),
																		func() any {
																			return xaeCheckErrorMsg(
																				"t7-l2-opt-i64-param-non-int",
																				"(def f ((x (? i64))) -> (? i64) x)\n       (f \"bad\")",
																				"Runtime type error",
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
}

// Check raw and boxed struct parity, including actor round-trips.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityT7TypesRawStructs() any {
	return alAnd(
		xaeCheckEval(
			"t7-m3-raw-vs-boxed-both-directions",
			"(struct Pt (x i64) (y i64))\n       (struct FPt (x f64) (y f64))\n       (struct Pt1 (x i64))\n       (struct Pt4 (a i64) (b i64) (c i64) (d i64))\n       (def take-pt ((p Pt)) -> i64 (Pt-x p))\n       (def take-fpt ((p FPt)) -> f64 (FPt-x p))\n       (def take-tup3 ((t (tuple any any any))) -> i64 99)\n       (def take-opt-pt ((p (? Pt))) -> i64 (if (null p) -1 (Pt-x p)))\n       (def ok-val (th) !try\n         (let ((r (xa-try th)))\n           (if (and (vecp r) (eq (at r 0) 'ok)) (list 'ok (at r 1)) 'err)))\n       (let* ((rp (make-Pt 1 2))\n              (rfp (make-FPt 1.0 2.0))\n              (fp (vec '__struct_Pt 1 2))\n              (ffp (vec '__struct_FPt 1.0 2.0))\n              (rp2 (Pt-with-x rp 10))\n              (rfp2 (FPt-with-x rfp 10.0))\n              (vs-keep (vec-set rp 1 77))\n              (vs-prom0 (vec-set rp 0 '__struct_Pt))\n              (vs-proms (vec-set rp 1 \"hi\"))\n              (vs-fkeep (vec-set rfp 1 77.0))\n              (vs-fprom (vec-set rfp 1 5))\n              (f-lam-pt (lambda ((p Pt)) -> i64 (Pt-x p)))\n              (f-lam-tup3 (lambda ((t (tuple any any any))) -> i64 99))\n              (m1 (put (map) rp 'from-rp))\n              (m2 (put (map) fp 'from-fp)))\n         (list\n           ;; Forge rejection & real acceptance\n           (ok-val (lambda () (take-pt fp)))\n           (ok-val (lambda () (take-fpt ffp)))\n           (ok-val (lambda () (take-tup3 fp)))\n           (ok-val (lambda () (take-tup3 ffp)))\n           (ok-val (lambda () (take-pt rp)))\n           (ok-val (lambda () (take-tup3 rp)))\n           (ok-val (lambda () (take-tup3 rfp)))\n           (ok-val (lambda () (take-opt-pt fp)))\n           (ok-val (lambda () (take-opt-pt rp)))\n           (ok-val (lambda () (Pt-x fp)))\n           (ok-val (lambda () (FPt-x ffp)))\n           (ok-val (lambda () (Pt-with-x fp 10)))\n           (ok-val (lambda () (FPt-with-x ffp 10.0)))\n           ;; Updaters stay raw\n           (ok-val (lambda () (take-pt rp2)))\n           (ok-val (lambda () (take-tup3 rp2)))\n           (ok-val (lambda () (take-tup3 rfp2)))\n           ;; vec-set preserves on representable field write and promotes on slot-0 / non-representable write\n           (ok-val (lambda () (take-pt vs-keep)))\n           (ok-val (lambda () (take-tup3 vs-keep)))\n           (ok-val (lambda () (take-tup3 vs-prom0)))\n           (ok-val (lambda () (take-pt vs-prom0)))\n           (ok-val (lambda () (take-tup3 vs-proms)))\n           (ok-val (lambda () (take-pt vs-proms)))\n           (ok-val (lambda () (take-tup3 vs-fkeep)))\n           (ok-val (lambda () (take-tup3 vs-fprom)))\n           (ok-val (lambda () (take-fpt vs-fprom)))\n           ;; Typed lambda\n           (ok-val (lambda () (f-lam-pt rp)))\n           (ok-val (lambda () (f-lam-pt fp)))\n           (ok-val (lambda () (f-lam-tup3 rp)))\n           (ok-val (lambda () (f-lam-tup3 fp)))\n           ;; Vector interop, lengths (1/2/4 fields), elt, equal, format-sexp/str, predicates, match, pmap-vec/pfold, maps\n           (vecp rp) (vec-len rp) (len rp) (vec-len (make-Pt1 9)) (vec-len (make-Pt4 1 2 3 4))\n           (length rp) (length (make-Pt1 9)) (length (make-Pt4 1 2 3 4)) (elt rp 0) (elt (make-Pt4 1 2 3 4) 0)\n           (vec-ref rp 0) (vec-ref rp 1) (at rp -1) (vec-get-or rp 2 -1)\n           (equal rp fp) (equal fp rp) (equal rfp ffp) (equal (list rp) (list fp))\n           (format-sexp rp) (str rp)\n           (Pt-p rp) (Pt-p fp) (FPt-p rfp) (FPt-p ffp)\n           (match rp ((Pt x y) (+ x y)) (_ -1))\n           (match fp ((Pt x y) (+ x y)) (_ -1))\n           (ok-val (lambda () (pmap-vec (lambda (x) (str x)) rp)))\n           (ok-val (lambda () (pfold (lambda (a b) (cat a b)) (lambda (x) (str x)) \"\" rp)))\n           (get m1 (make-Pt 1 2)) (get m1 fp) (get m2 rp)\n           (ok-val (lambda () (take-pt (car (map-keys m1)))))))",
			[]any{
				alSym("err"),
				alSym("err"),
				[]any{alSym("ok"), 99},
				[]any{alSym("ok"), 99},
				[]any{alSym("ok"), 1},
				alSym("err"),
				alSym("err"),
				alSym("err"),
				[]any{alSym("ok"), 1},
				alSym("err"),
				alSym("err"),
				alSym("err"),
				alSym("err"),
				[]any{alSym("ok"), 10},
				alSym("err"),
				alSym("err"),
				[]any{alSym("ok"), 77},
				alSym("err"),
				[]any{alSym("ok"), 99},
				alSym("err"),
				[]any{alSym("ok"), 99},
				alSym("err"),
				alSym("err"),
				[]any{alSym("ok"), 99},
				alSym("err"),
				[]any{alSym("ok"), 1},
				alSym("err"),
				alSym("err"),
				[]any{alSym("ok"), 99},
				true,
				3,
				3,
				2,
				5,
				3,
				2,
				5,
				nil,
				nil,
				alSym("__struct_pt"),
				1,
				2,
				2,
				true,
				true,
				true,
				true,
				"#(__struct_pt 1 2)",
				"#(__struct_pt 1 2)",
				true,
				nil,
				true,
				nil,
				3,
				-1,
				alSym("err"),
				alSym("err"),
				alSym("from-rp"),
				alSym("from-rp"),
				alSym("from-fp"),
				[]any{alSym("ok"), 1},
			},
		),
		func() any {
			return xaeCheckEval(
				"t7-m3-raw-struct-actor-roundtrip",
				"(struct Pt (x i64) (y i64))\n       (def take-pt ((p Pt)) -> i64 (Pt-x p))\n       (def take-tup3 ((t (tuple any any any))) -> i64 99)\n       (def echo (dst p) !actors (send dst p))\n       (let* ((rp (make-Pt 41 42))\n              (me (self))\n              (_c (spawn echo (list me rp)))\n              (got (recv))\n              (r-tup (xa-try (lambda () (take-tup3 got)))))\n         (list (take-pt got) (at r-tup 0)))",
				[]any{41, alSym("err")},
			)
		},
	)
}

// Check evaluator regressions in equality, actor messaging, and value guards.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityT7TypesWave8Eval() any {
	return alAnd(
		(xaeMacMgidLoop("__mg_1152921504606846975_x", 5, 26, 0) == 1152921504606846975),
		func() any {
			return alAnd(
				(xaeMacMgidLoop("__mg_1152921504606846976_x", 5, 26, 0) == -1),
				func() any {
					return alAnd(
						(xaeMacParseMgId("__mg_99999999999999999999999999_x", 5, 33, 0) == -1),
						func() any {
							return alAnd(
								xaeCheckEval(
									"w8-eval1-deep-list-equal",
									"(def mk (n acc) (if (= n 0) acc (mk (- n 1) (cons 1 acc))))\n       (equal (mk 600 nil) (mk 600 nil))",
									true,
								),
								func() any {
									return alAnd(
										xaeCheckEval(
											"w8-eval2-nan-map-raw-send",
											"(struct Pt (x i64) (y i64))\n       (let ((m (put (map) (f64/ 0.0 0.0) (make-Pt 1 2))))\n         (send (self) m)\n         (let ((got (recv)))\n           (list (len got) (mapp got) (vecp got) (equal got got))))",
											[]any{1, true, nil, nil},
										),
										func() any {
											return alAnd(
												xaeCheckError(
													"w8-eval2-nan-map-fpt-closure-send",
													"(struct FPt (x f64) (y f64))\n       (let ((m (put (map) (make-FPt (f64/ 0.0 0.0) 1.0) (lambda (x) x))))\n         (send (self) m))",
												),
												func() any {
													return alAnd(
														xaeCheckError(
															"w8-eval2-nan-map-merge-closure-send",
															"(let* ((m0 (put (map) (f64/ 0.0 0.0) (lambda (x) x)))\n              (m1 (map-merge (map) m0)))\n         (send (self) m1))",
														),
														func() any {
															return alAnd(
																xaeCheckEval(
																	"w8-eval3-raw-length",
																	"(struct P1 (a i64))\n       (struct P4 (a i64) (b i64) (c i64) (d i64))\n       (struct F4 (a f64) (b f64) (c f64) (d f64))\n       (list (length (make-P1 1))\n             (length (make-P4 1 2 3 4))\n             (length (make-F4 1.0 2.0 3.0 4.0)))",
																	[]any{2, 5, 5},
																),
																func() any {
																	return alAnd(
																		xaeCheckEval(
																			"w8-eval4-lam-def-mv-trunc",
																			"(def (wrap a) ((x a))\n         (let ((f (lambda () -> a (values x 99))))\n           (bind (u v) (f) (list u v))))\n       (def d1 () -> (values i64) (values 10 20))\n       (def d2 () -> (values any) (values 10 20))\n       (let ((l-any (lambda () -> any (values 10 20)))\n             (l-bool (lambda () -> bool (values 10 20)))\n             (l-opt (lambda () -> (? any) (values 10 20)))\n             (l-mv1 (lambda () -> (values i64 str) (values 10 \"hi\" 30)))\n             (l-mv2 (lambda () -> (values i64 any) (values 10 20 30)))\n             (l-mv-triv (lambda () -> (values any any) (values 10 20 30))))\n         (list\n           (bind (a b) (l-any) (list a b))\n           (bind (a b) (l-bool) (list a b))\n           (bind (a b) (l-opt) (list a b))\n           (wrap 42)\n           (bind (a b c) (l-mv1) (list a b c))\n           (bind (a b c) (l-mv2) (list a b c))\n           (bind (a b c) (l-mv-triv) (list a b c))\n           (bind (a b) (d1) (list a b))\n           (bind (a b) (d2) (list a b))))",
																			[]any{
																				[]any{10, nil},
																				[]any{10, nil},
																				[]any{10, nil},
																				[]any{42, nil},
																				[]any{10, "hi", nil},
																				[]any{10, 20, nil},
																				[]any{10, 20, 30},
																				[]any{10, nil},
																				[]any{10, nil},
																			},
																		),
																		func() any {
																			return alAnd(
																				xaeCheckEval(
																					"w8-eval4-lam-mv-nonl-err",
																					"(let ((f (lambda () -> (values i64 str) (values 10 20))))\n         (xa-try (lambda () (f))))",
																					[]any{alSym("err"), "Type error: lambda return slot 1 failed runtime type check"},
																				),
																				func() any {
																					return alAnd(
																						xaeCheckErrorMsg("w8-eval5-host-err-caught", "(f64->int (f64/ 0.0 0.0))", "f64->int:"),
																						func() any {
																							return alAnd(
																								xaeCheckEval(
																									"w8-eval6-elt-raw-struct",
																									"(struct Pt (x i64) (y i64))\n       (let ((p (make-Pt 10 20)))\n         (list (elt p 0) (elt p 1) (elt p 2)))",
																									[]any{nil, nil, nil},
																								),
																								func() any {
																									return alAnd(
																										xaeCheckEval(
																											"w8-eval8-case-vec-datum",
																											"(list\n         (case #(1 2) (#(1 2) 'hit-vec) (else 'miss-vec))\n         (case '__xa_vec_lit (#(1 2) 'hit-sym) (else 'miss-sym))\n         (case 1 (#(1 2) 'hit-1) (else 'miss-1))\n         (case #(1 2) ((#(1 2)) 'hit-nested) (else 'miss-nested)))",
																											[]any{alSym("miss-vec"), alSym("hit-sym"), alSym("hit-1"), alSym("hit-nested")},
																										),
																										func() any {
																											return alAnd(
																												xaeCheckEval(
																													"w8-eval9-dag-send-raw",
																													"(struct Pt (x i64) (y i64))\n       (def mk-dag (n leaf)\n         (if (= n 0) leaf\n           (let ((s (mk-dag (- n 1) leaf))) (cons s s))))\n       (def walk (n x)\n         (if (= n 0) x (walk (- n 1) (car x))))\n       (let ((d (mk-dag 20 (make-Pt 7 8))))\n         (send (self) d)\n         (Pt-x (walk 20 (recv))))",
																													7,
																												),
																												func() any {
																													return xaeCheckEval(
																														"w8-eval10-adt-pred-forged-len",
																														"(data MyT (MkA (x i64)) (MkB (x i64) (y i64)))\n       (let* ((a (MkA 1))\n              (bad (vec (vec-ref a 0) 1 2 3)))\n         (list (MyT-p a) (MyT-p bad)))",
																														[]any{true, true},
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
}

// Check deep wire data, typed actors, and equality and return guard boundaries.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityT7TypesWave8Review() any {
	return alAnd(
		xaeCheckEval(
			"w8-rev1-wire-pack-50k-iterative",
			"(struct Pt (x i64) (y i64))\n       (def mk-list (n acc) (if (= n 0) acc (mk-list (- n 1) (cons 1 acc))))\n       (let ((d (cons (make-Pt 9 10) (mk-list 50000 nil))))\n         (send (self) d)\n         (let ((r (recv))) (list (Pt-x (car r)) (len (cdr r)))))",
			[]any{9, 50000},
		),
		func() any {
			return alAnd(
				xaeCheckEval(
					"w8-spot-h1-spawn-typed-lambda",
					"(let ((me (self)))\n         (spawn (lambda ((x i64)) -> i64 (send me (+ x 1)) (+ x 1)) (list 41))\n         (recv))",
					42,
				),
				func() any {
					return alAnd(
						xaeCheckEval(
							"w8-spot-h2-nan-map-struct-pred",
							"(struct Box (x any) (y any))\n       (def id (x) x)\n       (list (Box-p (id (put (map) (f64/ 0.0 0.0) 1)))\n             (Box-p (id (put (map) 1 (f64/ 0.0 0.0)))))",
							[]any{nil, nil},
						),
						func() any {
							return alAnd(
								xaeCheckEval(
									"w8-rev2-dag-behind-1024-nodes",
									"(struct Pt (x i64) (y i64))\n       (def mk-list (n acc) (if (= n 0) acc (mk-list (- n 1) (cons 1 acc))))\n       (def mk-dag (n leaf) (if (= n 0) leaf (let ((s (mk-dag (- n 1) leaf))) (cons s s))))\n       (def walk (n x) (if (= n 0) x (walk (- n 1) (car x))))\n       (let ((d (cons (mk-list 1100 nil) (mk-dag 20 (make-Pt 7 8))))\n             (nan-key (cons (mk-list 1100 nil) (mk-dag 22 1)))\n             (raw-key (cons (mk-list 1100 nil) (mk-dag 22 (make-Pt 1 2)))))\n         (send (self) d)\n         (list (Pt-x (walk 20 (cdr (recv))))\n               (get (put (map) nan-key 99) nan-key)\n               (len (map-keys (put (put (map) raw-key 10) (list 1) 20)))))",
									[]any{7, 99, 2},
								),
								func() any {
									return alAnd(
										xaeCheckEval(
											"w8-rev3-lam-vs-def-ret-wording",
											"(def id (x) x)\n       (def d-v1 () -> (values i64) (id \"bad\"))\n       (def d-1 () -> i64 (id \"bad\"))\n       (let ((l-1 (id (lambda () -> i64 (id \"bad\"))))\n             (l-v1 (id (lambda () -> (values i64) (id \"bad\"))))\n             (l-v2 (id (lambda () -> (values i64 str) (values (id \"bad\") (id 99)))))\n             (l-mv (id (lambda () -> (values i64) (funcall (id (lambda () (values \"bad\" 20))))))))\n         (list\n           (xa-try (lambda () (funcall (id d-v1))))\n           (xa-try (lambda () (funcall (id d-1))))\n           (xa-try (lambda () (funcall l-1)))\n           (xa-try (lambda () (funcall l-v1)))\n           (xa-try (lambda () (funcall l-v2)))\n           (xa-try (lambda () (funcall l-mv)))))",
											[]any{
												[]any{alSym("ok"), "bad"},
												[]any{alSym("err"), "Type error: expected i64, got string\n"},
												[]any{alSym("err"), "Type error: expected i64, got string\n"},
												[]any{alSym("err"), "Type error: expected i64, got string\n"},
												[]any{alSym("err"), "Type error: lambda return slot 0 failed runtime type check"},
												[]any{alSym("err"), "Type error: expected i64, got string\n"},
											},
										),
										func() any {
											return xaeCheckEval(
												"w8-rev4-equal-depth-512-boundary",
												"(def mk-car (n acc) (if (= n 0) acc (mk-car (- n 1) (cons acc nil))))\n       (def mk-vec (n acc) (if (= n 0) acc (mk-vec (- n 1) (vec acc))))\n       (def eq-car (n) (at (xa-try (lambda () (equal (mk-car n 1) (mk-car n 1)))) 0))\n       (def eq-vec (n) (at (xa-try (lambda () (equal (mk-vec n 1) (mk-vec n 1)))) 0))\n       (list (eq-car 511) (eq-car 512) (eq-car 513)\n             (eq-vec 511) (eq-vec 512) (eq-vec 513))",
												[]any{alSym("ok"), alSym("ok"), alSym("err"), alSym("ok"), alSym("ok"), alSym("err")},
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
}

// Check closed unions and actor PID annotations and their guard failures.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityT7TypesUnionsAndPids() any {
	return alAnd(
		xaeCheckEval(
			"t9a-types",
			"(struct RawPt (x i64) (y i64))\n       (type U (or i64 str))\n       (type OptU (? U))\n       (def pick ((x (or i64 str))) -> (or i64 str) x)\n       (def pick-opt ((x (? (or i64 str)))) -> (? (or i64 str)) x)\n       (def pick-nil ((x (or i64 nil))) -> (or nil i64) x)\n       (def pick-alias ((x U)) -> OptU x)\n       (def pick-dup ((x (or i64 i64))) -> i64 x)\n       (def pick-any ((x (or i64 any))) -> bool t)\n       (def shape ((x (or RawPt (tuple i64 str)))) -> bool t)\n       (def pid-arg ((p (pid i64))) -> bool (pidp p))\n       (def rest-def ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs)))\n       (def rest-bare ((a i64) &rest xs) -> i64 (+ a (len xs)))\n       (def rest-alias ((a i64) &rest (xs (list U))) -> i64 (+ a (len xs)))\n       (defmacro mk-rest-lam ()\n         `(lambda ((a i64) &rest (ys (list i64))) -> i64 (+ a (len ys))))\n       (module TM\n         (export pick-m rest-m)\n         (def pick-m ((x (or i64 str))) -> (or i64 str) x)\n         (def rest-m ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs))))\n       (import TM :as tm)\n       (let ((lam-rest (mk-rest-lam))\n             (lam-union (lambda ((x (or i64 str))) -> (or i64 str) x)))\n         (list (pick 7) (pick \"s\")\n               (pick-opt nil) (pick-opt 3) (pick-opt \"t\")\n               (pick-nil nil) (pick-nil 5)\n               (pick-alias 9) (pick-dup 4) (pick-any \"anything\")\n               (shape (make-rawpt 1 2)) (shape (vec 3 \"s\"))\n               (pid-arg (self))\n               (rest-def 1 2 3) (rest-bare 1 2 3 4) (rest-alias 2 1)\n               (lam-rest 10 1 2) (lam-union \"u\")\n               (tm/pick-m 4) (tm/rest-m 1 9)))",
			[]any{7, "s", nil, 3, "t", nil, 5, 9, 4, true, true, true, true, 3, 4, 3, 12, "u", 4, 2},
		),
		func() any {
			return alAnd(
				xaeAssertRun(
					"t9a-union-in-ret-type-not-refinement",
					"(def f ((xs (list i64))) -> (list (or i64 str)) xs)\n       (def g ((x i64)) -> (pid (tuple i64 str)) !actors (self))\n       (list (len (f '(1 2))) (pidp (g 1)))",
					[]any{2, true},
					xaeMakeEnvCt(),
				),
				func() any {
					return alAnd(
						xaeAssertRun(
							"r42-nil-nested-union-in-ret-type-not-refinement",
							"(def f () -> (list (or nil i64)) (list 1 nil))\n       (def g () -> (vec (or nil (or nil i64))) (vec 2 nil))\n       (def h () -> (list (or (or i64 str) bool)) (list 1 \"a\" t))\n       (list (len (f)) (vec-len (g)) (len (h)))",
							[]any{2, 2, 3},
							xaeMakeEnvCt(),
						),
						func() any {
							return alAnd(
								xaeAssertErrMsg(
									"r42-or-refinement-still-checked",
									"(def f ((n i64)) -> (list (or nil (= n 1))) (list n)) (f 2)",
									"Contract violation (ensures) in f",
									xaeMakeEnvCt(),
								),
								func() any {
									return alAnd(
										xaeCheckErrorMsg(
											"r42-all-nil-union-in-ret-type-rejected",
											"(def f () -> (list (or nil nil)) (list nil)) 1",
											"Type error: union type or cannot contain only nil",
										),
										func() any {
											return alAnd(
												xaeCheckErrorMsg(
													"t9a-union-param-guard",
													"(def f ((x (or i64 str))) -> (or i64 str) x) (f 'sym)",
													"Type error: expected i64 | str, got symbol",
												),
												func() any {
													return alAnd(
														xaeCheckErrorMsg(
															"t9a-union-ret-guard",
															"(def f (x) -> (or i64 str) x) (f 1.5)",
															"Type error: expected i64 | str, got f64",
														),
														func() any {
															return alAnd(
																xaeCheckErrorMsg(
																	"t9a-opt-union-param-guard",
																	"(def f ((x (? (or i64 str)))) -> (? (or i64 str)) x) (f 1.5)",
																	"Type error: expected (? (i64 | str)), got f64",
																),
																func() any {
																	return alAnd(
																		xaeCheckErrorMsg(
																			"t9a-union-struct-tuple-forged-rejected",
																			"(struct RawPt (x i64) (y i64))\n       (def f ((x (or RawPt (tuple i64 str)))) -> bool t)\n       (f (vec '__struct_rawpt 1 2))",
																			"Type error: expected rawpt | (tuple 2), got vec",
																		),
																		func() any {
																			return alAnd(
																				xaeCheckError(
																					"t9a-union-struct-tuple-wrong-len-rejected",
																					"(struct RawPt (x i64) (y i64))\n       (def f ((x (or RawPt (tuple i64 str)))) -> bool t)\n       (f (vec 1 2 3))",
																				),
																				func() any {
																					return alAnd(
																						xaeCheckErrorMsg(
																							"t9a-union-arity-rejected",
																							"(def f ((x (or i64))) x) 1",
																							"Type error: or expects at least 2 type arguments",
																						),
																						func() any {
																							return alAnd(
																								xaeCheckErrorMsg(
																									"t9a-union-unique-member-rejected",
																									"(def f ((x (or i64 !vec))) x) 1",
																									"Type error:",
																								),
																								func() any {
																									return alAnd(
																										xaeCheckErrorMsg(
																											"t9a-union-unknown-member-rejected",
																											"(def f ((x (or i64 UnknownT))) x) 1",
																											"Type error: unknown type unknownt",
																										),
																										func() any {
																											return alAnd(
																												xaeCheckErrorMsg(
																													"t9a-pid-guard",
																													"(def f ((p (pid i64))) -> bool t) (f 42)",
																													"Runtime type error",
																												),
																												func() any {
																													return alAnd(
																														xaeCheckErrorMsg(
																															"t9a-pid-arity0-rejected",
																															"(def f ((x (pid))) x) 1",
																															"Type error: pid expects 1 type argument",
																														),
																														func() any {
																															return alAnd(
																																xaeCheckErrorMsg(
																																	"t9a-pid-arity2-rejected",
																																	"(def f ((x (pid i64 str))) x) 1",
																																	"Type error: pid expects 1 type argument",
																																),
																																func() any {
																																	return xaeCheckErrorMsg("t9a-pid-unique-arg-rejected", "(def f ((x (pid !vec))) x) 1", "Type error:")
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
}

// Check typed rest syntax, list guards, contracts, and dynamic arity.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityT7TypesTypedRest() any {
	return alAnd(
		xaeCheckErrorMsg(
			"t9a-rest-non-list-rejected",
			"(def f ((a i64) &rest (xs i64)) a) 1",
			"Type error: &rest parameter annotation must be a list type (xs in defun)",
		),
		func() any {
			return alAnd(
				xaeCheckErrorMsg(
					"t9a-rest-vec-rejected",
					"(def f (&rest (xs (vec i64))) xs) 1",
					"Type error: &rest parameter annotation must be a list type (xs in defun)",
				),
				func() any {
					return alAnd(
						xaeCheckErrorMsg(
							"t9a-rest-unique-rejected",
							"(def f (&rest (xs !vec)) xs) 1",
							"Type error: &rest parameter xs in defun cannot be a !unique type",
						),
						func() any {
							return alAnd(
								xaeCheckErrorMsg(
									"t9a-rest-unique-alias-rejected",
									"(type UV (!vec i64)) (def f (&rest (xs UV)) xs) 1",
									"Type error: &rest parameter annotation must be a list type (xs in defun)",
								),
								func() any {
									return alAnd(
										xaeCheckErrorMsg(
											"t9a-rest-trailing-param-rejected",
											"(def f ((a i64) &rest xs y) a) 1",
											"Invalid &rest parameter in defun",
										),
										func() any {
											return alAnd(
												xaeCheckErrorMsg(
													"t9a-rest-missing-binder-rejected",
													"(def f ((a i64) &rest) a) 1",
													"Invalid &rest parameter in defun",
												),
												func() any {
													return alAnd(
														xaeCheckEval(
															"t9a-rest-inline-refinement",
															"(def sum-rest ((a i64) &rest (xs (list i64) (>= (len xs) 0))) -> i64 (+ a (len xs)))\n       (list (sum-rest 1) (sum-rest 1 2 3))",
															[]any{1, 3},
														),
														func() any {
															return alAnd(
																xaeAssertRun(
																	"t9a-rest-inline-refinement-contract-ok",
																	"(def need1 ((a i64) &rest (xs (list i64) (>= (len xs) 1))) -> i64 (+ a (len xs)))\n       (list (need1 1 2))",
																	[]any{2},
																	xaeMakeEnvCt(),
																),
																func() any {
																	return alAnd(
																		xaeAssertErrMsg(
																			"t9a-rest-inline-refinement-contract-violation",
																			"(def need1 ((a i64) &rest (xs (list i64) (>= (len xs) 1))) -> i64 (+ a (len xs)))\n       (need1 1)",
																			"Contract violation (requires) in need1",
																			xaeMakeEnvCt(),
																		),
																		func() any {
																			return alAnd(
																				xaeCheckErrorMsg(
																					"t9a-rest-refined-non-list-rejected",
																					"(def f ((a i64) &rest (xs i64 (>= (len xs) 0))) a) 1",
																					"Type error: &rest parameter annotation must be a list type (xs in defun)",
																				),
																				func() any {
																					return alAnd(
																						xaeCheckErrorMsg(
																							"t9a-rest-four-element-binder-rejected",
																							"(def f ((a i64) &rest (xs (list i64) (>= (len xs) 0) extra)) a) 1",
																							"Invalid &rest parameter in defun",
																						),
																						func() any {
																							return alAnd(
																								xaeCheckErrorMsg(
																									"t9a-lam-rest-refinement-rejected",
																									"(lambda ((a i64) &rest (xs (list i64) (>= (len xs) 0))) a)",
																									"Malformed argument list",
																								),
																								func() any {
																									return alAnd(
																										xaeCheckErrorMsg(
																											"t9a-lam-rest-non-list-rejected",
																											"(lambda ((a i64) &rest (xs (vec i64))) a)",
																											"Type error: &rest parameter annotation must be a list type (xs in lambda)",
																										),
																										func() any {
																											return alAnd(
																												xaeCheckEval(
																													"t9a-lam-rest-packed-list-guard",
																													"(list ((lambda ((a i64) &rest (xs (list i64))) xs) 1 \"bad\")\n             ((lambda ((a i64) &rest (xs (list i64))) xs) 1))",
																													[]any{[]any{"bad"}, nil},
																												),
																												func() any {
																													return alAnd(
																														xaeCheckEval(
																															"t9a-rest-runtime",
																															"(def lsum ((xs (list i64)) (acc i64)) -> i64\n         (if (null xs) acc (lsum (cdr xs) (+ acc (car xs)))))\n       (def sum-all ((a i64) &rest (xs (list i64))) -> i64 (+ a (lsum xs 0)))\n       (def- priv-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (lsum xs 0)))\n       (defun old-sum ((a i64) (b i64) &rest (xs (list i64))) -> i64 (+ a (+ b (lsum xs 0))))\n       (defun-local loc-sum (&rest (xs (list i64))) -> i64 (lsum xs 0))\n       (def g (&rest xs) xs)\n       (def bare-fix (a &rest xs) (cons a xs))\n       (let ((f (lambda ((a i64) &rest (xs (list i64))) -> i64 (+ a (lsum xs 0))))\n             (bf (lambda (a &rest xs) (cons a xs))))\n         (list (sum-all 10)\n               (sum-all 10 1 2 3)\n               (apply sum-all 10 (list 1 2 3))\n               (apply sum-all 10 1 2 (list 3))\n               (apply sum-all (list 10 1 2 3))\n               (apply sum-all (list 10))\n               (apply sum-all 10 nil)\n               (priv-sum 5 2 3)\n               (old-sum 1 2 3 4)\n               (apply old-sum 1 (list 2 3 4))\n               (loc-sum)\n               (loc-sum 1 2 3)\n               (g)\n               (g 1 \"x\" 'y)\n               (apply g (list 7 8))\n               (bare-fix 1 \"mixed\" 'k)\n               (funcall f 10)\n               (funcall f 10 1 2 3)\n               (apply f 10 (list 1 2 3))\n               (apply f (list 10 1 2 3))\n               (funcall bf 1 \"a\" 2)\n               (apply bf (list 1 \"a\" 2))))",
																															[]any{
																																10,
																																16,
																																16,
																																16,
																																16,
																																10,
																																10,
																																10,
																																10,
																																10,
																																0,
																																6,
																																nil,
																																[]any{1, "x", alSym("y")},
																																[]any{7, 8},
																																[]any{1, "mixed", alSym("k")},
																																10,
																																16,
																																16,
																																16,
																																[]any{1, "a", 2},
																																[]any{1, "a", 2},
																															},
																														),
																														func() any {
																															return alAnd(
																																xaeCheckEval(
																																	"t9a-rest-def-packed-list-guard",
																																	"(def sum-all ((a i64) &rest (xs (list i64))) -> i64 a)\n       (list (sum-all 10 1 \"bad\") (apply sum-all 10 (list 1 \"bad\"))\n             (apply (lambda ((a i64) &rest (xs (list i64))) a) 1 (list 5 \"bad\")))",
																																	[]any{10, 10, 1},
																																),
																																func() any {
																																	return alAnd(
																																		xaeCheckErrorMsg(
																																			"t9a-rest-apply-non-list-rejected",
																																			"(def sum-all ((a i64) &rest (xs (list i64))) -> i64 a) (apply sum-all 10 7)",
																																			"apply expects a proper list as its last argument",
																																		),
																																		func() any {
																																			return alAnd(
																																				xaeCheckErrorMsg(
																																					"t9a-rest-arity-def-err",
																																					"(def sum-all ((a i64) &rest (xs (list i64))) -> i64 a) (sum-all)",
																																					"Arity mismatch: sum-all expects at least 1 argument, got 0",
																																				),
																																				func() any {
																																					return alAnd(
																																						xaeCheckErrorMsg(
																																							"t9a-rest-arity-apply-err",
																																							"(def sum-all ((a i64) &rest (xs (list i64))) -> i64 a) (apply sum-all nil)",
																																							"Arity mismatch: sum-all expects at least 1 argument, got 0",
																																						),
																																						func() any {
																																							return xaeCheckErrorMsg(
																																								"t9a-rest-arity-lam-err",
																																								"((lambda ((a i64) (b i64) &rest (xs (list i64))) a) 1)",
																																								"Arity mismatch: function expects at least 2 arguments, got 1",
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
}

// Check effect binders and length-indexed return types under contract checking.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityT7TypesEffectHeaders() any {
	return alAnd(
		xaeCheckEval(
			"t9b-types",
			"(struct (Router !e) (h (fn (i64) i64 !e)) (nm str))\n       (data (Box !e) (Mk (f (fn () i64 !e))) Empty)\n       (type (Handler !e) (fn (i64) i64 !e))\n       (type V4 (f64-vec 4))\n       (struct Lanes (v (f64-vec 4)) (b (u8-vec 2)))\n       (def run-io ((r (Router !io)) (x i64)) -> i64 (funcall (router-h r) x))\n       (def run-pure ((h (Handler !pure)) (x i64)) -> i64 (funcall h x))\n       (def (run-poly !e) ((r (Router !e)) (x i64)) -> i64 !e (funcall (router-h r) x))\n       (def boxed ((b (Box !io))) -> bool (box-p b))\n       (def f64-4 ((v (f64-vec 4))) -> (f64-vec 4) v)\n       (def f64-4u ((v (!f64-vec 4))) -> i64 (f64-vec-len v))\n       (def i64-2 ((v (i64-vec 2))) -> (i64-vec 2) v)\n       (def f32-2 ((v (f32-vec 2))) -> i64 (f32-vec-len v))\n       (def i32-2 ((v (i32-vec 2))) -> i64 (i32-vec-len v))\n       (def u8-3 ((v (u8-vec 3))) -> i64 (u8-vec-len v))\n       (def vec-3 ((v (vec i64 3))) -> (vec i64 3) v)\n       (def vec-3u ((v (!vec i64 3))) -> i64 (len v))\n       (def vec-0 ((v (vec i64 0))) -> i64 (len v))\n       (def alias-4 ((v V4)) -> V4 v)\n       (let ((fv (f64-vec-from-list (list 1.0 2.0 3.0 4.0)))\n             (lam (lambda ((x i64)) -> i64 (+ x 1))))\n         (list (run-io (make-router lam \"r\") 41)\n               (run-pure lam 1)\n               (run-poly (make-router lam \"p\") 7)\n               (boxed (Mk (lambda () -> i64 3)))\n               (f64-vec-len (f64-4 fv))\n               (f64-4u fv)\n               (i64-vec-len (i64-2 (i64-vec-make 2 5)))\n               (f32-2 (f32-vec-make 2 1.0))\n               (i32-2 (i32-vec-make 2 1))\n               (u8-3 (u8-vec-make 3 7))\n               (len (vec-3 (vec 1 2 3)))\n               (vec-3u (vec 1 2 3))\n               (vec-0 (vec))\n               (f64-vec-len (alias-4 fv))\n               (u8-vec-len (lanes-b (make-lanes fv (u8-vec-make 2 1))))))",
			[]any{42, 2, 8, true, 4, 4, 2, 2, 2, 3, 3, 3, 0, 4, 2},
		),
		func() any {
			return alAnd(
				xaeAssertRun(
					"t9b-ret-type-not-refinement",
					"(struct (Router !e) (h (fn (i64) i64 !e)))\n       (def mk-f64 ((x i64)) -> (f64-vec 4) (f64-vec-from-list (list 1.0 2.0 3.0 4.0)))\n       (def mk-vec ((x i64)) -> (vec i64 4) (vec 1 2 3 4))\n       (def mk-router ((x i64)) -> (Router !io) (make-router (lambda ((n i64)) -> i64 n)))\n       (list (f64-vec-len (mk-f64 1)) (len (mk-vec 1)) (router-p (mk-router 1)))",
					[]any{4, 4, true},
					xaeMakeEnvCt(),
				),
				func() any {
					return alAnd(
						xaeCheckErrorMsg(
							"t9b-struct-concrete-eff-binder-rejected",
							"(struct (R !io) (x i64)) 1",
							"Type error: invalid effect parameter !io in r",
						),
						func() any {
							return alAnd(
								xaeCheckErrorMsg(
									"t9b-data-dyn-eff-binder-rejected",
									"(data (D !dyn) (Mk (x i64))) 1",
									"Type error: invalid effect parameter !dyn in d",
								),
								func() any {
									return alAnd(
										xaeCheckErrorMsg(
											"t9b-alias-pure-eff-binder-rejected",
											"(type (H !pure) i64) 1",
											"Type error: invalid effect parameter !pure in h",
										),
										func() any {
											return alAnd(
												xaeCheckErrorMsg(
													"t9b-struct-unique-binder-rejected",
													"(struct (R !vec) (x i64)) 1",
													"Type error: invalid effect parameter !vec in r",
												),
												func() any {
													return alAnd(
														xaeCheckErrorMsg(
															"t9b-struct-dup-eff-binder-rejected",
															"(struct (R !e !e) (x i64)) 1",
															"Type error: duplicate effect parameter !e in r",
														),
														func() any {
															return alAnd(
																xaeCheckErrorMsg(
																	"t9b-struct-undeclared-eff-rejected",
																	"(struct (R !e) (h (fn (i64) i64 !q))) 1",
																	"Type error: unknown effect !q",
																),
																func() any {
																	return alAnd(
																		xaeCheckErrorMsg(
																			"t9b-alias-undeclared-eff-rejected",
																			"(type (H !e) (fn (i64) i64 !q)) 1",
																			"Type error: unknown effect !q",
																		),
																		func() any {
																			return alAnd(
																				xaeCheckErrorMsg(
																					"t9b-eff-type-arg-undeclared-rejected",
																					"(struct (R !e) (x i64)) (def f ((r (R !bogus))) r) 1",
																					"Type error: unknown effect !bogus",
																				),
																				func() any {
																					return xaeCheckErrorMsg(
																						"t9b-eff-type-arg-arity-rejected",
																						"(struct (R !e) (x i64)) (def f ((r (R !io !io))) r) 1",
																						"Type error: type r expects 1 type argument, got 2",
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
}

// Check vector length guards, effect substitution, and kind errors.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityT7TypesVectorLengthsAndAliases() any {
	return alAnd(
		xaeCheckErrorMsg(
			"t9b-vecn-negative-rejected",
			"(def f ((v (vec i64 -1))) v) 1",
			"Type error: vec length index -1 is out of range 0..1048576",
		),
		func() any {
			return alAnd(
				xaeCheckErrorMsg(
					"t9b-unique-vecn-negative-rejected",
					"(def f ((v (!vec i64 -3))) v) 1",
					"Type error: !vec length index -3 is out of range 0..1048576",
				),
				func() any {
					return alAnd(
						xaeCheckErrorMsg(
							"t9b-f64vn-overflow-rejected",
							"(def f ((v (f64-vec 1048577))) v) 1",
							"Type error: f64-vec length index 1048577 is out of range 0..1048576",
						),
						func() any {
							return alAnd(
								xaeCheckErrorMsg(
									"t9b-vecn-nonint-rejected",
									"(def f ((v (vec i64 str))) v) 1",
									"Type error: vec expects 1 type argument",
								),
								func() any {
									return alAnd(
										xaeCheckErrorMsg(
											"t9b-typed-vecn-arity-rejected",
											"(def f ((v (u8-vec 1 2))) v) 1",
											"Type error: type u8-vec expects 0 type arguments, got 2",
										),
										func() any {
											return alAnd(
												xaeCheckErrorMsg(
													"t9b-unique-typed-vecn-arity-rejected",
													"(def f ((v (!u8-vec 1 2))) v) 1",
													"Type error: uniqueness annotation !u8-vec cannot be parameterized",
												),
												func() any {
													return alAnd(
														xaeCheckError(
															"t9b-f64vn-len-guard",
															"(def f ((v (f64-vec 4))) v) (f (f64-vec-from-list (list 1.0 2.0 3.0)))",
														),
														func() any {
															return alAnd(
																xaeCheckError("t9b-f64vn-kind-guard", "(def f ((v (f64-vec 4))) v) (f (i64-vec-make 4 0))"),
																func() any {
																	return alAnd(
																		xaeCheckError("t9b-i64vn-len-guard", "(def f ((v (i64-vec 2))) v) (f (i64-vec-make 3 0))"),
																		func() any {
																			return alAnd(
																				xaeCheckError("t9b-f32vn-len-guard", "(def f ((v (f32-vec 2))) v) (f (f32-vec-make 3 1.0))"),
																				func() any {
																					return alAnd(
																						xaeCheckError("t9b-i32vn-len-guard", "(def f ((v (i32-vec 2))) v) (f (i32-vec-make 3 1))"),
																						func() any {
																							return alAnd(
																								xaeCheckError("t9b-u8vn-len-guard", "(def f ((v (u8-vec 3))) v) (f (u8-vec-make 2 0))"),
																								func() any {
																									return alAnd(
																										xaeCheckError("t9b-vecn-len-guard", "(def f ((v (vec i64 3))) v) (f (vec 1 2))"),
																										func() any {
																											return alAnd(
																												xaeCheckError(
																													"t9b-vecn-ret-guard",
																													"(def f ((xs (list i64))) -> (vec i64 2) (vec 1 2 3)) (f nil)",
																												),
																												func() any {
																													return alAnd(
																														xaeCheckError(
																															"t9b-opt-vecn-guard",
																															"(def f ((v (? (f64-vec 4)))) v) (f (f64-vec-from-list (list 1.0)))",
																														),
																														func() any {
																															return alAnd(
																																xaeCheckErrorMsg(
																																	"t9b-union-vecn-expected-name",
																																	"(def f ((v (or (f64-vec 4) (i64-vec 2)))) -> bool t) (f (i64-vec-make 3 1))",
																																	"Type error: expected (f64-vec 4) | (i64-vec 2), got i64-vec",
																																),
																																func() any {
																																	return alAnd(
																																		xaeCheckError(
																																			"t9b-vecn-raw-struct-rejected",
																																			"(struct RawP (x i64) (y i64)) (def f ((v (vec i64 3))) v) (f (make-rawp 1 2))",
																																		),
																																		func() any {
																																			return alAnd(
																																				xaeCheckEval(
																																					"t9b-vecn-boxed-struct-parity",
																																					"(struct BoxS (a str) (b str))\n       (def f ((v (vec any 3))) -> i64 (len v))\n       (list (f (make-boxs \"a\" \"b\")) (f (vec 1 2 3)))",
																																					[]any{3, 3},
																																				),
																																				func() any {
																																					return alAnd(
																																						xaeAssertRun(
																																							"t9b-alias-eff-empty-list-and-subst",
																																							"(type (Handler !e) (fn (i64) i64 !e))\n       (type (Wrap !e) (fn (i64) i64 (!io !e)))\n       (type (Wrap2 !e) (Handler (!io !e)))\n       (def f1 ((h (Handler ()))) -> (Handler ()) h)\n       (def f2 ((h (Handler (!io !fs)))) -> (Handler (!io !fs)) h)\n       (def f3 ((h (Wrap !pure))) -> i64 (funcall h 41))\n       (def f4 ((h (Wrap ()))) -> i64 (funcall h 41))\n       (def f5 ((h (Wrap (!fs !net)))) -> i64 (funcall h 41))\n       (def f6 ((h (Wrap2 !fs))) -> i64 (funcall h 41))\n       (let ((inc (lambda ((x i64)) -> i64 (+ x 1))))\n         (list (funcall (f1 inc) 41) (funcall (f2 inc) 41) (f3 inc) (f4 inc) (f5 inc) (f6 inc)))",
																																							[]any{42, 42, 42, 42, 42, 42},
																																							xaeMakeEnv(),
																																						),
																																						func() any {
																																							return alAnd(
																																								xaeAssertErrMsg(
																																									"t9b-alias-nested-pure-eff-rejected",
																																									"(type (Handler !e) (fn (i64) i64 !e)) (type (Wrap2 !e) (Handler (!io !e))) (def f ((h (Wrap2 !pure))) -> i64 1) 1",
																																									"Type error: a type alias effect parameter needs an effect argument",
																																									xaeMakeEnv(),
																																								),
																																								func() any {
																																									return alAnd(
																																										xaeAssertErrMsg(
																																											"t9b-alias-val-in-used-eff-slot-rejected",
																																											"(type (Handler !e) (fn (i64) i64 !e)) (def f ((h (Handler i64))) -> i64 1) 1",
																																											"Type error: a type alias effect parameter needs an effect argument",
																																											xaeMakeEnv(),
																																										),
																																										func() any {
																																											return alAnd(
																																												xaeAssertErrMsg(
																																													"t9b-nominal-val-in-eff-slot-rejected",
																																													"(struct (Router !e) (h (fn (i64) i64 !e))) (def f ((r (Router i64))) -> i64 1) 1",
																																													"Type error: type router expects an effect argument for !e, got i64",
																																													xaeMakeEnv(),
																																												),
																																												func() any {
																																													return alAnd(
																																														xaeAssertErrMsg(
																																															"t9b-nominal-eff-in-val-slot-rejected",
																																															"(struct (Box a) (v a)) (def f ((b (Box !io))) -> i64 1) 1",
																																															"Type error: uniqueness annotation ! is only allowed at top level",
																																															xaeMakeEnv(),
																																														),
																																														func() any {
																																															return alAnd(
																																																xaeAssertErrMsg(
																																																	"t9b-nominal-swapped-args-rejected",
																																																	"(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !e)))) (def f ((p (Pipe !io i64))) -> i64 1) 1",
																																																	"Type error: uniqueness annotation ! is only allowed at top level",
																																																	xaeMakeEnv(),
																																																),
																																																func() any {
																																																	return alAnd(
																																																		xaeAssertErrMsg(
																																																			"t9b-nominal-empty-eff-rejected",
																																																			"(struct (Router !e) (h (fn (i64) i64 !e))) (def f ((r (Router ()))) -> i64 1) 1",
																																																			"Type error: invalid type argument nil",
																																																			xaeMakeEnv(),
																																																		),
																																																		func() any {
																																																			return alAnd(
																																																				xaeAssertRun(
																																																					"t9b-nominal-list-eff-accepted",
																																																					"(struct (Router !e) (h (fn (i64) i64 !e))) (def f ((r (Router (!io !fs)))) -> i64 1) 1",
																																																					1,
																																																					xaeMakeEnv(),
																																																				),
																																																				func() any {
																																																					return alAnd(
																																																						xaeAssertRun(
																																																							"t9b-alias-val-in-unused-eff-slot-accepted",
																																																							"(type (Phantom !e) i64) (def f ((x (Phantom i64))) -> i64 1) 1",
																																																							1,
																																																							xaeMakeEnv(),
																																																						),
																																																						func() any {
																																																							return alAnd(
																																																								xaeAssertErrMsg(
																																																									"t9b-vecn-float-len-type-err",
																																																									"(def f ((v (f64-vec 4.0))) -> i64 1) 1",
																																																									"Type error: type f64-vec expects 0 type arguments, got 1",
																																																									xaeMakeEnv(),
																																																								),
																																																								func() any {
																																																									return xaeAssertRun(
																																																										"t9b-f64-ret-refinement-lit",
																																																										"(def f ((x f64)) -> (f64 (f64> result 0.0)) x) (f 1.5)",
																																																										1.5,
																																																										xaeMakeEnvCt(),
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
}

// Verifies xae-cli-eval-file rejects FIFO/ELOOP without hanging or trapping and handles f64 xa-cli-main returns cleanly.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityCliEvalFileHardening() bool {
	mk := sysExec(
		[]any{"/bin/sh", "-c", "umask 077 && exec /usr/bin/mktemp -d /tmp/xae_cli_st.XXXXXXXX"},
		"",
	)
	rawTd := func() any { if (nth(0, mk) == 0) { return nth(1, mk) }; return "" }()
	td := func() any { if ((alLen(rawTd) > 0) && (alAt(rawTd, alWrap((alLen(rawTd) - 1))) == 10)) { return alSub(rawTd, 0, alWrap((alLen(rawTd) - 1))) }; return rawTd }()
	if (alLen(td) == 0) {
		return nil
	} else {
		fifo := alCat(td, "/in.fifo")
		la := alCat(td, "/loop_a")
		lb := alCat(td, "/loop_b")
		f64p := alCat(td, "/f64_main.aln")
		_ = writeFile(f64p, "(def xa-cli-main () 1.5)\n")
		_s := sysExec(
			[]any{
				"/bin/sh",
				"-c",
				"mkfifo \"$1\" && ln -s \"$3\" \"$2\" && ln -s \"$2\" \"$3\"",
				"_",
				fifo,
				la,
				lb,
			},
			"",
		)
		rcFifo := xaeCliEvalFile(fifo, "main", nil, nil, nil)
		rcLoop := xaeCliEvalFile(la, "main", nil, nil, nil)
		rcF64 := xaeCliEvalFile(f64p, "main", nil, nil, nil)
		_cl := sysExec([]any{"/bin/rm", "-rf", "--", td}, "")
		return ((rcFifo == 1) && (rcLoop == 1) && (rcF64 == 0))
	}
}

// Verifies shadowed/redefined fxshl/fxshr keep BigInt literal args unmasked and u64* errors stay caught by xae-try-run.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityShiftShadowAndU64() bool {
	return (alTruthy(xaeAssertRun("fxshl-unshadowed-bigint-lit", "(fxshl 1 1152921504606846976)", 1, xaeMakeEnv())) &&
		alTruthy(xaeAssertRun(
			"fxshl-shadowed-let-bigint-lit",
			"(let ((fxshl (lambda (a b) b))) (fxshl 1 1152921504606846976))",
			1152921504606846976,
			xaeMakeEnv(),
		)) &&
		alTruthy(xaeAssertRun(
			"fxshr-shadowed-let-bigint-lit",
			"(let ((fxshr (lambda (a b) b))) (fxshr 1 1152921504606846976))",
			1152921504606846976,
			xaeMakeEnv(),
		)) &&
		alTruthy(xaeAssertRun(
			"fxshl-shadowed-match-bigint-lit",
			"(match (lambda (a b) b) (fxshl (fxshl 1 1152921504606846976)))",
			1152921504606846976,
			xaeMakeEnv(),
		)) &&
		alTruthy(xaeAssertRun(
			"fxshr-shadowed-param-bigint-lit",
			"(def f (fxshr) (fxshr 1 1152921504606846976)) (f (lambda (a b) b))",
			1152921504606846976,
			xaeMakeEnv(),
		)) &&
		alTruthy(xaeAssertRun(
			"fxshl-redef-global-bigint-lit",
			"(def fxshl (a b) b) (fxshl 1 1152921504606846976)",
			1152921504606846976,
			xaeMakeEnv(),
		)) &&
		alTruthy(xaeAssertErrMsg("u64-div-zero-caught", "(u64-div 1 0)", "Division by zero", xaeMakeEnv())) &&
		alTruthy(xaeAssertErrMsg("u64-rem-zero-caught", "(u64-rem 1 0)", "Division by zero", xaeMakeEnv())) &&
		alTruthy(xaeAssertErrMsg("u64-bad-arg-caught", "(u64 \"x\")", "Expected integer", xaeMakeEnv())) &&
		alTruthy(xaeAssertErrMsg("u64-add-bad-arg-caught", "(u64+ 1 \"x\")", "Expected integer", xaeMakeEnv())) &&
		alTruthy(xaeAssertErrMsg("u64-cmp-bad-arg-caught", "(u64< 1 \"x\")", "Expected integer", xaeMakeEnv())) &&
		alTruthy(xaeAssertErrMsg(
			"bytes-sha256-slice-arity-caught",
			"(bytes-sha256-slice 1)",
			"bytes-sha256-slice expects 4 arguments",
			xaeMakeEnv(),
		)))
}

// Verifies NaN-wrapped maps in T15/T18 record guards/patterns and T12e refined map/vec contracts (including raw structs).
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityNanMapAndRawVecGuards() bool {
	return (alTruthy(xaeCheckEval(
			"t15-record-guard-nan-val",
			"(def f ((r (record (:a f64)))) -> bool (f64p (get r ':a)))\n       (f (map ':a (f64/ 0.0 0.0)))",
			true,
		)) &&
		alTruthy(xaeCheckEval(
			"t15-record-guard-nan-key-open-and-closed",
			"(def fopen ((r (record (:a i64) &open))) -> i64 (get r ':a))\n       (def fclosed ((r (record (:a i64)))) -> i64 (get r ':a))\n       (let ((m (map-put (map ':a 42) (f64/ 0.0 0.0) 9)))\n         (list (fopen m) (eq (at (xa-try (lambda () (fclosed m))) 0) 'err)))",
			[]any{42, true},
		)) &&
		alTruthy(xaeCheckEval(
			"t18-record-pat-and-type-pat-nan-val",
			"(def f1 (x) (match x ((record (:a v)) (f64p v)) (_ nil)))\n       (def f2 (x) (match x ((: r (record (:a f64))) (f64p (get r ':a))) (_ nil)))\n       (let ((m (map ':a (f64/ 0.0 0.0))))\n         (list (f1 m) (f2 m)))",
			[]any{true, true},
		)) &&
		alTruthy(xaeCheckEval(
			"t18-record-pat-nan-key-closed-rejects",
			"(def f1 (x) (match x ((record (:a v)) v) ((record (:a v) &open) (fx+ v 1)) (_ -1)))\n       (def f2 (x) (match x ((: r (record (:a i64))) 1) ((: r (record (:a i64) &open)) 2) (_ 0)))\n       (let ((m (map-put (map ':a 10) (f64/ 0.0 0.0) 99)))\n         (list (f1 m) (f2 m)))",
			[]any{11, 2},
		)) &&
		alTruthy(xaeAssertRun(
			"t12e-refined-map-nan-val-contract",
			"(def f ((m (map str (f64 x (f64= x x))))) -> i64 (map-len m))\n       (let ((r (xa-try (lambda () (f (map \"a\" (f64/ 0.0 0.0)))))))\n         (list (at r 0) (fx>= (string-find (at r 1) \"Contract violation\" 0) 0)))",
			[]any{alSym("err"), true},
			xaeMakeEnvCt(),
		)) &&
		alTruthy(xaeAssertRun(
			"t12e-refined-vec-raw-struct-unwrap",
			"(struct Pt (x f64) (y f64))\n       (struct IPt (x i64) (y i64))\n       (def id (x) x)\n       (def gf ((v (vec (f64 e (or (symbolp e) (f64> e 0.0)))))) -> i64 (len v))\n       (def gi ((v (vec (i64 e (or (symbolp e) (> e 0)))))) -> i64 (len v))\n       (let ((r1 (xa-try (lambda () (gf (id (make-Pt 1.0 2.0))))))\n             (r2 (xa-try (lambda () (gi (id (make-IPt 1 -2)))))))\n         (list r1 (at r2 0) (fx>= (string-find (at r2 1) \"Contract violation\" 0) 0)))",
			[]any{[]any{alSym("ok"), 3}, alSym("err"), true},
			xaeMakeEnvCt(),
		)))
}

// Verifies malformed dotted-list module, struct, and contract forms raise clean errors instead of unhandled host crashes.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityMalformedDottedForms() bool {
	return (alTruthy(xaeCheckErrorMsg("dotted-module-tail", "(module m (def f () 1) . bad)", "Module error")) &&
		alTruthy(xaeCheckErrorMsg("dotted-struct-tail", "(struct S . bad)", "Struct error")) &&
		alTruthy(xaeCheckErrorMsg("dotted-defstruct-tail", "(defstruct S . bad)", "Struct error")) &&
		alTruthy(xaeCheckErrorMsg(
			"dotted-requires-clause",
			"(def f (x) (requires (> x 0) . bad) x)",
			"improper argument list",
		)) &&
		alTruthy(xaeCheckErrorMsg(
			"dotted-ensures-clause",
			"(def f (x) (ensures (> result 0) . bad) x)",
			"improper argument list",
		)) &&
		alTruthy(xaeCheckErrorMsg(
			"dotted-decreases-clause",
			"(def f (x) (decreases . x) x)",
			"improper argument list",
		)) &&
		alTruthy(xaeCheckErrorMsg(
			"dotted-impl-decreases-clause",
			"(trait (Show a) (m ((x a)) -> i64)) (impl (Show i64) (def m ((x i64)) -> i64 (decreases . x) 0))",
			"improper argument list",
		)))
}

// Builds a list of n copies of string s in O(1) stack for deep-quoted-AST parity tests.
// local
func xaeTestRepStrs(s string, n int64, acc []string) []string {
	if (n <= 0) {
		return acc
	} else {
		return xaeTestRepStrs(s, alWrap((n - 1)), alCons(s, acc))
	}
}

// Verifies O(1)-stack literal interning in xae-parse-lisp on 20k-deep quoted lists with and without strings/BigInts.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityDeepQuotedIntern() any {
	op := stringJoin(xaeTestRepStrs("(", 20000, nil), "")
	cl := stringJoin(xaeTestRepStrs(")", 20000, nil), "")
	srcPlain := alCat("(def main () (pairp '", op, "1", cl, ")) (main)")
	srcLit := alCat("(def main () (let ((x '", op, "(\"hi\" 11529215046068469760)", cl, "))", " (list (pairp x) (eq \"hi\" \"hi\") (eq 11529215046068469760 11529215046068469760)))) (main)")
	return alAnd(
		xaeAssertRun("deep-quoted-20k-no-stack-overflow", srcPlain, true, xaeMakeEnv()),
		func() any {
			return xaeAssertRun("deep-quoted-20k-intern-eq-parity", srcLit, []any{true, true, true}, xaeMakeEnv())
		},
	)
}

// Verifies xae-cli-parse rejects conflicting modes and dropped mode-only options while accepting valid flag sets.
// local
func xaeParityCliModeConflicts() bool {
	parse := func(xs XaeStrList) []any {
		return xaeCliParse(xs, nil, nil, nil, nil, nil, nil, nil, nil)
	}
	return (alEq(alAt(parse([]any{"--self-test", "--eval", "1"}), 0), alSym("err")) &&
		alEq(alAt(parse([]any{"--eval", "1", "--eval-file", "a.aln"}), 0), alSym("err")) &&
		alEq(alAt(parse([]any{"--eval", "1", "--call", "f"}), 0), alSym("err")) &&
		alEq(alAt(parse([]any{"--eval", "1", "--args", "()"}), 0), alSym("err")) &&
		alEq(alAt(parse([]any{"--eval-file", "a.aln", "--args", "()"}), 0), alSym("err")) &&
		alEq(alAt(parse([]any{"--self-test", "--raw"}), 0), alSym("err")) &&
		alEq(alAt(parse([]any{"--self-test", "--check-contracts"}), 0), alSym("err")) &&
		alEq(alAt(parse([]any{"--eval", "1", "--raw", "--check-contracts"}), 0), alSym("eval-expr")) &&
		alEq(alAt(parse([]any{"--eval-file", "a.aln", "--call", "main", "--args", "()", "--", "--extra"}), 0), alSym("eval-file")))
}

// Verifies T7 typing & effect parity: (? T), (tuple ...), (future T)/future, (values ...), (fn ... [eff]), effect-poly defs,
// typed lambda/bind, plus the Wave-T9A and Wave-T9B surface types layered on top.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeParityT7Types() any {
	return alAnd(
		xaeParityCliModeConflicts(),
		func() any {
			return alAnd(
				xaeParityCliEvalFileHardening(),
				func() any {
					return alAnd(
						xaeParityShiftShadowAndU64(),
						func() any {
							return alAnd(
								xaeParityNanMapAndRawVecGuards(),
								func() any {
									return alAnd(
										xaeParityMalformedDottedForms(),
										func() any {
											return alAnd(
												xaeParityDeepQuotedIntern(),
												func() any {
													return alAnd(
														xaeParityT7TypesNullableTupleFuture(),
														func() any {
															return alAnd(
																xaeParityT7TypesEffects(),
																func() any {
																	return alAnd(
																		xaeParityT7TypesTypedBinders(),
																		func() any {
																			return alAnd(
																				xaeParityT7TypesTypedReturnRegressions(),
																				func() any {
																					return alAnd(
																						xaeParityT7TypesTypedRepresentationGuards(),
																						func() any {
																							return alAnd(
																								xaeParityT7TypesRawStructs(),
																								func() any {
																									return alAnd(
																										xaeParityT7TypesWave8Eval(),
																										func() any {
																											return alAnd(
																												xaeParityT7TypesWave8Review(),
																												func() any {
																													return alAnd(
																														xaeParityT7TypesUnionsAndPids(),
																														func() any {
																															return alAnd(
																																xaeParityT7TypesTypedRest(),
																																func() any {
																																	return alAnd(
																																		xaeParityT7TypesEffectHeaders(),
																																		func() any {
																																			return xaeParityT7TypesVectorLengthsAndAliases()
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
}

// Runs the list of self-test suite names, tallying passes and failures and printing the aggregate summary.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeRunAllSuites(suites XaeStrList, passed XaeStrList, failed XaeStrList) int64 {
	if (suites == nil) {
		if (failed == nil) {
			print(alCat("xa_eval_ext self-test PASS (", alStr(alLen(passed)), "/", alStr(alLen(passed)), " suites: ", stringJoin(reverse(passed), ", "), ")"))
			return 0
		} else {
			print(alCat("xa_eval_ext self-test FAIL (failed: ", stringJoin(reverse(failed), ", "), ")"))
			return 1
		}
	} else {
		nm := alHead(suites)
		ok := xaeRunSuiteByName(nm)
		if alTruthy(ok) {
			return xaeRunAllSuites(alTail(suites), alCons(nm, passed), failed)
		} else {
			return xaeRunAllSuites(alTail(suites), passed, alCons(nm, failed))
		}
	}
}

// Runs all 22 built-in reference-evaluator verification suites for CLI --self-test (parity last).
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeRunSelfTest() int64 {
	return xaeRunAllSuites(
		[]any{
			"vec",
			"mv",
			"fx",
			"case",
			"pmap",
			"bytes",
			"str",
			"vis",
			"jit",
			"actor",
			"dist",
			"sys",
			"v2",
			"sprint234",
			"t9c",
			"t11",
			"t12",
			"t15",
			"t18",
			"t18c",
			"t18b",
			"t21c",
			"t21a",
			"parity",
		},
		nil,
		nil,
	)
}

