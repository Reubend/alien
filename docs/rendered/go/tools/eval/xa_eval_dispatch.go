// [Alien pure view (go) | 21 fns, 0 structs | 7 effectful]
// effects: sys-exec=1, xa-jit-call=1, spawn=1, pmap=1, io=5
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alCatchReturn(fn func() any) (res any) {
	defer func() {
		if r := recover(); r != nil {
			res = r
		}
	}()
	return fn()
}
func alReturnVal(v any) any { panic(v) }
func alValues(xs ...any) []any { return xs }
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

// Finish pure dispatch with scalar floats, persistent vectors, aliases, and foreign-operation diagnostics.
// local
func xaeDispatchPureTail(bname any, argVals any, genv any) any {
	__xar_case_k := bname
	switch __xar_case_k {
	case alSym("f64"):
		return xaeBF64(argVals, genv)
	case alSym("f64->int"):
		return xaeBF64ToInt(argVals, genv)
	case alSym("f64->str"):
		return xaeBF64ToStr(argVals, genv)
	case alSym("f64p"):
		return xaeBF64p(argVals, genv)
	case alSym("f64+"):
		return xaeBF64Add(argVals, genv)
	case alSym("f64-"):
		return xaeBF64Sub(argVals, genv)
	case alSym("f64*"):
		return xaeBF64Mul(argVals, genv)
	case alSym("f64/"):
		return xaeBF64Div(argVals, genv)
	case alSym("f64sqrt"):
		return xaeBF64sqrt(argVals, genv)
	case alSym("f64-floor"):
		return xaeBF64Floor(argVals, genv)
	case alSym("f64-ceil"):
		return xaeBF64Ceil(argVals, genv)
	case alSym("f64-trunc"):
		return xaeBF64Trunc(argVals, genv)
	case alSym("f64-fma"):
		return xaeBF64Fma(argVals, genv)
	case alSym("f32-fma"):
		return xaeBF32Fma(argVals, genv)
	case alSym("f16-bits->f32"):
		return xaeBF16Widen(argVals, genv)
	case alSym("f32->f16-bits"):
		return xaeBF16Narrow(argVals, genv)
	case alSym("f64<"):
		return xaeBF64Lt(argVals, genv)
	case alSym("f64>"):
		return xaeBF64Gt(argVals, genv)
	case alSym("f64="):
		return xaeBF64Eq(argVals, genv)
	case alSym("pvec-empty"):
		return xaeBPvecEmpty(argVals, genv)
	case alSym("pvecp"):
		return xaeBPvecp(argVals, genv)
	case alSym("pvec-len"):
		return xaeBPvecLen(argVals, genv)
	case alSym("pvec-ref"):
		return xaeBPvecRef(argVals, genv)
	case alSym("pvec-set"):
		return xaeBPvecSet(argVals, genv)
	case alSym("pvec-push"):
		return xaeBPvecPush(argVals, genv)
	case alSym("xa-pvec-ok-p"):
		return xaeBXaPvecOkP(argVals, genv)
	case alSym("xa-pvec-len"):
		return xaeBXaPvecLen(argVals, genv)
	case alSym("xa-pvec-ref"):
		return xaeBXaPvecRef(argVals, genv)
	case alSym("map"):
		return xaeBMap(argVals, genv)
	case alSym("len"):
		return xaeBLen(argVals, genv)
	case alSym("at"):
		return xaeBAt(argVals, genv)
	case alSym("put"):
		return xaeBPut(argVals, genv)
	case alSym("str"):
		return xaeBStr(argVals, genv)
	case alSym("sym"):
		return xaeBSym(argVals, genv)
	case alSym("int"):
		return xaeBInt(argVals, genv)
	case alSym("cat"):
		return xaeBStringAppend(argVals, genv)
	case alSym("sub"):
		return xaeBSubstring(argVals, genv)
	case alSym("byte"):
		return xaeBByte(argVals, genv)
	case alSym("get"):
		return xaeBMapGet(argVals, genv)
	case alSym("has"):
		return xaeBMapHas(argVals, genv)
	case alSym("del"):
		return xaeBMapDel(argVals, genv)
	case alSym("map-get-or"):
		return xaeBMapGetOr(argVals, genv)
	case alSym("get-or"):
		return xaeBMapGetOr(argVals, genv)
	case alSym("vec-get-or"):
		return xaeBVecGetOr(argVals, genv)
	case alSym("pvec-get-or"):
		return xaeBPvecGetOr(argVals, genv)
	case alSym("list-head-or"):
		return xaeBListHeadOr(argVals, genv)
	case alSym("try-parse-lisp"):
		return xaeBTryParseLisp(argVals, genv)
	case alSym("xa-std-parse-lisp-try"):
		return xaeBXaStdParseLispTry(argVals, genv)
	case alSym("futurep"):
		return xaeBFuturep(argVals, genv)
	case alSym("vec-append"), alSym("vec-push"), alSym("vec-sub"), alSym("vec-take"), alSym("vec-drop"), alSym("vec-tail"):
		return xaeT21Dispatch(bname, argVals, genv)
	case alSym("ffi-null-ptr"):
		xaeArity0(argVals, "ffi-null-ptr")
		return 0
	case alSym("ffi-ptr-null?"):
		p := xaeExpectInt(xaeArity1(argVals, "ffi-ptr-null?"), "ffi-ptr-null?")
		return (p == 0)
	case alSym("ffi-ptr-add"), alSym("ffi-read-bytes"), alSym("ffi-write-bytes"), alSym("ffi-read-str"), alSym("ffi-read-cstr"), alSym("ffi-read-i64"), alSym("ffi-read-i64-fx"), alSym("ffi-write-i64"), alSym("ffi-read-i32"), alSym("ffi-read-u32"), alSym("ffi-write-i32"), alSym("ffi-read-f64"), alSym("ffi-write-f64"), alSym("ffi-read-f32"), alSym("ffi-write-f32"), alSym("ffi-read-u32-be"), alSym("ffi-write-u32-be"), alSym("ffi-read-u64-be"), alSym("ffi-write-u64-be"), alSym("ffi-find-json-special"), alSym("ffi-skip-json-ws"), alSym("ffi-read-u8"), alSym("ffi-write-u8"), alSym("ffi-memcpy"), alSym("ffi-memset"), alSym("ffi-span-eq"), alSym("ffi-memeq"), alSym("ffi-copy-at"), alSym("ffi-scan-copy-json-str"), alSym("ffi-parse-i64-to"), alSym("ffi-parse-f64-to"), alSym("ffi-read-leb128-to"), alSym("ffi-read-zigzag-to"), alSym("ffi-read-zigzag-array"), alSym("ffi-write-leb128"), alSym("ffi-write-zigzag"), alSym("ffi-write-zigzag-from"), alSym("ffi-write-zigzag-array"), alSym("ffi-write-i64-dec"), alSym("ffi-read-f64-vec"), alSym("ffi-read-f64-vec-into!"), alSym("ffi-write-f64-vec"), alSym("ffi-read-i64-vec"), alSym("ffi-write-i64-vec"), alSym("ffi-f64-dot-ptr"), alSym("ffi-f64-dot-norm-ptr"), alSym("ffi-alloc-buf"), alSym("ffi-free-buf"), alSym("ffi-state-get"), alSym("ffi-state-set"), alSym("ffi-secret-alloc"), alSym("ffi-zeroize!"), alSym("secret-slot-from-ffi"), alSym("ffi-aes128-gcm-seal"), alSym("ffi-aes128-gcm-open"), alSym("ffi-aes256-gcm-seal"), alSym("ffi-aes256-gcm-open"), alSym("ffi-chacha20-poly1305-seal"), alSym("ffi-chacha20-poly1305-open"), alSym("ffi-sha256"), alSym("ffi-hmac-sha256"):
		return xaeRaise(alCat("FFI error: cannot execute foreign memory builtin '", alStr(bname), "' in alien-eval interpreter (compile with --out-obj)"))
	case alSym("sys-fd-read-ptr"), alSym("sys-fd-read-exact-ptr"), alSym("sys-fd-write-ptr"), alSym("sys-fd-read-bytes"), alSym("sys-fd-write-bytes"):
		return xaeRaise(alCat("IO error: cannot execute raw-fd I/O builtin '", alStr(bname), "' in alien-eval interpreter (compile with --out-obj)"))
	default:
		return xaeDispatchWord(bname, argVals, genv)
	}
}

