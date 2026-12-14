// [Alien pure view (go) | 91 fns, 0 structs | 0 effectful]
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
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }

// Classifies a value into one of the six vector families (excluding raw structs and nan-maps), or nil.
// local
func xaeT21VecxFam(v any) *AlSym {
	if alTruthy(xaePlainVecP(v)) {
		return alSym("vec")
	} else if i64Vecp(v) {
		return alSym("i64")
	} else if f64Vecp(v) {
		return alSym("f64")
	} else if f32Vecp(v) {
		return alSym("f32")
	} else if i32Vecp(v) {
		return alSym("i32")
	} else if u8Vecp(v) {
		return alSym("u8")
	} else {
		return nil
	}
}

// Returns the element count of a classified vector value.
// local
func xaeT21VecxLen(fam AlSym, v any) int64 {
	__xar_case_k := fam
	switch __xar_case_k {
	case alSym("vec"):
		return alLen(v)
	case alSym("i64"):
		return alLen(v)
	case alSym("f64"):
		return alLen(v)
	case alSym("f32"):
		return alLen(v)
	case alSym("i32"):
		return alLen(v)
	default:
		return alLen(v)
	}
}

// Returns the runtime maximum element count enforced for a vector family.
// local
func xaeT21VecxMax(fam AlSym) int64 {
	__xar_case_k := fam
	switch __xar_case_k {
	case alSym("vec"), alSym("i64"), alSym("f64"):
		return 33554432
	case alSym("f32"), alSym("i32"):
		return 134217724
	default:
		return 268435456
	}
}

// Tail-recursively copies `cnt` boxed vector slots from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !vec, -> !vec
func xaeT21CopyVec(dst []any, src []any, sOff int64, dOff int64, cnt int64) []any {
	if (cnt <= 0) {
		return dst
	} else {
		return xaeT21CopyVec(
			vecSet(dst, dOff, alVecRef(src, sOff)),
			src,
			alWrap((sOff + 1)),
			alWrap((dOff + 1)),
			alWrap((cnt - 1)),
		)
	}
}

// Tail-recursively copies `cnt` i64-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !i64-vec, -> !i64-vec
func xaeT21CopyI64(dst []int64, src []int64, sOff int64, dOff int64, cnt int64) []int64 {
	if (cnt <= 0) {
		return dst
	} else {
		return xaeT21CopyI64(
			i64VecSet(dst, dOff, alVecRef(src, sOff)),
			src,
			alWrap((sOff + 1)),
			alWrap((dOff + 1)),
			alWrap((cnt - 1)),
		)
	}
}

// Tail-recursively copies `cnt` f64-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !f64-vec, -> !f64-vec
func xaeT21CopyF64(dst []float64, src []float64, sOff int64, dOff int64, cnt int64) []float64 {
	if (cnt <= 0) {
		return dst
	} else {
		return xaeT21CopyF64(
			f64VecSet(dst, dOff, alVecRef(src, sOff)),
			src,
			alWrap((sOff + 1)),
			alWrap((dOff + 1)),
			alWrap((cnt - 1)),
		)
	}
}

// Tail-recursively copies `cnt` f32-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !f32-vec, -> !f32-vec
func xaeT21CopyF32(dst []float32, src []float32, sOff int64, dOff int64, cnt int64) []float32 {
	if (cnt <= 0) {
		return dst
	} else {
		return xaeT21CopyF32(
			f32VecSet(dst, dOff, alVecRef(src, sOff)),
			src,
			alWrap((sOff + 1)),
			alWrap((dOff + 1)),
			alWrap((cnt - 1)),
		)
	}
}

// Tail-recursively copies `cnt` i32-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !i32-vec, -> !i32-vec
func xaeT21CopyI32(dst []int32, src []int32, sOff int64, dOff int64, cnt int64) []int32 {
	if (cnt <= 0) {
		return dst
	} else {
		return xaeT21CopyI32(
			i32VecSet(dst, dOff, alVecRef(src, sOff)),
			src,
			alWrap((sOff + 1)),
			alWrap((dOff + 1)),
			alWrap((cnt - 1)),
		)
	}
}

// Tail-recursively copies `cnt` u8-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
// local
// !unique: dst: !u8-vec, -> !u8-vec
func xaeT21CopyU8(dst []uint8, src []uint8, sOff int64, dOff int64, cnt int64) []uint8 {
	if (cnt <= 0) {
		return dst
	} else {
		return xaeT21CopyU8(
			u8VecSet(dst, dOff, alVecRef(src, sOff)),
			src,
			alWrap((sOff + 1)),
			alWrap((dOff + 1)),
			alWrap((cnt - 1)),
		)
	}
}

// Allocates a fresh vector of `fam` containing `a[0..na)` followed by `b[0..nb)`.
// local
func xaeT21AppendFam(fam AlSym, a any, b any, na int64, nb int64) any {
	tot := alWrap((na + nb))
	__xar_case_k := fam
	switch __xar_case_k {
	case alSym("vec"):
		return xaeT21CopyVec(xaeT21CopyVec(vecMake(tot, nil), a, 0, 0, na), b, 0, na, nb)
	case alSym("i64"):
		return xaeT21CopyI64(xaeT21CopyI64(i64VecMake(tot, 0), a, 0, 0, na), b, 0, na, nb)
	case alSym("f64"):
		return xaeT21CopyF64(xaeT21CopyF64(f64VecMake(tot, 0.0), a, 0, 0, na), b, 0, na, nb)
	case alSym("f32"):
		return xaeT21CopyF32(xaeT21CopyF32(f32VecMake(tot, 0.0), a, 0, 0, na), b, 0, na, nb)
	case alSym("i32"):
		return xaeT21CopyI32(xaeT21CopyI32(i32VecMake(tot, 0), a, 0, 0, na), b, 0, na, nb)
	default:
		return xaeT21CopyU8(xaeT21CopyU8(u8VecMake(tot, 0), a, 0, 0, na), b, 0, na, nb)
	}
}

// Allocates a fresh vector of `fam` containing `v[0..n)` followed by validated element `x`.
// local
func xaeT21PushFam(fam AlSym, v any, n int64, x any) any {
	tot := alWrap((n + 1))
	__xar_case_k := fam
	switch __xar_case_k {
	case alSym("vec"):
		return vecSet(xaeT21CopyVec(vecMake(tot, nil), v, 0, 0, n), n, x)
	case alSym("i64"):
		return i64VecSet(xaeT21CopyI64(i64VecMake(tot, 0), v, 0, 0, n), n, x)
	case alSym("f64"):
		return f64VecSet(xaeT21CopyF64(f64VecMake(tot, 0.0), v, 0, 0, n), n, x)
	case alSym("f32"):
		return f32VecSet(xaeT21CopyF32(f32VecMake(tot, 0.0), v, 0, 0, n), n, x)
	case alSym("i32"):
		return i32VecSet(xaeT21CopyI32(i32VecMake(tot, 0), v, 0, 0, n), n, x)
	default:
		return u8VecSet(xaeT21CopyU8(u8VecMake(tot, 0), v, 0, 0, n), n, x)
	}
}

