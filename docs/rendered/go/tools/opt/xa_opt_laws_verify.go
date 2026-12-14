// [Alien pure view (go) | 190 fns, 0 structs | 2 effectful]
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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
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
func alVecGetOr(v any, i any, d any) any {
	xs, ok := v.([]any)
	if !ok {
		panic("vec-get-or: expected vec")
	}
	var idx int64
	switch iv := i.(type) {
	case int64:
		idx = iv
	case int:
		idx = int64(iv)
	default:
		panic("vec-get-or: expected integer index")
	}
	if idx < 0 {
		idx += int64(len(xs))
	}
	if idx < 0 || idx >= int64(len(xs)) {
		return d
	}
	return xs[idx]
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
func alList(xs ...any) []any { return xs }
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }
func alMapGetOr(m any, k any, d any) any {
	mp, ok := m.(map[any]any)
	if !ok {
		panic("map-get-or: expected map")
	}
	if v, found := mp[k]; found {
		return v
	}
	return d
}
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
func alValues(xs ...any) []any { return xs }

// Recursively compile each argument pattern of an operator application pattern.
func xaoCompilePatArgs(args any, vars any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		return xaoCompilePatArgs(alTail(args), vars, alCons(xaoCompilePat(alHead(args), vars), acc))
	}
}

// Compile an S-expression rewrite pattern into tagged pvar, plit, and papp nodes.
func xaoCompilePat(sexp any, vars any) any {
	if (symbolp(sexp) && alTruthy(member(sexp, vars))) {
		return alCons(alSym("pvar"), sexp)
	} else if (!pairp(sexp)) {
		return alCons(alSym("plit"), sexp)
	} else if (symbolp(alHead(sexp)) && alEq(alHead(sexp), alSym("quote"))) {
		return alCons(alSym("plit"), sexp)
	} else if (symbolp(alHead(sexp)) && alTruthy(xaoProperListP(sexp))) {
		return []any{alSym("papp"), alHead(sexp), xaoCompilePatArgs(alTail(sexp), vars, nil)}
	} else {
		return alCons(alSym("plit"), sexp)
	}
}

// Collect pattern variables in left-to-right pre-order to detect reordering, duplication, or drops.
func xaoPatVarSeqLoop(stk any, acc any) any {
	if (stk == nil) {
		return reverse(acc)
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		tag := alHead(p)
		if alEq(tag, alSym("pvar")) {
			return xaoPatVarSeqLoop(rem, alCons(alTail(p), acc))
		} else if alEq(tag, alSym("papp")) {
			return xaoPatVarSeqLoop(xaoAppendFast(nth(2, p), rem), acc)
		} else {
			return xaoPatVarSeqLoop(rem, acc)
		}
	}
}

// Return the ordered sequence of pattern variable occurrences in a compiled pattern.
func xaoPatVarSeq(pat any) any {
	return xaoPatVarSeqLoop([]any{pat}, nil)
}

// Count total nodes in a compiled pattern using an explicit stack.
func xaoPatSizeLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		if alEq(alHead(p), alSym("papp")) {
			return xaoPatSizeLoop(xaoAppendFast(nth(2, p), rem), alWrap((acc + 1)))
		} else {
			return xaoPatSizeLoop(rem, alWrap((acc + 1)))
		}
	}
}

// Return the AST node size of a compiled pattern for tiered rewrite scheduling.
func xaoPatSize(pat any) any {
	return xaoPatSizeLoop([]any{pat}, 0)
}

// Deduplicate a list of symbols while preserving first-occurrence order.
func xaoUniqSymsLoop(xs XaoSymList, acc XaoSymList) XaoSymList {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaoUniqSymsLoop(alTail(xs), xaoAddUniqSym(alHead(xs), acc))
	}
}

// Check that every required element appears in a list of available elements.
func xaoAllInListP[A any](need []A, have []A) bool {
	if (need == nil) {
		return true
	} else if alTruthy(member(alHead(need), have)) {
		return xaoAllInListP(alTail(need), have)
	} else {
		return nil
	}
}

// Construct a compiled 11-slot rewrite law vector with explicit purity and type/totality guards.
func xaoMakeLawEx(name AlSym, isBidi bool, vars XaoSymList, lhsSexp any, rhsSexp any, fpure XaoSymList, bpure XaoSymList, fwdReqs XaoReqList, bwdReqs XaoReqList) []any {
	plhs := xaoCompilePat(lhsSexp, vars)
	prhs := xaoCompilePat(rhsSexp, vars)
	lseq := xaoPatVarSeq(plhs)
	rseq := xaoPatVarSeq(prhs)
	luniq := xaoUniqSymsLoop(lseq, nil)
	runiq := xaoUniqSymsLoop(rseq, nil)
	allv := xaoUniqSymsLoop(xaoAppendFast(luniq, runiq), nil)
	lsz := xaoPatSize(plhs)
	rsz := xaoPatSize(prhs)
	return []any{name, isBidi, allv, plhs, prhs, fpure, bpure, lsz, rsz, fwdReqs, bwdReqs}
}

// Build (var . total) guard requirements for every variable in `vars`.
func xaoTotalReqsForVars(vars XaoSymList, acc XaoReqList) XaoReqList {
	if (vars == nil) {
		return reverse(acc)
	} else {
		return xaoTotalReqsForVars(alTail(vars), alCons(alCons(alHead(vars), alSym("total")), acc))
	}
}

// Construct a custom rewrite law vector, requiring purity and totality for any variable reordered, dropped, or duplicated.
func xaoMakeLaw(name AlSym, isBidi bool, vars XaoSymList, lhsSexp any, rhsSexp any) []any {
	plhs := xaoCompilePat(lhsSexp, vars)
	prhs := xaoCompilePat(rhsSexp, vars)
	lseq := xaoPatVarSeq(plhs)
	rseq := xaoPatVarSeq(prhs)
	luniq := xaoUniqSymsLoop(lseq, nil)
	runiq := xaoUniqSymsLoop(rseq, nil)
	allv := xaoUniqSymsLoop(xaoAppendFast(luniq, runiq), nil)
	sameSeq := alEqual(lseq, rseq)
	fpure := func() any { if alTruthy(sameSeq) { return nil }; return allv }()
	bpure := func() any { if alTruthy(sameSeq) { return nil }; return allv }()
	treqs := func() any { if alTruthy(sameSeq) { return nil }; return xaoTotalReqsForVars(allv, nil) }()
	lsz := xaoPatSize(plhs)
	rsz := xaoPatSize(prhs)
	return []any{name, isBidi, allv, plhs, prhs, fpure, bpure, lsz, rsz, treqs, treqs}
}

// Return the symbol name of a compiled rewrite law.
func xaoLawName(law []any) AlSym {
	return alAt(law, 0)
}

// Return true if a compiled rewrite law is bidirectional.
func xaoLawBidi(law []any) bool {
	return alAt(law, 1)
}

// Return the deduplicated pattern variable list of a compiled law.
func xaoLawVars(law []any) XaoSymList {
	return alAt(law, 2)
}

// Return the compiled LHS pattern of a rewrite law.
func xaoLawLhs(law []any) any {
	return alAt(law, 3)
}

// Return the compiled RHS pattern of a rewrite law.
func xaoLawRhs(law []any) any {
	return alAt(law, 4)
}

// Return the list of pattern variables that must be pure for forward (LHS->RHS) application.
func xaoLawFwdPure(law []any) XaoSymList {
	return alAt(law, 5)
}

// Return the list of pattern variables that must be pure for backward (RHS->LHS) application.
func xaoLawBwdPure(law []any) XaoSymList {
	return alAt(law, 6)
}

// Return the compiled LHS pattern node size.
func xaoLawLhsSz(law []any) int64 {
	return alAt(law, 7)
}

// Return the compiled RHS pattern node size.
func xaoLawRhsSz(law []any) int64 {
	return alAt(law, 8)
}

// Return type/totality guard requirements for forward (LHS->RHS) law application.
func xaoLawFwdReqs(law []any) XaoReqList {
	if (alLen(law) >= 11) {
		return alAt(law, 9)
	} else {
		panic("non-exhaustive")
	}
}

// Return type/totality guard requirements for backward (RHS->LHS) law application.
func xaoLawBwdReqs(law []any) XaoReqList {
	return alVecGetOr(law, 10, nil)
}

// Reject unsafe rewrite directions with bare-variable LHS or unbound RHS variables.
func xaoDirSafeP(pat any, repl any) bool {
	if alEq(alHead(pat), alSym("pvar")) {
		return nil
	} else {
		lv := xaoPatVarSeq(pat)
		rv := xaoPatVarSeq(repl)
		return xaoAllInListP(rv, lv)
	}
}

// Insert compiled laws into a linear HAMT map keyed by law name.
func xaoBuildLawMapLoop(laws [][]any, m XaoUniqLawMap) XaoUniqLawMap {
	if (laws == nil) {
		return m
	} else {
		law := alHead(laws)
		return xaoBuildLawMapLoop(alTail(laws), alPut(m, xaoLawName(law), law))
	}
}

// Build a name-indexed lookup map of compiled rewrite laws for the proof verifier and cert emitter.
func xaoBuildLawMap(laws [][]any) XaoLawMap {
	return xaoBuildLawMapLoop(laws, map[any]any{})
}

// Parse and structurally validate one custom (law ...) or (bidi-law ...) S-expression.
func xaoParseLawForm(form any) any {
	if (!(pairp(form) && alTruthy(xaoListLenEq(form, 5)))) {
		return alCons(nil, alCat("invalid law form (expected 5 elements): ", formatSexp(form)))
	} else {
		hd := nth(0, form)
		name := nth(1, form)
		vars := nth(2, form)
		lhs := nth(3, form)
		rhs := nth(4, form)
		if (!(alEq(hd, alSym("law")) || alEq(hd, alSym("bidi-law")))) {
			return alCons(nil, alCat("expected law or bidi-law, got: ", formatSexp(hd)))
		} else if (!symbolp(name)) {
			return alCons(nil, alCat("law name must be symbol: ", formatSexp(name)))
		} else if (!(alTruthy(xaoProperListP(vars)) && alTruthy(xaoAllSymbolsP(vars)))) {
			return alCons(nil, alCat("law vars must be symbol list: ", formatSexp(vars)))
		} else {
			isBidi := alEq(hd, alSym("bidi-law"))
			law := xaoMakeLaw(name, isBidi, vars, lhs, rhs)
			if (!(alTruthy(xaoDirSafeP(xaoLawLhs(law), xaoLawRhs(law))))) {
				return alCons(nil, alCat("unsafe law LHS->RHS (bare var or unbound RHS var): ", alStr(name)))
			} else if (alTruthy(isBidi) && (!(alTruthy(xaoDirSafeP(xaoLawRhs(law), xaoLawLhs(law)))))) {
				return alCons(nil, alCat("unsafe bidi-law RHS->LHS: ", alStr(name)))
			} else {
				return alCons(true, law)
			}
		}
	}
}

// Randomised differential sanity check for USER-SUPPLIED laws.  Both sides are evaluated
// with the runtime's integer semantics: + - * are unbounded integers, fx+ fx- fx* wrap to the signed 61-bit
// fixnum range exactly like the native fx ops, fxand/fxor/fxxor act on 61-bit values.  Variables are sampled
// from 0, +-1, small values, powers of two up to 2^62 (and +-1 around them), values around the fixnum limits and
// pseudo-random 61-bit integers.  A law whose sides are evaluable and ever differ is rejected.  Laws using any
// operator or literal we cannot evaluate here are not checked (trusted; a per-law note is printed on stderr).
// This is a sanity filter, NOT a proof.
// Compute 2^k as an exact integer for 61-bit fixnum wraparound and differential law sampling.
func xaoLsPow2(k any) any {
	if (k <= 0) {
		return 1
	} else if (k < 60) {
		return alWrap(alShl(1, k))
	} else if (k == 60) {
		return 1152921504606846976
	} else if (k == 61) {
		return 2305843009213693952
	} else if (k == 62) {
		return 4611686018427387904
	} else {
		return (2 * xaoLsPow2(alWrap((k - 1))))
	}
}

// Wrap an unbounded integer into Alien's signed 61-bit fixnum range for differential law testing.
func xaoLsFixWrap(v any) any {
	return (alMod((v + 1152921504606846976), 2305843009213693952) - 1152921504606846976)
}

// Return true if an operator is a 61-bit wrapping/bitwise fixnum op handled by the law sanity checker.
func xaoLsFixOpP(op any) any {
	return (alEq(op, alSym("fx+")) ||
		alEq(op, alSym("fx-")) ||
		alEq(op, alSym("fx*")) ||
		alEq(op, alSym("fxand")) ||
		alEq(op, alSym("fxor")) ||
		alEq(op, alSym("fxxor")))
}

// Evaluate all argument patterns under a sampled integer environment, short-circuiting if unevaluable.
func xaoLsEvalArgs(args any, env any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		r := xaoLsEval(alHead(args), env)
		if (r == nil) {
			return nil
		} else {
			return xaoLsEvalArgs(alTail(args), env, alCons(alTail(r), acc))
		}
	}
}

// Fold variadic unbounded +, -, or * across evaluated integer arguments in the law sanity checker.
func xaoLsFold(op any, xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else if alEq(op, alSym("+")) {
		return xaoLsFold(op, alTail(xs), (acc + alHead(xs)))
	} else if alEq(op, alSym("-")) {
		return xaoLsFold(op, alTail(xs), (acc - alHead(xs)))
	} else if alEq(op, alSym("*")) {
		return xaoLsFold(op, alTail(xs), (acc * alHead(xs)))
	} else {
		return acc
	}
}

// Apply exact integer or 61-bit wrapping fixnum semantics during differential custom-law testing.
func xaoLsApply(op any, vs any) any {
	if (vs == nil) {
		return nil
	} else if ((alEq(op, alSym("+")) || alEq(op, alSym("-")) || alEq(op, alSym("*"))) && (alTail(vs) == nil)) {
		if alEq(op, alSym("-")) {
			return alCons(true, (0 - alHead(vs)))
		} else {
			return alCons(true, alHead(vs))
		}
	} else if (alEq(op, alSym("+")) || alEq(op, alSym("-")) || alEq(op, alSym("*"))) {
		return alCons(true, xaoLsFold(op, alTail(vs), alHead(vs)))
	} else if alTruthy(xaoLsFixOpP(op)) {
		if (pairp(alTail(vs)) && (alTail(alTail(vs)) == nil)) {
			a := xaoLsFixWrap(alHead(vs))
			b := xaoLsFixWrap(alHead(alTail(vs)))
			return alCons(true, func() any {
				if alEq(op, alSym("fx+")) {
					return xaoLsFixWrap((a + b))
				} else if alEq(op, alSym("fx-")) {
					return xaoLsFixWrap((a - b))
				} else if alEq(op, alSym("fx*")) {
					return xaoLsFixWrap((a * b))
				} else if alEq(op, alSym("fxand")) {
					return (a & b)
				} else if alEq(op, alSym("fxor")) {
					return (a | b)
				} else {
					return (a ^ b)
				}
			}())
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// pat: compiled pattern; returns (cons t int) or nil when not evaluable
func xaoLsEval(pat any, env any) any {
	tag := alHead(pat)
	if alEq(tag, alSym("pvar")) {
		v := alGet(env, alTail(pat))
		if (v == nil) {
			return nil
		} else {
			return alCons(true, alHead(v))
		}
	} else if alEq(tag, alSym("plit")) {
		if alTruthy(xaoIntLitP(alTail(pat))) {
			return alCons(true, alTail(pat))
		} else {
			return nil
		}
	} else if alEq(tag, alSym("papp")) {
		vs := xaoLsEvalArgs(nth(2, pat), env, nil)
		if ((vs == nil) && (!(nth(2, pat) == nil))) {
			return nil
		} else {
			return xaoLsApply(nth(1, pat), vs)
		}
	} else {
		return nil
	}
}

// first thing in pat the evaluator cannot handle (operator name / literal text), or nil
func xaoLsUnsupportedArgs(args any) any {
	if (args == nil) {
		return nil
	} else {
		r := xaoLsUnsupported(alHead(args))
		if alTruthy(r) {
			return r
		} else {
			return xaoLsUnsupportedArgs(alTail(args))
		}
	}
}

// Return the first operator or non-integer literal in a pattern that the differential law checker cannot evaluate.
func xaoLsUnsupported(pat any) any {
	tag := alHead(pat)
	if alEq(tag, alSym("pvar")) {
		return nil
	} else if alEq(tag, alSym("plit")) {
		if alTruthy(xaoIntLitP(alTail(pat))) {
			return nil
		} else {
			return formatSexp(alTail(pat))
		}
	} else if alEq(tag, alSym("papp")) {
		op := nth(1, pat)
		if (alEq(op, alSym("+")) ||
			alEq(op, alSym("-")) ||
			alEq(op, alSym("*")) ||
			alTruthy(xaoLsFixOpP(op))) {
			return xaoLsUnsupportedArgs(nth(2, pat))
		} else {
			return alStr(op)
		}
	} else {
		return "?"
	}
}

// value pool for sampling: index -> integer
func xaoLsSpecial(k any) any {
	m := alMod(k, 12)
	if (m == 0) {
		return 0
	} else if (m == 1) {
		return 1
	} else if (m == 2) {
		return -1
	} else if (m == 3) {
		return 1152921504606846975
	} else if (m == 4) {
		return -1152921504606846976
	} else if (m == 5) {
		return 1152921504606846974
	} else if (m == 6) {
		return -1152921504606846975
	} else if (m == 7) {
		return 2305843009213693952
	} else if (m == 8) {
		return 4611686018427387904
	} else if (m == 9) {
		return 2
	} else if (m == 10) {
		return -2
	} else {
		return 1073741824
	}
}

// Sample a single integer test value spanning small ints, fixnum boundaries, powers of two, and random 61-bit values.
func xaoLsSample(s2 any, s3 any) any {
	kind := alMod(alDiv(s2, 16), 5)
	sel := alMod(alDiv(s2, 4096), 4096)
	if (kind == 0) {
		return (alMod(sel, 41) - 20)
	} else if (kind == 1) {
		return xaoLsSpecial(sel)
	} else if (kind == 2) {
		p := xaoLsPow2(alMod(sel, 63))
		d := (alMod(alDiv(sel, 64), 3) - 1)
		v := (p + d)
		if (alMod(alDiv(sel, 256), 2) == 0) {
			return v
		} else {
			return (0 - v)
		}
	} else if (kind == 3) {
		return xaoLsFixWrap(((s3 * 1073741824) + s2))
	} else {
		return (alMod(sel, 9) - 4)
	}
}

// Generate a deterministic pseudo-random integer assignment for all pattern variables of a custom law.
func xaoLsAssign(vars any, seed any, env any) any {
	if (vars == nil) {
		return env
	} else {
		s2 := alMod(((seed * 1103515245) + 12345), 2147483648)
		s3 := alMod(((s2 * 1103515245) + 12345), 2147483648)
		v := xaoLsSample(s2, s3)
		return xaoLsAssign(alTail(vars), s3, alPut(env, alHead(vars), []any{v}))
	}
}

// Run one differential trial comparing LHS and RHS values of a custom law (1=eq, -1=differ, 0=unevaluable).
func xaoLsTrial(law any, i any) any {
	env := xaoLsAssign(xaoLawVars(law), (977 + (i * 7919)), map[any]any{})
	l := xaoLsEval(xaoLawLhs(law), env)
	r := xaoLsEval(xaoLawRhs(law), env)
	if ((l == nil) || (r == nil)) {
		return 0
	} else if (alTail(l) == alTail(r)) {
		return 1
	} else {
		return -1
	}
}

// returns nil when ok / not checkable, else an error string
func xaoLawSanityLoop(law any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		r := xaoLsTrial(law, i)
		if (r == -1) {
			return alCat("custom law ", alStr(xaoLawName(law)), " rejected: its two sides differ on an integer assignment (randomised differential check)")
		} else if (r == 0) {
			return nil
		} else {
			return xaoLawSanityLoop(law, alWrap((i + 1)), n)
		}
	}
}

// Run 512 randomized differential integer trials to reject blatantly unsound custom rewrite laws.
func xaoLawSanity(law any) any {
	return xaoLawSanityLoop(law, 0, 512)
}

// stderr note for a law the check cannot evaluate (it stays trusted)
// !caps: (!io !fs)
func xaoLawUncheckedNote(law any) any {
	u := func() any {
		a := xaoLsUnsupported(xaoLawLhs(law))
		if alTruthy(a) {
			return a
		} else {
			return xaoLsUnsupported(xaoLawRhs(law))
		}
	}()
	if (u == nil) {
		return nil
	} else {
		return xaoWriteStderr(alCat("custom law ", alStr(xaoLawName(law)), ": not checked (uses unsupported operator ", u, "); trusted\n"))
	}
}

// Parse custom law forms, rejecting built-in name collisions, reserved space-led names (the Wave-T15 literal-get
// sentinel) and laws failing the differential sanity check.
func xaoParseLawFormsLoop(forms []any, bmap XaoSymSet, acc [][]any) struct{ Head bool; Tail any } {
	if (forms == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: reverse(acc)}
	} else {
		return xaoLetOk(
			law(xaoParseLawForm(alHead(forms)))(),
			func() any {
				lname := xaoLawName(law)
				if (alEq(lname, alSym("const-fold")) ||
					alHas(bmap, lname) ||
					alTruthy(xaoT15SpaceNameP(alStr(lname)))) {
					return alCons(nil, alCat("custom law name collides with built-in law: ", alStr(lname)))
				} else {
					bad := xaoLawSanity(law)
					if (bad == nil) {
						return xaoParseLawFormsLoop(alTail(forms), bmap, alCons(law, acc))
					} else {
						return alCons(nil, bad)
					}
				}
			}(),
		)
	}
}

// Parse and sanity-check a list of custom law forms against the built-in law name table, rejecting improper/dotted lists.
func xaoParseLawForms(forms []any) struct{ Head bool; Tail any } {
	bad := xaoImproperCode(forms)
	if (!(bad == nil)) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("invalid law form (improper/dotted list not allowed): ", formatSexp(bad))}
	} else {
		return xaoParseLawFormsLoop(forms, xaoBuiltinLawNamesMap(), nil)
	}
}

