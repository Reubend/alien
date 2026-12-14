// [Alien pure view (go) | 12 fns, 0 structs | 4 effectful]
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
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// The positive program: the contract's worked examples plus BigInt-versus-i64, lazy and trapping defaults, a
// closed record pattern that skips a required key, a default visible to its guard and the binding forms.
// local
func xalStT18aSrc() string {
	return alCat("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n", "(def route ((q Req)) -> i64 (match q\n", "  ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n", "  ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n", "(def describe (v) (match v (nil 0) ((: n i64) n) ((: s str) (len s)) ((record (:path p) &open) (len p))))\n", "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n", "(def g (v) (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n", "(def h (a b) (if-some ((x a) (y (+ x b))) (list x y) 'none))\n", "(def w (a) (when-some (x a) (+ x 1)))\n", "(def wm (v) (when-match (: s str) v (len s)))\n", "(def k (v) (match v ((: n i64) 1) ((: b int) 2)))\n", "(def lazy (v) (match v ((record (:a :opt x (sym 5)) &open) x) (_ 'later)))\n", "(type R2 (record (:a i64) (:b i64)))\n", "(def cr ((r R2)) -> i64 (match r ((record (:a x)) 1) ((record (:a x) (:b y)) 2)))\n", "(def gd (v) (match v ((record (:t :opt x 5) &open) :when (> x 3) x) (_ 0)))\n", "(data Sh (Circle (r i64)) (Sq (s i64)))\n", "(def sh (v) (match v ((: c Sh) 1) ((: o (? (or str sym))) 2)))\n", "(data Opt (None) (Some (v i64)))\n", "(def u (o) (match o ((Some x) x) (nil 0) ((None) 1)))\n", "(def u5 (o) (match o ((Some x) x) (nil 0)))\n")
}

// Lean map literal over `(key . value-text)` entries.
// local
func xalStT18aM(kvs any) string {
	return alCat("(AVal.map [", xalJoin(
		xalListMap(
			func(kv any) any {
				return alCat("(AVal.sym \"", alHead(kv), "\", ", alTail(kv), ")")
			},
			kvs,
		),
		", ",
	), "])")
}

// Lean string value text.
// local
func xalStT18aS(x string) string {
	return alCat("(AVal.str (", xalLeanBytes(x), "))")
}

