// [Alien pure view (go) | 95 fns, 0 structs | 0 effectful]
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
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Parse AIR module text src and return its function named fname (or the first function when fname is "").
func xaBeLeafStFn(src any, fname any) any {
	pr := xaAirParseStr(src)
	if alTruthy(xaAirErrP(pr)) {
		panic(alCat("xa-be-leaf-st-fn: AIR parse failed: ", alStr(alTail(pr))))
	} else {
		return xaBeLeafStPick(xaAirModFuncs(alTail(pr)), fname)
	}
}

func xaBeLeafStPick(fs any, fname any) any {
	if (fs == nil) {
		panic(alCat("xa-be-leaf-st-fn: no function ", fname))
	} else if (alEqual(fname, "") || alEqual(alStr(xaAirFnName(alHead(fs))), fname)) {
		return alHead(fs)
	} else {
		return xaBeLeafStPick(alTail(fs), fname)
	}
}

// Seeds map from an alist `((pname . tag) ...)`.
func xaBeLeafStSeeds(al any, m any) any {
	if (al == nil) {
		return m
	} else {
		return xaBeLeafStSeeds(alTail(al), alPut(m, alHead(alHead(al)), xaBeLeafIvSeed(alTail(alHead(al)))))
	}
}

// Development probe: analyze function fname of AIR text src under seeds alist; returns one row per block
// `(name reached decision)` followed by the AV of every key in keys.
func xaBeLeafStIvProbe(src any, fname any, seeds any, keys any) any {
	fn := xaBeLeafStFn(src, fname)
	st := xaBeLeafIvAnalyze(fn, xaBeLeafStSeeds(seeds, map[any]any{}))
	if alEq(st, alSym("fail")) {
		return alSym("fail")
	} else {
		return []any{
			xaBeLeafStRows(st, alGet(alGet(st, "cfg"), "blks"), 0, nil),
			xaBeLeafStKeys(st, keys, nil),
		}
	}
}

func xaBeLeafStRows(st any, blks any, b any, acc any) any {
	if (b >= xaAirVNblks(blks)) {
		return reverse(acc)
	} else {
		return xaBeLeafStRows(
			st,
			blks,
			alWrap((b + 1)),
			alCons([]any{xaAirBlkName(xaAirVBlkAt(blks, b)), xaBeLeafIvReachedP(st, b), xaBeLeafIvDecision(st, b)}, acc),
		)
	}
}

func xaBeLeafStKeys(st any, ks any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafStKeys(st, alTail(ks), alCons(alCons(alHead(ks), xaBeLeafIvBase(st, alHead(ks))), acc))
	}
}

// Check each case `(name actual expected)`, raising on the first mismatch; returns the number checked.
func xaBeLeafStLoop(who any, cases any, n any) any {
	if (cases == nil) {
		return n
	} else if alEqual(nth(1, alHead(cases)), nth(2, alHead(cases))) {
		return xaBeLeafStLoop(who, alTail(cases), alWrap((n + 1)))
	} else {
		panic(alCat(who, ": case ", nth(0, alHead(cases)), " got ", alStr(nth(1, alHead(cases))), " want ", alStr(nth(2, alHead(cases)))))
	}
}

// Run the unified pipeline on fixture text src (first function) for C params cps and C return cret.
func xaBeLeafStUnify(src any, cps any, cret any) any {
	return xaBeLeafUnify(xaBeLeafStFn(src, ""), cps, cret)
}

// Number of `(trap "leaf_bail")` blocks of AIR function f.
func xaBeLeafStNbail(f any) any {
	return xaBeLeafStNbailB(xaAirFnBlocks(f), 0, 0)
}

func xaBeLeafStNbailB(bs any, i any, n any) any {
	if (i >= xaAirVNblks(bs)) {
		return n
	} else {
		return xaBeLeafStNbailB(
			bs,
			alWrap((i + 1)),
			func() any { if alTruthy(xaBeLeafRwBailTermP(xaAirBlkTerm(xaAirVBlkAt(bs, i)))) { return alWrap((n + 1)) }; return n }(),
		)
	}
}

// True when AIR function f contains opcode op (and, when attr is non-nil, carrying that instruction attribute).
func xaBeLeafStHasOpP(f any, op any, attr any) any {
	return xaBeLeafStHasOpB(xaAirFnBlocks(f), 0, op, attr)
}

func xaBeLeafStHasOpB(bs any, i any, op any, attr any) any {
	if (i >= xaAirVNblks(bs)) {
		return nil
	} else if alTruthy(xaBeLeafStHasOpIs(xaAirBlkInsts(xaAirVBlkAt(bs, i)), 0, op, attr)) {
		return true
	} else {
		return xaBeLeafStHasOpB(bs, alWrap((i + 1)), op, attr)
	}
}

func xaBeLeafStHasOpIs(is any, k any, op any, attr any) any {
	if (k >= xaAirVNinsts(is)) {
		return nil
	} else if alTruthy(func() any {
		x := xaAirVInstAt(is, k)
		return (alEqual(alStr(xaAirInstOp(x)), op) &&
			((attr == nil) || (!(xaAirVGetAttr(xaAirInstAttrs(x), attr) == nil))))
	}()) {
		return true
	} else {
		return xaBeLeafStHasOpIs(is, alWrap((k + 1)), op, attr)
	}
}

// Rules of a script, in order.
func xaBeLeafStRules(sc any) any {
	return xaBeLeafStRulesAcc(sc, nil)
}

func xaBeLeafStRulesAcc(sc any, acc any) any {
	if (sc == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafStRulesAcc(alTail(sc), alCons(alStr(nth(1, alHead(sc))), acc))
	}
}

// Summary of a unified result: `(tags rets nbail)` or 'decline.
func xaBeLeafStSum(r any) any {
	if (r == nil) {
		return alSym("decline")
	} else {
		return []any{
			xaBeLeafUbTagList(xaAirFnParams(nth(1, r)), nth(3, r)),
			xaAirFnRets(nth(1, r)),
			xaBeLeafStNbail(nth(1, r)),
		}
	}
}

// Fixture text with every occurrence of old replaced by new (exactly one occurrence required).
func xaBeLeafStMut(src any, old any, new_2 any) any {
	k := stringFind(src, old, 0)
	if ((k < 0) || (stringFind(src, old, alWrap((k + 1))) >= 0)) {
		panic(alCat("xa-be-leaf-st-mut: pattern not unique: ", old))
	} else {
		return alCat(alSub(src, 0, k), new_2, alSub(src, alWrap((k + alLen(old))), alLen(src)))
	}
}

// Loop fixture: header hd with val word x from init (h.const k0), step (i 8), bound (l.lt w (i 800)), and an `i64`
// lockstep parameter q from (i 0) stepping (i 32).
func xaBeLeafStLoopSrc(k0 any) any {
	return alCat("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i ", alStr(k0), ")))", " (jump hd z (i 0))) (block hd ((x val) (q i64)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 800)))", " (br c body done)) (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2))", " (= (q2 i64) (l.add q (i 32))) (= (qq i64) (l.add q (i 1))) (jump hd x2 q2)) (block done () (ret x))))")
}

// Self-tail loop into the entry block (synthetic entry edge): parameter x enters from the C call and steps by 8.
func xaBeLeafStEntryLoopSrc() any {
	return alCat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (= (c b1) (l.lt w (i 800))) (br c body done)) (block body () (= (w2 i64) (l.add w (i 8)))", " (= (x2 val) (l.fix.word w2)) (jump entry x2)) (block done () (ret x))))")
}

// Decreasing counted loop: x from 800 stepping -8 while `(l.gt w 0)`.
func xaBeLeafStDecLoopSrc() any {
	return alCat("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i 100))) (jump hd z))", " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.gt w (i 0))) (br c body done))", " (block body () (= (w2 i64) (l.add w (i -8))) (= (x2 val) (l.fix.word w2)) (jump hd x2)) (block done () (ret x))))")
}

// Unmatched loop (multiplicative step): the header parameter widens to top under the budget.
func xaBeLeafStMulLoopSrc() any {
	return alCat("(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (jump hd (i 1)))", " (block hd ((x i64)) (= (c b1) (l.lt x (i 800))) (br c body done))", " (block body () (= (x2 i64) (l.mul x (i 3))) (jump hd x2)) (block done () (ret n))))")
}

// Irreducible CFG: two blocks a/b each entered from entry and from each other.
func xaBeLeafStIrredSrc() any {
	return alCat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (= (c b1) (l.eq w (i 0))) (br c a b)) (block a () (= (c2 b1) (l.eq w (i 8))) (br c2 b out))", " (block b () (= (c3 b1) (l.eq w (i 16))) (br c3 a out)) (block out () (ret x))))")
}

// AV of key k at block named bn of analysis st, as `(lo hi z)`.
func xaBeLeafStAv(st any, bn any, k any) any {
	v := xaBeLeafIvAt(st, xaBeLeafIvBidx(st, bn), []any{alSym("var"), k})
	return []any{xaBeLeafIvLo(v), xaBeLeafIvHi(v), xaBeLeafIvZ(v)}
}

// Analyze AIR text src with seeds alist.
func xaBeLeafStAn(src any, seeds any) any {
	return xaBeLeafIvAnalyze(xaBeLeafStFn(src, ""), xaBeLeafStSeeds(seeds, map[any]any{}))
}