// Read, parse, and sanity-check a custom --laws file.
// !caps: (!fs-ro !try)
func xaoLoadLawsFile(path string) struct{ Head bool; Tail any } {
	if (!alTruthy(xaoModFileP(path))) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("laws file not found: ", path)}
	} else {
		rd := xaTry(
			func() any {
				return readFile(path)
			},
		)
		if (!(alEq(alAt(rd, 0), alSym("ok")))) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("cannot read file: ", path)}
		} else {
			pres := xaoParseLisp(alAt(rd, 1))
			if (alHead(pres) == nil) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("failed to parse laws file ", path, ": ", alTail(pres))}
			} else {
				return xaoParseLawForms(alTail(pres))
			}
		}
	}
}

// Emit the name-only view from the same declarations without expanding the law forms.
// macro
func xaoLawSuiteNames(laws ...any) any {
	if (laws == nil) {
		return nil
	} else {
		return alQuasiquote(alList(alSym("cons"), alList(alSym("quote"), alUnquote(alHead(alTail(alHead(laws))))), alList(alSym("xao-law-suite-names"), alUnquoteSplice(alTail(laws)))))
	}
}

// Preserve the original law construction while deriving the name list from the same declarations.
// macro
func xaoBuiltinLawSuite(bindings any, laws ...any) any {
	return alQuasiquote(alList(alSym("progn"), alList(alSym("def"), alSym("xao-builtin-law-names"), nil, alList(alSym("xao-law-suite-names"), alUnquoteSplice(laws))), alList(alSym("def"), alSym("xao-builtin-laws"), nil, alList(alSym("let"), alUnquote(bindings), alList(alSym("list"), alUnquoteSplice(laws))))))
}

func init() {
	xaoBuiltinLawSuite(
		(rxFix([]any{alCons(alSym("x"), alSym("fix"))}))(
			rxTint([]any{alCons(alSym("x"), alSym("total-int"))}),
			rxTfix([]any{alCons(alSym("x"), alSym("total-fix"))}),
			rxyFixInt([]any{alCons(alSym("x"), alSym("fix")), alCons(alSym("y"), alSym("total-int"))}),
			rxyTint([]any{alCons(alSym("x"), alSym("total-int")), alCons(alSym("y"), alSym("total-int"))}),
			rxyFix([]any{alCons(alSym("x"), alSym("fix")), alCons(alSym("y"), alSym("total-fix"))}),
			rxyTfix([]any{alCons(alSym("x"), alSym("total-fix")), alCons(alSym("y"), alSym("total-fix"))}),
			rxyzTint(
				[]any{
					alCons(alSym("x"), alSym("total-int")),
					alCons(alSym("y"), alSym("total-int")),
					alCons(alSym("z"), alSym("total-int")),
				},
			),
			rxyzTfix(
				[]any{
					alCons(alSym("x"), alSym("total-fix")),
					alCons(alSym("y"), alSym("total-fix")),
					alCons(alSym("z"), alSym("total-fix")),
				},
			),
			rcTotal([]any{alCons(alSym("c"), alSym("total"))}),
			rxsTotal([]any{alCons(alSym("xs"), alSym("total"))}),
			rabTotal([]any{alCons(alSym("a"), alSym("total")), alCons(alSym("b"), alSym("total"))}),
		),
		xaoDefLaw(addZeroR, nil, x(), (x + 0), x, nil, nil, rxFix),
		xaoDefLaw(addZeroL, nil, x(), (0 + x), x, nil, nil, rxFix),
		xaoDefLaw(subZeroR, nil, x(), (x - 0), x, nil, nil, rxFix),
		xaoDefLaw(subSelf, nil, x(), (x - x), 0, x(), nil, rxTint),
		xaoDefLaw(mulOneR, nil, x(), (x * 1), x, nil, nil, rxFix),
		xaoDefLaw(mulOneL, nil, x(), (1 * x), x, nil, nil, rxFix),
		xaoDefLaw(mulZeroR, nil, x(), (x * 0), 0, x(), nil, rxTint),
		xaoDefLaw(mulZeroL, nil, x(), (0 * x), 0, x(), nil, rxTint),
		xaoDefLaw(addSubCancel, nil, x(y), ((x - y) + y), x, y(), nil, rxyFixInt),
		xaoDefLaw(subAddCancel, nil, x(y), ((x + y) - y), x, y(), nil, rxyFixInt),
		xaoDefLaw(fxaddZeroR, nil, x(), alWrap((x + 0)), x, nil, nil, rxFix),
		xaoDefLaw(fxaddZeroL, nil, x(), alWrap((0 + x)), x, nil, nil, rxFix),
		xaoDefLaw(fxsubZeroR, nil, x(), alWrap((x - 0)), x, nil, nil, rxFix),
		xaoDefLaw(fxsubSelf, nil, x(), alWrap((x - x)), 0, x(), nil, rxTfix),
		xaoDefLaw(fxaddSubCancel, nil, x(y), alWrap((alWrap((x - y)) + y)), x, y(), nil, rxyFix),
		xaoDefLaw(fxsubAddCancel, nil, x(y), alWrap((alWrap((x + y)) - y)), x, y(), nil, rxyFix),
		xaoDefLaw(fxmulOneR, nil, x(), alWrap((x * 1)), x, nil, nil, rxFix),
		xaoDefLaw(fxmulOneL, nil, x(), alWrap((1 * x)), x, nil, nil, rxFix),
		xaoDefLaw(fxmulZeroR, nil, x(), alWrap((x * 0)), 0, x(), nil, rxTfix),
		xaoDefLaw(fxmulZeroL, nil, x(), alWrap((0 * x)), 0, x(), nil, rxTfix),
		xaoDefLaw(fxmul2R, nil, x(), alWrap((x * 2)), alWrap(alShl(x, 1))),
		xaoDefLaw(fxmul4R, nil, x(), alWrap((x * 4)), alWrap(alShl(x, 2))),
		xaoDefLaw(fxmul8R, nil, x(), alWrap((x * 8)), alWrap(alShl(x, 3))),
		xaoDefLaw(fxmul2L, nil, x(), alWrap((2 * x)), alWrap(alShl(x, 1))),
		xaoDefLaw(fxmul4L, nil, x(), alWrap((4 * x)), alWrap(alShl(x, 2))),
		xaoDefLaw(fxmul8L, nil, x(), alWrap((8 * x)), alWrap(alShl(x, 3))),
		xaoDefLaw(fxandZeroR, nil, x(), (x & 0), 0, x(), nil, rxTfix),
		xaoDefLaw(fxandZeroL, nil, x(), (0 & x), 0, x(), nil, rxTfix),
		xaoDefLaw(fxorZeroR, nil, x(), (x | 0), x, nil, nil, rxFix),
		xaoDefLaw(fxorZeroL, nil, x(), (0 | x), x, nil, nil, rxFix),
		xaoDefLaw(fxxorZeroR, nil, x(), (x ^ 0), x, nil, nil, rxFix),
		xaoDefLaw(fxxorZeroL, nil, x(), (0 ^ x), x, nil, nil, rxFix),
		xaoDefLaw(fxxorSelf, nil, x(), (x ^ x), 0, x(), nil, rxTfix),
		xaoDefLaw(fxshlZero, nil, x(), alWrap(alShl(x, 0)), x, nil, nil, rxFix),
		xaoDefLaw(fxshrZero, nil, x(), alShr(x, 0), x, nil, nil, rxFix),
		xaoDefLaw(addComm, true, x(y), (x + y), (y + x), x(y), x(y), rxyTint, rxyTint),
		xaoDefLaw(
			addAssoc,
			true,
			x(y, z),
			((x + y) + z),
			(x + (y + z)),
			x(y, z),
			x(y, z),
			rxyzTint,
			rxyzTint,
		),
		xaoDefLaw(mulComm, true, x(y), (x * y), (y * x), x(y), x(y), rxyTint, rxyTint),
		xaoDefLaw(
			mulDistrib,
			true,
			x(y, z),
			(x * (y + z)),
			((x * y) + (x * z)),
			x(y, z),
			x(y, z),
			rxyzTint,
			rxyzTint,
		),
		xaoDefLaw(fxaddComm, true, x(y), alWrap((x + y)), alWrap((y + x)), x(y), x(y), rxyTfix, rxyTfix),
		xaoDefLaw(
			fxaddAssoc,
			true,
			x(y, z),
			alWrap((alWrap((x + y)) + z)),
			alWrap((x + alWrap((y + z)))),
			x(y, z),
			x(y, z),
			rxyzTfix,
			rxyzTfix,
		),
		xaoDefLaw(fxmulComm, true, x(y), alWrap((x * y)), alWrap((y * x)), x(y), x(y), rxyTfix, rxyTfix),
		xaoDefLaw(
			fxmulDistrib,
			true,
			x(y, z),
			alWrap((x * alWrap((y + z)))),
			alWrap((alWrap((x * y)) + alWrap((x * z)))),
			x(y, z),
			x(y, z),
			rxyzTfix,
			rxyzTfix,
		),
		xaoDefLaw(ifTrue, nil, a(b), func() any { if true { return a }; return b }(), a),
		xaoDefLaw(ifFalse, nil, a(b), func() any { if alTruthy(nil) { return a }; return b }(), b),
		xaoDefLaw(
			ifSame,
			nil,
			c(a),
			func() any { if alTruthy(c) { return a }; return a }(),
			a,
			c(a),
			nil,
			rcTotal,
		),
		xaoDefLaw(andTrue, nil, x(), alAnd(true, func() any { return x }), x),
		xaoDefLaw(andFalse, nil, x(), alAnd(nil, func() any { return x }), nil),
		xaoDefLaw(orFalse, nil, x(), alOr(nil, func() any { return x }), x),
		xaoDefLaw(orTrue, nil, x(), alOr(true, func() any { return x }), true),
		xaoDefLaw(appendNilL, nil, xs(), append(nil, xs), xs, nil, nil, rxsTotal),
		xaoDefLaw(carCons, nil, a(b), alHead(alCons(a, b)), a, b(), nil, rabTotal),
		xaoDefLaw(cdrCons, nil, a(b), alTail(alCons(a, b)), b, a(), nil, rabTotal),
	)
}

// Return true if an operator supports constant folding in the e-graph and proof verifier: fixnum ops only, since the
// compiler types generic + - * results as `any` and a folded i64 literal could expose a static type error.
func xaoConstFoldOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("fx+"):
		return true
	case alSym("fx-"):
		return true
	case alSym("fx*"):
		return true
	default:
		return nil
	}
}

// Folding to a boxed literal can change identity through constant pooling.
func xaoFoldFixnumResult(r any) any {
	if alTruthy(xaoFixnumFits(r)) {
		return alCons(true, r)
	} else {
		return alCons(nil, nil)
	}
}

// Evaluate a binary fixnum-op constant fold when both operands are integers and the result fits in a tagged fixnum
// (generic + - * never fold: see xao-const-fold-op-p).
func xaoEvalConstFold(op any, a any, b any) any {
	if (!(alTruthy(xaoIntLitP(a)) && alTruthy(xaoIntLitP(b)))) {
		return alCons(nil, nil)
	} else {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("fx+"):
			return xaoFoldFxBin(Plus, a, b)
		case alSym("fx-"):
			return xaoFoldFxBin(v_, a, b)
		case alSym("fx*"):
			return xaoFoldFxBin(Star, a, b)
		default:
			return alCons(nil, nil)
		}
	}
}

// Generic + - * fold for the root exception and proof emission only (the compiler types generic arithmetic as `any`,
// so a folded fixnum literal is safe only where the declared return type is i64).
func xaoEvalGenericFold(op any, a any, b any) any {
	if (!(alTruthy(xaoIntLitP(a)) && alTruthy(xaoIntLitP(b)))) {
		return alCons(nil, nil)
	} else {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("+"):
			return xaoFoldFixnumResult((a + b))
		case alSym("-"):
			return xaoFoldFixnumResult((a - b))
		case alSym("*"):
			return xaoFoldFixnumResult((a * b))
		default:
			return alCons(nil, nil)
		}
	}
}

// Match a list of compiled patterns pointwise against a list of S-expression arguments.
func xaoMatchSexpList(pats any, exprs any, env any) any {
	if ((pats == nil) && (exprs == nil)) {
		return alCons(true, env)
	} else if ((pats == nil) || (exprs == nil)) {
		return nil
	} else {
		r1 := xaoMatchSexp(alHead(pats), alHead(exprs), env)
		if (r1 == nil) {
			return nil
		} else {
			return xaoMatchSexpList(alTail(pats), alTail(exprs), alTail(r1))
		}
	}
}

// Match a compiled law pattern against a concrete S-expression for zero-trust proof step verification.
func xaoMatchSexp(pat any, expr any, env any) any {
	tag := alHead(pat)
	if alEq(tag, alSym("pvar")) {
		v := alTail(pat)
		if alHas(env, v) {
			if alEqual(alGet(env, v), expr) {
				return alCons(true, env)
			} else {
				return nil
			}
		} else {
			return alCons(true, alPut(env, v, expr))
		}
	} else if alEq(tag, alSym("plit")) {
		if alEqual(alTail(pat), expr) {
			return alCons(true, env)
		} else {
			return nil
		}
	} else if alEq(tag, alSym("papp")) {
		if (pairp(expr) &&
			symbolp(alHead(expr)) &&
			alEq(alHead(expr), nth(1, pat)) &&
			alTruthy(xaoProperListP(alTail(expr)))) {
			return xaoMatchSexpList(nth(2, pat), alTail(expr), env)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Instantiate a list of compiled argument patterns under a matched substitution environment.
func xaoSubstSexpList(pats any, env any, acc any) any {
	if (pats == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xaoLetOk(
			(v(xaoSubstSexp(alHead(pats), env)))(),
			xaoSubstSexpList(alTail(pats), env, alCons(v, acc)),
		)
	}
}

// Instantiate a compiled RHS pattern under a matched substitution environment to check a proof step.
func xaoSubstSexp(pat any, env any) any {
	tag := alHead(pat)
	if alEq(tag, alSym("pvar")) {
		v := alTail(pat)
		if alHas(env, v) {
			return alCons(true, alGet(env, v))
		} else {
			return alCons(nil, nil)
		}
	} else if alEq(tag, alSym("plit")) {
		return alCons(true, alTail(pat))
	} else if alEq(tag, alSym("papp")) {
		return xaoLetOk(
			(args(xaoSubstSexpList(nth(2, pat), env, nil)))(),
			alCons(true, alCons(nth(1, pat), args)),
		)
	} else {
		return alCons(nil, nil)
	}
}

// Return true if an expression is an exact integer literal (excluding f64 floats).
func xaoIntLitP(expr any) any {
	return (numberp(expr) && (!f64p(expr)))
}

// Return true if a variable is statically known to hold a 61-bit fixnum.
func xaoVarIsFixP(s AlSym, intVars XaoSymAnyMap) bool {
	k := alMapGetOr(intVars, s, nil)
	return (alEq(k, alSym("fix")) || alEq(k, true))
}

// Return true if a variable is statically known to hold an exact integer (fixnum, BigInt, or a declared `int`).
func xaoVarIsIntP(s AlSym, intVars XaoSymAnyMap) bool {
	k := alMapGetOr(intVars, s, nil)
	return (alEq(k, alSym("int")) || alEq(k, alSym("fix")) || alEq(k, alSym("exact-int")) || alEq(k, true))
}

// Return true if a symbol carries a fail-closed `int`/`num` fact: a binder of declared static type `int` or `num`,
// or the name of a callee or field accessor whose declared result type is one of them. An exact integer carries no
// fix61 range and a `num` may be a float, so no fixnum-only rewrite may observe either.
func xaoVarIsNonfixTypedP(s AlSym, intVars XaoSymAnyMap) bool {
	k := alMapGetOr(intVars, s, nil)
	return (alEq(k, alSym("exact-int")) ||
		alEq(k, alSym("num")) ||
		alEq(k, alSym("ret-exact-int")) ||
		alEq(k, alSym("ret-num")))
}

// Return true if a symbol carries a `num` fact, as a binder of declared type `num` or as the name of a callee or
// field accessor whose declared result type is `num`.
func xaoVarIsNumTypedP(s AlSym, intVars XaoSymAnyMap) bool {
	k := alMapGetOr(intVars, s, nil)
	return (alEq(k, alSym("num")) || alEq(k, alSym("ret-num")))
}

// Return true if a variable is statically known to hold a proper list.
func xaoVarIsListP(s AlSym, intVars XaoSymAnyMap) bool {
	return xaoIvkListP(alMapGetOr(intVars, s, nil))
}

// Return the final element of a non-empty proper list.
func xaoLastElem[A any](xs []A) A {
	if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xaoLastElem(alTail(xs))
	}
}

// Return true if an operator is one of the 61-bit fixnum arithmetic or bitwise ops.
func xaoFixOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("fx+"):
		return true
	case alSym("fx-"):
		return true
	case alSym("fx*"):
		return true
	case alSym("fxand"):
		return true
	case alSym("fxor"):
		return true
	case alSym("fxxor"):
		return true
	case alSym("fxshl"):
		return true
	case alSym("fxshr"):
		return true
	default:
		return nil
	}
}

// Return true if a unary operator always returns an integer when it does not trap.
func xaoIntRet1OpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("len"):
		return true
	case alSym("length"):
		return true
	case alSym("string-length"):
		return true
	case alSym("vec-len"):
		return true
	case alSym("map-len"):
		return true
	case alSym("char-code"):
		return true
	default:
		return nil
	}
}

// Verify that every argument expression produces an exact integer result.
func xaoIntExprListP(args any, shadow any, intVars any) any {
	if (args == nil) {
		return true
	} else if alTruthy(xaoIntResultP(alHead(args), shadow, intVars)) {
		return xaoIntExprListP(alTail(args), shadow, intVars)
	} else {
		return nil
	}
}