// Positive theorems, each closed by `rfl` (the model evaluates the arms; no unmodelled marker is reached).
// local
func xalStT18aPosThms() string {
	get := alCons(":method", xalStT18aS("GET"))
	return xalJoin(
		[]any{
			alCat("theorem t18a_route1 : route ", xalStT18aM([]any{get, alCons(":path", xalStT18aS("/ab"))}), " = AVal.int 5003 := by rfl"),
			alCat("theorem t18a_route2 : route ", xalStT18aM([]any{get, alCons(":path", xalStT18aS("/ab")), alCons(":timeout", "AVal.int 7")}), " = AVal.int 10 := by rfl"),
			alCat("theorem t18a_route3 : route ", xalStT18aM([]any{alCons(":method", xalStT18aS("POST")), alCons(":path", xalStT18aS("/"))}), " = AVal.int 4 := by rfl"),
			"theorem t18a_desc_nil : describe AVal.nil = AVal.int 0 := by rfl",
			"theorem t18a_desc_int : describe (AVal.int 7) = AVal.int 7 := by rfl",
			alCat("theorem t18a_desc_str : describe ", xalStT18aS("abc"), " = AVal.int 3 := by rfl"),
			alCat("theorem t18a_desc_rec : describe ", xalStT18aM([]any{alCons(":path", xalStT18aS("xy")), alCons(":z", "AVal.int 1")}), " = AVal.int 2 := by rfl"),
			"theorem t18a_desc_sym : describe (AVal.sym \"q\") = AVal.err \"Match failure\" := by rfl",
			"theorem t18a_desc_big : describe (AVal.int 4611686018427387904) = AVal.err \"Match failure\" := by rfl",
			"theorem t18a_desc_fix_edge : describe (AVal.int 1152921504606846975) = AVal.int 1152921504606846975 := by rfl",
			alCat("theorem t18a_f1 : f ", xalStT18aM([]any{alCons(":a", "AVal.int 1")}), " = AVal.int 1 := by rfl"),
			alCat("theorem t18a_f_closed : f ", xalStT18aM([]any{alCons(":a", "AVal.int 1"), alCons(":b", "AVal.int 2")}), " = AVal.sym \"no\" := by rfl"),
			alCat("theorem t18a_f_nil : f ", xalStT18aM([]any{alCons(":a", "AVal.nil")}), " = AVal.nil := by rfl"),
			"theorem t18a_f_empty : f (AVal.map []) = AVal.sym \"no\" := by rfl",
			alCat("theorem t18a_g1 : g ", xalStT18aM([]any{alCons(":a", "AVal.int 4"), alCons(":q", "AVal.int 0")}), " = AVal.int 8 := by rfl"),
			alCat("theorem t18a_g2 : g ", xalStT18aM([]any{alCons(":a", xalStT18aS("s"))}), " = AVal.int (-1) := by rfl"),
			"theorem t18a_h1 : h (AVal.int 1) (AVal.int 2) = aList [AVal.int 1, AVal.int 3] := by rfl",
			"theorem t18a_h2 : h AVal.nil (AVal.int 2) = AVal.sym \"none\" := by rfl",
			"theorem t18a_w : w (AVal.int 1) = AVal.int 2 ∧ w AVal.nil = AVal.nil := by constructor <;> rfl",
			alCat("theorem t18a_wm : wm ", xalStT18aS("ab"), " = AVal.int 2 ∧ wm (AVal.int 1) = AVal.nil := by constructor <;> rfl"),
			"theorem t18a_k_big : k (AVal.int 1152921504606846976) = AVal.int 2 := by rfl",
			"theorem t18a_k_fix : k (AVal.int (-1152921504606846976)) = AVal.int 1 := by rfl",
			alCat("theorem t18a_lazy_present : lazy ", xalStT18aM([]any{alCons(":a", "AVal.int 3")}), " = AVal.int 3 := by rfl"),
			"theorem t18a_trap_absent : lazy (AVal.map []) = AVal.err \"type\" := by rfl",
			alCat("theorem t18a_cr : cr ", xalStT18aM([]any{alCons(":a", "AVal.int 1"), alCons(":b", "AVal.int 2")}), " = AVal.int 2 := by rfl"),
			"theorem t18a_gd_dflt : gd (AVal.map []) = AVal.int 5 := by rfl",
			alCat("theorem t18a_gd_guard : gd ", xalStT18aM([]any{alCons(":t", "AVal.int 1")}), " = AVal.int 0 := by rfl"),
			"theorem t18a_u : u AVal.nil = AVal.int 0 ∧ u (AVal.vec [AVal.err \"__data_3:opt:some\", AVal.int 3]) = AVal.int 3 ∧ u (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.int 1 := by refine ⟨?_, ?_, ?_⟩ <;> rfl",
			"theorem t18a_u5 : u5 (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.err \"Match failure\" := by rfl",
			alCat("theorem t18a_sh : sh ", xalStT18aS("x"), " = AVal.int 2 ∧ sh AVal.nil = AVal.int 2 ∧ sh (AVal.int 1) = AVal.err \"Match failure\" := by refine ⟨?_, ?_, ?_⟩ <;> rfl"),
		},
		"\n",
	)
}

// Number of positive theorems in xal-st-t18a-pos-thms.
// local
func xalStT18aPosCount() int64 {
	return 30
}

