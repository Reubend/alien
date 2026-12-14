// [Alien pure view (go) | 70 fns, 0 structs | 0 effectful]
package alien

import alMath "math"

// Alien semantics helpers used below
type AlSym string

type AlPid[M any] any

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
func alVecRef(v any, i int64) any { return alAt(v, i) }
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
func alVecSum(v any) any {
	switch xs := v.(type) {
	case []float64:
		var s float64
		for _, x := range xs {
			s += x
		}
		return s
	case []float32:
		var s float64
		for _, x := range xs {
			s += float64(x)
		}
		return s
	case []int64:
		var s int64
		for _, x := range xs {
			s += x
		}
		return s
	case []int32:
		var s int64
		for _, x := range xs {
			s += int64(x)
		}
		return s
	case []uint8:
		var s int64
		for _, x := range xs {
			s += int64(x)
		}
		return s
	case []any:
		var sf float64
		var si int64
		isF := false
		for _, e := range xs {
			switch n := e.(type) {
			case float64:
				if !isF {
					sf = float64(si)
					isF = true
				}
				sf += n
			case int64:
				if isF {
					sf += float64(n)
				} else {
					si += n
				}
			case int:
				if isF {
					sf += float64(n)
				} else {
					si += int64(n)
				}
			}
		}
		if isF {
			return sf
		}
		return si
	default:
		return int64(0)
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
func alInt(x any) int64 {
	switch v := x.(type) {
	case int64:
		return v
	case int:
		return int64(v)
	case float64:
		return int64(v)
	case string:
		var n int64
		neg := false
		i := 0
		if i < len(v) && v[i] == '-' { neg = true; i++ }
		for ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }
		if neg { return -n }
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
func alListHeadOr(xs any, d any) any {
	if xs == nil {
		return d
	}
	switch v := xs.(type) {
	case AlPair:
		return v.Head
	case []any:
		if len(v) == 0 {
			return d
		}
		return v[0]
	default:
		panic("list-head-or: expected list")
	}
}
func alTail(x any) any { return x.(AlPair).Tail }
func alIsPair(x any) bool { _, ok := x.(AlPair); return ok }
func alIsVec(x any) bool { _, ok := x.([]any); return ok }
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
func alApply(fn any, args any) any { _ = args; return fn }
func alAssert(ok bool, kind string) { if !ok { panic(kind + " contract failed") } }
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }
func alNaN() float64 { var z float64; return z / z }
func alInf(sign float64) float64 { var z float64; return sign / z }
func alNegZero() float64 { var z float64; return -z }
func alCatchReturn(fn func() any) (res any) {
	defer func() {
		if r := recover(); r != nil {
			res = r
		}
	}()
	return fn()
}
func alReturnVal(v any) any { panic(v) }
func alFuture(fn func() any) chan any { ch := make(chan any, 1); go func() { ch <- fn() }(); return ch }
func alForce(ch chan any) any { return <-ch }
func alRecv() any { return nil }
func alRecvTimeout(ms int64) any { _ = ms; return nil }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
func alValues(xs ...any) []any { return xs }
func alF64Fma(a, b, c float64) float64 { return alMath.FMA(a, b, c) }
func alF64Floor(x float64) float64 { return alMath.Floor(x) }
func alF64Ceil(x float64) float64 { return alMath.Ceil(x) }
func alF64Trunc(x float64) float64 { return alMath.Trunc(x) }
func alF32Fma(a, b, c float64) float64 {
	a, b, c = float64(float32(a)), float64(float32(b)), float64(float32(c))
	p := a * b // The binary32 product is exact in binary64.
	if alMath.Abs(p) < alMath.Abs(c) { p, c = c, p }
	s := p + c
	if alMath.IsInf(s, 0) || alMath.IsNaN(s) { return s }
	err := c - (s - p) // FastTwoSum residual.
	if err != 0 && alMath.Float64bits(s)&1 == 0 { s = alMath.Nextafter(s, alMath.Copysign(alMath.Inf(1), err)) }
	return float64(float32(s)) // Round-to-odd above prevents double rounding.
}
func alF16Widen(h int64) float64 {
	sign, exp, frac := (uint64(h)&0x8000)<<48, (uint64(h)>>10)&31, uint64(h)&1023
	if exp == 0 { return alMath.Float64frombits(sign | alMath.Float64bits(float64(frac) * 0x1p-24)) }
	if exp == 31 {
		exp = 2047
		if frac != 0 { frac |= 512 } // Quiet, preserving sign and payload.
	} else { exp += 1008 }
	return alMath.Float64frombits(sign | exp<<52 | frac<<42)
}
func alF16Narrow(x float64) int64 {
	bits := alMath.Float32bits(float32(x))
	sign, exp, frac := (bits>>16)&0x8000, (bits>>23)&255, bits&0x7fffff
	if exp == 255 && frac != 0 { return 0x7e00 }
	if exp >= 143 { return int64(sign | 0x7c00) }
	if exp < 102 { return int64(sign) }
	var base, shift, mant uint32 = 0, 126 - exp, frac | 0x800000
	if exp >= 113 { base, shift, mant = (exp-112)<<10, 13, frac }
	// Add half minus one, plus the retained bit for ties-to-even.
	rounded := (mant + ((1<<(shift-1))-1) + ((mant>>shift)&1)) >> shift
	return int64(sign | (base + rounded))
}
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}

// Emit a rendered Go expression as a `return` statement in return mode or a bare call / `_ =` statement in void mode.
func xarGoEmitRetStr(s any, mode any, lvl any, _multiRet any) any {
	pad := xarGoIndent(lvl)
	s2 := xarIndentCont(s, pad)
	if alEqual(mode, "void") {
		if alTruthy(xarGoCallStmtP(s)) {
			return alCat(pad, s2, "\n")
		} else {
			return alCat(pad, "_ = ", s2, "\n")
		}
	} else {
		return alCat(pad, "return ", s2, "\n")
	}
}

// Emit a fallback return statement for empty return-mode blocks, or empty text in void mode.
func xarGoEmitPass(mode any, lvl any, multiRet any) any {
	return xarGoEmitNilFallback(mode, lvl, multiRet)
}

// Format a single Go local binding as `_ =`, typed `var`, or short `:=` declaration with optional `// !unique` marker.
func xarGoEmitLetLine(nm any, rstr any, tyS any, isU any, pad any) any {
	r2 := xarIndentCont(rstr, pad)
	ucmt := func() any { if alTruthy(isU) { return " // !unique" }; return "" }()
	if alEqual(nm, "_") {
		return alCat(pad, "_ = ", r2, ucmt, "\n")
	} else if (!(tyS == nil)) {
		return alCat(pad, "var ", nm, " ", tyS, " = ", r2, ucmt, "\n")
	} else {
		return alCat(pad, nm, " := ", r2, ucmt, "\n")
	}
}

// Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Go names for the LHS bindings.
func xarGoLetPrepLoop(bnds any, outerEnv any, env any, stbl any, acc any) (any, any, any) {
	if (bnds == nil) {
		return reverse(acc), env, stbl
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		rstr := xarGoRenderExpr(rhs, outerEnv, stbl)
		sym, hasTy, ty := xarSplitLetLhs(lhs)
		nm, env2 := xarGoEnvAllocWild(sym, env)
		tyS := func() any { if alTruthy(hasTy) { return xarGoRenderType(ty, xarEnvKw(env), outerEnv, stbl) }; return nil }()
		ity := func() any {
			if (tyS == nil) {
				return alOr(
					xarT18GoLetType(sym, rhs, outerEnv, stbl),
					func() any {
						return xarT15GoLetInferredTy(rhs, outerEnv, stbl)
					},
				)
			} else {
				return tyS
			}
		}()
		stbl2 := func() any { if ((!(stbl == nil)) && stringp(ity) && (!(alEqual(nm, "_"))) && (!(alEqual(ity, "any")))) { return alPut(stbl, alCat("__go_ltype_", nm), ity) }; return stbl }()
		isU := alAnd(hasTy, func() any { return xarTyIsUniqueP(ty) })
		return xarGoLetPrepLoop(alTail(bnds), outerEnv, env2, stbl2, alCons([]any{nm, rstr, tyS, isU}, acc))
	}
}

// Emit prepared `let`/`par-let` variable declarations at the requested Go indentation level.
func xarGoEmitLetBnds(pbnds any, lvl any, acc any) any {
	if (pbnds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		b := alHead(pbnds)
		line := xarGoEmitLetLine(alAt(b, 0), alAt(b, 1), alAt(b, 2), alAt(b, 3), xarGoIndent(lvl))
		return xarGoEmitLetBnds(alTail(pbnds), lvl, alCons(line, acc))
	}
}

// Emit sequential `let*` bindings in Go, extending the lexical scope after each binding so later RHS forms see earlier names.
func xarGoLetstarEmitLoop(bnds any, lvl any, env any, stbl any, acc any) (any, any, any) {
	if (bnds == nil) {
		return env, stbl, bytesConcat(reverse(acc))
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		rstr := xarGoRenderExpr(rhs, env, stbl)
		sym, hasTy, ty := xarSplitLetLhs(lhs)
		tyS := func() any { if alTruthy(hasTy) { return xarGoRenderType(ty, xarEnvKw(env), env, stbl) }; return nil }()
		isU := alAnd(hasTy, func() any { return xarTyIsUniqueP(ty) })
		nm, env2 := xarGoEnvAllocWild(sym, env)
		ity := func() any { if (tyS == nil) { return xarT15GoLetInferredTy(rhs, env, stbl) }; return tyS }()
		stbl2 := func() any { if ((!(stbl == nil)) && stringp(ity) && (!(alEqual(nm, "_"))) && (!(alEqual(ity, "any")))) { return alPut(stbl, alCat("__go_ltype_", nm), ity) }; return stbl }()
		line := xarGoEmitLetLine(nm, rstr, tyS, isU, xarGoIndent(lvl))
		return xarGoLetstarEmitLoop(alTail(bnds), lvl, env2, stbl2, alCons(line, acc))
	}
}

// Check whether raw symbol `sym` appears anywhere inside AST `x` so unused Go `bind` variables can emit `_`.
// local
func xarGoSymInBodyP(sym any, x any) bool {
	if symbolp(x) {
		return alEq(x, sym)
	} else if pairp(x) {
		return (alTruthy(xarGoSymInBodyP(sym, alHead(x))) || alTruthy(xarGoSymInBodyP(sym, alTail(x))))
	} else {
		return nil
	}
}

// Allocate Go target variable names for `mv-let`/`bind` and track whether at least one non-blank variable requires `:=`.
func xarGoMvletBindLoop(vars any, body any, env any, acc any, hasNonwild any) (any, any, any) {
	if (vars == nil) {
		return reverse(acc), env, hasNonwild
	} else {
		sym, _, _ := xarSplitLetLhs(alHead(vars))
		useSym := func() any { if (symbolp(sym) && (!(alEqual(alStr(sym), "_"))) && (!(alTruthy(xarGoSymInBodyP(sym, body))))) { return alSym("_") }; return sym }()
		nm, env2 := xarGoEnvAllocWild(useSym, env)
		return xarGoMvletBindLoop(
			alTail(vars),
			body,
			env2,
			alCons(nm, acc),
			alOr(hasNonwild, func() any { return (!(alEqual(nm, "_"))) }),
		)
	}
}

// Emit a Go multi-value destructuring assignment for `mv-let`/`bind`, unpacking direct `(values ...)` producers cleanly.
func xarGoEmitMvlet(vars any, prod any, body any, lvl any, env any, stbl any) (any, any) {
	pad := xarGoIndent(lvl)
	if ((vars == nil) || (!alTruthy(xarProperListP(vars)))) {
		return env, xarGoEmitRetStr(xarGoRenderExpr(prod, env, stbl), "void", lvl, nil)
	} else {
		nms, env2, hasNw := xarGoMvletBindLoop(vars, body, env, nil, nil)
		op := func() any { if alTruthy(hasNw) { return " := " }; return " = " }()
		rhs := func() any {
			if (pairp(prod) &&
				symbolp(alHead(prod)) &&
				alEq(alHead(prod), alSym("values")) &&
				(xarProperListLen(alTail(prod)) == xarProperListLen(nms))) {
				return stringJoin(xarGoRenderExprList(alTail(prod), env, stbl, nil), ", ")
			} else {
				return xarGoRenderExpr(prod, env, stbl)
			}
		}()
		return env2, alCat(pad, stringJoin(nms, ", "), op, rhs, "\n")
	}
}

// Tail-recursively render arbitrarily deep nested Go `if`/`cond` statements in O(1) stack and O(N) time.
// local
func xarGoIfcondLoop(work any, mode any, stbl any, multiRet any, acc any) string {
	if (work == nil) {
		return bytesConcat(reverse(acc))
	} else {
		fr := alHead(work)
		rem := alTail(work)
		tag := alAt(fr, 0)
		if alEq(tag, alSym("raw")) {
			return xarGoIfcondLoop(rem, mode, stbl, multiRet, alCons(alAt(fr, 1), acc))
		} else if alEq(tag, alSym("stmts")) {
			return xarGoIfcondLoop(
				rem,
				mode,
				stbl,
				multiRet,
				alCons(xarGoRenderStmts(alAt(fr, 1), mode, alAt(fr, 2), alAt(fr, 3), stbl, multiRet, nil), acc),
			)
		} else if alEq(tag, alSym("stmt")) {
			e := alAt(fr, 1)
			lvl := alAt(fr, 2)
			env := alAt(fr, 3)
			ip := xarIfParts(e)
			if (!(ip == nil)) {
				return xarGoIfcondLoop(
					alCons([]any{alSym("if-chain"), alAt(ip, 0), alAt(ip, 1), alAt(ip, 2), lvl, true, env}, rem),
					mode,
					stbl,
					multiRet,
					acc,
				)
			} else if (pairp(e) && symbolp(alHead(e)) && alEq(alHead(e), alSym("cond"))) {
				return xarGoIfcondLoop(
					alCons([]any{alSym("cond-chain"), alTail(e), lvl, true, env}, rem),
					mode,
					stbl,
					multiRet,
					acc,
				)
			} else {
				return xarGoIfcondLoop(
					rem,
					mode,
					stbl,
					multiRet,
					alCons(xarGoRenderStmts([]any{e}, mode, lvl, env, stbl, multiRet, nil), acc),
				)
			}
		} else if alEq(tag, alSym("if-chain")) {
			tst := alAt(fr, 1)
			thn := alAt(fr, 2)
			els := alAt(fr, 3)
			lvl := alAt(fr, 4)
			isFirst := alAt(fr, 5)
			env := alAt(fr, 6)
			pad := xarGoIndent(lvl)
			cstr := xarIndentCont(xarGoRenderCond(tst, env, stbl), pad)
			hdr := alCat(pad, func() any { if alTruthy(isFirst) { return "if " }; return "} else if " }(), cstr, " {\n")
			eip := xarIfParts(els)
			after := func() any {
				if (!(eip == nil)) {
					return alCons([]any{alSym("if-chain"), alAt(eip, 0), alAt(eip, 1), alAt(eip, 2), lvl, nil, env}, rem)
				} else if ((els == nil) && alEqual(mode, "void")) {
					return alCons([]any{alSym("raw"), alCat(pad, "}\n")}, rem)
				} else if ((els == nil) && alEqual(mode, "ret-typed")) {
					return alCons([]any{
						alSym("raw"),
						alCat(pad, "} else {\n", xarGoEmitNilFallback(mode, alWrap((lvl + 1)), multiRet), pad, "}\n"),
					}, rem)
				} else {
					return alCons([]any{alSym("raw"), alCat(pad, "} else {\n")}, alCons([]any{alSym("stmt"), els, alWrap((lvl + 1)), env}, alCons([]any{alSym("raw"), alCat(pad, "}\n")}, rem)))
				}
			}()
			return xarGoIfcondLoop(
				alCons([]any{alSym("stmt"), thn, alWrap((lvl + 1)), env}, after),
				mode,
				stbl,
				multiRet,
				alCons(hdr, acc),
			)
		} else {
			clauses := alAt(fr, 1)
			lvl := alAt(fr, 2)
			isFirst := alAt(fr, 3)
			env := alAt(fr, 4)
			if (!pairp(clauses)) {
				tail := func() any {
					if (!(alEqual(mode, "void"))) {
						pad := xarGoIndent(lvl)
						if alTruthy(isFirst) {
							return xarGoEmitNilFallback(mode, lvl, multiRet)
						} else {
							return alCat(pad, "} else {\n", xarGoEmitNilFallback(mode, alWrap((lvl + 1)), multiRet), pad, "}\n")
						}
					} else if alTruthy(isFirst) {
						return ""
					} else {
						return alCat(xarGoIndent(lvl), "}\n")
					}
				}()
				return xarGoIfcondLoop(
					rem,
					mode,
					stbl,
					multiRet,
					func() any { if (alLen(tail) == 0) { return acc }; return alCons(tail, acc) }(),
				)
			} else {
				cl := alHead(clauses)
				crem := alTail(clauses)
				if (!pairp(cl)) {
					return xarGoIfcondLoop(
						alCons([]any{alSym("cond-chain"), crem, lvl, isFirst, env}, rem),
						mode,
						stbl,
						multiRet,
						acc,
					)
				} else {
					tst := alHead(cl)
					noBody := (alTail(cl) == nil)
					body := func() any { if alTruthy(noBody) { return []any{tst} }; return alTail(cl) }()
					isElse := ((alEq(tst, true) && (alGet(xarEnvRmap(env), "t") == nil)) ||
						(pairp(tst) && alEq(alHead(tst), alSym("quote")) && alEq(alHead(alTail(tst)), true)))
					pad := xarGoIndent(lvl)
					bfr := func() any {
						if (pairp(body) && (alTail(body) == nil)) {
							return []any{
								alSym("stmt"),
								alHead(body),
								func() any { if (alTruthy(isElse) && alTruthy(isFirst)) { return lvl }; return alWrap((lvl + 1)) }(),
								env,
							}
						} else {
							return []any{
								alSym("stmts"),
								body,
								func() any { if (alTruthy(isElse) && alTruthy(isFirst)) { return lvl }; return alWrap((lvl + 1)) }(),
								env,
							}
						}
					}()
					if alTruthy(isElse) {
						if alTruthy(isFirst) {
							return xarGoIfcondLoop(alCons(bfr, rem), mode, stbl, multiRet, acc)
						} else {
							return xarGoIfcondLoop(
								alCons(bfr, alCons([]any{alSym("raw"), alCat(pad, "}\n")}, rem)),
								mode,
								stbl,
								multiRet,
								alCons(alCat(pad, "} else {\n"), acc),
							)
						}
					} else if alTruthy(noBody) {
						cv, env2 := xarGoEnvAlloc(alSym("__xar_cond"), env)
						tstr := xarIndentCont(xarGoRenderExpr(tst, env, stbl), pad)
						hdr := alCat(pad, func() any { if alTruthy(isFirst) { return "if " }; return "} else if " }(), cv, " := ", tstr, "; alTruthy(", cv, ") {\n")
						bstr := xarGoEmitRetStr(cv, mode, alWrap((lvl + 1)), multiRet)
						return xarGoIfcondLoop(
							alCons([]any{alSym("cond-chain"), crem, lvl, nil, env2}, rem),
							mode,
							stbl,
							multiRet,
							alCons(bstr, alCons(hdr, acc)),
						)
					} else {
						cstr := xarIndentCont(xarGoRenderCond(tst, env, stbl), pad)
						hdr := alCat(pad, func() any { if alTruthy(isFirst) { return "if " }; return "} else if " }(), cstr, " {\n")
						return xarGoIfcondLoop(
							alCons(bfr, alCons([]any{alSym("cond-chain"), crem, lvl, nil, env}, rem)),
							mode,
							stbl,
							multiRet,
							alCons(hdr, acc),
						)
					}
				}
			}
		}
	}
}

// Render nested `(if ...)` trees as flat Go `if` / `else if` / `else` chains, omitting empty `else` blocks in void mode.
func xarGoRenderIfChain(tst any, thn any, els any, mode any, lvl any, env any, stbl any, isFirst any, multiRet any, acc any) any {
	return xarGoIfcondLoop(
		[]any{[]any{alSym("if-chain"), tst, thn, els, lvl, isFirst, env}},
		mode,
		stbl,
		multiRet,
		acc,
	)
}

// Render `(cond ...)` clauses as Go `if` / `else if` / `else` statements, preserving single-eval test-only clauses.
func xarGoRenderCondChain(clauses any, mode any, lvl any, env any, stbl any, isFirst any, multiRet any, acc any) any {
	return xarGoIfcondLoop(
		[]any{[]any{alSym("cond-chain"), clauses, lvl, isFirst, env}},
		mode,
		stbl,
		multiRet,
		acc,
	)
}

// Render a list of `(case ...)` datum keys as comma-separated Go `case` literal expressions.
func xarGoSwitchKeysList(ks any, acc any) any {
	if (!pairp(ks)) {
		return stringJoin(reverse(acc), ", ")
	} else {
		return xarGoSwitchKeysList(alTail(ks), alCons(xarGoRenderQuote(alHead(ks)), acc))
	}
}

// Emit Go `switch` `case`/`default` arms, dropping unreachable clauses after the first `t`/`else` default and filling missing returns.
func xarGoRenderSwitchClauses(clauses any, mode any, lvl any, env any, stbl any, hasDef any, multiRet any, acc any) any {
	if (!pairp(clauses)) {
		acc2 := func() any { if ((!alTruthy(hasDef)) && (!(alEqual(mode, "void")))) { return alCons(alCat(xarGoIndent(lvl), "default:\n", xarGoEmitNilFallback(mode, alWrap((lvl + 1)), multiRet)), acc) }; return acc }()
		return bytesConcat(reverse(acc2))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarGoRenderSwitchClauses(rem, mode, lvl, env, stbl, hasDef, multiRet, acc)
		} else {
			kpat := alHead(cl)
			body := func() any { if (alTail(cl) == nil) { return []any{nil} }; return alTail(cl) }()
			isElse := xarCaseDefaultP(kpat)
			pad := xarGoIndent(lvl)
			keys := func() any { if alTruthy(isElse) { return nil }; return xarCaseKeys(kpat) }()
			if ((!alTruthy(isElse)) && (keys == nil)) {
				return xarGoRenderSwitchClauses(rem, mode, lvl, env, stbl, hasDef, multiRet, acc)
			} else if (alTruthy(isElse) && alTruthy(hasDef)) {
				return xarGoRenderSwitchClauses(nil, mode, lvl, env, stbl, hasDef, multiRet, acc)
			} else {
				lbl := func() any { if alTruthy(isElse) { return alCat(pad, "default:\n") }; return alCat(pad, "case ", xarGoSwitchKeysList(keys, nil), ":\n") }()
				bstr := xarGoRenderStmts(body, mode, alWrap((lvl + 1)), env, stbl, multiRet, nil)
				return xarGoRenderSwitchClauses(
					func() any { if alTruthy(isElse) { return nil }; return rem }(),
					mode,
					lvl,
					env,
					stbl,
					alOr(hasDef, func() any { return isElse }),
					multiRet,
					alCons(bstr, alCons(lbl, acc)),
				)
			}
		}
	}
}

