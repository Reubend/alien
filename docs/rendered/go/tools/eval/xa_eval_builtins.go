// [Alien pure view (go) | 179 fns, 0 structs | 12 effectful]
// effects: spawn=1
package alien

import alMath "math"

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
func alApply(fn any, args any) any { _ = args; return fn }
func alCatchReturn(fn func() any) (res any) {
	defer func() {
		if r := recover(); r != nil {
			res = r
		}
	}()
	return fn()
}
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alValues(xs ...any) []any { return xs }
func alF64Fma(a, b, c float64) float64 { return alMath.FMA(a, b, c) }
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

// Alien `int` is an exact integer; this Go view spells it as 64-bit AlInt: int arithmetic is checked and
// panics past the int64 range, and an integer literal beyond it is a compile error.
type AlInt = int64

// Wraps a generated builtin argument expression in the matching xae-expect-* runtime type guard.
func xaeBmacWrapArg(expr any, kind any, bname any) any {
	__xar_case_k := kind
	switch __xar_case_k {
	case alSym("any"):
		return expr
	case alSym("str"):
		return []any{alSym("xae-expect-str"), expr, bname}
	case alSym("int"):
		return []any{alSym("xae-expect-int"), expr, bname}
	case alSym("idx"):
		return []any{alSym("xae-expect-idx"), expr, bname}
	case alSym("cidx"):
		return []any{alSym("xae-expect-cidx"), expr, bname}
	case alSym("vec"):
		return []any{alSym("xae-expect-vec"), expr, bname}
	case alSym("map"):
		return []any{alSym("xae-expect-map"), expr, bname}
	case alSym("pid"):
		return []any{alSym("xae-expect-pid"), expr, bname}
	case alSym("slice"):
		return []any{alSym("xae-expect-slice"), expr, bname}
	case alSym("f64"):
		return []any{alSym("xae-expect-f64"), expr, bname}
	case alSym("f64num"):
		return []any{alSym("xae-expect-f64num"), expr, bname}
	case alSym("f64num-f64"):
		return []any{alSym("f64"), []any{alSym("xae-expect-f64num"), expr, bname}}
	case alSym("f64vec"):
		return []any{alSym("xae-expect-f64vec"), expr, bname}
	case alSym("i64vec"):
		return []any{alSym("xae-expect-i64vec"), expr, bname}
	case alSym("f32vec"):
		return []any{alSym("xae-expect-f32vec"), expr, bname}
	case alSym("i32vec"):
		return []any{alSym("xae-expect-i32vec"), expr, bname}
	case alSym("u8vec"):
		return []any{alSym("xae-expect-u8vec"), expr, bname}
	case alSym("i32"):
		return []any{alSym("xae-expect-i32"), expr, bname}
	case alSym("u8"):
		return []any{alSym("xae-expect-u8"), expr, bname}
	case alSym("pvec"):
		return []any{alSym("xae-expect-pvec"), expr, bname}
	default:
		panic(alCat("Unknown xae-def-b arg kind: ", alStr(kind)))
	}
}

// Builds a 0-to-3-arg builtin handler def with arity checking, argument guards, and optional capability annotation.
func xaeBmacBuild(fname any, bname any, caps any, op any, kinds any, asym any, gsym any) any {
	body := func() any {
		if (kinds == nil) {
			return []any{[]any{alSym("xae-arity0"), asym, bname}, []any{op}}
		} else if (alTail(kinds) == nil) {
			return []any{[]any{op, xaeBmacWrapArg([]any{alSym("xae-arity1"), asym, bname}, alHead(kinds), bname)}}
		} else if (alTail(alTail(kinds)) == nil) {
			return []any{
				[]any{alSym("xae-arity2"), asym, bname},
				[]any{
					op,
					xaeBmacWrapArg([]any{alSym("car"), asym}, alHead(kinds), bname),
					xaeBmacWrapArg([]any{alSym("cadr"), asym}, alHead(alTail(kinds)), bname),
				},
			}
		} else if (alTail(alTail(alTail(kinds))) == nil) {
			return []any{
				[]any{alSym("xae-arity3"), asym, bname},
				[]any{
					op,
					xaeBmacWrapArg([]any{alSym("car"), asym}, alHead(kinds), bname),
					xaeBmacWrapArg([]any{alSym("cadr"), asym}, alHead(alTail(kinds)), bname),
					xaeBmacWrapArg([]any{alSym("nth"), 2, asym}, nth(2, kinds), bname),
				},
			}
		} else {
			panic(alCat("Unsupported xae-def-b arity for ", bname))
		}
	}()
	if (caps == nil) {
		return alCons(alSym("def"), alCons(fname, alCons([]any{asym, gsym}, body)))
	} else {
		return alCons(alSym("def"), alCons(fname, alCons([]any{asym, gsym}, alCons(caps, body))))
	}
}

// Defines a pure 0-to-3-arg builtin handler delegating to a native Alien primitive after arity/type checks.
// macro
func xaeDefB(fname any, bname any, op any, kinds ...any) any {
	return xaeBmacBuild(fname, bname, nil, op, kinds, alQuasiquote(alSym("a#")), alQuasiquote(alSym("g#")))
}

// Normalize only FMA NaNs so the source and AIR evaluators model the portable Wasm result.
// local
func xaeFmaResult(x float64) float64 {
	if (x == x) {
		return x
	} else {
		return bitsToF64(9221120237041090560)
	}
}

// Delegate to the native exact fallback or fused instruction, not a multiply and add.
// local
func xaeFma64(a float64, b float64, c float64) float64 {
	return xaeFmaResult(alF64Fma(a, b, c))
}

// Round inputs and result at binary32 precision through the public builtin.
// local
func xaeFma32(a float64, b float64, c float64) float64 {
	return xaeFmaResult(alF32Fma(a, b, c))
}

func init() {
	xaeDefB(xaeBF64Fma, "f64-fma", xaeFma64, f64numF64, f64numF64, f64numF64)
}

func init() {
	xaeDefB(xaeBF32Fma, "f32-fma", xaeFma32, f64numF64, f64numF64, f64numF64)
}

func init() {
	xaeDefB(xaeBF64Floor, "f64-floor", f64Floor, f64num)
}

func init() {
	xaeDefB(xaeBF64Ceil, "f64-ceil", f64Ceil, f64num)
}

func init() {
	xaeDefB(xaeBF64Trunc, "f64-trunc", f64Trunc, f64num)
}

func init() {
	xaeDefB(xaeBF16Widen, "f16-bits->f32", f16BitsToF32, int)
}

func init() {
	xaeDefB(xaeBF16Narrow, "f32->f16-bits", f32ToF16Bits, f64numF64)
}

// Defines a capability-annotated 0-to-3-arg builtin handler delegating to a native Alien primitive.
// macro
func xaeDefBCap(fname any, bname any, caps any, op any, kinds ...any) any {
	return xaeBmacBuild(
		fname,
		bname,
		caps,
		op,
		kinds,
		alQuasiquote(alSym("a#")),
		alQuasiquote(alSym("g#")),
	)
}

// Resolves a signed index after the caller has checked the container and index types.
// local
func xaeCheckedRelativeIndex(idx int64, n int64, nonlMsg any) int64 {
	resolved := func() any { if (idx < 0) { return (idx + n) }; return idx }()
	if ((resolved >= 0) && (resolved < n)) {
		return resolved
	} else if alTruthy(nonlMsg) {
		return xaeRaiseNonl(nonlMsg)
	} else {
		return xaeRaise("Index out of bounds")
	}
}

// Defines a 2-arg indexed-read builtin supporting negative indexing and caller-specific out-of-bounds errors.
// macro
func xaeDefBRef(fname any, bname any, ckind any, ikind any, lenFn any, refFn any) any {
	asym := alQuasiquote(alSym("a#"))
	gsym := alQuasiquote(alSym("g#"))
	cExpr := xaeBmacWrapArg([]any{alSym("car"), asym}, ckind, bname)
	iExpr := xaeBmacWrapArg([]any{alSym("cadr"), asym}, ikind, bname)
	isPvec := alEqual(bname, "pvec-ref")
	oob := func() any { if alTruthy(isPvec) { return "pvec-ref: index out of bounds" }; return nil }()
	return alQuasiquote(alList(alSym("def"), alUnquote(fname), alList(alUnquote(asym), alUnquote(gsym)), alList(alSym("xae-arity2"), alUnquote(asym), alUnquote(bname)), alList(alSym("let*"), alList(alList(alSym("v#"), alUnquote(cExpr)), alList(alSym("idx#"), alUnquote(iExpr)), alList(alSym("ridx#"), alList(alSym("xae-checked-relative-index"), alSym("idx#"), alList(alUnquote(lenFn), alSym("v#")), alUnquote(oob)))), alList(alUnquote(refFn), alSym("v#"), alSym("ridx#")))))
}

// Defines a 3-arg indexed-write builtin supporting negative indexing and caller-specific out-of-bounds errors. As in
// compiled code the index (a non-fixnum is "Expected integer" for pvec-set, else out of bounds) is checked before the value.
// macro
func xaeDefBSet(fname any, bname any, ckind any, vkind any, lenFn any, setFn any) any {
	asym := alQuasiquote(alSym("a#"))
	gsym := alQuasiquote(alSym("g#"))
	isPvec := alEqual(bname, "pvec-set")
	cExpr := xaeBmacWrapArg([]any{alSym("car"), asym}, ckind, bname)
	iExpr := xaeBmacWrapArg(
		[]any{alSym("cadr"), asym},
		func() any { if alTruthy(isPvec) { return alSym("idx") }; return alSym("cidx") }(),
		bname,
	)
	vExpr := xaeBmacWrapArg([]any{alSym("nth"), 2, asym}, vkind, bname)
	oob := func() any { if alTruthy(isPvec) { return "pvec-set: index out of bounds" }; return nil }()
	return alQuasiquote(alList(alSym("def"), alUnquote(fname), alList(alUnquote(asym), alUnquote(gsym)), alList(alSym("xae-arity3"), alUnquote(asym), alUnquote(bname)), alList(alSym("let*"), alList(alList(alSym("v#"), alUnquote(cExpr)), alList(alSym("idx#"), alUnquote(iExpr)), alList(alSym("ridx#"), alList(alSym("xae-checked-relative-index"), alSym("idx#"), alList(alUnquote(lenFn), alSym("v#")), alUnquote(oob)))), alList(alUnquote(setFn), alSym("v#"), alSym("ridx#"), alUnquote(vExpr)))))
}

// Defines a binary typed-vector builtin that checks equal vector lengths before delegating to the native op.
// macro
func xaeDefBVeclen2(fname any, bname any, vkind any, lenFn any, op any) any {
	asym := alQuasiquote(alSym("a#"))
	gsym := alQuasiquote(alSym("g#"))
	aExpr := xaeBmacWrapArg([]any{alSym("car"), asym}, vkind, bname)
	bExpr := xaeBmacWrapArg([]any{alSym("cadr"), asym}, vkind, bname)
	mm := func() any { if (alEqual(bname, "f32-vec-add") || alEqual(bname, "i32-vec-add")) { return alCat(bname, " length mismatch") }; return "Index out of bounds" }()
	return alQuasiquote(alList(alSym("def"), alUnquote(fname), alList(alUnquote(asym), alUnquote(gsym)), alList(alSym("xae-arity2"), alUnquote(asym), alUnquote(bname)), alList(alSym("let"), alList(alList(alSym("x#"), alUnquote(aExpr)), alList(alSym("y#"), alUnquote(bExpr))), alList(alSym("if"), alList(alSym("not"), alList(alSym("fx="), alList(alUnquote(lenFn), alSym("x#")), alList(alUnquote(lenFn), alSym("y#")))), alList(alSym("xae-raise"), alUnquote(mm)), alList(alUnquote(op), alSym("x#"), alSym("y#"))))))
}

// Defines a fixed-width binary byte-buffer reader checking offset + width bounds against string length.
// macro
func xaeDefBBytesAt(fname any, bname any, width any, op any) any {
	return alQuasiquote(alList(alSym("def"), alUnquote(fname), alList(alSym("a#"), alSym("g#")), alList(alSym("xae-arity2"), alSym("a#"), alUnquote(bname)), alList(alSym("let*"), alList(alList(alSym("s#"), alList(alSym("xae-expect-str"), alList(alSym("car"), alSym("a#")), alUnquote(bname))), alList(alSym("off#"), alList(alSym("cadr"), alSym("a#"))), alList(alSym("n#"), alList(alSym("len"), alSym("s#")))), alList(alSym("if"), alList(alSym("or"), alList(alSym("not"), alList(alSym("and"), alList(alSym("numberp"), alSym("off#")), alList(alSym("xae-fix61p"), alSym("off#")))), alList(alSym("<"), alSym("off#"), 0), alList(alSym(">"), alList(alSym("+"), alSym("off#"), alUnquote(width)), alSym("n#"))), alList(alSym("xae-raise"), "Index out of bounds"), alList(alUnquote(op), alSym("s#"), alSym("off#"))))))
}

func init() {
	xaeDefB(xaeBCons, "cons", cons, any, any)
}

// Implements nil-tolerant car matching compiled runtime semantics (nil -> nil, non-pair -> error).
func xaeSafeCar(x any, who any) any {
	if (x == nil) {
		return nil
	} else if pairp(x) {
		return alHead(x)
	} else {
		return xaeRaise("Expected pair")
	}
}

// Implements nil-tolerant cdr matching compiled runtime semantics (nil -> nil, non-pair -> error).
func xaeSafeCdr(x any, who any) any {
	if (x == nil) {
		return nil
	} else if pairp(x) {
		return alTail(x)
	} else {
		return xaeRaise("Expected pair")
	}
}

// Builtin handler for car with nil-tolerance and non-pair error parity.
func xaeBCar(args any, genv any) any {
	return xaeSafeCar(xaeArity1(args, "car"), "car")
}

// Builtin handler for cdr with nil-tolerance and non-pair error parity.
func xaeBCdr(args any, genv any) any {
	return xaeSafeCdr(xaeArity1(args, "cdr"), "cdr")
}

// Builtin handler for cadr composing nil-tolerant cdr then car.
func xaeBCadr(args any, genv any) any {
	return xaeSafeCar(xaeSafeCdr(xaeArity1(args, "cadr"), "cadr"), "cadr")
}

// Builtin handler for cddr composing two nil-tolerant cdr steps.
func xaeBCddr(args any, genv any) any {
	return xaeSafeCdr(xaeSafeCdr(xaeArity1(args, "cddr"), "cddr"), "cddr")
}

// Builtin handler for caar composing two nil-tolerant car steps.
func xaeBCaar(args any, genv any) any {
	return xaeSafeCar(xaeSafeCar(xaeArity1(args, "caar"), "caar"), "caar")
}

// Builtin handler for cdar composing nil-tolerant car then cdr.
func xaeBCdar(args any, genv any) any {
	return xaeSafeCdr(xaeSafeCar(xaeArity1(args, "cdar"), "cdar"), "cdar")
}

// Builtin handler for list returning its evaluated argument list directly.
func xaeBList(args any, genv any) any {
	return args
}

func init() {
	xaeDefB(xaeBNull, "null", null, any)
}

func init() {
	xaeDefB(xaeBNot, "not", not, any)
}

func init() {
	xaeDefB(xaeBPairp, "pairp", pairp, any)
}

func init() {
	xaeDefB(xaeBSymbolp, "symbolp", symbolp, any)
}

func init() {
	xaeDefB(xaeBStringp, "stringp", stringp, any)
}

func init() {
	xaeDefB(xaeBNumberp, "numberp", numberp, any)
}

// Builtin handler for fixnump: `t` only for an exact integer inside Alien's 61-bit tagged-fixnum
// range [-2^60, 2^60 - 1]; a wider BigInt, an f64 and every non-number answer `nil`.
func xaeBFixnump(args any, genv any) any {
	v := xaeArity1(args, "fixnump")
	return alAnd(
		numberp(v),
		func() any {
			return alAnd((!f64p(v)), func() any { return alAnd(xaeFix61p(v), func() any { return true }) })
		},
	)
}

// Builtin handler for functionp that excludes interpreted futures from matching as functions.
func xaeBFunctionp(args any, genv any) any {
	v := xaeArity1(args, "functionp")
	return alAnd(functionp(v), func() any { return (!alTruthy(xaeFuturep(v))) })
}

func init() {
	xaeDefB(xaeBEq, "eq", eq, any, any)
}

// Pushes paired elements of two equal-length vectors with incremented depth onto the equality work stack.
func xaePushEqVec(a []any, b []any, i int64, nd int64, stk []any) []any {
	if (i < 0) {
		return stk
	} else {
		return xaePushEqVec(a, b, alWrap((i - 1)), nd, alCons(alCons(nd, alCons(alAt(a, i), alAt(b, i))), stk))
	}
}