// Conservatively prove that an expression evaluates to an exact integer whenever it does not trap.
func xaoIntResultP(expr any, shadow any, intVars any) any {
	if alTruthy(xaoIntLitP(expr)) {
		return true
	} else if symbolp(expr) {
		return xaoVarIsIntP(expr, intVars)
	} else if (pairp(expr) && symbolp(alHead(expr)) && alTruthy(xaoProperListP(expr))) {
		op := alHead(expr)
		alen := xaoProperListLen(alTail(expr))
		if alHas(shadow, op) {
			return nil
		} else if alTruthy(xaoFixOpP(op)) {
			return ((alen == 2) || (alEq(op, alSym("fx-")) && (alen == 1)))
		} else if alTruthy(xaoIntRet1OpP(op)) {
			return (alen == 1)
		} else if (alEq(op, alSym("+")) || alEq(op, alSym("-")) || alEq(op, alSym("*"))) {
			return alAnd(
				((alen == 2) || (alEq(op, alSym("-")) && (alen == 1))),
				func() any {
					return xaoIntExprListP(alTail(expr), shadow, intVars)
				},
			)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Conservatively prove that an expression evaluates to a 61-bit fixnum (safe for eq identity preservation).
func xaoFixResultP(expr any, shadow any, intVars any) any {
	if alTruthy(xaoIntLitP(expr)) {
		return xaoFixnumFits(expr)
	} else if symbolp(expr) {
		return xaoVarIsFixP(expr, intVars)
	} else if (pairp(expr) && symbolp(alHead(expr)) && alTruthy(xaoProperListP(expr))) {
		op := alHead(expr)
		alen := xaoProperListLen(alTail(expr))
		return alAnd(
			(!(alHas(shadow, op))),
			func() any {
				return alAnd(
					xaoFixOpP(op),
					func() any {
						return ((alen == 2) || (alEq(op, alSym("fx-")) && (alen == 1)))
					},
				)
			},
		)
	} else {
		return nil
	}
}

// Verify that every expression in a list is both total (trap-free) and produces a 61-bit fixnum.
func xaoTotalFixListP(args any, shadow any, intVars any) any {
	if (args == nil) {
		return true
	} else if alTruthy(xaoTotalFixP(alHead(args), shadow, intVars)) {
		return xaoTotalFixListP(alTail(args), shadow, intVars)
	} else {
		return nil
	}
}

// Prove that an expression evaluates without trapping to a 61-bit fixnum.
func xaoTotalFixP(expr any, shadow any, intVars any) any {
	if alTruthy(xaoIntLitP(expr)) {
		return xaoFixnumFits(expr)
	} else if symbolp(expr) {
		return xaoVarIsFixP(expr, intVars)
	} else if (pairp(expr) && symbolp(alHead(expr)) && alTruthy(xaoProperListP(expr))) {
		op := alHead(expr)
		args := alTail(expr)
		if (alHas(shadow, op) || (!alTruthy(xaoFixOpP(op)))) {
			return nil
		} else {
			alen := xaoProperListLen(args)
			return alAnd(
				((alen == 2) || (alEq(op, alSym("fx-")) && (alen == 1))),
				func() any {
					return xaoTotalFixListP(args, shadow, intVars)
				},
			)
		}
	} else {
		return nil
	}
}

// Verify that every expression in a list is both total (trap-free) and produces an exact integer.
func xaoTotalIntListP(args any, shadow any, intVars any) any {
	if (args == nil) {
		return true
	} else if alTruthy(xaoTotalIntP(alHead(args), shadow, intVars)) {
		return xaoTotalIntListP(alTail(args), shadow, intVars)
	} else {
		return nil
	}
}

// Prove that an expression evaluates without trapping to an exact integer.
func xaoTotalIntP(expr any, shadow any, intVars any) any {
	if alTruthy(xaoIntLitP(expr)) {
		return true
	} else if symbolp(expr) {
		return xaoVarIsIntP(expr, intVars)
	} else if (pairp(expr) && symbolp(alHead(expr)) && alTruthy(xaoProperListP(expr))) {
		op := alHead(expr)
		args := alTail(expr)
		if alHas(shadow, op) {
			return nil
		} else if (alEq(op, alSym("+")) || alEq(op, alSym("-")) || alEq(op, alSym("*"))) {
			alen := xaoProperListLen(args)
			return alAnd(
				((alen == 2) || (alEq(op, alSym("-")) && (alen == 1))),
				func() any {
					return xaoTotalIntListP(args, shadow, intVars)
				},
			)
		} else if alTruthy(xaoFixOpP(op)) {
			alen := xaoProperListLen(args)
			return alAnd(
				((alen == 2) || (alEq(op, alSym("fx-")) && (alen == 1))),
				func() any {
					return xaoTotalFixListP(args, shadow, intVars)
				},
			)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Conservatively prove that an expression produces a proper list whenever it does not trap.
func xaoListResultP(expr any, shadow any, intVars any) any {
	if (expr == nil) {
		return (!(alHas(shadow, alSym("__xa_nil_sym"))))
	} else if symbolp(expr) {
		return xaoVarIsListP(expr, intVars)
	} else if (pairp(expr) && symbolp(alHead(expr)) && alTruthy(xaoProperListP(expr))) {
		op := alHead(expr)
		if alEq(op, alSym("quote")) {
			return alAnd(xaoListLenEq(expr, 2), func() any { return xaoProperListP(alHead(alTail(expr))) })
		} else if alHas(shadow, op) {
			return nil
		} else if alEq(op, alSym("list")) {
			return true
		} else if alEq(op, alSym("reverse")) {
			return xaoListLenEq(alTail(expr), 1)
		} else if alEq(op, alSym("cons")) {
			return alAnd(
				xaoListLenEq(alTail(expr), 2),
				func() any {
					return xaoListResultP(nth(2, expr), shadow, intVars)
				},
			)
		} else if alEq(op, alSym("append")) {
			args := alTail(expr)
			if (args == nil) {
				return true
			} else {
				return xaoListResultP(xaoLastElem(args), shadow, intVars)
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Return true if a unary type/boolean predicate never traps on any Alien value.
func xaoTotalPred1OpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("not"):
		return true
	case alSym("null"):
		return true
	case alSym("pairp"):
		return true
	case alSym("numberp"):
		return true
	case alSym("stringp"):
		return true
	case alSym("symbolp"):
		return true
	case alSym("vecp"):
		return true
	case alSym("mapp"):
		return true
	case alSym("pidp"):
		return true
	case alSym("f64p"):
		return true
	case alSym("f32-vecp"):
		return true
	case alSym("f64-vecp"):
		return true
	case alSym("i32-vecp"):
		return true
	case alSym("u8-vecp"):
		return true
	default:
		return nil
	}
}

// Return true if an operator is a binary exact-integer comparison (<, >, <=, >=, =).
func xaoTotalCmpIntOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("<"):
		return true
	case alSym(">"):
		return true
	case alSym("<="):
		return true
	case alSym(">="):
		return true
	case alSym("="):
		return true
	default:
		return nil
	}
}

// Return true if an operator is a binary fixnum comparison (fx<, fx>, fx<=, fx>=, fx=).
func xaoTotalCmpFixOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("fx<"):
		return true
	case alSym("fx>"):
		return true
	case alSym("fx<="):
		return true
	case alSym("fx>="):
		return true
	case alSym("fx="):
		return true
	default:
		return nil
	}
}

// Verify that every expression in a list is guaranteed not to trap under type/effect context `tctx`.
func xaoTotalExprListCtxP(args any, shadow any, intVars any, tctx any) any {
	if (args == nil) {
		return true
	} else if alTruthy(xaoTotalExprCtxP(alHead(args), shadow, intVars, tctx)) {
		return xaoTotalExprListCtxP(alTail(args), shadow, intVars, tctx)
	} else {
		return nil
	}
}

// Conservatively prove that an expression terminates without trapping and references only in-scope variables under `tctx`.
func xaoTotalExprCtxP(expr any, shadow any, intVars any, tctx any) any {
	if (!pairp(expr)) {
		if (symbolp(expr) && (!(alEq(expr, true))) && (!(expr == nil))) {
			ivk := alMapGetOr(intVars, expr, nil)
			return (alEq(alMapGetOr(shadow, expr, nil), true) ||
				((!(ivk == nil)) && (!alTruthy(xaoIvkNonIntP(ivk)))))
		} else {
			return true
		}
	} else if (!(symbolp(alHead(expr)) && alTruthy(xaoProperListP(expr)))) {
		return nil
	} else {
		op := alHead(expr)
		args := alTail(expr)
		if alEq(op, alSym("quote")) {
			return xaoListLenEq(args, 1)
		} else if alEq(op, alSym("if")) {
			alen := xaoProperListLen(args)
			return alAnd(
				((alen == 2) || (alen == 3)),
				func() any {
					return xaoTotalExprListCtxP(args, shadow, intVars, tctx)
				},
			)
		} else if (alEq(op, alSym("and")) || alEq(op, alSym("or")) || alEq(op, alSym("progn"))) {
			return xaoTotalExprListCtxP(args, shadow, intVars, tctx)
		} else if alHas(shadow, op) {
			return nil
		} else {
			alen := xaoProperListLen(args)
			if alTruthy(xaoTotalPred1OpP(op)) {
				return alAnd((alen == 1), func() any { return xaoTotalExprListCtxP(args, shadow, intVars, tctx) })
			} else if (alEq(op, alSym("eq")) || alEq(op, alSym("cons")) || alEq(op, alSym("append"))) {
				return alAnd((alen == 2), func() any { return xaoTotalExprListCtxP(args, shadow, intVars, tctx) })
			} else if alEq(op, alSym("reverse")) {
				return alAnd((alen == 1), func() any { return xaoTotalExprListCtxP(args, shadow, intVars, tctx) })
			} else if (alEq(op, alSym("list")) || alEq(op, alSym("vec"))) {
				return xaoTotalExprListCtxP(args, shadow, intVars, tctx)
			} else if (alEq(op, alSym("+")) || alEq(op, alSym("-")) || alEq(op, alSym("*"))) {
				return alAnd(
					((alen == 2) || (alEq(op, alSym("-")) && (alen == 1))),
					func() any {
						return xaoTotalIntListP(args, shadow, intVars)
					},
				)
			} else if alTruthy(xaoTotalCmpIntOpP(op)) {
				return alAnd((alen == 2), func() any { return xaoTotalIntListP(args, shadow, intVars) })
			} else if alTruthy(xaoFixOpP(op)) {
				return alAnd(
					((alen == 2) || (alEq(op, alSym("fx-")) && (alen == 1))),
					func() any {
						return xaoTotalFixListP(args, shadow, intVars)
					},
				)
			} else if alTruthy(xaoTotalCmpFixOpP(op)) {
				return alAnd((alen == 2), func() any { return xaoTotalFixListP(args, shadow, intVars) })
			} else {
				return nil
			}
		}
	}
}

// Conservatively prove that an expression terminates without trapping and references only in-scope variables (default empty type context).
func xaoTotalExprP(expr any, shadow any, intVars any) any {
	return xaoTotalExprCtxP(expr, shadow, intVars, nil)
}

// Dispatch a law's type/totality guard kind under type/effect context `tctx`.
func xaoExprSatisfiesReqCtxP(e any, kind any, shadow any, intVars any, tctx any) any {
	if alEq(kind, alSym("int")) {
		return xaoIntResultP(e, shadow, intVars)
	} else if alEq(kind, alSym("fix")) {
		return xaoFixResultP(e, shadow, intVars)
	} else if alEq(kind, alSym("total-int")) {
		return xaoTotalIntP(e, shadow, intVars)
	} else if alEq(kind, alSym("total-fix")) {
		return xaoTotalFixP(e, shadow, intVars)
	} else if alEq(kind, alSym("list")) {
		return xaoListResultP(e, shadow, intVars)
	} else if alEq(kind, alSym("total")) {
		return xaoTotalExprCtxP(e, shadow, intVars, tctx)
	} else {
		return nil
	}
}

// Dispatch a law's type/totality guard kind (int, fix, total-int, total-fix, list, total) on an expression.
func xaoExprSatisfiesReqP(e any, kind any, shadow any, intVars any) any {
	return xaoExprSatisfiesReqCtxP(e, kind, shadow, intVars, nil)
}

// Return true if any pattern in a list references a lexically shadowed operator or literal symbol.
func xaoPatUsesShadowListP(pats any, shadow any) any {
	if (pats == nil) {
		return nil
	} else if alTruthy(xaoPatUsesShadowP(alHead(pats), shadow)) {
		return true
	} else {
		return xaoPatUsesShadowListP(alTail(pats), shadow)
	}
}

// Check whether a compiled law pattern mentions any shadowed operator, t, or nil binding.
func xaoPatUsesShadowP(pat any, shadow any) any {
	if ((shadow == nil) || (alLen(shadow) == 0)) {
		return nil
	} else {
		tag := alHead(pat)
		if alEq(tag, alSym("papp")) {
			return alOr(
				alHas(shadow, nth(1, pat)),
				func() any {
					return xaoPatUsesShadowListP(nth(2, pat), shadow)
				},
			)
		} else if alEq(tag, alSym("plit")) {
			v := alTail(pat)
			if (v == nil) {
				return alHas(shadow, alSym("__xa_nil_sym"))
			} else if symbolp(v) {
				return alHas(shadow, v)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Verify that every matched variable requiring purity bound a pure expression under type/effect context `tctx`.
func xaoCheckEnvPureCtx(pvars any, env any, impureFns any, shadow any, tctx any) any {
	if (pvars == nil) {
		return true
	} else {
		v := alHead(pvars)
		if (!(alHas(env, v))) {
			return nil
		} else if alTruthy(xaoPureExprShCtxP(alGet(env, v), shadow, impureFns, tctx)) {
			return xaoCheckEnvPureCtx(alTail(pvars), env, impureFns, shadow, tctx)
		} else {
			return nil
		}
	}
}

// Verify that every matched variable requiring purity bound a pure expression.
func xaoCheckEnvPure(pvars any, env any, impureFns any, shadow any) any {
	return xaoCheckEnvPureCtx(pvars, env, impureFns, shadow, nil)
}

// Verify that every matched variable satisfies its law's type and totality guard requirements under `tctx`.
func xaoCheckEnvReqsCtx(reqs any, env any, shadow any, intVars any, tctx any) any {
	if (reqs == nil) {
		return true
	} else {
		rq := alHead(reqs)
		v := alHead(rq)
		kind := alTail(rq)
		if (!(alHas(env, v))) {
			return nil
		} else if alTruthy(xaoExprSatisfiesReqCtxP(alGet(env, v), kind, shadow, intVars, tctx)) {
			return xaoCheckEnvReqsCtx(alTail(reqs), env, shadow, intVars, tctx)
		} else {
			return nil
		}
	}
}

// Verify that every matched variable satisfies its law's type and totality guard requirements.
func xaoCheckEnvReqs(reqs any, env any, shadow any, intVars any) any {
	return xaoCheckEnvReqsCtx(reqs, env, shadow, intVars, nil)
}

// Built-in laws whose result is statically narrower than the redex: the compiler types and/or forms, car/cdr of a
// cons, (append nil x) and generic + - * results as `any`, while the result is a typed variable or literal, so the
// rewrite could expose a static type error in typed or dead code.
func xaoTypeNarrowingLawP(rname any) bool {
	return (alEq(rname, alSym("and-true")) ||
		alEq(rname, alSym("and-false")) ||
		alEq(rname, alSym("or-false")) ||
		alEq(rname, alSym("or-true")) ||
		alEq(rname, alSym("append-nil-l")) ||
		alEq(rname, alSym("car-cons")) ||
		alEq(rname, alSym("cdr-cons")) ||
		alEq(rname, alSym("add-zero-r")) ||
		alEq(rname, alSym("add-zero-l")) ||
		alEq(rname, alSym("sub-zero-r")) ||
		alEq(rname, alSym("sub-self")) ||
		alEq(rname, alSym("mul-one-r")) ||
		alEq(rname, alSym("mul-one-l")) ||
		alEq(rname, alSym("mul-zero-r")) ||
		alEq(rname, alSym("mul-zero-l")) ||
		alEq(rname, alSym("add-sub-cancel")) ||
		alEq(rname, alSym("sub-add-cancel")))
}

// Static class the compiler certainly gives an if branch: fixnum literals, fixnum-kind variables (i64/int/fixnum
// parameters, fixnum lets) and fixnum/length ops are i64, other literals have their own class; nil means unknown.
func xaoBranchClass(e any, shadow any, intVars XaoSymAnyMap) any {
	if alTruthy(xaoIntLitP(e)) {
		if alTruthy(xaoFixnumFits(e)) {
			return alSym("i64")
		} else {
			return alSym("bigint")
		}
	} else if symbolp(e) {
		if alEq(alMapGetOr(intVars, e, nil), alSym("fix")) {
			return alSym("i64")
		} else {
			return nil
		}
	} else if numberp(e) {
		return alSym("f64")
	} else if stringp(e) {
		return alSym("str")
	} else if alTruthy(xaoFlFormP(e)) {
		return alSym("f64")
	} else if (!(pairp(e) && symbolp(alHead(e)) && alTruthy(xaoProperListP(e)))) {
		return nil
	} else if alEq(alHead(e), alSym("quote")) {
		if (alTruthy(xaoListLenEq(e, 2)) && symbolp(alHead(alTail(e))) && (!(alHead(alTail(e)) == nil))) {
			return alSym("sym")
		} else {
			return nil
		}
	} else if alHas(shadow, alHead(e)) {
		return nil
	} else if alTruthy(xaoFixOpP(alHead(e))) {
		if (alTruthy(xaoListLenEq(e, 3)) ||
			(alEq(alHead(e), alSym("fx-")) && alTruthy(xaoListLenEq(e, 2)))) {
			return alSym("i64")
		} else {
			return nil
		}
	} else if alTruthy(xaoIntRet1OpP(alHead(e))) {
		if alTruthy(xaoListLenEq(e, 2)) {
			return alSym("i64")
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// An if-true/if-false rewrite keeps the static type only when both branches are equal or share a certain class
// (the compiler types (if t a b) as the join of both branches, `any` when they differ).
func xaoIfBranchesSameClassP(a any, b any, shadow any, intVars XaoSymAnyMap) bool {
	return (alEqual(a, b) ||
		alTruthy(func() any {
			ca := xaoBranchClass(a, shadow, intVars)
			return ((!(ca == nil)) && alEq(ca, xaoBranchClass(b, shadow, intVars)))
		}()))
}

// Literal, quoted symbol or fixnum variable: statically valid and bound, so dropping it never hides an unbound name
// or a bad call that made the original fail to compile.
func xaoTrivialTermP(e any, shadow any, intVars XaoSymAnyMap) bool {
	return ((!(xaoBranchClass(e, shadow, intVars) == nil)) &&
		((!pairp(e)) || alTruthy(xaoFlFormP(e)) || alEq(alHead(e), alSym("quote"))))
}

// if-true/if-false: the kept and dropped branches must share a certain class (the compiler joins them) and the dropped
// branch must be trivial, or both branches equal.
func xaoIfDropOkP(kept any, dropped any, shadow any, intVars XaoSymAnyMap) bool {
	return (alEqual(kept, dropped) ||
		(alTruthy(xaoTrivialTermP(dropped, shadow, intVars)) &&
			alTruthy(xaoIfBranchesSameClassP(kept, dropped, shadow, intVars))))
}

// Root exception: at the root of a def body declaring a plain return type of class k, a narrowing rewrite whose result
// certainly has class k passes the return check, and callers only see the declaration; car/cdr-cons drop trivially.
func xaoRootNarrowOkP(rname any, env any, res any, shadow any, intVars XaoSymAnyMap, k any) bool {
	return ((!(k == nil)) &&
		alEq(xaoBranchClass(res, shadow, intVars), k) &&
		alTruthy(func() any {
			if alEq(rname, alSym("car-cons")) {
				return alAnd(
					alHas(env, alSym("b")),
					func() any {
						return xaoTrivialTermP(alGet(env, alSym("b")), shadow, intVars)
					},
				)
			} else if alEq(rname, alSym("cdr-cons")) {
				return alAnd(
					alHas(env, alSym("a")),
					func() any {
						return xaoTrivialTermP(alGet(env, alSym("a")), shadow, intVars)
					},
				)
			} else {
				return true
			}
		}()))
}

// Return true if a built-in rewrite law is an i64/integer-specific algebraic rule.
func xaoI64LawP(rname any) bool {
	return (alEq(rname, alSym("fxmul-2-r")) ||
		alEq(rname, alSym("fxmul-4-r")) ||
		alEq(rname, alSym("fxmul-8-r")) ||
		alEq(rname, alSym("fxmul-2-l")) ||
		alEq(rname, alSym("fxmul-4-l")) ||
		alEq(rname, alSym("fxmul-8-l")) ||
		alEq(rname, alSym("fxadd-zero-r")) ||
		alEq(rname, alSym("fxadd-zero-l")) ||
		alEq(rname, alSym("fxsub-zero-r")) ||
		alEq(rname, alSym("fxsub-self")) ||
		alEq(rname, alSym("fxadd-sub-cancel")) ||
		alEq(rname, alSym("fxsub-add-cancel")) ||
		alEq(rname, alSym("fxmul-one-r")) ||
		alEq(rname, alSym("fxmul-one-l")) ||
		alEq(rname, alSym("fxmul-zero-r")) ||
		alEq(rname, alSym("fxmul-zero-l")) ||
		alEq(rname, alSym("fxand-zero-r")) ||
		alEq(rname, alSym("fxand-zero-l")) ||
		alEq(rname, alSym("fxor-zero-r")) ||
		alEq(rname, alSym("fxor-zero-l")) ||
		alEq(rname, alSym("fxxor-zero-r")) ||
		alEq(rname, alSym("fxxor-zero-l")) ||
		alEq(rname, alSym("fxxor-self")) ||
		alEq(rname, alSym("fxshl-zero")) ||
		alEq(rname, alSym("fxshr-zero")) ||
		alEq(rname, alSym("fxadd-comm")) ||
		alEq(rname, alSym("fxadd-assoc")) ||
		alEq(rname, alSym("fxmul-comm")) ||
		alEq(rname, alSym("fxmul-distrib")) ||
		alEq(rname, alSym("add-zero-r")) ||
		alEq(rname, alSym("add-zero-l")) ||
		alEq(rname, alSym("sub-zero-r")) ||
		alEq(rname, alSym("sub-self")) ||
		alEq(rname, alSym("mul-one-r")) ||
		alEq(rname, alSym("mul-one-l")) ||
		alEq(rname, alSym("mul-zero-r")) ||
		alEq(rname, alSym("mul-zero-l")) ||
		alEq(rname, alSym("add-sub-cancel")) ||
		alEq(rname, alSym("sub-add-cancel")) ||
		alEq(rname, alSym("add-comm")) ||
		alEq(rname, alSym("add-assoc")) ||
		alEq(rname, alSym("mul-comm")) ||
		alEq(rname, alSym("mul-distrib")))
}

// Built-in laws that stay sound on a value whose declared static type is exact `int`: the exact ring rewrites over
// Z and the structural, type-agnostic ones. Every other rewrite, the fixnum-only `fx` family and all custom laws
// included, fails closed on an `int` or `num` operand instead of assuming 61-bit wrap-or-trap semantics.
func xaoExactIntSafeLawP(rname any) bool {
	return (alEq(rname, alSym("add-comm")) ||
		alEq(rname, alSym("add-assoc")) ||
		alEq(rname, alSym("mul-comm")) ||
		alEq(rname, alSym("mul-distrib")) ||
		alEq(rname, alSym("add-zero-r")) ||
		alEq(rname, alSym("add-zero-l")) ||
		alEq(rname, alSym("sub-zero-r")) ||
		alEq(rname, alSym("sub-self")) ||
		alEq(rname, alSym("mul-one-r")) ||
		alEq(rname, alSym("mul-one-l")) ||
		alEq(rname, alSym("mul-zero-r")) ||
		alEq(rname, alSym("mul-zero-l")) ||
		alEq(rname, alSym("add-sub-cancel")) ||
		alEq(rname, alSym("sub-add-cancel")) ||
		alEq(rname, alSym("if-true")) ||
		alEq(rname, alSym("if-false")) ||
		alEq(rname, alSym("if-same")) ||
		alEq(rname, alSym("and-true")) ||
		alEq(rname, alSym("and-false")) ||
		alEq(rname, alSym("or-false")) ||
		alEq(rname, alSym("or-true")) ||
		alEq(rname, alSym("append-nil-l")) ||
		alEq(rname, alSym("car-cons")) ||
		alEq(rname, alSym("cdr-cons")))
}

// Unwrap nested `#(ty-in inner-ty inner-al)` scope wrappers so a substituted type argument resolves in its defining alias map.
// local
func xaoUnwrapTyEnv(ty any, al any) (any, any) {
	if (vecp(ty) && (alLen(ty) == 3) && alEq(alAt(ty, 0), alSym("ty-in"))) {
		return xaoUnwrapTyEnv(alAt(ty, 1), alAt(ty, 2))
	} else {
		return ty, al
	}
}

// Bind every type parameter of a generic ADT/struct declaration to an opaque `#(ty-unknown)` sentinel so
// declaration type parameters shadow same-named aliases and never trust unchecked generic type arguments.
// local
func xaoBindTyUnknown(tparams any, acc any) any {
	if (tparams == nil) {
		return acc
	} else {
		return xaoBindTyUnknown(alTail(tparams), alPut(acc, alHead(tparams), []any{alSym("ty-unknown")}))
	}
}

// Bind generic type parameter names to `(vec 'ty-in arg-ty arg-al)` entries for positional instantiation.
// local
func xaoBindTySubst(tparams any, args any, argAl any, acc any) any {
	if ((tparams == nil) || (args == nil)) {
		return acc
	} else {
		return xaoBindTySubst(
			alTail(tparams),
			alTail(args),
			argAl,
			alPut(acc, alHead(tparams), []any{alSym("ty-in"), alHead(args), argAl}),
		)
	}
}

// Map `xao-subst-ty-vars` over a list of type argument expressions.
// local
func xaoSubstTyList(xs any, subst any, depth int64, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaoSubstTyList(alTail(xs), subst, depth, alCons(xaoSubstTyVars(alHead(xs), subst, depth), acc))
	}
}

// Substitute generic type parameters in a field or alias body type expression, preserving each argument's defining alias scope.
// local
func xaoSubstTyVars(ty any, subst any, depth int64) any {
	if ((subst == nil) || (depth >= 24)) {
		return ty
	} else if (vecp(ty) &&
		(alLen(ty) >= 1) &&
		(alEq(alAt(ty, 0), alSym("ty-in")) || alEq(alAt(ty, 0), alSym("ty-unknown")))) {
		return ty
	} else {
		base := xaoDeclTypeBase(ty, 0)
		if alTruthy(xaoNonNilSymP(base)) {
			s := stringDowncase(alStr(base))
			if alHas(subst, s) {
				return alGet(subst, s)
			} else {
				return base
			}
		} else if (pairp(base) && alTruthy(xaoProperListP(base))) {
			if alEq(alHead(base), alSym("quote")) {
				return base
			} else {
				return alCons(alHead(base), xaoSubstTyList(alTail(base), subst, alWrap((depth + 1)), nil))
			}
		} else {
			return base
		}
	}
}

// Resolve a type expression through `#(ty-in ...)` wrappers, Wave-T12 refinements, and `(type ...)` aliases (plain and generic)
// until reaching a non-alias head, returning `(values resolved-ty resolved-al)` or `(values nil al)` on cycle/overflow.
// local
func xaoResolveTypeHead(ty any, al any, visiting any, depth int64) any {
	ty1, al1 := xaoUnwrapTyEnv(ty, al)
	base := xaoDeclTypeBase(ty1, 0)
	if (depth >= 24) {
		return alValues(nil, al1)
	} else if alTruthy(xaoNonNilSymP(base)) {
		s := stringDowncase(alStr(base))
		if ((!(al1 == nil)) && (!(alHas(visiting, s))) && alHas(al1, s)) {
			entry := alGet(al1, s)
			if (vecp(entry) && alEq(alAt(entry, 0), alSym("alias")) && (alAt(entry, 1) == nil)) {
				eal := func() any { if ((alLen(entry) > 3) && (!(alAt(entry, 3) == nil))) { return alAt(entry, 3) }; return al1 }()
				return xaoResolveTypeHead(alAt(entry, 2), eal, alPut(visiting, s, true), alWrap((depth + 1)))
			} else {
				return alValues(base, al1)
			}
		} else {
			return alValues(base, al1)
		}
	} else if (pairp(base) && alTruthy(xaoProperListP(base)) && alTruthy(xaoNonNilSymP(alHead(base)))) {
		hs := stringDowncase(alStr(alHead(base)))
		args := alTail(base)
		if ((!(al1 == nil)) && (!(alHas(visiting, hs))) && alHas(al1, hs)) {
			entry := alGet(al1, hs)
			if (vecp(entry) &&
				alEq(alAt(entry, 0), alSym("alias")) &&
				(!(alAt(entry, 1) == nil)) &&
				(xaoProperListLen(args) == xaoProperListLen(alAt(entry, 1)))) {
				subst := xaoBindTySubst(alAt(entry, 1), args, al1, map[any]any{})
				eal := func() any { if ((alLen(entry) > 3) && (!(alAt(entry, 3) == nil))) { return alAt(entry, 3) }; return al1 }()
				inst := xaoSubstTyVars(alAt(entry, 2), subst, 0)
				return xaoResolveTypeHead(inst, eal, alPut(visiting, hs, true), alWrap((depth + 1)))
			} else {
				return alValues(base, al1)
			}
		} else {
			return alValues(base, al1)
		}
	} else {
		return alValues(base, al1)
	}
}

// Return true if `ty` resolves through refinements and `(type ...)` aliases to the fixnum type `i64`/`fixnum`.
// local
func xaoTypeIsI64P(ty any, al any) bool {
	rty, _ := xaoResolveTypeHead(ty, al, map[any]any{}, 0)
	return xaoI64TypeP(rty)
}

// True when 1..6 field types all resolve to `i64`: the compiler stores such a monomorphic struct's fields as raw 64-bit
// integers, so a field read may exceed the fix61 range and must be treated as an exact `int`.
func xaoRawI64FtysP(ftys []any, al any) bool {
	n := xaoProperListLen(ftys)
	return ((n >= 1) && (n <= 6) && alTruthy(xaoAllI64TysP(ftys, al)))
}

// True when every type in the list resolves to `i64`.
// local
func xaoAllI64TysP(ftys []any, al any) bool {
	if (ftys == nil) {
		return true
	} else if alTruthy(xaoTypeIsI64P(alHead(ftys), al)) {
		return xaoAllI64TysP(alTail(ftys), al)
	} else {
		return nil
	}
}

// One `int` type per field, the binder typing of a raw all-`i64` struct.
// local
func xaoIntFtys(ftys []any, acc any) []any {
	if (ftys == nil) {
		return acc
	} else {
		return xaoIntFtys(alTail(ftys), alCons(alSym("int"), acc))
	}
}

// Recognize built-in non-exact-int, non-num primitive and container type names that cannot hold a BigInt directly.
// local
func xaoKnownNonNumPrimP(s string) bool {
	return (alEqual(s, "str") ||
		alEqual(s, "string") ||
		alEqual(s, "bool") ||
		alEqual(s, "boolean") ||
		alEqual(s, "sym") ||
		alEqual(s, "symbol") ||
		alEqual(s, "f64") ||
		alEqual(s, "float") ||
		alEqual(s, "pid") ||
		alEqual(s, "slice") ||
		alEqual(s, "nil") ||
		alEqual(s, "fn") ||
		alEqual(s, "function") ||
		alEqual(s, "vec") ||
		alEqual(s, "!vec") ||
		alEqual(s, "list") ||
		alEqual(s, "pvec") ||
		alEqual(s, "map") ||
		alEqual(s, "!map") ||
		alEqual(s, "pair") ||
		alEqual(s, "tuple") ||
		alEqual(s, "future") ||
		alTruthy(xaoTypedVecCtorP(s)) ||
		alTruthy(xaoUniqTypedVecCtorP(s)))
}

// Scan members of an `(or ...)` union type for `int`/`num`/unknown taint, returning `'num`, `'exact-int`, or nil.
// local
func xaoUnionTaintLoop(ms any, al any, visiting any, depth int64, hasExact bool, hasOther bool) any {
	if (ms == nil) {
		if (!alTruthy(hasExact)) {
			return nil
		} else if alTruthy(hasOther) {
			return alSym("num")
		} else {
			return alSym("exact-int")
		}
	} else {
		m := alHead(ms)
		tk := xaoTypeTaintKind(m, al, visiting, depth)
		if alEq(tk, alSym("num")) {
			return alSym("num")
		} else if alEq(tk, alSym("exact-int")) {
			return xaoUnionTaintLoop(alTail(ms), al, visiting, depth, true, hasOther)
		} else {
			return xaoUnionTaintLoop(
				alTail(ms),
				al,
				visiting,
				depth,
				hasExact,
				alOr(hasOther, func() any { return (!(alTruthy(xaoTypeIsI64P(m, al)))) }),
			)
		}
	}
}

// Classify a type expression for fail-closed match-binder taint: `'exact-int` for `int`/`integer`, `'num` for `num`/`number`,
// `any`, uninstantiated type params, or unknown/cyclic types, and nil only for proven fixnum or non-numeric types.
// local
func xaoTypeTaintKind(ty any, al any, visiting any, depth int64) any {
	ty1, al1 := xaoUnwrapTyEnv(ty, al)
	base := xaoDeclTypeBase(ty1, 0)
	if (base == nil) {
		return nil
	} else if (depth >= 24) {
		return alSym("num")
	} else if alTruthy(xaoNonNilSymP(base)) {
		s := stringDowncase(alStr(base))
		if alTruthy(xaoExactIntTypeP(base)) {
			return alSym("exact-int")
		} else if alTruthy(xaoNumTypeP(base)) {
			return alSym("num")
		} else if alTruthy(xaoI64TypeP(base)) {
			return nil
		} else if (alEqual(s, "any") || alEqual(s, "val")) {
			return alSym("num")
		} else if alTruthy(xaoKnownNonNumPrimP(s)) {
			return nil
		} else if ((!(al1 == nil)) && alHas(al1, s)) {
			if alHas(visiting, s) {
				return alSym("num")
			} else {
				entry := alGet(al1, s)
				if (vecp(entry) && alEq(alAt(entry, 0), alSym("alias")) && (alAt(entry, 1) == nil)) {
					eal := func() any { if ((alLen(entry) > 3) && (!(alAt(entry, 3) == nil))) { return alAt(entry, 3) }; return al1 }()
					return xaoTypeTaintKind(alAt(entry, 2), eal, alPut(visiting, s, true), alWrap((depth + 1)))
				} else if (vecp(entry) && alEq(alAt(entry, 0), alSym("nominal"))) {
					return nil
				} else {
					return alSym("num")
				}
			}
		} else {
			return alSym("num")
		}
	} else if (pairp(base) && alTruthy(xaoProperListP(base)) && alTruthy(xaoNonNilSymP(alHead(base)))) {
		hs := stringDowncase(alStr(alHead(base)))
		args := alTail(base)
		if alEqual(hs, "quote") {
			return nil
		} else if alEqual(hs, "?") {
			if (alTruthy(xaoListLenEq(args, 1)) &&
				(xaoTypeTaintKind(alHead(args), al1, visiting, alWrap((depth + 1))) == nil)) {
				return nil
			} else {
				return alSym("num")
			}
		} else if alEqual(hs, "or") {
			if (args == nil) {
				return alSym("num")
			} else {
				return xaoUnionTaintLoop(args, al1, visiting, alWrap((depth + 1)), nil, nil)
			}
		} else if alTruthy(xaoKnownNonNumPrimP(hs)) {
			return nil
		} else if ((!(al1 == nil)) && alHas(al1, hs)) {
			if alHas(visiting, hs) {
				return alSym("num")
			} else {
				entry := alGet(al1, hs)
				if (vecp(entry) &&
					alEq(alAt(entry, 0), alSym("alias")) &&
					(!(alAt(entry, 1) == nil)) &&
					(xaoProperListLen(args) == xaoProperListLen(alAt(entry, 1)))) {
					subst := xaoBindTySubst(alAt(entry, 1), args, al1, map[any]any{})
					eal := func() any { if ((alLen(entry) > 3) && (!(alAt(entry, 3) == nil))) { return alAt(entry, 3) }; return al1 }()
					inst := xaoSubstTyVars(alAt(entry, 2), subst, 0)
					return xaoTypeTaintKind(inst, eal, alPut(visiting, hs, true), alWrap((depth + 1)))
				} else if (vecp(entry) && alEq(alAt(entry, 0), alSym("nominal"))) {
					return nil
				} else {
					return alSym("num")
				}
			}
		} else {
			return alSym("num")
		}
	} else {
		return alSym("num")
	}
}

// Infer the declared static type and its alias scope for a match scrutinee expression when known, else `(values nil aliases)`.
// local
func xaoExprStaticType(e any, shadow any, iv XaoSymAnyMap, aliases any) any {
	if alTruthy(xaoIntLitP(e)) {
		return alValues(func() any { if alTruthy(xaoFixnumFits(e)) { return alSym("i64") }; return alSym("int") }(), aliases)
	} else if symbolp(e) {
		k := alMapGetOr(iv, e, nil)
		if (alEq(k, alSym("fix")) || alEq(k, true)) {
			return alValues(alSym("i64"), aliases)
		} else if alEq(k, alSym("exact-int")) {
			return alValues(alSym("int"), aliases)
		} else if alEq(k, alSym("num")) {
			return alValues(alSym("num"), aliases)
		} else {
			te := xaoIvkTypeEnv(k)
			if (!(te == nil)) {
				return alValues(alHead(te), alTail(te))
			} else {
				return alValues(nil, aliases)
			}
		}
	} else if (alTruthy(xaoFixResultP(e, shadow, iv)) && (!(alTruthy(xaoExprHasNonfixTypedP(e, iv))))) {
		return alValues(alSym("i64"), aliases)
	} else {
		return alValues(nil, aliases)
	}
}

// Join two match-binder type-env entries for the same variable (across `or`-pattern alternatives or repeated binders),
// always preferring the stricter fail-closed taint.
// local
func xaoPatJoinIvEntry(old any, new_2 any) any {
	if (old == nil) {
		return new_2
	} else if (alEq(old, alSym("num")) || alEq(new_2, alSym("num"))) {
		return alSym("num")
	} else if (alEq(old, alSym("exact-int")) || alEq(new_2, alSym("exact-int"))) {
		if ((alEq(old, alSym("exact-int")) &&
				(alEq(new_2, alSym("exact-int")) || alEq(new_2, alSym("clear")))) ||
			(alEq(new_2, alSym("exact-int")) &&
				(alEq(old, alSym("exact-int")) || alEq(old, alSym("clear"))))) {
			return alSym("exact-int")
		} else {
			return alSym("num")
		}
	} else if alEqual(old, new_2) {
		return old
	} else {
		return alSym("non-int")
	}
}

// Record a joined type-env entry for a pattern variable symbol in `acc`.
// local
func xaoPatAccPut(acc any, v AlSym, ent any) any {
	return alPut(acc, v, xaoPatJoinIvEntry(alMapGetOr(acc, v, nil), ent))
}

// Fail-closed helper marking every variable bound inside `pat` as `'num`.
// local
func xaoPatTaintVarsLoop(vs any, acc any) any {
	if (vs == nil) {
		return acc
	} else {
		v := alHead(vs)
		return xaoPatTaintVarsLoop(
			alTail(vs),
			func() any { if symbolp(v) { return xaoPatAccPut(acc, v, alSym("num")) }; return acc }(),
		)
	}
}

// Mark every variable occurring in a subpattern as `'num` when constructor or arity resolution fails.
// local
func xaoPatTaintAllVars(pat any, acc any) any {
	return xaoPatTaintVarsLoop(xaoCollectMatchSubpatVars(pat, nil), acc)
}

// Mark every variable occurring in a list of subpatterns as `'num`.
// local
func xaoPatTaintAllList(pats any, acc any) any {
	if (pats == nil) {
		return acc
	} else {
		return xaoPatTaintAllList(alTail(pats), xaoPatTaintAllVars(alHead(pats), acc))
	}
}

// Compute the type-env entry for a bare pattern variable `v` given its expected type, top-level flag, and scrutinee kind.
// local
func xaoPatVarEntry(expTy any, expAl any, isTop bool, scrutK any) any {
	if alTruthy(isTop) {
		if (alEq(scrutK, alSym("num")) || alEq(scrutK, alSym("exact-int"))) {
			if (expTy == nil) {
				return scrutK
			} else {
				tk := xaoTypeTaintKind(expTy, expAl, map[any]any{}, 0)
				if alEq(tk, alSym("num")) {
					return alSym("num")
				} else {
					return scrutK
				}
			}
		} else if (!(expTy == nil)) {
			tk := xaoTypeTaintKind(expTy, expAl, map[any]any{}, 0)
			if (!(tk == nil)) {
				return tk
			} else if alTruthy(xaoTypeIsI64P(expTy, expAl)) {
				if (scrutK == nil) {
					return alSym("clear")
				} else {
					return alSym("non-int")
				}
			} else {
				return xaoMkNonIntIv(expTy, expAl)
			}
		} else {
			if (scrutK == nil) {
				return alSym("clear")
			} else {
				return scrutK
			}
		}
	} else if (expTy == nil) {
		return alSym("num")
	} else {
		tk := xaoTypeTaintKind(expTy, expAl, map[any]any{}, 0)
		if (!(tk == nil)) {
			return tk
		} else if alTruthy(xaoTypeIsI64P(expTy, expAl)) {
			return alSym("non-int")
		} else {
			return xaoMkNonIntIv(expTy, expAl)
		}
	}
}

// Walk every alternative of an `or`-pattern under the same expected type and join variable entries across branches.
// local
func xaoPatWalkOr(alts any, expTy any, expAl any, isTop bool, scrutK any, ctors any, aliases any, acc any) any {
	if (alts == nil) {
		return acc
	} else {
		return xaoPatWalkOr(
			alTail(alts),
			expTy,
			expAl,
			isTop,
			scrutK,
			ctors,
			aliases,
			xaoPatWalk(alHead(alts), expTy, expAl, isTop, scrutK, ctors, aliases, acc),
		)
	}
}

// Walk a list of subpatterns that all share one expected element type (for `list` and homogeneous `vec` patterns).
// local
func xaoPatWalkHomog(pats any, elemTy any, elemAl any, ctors any, aliases any, acc any) any {
	if (pats == nil) {
		return acc
	} else {
		return xaoPatWalkHomog(
			alTail(pats),
			elemTy,
			elemAl,
			ctors,
			aliases,
			xaoPatWalk(alHead(pats), elemTy, elemAl, nil, nil, ctors, aliases, acc),
		)
	}
}

// Walk positional subpatterns against parallel field/tuple type expressions under `subst` and `field-al`.
// local
func xaoPatWalkFields(pats any, ftys any, subst any, fieldAl any, ctors any, aliases any, acc any) any {
	if (pats == nil) {
		return acc
	} else {
		fty := func() any { if (subst == nil) { return alHead(ftys) }; return xaoSubstTyVars(alHead(ftys), subst, 0) }()
		return xaoPatWalkFields(
			alTail(pats),
			alTail(ftys),
			subst,
			fieldAl,
			ctors,
			aliases,
			xaoPatWalk(alHead(pats), fty, fieldAl, nil, nil, ctors, aliases, acc),
		)
	}
}

// Walk a struct or ADT variant constructor pattern `(Ctor p1 ... pn)`: only concrete field types checked by the
// constructor at runtime can be fixnum-safe; declaration type parameters shadow aliases and map to `#(ty-unknown)`,
// and a raw all-`i64` struct binds every field as an exact `int` (its 64-bit slots exceed fix61).
// local
func xaoPatWalkCtor(hn string, args any, ctors any, aliases any, acc any) any {
	ci := func() any { if (ctors == nil) { return nil }; return alMapGetOr(ctors, hn, nil) }()
	if ((ci == nil) ||
		alEq(ci, alSym("ambiguous")) ||
		(!vecp(ci)) ||
		(!(xaoProperListLen(args) == xaoProperListLen(alAt(ci, 2))))) {
		return xaoPatTaintAllList(args, acc)
	} else {
		tparams := alAt(ci, 1)
		defAl := alAt(ci, 3)
		ftys0 := alAt(ci, 2)
		ftys := func() any { if (alEq(alAt(ci, 4), true) && (tparams == nil) && alTruthy(xaoRawI64FtysP(ftys0, defAl))) { return xaoIntFtys(ftys0, nil) }; return ftys0 }()
		subst := func() any { if (tparams == nil) { return nil }; return xaoBindTyUnknown(tparams, map[any]any{}) }()
		return xaoPatWalkFields(args, ftys, subst, defAl, ctors, aliases, acc)
	}
}

// Walk a `match` or `recv-match` pattern propagating runtime-checked field types top-down and collecting per-binder entries.
// List/pair/vec elements are not range-checked at runtime, so `cons`/`list`/`vec` subpatterns walk with unknown element type.
// local
func xaoPatWalk(pat any, expTy any, expAl any, isTop bool, scrutK any, ctors any, aliases any, acc any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat) || alTruthy(xaoFlFormP(pat))) {
		return acc
	} else if symbolp(pat) {
		low := stringDowncase(alStr(pat))
		if (alEqual(low, "_") || (alTruthy(isTop) && alEqual(low, "else"))) {
			return acc
		} else if ((!(ctors == nil)) &&
			alHas(ctors, low) &&
			alTruthy(func() any {
				ci := alGet(ctors, low)
				return (vecp(ci) && (alAt(ci, 4) == nil) && (alAt(ci, 2) == nil))
			}())) {
			return acc
		} else {
			return xaoPatAccPut(acc, pat, xaoPatVarEntry(expTy, expAl, isTop, scrutK))
		}
	} else if (!(pairp(pat) && alTruthy(xaoProperListP(pat)) && symbolp(alHead(pat)))) {
		return xaoPatTaintAllVars(pat, acc)
	} else {
		hn := stringDowncase(alStr(alHead(pat)))
		args := alTail(pat)
		if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return acc
		} else if alEqual(hn, ":") {
			return xaoT18PatWalkTy(args, ctors, aliases, acc)
		} else if alEqual(hn, "record") {
			return xaoT18PatWalkRec(args, ctors, aliases, acc)
		} else if alEqual(hn, "or") {
			return xaoPatWalkOr(args, expTy, expAl, isTop, scrutK, ctors, aliases, acc)
		} else if alEqual(hn, "cons") {
			if (!(alTruthy(xaoListLenEq(args, 2)))) {
				return xaoPatTaintAllList(args, acc)
			} else {
				return xaoPatWalkHomog(args, nil, nil, ctors, aliases, acc)
			}
		} else if (alEqual(hn, "list") || alEqual(hn, "vec")) {
			return xaoPatWalkHomog(args, nil, nil, ctors, aliases, acc)
		} else {
			return xaoPatWalkCtor(hn, args, ctors, aliases, acc)
		}
	}
}

// Apply per-variable match-binder entries from `acc` onto `iv` (`'clear` drops any outer fact).
// local
func xaoApplyPatEntries(ks []any, acc any, iv XaoSymAnyMap) XaoSymAnyMap {
	if (ks == nil) {
		return iv
	} else {
		v := alHead(ks)
		ent := alGet(acc, v)
		return xaoApplyPatEntries(
			alTail(ks),
			acc,
			func() any { if alEq(ent, alSym("clear")) { return alDel(iv, v) }; return alPut(iv, v, ent) }(),
		)
	}
}

// Update `iv` for one `match` or `recv-match` clause pattern using declared ADT/struct field types and fail-closed taint.
func xaoMatchClauseIv(pat any, scrut any, scrutK any, shadow any, iv XaoSymAnyMap, tctx any) XaoSymAnyMap {
	aliases := xaoTctxCallerAliases(tctx)
	ctors := xaoTctxCtors(tctx)
	scrutTy, scrutAl := func() any { if (scrut == nil) { return alValues(nil, aliases) }; return xaoExprStaticType(scrut, shadow, iv, aliases) }()
	acc := xaoPatWalk(pat, scrutTy, scrutAl, true, scrutK, ctors, aliases, map[any]any{})
	return xaoApplyPatEntries(mapKeys(acc), acc, iv)
}

// Push a list of expressions paired with a shared type environment `iv` onto the context-aware taint worklist.
// local
func xaoTaintPushList(xs any, iv any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaoTaintPushList(alTail(xs), iv, alCons(alCons(alHead(xs), iv), stk))
	}
}

// Push vector elements paired with `iv` onto the context-aware taint worklist.
// local
func xaoTaintPushVec(v any, idx int64, iv any, stk any) any {
	if (idx < 0) {
		return stk
	} else {
		return xaoTaintPushVec(v, alWrap((idx - 1)), iv, alCons(alCons(alAt(v, idx), iv), stk))
	}
}

// Push `let`/`par-let` binding RHSes paired with outer `iv` onto the context-aware taint worklist.
// local
func xaoTaintPushBindRhses(bnds any, iv any, stk any) any {
	if (bnds == nil) {
		return stk
	} else {
		b := alHead(bnds)
		return xaoTaintPushBindRhses(
			alTail(bnds),
			iv,
			func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(alCons(alHead(alTail(b)), iv), stk) }; return stk }(),
		)
	}
}

// Push `match` or `recv-match` clause guards and bodies with each clause's pattern-bound `civ` onto the taint worklist.
// local
func xaoTaintPushMatchClauses(clauses any, scrut any, scrutK any, recv bool, shadow any, iv0 any, tctx any, stk any) any {
	if (clauses == nil) {
		return stk
	} else {
		cl := alHead(clauses)
		if (!(pairp(cl) && alTruthy(xaoProperListP(cl)) && pairp(alTail(cl)))) {
			return xaoTaintPushMatchClauses(
				alTail(clauses),
				scrut,
				scrutK,
				recv,
				shadow,
				iv0,
				tctx,
				alCons(alCons(cl, iv0), stk),
			)
		} else if (alTruthy(recv) &&
			pairp(alHead(cl)) &&
			symbolp(alHead(alHead(cl))) &&
			alEqual(stringDowncase(alStr(alHead(alHead(cl)))), ":after")) {
			a0 := alHead(cl)
			s1 := xaoTaintPushList(alTail(cl), iv0, stk)
			s2 := func() any { if pairp(alTail(a0)) { return alCons(alCons(alHead(alTail(a0)), iv0), s1) }; return s1 }()
			return xaoTaintPushMatchClauses(alTail(clauses), scrut, scrutK, recv, shadow, iv0, tctx, s2)
		} else {
			pat, hasG, guard, body, _ := xaoSplitMatchClause(cl)
			civ := xaoMatchClauseIv(pat, scrut, scrutK, shadow, iv0, tctx)
			civ1 := func() any { if alTruthy(hasG) { return xaoIntvarsDelMutSyms(xaoCollectSetqVars(guard, nil), civ) }; return civ }()
			s0 := xaoT18TaintPushPatDflts(pat, iv0, stk)
			s1 := xaoTaintPushList(body, civ1, s0)
			s2 := func() any { if alTruthy(hasG) { return alCons(alCons(guard, civ), s1) }; return s1 }()
			return xaoTaintPushMatchClauses(alTail(clauses), scrut, scrutK, recv, shadow, iv0, tctx, s2)
		}
	}
}

// Step `let*` bindings sequentially for the context-aware taint scan, pushing each RHS under its prefix `iv` and body under the final `iv`.
// local
func xaoTaintPushLetstar(bnds any, body any, sh any, iv any, muts any, tctx any, stk any) any {
	if (bnds == nil) {
		return xaoTaintPushList(body, iv, stk)
	} else {
		b := alHead(bnds)
		vs := xaoBindVarSym(b)
		sh1 := func() any { if (vs == nil) { return sh }; return alPut(sh, vs, true) }()
		s1 := func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(alCons(alHead(alTail(b)), iv), stk) }; return stk }()
		iv0 := func() any { if (pairp(b) && pairp(alTail(b))) { return xaoIntvarsDelMutSyms(xaoCollectSetqVars(alHead(alTail(b)), nil), iv) }; return iv }()
		iv1 := xaoIntvarsDelMutSyms(muts, xaoBindUpdateIntvarsCtx(b, sh, iv0, tctx))
		return xaoTaintPushLetstar(alTail(bnds), body, sh1, iv1, muts, tctx, s1)
	}
}

// Context- and scope-aware scan for any `int` or `num` value inside an expression, tracking match pattern binders and
// inner `let`/`let*` rebindings so `(fx* (match b ((Wrap v) v)) 8)` fails closed while shadowed fixnum lets stay untainted.
// local
func xaoExprHasKindCtxLoop(stk []any, shadow any, tctx any, numOnly bool) bool {
	if (stk == nil) {
		return nil
	} else {
		it := alHead(stk)
		e := alHead(it)
		iv := alTail(it)
		rem := alTail(stk)
		if (pairp(e) && alTruthy(xaoProperListP(e)) && symbolp(alHead(e))) {
			hd := alHead(e)
			if (alEq(hd, alSym("match")) &&
				(xaoProperListLen(e) >= 2) &&
				alTruthy(xaoValidMatchClausesP(alTail(alTail(e))))) {
				scrut := alHead(alTail(e))
				scrutK := xaoScrutineePvarKindCtx(
					scrut,
					xaoExprMayBeNonIntCtxP(scrut, shadow, iv, tctx),
					shadow,
					iv,
					tctx,
				)
				iv0 := xaoIntvarsDelMutSyms(xaoCollectSetqVars(scrut, nil), iv)
				s1 := xaoTaintPushMatchClauses(alTail(alTail(e)), scrut, scrutK, nil, shadow, iv0, tctx, rem)
				return xaoExprHasKindCtxLoop(alCons(alCons(scrut, iv), s1), shadow, tctx, numOnly)
			} else if (alEq(hd, alSym("recv-match")) && (xaoProperListLen(e) >= 1)) {
				return xaoExprHasKindCtxLoop(
					xaoTaintPushMatchClauses(alTail(e), nil, alSym("num"), true, shadow, iv, tctx, rem),
					shadow,
					tctx,
					numOnly,
				)
			} else if (alEq(hd, alSym("if-some")) || alEq(hd, alSym("when-some"))) {
				return xaoExprHasKindCtxLoop(xaoT18TaintPushSome(e, shadow, iv, tctx, rem), shadow, tctx, numOnly)
			} else if (alEq(hd, alSym("if-match")) || alEq(hd, alSym("when-match"))) {
				return xaoExprHasKindCtxLoop(xaoT18TaintPushIfmatch(e, shadow, iv, tctx, rem), shadow, tctx, numOnly)
			} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let"))) &&
				(xaoProperListLen(e) >= 3) &&
				alTruthy(xaoProperListP(alHead(alTail(e)))) &&
				alTruthy(xaoValidLetBindsWithP(alHead(alTail(e)), nil, tctx))) {
				bnds := alHead(alTail(e))
				body := alTail(alTail(e))
				muts := xaoCollectSetqVarsList(body, xaoBindsRhsSetqSyms(bnds, nil))
				iv0 := xaoIntvarsDelMutSyms(muts, iv)
				_, biv0 := xaoLetUpdateEnvsCtx(bnds, shadow, iv0, shadow, iv0, tctx)
				biv := xaoIntvarsDelMutSyms(muts, biv0)
				s1 := xaoTaintPushList(body, biv, rem)
				s2 := xaoTaintPushBindRhses(bnds, iv0, s1)
				return xaoExprHasKindCtxLoop(s2, shadow, tctx, numOnly)
			} else if (alEq(hd, alSym("let*")) &&
				(xaoProperListLen(e) >= 3) &&
				alTruthy(xaoProperListP(alHead(alTail(e)))) &&
				alTruthy(xaoValidLetBindsWithP(alHead(alTail(e)), nil, tctx))) {
				bnds := alHead(alTail(e))
				body := alTail(alTail(e))
				muts := xaoCollectSetqVarsList(body, xaoBindsRhsSetqSyms(bnds, nil))
				iv0 := xaoIntvarsDelMutSyms(muts, iv)
				return xaoExprHasKindCtxLoop(
					xaoTaintPushLetstar(bnds, body, shadow, iv0, muts, tctx, rem),
					shadow,
					tctx,
					numOnly,
				)
			} else {
				return xaoExprHasKindCtxLoop(
					alCons(alCons(alHead(e), iv), alCons(alCons(alTail(e), iv), rem)),
					shadow,
					tctx,
					numOnly,
				)
			}
		} else if pairp(e) {
			return xaoExprHasKindCtxLoop(
				alCons(alCons(alHead(e), iv), alCons(alCons(alTail(e), iv), rem)),
				shadow,
				tctx,
				numOnly,
			)
		} else if vecp(e) {
			return xaoExprHasKindCtxLoop(
				xaoTaintPushVec(e, alWrap((alLen(e) - 1)), iv, rem),
				shadow,
				tctx,
				numOnly,
			)
		} else if (symbolp(e) &&
			(!(e == nil)) &&
			alTruthy(func() any { if alTruthy(numOnly) { return xaoVarIsNumTypedP(e, iv) }; return xaoVarIsNonfixTypedP(e, iv) }())) {
			return true
		} else {
			return xaoExprHasKindCtxLoop(rem, shadow, tctx, numOnly)
		}
	}
}

// Return true if an expression mentions any `int`/`num` value (including through nested match binders) under `shadow` and `tctx`.
func xaoExprHasNonfixTypedCtxP(e any, shadow any, intVars XaoSymAnyMap, tctx any) bool {
	return xaoExprHasKindCtxLoop([]any{alCons(e, intVars)}, shadow, tctx, nil)
}

// Return true if an expression mentions any `num` value (including through nested match binders) under `shadow` and `tctx`.
func xaoExprHasNumTypedCtxP(e any, shadow any, intVars XaoSymAnyMap, tctx any) bool {
	return xaoExprHasKindCtxLoop([]any{alCons(e, intVars)}, shadow, tctx, true)
}

// Return true if an expression mentions any value of declared static type `int`/`integer` or `num`/`number`.
func xaoExprHasNonfixTypedP(e any, intVars XaoSymAnyMap) bool {
	return xaoExprHasNonfixTypedCtxP(e, map[any]any{}, intVars, nil)
}

// Return true if an expression mentions any value of declared static type `num`/`number`.
func xaoExprHasNumTypedP(e any, intVars XaoSymAnyMap) bool {
	return xaoExprHasNumTypedCtxP(e, map[any]any{}, intVars, nil)
}

// Context-aware taint kind an expression forces on a binder capturing its value, including nested match expressions.
func xaoExprTaintKindCtx(e any, shadow any, intVars XaoSymAnyMap, tctx any) any {
	if (!(alTruthy(xaoExprHasNonfixTypedCtxP(e, shadow, intVars, tctx)))) {
		return nil
	} else if ((!(alTruthy(xaoExprHasNumTypedCtxP(e, shadow, intVars, tctx)))) &&
		alTruthy(xaoIntResultP(e, shadow, intVars))) {
		return alSym("exact-int")
	} else {
		return alSym("num")
	}
}

// Strictest fail-closed kind an expression forces on a binder that captures its value, so the `int`/`num` facts
// of the operands survive every binding form instead of decaying into a plain integer or non-int fact: nil when no
// `int` or `num` value is involved, `'exact-int` when no `num` value is involved and the expression provably
// produces an exact integer, and `'num` otherwise.
func xaoExprTaintKind(e any, shadow any, intVars XaoSymAnyMap) any {
	return xaoExprTaintKindCtx(e, shadow, intVars, nil)
}

// Context-aware scrutinee kind forcing `int`/`num` taint (including from nested match expressions) before `'non-int`.
func xaoScrutineePvarKindCtx(e any, mayBeNonInt bool, shadow any, intVars XaoSymAnyMap, tctx any) any {
	tk := xaoExprTaintKindCtx(e, shadow, intVars, tctx)
	if (!(tk == nil)) {
		return tk
	} else if alTruthy(mayBeNonInt) {
		return alSym("non-int")
	} else {
		return nil
	}
}

// Kind a scrutinee forces on every variable its match patterns bind: its `int`/`num` taint first (the strictest
// fact), then `'non-int` when the scrutinee may be a non-integer, else no fact at all.
func xaoScrutineePvarKind(e any, mayBeNonInt bool, shadow any, intVars XaoSymAnyMap) any {
	return xaoScrutineePvarKindCtx(e, mayBeNonInt, shadow, intVars, nil)
}

// Record one type-environment kind for a list of binder symbols.
func xaoIntvarsPutSyms(syms []any, k any, iv XaoSymAnyMap) XaoSymAnyMap {
	if (syms == nil) {
		return iv
	} else {
		s := alHead(syms)
		if symbolp(s) {
			return xaoIntvarsPutSyms(alTail(syms), k, alPut(iv, s, k))
		} else {
			return xaoIntvarsPutSyms(alTail(syms), k, iv)
		}
	}
}

// Bind match pattern variables with the kind their scrutinee forces: no fact, `'non-int`, or the scrutinee's
// fail-closed `int`/`num` taint, which a pattern variable must inherit so a fixnum rewrite cannot observe it.
func xaoIntvarsBindPatVars(pvars []any, k any, iv XaoSymAnyMap) XaoSymAnyMap {
	if (k == nil) {
		return xaoIntvarsDelSyms(pvars, iv)
	} else if alEq(k, alSym("non-int")) {
		return xaoIntvarsMarkNonIntSyms(pvars, iv)
	} else {
		return xaoIntvarsPutSyms(pvars, k, iv)
	}
}

// Return true if any law-matched substitution entry mentions an `int`- or `num`-typed value under `shadow` and `tctx`.
func xaoEnvHasNonfixTypedCtxP(ks any, env any, shadow any, intVars XaoSymAnyMap, tctx any) bool {
	if (ks == nil) {
		return nil
	} else if alTruthy(xaoExprHasNonfixTypedCtxP(alGet(env, alHead(ks)), shadow, intVars, tctx)) {
		return true
	} else {
		return xaoEnvHasNonfixTypedCtxP(alTail(ks), env, shadow, intVars, tctx)
	}
}

// Return true if any law-matched substitution entry mentions an `int`- or `num`-typed value.
func xaoEnvHasNonfixTypedP(ks any, env any, intVars XaoSymAnyMap) bool {
	return xaoEnvHasNonfixTypedCtxP(ks, env, map[any]any{}, intVars, nil)
}

// Context-aware T11 guard blocking non-exact-int-safe laws when any matched operand mentions an `int` or `num` value.
func xaoLawExactIntBlockedCtxP(rname any, ks any, env any, shadow any, intVars XaoSymAnyMap, tctx any) bool {
	return ((!alTruthy(xaoExactIntSafeLawP(rname))) &&
		alTruthy(xaoEnvHasNonfixTypedCtxP(ks, env, shadow, intVars, tctx)))
}

// Fail-closed T11 guard: a rewrite that is not certified sound over exact integers may not fire when any matched
// operand mentions an `int` or `num` value, since neither carries the fix61 range those rewrites reason with.
func xaoLawExactIntBlockedP(rname any, ks any, env any, intVars XaoSymAnyMap) bool {
	return xaoLawExactIntBlockedCtxP(rname, ks, env, map[any]any{}, intVars, nil)
}

// Push a list of expressions paired with a shared `(sh, iv)` environment onto the non-int analysis worklist.
func xaoPushNiExprs(xs any, sh any, iv any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaoPushNiExprs(alTail(xs), sh, iv, alCons([]any{alHead(xs), sh, iv}, stk))
	}
}