// Render `(case ...)` as a Go `switch`, binding the key to a local variable first so composite literals cannot collide with `{`.
func xarGoRenderCaseStmt(key any, clauses any, mode any, lvl any, env any, stbl any, multiRet any) any {
	pad := xarGoIndent(lvl)
	kstr := xarIndentCont(xarGoRenderExpr(key, env, stbl), pad)
	kv, env2 := xarGoEnvAlloc(alSym("__xar_case_k"), env)
	return alCat(pad, kv, " := ", kstr, "\n", pad, "switch ", kv, " {\n", xarGoRenderSwitchClauses(clauses, mode, lvl, env2, stbl, nil, multiRet, nil), pad, "}\n")
}

// Render `(match ...)` in Go by binding the scrutinee once (widening direct ADT constructor
// literals to `any` so Go type assertions stay valid), propagating any known local struct type,
// and emitting the clause `if`/`else if` chain.
func xarGoRenderMatchStmt(scrut any, clauses any, mode any, lvl any, env any, stbl any, multiRet any) any {
	pad := xarGoIndent(lvl)
	sstr := xarIndentCont(xarGoRenderExpr(scrut, env, stbl), pad)
	isAdt := xarMatchAdtInP(clauses, env, stbl)
	isAdtLit := alOr(
		alAnd(
			pairp(scrut),
			func() any {
				return alAnd(
					symbolp(alHead(scrut)),
					func() any {
						return xarAdtCtorHeadP(alStr(alHead(scrut)), env, stbl)
					},
				)
			},
		),
		func() any {
			return alAnd(
				symbolp(scrut),
				func() any {
					return alAnd(
						(alGet(xarEnvRmap(env), alStr(scrut)) == nil),
						func() any {
							return xarAdtZeroFieldInP(scrut, env, stbl)
						},
					)
				},
			)
		},
	)
	mv, env2 := xarGoEnvAlloc(alSym("__xar_m"), env)
	slt := func() any { if (symbolp(scrut) && (!(stbl == nil))) { return alGet(stbl, alCat("__go_ltype_", sstr)) }; return nil }()
	stbl2 := func() any { if stringp(slt) { return alPut(stbl, alCat("__go_ltype_", mv), slt) }; return stbl }()
	mstr := xarGoRenderMatchClauses(mv, clauses, mode, lvl, env2, stbl2, true, isAdt, multiRet, nil)
	bindS := func() any {
		if (!(alTruthy(xarStrContainsP(mstr, mv)))) {
			return alCat(pad, "_ = ", sstr, "\n")
		} else if alTruthy(isAdtLit) {
			return alCat(pad, "var ", mv, " any = ", sstr, "\n")
		} else {
			return alCat(pad, mv, " := ", sstr, "\n")
		}
	}()
	return alCat(bindS, mstr)
}

// Render `(recv-match ...)` in Go using `alRecv()` or `alRecvTimeout(...)` with timeout and message-matching branches.
func xarGoRenderRecvMatchStmt(clauses any, mode any, lvl any, env any, stbl any, multiRet any) any {
	pcls, hasAfter, toE, abody := xarSplitRecvClauses(clauses, nil)
	pad := xarGoIndent(lvl)
	isAdt := xarMatchAdtInP(pcls, env, stbl)
	if (!alTruthy(hasAfter)) {
		mv, env2 := xarGoEnvAlloc(alSym("__xar_msg"), env)
		return alCat(pad, mv, " := alRecv() // recv-match\n", func() any { if (pcls == nil) { return xarGoEmitPass(mode, lvl, multiRet) }; return xarGoRenderMatchClauses(mv, pcls, mode, lvl, env2, stbl, true, isAdt, multiRet, nil) }())
	} else {
		msgv, env1 := xarGoEnvAlloc(alSym("__xar_msg"), env)
		mv, env2 := xarGoEnvAlloc(alSym("__xar_m"), env1)
		tstr := xarGoRenderExpr(toE, env, stbl)
		pad1 := xarGoIndent(alWrap((lvl + 1)))
		astr := xarGoRenderStmts(abody, mode, alWrap((lvl + 1)), env1, stbl, multiRet, nil)
		mstr := func() any {
			if (pcls == nil) {
				return xarGoEmitPass(mode, alWrap((lvl + 1)), multiRet)
			} else {
				return xarGoRenderMatchClauses(
					mv,
					pcls,
					mode,
					alWrap((lvl + 1)),
					env2,
					stbl,
					true,
					isAdt,
					multiRet,
					nil,
				)
			}
		}()
		return alCat(pad, msgv, " := alRecvTimeout(", tstr, ") // recv-match\n", pad, "if ", msgv, " == nil {\n", astr, pad, "} else {\n", func() any { if (pcls == nil) { return "" }; return alCat(pad1, mv, " := alAt(", msgv, ", 1)\n") }(), mstr, pad, "}\n")
	}
}