// Allocates a fresh vector of `fam` containing `v[lo..lo+cnt)`.
// local
func xaeT21SubFam(fam AlSym, v any, lo int64, cnt int64) any {
	__xar_case_k := fam
	switch __xar_case_k {
	case alSym("vec"):
		return xaeT21CopyVec(vecMake(cnt, nil), v, lo, 0, cnt)
	case alSym("i64"):
		return xaeT21CopyI64(i64VecMake(cnt, 0), v, lo, 0, cnt)
	case alSym("f64"):
		return xaeT21CopyF64(f64VecMake(cnt, 0.0), v, lo, 0, cnt)
	case alSym("f32"):
		return xaeT21CopyF32(f32VecMake(cnt, 0.0), v, lo, 0, cnt)
	case alSym("i32"):
		return xaeT21CopyI32(i32VecMake(cnt, 0), v, lo, 0, cnt)
	default:
		return xaeT21CopyU8(u8VecMake(cnt, 0), v, lo, 0, cnt)
	}
}

// Validates an element for `vec-push` with exact compiled `<k>-set` error wording and signed 64-bit i64 lanes.
// local
func xaeT21ChkElem(fam AlSym, x any) any {
	__xar_case_k := fam
	switch __xar_case_k {
	case alSym("vec"):
		return x
	case alSym("i64"):
		if alTruthy(xaeFix64p(x)) {
			return x
		} else {
			return xaeRaise("Expected integer")
		}
	case alSym("f64"):
		if (f64p(x) || numberp(x)) {
			return x
		} else {
			return xaeRaise(alCat("expected an f64 value, got ", xaeTypeName(x)))
		}
	case alSym("f32"):
		if (f64p(x) || numberp(x)) {
			return x
		} else {
			return xaeRaise("Expected integer")
		}
	case alSym("i32"):
		if ((!numberp(x)) || f64p(x)) {
			return xaeRaise("Expected integer")
		} else if ((x < -2147483648) || (x > 2147483647)) {
			return xaeRaise("i32 element out of range (expected -2147483648..2147483647)")
		} else {
			return x
		}
	default:
		if ((!numberp(x)) || f64p(x)) {
			return xaeRaise("Expected integer")
		} else if ((x < 0) || (x > 255)) {
			return xaeRaise("u8 element out of range (expected 0..255)")
		} else {
			return x
		}
	}
}

// Requires a 61-bit fixnum index for slicing forms, raising Runtime type error (precedence level 2) otherwise.
// local
func xaeT21ReqFx(v any) int64 {
	if (numberp(v) && (!f64p(v)) && alTruthy(xaeFix61p(v))) {
		return v
	} else {
		return xaeRaise("Runtime type error")
	}
}

// Builtin handler for `vec-append`: checks arg0 kind, arg1 matching family, and family size cap before copying.
// local
func xaeBVecAppend(args any) any {
	xaeArity2(args, "vec-append")
	a := alHead(args)
	b := alHead(alTail(args))
	fa := xaeT21VecxFam(a)
	if (fa == nil) {
		return xaeRaise("Runtime type error")
	} else {
		fb := xaeT21VecxFam(b)
		if (!(alEq(fa, fb))) {
			return xaeRaise("Runtime type error")
		} else {
			na := xaeT21VecxLen(fa, a)
			nb := xaeT21VecxLen(fa, b)
			if ((na + nb) > xaeT21VecxMax(fa)) {
				return xaeRaise("Index out of bounds")
			} else {
				return xaeT21AppendFam(fa, a, b, na, nb)
			}
		}
	}
}

// Builtin handler for `vec-push`: checks arg0 kind, element conversion, and family size cap before copying.
// local
func xaeBVecPush(args any) any {
	xaeArity2(args, "vec-push")
	v := alHead(args)
	fam := xaeT21VecxFam(v)
	if (fam == nil) {
		return xaeRaise("Runtime type error")
	} else {
		x := xaeT21ChkElem(fam, alHead(alTail(args)))
		n := xaeT21VecxLen(fam, v)
		if ((n + 1) > xaeT21VecxMax(fam)) {
			return xaeRaise("Index out of bounds")
		} else {
			return xaeT21PushFam(fam, v, n, x)
		}
	}
}

// Builtin handler for `vec-sub`: checks arg0 kind, fixnum lo/hi, and 0 <= lo <= hi <= len before copying.
// local
func xaeBVecSub(args any) any {
	xaeArity3(args, "vec-sub")
	v := alHead(args)
	fam := xaeT21VecxFam(v)
	if (fam == nil) {
		return xaeRaise("Runtime type error")
	} else {
		lo := xaeT21ReqFx(alHead(alTail(args)))
		hi := xaeT21ReqFx(nth(2, args))
		n := xaeT21VecxLen(fam, v)
		if ((lo < 0) || (hi < lo) || (hi > n)) {
			return xaeRaise("Index out of bounds")
		} else {
			return xaeT21SubFam(fam, v, lo, alWrap((hi - lo)))
		}
	}
}

// Builtin handler for `vec-take` and `vec-drop`: checks arg0 kind, fixnum k, and 0 <= k <= len before slicing.
// local
func xaeBVecTakeDrop(isTake bool, bname string, args any) any {
	xaeArity2(args, bname)
	v := alHead(args)
	fam := xaeT21VecxFam(v)
	if (fam == nil) {
		return xaeRaise("Runtime type error")
	} else {
		k := xaeT21ReqFx(alHead(alTail(args)))
		n := xaeT21VecxLen(fam, v)
		if ((k < 0) || (k > n)) {
			return xaeRaise("Index out of bounds")
		} else {
			return xaeT21SubFam(
				fam,
				v,
				func() any { if alTruthy(isTake) { return 0 }; return k }(),
				func() any { if alTruthy(isTake) { return k }; return alWrap((n - k)) }(),
			)
		}
	}
}

// Builtin handler for `vec-tail`: checks arg0 kind and 1 <= len before returning slice [1, len).
// local
func xaeBVecTail(args any) any {
	v := xaeArity1(args, "vec-tail")
	fam := xaeT21VecxFam(v)
	if (fam == nil) {
		return xaeRaise("Runtime type error")
	} else {
		n := xaeT21VecxLen(fam, v)
		if (n < 1) {
			return xaeRaise("Index out of bounds")
		} else {
			return xaeT21SubFam(fam, v, 1, alWrap((n - 1)))
		}
	}
}

// Registers the six Wave-T21 Pillar C vector builtins in the global evaluator binding map.
func xaeT21RegBuiltins(m XaeSymMap) XaeSymMap {
	return xaeRegBuiltins(
		m,
		[]any{
			alSym("vec-append"),
			alSym("vec-push"),
			alSym("vec-sub"),
			alSym("vec-take"),
			alSym("vec-drop"),
			alSym("vec-tail"),
		},
	)
}

// Dispatches the six Wave-T21 Pillar C vector builtins from `xae-dispatch-pure-tail`.
func xaeT21Dispatch(bname any, argVals any, genv any) any {
	__xar_case_k := bname
	switch __xar_case_k {
	case alSym("vec-append"):
		return xaeBVecAppend(argVals)
	case alSym("vec-push"):
		return xaeBVecPush(argVals)
	case alSym("vec-sub"):
		return xaeBVecSub(argVals)
	case alSym("vec-take"):
		return xaeBVecTakeDrop(true, "vec-take", argVals)
	case alSym("vec-drop"):
		return xaeBVecTakeDrop(nil, "vec-drop", argVals)
	default:
		return xaeBVecTail(argVals)
	}
}