// Dispatch fixnum, byte, slice, map, and packed vector operations before the remaining pure builtins.
func xaeDispatchPure2(bname any, argVals any, genv any) any {
	__xar_case_k := bname
	switch __xar_case_k {
	case alSym("fx+"):
		return xaeBFxAdd(argVals, genv)
	case alSym("fx-"):
		return xaeBFxSub(argVals, genv)
	case alSym("fx*"):
		return xaeBFxMul(argVals, genv)
	case alSym("fx/"):
		return xaeBFxDiv(argVals, genv)
	case alSym("fxmod"):
		return xaeBFxMod(argVals, genv)
	case alSym("fx<"):
		return xaeBFxLt(argVals, genv)
	case alSym("fx>"):
		return xaeBFxGt(argVals, genv)
	case alSym("fx<="):
		return xaeBFxLe(argVals, genv)
	case alSym("fx>="):
		return xaeBFxGe(argVals, genv)
	case alSym("fx="):
		return xaeBFxEq(argVals, genv)
	case alSym("fxand"):
		return xaeBFxand(argVals, genv)
	case alSym("fxor"):
		return xaeBFxor(argVals, genv)
	case alSym("fxxor"):
		return xaeBFxxor(argVals, genv)
	case alSym("fxshl"):
		return xaeBFxshl(argVals, genv)
	case alSym("fxshr"):
		return xaeBFxshr(argVals, genv)
	case alSym("bytes-skip-ws"):
		return xaeBBytesSkipWs(argVals, genv)
	case alSym("bytes-scan-atom"):
		return xaeBBytesScanAtom(argVals, genv)
	case alSym("bytes-find-byte"):
		return xaeBBytesFindByte(argVals, genv)
	case alSym("bytes-find-non-ascii"):
		return xaeBBytesFindNonAscii(argVals, genv)
	case alSym("bytes-find-html-special"):
		return xaeBBytesFindHtmlSpecial(argVals, genv)
	case alSym("bytes-find-byte-in"):
		return xaeBBoundedScan(argVals, "bytes-find-byte-in", alSym("find"))
	case alSym("bytes-find-json-special"):
		return xaeBBoundedScan(argVals, "bytes-find-json-special", alSym("special"))
	case alSym("bytes-skip-json-ws"):
		return xaeBBoundedScan(argVals, "bytes-skip-json-ws", alSym("ws"))
	case alSym("bytes-span-eq"):
		return xaeBStringEqAt(argVals, genv)
	case alSym("strbuf-new"):
		return xaeBStrbufNew(argVals, genv)
	case alSym("strbufp"):
		return xaeBStrbufp(argVals, genv)
	case alSym("strbuf-len"):
		return xaeBStrbufLen(argVals, genv)
	case alSym("strbuf-push-byte!"):
		return xaeBStrbufPushByte(argVals, genv)
	case alSym("strbuf-push-str!"):
		return xaeBStrbufPushStr(argVals, genv)
	case alSym("strbuf-push-slice!"):
		return xaeBStrbufPushSlice(argVals, genv)
	case alSym("strbuf-push-backref!"):
		return xaeBStrbufPushBackref(argVals, genv)
	case alSym("strbuf-push-i64!"):
		return xaeBStrbufPushI64(argVals, genv)
	case alSym("strbuf-to-str"):
		return xaeBStrbufToStr(argVals, genv)
	case alSym("strbuf-clear!"):
		return xaeBStrbufClear(argVals, genv)
	case alSym("bytes-i64-at"):
		return xaeBBytesI64At(argVals, genv)
	case alSym("slice"):
		return xaeBSlice(argVals, genv)
	case alSym("slicep"):
		return xaeBSlicep(argVals, genv)
	case alSym("slice-len"):
		return xaeBSliceLen(argVals, genv)
	case alSym("slice-ref"):
		return xaeBSliceRef(argVals, genv)
	case alSym("slice-to-string"):
		return xaeBSliceToString(argVals, genv)
	case alSym("slice-to-symbol"):
		return xaeBSliceToSymbol(argVals, genv)
	case alSym("slice-eq"):
		return xaeBSliceEq(argVals, genv)
	case alSym("map-from-pairs"):
		return xaeBMapFromPairs(argVals, genv)
	case alSym("map-merge"):
		return xaeBMapMerge(argVals, genv)
	case alSym("f64-vec-from-list"):
		return xaeBF64VecFromList(argVals, genv)
	case alSym("f64-vec-len"):
		return xaeBF64VecLen(argVals, genv)
	case alSym("f64-vec-ref"):
		return xaeBF64VecRef(argVals, genv)
	case alSym("f64-vec-set"):
		return xaeBF64VecSet(argVals, genv)
	case alSym("f64-vec-dot"):
		return xaeBF64VecDot(argVals, genv)
	case alSym("f64-vec-add"):
		return xaeBF64VecAdd(argVals, genv)
	case alSym("f64-vec-mul"):
		return xaeBF64VecMul(argVals, genv)
	case alSym("f64-vec-scale"):
		return xaeBF64VecScale(argVals, genv)
	case alSym("f64-vec-sum"):
		return xaeBF64VecSum(argVals, genv)
	case alSym("f64-vecp"):
		return xaeBF64Vecp(argVals, genv)
	case alSym("f64-vec-axpy"):
		return xaeBF64VecAxpy(argVals, genv)
	case alSym("i64-vec-make"):
		return xaeBI64VecMake(argVals, genv)
	case alSym("i64-vec-from-list"):
		return xaeBI64VecFromList(argVals, genv)
	case alSym("i64-vec-len"):
		return xaeBI64VecLen(argVals, genv)
	case alSym("i64-vec-ref"):
		return xaeBI64VecRef(argVals, genv)
	case alSym("i64-vec-set"):
		return xaeBI64VecSet(argVals, genv)
	case alSym("i64-vec-sum"):
		return xaeBI64VecSum(argVals, genv)
	case alSym("i64-vecp"):
		return xaeBI64Vecp(argVals, genv)
	case alSym("f32-vec-make"):
		return xaeBF32VecMake(argVals, genv)
	case alSym("f32-vec-from-list"):
		return xaeBF32VecFromList(argVals, genv)
	case alSym("f32-vecp"):
		return xaeBF32Vecp(argVals, genv)
	case alSym("f32-vec-len"):
		return xaeBF32VecLen(argVals, genv)
	case alSym("f32-vec-ref"):
		return xaeBF32VecRef(argVals, genv)
	case alSym("f32-vec-set"):
		return xaeBF32VecSet(argVals, genv)
	case alSym("f32-vec-dot"):
		return xaeBF32VecDot(argVals, genv)
	case alSym("f32-vec-add"):
		return xaeBF32VecAdd(argVals, genv)
	case alSym("f32-vec-scale"):
		return xaeBF32VecScale(argVals, genv)
	case alSym("f32-vec-sum"):
		return xaeBF32VecSum(argVals, genv)
	case alSym("i32-vec-make"):
		return xaeBI32VecMake(argVals, genv)
	case alSym("i32-vec-from-list"):
		return xaeBI32VecFromList(argVals, genv)
	case alSym("i32-vecp"):
		return xaeBI32Vecp(argVals, genv)
	case alSym("i32-vec-len"):
		return xaeBI32VecLen(argVals, genv)
	case alSym("i32-vec-ref"):
		return xaeBI32VecRef(argVals, genv)
	case alSym("i32-vec-set"):
		return xaeBI32VecSet(argVals, genv)
	case alSym("i32-vec-add"):
		return xaeBI32VecAdd(argVals, genv)
	case alSym("i32-vec-dot"):
		return xaeBI32VecDot(argVals, genv)
	case alSym("i32-vec-sum"):
		return xaeBI32VecSum(argVals, genv)
	case alSym("u8-vec-make"):
		return xaeBU8VecMake(argVals, genv)
	case alSym("u8-vec-from-list"):
		return xaeBU8VecFromList(argVals, genv)
	case alSym("u8-vecp"):
		return xaeBU8Vecp(argVals, genv)
	case alSym("u8-vec-len"):
		return xaeBU8VecLen(argVals, genv)
	case alSym("u8-vec-ref"):
		return xaeBU8VecRef(argVals, genv)
	case alSym("u8-vec-set"):
		return xaeBU8VecSet(argVals, genv)
	case alSym("u8-vec-copy-str"):
		return xaeBU8VecCopyStr(argVals, genv)
	case alSym("u8-vec-copy-str-2d"):
		return xaeBU8VecCopyStr2d(argVals, genv)
	case alSym("u8-vec-blit-2d"):
		return xaeBU8VecBlit2d(argVals, genv)
	case alSym("u8-vec-find"):
		return xaeBU8VecFind(argVals, genv)
	case alSym("u8-vec-sum"):
		return xaeBU8VecSum(argVals, genv)
	default:
		return xaeDispatchPureTail(bname, argVals, genv)
	}
}