// Render a sequence of Alien body forms into Go statements in either `ret` or `void` mode, wrapping
// non-tail binding blocks in `{ ... }` so sequential `let`/`let*` bindings never redeclare Go locals.
func xarGoRenderStmts(stmts any, mode any, lvl any, env any, stbl any, multiRet any, acc any) any {
	if (!pairp(stmts)) {
		return bytesConcat(reverse(alCons(xarGoEmitPass(mode, lvl, multiRet), acc)))
	} else {
		cur := alHead(stmts)
		rem := alTail(stmts)
		if pairp(rem) {
			s1 := func() any {
				if alTruthy(xarStmtNeedsBlockP(cur, true)) {
					pad := xarGoIndent(lvl)
					return alCat(pad, "{\n", xarGoRenderStmts([]any{cur}, "void", alWrap((lvl + 1)), env, stbl, nil, nil), pad, "}\n")
				} else {
					return xarGoRenderStmts([]any{cur}, "void", lvl, env, stbl, nil, nil)
				}
			}()
			return xarGoRenderStmts(rem, mode, lvl, env, stbl, multiRet, alCons(s1, acc))
		} else if (pairp(cur) && symbolp(alHead(cur))) {
			hn := alStr(alHead(cur))
			args := alTail(cur)
			if alEqual(hn, "progn") {
				if (args == nil) {
					return bytesConcat(reverse(alCons(xarGoEmitPass(mode, lvl, multiRet), acc)))
				} else {
					return xarGoRenderStmts(args, mode, lvl, env, stbl, multiRet, acc)
				}
			} else if alEqual(hn, "with-arena") {
				pad := xarGoIndent(lvl)
				cbody := func() any { if (args == nil) { return []any{nil} }; return args }()
				return bytesConcat(reverse(alCons(alCat(pad, "// with-arena\n", xarGoRenderStmts(cbody, mode, lvl, env, stbl, multiRet, nil)), acc)))
			} else if (alTruthy(xarStrEq2(hn, "let", "par-let")) && pairp(args)) {
				bnds := alHead(args)
				body := func() any { if (alTail(args) == nil) { return []any{nil} }; return alTail(args) }()
				isPar := alEqual(hn, "par-let")
				pad := xarGoIndent(lvl)
				if (!alTruthy(xarProperListP(bnds))) {
					return xarGoRenderStmts(body, mode, lvl, env, stbl, multiRet, acc)
				} else {
					pbnds, env2, stbl2 := xarGoLetPrepLoop(bnds, env, env, stbl, nil)
					cmt := func() any { if alTruthy(isPar) { return alCat(pad, "// par-let\n") }; return "" }()
					bstr := alCat(cmt, xarGoEmitLetBnds(pbnds, lvl, nil))
					return xarGoRenderStmts(body, mode, lvl, env2, stbl2, multiRet, alCons(bstr, acc))
				}
			} else if (alEqual(hn, "let*") && pairp(args)) {
				bnds := alHead(args)
				body := func() any { if (alTail(args) == nil) { return []any{nil} }; return alTail(args) }()
				if (!alTruthy(xarProperListP(bnds))) {
					return xarGoRenderStmts(body, mode, lvl, env, stbl, multiRet, acc)
				} else {
					env2, stbl2, bstr := xarGoLetstarEmitLoop(bnds, lvl, env, stbl, nil)
					return xarGoRenderStmts(body, mode, lvl, env2, stbl2, multiRet, alCons(bstr, acc))
				}
			} else if (alTruthy(xarStrEq2(hn, "mv-let", "bind")) && pairp(args) && pairp(alTail(args))) {
				vars := alHead(args)
				prod := alHead(alTail(args))
				body := func() any { if (alTail(alTail(args)) == nil) { return []any{nil} }; return alTail(alTail(args)) }()
				env2, bstr := xarGoEmitMvlet(vars, prod, body, lvl, env, stbl)
				return xarGoRenderStmts(body, mode, lvl, env2, stbl, multiRet, alCons(bstr, acc))
			} else if alEqual(hn, "if") {
				n := xarProperListLen(args)
				if (n < 2) {
					return bytesConcat(reverse(alCons(xarGoEmitPass(mode, lvl, multiRet), acc)))
				} else {
					tst := alHead(args)
					thn := alHead(alTail(args))
					els := func() any { if (n >= 3) { return alHead(alTail(alTail(args))) }; return nil }()
					s := xarGoRenderIfChain(tst, thn, els, mode, lvl, env, stbl, true, multiRet, nil)
					return bytesConcat(reverse(alCons(s, acc)))
				}
			} else if alEqual(hn, "cond") {
				return bytesConcat(reverse(alCons(xarGoRenderCondChain(args, mode, lvl, env, stbl, true, multiRet, nil), acc)))
			} else if alEqual(hn, "->>") {
				return xarGoRenderStmts([]any{xarDesugarThread(args, env)}, mode, lvl, env, stbl, multiRet, acc)
			} else if (alEqual(hn, "case") && pairp(args)) {
				return bytesConcat(reverse(alCons(xarGoRenderCaseStmt(alHead(args), alTail(args), mode, lvl, env, stbl, multiRet), acc)))
			} else if (alEqual(hn, "match") && pairp(args)) {
				return bytesConcat(reverse(alCons(xarGoRenderMatchStmt(alHead(args), alTail(args), mode, lvl, env, stbl, multiRet), acc)))
			} else if (alEqual(hn, "recv-match") && pairp(args)) {
				return bytesConcat(reverse(alCons(xarGoRenderRecvMatchStmt(args, mode, lvl, env, stbl, multiRet), acc)))
			} else if alEqual(hn, "error") {
				pad := xarGoIndent(lvl)
				vals := xarGoRenderExprList(args, env, stbl, nil)
				argS := alListHeadOr(vals, "\"error\"")
				return bytesConcat(reverse(alCons(alCat(pad, "panic(", argS, ")\n"), acc)))
			} else if (alEqual(hn, "setq") && (xarProperListLen(args) == 2) && symbolp(alHead(args))) {
				pad := xarGoIndent(lvl)
				vnm := xarGoEnvLookup(alStr(alHead(args)), env, stbl)
				val := xarIndentCont(xarGoRenderExpr(alHead(alTail(args)), env, stbl), pad)
				asgn := alCat(pad, vnm, " = ", val, "\n")
				tail := func() any { if alEqual(mode, "void") { return "" }; return alCat(pad, "return ", vnm, "\n") }()
				return bytesConcat(reverse(alCons(alCat(asgn, tail), acc)))
			} else if (alEqual(hn, "while") && pairp(args)) {
				pad := xarGoIndent(lvl)
				cstr := xarIndentCont(xarGoRenderCond(alHead(args), env, stbl), pad)
				bstr := xarGoRenderStmts(alTail(args), "void", alWrap((lvl + 1)), env, stbl, nil, nil)
				loopS := alCat(pad, "for ", cstr, " {\n", bstr, pad, "}\n")
				tail := func() any { if alEqual(mode, "void") { return "" }; return xarGoEmitRetStr("nil", mode, lvl, multiRet) }()
				return bytesConcat(reverse(alCons(alCat(loopS, tail), acc)))
			} else if alEqual(hn, "catch-return") {
				pad := xarGoIndent(lvl)
				cbody := func() any { if (args == nil) { return []any{nil} }; return args }()
				stblAny := func() any { if (stbl == nil) { return nil }; return alPut(stbl, "__go_cur_ret_ty", nil) }()
				bstr := xarGoRenderStmts(cbody, "ret", alWrap((lvl + 1)), env, stblAny, nil, nil)
				call := alCat("alCatchReturn(func() any {\n", bstr, pad, "})")
				return bytesConcat(reverse(alCons(xarGoEmitRetStr(call, mode, lvl, multiRet), acc)))
			} else if alEqual(hn, "return-val") {
				pad := xarGoIndent(lvl)
				vstr := func() any { if (args == nil) { return "nil" }; return xarIndentCont(xarGoRenderExpr(alHead(args), env, stbl), pad) }()
				return bytesConcat(reverse(alCons(alCat(pad, "alReturnVal(", vstr, ")\n"), acc)))
			} else if alEqual(hn, "values") {
				vals := xarGoRenderExprList(args, env, stbl, nil)
				n := xarProperListLen(vals)
				pad := xarGoIndent(lvl)
				if alEqual(mode, "void") {
					return bytesConcat(reverse(alCons(alCat(pad, "_ = alValues(", xarIndentCont(stringJoin(vals, ", "), pad), ")\n"), acc)))
				} else if (n == 0) {
					return bytesConcat(reverse(alCons(alCat(pad, "return nil\n"), acc)))
				} else if (n == 1) {
					return bytesConcat(reverse(alCons(alCat(pad, "return ", xarIndentCont(alHead(vals), pad), "\n"), acc)))
				} else if alTruthy(multiRet) {
					return bytesConcat(reverse(alCons(alCat(pad, "return ", xarIndentCont(stringJoin(vals, ", "), pad), "\n"), acc)))
				} else {
					return bytesConcat(reverse(alCons(alCat(pad, "return alValues(", xarIndentCont(stringJoin(vals, ", "), pad), ")\n"), acc)))
				}
			} else {
				estr := func() any { if alEqual(mode, "void") { return xarGoRenderExpr(cur, env, stbl) }; return xarGoRenderRetExpr(cur, env, stbl) }()
				return bytesConcat(reverse(alCons(xarGoEmitRetStr(estr, mode, lvl, multiRet), acc)))
			}
		} else {
			estr := func() any { if alEqual(mode, "void") { return xarGoRenderExpr(cur, env, stbl) }; return xarGoRenderRetExpr(cur, env, stbl) }()
			return bytesConcat(reverse(alCons(xarGoEmitRetStr(estr, mode, lvl, multiRet), acc)))
		}
	}
}

func init() {
	xarCgeMTwin(
		def(
			xarLBindParamsLoop,
			ps(isMacro, env, stbl, accN, accT, accP, accU),
			func() any {
				kw := xarEnvKw(env)
				if (ps == nil) {
					return alValues(reverse(accN), reverse(accT), nil, reverse(accP), reverse(accU), env)
				} else if (pairp(ps) && symbolp(alHead(ps)) && alEqual(stringDowncase(alStr(alHead(ps))), "&rest")) {
					if pairp(alTail(ps)) {
						sym, hasTy, ty, hasPred, pred := xarSplitTypedParam(alHead(alTail(ps)))
						nm, env2 := xarLEnvAllocWild(sym, env)
						tys := func() any { if alTruthy(hasTy) { return xarLRenderType(xarRestElemTy(ty, env, stbl), kw, env, stbl) }; return xarLPick("any", "AlVal") }()
						naccP := func() any { if alTruthy(hasPred) { return alCons(pred, accP) }; return accP }()
						return alValues(reverse(alCons(nm, accN)), reverse(alCons(tys, accT)), true, reverse(naccP), reverse(accU), env2)
					} else {
						return alValues(reverse(accN), reverse(accT), nil, reverse(accP), reverse(accU), env)
					}
				} else if pairp(ps) {
					sym, hasTy, ty, hasPred, pred := xarSplitTypedParam(alHead(ps))
					nm, env2 := xarLEnvAllocWild(sym, env)
					tys := func() any { if alTruthy(hasTy) { return (xarLPick(xarLRenderType, xarLRenderParamType))(xarLPick(xarT21BorErase(ty), ty), kw, env, stbl) }; return xarLPick("any", "auto") }()
					naccP := func() any { if alTruthy(hasPred) { return alCons(pred, accP) }; return accP }()
					naccU := func() any { if (alTruthy(hasTy) && alTruthy(xarTyIsUniqueP(ty))) { return alCons(alCat(nm, ": ", alStr(ty)), accU) }; return accU }()
					return xarLBindParamsLoop(
						alTail(ps),
						isMacro,
						env2,
						stbl,
						alCons(nm, accN),
						alCons(tys, accT),
						naccP,
						naccU,
					)
				} else if symbolp(ps) {
					nm, env2 := xarLEnvAllocWild(ps, env)
					return alValues(reverse(alCons(nm, accN)), reverse(alCons(xarLPick("any", "auto"), accT)), isMacro, reverse(accP), reverse(accU), env2)
				} else {
					return alValues(reverse(accN), reverse(accT), nil, reverse(accP), reverse(accU), env)
				}
			}(),
		),
	)
}

func init() {
	xarCgeMTwin(
		def(
			xarLBindParams,
			params(isMacro, env0, stbl),
			func() any {
				topUsed := xarEnvUsed(env0)
				paramEnv0 := xarEnvWithUsed(env0, map[any]any{})
				pnames, ptypes, hasRest, preqs, uniqPs, env1Raw := xarLBindParamsLoop(params, isMacro, paramEnv0, stbl, nil, nil, nil, nil)
				env1 := xarEnvWithUsed(env1Raw, xarMergeUsedLoop(mapKeys(xarEnvUsed(env1Raw)), topUsed))
				return alValues(pnames, ptypes, hasRest, preqs, uniqPs, env1)
			}(),
		),
	)
}

// Record rendered Go parameter types in the function-local symbol table so `match` can recognize
// concrete 1-variant struct scrutinees.
func xarGoRecordParamTypes(pnames any, ptypes any, stbl any) any {
	if ((pnames == nil) || (ptypes == nil)) {
		return stbl
	} else {
		nm := alHead(pnames)
		ty := alHead(ptypes)
		return xarGoRecordParamTypes(
			alTail(pnames),
			alTail(ptypes),
			func() any { if (stringp(ty) && (!(alEqual(ty, "any")))) { return alPut(stbl, alCat("__go_ltype_", nm), ty) }; return stbl }(),
		)
	}
}

// Format bound parameter names and Go types into a parameter list, emitting `...T` for variadic `&rest` parameters.
func xarGoFmtParams(pnames any, ptypes any, hasRest any, acc any) any {
	if (pnames == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		nm := alHead(pnames)
		ty := alHead(ptypes)
		isLast := (alTail(pnames) == nil)
		entry := func() any { if (alTruthy(hasRest) && alTruthy(isLast)) { return alCat(nm, " ...", ty) }; return alCat(nm, " ", ty) }()
		return xarGoFmtParams(alTail(pnames), alTail(ptypes), hasRest, alCons(entry, acc))
	}
}

func init() {
	xarCgeMTwin(
		def(
			xarLRenderContractAsserts,
			exprs(kind, env, stbl, acc),
			func() any {
				if (exprs == nil) {
					return bytesConcat(reverse(acc))
				} else {
					es := xarLRenderCond(alHead(exprs), env, stbl)
					line := alCat(xarLPick("\talAssert(", "  al_assert("), es, ", \"", kind, xarLPick("\")\n", "\");\n"))
					return xarLRenderContractAsserts(alTail(exprs), kind, env, stbl, alCons(line, acc))
				}
			}(),
		),
		def(
			xarLRenderContractComments,
			exprs(kind, env, stbl, acc),
			func() any {
				if (exprs == nil) {
					return bytesConcat(reverse(acc))
				} else {
					es := (xarLPick(xarSanitizeComment, xarLSanitizeComment))(
						xarLRenderExpr(alHead(exprs), env, stbl),
						nil,
					)
					line := alCat(xarLPick("\t// ", "  // "), kind, ": ", es, "\n")
					return xarLRenderContractComments(alTail(exprs), kind, env, stbl, alCons(line, acc))
				}
			}(),
		),
	)
}