// Recognizes a canonical compound linear length slot `("lin" c0 ((v1 . c1) ...))`.
func xaeT21VlinP(x any) bool {
	return (pairp(x) && alEqual(alHead(x), "lin"))
}

// Recognizes a reader/normalizer float literal (`4.0` or `(quote 4.0)` after `xae-norm-f64-lits`).
func xaeT21F64LitP(x any) bool {
	return (f64p(x) ||
		(pairp(x) &&
			alEq(alHead(x), alSym("quote")) &&
			pairp(alTail(x)) &&
			(alTail(alTail(x)) == nil) &&
			f64p(alHead(alTail(x)))))
}

// Tests whether `x` is an integer literal (fixnum or BigInt, not float).
// local
func xaeT21IntLitP(x any) bool {
	return (numberp(x) && (!f64p(x)))
}

// Checks whether integer `x` lies within the signed bound `[-lim, lim]`.
// local
func xaeT21InBoundP(x any, lim int64) bool {
	return (alTruthy(xaeT21IntLitP(x)) && (x >= (0 - lim)) && (x <= lim))
}

// Compares two strings lexicographically by byte value, returning -1, 0, or 1.
// local
func xaeT21StrCmpLoop(a string, b string, i int64, na int64, nb int64) int64 {
	if ((i >= na) && (i >= nb)) {
		return 0
	} else if (i >= na) {
		return -1
	} else if (i >= nb) {
		return 1
	} else {
		ca := alAt(a, i)
		cb := alAt(b, i)
		if (ca < cb) {
			return -1
		} else if (ca > cb) {
			return 1
		} else {
			return xaeT21StrCmpLoop(a, b, alWrap((i + 1)), na, nb)
		}
	}
}

// Lexicographic string comparator for sorting canonical linear length variables by lowercase name.
// local
func xaeT21StrCmp(a string, b string) int64 {
	return xaeT21StrCmpLoop(a, b, 0, alLen(a), alLen(b))
}

// Expands a canonical slot (integer, variable string, or `("lin" c ts)`) into `(c ts)`.
// local
func xaeT21Parts(x any) any {
	if alTruthy(xaeT21VlinP(x)) {
		return alTail(x)
	} else if alTruthy(xaeT21IntLitP(x)) {
		return []any{x, nil}
	} else if stringp(x) {
		return []any{0, []any{alCons(x, 1)}}
	} else {
		return nil
	}
}

// Inserts signed term `(v . c)` into sorted alist `ts`, merging equal keys and dropping zero terms.
// local
func xaeT21Insert(v string, c int64, ts any, acc any) any {
	if (c == 0) {
		return alCons(true, append(reverse(acc), ts))
	} else if (ts == nil) {
		return alCons(true, reverse(alCons(alCons(v, c), acc)))
	} else {
		e := alHead(ts)
		cmp := xaeT21StrCmp(v, alHead(e))
		if (cmp < 0) {
			return alCons(true, append(reverse(alCons(alCons(v, c), acc)), ts))
		} else if (cmp > 0) {
			return xaeT21Insert(v, c, alTail(ts), alCons(e, acc))
		} else {
			n := (c + alTail(e))
			if (!(alTruthy(xaeT21InBoundP(n, 1073741824)))) {
				return nil
			} else if (n == 0) {
				return alCons(true, append(reverse(acc), alTail(ts)))
			} else {
				return alCons(true, append(reverse(alCons(alCons(v, n), acc)), alTail(ts)))
			}
		}
	}
}

// Merges all `(v . c)` terms in `xs` into sorted alist `ts`, returning nil on intermediate overflow.
// local
func xaeT21InsertAll(xs any, ts any) any {
	if (xs == nil) {
		return alCons(true, ts)
	} else {
		it := alHead(xs)
		c := alTail(it)
		r := func() any { if alTruthy(xaeT21InBoundP(c, 1073741824)) { return xaeT21Insert(alHead(it), c, ts, nil) }; return nil }()
		if (r == nil) {
			return nil
		} else {
			return xaeT21InsertAll(alTail(xs), alTail(r))
		}
	}
}

// Checks that every term coefficient in `ts` stays within `[-lim, lim]`.
// local
func xaeT21CoeffsInBoundP(ts any, lim int64) bool {
	if (ts == nil) {
		return true
	} else if alTruthy(xaeT21InBoundP(alTail(alHead(ts)), lim)) {
		return xaeT21CoeffsInBoundP(alTail(ts), lim)
	} else {
		return nil
	}
}

// Collapses a canonical `(c ts)` pair to an integer or atomic variable string when possible.
// local
func xaeT21Collapse(c any, ts any) any {
	if (ts == nil) {
		return c
	} else if ((c == 0) && (alTail(ts) == nil) && (alTail(alHead(ts)) == 1)) {
		return alHead(alHead(ts))
	} else {
		return []any{"lin", c, ts}
	}
}

// Scales every coefficient in work term list `ts` by `k` under the 2^30 intermediate limit.
// local
func xaeT21ScaleTerms(ts any, k any, acc any) any {
	if (ts == nil) {
		return alCons(true, reverse(acc))
	} else {
		n := (k * alTail(alHead(ts)))
		if alTruthy(xaeT21InBoundP(n, 1073741824)) {
			return xaeT21ScaleTerms(
				alTail(ts),
				k,
				func() any { if (n == 0) { return acc }; return alCons(alCons(alHead(alHead(ts)), n), acc) }(),
			)
		} else {
			return nil
		}
	}
}