// Push result-position cond clause tails onto the non-int worklist and report whether a catch-all clause was seen.
func xaoPushNiCond(clauses any, sh any, iv any, stk any, hasCa any) any {
	if (clauses == nil) {
		return alCons(hasCa, stk)
	} else {
		cl := alHead(clauses)
		if (!(pairp(cl) && alTruthy(xaoProperListP(cl)))) {
			return alCons(nil, nil)
		} else {
			tst := alHead(cl)
			ca := alOr(
				hasCa,
				func() any {
					return alAnd(
						symbolp(tst),
						func() any {
							return alAnd((!(alHas(sh, tst))), func() any { return xaoCondMarkerP(tst) })
						},
					)
				},
			)
			return xaoPushNiCond(alTail(clauses), sh, iv, alCons([]any{xaoLastElem(cl), sh, iv}, stk), ca)
		}
	}
}

// Push result-position case clause tails onto the non-int worklist and report whether an else/t catch-all clause was seen.
func xaoPushNiCase(clauses any, sh any, iv any, stk any, hasCa any) any {
	if (clauses == nil) {
		return alCons(hasCa, stk)
	} else {
		cl := alHead(clauses)
		if (!(pairp(cl) && alTruthy(xaoProperListP(cl)) && pairp(alTail(cl)))) {
			return alCons(nil, nil)
		} else {
			ca := alOr(hasCa, func() any { return (alEq(alHead(cl), alSym("else")) || alEq(alHead(cl), true)) })
			return xaoPushNiCase(alTail(clauses), sh, iv, alCons([]any{xaoLastElem(alTail(cl)), sh, iv}, stk), ca)
		}
	}
}