// Render a top-level or module `def`/`defun`/`def-`/`defmacro` as a Go `func` (with optional generic type params) or `var` constant.
func xarGoRenderDefunEnv(form any, kindTag any, env0 any, stbl any) any {
	_, fnRaw, tparams0 := xarSplitFnHdr(alHead(alTail(form)))
	tparamsAll, evars := xarPartitionTparams(tparams0)
	lenvs := xarT12LenTparams(form, tparamsAll)
	tparams := xarT12StripLenTps(tparamsAll, lenvs, nil)
	params := alHead(alTail(alTail(form)))
	rest := alTail(alTail(alTail(form)))
	kw := xarEnvKw(env0)
	cm := xarEnvCurmod(env0)
	baseFn := xarGoSanitizeIdent(fnRaw, kw)
	fnName := func() any { if ((!(cm == nil)) && (!(alTruthy(xarGoSoleModP(cm, stbl))))) { return xarGoFixHead(alCat(xarGoModFlatPfx(cm, kw), "__", baseFn), kw) }; return baseFn }()
	modCtx := xarEnvToModCtx(env0)
	tvars0, tpset0 := xarDisambigTparams(tparams, kw, true)
	tpset := xarT12TpsetWithLens(tpset0, lenvs)
	bounds := xarTparamBounds(tparams, xarHdrConstraints(alHead(alTail(form))), nil)
	evset := func() any { if (evars == nil) { return nil }; return xarTparamStrsToSet(evars, map[any]any{}) }()
	stblTp0 := xarStblWithEvset(xarStblWithTpset(stbl, tpset), evset)
	tvars, dnames, dtypes, stblTp := xarT15GoDefunWhere(alHead(alTail(form)), tvars0, tpset, env0, stblTp0)
	tdecl := xarGoFmtTparamsDecl(tvars, nil)
	reqNote := func() any { if alTruthy(xarAnyBoundsP(bounds)) { return alCat("// requires: ", xarSanitizeComment(xarBoundsNote(tvars0, bounds, stbl, kw, nil), nil), " (checked by Alien; Go reaches impls through the trait forwarders)\n") }; return "" }()
	if (!((params == nil) || pairp(params) || symbolp(params))) {
		return alCat("var ", fnName, " = ", xarGoRenderExpr(params, env0, stbl), "\n\n")
	} else {
		hasRet, rawRet, hasCap, capSpec, reqs0, ens0, decs, body := xarSplitDefunPartsEv(rest, evset)
		retTyExpr, hasRpred, rpred := func() any { if alTruthy(hasRet) { return xarSplitRetRefinementTp(rawRet, stblTp, tpset, modCtx) }; return alValues(nil, nil, nil) }()
		pnames0, ptypes0, hasRest, paramReqs, uniqPs, env1Raw := xarGoBindParams(params, alEqual(kindTag, "macro"), env0, stblTp)
		pnames := xarAppendFast(dnames, pnames0)
		ptypes := xarAppendFast(dtypes, ptypes0)
		env1 := xarT15GoBindDictsEnv(dnames, env1Raw)
		stblFn0 := xarGoRecordParamTypes(pnames, ptypes, stblTp)
		stblFn := xarT15GoRecordParamAtys(pnames0, params, stblFn0)
		reqs := xarAppendFast(paramReqs, reqs0)
		ens := func() any { if alTruthy(hasRpred) { return alCons(rpred, ens0) }; return ens0 }()
		inferredMv := func() any { if alTruthy(hasRet) { return 0 }; return xarGoBodyValuesArity(body) }()
		multiRet := alOr(
			alAnd(hasRet, func() any { return xarGoMultiRetTyP(retTyExpr) }),
			func() any {
				return (inferredMv >= 2)
			},
		)
		retAnn := func() any {
			if alTruthy(hasRet) {
				return xarGoRenderRetTypeTp(retTyExpr, kw, env1, stblFn, tpset)
			} else if (inferredMv >= 2) {
				return xarGoAnyTuple(inferredMv, nil)
			} else {
				return "any"
			}
		}()
		retMode := func() any { if (alEqual(retAnn, "any") || (alLen(retAnn) == 0)) { return "ret" }; return "ret-typed" }()
		stblBody := func() any { if (alEqual(retMode, "ret-typed") && (!alTruthy(multiRet))) { return alPut(stblFn, "__go_cur_ret_ty", retAnn) }; return alPut(stblFn, "__go_cur_ret_ty", nil) }()
		retSp := func() any { if (alLen(retAnn) == 0) { return "" }; return alCat(" ", retAnn) }()
		uniqAll := func() any { if (alTruthy(hasRet) && alTruthy(xarTyIsUniqueP(retTyExpr))) { return xarAppendFast(uniqPs, []any{alCat("-> ", alStr(retTyExpr))}) }; return uniqPs }()
		capS := func() any {
			if alTruthy(hasCap) {
				return xarFmtCapSpec(capSpec)
			} else if (!(evars == nil)) {
				return stringJoin(evars, " ")
			} else {
				return nil
			}
		}()
		kindCmt := func() any {
			if alEqual(kindTag, "local") {
				return "// local\n"
			} else if alEqual(kindTag, "macro") {
				return "// macro\n"
			} else {
				return ""
			}
		}()
		capCmt := func() any { if (capS == nil) { return "" }; return alCat("// !caps: ", xarSanitizeComment(capS, nil), "\n") }()
		uniqCmt := func() any { if (uniqAll == nil) { return "" }; return alCat("// !unique: ", xarSanitizeComment(stringJoin(uniqAll, ", "), nil), "\n") }()
		borCmt := xarT21BorComment(params, pnames0, "// &borrow: ")
		decS := xarGoRenderContractComments(decs, "decreases", env1, stblFn, nil)
		reqS := xarGoRenderContractAsserts(reqs, "requires", env1, stblFn, nil)
		pstr := xarGoFmtParams(pnames, ptypes, hasRest, nil)
		bstr := func() any {
			if (ens == nil) {
				return xarGoRenderStmts(body, retMode, 1, env1, stblBody, multiRet, nil)
			} else if alTruthy(multiRet) {
				return alCat(xarGoRenderContractComments(ens, "ensures", env1, stblFn, nil), xarGoRenderStmts(body, retMode, 1, env1, stblBody, multiRet, nil))
			} else {
				resNm, envEns := xarGoEnvAlloc(alSym("result"), env1)
				resBind := func() any { if ((alTail(body) == nil) && (!alTruthy(xarGoCompoundFormP(alHead(body))))) { return alCat("\t", resNm, " := ", xarGoRenderRetExpr(alHead(body), env1, stblBody), "\n") }; return alCat("\t", resNm, " := func()", retSp, " {\n", xarGoRenderStmts(body, retMode, 2, env1, stblBody, nil, nil), "\t}()\n") }()
				return alCat(resBind, xarGoRenderContractAsserts(ens, "ensures", envEns, stblFn, nil), "\treturn ", resNm, "\n")
			}
		}()
		return alCat(kindCmt, reqNote, capCmt, uniqCmt, borCmt, "func ", fnName, tdecl, "(", pstr, ")", retSp, " {\n", decS, reqS, bstr, "}\n\n")
	}
}

// Format Go generic type parameter declarations as `[T any, U any]` when non-empty.
func xarGoFmtTparamsDecl(tvars any, acc any) any {
	if (tvars == nil) {
		if (acc == nil) {
			return ""
		} else {
			return alCat("[", stringJoin(reverse(acc), ", "), "]")
		}
	} else {
		return xarGoFmtTparamsDecl(alTail(tvars), alCons(alCat(alHead(tvars), " any"), acc))
	}
}

// Exported Go name of a trait resolved in `env`, prefixing non-sole inline modules (`M__Ord`)
// and honoring the declaration's own casing.
func xarGoTraitNameIn(traw string, env any, stbl any, kw any) string {
	tkey := xarResolveTraitKeyEnv(traw, env, stbl)
	tmod := xarTraitKeyMod(tkey, stbl)
	tbase := xarTraitKeyBase(tkey, stbl)
	pbase := xarGoPascalIdent(alMapGetOr(stbl, alCat("__trait_pascal_", tkey), tbase), kw)
	if ((!(tmod == nil)) && (!(alTruthy(xarGoSoleModP(tmod, stbl))))) {
		return xarGoFixHead(alCat(xarGoModPascalPfx(tmod, kw), "__", pbase), kw)
	} else {
		return pbase
	}
}

// Format the `name Type` parameters of a Go trait method or generated forwarder.
func xarGoSigParams(params any, env any, stbl any, kw any, tpset any, acc XarStrlist) string {
	if (!pairp(params)) {
		return stringJoin(reverse(acc), ", ")
	} else {
		psym, hasTy, ty := xarSplitTypedItem(alHead(params))
		return xarGoSigParams(
			alTail(params),
			env,
			stbl,
			kw,
			tpset,
			alCons(alCat(xarGoSanitizeIdent(alStr(psym), kw), " ", func() any { if alTruthy(hasTy) { return xarGoRenderTypeTp(ty, kw, env, stbl, tpset) }; return "any" }()), acc),
		)
	}
}

// Argument list of a generated Go forwarder, the parameter names in declaration order.
func xarGoSigArgs(params any, kw any, acc XarStrlist) string {
	if (!pairp(params)) {
		return stringJoin(reverse(acc), ", ")
	} else {
		psym, _, _ := xarSplitTypedItem(alHead(params))
		return xarGoSigArgs(alTail(params), kw, alCons(xarGoSanitizeIdent(alStr(psym), kw), acc))
	}
}

// Emit the method set of a Go trait interface.
func xarGoTraitMethods(ms any, env any, stbl any, kw any, tpset any, acc XarStrlist) string {
	if (ms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mraw, params, hasRet, ret := xarTraitMethodParts(alHead(ms))
		return xarGoTraitMethods(
			alTail(ms),
			env,
			stbl,
			kw,
			tpset,
			alCons(alCat("\t", xarGoSanitizeIdent(mraw, kw), "(", xarGoSigParams(params, env, stbl, kw, tpset, nil), ") ", func() any { if alTruthy(hasRet) { return xarGoRenderRetTypeTp(ret, kw, env, stbl, tpset) }; return "any" }(), "\n"), acc),
		)
	}
}

// Render a Wave-T9C trait as a Go constraint interface embedding its supertraits, plus the defaults
// struct its impls embed.
func xarGoRenderTraitEnv(f any, env any, stbl any) any {
	if alTruthy(xarT15TraitP(f)) {
		return alCat(xarT18bTraitEffComment(f, "// "), xarT15GoRenderTrait(f, env, stbl), xarT18bGoT15DynIface(f, env, stbl))
	} else if alTruthy(xarT18bTraitIsDynP(f)) {
		return xarT18bGoDynTrait(f, env, stbl)
	} else {
		traw, tyvar := xarTraitHdr(f)
		kw := xarEnvKw(env)
		tname := xarGoTraitNameIn(traw, env, stbl, kw)
		tv := func() any { if alEqual(tyvar, "") { return "" }; return xarGoPascalIdent(tyvar, kw) }()
		tpset := func() any { if alEqual(tyvar, "") { return nil }; return alPut(map[any]any{}, tyvar, tv) }()
		stblTp := xarStblWithTpset(stbl, tpset)
		body := xarGoTraitMethods(xarTraitMethods(f), env, stblTp, kw, tpset, nil)
		sups := xarMapList(
			xarTraitSuperRaws(f),
			func(r any) any {
				return alCat("\t", xarGoTraitNameIn(r, env, stbl, kw), func() any { if alEqual(tv, "") { return "" }; return alCat("[", tv, "]") }(), "\n")
			},
		)
		return alCat("// ", xarSanitizeComment(xarTraitNote(tname), nil), "\n", xarT18bTraitEffComment(f, "// "), "type ", tname, func() any { if alEqual(tv, "") { return "" }; return alCat("[", tv, " any]") }(), " interface {\n", bytesConcat(sups), body, "}\n\n", xarGoTraitDefaults(f, tname, tv, env, stblTp, kw, tpset))
	}
}

// Go spelling of the reference a trait's defaults struct makes to one default's shared function,
// resolved through the scope like any call so a module-homed function gets its flattened name.
func xarGoDefaultRef(tf any, mlow string, env any, stbl any, kw any) string {
	return xarGoRenderExpr(xarTraitDefaultRef(tf, mlow), env, stbl)
}

// Collision-free Go name of the struct carrying a trait's default methods (`OrdDefaults`).
func xarGoDefaultsName(tname string, stbl any) string {
	return xarT11Fresh(alCat(tname, "Defaults"), stbl)
}

// Emit a trait's Go default-method helper: an empty generic struct whose methods forward to the
// shared default functions, which every impl struct embeds so an omitted method is promoted from it.
func xarGoTraitDefaults(f any, tname string, tv string, env any, stbl any, kw any, tpset any) string {
	ds := xarFilter(
		xarTraitDefaults(f),
		func(d any) any {
			return (!(alTruthy(xarDefaultMonoP(f, d))))
		},
	)
	if (ds == nil) {
		return ""
	} else {
		traw, _ := xarTraitHdr(f)
		dn := xarGoDefaultsName(tname, stbl)
		recv := func() any { if alEqual(tv, "") { return dn }; return alCat(dn, "[", tv, "]") }()
		tlow := stringDowncase(traw)
		return alCat("// ", dn, " supplies ", tname, "'s default methods: an impl struct embeds it and inherits each method it omits.\n", "type ", dn, func() any { if alEqual(tv, "") { return "" }; return alCat("[", tv, " any]") }(), " struct{}\n\n", bytesConcat(
			xarMapList(
				ds,
				func(d any) any {
					params, hasRet, ret, _ := xarDefaultParts(d)
					return alCat("func (", recv, ") ", xarGoSanitizeIdent(alStr(alHead(alTail(d))), kw), "(", xarGoSigParams(params, env, stbl, kw, tpset, nil), ") ", func() any { if alTruthy(hasRet) { return xarGoRenderRetTypeTp(ret, kw, env, stbl, tpset) }; return "any" }(), " {\n", "\treturn ", xarGoDefaultRef(f, stringDowncase(alStr(alHead(alTail(d)))), env, stbl, kw), "(", xarGoSigArgs(params, kw, nil), ")\n}\n\n")
				},
			),
		))
	}
}

// Resolve a per-impl or forwarder function name in Go for module `mod`, applying the flattened
// inline-module prefix when `mod` is non-nil and not the sole package module.
func xarGoModFnNameFor(raw string, mod any, stbl any, kw any) string {
	base := xarGoSanitizeIdent(raw, kw)
	if ((!(mod == nil)) && (!(alTruthy(xarGoSoleModP(mod, stbl))))) {
		return xarGoFixHead(alCat(xarGoModFlatPfx(mod, kw), "__", base), kw)
	} else {
		return base
	}
}

// Resolve a per-impl function name in Go using the active scope's enclosing module.
func xarGoModFnName(raw string, env any, stbl any, kw any) string {
	return xarGoModFnNameFor(raw, xarEnvCurmod(env), stbl, kw)
}

// Emit the Go dictionary methods of one impl, each forwarding to the per-impl function that carries
// the rendered body (instantiated explicitly with a parameterized impl's type parameters).
func xarGoImplMethods(ds any, recv string, base string, env any, stbl any, kw any, acc XarStrlist) string {
	if (ds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		d := alHead(ds)
		mlow := stringDowncase(xarImplMemberName(d))
		lb := stringFind(recv, "[", 0)
		fn := alCat(xarGoModFnName(alCat(base, "-", mlow), env, stbl, kw), func() any { if (lb < 0) { return "" }; return alSub(recv, lb, alLen(recv)) }())
		params, hasRet, ret := xarDefSigParts(d)
		return xarGoImplMethods(
			alTail(ds),
			recv,
			base,
			env,
			stbl,
			kw,
			alCons(alCat("func (", recv, ") ", xarGoSanitizeIdent(mlow, kw), "(", xarGoSigParams(params, env, stbl, kw, nil, nil), ") ", func() any { if alTruthy(hasRet) { return xarGoRenderRetType(ret, kw, env, stbl) }; return "any" }(), " {\n", "\treturn ", fn, "(", xarGoSigArgs(params, kw, nil), ")\n}\n\n"), acc),
		)
	}
}

// Format the `x any, y any` parameter list a Go forwarder declares: one forwarder spans every impl
// of the method, so its parameters stay dynamically typed and each clause asserts its own types.
func xarGoAnyParams(params any, kw any, acc XarStrlist) string {
	if (!pairp(params)) {
		return stringJoin(reverse(acc), ", ")
	} else {
		psym, _, _ := xarSplitTypedItem(alHead(params))
		return xarGoAnyParams(
			alTail(params),
			kw,
			alCons(alCat(xarGoSanitizeIdent(alStr(psym), kw), " any"), acc),
		)
	}
}

// Format one impl clause's arguments using the forwarder's own parameter names `fnames`, asserting
// each argument to the type that impl declares so impls with different parameter names stay valid.
func xarGoAssertArgs(fnames XarStrlist, params any, env any, stbl any, kw any, acc XarStrlist) string {
	if ((fnames == nil) || (!pairp(params))) {
		return stringJoin(reverse(acc), ", ")
	} else {
		_, hasTy, ty := xarSplitTypedItem(alHead(params))
		nm := alHead(fnames)
		return xarGoAssertArgs(
			alTail(fnames),
			alTail(params),
			env,
			stbl,
			kw,
			alCons(func() any { if alTruthy(hasTy) { return alCat(nm, ".(", xarGoRenderType(ty, kw, env, stbl), ")") }; return nm }(), acc),
		)
	}
}