// Kernel negatives: each false claim, appended alone to the extracted program, must be refuted (`simp` reduces it
// to an unsolved `False`).
// local
func xalStT18aNegThms() any {
	return []any{
		"theorem t18a_neg_fix61 : k (AVal.int 1152921504606846976) = AVal.int 1 := by simp [k]",
		"theorem t18a_neg_desc : describe (AVal.int 1152921504606846976) = AVal.int 1152921504606846976 := by simp [describe]",
		"theorem t18a_neg_trap : lazy (AVal.map []) = AVal.sym \"later\" := by simp [lazy]",
		alCat("theorem t18a_neg_lazy : lazy ", xalStT18aM([]any{alCons(":a", "AVal.int 3")}), " = AVal.err \"type\" := by simp [lazy]"),
		alCat("theorem t18a_neg_closed : cr ", xalStT18aM([]any{alCons(":a", "AVal.int 1"), alCons(":b", "AVal.int 2")}), " = AVal.int 1 := by simp [cr]"),
		alCat("theorem t18a_neg_f : f ", xalStT18aM([]any{alCons(":a", "AVal.int 1"), alCons(":b", "AVal.int 2")}), " = AVal.int 1 := by simp [f]"),
		"theorem t18a_neg_fall : describe (AVal.sym \"q\") = AVal.nil := by simp [describe]",
		"theorem t18a_neg_adt_fall : u5 (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.nil := by simp [u5]",
	}
}

// Programs that must be rejected at extraction, each for its own reason: `(source . message-substring)`.
// local
func xalStT18aExtractNegs() any {
	return []any{
		alCons("(def f (v) (match v ((: g fn) 1) (_ 0)))", "Unmodelled type pattern fn"),
		alCons("(def f (v) (match v ((: g slice) 1) (_ 0)))", "Unmodelled type pattern slice"),
		alCons("(def f (v) (match v ((: g pid) 1) (_ 0)))", "Unmodelled type pattern pid"),
		alCons("(def f (v) (match v ((: g future) 1) (_ 0)))", "Unmodelled type pattern future"),
		alCons("(def f (v) (match v ((: g (fn (i64) i64)) 1) (_ 0)))", "Unmodelled type pattern (fn"),
		alCons("(def (f a) ((v a)) -> i64 (match v ((: x a) 1) (_ 0)))", "Match error: type pattern cannot test a"),
		alCons("(def f (v) (match v ((: x NoSuchType) 1) (_ 0)))", "Match error: type pattern cannot test nosuchtype"),
		alCons("(type P (i64 p (> p 0))) (def f (v) (match v ((: x P) 1) (_ 0)))", "Unmodelled type pattern p"),
		alCons("(type R (record (:a i64))) (def f (v) (match v ((: x R) 1) (_ 0)))", "Unmodelled type pattern r"),
		alCons("(def f (v) (match v ((record (a x)) 1) (_ 0)))", "Match error: record pattern key must be a keyword symbol, got a"),
		alCons("(def f (v) (match v ((record (:a x) (:a y)) 1) (_ 0)))", "Match error: duplicate record pattern key :a"),
		alCons("(def f (v) (match v ((record (:a x y z q)) 1) (_ 0)))", "Match error: malformed record field pattern (:a x y z q)"),
		alCons("(def f (v) (match v ((record (:a :opt (cons x y) 1)) 1) (_ 0)))", "needs a binder or _ (a refutable pattern cannot follow a default)"),
		alCons("(def f (v) (match v ((record (:t)) 1) (_ 0)))", "Match error: record pattern pun (:t) cannot bind t; write (:t name)"),
		alCons("(def f (v) (match v ((or (record (:a :opt x 1)) (record (:b x))) 1) (_ 0)))", "defaults are not allowed inside an or pattern"),
		alCons("(def f (v) (match v ((record &open (:a x)) 1) (_ 0)))", "Match error: &open must end a record pattern"),
		alCons("(def f (v) (match v ((: x) 1) (_ 0)))", "Match error: type pattern expects (: pattern type), got (: x)"),
		alCons("(def f (a) (if-some (1 a) 1 0))", "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols"),
		alCons("(def f (a) (if-some (x a) 1 0 2))", "if-some: expected at most 1 else expression"),
		alCons("(def f (a) (if-match x a))", "if-match: expected (if-match pattern expr then [else])"),
		alCons("(def f (a) (when-match x))", "when-match: expected (when-match pattern expr body ...)"),
		alCons("(def f (m) (match m ((record (:a x) (:b :opt y x)) 1) (_ 0)))", "a default names x"),
		alCons("(def f (a) (let ((__xt18a_g0_0 a)) 1))", "Reserved extractor name"),
	}
}