// Adds two bounded work forms `(c ts)` under the 2^30 intermediate limit and 16-term cap.
// local
func xaeT21WorkAdd(a any, b any) any {
	if (alTruthy(a) && alTruthy(b)) {
		c := (alHead(a) + alHead(b))
		r := xaeT21InsertAll(alHead(alTail(b)), alHead(alTail(a)))
		if (alTruthy(r) &&
			alTruthy(xaeT21InBoundP(c, 1073741824)) &&
			(xaeProperListLenLoop(alTail(r), 0) <= 16)) {
			return []any{c, alTail(r)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Scales a bounded work form `(c ts)` by `k` under the 2^30 intermediate limit.
// local
func xaeT21WorkScale(a any, k any) any {
	if (alTruthy(a) && alTruthy(xaeT21InBoundP(k, 1073741824))) {
		c := (alHead(a) * k)
		r := xaeT21ScaleTerms(alHead(alTail(a)), k, nil)
		if (alTruthy(r) && alTruthy(xaeT21InBoundP(c, 1073741824))) {
			return []any{c, alTail(r)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Finalizes a work form into a canonical slot only when constant and coefficients lie within [-1048576, 1048576].
// local
func xaeT21WorkSlot(w any) any {
	if (alTruthy(w) &&
		alTruthy(xaeT21InBoundP(alHead(w), 1048576)) &&
		alTruthy(xaeT21CoeffsInBoundP(alHead(alTail(w)), 1048576))) {
		return xaeT21Collapse(alHead(w), alHead(alTail(w)))
	} else {
		return nil
	}
}

// Raises C7 when a declared length expression exceeds parse, variable, or canonicalization budgets.
// local
func xaeT21BudgetError(expr any) any {
	return xaeRaise(alCat("Type error: length ", xaeFormatSexp(expr), " exceeds the length budget"))
}

// Raises C1 when a declared length literal or folded constant is negative.
// local
func xaeT21NegativeError(n any) any {
	return xaeRaise(alCat("Type error: length ", alStr(n), " is negative"))
}

// Pushes operand nodes onto the bounded parser scan worklist with incremented depth.
// local
func xaeT21PushNodes(xs any, depth int64, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaeT21PushNodes(alTail(xs), depth, alCons(alCons(alHead(xs), depth), acc))
	}
}

// Scans a length expression for the 32-node, depth-8, and 8-distinct-variable budgets, collecting all source names.
// local
func xaeT21Scan(pending any, count int64, names any, expr any, signed bool) any {
	if (pending == nil) {
		ks := mapKeys(names)
		if (xaeProperListLenLoop(ks, 0) > 8) {
			return xaeT21BudgetError(expr)
		} else {
			return ks
		}
	} else if ((count >= 32) || (alTail(alHead(pending)) > 8)) {
		return xaeT21BudgetError(expr)
	} else {
		node := alHead(alHead(pending))
		depth := alTail(alHead(pending))
		rem := alTail(pending)
		nm := func() any { if alTruthy(xaeT12LenSymP(node)) { return stringDowncase(alStr(node)) }; return nil }()
		if alTruthy(xaeT21F64LitP(node)) {
			return xaeT21BudgetError(expr)
		} else if (pairp(node) && alTruthy(xaeCaseProperP(node))) {
			return xaeT21Scan(
				xaeT21PushNodes(alTail(node), alWrap((depth + 1)), rem),
				alWrap((count + 1)),
				names,
				expr,
				signed,
			)
		} else if (alTruthy(xaeT21IntLitP(node)) && (!alTruthy(signed)) && (node < 0)) {
			return xaeT21NegativeError(node)
		} else {
			return xaeT21Scan(
				rem,
				alWrap((count + 1)),
				func() any { if (nm == nil) { return names }; return alPut(names, nm, true) }(),
				expr,
				signed,
			)
		}
	}
}

// Reduces a variadic `+` sum of length subexpressions into a bounded work form.
// local
func xaeT21ParseSum(xs any, w any, expr any, signed bool) any {
	if ((xs == nil) || (w == nil)) {
		return w
	} else {
		return xaeT21ParseSum(
			alTail(xs),
			xaeT21WorkAdd(w, xaeT21ParseWork(alHead(xs), expr, signed)),
			expr,
			signed,
		)
	}
}

// Normalizes one compound length operator (`+`, `-`, `*`), raising exact C2/C7/C8 diagnostics on invalid forms.
// local
func xaeT21ParseOp(x any, expr any, signed bool) any {
	op := func() any { if (symbolp(alHead(x)) && (!(alHead(x) == nil))) { return stringDowncase(alStr(alHead(x))) }; return xaeFormatSexp(alHead(x)) }()
	xs := alTail(x)
	n := xaeProperListLenLoop(xs, 0)
	if alEqual(op, "+") {
		if ((n >= 2) && (n <= 8)) {
			return xaeT21ParseSum(xs, []any{0, nil}, expr, signed)
		} else {
			return xaeT21BudgetError(expr)
		}
	} else if alEqual(op, "-") {
		if (n == 2) {
			return xaeT21WorkAdd(
				xaeT21ParseWork(alHead(xs), expr, signed),
				xaeT21WorkScale(xaeT21ParseWork(alHead(alTail(xs)), expr, signed), -1),
			)
		} else {
			return xaeT21BudgetError(expr)
		}
	} else if alEqual(op, "*") {
		if (!(n == 2)) {
			return xaeT21BudgetError(expr)
		} else if alTruthy(xaeT21InBoundP(alHead(xs), 1048576)) {
			return xaeT21WorkScale(xaeT21ParseWork(alHead(alTail(xs)), expr, signed), alHead(xs))
		} else if alTruthy(xaeT21InBoundP(alHead(alTail(xs)), 1048576)) {
			return xaeT21WorkScale(xaeT21ParseWork(alHead(xs), expr, signed), alHead(alTail(xs)))
		} else if (alTruthy(xaeT21IntLitP(alHead(xs))) || alTruthy(xaeT21IntLitP(alHead(alTail(xs))))) {
			return xaeT21BudgetError(expr)
		} else {
			return xaeRaise(alCat("Type error: nonlinear length ", xaeFormatSexp(x), ": a length may multiply a variable only by a non-negative integer literal"))
		}
	} else {
		return xaeRaise(alCat("Type error: ", op, " is not a length operator; lengths use +, - and * by an integer literal"))
	}
}

// Parses a length subexpression into a bounded work form `(c ts)`.
// local
func xaeT21ParseWork(x any, expr any, signed bool) any {
	nm := func() any { if alTruthy(xaeT12LenSymP(x)) { return stringDowncase(alStr(x)) }; return nil }()
	if alTruthy(xaeT21F64LitP(x)) {
		return xaeT21BudgetError(expr)
	} else if alTruthy(xaeT21InBoundP(x, 1048576)) {
		return []any{x, nil}
	} else if alTruthy(xaeT21IntLitP(x)) {
		return xaeT21BudgetError(expr)
	} else if (!(nm == nil)) {
		return []any{0, []any{alCons(nm, 1)}}
	} else if (pairp(x) && alTruthy(xaeCaseProperP(x))) {
		return xaeT21ParseOp(x, expr, signed)
	} else {
		return xaeRaise(alCat("Type error: ", xaeFormatSexp(x), " is not a length operator; lengths use +, - and * by an integer literal"))
	}
}

// Parses and canonicalizes a length expression, returning `(slot source-names)` or raising exact C1/C2/C7/C8.
func xaeT21ParseData(expr any, signed bool) any {
	names := xaeT21Scan([]any{alCons(expr, 1)}, 0, map[any]any{}, expr, signed)
	slot := xaeT21WorkSlot(xaeT21ParseWork(expr, expr, signed))
	if (slot == nil) {
		return xaeT21BudgetError(expr)
	} else if ((!alTruthy(signed)) && alTruthy(xaeT21IntLitP(slot)) && (slot < 0)) {
		return xaeT21NegativeError(slot)
	} else {
		return []any{slot, names}
	}
}

// Non-raising shape check recognizing compound linear length expressions (`+`, `-`, `*`) for type disambiguation.
func xaeT21LenShapeP(x any) bool {
	return (pairp(x) &&
		alTruthy(xaeCaseProperP(x)) &&
		symbolp(alHead(x)) &&
		(!(alHead(x) == nil)) &&
		alTruthy(func() any {
			op := stringDowncase(alStr(alHead(x)))
			return (alEqual(op, "+") || alEqual(op, "-") || alEqual(op, "*"))
		}()))
}

// Chunks sums with more than eight terms into deterministic right-associated seven-term groups.
// local
func xaeT21SumTail(xs any, n int64) any {
	if (xs == nil) {
		return nil
	} else if ((n == 0) && pairp(alTail(xs))) {
		return []any{alCons(alSym("+"), xaeT21SumTail(xs, 7))}
	} else {
		return alCons(alHead(xs), xaeT21SumTail(alTail(xs), alWrap((n - 1))))
	}
}

// Formats a list of summands into an atomic expression or a bounded `+` S-expression.
// local
func xaeT21SumTree(xs any) any {
	if (xs == nil) {
		return 0
	} else if (alTail(xs) == nil) {
		return alHead(xs)
	} else if (xaeProperListLenLoop(xs, 0) <= 8) {
		return alCons(alSym("+"), xs)
	} else {
		return alCons(alSym("+"), xaeT21SumTail(xs, 7))
	}
}

// Collects printed terms matching `sign` (0: all signed, 1: positive, -1: negated negative).
// local
func xaeT21PrintTerms(ts any, sign int64, acc any) any {
	if (ts == nil) {
		return reverse(acc)
	} else {
		it := alHead(ts)
		c := alTail(it)
		v := alSym(alHead(it))
		k := func() any { if (sign == -1) { return (0 - c) }; return c }()
		return xaeT21PrintTerms(
			alTail(ts),
			sign,
			func() any { if ((sign == 0) || (k > 0)) { return alCons(func() any { if (k == 1) { return v }; return []any{alSym("*"), k, v} }(), acc) }; return acc }(),
		)
	}
}

// Formats a canonical length slot into grammar-valid user-facing text without negative literals.
func xaeT21FmtUser(x any) string {
	w := xaeT21Parts(x)
	c := alHead(w)
	ts := alHead(alTail(w))
	ps := xaeT21PrintTerms(ts, 1, func() any { if (c > 0) { return []any{c} }; return nil }())
	ns := xaeT21PrintTerms(ts, -1, func() any { if (c < 0) { return []any{(0 - c)} }; return nil }())
	return xaeFormatSexp(func() any { if (ns == nil) { return xaeT21SumTree(ps) }; return []any{alSym("-"), xaeT21SumTree(ps), xaeT21SumTree(ns)} }())
}

// Encodes a compound canonical slot using the uppercase `#L:` prefix unreachable by lowercased variable names.
func xaeT21DescSuffix(lin any) string {
	c := alHead(alTail(lin))
	ts := nth(2, lin)
	xs := xaeT21PrintTerms(ts, 0, func() any { if (c == 0) { return nil }; return []any{c} }())
	return alCat("#L:", xaeFormatSexp(xaeT21SumTree(xs)))
}

// Parses a `#L:...` descriptor suffix back into its canonical compound length slot, or nil.
func xaeT21DescParse(suf string) any {
	if ((alLen(suf) >= 3) && alTruthy(stringEqAt(suf, 0, "#L:"))) {
		return alHead(xaeT21ParseData(alHead(parseLisp(alSub(suf, 3, alLen(suf)))), true))
	} else {
		return nil
	}
}

// Normalizes a compound length argument of `(vec T L)` or `(<fam> L)` into its runtime descriptor.
func xaeT21NormVecLen(kind string, expr any) string {
	slot := alHead(xaeT21ParseData(expr, nil))
	if alTruthy(xaeT21VlinP(slot)) {
		return alCat(xaeT12LenPfx(kind), xaeT21DescSuffix(slot))
	} else if stringp(slot) {
		return xaeT12LenvarPt(kind, alSym(slot))
	} else {
		return alCat(xaeT12LenPfx(kind), alStr(slot))
	}
}

// Validates that every source variable in a compound length (including cancelled ones) is declared in `tpset`.
// local
func xaeT21ChkNames(ns any, tpset any, texpr any) any {
	if (ns == nil) {
		return true
	} else if alTruthy(xaeLrTpP(tpset, alHead(ns))) {
		return xaeT21ChkNames(alTail(ns), tpset, texpr)
	} else {
		return xaeRaise(alCat("Type error: undeclared length variable ", alHead(ns), " in ", xaeFormatSexp(texpr)))
	}
}

// Validates variable scoping for an atomic or compound length slot against the enclosing header's `tpset`.
func xaeT21ChkLenScope(x any, tpset any, texpr any) any {
	if pairp(x) {
		return xaeT21ChkNames(alHead(alTail(xaeT21ParseData(x, nil))), tpset, texpr)
	} else {
		return xaeT12ChkLenvarScope(x, tpset, texpr)
	}
}

// Extracts the base vector family head from a length-indexed descriptor prefix, or nil.
// local
func xaeT21PfxKind(pt string) *string {
	if alTruthy(xaeStrPfxP(pt, "vecn:")) {
		return "vec"
	} else if alTruthy(xaeStrPfxP(pt, "f64vn:")) {
		return "f64-vec"
	} else if alTruthy(xaeStrPfxP(pt, "i64vn:")) {
		return "i64-vec"
	} else if alTruthy(xaeStrPfxP(pt, "f32vn:")) {
		return "f32-vec"
	} else if alTruthy(xaeStrPfxP(pt, "i32vn:")) {
		return "i32-vec"
	} else if alTruthy(xaeStrPfxP(pt, "u8vn:")) {
		return "u8-vec"
	} else {
		return nil
	}
}

// Extracts the suffix after the first colon in a length-indexed vector descriptor.
// local
func xaeT21PtSuffix(pt string) string {
	ci := stringFind(pt, ":", 0)
	if (ci >= 0) {
		return alSub(pt, alWrap((ci + 1)), alLen(pt))
	} else {
		return ""
	}
}

// Recognizes a non-optional compound-length vector descriptor (`vecn:#L:...`, `f64vn:#L:...`, etc.).
func xaeT21VlinPtP(pt any) bool {
	return (stringp(pt) &&
		(!(xaeT21PfxKind(pt) == nil)) &&
		alTruthy(func() any {
			suf := xaeT21PtSuffix(pt)
			return alAnd((alLen(suf) >= 3), func() any { return stringEqAt(suf, 0, "#L:") })
		}()))
}

// Returns the vector family head of a plain or optional compound-length descriptor, or nil.
func xaeT21VlinPtKind(pt any) *string {
	if (!stringp(pt)) {
		return nil
	} else {
		inner := func() any { if alTruthy(xaeStrPfxP(pt, "opt:")) { return alSub(pt, 4, alLen(pt)) }; return pt }()
		if alTruthy(xaeT21VlinPtP(inner)) {
			return xaeT21PfxKind(inner)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Recovers the canonical compound length slot from a plain or optional descriptor, or nil.
func xaeT21VlinPtLin(pt any) any {
	if (!stringp(pt)) {
		return nil
	} else {
		inner := func() any { if alTruthy(xaeStrPfxP(pt, "opt:")) { return alSub(pt, 4, alLen(pt)) }; return pt }()
		if alTruthy(xaeT21VlinPtP(inner)) {
			return xaeT21DescParse(xaeT21PtSuffix(inner))
		} else {
			return nil
		}
	}
}

// Checks the runtime vector family kind for a compound-length descriptor.
func xaeT21VlinKindOkP(pt string, v any) bool {
	k := xaeT21PfxKind(pt)
	if alEqual(k, "vec") {
		return xaePlainVecP(v)
	} else if alEqual(k, "f64-vec") {
		return f64Vecp(v)
	} else if alEqual(k, "i64-vec") {
		return i64Vecp(v)
	} else if alEqual(k, "f32-vec") {
		return f32Vecp(v)
	} else if alEqual(k, "i32-vec") {
		return i32Vecp(v)
	} else if alEqual(k, "u8-vec") {
		return u8Vecp(v)
	} else {
		return nil
	}
}

// Formats a compound-length descriptor into readable user-facing type text for diagnostics.
func xaeT21VlinPtName(pt string) string {
	k := xaeT21PfxKind(pt)
	lin := xaeT21DescParse(xaeT21PtSuffix(pt))
	ls := xaeT21FmtUser(lin)
	if (k == nil) {
		return pt
	} else if alEqual(k, "vec") {
		return alCat("(vec _ ", ls, ")")
	} else {
		return alCat("(", k, " ", ls, ")")
	}
}

// Rejects any compound length expression nested inside a record field type with exact C9 wording.
func xaeT21ChkRecFieldNoLin(ft any) bool {
	return xaeT21ChkRecFieldLoop([]any{ft})
}

// Iterative worklist enforcing atomic-only vector lengths inside record fields.
// local
func xaeT21ChkRecFieldLoop(stk any) bool {
	if (stk == nil) {
		return true
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if ((!pairp(x)) || alTruthy(xaeT12QuoteTypeP(x))) {
			return xaeT21ChkRecFieldLoop(rem)
		} else if (symbolp(alHead(x)) && (!(alHead(x) == nil)) && alTruthy(xaeCaseProperP(x))) {
			hs := xaeUnbangTypeStr(alHead(x))
			args := alTail(x)
			n := xaeProperListLenLoop(args, 0)
			if (alEqual(hs, "vec") && (n == 2) && pairp(alHead(alTail(args)))) {
				return xaeRaise(alCat("Type error: record field length ", xaeFormatSexp(alHead(alTail(args))), " must be a length variable or a literal"))
			} else if (alTruthy(xaeTypedVecHeadP(hs)) && (n == 1) && pairp(alHead(args))) {
				return xaeRaise(alCat("Type error: record field length ", xaeFormatSexp(alHead(args)), " must be a length variable or a literal"))
			} else {
				return xaeT21ChkRecFieldLoop(append(args, rem))
			}
		} else {
			return xaeT21ChkRecFieldLoop(alCons(alHead(x), alCons(alTail(x), rem)))
		}
	}
}

// Converts an atomic `xlen:<hd>:<var>` descriptor back into a printable type sexp for `"rec:..."` encoding.
func xaeT21LenvarToSexp(pt string) any {
	hd := xaeT12LenvarHead(pt)
	vs := alSym(xaeT12LenvarVar(pt))
	if alEqual(hd, "vec") {
		return []any{alSym("vec"), alSym("any"), vs}
	} else {
		return []any{alSym(hd), vs}
	}
}

// Non-raising walk pushing every plausible length variable in compound `l` onto the role-check worklist.
func xaeT21RolesPushLen(l any, rem any) any {
	return xaeT21RolesLenLoop([]any{l}, rem)
}

// Iterative leaf collector for compound length role checks in `xa_eval_t12s.aln`.
// local
func xaeT21RolesLenLoop(stk any, rem any) any {
	if (stk == nil) {
		return rem
	} else {
		x := alHead(stk)
		r := alTail(stk)
		if (pairp(x) && alTruthy(xaeCaseProperP(x))) {
			return xaeT21RolesLenLoop(append(alTail(x), r), rem)
		} else if alTruthy(xaeT12LenSymP(x)) {
			return xaeT21RolesLenLoop(r, alCons(alCons(x, true), rem))
		} else {
			return xaeT21RolesLenLoop(r, rem)
		}
	}
}

// Recognizes expressions that could denote a Wave-T21 length expression for `xae-t12s-packed-sty` `<k>-make`.
func xaeT21MaybeLenExprP(x any) bool {
	if (symbolp(x) && (!(x == nil))) {
		return true
	} else if (pairp(x) && symbolp(alHead(x)) && (!(alHead(x) == nil))) {
		h := stringDowncase(alStr(alHead(x)))
		return (alEqual(h, "+") ||
			alEqual(h, "-") ||
			alEqual(h, "*") ||
			alEqual(h, "len") ||
			alEqual(h, "vec-len") ||
			alEqual(h, "f64-vec-len") ||
			alEqual(h, "i64-vec-len") ||
			alEqual(h, "f32-vec-len") ||
			alEqual(h, "i32-vec-len") ||
			alEqual(h, "u8-vec-len"))
	} else {
		return nil
	}
}

// True when every coefficient and the constant of a canonical linear slot are non-negative.
// local
func xaeT21TermsNonnegP(ts any) bool {
	if (ts == nil) {
		return true
	} else if (alTail(alHead(ts)) > 0) {
		return xaeT21TermsNonnegP(alTail(ts))
	} else {
		return nil
	}
}

// Tests syntactic non-negativity (`c0 >= 0` and every `ci > 0`) of a canonical compound length slot.
func xaeT21NonnegSynP(lin any) bool {
	w := xaeT21Parts(lin)
	return ((!(w == nil)) && (alHead(w) >= 0) && alTruthy(xaeT21TermsNonnegP(alHead(alTail(w)))))
}

// True when any parameter descriptor or the return descriptor carries a compound linear length.
func xaeT21SigHasLinP(pts any, rt any) bool {
	return ((!(xaeT21VlinPtLin(rt) == nil)) || alTruthy(xaeT21PtsHasLinP(pts)))
}

// Checks whether any descriptor in parameter list `pts` carries a compound linear length.
// local
func xaeT21PtsHasLinP(pts any) bool {
	return (pairp(pts) &&
		((!(xaeT21VlinPtLin(alHead(pts)) == nil)) || alTruthy(xaeT21PtsHasLinP(alTail(pts)))))
}

// Extracts direct required atomic length-variable field occurrences from a non-nullable `"rec:..."` descriptor.
// local
func xaeT21RecFieldOccs(idx int64, fields any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		f := alHead(fields)
		ksym := alSym(alAt(f, 0))
		optp := alAt(f, 1)
		ft := alAt(f, 2)
		vn := func() any {
			if alTruthy(optp) {
				return nil
			} else if (pairp(ft) && symbolp(alHead(ft)) && (!(alHead(ft) == nil)) && alTruthy(xaeCaseProperP(ft))) {
				hs := stringDowncase(alStr(alHead(ft)))
				as := alTail(ft)
				n := xaeProperListLenLoop(as, 0)
				if (alEqual(hs, "vec") && (n == 2) && alTruthy(xaeT12LenSymP(alHead(alTail(as))))) {
					return stringDowncase(alStr(alHead(alTail(as))))
				} else if (alTruthy(xaeTypedVecHeadP(hs)) && (n == 1) && alTruthy(xaeT12LenSymP(alHead(as)))) {
					return stringDowncase(alStr(alHead(as)))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		return xaeT21RecFieldOccs(
			idx,
			alTail(fields),
			func() any { if (vn == nil) { return acc }; return alCons([]any{idx, ksym, vn, nil}, acc) }(),
		)
	}
}

// Extracts length occurrences `#(param-idx field-ksym slot optp)` for one normalized parameter descriptor.
// local
func xaeT21PtOccs(idx int64, pt any) any {
	if (!stringp(pt)) {
		return nil
	} else {
		optp := xaeStrPfxP(pt, "opt:")
		inn := func() any { if alTruthy(optp) { return alSub(pt, 4, alLen(pt)) }; return pt }()
		lin := xaeT21VlinPtLin(pt)
		if (!(lin == nil)) {
			return []any{[]any{idx, nil, lin, optp}}
		} else if alTruthy(xaeT12LenvarPtP(inn)) {
			return []any{[]any{idx, nil, xaeT12LenvarVar(inn), optp}}
		} else if ((!alTruthy(optp)) && alTruthy(xaeStrPfxP(pt, "rec:"))) {
			parsed := parseLisp(alSub(pt, 4, alLen(pt)))
			if (pairp(parsed) && alTruthy(xaeT15RecordFormP(alHead(parsed)))) {
				return xaeT21RecFieldOccs(idx, alAt(xaeT15ParseRecord(alHead(parsed)), 1), nil)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Collects all parameter length occurrences in source order across `pts`.
// local
func xaeT21CollectOccs(pts any, idx int64, acc any) any {
	if (pts == nil) {
		return acc
	} else {
		return xaeT21CollectOccs(alTail(pts), alWrap((idx + 1)), append(acc, xaeT21PtOccs(idx, alHead(pts))))
	}
}

// True when variable name `v` appears in any occurrence in `occs` (atomic or compound).
// local
func xaeT21MentionedP(v string, occs any) bool {
	if (occs == nil) {
		return nil
	} else {
		slot := alAt(alHead(occs), 2)
		return ((stringp(slot) && alEqual(v, slot)) ||
			(alTruthy(xaeT21VlinP(slot)) && (!(assoc(v, nth(2, slot)) == nil))) ||
			alTruthy(xaeT21MentionedP(v, alTail(occs))))
	}
}

// Pass 1 of anchor discovery: records the leftmost non-nullable atomic anchor for each variable.
// local
func xaeT21AnchorAtoms(occs any, amap any) any {
	if (occs == nil) {
		return amap
	} else {
		o := alHead(occs)
		slot := alAt(o, 2)
		optp := alAt(o, 3)
		return xaeT21AnchorAtoms(
			alTail(occs),
			func() any { if (stringp(slot) && (!alTruthy(optp)) && (!(alHas(amap, slot)))) { return alPut(amap, slot, []any{alSym("atom"), alAt(o, 0), alAt(o, 1)}) }; return amap }(),
		)
	}
}

// Pass 2 of anchor discovery: installs self-anchors `c0 + k*v` (k >= 1, sole occurrence, non-nullable).
// local
func xaeT21AnchorSelves(occs any, before any, amap any) any {
	if (occs == nil) {
		return amap
	} else {
		o := alHead(occs)
		slot := alAt(o, 2)
		optp := alAt(o, 3)
		ts := func() any { if alTruthy(xaeT21VlinP(slot)) { return nth(2, slot) }; return nil }()
		others := append(before, alTail(occs))
		amap1 := func() any {
			if ((!alTruthy(optp)) &&
				pairp(ts) &&
				(alTail(ts) == nil) &&
				(alTail(alHead(ts)) > 0) &&
				(!(alHas(amap, alHead(alHead(ts))))) &&
				(!(alTruthy(xaeT21MentionedP(alHead(alHead(ts)), others))))) {
				return alPut(amap, alHead(alHead(ts)), []any{alSym("self"), alAt(o, 0), alHead(alTail(slot)), alTail(alHead(ts))})
			} else {
				return amap
			}
		}()
		return xaeT21AnchorSelves(alTail(occs), alCons(o, before), amap1)
	}
}

// Builds the anchor map `var -> #(atom idx ksym) | #(self idx c0 k)` for a signature's occurrences.
// local
func xaeT21AnchorMap(occs any) any {
	return xaeT21AnchorSelves(occs, nil, xaeT21AnchorAtoms(occs, map[any]any{}))
}

// Verifies every variable in compound slot `lin` has an anchor in `amap`, raising exact C3 otherwise.
// local
func xaeT21ChkTermsAnchored(ts any, lin any, amap any) bool {
	if (ts == nil) {
		return true
	} else {
		v := alHead(alHead(ts))
		if alHas(amap, v) {
			return xaeT21ChkTermsAnchored(alTail(ts), lin, amap)
		} else {
			return xaeRaise(alCat("Type error: length parameter ", v, " in ", xaeT21FmtUser(lin), " has no guaranteed-present anchor; give some non-nullable parameter the length ", v))
		}
	}
}

// Verifies anchoring for every compound parameter occurrence in `occs`.
// local
func xaeT21ChkOccsAnchored(occs any, amap any) bool {
	if (occs == nil) {
		return true
	} else {
		slot := alAt(alHead(occs), 2)
		if alTruthy(xaeT21VlinP(slot)) {
			xaeT21ChkTermsAnchored(nth(2, slot), slot, amap)
		} else {
			_ = true
		}
		return xaeT21ChkOccsAnchored(alTail(occs), amap)
	}
}

// Validates at definition time that every compound length variable in `pts` or `rt` has a guaranteed anchor (C3).
func xaeT21ChkSigAnchors(pts any, rt any) bool {
	if (!(alTruthy(xaeT21SigHasLinP(pts, rt)))) {
		return true
	} else {
		occs := xaeT21CollectOccs(pts, 0, nil)
		amap := xaeT21AnchorMap(occs)
		rlin := xaeT21VlinPtLin(rt)
		xaeT21ChkOccsAnchored(occs, amap)
		if (!(rlin == nil)) {
			return xaeT21ChkTermsAnchored(nth(2, rlin), rlin, amap)
		} else {
			return true
		}
	}
}

// Evaluates Phase 2 anchors (`atom` reads and `self` prerequisite checks) into exact integer bindings.
// local
func xaeT21EvalAnchorsLoop(ks any, amap any, vals any, vmap any) any {
	if (ks == nil) {
		return vmap
	} else {
		v := alHead(ks)
		ent := alGet(amap, v)
		tag := alAt(ent, 0)
		idx := alAt(ent, 1)
		if alEq(tag, alSym("atom")) {
			ksym := alAt(ent, 2)
			raw := nth(idx, vals)
			tgt := func() any { if (ksym == nil) { return raw }; return alGet(raw, ksym) }()
			l := xaeT12ValLen(tgt)
			if (l < 0) {
				return xaeRaise("Runtime type error")
			} else {
				return xaeT21EvalAnchorsLoop(alTail(ks), amap, vals, alPut(vmap, v, l))
			}
		} else {
			c0 := alAt(ent, 2)
			k := alAt(ent, 3)
			l := xaeT12ValLen(nth(idx, vals))
			if ((l < 0) || (l < c0) || ((k > 1) && (!(alMod((l - c0), k) == 0)))) {
				return xaeRaise("Runtime type error")
			} else {
				return xaeT21EvalAnchorsLoop(alTail(ks), amap, vals, alPut(vmap, v, alDiv((l - c0), k)))
			}
		}
	}
}

// Evaluates a canonical compound length `lin` against exact integer anchor bindings `vmap` without wrapping.
// local
func xaeT21EvalLinTerms(ts any, vmap any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		it := alHead(ts)
		av := alGet(vmap, alHead(it))
		return xaeT21EvalLinTerms(alTail(ts), vmap, (acc + (alTail(it) * av)))
	}
}

// Evaluates `c0 + sum(ci * vmap[vi])` using arbitrary-precision integer arithmetic.
// local
func xaeT21EvalLin(lin any, vmap any) any {
	return xaeT21EvalLinTerms(nth(2, lin), vmap, alHead(alTail(lin)))
}

// True when compound occurrence `(idx, lin)` is the self-anchor of its sole variable in `amap`.
// local
func xaeT21IsSelfOccP(idx int64, lin any, amap any) bool {
	ts := nth(2, lin)
	if (pairp(ts) && (alTail(ts) == nil)) {
		ent := alGet(amap, alHead(alHead(ts)))
		return ((!(ent == nil)) && alEq(alAt(ent, 0), alSym("self")) && (alAt(ent, 1) == idx))
	} else {
		panic("non-exhaustive")
	}
}

// Phase 3a: verifies every atomic length occurrence agrees with its anchor or earlier nullable peer.
// local
func xaeT21ChkAtomicOccs(occs any, vals any, vmap any, seen any) any {
	if (occs == nil) {
		return true
	} else {
		o := alHead(occs)
		slot := alAt(o, 2)
		if (!stringp(slot)) {
			return xaeT21ChkAtomicOccs(alTail(occs), vals, vmap, seen)
		} else {
			idx := alAt(o, 0)
			ksym := alAt(o, 1)
			optp := alAt(o, 3)
			raw := nth(idx, vals)
			if (alTruthy(optp) && (raw == nil)) {
				return xaeT21ChkAtomicOccs(alTail(occs), vals, vmap, seen)
			} else {
				tgt := func() any { if (ksym == nil) { return raw }; return alGet(raw, ksym) }()
				l := xaeT12ValLen(tgt)
				if alHas(vmap, slot) {
					if (l == alGet(vmap, slot)) {
						return xaeT21ChkAtomicOccs(alTail(occs), vals, vmap, seen)
					} else {
						return xaeRaise("Runtime type error")
					}
				} else if alHas(seen, slot) {
					if (l == alGet(seen, slot)) {
						return xaeT21ChkAtomicOccs(alTail(occs), vals, vmap, seen)
					} else {
						return xaeRaise("Runtime type error")
					}
				} else {
					return xaeT21ChkAtomicOccs(alTail(occs), vals, vmap, alPut(seen, slot, l))
				}
			}
		}
	}
}

// Phase 3b: verifies non-negativity for every compound parameter (even when nullable nil) and equality when present.
// local
func xaeT21ChkLinOccs(occs any, vals any, amap any, vmap any) any {
	if (occs == nil) {
		return true
	} else {
		o := alHead(occs)
		slot := alAt(o, 2)
		if ((!alTruthy(xaeT21VlinP(slot))) || alTruthy(xaeT21IsSelfOccP(alAt(o, 0), slot, amap))) {
			return xaeT21ChkLinOccs(alTail(occs), vals, amap, vmap)
		} else {
			raw := nth(alAt(o, 0), vals)
			optp := alAt(o, 3)
			exp := xaeT21EvalLin(slot, vmap)
			if ((!alTruthy(xaeT21NonnegSynP(slot))) && (exp < 0)) {
				return xaeRaise("Runtime type error")
			} else if (alTruthy(optp) && (raw == nil)) {
				return xaeT21ChkLinOccs(alTail(occs), vals, amap, vmap)
			} else if (!(xaeT12ValLen(raw) == exp)) {
				return xaeRaise("Runtime type error")
			} else {
				return xaeT21ChkLinOccs(alTail(occs), vals, amap, vmap)
			}
		}
	}
}

// Runs Phase 2 and Phase 3 entry length guards (after Phase 1 kinds/presence), including return nonneg before body.
func xaeT21CheckEntryGuards(pts any, rt any, vals any, cname string) any {
	if (!(alTruthy(xaeT21SigHasLinP(pts, rt)))) {
		return xaeT12CheckLenvars(pts, vals, cname)
	} else {
		occs := xaeT21CollectOccs(pts, 0, nil)
		amap := xaeT21AnchorMap(occs)
		vmap := xaeT21EvalAnchorsLoop(mapKeys(amap), amap, vals, map[any]any{})
		rlin := xaeT21VlinPtLin(rt)
		xaeT21ChkAtomicOccs(occs, vals, vmap, map[any]any{})
		xaeT21ChkLinOccs(occs, vals, amap, vmap)
		if ((!(rlin == nil)) && (!alTruthy(xaeT21NonnegSynP(rlin))) && (xaeT21EvalLin(rlin, vmap) < 0)) {
			return xaeRaise("Runtime type error")
		} else {
			return true
		}
	}
}

// Recognizes a resolved Wave-T21 runtime return-length guard descriptor `#(xae-vlin-ret kind expected optp)`.
func xaeT21RetPtP(pt any) bool {
	return (vecp(pt) && (alLen(pt) == 4) && alEq(alAt(pt, 0), alSym("xae-vlin-ret")))
}

// Checks a returned value against a resolved `#(xae-vlin-ret kind expected optp)` exact-length descriptor.
func xaeT21RetOkP(pt []any, v any) bool {
	kind := alAt(pt, 1)
	exp := alAt(pt, 2)
	optp := alAt(pt, 3)
	if (alTruthy(optp) && (v == nil)) {
		return true
	} else {
		kOk := func() any {
			if alEqual(kind, "vec") {
				return xaePlainVecP(v)
			} else if alEqual(kind, "f64-vec") {
				return f64Vecp(v)
			} else if alEqual(kind, "i64-vec") {
				return i64Vecp(v)
			} else if alEqual(kind, "f32-vec") {
				return f32Vecp(v)
			} else if alEqual(kind, "i32-vec") {
				return i32Vecp(v)
			} else if alEqual(kind, "u8-vec") {
				return u8Vecp(v)
			} else {
				return nil
			}
		}()
		return (alTruthy(kOk) && (xaeT12ValLen(v) == exp))
	}
}

// Resolves a compound or self/record-anchored atomic return length against entry arguments before body runs.
func xaeT21RtLenvar(rt any, pts any, vals any) any {
	if (!(alTruthy(xaeT21SigHasLinP(pts, rt)))) {
		return xaeT12RtLenvar(rt, pts, vals)
	} else {
		occs := xaeT21CollectOccs(pts, 0, nil)
		amap := xaeT21AnchorMap(occs)
		vmap := xaeT21EvalAnchorsLoop(mapKeys(amap), amap, vals, map[any]any{})
		rlin := xaeT21VlinPtLin(rt)
		if (!(rlin == nil)) {
			return []any{
				alSym("xae-vlin-ret"),
				xaeT21VlinPtKind(rt),
				xaeT21EvalLin(rlin, vmap),
				xaeStrPfxP(rt, "opt:"),
			}
		} else if (stringp(rt) &&
			alTruthy(func() any {
				inn := func() any { if alTruthy(xaeStrPfxP(rt, "opt:")) { return alSub(rt, 4, alLen(rt)) }; return rt }()
				return xaeT12LenvarPtP(inn)
			}())) {
			optp := xaeStrPfxP(rt, "opt:")
			inn := func() any { if alTruthy(optp) { return alSub(rt, 4, alLen(rt)) }; return rt }()
			hd := xaeT12LenvarHead(inn)
			v := xaeT12LenvarVar(inn)
			if alHas(vmap, v) {
				return []any{alSym("xae-vlin-ret"), hd, alGet(vmap, v), optp}
			} else {
				return xaeT12RtLenvar(rt, pts, vals)
			}
		} else {
			return rt
		}
	}
}