// Scans map keys for one structurally equal to k via xae-equal, only comparing pairs where at least one side
// contains a raw-struct wrapper (all other keys were already resolved with AOT depth-probing parity by native HAMT).
func xaeMapFindEqKeyLoop(m map[any]any, k any, kHasRaw bool, ks []any) any {
	if (ks == nil) {
		return nil
	} else if ((alTruthy(kHasRaw) || alTruthy(xaeValHasRawLoop([]any{alHead(ks)}, xaeEqtNew()))) &&
		alTruthy(xaeEqual(alHead(ks), k))) {
		return alCons(true, alHead(ks))
	} else {
		return xaeMapFindEqKeyLoop(m, k, kHasRaw, alTail(ks))
	}
}

// Scans map keys for one structurally equal to k via xae-equal when either k or a key in m wraps a raw struct.
func xaeMapFindEqKey(m map[any]any, k any, ks []any) any {
	if (ks == nil) {
		return nil
	} else {
		kRaw := xaeValHasRawLoop([]any{k}, xaeEqtNew())
		if (alTruthy(kRaw) || alTruthy(xaeValHasRawLoop(ks, xaeEqtNew()))) {
			return xaeMapFindEqKeyLoop(m, k, kRaw, ks)
		} else {
			return nil
		}
	}
}

// Tests whether any element of an f64-vec is IEEE NaN.
func xaeF64VecHasNanP(v []float64, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		x := alVecRef(v, i)
		return (!(x == x))
	}()) {
		return true
	} else {
		return xaeF64VecHasNanP(v, alWrap((i + 1)), n)
	}
}

// Tests whether any element of an f32-vec is IEEE NaN.
func xaeF32VecHasNanP(v []float32, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		x := alVecRef(v, i)
		return (!(x == x))
	}()) {
		return true
	} else {
		return xaeF32VecHasNanP(v, alWrap((i + 1)), n)
	}
}

// Iteratively tests whether a value graph contains any IEEE NaN (DAG-safe via an eq-identity table).
// local
func xaeHasNanLoop(stk []any, seen map[any]any) bool {
	if (stk == nil) {
		return nil
	} else {
		item := alHead(stk)
		rem := alTail(stk)
		if f64p(item) {
			if (!(item == item)) {
				return true
			} else {
				return xaeHasNanLoop(rem, seen)
			}
		} else if alTruthy(xaeNanMapP(item)) {
			return true
		} else if f64Vecp(item) {
			if alTruthy(xaeF64VecHasNanP(item, 0, alLen(item))) {
				return true
			} else {
				return xaeHasNanLoop(rem, seen)
			}
		} else if f32Vecp(item) {
			if alTruthy(xaeF32VecHasNanP(item, 0, alLen(item))) {
				return true
			} else {
				return xaeHasNanLoop(rem, seen)
			}
		} else if alTruthy(xaeRawStructP(item)) {
			if alTruthy(xaeEqtHas(seen, item)) {
				return xaeHasNanLoop(rem, seen)
			} else {
				return xaeHasNanLoop(alCons(xaeRawStructInner(item), rem), xaeEqtAdd(seen, item))
			}
		} else if (pairp(item) || vecp(item)) {
			if alTruthy(xaeEqtHas(seen, item)) {
				return xaeHasNanLoop(rem, seen)
			} else {
				ns := xaeEqtAdd(seen, item)
				if pairp(item) {
					return xaeHasNanLoop(alCons(alHead(item), alCons(alTail(item), rem)), ns)
				} else {
					return xaeHasNanLoop(xaePushVecWork(item, alWrap((alLen(item) - 1)), rem), ns)
				}
			}
		} else {
			return xaeHasNanLoop(rem, seen)
		}
	}
}

// The root of the walk has no pending siblings. Peel unary spines without building an identity table;
// a real fork still uses the DAG-aware worklist so repeated branches are not expanded exponentially.
// local
func xaeHasNanP(v any) bool {
	if ((v == nil) ||
		numberp(v) ||
		symbolp(v) ||
		stringp(v) ||
		alTruthy(pidp(v)) ||
		alTruthy(slicep(v)) ||
		mapp(v) ||
		i64Vecp(v) ||
		i32Vecp(v) ||
		u8Vecp(v) ||
		alTruthy(functionp(v))) {
		return nil
	} else if f64p(v) {
		return (!(v == v))
	} else if (pairp(v) && (alTail(v) == nil)) {
		return xaeHasNanP(alHead(v))
	} else if (vecp(v) && (alLen(v) == 1)) {
		return xaeHasNanP(alAt(v, 0))
	} else if (vecp(v) && (alLen(v) == 2) && numberp(alAt(v, 1))) {
		return xaeHasNanP(alAt(v, 0))
	} else if alTruthy(xaeNanMapP(v)) {
		return true
	} else {
		return xaeHasNanLoop([]any{v}, xaeEqtNew())
	}
}

// Checks whether any value in host map m contains an IEEE NaN (base keys are guaranteed NaN-free).
func xaeHostMapValsHaveNanP(m map[any]any, ks []any) bool {
	if (ks == nil) {
		return nil
	} else if alTruthy(xaeHasNanP(alGet(m, alHead(ks)))) {
		return true
	} else {
		return xaeHostMapValsHaveNanP(m, alTail(ks))
	}
}

// Looks up non-NaN key k in a host map m with raw-struct-vs-vec structural key parity, returning default on miss.
func xaeHostMapGetEq(m map[any]any, k any, default_ any, plain bool) any {
	hit := alMapGetOr(m, k, xaeUnboundSentinel)
	if (!(alEq(hit, xaeUnboundSentinel))) {
		return hit
	} else if alTruthy(plain) {
		return default_
	} else if alTruthy(xaeRawStructP(k)) {
		h2 := alMapGetOr(m, xaeRawStructInner(k), xaeUnboundSentinel)
		if (!(alEq(h2, xaeUnboundSentinel))) {
			return h2
		} else {
			return default_
		}
	} else if (vecp(k) || pairp(k) || mapp(k)) {
		found := xaeMapFindEqKey(m, k, mapKeys(m))
		if alTruthy(found) {
			return alGet(m, alTail(found))
		} else {
			return default_
		}
	} else {
		return default_
	}
}

// Looks up key k in map m (host map or nan-map) with raw-struct-vs-vec and IEEE NaN key parity.
func xaeMapGetEq(m any, k any, default_ any, plain bool) any {
	if alTruthy(xaeHasNanP(k)) {
		return default_
	} else {
		return xaeHostMapGetEq(
			func() any { if alTruthy(xaeNanMapP(m)) { return xaeNanMapBase(m) }; return m }(),
			k,
			default_,
			plain,
		)
	}
}

// Tests whether map m contains any key structurally equal to k (including raw-struct/vec pairs).
func xaeMapHasEq(m any, k any, plain bool) bool {
	return (!(alEq(xaeMapGetEq(m, k, xaeUnboundSentinel, plain), xaeUnboundSentinel)))
}

// Inserts non-NaN key k -> v into host map m while replacing any existing key structurally equal to k.
func xaeHostMapPutEq(m map[any]any, k any, v any, plain bool) map[any]any {
	if (alTruthy(plain) || (!(pairp(k) || vecp(k) || mapp(k)))) {
		return alNarrow[map[any]any](alPut(m, k, v))
	} else if alHas(m, k) {
		return alNarrow[map[any]any](alPut(m, k, v))
	} else if alTruthy(xaeRawStructP(k)) {
		iv := xaeRawStructInner(k)
		if alHas(m, iv) {
			return alNarrow[map[any]any](alPut(alDel(m, iv), k, v))
		} else {
			return alNarrow[map[any]any](alPut(m, k, v))
		}
	} else if (vecp(k) || pairp(k) || mapp(k)) {
		found := xaeMapFindEqKey(m, k, mapKeys(m))
		if alTruthy(found) {
			return alNarrow[map[any]any](alPut(alDel(m, alTail(found)), k, v))
		} else {
			return alNarrow[map[any]any](alPut(m, k, v))
		}
	} else {
		return alNarrow[map[any]any](alPut(m, k, v))
	}
}

// Inserts k -> v into map m, maintaining the invariant that a map is a nan-map iff it contains any NaN key or value.
func xaeMapPutEq(m any, k any, v any, plain bool) any {
	if alTruthy(xaeHasNanP(k)) {
		if alTruthy(xaeNanMapP(m)) {
			return xaeMakeNanMap(xaeNanMapBase(m), alCons(alCons(k, v), xaeNanMapEntries(m)))
		} else {
			return xaeMakeNanMap(m, []any{alCons(k, v)})
		}
	} else if alTruthy(xaeNanMapP(m)) {
		nbase := xaeHostMapPutEq(xaeNanMapBase(m), k, v, plain)
		entries := xaeNanMapEntries(m)
		if ((!(entries == nil)) ||
			alTruthy(xaeHasNanP(v)) ||
			alTruthy(xaeHostMapValsHaveNanP(nbase, mapKeys(nbase)))) {
			return xaeMakeNanMap(nbase, entries)
		} else {
			return nbase
		}
	} else if alTruthy(xaeHasNanP(v)) {
		return xaeMakeNanMap(xaeHostMapPutEq(m, k, v, plain), nil)
	} else {
		return xaeHostMapPutEq(m, k, v, plain)
	}
}

// Removes any key structurally equal to non-NaN key k from host map m.
func xaeHostMapDelEq(m map[any]any, k any, plain bool) map[any]any {
	if (alTruthy(plain) || (!(pairp(k) || vecp(k) || mapp(k)))) {
		return alNarrow[map[any]any](alDel(m, k))
	} else if alHas(m, k) {
		return alNarrow[map[any]any](alDel(m, k))
	} else if alTruthy(xaeRawStructP(k)) {
		iv := xaeRawStructInner(k)
		if alHas(m, iv) {
			return alNarrow[map[any]any](alDel(m, iv))
		} else {
			return m
		}
	} else if (vecp(k) || pairp(k) || mapp(k)) {
		found := xaeMapFindEqKey(m, k, mapKeys(m))
		if alTruthy(found) {
			return alNarrow[map[any]any](alDel(m, alTail(found)))
		} else {
			return m
		}
	} else {
		return m
	}
}

// Removes any key structurally equal to k from map m, unwrapping a value-only nan-map if no NaN values remain.
func xaeMapDelEq(m any, k any, plain bool) any {
	if alTruthy(xaeHasNanP(k)) {
		return m
	} else if alTruthy(xaeNanMapP(m)) {
		base := xaeNanMapBase(m)
		entries := xaeNanMapEntries(m)
		nbase := xaeHostMapDelEq(base, k, plain)
		if alEq(nbase, base) {
			return m
		} else if ((!(entries == nil)) || alTruthy(xaeHostMapValsHaveNanP(nbase, mapKeys(nbase)))) {
			return xaeMakeNanMap(nbase, entries)
		} else {
			return nbase
		}
	} else {
		return xaeHostMapDelEq(m, k, plain)
	}
}

// Matches key k of a map entry in host map mb for map equality: (v) when found, nil when absent. In plain mode
// (no raw structs in the program), uses a direct native HAMT lookup without scanning for NaN or raw structs.
func xaeEqualMapGet(mb map[any]any, k any, plain bool) any {
	v := func() any { if alTruthy(plain) { return alMapGetOr(mb, k, xaeUnboundSentinel) }; return xaeMapGetEq(mb, k, xaeUnboundSentinel, nil) }()
	if alEq(v, xaeUnboundSentinel) {
		return nil
	} else {
		return []any{v}
	}
}

// Orders map keys scalar-first (their lookups never reach the depth cap), then compound, so xae-equal-map-entries
// settles every scalar-keyed entry before a compound key lookup that might raise.
func xaeEqualMapKeyOrder(ks []any, sc []any, cp []any) []any {
	if (ks == nil) {
		return append(reverse(sc), reverse(cp))
	} else if (pairp(alHead(ks)) || vecp(alHead(ks)) || mapp(alHead(ks))) {
		return xaeEqualMapKeyOrder(alTail(ks), sc, alCons(alHead(ks), cp))
	} else {
		return xaeEqualMapKeyOrder(alTail(ks), alCons(alHead(ks), sc), cp)
	}
}

// Decides the entries of two non-identical equal-size host maps like AOT rt_w1d_hnode_subset, whatever the entry order:
// nil as soon as a key is absent or a value pair is unequal, else 'undec when a value comparison (probe mode at depth
// nd) hit the depth cap, else t; threads ok-self/ok-cnt so shared NaN-free DAG values are not rescanned per entry.
func xaeEqualMapEntries(ma map[any]any, mb map[any]any, ks []any, nd int64, undec bool, okSelf []any, okCnt int64, plain bool) (any, any, any) {
	if (ks == nil) {
		return func() any { if alTruthy(undec) { return alSym("undec") }; return true }(), okSelf, okCnt
	} else {
		k := alHead(ks)
		hit := xaeEqualMapGet(mb, k, plain)
		if (hit == nil) {
			return nil, okSelf, okCnt
		} else {
			r, ok2, cnt2 := xaeEqualLoop([]any{alCons(nd, alCons(alGet(ma, k), alHead(hit)))}, okSelf, okCnt, true, plain)
			if (r == nil) {
				return nil, ok2, cnt2
			} else if alEq(r, true) {
				return xaeEqualMapEntries(ma, mb, alTail(ks), nd, undec, ok2, cnt2, plain)
			} else {
				return xaeEqualMapEntries(ma, mb, alTail(ks), nd, true, ok2, cnt2, plain)
			}
		}
	}
}

// Resolves a depth-cap hit while expanding a container in xae-equal-loop: 'undec in probe mode, else the AOT error.
func xaeEqualDepthHit(probe bool) any {
	if alTruthy(probe) {
		return alSym("undec")
	} else {
		return xaeRaise("Maximum recursion depth exceeded")
	}
}

// Checks pointer identity membership (eq) in a list without triggering structural hashing or equality.
func xaeMemq(x any, xs []any) bool {
	if (xs == nil) {
		return nil
	} else if alEq(x, alHead(xs)) {
		return true
	} else {
		return xaeMemq(x, alTail(xs))
	}
}

// Iteratively compares depth-tagged pairs on stk like AOT rt_w1d_eq_rec (IEEE NaN != NaN, raw-struct vs boxed-vec
// equality): identical operands are equal iff NaN-free (depth-unlimited DAG-safe xae-has-nan-p, memoized for up to
// 1024 objects in ok-self), and only expanding a non-identical container (pair, non-empty vec or map, raw struct) at
// depth 512 or deeper hits the cap. Returns (values res ok-self ok-cnt) with res t, nil, or 'undec in probe mode.
func xaeEqualLoop(stk []any, okSelf []any, okCnt int64, probe bool, plain bool) (any, any, any) {
	if (stk == nil) {
		return true, okSelf, okCnt
	} else {
		ent := alHead(stk)
		rem := alTail(stk)
		d := alHead(ent)
		p := alTail(ent)
		a := alHead(p)
		b := alTail(p)
		if (alEq(a, b) && ((a == nil) || symbolp(a) || stringp(a) || (numberp(a) && (!f64p(a))))) {
			return xaeEqualLoop(rem, okSelf, okCnt, probe, plain)
		} else if alEq(a, b) {
			if alTruthy(xaeMemq(a, okSelf)) {
				return xaeEqualLoop(rem, okSelf, okCnt, probe, plain)
			} else if alTruthy(xaeHasNanP(a)) {
				return nil, okSelf, okCnt
			} else if (okCnt < 1024) {
				return xaeEqualLoop(rem, alCons(a, okSelf), alWrap((okCnt + 1)), probe, plain)
			} else {
				return xaeEqualLoop(rem, okSelf, okCnt, probe, plain)
			}
		} else if (alTruthy(xaeNanMapP(a)) || alTruthy(xaeNanMapP(b))) {
			if ((d >= 512) &&
				alTruthy(xaeMapp(a)) &&
				alTruthy(xaeMapp(b)) &&
				(xaeMapLenVal(a) == xaeMapLenVal(b))) {
				return xaeEqualDepthHit(probe), okSelf, okCnt
			} else {
				return nil, okSelf, okCnt
			}
		} else {
			aa := func() any { if alTruthy(xaeRawStructP(a)) { return xaeRawStructInner(a) }; return a }()
			bb := func() any { if alTruthy(xaeRawStructP(b)) { return xaeRawStructInner(b) }; return b }()
			if (alTruthy(xaeRawStructP(a)) &&
				alTruthy(xaeRawStructP(b)) &&
				(!(alEq(xaeRawStructRkind(a), xaeRawStructRkind(b))))) {
				return nil, okSelf, okCnt
			} else if (pairp(aa) && pairp(bb)) {
				if (d >= 512) {
					return xaeEqualDepthHit(probe), okSelf, okCnt
				} else {
					return xaeEqualLoop(
						alCons(alCons(alWrap((d + 1)), alCons(alHead(aa), alHead(bb))), alCons(alCons(d, alCons(alTail(aa), alTail(bb))), rem)),
						okSelf,
						okCnt,
						probe,
						plain,
					)
				}
			} else if (vecp(aa) && vecp(bb)) {
				if (!(alLen(aa) == alLen(bb))) {
					return nil, okSelf, okCnt
				} else if (alLen(aa) == 0) {
					return xaeEqualLoop(rem, okSelf, okCnt, probe, plain)
				} else if (d >= 512) {
					return xaeEqualDepthHit(probe), okSelf, okCnt
				} else {
					return xaeEqualLoop(
						xaePushEqVec(aa, bb, alWrap((alLen(aa) - 1)), alWrap((d + 1)), rem),
						okSelf,
						okCnt,
						probe,
						plain,
					)
				}
			} else if (mapp(aa) && mapp(bb)) {
				if (!(alLen(aa) == alLen(bb))) {
					return nil, okSelf, okCnt
				} else if (alLen(aa) == 0) {
					return xaeEqualLoop(rem, okSelf, okCnt, probe, plain)
				} else if (d >= 512) {
					return xaeEqualDepthHit(probe), okSelf, okCnt
				} else {
					r, ok2, cnt2 := xaeEqualMapEntries(
	aa,
	bb,
	xaeEqualMapKeyOrder(mapKeys(aa), nil, nil),
	alWrap((d + 1)),
	nil,
	okSelf,
	okCnt,
	plain,
)
					if (r == nil) {
						return nil, ok2, cnt2
					} else if alEq(r, true) {
						return xaeEqualLoop(rem, ok2, cnt2, probe, plain)
					} else {
						return xaeEqualDepthHit(probe), ok2, cnt2
					}
				}
			} else if alEqual(aa, bb) {
				return xaeEqualLoop(rem, okSelf, okCnt, probe, plain)
			} else {
				return nil, okSelf, okCnt
			}
		}
	}
}

