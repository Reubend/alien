// [Alien pure view (go) | 22 fns, 0 structs | 5 effectful]
// effects: sys-exec=6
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
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}

// Helper that parses `src` via canonical try-parse-lisp and runs Typed Alien-S analysis + emission.
func xalAsTranslateStr(src string, cfg map[string]any) XalRespair {
	pr := tryParseLisp(src)
	if (!(alEq(alAt(pr, 0), alSym("ok")))) {
		return alCons(nil, alCat("parse error: ", alStr(alAt(pr, 1))))
	} else {
		return xalLetOk(
			(amod(xalAsAnalyzeModule(alAt(pr, 1), cfg)))(),
			alCons(true, xalAsEmitModule(amod, cfg)),
		)
	}
}

// Helper that verifies every `(src cfg expected-substr)` case in a negative list fails closed.
// local
func xalAsCheckNegCases(cases [][]any, idx int64) XalRespair {
	if (cases == nil) {
		return alCons(true, idx)
	} else {
		c := alHead(cases)
		src := nth(0, c)
		cfg := nth(1, c)
		want := nth(2, c)
		r := xalAsTranslateStr(src, cfg)
		if alTruthy(alHead(r)) {
			return alCons(nil, alCat("case ", alStr(idx), " unexpectedly succeeded: ", src))
		} else if ((alLen(want) > 0) && (!(alTruthy(xalStrContainsP(alTail(r), want))))) {
			return alCons(nil, alCat("case ", alStr(idx), " wrong error '", alTail(r), "' (expected '", want, "')"))
		} else {
			return xalAsCheckNegCases(alTail(cases), alWrap((idx + 1)))
		}
	}
}

// Builds negative validation cases part 1: syntax, ABI, DAG, aliasing, ISR, name collisions, keywords, L4 dead-leaf.
// local
func xalAsNegMatrixA() [][]any {
	d := map[any]any{}
	st := alPut(map[any]any{}, "standalone-leaves", true)
	rk := alPut(map[any]any{}, "roots", []any{"keep"})
	return []any{
		[]any{"(def rt_bad ((x i64)) -> i64 (return x))", d, "reserved leaf name"},
		[]any{"(def main () -> i64 (return 0))", d, "reserved leaf name"},
		[]any{"(def xa_bad () -> i64 (return 0))", d, "reserved leaf name"},
		[]any{
			"(def foo-bar () -> i64 (return 1)) (def foo_bar () -> i64 (return 2))",
			d,
			"emitted Lean definition collision",
		},
		[]any{"(def end () -> i64 (return 0))", d, "Lean keyword"},
		[]any{"(def none () -> i64 (return 0))", d, "Lean keyword"},
		[]any{"(def match () -> i64 (return 0))", d, "Lean keyword"},
		[]any{"(def oracle () -> i64 (return 0))", d, "AlienSModel prelude symbol"},
		[]any{"(def io () -> i64 (return 0))", d, "AlienSModel prelude symbol"},
		[]any{"(def fuel () -> i64 (return 0))", d, "collides with"},
		[]any{
			"(def too_many ((a i64) (b i64) (c i64) (d i64) (e i64) (f i64) (g i64)) -> i64 (return a))",
			d,
			"6 flattened ABI",
		},
		[]any{
			"(def too_many_sl ((a (slice u8)) (b (slice u8)) (c (slice u8)) (d i64)) -> i64 (return d))",
			d,
			"6 flattened ABI",
		},
		[]any{
			"(struct-layout S (a u8)) (def f () -> i64 (return (sizeof S)))",
			st,
			"not allowed in --standalone-leaves",
		},
		[]any{
			"(def a () -> i64 (return 1)) (def b () -> i64 (return (call-leaf a)))",
			st,
			"not allowed in --standalone-leaves",
		},
		[]any{"(def a () -> i64 (return (call-leaf a)))", d, "recursive call-leaf cycle"},
		[]any{
			"(def a () -> i64 (return (call-leaf b))) (def b () -> i64 (return (call-leaf a)))",
			d,
			"recursive call-leaf cycle",
		},
		[]any{
			"(def cal ((a (slice u8 mut)) (b (slice u8 mut))) -> i64 (put! a 0 1) (put! b 0 2) (return 0)) (def top ((s (slice u8 mut))) -> i64 (return (call-leaf cal s s)))",
			d,
			"same slice twice",
		},
		[]any{
			"(def cal ((a (slice u8 mut)) (b (slice u8))) -> i64 (put! a 0 1) (return (at b 0))) (def top ((s (slice u8 mut))) -> i64 (return (call-leaf cal s s)))",
			d,
			"same slice twice",
		},
		[]any{
			"(def cal ((a (slice u8 mut))) -> i64 (put! a 0 1) (return 0)) (def top ((s (slice u8))) -> i64 (return (call-leaf cal s)))",
			d,
			"(slice u8 mut)",
		},
		[]any{"(def f ((x i64)) -> i64 (attrs isr) (return (popcnt x)))", d, "popcnt is not ISR-safe"},
		[]any{
			"(def norm () -> i64 (return 1)) (def irq () -> i64 (attrs isr) (return (call-leaf norm)))",
			d,
			"ISR leaf cannot call non-ISR",
		},
		[]any{"(def fall ((x i64)) -> i64 (if (= x 0) (return 1)))", d, "missing return"},
		[]any{"(def wfall ((x i64)) -> i64 (while (< x 10) (return 1)))", d, "missing return"},
		[]any{
			"(def keep () -> i64 (return 1)) (def dead_bad ((x i64)) -> i64 (if (= x 0) (return 1)))",
			rk,
			"missing return",
		},
		[]any{"(def f () -> i64 (break) (return 0))", d, "break outside while"},
		[]any{
			"(def f ((s (slice u8))) -> i64 (return (at-unchecked s 0)))",
			d,
			"at-unchecked fails closed",
		},
		[]any{"(def f ((s (slice u8))) -> i64 (put! s 0 1) (return 0))", d, "(slice u8 mut)"},
		[]any{
			"(def f ((x i64)) -> i64 (let ((a i64 1) (a i64 2)) (return a)))",
			d,
			"duplicate let binding",
		},
		[]any{
			"(def f ((x i64)) -> i64 (let ((a i64 1) . 2) (return a)))",
			d,
			"unsupported statement let",
		},
		[]any{
			"(def f ((x i64)) -> i64 (let* ((a i64 1) . 2) (return a)))",
			d,
			"unsupported statement let*",
		},
		[]any{"(def f ((x i64)) -> i64 (let 123 (return x)))", d, "unsupported statement let"},
		[]any{"(def f ((x i64)) -> i64 (return 1.5))", d, "f64"},
	}
}