// Interval-domain unit cases.
func xaBeLeafStIvCasesA() any {
	two63 := alBigInt("9223372036854775808")
	two64 := alBigInt("18446744073709551616")
	top := xaBeLeafIvTop()
	return []any{
		[]any{"4k-imm-2^63-s", xaBeLeafIvLo(xaBeLeafIvConst(two63)), (0 - two63)},
		[]any{"4k-imm-2^63-u", xaBeLeafIvUlo(xaBeLeafIvConst(two63)), two63},
		[]any{
			"4k-imm-2^64-zero-word",
			[]any{xaBeLeafIvLo(xaBeLeafIvConst(two64)), xaBeLeafIvZ(xaBeLeafIvConst(two64))},
			[]any{0, true},
		},
		[]any{
			"4k-raw-lt-2^63-0-folds-true",
			xaBeLeafIvCmpEval("l.lt", xaBeLeafIvConst(two63), xaBeLeafIvConst(0)),
			alSym("true"),
		},
		[]any{
			"4k-ult-2^63-0-folds-false",
			xaBeLeafIvCmpEval("l.ult", xaBeLeafIvConst(two63), xaBeLeafIvConst(0)),
			alSym("false"),
		},
		[]any{
			"4h-shl-count-64-top",
			xaBeLeafIvTopP(
				xaBeLeafIvXfer(
					"l.shl",
					xaBeLeafIvConst(1),
					nil,
					[]any{alSym("var"), "x"},
					[]any{alSym("imm-i"), 64},
					"i64",
				),
			),
			true,
		},
		[]any{
			"4h-shl-count-65-top",
			xaBeLeafIvTopP(
				xaBeLeafIvXfer(
					"l.shl",
					xaBeLeafIvConst(1),
					nil,
					[]any{alSym("var"), "x"},
					[]any{alSym("imm-i"), 65},
					"i64",
				),
			),
			true,
		},
		[]any{
			"4h-shr-count-neg64-top",
			xaBeLeafIvTopP(
				xaBeLeafIvXfer(
					"l.shr",
					xaBeLeafIvConst(8),
					nil,
					[]any{alSym("var"), "x"},
					[]any{alSym("imm-i"), -64},
					"i64",
				),
			),
			true,
		},
		[]any{
			"shl-3-low3-zero",
			xaBeLeafIvZ(
				xaBeLeafIvXfer(
					"l.shl",
					xaBeLeafIvConst(5),
					nil,
					[]any{alSym("var"), "x"},
					[]any{alSym("imm-i"), 3},
					"i64",
				),
			),
			true,
		},
		[]any{
			"shl-2-no-z",
			xaBeLeafIvZ(
				xaBeLeafIvXfer(
					"l.shl",
					xaBeLeafIvConst(5),
					nil,
					[]any{alSym("var"), "x"},
					[]any{alSym("imm-i"), 2},
					"i64",
				),
			),
			nil,
		},
		[]any{
			"hconst-2^60-bigint-top",
			xaBeLeafIvTopP(xaBeLeafIvHconst([]any{alSym("imm-i"), 1152921504606846976}, "val")),
			true,
		},
		[]any{
			"hconst-in-range-8n",
			xaBeLeafIvLo(xaBeLeafIvHconst([]any{alSym("imm-i"), -5}, "val")),
			-40,
		},
		[]any{
			"hconst-imm-t-sym-t",
			xaBeLeafIvTopP(xaBeLeafIvHconst([]any{alSym("imm-t")}, "val")),
			true,
		},
		[]any{"hconst-nil-word-7", xaBeLeafIvLo(xaBeLeafIvHconst([]any{alSym("imm-nil")}, "val")), 7},
		[]any{
			"add-signed-wrap-top",
			xaBeLeafIvHi(
				xaBeLeafIvXfer(
					"l.add",
					xaBeLeafIvConst((two63 - 1)),
					xaBeLeafIvConst(1),
					[]any{alSym("var"), "a"},
					[]any{alSym("var"), "b"},
					"i64",
				),
			),
			(two63 - 1),
		},
		[]any{
			"add-unsigned-exact",
			xaBeLeafIvUhi(
				xaBeLeafIvXfer(
					"l.add",
					xaBeLeafIvConst((two63 - 1)),
					xaBeLeafIvConst(1),
					[]any{alSym("var"), "a"},
					[]any{alSym("var"), "b"},
					"i64",
				),
			),
			two63,
		},
		[]any{
			"and-z-mask-7-zero",
			xaBeLeafIvHi(
				xaBeLeafIvXfer(
					"l.and",
					xaBeLeafIvSeed("tagged-61-signed"),
					xaBeLeafIvConst(7),
					[]any{alSym("var"), "a"},
					[]any{alSym("imm-i"), 7},
					"i64",
				),
			),
			0,
		},
		[]any{
			"mul-const-range",
			[]any{
				xaBeLeafIvLo(
					xaBeLeafIvMul(
						xaBeLeafIvNorm(1, 3, 1, 3, nil),
						xaBeLeafIvConst(8),
						[]any{alSym("var"), "x"},
						[]any{alSym("imm-i"), 8},
					),
				),
				xaBeLeafIvHi(
					xaBeLeafIvMul(
						xaBeLeafIvNorm(1, 3, 1, 3, nil),
						xaBeLeafIvConst(8),
						[]any{alSym("var"), "x"},
						[]any{alSym("imm-i"), 8},
					),
				),
			},
			[]any{8, 24},
		},
		[]any{
			"ovf-fits-flag-false",
			xaBeLeafIvOvfFitsP(
				"l.add.ovf",
				xaBeLeafIvNorm(0, 2040, 0, 2040, true),
				xaBeLeafIvNorm(0, (xaBeLeafIvPow2(35) - 8), 0, (xaBeLeafIvPow2(35) - 8), true),
			),
			true,
		},
		[]any{
			"ovf-tagged-61-plus-8-unknown",
			xaBeLeafIvOvfFitsP("l.add.ovf", xaBeLeafIvSeed("tagged-61-signed"), xaBeLeafIvConst(8)),
			nil,
		},
		[]any{
			"sar-floor-negative",
			xaBeLeafIvLo(
				xaBeLeafIvXfer(
					"l.sar",
					xaBeLeafIvNorm(-9, -1, 0, xaBeLeafIvUmax(), nil),
					nil,
					[]any{alSym("var"), "x"},
					[]any{alSym("imm-i"), 3},
					"i64",
				),
			),
			-2,
		},
		[]any{
			"bridge-signed-nonneg-to-u",
			xaBeLeafIvUhi(xaBeLeafIvNorm(0, 5, 0, xaBeLeafIvUmax(), nil)),
			5,
		},
		[]any{
			"bridge-unsigned-small-to-s",
			xaBeLeafIvLo(xaBeLeafIvNorm(xaBeLeafIvSmin(), xaBeLeafIvSmax(), 3, 9, nil)),
			3,
		},
		[]any{
			"z-eq-6-folds-false",
			xaBeLeafIvCmpEval("l.eq", xaBeLeafIvSeed("tagged-56-ptr"), xaBeLeafIvConst(6)),
			alSym("false"),
		},
		[]any{"seed-raw-u64-mod-no-z", xaBeLeafIvZ(xaBeLeafIvSeed("raw-u64-mod")), nil},
		[]any{
			"umulh-bound",
			xaBeLeafIvUhi(
				xaBeLeafIvXfer(
					"l.umulh",
					xaBeLeafIvNorm(0, 3, 0, 3, nil),
					xaBeLeafIvNorm(0, 5, 0, 5, nil),
					[]any{alSym("var"), "a"},
					[]any{alSym("var"), "b"},
					"i64",
				),
			),
			0,
		},
		[]any{
			"zext-i8",
			xaBeLeafIvHi(xaBeLeafIvXfer("l.zext", top, nil, []any{alSym("var"), "b"}, nil, "i8")),
			255,
		},
		[]any{
			"sext-i32",
			xaBeLeafIvLo(xaBeLeafIvXfer("l.sext", top, nil, []any{alSym("var"), "b"}, nil, "i32")),
			(0 - xaBeLeafIvPow2(31)),
		},
	}
}

// Interval-domain CFG cases: counted loop (f), lockstep (g), zero-trip guard, synthetic entry edge, reducibility,
// and the containment-checked post-fixpoint against forged states.
func xaBeLeafStIvCasesB() any {
	st := xaBeLeafStAn(xaBeLeafStLoopSrc(0), []any{alCons("n", "tagged-61-signed")})
	zt := xaBeLeafStAn(xaBeLeafStLoopSrc(1000), []any{alCons("n", "tagged-61-signed")})
	se := xaBeLeafStAn(xaBeLeafStEntryLoopSrc(), []any{alCons("x", "tagged-61-signed")})
	hd := xaBeLeafIvBidx(st, "hd")
	return []any{
		[]any{"f-header-word", xaBeLeafStAv(st, "hd", "x"), []any{0, 800, true}},
		[]any{"f-continuation-edge", xaBeLeafStAv(st, "body", "w"), []any{0, 792, true}},
		[]any{"g-lockstep-header", xaBeLeafStAv(st, "hd", "q"), []any{0, 3200, true}},
		[]any{"g-lockstep-continuation", xaBeLeafStAv(st, "body", "q"), []any{0, 3168, true}},
		[]any{"g-step-1-derived", xaBeLeafStAv(st, "body", "qq"), []any{1, 3169, nil}},
		[]any{"f-exit-refined", xaBeLeafStAv(st, "done", "x"), []any{800, 800, true}},
		[]any{
			"zero-trip-decision-exit",
			xaBeLeafIvDecision(zt, xaBeLeafIvBidx(zt, "hd")),
			alSym("false"),
		},
		[]any{"zero-trip-body-unreachable", xaBeLeafIvReachedP(zt, xaBeLeafIvBidx(zt, "body")), nil},
		[]any{"zero-trip-header-entry-hull", xaBeLeafStAv(zt, "hd", "x"), []any{8000, 8000, true}},
		[]any{"zero-trip-q-entry-hull", xaBeLeafStAv(zt, "hd", "q"), []any{0, 0, true}},
		[]any{
			"synthetic-entry-edge-header",
			xaBeLeafStAv(se, "entry", "x"),
			[]any{xaBeLeafIvSmin(), (xaBeLeafIvP63() - 8), true},
		},
		[]any{
			"synthetic-entry-edge-cont",
			xaBeLeafIvHi(xaBeLeafIvAt(se, xaBeLeafIvBidx(se, "body"), []any{alSym("var"), "w"})),
			792,
		},
		[]any{
			"irreducible-declines",
			xaBeLeafStAn(xaBeLeafStIrredSrc(), []any{alCons("x", "tagged-61-signed")}),
			alSym("fail"),
		},
		[]any{"post-fixpoint-accepts-converged", xaBeLeafIvChkAll(st, alGet(st, "rpo")), true},
		[]any{
			"post-fixpoint-rejects-narrowed-header",
			xaBeLeafIvChkAll(
				alPut(st, "vals", alPut(alGet(st, "vals"), "x", xaBeLeafIvNorm(0, 792, 0, 792, true))),
				alGet(st, "rpo"),
			),
			nil,
		},
		[]any{
			"post-fixpoint-rejects-missing-latch",
			xaBeLeafIvChkAll(
				alPut(st, "vals", alPut(alGet(st, "vals"), "q", xaBeLeafIvNorm(0, 0, 0, 0, true))),
				alGet(st, "rpo"),
			),
			nil,
		},
		[]any{
			"post-fixpoint-rejects-bot-header",
			xaBeLeafIvChkAll(
				alPut(st, "vals", alPut(alGet(st, "vals"), "x", alSym("bot"))),
				alGet(st, "rpo"),
			),
			nil,
		},
		[]any{"norm-never-forms-inverted", xaBeLeafIvNorm(9, 3, 0, xaBeLeafIvUmax(), nil), alSym("bot")},
		[]any{"reach-header", xaBeLeafIvReachedP(st, hd), true},
		[]any{
			"f-decreasing-header",
			xaBeLeafStAv(
				xaBeLeafStAn(xaBeLeafStDecLoopSrc(), []any{alCons("n", "tagged-61-signed")}),
				"hd",
				"x",
			),
			[]any{0, 800, true},
		},
		[]any{
			"f-decreasing-continuation",
			xaBeLeafStAv(
				xaBeLeafStAn(xaBeLeafStDecLoopSrc(), []any{alCons("n", "tagged-61-signed")}),
				"body",
				"w",
			),
			[]any{8, 800, true},
		},
		[]any{
			"unmatched-loop-widens-top-s",
			xaBeLeafIvHi(
				xaBeLeafIvBase(
					xaBeLeafStAn(xaBeLeafStMulLoopSrc(), []any{alCons("n", "tagged-61-signed")}),
					"x",
				),
			),
			xaBeLeafIvSmax(),
		},
	}
}

// Item 1 (ctz/clz/popcnt bounds) and Item 2 (l.sar/l.shr 3 back-propagation under Z=true) unit cases.
func xaBeLeafStP2bIvCases() any {
	top := xaBeLeafIvTop()
	z0 := xaBeLeafIvConst(0)
	pos := xaBeLeafIvNorm(1, 100, 1, 100, nil)
	neg := xaBeLeafIvNorm(-10, -1, 0, xaBeLeafIvUmax(), nil)
	sarSrc := alCat("(air-module m (func f ((p val)) -> (val)", " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (s i64) (l.sar w (i 3))) (jump j s))", " (block j ((u i64)) (= (c b1) (l.eq u (i 0))) (br c tz nz))", " (block tz () (ret p)) (block nz () (ret p))))")
	shrSrc := alCat("(air-module m (func f ((p val)) -> (val)", " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (s i64) (l.shr w (i 3)))", " (= (c b1) (l.eq s (i 0))) (br c tz nz))", " (block tz () (ret p)) (block nz () (ret p))))")
	nozSrc := alCat("(air-module m (func f ((w i64)) -> (i64)", " (block entry ((w i64)) (= (s i64) (l.sar w (i 3))) (= (c b1) (l.eq s (i 0))) (br c tz nz))", " (block tz () (ret w)) (block nz () (ret w))))")
	stSar := xaBeLeafStAn(sarSrc, []any{alCons("p", "tagged-56-ptr")})
	stShr := xaBeLeafStAn(shrSrc, []any{alCons("p", "tagged-56-ptr")})
	stNoz := xaBeLeafStAn(nozSrc, []any{alCons("w", "raw-u64-mod")})
	ctzTop := xaBeLeafIvXfer("l.ctz", top, nil, []any{alSym("var"), "x"}, nil, "i64")
	ctzZ0 := xaBeLeafIvXfer("l.ctz", z0, nil, []any{alSym("var"), "x"}, nil, "i64")
	ctzPos := xaBeLeafIvXfer("l.ctz", pos, nil, []any{alSym("var"), "x"}, nil, "i64")
	ctzNeg := xaBeLeafIvXfer("l.ctz", neg, nil, []any{alSym("var"), "x"}, nil, "i64")
	clzTop := xaBeLeafIvXfer("l.clz", top, nil, []any{alSym("var"), "x"}, nil, "i64")
	clzZ0 := xaBeLeafIvXfer("l.clz", z0, nil, []any{alSym("var"), "x"}, nil, "i64")
	clzPos := xaBeLeafIvXfer("l.clz", pos, nil, []any{alSym("var"), "x"}, nil, "i64")
	popTop := xaBeLeafIvXfer("l.popcnt", top, nil, []any{alSym("var"), "x"}, nil, "i64")
	popZ0 := xaBeLeafIvXfer("l.popcnt", z0, nil, []any{alSym("var"), "x"}, nil, "i64")
	popPos := xaBeLeafIvXfer("l.popcnt", pos, nil, []any{alSym("var"), "x"}, nil, "i64")
	popNeg := xaBeLeafIvXfer("l.popcnt", neg, nil, []any{alSym("var"), "x"}, nil, "i64")
	return []any{
		[]any{
			"ctz-top-0-64",
			[]any{xaBeLeafIvLo(ctzTop), xaBeLeafIvHi(ctzTop), xaBeLeafIvUhi(ctzTop)},
			[]any{0, 64, 64},
		},
		[]any{
			"ctz-zero-64",
			[]any{xaBeLeafIvLo(ctzZ0), xaBeLeafIvHi(ctzZ0), xaBeLeafIvZ(ctzZ0)},
			[]any{64, 64, true},
		},
		[]any{"ctz-pos-0-63", []any{xaBeLeafIvLo(ctzPos), xaBeLeafIvHi(ctzPos)}, []any{0, 63}},
		[]any{"ctz-neg-0-63", []any{xaBeLeafIvLo(ctzNeg), xaBeLeafIvHi(ctzNeg)}, []any{0, 63}},
		[]any{
			"ctz-i32-top",
			xaBeLeafIvTopP(xaBeLeafIvXfer("l.ctz", top, nil, []any{alSym("var"), "x"}, nil, "i32")),
			true,
		},
		[]any{"clz-top-0-64", []any{xaBeLeafIvLo(clzTop), xaBeLeafIvHi(clzTop)}, []any{0, 64}},
		[]any{"clz-zero-64", []any{xaBeLeafIvLo(clzZ0), xaBeLeafIvHi(clzZ0)}, []any{64, 64}},
		[]any{"clz-pos-0-63", []any{xaBeLeafIvLo(clzPos), xaBeLeafIvHi(clzPos)}, []any{0, 63}},
		[]any{
			"clz-i32-top",
			xaBeLeafIvTopP(xaBeLeafIvXfer("l.clz", top, nil, []any{alSym("var"), "x"}, nil, "i32")),
			true,
		},
		[]any{"popcnt-top-0-64", []any{xaBeLeafIvLo(popTop), xaBeLeafIvHi(popTop)}, []any{0, 64}},
		[]any{"popcnt-zero-0", []any{xaBeLeafIvLo(popZ0), xaBeLeafIvHi(popZ0)}, []any{0, 0}},
		[]any{"popcnt-pos-1-64", []any{xaBeLeafIvLo(popPos), xaBeLeafIvHi(popPos)}, []any{1, 64}},
		[]any{"popcnt-neg-1-64", []any{xaBeLeafIvLo(popNeg), xaBeLeafIvHi(popNeg)}, []any{1, 64}},
		[]any{
			"popcnt-i32-top",
			xaBeLeafIvTopP(xaBeLeafIvXfer("l.popcnt", top, nil, []any{alSym("var"), "x"}, nil, "i32")),
			true,
		},
		[]any{
			"sar3-join-nz-refines-ptr",
			xaBeLeafIvLo(xaBeLeafIvAt(stSar, xaBeLeafIvBidx(stSar, "nz"), []any{alSym("var"), "p"})),
			8,
		},
		[]any{"sar3-join-tz-refines-zero", xaBeLeafStAv(stSar, "tz", "p"), []any{0, 0, true}},
		[]any{
			"shr3-nz-refines-ptr",
			xaBeLeafIvLo(xaBeLeafIvAt(stShr, xaBeLeafIvBidx(stShr, "nz"), []any{alSym("var"), "p"})),
			8,
		},
		[]any{
			"sar3-without-z-does-not-refine",
			xaBeLeafIvTopP(xaBeLeafIvAt(stNoz, xaBeLeafIvBidx(stNoz, "tz"), []any{alSym("var"), "w"})),
			true,
		},
	}
}