// Push result-position match clause tails onto the non-int worklist, binding pattern vars with field-aware taint and types.
func xaoPushNiMatch(clauses any, scrut any, sh any, iv any, scrutK any, tctx any, stk any) any {
	if (clauses == nil) {
		return alCons(true, stk)
	} else {
		cl := alHead(clauses)
		if (!(pairp(cl) && alTruthy(xaoProperListP(cl)) && pairp(alTail(cl)))) {
			return alCons(nil, nil)
		} else {
			pat, _, _, body, _ := xaoSplitMatchClause(cl)
			if (body == nil) {
				return alCons(nil, nil)
			} else {
				pvars := xaoCollectMatchPatVars(pat, nil)
				csh := xaoShadowAddSyms(pvars, sh)
				civ := xaoMatchClauseIv(pat, scrut, scrutK, sh, iv, tctx)
				return xaoPushNiMatch(
					alTail(clauses),
					scrut,
					sh,
					iv,
					scrutK,
					tctx,
					alCons([]any{xaoLastElem(body), csh, civ}, stk),
				)
			}
		}
	}
}

// Propagate positional `'non-int` facts from `(values e1 ...)` into `bind`/`mv-let` binders, with declared `int`
// and `num` binders taking their fail-closed kind and untyped binders inheriting their value's `int`/`num` taint.
func xaoBindMvValuesLoop(vars any, vals any, shadow any, evalIv any, targetIv any, tctx any) any {
	if (vars == nil) {
		return targetIv
	} else {
		v := alHead(vars)
		ps := xaoParamSym(v)
		pt := xaoParamType(v)
		al := xaoTctxCallerAliases(tctx)
		dk := xaoDeclaredTypeKindAl(pt, al)
		hasVal := pairp(vals)
		tk := func() any { if alTruthy(hasVal) { return xaoExprTaintKindCtx(alHead(vals), shadow, evalIv, tctx) }; return nil }()
		nvals := func() any { if alTruthy(hasVal) { return alTail(vals) }; return nil }()
		if (ps == nil) {
			return xaoBindMvValuesLoop(alTail(vars), nvals, shadow, evalIv, targetIv, tctx)
		} else {
			iv1 := func() any {
				if (!(dk == nil)) {
					return alPut(targetIv, ps, dk)
				} else if (!(tk == nil)) {
					return alPut(targetIv, ps, tk)
				} else if alTruthy(xaoNonIntTypeP(pt)) {
					return alPut(targetIv, ps, xaoMkNonIntIv(pt, al))
				} else if (!alTruthy(hasVal)) {
					return alPut(targetIv, ps, alSym("non-int"))
				} else if (symbolp(alHead(vals)) && alTruthy(xaoIvkNonIntP(alMapGetOr(evalIv, alHead(vals), nil)))) {
					return alPut(targetIv, ps, alGet(evalIv, alHead(vals)))
				} else if alTruthy(xaoExprMayBeNonIntCtxP(alHead(vals), shadow, evalIv, tctx)) {
					return alPut(targetIv, ps, alSym("non-int"))
				} else {
					return alDel(targetIv, ps)
				}
			}()
			return xaoBindMvValuesLoop(alTail(vars), nvals, shadow, evalIv, iv1, tctx)
		}
	}
}