// Builds negative validation cases part 2: mixed RAM+MMIO slices (direct & transitive, incl. at-unchecked) and ISA/sysreg gating.
// local
func xalAsNegMatrixB() [][]any {
	d := map[any]any{}
	u := alPut(map[any]any{}, "model-unchecked", true)
	a64 := alPut(map[any]any{}, "isa-oracle", "aarch64")
	x64 := alPut(map[any]any{}, "isa-oracle", "x86-64")
	ram := alPut(map[any]any{}, "mmio-model", "ram")
	return []any{
		[]any{
			"(def f ((s (slice u8))) -> i64 (return (+ (at s 0) (mmio-load-u32 s 0))))",
			d,
			"both RAM and MMIO",
		},
		[]any{
			"(def f ((s (slice u8))) -> i64 (return (+ (at-unchecked s 0) (mmio-load-u32 s 0))))",
			u,
			"both RAM and MMIO",
		},
		[]any{
			"(def r ((s (slice u8))) -> i64 (return (at s 0))) (def m ((s (slice u8))) -> i64 (return (mmio-load-u32 s 0))) (def both ((s (slice u8))) -> i64 (return (+ (call-leaf r s) (call-leaf m s))))",
			d,
			"both RAM and MMIO",
		},
		[]any{
			"(def f ((s (slice u8))) -> i64 (return (+ (at s 0) (mmio-load-u32 s 0))))",
			ram,
			"both RAM and MMIO",
		},
		[]any{"(def f () -> i64 (return (x64-rdtsc)))", d, "requires --isa-oracle"},
		[]any{"(def f () -> i64 (return (a64-mrs MPIDR_EL1)))", d, "requires --isa-oracle"},
		[]any{"(def f () -> i64 (return (x64-rdtsc)))", a64, "does not match --isa-oracle"},
		[]any{"(def f () -> i64 (a64-isb) (return 0))", x64, "does not match --isa-oracle"},
		[]any{"(def f () -> i64 (x64-hlt) (return 0))", x64, "excluded in v1"},
		[]any{"(def f () -> i64 (a64-wfi) (return 0))", a64, "excluded in v1"},
		[]any{"(def f ((a i64)) -> i64 (a64-dc-ivac a) (return 0))", a64, "excluded in v1"},
		[]any{
			"(def f () -> i64 (let-mv ((r0 i64) (r1 i64) (r2 i64) (r3 i64)) (a64-hvc0 0 0 0 0) (return r0)))",
			a64,
			"excluded in v1",
		},
		[]any{
			"(def f () -> i64 (let-mv ((r0 i64) (r1 i64) (r2 i64) (r3 i64)) (a64-smc0 0 0 0 0) (return r0)))",
			a64,
			"excluded in v1",
		},
		[]any{"(def f () -> i64 (return (a64-mrs UNKNOWN_REG)))", a64, "disallowed or unknown"},
		[]any{"(def f () -> i64 (return (a64-mrs ICC_EOIR1_EL1)))", a64, "cannot read write-only"},
		[]any{"(def f () -> i64 (a64-msr! MPIDR_EL1 0) (return 0))", a64, "cannot write read-only"},
	}
}

// Builds a depth-`n` quoted-def append chain `(def d0 () (append (d1))) ...` to test strict depth < 16.
// local
func xalAsMkDepthChain(i int64, n int64, acc []string) string {
	if (i == n) {
		return bytesConcat(reverse(alCons(alCat("(def d", alStr(n), " () '((def ok () -> i64 (return 0))))"), acc)))
	} else {
		return xalAsMkDepthChain(
			alWrap((i + 1)),
			n,
			alCons(alCat("(def d", alStr(i), " () (append (d", alStr(alWrap((i + 1))), "))) "), acc),
		)
	}
}

// Builds a 13-level doubling diamond `(append (b_{i+1}) (b_{i+1}))` yielding 8192 forms (> 4096 cap) to test blowup protection.
// local
func xalAsMkDiamond(i int64, n int64, acc []string) string {
	if (i == n) {
		return bytesConcat(reverse(alCons(alCat("(def b", alStr(n), " () '((def ok () -> i64 (return 0))))"), acc)))
	} else {
		nx := alStr(alWrap((i + 1)))
		return xalAsMkDiamond(
			alWrap((i + 1)),
			n,
			alCons(alCat("(def b", alStr(i), " () (append (b", nx, ") (b", nx, "))) "), acc),
		)
	}
}