// Avoids setting up an equality worklist for atoms, keeping the depth and NaN rules for compound values.
// local
func xaeEqualMode(a any, b any, plain bool) bool {
	if (pairp(a) || vecp(a) || mapp(a) || pairp(b) || vecp(b) || mapp(b)) {
		r, _, _ := xaeEqualLoop([]any{alCons(0, alCons(a, b))}, nil, 0, nil, plain)
		return alEq(r, true)
	} else {
		return alEqual(a, b)
	}
}

// Structural equality matching AOT semantics (512-level container cap, identical operands NaN-checked at any depth,
// order-independent map entries, raw-struct vs boxed-vec parity); uses the conservative raw-struct path when no
// program provenance is available.
func xaeEqual(a any, b any) bool {
	return xaeEqualMode(a, b, nil)
}

// Builtin handler for equal supporting raw structs, NaN maps, and DAG-safe 512-depth structural equality.
func xaeBEqual(args any, genv any) any {
	xaeArity2(args, "equal")
	return xaeEqualMode(alHead(args), alHead(alTail(args)), xaeGenvPlainMapsP(genv))
}

// Validates that all non-final arguments to append are proper lists.
func xaeAppendCheckPrefix(xs any) any {
	if (alTail(xs) == nil) {
		return true
	} else {
		xaeCheckProperList(alHead(xs), "append")
		return xaeAppendCheckPrefix(alTail(xs))
	}
}

// Checks prefix arguments for >1030-arg append calls with compiled-runtime type error parity.
func xaeAppendChkLongRev(rxs any) any {
	if (rxs == nil) {
		return true
	} else {
		a := alHead(rxs)
		if ((a == nil) || pairp(a)) {
			return xaeAppendChkLongRev(alTail(rxs))
		} else {
			return xaeRaise(alCat("append expects lists, got ", xaeTypeName(a)))
		}
	}
}

// Builtin handler for append matching compiled non-list tolerance for <=1030 args and strict checks above.
func xaeBAppend(args any, genv any) any {
	if (args == nil) {
		return nil
	} else if alTruthy(xaeLenGtP(args, 1030)) {
		xaeAppendChkLongRev(alTail(reverse(args)))
		return alApply(append, args)
	} else {
		return alApply(append, args)
	}
}

func init() {
	xaeDefB(xaeBReverse, "reverse", reverse, any)
}

// Computes sequence length with raw-struct unwrapping (raw structs report `nf + 1`, matching AOT) and
// nan-map isolation for AOT length parity.
func xaeLengthVal(v any) int64 {
	if alTruthy(xaeNanMapP(v)) {
		return 0
	} else if alTruthy(xaeRawStructP(v)) {
		return alLen(xaeRawStructInner(v))
	} else {
		return alLen(v)
	}
}

func init() {
	xaeDefB(xaeBLength, "length", xaeLengthVal, any)
}

// Walks a list up to index idx, tolerating non-list tails by returning nil for out-of-range positions.
func xaeNthWalk(idx any, cur any) any {
	if ((idx <= 0) || (!pairp(cur))) {
		if ((idx == 0) && pairp(cur)) {
			return alHead(cur)
		} else {
			return nil
		}
	} else {
		return xaeNthWalk((idx - 1), alTail(cur))
	}
}

// Builtin handler for nth rejecting BigInt indices and returning nil for negative or out-of-bounds indices.
func xaeBNth(args any, genv any) any {
	xaeArity2(args, "nth")
	idx := xaeExpectIdx(alHead(args), "nth")
	lst := alHead(alTail(args))
	if (idx < 0) {
		return nil
	} else {
		return xaeNthWalk(idx, lst)
	}
}

// Builtin handler for polymorphic sequence indexing across plain vectors, strings (with negative index), and lists.
// Raw structs (AOT subtags 120/152) and nan-maps fall through to nil, matching compiled `rt_elt`.
func xaeBElt(args any, genv any) any {
	xaeArity2(args, "elt")
	seq := alHead(args)
	idx := xaeExpectIdx(alHead(alTail(args)), "elt")
	if alTruthy(xaePlainVecP(seq)) {
		return xaeBVecRef(args, genv)
	} else if stringp(seq) {
		n := alLen(seq)
		ridx := func() any { if (idx < 0) { return (idx + n) }; return idx }()
		if ((ridx < 0) || (ridx >= n)) {
			return xaeRaise("Index out of bounds")
		} else {
			return stringRef(seq, ridx)
		}
	} else {
		if (idx < 0) {
			return nil
		} else {
			return xaeNthWalk(idx, seq)
		}
	}
}

// Tail-recursively searches an alist using xae-equal, skipping non-pair entries for AOT parity.
func xaeAssocLoop(k any, xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if (pairp(alHead(xs)) && alTruthy(xaeEqual(caar(xs), k))) {
		return alHead(xs)
	} else {
		return xaeAssocLoop(k, alTail(xs))
	}
}

// Tail-recursively searches a list tail for an element matching k via xae-equal, tolerating non-list tails.
func xaeMemberLoop(k any, xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaeEqual(alHead(xs), k)) {
		return xs
	} else {
		return xaeMemberLoop(k, alTail(xs))
	}
}

func init() {
	xaeDefB(xaeBAssoc, "assoc", xaeAssocLoop, any, any)
}

func init() {
	xaeDefB(xaeBMember, "member", xaeMemberLoop, any, any)
}

// Validates that a value is an f64 float, raising a descriptive type error otherwise.
func xaeExpectF64(v any, name any) any {
	if f64p(v) {
		return v
	} else {
		return xaeRaise(alCat("expected an f64 value, got ", xaeTypeName(v)))
	}
}

// Accumulates variadic integer addition while type-checking each operand.
func xaeAddLoop(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaeAddLoop(alTail(xs), (acc + xaeExpectInt(alHead(xs), "+")))
	}
}

// Accumulates variadic f64 addition after binary float dispatch.
func xaeF64AddLoop(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaeF64AddLoop(alTail(xs), (acc + xaeExpectF64(alHead(xs), "+")))
	}
}

// Builtin handler for + supporting 0-arg identity, arbitrary-precision ints, and 2+-arg f64 addition.
func xaeBAdd(args any, genv any) any {
	if (args == nil) {
		return 0
	} else if (alTail(args) == nil) {
		return xaeExpectInt(alHead(args), "+")
	} else if (f64p(alHead(args)) && f64p(alHead(alTail(args)))) {
		return xaeF64AddLoop(alTail(alTail(args)), (alHead(args) + alHead(alTail(args))))
	} else {
		return xaeAddLoop(args, 0)
	}
}

// Accumulates variadic integer subtraction while type-checking each operand.
func xaeSubLoop(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaeSubLoop(alTail(xs), (acc - xaeExpectInt(alHead(xs), "-")))
	}
}

// Accumulates variadic f64 subtraction after binary float dispatch.
func xaeF64SubLoop(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaeF64SubLoop(alTail(xs), (acc - xaeExpectF64(alHead(xs), "-")))
	}
}

// Builtin handler for - supporting unary integer negation and variadic integer or f64 subtraction.
func xaeBSub(args any, genv any) any {
	if (args == nil) {
		return xaeRaise("Arity mismatch")
	} else {
		a0 := alHead(args)
		if (alTail(args) == nil) {
			return (0 - xaeExpectInt(a0, "-"))
		} else if (f64p(a0) && f64p(alHead(alTail(args)))) {
			return xaeF64SubLoop(alTail(alTail(args)), (a0 - alHead(alTail(args))))
		} else {
			return xaeSubLoop(alTail(args), xaeExpectInt(a0, "-"))
		}
	}
}

// Accumulates variadic integer multiplication while type-checking each operand.
func xaeMulLoop(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaeMulLoop(alTail(xs), (acc * xaeExpectInt(alHead(xs), "*")))
	}
}

// Accumulates variadic f64 multiplication after binary float dispatch.
func xaeF64MulLoop(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaeF64MulLoop(alTail(xs), (acc * xaeExpectF64(alHead(xs), "*")))
	}
}

// Builtin handler for * supporting 0-arg identity, arbitrary-precision ints, and 2+-arg f64 products.
func xaeBMul(args any, genv any) any {
	if (args == nil) {
		return 1
	} else if (alTail(args) == nil) {
		return xaeExpectInt(alHead(args), "*")
	} else if (f64p(alHead(args)) && f64p(alHead(alTail(args)))) {
		return xaeF64MulLoop(alTail(alTail(args)), (alHead(args) * alHead(alTail(args))))
	} else {
		return xaeMulLoop(args, 1)
	}
}

// Builtin handler for / dispatching f64 division vs exact integer division with zero-divisor error.
func xaeBDiv(args any, genv any) any {
	xaeArity2(args, "/")
	if (f64p(alHead(args)) && f64p(alHead(alTail(args)))) {
		return (alHead(args) / alHead(alTail(args)))
	} else {
		a := xaeExpectInt(alHead(args), "/")
		b := xaeExpectInt(alHead(alTail(args)), "/")
		if (b == 0) {
			return xaeRaise("Division by zero")
		} else {
			return alDiv(a, b)
		}
	}
}

// Builtin handler for mod enforcing integer operands and raising Division by zero on 0 divisor.
func xaeBMod(args any, genv any) any {
	xaeArity2(args, "mod")
	a := xaeExpectInt(alHead(args), "mod")
	b := xaeExpectInt(alHead(alTail(args)), "mod")
	if (b == 0) {
		return xaeRaise("Division by zero")
	} else {
		return alMod(a, b)
	}
}

// Defines a comparator that uses IEEE semantics for two f64s and integer guards otherwise.
// macro
func xaeDefBNumCmp(fname any, bname any, intOp any, f64Op any) any {
	return alQuasiquote(alList(alSym("def"), alUnquote(fname), alList(alSym("args#"), alSym("genv#")), alList(alSym("xae-arity2"), alSym("args#"), alUnquote(bname)), alList(alSym("let"), alList(alList(alSym("a#"), alList(alSym("car"), alSym("args#"))), alList(alSym("b#"), alList(alSym("cadr"), alSym("args#")))), alList(alSym("if"), alList(alSym("and"), alList(alSym("f64p"), alSym("a#")), alList(alSym("f64p"), alSym("b#"))), alList(alUnquote(f64Op), alSym("a#"), alSym("b#")), alList(alUnquote(intOp), alList(alSym("xae-expect-int"), alSym("a#"), alUnquote(bname)), alList(alSym("xae-expect-int"), alSym("b#"), alUnquote(bname)))))))
}

func init() {
	xaeDefBNumCmp(xaeBLt, "<", Lt, f64Lt)
}

func init() {
	xaeDefBNumCmp(xaeBGt, ">", Gt, f64Gt)
}

func init() {
	xaeDefB(xaeBLe, "<=", LtEq, int, int)
}

func init() {
	xaeDefB(xaeBGe, ">=", GtEq, int, int)
}

func init() {
	xaeDefBNumCmp(xaeBNumEq, "=", Eq, f64Eq)
}

func init() {
	xaeDefB(xaeBStringLength, "string-length", len, str)
}

func init() {
	xaeDefBRef(xaeBStringRef, "string-ref", str, idx, len, stringRef)
}

func init() {
	xaeDefB(xaeBSubstring, "substring", sub, str, idx, idx)
}

// Builtin handler for string-append using compiler-parity >1030-arg diagnostics and bytes-concat.
func xaeBStringAppend(args any, genv any) any {
	if alTruthy(xaeLenGtP(args, 1030)) {
		xaeCheckStrListLong(args)
	} else {
		xaeCheckStrList(args, "string-append")
	}
	return bytesConcat(args)
}

func init() {
	xaeDefB(xaeBSha256, "sha256", sha256, str)
}

func init() {
	xaeDefB(xaeBHmacSha256, "hmac-sha256", hmacSha256, str, str)
}

// Builtin handler for zero-copy bytes-sha256-slice(hdr, data, off, len) matching compiled runtime checks.
func xaeBBytesSha256Slice(args any, genv any) any {
	if (!(alLen(args) == 4)) {
		xaeRaise("bytes-sha256-slice expects 4 arguments")
	}
	hdr := nth(0, args)
	data := nth(1, args)
	off := nth(2, args)
	slen := nth(3, args)
	if (!(stringp(hdr) && stringp(data))) {
		xaeRaise("Runtime type error: bytes-sha256-slice expects str")
	}
	if (!(alTruthy(fixnump(off)) && alTruthy(fixnump(slen)))) {
		xaeRaise("Runtime type error: bytes-sha256-slice expects i64")
	}
	return bytesSha256Slice(hdr, data, off, slen)
}

func init() {
	xaeDefB(xaeBStringDowncase, "string-downcase", stringDowncase, str)
}

func init() {
	xaeDefB(xaeBCharCode, "char-code", charCode, str)
}

func init() {
	xaeDefB(xaeBStringToSymbol, "string-to-symbol", sym, str)
}

// Builtin handler for symbol-to-string mapping nil to "nil" and rejecting non-symbols with Runtime type error.
func xaeBSymbolToString(args any, genv any) any {
	x := xaeArity1(args, "symbol-to-string")
	if (x == nil) {
		return "nil"
	} else if symbolp(x) {
		return alStr(x)
	} else {
		return xaeRaise("Runtime type error")
	}
}

func init() {
	xaeDefB(xaeBStringToNumber, "string-to-number", int, str)
}

func init() {
	xaeDefB(xaeBNumberToString, "number-to-string", str, int)
}

func init() {
	xaeDefBRef(xaeBCharCodeAt, "char-code-at", str, idx, len, at)
}

// Builtin handler for string-eq-at returning nil for negative or BigInt offsets instead of trapping.
func xaeBStringEqAt(args any, genv any) any {
	xaeArity3(args, "string-eq-at")
	s := xaeExpectStr(alHead(args), "string-eq-at")
	pat := xaeExpectStr(nth(2, args), "string-eq-at")
	off := xaeExpectInt(alHead(alTail(args)), "string-eq-at")
	if ((off < 0) || (!alTruthy(xaeFix61p(off)))) {
		return nil
	} else {
		return stringEqAt(s, off, pat)
	}
}

// Builtin handler for string-find rejecting BigInt start indices and clamping negative starts to 0.
func xaeBStringFind(args any, genv any) any {
	xaeArity3(args, "string-find")
	s := xaeExpectStr(alHead(args), "string-find")
	pat := xaeExpectStr(alHead(alTail(args)), "string-find")
	st := xaeExpectIdx(nth(2, args), "string-find")
	rst := func() any { if (st < 0) { return 0 }; return st }()
	return stringFind(s, pat, rst)
}

// Validates a proper list of strings for string-join and bytes-concat with compiler-parity errors.
func xaeCheckJoinList(xs any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		if stringp(alHead(xs)) {
			return xaeCheckJoinList(alTail(xs))
		} else {
			return xaeRaise("Expected string")
		}
	} else {
		return xaeRaise("Expected pair")
	}
}

// Builtin handler for string-join checking separator and string-list types before delegating natively.
func xaeBStringJoin(args any, genv any) any {
	xaeArity2(args, "string-join")
	xs := alHead(args)
	sep := alHead(alTail(args))
	if (!stringp(sep)) {
		return xaeRaise("Expected string")
	} else {
		xaeCheckJoinList(xs)
		return stringJoin(xs, sep)
	}
}

func init() {
	xaeDefB(xaeBStrbufNew, "strbuf-new", strbufNew, any)
}

func init() {
	xaeDefB(xaeBStrbufp, "strbufp", strbufp, any)
}