// Emit one type-asserted `if` clause per impl record in a Go multi-impl forwarder, resolving each
// impl's helper function and target type in that impl's own module scope, adding a `len(...)` check
// for a length-indexed vector impl, instantiating a parameterized impl's function at `any` explicitly
// (Go cannot infer it through a generic interface ADT), and leaving the last impl unguarded.
func xarGoForwarderClauses(recs any, tkey string, mlow string, fnames XarStrlist, vn string, env any, stbl any, kw any, acc XarStrlist) string {
	if (recs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		rec := alHead(recs)
		f := xarImplRecForm(rec)
		imod := xarImplRecMod(rec)
		ienv := xarImplRecEnv(rec, env)
		_, ty := xarImplHdr(f)
		last := (alTail(recs) == nil)
		d := alHead(xarFilter(
			xarImplMembers(f),
			func(m any) any {
				return alEqual(stringDowncase(xarImplMemberName(m)), mlow)
			},
		))
		cs := xarImplCons(f)
		fn := alCat(xarGoModFnNameFor(alCat(xarImplBaseRawIn(tkey, imod, ty), "-", mlow), imod, stbl, kw), func() any {
			if (cs == nil) {
				return ""
			} else {
				return alCat("[", stringJoin(
					xarMapList(
						cs,
						func(_c any) any {
							return "any"
						},
					),
					", ",
				), "]")
			}
		}())
		stblA := xarGoAnyTparamsStbl(f, stbl)
		gty := xarGoRenderType(ty, kw, ienv, stblA)
		vlen := xarTySizedLen(ty)
		lchk := func() any { if (vlen >= 0) { return alCat(" && len(", vn, ".(", gty, ")) == ", alStr(vlen)) }; return "" }()
		params, _, _ := xarDefSigParts(d)
		pclause := xarT18bGoPstructFwdClause(f, d, tkey, mlow, fnames, vn, last, ienv, stbl, kw)
		call := alCat(fn, "(", xarGoAssertArgs(fnames, params, ienv, stblA, kw, nil), ")")
		return xarGoForwarderClauses(
			alTail(recs),
			tkey,
			mlow,
			fnames,
			vn,
			env,
			stbl,
			kw,
			alCons(func() any {
				if (!(pclause == nil)) {
					return pclause
				} else if alTruthy(last) {
					return alCat("\treturn ", call, "\n")
				} else {
					return alCat("\tif _, ok := ", vn, ".(", gty, "); ok", lchk, " {\n", "\t\treturn ", call, "\n\t}\n")
				}
			}(), acc),
		)
	}
}

// Symbol table spelling a parameterized impl's type parameters as `any`, the element type a Go
// forwarder asserts (`x.([]any)`) since a type switch cannot name a generic instantiation.
func xarGoAnyTparamsStbl(impl any, stbl any) any {
	cs := xarImplCons(impl)
	if (cs == nil) {
		return stbl
	} else {
		return xarStblWithTpset(
			stbl,
			xarGoImplTpset(
				cs,
				xarMapList(
					cs,
					func(_c any) any {
						return "any"
					},
				),
				map[any]any{},
			),
		)
	}
}

// Check whether every impl record in `recs` renders the same Go return type for `mlow`; return that
// common type, or `"any"` when impls disagree (such as a method returning the trait's type parameter `a`).
func xarGoCommonRetType(recs any, mlow string, cur string, env any, stbl any, kw any) string {
	if (recs == nil) {
		return cur
	} else {
		rec := alHead(recs)
		f := xarImplRecForm(rec)
		ienv := xarImplRecEnv(rec, env)
		d := alHead(xarFilter(
			xarImplMembers(f),
			func(m any) any {
				return alEqual(stringDowncase(xarImplMemberName(m)), mlow)
			},
		))
		_, hasRet, ret := xarDefSigParts(d)
		rty := func() any { if alTruthy(hasRet) { return xarGoRenderRetType(ret, kw, ienv, xarGoAnyTparamsStbl(f, stbl)) }; return "any" }()
		if alEqual(cur, "") {
			return xarGoCommonRetType(alTail(recs), mlow, rty, env, stbl, kw)
		} else if alEqual(xarStripBlkCmts(cur), xarStripBlkCmts(rty)) {
			return xarGoCommonRetType(alTail(recs), mlow, cur, env, stbl, kw)
		} else {
			return "any"
		}
	}
}

// Emit the Go monomorphic forwarders of a trait: one package-level function per method (prefixed with
// the trait's declaring module when non-sole), forwarding to the single impl or asserting types across several.
func xarGoTraitForwarders(mlows any, tkey string, tf any, recs any, env any, stbl any, kw any, acc XarStrlist) string {
	if (mlows == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mlow := alHead(mlows)
		tmod := xarTraitKeyMod(tkey, stbl)
		defs := xarFilter(
			recs,
			func(r any) any {
				return xarImplHasMemberP(xarImplRecForm(r), mlow)
			},
		)
		skip := ((defs == nil) || (!(alTruthy(xarTraitOwnsMethodP(tkey, mlow, stbl)))))
		return xarGoTraitForwarders(
			alTail(mlows),
			tkey,
			tf,
			recs,
			env,
			stbl,
			kw,
			func() any {
				if alTruthy(skip) {
					return acc
				} else {
					r0 := alHead(defs)
					f0 := xarImplRecForm(r0)
					d := alHead(xarFilter(
						xarImplMembers(f0),
						func(m any) any {
							return alEqual(stringDowncase(xarImplMemberName(m)), mlow)
						},
					))
					params, _, _ := xarDefSigParts(d)
					didx := xarTraitDispatchIdx(mlow, tf)
					names := xarMapList(
						xarParamSyms(params, nil),
						func(ps any) any {
							return xarGoSanitizeIdent(alStr(ps), kw)
						},
					)
					vn := func() any { if ((didx < 0) || (didx >= xarProperListLen(names))) { return "" }; return nth(didx, names) }()
					ordered := func() any {
						if (alTail(defs) == nil) {
							return defs
						} else if alEqual(vn, "") {
							return []any{r0}
						} else {
							return defs
						}
					}()
					retS := xarGoCommonRetType(ordered, mlow, "", env, stbl, kw)
					fwdNm := xarGoModFnNameFor(mlow, tmod, stbl, kw)
					return alCons(alCat("// ", xarSanitizeComment(
						alCat("Alien resolves trait method ", mlow, " statically; this view forwards to the impls."),
						nil,
					), "\n", "func ", fwdNm, "(", xarGoAnyParams(params, kw, nil), ") ", retS, " {\n", xarGoForwarderClauses(ordered, tkey, mlow, names, vn, env, stbl, kw, nil), "}\n\n"), acc)
				}
			}(),
		)
	}
}

// Flatten an impl target type into a Go label resolved in `env`/`stbl`, qualifying non-sole module
// types (`m-pt` -> `MPt`, `n-pt` -> `NPt`) so Go impl dict types never collide across modules.
func xarGoImplTyLabel(ty any, env any, stbl any) string {
	if symbolp(ty) {
		raw := alStr(ty)
		if ((env == nil) || (stbl == nil)) {
			return stringDowncase(raw)
		} else {
			tmod, mem := xarResolveModSym(raw, true, env, stbl)
			if (tmod == nil) {
				return stringDowncase(raw)
			} else if alTruthy(xarGoSoleModP(tmod, stbl)) {
				return stringDowncase(mem)
			} else {
				return alCat(xarSlashToDash(tmod), "-", stringDowncase(mem))
			}
		}
	} else if (ty == nil) {
		return "nil"
	} else if pairp(ty) {
		return stringJoin(
			xarMapList(
				ty,
				func(x any) any {
					return xarGoImplTyLabel(x, env, stbl)
				},
			),
			"-",
		)
	} else {
		return stringDowncase(alStr(ty))
	}
}

// Render a Wave-T9C impl in Go: the per-impl functions, a dictionary type (generic for a parameterized
// impl, embedding supertrait impls and inherited defaults) carrying the trait methods and prefixed by
// the trait's and target type's modules when non-sole, a compile-time conformance check (concrete
// impls of declared traits), and the monomorphic forwarders.
func xarGoRenderImplEnv(f any, env any, stbl any) any {
	if alTruthy(xarT15ImplP(f, env, stbl)) {
		return alCat(xarT15GoRenderImpl(f, env, stbl), xarT18bGoDynImplExtra(f, env, stbl))
	} else {
		traw, ty := xarImplHdr(f)
		kw := xarEnvKw(env)
		cm := xarEnvCurmod(env)
		tkey := xarResolveTraitKeyEnv(traw, env, stbl)
		tname := xarGoTraitNameIn(traw, env, stbl, kw)
		base := xarImplBaseRawIn(tkey, cm, ty)
		cs := xarImplCons(f)
		tvars := xarMapList(
			cs,
			func(c any) any {
				return xarGoPascalIdent(stringDowncase(alStr(alHead(c))), kw)
			},
		)
		tpset := xarGoImplTpset(cs, tvars, map[any]any{})
		stblIp := func() any { if (cs == nil) { return stbl }; return xarStblWithTpset(stbl, tpset) }()
		recv0 := xarGoImplRecvIn(f, env, stbl, kw)
		recv := func() any { if (tvars == nil) { return recv0 }; return alCat(recv0, "[", stringJoin(tvars, ", "), "]") }()
		ds := xarFilter(
			xarImplMembers(f),
			func(d any) any {
				return alOr(
					(!(alTruthy(xarImplMemberStubP(f, d)))),
					func() any {
						return xarStrInListP(stringDowncase(xarImplMemberName(d)), xarImplMonoStubLows(f))
					},
				)
			},
		)
		bodies := xarGoRenderImplBodies(xarImplRenamedMembersIn(f, tkey, cm), env, stbl, nil)
		tf := xarTraitFormOf(tkey, stbl)
		isDyn := alAnd((!(tf == nil)), func() any { return xarT18bTraitIsDynP(tf) })
		recs := xarTraitImplRecs(tkey, stbl)
		gen := func() any {
			if (tf == nil) {
				return nil
			} else {
				_, tyv := xarTraitHdr(tf)
				return (!(alEqual(tyv, "")))
			}
		}()
		tystr := xarGoRenderType(ty, kw, env, stblIp)
		embeds := func() any { if (tf == nil) { return nil }; return xarGoImplEmbeds(f, tf, ty, tystr, gen, tpset, env, stbl, kw) }()
		conf := func() any { if ((tf == nil) || (!(cs == nil)) || alTruthy(isDyn)) { return "" }; return alCat("var _ ", tname, func() any { if alTruthy(gen) { return alCat("[", tystr, "]") }; return "" }(), " = ", recv0, "{}\n\n") }()
		dynExtra := func() any { if alTruthy(isDyn) { return xarT18bGoDynImplExtra(f, env, stbl) }; return "" }()
		pstructExtra := xarT18bGoPstructMethods(f, tkey, base, tvars, stblIp, env, stbl, kw)
		fwd := func() any {
			if alTruthy(xarImplIsLastRecP(f, cm, recs)) {
				return xarGoTraitForwarders(
					xarTraitMethodLows(tf, xarTraitImpls(tkey, stbl)),
					tkey,
					tf,
					recs,
					env,
					stbl,
					kw,
					nil,
				)
			} else {
				return ""
			}
		}()
		return alCat(bodies, pstructExtra, "// ", xarSanitizeComment(alCat("Alien impl (", tname, " ", xarTyExprLabel(ty), ")"), nil), "\n", func() any {
			if alTruthy(isDyn) {
				return ""
			} else {
				return alCat("type ", recv0, func() any {
					if (tvars == nil) {
						return ""
					} else {
						return alCat("[", stringJoin(
							xarMapList(
								tvars,
								func(v any) any {
									return alCat(v, " any")
								},
							),
							", ",
						), "]")
					}
				}(), func() any {
					if (embeds == nil) {
						return " struct{}\n\n"
					} else {
						return alCat(" struct {\n", bytesConcat(
							xarMapList(
								embeds,
								func(e any) any {
									return alCat("\t", e, "\n")
								},
							),
						), "}\n\n")
					}
				}(), xarGoImplMethods(ds, recv, base, env, stblIp, kw, nil))
			}
		}(), conf, dynExtra, fwd)
	}
}

// Map each lowercased parameterized-impl type parameter to its Go name.
// local
func xarGoImplTpset(cs any, tvars any, m any) any {
	if ((cs == nil) || (tvars == nil)) {
		return m
	} else {
		return xarGoImplTpset(
			alTail(cs),
			alTail(tvars),
			alPut(m, stringDowncase(alStr(alHead(alHead(cs)))), alHead(tvars)),
		)
	}
}

// Fields a Go impl struct embeds: the same type's impl structs of every supertrait (so the struct
// satisfies the embedded interfaces) and the trait's defaults struct when the impl inherits a default.
func xarGoImplEmbeds(f any, tf any, ty any, tystr string, gen any, tpset any, env any, stbl any, kw any) any {
	lab := xarTyExprLabel(ty)
	supRecs := xarGoSuperImplRecs(xarTraitSuperRaws(tf), lab, env, stbl, nil)
	supFields := xarMapList(
		supRecs,
		func(r any) any {
			i := xarImplRecForm(r)
			ienv := xarImplRecEnv(r, env)
			cs := xarImplCons(i)
			return alCat(xarGoImplRecvIn(i, ienv, stbl, kw), func() any {
				if (cs == nil) {
					return ""
				} else {
					return alCat("[", stringJoin(
						xarMapList(
							cs,
							func(c any) any {
								v := stringDowncase(alStr(alHead(c)))
								return alMapGetOr(tpset, v, xarGoPascalIdent(v, kw))
							},
						),
						", ",
					), "]")
				}
			}())
		},
	)
	dflt := func() any {
		if (xarProperListLen(xarImplDefaultStubLows(f)) == xarProperListLen(xarImplMonoStubLows(f))) {
			return nil
		} else {
			traw, _ := xarTraitHdr(tf)
			return []any{alCat(xarGoDefaultsName(xarGoTraitNameIn(traw, env, stbl, kw), stbl), func() any { if alTruthy(gen) { return alCat("[", tystr, "]") }; return "" }())}
		}
	}()
	return xarAppendFast(supFields, dflt)
}

// For each supertrait, the impl record of it for the same type (matched by type label) resolved in
// `env`, when one exists, so a module-scoped supertrait's impl is found under its canonical key.
// local
func xarGoSuperImplRecs(raws any, lab string, env any, stbl any, acc any) any {
	if (raws == nil) {
		return reverse(acc)
	} else {
		hit := alHead(xarFilter(
			xarTraitImplRecs(xarResolveTraitKeyEnv(alHead(raws), env, stbl), stbl),
			func(r any) any {
				_, ity := xarImplHdr(xarImplRecForm(r))
				return alEqual(xarTyExprLabel(ity), lab)
			},
		))
		return xarGoSuperImplRecs(
			alTail(raws),
			lab,
			env,
			stbl,
			func() any { if (hit == nil) { return acc }; return alCons(hit, acc) }(),
		)
	}
}