// Tests closed syntactic `--quoted-def` shapes: quote, append, standalone-leaves, cycles, depth >= 16, >4096 diamond blowup.
// local
func xalAsStQuotedDefs() XalRespair {
	goodSrc := "(def a () '((def fa () -> i64 (return 1)))) (def b () '((def fb () -> i64 (return 2)))) (def ab () (append (a) (b)))"
	ext1 := xalAsExtractQuotedDefs(alAt(tryParseLisp(goodSrc), 1), []any{"ab"}, nil)
	stSrc := "(def rt1 () (xa-air-rt-s-expand '(def rt_ok () -> i64 (return 7))))"
	pr2 := tryParseLisp(stSrc)
	extStBad := xalAsExtractQuotedDefs(alAt(pr2, 1), []any{"rt1"}, nil)
	extStOk := xalAsExtractQuotedDefs(alAt(pr2, 1), []any{"rt1"}, true)
	cycSrc := "(def c1 () (append (c2))) (def c2 () (append (c1)))"
	extCyc := xalAsExtractQuotedDefs(alAt(tryParseLisp(cycSrc), 1), []any{"c1"}, nil)
	dynSrc := "(def d1 () (list 1 2))"
	extDyn := xalAsExtractQuotedDefs(alAt(tryParseLisp(dynSrc), 1), []any{"d1"}, nil)
	dupSrc := "(def x () '()) (def x () '())"
	extDup := xalAsExtractQuotedDefs(alAt(tryParseLisp(dupSrc), 1), []any{"x"}, nil)
	argSrc := "(def g (x) '())"
	extArg := xalAsExtractQuotedDefs(alAt(tryParseLisp(argSrc), 1), []any{"g"}, nil)
	extD16 := xalAsExtractQuotedDefs(alAt(tryParseLisp(xalAsMkDepthChain(0, 16, nil)), 1), []any{"d0"}, nil)
	extDia := xalAsExtractQuotedDefs(alAt(tryParseLisp(xalAsMkDiamond(0, 13, nil)), 1), []any{"b0"}, nil)
	if ((alHead(ext1) == nil) || (!(xalProperListLen(alTail(ext1)) == 2))) {
		return alCons(nil, "quoted-def append extraction failed")
	} else if alTruthy(alHead(extStBad)) {
		return alCons(nil, "xa-air-rt-s-expand should fail without --standalone-leaves")
	} else if ((alHead(extStOk) == nil) || (!(xalProperListLen(alTail(extStOk)) == 1))) {
		return alCons(nil, "xa-air-rt-s-expand should succeed with --standalone-leaves")
	} else if (alTruthy(alHead(extCyc)) || (!(alTruthy(xalStrContainsP(alTail(extCyc), "cycle"))))) {
		return alCons(nil, "quoted-def cycle was not rejected")
	} else if alTruthy(alHead(extDyn)) {
		return alCons(nil, "dynamic quoted-def body was not rejected")
	} else if alTruthy(alHead(extDup)) {
		return alCons(nil, "duplicate quoted-def name was not rejected")
	} else if alTruthy(alHead(extArg)) {
		return alCons(nil, "non-zero-arity quoted-def was not rejected")
	} else if (alTruthy(alHead(extD16)) || (!(alTruthy(xalStrContainsP(alTail(extD16), "depth"))))) {
		return alCons(nil, "quoted-def depth 16 was not rejected")
	} else if (alTruthy(alHead(extDia)) || (!(alTruthy(xalStrContainsP(alTail(extDia), "4096"))))) {
		return alCons(nil, "quoted-def >4096 diamond blowup was not rejected")
	} else {
		return alCons(true, "9 quoted-def checks ok (incl. depth=16 & 4096 diamond cap)")
	}
}

// Trims leading and trailing ASCII spaces/CR/tabs from a string slice.
// local
func xalAsTrimSpaces(s string) string {
	n := alLen(s)
	lo := xalAsSkipWsL(s, 0, n)
	hi := xalAsSkipWsR(s, lo, n)
	return alSub(s, lo, hi)
}

// Finds the first non-whitespace index in `s` starting at `i`.
// local
func xalAsSkipWsL(s string, i int64, n int64) int64 {
	if ((i >= n) || (!((alAt(s, i) == 32) || (alAt(s, i) == 9) || (alAt(s, i) == 13)))) {
		return i
	} else {
		return xalAsSkipWsL(s, alWrap((i + 1)), n)
	}
}

// Finds one past the last non-whitespace index in `s[lo..hi)`.
// local
func xalAsSkipWsR(s string, lo int64, hi int64) int64 {
	if ((hi <= lo) ||
		(!((alAt(s, alWrap((hi - 1))) == 32) ||
			(alAt(s, alWrap((hi - 1))) == 9) ||
			(alAt(s, alWrap((hi - 1))) == 13)))) {
		return hi
	} else {
		return xalAsSkipWsR(s, lo, alWrap((hi - 1)))
	}
}

// Checks that every comma-separated axiom token inside `[...]` is strictly in `{propext, Classical.choice, Quot.sound}`.
// local
func xalAsCheckAxList(toks []string) bool {
	if (toks == nil) {
		return true
	} else {
		ax := xalAsTrimSpaces(alHead(toks))
		if (alEqual(ax, "propext") || alEqual(ax, "Classical.choice") || alEqual(ax, "Quot.sound")) {
			return xalAsCheckAxList(alTail(toks))
		} else {
			panic("non-exhaustive")
		}
	}
}

// Splits string `s` at byte `sep` into a list of substrings.
// local
func xalAsSplitByte(s string, sep int64, i int64, start int64, acc []string) []string {
	if (i >= alLen(s)) {
		return reverse(alCons(alSub(s, start, alLen(s)), acc))
	} else if (alAt(s, i) == sep) {
		return xalAsSplitByte(s, sep, alWrap((i + 1)), alWrap((i + 1)), alCons(alSub(s, start, i), acc))
	} else {
		return xalAsSplitByte(s, sep, alWrap((i + 1)), start, acc)
	}
}