func init() {
	xaeDefB(xaeBStrbufLen, "strbuf-len", strbufLen, any)
}

func init() {
	xaeDefB(xaeBStrbufPushByte, "strbuf-push-byte!", strbufPushByteBang, any, any)
}

func init() {
	xaeDefB(xaeBStrbufPushStr, "strbuf-push-str!", strbufPushStrBang, any, any)
}

func init() {
	xaeDefB(xaeBStrbufPushI64, "strbuf-push-i64!", strbufPushI64Bang, any, any)
}

func init() {
	xaeDefB(xaeBStrbufToStr, "strbuf-to-str", strbufToStr, any)
}

func init() {
	xaeDefB(xaeBStrbufClear, "strbuf-clear!", strbufClearBang, any)
}

func init() {
	xaeDefB(xaeBStrbufPushBackref, "strbuf-push-backref!", strbufPushBackrefBang, any, any, any)
}

// Delegate span validation and copy-on-write to the native shared append.
// local
func xaeBStrbufPushSlice(args []any, genv any) Strbuf {
	xaeArity4(args, "strbuf-push-slice!")
	return strbufPushSliceBang(alHead(args), alHead(alTail(args)), nth(2, args), nth(3, args))
}

// Builtin handler for funcall enforcing >=1 argument and tail-applying the target callable.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeBFuncall(args any, genv any) any {
	if (args == nil) {
		return xaeRaiseArityMin("funcall", 1, 0)
	} else {
		return xaeApplyTail(alHead(args), alTail(args), genv)
	}
}

// Builtin handler for apply flattening prefix args with the final list under the 1030-arg limit.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeBApply(args any, genv any) any {
	if ((args == nil) || (alTail(args) == nil)) {
		return xaeRaiseArityMin("apply", 2, xaeProperListLenLoop(args, 0))
	} else {
		return xaeApplyTail(alHead(args), xaeFlattenApplyArgs(alHead(args), alTail(args), nil, 0), genv)
	}
}

// Builtin handler for read-file verifying file existence via sys-stat before reading bytes.
// !caps: !fs-ro
func xaeBReadFile(args any, genv any) any {
	p := xaeExpectStr(xaeArity1(args, "read-file"), "read-file")
	if (sysStat(p) == nil) {
		return xaeRaise(alCat("read-file failed: ", p))
	} else {
		return readFile(p)
	}
}

func init() {
	xaeDefBCap(xaeBWriteFile, "write-file", Bangfs, writeFile, str, str)
}

func init() {
	xaeDefBCap(xaeBWriteStdout, "write-stdout", Bangio, writeStdout, str)
}

func init() {
	xaeDefBCap(xaeBAppendFile, "append-file", Bangfs, appendFile, str, str)
}

func init() {
	xaeDefBCap(xaeBReadLine, "read-line", Bangio, readLine)
}

func init() {
	xaeDefBCap(xaeBCliArgs, "cli-args", Bangio, cliArgs)
}

func init() {
	xaeDefB(xaeBFormatSexp, "format-sexp", xaeFormatSexp, any)
}

func init() {
	xaeDefB(xaeBFormatProgram, "format-program", xaeFormatProgram, any)
}

// Builtin handler for parse-lisp wrapping reader errors via xae-raise-nonl for compiled xa-try parity.
func xaeBParseLisp(args any, genv any) any {
	src := xaeExpectStr(xaeArity1(args, "parse-lisp"), "parse-lisp")
	res := alCatchReturn(func() any {
		return alCons(xaeOkSentinel, xaeParseLisp(src))
	})
	if (pairp(res) && alEq(alHead(res), xaeOkSentinel)) {
		return alTail(res)
	} else {
		return xaeRaiseNonl(xaeErrText(alTail(res)))
	}
}

// Builtin handler for pure try-parse-lisp returning #(ok forms) or #(err msg) without !try.
func xaeBTryParseLisp(args any, genv any) any {
	src := xaeExpectStr(xaeArity1(args, "try-parse-lisp"), "try-parse-lisp")
	res := alCatchReturn(func() any {
		return alCons(xaeOkSentinel, xaeParseLisp(src))
	})
	if (pairp(res) && alEq(alHead(res), xaeOkSentinel)) {
		return []any{alSym("ok"), alTail(res)}
	} else {
		return []any{alSym("err"), xaeErrText(alTail(res))}
	}
}

// Private stdlib twin of `try-parse-lisp` (reserved by the compiler; lib/result.aln's parse-lisp-result calls it).
func xaeBXaStdParseLispTry(args any, genv any) any {
	return xaeBTryParseLisp(args, genv)
}

// Formats print/print-err/error arguments space-separated (strings unquoted) and tracks the last value.
func xaeFmtPrintItems(args any, acc any, last any) any {
	if (args == nil) {
		return alCons(stringJoin(reverse(acc), " "), last)
	} else {
		x := alHead(args)
		s := func() any { if stringp(x) { return x }; return xaeFormatSexp(x) }()
		return xaeFmtPrintItems(alTail(args), alCons(s, acc), x)
	}
}

// Builtin handler for print writing space-separated formatted args to stdout and returning the last value.
// !caps: !io
func xaeBPrint(args any, genv any) any {
	res := xaeFmtPrintItems(args, nil, nil)
	print(alHead(res))
	return alTail(res)
}

// Builtin handler for print-err writing space-separated formatted args to stderr and returning the last value.
// !caps: !io
func xaeBPrintErr(args any, genv any) any {
	res := xaeFmtPrintItems(args, nil, nil)
	printErr(alHead(res))
	return alTail(res)
}

// Builtin handler for user (error ...) raising a no-trailing-newline error matching compiled runtime output: every
// argument joined by spaces (strings verbatim), or "error" when called with no arguments.
func xaeBError(args any, genv any) any {
	if (args == nil) {
		return xaeRaiseNonl("error")
	} else {
		res := xaeFmtPrintItems(args, nil, nil)
		return xaeRaiseNonl(alHead(res))
	}
}

// Builtin handler for vec constructing an immutable vector from arbitrary evaluated arguments.
func xaeBVec(args any, genv any) any {
	return alApply(vec, args)
}

// Returns the visible element count of a plain boxed vec or genuine raw-struct wrapper.
func xaeVecLenVal(v []any) int64 {
	return alLen(xaeVecUnwrap(v))
}

// Reads slot idx from a plain boxed vec or genuine raw-struct wrapper.
func xaeVecRefVal(v []any, idx int64) any {
	return alAt(xaeVecUnwrap(v), idx)
}

func init() {
	xaeDefBRef(xaeBVecRef, "vec-ref", vec, cidx, xaeVecLenVal, xaeVecRefVal)
}

// Builtin handler for vec-set matching AOT raw-struct preservation on representable field writes and widening to boxed vec otherwise.
func xaeBVecSet(args any, genv any) any {
	xaeArity3(args, "vec-set")
	v := xaeExpectVec(alHead(args), "vec-set")
	idx := xaeExpectCidx(alHead(alTail(args)), "vec-set")
	val := nth(2, args)
	isRaw := xaeRawStructP(v)
	iv := func() any { if alTruthy(isRaw) { return xaeRawStructInner(v) }; return v }()
	ridx := xaeCheckedRelativeIndex(idx, alLen(iv), nil)
	nv := alPut(iv, ridx, val)
	if alTruthy(isRaw) {
		rk := xaeRawStructRkind(v)
		if ((ridx > 0) &&
			((alEq(rk, alSym("raw-i64")) && alTruthy(xaeFix64p(val))) ||
				(alEq(rk, alSym("raw-f64")) && f64p(val)))) {
			return xaeMakeRawStruct(rk, nv)
		} else {
			return nv
		}
	} else {
		return nv
	}
}

func init() {
	xaeDefB(xaeBVecLen, "vec-len", xaeVecLenVal, vec)
}

func init() {
	xaeDefB(xaeBVecp, "vecp", xaeVecp, any)
}

func init() {
	xaeDefB(xaeBMakeMap, "make-map", map_)
}

// Shares the certified HAMT lookup between direct and first-class calls.
// Uncertified programs can receive opaque raw keys even without a local raw type declaration.
// local
func xaeMapGetMode(m any, k any, genv []any) any {
	checked := xaeExpectMap(m, "map-get")
	plain := xaeGenvPlainMapsP(genv)
	if (alTruthy(plain) && (!alTruthy(xaeNanMapP(checked)))) {
		return alMapGetOr(checked, k, nil)
	} else {
		return xaeMapGetEq(checked, k, nil, plain)
	}
}

// Validates map-get arity before routing to the shared mode-aware key lookup.
func xaeBMapGet(args any, genv any) any {
	xaeArity2(args, "map-get")
	return xaeMapGetMode(alHead(args), alHead(alTail(args)), genv)
}

// Preserves special key representation while allowing certified plain maps to use native HAMT updates.
// local
func xaeBMapPut(args any, genv []any) any {
	xaeArity3(args, "map-put")
	return xaeMapPutEq(
		xaeExpectMap(alHead(args), "map-put"),
		alHead(alTail(args)),
		nth(2, args),
		xaeGenvPlainMapsP(genv),
	)
}

// Deletes a key, retaining NaN-key behavior and raw-key equivalence when applicable.
// local
func xaeBMapDel(args any, genv []any) any {
	xaeArity2(args, "map-del")
	return xaeMapDelEq(
		xaeExpectMap(alHead(args), "map-del"),
		alHead(alTail(args)),
		xaeGenvPlainMapsP(genv),
	)
}

// Distinguishes a stored nil from a missing key in either map representation.
// local
func xaeBMapHas(args any, genv []any) bool {
	xaeArity2(args, "map-has")
	return xaeMapHasEq(
		xaeExpectMap(alHead(args), "map-has"),
		alHead(alTail(args)),
		xaeGenvPlainMapsP(genv),
	)
}

func init() {
	xaeDefB(xaeBMapLen, "map-len", xaeMapLenVal, map_)
}

// Tests whether a key value contains any nested raw-struct wrapper (DAG-safe via an eq-identity table).
func xaeValHasRawLoop(stk []any, seen map[any]any) bool {
	if (stk == nil) {
		return nil
	} else {
		item := alHead(stk)
		rem := alTail(stk)
		if alTruthy(xaeRawStructP(item)) {
			return true
		} else if (pairp(item) || vecp(item) || mapp(item)) {
			if alTruthy(xaeEqtHas(seen, item)) {
				return xaeValHasRawLoop(rem, seen)
			} else {
				ns := xaeEqtAdd(seen, item)
				if alTruthy(xaeNanMapP(item)) {
					base := xaeNanMapBase(item)
					s1 := xaePushEntriesWork(xaeNanMapEntries(item), rem)
					s2 := xaePushMapWork(base, mapKeys(base), s1)
					return xaeValHasRawLoop(s2, ns)
				} else if pairp(item) {
					return xaeValHasRawLoop(alCons(alHead(item), alCons(alTail(item), rem)), ns)
				} else if vecp(item) {
					return xaeValHasRawLoop(xaePushVecWork(item, alWrap((alLen(item) - 1)), rem), ns)
				} else {
					return xaeValHasRawLoop(xaePushMapWork(item, mapKeys(item), rem), ns)
				}
			}
		} else {
			return xaeValHasRawLoop(rem, seen)
		}
	}
}

// Recursively unwraps raw-struct wrappers inside a vector for canonical map-keys sorting (DAG-safe).
func xaeUnwrapRawVec(v []any, i int64, n int64, acc []any, memo map[any]any) (any, any) {
	if (i >= n) {
		return alApply(vec, reverse(acc)), memo
	} else {
		ue, m1 := xaeUnwrapRawGo(alAt(v, i), memo)
		return xaeUnwrapRawVec(v, alWrap((i + 1)), n, alCons(ue, acc), m1)
	}
}

// Recursively unwraps raw-struct wrappers inside a host map for canonical map-keys sorting (DAG-safe).
func xaeUnwrapRawMap(m map[any]any, ks []any, acc map[any]any, memo map[any]any) (any, any) {
	if (ks == nil) {
		return acc, memo
	} else {
		k := alHead(ks)
		uk, m1 := xaeUnwrapRawGo(k, memo)
		uv, m2 := xaeUnwrapRawGo(alGet(m, k), m1)
		return xaeUnwrapRawMap(m, alTail(ks), alPut(acc, uk, uv), m2)
	}
}

// Inserts unwrapped (key . val) entries from a nan-map into a host map for canonical map-keys sorting.
func xaeUnwrapRawEntries(entries []any, acc map[any]any, memo map[any]any) (any, any) {
	if (entries == nil) {
		return acc, memo
	} else {
		e := alHead(entries)
		uk, m1 := xaeUnwrapRawGo(alHead(e), memo)
		uv, m2 := xaeUnwrapRawGo(alTail(e), m1)
		return xaeUnwrapRawEntries(alTail(entries), alPut(acc, uk, uv), m2)
	}
}

// Recursively unwraps raw-struct and nan-map wrappers into plain host containers for sort comparison,
// memoizing by pointer identity in an eq-identity table so shared DAG nodes are rebuilt exactly once.
func xaeUnwrapRawGo(v any, memo map[any]any) (any, any) {
	if (!(pairp(v) || vecp(v) || mapp(v))) {
		return v, memo
	} else {
		hit := xaeEqtGet(memo, v)
		if (!(hit == nil)) {
			return alTail(hit), memo
		} else {
			res, m1 := func() any {
	if alTruthy(xaeRawStructP(v)) {
		return xaeUnwrapRawGo(xaeRawStructInner(v), memo)
	} else if alTruthy(xaeNanMapP(v)) {
		base := xaeNanMapBase(v)
		ub, m0 := xaeUnwrapRawMap(base, mapKeys(base), map[any]any{}, memo)
		return xaeUnwrapRawEntries(xaeNanMapEntries(v), ub, m0)
	} else if pairp(v) {
		ua, m0 := xaeUnwrapRawGo(alHead(v), memo)
		ud, ma := xaeUnwrapRawGo(alTail(v), m0)
		return alValues(func() any { if (alEq(ua, alHead(v)) && alEq(ud, alTail(v))) { return v }; return alCons(ua, ud) }(), ma)
	} else if vecp(v) {
		return xaeUnwrapRawVec(v, 0, alLen(v), nil, memo)
	} else {
		return xaeUnwrapRawMap(v, mapKeys(v), map[any]any{}, memo)
	}
}()
			return res, xaeEqtPut(m1, v, res)
		}
	}
}

// Recursively unwraps raw-struct wrappers to their inner boxed vectors for canonical sort comparison only.
func xaeUnwrapRawDeep(v any) any {
	res, _ := xaeUnwrapRawGo(v, xaeEqtNew())
	return res
}

// Decorates each key with (xa-std-deco (xae-unwrap-raw-deep k)) while retaining original key identity.
func xaeDecoKeysLoop(ks []any, acc []any) []any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		k := alHead(ks)
		return xaeDecoKeysLoop(alTail(ks), alCons(alCons(xaStdDeco(xaeUnwrapRawDeep(k)), k), acc))
	}
}

// Merges two ascending decorated-key runs using xa-std-dcmp on their unwrapped sort decorations.
func xaeRawMsMerge(a []any, b []any, acc []any) []any {
	if (a == nil) {
		return append(reverse(acc), b)
	} else if (b == nil) {
		return append(reverse(acc), a)
	} else if (xaStdDcmp(alHead(alHead(a)), alHead(alHead(b))) <= 0) {
		return xaeRawMsMerge(alTail(a), b, alCons(alHead(a), acc))
	} else {
		return xaeRawMsMerge(a, alTail(b), alCons(alHead(b), acc))
	}
}

// Performs one bottom-up merge pass over decorated-key runs.
func xaeRawMsPass(runs []any, acc []any) []any {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		return xaeRawMsPass(
			alTail(alTail(runs)),
			alCons(xaeRawMsMerge(alHead(runs), alHead(alTail(runs)), nil), acc),
		)
	}
}

// Iterates bottom-up merge passes until one sorted run remains, returning the original keys.
func xaeRawMsLoop(runs []any) []any {
	if (alTail(runs) == nil) {
		return xaeRawUndeco(alHead(runs), nil)
	} else {
		return xaeRawMsLoop(xaeRawMsPass(runs, nil))
	}
}

// Strips sort decorations from a sorted (deco . orig-key) list while preserving original key order.
func xaeRawUndeco(xs []any, acc []any) []any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaeRawUndeco(alTail(xs), alCons(alTail(alHead(xs)), acc))
	}
}

// Wraps each decorated entry as a singleton run for bottom-up merge sort.
func xaeRawSingles(xs []any, acc []any) []any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaeRawSingles(alTail(xs), alCons([]any{alHead(xs)}, acc))
	}
}

// Prepends entry keys from a nan-map entry list onto an existing key list.
func xaePrependEntryKeys(entries []any, acc []any) []any {
	if (entries == nil) {
		return acc
	} else {
		return xaePrependEntryKeys(alTail(entries), alCons(alHead(alHead(entries)), acc))
	}
}