// Interval-domain self-test entry: "OK <n>" or raises.
func xaBeLeafIvSelftest() any {
	return alCat("OK ", alStr(xaBeLeafStLoop(
		"xa-be-leaf-iv-selftest",
		xaAppendFast(
			xaBeLeafStIvCasesA(),
			xaAppendFast(xaBeLeafStIvCasesB(), xaAppendFast(xaBeLeafStR2IvCases(), xaBeLeafStP2bIvCases())),
		),
		0,
	)))
}

// C parameter lists of the fixtures.
func xaBeLeafStPp() any {
	return []any{alCons("p", "c-ptr"), alCons("out", "c-ptr")}
}

func xaBeLeafStUu() any {
	return []any{alCons("a", "u64"), alCons("b", "u64")}
}

func xaBeLeafStFf() any {
	return []any{alCons("a", "f64"), alCons("b", "f64")}
}

// Unified-pipeline positive cases (tier, tags, uniform return, collapsed builtins, witnesses).
func xaBeLeafStUnifyCasesA() any {
	pkt := xaBeLeafStUnify(xaBeLeafFxPkt(), xaBeLeafStPp(), "int")
	mix := xaBeLeafStUnify(xaBeLeafFxU64mix(), xaBeLeafStUu(), "u64")
	add1 := xaBeLeafStUnify(xaBeLeafFxAdd1(), []any{alCons("x", "i64")}, "i64")
	rd8 := xaBeLeafStUnify(xaBeLeafFxReadu8(), []any{alCons("p", "c-ptr")}, "i64")
	wr32 := xaBeLeafStUnify(xaBeLeafFxWritei32(), []any{alCons("p", "c-ptr"), alCons("v", "i64")}, "i64")
	rd64 := xaBeLeafStUnify(xaBeLeafFxRdi64(), []any{alCons("p", "c-ptr")}, "int")
	rdbe := xaBeLeafStUnify(xaBeLeafFxRdu64be(), []any{alCons("p", "c-ptr")}, "u64")
	return []any{
		[]any{
			"pkt-parse-tier1",
			xaBeLeafStSum(pkt),
			[]any{[]any{"tagged-56-ptr", "tagged-56-ptr"}, []any{"i64"}, 0},
		},
		[]any{"pkt-parse-store-kept", xaBeLeafStHasOpP(nth(1, pkt), "l.store", nil), true},
		[]any{"pkt-parse-no-tc-load", xaBeLeafStHasOpP(nth(1, pkt), "l.tc.load", nil), nil},
		[]any{
			"pkt-parse-lfn-attrs",
			alAnd(
				xaAirVHasAttrP(xaAirFnAttrs(nth(0, pkt)), "no-tc"),
				func() any {
					return xaAirVHasAttrP(xaAirFnAttrs(nth(0, pkt)), "noguard")
				},
			),
			true,
		},
		[]any{
			"pkt-parse-unpriv-attrs",
			alOr(
				xaAirVHasAttrP(xaAirFnAttrs(nth(1, pkt)), "no-tc"),
				func() any {
					return xaAirVHasAttrP(xaAirFnAttrs(nth(1, pkt)), "noguard")
				},
			),
			nil,
		},
		[]any{
			"u64-mix-raw-carriers",
			xaBeLeafStSum(mix),
			[]any{[]any{"raw-u64-mod", "raw-u64-mod"}, []any{"i64"}, 0},
		},
		[]any{
			"u64-mix-script",
			xaBeLeafStRules(nth(2, mix)),
			[]any{"r11u", "r11u", "r5", "r6", "r6final"},
		},
		[]any{
			"add1-tier2-one-bail",
			xaBeLeafStSum(add1),
			[]any{[]any{"tagged-61-signed"}, []any{"i64"}, 1},
		},
		[]any{"read-u8-tier1", xaBeLeafStSum(rd8), []any{[]any{"tagged-56-ptr"}, []any{"i64"}, 0}},
		[]any{
			"write-i32-tier2-two-bails",
			xaBeLeafStSum(wr32),
			[]any{[]any{"tagged-56-ptr", "tagged-61-signed"}, []any{"i64"}, 2},
		},
		[]any{
			"read-i64-collapsed-tier1",
			xaBeLeafStSum(rd64),
			[]any{[]any{"tagged-56-ptr"}, []any{"i64"}, 0},
		},
		[]any{"read-i64-r3", (!(member("r3", xaBeLeafStRules(nth(2, rd64))) == nil)), true},
		[]any{"read-i64-no-cold-call", xaBeLeafStHasOpP(nth(1, rd64), "call.rt", nil), nil},
		[]any{"read-u64-be-r3-unsigned", (!(member("r3", xaBeLeafStRules(nth(2, rdbe))) == nil)), true},
		[]any{
			"read-u64-be-neg-ret-pre-check",
			xaBeLeafStSum(rdbe),
			[]any{[]any{"tagged-56-ptr"}, []any{"i64"}, 1},
		},
	}
}

// Second batch: division witnesses, `f64`/`bool` carriers, controls that must decline.
func xaBeLeafStUnifyCasesB() any {
	divs := xaBeLeafStUnify(xaBeLeafFxDivs(), []any{alCons("a", "i64"), alCons("b", "i64")}, "i64")
	divg := xaBeLeafStUnify(xaBeLeafFxDivg(), xaBeLeafStUu(), "u64")
	fadd := xaBeLeafStUnify(xaBeLeafFxF64add(), xaBeLeafStFf(), "f64")
	flt := xaBeLeafStUnify(xaBeLeafFxF64lt(), xaBeLeafStFf(), "bool")
	fmax := xaBeLeafStUnify(xaBeLeafFxF64max(), xaBeLeafStFf(), "f64")
	mix4 := xaBeLeafStUnify(
		xaBeLeafFxMix4(),
		[]any{alCons("a", "f64"), alCons("n", "i64"), alCons("b", "f64"), alCons("c", "bool")},
		"f64",
	)
	mri := xaBeLeafStUnify(
		xaBeLeafFxMixreti64(),
		[]any{alCons("a", "f64"), alCons("b", "f64"), alCons("n", "i64")},
		"i64",
	)
	return []any{
		[]any{"div-s-w2-nz", xaBeLeafStHasOpP(nth(1, divs), "l.sdiv", "nz"), true},
		[]any{"div-u64-w2-nz-through-param", xaBeLeafStHasOpP(nth(1, divg), "l.udiv", "nz"), true},
		[]any{"div-u64-no-u32", xaBeLeafStHasOpP(nth(1, divg), "l.udiv", "u32"), nil},
		[]any{"f64-add-raw", xaBeLeafStSum(fadd), []any{[]any{"raw-f64", "raw-f64"}, []any{"f64"}, 0}},
		[]any{"f64-add-box-gone", xaBeLeafStHasOpP(nth(1, fadd), "l.alloc", nil), nil},
		[]any{"f64-add-fadd-kept", xaBeLeafStHasOpP(nth(1, fadd), "l.fadd", nil), true},
		[]any{
			"f64-lt-bool-ret",
			xaBeLeafStSum(flt),
			[]any{[]any{"raw-f64", "raw-f64"}, []any{"i64"}, 0},
		},
		[]any{
			"f64-max-select-promoted",
			xaBeLeafStSum(fmax),
			[]any{[]any{"raw-f64", "raw-f64"}, []any{"f64"}, 0},
		},
		[]any{
			"mix-4-carriers",
			xaBeLeafStSum(mix4),
			[]any{[]any{"raw-f64", "tagged-61-signed", "raw-f64", "raw-bool"}, []any{"f64"}, 0},
		},
		[]any{
			"mix-ret-i64",
			xaBeLeafStSum(mri),
			[]any{[]any{"raw-f64", "raw-f64", "tagged-61-signed"}, []any{"i64"}, 0},
		},
		[]any{
			"e-s3-f64-truthiness-declines",
			xaBeLeafStUnify(xaBeLeafFxS3(), []any{alCons("x", "f64")}, "i64"),
			nil,
		},
		[]any{
			"noop-alloc-declines",
			xaBeLeafStUnify(xaBeLeafFxNoop(), []any{alCons("x", "i64")}, "i64"),
			nil,
		},
		[]any{
			"read-i64-fx-never-collapses",
			xaBeLeafStUnify(xaBeLeafFxRdi64fx(), []any{alCons("p", "c-ptr")}, "i64"),
			nil,
		},
		[]any{
			"f32-param-declines",
			xaBeLeafStUnify(xaBeLeafFxF64add(), []any{alCons("a", "f32"), alCons("b", "f32")}, "f32"),
			nil,
		},
	}
}

// Unified-pipeline self-test entry: "OK <n>" or raises.
func xaBeLeafUnifySelftest() any {
	return alCat("OK ", alStr(xaBeLeafStLoop(
		"xa-be-leaf-unify-selftest",
		xaAppendFast(xaBeLeafStUnifyCasesA(), xaBeLeafStUnifyCasesB()),
		0,
	)))
}

// Rebuild AIR function f with function attributes attrs.
func xaBeLeafStWithAttrs(f any, attrs any) any {
	return xaAirMkFn(
		xaAirFnName(f),
		xaAirFnParams(f),
		xaAirFnRets(f),
		xaAirFnEffects(f),
		xaAirFnCaps(f),
		xaAirFnBlocks(f),
		xaAirFnValtbl(f),
		xaAirFnValord(f),
		xaAirFnBlkidx(f),
		attrs,
	)
}

// A forged clone from replay-state ref keeping f's effect mask (only the mutation differs).
func xaBeLeafStForge(f any, ref any) any {
	g := xaBeLeafRwToFn(ref)
	return xaAirMkFn(
		xaAirFnName(g),
		xaAirFnParams(g),
		xaAirFnRets(g),
		xaAirFnEffects(f),
		xaAirFnCaps(g),
		xaAirFnBlocks(g),
		xaAirFnValtbl(g),
		xaAirFnValord(g),
		xaAirFnBlkidx(g),
		xaAirFnAttrs(g),
	)
}

// Clone f with the first instruction of opcode op in block bn deleted.
func xaBeLeafStDropOp(f any, bn any, op any) any {
	ref := xaBeLeafRwOfFn(f, nil, nil)
	b := xaBeLeafRwBlk(ref, bn)
	return xaBeLeafStForge(
		f,
		xaBeLeafRwPutBlk(
			ref,
			xaBeLeafRbMk(
				bn,
				xaBeLeafRbParams(b),
				xaBeLeafStRmOp(xaBeLeafRbInsts(b), op),
				xaBeLeafRbTerm(b),
				xaBeLeafRbAttrs(b),
			),
		),
	)
}

func xaBeLeafStRmOp(is any, op any) any {
	return xaBeLeafStRmOpAcc(is, op, nil)
}

func xaBeLeafStRmOpAcc(is any, op any, acc any) any {
	if (is == nil) {
		return reverse(acc)
	} else if alEqual(xaBeLeafRwOp(alHead(is)), op) {
		return xaRevPrepend(acc, alTail(is))
	} else {
		return xaBeLeafStRmOpAcc(alTail(is), op, alCons(alHead(is), acc))
	}
}