// Every extraction negative is rejected with its expected message; returns `(cons ok count-or-detail)`.
// local
func xalStT18aRejects(cases any, n int64) any {
	if (cases == nil) {
		return alCons(true, n)
	} else {
		pr := xalParseLisp(alHead(alHead(cases)))
		if (alHead(pr) == nil) {
			return alCons(nil, alCat("unparsable negative: ", alHead(alHead(cases))))
		} else {
			ok, msg, _, _ := xalTranslateProgram(alTail(pr), "T18aReject")
			if alTruthy(ok) {
				return alCons(nil, alCat("accepted: ", alHead(alHead(cases))))
			} else if (!(alTruthy(xalStrContainsP(msg, alTail(alHead(cases)))))) {
				return alCons(nil, alCat("wrong reason (", msg, ") for: ", alHead(alHead(cases))))
			} else {
				return xalStT18aRejects(alTail(cases), alWrap((n + 1)))
			}
		}
	}
}

// Write each kernel negative as its own Lean file; returns `(cons jobs keys)`.
// local
// !caps: !fs
func xalStT18aWriteNegs(negs any, code string, tmpDir string, i int64, jobs any, keys any) any {
	if (negs == nil) {
		return alCons(reverse(jobs), reverse(keys))
	} else {
		key := alCat("t18a_neg_", alStr(i))
		p := alCat(tmpDir, "/", key, ".lean")
		writeFile(p, xalStT15Insert(code, "T18aTest", alHead(negs)))
		return xalStT18aWriteNegs(
			alTail(negs),
			code,
			tmpDir,
			alWrap((i + 1)),
			alCons([]any{key, p}, jobs),
			alCons(alCons(key, p), keys),
		)
	}
}

// Prepares the Wave-T18A suite: extraction-time rejections, the positive file and one file per kernel negative.
// !caps: !fs
func xalStPrepT18a(leanBin any, tmpDir any, usePre any) any {
	rj := xalStT18aRejects(xalStT18aExtractNegs(), 0)
	pres := xalParseLisp(xalStT18aSrc())
	if (alHead(rj) == nil) {
		return []any{alSym("done"), nil, alTail(rj)}
	} else if (alHead(pres) == nil) {
		return []any{alSym("done"), nil, alTail(pres)}
	} else if (leanBin == nil) {
		return []any{alSym("skip")}
	} else {
		ok, code, dcnt, _ := xalTranslateProgramOpts(alTail(pres), "T18aTest", usePre)
		if (ok == nil) {
			return []any{alSym("done"), nil, alCat("T18A positive suite failed to extract: ", code)}
		} else {
			p := alCat(tmpDir, "/t18a_patterns.lean")
			full := xalStT15Insert(code, "T18aTest", xalStT18aPosThms())
			hasModel := alAnd(
				xalStrContainsP(code, "aIsFix61 __xal_m"),
				func() any {
					return alAnd(
						xalStrContainsP(code, "aMapHasB __xal_m (AVal.sym \":timeout\")"),
						func() any {
							return alAnd(
								xalStrContainsP(code, "if aIsErr __xal_t18d0 then __xal_t18d0 else"),
								func() any {
									return alAnd(
										xalStrContainsP(code, "(AVal.err \"Match failure\")"),
										func() any {
											return xalStrContainsP(code, "aMapLenN __xal_m =")
										},
									)
								},
							)
						},
					)
				},
			)
			noSorrySrc := (!(alTruthy(xalStrContainsP(full, "sorry"))))
			nr := func() any {
				writeFile(p, full)
				return xalStT18aWriteNegs(xalStT18aNegThms(), code, tmpDir, 0, nil, nil)
			}()
			return []any{
				alSym("run"),
				alCons([]any{"t18a_patterns", p}, alHead(nr)),
				[]any{p, dcnt, alTail(rj), noSorrySrc, hasModel, alTail(nr)},
			}
		}
	}
}