// Audits every non-empty `#print axioms` output line, rejecting any unexpected axiom or non-axiom output.
// local
func xalAsAuditAxLines(lines []string, cnt int64) int64 {
	if (lines == nil) {
		return cnt
	} else {
		ln := xalAsTrimSpaces(alHead(lines))
		if (alLen(ln) == 0) {
			return xalAsAuditAxLines(alTail(lines), cnt)
		} else if alTruthy(xalStrContainsP(ln, " does not depend on any axioms")) {
			return xalAsAuditAxLines(alTail(lines), alWrap((cnt + 1)))
		} else if alTruthy(xalStrContainsP(ln, " depends on axioms: [")) {
			lb := bytesFindByte(ln, 0, 91)
			rb := bytesFindByte(ln, 0, 93)
			if ((lb < 0) || (rb <= lb) || (!(alWrap((rb + 1)) == alLen(ln)))) {
				return -1
			} else {
				inner := alSub(ln, alWrap((lb + 1)), rb)
				toks := xalAsSplitByte(inner, 44, 0, 0, nil)
				if alTruthy(xalAsCheckAxList(toks)) {
					return xalAsAuditAxLines(alTail(lines), alWrap((cnt + 1)))
				} else {
					return -1
				}
			}
		} else {
			return -1
		}
	}
}

// Strictly verifies Lean `#print axioms` output: empty stderr, >= `min-reports` reports, only standard Lean 4 axioms.
func xalAsAxiomsStrictP(out string, err string, minReports int64) bool {
	if ((alLen(err) > 0) || alTruthy(xalStrContainsP(out, "sorry"))) {
		return nil
	} else {
		cnt := xalAsAuditAxLines(xalAsSplitByte(out, 10, 0, 0, nil), 0)
		return (cnt >= minReports)
	}
}

// Tests fence-only signatures across trace/ram/ram+isa, region-neutral `len`, `--roots`, L7 module names, and strict axiom audit.
// local
func xalAsStModesAndNeutral() XalRespair {
	fsrc := "(def fence_only () -> i64 (fence-seq) (return 0))"
	rTr := xalAsTranslateStr(fsrc, alPut(map[any]any{}, "mmio-model", "trace"))
	rRm := xalAsTranslateStr(fsrc, alPut(map[any]any{}, "mmio-model", "ram"))
	rRi := xalAsTranslateStr(
		fsrc,
		alPut(alPut(map[any]any{}, "mmio-model", "ram"), "isa-oracle", "aarch64"),
	)
	nsrc := alCat("(def slen ((s (slice u8))) -> i64 (return (len s)))\n", "(def both_ok ((r (slice u8)) (m (slice u8))) -> i64\n", "  (let* ((a i64 (+ (call-leaf slen r) (at r 0)))\n", "         (b i64 (+ (call-leaf slen m) (mmio-load-u32 m 0))))\n", "    (return (+ a b))))")
	rNeu := xalAsTranslateStr(nsrc, alPut(map[any]any{}, "mmio-model", "trace"))
	usrc := "(def u ((s (slice u8))) -> i64 (return (at-unchecked s 0)))"
	rU := xalAsTranslateStr(usrc, alPut(map[any]any{}, "model-unchecked", true))
	rsrc := alCat("(struct-layout Used (x u64)) (struct-layout Unused (y u64))\n", "(def dead () -> i64 (return (sizeof Unused)))\n", "(def keep () -> i64 (return (sizeof Used)))")
	rSh := xalAsTranslateStr(rsrc, alPut(map[any]any{}, "roots", []any{"keep"}))
	modOk := alAnd(
		xalAsValidLeanModP("Foo.Bar"),
		func() any {
			return alAnd(
				(!alTruthy(xalAsValidLeanModP("Foo.end"))),
				func() any {
					return alAnd(
						xalAsValidLeanSegP("AlienSModel"),
						func() any {
							return ((!alTruthy(xalAsValidLeanSegP("Foo.Bar"))) && (!alTruthy(xalAsValidLeanSegP("end"))))
						},
					)
				},
			)
		},
	)
	axOk := alAnd(
		xalAsAxiomsStrictP(
			"'t1' depends on axioms: [propext, Quot.sound]\n't2' does not depend on any axioms\n",
			"",
			2,
		),
		func() any {
			return ((!(alTruthy(xalAsAxiomsStrictP("'t1' depends on axioms: [propext, Lean.ofReduceBool]\n", "", 1)))) &&
				(!(alTruthy(xalAsAxiomsStrictP("'t1' depends on axioms: [myCustomAx]\n", "", 1)))))
		},
	)
	if ((alHead(rTr) == nil) ||
		(!(alTruthy(xalStrContainsP(alAt(alTail(rTr), 0), "def fence_only {σ : Type}"))))) {
		return alCons(nil, "fence_only trace mode should thread IoEnv")
	} else if ((alHead(rRm) == nil) ||
		alTruthy(xalStrContainsP(alAt(alTail(rRm), 0), "def fence_only {σ : Type}")) ||
		(!(alTruthy(xalStrContainsP(alAt(alTail(rRm), 0), "def fence_only : SRes Word (Unit)"))))) {
		return alCons(nil, "fence_only ram mode should be pure Unit without IoEnv")
	} else if ((alHead(rRi) == nil) ||
		(!(alTruthy(xalStrContainsP(alAt(alTail(rRi), 0), "def fence_only {σ : Type}"))))) {
		return alCons(nil, "fence_only ram+isa mode should thread IoEnv")
	} else if (alHead(rNeu) == nil) {
		return alCons(nil, alCat("region-neutral len helper failed: ", alTail(rNeu)))
	} else if ((alHead(rU) == nil) ||
		(!(alTruthy(xalStrContainsP(alAt(alTail(rU), 0), "PROVENANCE: --model-unchecked-as-checked"))))) {
		return alCons(nil, "at-unchecked provenance comment missing")
	} else if ((alHead(rSh) == nil) ||
		alTruthy(xalStrContainsP(alAt(alTail(rSh), 0), "def dead")) ||
		alTruthy(xalStrContainsP(alAt(alTail(rSh), 0), "unused_sizeof")) ||
		(!(alTruthy(xalStrContainsP(alAt(alTail(rSh), 0), "used_sizeof"))))) {
		return alCons(nil, "--roots dependency shaking failed")
	} else if (!alTruthy(modOk)) {
		return alCons(nil, "L7 Lean module/prelude-module keyword or dotted validation failed")
	} else if (!alTruthy(axOk)) {
		return alCons(nil, "strict #print axioms allowlist parser failed")
	} else {
		return alCons(true, "fence trace/ram/ram+isa, neutral len, provenance, --roots, L7 mod, strict axioms ok")
	}
}