// First-stage pure builtin case dispatcher covering pairs, arithmetic, strings, vecs, maps, bytes, and formatting.
func xaeDispatchPure1(bname any, argVals any, genv any) any {
	__xar_case_k := bname
	switch __xar_case_k {
	case alSym("cons"):
		return xaeBCons(argVals, genv)
	case alSym("car"):
		return xaeBCar(argVals, genv)
	case alSym("cdr"):
		return xaeBCdr(argVals, genv)
	case alSym("cadr"):
		return xaeBCadr(argVals, genv)
	case alSym("cddr"):
		return xaeBCddr(argVals, genv)
	case alSym("caar"):
		return xaeBCaar(argVals, genv)
	case alSym("cdar"):
		return xaeBCdar(argVals, genv)
	case alSym("list"):
		return xaeBList(argVals, genv)
	case alSym("null"):
		return xaeBNull(argVals, genv)
	case alSym("not"):
		return xaeBNot(argVals, genv)
	case alSym("pairp"):
		return xaeBPairp(argVals, genv)
	case alSym("symbolp"):
		return xaeBSymbolp(argVals, genv)
	case alSym("stringp"):
		return xaeBStringp(argVals, genv)
	case alSym("numberp"), alSym("integerp"):
		return xaeBNumberp(argVals, genv)
	case alSym("fixnump"):
		return xaeBFixnump(argVals, genv)
	case alSym("functionp"):
		return xaeBFunctionp(argVals, genv)
	case alSym("eq"):
		return xaeBEq(argVals, genv)
	case alSym("equal"):
		return xaeBEqual(argVals, genv)
	case alSym("append"):
		return xaeBAppend(argVals, genv)
	case alSym("reverse"):
		return xaeBReverse(argVals, genv)
	case alSym("length"):
		return xaeBLength(argVals, genv)
	case alSym("nth"):
		return xaeBNth(argVals, genv)
	case alSym("elt"):
		return xaeBElt(argVals, genv)
	case alSym("assoc"):
		return xaeBAssoc(argVals, genv)
	case alSym("member"):
		return xaeBMember(argVals, genv)
	case alSym("+"):
		return xaeBAdd(argVals, genv)
	case alSym("-"):
		return xaeBSub(argVals, genv)
	case alSym("*"):
		return xaeBMul(argVals, genv)
	case alSym("/"):
		return xaeBDiv(argVals, genv)
	case alSym("mod"):
		return xaeBMod(argVals, genv)
	case alSym("<"):
		return xaeBLt(argVals, genv)
	case alSym(">"):
		return xaeBGt(argVals, genv)
	case alSym("<="):
		return xaeBLe(argVals, genv)
	case alSym(">="):
		return xaeBGe(argVals, genv)
	case alSym("="):
		return xaeBNumEq(argVals, genv)
	case alSym("string-length"):
		return xaeBStringLength(argVals, genv)
	case alSym("string-ref"):
		return xaeBStringRef(argVals, genv)
	case alSym("substring"):
		return xaeBSubstring(argVals, genv)
	case alSym("string-append"):
		return xaeBStringAppend(argVals, genv)
	case alSym("string-downcase"):
		return xaeBStringDowncase(argVals, genv)
	case alSym("sha256"):
		return xaeBSha256(argVals, genv)
	case alSym("hmac-sha256"):
		return xaeBHmacSha256(argVals, genv)
	case alSym("bytes-sha256-slice"):
		return xaeBBytesSha256Slice(argVals, genv)
	case alSym("char-code"):
		return xaeBCharCode(argVals, genv)
	case alSym("string-to-symbol"):
		return xaeBStringToSymbol(argVals, genv)
	case alSym("symbol-to-string"):
		return xaeBSymbolToString(argVals, genv)
	case alSym("string-to-number"):
		return xaeBStringToNumber(argVals, genv)
	case alSym("number-to-string"):
		return xaeBNumberToString(argVals, genv)
	case alSym("format-sexp"):
		return xaeBFormatSexp(argVals, genv)
	case alSym("format-program"):
		return xaeBFormatProgram(argVals, genv)
	case alSym("parse-lisp"):
		return xaeBParseLisp(argVals, genv)
	case alSym("error"):
		return xaeBError(argVals, genv)
	case alSym("vec"):
		return xaeBVec(argVals, genv)
	case alSym("vec-ref"):
		return xaeBVecRef(argVals, genv)
	case alSym("vec-set"):
		return xaeBVecSet(argVals, genv)
	case alSym("vec-len"):
		return xaeBVecLen(argVals, genv)
	case alSym("vecp"):
		return xaeBVecp(argVals, genv)
	case alSym("plain-vec-p"):
		return xaePlainVecP(alHead(argVals))
	case alSym("raw-f64-struct-p"):
		v := alHead(argVals)
		nf := alHead(alTail(argVals))
		tag := nth(2, argVals)
		return alAnd(
			xaeRawStructP(v),
			func() any {
				return alAnd(
					alEq(xaeRawStructRkind(v), alSym("raw-f64")),
					func() any {
						return func() any {
							iv := xaeRawStructInner(v)
							return ((alLen(iv) == alWrap((nf + 1))) && alEq(alAt(iv, 0), tag))
						}()
					},
				)
			},
		)
	case alSym("raw-i64-struct-p"):
		v := alHead(argVals)
		nf := alHead(alTail(argVals))
		tag := nth(2, argVals)
		return alAnd(
			xaeRawStructP(v),
			func() any {
				return alAnd(
					alEq(xaeRawStructRkind(v), alSym("raw-i64")),
					func() any {
						return func() any {
							iv := xaeRawStructInner(v)
							return ((alLen(iv) == alWrap((nf + 1))) && alEq(alAt(iv, 0), tag))
						}()
					},
				)
			},
		)
	case alSym("make-map"):
		return xaeBMakeMap(argVals, genv)
	case alSym("map-get"):
		return xaeBMapGet(argVals, genv)
	case alSym("map-put"):
		return xaeBMapPut(argVals, genv)
	case alSym("map-del"):
		return xaeBMapDel(argVals, genv)
	case alSym("map-has"):
		return xaeBMapHas(argVals, genv)
	case alSym("map-len"):
		return xaeBMapLen(argVals, genv)
	case alSym("map-keys"):
		return xaeBMapKeys(argVals, genv)
	case alSym("mapp"):
		return xaeBMapp(argVals, genv)
	case alSym("bytes-byte"):
		return xaeBBytesByte(argVals, genv)
	case alSym("bytes-u32"):
		return xaeBBytesU32(argVals, genv)
	case alSym("bytes-u64"):
		return xaeBBytesU64(argVals, genv)
	case alSym("bytes-concat"):
		return xaeBBytesConcat(argVals, genv)
	case alSym("bytes-patch-u32"):
		return xaeBBytesPatchU32(argVals, genv)
	case alSym("bytes-u32-at"):
		return xaeBBytesU32At(argVals, genv)
	case alSym("bytes-u64-at"):
		return xaeBBytesU64At(argVals, genv)
	case alSym("char-code-at"):
		return xaeBCharCodeAt(argVals, genv)
	case alSym("string-eq-at"):
		return xaeBStringEqAt(argVals, genv)
	case alSym("string-find"):
		return xaeBStringFind(argVals, genv)
	case alSym("string-join"):
		return xaeBStringJoin(argVals, genv)
	case alSym("pidp"):
		return xaeBPidp(argVals, genv)
	default:
		return xaeDispatchPure2(bname, argVals, genv)
	}
}