// True when every kernel negative was refuted: non-zero exit with `simp` reducing the false claim to `False`.
// local
// !caps: !exec
func xalStT18aRefutedP(leanBin any, tmpDir any, resMap any, keys any, usePre any) any {
	if (keys == nil) {
		return true
	} else {
		ex := xalStGetLeanRes(leanBin, tmpDir, resMap, alHead(alHead(keys)), alTail(alHead(keys)), usePre)
		both := alCat(nth(1, ex), "\n", nth(2, ex))
		return alAnd(
			(!(nth(0, ex) == 0)),
			func() any {
				return alAnd(
					xalStrContainsP(both, "unsolved goals"),
					func() any {
						return alAnd(
							xalStrContainsP(both, "⊢ False"),
							func() any {
								return alAnd(
									(!(alTruthy(xalStrContainsP(both, "sorry")))),
									func() any {
										return xalStT18aRefutedP(leanBin, tmpDir, resMap, alTail(keys), usePre)
									},
								)
							},
						)
					},
				)
			},
		)
	}
}

// Checks the live Lean results for the Wave-T18A suite.
// !caps: (!io !exec)
func xalStFinishT18a(leanBin any, tmpDir any, prep any, resMap any, usePre any) any {
	tag := alAt(prep, 0)
	if alEq(tag, alSym("skip")) {
		return xalStSkip("t18a-patterns-lean4")
	} else if alEq(tag, alSym("done")) {
		return xalStReport("t18a-patterns-lean4", alAt(prep, 1), alAt(prep, 2))
	} else {
		st := alAt(prep, 2)
		ex := xalStGetLeanRes(leanBin, tmpDir, resMap, "t18a_patterns", alAt(st, 0), usePre)
		out := nth(1, ex)
		err := nth(2, ex)
		noSorryAx := xalStNoSorryAxP(out, err)
		noWarn := xalStNoWarnP(out, err)
		kernOk := xalStT18aRefutedP(leanBin, tmpDir, resMap, alAt(st, 5), usePre)
		pass := alAnd(
			(nth(0, ex) == 0),
			func() any {
				return alAnd(
					alAt(st, 3),
					func() any {
						return alAnd(
							noSorryAx,
							func() any {
								return alAnd(noWarn, func() any { return alAnd(alAt(st, 4), func() any { return kernOk }) })
							},
						)
					},
				)
			},
		)
		return xalStReport(
			"t18a-patterns-lean4",
			pass,
			func() any { if alTruthy(pass) { return alCat("exit=0 sorry=0 sorryAx=0 warnings=0 defuns=", alStr(alAt(st, 1)), " positive_theorems=", alStr(xalStT18aPosCount()), " kernel_refuted=", alStr(xalProperListLen(alAt(st, 5))), " extract_rejected=", alStr(alAt(st, 2))) }; return alCat("rc=", alStr(nth(0, ex)), " warn_ok=", func() any { if alTruthy(noWarn) { return "t" }; return "nil" }(), " has_model=", func() any { if alTruthy(alAt(st, 4)) { return "t" }; return "nil" }(), " kernel_refuted=", func() any { if alTruthy(kernOk) { return "t" }; return "nil" }(), " err=", err, " out=", out) }(),
		)
	}
}