// Alien-S source program covering structs, mut->ro, callee-trap wb, CAS spinlock, short-circuit, MMIO+ISA, and variable-capture immunity.
// local
func xalAsLiveKernelSrc() string {
	return alCat("(struct-layout MyRec (a u8) (b u16) (c u32) (d u64))\n", "(struct-layout :packed MyPRec (a u8) (b u16))\n", "(def slen ((s (slice u8))) -> i64 (return (len s)))\n", "(def bump ((s (slice u8 mut))) -> i64 (put! s 0 (+ (at s 0) 1)) (return (at s 0)))\n", "(def read0 ((s (slice u8))) -> i64 (return (at s 0)))\n", "(def mut_to_ro ((w (slice u8 mut))) -> i64\n", "  (let ((v1 i64 (call-leaf bump w)))\n", "    (return (+ v1 (call-leaf read0 w)))))\n", "(def trap_after_write ((a (slice u8 mut))) -> i64\n", "  (put! a 0 99)\n", "  (return (at a 999)))\n", "(def caller_trap_wb ((a (slice u8 mut)) (b (slice u8 mut))) -> i64\n", "  (put! b 0 77)\n", "  (return (call-leaf trap_after_write a)))\n", "(def spin_lock ((lock (slice u8 mut))) -> i64 (attrs isr)\n", "  (let ((spins i64 0))\n", "    (while (!= (atomic-cas-u64! lock 0 0 1) 0)\n", "      (set! spins (+ spins 1)))\n", "    (return (+ spins (popcnt-swar 255)))))\n", "(def sc_and ((a (slice u8 mut))) -> i64\n", "  (if (and (= (atomic-xadd-u64! a 0 5) 999) (= (atomic-xadd-u64! a 0 100) 0))\n", "    (return 1)\n", "    (return 0)))\n", "(def shadow_let ((x i64)) -> i64\n", "  (let ((x i64 10) (y i64 x))\n", "    (let ((x i64 20))\n", "      (set! x 30))\n", "    (return (+ x y))))\n", "(def cap_x1 ((x i64) (x_1 i64)) -> i64\n", "  (let ((y i64 x_1))\n", "    (set! x (+ x 1))\n", "    (return (+ x_1 y))))\n", "(def cap_dash ((a-b i64) (a_b i64)) -> i64\n", "  (return (+ (* a-b 10) a_b)))\n", "(def cap_resv ((oracle i64) (p_oracle i64) (_x i64) (p_x i64) (none i64) (some i64)) -> i64\n", "  (return (+ (+ (+ oracle p_oracle) (+ _x p_x)) (+ none some))))\n", "(def cap_bitvec ((|BitVec| i64) (|Nat| i64) (io i64) (fuel i64)) -> i64\n", "  (while (> fuel 0)\n", "    (set! fuel (- fuel 1))\n", "    (set! io (+ io 1)))\n", "  (return (+ (+ |BitVec| |Nat|) io)))\n", "(def le_struct ((buf (slice u8 mut))) -> i64\n", "  (field-put! MyRec b buf 0 513)\n", "  (return (+ (field-get MyRec b buf 0) (+ (sizeof MyRec) (sizeof MyPRec)))))\n", "(def mixed_mmio_isa ((regs (slice u8 mut)) (ram (slice u8))) -> i64\n", "  (let* ((n1 i64 (call-leaf slen regs))\n", "         (n2 i64 (call-leaf slen ram))\n", "         (m0 i64 (mmio-load-u32 regs 0))\n", "         (sr i64 (a64-mrs mpidr_el1)))\n", "    (a64-isb)\n", "    (mmio-put-u32! regs 4 (bit-or m0 (bit-and sr 255)))\n", "    (return (+ n1 n2))))\n")
}