// Collision-free Go name of an impl's dictionary struct resolved in `env` (`OrdI64`, `M__OrdPt`),
// qualifying a non-sole module's trait and target type so dict types never collide across modules.
func xarGoImplRecvIn(impl any, env any, stbl any, kw any) string {
	traw, ty := xarImplHdr(impl)
	return xarT11Fresh(
		xarGoFixHead(
			alCat(xarGoTraitNameIn(traw, env, stbl, kw), xarGoPascalIdent(xarGoImplTyLabel(ty, env, stbl), kw)),
			kw,
		),
		stbl,
	)
}

// Render the per-impl member functions of an impl with the ordinary Go function renderer.
func xarGoRenderImplBodies(ds any, env any, stbl any, acc XarStrlist) string {
	if (ds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xarGoRenderImplBodies(
			alTail(ds),
			env,
			stbl,
			alCons(xarGoRenderDefunEnv(alHead(ds), "pub", env, stbl), acc),
		)
	}
}

// Format Go generic type argument applications as `[T, U]` when non-empty.
func xarGoFmtTparamsUse(tvars any) any {
	if (tvars == nil) {
		return ""
	} else {
		return alCat("[", stringJoin(tvars, ", "), "]")
	}
}

// Prepare deduplicated exported Go field names, constructor param names, and field types, adding `*` on direct self-recursive fields.
func xarGoPrepStructFields(fields any, env any, stbl any, kw any, slow any, tpset any, accFn any, accPn any, accT any, seenF any) (any, any, any) {
	if (!pairp(fields)) {
		return reverse(accFn), reverse(accPn), reverse(accT)
	} else {
		fsym, hasTy, ty := xarSplitTypedItem(alHead(fields))
		fbase := xarGoFieldName(alStr(fsym), kw)
		fnm := func() any { if alHas(seenF, fbase) { return xarMangleFresh(fbase, 2, seenF, seenF) }; return fbase }()
		pnm := xarGoSanitizeIdent(alStr(fsym), kw)
		fty0 := func() any { if alTruthy(hasTy) { return xarGoRenderTypeTp(ty, kw, env, stbl, tpset) }; return "any" }()
		isSelf := alAnd(
			hasTy,
			func() any {
				return ((!(slow == nil)) &&
					((symbolp(ty) && alEqual(stringDowncase(alStr(ty)), slow)) ||
						(pairp(ty) && symbolp(alHead(ty)) && alEqual(stringDowncase(alStr(alHead(ty))), slow))))
			},
		)
		fty := func() any { if alTruthy(isSelf) { return alCat("*", fty0) }; return fty0 }()
		return xarGoPrepStructFields(
			alTail(fields),
			env,
			stbl,
			kw,
			slow,
			tpset,
			alCons(fnm, accFn),
			alCons(pnm, accPn),
			alCons(fty, accT),
			alPut(seenF, fnm, true),
		)
	}
}

// Format Go struct field declarations as tab-indented `Field Type` lines.
func xarGoStructFieldLines(fnames any, ftypes any, acc any) any {
	if (fnames == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xarGoStructFieldLines(
			alTail(fnames),
			alTail(ftypes),
			alCons(alCat("\t", alHead(fnames), " ", alHead(ftypes), "\n"), acc),
		)
	}
}

func init() {
	xarCgeMTwin(
		def(
			xarLCtorParams,
			pnames(ftypes, acc),
			func() any {
				if (pnames == nil) {
					return stringJoin(reverse(acc), ", ")
				} else {
					return xarLCtorParams(
						alTail(pnames),
						alTail(ftypes),
						alCons(xarLPick(alCat(alHead(pnames), " ", alHead(ftypes)), alCat(alHead(ftypes), " ", alHead(pnames))), acc),
					)
				}
			}(),
		),
	)
}

// Render `(struct ...)` / `(defstruct ...)` as a Go `type ... struct` declaration plus a `make*` constructor unless user-defined.
func xarGoRenderDefstructEnv(form any, env any, stbl any) any {
	_, snameRaw, tparams := xarSplitTypeHdr(alHead(alTail(form)))
	kw := xarEnvKw(env)
	cm := xarEnvCurmod(env)
	slow := stringDowncase(snameRaw)
	cname := xarGoLookupPascal(snameRaw, env, stbl, kw)
	tvars, tpset := xarDisambigTparams(tparams, kw, true)
	tdecl := xarGoFmtTparamsDecl(tvars, nil)
	tuse := xarGoFmtTparamsUse(tvars)
	stblTp := xarStblWithHdrParams(stbl, tpset, tparams)
	fields := xarStructFieldsCtx(
		form,
		stblTp,
		func() any { if (tpset == nil) { return map[any]any{} }; return tpset }(),
		xarEnvToModCtx(env),
	)
	fnames, pnames, ftypes := xarGoPrepStructFields(fields, env, stblTp, kw, slow, tpset, nil, nil, nil, map[any]any{})
	tdef := func() any { if (fnames == nil) { return alCat("type ", cname, tdecl, " struct{}\n\n") }; return alCat("type ", cname, tdecl, " struct {\n", xarGoStructFieldLines(fnames, ftypes, nil), "}\n\n") }()
	makeRaw := alCat("make-", snameRaw)
	userHasMake := (!(alGet(xarEnvRmap(env), makeRaw) == nil))
	makeBase := xarGoSanitizeIdent(makeRaw, kw)
	makeFn := func() any { if ((!(cm == nil)) && (!(alTruthy(xarGoSoleModP(cm, stbl))))) { return xarGoFixHead(alCat(xarGoModFlatPfx(cm, kw), "__", makeBase), kw) }; return makeBase }()
	ctor := func() any { if alTruthy(userHasMake) { return "" }; return alCat("func ", makeFn, tdecl, "(", xarGoCtorParams(pnames, ftypes, nil), ") ", cname, tuse, " {\n", "\treturn ", cname, tuse, "{", xarFmtRustClosureParams(fnames, pnames, nil), "}\n", "}\n\n") }()
	return alCat(tdef, ctor)
}

// Render each `(data ...)` ADT variant as a Go struct type, omitting the marker method for 1-variant
// same-name ADTs and disambiguating any colliding variant struct name in multi-variant ADTs.
func xarGoRenderDataVariants(variants any, env any, tname any, tvars any, tpset any, stbl any, kw any, omitIface any, acc any) any {
	if (variants == nil) {
		return bytesConcat(reverse(acc))
	} else {
		v := alHead(variants)
		vraw := func() any { if pairp(v) { return alStr(alHead(v)) }; return alStr(v) }()
		vname0 := xarGoLookupPascal(vraw, env, stbl, kw)
		vname := func() any { if ((!alTruthy(omitIface)) && alEqual(vname0, tname)) { return alCat(vname0, "Variant") }; return vname0 }()
		fields := func() any { if pairp(v) { return alTail(v) }; return nil }()
		tdecl := xarGoFmtTparamsDecl(tvars, nil)
		tuse := xarGoFmtTparamsUse(tvars)
		marker := alCat("is", tname, "()")
		fnames, _, ftypes := xarGoPrepStructFields(fields, env, stbl, kw, nil, tpset, nil, nil, nil, map[any]any{})
		mdef := func() any { if alTruthy(omitIface) { return "" }; return alCat("func (", vname, tuse, ") ", marker, " {}\n\n") }()
		vdef := func() any { if (fnames == nil) { return alCat("type ", vname, tdecl, " struct{}\n\n", mdef) }; return alCat("type ", vname, tdecl, " struct {\n", xarGoStructFieldLines(fnames, ftypes, nil), "}\n\n", mdef) }()
		return xarGoRenderDataVariants(
			alTail(variants),
			env,
			tname,
			tvars,
			tpset,
			stbl,
			kw,
			omitIface,
			alCons(vdef, acc),
		)
	}
}

// Render an algebraic `(data ...)` type as a Go sealed marker interface followed by concrete variant
// struct types, or directly as a concrete struct when a single variant shares the ADT's exact name.
func xarGoRenderDataEnv(form any, env any, stbl any) any {
	_, tnameRaw, tparams := xarSplitTypeHdr(alHead(alTail(form)))
	kw := xarEnvKw(env)
	tname := xarGoLookupPascal(tnameRaw, env, stbl, kw)
	tvars, tpset := xarDisambigTparams(tparams, kw, true)
	stblTp := xarStblWithHdrParams(stbl, tpset, tparams)
	tdecl := xarGoFmtTparamsDecl(tvars, nil)
	vs := alTail(alTail(form))
	singleSame := alAnd(
		pairp(vs),
		func() any {
			return alAnd(
				(alTail(vs) == nil),
				func() any {
					return func() any {
						v0 := alHead(vs)
						vraw := func() any { if pairp(v0) { return alStr(alHead(v0)) }; return alStr(v0) }()
						return alEqual(xarGoLookupPascal(vraw, env, stbl, kw), tname)
					}()
				},
			)
		},
	)
	iface := func() any { if alTruthy(singleSame) { return "" }; return alCat("type ", tname, tdecl, " interface {\n\tis", tname, "()\n}\n\n") }()
	vdefs := xarGoRenderDataVariants(vs, env, tname, tvars, tpset, stblTp, kw, singleSame, nil)
	return alCat(iface, vdefs)
}

// Render a `(type Alias Target)` or generic `(type (Alias tp1 ...) Target)` declaration as a Go type alias.
func xarGoRenderTypeAliasEnv(form any, env any, stbl any) any {
	_, tnameRaw, tparams := xarSplitTypeHdr(alHead(alTail(form)))
	kw := xarEnvKw(env)
	cname := xarGoLookupPascal(tnameRaw, env, stbl, kw)
	tvars, tpset := xarDisambigTparams(tparams, kw, true)
	tdecl := xarGoFmtTparamsDecl(tvars, nil)
	stblTp := xarStblWithHdrParams(stbl, tpset, tparams)
	rhs := xarGoRenderTypeTp(alHead(alTail(alTail(form))), kw, env, stblTp, tpset)
	return alCat("type ", cname, tdecl, " = ", rhs, "\n\n")
}

// Render external `(import ...)` forms as Go comments while eliding imports of inline modules defined in the same file.
func xarGoRenderImport(args any, stbl any) any {
	if ((args == nil) || (!symbolp(alHead(args)))) {
		return ""
	} else {
		mraw := alStr(alHead(args))
		mlow := stringDowncase(mraw)
		if alTruthy(xarInlineModP(mlow, stbl)) {
			return ""
		} else {
			hasAl, alias, hasOn, onlys := xarParseImportOpts(alTail(args), nil, nil, nil, nil)
			ap := func() any { if alTruthy(hasAl) { return alCat(" as ", alStr(alias)) }; return "" }()
			op := func() any { if (alTruthy(hasOn) && alTruthy(xarProperListP(onlys))) { return alCat(" (", stringJoin(xarExportNames(onlys, nil), ", "), ")") }; return "" }()
			return alCat("// import ", xarSanitizeComment(alCat(mraw, ap, op), nil), "\n\n")
		}
	}
}

// Render a `(module ...)` block in Go by seeding a module-scoped environment and emitting its comment header and flattened body.
func xarGoRenderModuleEnv(form any, env any, stbl any, annotate any, docmap any, docPfx any) any {
	mname := alStr(alHead(alTail(form)))
	mlow := stringDowncase(mname)
	body := alTail(alTail(form))
	menv0 := xarEnvWithMod(
		xarEnvWithUsed(xarGoEnvEmpty(stbl), xarEnvUsed(env)),
		mlow,
		map[any]any{},
		map[any]any{},
	)
	menv := xarGoEnvSeedTopDefs(body, menv0, stbl)
	bstr := xarGoRenderTopLoop(body, stbl, annotate, menv, docmap, docPfx, 0, nil)
	return alCat("// module ", xarSanitizeComment(mname, nil), "\n\n", bstr)
}

// Dispatch a top-level or module form to its Go renderer, wrapping bare expressions in `func init()` blocks.
func xarGoRenderTopForm(f any, env any, stbl any, annotate any, docmap any, docPfx any, idx any) any {
	if (pairp(f) && symbolp(alHead(f))) {
		hn := alStr(alHead(f))
		flen := xarProperListLen(f)
		if ((flen >= 3) &&
			(((alEqual(hn, "defun") ||
						alEqual(hn, "defun-local") ||
						alEqual(hn, "def") ||
						alEqual(hn, "def-")) &&
					alTruthy(xarFnHdrP(alHead(alTail(f))))) ||
				(alEqual(hn, "defmacro") && symbolp(alHead(alTail(f)))))) {
			ktag := func() any {
				if alTruthy(xarStrEq2(hn, "defun-local", "def-")) {
					return "local"
				} else if alEqual(hn, "defmacro") {
					return "macro"
				} else {
					return "pub"
				}
			}()
			return xarGoRenderDefunEnv(f, ktag, env, stbl)
		} else if (alTruthy(xarStrEq2(hn, "defstruct", "struct")) &&
			(flen >= 2) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			return xarGoRenderDefstructEnv(f, env, stbl)
		} else if (alEqual(hn, "data") &&
			(flen >= 2) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			return xarGoRenderDataEnv(f, env, stbl)
		} else if ((alEqual(hn, "type") || alEqual(hn, "newtype")) &&
			(flen >= 3) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			if alEqual(hn, "newtype") {
				return xarT21aRenderGoDecl(f, env, stbl)
			} else {
				return xarGoRenderTypeAliasEnv(f, env, stbl)
			}
		} else if (alEqual(hn, "defvar") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
			vnm := xarGoSanitizeIdent(alStr(alHead(alTail(f))), xarEnvKw(env))
			vval := func() any { if (flen >= 3) { return xarGoRenderExpr(alHead(alTail(alTail(f))), env, stbl) }; return "nil" }()
			return alCat("var ", vnm, " = ", vval, "\n\n")
		} else if alEqual(hn, "export") {
			return alCat("// export: ", xarSanitizeComment(stringJoin(xarExportNames(alTail(f), nil), ", "), nil), "\n\n")
		} else if alEqual(hn, "extern-c") {
			return xarRenderExternC(f, env, "go")
		} else if alEqual(hn, "export-c") {
			return xarRenderExportC(f, env, "go")
		} else if alEqual(hn, "import") {
			return xarGoRenderImport(alTail(f), stbl)
		} else if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
			cpfx := func() any { if alEqual(docPfx, "t:") { return alCat("m:", alStr(idx), ":") }; return "" }()
			return xarGoRenderModuleEnv(f, env, stbl, annotate, docmap, cpfx)
		} else if alTruthy(xarTraitFormP(f)) {
			return xarGoRenderTraitEnv(f, env, stbl)
		} else if alTruthy(xarImplFormP(f)) {
			return xarGoRenderImplEnv(f, env, stbl)
		} else {
			return alCat("func init() {\n", xarGoRenderStmts([]any{f}, "void", 1, env, stbl, nil, nil), "}\n\n")
		}
	} else {
		return alCat("func init() {\n", xarGoRenderStmts([]any{f}, "void", 1, env, stbl, nil, nil), "}\n\n")
	}
}