// Returns map keys in canonical AOT order, handling nan-maps and sorting raw-struct keys by unwrapped vector form.
func xaeMapKeys(m any, plain bool) []any {
	if alTruthy(xaeNanMapP(m)) {
		ks := xaePrependEntryKeys(xaeNanMapEntries(m), mapKeys(xaeNanMapBase(m)))
		if ((ks == nil) || (alTail(ks) == nil)) {
			return ks
		} else {
			return xaeRawMsLoop(xaeRawSingles(xaeDecoKeysLoop(ks, nil), nil))
		}
	} else {
		ks := mapKeys(m)
		if (alTruthy(plain) ||
			(ks == nil) ||
			(alTail(ks) == nil) ||
			(!(alTruthy(xaeValHasRawLoop(ks, xaeEqtNew()))))) {
			return ks
		} else {
			return xaeRawMsLoop(xaeRawSingles(xaeDecoKeysLoop(ks, nil), nil))
		}
	}
}

// Returns native canonical keys directly if no raw wrapper can change their order.
// local
func xaeBMapKeys(args any, genv []any) []any {
	return xaeMapKeys(xaeExpectMap(xaeArity1(args, "map-keys"), "map-keys"), xaeGenvPlainMapsP(genv))
}

func init() {
	xaeDefB(xaeBMapp, "mapp", xaeMapp, any)
}

func init() {
	xaeDefB(xaeBBytesByte, "bytes-byte", bytesByte, int)
}

func init() {
	xaeDefB(xaeBBytesU32, "bytes-u32", bytesU32, int)
}

func init() {
	xaeDefB(xaeBBytesU64, "bytes-u64", bytesU64, int)
}

// Builtin handler for bytes-concat validating a proper list of byte strings before concatenating.
func xaeBBytesConcat(args any, genv any) any {
	xs := xaeArity1(args, "bytes-concat")
	xaeCheckJoinList(xs)
	return bytesConcat(xs)
}

// Check byte offsets before inspecting the patch value, matching native type and bounds errors.
func xaeBBytesPatchU32(args any, genv any) any {
	xaeArity3(args, "bytes-patch-u32")
	s := xaeExpectStr(alHead(args), "bytes-patch-u32")
	off := alHead(alTail(args))
	if ((!(numberp(off) && alTruthy(xaeFix61p(off)))) || (off < 0) || ((off + 4) > alLen(s))) {
		return xaeRaise("Index out of bounds")
	} else {
		return bytesPatchU32(s, off, alMod(xaeExpectInt(nth(2, args), "bytes-patch-u32"), 4294967296))
	}
}

func init() {
	xaeDefBCap(xaeBBytesWriteFile, "bytes-write-file", Bangfs, bytesWriteFile, str, str, idx)
}

func init() {
	xaeDefBBytesAt(xaeBBytesU32At, "bytes-u32-at", 4, bytesU32At)
}

func init() {
	xaeDefBBytesAt(xaeBBytesU64At, "bytes-u64-at", 8, bytesU64At)
}

func init() {
	xaeDefB(xaeBFxAdd, "fx+", fxPlus, idx, idx)
}

// Builtin handler for fx- supporting both unary negation and binary 61-bit fixnum subtraction.
func xaeBFxSub(args any, genv any) any {
	if (pairp(args) && (alTail(args) == nil)) {
		return alWrap((-(xaeExpectIdx(alHead(args), "fx-"))))
	} else if (pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil)) {
		return alWrap((xaeExpectIdx(alHead(args), "fx-") - xaeExpectIdx(alHead(alTail(args)), "fx-")))
	} else {
		return xaeRaise("Arity mismatch")
	}
}

func init() {
	xaeDefB(xaeBFxMul, "fx*", fxStar, idx, idx)
}

// Defines a fixnum division operation that validates both types before testing for zero.
// macro
func xaeDefBFxDivisor(fname any, bname any, op any) any {
	return alQuasiquote(alList(alSym("def"), alUnquote(fname), alList(alSym("args#"), alSym("genv#")), alList(alSym("xae-arity2"), alSym("args#"), alUnquote(bname)), alList(alSym("let"), alList(alList(alSym("a#"), alList(alSym("xae-expect-idx"), alList(alSym("car"), alSym("args#")), alUnquote(bname))), alList(alSym("b#"), alList(alSym("xae-expect-idx"), alList(alSym("cadr"), alSym("args#")), alUnquote(bname)))), alList(alSym("if"), alList(alSym("fx="), alSym("b#"), 0), alList(alSym("xae-raise"), "Division by zero"), alList(alUnquote(op), alSym("a#"), alSym("b#"))))))
}

func init() {
	xaeDefBFxDivisor(xaeBFxDiv, "fx/", fxDiv)
}

func init() {
	xaeDefBFxDivisor(xaeBFxMod, "fxmod", fxmod)
}

func init() {
	xaeDefB(xaeBFxLt, "fx<", fxLt, idx, idx)
}

func init() {
	xaeDefB(xaeBFxGt, "fx>", fxGt, idx, idx)
}

func init() {
	xaeDefB(xaeBFxLe, "fx<=", fxLtEq, idx, idx)
}

func init() {
	xaeDefB(xaeBFxGe, "fx>=", fxGtEq, idx, idx)
}

func init() {
	xaeDefB(xaeBFxEq, "fx=", fxEq, idx, idx)
}

func init() {
	xaeDefB(xaeBFxand, "fxand", fxand, idx, idx)
}

func init() {
	xaeDefB(xaeBFxor, "fxor", fxor, idx, idx)
}

func init() {
	xaeDefB(xaeBFxxor, "fxxor", fxxor, idx, idx)
}

func init() {
	xaeDefB(xaeBFxshl, "fxshl", fxshl, idx, idx)
}

func init() {
	xaeDefB(xaeBFxshr, "fxshr", fxshr, idx, idx)
}

// Raises spawn's argument-list error with the improper tail's type, as both compiled runtimes report it (like apply).
func xaeCheckSpawnArgs(xs any) any {
	if (xs == nil) {
		return nil
	} else if pairp(xs) {
		return xaeCheckSpawnArgs(alTail(xs))
	} else {
		return xaeRaise(alCat("spawn: expected proper list, got ", xaeTypeName(xs)))
	}
}

// Builtin handler for spawn snapshotting callable and genv to launch a real OS-thread actor running xae-actor-entry.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeBSpawn(args any, genv any) any {
	xaeArity2(args, "spawn")
	fn := alHead(args)
	aList := alHead(alTail(args))
	if ((!alTruthy(functionp(fn))) || alTruthy(xaeFuturep(fn))) {
		return xaeRaise("Not callable")
	} else {
		xaeCheckSpawnArgs(aList)
		xaeCheckPure(aList, "spawn")
		fnSnap := xaeSnapFn(fn)
		genvSnap := xaeSnapGenv(genv)
		return spawn(xaeActorEntry, []any{fnSnap, xaeWirePack(aList), genvSnap, self()})
	}
}

func init() {
	xaeDefBCap(xaeBSelf, "self", Bangactors, self)
}

func init() {
	xaeDefB(xaeBPidp, "pidp", pidp, any)
}

// Builtin handler for make-pid validating unsigned 32-bit node and local actor ids before constructing a pid.
// !caps: !net
func xaeBMakePid(args any, genv any) any {
	xaeArity2(args, "make-pid")
	nid := alHead(args)
	lid := alHead(alTail(args))
	if ((!numberp(nid)) ||
		(!numberp(lid)) ||
		(nid < 0) ||
		(lid < 0) ||
		(nid > 4294967295) ||
		(lid > 4294967295)) {
		return xaeRaise("make-pid expects node and local ids in 0..4294967295")
	} else {
		return makePid(nid, lid)
	}
}

// Builtin handler for send enforcing pure payload immutability and connected-peer checks for remote nodes. Node 0 is
// the runtime's local alias (pids minted before node-listen keep it), so it never needs a connected peer.
// !caps: !actors
func xaeBSend(args any, genv any) any {
	xaeArity2(args, "send")
	pid := xaeExpectPid(alHead(args), "send")
	msg := alHead(alTail(args))
	xaeCheckPure(msg, "send")
	if (!alTruthy(xaeGenvIsChild(genv))) {
		tnid := xaePidNodeId(pid)
		lnid := xaePidNodeId(self())
		if ((!(tnid == lnid)) && (!(tnid == 0)) && (!(alHas(xaeGenvPeers(genv), tnid)))) {
			xaeRaise(alCat("send: remote node ", alStr(tnid), " is not connected"))
		}
	}
	return send(pid, xaeWirePack(msg))
}

// Builtin handler for recv pulling from the selective-receive stash or blocking on the actor mailbox.
// !caps: !actors
func xaeBRecv(args any, genv any) any {
	xaeArity0(args, "recv")
	return xaeRecvLoop(genv)
}

// Builtin handler for recv-timeout rejecting BigInt timeouts and draining the stash before waiting.
// !caps: !actors
func xaeBRecvTimeout(args any, genv any) any {
	ms := xaeExpectInt(xaeArity1(args, "recv-timeout"), "recv-timeout")
	if alTruthy(xaeFix61p(ms)) {
		return xaeRecvTimeoutLoop(ms, genv)
	} else {
		return xaeRaise("Expected integer")
	}
}

func init() {
	xaeDefBCap(xaeBMonitor, "monitor", Bangactors, monitor, pid)
}

// Security: the interpreter delegates to the host runtime's node-listen / node-connect, so it speaks the identical
// authenticated transport: 127.0.0.1-only bind (opt-in ALIEN_NODE_BIND), mandatory env ALIEN_NODE_COOKIE (>= 16 bytes)
// and the mutual HMAC-SHA256 challenge-response handshake (the cookie never crosses the wire) before any frame
// (see src/xa_air_rt_w2_par.aln); sha256 / hmac-sha256 are the same host builtins.
// !caps: !net
func xaeBNodeListen(args any, genv any) (any, any) {
	xaeArity2(args, "node-listen")
	nid := xaeExpectInt(alHead(args), "node-listen")
	port := xaeExpectInt(alHead(alTail(args)), "node-listen")
	if ((nid < 0) || (port < 0) || (port > 65535)) {
		return xaeRaise("node-listen expects valid node-id and port 0..65535")
	} else {
		r := nodeListen(nid, port)
		return r, xaeGenvWithNode(genv, nid)
	}
}

// Builtin handler for node-connect validating peer id/port, opening authenticated TCP link, and recording peer in genv.
// !caps: !net
func xaeBNodeConnect(args any, genv any) (any, any) {
	xaeArity3(args, "node-connect")
	peer := xaeExpectInt(alHead(args), "node-connect")
	host := xaeExpectStr(alHead(alTail(args)), "node-connect")
	port := xaeExpectInt(nth(2, args), "node-connect")
	if ((peer < 0) || (port <= 0) || (port > 65535)) {
		return xaeRaise("node-connect expects valid peer-node-id and port 1..65535")
	} else {
		r := nodeConnect(peer, host, port)
		return r, xaeGenvWithPeers(genv, alPut(xaeGenvPeers(genv), peer, true))
	}
}

// Checks whether an ASCII byte code is a valid leading identifier character (A-Z, a-z, _).
func xaeModAlphaP(c any) any {
	return (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)) || (c == 95))
}

// Checks whether an ASCII byte code is valid inside a module/alias segment (alphanumeric, _, -).
func xaeModRestP(c any) any {
	return alOr(xaeModAlphaP(c), func() any { return (((c >= 48) && (c <= 57)) || (c == 45)) })
}

// Scans remaining bytes of a module alias segment to ensure all match xae-mod-rest-p.
func xaeModValidSegLoop(s any, i any, n any) any {
	if (i >= n) {
		return true
	} else if alTruthy(xaeModRestP(alAt(s, i))) {
		return xaeModValidSegLoop(s, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// Validates a single 1..64 char module alias identifier starting with an ASCII letter or underscore.
func xaeModValidSegP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alAnd(
				(alLen(s) >= 1),
				func() any {
					return alAnd(
						(alLen(s) <= 64),
						func() any {
							return alAnd(xaeModAlphaP(alAt(s, 0)), func() any { return xaeModValidSegLoop(s, 1, alLen(s)) })
						},
					)
				},
			)
		},
	)
}

// Validates dot-separated module path segments (at most 8 segments, each starting with alpha/_).
func xaeModValidNameLoop(s any, i any, n any, dotstart any, segCnt any) any {
	if (i >= n) {
		return ((i > dotstart) && (segCnt <= 8))
	} else {
		c := alAt(s, i)
		if (c == 46) {
			if ((i == dotstart) || (segCnt >= 8)) {
				return nil
			} else {
				return xaeModValidNameLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alWrap((segCnt + 1)))
			}
		} else if (i == dotstart) {
			if alTruthy(xaeModAlphaP(c)) {
				return xaeModValidNameLoop(s, alWrap((i + 1)), n, dotstart, segCnt)
			} else {
				return nil
			}
		} else if alTruthy(xaeModRestP(c)) {
			return xaeModValidNameLoop(s, alWrap((i + 1)), n, dotstart, segCnt)
		} else {
			return nil
		}
	}
}

// Validates a dotted module name (1..64 bytes, 1..8 valid segments) for AOT module parity.
func xaeModValidNameP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alAnd(
				(alLen(s) >= 1),
				func() any {
					return alAnd((alLen(s) <= 64), func() any { return xaeModValidNameLoop(s, 0, alLen(s), 0, 1) })
				},
			)
		},
	)
}

// Finds the byte index of the rightmost '/' in a string, or -1 if unqualified.
func xaeModLastSlash(s string, i int64, last int64) int64 {
	if (i >= alLen(s)) {
		return last
	} else {
		return xaeModLastSlash(
			s,
			alWrap((i + 1)),
			func() any { if (alAt(s, i) == 47) { return i }; return last }(),
		)
	}
}

// Base name of a possibly module-qualified lowercase name: everything after the last `/`. A trait declared
// inside `(module m ...)` is named `m/Ord` and its methods `m/cmp`, while the one method they describe, and
// every generated helper name derived from it, keeps the base name `cmp`.
func xaeBaseName(nm string) string {
	sl := xaeModLastSlash(nm, 0, -1)
	if (sl < 0) {
		return nm
	} else {
		return alSub(nm, alWrap((sl + 1)), alLen(nm))
	}
}

// Module a qualified lowercase name belongs to, or nil for an unqualified one.
func xaeNameMod(nm string) any {
	sl := xaeModLastSlash(nm, 0, -1)
	if (sl <= 0) {
		return nil
	} else {
		return alSub(nm, 0, sl)
	}
}

// Tests whether a declared trait or trait-method name is a plain name, or the `mod/name` form module flattening
// gives a declaration written inside `(module ...)`: a valid module name, one `/`, and a non-empty base name.
func xaeQualNameOkP(nm string) bool {
	sl := xaeModLastSlash(nm, 0, -1)
	if (alLen(nm) == 0) {
		return nil
	} else if (sl < 0) {
		return true
	} else if ((sl == 0) || (sl == alWrap((alLen(nm) - 1)))) {
		return nil
	} else if (stringFind(alSub(nm, 0, sl), "/", 0) >= 0) {
		return nil
	} else {
		return xaeModValidNameP(alSub(nm, 0, sl))
	}
}

// Fast-path check testing whether a top-level form list contains any module or import declarations.
func xaeModHasFormsP(forms []any) bool {
	if (forms == nil) {
		return nil
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "module") || alEqual(hn, "import")) {
				return true
			} else {
				return xaeModHasFormsP(alTail(forms))
			}
		} else {
			return xaeModHasFormsP(alTail(forms))
		}
	}
}

// Validates a module-local identifier symbol, rejecting any '/' character and returning lowercase text.
func xaeModCheckNoSlashSym(sym any, what string) string {
	if (!symbolp(sym)) {
		return xaeRaise(alCat("Module error: expected identifier for ", what))
	} else {
		s := alStr(sym)
		if (stringFind(s, "/", 0) >= 0) {
			return xaeRaise(alCat("Module error: identifier cannot contain '/': ", s))
		} else {
			return stringDowncase(s)
		}
	}
}

// Registers generated struct field accessors (S-f) and updaters (S-with-f) in a module's local def table, stopping at
// an improper tail so the expanded struct's field validator reports it (as the compiler does).
func xaeModAddStructDefs(nstr string, fields any, defmap XaeStrSet) XaeStrSet {
	if (!pairp(fields)) {
		return defmap
	} else {
		f0 := alHead(fields)
		fsym := func() any { if pairp(f0) { return alHead(f0) }; return f0 }()
		fnm := stringDowncase(alStr(fsym))
		d1 := alPut(defmap, alCat(nstr, "-", fnm), true)
		d2 := alPut(d1, alCat(nstr, "-with-", fnm), true)
		return xaeModAddStructDefs(nstr, alTail(fields), d2)
	}
}