// Clone f with the instructions k and k+1 of block bn swapped.
func xaBeLeafStSwap2(f any, bn any, k any) any {
	ref := xaBeLeafRwOfFn(f, nil, nil)
	b := xaBeLeafRwBlk(ref, bn)
	return xaBeLeafStForge(
		f,
		xaBeLeafRwPutBlk(
			ref,
			xaBeLeafRbMk(
				bn,
				xaBeLeafRbParams(b),
				xaBeLeafStSwapAt(xaBeLeafRbInsts(b), k),
				xaBeLeafRbTerm(b),
				xaBeLeafRbAttrs(b),
			),
		),
	)
}

func xaBeLeafStSwapAt(is any, k any) any {
	return xaBeLeafStSwapAtAcc(is, k, nil)
}

func xaBeLeafStSwapAtAcc(is any, k any, acc any) any {
	if (k == 0) {
		return xaRevPrepend(acc, alCons(nth(1, is), alCons(alHead(is), alTail(alTail(is)))))
	} else {
		return xaBeLeafStSwapAtAcc(alTail(is), alWrap((k - 1)), alCons(alHead(is), acc))
	}
}

// Clone f with block bn's terminator replaced by tm, or its parameters dropped.
func xaBeLeafStSetTerm(f any, bn any, tm any) any {
	return xaBeLeafStForge(f, xaBeLeafRwSetTerm(xaBeLeafRwOfFn(f, nil, nil), bn, tm))
}

func xaBeLeafStDropParams(f any, bn any) any {
	ref := xaBeLeafRwOfFn(f, nil, nil)
	b := xaBeLeafRwBlk(ref, bn)
	return xaBeLeafStForge(
		f,
		xaBeLeafRwPutBlk(
			ref,
			xaBeLeafRbMk(bn, nil, xaBeLeafRbInsts(b), xaBeLeafRbTerm(b), xaBeLeafRbAttrs(b)),
		),
	)
}

// Validator verdict on fixture src with clone u and script sc.
func xaBeLeafStVal(src any, cps any, cret any, u any, sc any) any {
	return xaBeLeafUbVerifyFn(xaBeLeafStFn(src, ""), u, cps, cret, sc)
}

// Script without its k-th step / with its last two steps swapped / with an extra step.
func xaBeLeafStDropNth(xs any, k any) any {
	return xaBeLeafRwDropNth(xs, k)
}

func xaBeLeafStSwapLast2(xs any) any {
	r := reverse(xs)
	return reverse(alCons(nth(1, r), alCons(alHead(r), alTail(alTail(r)))))
}

// Forged-clone and forged-script rejections on real kernels.
func xaBeLeafStReplayCasesA() any {
	pk := xaBeLeafFxPkt()
	pp := xaBeLeafStPp()
	r := xaBeLeafStUnify(pk, pp, "int")
	u := nth(1, r)
	sc := nth(2, r)
	fm := xaBeLeafFxMix4()
	fcp := []any{alCons("a", "f64"), alCons("n", "i64"), alCons("b", "f64"), alCons("c", "bool")}
	rm := xaBeLeafStUnify(fm, fcp, "f64")
	fpre := xaBeLeafStFn(fm, "")
	return []any{
		[]any{"sanity-pkt-validates", xaBeLeafStVal(pk, pp, "int", u, sc), true},
		[]any{"sanity-mix4-validates", xaBeLeafStVal(fm, fcp, "f64", nth(1, rm), nth(2, rm)), true},
		[]any{"missing-step-rejects", xaBeLeafStVal(pk, pp, "int", u, xaBeLeafStDropNth(sc, 4)), nil},
		[]any{
			"reordered-steps-reject",
			xaBeLeafStVal(pk, pp, "int", u, xaAppendFast(alTail(sc), []any{alHead(sc)})),
			nil,
		},
		[]any{
			"commuting-r10-steps-still-validate",
			xaBeLeafStVal(pk, pp, "int", u, xaBeLeafStSwapLast2(sc)),
			true,
		},
		[]any{
			"extra-step-rejects",
			xaBeLeafStVal(pk, pp, "int", u, xaAppendFast(sc, []any{[]any{99, alSym("r1"), "entry"}})),
			nil,
		},
		[]any{
			"unproven-fold-rejects",
			xaBeLeafStVal(
				pk,
				pp,
				"int",
				u,
				alCons([]any{1, alSym("r1"), "lb_0"}, alTail(alTail(alTail(alTail(sc))))),
			),
			nil,
		},
		[]any{
			"no-tc-on-unpriv-rejects",
			xaBeLeafStVal(pk, pp, "int", xaBeLeafStWithAttrs(u, alCons("no-tc", xaAirFnAttrs(u))), sc),
			nil,
		},
		[]any{
			"noguard-on-unpriv-rejects",
			xaBeLeafStVal(pk, pp, "int", xaBeLeafStWithAttrs(u, alCons("noguard", xaAirFnAttrs(u))), sc),
			nil,
		},
		[]any{
			"deleted-store-rejects",
			xaBeLeafStVal(pk, pp, "int", xaBeLeafStDropOp(u, "ffv_34", "l.store"), sc),
			nil,
		},
		[]any{
			"deleted-store-effects-check",
			xaBeLeafUbEffectsOkP(
				xaBeLeafStFn(pk, ""),
				xaBeLeafStDropOp(u, "ffv_34", "l.store"),
				alGet(xaBeLeafUbReplay(xaBeLeafRwOfFn(xaBeLeafStFn(pk, ""), pp, "int"), sc), "log"),
			),
			nil,
		},
		[]any{
			"reordered-fp-effects-check",
			xaBeLeafUbEffectsOkP(
				fpre,
				xaBeLeafStSwap2(nth(1, rm), "thn_0", 1),
				alGet(xaBeLeafUbReplay(xaBeLeafRwOfFn(fpre, fcp, "f64"), nth(2, rm)), "log"),
			),
			nil,
		},
		[]any{
			"reordered-fp-rejects",
			xaBeLeafStVal(fm, fcp, "f64", xaBeLeafStSwap2(nth(1, rm), "thn_0", 1), nth(2, rm)),
			nil,
		},
		[]any{
			"dropped-ret-for-bail-rejects",
			xaBeLeafStVal(pk, pp, "int", xaBeLeafStSetTerm(u, "els_11", xaBeLeafRwBailTerm()), sc),
			nil,
		},
		[]any{
			"dropped-ret-exits-check",
			xaBeLeafUbExitsOkP(
				xaBeLeafStFn(pk, ""),
				xaBeLeafStSetTerm(u, "els_11", xaBeLeafRwBailTerm()),
				alGet(xaBeLeafUbReplay(xaBeLeafRwOfFn(xaBeLeafStFn(pk, ""), pp, "int"), sc), "log"),
			),
			nil,
		},
		[]any{
			"exits-check-accepts-real-clone",
			xaBeLeafUbExitsOkP(
				xaBeLeafStFn(pk, ""),
				u,
				alGet(xaBeLeafUbReplay(xaBeLeafRwOfFn(xaBeLeafStFn(pk, ""), pp, "int"), sc), "log"),
			),
			true,
		},
		[]any{
			"param-pruned-arg-kept-rejects",
			xaBeLeafStVal(pk, pp, "int", xaBeLeafStDropParams(u, "ffjn_14"), sc),
			nil,
		},
	}
}

// Hostile reference IR: each mutation removes a proof obligation, so the transaction rejects and cloning declines (or
// the carrier falls back to its tagged tag).
func xaBeLeafStReplayCasesB() any {
	rd := xaBeLeafFxRdi64()
	p1 := []any{alCons("p", "c-ptr")}
	mx := xaBeLeafFxU64mix()
	uu := xaBeLeafStUu()
	fa := xaBeLeafFxF64add()
	return []any{
		[]any{
			"r3-wrong-offset-declines",
			xaBeLeafStUnify(
				xaBeLeafStMut(
					rd,
					"(= (v8 val) (h.const (i 0)) (facts fix))",
					"(= (v8 val) (h.const (i 1)) (facts fix))",
				),
				p1,
				"int",
			),
			nil,
		},
		[]any{
			"r3-other-builtin-fits-declines",
			xaBeLeafStUnify(xaBeLeafStMut(rd, "rt_ffi_read_i64", "rt_ffi_read_u64_be"), p1, "int"),
			nil,
		},
		[]any{
			"r3-missing-base-positive-declines",
			xaBeLeafStUnify(
				xaBeLeafStMut(
					xaBeLeafStMut(rd, "(br l_7 thn_5 orfx_20)", "(jump thn_5)"),
					"(= (fpp14 b1) (l.gt fpw11 (i 0)))",
					"(= (fpp14 b1) (l.ge fpw11 (i 0)))",
				),
				p1,
				"int",
			),
			nil,
		},
		[]any{
			"r3-ffok-store-declines",
			xaBeLeafStUnify(
				xaBeLeafStMut(
					rd,
					"(jump ffjn_8 ffx27)",
					"(l.store (type i64) ffp21 (i 8) ffv23) (jump ffjn_8 ffx27)",
				),
				p1,
				"int",
			),
			nil,
		},
		[]any{
			"r3-narrow-ret-guard-declines",
			xaBeLeafStUnify(
				xaBeLeafStMut(rd, "(br mgk31 orok_18 orn_16)", "(br mgk31 orok_18 ortr_19)"),
				p1,
				"int",
			),
			nil,
		},
		[]any{"r3-u64-ret-of-signed-post-effect-declines", xaBeLeafStUnify(rd, p1, "u64"), nil},
		[]any{
			"r3-cold-sunk-offset-const-collapses",
			func() any {
				sunk := xaBeLeafStMut(
					xaBeLeafStMut(rd, "(= (v8 val) (h.const (i 0)) (facts fix))", ""),
					"(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))",
					"(= (v8 val) (h.const (i 0)) (facts fix)) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))",
				)
				return xaBeLeafStSum(xaBeLeafStUnify(sunk, p1, "int"))
			}(),
			[]any{[]any{"tagged-56-ptr"}, []any{"i64"}, 0},
		},
		[]any{
			"r3-cold-sunk-extra-store-declines",
			func() any {
				bad := xaBeLeafStMut(
					rd,
					"(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))",
					"(l.store (type i64) ffp21 (i 8) ffv23) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))",
				)
				return xaBeLeafStUnify(bad, p1, "int")
			}(),
			nil,
		},
		[]any{
			"r3-cold-sunk-wrong-offset-declines",
			func() any {
				bad := xaBeLeafStMut(
					xaBeLeafStMut(rd, "(= (v8 val) (h.const (i 0)) (facts fix))", ""),
					"(= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))",
					"(= (v8 val) (h.const (i 8)) (facts fix)) (= (ffc28 val) (call.rt (sym rt_ffi_read_i64) p v8) (cap ffi))",
				)
				return xaBeLeafStUnify(bad, p1, "int")
			}(),
			nil,
		},
		[]any{
			"r4-shr-fast-arm-no-raw",
			alHead(alHead(xaBeLeafStSum(xaBeLeafStUnify(xaBeLeafStMut(mx, "(l.sar l_0 (i 3))", "(l.shr l_0 (i 3))"), uu, "u64")))),
			"tagged-60-unsigned",
		},
		[]any{
			"r4-swapped-polarity-no-raw",
			xaBeLeafStRawAP(xaBeLeafStUnify(xaBeLeafStMut(mx, "(br l_11 lb_0 lb_1)", "(br l_11 lb_1 lb_0)"), uu, "u64")),
			nil,
		},
		[]any{
			"r11-leftover-use-no-raw",
			xaBeLeafStRawAP(xaBeLeafStUnify(xaBeLeafStMut(mx, "(l.add l_8 l_14)", "(l.add l_0 l_14)"), uu, "u64")),
			nil,
		},
		[]any{
			"r5f-box-escapes-declines",
			xaBeLeafStUnify(
				xaBeLeafStMut(fa, "(ret r4)", "(= (esc val) (call.rt (sym rt_b_cons) r4 r4)) (ret r4)"),
				xaBeLeafStFf(),
				"f64",
			),
			nil,
		},
		[]any{
			"hconst-out-of-range-declines",
			xaBeLeafStUnify(
				"(air-module m (func f ((x val)) -> (val) (attrs (effects trap)) (block entry ((x val)) (= (v val) (h.const (i 1152921504606846976))) (ret v))))",
				[]any{alCons("x", "i64")},
				"i64",
			),
			nil,
		},
	}
}

func xaBeLeafStRawAP(r any) any {
	return (pairp(r) && alEqual(alHead(alHead(xaBeLeafStSum(r))), "raw-u64-mod"))
}

// Replay-validator self-test entry: "OK <n>" or raises.
func xaBeLeafReplaySelftest() any {
	return alCat("OK ", alStr(xaBeLeafStLoop(
		"xa-be-leaf-replay-selftest",
		xaAppendFast(
			xaBeLeafStReplayCasesA(),
			xaAppendFast(xaBeLeafStReplayCasesB(), xaBeLeafStR2RwCases()),
		),
		0,
	)))
}