// Walk top-level or module forms in order, applying imports to the scope and prepending positional docblocks and optional `--annotate` lines.
func xarGoRenderTopLoop(forms any, stbl any, annotate any, env any, docmap any, docPfx any, idx any, acc any) any {
	if (forms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		f := alHead(forms)
		isImp := (pairp(f) && symbolp(alHead(f)) && alEqual(alStr(alHead(f)), "import"))
		env2 := func() any { if alTruthy(isImp) { return xarGoEnvApplyImport(env, f, stbl) }; return env }()
		code := xarGoRenderTopForm(f, env, stbl, annotate, docmap, docPfx, idx)
		if (alTruthy(isImp) && (alLen(code) == 0)) {
			return xarGoRenderTopLoop(alTail(forms), stbl, annotate, env2, docmap, docPfx, alWrap((idx + 1)), acc)
		} else {
			ann := func() any { if alTruthy(annotate) { return xarAnnotateLine(f, "go") }; return "" }()
			doc := xarRenderDocblockFor(f, docmap, docPfx, idx, "go")
			return xarGoRenderTopLoop(
				alTail(forms),
				stbl,
				annotate,
				env2,
				docmap,
				docPfx,
				alWrap((idx + 1)),
				alCons(code, alCons(doc, alCons(ann, acc))),
			)
		}
	}
}

// ---- Selective Zero-Import Go Prelude ----
// Emit Go value types, truthiness, equality and fixnum helpers.
// local
func xarGoPreludeValues(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"AlSym"("alSym")("type AlSym string\n\n"),
		"AlPid"("type AlPid[M any] any\n\n"),
		("AlPair"("alCons", "alHead", "alTail", "alIsPair"))("type AlPair struct {\n\tHead any\n\tTail any\n}\n\n"),
		"alSym"("func alSym(s string) AlSym { return AlSym(s) }\n"),
		"alTruthy"("func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, \"\", [] are true)\n"),
		"alAnd"("func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }\n"),
		"alOr"("func alOr(a any, b func() any) any { if alTruthy(a) { return a }; return b() }\n"),
		"alEq"(
			"func alEq(a, b any) (eq bool) {\n",
			"\tswitch a.(type) {\n",
			"\tcase []any, map[any]any:\n",
			"\t\treturn false\n",
			"\t}\n",
			"\tdefer func() {\n",
			"\t\tif recover() != nil {\n",
			"\t\t\teq = false\n",
			"\t\t}\n",
			"\t}()\n",
			"\treturn a == b\n",
			"}\n",
		),
		"alEqual"(
			"func alEqual(a, b any) bool { // structural equality\n",
			"\tswitch x := a.(type) {\n",
			"\tcase []any:\n",
			"\t\ty, ok := b.([]any)\n",
			"\t\tif !ok || len(x) != len(y) {\n",
			"\t\t\treturn false\n",
			"\t\t}\n",
			"\t\tfor i := range x {\n",
			"\t\t\tif !alEqual(x[i], y[i]) {\n",
			"\t\t\t\treturn false\n",
			"\t\t\t}\n",
			"\t\t}\n",
			"\t\treturn true\n",
			"\tcase map[any]any:\n",
			"\t\ty, ok := b.(map[any]any)\n",
			"\t\tif !ok || len(x) != len(y) {\n",
			"\t\t\treturn false\n",
			"\t\t}\n",
			"\t\tfor k, v := range x {\n",
			"\t\t\tyv, exists := y[k]\n",
			"\t\t\tif !exists || !alEqual(v, yv) {\n",
			"\t\t\t\treturn false\n",
			"\t\t\t}\n",
			"\t\t}\n",
			"\t\treturn true\n",
			"\tcase AlPair:\n",
			"\t\ty, ok := b.(AlPair)\n",
			"\t\treturn ok && alEqual(x.Head, y.Head) && alEqual(x.Tail, y.Tail)\n",
			"\tdefault:\n",
			"\t\treturn alEq(a, b)\n",
			"\t}\n",
			"}\n",
		),
		"alDiv"("func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored\n"),
		"alMod"("func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored\n"),
		"alWrap"("func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap\n"),
		"alShl"("func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }\n"),
		"alShr"("func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }\n"),
	)
}

// Emit indexing and vector construction before vector operations.
// local
func xarGoPreludeVectorAccess(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"alAt"(
			"func alAt(v any, i int64) any {\n",
			"\tswitch x := v.(type) {\n",
			"\tcase string:\n",
			"\t\tif i < 0 { i += int64(len(x)) }\n",
			"\t\treturn int64(x[i])\n",
			"\tcase []any:\n",
			"\t\tif i < 0 { i += int64(len(x)) }\n",
			"\t\treturn x[i]\n",
			"\tcase []float64:\n",
			"\t\tif i < 0 { i += int64(len(x)) }\n",
			"\t\treturn x[i]\n",
			"\tcase []int64:\n",
			"\t\tif i < 0 { i += int64(len(x)) }\n",
			"\t\treturn x[i]\n",
			"\tcase []float32:\n",
			"\t\tif i < 0 { i += int64(len(x)) }\n",
			"\t\treturn float64(x[i])\n",
			"\tcase []int32:\n",
			"\t\tif i < 0 { i += int64(len(x)) }\n",
			"\t\treturn int64(x[i])\n",
			"\tcase []uint8:\n",
			"\t\tif i < 0 { i += int64(len(x)) }\n",
			"\t\treturn int64(x[i])\n",
			"\tdefault:\n",
			"\t\treturn nil\n",
			"\t}\n",
			"}\n",
		),
		"alVecRef"("func alVecRef(v any, i int64) any { return alAt(v, i) }\n"),
		"alVecFromList"(
			"func alVecFromList(xs any) []any {\n",
			"\tif s, ok := xs.([]any); ok {\n",
			"\t\tout := make([]any, len(s))\n",
			"\t\tcopy(out, s)\n",
			"\t\treturn out\n",
			"\t}\n",
			"\tvar out []any\n",
			"\tfor p, ok := xs.(AlPair); ok; p, ok = xs.(AlPair) {\n",
			"\t\tout = append(out, p.Head)\n",
			"\t\txs = p.Tail\n",
			"\t}\n",
			"\treturn out\n",
			"}\n",
		),
	)
}

// Emit vector reduction, safe lookup, length and slicing helpers.
// local
func xarGoPreludeVectorOps(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"alVecSum"(
			"func alVecSum(v any) any {\n",
			"\tswitch xs := v.(type) {\n",
			"\tcase []float64:\n",
			"\t\tvar s float64\n",
			"\t\tfor _, x := range xs {\n",
			"\t\t\ts += x\n",
			"\t\t}\n",
			"\t\treturn s\n",
			"\tcase []float32:\n",
			"\t\tvar s float64\n",
			"\t\tfor _, x := range xs {\n",
			"\t\t\ts += float64(x)\n",
			"\t\t}\n",
			"\t\treturn s\n",
			"\tcase []int64:\n",
			"\t\tvar s int64\n",
			"\t\tfor _, x := range xs {\n",
			"\t\t\ts += x\n",
			"\t\t}\n",
			"\t\treturn s\n",
			"\tcase []int32:\n",
			"\t\tvar s int64\n",
			"\t\tfor _, x := range xs {\n",
			"\t\t\ts += int64(x)\n",
			"\t\t}\n",
			"\t\treturn s\n",
			"\tcase []uint8:\n",
			"\t\tvar s int64\n",
			"\t\tfor _, x := range xs {\n",
			"\t\t\ts += int64(x)\n",
			"\t\t}\n",
			"\t\treturn s\n",
			"\tcase []any:\n",
			"\t\tvar sf float64\n",
			"\t\tvar si int64\n",
			"\t\tisF := false\n",
			"\t\tfor _, e := range xs {\n",
			"\t\t\tswitch n := e.(type) {\n",
			"\t\t\tcase float64:\n",
			"\t\t\t\tif !isF {\n",
			"\t\t\t\t\tsf = float64(si)\n",
			"\t\t\t\t\tisF = true\n",
			"\t\t\t\t}\n",
			"\t\t\t\tsf += n\n",
			"\t\t\tcase int64:\n",
			"\t\t\t\tif isF {\n",
			"\t\t\t\t\tsf += float64(n)\n",
			"\t\t\t\t} else {\n",
			"\t\t\t\t\tsi += n\n",
			"\t\t\t\t}\n",
			"\t\t\tcase int:\n",
			"\t\t\t\tif isF {\n",
			"\t\t\t\t\tsf += float64(n)\n",
			"\t\t\t\t} else {\n",
			"\t\t\t\t\tsi += int64(n)\n",
			"\t\t\t\t}\n",
			"\t\t\t}\n",
			"\t\t}\n",
			"\t\tif isF {\n",
			"\t\t\treturn sf\n",
			"\t\t}\n",
			"\t\treturn si\n",
			"\tdefault:\n",
			"\t\treturn int64(0)\n",
			"\t}\n",
			"}\n",
		),
		"alVecGetOr"(
			"func alVecGetOr(v any, i any, d any) any {\n",
			"\txs, ok := v.([]any)\n",
			"\tif !ok {\n",
			"\t\tpanic(\"vec-get-or: expected vec\")\n",
			"\t}\n",
			"\tvar idx int64\n",
			"\tswitch iv := i.(type) {\n",
			"\tcase int64:\n",
			"\t\tidx = iv\n",
			"\tcase int:\n",
			"\t\tidx = int64(iv)\n",
			"\tdefault:\n",
			"\t\tpanic(\"vec-get-or: expected integer index\")\n",
			"\t}\n",
			"\tif idx < 0 {\n",
			"\t\tidx += int64(len(xs))\n",
			"\t}\n",
			"\tif idx < 0 || idx >= int64(len(xs)) {\n",
			"\t\treturn d\n",
			"\t}\n",
			"\treturn xs[idx]\n",
			"}\n",
		),
		"alLen"(
			"func alLen(v any) int64 {\n",
			"\tswitch x := v.(type) {\n",
			"\tcase string:\n",
			"\t\treturn int64(len(x))\n",
			"\tcase []any:\n",
			"\t\treturn int64(len(x))\n",
			"\tcase []float64:\n",
			"\t\treturn int64(len(x))\n",
			"\tcase []int64:\n",
			"\t\treturn int64(len(x))\n",
			"\tcase []float32:\n",
			"\t\treturn int64(len(x))\n",
			"\tcase []int32:\n",
			"\t\treturn int64(len(x))\n",
			"\tcase []uint8:\n",
			"\t\treturn int64(len(x))\n",
			"\tcase map[any]any:\n",
			"\t\treturn int64(len(x))\n",
			"\tcase AlPair:\n",
			"\t\tvar n int64\n",
			"\t\tcur := v\n",
			"\t\tfor p, ok := cur.(AlPair); ok; p, ok = cur.(AlPair) {\n",
			"\t\t\tn++\n",
			"\t\t\tcur = p.Tail\n",
			"\t\t}\n",
			"\t\tif s, ok := cur.([]any); ok {\n",
			"\t\t\tn += int64(len(s))\n",
			"\t\t}\n",
			"\t\treturn n\n",
			"\tdefault:\n",
			"\t\treturn 0\n",
			"\t}\n",
			"}\n",
		),
		"alSub"(
			"func alSub(s any, i, j int64) any {\n",
			"\tswitch x := s.(type) {\n",
			"\tcase string:\n",
			"\t\treturn x[i:j]\n",
			"\tcase []any:\n",
			"\t\treturn x[i:j]\n",
			"\tdefault:\n",
			"\t\treturn nil\n",
			"\t}\n",
			"}\n",
		),
	)
}

// Emit conversions, list/map operations and control helpers.
// local
func xarGoPreludeRuntime(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"alInt"(
			"func alInt(x any) int64 {\n",
			"\tswitch v := x.(type) {\n",
			"\tcase int64:\n",
			"\t\treturn v\n",
			"\tcase int:\n",
			"\t\treturn int64(v)\n",
			"\tcase float64:\n",
			"\t\treturn int64(v)\n",
			"\tcase string:\n",
			"\t\tvar n int64\n",
			"\t\tneg := false\n",
			"\t\ti := 0\n",
			"\t\tif i < len(v) && v[i] == '-' { neg = true; i++ }\n",
			"\t\tfor ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }\n",
			"\t\tif neg { return -n }\n",
			"\t\treturn n\n",
			"\tdefault:\n",
			"\t\treturn 0\n",
			"\t}\n",
			"}\n",
		),
		"alStr"(
			"func alStr(x any) string {\n",
			"\tswitch v := x.(type) {\n",
			"\tcase string:\n",
			"\t\treturn v\n",
			"\tcase int64:\n",
			"\t\tif v == 0 { return \"0\" }\n",
			"\t\tneg := v < 0\n",
			"\t\tvar u uint64\n",
			"\t\tif neg { u = uint64(-v) } else { u = uint64(v) }\n",
			"\t\tvar buf [20]byte\n",
			"\t\ti := len(buf)\n",
			"\t\tfor u > 0 { i--; buf[i] = byte('0' + u%10); u /= 10 }\n",
			"\t\tif neg { i--; buf[i] = '-' }\n",
			"\t\treturn string(buf[i:])\n",
			"\tcase int:\n",
			"\t\treturn alStr(int64(v))\n",
			"\tcase bool:\n",
			"\t\tif v { return \"t\" }\n",
			"\t\treturn \"nil\"\n",
			"\tcase nil:\n",
			"\t\treturn \"nil\"\n",
			"\tdefault:\n",
			"\t\treturn \"\"\n",
			"\t}\n",
			"}\n",
		),
		"alCat"("func alCat(parts ...any) string { out := \"\"; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }\n"),
		"alCons"("func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }\n"),
		"alHead"("func alHead(x any) any { return x.(AlPair).Head }\n"),
		"alListHeadOr"(
			"func alListHeadOr(xs any, d any) any {\n",
			"\tif xs == nil {\n",
			"\t\treturn d\n",
			"\t}\n",
			"\tswitch v := xs.(type) {\n",
			"\tcase AlPair:\n",
			"\t\treturn v.Head\n",
			"\tcase []any:\n",
			"\t\tif len(v) == 0 {\n",
			"\t\t\treturn d\n",
			"\t\t}\n",
			"\t\treturn v[0]\n",
			"\tdefault:\n",
			"\t\tpanic(\"list-head-or: expected list\")\n",
			"\t}\n",
			"}\n",
		),
		"alTail"("func alTail(x any) any { return x.(AlPair).Tail }\n"),
		"alIsPair"("func alIsPair(x any) bool { _, ok := x.(AlPair); return ok }\n"),
		"alIsVec"("func alIsVec(x any) bool { _, ok := x.([]any); return ok }\n"),
		"alList"("func alList(xs ...any) []any { return xs }\n"),
		"alGet"("func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic(\"get: expected map[any]any\") }\n"),
		"alMapGetOr"(
			"func alMapGetOr(m any, k any, d any) any {\n",
			"\tmp, ok := m.(map[any]any)\n",
			"\tif !ok {\n",
			"\t\tpanic(\"map-get-or: expected map\")\n",
			"\t}\n",
			"\tif v, found := mp[k]; found {\n",
			"\t\treturn v\n",
			"\t}\n",
			"\treturn d\n",
			"}\n",
		),
		"alMapFold"(
			"func alMapFold[A any, K comparable, V any](fn func(A, K, V) A, init A, m map[K]V) A {\n",
			"\tacc := init\n",
			"\tfor k, v := range m {\n",
			"\t\tacc = fn(acc, k, v)\n",
			"\t}\n",
			"\treturn acc\n",
			"}\n",
		),
		"alPut"(
			"func alPut(m any, k, v any) any {\n",
			"\tif mp, ok := m.(map[any]any); ok {\n",
			"\t\tout := make(map[any]any, len(mp)+1)\n",
			"\t\tfor mk, mv := range mp { out[mk] = mv }\n",
			"\t\tout[k] = v\n",
			"\t\treturn out\n",
			"\t}\n",
			"\treturn m\n",
			"}\n",
		),
		"alHas"("func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic(\"map-has: expected map\") }\n"),
		"alDel"(
			"func alDel(m any, k any) map[any]any {\n",
			"\tmp, ok := m.(map[any]any)\n",
			"\tif !ok { panic(\"map-del: expected map\") }\n",
			"\tout := make(map[any]any, len(mp))\n",
			"\tfor mk, mv := range mp { if mk != k { out[mk] = mv } }\n",
			"\treturn out\n",
			"}\n",
		),
		"alApply"("func alApply(fn any, args any) any { _ = args; return fn }\n"),
		"alAssert"("func alAssert(ok bool, kind string) { if !ok { panic(kind + \" contract failed\") } }\n"),
		"alBigInt"("func alBigInt(s string) any { panic(\"Alien integer literal \" + s + \" exceeds the Go view's 64-bit range\") }\n"),
		"alNaN"("func alNaN() float64 { var z float64; return z / z }\n"),
		"alInf"("func alInf(sign float64) float64 { var z float64; return sign / z }\n"),
		"alNegZero"("func alNegZero() float64 { var z float64; return -z }\n"),
		"alCatchReturn"(
			"func alCatchReturn(fn func() any) (res any) {\n",
			"\tdefer func() {\n",
			"\t\tif r := recover(); r != nil {\n",
			"\t\t\tres = r\n",
			"\t\t}\n",
			"\t}()\n",
			"\treturn fn()\n",
			"}\n",
		),
		"alReturnVal"("func alReturnVal(v any) any { panic(v) }\n"),
		"alFuture"("func alFuture(fn func() any) chan any { ch := make(chan any, 1); go func() { ch <- fn() }(); return ch }\n"),
		"alForce"("func alForce(ch chan any) any { return <-ch }\n"),
		"alRecv"("func alRecv() any { return nil }\n"),
		"alRecvTimeout"("func alRecvTimeout(ms int64) any { _ = ms; return nil }\n"),
		"alQuasiquote"("func alQuasiquote(x any) any { return x }\n"),
		"alUnquote"("func alUnquote(x any) any { return x }\n"),
		"alUnquoteSplice"("func alUnquoteSplice(x any) any { return x }\n"),
		"alValues"("func alValues(xs ...any) []any { return xs }\n"),
	)
}