// Lean 4 kernel theorems verifying operational semantics and variable-capture immunity of the extracted suite.
// local
func xalAsLiveKernelChecks() string {
	return alCat("\nopen AlienSModel\n", "private def mkSlice (b l : Word) (f : Nat → UInt8) : Slice := { base := b, len := l, data := f }\n", "private def zSlice (b l : Word) : Slice := mkSlice b l (fun _ => 0)\n", "theorem st_mut_to_ro :\n", "    (match AlienSSelfTest.mut_to_ro (mkSlice 0#64 4#64 (fun i => if i == 0 then 10 else 0)) with\n", "    | SRes.ok v s' => v == 22#64 && s'.data 0 == 11\n", "    | _ => false) = true := rfl\n", "theorem st_callee_trap_wb :\n", "    (match AlienSSelfTest.caller_trap_wb (zSlice 0#64 4#64) (zSlice 64#64 4#64) with\n", "    | SRes.trap (a', b') => a'.data 0 == 99 && b'.data 0 == 77\n", "    | _ => false) = true := rfl\n", "theorem st_spin_lock_cas :\n", "    (match AlienSSelfTest.spin_lock_loop_0 2 0#64 (zSlice 0#64 8#64) with\n", "    | SRes.ok (Flow.next sp) s' => sp == 0#64 && s'.data 0 == 1\n", "    | _ => false) = true := rfl\n", "theorem st_align_trap_1_7 :\n", "    (match Slice.atomicLoadAcq (zSlice 1#64 16#64) 7#64 with\n", "    | none => true\n", "    | some _ => false) = true := rfl\n", "theorem st_sc_and_lhs_mut :\n", "    (match AlienSSelfTest.sc_and (zSlice 0#64 8#64) with\n", "    | SRes.ok v s' => v == 0#64 && s'.data 0 == 5\n", "    | _ => false) = true := rfl\n", "theorem st_shadow_let :\n", "    (match AlienSSelfTest.shadow_let 7#64 with\n", "    | SRes.ok v () => v == 17#64\n", "    | _ => false) = true := rfl\n", "theorem st_cap_x1 :\n", "    (match AlienSSelfTest.cap_x1 5#64 7#64 with\n", "    | SRes.ok v () => v == 14#64\n", "    | _ => false) = true := rfl\n", "theorem st_cap_dash :\n", "    (match AlienSSelfTest.cap_dash 3#64 4#64 with\n", "    | SRes.ok v () => v == 34#64\n", "    | _ => false) = true := rfl\n", "theorem st_cap_resv :\n", "    (match AlienSSelfTest.cap_resv 1#64 2#64 3#64 4#64 5#64 6#64 with\n", "    | SRes.ok v () => v == 21#64\n", "    | _ => false) = true := rfl\n", "theorem st_cap_bitvec :\n", "    (match AlienSSelfTest.cap_bitvec_loop_0 10 3#64 5#64 with\n", "    | SRes.ok (Flow.next (f', io')) () => f' == 0#64 && io' == 8#64\n", "    | _ => false) = true := rfl\n", "theorem st_le_struct :\n", "    (match AlienSSelfTest.le_struct (zSlice 0#64 32#64) with\n", "    | SRes.ok v s' => v == 532#64 && s'.data 2 == 1 && s'.data 3 == 2\n", "    | _ => false) = true := rfl\n", "private def testOracle : Unit → IoOp → IoReply × Unit\n", "  | (), .mmioLoad _ _ _ => (.word 0x100#64, ())\n", "  | (), .a64Mrs _ => (.word 0x42#64, ())\n", "  | (), _ => (.unit, ())\n", "theorem st_mixed_mmio_isa_order :\n", "    (match AlienSSelfTest.mixed_mmio_isa (zSlice 0x1000#64 16#64) (zSlice 0x2000#64 8#64) testOracle ⟨(), []⟩ with\n", "    | SRes.ok v io' =>\n", "      v == 24#64 &&\n", "      io'.events == [\n", "        IoEvent.mmioLoad 0x1000#64 4 0#64 0x100#64,\n", "        IoEvent.a64Mrs \"MPIDR_EL1\" 0x42#64,\n", "        IoEvent.a64Isb,\n", "        IoEvent.mmioStore 0x1000#64 4 4#64 0x142#64\n", "      ]\n", "    | _ => false) = true := rfl\n", "#print axioms AlienSModel.sPopcntSwar_eq_sPopcnt\n", "#print axioms st_mut_to_ro\n", "#print axioms st_callee_trap_wb\n", "#print axioms st_spin_lock_cas\n", "#print axioms st_sc_and_lhs_mut\n", "#print axioms st_cap_x1\n", "#print axioms st_cap_dash\n", "#print axioms st_cap_resv\n", "#print axioms st_cap_bitvec\n", "#print axioms st_mixed_mmio_isa_order\n")
}

// Runs Lean 4 with `-DwarningAsError=true` in private `tmp-dir` with isolated `LEAN_PATH`.
// !caps: !exec
func xalAsRunLeanStrict(leanBin string, tmpDir string, path string, useLp bool, outOlean *string) []any {
	args := []any{leanBin, "-DwarningAsError=true", alCat("--root=", tmpDir)}
	cmd := append(
		args,
		func() any { if (outOlean == nil) { return []any{path} }; return []any{"-o", outOlean, path} }(),
	)
	lp := func() any { if alTruthy(useLp) { return tmpDir }; return "" }()
	return sysExec(
		append(
			[]any{
				"/bin/sh",
				"-c",
				"if [ -n \"$1\" ]; then LEAN_PATH=\"$1\"; export LEAN_PATH; else unset LEAN_PATH; fi; shift; exec -- \"$@\"",
				"_",
				lp,
			},
			cmd,
		),
		"",
	)
}

// Runs the live `alien-lean` binary via `/bin/sh` so relative or PATH-resolved `argv[0]` executes cleanly without stderr leakage.
// local
// !caps: (!io !exec)
func xalAsExecSelf(args []string) []any {
	return sysExec(append([]any{"/bin/sh", "-c", "exec -- \"$@\"", "_", alHead(sysArgv())}, args), "")
}