// Unwraps a host-guarded leaf builtin result #(ok #(xae-ok-sentinel v ng)) or unwinds evaluator/host errors cleanly.
func xaeUnwrapGuardMv(tr any) (any, any) {
	if (vecp(tr) && alEq(alAt(tr, 0), alSym("ok"))) {
		res := alAt(tr, 1)
		if (vecp(res) && (alLen(res) == 3) && alEq(alAt(res, 0), xaeOkSentinel)) {
			return alAt(res, 1), alAt(res, 2)
		} else {
			alReturnVal(res)
		}
	} else {
		return xaeRaiseNonl(alAt(tr, 1))
	}
}

// Dispatches leaf effectful and host-throwing builtins returning (values result new-genv) for guarded execution.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeDispatchLeaf(bname any, argVals any, genv any) any {
	__xar_case_k := bname
	switch __xar_case_k {
	case alSym("read-file"):
		return alValues(xaeBReadFile(argVals, genv), genv)
	case alSym("mmap-file"):
		return alValues(xaeBReadFile(argVals, genv), genv)
	case alSym("write-file"):
		return alValues(xaeBWriteFile(argVals, genv), genv)
	case alSym("write-stdout"):
		return alValues(xaeBWriteStdout(argVals, genv), genv)
	case alSym("append-file"):
		return alValues(xaeBAppendFile(argVals, genv), genv)
	case alSym("read-line"):
		return alValues(xaeBReadLine(argVals, genv), genv)
	case alSym("bytes-write-file"):
		return alValues(xaeBBytesWriteFile(argVals, genv), genv)
	case alSym("spawn"):
		return alValues(xaeBSpawn(argVals, genv), genv)
	case alSym("make-pid"):
		return alValues(xaeBMakePid(argVals, genv), genv)
	case alSym("send"):
		return alValues(xaeBSend(argVals, genv), genv)
	case alSym("recv"):
		return xaeBRecv(argVals, genv)
	case alSym("recv-timeout"):
		return xaeBRecvTimeout(argVals, genv)
	case alSym("monitor"):
		return alValues(xaeBMonitor(argVals, genv), genv)
	case alSym("node-listen"):
		return xaeBNodeListen(argVals, genv)
	case alSym("node-connect"):
		return xaeBNodeConnect(argVals, genv)
	case alSym("sys-stat"):
		return alValues(xaeBSysStat(argVals, genv), genv)
	case alSym("sys-lstat"):
		return alValues(xaeBSysLstat(argVals, genv), genv)
	case alSym("sys-readlink"):
		return alValues(xaeBSysReadlink(argVals, genv), genv)
	case alSym("sys-getcwd"):
		return alValues(xaeBSysGetcwd(argVals, genv), genv)
	case alSym("sys-mkdir"):
		return alValues(xaeBSysMkdir(argVals, genv), genv)
	case alSym("sys-rename"):
		return alValues(xaeBSysRename(argVals, genv), genv)
	case alSym("sys-unlink"):
		return alValues(xaeBSysUnlink(argVals, genv), genv)
	case alSym("sys-readdir"):
		return alValues(xaeBSysReaddir(argVals, genv), genv)
	case alSym("sys-exec"):
		return alValues(xaeBSysExec(argVals, genv), genv)
	case alSym("proc-spawn"):
		return alValues(xaeBProcSpawn(argVals, genv), genv)
	case alSym("proc-write"):
		return alValues(xaeBProcWrite(argVals, genv), genv)
	case alSym("proc-read-line"):
		return alValues(xaeBProcReadLine(argVals, genv), genv)
	case alSym("proc-wait"):
		return alValues(xaeBProcWait(argVals, genv), genv)
	default:
		return alValues(xaeDispatchPure1(bname, argVals, genv), genv)
	}
}

// Preserve native builder errors, translating the host representation of interpreter-only wrapper values.
// local
// !caps: !try
func xaeDispatchStrbuf(bname AlSym, args []any, genv any) any {
	r := xaTry(
		func() any {
			return alCatchReturn(func() any {
					return []any{xaeOkSentinel, xaeDispatchPure1(bname, args, genv), genv}
				})
		},
	)
	prefix := "strbuf: expected builder, got "
	if (alEq(alAt(r, 0), alSym("err")) && alTruthy(xaeStrPfxP(alAt(r, 1), prefix))) {
		return xaeRaiseNonl(alCat(prefix, xaeTypeName(alHead(args)), "\n"))
	} else {
		return xaeUnwrapGuardMv(r)
	}
}

// Top-level builtin dispatcher guarding leaf effectful and host-throwing builtins with xa-try while keeping recursion
// unclamped. An effectful builtin first checks the running function's capability context (`xae-caps-check`).
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeDispatchBuiltin(bname any, argVals any, genv any) any {
	xaeCapsCheck(bname, argVals, genv)
	return xaeDispatchBuiltinGo(bname, argVals, genv)
}