// Propagate non-int status and the `int`/`num` taint of a single-expression `bind`/`mv-let` RHS into its binders,
// with declared `int` and `num` binders keeping their own fail-closed kind.
func xaoBindMvSingleLoop(vars any, rhsNi bool, rhsTk any, targetIv any, aliases any) any {
	if (vars == nil) {
		return targetIv
	} else {
		v := alHead(vars)
		ps := xaoParamSym(v)
		pt := xaoParamType(v)
		dk := xaoDeclaredTypeKindAl(pt, aliases)
		if (ps == nil) {
			return xaoBindMvSingleLoop(alTail(vars), rhsNi, rhsTk, targetIv, aliases)
		} else {
			iv1 := func() any {
				if (!(dk == nil)) {
					return alPut(targetIv, ps, dk)
				} else if (!(rhsTk == nil)) {
					return alPut(targetIv, ps, rhsTk)
				} else if alTruthy(xaoNonIntTypeP(pt)) {
					return alPut(targetIv, ps, xaoMkNonIntIv(pt, aliases))
				} else if alTruthy(rhsNi) {
					return alPut(targetIv, ps, alSym("non-int"))
				} else {
					return alDel(targetIv, ps)
				}
			}()
			return xaoBindMvSingleLoop(alTail(vars), rhsNi, rhsTk, iv1, aliases)
		}
	}
}

// Update `target-iv` for `bind`/`mv-let` binders, propagating union/pid/non-int status precisely from `(values ...)` or single-expr RHS.
func xaoBindUpdateMvIntvars(vars any, rhs any, shadow any, evalIv any, targetIv any, tctx any) any {
	if (pairp(rhs) &&
		alTruthy(xaoProperListP(rhs)) &&
		alEq(alHead(rhs), alSym("values")) &&
		(!(alHas(shadow, alSym("values"))))) {
		return xaoBindMvValuesLoop(vars, alTail(rhs), shadow, evalIv, targetIv, tctx)
	} else {
		return xaoBindMvSingleLoop(
			vars,
			xaoExprMayBeNonIntCtxP(rhs, shadow, evalIv, tctx),
			xaoExprTaintKindCtx(rhs, shadow, evalIv, tctx),
			targetIv,
			xaoTctxCallerAliases(tctx),
		)
	}
}

// Conservative tail-recursive worklist checking whether an expression may evaluate to a non-integer value under type/effect context `tctx`.
func xaoExprMayBeNonIntLoopCtx(stk any, tctx any) bool {
	if (stk == nil) {
		return nil
	} else {
		item := alHead(stk)
		e := alAt(item, 0)
		sh := alAt(item, 1)
		iv := alAt(item, 2)
		rem := alTail(stk)
		if alTruthy(xaoIntLitP(e)) {
			return xaoExprMayBeNonIntLoopCtx(rem, tctx)
		} else if ((e == nil) || alEq(e, true) || stringp(e) || f64p(e) || alTruthy(xaoFlFormP(e))) {
			return true
		} else if symbolp(e) {
			k := alMapGetOr(iv, e, nil)
			if (alTruthy(xaoIvkNonIntP(k)) || alTruthy(xaoIvkListP(k)) || alEq(k, alSym("num"))) {
				return true
			} else {
				return xaoExprMayBeNonIntLoopCtx(rem, tctx)
			}
		} else if (!(pairp(e) && alTruthy(xaoProperListP(e)) && symbolp(alHead(e)))) {
			return true
		} else {
			hd := alHead(e)
			args := alTail(e)
			if alTruthy(xaoIntResultP(e, sh, iv)) {
				return xaoExprMayBeNonIntLoopCtx(rem, tctx)
			} else if alHas(sh, hd) {
				return true
			} else if alEq(hd, alSym("if")) {
				if alTruthy(xaoListLenEq(args, 3)) {
					return xaoExprMayBeNonIntLoopCtx(
						alCons([]any{alHead(alTail(args)), sh, iv}, alCons([]any{nth(2, args), sh, iv}, rem)),
						tctx,
					)
				} else {
					return true
				}
			} else if (alEq(hd, alSym("progn")) || alEq(hd, alSym("with-arena")) || alEq(hd, alSym("catch-return"))) {
				if pairp(args) {
					return xaoExprMayBeNonIntLoopCtx(alCons([]any{xaoLastElem(args), sh, iv}, rem), tctx)
				} else {
					return true
				}
			} else if alEq(hd, alSym("or")) {
				if pairp(args) {
					return xaoExprMayBeNonIntLoopCtx(xaoPushNiExprs(args, sh, iv, rem), tctx)
				} else {
					return true
				}
			} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let"))) &&
				(xaoProperListLen(e) >= 3) &&
				alTruthy(xaoProperListP(alHead(alTail(e)))) &&
				alTruthy(xaoValidLetBindsWithP(alHead(alTail(e)), nil, tctx))) {
				bnds := alHead(alTail(e))
				body := alTail(alTail(e))
				muts := xaoCollectSetqVarsList(body, xaoBindsRhsSetqSyms(bnds, nil))
				iv0 := xaoIntvarsDelMutSyms(muts, iv)
				bsh, biv0 := xaoLetUpdateEnvsCtx(bnds, sh, iv0, sh, iv0, tctx)
				biv := xaoIntvarsDelMutSyms(muts, biv0)
				return xaoExprMayBeNonIntLoopCtx(alCons([]any{xaoLastElem(body), bsh, biv}, rem), tctx)
			} else if (alEq(hd, alSym("let*")) &&
				(xaoProperListLen(e) >= 3) &&
				alTruthy(xaoProperListP(alHead(alTail(e)))) &&
				alTruthy(xaoValidLetBindsWithP(alHead(alTail(e)), nil, tctx))) {
				bnds := alHead(alTail(e))
				body := alTail(alTail(e))
				muts := xaoCollectSetqVarsList(body, xaoBindsRhsSetqSyms(bnds, nil))
				iv0 := xaoIntvarsDelMutSyms(muts, iv)
				bsh, biv := xaoLetstarFinalEnvsCtx(bnds, sh, iv0, muts, tctx)
				return xaoExprMayBeNonIntLoopCtx(alCons([]any{xaoLastElem(body), bsh, biv}, rem), tctx)
			} else if ((alEq(hd, alSym("bind")) || alEq(hd, alSym("mv-let"))) &&
				(xaoProperListLen(e) >= 4) &&
				alTruthy(xaoProperListP(alHead(alTail(e)))) &&
				alTruthy(xaoValidTypedBindersWithP(alHead(alTail(e)), tctx))) {
				vars := alHead(alTail(e))
				rhs := nth(2, e)
				body := alTail(alTail(alTail(e)))
				bsh := xaoShadowAddParams(vars, sh)
				iv0 := xaoIntvarsDelMutSyms(xaoCollectSetqVars(rhs, nil), iv)
				biv := xaoBindUpdateMvIntvars(vars, rhs, sh, iv, iv0, tctx)
				return xaoExprMayBeNonIntLoopCtx(alCons([]any{xaoLastElem(body), bsh, biv}, rem), tctx)
			} else if alEq(hd, alSym("cond")) {
				r := xaoPushNiCond(args, sh, iv, rem, nil)
				if alTruthy(alHead(r)) {
					return xaoExprMayBeNonIntLoopCtx(alTail(r), tctx)
				} else {
					return true
				}
			} else if (alEq(hd, alSym("case")) && pairp(args)) {
				iv0 := xaoIntvarsDelMutSyms(xaoCollectSetqVars(alHead(args), nil), iv)
				r := xaoPushNiCase(alTail(args), sh, iv0, rem, nil)
				if alTruthy(alHead(r)) {
					return xaoExprMayBeNonIntLoopCtx(alTail(r), tctx)
				} else {
					return true
				}
			} else if (alEq(hd, alSym("match")) && pairp(args) && pairp(alTail(args))) {
				scrut := alHead(args)
				scrutK := xaoScrutineePvarKindCtx(scrut, xaoExprMayBeNonIntCtxP(scrut, sh, iv, tctx), sh, iv, tctx)
				iv0 := xaoIntvarsDelMutSyms(xaoCollectSetqVars(scrut, nil), iv)
				r := xaoPushNiMatch(alTail(args), scrut, sh, iv0, scrutK, tctx, rem)
				if alTruthy(alHead(r)) {
					return xaoExprMayBeNonIntLoopCtx(alTail(r), tctx)
				} else {
					return true
				}
			} else if (alEq(hd, alSym("if-some")) || alEq(hd, alSym("when-some"))) {
				r := xaoT18NiPushSome(e, sh, iv, tctx, rem)
				if alTruthy(alHead(r)) {
					return xaoExprMayBeNonIntLoopCtx(alTail(r), tctx)
				} else {
					return true
				}
			} else if (alEq(hd, alSym("if-match")) || alEq(hd, alSym("when-match"))) {
				r := xaoT18NiPushIfmatch(e, sh, iv, tctx, rem)
				if alTruthy(alHead(r)) {
					return xaoExprMayBeNonIntLoopCtx(alTail(r), tctx)
				} else {
					return true
				}
			} else {
				return true
			}
		}
	}
}

// Return true if an expression may evaluate to a non-i64 value under type/effect context `tctx`.
func xaoExprMayBeNonIntCtxP(e any, shadow any, intVars XaoSymAnyMap, tctx any) bool {
	return xaoExprMayBeNonIntLoopCtx([]any{[]any{e, shadow, intVars}}, tctx)
}

// Return true if an expression may evaluate to a non-i64 value (default empty type context).
func xaoExprMayBeNonIntP(e any, shadow any, intVars XaoSymAnyMap) bool {
	return xaoExprMayBeNonIntLoopCtx([]any{[]any{e, shadow, intVars}}, nil)
}

// Return true if any law-matched substitution entry maps to a potentially non-i64 expression under `shadow`, `int-vars`, and `tctx`.
func xaoEnvHasNonIntCtxP(ks any, env any, shadow any, intVars XaoSymAnyMap, tctx any) bool {
	if (ks == nil) {
		return nil
	} else if alTruthy(xaoExprMayBeNonIntCtxP(alGet(env, alHead(ks)), shadow, intVars, tctx)) {
		return true
	} else {
		return xaoEnvHasNonIntCtxP(alTail(ks), env, shadow, intVars, tctx)
	}
}

// Return true if any law-matched substitution entry maps to a potentially non-i64 expression under `shadow` and `int-vars`.
func xaoEnvHasNonIntP(ks any, env any, shadow any, intVars XaoSymAnyMap) bool {
	return xaoEnvHasNonIntCtxP(ks, env, shadow, intVars, nil)
}

// Static-type guard for one law instance under type/effect context `tctx`. The T11 exact-int gate runs first: an
// `int` or `num` operand carries no fix61 range, so every rewrite outside the exact-integer-safe set fails closed.
func xaoLawTypeOkKCtxP(rname any, env any, res any, shadow any, intVars XaoSymAnyMap, k any, tctx any) bool {
	if alTruthy(xaoLawExactIntBlockedCtxP(rname, mapKeys(env), env, shadow, intVars, tctx)) {
		return nil
	} else if (alTruthy(xaoI64LawP(rname)) &&
		alTruthy(xaoEnvHasNonIntCtxP(mapKeys(env), env, shadow, intVars, tctx))) {
		return nil
	} else if alEq(k, alSym("untyped")) {
		return true
	} else if alTruthy(xaoTypeNarrowingLawP(rname)) {
		return xaoRootNarrowOkP(rname, env, res, shadow, intVars, k)
	} else if alEq(rname, alSym("if-true")) {
		return (alHas(env, alSym("a")) &&
			alHas(env, alSym("b")) &&
			alTruthy(xaoIfDropOkP(alGet(env, alSym("a")), alGet(env, alSym("b")), shadow, intVars)))
	} else if alEq(rname, alSym("if-false")) {
		return (alHas(env, alSym("a")) &&
			alHas(env, alSym("b")) &&
			alTruthy(xaoIfDropOkP(alGet(env, alSym("b")), alGet(env, alSym("a")), shadow, intVars)))
	} else {
		return true
	}
}

// Static-type guard for one law instance (default empty type context).
func xaoLawTypeOkKP(rname any, env any, res any, shadow any, intVars XaoSymAnyMap, k any) bool {
	return xaoLawTypeOkKCtxP(rname, env, res, shadow, intVars, k, nil)
}

// Independently verify a single root-level rewrite step (const-fold or forward/backward law) with full guards.
func xaoVerifyRootStep(subFrom any, subTo any, ruleName any, dir any, lawMap any, impureFns any, shadow any, intVars any) any {
	return xaoVerifyRootStepKCtx(
		subFrom,
		subTo,
		ruleName,
		dir,
		lawMap,
		impureFns,
		shadow,
		intVars,
		nil,
		nil,
	)
}

// Root step verifier under type mode `k` and effect/alias context `tctx`.
func xaoVerifyRootStepKCtx(subFrom any, subTo any, ruleName any, dir any, lawMap any, impureFns any, shadow any, intVars any, k any, tctx any) any {
	if alEq(ruleName, alSym("const-fold")) {
		if (alEq(dir, alSym("fwd")) &&
			pairp(subFrom) &&
			alTruthy(xaoListLenEq(subFrom, 3)) &&
			symbolp(alHead(subFrom)) &&
			(!(alHas(shadow, alHead(subFrom))))) {
			ev0 := xaoEvalConstFold(nth(0, subFrom), nth(1, subFrom), nth(2, subFrom))
			ev := func() any { if (alTruthy(alHead(ev0)) || (!(alEq(k, alSym("i64")) || alEq(k, alSym("untyped"))))) { return ev0 }; return xaoEvalGenericFold(nth(0, subFrom), nth(1, subFrom), nth(2, subFrom)) }()
			return alAnd(alHead(ev), func() any { return (numberp(subTo) && alEqual(alTail(ev), subTo)) })
		} else {
			return nil
		}
	} else if (!(alHas(lawMap, ruleName))) {
		return nil
	} else {
		law := alGet(lawMap, ruleName)
		if (alTruthy(xaoPatUsesShadowP(xaoLawLhs(law), shadow)) ||
			alTruthy(xaoPatUsesShadowP(xaoLawRhs(law), shadow))) {
			return nil
		} else if alEq(dir, alSym("fwd")) {
			m := xaoMatchSexp(xaoLawLhs(law), subFrom, map[any]any{})
			if (m == nil) {
				return nil
			} else {
				env := alTail(m)
				if (!(alTruthy(xaoCheckEnvPureCtx(xaoLawFwdPure(law), env, impureFns, shadow, tctx)) &&
					alTruthy(xaoCheckEnvReqsCtx(xaoLawFwdReqs(law), env, shadow, intVars, tctx)) &&
					alTruthy(xaoLawTypeOkKCtxP(ruleName, env, subTo, shadow, intVars, k, tctx)))) {
					return nil
				} else {
					inst := xaoSubstSexp(xaoLawRhs(law), env)
					return alAnd(alHead(inst), func() any { return alEqual(alTail(inst), subTo) })
				}
			}
		} else if (alEq(dir, alSym("bwd")) && alTruthy(xaoLawBidi(law))) {
			m := xaoMatchSexp(xaoLawRhs(law), subFrom, map[any]any{})
			if (m == nil) {
				return nil
			} else {
				env := alTail(m)
				if (!(alTruthy(xaoCheckEnvPureCtx(xaoLawBwdPure(law), env, impureFns, shadow, tctx)) &&
					alTruthy(xaoCheckEnvReqsCtx(xaoLawBwdReqs(law), env, shadow, intVars, tctx)) &&
					alTruthy(xaoLawTypeOkKCtxP(ruleName, env, subTo, shadow, intVars, k, tctx)))) {
					return nil
				} else {
					inst := xaoSubstSexp(xaoLawLhs(law), env)
					return alAnd(alHead(inst), func() any { return alEqual(alTail(inst), subTo) })
				}
			}
		} else {
			return nil
		}
	}
}