// Emit selected Go helpers in declaration dependency order.
func xarGoPreludeCode(used any) any {
	return alCat(xarGoPreludeValues(used), xarGoPreludeVectorAccess(used), xarGoPreludeVectorOps(used), xarGoPreludeRuntime(used), xarGoFpxPrelude(used), xarT15GoPreludeNarrow(used))
}

// Emit native binary64 FMA, exact binary32 FMA via round-to-odd, and binary16 bit converters.
// local
func xarGoFpxPrelude(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"alF64Fma"("func alF64Fma(a, b, c float64) float64 { return alMath.FMA(a, b, c) }\n"),
		"alF64Floor"("func alF64Floor(x float64) float64 { return alMath.Floor(x) }\n"),
		"alF64Ceil"("func alF64Ceil(x float64) float64 { return alMath.Ceil(x) }\n"),
		"alF64Trunc"("func alF64Trunc(x float64) float64 { return alMath.Trunc(x) }\n"),
		"alF32Fma"(
			"func alF32Fma(a, b, c float64) float64 {\n",
			"\ta, b, c = float64(float32(a)), float64(float32(b)), float64(float32(c))\n",
			"\tp := a * b // The binary32 product is exact in binary64.\n",
			"\tif alMath.Abs(p) < alMath.Abs(c) { p, c = c, p }\n",
			"\ts := p + c\n",
			"\tif alMath.IsInf(s, 0) || alMath.IsNaN(s) { return s }\n",
			"\terr := c - (s - p) // FastTwoSum residual.\n",
			"\tif err != 0 && alMath.Float64bits(s)&1 == 0 { s = alMath.Nextafter(s, alMath.Copysign(alMath.Inf(1), err)) }\n",
			"\treturn float64(float32(s)) // Round-to-odd above prevents double rounding.\n}\n",
		),
		"alF16Widen"(
			"func alF16Widen(h int64) float64 {\n",
			"\tsign, exp, frac := (uint64(h)&0x8000)<<48, (uint64(h)>>10)&31, uint64(h)&1023\n",
			"\tif exp == 0 { return alMath.Float64frombits(sign | alMath.Float64bits(float64(frac) * 0x1p-24)) }\n",
			"\tif exp == 31 {\n",
			"\t\texp = 2047\n",
			"\t\tif frac != 0 { frac |= 512 } // Quiet, preserving sign and payload.\n",
			"\t} else { exp += 1008 }\n",
			"\treturn alMath.Float64frombits(sign | exp<<52 | frac<<42)\n}\n",
		),
		"alF16Narrow"(
			"func alF16Narrow(x float64) int64 {\n",
			"\tbits := alMath.Float32bits(float32(x))\n",
			"\tsign, exp, frac := (bits>>16)&0x8000, (bits>>23)&255, bits&0x7fffff\n",
			"\tif exp == 255 && frac != 0 { return 0x7e00 }\n",
			"\tif exp >= 143 { return int64(sign | 0x7c00) }\n",
			"\tif exp < 102 { return int64(sign) }\n",
			"\tvar base, shift, mant uint32 = 0, 126 - exp, frac | 0x800000\n",
			"\tif exp >= 113 { base, shift, mant = (exp-112)<<10, 13, frac }\n",
			"\t// Add half minus one, plus the retained bit for ties-to-even.\n",
			"\trounded := (mant + ((1<<(shift-1))-1) + ((mant>>shift)&1)) >> shift\n",
			"\treturn int64(sign | (base + rounded))\n}\n",
		),
	)
}

// Scan rendered Go body text for referenced helpers and types before emitting the selective prelude.
func xarGoRenderPrelude(body any) any {
	names := xarHelpersUsedLoop(xarGoHelperNames(), body, nil)
	u0 := xarListToSet(names)
	u0b := func() any { if alTruthy(xarStrContainsP(body, "alNarrow[")) { return alPut(u0, "alNarrow", true) }; return u0 }()
	u1 := func() any { if (alHas(u0b, "alAnd") || alHas(u0b, "alOr")) { return alPut(u0b, "alTruthy", true) }; return u0b }()
	u2 := func() any { if alHas(u1, "alVecRef") { return alPut(u1, "alAt", true) }; return u1 }()
	u2b := func() any { if alHas(u2, "alEqual") { return alPut(u2, "alEq", true) }; return u2 }()
	u3 := func() any { if alTruthy(xarStrContainsP(body, "AlSym")) { return alPut(u2b, "AlSym", true) }; return u2b }()
	u4 := func() any { if alTruthy(xarStrContainsP(body, "AlPid")) { return alPut(u3, "AlPid", true) }; return u3 }()
	u5 := func() any {
		if (alTruthy(xarStrContainsP(body, "AlPair")) ||
			alHas(u4, "alListHeadOr") ||
			alHas(u4, "alVecFromList") ||
			alHas(u4, "alLen") ||
			alHas(u4, "alEqual")) {
			return alPut(u4, "AlPair", true)
		} else {
			return u4
		}
	}()
	t21 := xarT21GoPrelude(body)
	if ((alLen(mapKeys(u5)) == 0) && (alLen(t21) == 0)) {
		return ""
	} else {
		return alCat("// Alien semantics helpers used below\n", xarGoPreludeCode(u5), t21, "\n")
	}
}

// Emit the Go view summary header comment, optional effect list, and `package <name>` declaration.
func xarGoRenderBanner(stats any, pkgName any) any {
	df := alAt(stats, 0)
	st := alAt(stats, 1)
	ef := alAt(stats, 2)
	head := alCat("// [Alien pure view (go) | ", alStr(df), " fns, ", alStr(st), " structs | ", alStr(ef), " effectful]\n")
	eff := xarFormatEffects(stats)
	effLine := func() any { if (eff == nil) { return "" }; return alCat("// effects: ", eff, "\n") }()
	return alCat(head, effLine, "package ", pkgName, "\n\n")
}

// Extract raw parameter type annotations (or nil for untyped params) from a Go function parameter list.
func xarGoExtractParamTys(ps any, stbl any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else if (symbolp(alHead(ps)) && alEqual(stringDowncase(alStr(alHead(ps))), "&rest")) {
		if pairp(alTail(ps)) {
			_, hasTy, ty, _, _ := xarSplitTypedParam(alHead(alTail(ps)))
			return reverse(alCons(func() any { if alTruthy(hasTy) { return xarRestElemTy(ty, nil, stbl) }; return nil }(), acc))
		} else {
			return reverse(acc)
		}
	} else {
		_, hasTy, ty, _, _ := xarSplitTypedParam(alHead(ps))
		return xarGoExtractParamTys(
			alTail(ps),
			stbl,
			alCons(func() any { if alTruthy(hasTy) { return ty }; return nil }(), acc),
		)
	}
}

// Record Go generic-ADT parent links and colliding multi-variant `<Name>Variant` renames for every
// variant of a `(data ...)` declaration in `stbl`.
func xarGoPrescanDataVariants(vs any, modPfx any, tlow any, tname any, isMulti any, isGen any, menv any, kw any, stbl any) any {
	if (!pairp(vs)) {
		return stbl
	} else {
		v := alHead(vs)
		vraw := func() any { if pairp(v) { return alStr(alHead(v)) }; return alStr(v) }()
		vlow := stringDowncase(vraw)
		vkey := func() any { if (modPfx == nil) { return vlow }; return alCat(modPfx, "/", vlow) }()
		vname := xarGoLookupPascal(vraw, menv, stbl, kw)
		same := (alEqual(tlow, vlow) || alEqual(tname, vname))
		s1 := func() any {
			if (alTruthy(same) && (!alTruthy(isMulti))) {
				return alPut(stbl, alCat("__go_single___adt_", vkey), true)
			} else if (alTruthy(same) && alTruthy(isMulti)) {
				return alPut(stbl, alCat("__go_vrename___adt_", vkey), alCat(vname, "Variant"))
			} else {
				return stbl
			}
		}()
		s2 := func() any { if alTruthy(isGen) { return alPut(s1, alCat("__go_vgeneric___adt_", vkey), tname) }; return s1 }()
		return xarGoPrescanDataVariants(alTail(vs), modPfx, tlow, tname, isMulti, isGen, menv, kw, s2)
	}
}

// Prescan Go single-variant and multi-variant same-name ADTs, generic ADT variant links, and function
// parameter type lists into `stbl` so constructors and matches emit `go vet`-clean Go code.
func xarGoPrescanExtras(forms any, modPfx any, kw any, stbl any) any {
	if (forms == nil) {
		return stbl
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarGoPrescanExtras(rem, modPfx, kw, stbl)
		} else {
			hn := alStr(alHead(f))
			flen := xarProperListLen(f)
			if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
				mpfx := stringDowncase(alStr(alHead(alTail(f))))
				s1 := xarGoPrescanExtras(alTail(alTail(f)), mpfx, kw, stbl)
				return xarGoPrescanExtras(rem, modPfx, kw, s1)
			} else if (alEqual(hn, "data") &&
				(flen >= 3) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				_, traw, tps := xarSplitTypeHdr(alHead(alTail(f)))
				vs := alTail(alTail(f))
				tlow := stringDowncase(traw)
				menv := xarEnvWithMod(xarGoEnvEmpty(stbl), modPfx, map[any]any{}, map[any]any{})
				tname := xarGoLookupPascal(traw, menv, stbl, kw)
				isMulti := (pairp(vs) && pairp(alTail(vs)))
				isGen := (!(tps == nil))
				s1 := xarGoPrescanDataVariants(vs, modPfx, tlow, tname, isMulti, isGen, menv, kw, stbl)
				return xarGoPrescanExtras(rem, modPfx, kw, s1)
			} else if ((flen >= 3) &&
				(alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local")) &&
				alTruthy(xarFnHdrP(alHead(alTail(f))))) {
				_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
				params := alHead(alTail(alTail(f)))
				ptys := func() any { if pairp(params) { return xarGoExtractParamTys(params, stbl, nil) }; return nil }()
				flow := stringDowncase(fraw)
				fkey := func() any { if (modPfx == nil) { return flow }; return alCat(modPfx, "/", flow) }()
				wcs := xarT15Where(alHead(alTail(f)))
				s0 := func() any { if (ptys == nil) { return stbl }; return alPut(stbl, alCat("__go_fn_ptys_", fkey), ptys) }()
				s1 := func() any { if (wcs == nil) { return s0 }; return alPut(s0, alCat("__go_fn_where_", fkey), wcs) }()
				return xarGoPrescanExtras(rem, modPfx, kw, s1)
			} else {
				return xarGoPrescanExtras(rem, modPfx, kw, stbl)
			}
		}
	}
}

// Full Go rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling, sole-module package
// detection, selective prelude, the checked exact-numeric preamble, and UTF-8 sanitization.
func xarRenderGoProgramFull(forms0 any, annotate any, cases any, docs any) (any, any, any, any, any) {
	r := func() any {
		// with-arena
		forms, info := xarT11Prepare(forms0, "go")
		stats := xarPrescanWithCases(forms, cases)
		kw := xarGoBuildMangle(forms, alAt(stats, 7))
		soleMod := xarGoDetectSoleMod(forms)
		pkgName := xarGoPkgName(soleMod, kw)
		stbl0 := xarT11Stbl(xarFixPascalCollisions(alPut(alAt(stats, 7), "__kw_go", kw)), info, "go")
		stbl1 := func() any { if (soleMod == nil) { return stbl0 }; return alPut(stbl0, "__go_sole_mod", soleMod) }()
		stbl := xarGoPrescanExtras(forms, nil, kw, stbl1)
		banner := xarGoRenderBanner(stats, pkgName)
		env0 := xarGoEnvSeedTopDefs(forms, xarGoEnvEmpty(stbl), stbl)
		body := xarGoRenderTopLoop(forms, stbl, annotate, env0, docs, "t:", 0, nil)
		prelude := xarGoRenderPrelude(body)
		numpre := xarT11NumPrelude("go", stbl)
		out := xarGoFixUtf8(func() any { if (alLen(body) == 0) { return banner }; return alCat(banner, func() any { if alTruthy(xarStrContainsP(prelude, "alMath.")) { return "import alMath \"math\"\n\n" }; return "" }(), prelude, numpre, body) }())
		return []any{out, alAt(stats, 0), alAt(stats, 1), alAt(stats, 2), xarCountLines(out)}
	}()
	return alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3), alAt(r, 4)
}

// Render an Alien file to Go using raw source text to preserve declaration casing and `;;` docblocks.
func xarRenderGoProgramSrc(src any, forms any, annotate any) any {
	return xarRenderGoProgramFull(forms, annotate, xarScanDeclCases(src), xarScanDocblocks(src))
}