// Builtin dispatch proper, after the capability check.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeDispatchBuiltinGo(bname any, argVals any, genv any) any {
	__xar_case_k := bname
	switch __xar_case_k {
	case alSym("funcall"):
		return xaeBFuncall(argVals, genv)
	case alSym("apply"):
		return xaeBApply(argVals, genv)
	case alSym("cli-args"):
		return alValues(xaeBCliArgs(argVals, genv), genv)
	case alSym("print"):
		return alValues(xaeBPrint(argVals, genv), genv)
	case alSym("print-err"):
		return alValues(xaeBPrintErr(argVals, genv), genv)
	case alSym("self"):
		return alValues(xaeBSelf(argVals, genv), genv)
	case alSym("sys-argv"):
		return alValues(xaeBSysArgv(argVals, genv), genv)
	case alSym("sys-time-ns"):
		return alValues(xaeBSysTimeNs(argVals, genv), genv)
	case alSym("sys-wall-seconds"):
		return alValues(xaeBSysWallSeconds(argVals, genv), genv)
	case alSym("xa-jit-call"):
		return alValues(xaeBXaJitCall(argVals, genv), func() any { if alEq(alAt(genv, 17), alSym("plain-maps")) { return alPut(genv, 17, nil) }; return genv }())
	case alSym("pmap"):
		return xaeBPmap(argVals, genv)
	case alSym("xa-try"):
		v, ng := xaeBXaTry(argVals, genv)
		return alValues(v, xaeGenvWithCaps(ng, xaeGenvCaps(genv)))
	case alSym("pmap-vec"):
		return xaeBPmapVec(argVals, genv)
	case alSym("pfold"):
		return xaeBPfold(argVals, genv)
	case alSym("map-fold"):
		return xaeBMapFold(argVals, genv)
	case alSym("force"):
		return xaeBForce(argVals, genv)
	case alSym("strbuf-new"), alSym("strbuf-len"), alSym("strbuf-push-byte!"), alSym("strbuf-push-str!"), alSym("strbuf-push-slice!"), alSym("strbuf-push-i64!"), alSym("strbuf-push-backref!"), alSym("strbuf-to-str"), alSym("strbuf-clear!"), alSym("strbuf-push-u16!"), alSym("strbuf-push-u32!"), alSym("strbuf-push-u56!"), alSym("strbuf-push-u64!"), alSym("strbuf-push-f64!"), alSym("strbuf-push-f32!"):
		return xaeDispatchStrbuf(bname, argVals, genv)
	case alSym("read-file"), alSym("mmap-file"), alSym("write-file"), alSym("write-stdout"), alSym("append-file"), alSym("read-line"), alSym("bytes-write-file"), alSym("spawn"), alSym("make-pid"), alSym("send"), alSym("recv"), alSym("recv-timeout"), alSym("monitor"), alSym("node-listen"), alSym("node-connect"), alSym("sys-stat"), alSym("sys-lstat"), alSym("sys-readlink"), alSym("sys-getcwd"), alSym("sys-mkdir"), alSym("sys-rename"), alSym("sys-unlink"), alSym("sys-readdir"), alSym("sys-exec"), alSym("proc-spawn"), alSym("proc-write"), alSym("proc-read-line"), alSym("proc-wait"), alSym("f64"), alSym("f64->int"), alSym("int"), alSym("string-to-number"), alSym("f64->str"), alSym("f64sqrt"), alSym("f64-floor"), alSym("f64-ceil"), alSym("f64-trunc"), alSym("f64-fma"), alSym("f32-fma"), alSym("f16-bits->f32"), alSym("f32->f16-bits"), alSym("f64-vec-from-list"), alSym("f64-vec-dot"), alSym("f64-vec-add"), alSym("f64-vec-mul"), alSym("f64-vec-scale"), alSym("f64-vec-axpy"), alSym("i64-vec-make"), alSym("i64-vec-from-list"), alSym("i64-vec-sum"), alSym("f32-vec-make"), alSym("f32-vec-from-list"), alSym("f32-vec-dot"), alSym("f32-vec-add"), alSym("f32-vec-scale"), alSym("i32-vec-make"), alSym("i32-vec-from-list"), alSym("i32-vec-sum"), alSym("u8-vec-make"), alSym("u8-vec-from-list"), alSym("u8-vec-sum"), alSym("bytes-byte"), alSym("bytes-u32"), alSym("bytes-u64"), alSym("bytes-concat"), alSym("bytes-patch-u32"), alSym("bytes-u32-at"), alSym("bytes-u64-at"), alSym("bytes-i64-at"), alSym("bytes-xxh32"), alSym("bytes-xxh64"), alSym("bytes-xxh64-low"), alSym("f64-vec-make"), alSym("vec-make"), alSym("f64->bits"), alSym("bits->f64"), alSym("i64-popcnt"), alSym("i64-ctz"), alSym("i64-clz"), alSym("crc32-ieee-str"), alSym("crc32-ieee-u8-vec"), alSym("adler32-update"), alSym("adler32-combine"), alSym("u8-vec-u16-at"), alSym("u8-vec-u32-at"), alSym("u8-vec-u56-at"), alSym("u8-vec-set-u16"), alSym("u8-vec-set-u32"), alSym("u8-vec-set-u56"), alSym("u8-vec-copy"), alSym("u8-vec-fill"), alSym("u8-vec-eq-range"), alSym("u64"), alSym("u64->i64"), alSym("u64-not"), alSym("u64-bswap"), alSym("u64+"), alSym("u64-"), alSym("u64*"), alSym("u64-mulhi"), alSym("u64-div"), alSym("u64-rem"), alSym("u64-add-carry"), alSym("u64-sub-borrow"), alSym("u64-and"), alSym("u64-or"), alSym("u64-xor"), alSym("u64-shl"), alSym("u64-shr"), alSym("u64-sar"), alSym("u64-rotl"), alSym("u64-rotr"), alSym("u64="), alSym("u64<"), alSym("u64<="), alSym("u64>"), alSym("u64>="), alSym("sha256"), alSym("hmac-sha256"), alSym("bytes-sha256-slice"):
		if (xaeGenvTryDepth(genv) > 0) {
			return xaeDispatchLeaf(bname, argVals, genv)
		} else {
			return xaeUnwrapGuardMv(
				xaTry(
					func() any {
						return alCatchReturn(func() any {
								v, ng := xaeDispatchLeaf(bname, argVals, genv)
								return []any{xaeOkSentinel, v, ng}
							})
					},
				),
			)
		}
	default:
		return alValues(xaeDispatchPure1(bname, argVals, genv), genv)
	}
}

// Registers a list of builtin symbol names as descriptor closures in the global binding map.
func xaeRegBuiltins(m XaeSymMap, specs XaeSymList) XaeSymMap {
	if (specs == nil) {
		return m
	} else {
		sym := alHead(specs)
		return xaeRegBuiltins(alPut(m, sym, xaeMakeBuiltin(sym)), alTail(specs))
	}
}

// Constructs a fresh full evaluator genv populated with all 115+ builtins and child-actor flag.
// Populates a symbol-to-integer dispatch table from a static alternating `#(sym code ...)` vector.
// local
func xaePutSymCodes(v []any, i int64, n int64, m map[AlSym]int64) map[AlSym]int64 {
	if (i >= n) {
		return m
	} else {
		return xaePutSymCodes(v, alWrap((i + 2)), n, alPut(m, alAt(v, i), alAt(v, alWrap((i + 1)))))
	}
}