// `(ok . joined-errors)` of the compiler verifier on the first function of AIR text src through the 5-argument
// `xa-air-v-verify-fn-opts` (unprivileged) or `xa-air-v-verify-fn-opts2` with allow-leaf-bail-p.
func xaBeLeafStV5(src any) any {
	f := xaBeLeafStFn(src, "")
	r := xaAirVVerifyFnOpts(f, nil, alPut(map[any]any{}, xaAirFnName(f), f), map[any]any{}, nil)
	return alCons(alHead(r), xaBeLeafStJoin(nth(1, r), ""))
}

func xaBeLeafStV6(src any, lb any) any {
	f := xaBeLeafStFn(src, "")
	r := xaAirVVerifyFnOpts2(f, nil, alPut(map[any]any{}, xaAirFnName(f), f), map[any]any{}, nil, lb)
	return alCons(alHead(r), xaBeLeafStJoin(nth(1, r), ""))
}

func xaBeLeafStJoin(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaBeLeafStJoin(alTail(xs), alCat(acc, alStr(alHead(xs)), "; "))
	}
}

func xaBeLeafStSaysP(r any, needle any) any {
	return ((!alTruthy(alHead(r))) && (stringFind(alTail(r), needle, 0) >= 0))
}

// Number of errors the trap-kind checker pushes for terminator operands targs under allow-leaf-bail-p.
func xaBeLeafStTrapErrs(targs any, lb any) any {
	return xaListLen(xaAirVCheckTrapTerm(targs, "f", "b", nil, lb, nil))
}

// Verifier rejection cases: separate unprivileged `"noguard"` and `"no-tc"` fixtures, and the normalized `leaf_bail`
// deny rule through the public parse path and injected at the checker for spellings the parser cannot express.
func xaBeLeafStVerifyCases() any {
	ng := "(air-module m (func f ((x val)) -> (val) (attrs noguard) (block entry ((x val)) (ret x))))"
	nt := "(air-module m (func f ((x val)) -> (val) (attrs no-tc) (block entry ((x val)) (ret x))))"
	lb := "(air-module m (func f ((x val)) -> (val) (attrs (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\"))))"
	lbx := "(air-module m (func f ((x val)) -> (val) (attrs (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\" x))))"
	ok := "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (ret x))))"
	return []any{
		[]any{
			"noguard-only-opts",
			xaBeLeafStSaysP(xaBeLeafStV5(ng), "noguard requires privileged module"),
			true,
		},
		[]any{
			"noguard-only-opts2",
			xaBeLeafStSaysP(xaBeLeafStV6(ng, true), "noguard requires privileged module"),
			true,
		},
		[]any{
			"no-tc-only-opts",
			xaBeLeafStSaysP(xaBeLeafStV5(nt), "no-tc requires privileged module"),
			true,
		},
		[]any{
			"no-tc-only-opts2",
			xaBeLeafStSaysP(xaBeLeafStV6(nt, true), "no-tc requires privileged module"),
			true,
		},
		[]any{"no-tc-only-no-noguard-msg", xaBeLeafStSaysP(xaBeLeafStV5(nt), "noguard"), nil},
		[]any{"plain-fn-accepted", alHead(xaBeLeafStV5(ok)), true},
		[]any{
			"leaf-bail-opts-5arg-rejects",
			xaBeLeafStSaysP(xaBeLeafStV5(lb), "leaf_bail is reserved"),
			true,
		},
		[]any{
			"leaf-bail-opts2-nil-rejects",
			xaBeLeafStSaysP(xaBeLeafStV6(lb, nil), "leaf_bail is reserved"),
			true,
		},
		[]any{"leaf-bail-opts2-t-accepts", alHead(xaBeLeafStV6(lb, true)), true},
		[]any{
			"leaf-bail-extra-operand-rejects",
			xaBeLeafStSaysP(xaBeLeafStV6(lbx, true), "takes no extra operands"),
			true,
		},
		[]any{
			"inject-imm-kind",
			xaBeLeafStTrapErrs([]any{[]any{alSym("imm-kind"), "leaf_bail"}}, nil),
			1,
		},
		[]any{"inject-imm-sym", xaBeLeafStTrapErrs([]any{[]any{alSym("imm-sym"), "leaf_bail"}}, nil), 1},
		[]any{"inject-imm-str", xaBeLeafStTrapErrs([]any{[]any{alSym("imm-str"), "leaf_bail"}}, nil), 1},
		[]any{"inject-bare-string", xaBeLeafStTrapErrs([]any{"leaf_bail"}, nil), 1},
		[]any{"inject-bare-symbol", xaBeLeafStTrapErrs([]any{alSym("leaf_bail")}, nil), 1},
		[]any{
			"inject-allowed-imm-str",
			xaBeLeafStTrapErrs([]any{[]any{alSym("imm-str"), "leaf_bail"}}, true),
			0,
		},
		[]any{"inject-allowed-bare-symbol", xaBeLeafStTrapErrs([]any{alSym("leaf_bail")}, true), 0},
		[]any{
			"inject-type-trap-unchanged",
			xaBeLeafStTrapErrs([]any{[]any{alSym("imm-sym"), "type"}}, nil),
			0,
		},
	}
}

// Verifier self-test entry: "OK <n>" or raises.
func xaBeLeafVerifySelftest() any {
	return alCat("OK ", alStr(xaBeLeafStLoop("xa-be-leaf-verify-selftest", xaBeLeafStVerifyCases(), 0)))
}

// A `no-tc` function holding `(trap "leaf_bail")` (the attribute alone is never a clone context).
func xaBeLeafStBailFn() any {
	return xaBeLeafStFn(
		"(air-module m (func f ((x val)) -> (val) (attrs no-tc (effects trap noreturn)) (block entry ((x val)) (trap \"leaf_bail\"))))",
		"",
	)
}

// Compile it for x86-64 (must raise the hard compiler error).
func xaBeLeafStBailLowerX64() any {
	f := xaBeLeafStBailFn()
	return xaBeX64CompileFnRaSvTdNhr(
		f,
		alPut(map[any]any{}, xaAirFnName(f), []any{"f", ""}),
		map[any]any{},
		xaCmodNew(),
		nil,
		true,
		xaBeX64LeafRaTgtSysv(),
		map[any]any{},
		nil,
		nil,
		nil,
	)
}

// Compile it for AArch64 (must raise the hard compiler error).
func xaBeLeafStBailLowerA64() any {
	f := xaBeLeafStBailFn()
	return xaBeA64CompileFnWithTgtSvNhr(
		f,
		alPut(map[any]any{}, xaAirFnName(f), []any{"f", ""}),
		map[any]any{},
		xaCmodNew(),
		nil,
		true,
		xaBeA64LeafRaTgt(),
		map[any]any{},
		nil,
	)
}

// Neon R1 CRITICAL-1: `x != y` against a COMPUTED negative singleton (`l.sub 0 8` on a c-ptr word, `l.neg 8` on a
// non-negative int word) keeps `U(y) = top_u`, so the stripped unsigned point must be the word of the signed singleton.
func xaBeLeafStNePtrSrc() any {
	return alCat("(air-module m (func f ((p val)) -> (val) (block entry ((p val)) (= (w i64) (l.val.bits p))", " (= (n1 i64) (l.sub (i 0) (i 8))) (= (c b1) (l.eq w n1)) (br c yes no)) (block yes () (ret p))", " (block no () (= (c2 b1) (l.eq w (i 0))) (br c2 z nz)) (block z () (ret p)) (block nz () (ret p))))")
}

func xaBeLeafStNeIntSrc() any {
	return alCat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (= (g b1) (l.ge w (i 0))) (br g pos out)) (block pos () (= (n1 i64) (l.neg (i 8))) (= (c b1) (l.ne w n1))", " (br c yes out)) (block yes () (= (c2 b1) (l.eq w (i 0))) (br c2 z nz)) (block z () (ret x)) (block nz () (ret x))", " (block out () (ret x))))")
}

// Neon R1 CRITICAL-2 / Sol R1 A1: a high product with bit 63 set takes the negative edge; the clone keeps the -2 return.
func xaBeLeafStUmulhSrc() any {
	return alCat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (h i64) (l.umulh (i -1) (i -1)))", " (= (c b1) (l.lt h (i 0))) (br c neg pos)) (block neg () (= (m val) (h.const (i -2))) (ret m))", " (block pos () (= (z val) (h.const (i 0))) (ret z))))")
}

// Neon R1 CRITICAL-3: a self-comparison `(l.le x x)` is never a loop bound, and a nested inner loop whose invariant
// bound widens from -1 to top loses its stale zero-trip `bottom` continuation fact.
func xaBeLeafStLeSelfSrc() any {
	return alCat("(air-module m (func f ((n val)) -> (val) (block b0 ((n val)) (jump h (i 0)))", " (block h ((x i64)) (= (c b1) (l.le x x)) (br c body exit)) (block body () (= (c2 b1) (l.lt x (i 10))) (br c2 step exit))", " (block step () (= (x1 i64) (l.add x (i 1))) (jump h x1)) (block exit () (ret n))))")
}

func xaBeLeafStNestedSrc() any {
	return alCat("(air-module m (func f ((n val)) -> (val) (block b0 ((n val)) (= (w i64) (l.val.bits n)) (jump oh (i -1)))", " (block oh ((m i64)) (= (oc b1) (l.lt w (i 800))) (br oc obody exit)) (block obody () (= (nv i64) (l.add m (i 0))) (jump ih (i 0)))", " (block ih ((i i64)) (= (ic b1) (l.lt i nv)) (br ic ibody ostep)) (block ibody () (= (i2 i64) (l.add i (i 3))) (jump ih i2))", " (block ostep () (= (m2 i64) (l.mul m (i 2))) (jump oh m2)) (block exit () (ret n))))")
}

// Neon R1 LOW-1: a narrow `l.select` over immediates is opaque top at its declared width.
func xaBeLeafStSel32Src() any {
	return alCat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0)))", " (= (s i32) (l.select c (i 1) (i 2))) (ret x))))")
}

// Values `(imm-i v)` returned by the `ret` terminators of AIR function f.
func xaBeLeafStRetImms(f any) any {
	return xaBeLeafStRetImmsB(xaAirFnBlocks(f), 0, nil)
}