// Root step verifier under type mode k (see xao-law-type-ok-k-p) without extra effect/alias context.
func xaoVerifyRootStepK(subFrom any, subTo any, ruleName any, dir any, lawMap any, impureFns any, shadow any, intVars any, k any) any {
	return xaoVerifyRootStepKCtx(subFrom, subTo, ruleName, dir, lawMap, impureFns, shadow, intVars, k, nil)
}

// Find exact single differing pair in two equal-length lists; returns (nil) if 0 or >1 diffs,
// or (cons t (cons a b)) if exactly 1 diff.
func xaoFindSingleDiffLoop(xs any, ys any, found any) any {
	if ((xs == nil) && (ys == nil)) {
		if (found == nil) {
			return nil
		} else {
			return alCons(true, found)
		}
	} else if ((!pairp(xs)) || (!pairp(ys))) {
		return nil
	} else if alEqual(alHead(xs), alHead(ys)) {
		return xaoFindSingleDiffLoop(alTail(xs), alTail(ys), found)
	} else if (!(found == nil)) {
		return nil
	} else {
		return xaoFindSingleDiffLoop(alTail(xs), alTail(ys), alCons(alHead(xs), alHead(ys)))
	}
}

// Find the unique differing binding RHS between two structurally identical let binding lists.
func xaoFindSingleBindDiff(b1 any, b2 any, found any) any {
	if ((b1 == nil) && (b2 == nil)) {
		if (found == nil) {
			return nil
		} else {
			return alCons(true, found)
		}
	} else if ((!pairp(b1)) || (!pairp(b2))) {
		return nil
	} else {
		p1 := alHead(b1)
		p2 := alHead(b2)
		if (!(pairp(p1) &&
			pairp(p2) &&
			alTruthy(xaoListLenEq(p1, 2)) &&
			alTruthy(xaoListLenEq(p2, 2)) &&
			alEqual(alHead(p1), alHead(p2)))) {
			return nil
		} else if alEqual(alHead(alTail(p1)), alHead(alTail(p2))) {
			return xaoFindSingleBindDiff(alTail(b1), alTail(b2), found)
		} else if (!(found == nil)) {
			return nil
		} else {
			return xaoFindSingleBindDiff(alTail(b1), alTail(b2), alCons(alHead(alTail(p1)), alHead(alTail(p2))))
		}
	}
}

// Infer fix/int/list/non-int type knowledge for a binding under `tctx`, respecting declared non-int annotations and RHS non-int propagation.
// A declared `int` or `num` binder keeps its fail-closed kind, and an untyped binder inherits the `int`/`num` taint
// of its RHS, so neither can be refined into a fixnum fact by the shape of the right-hand side.
func xaoBindUpdateIntvarsIntoCtx(b any, shadow any, evalIv any, targetIv any, tctx any) any {
	vs := xaoBindVarSym(b)
	if (vs == nil) {
		return targetIv
	} else {
		hasRhs := alAnd(pairp(b), func() any { return xaoListLenEq(b, 2) })
		bt := xaoBindVarType(b)
		al := xaoTctxCallerAliases(tctx)
		dk := xaoDeclaredTypeKindAl(bt, al)
		tk := func() any { if alTruthy(hasRhs) { return xaoExprTaintKindCtx(alHead(alTail(b)), shadow, evalIv, tctx) }; return nil }()
		if (!(dk == nil)) {
			return alPut(targetIv, vs, dk)
		} else if alTruthy(xaoNonIntTypeP(bt)) {
			if (alTruthy(hasRhs) &&
				alTruthy(xaoListTypeP(bt)) &&
				alTruthy(xaoListResultP(alHead(alTail(b)), shadow, evalIv))) {
				return alPut(targetIv, vs, xaoMkListIv(bt, al))
			} else {
				return alPut(targetIv, vs, xaoMkNonIntIv(bt, al))
			}
		} else if (!(tk == nil)) {
			return alPut(targetIv, vs, tk)
		} else if (alTruthy(hasRhs) && alTruthy(xaoFixResultP(alHead(alTail(b)), shadow, evalIv))) {
			return alPut(targetIv, vs, alSym("fix"))
		} else if (alTruthy(hasRhs) && alTruthy(xaoIntResultP(alHead(alTail(b)), shadow, evalIv))) {
			return alPut(targetIv, vs, alSym("int"))
		} else if (alTruthy(hasRhs) && alTruthy(xaoListResultP(alHead(alTail(b)), shadow, evalIv))) {
			if (symbolp(alHead(alTail(b))) &&
				alTruthy(xaoIvkListP(alMapGetOr(evalIv, alHead(alTail(b)), nil)))) {
				return alPut(targetIv, vs, alGet(evalIv, alHead(alTail(b))))
			} else {
				return alPut(targetIv, vs, alSym("list"))
			}
		} else if (alTruthy(hasRhs) &&
			symbolp(alHead(alTail(b))) &&
			alTruthy(xaoIvkNonIntP(alMapGetOr(evalIv, alHead(alTail(b)), nil)))) {
			return alPut(targetIv, vs, alGet(evalIv, alHead(alTail(b))))
		} else if (alTruthy(hasRhs) && alTruthy(xaoExprMayBeNonIntCtxP(alHead(alTail(b)), shadow, evalIv, tctx))) {
			return alPut(targetIv, vs, alSym("non-int"))
		} else {
			return alDel(targetIv, vs)
		}
	}
}

// Infer fix/int/list/non-int type knowledge for a binding without extra effect/alias context.
func xaoBindUpdateIntvarsInto(b any, shadow any, evalIv any, targetIv any) any {
	return xaoBindUpdateIntvarsIntoCtx(b, shadow, evalIv, targetIv, nil)
}

// Update an integer/list type environment in place from one let* binding under `tctx`.
func xaoBindUpdateIntvarsCtx(b any, shadow any, iv any, tctx any) any {
	return xaoBindUpdateIntvarsIntoCtx(b, shadow, iv, iv, tctx)
}

// Update an integer/list type environment in place from one let* binding.
func xaoBindUpdateIntvars(b any, shadow any, iv any) any {
	return xaoBindUpdateIntvarsIntoCtx(b, shadow, iv, iv, nil)
}

// Extend shadow and type environments for a parallel let/par-let body under `tctx`.
func xaoLetUpdateEnvsCtx(binds any, shadow any, iv any, bsh any, biv any, tctx any) (any, any) {
	if (binds == nil) {
		return bsh, biv
	} else {
		b := alHead(binds)
		vs := xaoBindVarSym(b)
		if (vs == nil) {
			return xaoLetUpdateEnvsCtx(alTail(binds), shadow, iv, bsh, biv, tctx)
		} else {
			return xaoLetUpdateEnvsCtx(
				alTail(binds),
				shadow,
				iv,
				alPut(bsh, vs, true),
				xaoBindUpdateIntvarsIntoCtx(b, shadow, iv, biv, tctx),
				tctx,
			)
		}
	}
}

// Extend shadow and type environments for a parallel let/par-let body using the outer evaluation scope.
func xaoLetUpdateEnvs(binds any, shadow any, iv any, bsh any, biv any) any {
	return xaoLetUpdateEnvsCtx(binds, shadow, iv, bsh, biv, nil)
}

// Advance shadow and type environments through sequential let* bindings up to a target binding.
func xaoLetstarStepEnvs(binds any, targetB any, shadow any, iv any) (any, any) {
	if (binds == nil) {
		return shadow, iv
	} else {
		b := alHead(binds)
		vs := xaoBindVarSym(b)
		if alEqual(b, targetB) {
			return shadow, iv
		} else {
			sh1 := func() any { if (vs == nil) { return shadow }; return alPut(shadow, vs, true) }()
			iv1 := xaoBindUpdateIntvars(b, shadow, iv)
			return xaoLetstarStepEnvs(alTail(binds), targetB, sh1, iv1)
		}
	}
}

// Find the single differing expression in two lists while invalidating type facts for preceding setq mutations.
func xaoFindSingleDiffPrefix(xs any, ys any, iv any, found any) any {
	if ((xs == nil) && (ys == nil)) {
		if (found == nil) {
			return nil
		} else {
			return alCons(true, found)
		}
	} else if ((!pairp(xs)) || (!pairp(ys))) {
		return nil
	} else if alEqual(alHead(xs), alHead(ys)) {
		iv1 := func() any { if (found == nil) { return xaoIntvarsDelMutSyms(xaoCollectSetqVars(alHead(xs), nil), iv) }; return iv }()
		return xaoFindSingleDiffPrefix(alTail(xs), alTail(ys), iv1, found)
	} else if (!(found == nil)) {
		return nil
	} else {
		return xaoFindSingleDiffPrefix(alTail(xs), alTail(ys), iv, []any{alHead(xs), alHead(ys), iv})
	}
}

// Find the single differing binding RHS while invalidating type facts for earlier binding setqs.
func xaoFindSingleBindDiffIv(b1 any, b2 any, iv any, found any) any {
	if ((b1 == nil) && (b2 == nil)) {
		if (found == nil) {
			return nil
		} else {
			return alCons(true, found)
		}
	} else if ((!pairp(b1)) || (!pairp(b2))) {
		return nil
	} else {
		p1 := alHead(b1)
		p2 := alHead(b2)
		if (!(pairp(p1) &&
			pairp(p2) &&
			alTruthy(xaoListLenEq(p1, 2)) &&
			alTruthy(xaoListLenEq(p2, 2)) &&
			alEqual(alHead(p1), alHead(p2)))) {
			return nil
		} else if alEqual(alHead(alTail(p1)), alHead(alTail(p2))) {
			iv1 := func() any { if (found == nil) { return xaoIntvarsDelMutSyms(xaoCollectSetqVars(alHead(alTail(p1)), nil), iv) }; return iv }()
			return xaoFindSingleBindDiffIv(alTail(b1), alTail(b2), iv1, found)
		} else if (!(found == nil)) {
			return nil
		} else {
			return xaoFindSingleBindDiffIv(
				alTail(b1),
				alTail(b2),
				iv,
				[]any{alHead(alTail(p1)), alHead(alTail(p2)), iv},
			)
		}
	}
}

// Find the single differing let* binding RHS while tracking sequential shadowing, setq invalidation, and `tctx`.
func xaoFindLetstarBindDiffCtx(b1 any, b2 any, shadow any, iv any, muts any, found any, tctx any) any {
	if ((b1 == nil) && (b2 == nil)) {
		if (found == nil) {
			return nil
		} else {
			return alCons(true, found)
		}
	} else if ((!pairp(b1)) || (!pairp(b2))) {
		return nil
	} else {
		p1 := alHead(b1)
		p2 := alHead(b2)
		if (!(pairp(p1) &&
			pairp(p2) &&
			alTruthy(xaoListLenEq(p1, 2)) &&
			alTruthy(xaoListLenEq(p2, 2)) &&
			alEqual(alHead(p1), alHead(p2)))) {
			return nil
		} else if alEqual(alHead(alTail(p1)), alHead(alTail(p2))) {
			vs := xaoBindVarSym(p1)
			sh1 := func() any { if (vs == nil) { return shadow }; return alPut(shadow, vs, true) }()
			iv0 := xaoIntvarsDelMutSyms(xaoCollectSetqVars(alHead(alTail(p1)), nil), iv)
			iv1 := xaoIntvarsDelMutSyms(muts, xaoBindUpdateIntvarsCtx(p1, shadow, iv0, tctx))
			return xaoFindLetstarBindDiffCtx(alTail(b1), alTail(b2), sh1, iv1, muts, found, tctx)
		} else if (!(found == nil)) {
			return nil
		} else {
			rec := []any{alHead(alTail(p1)), alHead(alTail(p2)), shadow, iv}
			return xaoFindLetstarBindDiffCtx(alTail(b1), alTail(b2), shadow, iv, muts, rec, tctx)
		}
	}
}

// Find the single differing let* binding RHS without extra effect/alias context.
func xaoFindLetstarBindDiff(b1 any, b2 any, shadow any, iv any, muts any, found any) any {
	return xaoFindLetstarBindDiffCtx(b1, b2, shadow, iv, muts, found, nil)
}

// Compute the shadow and type environments active in a let* body after all sequential bindings under `tctx`.
func xaoLetstarFinalEnvsCtx(binds any, shadow any, iv any, muts any, tctx any) (any, any) {
	if (binds == nil) {
		return shadow, iv
	} else {
		b := alHead(binds)
		vs := xaoBindVarSym(b)
		sh1 := func() any { if (vs == nil) { return shadow }; return alPut(shadow, vs, true) }()
		iv0 := func() any { if (pairp(b) && pairp(alTail(b))) { return xaoIntvarsDelMutSyms(xaoCollectSetqVars(alHead(alTail(b)), nil), iv) }; return iv }()
		iv1 := xaoIntvarsDelMutSyms(muts, xaoBindUpdateIntvarsCtx(b, shadow, iv0, tctx))
		return xaoLetstarFinalEnvsCtx(alTail(binds), sh1, iv1, muts, tctx)
	}
}

// Compute the shadow and type environments active in a let* body after all sequential bindings.
func xaoLetstarFinalEnvs(binds any, shadow any, iv any, muts any) any {
	return xaoLetstarFinalEnvsCtx(binds, shadow, iv, muts, nil)
}

// Collect all variables mutated by setq inside the RHS expressions of a binding list.
func xaoBindsRhsSetqSyms(binds any, acc any) any {
	if (binds == nil) {
		return acc
	} else {
		b := alHead(binds)
		if (pairp(b) && pairp(alTail(b))) {
			return xaoBindsRhsSetqSyms(alTail(binds), xaoCollectSetqVars(alHead(alTail(b)), acc))
		} else {
			return xaoBindsRhsSetqSyms(alTail(binds), acc)
		}
	}
}

// Congruence step under let/par-let: either the bindings are unchanged and one body form differs (verified
// under the parallel-binding envs) or the body is unchanged and exactly one binding RHS differs.
func xaoVstepLet(from any, to_2 any, ruleName any, dir any, lawMap any, impureFns any, shadow any, intVars any, tctx any) any {
	b1 := alHead(alTail(from))
	b2 := alHead(alTail(to_2))
	body1 := alTail(alTail(from))
	body2 := alTail(alTail(to_2))
	if alEqual(b1, b2) {
		if (!(alTruthy(xaoProperListP(b1)) && alTruthy(xaoValidLetBindsWithP(b1, nil, tctx)))) {
			return nil
		} else {
			muts := xaoCollectSetqVarsList(body1, xaoBindsRhsSetqSyms(b1, nil))
			iv0 := xaoIntvarsDelMutSyms(muts, intVars)
			bsh, biv0 := xaoLetUpdateEnvsCtx(b1, shadow, iv0, shadow, iv0, tctx)
			biv := xaoIntvarsDelMutSyms(muts, biv0)
			d := xaoFindSingleDiffPrefix(body1, body2, biv, nil)
			return alAnd(
				(!(d == nil)),
				func() any {
					return func() any {
						rec := alTail(d)
						return xaoVerifyOneStepCtxEff(
							alAt(rec, 0),
							alAt(rec, 1),
							ruleName,
							dir,
							lawMap,
							impureFns,
							bsh,
							alAt(rec, 2),
							tctx,
						)
					}()
				},
			)
		}
	} else if alEqual(body1, body2) {
		if (!(alTruthy(xaoProperListP(b1)) && alTruthy(xaoValidLetBindsWithP(b1, nil, tctx)))) {
			return nil
		} else {
			muts := xaoCollectSetqVarsList(body1, xaoBindsRhsSetqSyms(b1, nil))
			iv0 := xaoIntvarsDelMutSyms(muts, intVars)
			d := xaoFindSingleBindDiffIv(b1, b2, iv0, nil)
			return alAnd(
				(!(d == nil)),
				func() any {
					return func() any {
						rec := alTail(d)
						return xaoVerifyOneStepCtxEff(
							alAt(rec, 0),
							alAt(rec, 1),
							ruleName,
							dir,
							lawMap,
							impureFns,
							shadow,
							alAt(rec, 2),
							tctx,
						)
					}()
				},
			)
		}
	} else {
		return nil
	}
}

// Congruence step under let*: one body form differs under the final sequential envs, or exactly one
// binding RHS differs under the envs of the bindings before it.
func xaoVstepLetstar(from any, to_2 any, ruleName any, dir any, lawMap any, impureFns any, shadow any, intVars any, tctx any) any {
	b1 := alHead(alTail(from))
	b2 := alHead(alTail(to_2))
	body1 := alTail(alTail(from))
	body2 := alTail(alTail(to_2))
	if alEqual(b1, b2) {
		if (!(alTruthy(xaoProperListP(b1)) && alTruthy(xaoValidLetBindsWithP(b1, nil, tctx)))) {
			return nil
		} else {
			muts := xaoCollectSetqVarsList(body1, xaoBindsRhsSetqSyms(b1, nil))
			iv0 := xaoIntvarsDelMutSyms(muts, intVars)
			bsh, biv := xaoLetstarFinalEnvsCtx(b1, shadow, iv0, muts, tctx)
			d := xaoFindSingleDiffPrefix(body1, body2, biv, nil)
			return alAnd(
				(!(d == nil)),
				func() any {
					return func() any {
						rec := alTail(d)
						return xaoVerifyOneStepCtxEff(
							alAt(rec, 0),
							alAt(rec, 1),
							ruleName,
							dir,
							lawMap,
							impureFns,
							bsh,
							alAt(rec, 2),
							tctx,
						)
					}()
				},
			)
		}
	} else if alEqual(body1, body2) {
		if (!(alTruthy(xaoProperListP(b1)) && alTruthy(xaoValidLetBindsWithP(b1, nil, tctx)))) {
			return nil
		} else {
			muts := xaoCollectSetqVarsList(body1, xaoBindsRhsSetqSyms(b1, nil))
			iv0 := xaoIntvarsDelMutSyms(muts, intVars)
			d := xaoFindLetstarBindDiffCtx(b1, b2, shadow, iv0, muts, nil, tctx)
			return alAnd(
				(!(d == nil)),
				func() any {
					return func() any {
						rec := alTail(d)
						return xaoVerifyOneStepCtxEff(
							alAt(rec, 0),
							alAt(rec, 1),
							ruleName,
							dir,
							lawMap,
							impureFns,
							alAt(rec, 2),
							alAt(rec, 3),
							tctx,
						)
					}()
				},
			)
		}
	} else {
		return nil
	}
}

// Congruence step under lambda: params and return prefix must match, and one body form differs under the
// param-shadowed envs.
func xaoVstepLambda(from any, to_2 any, ruleName any, dir any, lawMap any, impureFns any, shadow any, intVars any, tctx any) any {
	if (!((xaoProperListLen(from) >= 3) && alTruthy(xaoListLenEq(from, xaoProperListLen(to_2))))) {
		return nil
	} else {
		ok1, ps1, rpre1, body1 := xaoSplitLambdaPartsWith(from, tctx)
		ok2, ps2, rpre2, body2 := xaoSplitLambdaPartsWith(to_2, tctx)
		if (!(alTruthy(ok1) && alTruthy(ok2) && alEqual(ps1, ps2) && alEqual(rpre1, rpre2))) {
			return nil
		} else {
			psh := xaoShadowAddParams(ps1, shadow)
			muts := xaoCollectSetqVarsList(body1, nil)
			piv := xaoIntvarsDelMutSyms(
				muts,
				xaoIntvarsUpdateBinderParamsAl(ps1, intVars, xaoTctxCallerAliases(tctx)),
			)
			d := xaoFindSingleDiffPrefix(body1, body2, piv, nil)
			return alAnd(
				(!(d == nil)),
				func() any {
					return func() any {
						rec := alTail(d)
						return xaoVerifyOneStepCtxEff(
							alAt(rec, 0),
							alAt(rec, 1),
							ruleName,
							dir,
							lawMap,
							impureFns,
							psh,
							alAt(rec, 2),
							tctx,
						)
					}()
				},
			)
		}
	}
}