// Registers generated ADT variant field accessors (V-f) in a module's local def table, stopping at an improper tail
// so the expanded `data` validator reports it (as the compiler does).
func xaeModAddDataVarDefs(vname string, fspecs any, defmap XaeStrSet) XaeStrSet {
	if (!pairp(fspecs)) {
		return defmap
	} else {
		f0 := alHead(fspecs)
		fsym := func() any { if pairp(f0) { return alHead(f0) }; return f0 }()
		fnm := stringDowncase(alStr(fsym))
		return xaeModAddDataVarDefs(vname, alTail(fspecs), alPut(defmap, alCat(vname, "-", fnm), true))
	}
}

// Registers ADT variant constructors, predicates, accessors, and nullary/ctor tags for a module's data decl, rejecting a
// `/` in a variant or field name (an improper variant list or field list is left to the expanded `data` validator,
// matching the compiler).
func xaeModAddDataVars(tname string, vars any, defmap XaeStrSet, adtset map[string]AlSym) struct{ Head XaeStrSet; Tail map[string]AlSym } {
	if (!pairp(vars)) {
		return struct{ Head XaeStrSet; Tail map[string]AlSym }{Head: defmap, Tail: adtset}
	} else {
		v := alHead(vars)
		vsym := func() any {
			if symbolp(v) {
				return v
			} else if pairp(v) {
				return alHead(v)
			} else {
				return nil
			}
		}()
		vn := xaeModCheckNoSlashSym(vsym, alCat("variant of ", tname))
		fspecs := func() any { if symbolp(v) { return nil }; return alTail(v) }()
		_fchk := xaeModChkNoSlashNames(fspecs)
		d1 := alPut(alPut(defmap, vn, true), alCat(vn, "-p"), true)
		d2 := xaeModAddDataVarDefs(vn, fspecs, d1)
		a1 := alPut(adtset, vn, func() any { if (fspecs == nil) { return alSym("nullary") }; return alSym("ctor") }())
		return xaeModAddDataVars(tname, alTail(vars), d2, a1)
	}
}

// Collects validated lowercase symbol names from an (export ...) form inside a module body.
func xaeModAddExportsLoop(syms []any, mname string, exps XaeStrList) XaeStrList {
	if (syms == nil) {
		return exps
	} else {
		nm := xaeModCheckNoSlashSym(alHead(syms), alCat("export in module ", mname))
		return xaeModAddExportsLoop(alTail(syms), mname, alCons(nm, exps))
	}
}

// Module-pass heuristic distinguishing a typed struct field (f T) from an untyped field name list.
func xaeModFieldTexprP(texpr any, tpset XaeStrSet, typmap XaeStrIntMap) bool {
	if alTruthy(xaeKnownTypeSymP(texpr)) {
		return true
	} else if alTruthy(xaeSymBangP(texpr)) {
		xaeCheckBangType(texpr)
		return true
	} else if symbolp(texpr) {
		low := stringDowncase(alStr(texpr))
		return ((stringFind(low, "/", 0) >= 0) || alHas(tpset, low) || alHas(typmap, low))
	} else if (pairp(texpr) && (xaeProperListLenLoop(texpr, 0) >= 0) && symbolp(alHead(texpr))) {
		return true
	} else {
		return nil
	}
}

// Normalizes parenthesized vs flat struct field lists during module definition scanning.
func xaeModRawStructFields(r2 any, tpset any, typmap any) any {
	if (r2 == nil) {
		return nil
	} else if ((alTail(r2) == nil) && ((alHead(r2) == nil) || pairp(alHead(r2)))) {
		f0 := alHead(r2)
		if (f0 == nil) {
			return nil
		} else if (symbolp(alHead(f0)) &&
			pairp(alTail(f0)) &&
			(alTail(alTail(f0)) == nil) &&
			(alTruthy(xaeT21aNtbaseP(alHead(alTail(f0)))) ||
				alTruthy(xaeModFieldTexprP(alHead(alTail(f0)), tpset, typmap)))) {
			return []any{f0}
		} else {
			return f0
		}
	} else {
		return r2
	}
}

// Counts elements of a type-parameter list when every element is a symbol, returning -1 otherwise.
func xaeModSymListLen(xs any, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else if (pairp(xs) && symbolp(alHead(xs)) && (!(alHead(xs) == nil)) && (!(alEq(alHead(xs), true)))) {
		return xaeModSymListLen(alTail(xs), alWrap((acc + 1)))
	} else {
		return -1
	}
}

// Non-throwing parser for a type header (`Name` or `(Name T ...)`) returning `(name . arity)` or nil.
func xaeModTryTypeHdr(hdr any) any {
	if (symbolp(hdr) && (!(hdr == nil)) && (!(alEq(hdr, true)))) {
		return alCons(stringDowncase(alStr(hdr)), 0)
	} else if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil)) && (!(alEq(alHead(hdr), true)))) {
		n := xaeModSymListLen(alTail(hdr), 0)
		if (n >= 0) {
			return alCons(stringDowncase(alStr(alHead(hdr))), n)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Non-throwing prescan of declared struct/data/type arities in a module body for cross-module import hints.
func xaeModPrescanTypesSafe(body any, acc any) any {
	if (body == nil) {
		return acc
	} else {
		f := alHead(body)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "struct") ||
				alEqual(hn, "defstruct") ||
				alEqual(hn, "data") ||
				alEqual(hn, "type")) {
				hi := xaeModTryTypeHdr(alHead(alTail(f)))
				if (hi == nil) {
					return xaeModPrescanTypesSafe(alTail(body), acc)
				} else {
					return xaeModPrescanTypesSafe(alTail(body), alPut(acc, alHead(hi), alTail(hi)))
				}
			} else {
				return xaeModPrescanTypesSafe(alTail(body), acc)
			}
		} else {
			return xaeModPrescanTypesSafe(alTail(body), acc)
		}
	}
}

// Collects raw exported symbol names from one `(export ...)` clause without throwing on malformed items.
func xaeModPrescanExpSyms(syms any, acc any) any {
	if (syms == nil) {
		return acc
	} else if (pairp(syms) && symbolp(alHead(syms))) {
		return xaeModPrescanExpSyms(alTail(syms), alPut(acc, stringDowncase(alStr(alHead(syms))), true))
	} else if pairp(syms) {
		return xaeModPrescanExpSyms(alTail(syms), acc)
	} else {
		return acc
	}
}

// Walks a module body collecting all declared export names into a map set.
func xaeModPrescanModExports(body any, acc any) any {
	if (body == nil) {
		return acc
	} else {
		f := alHead(body)
		if (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "export")) {
			return xaeModPrescanModExports(alTail(body), xaeModPrescanExpSyms(alTail(f), acc))
		} else {
			return xaeModPrescanModExports(alTail(body), acc)
		}
	}
}

// Restricts a module's prescanned type arity map to the type names listed in its `(export ...)` clauses.
func xaeModFilterExpTypes(ks any, typmap any, expset any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		if alHas(expset, k) {
			return xaeModFilterExpTypes(alTail(ks), typmap, expset, alPut(acc, k, alGet(typmap, k)))
		} else {
			return xaeModFilterExpTypes(alTail(ks), typmap, expset, acc)
		}
	}
}

// Pre-indexes every module's exported type names/arities so sibling `(import ...)` forms disambiguate 1-field structs.
func xaeModPrescanModExptyps(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "module") &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f))) &&
			alTruthy(xaeProperListP(f))) {
			mname := stringDowncase(alStr(alHead(alTail(f))))
			if (alTruthy(xaeModValidNameP(mname)) && (!(alHas(acc, mname)))) {
				body := alTail(alTail(f))
				typs := xaeModPrescanTypesSafe(body, map[any]any{})
				exps := xaeModPrescanModExports(body, map[any]any{})
				exptyps := xaeModFilterExpTypes(mapKeys(typs), typs, exps, map[any]any{})
				return xaeModPrescanModExptyps(alTail(forms), alPut(acc, mname, exptyps))
			} else {
				return xaeModPrescanModExptyps(alTail(forms), acc)
			}
		} else {
			return xaeModPrescanModExptyps(alTail(forms), acc)
		}
	}
}

// Non-throwing option scan for `(import mod ...)` returning `#(has-as has-only onlyset)` for field-type hints.
func xaeModScanImpOpts(opts any, hasas any, hasonly any, onlyset any) any {
	if (!pairp(opts)) {
		return []any{hasas, hasonly, onlyset}
	} else {
		kw := alHead(opts)
		if (!symbolp(kw)) {
			return []any{true, nil, map[any]any{}}
		} else {
			ks := stringDowncase(alStr(kw))
			if alEqual(ks, ":as") {
				if pairp(alTail(opts)) {
					return xaeModScanImpOpts(alTail(alTail(opts)), true, hasonly, onlyset)
				} else {
					return []any{true, nil, map[any]any{}}
				}
			} else if alEqual(ks, ":only") {
				if (pairp(alTail(opts)) && alTruthy(xaeProperListP(alHead(alTail(opts))))) {
					return xaeModScanImpOpts(
						alTail(alTail(opts)),
						hasas,
						true,
						xaeModPrescanExpSyms(alHead(alTail(opts)), onlyset),
					)
				} else {
					return []any{true, nil, map[any]any{}}
				}
			} else {
				return []any{true, nil, map[any]any{}}
			}
		}
	}
}

// Merges exported types from an unqualified imported module (filtered by `:only` if present) into `acc`.
func xaeModPutImpTypes(ks any, exptyps any, hasonly any, onlyset any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		if (alTruthy(hasonly) && (!(alHas(onlyset, k)))) {
			return xaeModPutImpTypes(alTail(ks), exptyps, hasonly, onlyset, acc)
		} else {
			return xaeModPutImpTypes(alTail(ks), exptyps, hasonly, onlyset, alPut(acc, k, alGet(exptyps, k)))
		}
	}
}

// Updates a module body's field-type map when an unqualified `(import mod ...)` brings exported types in scope.
func xaeModScanImpTypes(impform any, modExptyps any, fieldTypes any) any {
	if (alTruthy(xaeProperListP(impform)) &&
		pairp(alTail(impform)) &&
		symbolp(alHead(alTail(impform)))) {
		tname := stringDowncase(alStr(alHead(alTail(impform))))
		if (!(alHas(modExptyps, tname))) {
			return fieldTypes
		} else {
			opts := xaeModScanImpOpts(alTail(alTail(impform)), nil, nil, map[any]any{})
			hasas := alAt(opts, 0)
			hasonly := alAt(opts, 1)
			onlyset := alAt(opts, 2)
			exptyps := alGet(modExptyps, tname)
			if alTruthy(hasas) {
				return fieldTypes
			} else {
				return xaeModPutImpTypes(mapKeys(exptyps), exptyps, hasonly, onlyset, fieldTypes)
			}
		}
	} else {
		return fieldTypes
	}
}

// Prescans type headers so forward declarations and outer types disambiguate one-field structs.
func xaeModPrescanTypes(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		hn := func() any { if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) { return stringDowncase(alStr(alHead(f))) }; return "" }()
		if alEqual(hn, "type") {
			hinfo := xaeParseTypeAliasHdr(alHead(alTail(f)))
			return xaeModPrescanTypes(alTail(forms), alPut(acc, alAt(hinfo, 0), alAt(hinfo, 1)))
		} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct") || alEqual(hn, "data")) {
			hinfo := xaeParseTypeHdr(alHead(alTail(f)), "Type error")
			return xaeModPrescanTypes(alTail(forms), alPut(acc, alAt(hinfo, 0), alAt(hinfo, 1)))
		} else {
			return xaeModPrescanTypes(alTail(forms), acc)
		}
	}
}

// Scans a module body to collect exports, local definitions, type arities, and ADT constructors, rejecting nested
// modules/defvar and a `/` in a definition, type, variant or field name.
func xaeModScanBody(fieldTypes any, modExptyps any, body any, mname any, exps any, defmap any, typmap any, adtset any) any {
	if (body == nil) {
		return []any{reverse(exps), defmap, typmap, adtset}
	} else {
		f := alHead(body)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "module") {
				return xaeRaise("Module error: nested modules are not allowed")
			} else if alEqual(hn, "import") {
				return xaeModScanBody(
					xaeModScanImpTypes(f, modExptyps, fieldTypes),
					modExptyps,
					alTail(body),
					mname,
					exps,
					defmap,
					typmap,
					adtset,
				)
			} else if alEqual(hn, "export") {
				if (xaeProperListLenLoop(f, 0) < 0) {
					return xaeRaise(alCat("Module error: invalid export form in module ", mname))
				} else {
					return xaeModScanBody(
						fieldTypes,
						modExptyps,
						alTail(body),
						mname,
						xaeModAddExportsLoop(alTail(f), mname, exps),
						defmap,
						typmap,
						adtset,
					)
				}
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) {
				if (!pairp(alTail(f))) {
					return xaeRaise(alCat("Module error: malformed definition in module ", mname))
				} else {
					hinfo := xaeParseFnHdr(alHead(alTail(f)))
					nm := xaeModCheckNoSlashSym(alAt(hinfo, 0), alCat(hn, " in module ", mname))
					return xaeModScanBody(
						fieldTypes,
						modExptyps,
						alTail(body),
						mname,
						exps,
						alPut(defmap, nm, true),
						typmap,
						adtset,
					)
				}
			} else if alEqual(hn, "defmacro") {
				if (!pairp(alTail(f))) {
					return xaeRaise(alCat("Module error: malformed definition in module ", mname))
				} else {
					nm := xaeModCheckNoSlashSym(alHead(alTail(f)), alCat(hn, " in module ", mname))
					return xaeModScanBody(
						fieldTypes,
						modExptyps,
						alTail(body),
						mname,
						exps,
						alPut(defmap, nm, true),
						typmap,
						adtset,
					)
				}
			} else if alEqual(hn, "type") {
				if (!(xaeProperListLenLoop(f, 0) == 3)) {
					return xaeRaise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
				} else {
					hinfo := xaeParseTypeAliasHdr(alHead(alTail(f)))
					aname := alAt(hinfo, 0)
					ntparams := alAt(hinfo, 1)
					_chk := func() any { if (stringFind(aname, "/", 0) >= 0) { return xaeRaise(alCat("Module error: type alias name cannot contain '/': ", aname)) }; return true }()
					return xaeModScanBody(
						fieldTypes,
						modExptyps,
						alTail(body),
						mname,
						exps,
						alPut(defmap, aname, true),
						alPut(typmap, aname, ntparams),
						adtset,
					)
				}
			} else if alEqual(hn, "defvar") {
				return xaeRaise("Pure error: Alien is strictly pure; defvar is not supported")
			} else if alEqual(hn, "trait") {
				return xaeModScanBody(
					fieldTypes,
					modExptyps,
					alTail(body),
					mname,
					exps,
					xaeModAddTraitDefs(
						alCons(xaeModTraitDeclName(f, mname), xaeModTraitMethodNames(alTail(alTail(f)), mname, nil)),
						defmap,
					),
					xaeT15ModAddTraitAssocs(f, typmap),
					adtset,
				)
			} else if alEqual(hn, "impl") {
				return xaeModScanBody(fieldTypes, modExptyps, alTail(body), mname, exps, defmap, typmap, adtset)
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				if (!pairp(alTail(f))) {
					return xaeRaise(alCat("Module error: invalid struct in module ", mname))
				} else {
					hinfo := xaeParseTypeHdr(alHead(alTail(f)), "Struct error")
					sname := alAt(hinfo, 0)
					ntparams := alAt(hinfo, 1)
					_chk := func() any { if (stringFind(sname, "/", 0) >= 0) { return xaeRaise(alCat("Module error: struct name cannot contain '/': ", sname)) }; return true }()
					_pchk := func() any { if alTruthy(xaeProperListP(f)) { return true }; return xaeRaise("Struct error: malformed struct form") }()
					tpset := xaeTparamSet(alAt(hinfo, 2), map[any]any{})
					fields := xaeModRawStructFields(alTail(alTail(f)), tpset, mapMerge(fieldTypes, typmap))
					_fchk := xaeModChkNoSlashNames(fields)
					d0 := alPut(alPut(alPut(defmap, sname, true), alCat("make-", sname), true), alCat(sname, "-p"), true)
					d1 := xaeModAddStructDefs(sname, fields, d0)
					return xaeModScanBody(
						fieldTypes,
						modExptyps,
						alTail(body),
						mname,
						exps,
						d1,
						alPut(typmap, sname, ntparams),
						adtset,
					)
				}
			} else if alEqual(hn, "data") {
				if (!pairp(alTail(f))) {
					return xaeRaise(alCat("Module error: invalid data type in module ", mname))
				} else {
					hinfo := xaeParseTypeHdr(alHead(alTail(f)), "Data error")
					tname := alAt(hinfo, 0)
					ntparams := alAt(hinfo, 1)
					_chk := func() any { if (stringFind(tname, "/", 0) >= 0) { return xaeRaise(alCat("Module error: data name cannot contain '/': ", tname)) }; return true }()
					d0 := alPut(alPut(defmap, tname, true), alCat(tname, "-p"), true)
					res := xaeModAddDataVars(tname, alTail(alTail(f)), d0, adtset)
					return xaeModScanBody(
						fieldTypes,
						modExptyps,
						alTail(body),
						mname,
						exps,
						alHead(res),
						alPut(typmap, tname, ntparams),
						alTail(res),
					)
				}
			} else {
				return xaeModScanBody(fieldTypes, modExptyps, alTail(body), mname, exps, defmap, typmap, adtset)
			}
		} else {
			return xaeModScanBody(fieldTypes, modExptyps, alTail(body), mname, exps, defmap, typmap, adtset)
		}
	}
}