func xaBeLeafStRetImmsB(bs any, i any, acc any) any {
	if (i >= xaAirVNblks(bs)) {
		return reverse(acc)
	} else {
		tm := xaAirBlkTerm(xaAirVBlkAt(bs, i))
		a := xaAirTermArgs(tm)
		return xaBeLeafStRetImmsB(
			bs,
			alWrap((i + 1)),
			func() any {
				if (alEqual(alStr(xaAirTermOp(tm)), "ret") &&
					pairp(a) &&
					pairp(alHead(a)) &&
					alEq(alHead(alHead(a)), alSym("imm-i"))) {
					return alCons(nth(1, alHead(a)), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Round-2 interval-domain cases.
func xaBeLeafStR2IvCases() any {
	top := xaBeLeafIvTop()
	umax := xaBeLeafIvUmax()
	np := xaBeLeafStAn(xaBeLeafStNePtrSrc(), []any{alCons("p", "tagged-56-ptr")})
	ni := xaBeLeafStAn(xaBeLeafStNeIntSrc(), []any{alCons("x", "tagged-61-signed")})
	ls := xaBeLeafStAn(xaBeLeafStLeSelfSrc(), []any{alCons("n", "tagged-61-signed")})
	ns := xaBeLeafStAn(xaBeLeafStNestedSrc(), []any{alCons("n", "tagged-61-signed")})
	sl := xaBeLeafStAn(xaBeLeafStSel32Src(), []any{alCons("x", "tagged-61-signed")})
	mh := xaBeLeafIvXfer("l.umulh", top, top, []any{alSym("var"), "a"}, []any{alSym("var"), "b"}, "i64")
	mm := xaBeLeafIvXfer(
		"l.umulh",
		xaBeLeafIvConst(-1),
		xaBeLeafIvConst(-1),
		[]any{alSym("imm-i"), -1},
		[]any{alSym("imm-i"), -1},
		"i64",
	)
	rf := xaBeLeafIvRefine(
		"l.ne",
		xaBeLeafIvNorm(0, 576460752303423480, 0, 576460752303423480, true),
		xaBeLeafIvNorm(-8, -8, 0, umax, true),
		true,
	)
	ru := xaBeLeafIvRefine(
		"l.ne",
		xaBeLeafIvNorm(-1, 10, 0, umax, nil),
		xaBeLeafIvNorm(xaBeLeafIvSmin(), xaBeLeafIvSmax(), umax, umax, nil),
		true,
	)
	ub := xaBeLeafStUnify(xaBeLeafStUmulhSrc(), []any{alCons("x", "i64")}, "i64")
	return []any{
		[]any{"r2-ne-computed-neg-singleton-keeps-zero", xaBeLeafIvLo(alHead(rf)), 0},
		[]any{
			"r2-ne-unsigned-singleton-strips-its-signed-word",
			[]any{xaBeLeafIvLo(alHead(ru)), xaBeLeafIvUhi(alHead(ru))},
			[]any{0, 10},
		},
		[]any{
			"r2-ne-cptr-l-sub-neg-branch-undecided",
			xaBeLeafIvDecision(np, xaBeLeafIvBidx(np, "no")),
			nil,
		},
		[]any{"r2-ne-cptr-zero-arm-reachable", xaBeLeafIvReachedP(np, xaBeLeafIvBidx(np, "z")), true},
		[]any{
			"r2-ne-int-l-neg-branch-undecided",
			xaBeLeafIvDecision(ni, xaBeLeafIvBidx(ni, "yes")),
			nil,
		},
		[]any{"r2-ne-int-zero-arm-reachable", xaBeLeafIvReachedP(ni, xaBeLeafIvBidx(ni, "z")), true},
		[]any{
			"r2-umulh-top-top-s-full",
			[]any{xaBeLeafIvLo(mh), xaBeLeafIvHi(mh)},
			[]any{xaBeLeafIvSmin(), xaBeLeafIvSmax()},
		},
		[]any{"r2-umulh-top-top-u", []any{xaBeLeafIvUlo(mh), xaBeLeafIvUhi(mh)}, []any{0, (umax - 1)}},
		[]any{
			"r2-umulh-max-max-not-nonneg",
			[]any{xaBeLeafIvLo(mm), xaBeLeafIvUhi(mm)},
			[]any{xaBeLeafIvSmin(), (umax - 1)},
		},
		[]any{
			"r2-umulh-small-bridges-to-s",
			xaBeLeafIvHi(
				xaBeLeafIvXfer(
					"l.umulh",
					xaBeLeafIvNorm(0, 3, 0, 3, nil),
					xaBeLeafIvNorm(0, 5, 0, 5, nil),
					[]any{alSym("var"), "a"},
					[]any{alSym("var"), "b"},
					"i64",
				),
			),
			0,
		},
		[]any{
			"r2-umulh-negative-branch-replay-keeps-minus-2",
			(pairp(ub) && (!(member(-2, xaBeLeafStRetImms(nth(1, ub))) == nil))),
			true,
		},
		[]any{
			"r2-le-self-not-a-loop-bound",
			alGet(alGet(alGet(ls, "loops"), xaBeLeafIvBidx(ls, "h")), "f"),
			nil,
		},
		[]any{"r2-le-self-body-undecided", xaBeLeafIvDecision(ls, xaBeLeafIvBidx(ls, "body")), nil},
		[]any{"r2-le-self-step-reachable", xaBeLeafIvReachedP(ls, xaBeLeafIvBidx(ls, "step")), true},
		[]any{
			"r2-nested-inner-body-reachable",
			xaBeLeafIvReachedP(ns, xaBeLeafIvBidx(ns, "ibody")),
			true,
		},
		[]any{"r2-nested-inner-header-undecided", xaBeLeafIvDecision(ns, xaBeLeafIvBidx(ns, "ih")), nil},
		[]any{
			"r2-nested-no-stale-ef",
			xaBeLeafIvEfStale(alGet(ns, "ef"), xaBeLeafIvBidx(ns, "ih"), nil),
			nil,
		},
		[]any{
			"r2-chk-rejects-stale-bot-ef",
			xaBeLeafIvChkAll(
				alPut(ns, "ef", alPut(alGet(ns, "ef"), alCat(alStr(xaBeLeafIvBidx(ns, "ih")), ":1"), alSym("bot"))),
				alGet(ns, "rpo"),
			),
			nil,
		},
		[]any{"r2-select-i32-top", xaBeLeafIvTopP(xaBeLeafIvBase(sl, "s")), true},
	}
}

// Neon R1 CRITICAL-4: P4C reads `p + off` on the `off <= 0` arm while the only `wp + wo` sum (with `S lo = 16`) lives
// in the sibling `off > 0` arm, which does not dominate the load; R3 must decline. `p4` (the real `-O2` shape with its
// dominating `(l.gt sum 0)` guard) stays a positive control.
func xaBeLeafStP4Head() any {
	return []any{
		"  (func p4c ((p val) (o val)) -> (val)",
		"    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
		"    (block entry ((p val) (o val)) (= (l_0 i64) (l.val.bits p)) (= (l_1 i64) (l.and l_0 (i 7))) (= (mgk1 b1) (l.eq l_1 (i 0)))",
		"      (br mgk1 orok_3 orn_1))",
		"    (block orn_1 () (= (mgk3 b1) (l.eq l_1 (i 6))) (br mgk3 orok_3 ortr_4))",
		"    (block ortr_4 () (attrs cold) (trap (sym type)))",
		"    (block orok_3 () (= (l_4 i64) (l.val.bits o)) (= (l_5 i64) (l.and l_4 (i 7))) (= (mgk6 b1) (l.eq l_5 (i 0))) (br mgk6 orok_8 orn_6))",
		"    (block orn_6 () (= (mgk8 b1) (l.eq l_5 (i 6))) (br mgk8 orok_8 ortr_9))",
		"    (block ortr_9 () (attrs cold) (trap (sym type)))",
		"    (block orok_8 () (= (v12 val) (h.const (i 0)) (facts fix)) (= (l_10 b1) (l.eq l_1 (i 0))) (br l_10 lb_0 lb_1))",
		"    (block lb_0 () (= (l_11 b1) (l.gt l_0 (i 0))) (br l_11 thn_10 orfx_25))",
		"    (block lb_1 () (attrs cold) (= (l_12 val) (call.rt (sym rt_b_gt) p v12)) (= (l_13 i64) (l.val.bits l_12))",
		"      (= (l_14 b1) (l.ne l_13 (i 7))) (br l_14 thn_10 orfx_25))",
		"    (block thn_10 () (= (sbm14 i64) (l.tc.load (type i64) (sym sandbox))) (= (sbc15 b1) (l.eq sbm14 (i 2))) (br sbc15 ffcl_12 sbo_14))",
		"    (block sbo_14 () (= (fpw16 i64) (l.val.bits p)) (= (fpt17 i64) (l.and fpw16 (i 7))) (= (fpf18 b1) (l.eq fpt17 (i 0)))",
		"      (br fpf18 ffp_15 ffcl_12))",
		"    (block ffp_15 () (= (fpp19 b1) (l.gt fpw16 (i 0))) (br fpp19 ffo_16 ffcl_12))",
		"    (block ffo_16 () (= (fow20 i64) (l.val.bits o)) (= (fot21 i64) (l.and fow20 (i 7))) (= (fof22 b1) (l.eq fot21 (i 0)))",
	}
}

func xaBeLeafStP4Tail() any {
	return []any{
		"    (block fff_18 () (= (ffb25 i64) (l.shr fpw16 (i 3))) (= (ffp26 ptr) (l.i64.to.ptr ffb25) (cap ffi)) (= (ffo27 i64) (l.sar fow20 (i 3)))",
		"      (= (ffv28 i64) (l.loadx (type i64) ffp26 ffo27 (i 1) (i 0))) (= (ffh29 i64) (l.shl ffv28 (i 3))) (= (ffk30 i64) (l.sar ffh29 (i 3)))",
		"      (= (ffq31 b1) (l.eq ffk30 ffv28)) (br ffq31 ffok_19 ffcl_12))",
		"    (block ffok_19 () (= (ffx32 val) (l.fix.word ffh29) (attr tag0 t)) (jump ffjn_13 ffx32))",
		"    (block ffcl_12 () (attrs cold) (= (ffc33 val) (call.rt (sym rt_ffi_read_i64) p o) (cap ffi)) (jump ffjn_13 ffc33))",
		"    (block ffjn_13 ((ffr_34 val)) (= (l_15 i64) (l.val.bits ffr_34)) (= (l_16 i64) (l.and l_15 (i 7))) (= (mgk36 b1) (l.eq l_16 (i 0)))",
		"      (br mgk36 orok_23 orn_21))",
		"    (block orn_21 () (= (mgk38 b1) (l.eq l_16 (i 6))) (br mgk38 orok_23 ortr_24))",
		"    (block ortr_24 () (attrs cold) (trap (sym type)))",
		"    (block orok_23 () (ret ffr_34))",
		"    (block orfx_25 () (= (rfx43 val) (h.const (i -1)) (facts fix)) (ret rfx43)))",
	}
}

func xaBeLeafStP4cSrc() any {
	return xaBeLeafFxMod(
		xaAppendFast(
			xaBeLeafStP4Head(),
			xaAppendFast(
				[]any{
					"      (br fof22 okp ffcl_12))",
					"    (block okp () (= (opos b1) (l.gt fow20 (i 0))) (br opos sib fff_18))",
					"    (block sib () (= (fsu23 i64) (l.add fpw16 fow20)) (= (r5 val) (h.const (i 5)) (facts fix)) (ret r5))",
				},
				xaBeLeafStP4Tail(),
			),
		),
	)
}

func xaBeLeafStP4Src() any {
	return xaBeLeafFxMod(
		xaAppendFast(
			xaBeLeafStP4Head(),
			xaAppendFast(
				[]any{
					"      (br fof22 ffs_17 ffcl_12))",
					"    (block ffs_17 () (= (fsu23 i64) (l.add fpw16 fow20)) (= (fsk24 b1) (l.gt fsu23 (i 0))) (br fsk24 fff_18 ffcl_12))",
				},
				xaBeLeafStP4Tail(),
			),
		),
	)
}

// Sol R1 A2: unused effectful AIR-L results that R10 must never delete and the replay must never let a clone drop.
func xaBeLeafStEffSrc(inst any) any {
	return alCat("(air-module m (func f ((p val)) -> (val) (attrs (effects read write alloc trap sync) (caps ffi))", " (block entry ((p val)) (= (w i64) (l.val.bits p)) (= (b i64) (l.shr w (i 3))) (= (cp ptr) (l.i64.to.ptr b) (cap ffi))", " ", inst, " (= (r val) (h.const (i 1)) (facts fix)) (ret r))))")
}

func xaBeLeafStEffInsts() any {
	return []any{
		[]any{"o", "l.xadd", "(= (o i64) (l.xadd (type i64) cp (i 0) (i 1)) (ord sc))"},
		[]any{"q", "l.alloc.fill", "(= (q ptr) (l.alloc.fill (i 24) (i 6152) (i 1)))"},
		[]any{"o", "l.cas", "(= (o i64) (l.cas (type i64) cp (i 8) (i 0) (i 1)) (ord sc))"},
		[]any{"s", "l.sys", "(= (s i64) (l.sys getpid))"},
	}
}

// Per effectful fixture: R10 refuses the dead result, and a clone with the instruction dropped fails effect accounting.
func xaBeLeafStEffCases(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		f := xaBeLeafStFn(xaBeLeafStEffSrc(nth(2, x)), "")
		ref := xaBeLeafRwOfFn(f, []any{alCons("p", "c-ptr")}, "i64")
		return xaBeLeafStEffCases(
			alTail(xs),
			alCons([]any{
				alCat("r2-replay-rejects-dropped-unused-", nth(1, x)),
				xaBeLeafUbEffectsOkP(f, xaBeLeafStDropOp(f, "entry", nth(1, x)), nil),
				nil,
			}, alCons([]any{alCat("r2-r10-refuses-unused-", nth(1, x)), xaBeLeafRwR10(ref, nth(0, x)), alSym("fail")}, alCons([]any{alCat("r2-effect-class-", nth(1, x)), xaBeLeafRwEffectOpP(nth(1, x)), true}, acc))),
		)
	}
}

// Sol R1 A3 / Sol R2-M1: R8 cold-block footprints; positive dead boxing and negatives (an effect after a non-terminal
// call, a PURE instruction after the call, a second call, a box stored as a VALUE into a non-box destination, a box
// escaping through the terminator). The single slow call must be the block's last instruction (Sections 3.4-3.5).
func xaBeLeafStR8Src(coldBody any) any {
	return alCat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc trap) (caps ffi))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0))) (br c ok cl)) (block ok () (ret x))", " (block cl () (attrs cold) ", coldBody, ") (block sink ((v val)) (ret v))))")
}

func xaBeLeafStR8(coldBody any) any {
	return xaBeLeafRwR8(
		xaBeLeafRwOfFn(xaBeLeafStFn(xaBeLeafStR8Src(coldBody), ""), []any{alCons("x", "i64")}, "i64"),
		"cl",
	)
}