// Congruence step under mv-let/bind: identical valid binders, then either the RHS differs or one body form
// differs under the binder-shadowed envs.
func xaoVstepMvBind(from any, to_2 any, ruleName any, dir any, lawMap any, impureFns any, shadow any, intVars any, tctx any) any {
	if (!((xaoProperListLen(from) >= 4) &&
		alTruthy(xaoListLenEq(from, xaoProperListLen(to_2))) &&
		alEqual(alHead(alTail(from)), alHead(alTail(to_2))) &&
		alTruthy(xaoProperListP(alHead(alTail(from)))) &&
		alTruthy(xaoValidTypedBindersWithP(alHead(alTail(from)), tctx)))) {
		return nil
	} else {
		rhs1 := nth(2, from)
		rhs2 := nth(2, to_2)
		body1 := alTail(alTail(alTail(from)))
		body2 := alTail(alTail(alTail(to_2)))
		if alEqual(body1, body2) {
			return xaoVerifyOneStepCtxEff(rhs1, rhs2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
		} else if alEqual(rhs1, rhs2) {
			bsh := xaoShadowAddParams(alHead(alTail(from)), shadow)
			iv0 := xaoIntvarsDelMutSyms(xaoCollectSetqVars(rhs1, nil), intVars)
			biv := xaoBindUpdateMvIntvars(alHead(alTail(from)), rhs1, shadow, intVars, iv0, tctx)
			d := xaoFindSingleDiffPrefix(body1, body2, biv, nil)
			return alAnd(
				(!(d == nil)),
				func() any {
					return func() any {
						rec := alTail(d)
						return xaoVerifyOneStepCtxEff(
							alAt(rec, 0),
							alAt(rec, 1),
							ruleName,
							dir,
							lawMap,
							impureFns,
							bsh,
							alAt(rec, 2),
							tctx,
						)
					}()
				},
			)
		} else {
			return nil
		}
	}
}

// Congruence step under case: either the scrutinee differs, or one clause with the same keys differs in
// exactly one body form.
func xaoVstepCase(from any, to_2 any, ruleName any, dir any, lawMap any, impureFns any, shadow any, intVars any, tctx any) any {
	s1 := alHead(alTail(from))
	s2 := alHead(alTail(to_2))
	cs1 := alTail(alTail(from))
	cs2 := alTail(alTail(to_2))
	if alEqual(cs1, cs2) {
		return xaoVerifyOneStepCtxEff(s1, s2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
	} else if alEqual(s1, s2) {
		d := xaoFindSingleDiffLoop(cs1, cs2, nil)
		if (d == nil) {
			return nil
		} else {
			c1 := alHead(alTail(d))
			c2 := alTail(alTail(d))
			if (!(pairp(c1) &&
				pairp(c2) &&
				alTruthy(xaoProperListP(c1)) &&
				alTruthy(xaoProperListP(c2)) &&
				pairp(alTail(c1)) &&
				pairp(alTail(c2)) &&
				alEqual(alHead(c1), alHead(c2)))) {
				return nil
			} else {
				iv0 := xaoIntvarsDelMutSyms(xaoCollectSetqVars(s1, nil), intVars)
				db := xaoFindSingleDiffPrefix(alTail(c1), alTail(c2), iv0, nil)
				return alAnd(
					(!(db == nil)),
					func() any {
						return func() any {
							rec := alTail(db)
							return xaoVerifyOneStepCtxEff(
								alAt(rec, 0),
								alAt(rec, 1),
								ruleName,
								dir,
								lawMap,
								impureFns,
								shadow,
								alAt(rec, 2),
								tctx,
							)
						}()
					},
				)
			}
		}
	} else {
		return nil
	}
}

// Congruence step under match/recv-match: the scrutinee differs, an :after clause differs in its timeout or
// body, or one same-pattern clause body differs under its pattern-bound envs (a :when guard never changes).
func xaoVstepMatch(hd any, from any, to_2 any, ruleName any, dir any, lawMap any, impureFns any, shadow any, intVars any, tctx any) any {
	isM := alEq(hd, alSym("match"))
	s1 := func() any { if alTruthy(isM) { return alHead(alTail(from)) }; return nil }()
	s2 := func() any { if alTruthy(isM) { return alHead(alTail(to_2)) }; return nil }()
	cs1 := func() any { if alTruthy(isM) { return alTail(alTail(from)) }; return alTail(from) }()
	cs2 := func() any { if alTruthy(isM) { return alTail(alTail(to_2)) }; return alTail(to_2) }()
	if (alTruthy(isM) && alEqual(cs1, cs2)) {
		return xaoVerifyOneStepCtxEff(s1, s2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
	} else if ((!alTruthy(isM)) || alEqual(s1, s2)) {
		d := xaoFindSingleDiffLoop(cs1, cs2, nil)
		if (d == nil) {
			return nil
		} else {
			c1 := alHead(alTail(d))
			c2 := alTail(alTail(d))
			if (!(pairp(c1) &&
				pairp(c2) &&
				alTruthy(xaoProperListP(c1)) &&
				alTruthy(xaoProperListP(c2)) &&
				pairp(alTail(c1)) &&
				pairp(alTail(c2)))) {
				return nil
			} else if ((!alTruthy(isM)) &&
				pairp(alHead(c1)) &&
				pairp(alHead(c2)) &&
				symbolp(alHead(alHead(c1))) &&
				alEqual(stringDowncase(alStr(alHead(alHead(c1)))), ":after") &&
				alEqual(alHead(alHead(c1)), alHead(alHead(c2)))) {
				a1 := alHead(c1)
				a2 := alHead(c2)
				if (alEqual(alTail(c1), alTail(c2)) &&
					pairp(alTail(a1)) &&
					pairp(alTail(a2)) &&
					alEqual(alTail(alTail(a1)), alTail(alTail(a2)))) {
					return xaoVerifyOneStepCtxEff(
						alHead(alTail(a1)),
						alHead(alTail(a2)),
						ruleName,
						dir,
						lawMap,
						impureFns,
						shadow,
						intVars,
						tctx,
					)
				} else if alEqual(a1, a2) {
					iv0 := xaoIntvarsDelMutSyms(xaoCollectSetqVarsList(alTail(a1), nil), intVars)
					db := xaoFindSingleDiffPrefix(alTail(c1), alTail(c2), iv0, nil)
					return alAnd(
						(!(db == nil)),
						func() any {
							return func() any {
								rec := alTail(db)
								return xaoVerifyOneStepCtxEff(
									alAt(rec, 0),
									alAt(rec, 1),
									ruleName,
									dir,
									lawMap,
									impureFns,
									shadow,
									alAt(rec, 2),
									tctx,
								)
							}()
						},
					)
				} else {
					return nil
				}
			} else if (!(alEqual(alHead(c1), alHead(c2)))) {
				return alAnd(
					alEqual(alTail(c1), alTail(c2)),
					func() any {
						return func() any {
							iv0 := func() any { if alTruthy(isM) { return xaoIntvarsDelMutSyms(xaoCollectSetqVars(s1, nil), intVars) }; return intVars }()
							return xaoT18VstepPat(alHead(c1), alHead(c2), ruleName, dir, lawMap, impureFns, shadow, iv0, tctx)
						}()
					},
				)
			} else {
				pvars := xaoCollectMatchPatVars(alHead(c1), nil)
				csh := xaoShadowAddSyms(pvars, shadow)
				scrutNi := alOr((!alTruthy(isM)), func() any { return xaoExprMayBeNonIntCtxP(s1, shadow, intVars, tctx) })
				iv0 := func() any { if alTruthy(isM) { return xaoIntvarsDelMutSyms(xaoCollectSetqVars(s1, nil), intVars) }; return intVars }()
				scrutK := func() any { if alTruthy(isM) { return xaoScrutineePvarKindCtx(s1, scrutNi, shadow, intVars, tctx) }; return alSym("num") }()
				civ := xaoMatchClauseIv(
					alHead(c1),
					func() any { if alTruthy(isM) { return s1 }; return nil }(),
					scrutK,
					shadow,
					iv0,
					tctx,
				)
				db := xaoFindSingleDiffPrefix(alTail(c1), alTail(c2), civ, nil)
				return alAnd(
					(!(db == nil)),
					func() any {
						return alAnd(
							(!(pairp(alAt(alTail(db), 0)) &&
								symbolp(alHead(alAt(alTail(db), 0))) &&
								alEqual(stringDowncase(alStr(alHead(alAt(alTail(db), 0)))), ":when"))),
							func() any {
								return func() any {
									rec := alTail(db)
									return xaoVerifyOneStepCtxEff(
										alAt(rec, 0),
										alAt(rec, 1),
										ruleName,
										dir,
										lawMap,
										impureFns,
										csh,
										alAt(rec, 2),
										tctx,
									)
								}()
							},
						)
					},
				)
			}
		}
	} else {
		return nil
	}
}

// Congruence step under cond: exactly one same-length clause differs in one position, never in an else/t
// test.
func xaoVstepCond(from any, to_2 any, ruleName any, dir any, lawMap any, impureFns any, shadow any, intVars any, tctx any) any {
	d := xaoFindSingleDiffPrefix(alTail(from), alTail(to_2), intVars, nil)
	if (d == nil) {
		return nil
	} else {
		drec := alTail(d)
		c1 := alAt(drec, 0)
		c2 := alAt(drec, 1)
		iv0 := alAt(drec, 2)
		if (!(pairp(c1) &&
			pairp(c2) &&
			alTruthy(xaoProperListP(c1)) &&
			alTruthy(xaoProperListP(c2)) &&
			alTruthy(xaoListLenEq(c1, xaoProperListLen(c2))))) {
			return nil
		} else {
			dc := xaoFindSingleDiffPrefix(c1, c2, iv0, nil)
			if (dc == nil) {
				return nil
			} else {
				crec := alTail(dc)
				if (alEqual(alAt(crec, 0), alHead(c1)) &&
					(alEq(alHead(c1), alSym("else")) || alEq(alHead(c1), true))) {
					return nil
				} else {
					return xaoVerifyOneStepCtxEff(
						alAt(crec, 0),
						alAt(crec, 1),
						ruleName,
						dir,
						lawMap,
						impureFns,
						shadow,
						alAt(crec, 2),
						tctx,
					)
				}
			}
		}
	}
}

// Zero-trust congruence step verifier locating the single rewritten subterm across scoping, control forms, and effect/alias context `tctx`.
func xaoVerifyOneStepCtxEff(from any, to_2 any, ruleName any, dir any, lawMap any, impureFns any, shadow any, intVars any, tctx any) any {
	if alEqual(from, to_2) {
		return nil
	} else if alTruthy(xaoVerifyRootStepKCtx(from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, nil, tctx)) {
		return true
	} else if (!(pairp(from) &&
		pairp(to_2) &&
		alTruthy(xaoProperListP(from)) &&
		alTruthy(xaoProperListP(to_2)) &&
		symbolp(alHead(from)) &&
		alEq(alHead(from), alHead(to_2)))) {
		return nil
	} else {
		hd := alHead(from)
		if alEq(hd, alSym("quote")) {
			return nil
		} else if alEq(hd, alSym("defvar")) {
			return nil
		} else if alEq(hd, alSym("->>")) {
			return nil
		} else if (alEq(hd, alSym("future")) &&
			alTruthy(xaoListLenEq(from, 2)) &&
			alTruthy(xaoListLenEq(to_2, 2))) {
			return xaoVerifyOneStepCtxEff(
				alHead(alTail(from)),
				alHead(alTail(to_2)),
				ruleName,
				dir,
				lawMap,
				impureFns,
				shadow,
				intVars,
				tctx,
			)
		} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let"))) &&
			(xaoProperListLen(from) >= 3) &&
			alTruthy(xaoListLenEq(from, xaoProperListLen(to_2)))) {
			return xaoVstepLet(from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
		} else if (alEq(hd, alSym("let*")) &&
			(xaoProperListLen(from) >= 3) &&
			alTruthy(xaoListLenEq(from, xaoProperListLen(to_2)))) {
			return xaoVstepLetstar(from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
		} else if alEq(hd, alSym("lambda")) {
			return xaoVstepLambda(from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
		} else if (alEq(hd, alSym("mv-let")) || alEq(hd, alSym("bind"))) {
			return xaoVstepMvBind(from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
		} else if (alEq(hd, alSym("case")) &&
			(xaoProperListLen(from) >= 2) &&
			alTruthy(xaoListLenEq(from, xaoProperListLen(to_2)))) {
			return xaoVstepCase(from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
		} else if ((alEq(hd, alSym("match")) || alEq(hd, alSym("recv-match"))) &&
			(xaoProperListLen(from) >= func() any { if alEq(hd, alSym("match")) { return 2 }; return 1 }()) &&
			alTruthy(xaoListLenEq(from, xaoProperListLen(to_2)))) {
			return xaoVstepMatch(hd, from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
		} else if (alEq(hd, alSym("if-some")) || alEq(hd, alSym("when-some"))) {
			return xaoT18VstepSome(hd, from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
		} else if (alEq(hd, alSym("if-match")) || alEq(hd, alSym("when-match"))) {
			return xaoT18VstepIfmatch(hd, from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
		} else if (alEq(hd, alSym("cond")) && alTruthy(xaoListLenEq(from, xaoProperListLen(to_2)))) {
			return xaoVstepCond(from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
		} else if alEq(hd, alSym("while")) {
			ivW := xaoIntvarsDelMutSyms(xaoCollectSetqVarsList(alTail(from), nil), intVars)
			d := xaoFindSingleDiffLoop(alTail(from), alTail(to_2), nil)
			return alAnd(
				(!(d == nil)),
				func() any {
					return xaoVerifyOneStepCtxEff(
						alHead(alTail(d)),
						alTail(alTail(d)),
						ruleName,
						dir,
						lawMap,
						impureFns,
						shadow,
						ivW,
						tctx,
					)
				},
			)
		} else if (alEq(hd, alSym("setq")) &&
			alTruthy(xaoListLenEq(from, 3)) &&
			alTruthy(xaoListLenEq(to_2, 3)) &&
			alEqual(alHead(alTail(from)), alHead(alTail(to_2)))) {
			return xaoVerifyOneStepCtxEff(
				nth(2, from),
				nth(2, to_2),
				ruleName,
				dir,
				lawMap,
				impureFns,
				shadow,
				intVars,
				tctx,
			)
		} else {
			d := xaoFindSingleDiffPrefix(alTail(from), alTail(to_2), intVars, nil)
			return alAnd(
				(!(d == nil)),
				func() any {
					return func() any {
						rec := alTail(d)
						return xaoVerifyOneStepCtxEff(
							alAt(rec, 0),
							alAt(rec, 1),
							ruleName,
							dir,
							lawMap,
							impureFns,
							shadow,
							alAt(rec, 2),
							tctx,
						)
					}()
				},
			)
		}
	}
}

// Zero-trust congruence step verifier without extra effect/alias context.
func xaoVerifyOneStepCtx(from any, to_2 any, ruleName any, dir any, lawMap any, impureFns any, shadow any, intVars any) any {
	return xaoVerifyOneStepCtxEff(from, to_2, ruleName, dir, lawMap, impureFns, shadow, intVars, nil)
}

// Verify a single equational rewrite step under empty lexical shadow and type environments.
func xaoVerifyOneStep(from any, to_2 any, ruleName any, dir any, lawMap any, impureFns any) any {
	return xaoVerifyOneStepCtxEff(
		from,
		to_2,
		ruleName,
		dir,
		lawMap,
		impureFns,
		map[any]any{},
		map[any]any{},
		nil,
	)
}

// Replay and verify a sequential chain of proof steps from source expression to target expression.
func xaoVerifyChainLoop(cur any, target any, steps any, lawMap any, impureFns any, shadow any, intVars any) any {
	return xaoVerifyChainLoopKCtx(cur, target, steps, lawMap, impureFns, shadow, intVars, nil, nil)
}

// Chain verifier for a def body root of declared class `k` under effect/alias context `tctx`.
func xaoVerifyChainLoopKCtx(cur any, target any, steps any, lawMap any, impureFns any, shadow any, intVars any, k any, tctx any) any {
	if (steps == nil) {
		return alEqual(cur, target)
	} else {
		st := alHead(steps)
		sfrom := nth(0, st)
		sto := nth(1, st)
		srule := nth(2, st)
		sdir := nth(3, st)
		if (!(alEqual(cur, sfrom))) {
			return nil
		} else if (!(alTruthy(xaoVerifyOneStepCtxEff(sfrom, sto, srule, sdir, lawMap, impureFns, shadow, intVars, tctx)) ||
			((!(k == nil)) &&
				alTruthy(xaoVerifyRootStepKCtx(sfrom, sto, srule, sdir, lawMap, impureFns, shadow, intVars, k, tctx))))) {
			return nil
		} else {
			return xaoVerifyChainLoopKCtx(sto, target, alTail(steps), lawMap, impureFns, shadow, intVars, k, tctx)
		}
	}
}

// Chain verifier for a def body root of declared class k without extra effect/alias context.
func xaoVerifyChainLoopK(cur any, target any, steps any, lawMap any, impureFns any, shadow any, intVars any, k any) any {
	return xaoVerifyChainLoopKCtx(cur, target, steps, lawMap, impureFns, shadow, intVars, k, nil)
}

// Independently verify an entire e-graph proof certificate under a lexical shadow and type context.
func xaoVerifyRewriteCtx(origExpr any, optExpr any, proofSteps any, laws any, impureFns any, shadow any, intVars any) any {
	if (proofSteps == nil) {
		return alEqual(origExpr, optExpr)
	} else {
		lawMap := xaoBuildLawMap(laws)
		return xaoVerifyChainLoop(origExpr, optExpr, proofSteps, lawMap, impureFns, shadow, intVars)
	}
}

// Independently verify an equational proof certificate with an interprocedural impure-function map.
func xaoVerifyRewriteWith(origExpr any, optExpr any, proofSteps any, laws any, impureFns any) any {
	return xaoVerifyRewriteCtx(
		origExpr,
		optExpr,
		proofSteps,
		laws,
		impureFns,
		map[any]any{},
		map[any]any{},
	)
}

// Independently verify an equational proof certificate under default empty environments.
func xaoVerifyRewrite(origExpr any, optExpr any, proofSteps any, laws any) any {
	return xaoVerifyRewriteCtx(origExpr, optExpr, proofSteps, laws, nil, map[any]any{}, map[any]any{})
}

// Independently re-check a literal-get rewrite of one expression (`o` rewritten to `n`) by a parallel walk: equal
// subtrees pass, a node the law fires on must map to the rewrite of its selected value, opaque forms must be
// untouched, and every other node must keep its head and arity with each subform re-checked under the binders it
// sees. Any mismatch rejects the whole rewrite of the def.
func xaoLitgetVerify(o any, n any, shadow any, intVars any, impureFns any) bool {
	if alEqual(o, n) {
		return true
	} else if (!(pairp(o) && alTruthy(xaoProperListP(o)))) {
		return nil
	} else if alTruthy(xaoT15LgOpaqueHeadP(alHead(o))) {
		return nil
	} else {
		v := func() any { if symbolp(alHead(o)) { return xaoT15LitgetStep(o, shadow, intVars, impureFns) }; return alSym("none") }()
		if (!(alEq(v, alSym("none")))) {
			return xaoLitgetVerify(v, n, shadow, intVars, impureFns)
		} else {
			return (pairp(n) &&
				alTruthy(xaoProperListP(n)) &&
				alEqual(alHead(o), alHead(n)) &&
				(xaoProperListLen(o) == xaoProperListLen(n)) &&
				alTruthy(xaoLitgetVerifyList(
					alTail(o),
					alTail(n),
					xaoT15FormShadow(o, shadow),
					xaoT15FormIv(o, intVars),
					impureFns,
				)))
		}
	}
}

// Pairwise xao-litget-verify over two equal-length lists of forms.
func xaoLitgetVerifyList(os any, ns any, shadow any, intVars any, impureFns any) bool {
	if ((os == nil) && (ns == nil)) {
		return true
	} else if (!(pairp(os) && pairp(ns))) {
		return nil
	} else if alTruthy(xaoLitgetVerify(alHead(os), alHead(ns), shadow, intVars, impureFns)) {
		return xaoLitgetVerifyList(alTail(os), alTail(ns), shadow, intVars, impureFns)
	} else {
		return nil
	}
}