// Lowercase name of a `(trait (Name a) ...)` declaration inside a module, rejecting a hand-written `/`.
func xaeModTraitDeclName(f any, mname string) string {
	hdr := func() any { if pairp(alTail(f)) { return alHead(alTail(f)) }; return nil }()
	if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
		return xaeModCheckNoSlashSym(alHead(hdr), alCat("trait in module ", mname))
	} else {
		return xaeRaise(alCat("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...) in module ", mname))
	}
}

// Lowercase method names a module trait declares (signatures and default methods, a `:super` clause skipped),
// each a member of the module callable as `m/<method>`; a malformed method is left for the trait validator.
func xaeModTraitMethodNames(ms0 any, mname string, acc XaeStrList) XaeStrList {
	return xaeModTraitMethodNamesL(xaeTraitBodyItems(ms0), mname, acc)
}

// Spine walk of xae-mod-trait-method-names over the method items.
func xaeModTraitMethodNamesL(ms any, mname string, acc XaeStrList) XaeStrList {
	if (!pairp(ms)) {
		return reverse(acc)
	} else {
		m := alHead(ms)
		mh := xaeTraitItemHead(m)
		return xaeModTraitMethodNamesL(
			alTail(ms),
			mname,
			func() any { if (symbolp(mh) && (!(mh == nil))) { return alCons(xaeModCheckNoSlashSym(mh, alCat("trait method in module ", mname)), acc) }; return acc }(),
		)
	}
}

// Registers a module trait and its methods in the module definition table, so they are qualified, exported,
// kept private and imported exactly as the module's functions and types are.
func xaeModAddTraitDefs(names XaeStrList, defmap XaeStrSet) XaeStrSet {
	if (names == nil) {
		return defmap
	} else {
		return xaeModAddTraitDefs(alTail(names), alPut(defmap, alHead(names), true))
	}
}

// Maps each trait a module declares to its method names, so `(export Ord)` exports the trait's methods with it.
func xaeModTraitExpMap(body []any, mname string, acc any) any {
	if (body == nil) {
		return acc
	} else {
		f := alHead(body)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "trait") &&
			pairp(alTail(f))) {
			return xaeModTraitExpMap(
				alTail(body),
				mname,
				alPut(acc, xaeModTraitDeclName(f, mname), xaeModTraitMethodNames(alTail(alTail(f)), mname, nil)),
			)
		} else {
			return xaeModTraitExpMap(alTail(body), mname, acc)
		}
	}
}

// Extends an export list with the methods of every exported trait: exporting a trait exports the interface it
// declares, while an unexported trait and its methods stay private to the module.
func xaeModAddTraitExports(exps XaeStrList, tmap any, acc XaeStrList) XaeStrList {
	if (exps == nil) {
		return reverse(acc)
	} else {
		e := alHead(exps)
		ms := alGet(tmap, e)
		return xaeModAddTraitExports(
			alTail(exps),
			tmap,
			func() any { if (ms == nil) { return alCons(e, acc) }; return xaeRevOnto(reverse(ms), alCons(e, acc)) }(),
		)
	}
}

// Verifies every symbol named in (export ...) is actually defined in the module and builds the export map.
func xaeModVerifyExports(exps XaeStrList, defmap XaeStrSet, mname string, acc XaeStrSet) XaeStrSet {
	if (exps == nil) {
		return acc
	} else {
		e := alHead(exps)
		if (!(alHas(defmap, e))) {
			return xaeRaise(alCat("Module error: exported symbol ", e, " is not defined in module ", mname))
		} else {
			return xaeModVerifyExports(alTail(exps), defmap, mname, alPut(acc, e, true))
		}
	}
}

// Collects lowercase names of all defmacro definitions inside a module body for import conflict checks.
func xaeModMacroNames(body any, acc XaeStrSet) XaeStrSet {
	if (!pairp(body)) {
		return acc
	} else {
		f := alHead(body)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "defmacro") &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f)))) {
			return xaeModMacroNames(alTail(body), alPut(acc, stringDowncase(alStr(alHead(alTail(f)))), true))
		} else {
			return xaeModMacroNames(alTail(body), acc)
		}
	}
}

// First pass over a program indexing all modules and top-level definitions/types/ADTs before rewriting.
func xaeModCollectLoop(outerTypes any, modExptyps any, forms any, modmap any, topdefs any, toptypes any, topadt any) any {
	if (forms == nil) {
		return []any{modmap, topdefs, toptypes, topadt}
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "module") {
				if ((xaeProperListLenLoop(f, 0) < 0) || (!pairp(alTail(f))) || (!symbolp(alHead(alTail(f))))) {
					return xaeRaise("Module error: expected (module name ...)")
				} else {
					mname := stringDowncase(alStr(alHead(alTail(f))))
					if (!alTruthy(xaeModValidNameP(mname))) {
						return xaeRaise(alCat("Module error: invalid module name ", alStr(alHead(alTail(f)))))
					} else if alHas(modmap, mname) {
						return xaeRaise(alCat("Module error: duplicate module ", mname))
					} else {
						localTypes := xaeModPrescanTypes(alTail(alTail(f)), map[any]any{})
						sc := xaeModScanBody(
							outerTypes,
							modExptyps,
							alTail(alTail(f)),
							mname,
							nil,
							map[any]any{},
							localTypes,
							map[any]any{},
						)
						exps := xaeModAddTraitExports(
							alAt(sc, 0),
							xaeModTraitExpMap(alTail(alTail(f)), mname, map[any]any{}),
							nil,
						)
						expmap := xaeModVerifyExports(exps, alAt(sc, 1), mname, map[any]any{})
						mrec := []any{
							expmap,
							alAt(sc, 1),
							alAt(sc, 2),
							alAt(sc, 3),
							xaeModMacroNames(alTail(alTail(f)), map[any]any{}),
						}
						return xaeModCollectLoop(
							outerTypes,
							modExptyps,
							alTail(forms),
							alPut(modmap, mname, mrec),
							topdefs,
							toptypes,
							topadt,
						)
					}
				}
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) {
				if pairp(alTail(f)) {
					hinfo := xaeParseFnHdr(alHead(alTail(f)))
					nm := xaeModCheckNoSlashSym(alAt(hinfo, 0), hn)
					return xaeModCollectLoop(
						outerTypes,
						modExptyps,
						alTail(forms),
						modmap,
						alPut(topdefs, nm, true),
						toptypes,
						topadt,
					)
				} else {
					return xaeModCollectLoop(outerTypes, modExptyps, alTail(forms), modmap, topdefs, toptypes, topadt)
				}
			} else if alEqual(hn, "defmacro") {
				if pairp(alTail(f)) {
					nm := xaeModCheckNoSlashSym(alHead(alTail(f)), hn)
					return xaeModCollectLoop(
						outerTypes,
						modExptyps,
						alTail(forms),
						modmap,
						alPut(topdefs, nm, true),
						toptypes,
						topadt,
					)
				} else {
					return xaeModCollectLoop(outerTypes, modExptyps, alTail(forms), modmap, topdefs, toptypes, topadt)
				}
			} else if alEqual(hn, "type") {
				if (!(xaeProperListLenLoop(f, 0) == 3)) {
					return xaeRaise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
				} else {
					hinfo := xaeParseTypeAliasHdr(alHead(alTail(f)))
					aname := alAt(hinfo, 0)
					ntparams := alAt(hinfo, 1)
					_chk := func() any { if (stringFind(aname, "/", 0) >= 0) { return xaeRaise(alCat("Module error: identifier cannot contain '/': ", aname)) }; return true }()
					return xaeModCollectLoop(
						outerTypes,
						modExptyps,
						alTail(forms),
						modmap,
						topdefs,
						alPut(toptypes, aname, ntparams),
						topadt,
					)
				}
			} else if alEqual(hn, "defvar") {
				return xaeRaise("Pure error: Alien is strictly pure; defvar is not supported")
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				if (!pairp(alTail(f))) {
					return xaeRaise("Struct error: invalid struct form")
				} else {
					hinfo := xaeParseTypeHdr(alHead(alTail(f)), "Struct error")
					sname := alAt(hinfo, 0)
					ntparams := alAt(hinfo, 1)
					_chk := func() any { if (stringFind(sname, "/", 0) >= 0) { return xaeRaise(alCat("Module error: identifier cannot contain '/': ", sname)) }; return true }()
					_pchk := func() any { if alTruthy(xaeProperListP(f)) { return true }; return xaeRaise("Struct error: malformed struct form") }()
					return xaeModCollectLoop(
						outerTypes,
						modExptyps,
						alTail(forms),
						modmap,
						topdefs,
						alPut(toptypes, sname, ntparams),
						topadt,
					)
				}
			} else if alEqual(hn, "data") {
				if (!pairp(alTail(f))) {
					return xaeRaise("Data error: invalid data form")
				} else {
					hinfo := xaeParseTypeHdr(alHead(alTail(f)), "Data error")
					tname := alAt(hinfo, 0)
					ntparams := alAt(hinfo, 1)
					_chk := func() any { if (stringFind(tname, "/", 0) >= 0) { return xaeRaise(alCat("Module error: identifier cannot contain '/': ", tname)) }; return true }()
					res := xaeModAddDataVars(tname, alTail(alTail(f)), topdefs, topadt)
					return xaeModCollectLoop(
						outerTypes,
						modExptyps,
						alTail(forms),
						modmap,
						alHead(res),
						alPut(toptypes, tname, ntparams),
						alTail(res),
					)
				}
			} else {
				return xaeModCollectLoop(outerTypes, modExptyps, alTail(forms), modmap, topdefs, toptypes, topadt)
			}
		} else {
			return xaeModCollectLoop(outerTypes, modExptyps, alTail(forms), modmap, topdefs, toptypes, topadt)
		}
	}
}

// Validates every symbol in an import's :only (...) list against the target module's exports.
func xaeModParseOnlyList(syms []any, tname string, expmap XaeStrSet, onlyset XaeStrSet) XaeStrSet {
	if (syms == nil) {
		return onlyset
	} else {
		s := xaeModCheckNoSlashSym(alHead(syms), alCat(":only import of ", tname))
		if (!(alHas(expmap, s))) {
			return xaeRaise(alCat("Module error: symbol ", s, " is not exported by module ", tname))
		} else {
			return xaeModParseOnlyList(alTail(syms), tname, expmap, alPut(onlyset, s, true))
		}
	}
}

// Parses optional :as alias and :only (...) modifiers on an (import ...) form, rejecting duplicates or unknown keys.
func xaeModParseImpOpts(opts any, tname any, expmap any, alias any, onlyset any, hasonly any) any {
	if (opts == nil) {
		return []any{alias, onlyset, hasonly}
	} else {
		kw := alHead(opts)
		if (!symbolp(kw)) {
			return xaeRaise(alCat("Module error: invalid import option in import of ", tname))
		} else {
			ks := stringDowncase(alStr(kw))
			if alEqual(ks, ":as") {
				if (!(alias == nil)) {
					return xaeRaise(alCat("Module error: duplicate :as option in import of ", tname))
				} else if ((!pairp(alTail(opts))) || (!symbolp(alHead(alTail(opts))))) {
					return xaeRaise(alCat("Module error: invalid :as option in import of ", tname))
				} else {
					al := stringDowncase(alStr(alHead(alTail(opts))))
					if (!alTruthy(xaeModValidSegP(al))) {
						return xaeRaise(alCat("Module error: invalid import alias ", alStr(alHead(alTail(opts)))))
					} else {
						return xaeModParseImpOpts(alTail(alTail(opts)), tname, expmap, al, onlyset, hasonly)
					}
				}
			} else if alEqual(ks, ":only") {
				if (alTruthy(hasonly) ||
					(!pairp(alTail(opts))) ||
					(xaeProperListLenLoop(alHead(alTail(opts)), 0) < 0)) {
					return xaeRaise(alCat("Module error: invalid :only option in import of ", tname))
				} else {
					os := xaeModParseOnlyList(alHead(alTail(opts)), tname, expmap, map[any]any{})
					return xaeModParseImpOpts(alTail(alTail(opts)), tname, expmap, alias, os, true)
				}
			} else {
				return xaeRaise(alCat("Module error: unknown import option ", ks))
			}
		}
	}
}

// Binds unqualified imported names while rejecting conflicts with local defs, top-level defs, top-level macros, or other imports.
func xaeModBindUnqualKeys(keys XaeStrList, tname string, curmod any, localdefs XaeStrSet, unqual map[string]XaeStrPair, macset XaeStrSet) map[string]XaeStrPair {
	if (keys == nil) {
		return unqual
	} else {
		k := alHead(keys)
		if ((!(curmod == nil)) && alHas(localdefs, k)) {
			return xaeRaise(alCat("Module error: ambiguous import of ", k, " conflicts with local definition in ", curmod))
		} else {
			prev := unqual[k]
			nq := alCat(tname, "/", k)
			if ((curmod == nil) && alHas(localdefs, k)) {
				if alHas(macset, k) {
					xaeRaise(alCat("Module error: local definition of ", k, " conflicts with imported macro ", nq))
				} else {
					xaeRaise(alCat("Module error: top-level definition of ", k, " conflicts with imported ", nq))
				}
			}
			if ((!(prev == nil)) && (!(alEqual(alTail(prev), nq)))) {
				return xaeRaise(alCat("Module error: ambiguous unqualified import of ", k, " from ", alHead(prev), " and ", tname))
			} else {
				return xaeModBindUnqualKeys(
					alTail(keys),
					tname,
					curmod,
					localdefs,
					alPut(unqual, k, alCons(tname, nq)),
					macset,
				)
			}
		}
	}
}

// Validates an (import ...) declaration against modmap and updates unqualified bindings and alias tables.
func xaeModProcessImport(impform any, curmod any, localdefs any, unqual any, aliases any, modmap any) any {
	if ((xaeProperListLenLoop(impform, 0) < 0) ||
		(!pairp(alTail(impform))) ||
		(!symbolp(alHead(alTail(impform))))) {
		return xaeRaise("Module error: invalid import declaration")
	} else {
		tname := stringDowncase(alStr(alHead(alTail(impform))))
		if (!alTruthy(xaeModValidNameP(tname))) {
			return xaeRaise(alCat("Module error: invalid module name ", alStr(alHead(alTail(impform)))))
		} else if ((!(curmod == nil)) && alEqual(tname, curmod)) {
			return xaeRaise(alCat("Module error: module cannot import itself: ", curmod))
		} else {
			mrec := alGet(modmap, tname)
			if (mrec == nil) {
				return xaeRaise(alCat("Module error: unknown module ", tname))
			} else {
				expmap := alAt(mrec, 0)
				opts := xaeModParseImpOpts(alTail(alTail(impform)), tname, expmap, nil, map[any]any{}, nil)
				alias := alAt(opts, 0)
				onlyset := alAt(opts, 1)
				hasonly := alAt(opts, 2)
				allowed := func() any { if alTruthy(hasonly) { return onlyset }; return expmap }()
				qallowed := func() any { if (alias == nil) { return expmap }; return allowed }()
				apfx := func() any { if (alias == nil) { return tname }; return alias }()
				aprev := alGet(aliases, apfx)
				if ((!(aprev == nil)) && (!(alEqual(alAt(aprev, 0), tname)))) {
					return xaeRaise(alCat("Module error: duplicate import alias ", apfx))
				} else {
					naliases := alPut(aliases, apfx, []any{tname, qallowed, expmap})
					if (alias == nil) {
						nunqual := xaeModBindUnqualKeys(mapKeys(allowed), tname, curmod, localdefs, unqual, alAt(mrec, 4))
						return alCons(nunqual, naliases)
					} else {
						return alCons(unqual, naliases)
					}
				}
			}
		}
	}
}

// Checks whether a symbol is both exported and declared as a struct/data type by a given module.
func xaeModIsExportedTypeP(tmod string, nm string, modmap map[string][]any) bool {
	mrec := modmap[tmod]
	if (mrec == nil) {
		return nil
	} else {
		return (alHas(alAt(mrec, 0), nm) && alHas(alAt(mrec, 2), nm))
	}
}

// Checks whether an unqualified name resolves to a local or imported nullary ADT variant constructor.
func xaeModIsAdtCtorP(nm any, unqual any, env any) any {
	curmod := alAt(env, 0)
	adtset := alAt(env, 3)
	modmap := alAt(env, 6)
	if ((!(curmod == nil)) && alEq(alGet(adtset, nm), alSym("nullary"))) {
		return true
	} else {
		uhit := alGet(unqual, nm)
		if (uhit == nil) {
			return nil
		} else {
			mrec := alGet(modmap, alHead(uhit))
			if (mrec == nil) {
				return nil
			} else {
				return (alHas(alAt(mrec, 0), nm) && alEq(alGet(alAt(mrec, 3), nm), alSym("nullary")))
			}
		}
	}
}