// Builds the O(1) symbol-to-opcode map stored in `genv` slot 19 for `xae-eval-special-d`.
// local
func xaeMakeSpecialMap() map[AlSym]int64 {
	v := alCons(alSym("byte"), alCons(1, alCons(alSym("mod"), alCons(2, alCons(alSym("*"), alCons(3, alCons(alSym("<"), alCons(4, alCons(alSym(">"), alCons(5, alCons(alSym("<="), alCons(6, alCons(alSym(">="), alCons(7, alCons(alSym("cadr"), alCons(8, alCons(alSym("cddr"), alCons(9, alCons(alSym("nth"), alCons(10, alCons(alSym("numberp"), alCons(11, alCons(alSym("symbolp"), alCons(12, alCons(alSym("pairp"), alCons(13, alCons(alSym("stringp"), alCons(14, alCons(alSym("equal"), alCons(15, alCons(alSym("map-get"), alCons(16, alCons(alSym("get"), alCons(16, alCons(alSym("map-put"), alCons(17, alCons(alSym("fx*"), alCons(18, alCons(alSym("list"), alCons(19, alCons(alSym("null"), alCons(20, alCons(alSym("not"), alCons(20, alCons(alSym("eq"), alCons(21, alCons(alSym("funcall"), alCons(22, alCons(alSym("apply"), alCons(23, alCons(alSym("f64+"), alCons(24, alCons(alSym("f64-"), alCons(25, alCons(alSym("fx>"), alCons(26, alCons(alSym("fx<="), alCons(27, alCons(alSym("fx>="), alCons(28, alCons(alSym("quote"), alCons(29, alCons(alSym("ffi-callback"), alCons(30, alCons(alSym("par-let"), alCons(31, alCons(alSym("values"), alCons(32, alCons(alSym("mv-let"), alCons(33, alCons(alSym("bind"), alCons(33, alCons(alSym("progn"), alCons(34, alCons(alSym("with-arena"), alCons(35, alCons(alSym("and"), alCons(36, alCons(alSym("or"), alCons(37, alCons(alSym("cond"), alCons(38, alCons(alSym("case"), alCons(39, alCons(alSym("lambda"), alCons(40, alCons(alSym("let*"), alCons(41, alCons(alSym("future"), alCons(42, alCons(alSym("quasiquote"), alCons(43, alCons(alSym("unquote"), alCons(44, alCons(alSym("unquote-splicing"), alCons(45, alCons(alSym("->>"), alCons(46, alCons(alSym("defvar"), alCons(47, alCons(alSym("setq"), alCons(47, alCons(alSym("while"), alCons(47, alCons(alSym("catch-return"), alCons(48, alCons(alSym("return-val"), alCons(49, alCons(alSym("export"), alCons(50, alCons(alSym("defun"), alCons(51, alCons(alSym("defun-local"), alCons(51, alCons(alSym("def"), alCons(51, alCons(alSym("def-"), alCons(51, alCons(alSym("extern-c"), alCons(51, alCons(alSym("export-c"), alCons(51, alCons(alSym("defstruct"), alCons(51, alCons(alSym("struct"), alCons(51, alCons(alSym("data"), alCons(51, alCons(alSym("trait"), alCons(51, alCons(alSym("impl"), alCons(51, alCons(alSym("pack-dyn"), alCons(52, alCons(alSym("__xae_b_tcon_chk"), alCons(53, alCons(alSym("__xae_b_ref_all"), alCons(54, alCons(alSym("__xae_b_nt_ok_p"), alCons(55, alCons(alSym("newtype"), alCons(56, alCons(alSym("match"), alCons(57, alCons(alSym("recv-match"), alCons(58, alCons(alSym("if-some"), alCons(59, alCons(alSym("when-some"), alCons(59, alCons(alSym("if-match"), alCons(60, alCons(alSym("when-match"), alCons(60, alCons(alSym("module"), alCons(61, alCons(alSym("import"), alCons(62, []any{
		63,
		alSym("__xae_b_vec"),
		64,
		alSym("__xae_b_vecp"),
		64,
		alSym("__xae_b_vec-len"),
		64,
		alSym("__xae_b_vec-ref"),
		64,
		alSym("__xae_b_vec-set"),
		64,
		alSym("__xae_b_plain-vec-p"),
		64,
		alSym("__xae_b_raw-f64-struct-p"),
		64,
		alSym("__xae_b_raw-i64-struct-p"),
		64,
		alSym("__xae_b_eq"),
		64,
		alSym("__xae_b_fx="),
		64,
		alSym("__xae_b_fx>="),
		64,
		alSym("__xae_b_fx<"),
		64,
		alSym("__xae_b_fx-"),
		64,
		alSym("__xae_b_fx+"),
		64,
		alSym("__xae_b_>="),
		64,
		alSym("__xae_b_<"),
		64,
		alSym("__xae_b_numberp"),
		64,
		alSym("fxshl"),
		65,
		alSym("fxshr"),
		65,
	}))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))))
	return xaePutSymCodes(v, 0, alLen(v), map[any]any{})
}

// Constructs a fresh evaluator environment with all builtins, capability mask, and slot-19 special-form opcode map.
func xaeMakeEnvEx(isChild bool) []any {
	m0 := map[any]any{}
	m1 := xaeRegBuiltins(
		m0,
		[]any{
			alSym("cons"),
			alSym("car"),
			alSym("cdr"),
			alSym("cadr"),
			alSym("cddr"),
			alSym("caar"),
			alSym("cdar"),
			alSym("list"),
			alSym("null"),
			alSym("not"),
			alSym("pairp"),
			alSym("symbolp"),
			alSym("stringp"),
			alSym("numberp"),
			alSym("integerp"),
			alSym("fixnump"),
			alSym("functionp"),
			alSym("eq"),
			alSym("equal"),
			alSym("append"),
			alSym("reverse"),
			alSym("length"),
			alSym("nth"),
			alSym("elt"),
			alSym("assoc"),
			alSym("member"),
			alSym("+"),
			alSym("-"),
			alSym("*"),
			alSym("/"),
			alSym("mod"),
			alSym("<"),
			alSym(">"),
			alSym("<="),
			alSym(">="),
			alSym("="),
			alSym("string-length"),
			alSym("string-ref"),
			alSym("substring"),
			alSym("string-append"),
			alSym("string-downcase"),
			alSym("sha256"),
			alSym("hmac-sha256"),
			alSym("bytes-sha256-slice"),
			alSym("char-code"),
			alSym("string-to-symbol"),
			alSym("symbol-to-string"),
			alSym("string-to-number"),
			alSym("number-to-string"),
			alSym("funcall"),
			alSym("apply"),
			alSym("read-file"),
			alSym("mmap-file"),
			alSym("write-file"),
			alSym("write-stdout"),
			alSym("append-file"),
			alSym("read-line"),
			alSym("cli-args"),
			alSym("format-sexp"),
			alSym("format-program"),
			alSym("parse-lisp"),
			alSym("print"),
			alSym("print-err"),
			alSym("error"),
		},
	)
	m2 := xaeRegBuiltins(
		m1,
		[]any{
			alSym("vec"),
			alSym("vec-ref"),
			alSym("vec-set"),
			alSym("vec-len"),
			alSym("vecp"),
			alSym("make-map"),
			alSym("map-get"),
			alSym("map-put"),
			alSym("map-del"),
			alSym("map-has"),
			alSym("map-len"),
			alSym("map-keys"),
			alSym("mapp"),
			alSym("bytes-byte"),
			alSym("bytes-u32"),
			alSym("bytes-u64"),
			alSym("bytes-concat"),
			alSym("bytes-patch-u32"),
			alSym("bytes-write-file"),
			alSym("bytes-u32-at"),
			alSym("bytes-u64-at"),
			alSym("char-code-at"),
			alSym("string-eq-at"),
			alSym("string-find"),
			alSym("string-join"),
			alSym("fx+"),
			alSym("fx-"),
			alSym("fx*"),
			alSym("fx/"),
			alSym("fxmod"),
			alSym("fx<"),
			alSym("fx>"),
			alSym("fx<="),
			alSym("fx>="),
			alSym("fx="),
			alSym("fxand"),
			alSym("fxor"),
			alSym("fxxor"),
			alSym("fxshl"),
			alSym("fxshr"),
			alSym("spawn"),
			alSym("self"),
			alSym("pidp"),
			alSym("make-pid"),
			alSym("send"),
			alSym("recv"),
			alSym("recv-timeout"),
			alSym("monitor"),
			alSym("node-listen"),
			alSym("node-connect"),
			alSym("xa-jit-call"),
			alSym("sys-argv"),
			alSym("sys-stat"),
			alSym("sys-lstat"),
			alSym("sys-readlink"),
			alSym("sys-getcwd"),
			alSym("sys-mkdir"),
			alSym("sys-rename"),
			alSym("sys-unlink"),
			alSym("sys-time-ns"),
			alSym("sys-wall-seconds"),
			alSym("sys-readdir"),
			alSym("sys-exec"),
			alSym("proc-spawn"),
			alSym("proc-write"),
			alSym("proc-read-line"),
			alSym("proc-wait"),
			alSym("pmap"),
			alSym("pmap-vec"),
			alSym("pfold"),
			alSym("force"),
			alSym("futurep"),
			alSym("bytes-skip-ws"),
			alSym("bytes-scan-atom"),
			alSym("bytes-find-byte"),
			alSym("bytes-find-non-ascii"),
			alSym("bytes-find-html-special"),
			alSym("bytes-i64-at"),
			alSym("bytes-find-byte-in"),
			alSym("bytes-find-json-special"),
			alSym("bytes-skip-json-ws"),
			alSym("bytes-span-eq"),
			alSym("strbuf-new"),
			alSym("strbufp"),
			alSym("strbuf-len"),
			alSym("strbuf-push-byte!"),
			alSym("strbuf-push-str!"),
			alSym("strbuf-push-slice!"),
			alSym("strbuf-push-i64!"),
			alSym("strbuf-push-backref!"),
			alSym("strbuf-to-str"),
			alSym("strbuf-clear!"),
			alSym("slice"),
			alSym("slicep"),
			alSym("slice-len"),
			alSym("slice-ref"),
			alSym("slice-to-string"),
			alSym("slice-to-symbol"),
			alSym("slice-eq"),
			alSym("map-from-pairs"),
			alSym("map-merge"),
			alSym("map-fold"),
			alSym("f64-vec-from-list"),
			alSym("f64-vec-len"),
			alSym("f64-vec-ref"),
			alSym("f64-vec-set"),
			alSym("f64-vec-dot"),
			alSym("f64-vec-add"),
			alSym("f64-vec-mul"),
			alSym("f64-vec-scale"),
			alSym("f64-vec-sum"),
			alSym("f64-vecp"),
			alSym("f64-vec-axpy"),
			alSym("i64-vec-make"),
			alSym("i64-vec-from-list"),
			alSym("i64-vec-len"),
			alSym("i64-vec-ref"),
			alSym("i64-vec-set"),
			alSym("i64-vec-sum"),
			alSym("i64-vecp"),
			alSym("f32-vec-make"),
			alSym("f32-vec-from-list"),
			alSym("f32-vecp"),
			alSym("f32-vec-len"),
			alSym("f32-vec-ref"),
			alSym("f32-vec-set"),
			alSym("f32-vec-dot"),
			alSym("f32-vec-add"),
			alSym("f32-vec-scale"),
			alSym("f32-vec-sum"),
			alSym("i32-vec-make"),
			alSym("i32-vec-from-list"),
			alSym("i32-vecp"),
			alSym("i32-vec-len"),
			alSym("i32-vec-ref"),
			alSym("i32-vec-set"),
			alSym("i32-vec-add"),
			alSym("i32-vec-dot"),
			alSym("i32-vec-sum"),
			alSym("u8-vec-make"),
			alSym("u8-vec-from-list"),
			alSym("u8-vecp"),
			alSym("u8-vec-len"),
			alSym("u8-vec-ref"),
			alSym("u8-vec-set"),
			alSym("u8-vec-copy-str"),
			alSym("u8-vec-copy-str-2d"),
			alSym("u8-vec-blit-2d"),
			alSym("u8-vec-find"),
			alSym("u8-vec-sum"),
			alSym("f64"),
			alSym("f64->int"),
			alSym("f64->str"),
			alSym("f64p"),
			alSym("f64+"),
			alSym("f64-"),
			alSym("f64*"),
			alSym("f64/"),
			alSym("f64sqrt"),
			alSym("f64-floor"),
			alSym("f64-ceil"),
			alSym("f64-trunc"),
			alSym("f64<"),
			alSym("f64>"),
			alSym("f64="),
			alSym("f64-fma"),
			alSym("f32-fma"),
			alSym("f16-bits->f32"),
			alSym("f32->f16-bits"),
			alSym("pvec-empty"),
			alSym("pvecp"),
			alSym("pvec-len"),
			alSym("pvec-ref"),
			alSym("pvec-set"),
			alSym("pvec-push"),
			alSym("xa-pvec-ok-p"),
			alSym("xa-pvec-len"),
			alSym("xa-pvec-ref"),
			alSym("xa-std-parse-lisp-try"),
			alSym("map"),
			alSym("len"),
			alSym("at"),
			alSym("put"),
			alSym("str"),
			alSym("sym"),
			alSym("int"),
			alSym("cat"),
			alSym("sub"),
			alSym("byte"),
			alSym("xa-try"),
			alSym("get"),
			alSym("has"),
			alSym("del"),
			alSym("map-get-or"),
			alSym("get-or"),
			alSym("vec-get-or"),
			alSym("pvec-get-or"),
			alSym("list-head-or"),
			alSym("try-parse-lisp"),
			alSym("ffi-null-ptr"),
			alSym("ffi-ptr-null?"),
			alSym("ffi-ptr-add"),
			alSym("ffi-read-bytes"),
			alSym("ffi-write-bytes"),
			alSym("ffi-find-json-special"),
			alSym("ffi-skip-json-ws"),
			alSym("ffi-read-str"),
			alSym("ffi-read-cstr"),
			alSym("ffi-read-i64"),
			alSym("ffi-read-i64-fx"),
			alSym("ffi-write-i64"),
			alSym("ffi-read-i32"),
			alSym("ffi-read-u32"),
			alSym("ffi-write-i32"),
			alSym("ffi-read-f64"),
			alSym("ffi-write-f64"),
			alSym("ffi-read-f32"),
			alSym("ffi-write-f32"),
			alSym("ffi-read-u32-be"),
			alSym("ffi-write-u32-be"),
			alSym("ffi-read-u64-be"),
			alSym("ffi-write-u64-be"),
			alSym("ffi-span-eq"),
			alSym("ffi-memeq"),
			alSym("ffi-copy-at"),
			alSym("ffi-scan-copy-json-str"),
			alSym("ffi-parse-i64-to"),
			alSym("ffi-parse-f64-to"),
			alSym("ffi-read-leb128-to"),
			alSym("ffi-read-zigzag-to"),
			alSym("ffi-read-zigzag-array"),
			alSym("ffi-write-leb128"),
			alSym("ffi-write-zigzag"),
			alSym("ffi-write-zigzag-from"),
			alSym("ffi-write-zigzag-array"),
			alSym("ffi-write-i64-dec"),
			alSym("ffi-read-u8"),
			alSym("ffi-write-u8"),
			alSym("ffi-memcpy"),
			alSym("ffi-memset"),
			alSym("ffi-read-f64-vec"),
			alSym("ffi-read-f64-vec-into!"),
			alSym("ffi-write-f64-vec"),
			alSym("ffi-read-i64-vec"),
			alSym("ffi-write-i64-vec"),
			alSym("ffi-f64-dot-ptr"),
			alSym("ffi-f64-dot-norm-ptr"),
			alSym("ffi-alloc-buf"),
			alSym("ffi-free-buf"),
			alSym("ffi-state-get"),
			alSym("ffi-state-set"),
			alSym("ffi-secret-alloc"),
			alSym("ffi-zeroize!"),
			alSym("secret-slot-from-ffi"),
			alSym("ffi-aes128-gcm-seal"),
			alSym("ffi-aes128-gcm-open"),
			alSym("ffi-aes256-gcm-seal"),
			alSym("ffi-aes256-gcm-open"),
			alSym("ffi-chacha20-poly1305-seal"),
			alSym("ffi-chacha20-poly1305-open"),
			alSym("ffi-sha256"),
			alSym("ffi-hmac-sha256"),
			alSym("sys-fd-read-ptr"),
			alSym("sys-fd-read-exact-ptr"),
			alSym("sys-fd-write-ptr"),
			alSym("sys-fd-read-bytes"),
			alSym("sys-fd-write-bytes"),
		},
	)
	return []any{
		xaeT21RegBuiltins(xaeWordRegBuiltins(m2)),
		0,
		map[any]any{},
		map[any]any{},
		isChild,
		map[any]any{},
		nil,
		alCons(alSym("env-id"), isChild),
		0,
		nil,
		nil,
		alCons(0, map[any]any{}),
		nil,
		0,
		0,
		0,
		0,
		nil,
		xaeCapsAll(),
		xaeMakeSpecialMap(),
	}
}

// Removes a list of keys from a map (used to strip impure builtins from macro environments).
func xaeDelSyms[K any, V any](m map[K]V, syms []K) map[K]V {
	if (syms == nil) {
		return m
	} else {
		return xaeDelSyms(alDel(m, alHead(syms)), alTail(syms))
	}
}

// Constructs a sandboxed pure evaluator environment for macro expansion by stripping all IO/FS/net/actor/JIT builtins.
func xaeMakePureEnv() []any {
	env := xaeMakeEnvEx(nil)
	bm := xaeDelSyms(
		xaeGenvBindings(env),
		[]any{
			alSym("read-file"),
			alSym("mmap-file"),
			alSym("write-file"),
			alSym("write-stdout"),
			alSym("append-file"),
			alSym("read-line"),
			alSym("cli-args"),
			alSym("print"),
			alSym("print-err"),
			alSym("bytes-write-file"),
			alSym("spawn"),
			alSym("self"),
			alSym("make-pid"),
			alSym("send"),
			alSym("recv"),
			alSym("recv-timeout"),
			alSym("monitor"),
			alSym("node-listen"),
			alSym("node-connect"),
			alSym("xa-jit-call"),
			alSym("sys-argv"),
			alSym("sys-stat"),
			alSym("sys-lstat"),
			alSym("sys-readlink"),
			alSym("sys-getcwd"),
			alSym("sys-mkdir"),
			alSym("sys-rename"),
			alSym("sys-unlink"),
			alSym("sys-time-ns"),
			alSym("sys-wall-seconds"),
			alSym("sys-readdir"),
			alSym("sys-exec"),
			alSym("proc-spawn"),
			alSym("proc-write"),
			alSym("proc-read-line"),
			alSym("proc-wait"),
			alSym("xa-try"),
			alSym("ffi-ptr-add"),
			alSym("ffi-read-bytes"),
			alSym("ffi-write-bytes"),
			alSym("ffi-read-str"),
			alSym("ffi-read-cstr"),
			alSym("ffi-find-json-special"),
			alSym("ffi-skip-json-ws"),
			alSym("ffi-read-i64"),
			alSym("ffi-read-i64-fx"),
			alSym("ffi-write-i64"),
			alSym("ffi-read-i32"),
			alSym("ffi-read-u32"),
			alSym("ffi-write-i32"),
			alSym("ffi-read-f64"),
			alSym("ffi-write-f64"),
			alSym("ffi-read-f32"),
			alSym("ffi-write-f32"),
			alSym("ffi-read-u32-be"),
			alSym("ffi-write-u32-be"),
			alSym("ffi-read-u64-be"),
			alSym("ffi-write-u64-be"),
			alSym("ffi-span-eq"),
			alSym("ffi-memeq"),
			alSym("ffi-copy-at"),
			alSym("ffi-scan-copy-json-str"),
			alSym("ffi-parse-i64-to"),
			alSym("ffi-parse-f64-to"),
			alSym("ffi-read-leb128-to"),
			alSym("ffi-read-zigzag-to"),
			alSym("ffi-read-zigzag-array"),
			alSym("ffi-write-leb128"),
			alSym("ffi-write-zigzag"),
			alSym("ffi-write-zigzag-from"),
			alSym("ffi-write-zigzag-array"),
			alSym("ffi-write-i64-dec"),
			alSym("ffi-read-u8"),
			alSym("ffi-write-u8"),
			alSym("ffi-memcpy"),
			alSym("ffi-memset"),
			alSym("ffi-read-f64-vec"),
			alSym("ffi-read-f64-vec-into!"),
			alSym("ffi-write-f64-vec"),
			alSym("ffi-read-i64-vec"),
			alSym("ffi-write-i64-vec"),
			alSym("ffi-f64-dot-ptr"),
			alSym("ffi-f64-dot-norm-ptr"),
			alSym("ffi-alloc-buf"),
			alSym("ffi-free-buf"),
			alSym("ffi-state-get"),
			alSym("ffi-state-set"),
			alSym("ffi-secret-alloc"),
			alSym("ffi-zeroize!"),
			alSym("secret-slot-from-ffi"),
			alSym("ffi-aes128-gcm-seal"),
			alSym("ffi-aes128-gcm-open"),
			alSym("ffi-aes256-gcm-seal"),
			alSym("ffi-aes256-gcm-open"),
			alSym("ffi-chacha20-poly1305-seal"),
			alSym("ffi-chacha20-poly1305-open"),
			alSym("ffi-sha256"),
			alSym("ffi-hmac-sha256"),
			alSym("sys-fd-read-ptr"),
			alSym("sys-fd-read-exact-ptr"),
			alSym("sys-fd-write-ptr"),
			alSym("sys-fd-read-bytes"),
			alSym("sys-fd-write-bytes"),
		},
	)
	return alNarrow[[]any](alPut(xaeGenvWithBindings(env, bm), 7, alCons(alSym("pure-env"), nil)))
}

// Constructs a fresh top-level evaluator environment with default (non-contract-checking) settings.
func xaeMakeEnv() []any {
	return xaeMakeEnvEx(nil)
}

// Contracts (requires/ensures/decreases/refinements) are only checked when
// enabled (CLI --check-contracts), matching the compiled default.
func xaeMakeEnvCt() []any {
	return xaeGenvWithCtr(xaeMakeEnvEx(nil), true)
}

// Strips a single trailing newline from a caught host runtime error string for clean CLI reporting.
func xaeStripTrailingNl(s string) string {
	n := alLen(s)
	if ((n > 0) && (alAt(s, alWrap((n - 1))) == 10)) {
		return alSub(s, 0, alWrap((n - 1)))
	} else {
		return s
	}
}

// Evaluates Alien source inside catch-return with host-guarded parsing and builtins, returning (values ok-p val-or-err new-genv).
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeTryRunEx(src string, genv []any) any {
	res := alCatchReturn(func() any {
		ptr := xaTry(
			func() any {
				return alCatchReturn(func() any {
						return []any{xaeOkSentinel, xaeParseLisp(src)}
					})
			},
		)
		forms := func() any {
			if (vecp(ptr) && alEq(alAt(ptr, 0), alSym("ok"))) {
				pr := alAt(ptr, 1)
				if (vecp(pr) && (alLen(pr) == 2) && alEq(alAt(pr, 0), xaeOkSentinel)) {
					return alAt(pr, 1)
				} else {
					alReturnVal(pr)
				}
			} else {
				return xaeRaiseNonl(alAt(ptr, 1))
			}
		}()
		v, ng := xaeEvalProgram(forms, genv)
		return []any{xaeOkSentinel, v, ng}
	})
	if (vecp(res) && (alLen(res) == 3) && alEq(alAt(res, 0), xaeOkSentinel)) {
		return alValues(true, alAt(res, 1), alAt(res, 2))
	} else if (pairp(res) && alEq(alHead(res), xaeErrSentinel)) {
		return alValues(nil, xaeStripTrailingNl(xaeErrText(alTail(res))), genv)
	} else {
		return alValues(nil, "Uncaught return-val outside catch-return", genv)
	}
}

// Returns (cons t value) on success, or (cons nil err-msg) on interpreter error.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeTryRun(src string, genv []any) XaeTryRes {
	ok, v, _ := xaeTryRunEx(src, genv)
	return alCons(ok, v)
}

// Invokes a named global function with pre-parsed args inside catch-return, returning (t . val) or (nil . err).
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeTryCall(genv []any, fnName string, callArgs []any) XaeTryRes {
	res := alCatchReturn(func() any {
		fn := xaeEnvLookup(alSym(fnName), nil, genv)
		v, _ := xaeApplyTail(fn, callArgs, genv)
		return alCons(xaeOkSentinel, xaeSingle(v))
	})
	if (pairp(res) && alEq(alHead(res), xaeOkSentinel)) {
		return alCons(true, alTail(res))
	} else if (pairp(res) && alEq(alHead(res), xaeErrSentinel)) {
		return alCons(nil, xaeStripTrailingNl(xaeErrText(alTail(res))))
	} else {
		return alCons(nil, "Uncaught return-val outside catch-return")
	}
}

// Parses the CLI --args string and validates it is a single proper list S-expression.
func xaeTryParseArgs(argsStr string) XaeTryRes {
	res := alCatchReturn(func() any {
		forms := xaeParseLisp(argsStr)
		if (pairp(forms) && (alTail(forms) == nil)) {
			al := alHead(forms)
			xaeCheckProperList(al, "cli --args")
			return alCons(xaeOkSentinel, al)
		} else {
			return xaeRaise("--args must be a single proper list S-expression")
		}
	})
	if (pairp(res) && alEq(alHead(res), xaeOkSentinel)) {
		return alCons(true, alTail(res))
	} else {
		return alCons(nil, xaeErrText(alTail(res)))
	}
}