func xaBeLeafStR8Cases() any {
	box := "(= (p ptr) (l.alloc (i 16) (i 4312))) (l.store (type i64) p (i 8) w) (= (b val) (l.tag p (i 5)))"
	q := "(= (qb i64) (l.shr w (i 3))) (= (q ptr) (l.i64.to.ptr qb) (cap ffi))"
	return []any{
		[]any{
			"r2-r8-dead-boxing-accepted",
			alEq(xaBeLeafStR8(alCat(box, " (= (r val) (call.rt (sym rt_ffi_write_f64) x b)) (ret r)")), alSym("fail")),
			nil,
		},
		[]any{
			"r2-r8-trap-block-accepted",
			alEq(xaBeLeafStR8("(= (k i64) (l.add w (i 8))) (trap (sym type))"), alSym("fail")),
			nil,
		},
		[]any{
			"r2-r8-effect-after-call-declines",
			xaBeLeafStR8(alCat(q, " (= (r val) (call.rt (sym rt_b_gt) x x)) (l.store (type i64) q (i 0) w) (ret r)")),
			alSym("fail"),
		},
		[]any{
			"r2-r8-second-call-declines",
			xaBeLeafStR8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (r2 val) (call.rt (sym rt_b_gt) r x)) (ret r2)"),
			alSym("fail"),
		},
		[]any{
			"r2-r8-box-stored-as-value-declines",
			xaBeLeafStR8(alCat(box, " ", q, " (l.store (type i64) q (i 0) b) (= (r val) (call.rt (sym rt_b_gt) x x)) (ret r)")),
			alSym("fail"),
		},
		[]any{
			"r2-r8-box-escapes-terminator-declines",
			xaBeLeafStR8(alCat(box, " (= (r val) (call.rt (sym rt_b_gt) x b)) (jump sink b)")),
			alSym("fail"),
		},
		[]any{
			"r2-r8-no-call-no-trap-declines",
			xaBeLeafStR8("(= (k i64) (l.add w (i 8))) (jump ok)"),
			alSym("fail"),
		},
		[]any{
			"r3-r8-pure-add-after-call-declines",
			xaBeLeafStR8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (k i64) (l.add w (i 8))) (ret r)"),
			alSym("fail"),
		},
		[]any{
			"r3-r8-pure-after-call-then-jump-declines",
			xaBeLeafStR8("(= (r val) (call.rt (sym rt_b_gt) x x)) (= (k i64) (l.shr w (i 3))) (jump sink r)"),
			alSym("fail"),
		},
		[]any{
			"r3-r8-pure-before-terminal-call-accepted",
			alEq(xaBeLeafStR8("(= (k i64) (l.add w (i 8))) (= (r val) (call.rt (sym rt_b_gt) x x)) (ret r)"), alSym("fail")),
			nil,
		},
		[]any{
			"r3-r8-terminal-call-then-jump-accepted",
			alEq(xaBeLeafStR8("(= (r val) (call.rt (sym rt_b_gt) x x)) (jump sink r)"), alSym("fail")),
			nil,
		},
	}
}

// Sol R1 C4: a chain of nb blocks whose entry holds ni dead pure instructions and whose last block returns a constant
// (ni + 1 AIR-L instructions in all).
func xaBeLeafStChainSrc(nb any, ni any) any {
	return alCat("(air-module m (func f ((x val)) -> (val) (block entry ((x val))", xaBeLeafStDeadInsts(ni, 0, ""), func() any { if (nb > 1) { return " (jump c1))" }; return " (= (r val) (h.const (i 1))) (ret r))" }(), xaBeLeafStChainBlks(1, nb, ""), "))")
}

func xaBeLeafStDeadInsts(n any, k any, acc any) any {
	if (k >= n) {
		return acc
	} else {
		return xaBeLeafStDeadInsts(
			n,
			alWrap((k + 1)),
			alCat(acc, " (= (d", alStr(k), " i64) (l.add (i ", alStr(k), ") (i 1)))"),
		)
	}
}

func xaBeLeafStChainBlks(k any, nb any, acc any) any {
	if (k >= nb) {
		return acc
	} else if (k == alWrap((nb - 1))) {
		return alCat(acc, " (block c", alStr(k), " () (= (r val) (h.const (i 1))) (ret r))")
	} else {
		return xaBeLeafStChainBlks(
			alWrap((k + 1)),
			nb,
			alCat(acc, " (block c", alStr(k), " () (jump c", alStr(alWrap((k + 1))), "))"),
		)
	}
}

func xaBeLeafStChain(nb any, ni any) any {
	return xaBeLeafStUnify(xaBeLeafStChainSrc(nb, ni), []any{alCons("x", "i64")}, "i64")
}

// Wave 4C post-unbox size-cap helpers: `k` data-dependent non-collapsible `br` steps (`2k + 1` live blocks) and
// `n` live chained `l.add` instructions (`n + 2` live AIR-L insts in 1 block).
func xaBeLeafStBrchainSrc(k any) any {
	return alCat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (jump b0))", xaBeLeafStBrchainBlks(0, k, ""), "))")
}

func xaBeLeafStBrchainBlks(i any, k any, acc any) any {
	if (i >= k) {
		return alCat(acc, " (block b", alStr(i), " () (ret x))")
	} else {
		return xaBeLeafStBrchainBlks(
			alWrap((i + 1)),
			k,
			alCat(acc, " (block b", alStr(i), " () (= (c", alStr(i), " b1) (l.eq w (i ", alStr(alWrap((alWrap((i + 1)) * 8))), ")))", " (br c", alStr(i), " t", alStr(i), " b", alStr(alWrap((i + 1))), "))", " (block t", alStr(i), " () (= (r", alStr(i), " val) (h.const (i ", alStr(i), "))) (ret r", alStr(i), "))"),
		)
	}
}

func xaBeLeafStLiveinstSrc(n any) any {
	return alCat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (a0 i64) (l.val.bits x))", xaBeLeafStLiveAdds(1, n, ""), " (= (r val) (l.fix.word a", alStr(n), ")) (ret r))))")
}

func xaBeLeafStLiveAdds(i any, n any, acc any) any {
	if (i > n) {
		return acc
	} else {
		return xaBeLeafStLiveAdds(
			alWrap((i + 1)),
			n,
			alCat(acc, " (= (a", alStr(i), " i64) (l.add a", alStr(alWrap((i - 1))), " (i 8)))"),
		)
	}
}

func xaBeLeafStSizeCases() any {
	c96 := xaBeLeafStChain(96, 0)
	f385 := xaBeLeafStFn(xaBeLeafStChainSrc(385, 0), "")
	f769 := xaBeLeafStFn(xaBeLeafStChainSrc(769, 0), "")
	mdStrMod := alTail(xaAirParseStr("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block entry ((x val)) (= (k val) (h.const (data s0))) (ret x))))"))
	mdStrFn := alHead(xaAirModFuncs(mdStrMod))
	mdStrMd := xaBeLeafModDataPack(xaAirModData(mdStrMod))
	mdLiveMod := alTail(xaAirParseStr("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block entry ((x val)) (= (k val) (h.const (data s0))) (ret k))))"))
	mdLiveFn := alHead(xaAirModFuncs(mdLiveMod))
	mdLiveMd := xaBeLeafModDataPack(xaAirModData(mdLiveMod))
	c512 := xaBeLeafStChain(512, 0)
	mref := func() any {
		if pairp(c512) {
			return xaBeLeafUbReplay(
				xaBeLeafRwOfFn(xaBeLeafStFn(xaBeLeafStChainSrc(512, 0), ""), []any{alCons("x", "i64")}, "i64"),
				nth(2, c512),
			)
		} else {
			return nil
		}
	}()
	return []any{
		[]any{"r2-cap-96-blocks-accepted", pairp(c96), true},
		[]any{"w4c-cap-pre-512-blocks-collapses-accepted", pairp(c512), true},
		[]any{
			"w4c-cap-pre-512-idx-clean",
			(mapp(mref) && (xaListLen(alGet(mref, "order")) == 1) && (alLen(alGet(mref, "pc")) == 0)),
			true,
		},
		[]any{"w4e-cap-pre-768-blocks-collapses-accepted", pairp(xaBeLeafStChain(768, 0)), true},
		[]any{"w4e-cap-pre-769-blocks-declines", xaBeLeafStChain(769, 0), nil},
		[]any{"w4e-cap-pre-4096-insts-dce-accepted", pairp(xaBeLeafStChain(2, 4095)), true},
		[]any{"w4e-cap-pre-4097-insts-declines", xaBeLeafStChain(2, 4096), nil},
		[]any{
			"w4d-cap-post-383-live-blocks-accepted",
			pairp(xaBeLeafStUnify(xaBeLeafStBrchainSrc(191), []any{alCons("x", "i64")}, "i64")),
			true,
		},
		[]any{
			"w4d-cap-post-385-live-blocks-declines",
			xaBeLeafStUnify(xaBeLeafStBrchainSrc(192), []any{alCons("x", "i64")}, "i64"),
			nil,
		},
		[]any{
			"w4d-cap-post-3000-live-insts-accepted",
			pairp(xaBeLeafStUnify(xaBeLeafStLiveinstSrc(3000), []any{alCons("x", "i64")}, "i64")),
			true,
		},
		[]any{
			"w4d-cap-post-3073-live-insts-declines",
			xaBeLeafStUnify(xaBeLeafStLiveinstSrc(3073), []any{alCons("x", "i64")}, "i64"),
			nil,
		},
		[]any{
			"w4c-r3-dead-nonbigint-data-accepted",
			pairp(xaBeLeafUnifyData(mdStrFn, []any{alCons("x", "i64")}, "i64", mdStrMd)),
			true,
		},
		[]any{
			"w4c-r3-live-nonbigint-data-declines",
			xaBeLeafUnifyData(mdLiveFn, []any{alCons("x", "i64")}, "i64", mdLiveMd),
			nil,
		},
		[]any{"r2-cap-size-ok-385-blocks", xaBeLeafUbSizeOkP(f385), nil},
		[]any{"w4e-cap-pre-size-ok-769-blocks", xaBeLeafUbPreSizeOkP(f769), nil},
		[]any{
			"r2-cap-validator-rejects-oversize-fn-pre",
			func() any { if pairp(c96) { return xaBeLeafUbVerifyFn(f769, nth(1, c96), []any{alCons("x", "i64")}, "i64", nth(2, c96)) }; return alSym("no-clone") }(),
			nil,
		},
		[]any{
			"w4c-cap-validator-rejects-oversize-lfn",
			func() any {
				if pairp(c96) {
					return xaBeLeafUbVerifyFn(
						xaBeLeafStFn(xaBeLeafStChainSrc(96, 0), ""),
						f385,
						[]any{alCons("x", "i64")},
						"i64",
						nth(2, c96),
					)
				} else {
					return alSym("no-clone")
				}
			}(),
			nil,
		},
		[]any{
			"r2-cap-validator-accepts-96",
			func() any {
				if pairp(c96) {
					return xaBeLeafUbVerifyFn(
						xaBeLeafStFn(xaBeLeafStChainSrc(96, 0), ""),
						nth(1, c96),
						[]any{alCons("x", "i64")},
						"i64",
						nth(2, c96),
					)
				} else {
					return alSym("no-clone")
				}
			}(),
			true,
		},
	}
}

// Scaling guards: linear iv visits on a 301-block multi-`l.val.bits` DAG, and `"r6-an"` invalidation on non-R6 steps.
func xaBeLeafStAliasDagBlks(i any, k any, acc any) any {
	if (i >= k) {
		return alCat(acc, " (block b", alStr(i), " () (ret x))")
	} else {
		return xaBeLeafStAliasDagBlks(
			alWrap((i + 1)),
			k,
			alCat(acc, " (block b", alStr(i), " () (= (w", alStr(i), " i64) (l.val.bits x)) (= (c", alStr(i), " b1) (l.eq w", alStr(i), " (i ", alStr(alWrap((alWrap((i + 1)) * 8))), ")))", " (br c", alStr(i), " t", alStr(i), " b", alStr(alWrap((i + 1))), "))", " (block t", alStr(i), " () (= (r", alStr(i), " val) (h.const (i ", alStr(i), "))) (ret r", alStr(i), "))"),
		)
	}
}

func xaBeLeafStScaleCases() any {
	dagSrc := alCat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump b0))", xaBeLeafStAliasDagBlks(0, 150, ""), "))")
	dagFn := xaBeLeafStFn(dagSrc, "")
	dagAn := xaBeLeafIvAnalyze(dagFn, alPut(map[any]any{}, "x", xaBeLeafIvSeed("tagged-61-signed")))
	r6Src := "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (dead i64) (l.add w (i 8))) (= (c b1) (l.eq w (i 8))) (br c t0 b1)) (block t0 () (= (r0 val) (h.const (i 1))) (ret r0)) (block b1 () (ret x))))"
	r0 := xaBeLeafRwOfFn(xaBeLeafStFn(r6Src, ""), []any{alCons("x", "i64")}, "i64")
	r1 := xaBeLeafUbStep(r0, []any{1, alSym("r6"), "t0"})
	r2 := func() any { if alEq(r1, alSym("fail")) { return alSym("fail") }; return xaBeLeafUbStep(r1, []any{1, alSym("r10"), "dead"}) }()
	r3 := func() any { if alEq(r2, alSym("fail")) { return alSym("fail") }; return xaBeLeafUbStep(r2, []any{1, alSym("r6"), "b1"}) }()
	return []any{
		[]any{
			"iv-dependents-ck-301-lvalbits-dag-succeeds",
			((!(alEq(dagAn, alSym("fail")))) && mapp(dagAn)),
			true,
		},
		[]any{
			"r6-an-cached-after-inplace-r6",
			((!(alEq(r1, alSym("fail")))) && (!(alGet(r1, "r6-an") == nil))),
			true,
		},
		[]any{
			"r6-an-cleared-by-non-r6-step",
			((!(alEq(r2, alSym("fail")))) && (alGet(r2, "r6-an") == nil)),
			true,
		},
		[]any{
			"r6-after-non-r6-step-reproves",
			((!(alEq(r3, alSym("fail")))) && (!(alGet(r3, "r6-an") == nil))),
			true,
		},
	}
}