// Exercises the REAL CLI `--check` path (exact match exits 0, 1-byte tamper exits 1) and L7 CLI flag checks via subprocess.
// local
// !caps: (!io !fs !exec !try)
func xalAsStCliCheck(asDir string, src string) bool {
	srcPath := alCat(asDir, "/cli_check.aln")
	outPath := alCat(asDir, "/cli_check.lean")
	_ws := writeFile(srcPath, src)
	base := []any{
		"--alien-s",
		"--file",
		srcPath,
		"--out",
		outPath,
		"--module",
		"AlienSSelfTest",
		"--import-prelude",
		"--mmio-model",
		"trace",
		"--isa-oracle",
		"aarch64",
	}
	exGen := xalAsExecSelf(base)
	genOk := alAnd((nth(0, exGen) == 0), func() any { return xalRegularFileP(outPath) })
	exOk := func() any { if alTruthy(genOk) { return xalAsExecSelf(append(base, []any{"--check"})) }; return []any{1, "", "gen failed"} }()
	_wt := func() any { if alTruthy(genOk) { return writeFile(outPath, alCat(readFile(outPath), " ")) }; return nil }()
	exBad := func() any { if alTruthy(genOk) { return xalAsExecSelf(append(base, []any{"--check"})) }; return []any{0, "", ""} }()
	exM := xalAsExecSelf([]any{"--alien-s", "--file", srcPath, "--module", "Foo.end"})
	exP := xalAsExecSelf([]any{"--alien-s", "--file", srcPath, "--import-prelude", "--prelude-module", "Foo.Bar"})
	pureP := alCat(asDir, "/pure_mod.aln")
	_wp := writeFile(pureP, "(def f ((x i64)) -> i64 (+ x 1))\n")
	exPm := xalAsExecSelf([]any{"--file", pureP, "--module", "Bad\naxiom evil : False"})
	badletP := alCat(asDir, "/bad_let.aln")
	_wb := writeFile(badletP, "(def f () (let (x) x))\n")
	exBl := xalAsExecSelf([]any{"--file", badletP})
	blOk := ((!(nth(0, exBl) == 0)) && (!(alTruthy(xalStrContainsP(nth(2, exBl), "Backtrace")))))
	symTgt := alCat(asDir, "/sym_tgt.txt")
	symOut := alCat(asDir, "/sym.out")
	_wtgt := writeFile(symTgt, "KEEP")
	_wln := sysExec([]any{"/bin/ln", "-s", symTgt, symOut}, "")
	exSym := xalAsExecSelf([]any{"--file", pureP, "--out", symOut})
	symOk := ((!(nth(0, exSym) == 0)) && alEqual(readFile(symTgt), "KEEP"))
	exAli := xalAsExecSelf([]any{"--file", pureP, "--out", pureP})
	aliOk := alAnd((!(nth(0, exAli) == 0)), func() any { return xalStrContainsP(readFile(pureP), "(def f") })
	colDir := alCat(asDir, "/c:dir")
	colSrc := alCat(colDir, "/col_src.aln")
	_mkc := sysMkdir(colDir)
	_wc := writeFile(colSrc, src)
	exCali := xalAsExecSelf([]any{"--alien-s", "--source", alCat(colSrc, ":add_one"), "--out", colSrc})
	caliOk := ((!(nth(0, exCali) == 0)) && alEqual(readFile(colSrc), src))
	exCplain := xalAsExecSelf(
		[]any{
			"--alien-s",
			"--source",
			colSrc,
			"--module",
			"AlienSSelfTest",
			"--import-prelude",
			"--mmio-model",
			"trace",
			"--isa-oracle",
			"aarch64",
		},
	)
	cplainOk := (nth(0, exCplain) == 0)
	nrPath := alCat(colDir, "/no_read.aln")
	_wnr := writeFile(nrPath, src)
	_ch0 := sysExec([]any{"/bin/chmod", "000", nrPath}, "")
	exNr := xalAsExecSelf([]any{"--alien-s", "--file", nrPath})
	_ch6 := sysExec([]any{"/bin/chmod", "644", nrPath}, "")
	nrOk := ((!(nth(0, exNr) == 0)) && (!(alTruthy(xalStrContainsP(nth(2, exNr), "Backtrace")))))
	exJb := xalAsExecSelf([]any{"--jobs", "999999999999999999999999999999"})
	jbOk := (nth(0, exJb) == 2)
	exDir := xalAsExecSelf([]any{"--file", pureP, "--out", asDir})
	dirOk := ((!(nth(0, exDir) == 0)) && (!(alTruthy(xalStrContainsP(nth(2, exDir), "Backtrace")))))
	exDd := xalAsExecSelf([]any{"--file", pureP, "--", "--bogus"})
	ddOk := (!(nth(0, exDd) == 0))
	fifoP := alCat(asDir, "/in.fifo")
	loopA := alCat(asDir, "/eloop_a")
	loopB := alCat(asDir, "/eloop_b")
	_mkfe := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			"mkfifo \"$1\" && ln -s \"$3\" \"$2\" && ln -s \"$2\" \"$3\"",
			"_",
			fifoP,
			loopA,
			loopB,
		},
		"",
	)
	exFifo := xalAsExecSelf([]any{"--file", fifoP})
	exLoop := xalAsExecSelf([]any{"--file", loopA})
	feOk := ((!(nth(0, exFifo) == 0)) &&
		(!(alTruthy(xalStrContainsP(nth(2, exFifo), "Backtrace")))) &&
		(!(nth(0, exLoop) == 0)) &&
		(!(alTruthy(xalStrContainsP(nth(2, exLoop), "Backtrace")))) &&
		(!alTruthy(xalRegularFileP(fifoP))) &&
		(!alTruthy(xalRegularFileP(loopA))) &&
		(!alTruthy(xalExecutableP(fifoP))) &&
		(!alTruthy(xalExecutableP(loopA))))
	ok := alAnd(
		genOk,
		func() any {
			return alAnd(
				(nth(0, exOk) == 0),
				func() any {
					return alAnd(
						(!(nth(0, exBad) == 0)),
						func() any {
							return alAnd(
								(!(nth(0, exM) == 0)),
								func() any {
									return alAnd(
										(!(nth(0, exP) == 0)),
										func() any {
											return alAnd(
												(!(nth(0, exPm) == 0)),
												func() any {
													return alAnd(
														blOk,
														func() any {
															return alAnd(
																symOk,
																func() any {
																	return alAnd(
																		aliOk,
																		func() any {
																			return alAnd(
																				caliOk,
																				func() any {
																					return alAnd(
																						cplainOk,
																						func() any {
																							return alAnd(
																								nrOk,
																								func() any {
																									return alAnd(
																										jbOk,
																										func() any {
																											return alAnd(dirOk, func() any { return alAnd(ddOk, func() any { return feOk }) })
																										},
																									)
																								},
																							)
																						},
																					)
																				},
																			)
																		},
																	)
																},
															)
														},
													)
												},
											)
										},
									)
								},
							)
						},
					)
				},
			)
		},
	)
	return xalStReport(
		"alien-s-cli-check-and-flags",
		ok,
		func() any { if alTruthy(ok) { return "real CLI --check match=0, 1-byte tamper!=0, bad --module/--prelude-module rejected" }; return alCat("gen=", alStr(nth(0, exGen)), " ok=", alStr(nth(0, exOk)), " bad=", alStr(nth(0, exBad)), " mod=", alStr(nth(0, exM)), " pre=", alStr(nth(0, exP)), " err=", nth(2, exGen)) }(),
	)
}