// Qualifies a free symbol reference using lexical shadowing, alias/module lookup, and export visibility rules.
func xaeModRwSym(s any, lex any, istype any, env any) any {
	if (!symbolp(s)) {
		return s
	} else {
		nm := stringDowncase(alStr(s))
		if (alEqual(nm, "/") || alEqual(nm, "fx/") || alEqual(nm, "f64/") || alHas(lex, nm)) {
			return s
		} else {
			curmod := alAt(env, 0)
			defmap := alAt(env, 1)
			typmap := alAt(env, 2)
			unqual := alAt(env, 4)
			aliases := alAt(env, 5)
			modmap := alAt(env, 6)
			sl := xaeModLastSlash(nm, 0, -1)
			if (sl >= 0) {
				pfx := alSub(nm, 0, sl)
				mem := alSub(nm, alWrap((sl + 1)), alLen(nm))
				if ((alLen(pfx) == 0) || (alLen(mem) == 0)) {
					return xaeRaise(alCat("Module error: invalid qualified symbol ", nm))
				} else {
					ahit := alGet(aliases, pfx)
					if (ahit == nil) {
						mrec := alGet(modmap, pfx)
						if (mrec == nil) {
							return xaeRaise(alCat("Module error: undefined alias ", pfx, " in ", nm))
						} else if (!(alHas(alAt(mrec, 0), mem))) {
							return xaeRaise(alCat("Module error: symbol ", mem, " is not exported by module ", pfx))
						} else {
							return xaeRaise(alCat("Module error: module ", pfx, " is not imported for ", nm))
						}
					} else {
						tm := alAt(ahit, 0)
						if (!(alHas(alAt(ahit, 2), mem))) {
							return xaeRaise(alCat("Module error: symbol ", mem, " is not exported by module ", tm))
						} else if (!(alHas(alAt(ahit, 1), mem))) {
							return xaeRaise(alCat("Module error: symbol ", mem, " is not imported from module ", tm))
						} else {
							return alSym(alCat(tm, "/", mem))
						}
					}
				}
			} else if alTruthy(istype) {
				if ((!(curmod == nil)) && alHas(typmap, nm)) {
					return alSym(alCat(curmod, "/", nm))
				} else {
					uhit := alGet(unqual, nm)
					if ((!(uhit == nil)) && alTruthy(xaeModIsExportedTypeP(alHead(uhit), nm, modmap))) {
						return alSym(alTail(uhit))
					} else {
						return s
					}
				}
			} else if ((!(curmod == nil)) && alHas(defmap, nm)) {
				return alSym(alCat(curmod, "/", nm))
			} else {
				uhit := alGet(unqual, nm)
				if (!(uhit == nil)) {
					return alSym(alTail(uhit))
				} else {
					return s
				}
			}
		}
	}
}

// Reads the active function type-parameter set stored on slot 11 of a module rewrite env, or an empty map.
func xaeModEnvTpset(env []any) XaeStrSet {
	return alVecGetOr(env, 11, map[any]any{})
}

// Returns a copy of a module rewrite env with its active function type-parameter set replaced on slot 11.
func xaeModEnvWithTpset(env []any, tpset XaeStrSet) []any {
	return []any{
		alAt(env, 0),
		alAt(env, 1),
		alAt(env, 2),
		alAt(env, 3),
		alAt(env, 4),
		alAt(env, 5),
		alAt(env, 6),
		alAt(env, 7),
		alAt(env, 8),
		alAt(env, 9),
		alAt(env, 10),
		tpset,
		alVecGetOr(env, 12, map[any]any{}),
	}
}

// Qualifies user-defined struct/data/alias type names inside a type expression while leaving ! types, effects, and generics intact.
// A singleton type and a refinement's binder and predicates are not type references, so only a refinement's base is qualified.
func xaeModRwType(texpr any, tpset any, env any) any {
	if (texpr == nil) {
		return nil
	} else if symbolp(texpr) {
		s := alStr(texpr)
		if ((alLen(s) > 0) && ((alAt(s, 0) == 33) || (alAt(s, 0) == 38))) {
			return xaeT21aModRwQualSym(texpr, tpset, env)
		} else {
			return xaeModRwSym(texpr, tpset, true, env)
		}
	} else if alTruthy(xaeT21aNtbaseP(texpr)) {
		return []any{xaeT21aNtbaseTag, xaeModRwType(alHead(alTail(texpr)), tpset, env)}
	} else if alTruthy(xaeT12QuoteTypeP(texpr)) {
		return texpr
	} else if alTruthy(xaeT18bDynFormP(texpr)) {
		return xaeT18bModRwDynType(texpr, tpset, env)
	} else if alTruthy(xaeT15RecordFormP(texpr)) {
		return xaeT15ModRwRecord(texpr, tpset, env, map[any]any{})
	} else if (alTruthy(xaeT12RefineShapeP(texpr)) &&
		alTruthy(xaeT12ModRefineBaseP(alHead(texpr), tpset, env))) {
		return xaeT12ModRwRtype(texpr, tpset, env, map[any]any{})
	} else if (pairp(texpr) && (xaeProperListLenLoop(texpr, 0) >= 0)) {
		hd := alHead(texpr)
		args := alTail(texpr)
		if (symbolp(hd) &&
			(!(hd == nil)) &&
			alTruthy(func() any {
				hs := stringDowncase(alStr(hd))
				return (alEqual(hs, "fn") || alEqual(hs, "function"))
			}()) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			((alTail(alTail(args)) == nil) || (alTail(alTail(alTail(args))) == nil))) {
			ps := alHead(args)
			rps := func() any { if (pairp(ps) && (xaeProperListLenLoop(ps, 0) >= 0)) { return xaeModRwTypeList(ps, tpset, env, nil) }; return xaeModRwType(ps, tpset, env) }()
			rret := xaeModRwType(alHead(alTail(args)), tpset, env)
			if (alTail(alTail(args)) == nil) {
				return []any{hd, rps, rret}
			} else {
				return []any{hd, rps, rret, nth(2, args)}
			}
		} else {
			return xaeModRwTypeList(texpr, tpset, env, nil)
		}
	} else {
		return texpr
	}
}

// Maps xae-mod-rw-type across argument type expressions inside a compound type form.
func xaeModRwTypeList(xs any, tpset any, env any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaeModRwTypeList(alTail(xs), tpset, env, alCons(xaeModRwType(alHead(xs), tpset, env), acc))
	}
}

// Rewrites pattern constructor heads/nullary ADT variants to qualified names while collecting pattern-bound variables
// (a bare top-level else clause head binds nothing; an else nested in a pattern is a variable, like the compiler).
func xaeModPatEval(pat any, headp any, env any, pvars any) any {
	if (symbolp(pat) && (!(pat == nil)) && alEqual(stringDowncase(alStr(pat)), "else")) {
		return alCons(pat, pvars)
	} else {
		return xaeModSubpatEval(pat, headp, env, pvars, pvars)
	}
}

// Rewrites one (sub-)pattern for xae-mod-pat-eval, collecting every bound variable (else included) while keeping enclosing `base-lex` for record defaults.
func xaeModSubpatEval(pat any, headp any, env any, pvars any, baseLex any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat)) {
		return alCons(pat, pvars)
	} else if symbolp(pat) {
		sn := stringDowncase(alStr(pat))
		if (alEqual(sn, "_") || alEqual(sn, "nil") || alEqual(sn, "t")) {
			return alCons(pat, pvars)
		} else if alTruthy(headp) {
			return alCons(xaeModRwSym(pat, map[any]any{}, nil, env), pvars)
		} else if ((xaeModLastSlash(sn, 0, -1) >= 0) || alTruthy(xaeModIsAdtCtorP(sn, alAt(env, 4), env))) {
			return alCons(xaeModRwSym(pat, map[any]any{}, nil, env), pvars)
		} else {
			return alCons(pat, alPut(pvars, sn, true))
		}
	} else if (!pairp(pat)) {
		return alCons(pat, pvars)
	} else {
		hd := alHead(pat)
		if (!symbolp(hd)) {
			return alCons(pat, pvars)
		} else {
			hn := stringDowncase(alStr(hd))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return alCons(pat, pvars)
			} else if (!alTruthy(xaeProperListP(alTail(pat)))) {
				return xaeRaise(func() any { if alEqual(hn, "or") { return "match: invalid or pattern" }; return "match: invalid pattern list" }())
			} else if (alEqual(hn, ":") && pairp(alTail(pat)) && pairp(alTail(alTail(pat)))) {
				r1 := xaeModSubpatEval(alHead(alTail(pat)), nil, env, pvars, baseLex)
				nt := xaeModRwType(nth(2, pat), xaeModEnvTpset(env), env)
				return alCons(alCons(hd, alCons(alHead(r1), alCons(nt, alTail(alTail(alTail(pat)))))), alTail(r1))
			} else if alEqual(hn, "record") {
				res := xaeT18ModRwRecPat(alTail(pat), baseLex, env, pvars, nil)
				return alCons(alCons(hd, alHead(res)), alTail(res))
			} else {
				nhd := func() any { if (alEqual(hn, "cons") || alEqual(hn, "vec") || alEqual(hn, "list") || alEqual(hn, "or")) { return hd }; return xaeModRwSym(hd, map[any]any{}, nil, env) }()
				res := xaeModPatList(alTail(pat), env, pvars, baseLex, nil)
				return alCons(alCons(nhd, alHead(res)), alTail(res))
			}
		}
	}
}

// Rewrites a list of sub-patterns left-to-right, threading accumulated pattern variable bindings.
func xaeModPatList(xs any, env any, pvars any, baseLex any, acc any) any {
	if (xs == nil) {
		return alCons(reverse(acc), pvars)
	} else {
		r1 := xaeModSubpatEval(alHead(xs), nil, env, pvars, baseLex)
		return xaeModPatList(alTail(xs), env, alTail(r1), baseLex, alCons(alHead(r1), acc))
	}
}

// Adds parameter or binding variable names (bare or typed pairs) into a lexical shadowing map.
func xaeModAddSymsLex(xs []any, lex XaeStrSet) XaeStrSet {
	if (xs == nil) {
		return lex
	} else {
		x := alHead(xs)
		s := func() any { if pairp(x) { return alHead(x) }; return x }()
		nlex := func() any { if symbolp(s) { return alPut(lex, stringDowncase(alStr(s)), true) }; return lex }()
		return xaeModAddSymsLex(alTail(xs), nlex)
	}
}

// Rewrites the optional type annotation on a let/let* binding LHS without renaming the bound variable; a malformed typed
// binder (no type, extra elements, or a dotted tail) keeps its shape so the binder validation still rejects it. The
// binder's own name is in scope for its spec, as in its check (`xae-eval-let-bnds-d`): left out, `(let (((lim (i64 p
// (= p lim))) x)) ...)` beside a module helper `lim` read the helper `m/lim`. Mirrors the compiler's `xa-mod-rw-bnd-pair`.
func xaeModRwBndPair(b any, lex any, env any) any {
	if pairp(b) {
		lhs := alHead(b)
		if (pairp(lhs) && pairp(alTail(lhs))) {
			slex := func() any { if (symbolp(alHead(lhs)) && (!(alHead(lhs) == nil))) { return alPut(lex, stringDowncase(alStr(alHead(lhs))), true) }; return lex }()
			return alCons(alHead(lhs), alCons(xaeModRwTypeLex(alHead(alTail(lhs)), xaeModEnvTpset(env), env, slex), alTail(alTail(lhs))))
		} else {
			return lhs
		}
	} else {
		return b
	}
}

// Extracts the variable symbols from a reversed list of rewritten let binding pairs.
func xaeModRwBndNames(rbnds any, acc any) any {
	if (rbnds == nil) {
		return reverse(acc)
	} else {
		lhs := alHead(alHead(rbnds))
		s := func() any { if pairp(lhs) { return alHead(lhs) }; return lhs }()
		return xaeModRwBndNames(alTail(rbnds), alCons(s, acc))
	}
}

// Rewrites let/par-let/let* binding initializers and returns rewritten bindings plus the extended lexical map.
func xaeModRwLetBnds(bnds any, lex any, baselex any, isstar any, env any, acc any) any {
	if (bnds == nil) {
		rbnds := reverse(acc)
		return alCons(rbnds, func() any { if alTruthy(isstar) { return lex }; return xaeModAddSymsLex(xaeModRwBndNames(rbnds, nil), baselex) }())
	} else {
		b := alHead(bnds)
		nlhs := xaeModRwBndPair(b, lex, env)
		nrhs := xaeModRwExpr(alHead(alTail(b)), lex, env)
		vname := stringDowncase(alStr(func() any { if pairp(nlhs) { return alHead(nlhs) }; return nlhs }()))
		nlex := func() any { if alTruthy(isstar) { return alPut(lex, vname, true) }; return lex }()
		return xaeModRwLetBnds(alTail(bnds), nlex, baselex, isstar, env, alCons([]any{nlhs, nrhs}, acc))
	}
}

// Rewrites test and body expressions across every clause of a cond form.
func xaeModRwCondCls(cls any, lex any, env any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else {
		return xaeModRwCondCls(alTail(cls), lex, env, alCons(xaeModRwExprs(alHead(cls), lex, env), acc))
	}
}

// Rewrites case clause bodies while leaving literal datum keys untouched.
func xaeModRwCaseCls(cls any, lex any, env any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else {
		cl := alHead(cls)
		return xaeModRwCaseCls(
			alTail(cls),
			lex,
			env,
			alCons(alCons(alHead(cl), xaeModRwExprs(alTail(cl), lex, env)), acc),
		)
	}
}

// Rewrites match and recv-match clauses (including :after timeouts) with per-arm pattern-bound lexical scopes.
func xaeModRwMatchCls(cls any, isrecv any, lex any, env any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else {
		cl := alHead(cls)
		if (alTruthy(isrecv) &&
			pairp(alHead(cl)) &&
			symbolp(alHead(alHead(cl))) &&
			alEqual(stringDowncase(alStr(alHead(alHead(cl)))), ":after")) {
			a0 := alHead(cl)
			nt := xaeModRwExpr(alHead(alTail(a0)), lex, env)
			nb := xaeModRwExprs(alTail(cl), lex, env)
			return xaeModRwMatchCls(
				alTail(cls),
				isrecv,
				lex,
				env,
				alCons(alCons([]any{alSym(":after"), nt}, nb), acc),
			)
		} else {
			pr := xaeModPatEval(alHead(cl), nil, env, lex)
			npat := alHead(pr)
			clex := alTail(pr)
			nb := xaeModRwExprs(alTail(cl), clex, env)
			return xaeModRwMatchCls(alTail(cls), isrecv, lex, env, alCons(alCons(npat, nb), acc))
		}
	}
}

// Extends lexical scope with function parameter names and rewrites parameter type/refinement expressions (a bare-symbol
// or dotted parameter list adds no names and keeps its tail, so the post-expansion validation rejects it like the compiler).
func xaeModRwParams(ps any, lex any, env any) any {
	nlex := func() any { if alTruthy(xaeProperListP(ps)) { return xaeModAddSymsLex(xaeModParamsBinders(ps, nil), lex) }; return lex }()
	return alCons(xaeModRwParamsLoop(ps, nlex, env, nil), nlex)
}

// Drops the &rest marker from a parameter list so only real binders (the typed rest binder included) shadow module names.
func xaeModParamsBinders(ps []any, acc []any) []any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else if alTruthy(xaeRestMarkerP(alHead(ps))) {
		return xaeModParamsBinders(alTail(ps), acc)
	} else {
		return xaeModParamsBinders(alTail(ps), alCons(alHead(ps), acc))
	}
}

// Rewrites parameter type annotations and optional refinement predicates for each parameter entry, keeping a
// bare-symbol or dotted tail verbatim.
func xaeModRwParamsLoop(ps any, lex any, env any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if (!pairp(ps)) {
		return xaeRevOnto(acc, ps)
	} else {
		return xaeModRwParamsLoop(alTail(ps), lex, env, alCons(xaeModRwParamSpec(alHead(ps), lex, env), acc))
	}
}

// Rewrites one `(x T [pred])` parameter's type and refinement predicate, keeping any other shape verbatim (`(x)`,
// `(x . T)`, extra elements, a dotted tail), like the compiler's xa-mod-rw-param-spec, so validation still rejects it.
func xaeModRwParamSpec(p any, lex any, env any) any {
	if (pairp(p) && pairp(alTail(p))) {
		nt := xaeModRwTypeLex(alHead(alTail(p)), xaeModEnvTpset(env), env, lex)
		tl := alTail(alTail(p))
		if pairp(tl) {
			return alCons(alHead(p), alCons(nt, alCons(xaeModRwExpr(alHead(tl), lex, env), alTail(tl))))
		} else {
			return alCons(alHead(p), alCons(nt, tl))
		}
	} else {
		return p
	}
}