// Self-compare rf-map 'bot normalization (l.lt x x on [0, 1]) and R6 post-effect block rejection.
func xaBeLeafStR735Cases() any {
	scSrc := "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (y i64) (l.and w (i 1))) (= (c b1) (l.lt y y)) (br c bad ok)) (block bad () (ret x)) (block ok () (= (r val) (h.const (i 1))) (ret r))))"
	scFn := xaBeLeafStFn(scSrc, "")
	scAn := xaBeLeafIvAnalyze(scFn, alPut(map[any]any{}, "x", xaBeLeafIvSeed("tagged-61-signed")))
	scBi := func() any { if alEq(scAn, alSym("fail")) { return nil }; return xaBeLeafIvBrInfo(scAn, 0) }()
	r6Src := "(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects write) (caps ffi)) (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p)) (= (b i64) (l.shr wp (i 3))) (= (q ptr) (l.i64.to.ptr b) (cap ffi)) (l.store (type i32) q (i 0) wp) (ret x))))"
	r6Ref := xaBeLeafRwOfFn(xaBeLeafStFn(r6Src, ""), []any{alCons("p", "c-ptr"), alCons("x", "i64")}, "u32")
	return []any{
		[]any{"rf-map-same-key-bot-normalized", (pairp(scBi) && alEq(nth(1, scBi), alSym("bot"))), true},
		[]any{"rf-map-same-key-proves-false", (pairp(scBi) && alEq(nth(0, scBi), alSym("false"))), true},
		[]any{"r6-rejects-chk-bail-after-own-block-store", xaBeLeafRwR6(r6Ref, "entry"), alSym("fail")},
	}
}

// Wave 4E adversarial regression pins (R5u64a fake head / unchecked fast-arm / nc==4 side effect / maybe-rebox cm /
// non-deleted head l.select; R5s aliased mutable subtag-104 vector).
func xaBeLeafStW4eRtCases() any {
	md := xaBeLeafModDataPack(
		[]any{
			[]any{"bg_u64max", "bigint", alBigInt("18446744073709551615")},
			[]any{"bg_smin", "bigint", -9223372036854775808},
		},
	)
	pFa := alCat("(air-module m (data bg_u64max bigint 18446744073709551615) (data bg_smin bigint -9223372036854775808)", " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (ks val) (h.const (data bg_smin)))", "   (= (u val) (call.rt (sym rt_div2) ku n)) (= (xw i64) (l.val.bits x)) (= (xs i64) (l.sar xw (i 3)))", "   (= (xt i64) (l.and xs (i 7))) (= (xc b1) (l.eq xt (i 0))) (br xc fn cn))", "  (block fn () (= (k0 val) (h.const (i 0))) (jump jn k0))", "  (block cn () (attrs cold) (= (ad val) (call.rt (sym rt_add2) ks u)) (jump jn ad))", "  (block jn ((rv val)) (= (rw i64) (l.val.bits rv)) (= (rt i64) (l.and rw (i 7))) (= (rc b1) (l.eq rt (i 0))) (br rc cf cc))", "  (block cf () (= (fc b1) (l.lt rw (i 0))) (br fc r1 r0))", "  (block cc () (attrs cold) (= (z1 val) (h.const (i 0))) (= (cr val) (call.rt (sym rt_b_lt) rv z1))", "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))", "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))", "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))")
	pFc := alCat("(air-module m (data bg_u64max bigint 18446744073709551615)", " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))", "   (= (xw i64) (l.val.bits x)) (= (xs i64) (l.sar xw (i 3))) (= (xt i64) (l.and xs (i 7))) (= (xc b1) (l.eq xt (i 0))) (br xc cf cc))", "  (block cf () (= (fc b1) (l.eq xw (i 80))) (br fc r1 r0))", "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_lt) u n))", "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))", "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))", "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))")
	pRc := alCat("(air-module m (data bg_u64max bigint 18446744073709551615)", " (func f ((n val) (m val) (b val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (m val) (b val)) (= (nw i64) (l.val.bits n)) (= (mw i64) (l.val.bits m))", "   (= (bw i64) (l.val.bits b)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b0 bad))", "  (block b0 () (= (c1 b1) (l.gt mw (i 0))) (br c1 b0b bad))", "  (block b0b () (= (c2 b1) (l.ge bw (i 0))) (br c2 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u1 val) (call.rt (sym rt_div2) ku n)) (jump b2))", "  (block b2 () (= (u2 val) (call.rt (sym rt_div2) ku m)) (= (uw i64) (l.val.bits u1)) (= (orw i64) (l.or uw bw))", "   (= (tg i64) (l.and orw (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))", "  (block cf () (= (fc b1) (l.lt uw bw)) (br fc (jn u1) (jn u2)))", "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_lt) u1 b)) (= (cw i64) (l.val.bits cr))", "   (= (cc0 b1) (l.ne cw (i 7))) (br cc0 (jn u1) (jn u2)))", "  (block jn ((c val)) (= (cw2 i64) (l.val.bits c)) (= (orw2 i64) (l.or cw2 bw)) (= (tg2 i64) (l.and orw2 (i 7)))", "   (= (tc2 b1) (l.eq tg2 (i 0))) (br tc2 cf2 cc2))", "  (block cf2 () (= (fc2 b1) (l.lt cw2 bw)) (br fc2 r1 r0))", "  (block cc2 () (attrs cold) (= (cr2 val) (call.rt (sym rt_b_lt) c b)) (= (cw3 i64) (l.val.bits cr2))", "   (= (cc20 b1) (l.ne cw3 (i 7))) (br cc20 r1 r0))", "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))", "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))")
	pHs := alCat("(air-module m (data bg_u64max bigint 18446744073709551615)", " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))", "   (= (s val) (l.select c0 u x)) (ret s))", "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))")
	pVm := alCat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val)) (= (p ptr) (l.alloc (i 32) (i 8296))) (l.store (type i64) p (i 8) (i 2))", "  (l.store (type val) p (i 16) x) (l.store (type val) p (i 24) x) (= (b val) (l.tag p (i 5))) (jump b1 b))", " (block b1 ((al val)) (= (k99 val) (h.const (i 99))) (l.store (type val) al (i 11) k99)", "  (= (v val) (l.load (type val) b (i 11))) (ret v))))")
	pNc4 := alCat("(air-module m (data bg_u64max bigint 18446744073709551615)", " (func f ((n val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (x val)) (= (nw i64) (l.val.bits n)) (= (c0 b1) (l.gt nw (i 0))) (br c0 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))", "   (= (uw i64) (l.val.bits u)) (= (ow i64) (l.or uw nw)) (= (tg i64) (l.and ow (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))", "  (block cf () (= (fc b1) (l.lt uw nw)) (br fc r1 r0))", "  (block cc () (attrs cold) (= (sd val) (call.rt (sym rt_b_println) x)) (= (cr val) (call.rt (sym rt_b_lt) u n))", "   (= (cw i64) (l.val.bits cr)) (= (cc0 b1) (l.ne cw (i 7))) (br cc0 r1 r0))", "  (block r1 () (= (v1 val) (h.const (i 1))) (ret v1)) (block r0 () (= (v0 val) (h.const (i 0))) (ret v0))", "  (block bad () (= (vb val) (h.const (i -1))) (ret vb))))")
	pGe := alCat("(air-module m (data bg_u64max bigint 18446744073709551615)", " (func f ((n val) (b val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((n val) (b val)) (= (nw i64) (l.val.bits n)) (= (bw i64) (l.val.bits b))", "   (= (c0 b1) (l.gt nw (i 0))) (br c0 b0 bad))", "  (block b0 () (= (c1 b1) (l.ge bw (i 0))) (br c1 b1 bad))", "  (block b1 () (= (ku val) (h.const (data bg_u64max))) (= (u val) (call.rt (sym rt_div2) ku n))", "   (= (uw i64) (l.val.bits u)) (= (ow i64) (l.or uw bw)) (= (tg i64) (l.and ow (i 7))) (= (tc b1) (l.eq tg (i 0))) (br tc cf cc))", "  (block cf () (= (fc b1) (l.ge uw bw)) (br fc (jn u) (jn b)))", "  (block cc () (attrs cold) (= (cr val) (call.rt (sym rt_b_ge) u b)) (= (cw i64) (l.val.bits cr))", "   (= (cc0 b1) (l.ne cw (i 7))) (br cc0 (jn u) (jn b)))", "  (block jn ((rv val)) (ret rv)) (block bad () (= (vb val) (h.const (i -1))) (ret vb))))")
	return []any{
		[]any{
			"w4e-rt-r5u64a-fake-head-arith-declines",
			xaBeLeafRwR5u64a(
				xaBeLeafRwOfFnEx(
					xaBeLeafStFn(pFa, ""),
					[]any{alCons("n", "int"), alCons("x", "int")},
					"i64",
					xaBeLeafMdBigs(md),
				),
			),
			alSym("fail"),
		},
		[]any{
			"w4e-rt-r5u64a-fake-head-cmp-declines",
			xaBeLeafRwR5u64a(
				xaBeLeafRwOfFnEx(
					xaBeLeafStFn(pFc, ""),
					[]any{alCons("n", "int"), alCons("x", "int")},
					"i64",
					xaBeLeafMdBigs(md),
				),
			),
			alSym("fail"),
		},
		[]any{
			"w4e-rt-r5u64a-cmp-nc4-sideeff-declines",
			xaBeLeafRwR5u64a(
				xaBeLeafRwOfFnEx(
					xaBeLeafStFn(pNc4, ""),
					[]any{alCons("n", "int"), alCons("x", "int")},
					"i64",
					xaBeLeafMdBigs(md),
				),
			),
			alSym("fail"),
		},
		[]any{
			"w4e-rt-r5u64a-cmp-nonrebox-arm-escape-declines",
			xaBeLeafRwR5u64a(
				xaBeLeafRwOfFnEx(
					xaBeLeafStFn(pGe, ""),
					[]any{alCons("n", "int"), alCons("b", "int")},
					"i64",
					xaBeLeafMdBigs(md),
				),
			),
			alSym("fail"),
		},
		[]any{
			"w4e-rt-r5u64a-rebox-cm-param-accepts-clean",
			pairp(
				xaBeLeafUnifyData(
					xaBeLeafStFn(pRc, ""),
					[]any{alCons("n", "int"), alCons("m", "int"), alCons("b", "int")},
					"i64",
					md,
				),
			),
			true,
		},
		[]any{
			"w4e-rt-r5u64a-head-select-escape-declines",
			xaBeLeafRwR5u64a(
				xaBeLeafRwOfFnEx(
					xaBeLeafStFn(pHs, ""),
					[]any{alCons("n", "int"), alCons("x", "int")},
					"i64",
					xaBeLeafMdBigs(md),
				),
			),
			alSym("fail"),
		},
		[]any{
			"w4e-rt-r5s-aliased-vec-mut-declines",
			xaBeLeafRwR5s(
				xaBeLeafRwOfFnEx(xaBeLeafStFn(pVm, ""), []any{alCons("x", "int")}, "i64", map[any]any{}),
				"p",
			),
			alSym("fail"),
		},
	}
}

// Round-2 rewrite / replay / admission cases.
func xaBeLeafStR2RwCases() any {
	p4 := xaBeLeafStUnify(xaBeLeafStP4Src(), []any{alCons("p", "c-ptr"), alCons("o", "i32")}, "int")
	p4c := xaBeLeafStUnify(xaBeLeafStP4cSrc(), []any{alCons("p", "c-ptr"), alCons("o", "i32")}, "int")
	xadd := xaBeLeafStUnify(
		xaBeLeafStEffSrc(nth(2, alHead(xaBeLeafStEffInsts()))),
		[]any{alCons("p", "c-ptr")},
		"i64",
	)
	return xaAppendFast(
		[]any{
			[]any{
				"r2-p4-dominating-sum-guard-r3",
				(pairp(p4) && (!(member("r3", xaBeLeafStRules(nth(2, p4))) == nil))),
				true,
			},
			[]any{"r2-p4c-sibling-sum-declines", p4c, nil},
			[]any{"r2-live-unused-xadd-declines", xadd, nil},
			[]any{
				"r2-effects-ok-identity",
				func() any {
					f := xaBeLeafStFn(xaBeLeafStEffSrc(nth(2, alHead(xaBeLeafStEffInsts()))), "")
					return xaBeLeafUbEffectsOkP(f, f, nil)
				}(),
				true,
			},
			[]any{"r2-pure-op-whitelist-l-add", xaBeLeafRwPureOpP("l.add"), true},
			[]any{"r2-unknown-op-effectful", xaBeLeafRwEffectOpP("l.future.op"), true},
			[]any{"r2-fp-op-effectful", xaBeLeafRwEffectOpP("l.fadd"), true},
		},
		xaAppendFast(
			xaBeLeafStEffCases(xaBeLeafStEffInsts(), nil),
			xaAppendFast(
				xaBeLeafStR8Cases(),
				xaAppendFast(
					xaBeLeafStSizeCases(),
					xaAppendFast(
						xaBeLeafStScaleCases(),
						xaAppendFast(xaBeLeafStR735Cases(), xaBeLeafStW4eRtCases()),
					),
				),
			),
		),
	)
}

// All Part A and Part B self-tests: "OK <n>" or raises.
func xaBeLeafSelftestAll() any {
	a := xaBeLeafIvSelftest()
	b := xaBeLeafUnifySelftest()
	c := xaBeLeafReplaySelftest()
	d := xaBeLeafVerifySelftest()
	e := xaBeLeafBackendSelftest()
	f := xaBeLeafPartcSelftest()
	return alCat("OK iv=", a, " unify=", b, " replay=", c, " verify=", d, " backend=", e, " partc=", f)
}