// Runs real `--import-prelude --verify-lean` CLI path + live Lean 4.36.0 kernel verification with strict axiom audit.
// local
// !caps: (!io !fs !exec !try)
func xalAsStLiveLean(leanBin *string, tmpDir string) struct{ Head bool; Tail int64 } {
	asDir := alCat(tmpDir, "/alien_s_st")
	_mk := sysMkdir(asDir)
	src := xalAsLiveKernelSrc()
	dk := xalAsStCliCheck(asDir, src)
	cfg := alPut(alPut(alPut(alPut(map[any]any{}, "module", "AlienSSelfTest"), "import-prelude", true), "mmio-model", "trace"), "isa-oracle", "aarch64")
	tr := xalAsTranslateStr(src, cfg)
	if (alHead(tr) == nil) {
		return struct{ Head bool; Tail int64 }{Head: alAnd(dk, func() any { return xalStReport("alien-s-live-lean4", nil, alTail(tr)) }), Tail: 0}
	} else if (leanBin == nil) {
		return struct{ Head bool; Tail int64 }{Head: alAnd(dk, func() any { return xalStSkip("alien-s-live-lean4") }), Tail: 1}
	} else {
		emitted := alAt(alTail(tr), 0)
		vopts := alPut(map[any]any{}, "lean", leanBin)
		vcli := xalAsVerifyLean(vopts, "AlienSSelfTest", emitted, true, "AlienSModel")
		preLean := alCat(asDir, "/AlienSModel.lean")
		preOlean := alCat(asDir, "/AlienSModel.olean")
		_wp := writeFile(preLean, xalAsEmitPreludeStandalone("AlienSModel"))
		exPre := xalAsRunLeanStrict(leanBin, asDir, preLean, nil, preOlean)
		testLean := alCat(asDir, "/AlienSSelfTest.lean")
		fullSrc := alCat(emitted, xalAsLiveKernelChecks())
		_wt := writeFile(testLean, fullSrc)
		exT := func() any { if (nth(0, exPre) == 0) { return xalAsRunLeanStrict(leanBin, asDir, testLean, true, nil) }; return exPre }()
		rc := nth(0, exT)
		out := nth(1, exT)
		err := nth(2, exT)
		axOk := xalAsAxiomsStrictP(out, err, 10)
		ok := alAnd(
			alHead(vcli),
			func() any {
				return alAnd((nth(0, exPre) == 0), func() any { return alAnd((rc == 0), func() any { return axOk }) })
			},
		)
		return struct{ Head bool; Tail int64 }{Head: alAnd(
			dk,
			func() any {
				return xalStReport(
					"alien-s-live-lean4",
					ok,
					func() any { if alTruthy(ok) { return alCat("exit=0 warnings=0 axioms=strict(10) verify-lean=ok import-prelude=AlienSModel lines=", alStr(alAt(alAt(alTail(tr), 1), 4))) }; return alCat("vcli=", func() any { if alTruthy(alHead(vcli)) { return "ok" }; return alTail(vcli) }(), " rc=", alStr(rc), " ax=", func() any { if alTruthy(axOk) { return "ok" }; return "bad" }(), " out=", out, " err=", err) }(),
				)
			},
		), Tail: 0}
	}
}

// Runs all Typed Alien-S extractor self-tests (negative validation, quoted-def, modes, real CLI --check, live Lean 4).
// !caps: (!io !fs !exec !try)
func xalStRunAlienS(leanBin *string, tmpDir string) struct{ Head bool; Tail int64 } {
	na := xalAsCheckNegCases(xalAsNegMatrixA(), 0)
	nb := xalAsCheckNegCases(xalAsNegMatrixB(), 0)
	kNeg := xalStReport(
		"alien-s-negative-validation",
		alAnd(alHead(na), func() any { return alHead(nb) }),
		func() any {
			if (alTruthy(alHead(na)) && alTruthy(alHead(nb))) {
				return alCat("rejected=", alStr(alWrap((alTail(na) + alTail(nb)))), " (syntax/ABI/DAG/alias/ISR/collisions/keywords/L4-dead-leaf/RAM+MMIO/ISA/sysreg)")
			} else if (alHead(na) == nil) {
				return alTail(na)
			} else {
				return alTail(nb)
			}
		}(),
	)
	qd := xalAsStQuotedDefs()
	kQd := xalStReport("alien-s-quoted-defs", alHead(qd), alTail(qd))
	md := xalAsStModesAndNeutral()
	kMd := xalStReport("alien-s-modes-and-neutral", alHead(md), alTail(md))
	lv := xalAsStLiveLean(leanBin, tmpDir)
	return struct{ Head bool; Tail int64 }{Head: alAnd(
		kNeg,
		func() any {
			return alAnd(kQd, func() any { return alAnd(kMd, func() any { return alHead(lv) }) })
		},
	), Tail: alTail(lv)}
}

