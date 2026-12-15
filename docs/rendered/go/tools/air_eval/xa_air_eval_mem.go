// [Alien pure view (go) | 191 fns, 0 structs | 4 effectful]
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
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

// Initial virtual heap bump pointer (0x10000000) above the raw data segment.
func xaireHpInit() int64 {
	return 268435456
}

// Initializes the simulated Thread Context map with nursery bounds, caps-mask, and virtual stack pointer.
func xaireTcInit() XaaeMemMap {
	tc := map[any]any{}
	tc_2 := alPut(tc, 0, 0)
	tc_3 := alPut(tc_2, 16, 268435456)
	tc_4 := alPut(tc_3, 24, 268500992)
	tc_5 := alPut(tc_4, 32, 65536)
	tc_6 := alPut(tc_5, 200, 0)
	tc_7 := alPut(tc_6, 208, 0)
	tc_8 := alPut(tc_7, 216, 0)
	tc_9 := alPut(tc_8, 496, 1023)
	tc_10 := alPut(tc_9, 65496, 0)
	tc_11 := alPut(tc_10, -1, 268500992)
	tc_12 := alPut(tc_11, -2, 536870912)
	return tc_12
}

// Encodes a runtime value into its 64-bit tagged Alien machine word representation (nil=7, t=19, fixnum<<3, href|tag).
func xaireValToWord64(v any) any {
	if alTruthy(xaireTagHeadP(v, alSym("xaire-href"))) {
		return xaireUwrap((nth(1, v) + nth(2, v)), 64)
	} else if alTruthy(xaireTagHeadP(v, alSym("xaire-ptr"))) {
		return nth(1, v)
	} else if alTruthy(xaireTagHeadP(v, alSym("xaire-i64"))) {
		return xaireUwrap(nth(1, v), 64)
	} else if alTruthy(xaireTagHeadP(v, alSym("xaire-f64"))) {
		return xaireF64ToBits(nth(1, v))
	} else if alTruthy(xaireTagHeadP(v, alSym("xaire-b1"))) {
		if alTruthy(nth(1, v)) {
			return 1
		} else {
			return 0
		}
	} else if (v == nil) {
		return 7
	} else if alEq(v, true) {
		return 19
	} else if alTruthy(xaireFixnumP(v)) {
		return xaireUwrap((v * 8), 64)
	} else if f64p(v) {
		return xaireF64ToBits(v)
	} else {
		return 0
	}
}

// Decodes a 64-bit tagged Alien machine word back into nil, t, a signed fixnum, or a tagged heap href.
func xaireWord64ToVal(u64 any) any {
	tg := alMod(u64, 8)
	if (u64 == 7) {
		return nil
	} else if (u64 == 19) {
		return true
	} else if (tg == 0) {
		return alDiv(xaireI64Wrap(u64), 8)
	} else {
		return xaireMkHref((u64 - tg), tg)
	}
}

// Decode as a signed word, then arithmetically shift past the three tag bits.
// This also discards nonzero tag bits on inputs that were not already aligned.
func xaireFixWordToVal(w any) any {
	n := xaireI64Wrap(w)
	if alTruthy(xaireFixnumP(n)) {
		return alShr(n, 3)
	} else {
		return alDiv(n, 8)
	}
}

// Extracts a 64-bit unsigned integer from a virtual-memory word cell (wraw, wval, or bare int).
func xaireWordAsU64(w any) any {
	if (w == nil) {
		return 0
	} else if alTruthy(xaireTagHeadP(w, alSym("wraw"))) {
		return nth(1, w)
	} else if alTruthy(xaireTagHeadP(w, alSym("wval"))) {
		return xaireValToWord64(nth(1, w))
	} else if numberp(w) {
		return xaireUwrap(w, 64)
	} else {
		return 0
	}
}

// Extracts a boxed runtime value from a virtual-memory word cell, preserving host objects stored as wval.
func xaireWordAsVal(w any) any {
	if (w == nil) {
		return nil
	} else if alTruthy(xaireTagHeadP(w, alSym("wval"))) {
		return nth(1, w)
	} else if alTruthy(xaireTagHeadP(w, alSym("wraw"))) {
		return xaireWord64ToVal(nth(1, w))
	} else if numberp(w) {
		return xaireWord64ToVal(xaireUwrap(w, 64))
	} else {
		return w
	}
}

// Reads a single byte from an arbitrary byte address inside the 8-byte-aligned word memory map.
func xaireReadByte(mem XaaeMemMap, addr any) int64 {
	off := alMod(addr, 8)
	waddr := (addr - off)
	u := xaireWordAsU64(alGet(mem, waddr))
	return alMod(alDiv(u, xairePow2((off * 8))), 256)
}

// Updates a single byte inside an 8-byte word cell, converting the touched word into raw wraw bits.
func xaireWriteByte(mem XaaeMemMap, addr any, b any) XaaeMemMap {
	off := alMod(addr, 8)
	waddr := (addr - off)
	u := xaireWordAsU64(alGet(mem, waddr))
	sh := xairePow2((off * 8))
	oldb := alMod(alDiv(u, sh), 256)
	nu := ((u - (oldb * sh)) + (alMod(b, 256) * sh))
	return alNarrow[XaaeMemMap](alPut(mem, waddr, []any{alSym("wraw"), nu}))
}

// Tail-recursively reads n little-endian bytes from virtual memory into an unsigned integer.
func xaireReadBytesLeLoop(mem XaaeMemMap, addr any, i int64, n int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		b := xaireReadByte(mem, (addr + i))
		return xaireReadBytesLeLoop(mem, addr, alWrap((i + 1)), n, (acc + (b * xairePow2((i * 8)))))
	}
}

// Tail-recursively writes the low n little-endian bytes of an unsigned integer into virtual memory.
func xaireWriteBytesLeLoop(mem XaaeMemMap, addr any, u any, i int64, n int64) XaaeMemMap {
	if (i >= n) {
		return mem
	} else {
		return xaireWriteBytesLeLoop(
			xaireWriteByte(mem, (addr + i), alMod(u, 256)),
			addr,
			alDiv(u, 256),
			alWrap((i + 1)),
			n,
		)
	}
}

// Loads a typed AIR value (val, ptr, f64, f32, b1, i64..i8) from virtual memory, preserving wval on aligned val loads.
func xaireMemLoad(mem XaaeMemMap, addr any, ty any) any {
	if (alEqual(ty, "val") && (alMod(addr, 8) == 0)) {
		return xaireWordAsVal(alGet(mem, addr))
	} else if alEqual(ty, "val") {
		return xaireWord64ToVal(xaireReadBytesLeLoop(mem, addr, 0, 8, 0))
	} else if alEqual(ty, "ptr") {
		u := func() any { if (alMod(addr, 8) == 0) { return xaireWordAsU64(alGet(mem, addr)) }; return xaireReadBytesLeLoop(mem, addr, 0, 8, 0) }()
		return xaireMkPtr(u)
	} else if alEqual(ty, "f64") {
		u := func() any { if (alMod(addr, 8) == 0) { return xaireWordAsU64(alGet(mem, addr)) }; return xaireReadBytesLeLoop(mem, addr, 0, 8, 0) }()
		return xaireMkF64(xaireBitsToF64(u))
	} else if alEqual(ty, "f32") {
		u := xaireReadBytesLeLoop(mem, addr, 0, 4, 0)
		return xaireMkF64(xaireBits32ToF64(u))
	} else if alEqual(ty, "b1") {
		b := xaireReadByte(mem, addr)
		return xaireMkB1((!(b == 0)))
	} else if alEqual(ty, "i64") {
		u := func() any { if (alMod(addr, 8) == 0) { return xaireWordAsU64(alGet(mem, addr)) }; return xaireReadBytesLeLoop(mem, addr, 0, 8, 0) }()
		return xaireMkI64(u)
	} else if (alEqual(ty, "i32") || alEqual(ty, "i16") || alEqual(ty, "i8")) {
		w := xaireTypeBits(ty)
		nb := alDiv(w, 8)
		u := xaireReadBytesLeLoop(mem, addr, 0, nb, 0)
		return xaireMkIntTyped(u, ty)
	} else {
		return xaireMkI64(xaireReadBytesLeLoop(mem, addr, 0, 8, 0))
	}
}

// Stores a typed AIR value into virtual memory, using wval for aligned val stores and little-endian bytes otherwise.
func xaireMemStore(mem XaaeMemMap, addr any, ty any, v any) XaaeMemMap {
	if (alEqual(ty, "val") && (alMod(addr, 8) == 0)) {
		return alNarrow[XaaeMemMap](alPut(mem, addr, []any{alSym("wval"), v}))
	} else if alEqual(ty, "val") {
		return xaireWriteBytesLeLoop(mem, addr, xaireValToWord64(v), 0, 8)
	} else if alEqual(ty, "ptr") {
		u := xaireUwrap(xaireUnwrapInt(v), 64)
		if (alMod(addr, 8) == 0) {
			return alNarrow[XaaeMemMap](alPut(mem, addr, []any{alSym("wraw"), u}))
		} else {
			return xaireWriteBytesLeLoop(mem, addr, u, 0, 8)
		}
	} else if alEqual(ty, "f64") {
		u := xaireF64ToBits(xaireUnwrapF64(v))
		if (alMod(addr, 8) == 0) {
			return alNarrow[XaaeMemMap](alPut(mem, addr, []any{alSym("wraw"), u}))
		} else {
			return xaireWriteBytesLeLoop(mem, addr, u, 0, 8)
		}
	} else if alEqual(ty, "f32") {
		u := xaireF64ToBits32(xaireUnwrapF64(v))
		return xaireWriteBytesLeLoop(mem, addr, u, 0, 4)
	} else if alEqual(ty, "b1") {
		return xaireWriteByte(mem, addr, func() any { if alTruthy(xaireB1TrueP(v)) { return 1 }; return 0 }())
	} else if alEqual(ty, "i64") {
		u := xaireUwrap(xaireUnwrapInt(v), 64)
		if (alMod(addr, 8) == 0) {
			return alNarrow[XaaeMemMap](alPut(mem, addr, []any{alSym("wraw"), u}))
		} else {
			return xaireWriteBytesLeLoop(mem, addr, u, 0, 8)
		}
	} else if (alEqual(ty, "i32") || alEqual(ty, "i16") || alEqual(ty, "i8")) {
		w := xaireTypeBits(ty)
		nb := alDiv(w, 8)
		u := xaireUwrap(xaireUnwrapInt(v), w)
		return xaireWriteBytesLeLoop(mem, addr, u, 0, nb)
	} else {
		return xaireWriteBytesLeLoop(mem, addr, xaireUwrap(xaireUnwrapInt(v), 64), 0, 8)
	}
}

// Validates that the stored value matches the float or integer/pointer memory type before calling xaire-mem-store.
func xaireMemStoreSafe(mem XaaeMemMap, addr any, ty any, v any, op string) any {
	if (alEqual(ty, "f64") || alEqual(ty, "f32")) {
		fv := xaireUnwrapF64(v)
		if f64p(fv) {
			return alValues(true, xaireMemStore(mem, addr, ty, v))
		} else {
			return alValues(nil, []any{alSym("trap"), "type", alCat(op, ": expected f64 for ", alCat(ty, " store"))})
		}
	} else if (alEqual(ty, "ptr") ||
		alEqual(ty, "i64") ||
		alEqual(ty, "i32") ||
		alEqual(ty, "i16") ||
		alEqual(ty, "i8")) {
		iv := xaireUnwrapInt(v)
		if numberp(iv) {
			return alValues(true, xaireMemStore(mem, addr, ty, v))
		} else {
			return alValues(nil, []any{alSym("trap"), "type", alCat(op, ": expected int/ptr for ", alCat(ty, " store"))})
		}
	} else {
		return alValues(true, xaireMemStore(mem, addr, ty, v))
	}
}

// Checks whether the 8-byte word containing an address belongs to a dead arena generation, trapping on UAF.
func xaireCheckAddrLive(addr any, deadGens XaaeGenSet, allocGens XaaeIntMap) (any, any) {
	aligned := (addr - alMod(addr, 8))
	agen := alGet(allocGens, aligned)
	if (numberp(agen) && alHas(deadGens, agen)) {
		return nil, []any{
			alSym("trap"),
			"arena-use-after-free",
			alCat("access to dead arena address 0x", xaireToHex(addr)),
		}
	} else {
		return true, addr
	}
}

// Extracts an effective base address from a ptr, tag-folded href (base + tag), or int and verifies arena liveness.
func xaireBaseAddr(base any, deadGens XaaeGenSet, allocGens XaaeIntMap) (any, any) {
	ok, dv := xaireDeref(base, deadGens)
	if (ok == nil) {
		return nil, dv
	} else {
		addr := func() any {
			if alTruthy(xaireTagHeadP(dv, alSym("xaire-ptr"))) {
				return nth(1, dv)
			} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) {
				return (nth(1, dv) + nth(2, dv))
			} else if numberp(dv) {
				return dv
			} else {
				return nil
			}
		}()
		if (addr == nil) {
			return nil, []any{alSym("trap"), "type", alCat("expected ptr/val address, got ", xaireFormatVal(base))}
		} else {
			return xaireCheckAddrLive(addr, deadGens, allocGens)
		}
	}
}

// Forward word-granularity copy loop preserving wval boxed entries when src, dst, and length are 8-byte aligned.
func xaireMemcpyWordsLoop(mem XaaeMemMap, dst any, src any, i any, n any) XaaeMemMap {
	if (i >= n) {
		return mem
	} else {
		w := alGet(mem, (src + i))
		nm := func() any { if (w == nil) { return alDel(mem, (dst + i)) }; return alPut(mem, (dst + i), w) }()
		return xaireMemcpyWordsLoop(nm, dst, src, (i + 8), n)
	}
}

// Zero-initializes 8-byte words across an allocated stack buffer for l.alloca.
func xaireZeroMemLoop(mem XaaeMemMap, base any, off int64, limit int64) XaaeMemMap {
	if (off >= limit) {
		return mem
	} else {
		return xaireZeroMemLoop(alPut(mem, (base + off), []any{alSym("wraw"), 0}), base, (off + 8), limit)
	}
}

// Backward word-granularity copy loop preserving wval entries for overlapping aligned regions.
func xaireMemcpyWordsRevLoop(mem XaaeMemMap, dst any, src any, i any) XaaeMemMap {
	if (i < 0) {
		return mem
	} else {
		w := alGet(mem, (src + i))
		nm := func() any { if (w == nil) { return alDel(mem, (dst + i)) }; return alPut(mem, (dst + i), w) }()
		return xaireMemcpyWordsRevLoop(nm, dst, src, (i - 8))
	}
}

// Forward byte-by-byte memory copy loop for unaligned transfers.
func xaireMemcpyLoop(mem XaaeMemMap, dst any, src any, i any, n any) XaaeMemMap {
	if (i >= n) {
		return mem
	} else {
		b := xaireReadByte(mem, (src + i))
		return xaireMemcpyLoop(xaireWriteByte(mem, (dst + i), b), dst, src, (i + 1), n)
	}
}

// Backward byte-by-byte memory copy loop handling overlapping unaligned transfers safely.
func xaireMemcpyRevLoop(mem XaaeMemMap, dst any, src any, i any) XaaeMemMap {
	if (i < 0) {
		return mem
	} else {
		b := xaireReadByte(mem, (src + i))
		return xaireMemcpyRevLoop(xaireWriteByte(mem, (dst + i), b), dst, src, (i - 1))
	}
}

// Copies n bytes in virtual memory, preserving wval objects on aligned copies and handling overlap safely.
func xaireMemcpy(mem XaaeMemMap, dst any, src any, n any) XaaeMemMap {
	if (n <= 0) {
		return mem
	} else if ((alMod(dst, 8) == 0) && (alMod(src, 8) == 0) && (alMod(n, 8) == 0)) {
		if ((dst > src) && (dst < (src + n))) {
			return xaireMemcpyWordsRevLoop(mem, dst, src, (n - 8))
		} else {
			return xaireMemcpyWordsLoop(mem, dst, src, 0, n)
		}
	} else if ((dst > src) && (dst < (src + n))) {
		return xaireMemcpyRevLoop(mem, dst, src, (n - 1))
	} else {
		return xaireMemcpyLoop(mem, dst, src, 0, n)
	}
}

// Tail-recursive byte fill loop implementing AIR-L l.memset.
func xaireMemsetLoop(mem XaaeMemMap, dst any, bytev any, i any, n any) XaaeMemMap {
	if (i >= n) {
		return mem
	} else {
		return xaireMemsetLoop(xaireWriteByte(mem, (dst + i), bytev), dst, bytev, (i + 1), n)
	}
}

// Wraps a successful parser result as (t . value).
func xaireOk(v any) XaaeParseRes {
	return alCons(true, v)
}

// Wraps a parser failure diagnostic as (nil . message).
func xaireErr(msg string) XaaeParseRes {
	return alCons(nil, msg)
}

// Tests whether a parser result pair represents an error.
func xaireErrP(r XaaeParseRes) bool {
	return (alHead(r) == nil)
}

// Tail-recursively maps an effect-polymorphic fallible parser function over a list, short-circuiting on the first error.
// !caps: !e
func xaireParseMapLoop[A any](parseFn func(A) XaaeParseRes, xs []A, acc XaaeAnyList) XaaeParseRes {
	if (xs == nil) {
		return xaireOk(reverse(acc))
	} else {
		r := parseFn(alHead(xs))
		if alTruthy(xaireErrP(r)) {
			return r
		} else {
			return xaireParseMapLoop(parseFn, alTail(xs), alCons(alTail(r), acc))
		}
	}
}

// Parses S-expressions non-trappingly via `try-parse-lisp` (skipping an optional `#!` shebang),
// returning `(t . forms)` on success or `(nil . msg)` on syntax error.
func xaireSafeParseLisp(src string) XaaeParseRes {
	r := tryParseLisp(src)
	if alEq(alVecRef(r, 0), alSym("ok")) {
		return xaireOk(alVecRef(r, 1))
	} else {
		return xaireErr(alVecRef(r, 1))
	}
}

// Recognizes valid AIR scalar type names (val, i64/i32/i16/i8, f64/f32, ptr, b1).
func xaireScalarTypeP(ty any) bool {
	return (alEqual(ty, "val") ||
		alEqual(ty, "i64") ||
		alEqual(ty, "i32") ||
		alEqual(ty, "i16") ||
		alEqual(ty, "i8") ||
		alEqual(ty, "f64") ||
		alEqual(ty, "f32") ||
		alEqual(ty, "ptr") ||
		alEqual(ty, "b1"))
}

// Recognizes valid SIMD vector lane element types (i64..i8, f64, f32).
func xaireVecElemP(ty any) bool {
	return (alEqual(ty, "i64") ||
		alEqual(ty, "i32") ||
		alEqual(ty, "i16") ||
		alEqual(ty, "i8") ||
		alEqual(ty, "f64") ||
		alEqual(ty, "f32"))
}

// Parses an AIR scalar type name or SIMD vector type form `(v|vec ELEM LANES)`.
func xaireParseType(form any) XaaeParseRes {
	if symbolp(form) {
		s := alStr(form)
		if alTruthy(xaireScalarTypeP(s)) {
			return xaireOk(s)
		} else {
			return xaireErr(alCat("invalid type ", s))
		}
	} else if stringp(form) {
		if alTruthy(xaireScalarTypeP(form)) {
			return xaireOk(form)
		} else {
			return xaireErr(alCat("invalid type ", form))
		}
	} else if (pairp(form) && alTruthy(xaireProperListP(form)) && (xaireListLen(form) == 3)) {
		hd := xaireIdentStr(alHead(form))
		el := xaireIdentStr(nth(1, form))
		lanes := nth(2, form)
		if ((alEqual(hd, "v") || alEqual(hd, "vec")) &&
			stringp(el) &&
			alTruthy(xaireVecElemP(el)) &&
			numberp(lanes) &&
			(lanes >= 1) &&
			(lanes <= 65536)) {
			return xaireOk([]any{alSym("vec"), el, lanes})
		} else {
			return xaireErr("invalid vector type")
		}
	} else {
		return xaireErr("invalid type form")
	}
}

// Recognizes valid bare symbolic AIR §4.2 fact names (fix, nonzero, immutable, unique, young, noescape).
func xaireFactValidStrP(s any) bool {
	return (alEqual(s, "fix") ||
		alEqual(s, "nonzero") ||
		alEqual(s, "immutable") ||
		alEqual(s, "unique") ||
		alEqual(s, "young") ||
		alEqual(s, "noescape"))
}

// Parses a single AIR fact annotation: bare fact name or structured `(kind K)`, `(tag N)`, `(range LO HI)`, `(len-of V)`,
// and the W13-C claims `(len-lin K (C P) ...)` and `(shape NAME)`; the internal `(cert ...)` wrapper is rejected.
func xaireParseFact(form any) XaaeParseRes {
	if symbolp(form) {
		s := alStr(form)
		if alTruthy(xaireFactValidStrP(s)) {
			return xaireOk(s)
		} else {
			return xaireErr(alCat("invalid fact ", s))
		}
	} else if stringp(form) {
		if alTruthy(xaireFactValidStrP(form)) {
			return xaireOk(form)
		} else {
			return xaireErr(alCat("invalid fact ", form))
		}
	} else if (pairp(form) && alTruthy(xaireProperListP(form))) {
		hd := xaireIdentStr(alHead(form))
		n := xaireListLen(form)
		if (alEqual(hd, "kind") && (n == 2)) {
			k := xaireIdentStr(nth(1, form))
			if (stringp(k) && (alEqual(k, "list") || (!(xaireKindInfo(k) == nil)))) {
				return xaireOk([]any{"kind", k})
			} else {
				return xaireErr("invalid kind in fact")
			}
		} else if (alEqual(hd, "tag") && (n == 2)) {
			tg := nth(1, form)
			if (numberp(tg) && (tg >= 0) && (tg <= 7)) {
				return xaireOk([]any{"tag", tg})
			} else {
				return xaireErr("invalid tag in fact")
			}
		} else if (alEqual(hd, "range") && (n == 3)) {
			lo := nth(1, form)
			hi := nth(2, form)
			if (numberp(lo) && numberp(hi) && (lo <= hi)) {
				return xaireOk([]any{"range", lo, hi})
			} else {
				return xaireErr("invalid range in fact")
			}
		} else if (alEqual(hd, "len-of") && (n == 2)) {
			vn := xaireValIdentStr(nth(1, form))
			if stringp(vn) {
				return xaireOk([]any{"len-of", vn})
			} else {
				return xaireErr("invalid len-of in fact")
			}
		} else if (alEqual(hd, "len-is") && (n == 2)) {
			k := nth(1, form)
			if (numberp(k) && (!f64p(k)) && (k >= 0) && (k <= 1048576)) {
				return xaireOk([]any{"len-is", k})
			} else {
				return xaireErr("invalid len-is in fact")
			}
		} else if (alEqual(hd, "len-class") && (n == 2)) {
			c := xaireIdentStr(nth(1, form))
			if (stringp(c) && (alLen(c) > 0)) {
				return xaireOk([]any{"len-class", c})
			} else {
				return xaireErr("invalid len-class in fact")
			}
		} else if (alEqual(hd, "len-lin") && (n >= 2)) {
			return xaireParseLenLin(form)
		} else if (alEqual(hd, "shape") && (n == 2)) {
			nm := xaireIdentStr(nth(1, form))
			if (stringp(nm) && (alLen(nm) > 0)) {
				return xaireOk([]any{"shape", nm})
			} else {
				return xaireErr("invalid shape in fact")
			}
		} else if alEqual(hd, "cert") {
			return xaireErr("air-parse: reserved (cert ...) fact")
		} else {
			return xaireErr("invalid fact form")
		}
	} else {
		return xaireErr("invalid fact form")
	}
}

// Parses a W13-C `(len-lin K (C P) ...)` claim (Section 7.2 schema: integer `|K| < 2^40`, `K >= 0` without peers, at
// most 4 peer terms with `1 <= C <= 2^16` naming SSA values) into `("len-lin" K (C "P") ...)`; the claim is inert
// and only checked dynamically under `--check-facts`.
func xaireParseLenLin(form any) XaaeParseRes {
	k := nth(1, form)
	ts := xaireParseLenLinTerms(alTail(alTail(form)), nil)
	if (numberp(k) &&
		(!f64p(k)) &&
		(k < 1099511627776) &&
		(k > -1099511627776) &&
		(!(alEq(ts, alSym("bad")))) &&
		(pairp(ts) || (k >= 0)) &&
		(xaireListLen(ts) <= 4)) {
		return xaireOk(alCons("len-lin", alCons(k, ts)))
	} else {
		return xaireErr("invalid len-lin in fact")
	}
}

// `(C "P")` peer terms of a parsed `len-lin` form, or 'bad.
func xaireParseLenLinTerms(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(xs)) &&
		alTruthy(xaireProperListP(alHead(xs))) &&
		(xaireListLen(alHead(xs)) == 2) &&
		numberp(nth(0, alHead(xs))) &&
		(!(f64p(nth(0, alHead(xs))))) &&
		(nth(0, alHead(xs)) >= 1) &&
		(nth(0, alHead(xs)) <= 65536) &&
		stringp(xaireValIdentStr(nth(1, alHead(xs))))) {
		return xaireParseLenLinTerms(
			alTail(xs),
			alCons([]any{nth(0, alHead(xs)), xaireValIdentStr(nth(1, alHead(xs)))}, acc),
		)
	} else {
		return alSym("bad")
	}
}

// Tail-recursively parses a list of AIR fact annotations, short-circuiting on the first error.
func xaireParseFactsLoop(xs XaaeAnyList, acc XaaeAnyList) XaaeParseRes {
	return xaireParseMapLoop(xaireParseFact, xs, acc)
}

// Parses a function or block parameter as bare `name` (default val) or `(name type [facts...])`.
func xaireParseParam(form any) XaaeParseRes {
	if symbolp(form) {
		nm := xaireValIdentStr(form)
		if (nm == nil) {
			return xaireErr("invalid param name")
		} else {
			return xaireOk([]any{nm, "val", nil})
		}
	} else if (pairp(form) && alTruthy(xaireProperListP(form)) && (xaireListLen(form) >= 2)) {
		nm := xaireValIdentStr(alHead(form))
		if (nm == nil) {
			return xaireErr("invalid param name")
		} else {
			tr := xaireParseType(nth(1, form))
			if alTruthy(xaireErrP(tr)) {
				return tr
			} else {
				rest := alTail(alTail(form))
				if (rest == nil) {
					return xaireOk([]any{nm, alTail(tr), nil})
				} else if (alTail(rest) == nil) {
					f1 := alHead(rest)
					if (f1 == nil) {
						return xaireOk([]any{nm, alTail(tr), nil})
					} else {
						sfr := xaireParseFact(f1)
						if (!alTruthy(xaireErrP(sfr))) {
							return xaireOk([]any{nm, alTail(tr), []any{alTail(sfr)}})
						} else if (pairp(f1) && alTruthy(xaireProperListP(f1))) {
							lfr := xaireParseFactsLoop(f1, nil)
							if alTruthy(xaireErrP(lfr)) {
								return lfr
							} else {
								return xaireOk([]any{nm, alTail(tr), alTail(lfr)})
							}
						} else {
							return sfr
						}
					}
				} else {
					fr := xaireParseFactsLoop(rest, nil)
					if alTruthy(xaireErrP(fr)) {
						return fr
					} else {
						return xaireOk([]any{nm, alTail(tr), alTail(fr)})
					}
				}
			}
		}
	} else {
		return xaireErr("malformed parameter")
	}
}

// Parses a parameter list into `(name type facts)` triples.
func xaireParseParamsLoop(xs XaaeAnyList, acc XaaeAnyList) XaaeParseRes {
	return xaireParseMapLoop(xaireParseParam, xs, acc)
}

// Parses the return type list following `->` in a function signature.
func xaireParseRetsLoop(xs XaaeAnyList, acc XaaeAnyList) XaaeParseRes {
	return xaireParseMapLoop(xaireParseType, xs, acc)
}

// Checks whether a string uses the `#x...` / `#X...` 64-bit IEEE-754 hex float literal prefix.
func xaireHexImmP(s string) bool {
	n := alLen(s)
	if ((n < 3) || (n > 18)) {
		return nil
	} else {
		return ((alAt(s, 0) == 35) && ((alAt(s, 1) == 120) || (alAt(s, 1) == 88)))
	}
}

// Advances an index past contiguous ASCII decimal digits for float literal validation.
func xaireScanDigits(s string, i int64, n int64) int64 {
	if ((i >= n) || (alAt(s, i) < 48) || (alAt(s, i) > 57)) {
		return i
	} else {
		return xaireScanDigits(s, alWrap((i + 1)), n)
	}
}

// Validates decimal/scientific float literal syntax so invalid text traps cleanly before calling host `f64`.
func xaireFlLitValidP(s string) bool {
	n := alLen(s)
	c0 := func() any { if (n > 0) { return alAt(s, 0) }; return 0 }()
	i1 := func() any { if ((c0 == 45) || (c0 == 43)) { return 1 }; return 0 }()
	e1 := xaireScanDigits(s, i1, n)
	if (e1 == i1) {
		return nil
	} else {
		dot := ((e1 < n) && (alAt(s, e1) == 46))
		e2 := func() any { if alTruthy(dot) { return xaireScanDigits(s, alWrap((e1 + 1)), n) }; return e1 }()
		if (alTruthy(dot) && (e2 == alWrap((e1 + 1)))) {
			return nil
		} else {
			e3 := func() any {
				if ((e2 < n) && ((alAt(s, e2) == 101) || (alAt(s, e2) == 69))) {
					j := func() any {
						if ((alWrap((e2 + 1)) < n) &&
							((alAt(s, alWrap((e2 + 1))) == 45) || (alAt(s, alWrap((e2 + 1))) == 43))) {
							return alWrap((e2 + 2))
						} else {
							return alWrap((e2 + 1))
						}
					}()
					k := xaireScanDigits(s, j, n)
					if (k == j) {
						return -1
					} else {
						return k
					}
				} else {
					return e2
				}
			}()
			return (e3 == n)
		}
	}
}

// Parses a float token string supporting `#x` IEEE-754 bit patterns, +/-inf, nan, and validated decimal literals.
func xaireParseF64Str(s string) any {
	low := stringDowncase(s)
	if alTruthy(xaireHexImmP(s)) {
		u := xaireParseHex(alSub(s, 2, alLen(s)))
		if (u == nil) {
			return nil
		} else {
			return xaireBitsToF64(u)
		}
	} else if (alEqual(low, "inf") || alEqual(low, "+inf")) {
		return xaireF64Inf()
	} else if alEqual(low, "-inf") {
		return xaireF64Ninf()
	} else if alEqual(low, "nan") {
		return xaireF64Nan()
	} else if alTruthy(xaireFlLitValidP(s)) {
		return f64(s)
	} else {
		return nil
	}
}

// Parses the argument of an `(f ...)` immediate float operand into an `imm-f` AST node.
func xaireParseFOperand(v any) XaaeParseRes {
	if f64p(v) {
		return xaireOk([]any{alSym("imm-f"), v})
	} else if numberp(v) {
		return xaireOk([]any{alSym("imm-f"), f64(v)})
	} else if (symbolp(v) || stringp(v)) {
		s := func() any { if symbolp(v) { return alStr(v) }; return v }()
		fv := xaireParseF64Str(s)
		if f64p(fv) {
			return xaireOk([]any{alSym("imm-f"), fv})
		} else {
			return xaireErr(alCat("invalid float literal ", s))
		}
	} else {
		return xaireErr("invalid (f ...) operand")
	}
}

// Parses a non-block AIR operand: variable, literal, or tagged form (quote, i, f, sym, str, data, type, kind, fact, vec).
func xaireParseSimpleOp(form any) XaaeParseRes {
	if (form == nil) {
		return xaireOk([]any{alSym("imm-nil")})
	} else if alEqual(form, true) {
		return xaireOk([]any{alSym("imm-t")})
	} else if symbolp(form) {
		s := alStr(form)
		if (alLen(s) > 0) {
			return xaireOk([]any{alSym("var"), s})
		} else {
			return xaireErr("empty var name")
		}
	} else if numberp(form) {
		return xaireOk([]any{alSym("imm-i"), form})
	} else if f64p(form) {
		return xaireOk([]any{alSym("imm-f"), form})
	} else if stringp(form) {
		return xaireOk([]any{alSym("imm-str"), form})
	} else if (pairp(form) && alTruthy(xaireProperListP(form))) {
		hd := xaireIdentStr(alHead(form))
		n := xaireListLen(form)
		if (alEqual(hd, "quote") && (n == 2)) {
			return xaireOk([]any{alSym("imm-quote"), nth(1, form)})
		} else if (alEqual(hd, "i") && (n == 2) && numberp(nth(1, form))) {
			return xaireOk([]any{alSym("imm-i"), nth(1, form)})
		} else if (alEqual(hd, "f") && (n == 2)) {
			return xaireParseFOperand(nth(1, form))
		} else if (alEqual(hd, "sym") && (n == 2)) {
			v := nth(1, form)
			if symbolp(v) {
				return xaireOk([]any{alSym("imm-sym"), alStr(v)})
			} else if stringp(v) {
				return xaireOk([]any{alSym("imm-sym"), stringDowncase(v)})
			} else {
				return xaireErr("invalid (sym ...)")
			}
		} else if (alEqual(hd, "str") && (n == 2) && stringp(nth(1, form))) {
			return xaireOk([]any{alSym("imm-str"), nth(1, form)})
		} else if (alEqual(hd, "data") && (n == 2)) {
			lbl := xaireIdentStr(nth(1, form))
			if (lbl == nil) {
				return xaireErr("invalid (data ...)")
			} else {
				return xaireOk([]any{alSym("imm-data"), lbl})
			}
		} else if (alEqual(hd, "type") && (n == 2)) {
			tr := xaireParseType(nth(1, form))
			if alTruthy(xaireErrP(tr)) {
				return tr
			} else {
				return xaireOk([]any{alSym("imm-type"), alTail(tr)})
			}
		} else if (alEqual(hd, "kind") && (n == 2)) {
			k := xaireIdentStr(nth(1, form))
			if alTruthy(xaireGuardKindP(k)) {
				return xaireOk([]any{alSym("imm-kind"), k})
			} else {
				return xaireErr("unknown kind")
			}
		} else if (alEqual(hd, "fact") && (n == 2)) {
			fr := xaireParseFact(nth(1, form))
			if alTruthy(xaireErrP(fr)) {
				return fr
			} else {
				return xaireOk([]any{alSym("imm-fact"), alTail(fr)})
			}
		} else if (alEqual(hd, "v") || alEqual(hd, "vec")) {
			tr := xaireParseType(form)
			if alTruthy(xaireErrP(tr)) {
				return tr
			} else {
				return xaireOk([]any{alSym("imm-type"), alTail(tr)})
			}
		} else {
			return xaireErr("malformed operand form")
		}
	} else {
		return xaireErr("malformed operand")
	}
}

// Parses the edge-argument operand list of a block target reference.
func xaireParseBlkRefArgs(xs XaaeAnyList, acc XaaeAnyList) XaaeParseRes {
	return xaireParseMapLoop(xaireParseSimpleOp, xs, acc)
}

// Parses a block target reference `bname` or `(bname arg...)` into a `blk-ref` AST node.
func xaireParseBlkRef(form any) XaaeParseRes {
	if (symbolp(form) || stringp(form)) {
		bn := xaireIdentStr(form)
		if (bn == nil) {
			return xaireErr("empty block ref")
		} else {
			return xaireOk([]any{alSym("blk-ref"), bn, nil})
		}
	} else if (pairp(form) && alTruthy(xaireProperListP(form))) {
		bn := xaireIdentStr(alHead(form))
		if (bn == nil) {
			return xaireErr("empty block ref")
		} else {
			ar := xaireParseBlkRefArgs(alTail(form), nil)
			if alTruthy(xaireErrP(ar)) {
				return ar
			} else {
				return xaireOk([]any{alSym("blk-ref"), bn, alTail(ar)})
			}
		}
	} else {
		return xaireErr("malformed block ref")
	}
}

// Parse `(blk name ...)` specially; avoid walking other operand lists twice.
func xaireParseOperand(form any) XaaeParseRes {
	if (pairp(form) &&
		pairp(alTail(form)) &&
		alEqual(xaireIdentStr(alHead(form)), "blk") &&
		alTruthy(xaireProperListP(alTail(form)))) {
		return xaireParseBlkRef(alTail(form))
	} else {
		return xaireParseSimpleOp(form)
	}
}

// Tail-recursively parses a sequence of general AIR operands.
func xaireParseOpList(xs XaaeAnyList, acc XaaeAnyList) XaaeParseRes {
	return xaireParseMapLoop(xaireParseOperand, xs, acc)
}

// Identifies memory, atomic, and SIMD load/store ops that accept an optional leading type operand.
func xaireOpTakesType0P(op string) bool {
	return (alEqual(op, "l.load") ||
		alEqual(op, "l.load.imm") ||
		alEqual(op, "l.load.vol") ||
		alEqual(op, "l.store.vol") ||
		alEqual(op, "l.store") ||
		alEqual(op, "l.loadx") ||
		alEqual(op, "l.storex") ||
		alEqual(op, "l.load.acq") ||
		alEqual(op, "l.load.sc") ||
		alEqual(op, "l.store.rel") ||
		alEqual(op, "l.store.sc") ||
		alEqual(op, "l.cas") ||
		alEqual(op, "l.xchg") ||
		alEqual(op, "l.xadd") ||
		alEqual(op, "v.load") ||
		alEqual(op, "v.store"))
}

// Identifies call, closure, CPU, syscall, symbol-address, and trap ops whose first operand is a bare symbol name.
func xaireOpTakesSym0P(op string) bool {
	return (alEqual(op, "call") ||
		alEqual(op, "call.u") ||
		alEqual(op, "call.rt") ||
		alEqual(op, "call.ext") ||
		alEqual(op, "call.ext.raw") ||
		alEqual(op, "tailcall") ||
		alEqual(op, "tailcall.u") ||
		alEqual(op, "tailcall.rt") ||
		alEqual(op, "h.clo.new") ||
		alEqual(op, "l.cpu.has") ||
		alEqual(op, "l.sys") ||
		alEqual(op, "l.sym.addr") ||
		alEqual(op, "trap"))
}

// Tests whether a raw S-expression form is an explicit `(type ...)` wrapper or valid bare AIR type.
func xaireTypeFormP(x any) bool {
	return ((pairp(x) && alTruthy(xaireProperListP(x)) && alEqual(xaireIdentStr(alHead(x)), "type")) ||
		(!alTruthy(xaireErrP(xaireParseType(x)))))
}

// Parses a leading type operand (explicit `(type T)` or bare `T`) into an `imm-type` node.
func xaireParseTypeArg0(a0 any) XaaeParseRes {
	if (pairp(a0) && alTruthy(xaireProperListP(a0)) && alEqual(xaireIdentStr(alHead(a0)), "type")) {
		return xaireParseSimpleOp(a0)
	} else {
		tr := xaireParseType(a0)
		if alTruthy(xaireErrP(tr)) {
			return tr
		} else {
			return xaireOk([]any{alSym("imm-type"), alTail(tr)})
		}
	}
}

// Parses a leading bare symbol or string name as an `imm-sym` node, falling back to general operand parsing.
func xaireParseSymArg0(a0 any) XaaeParseRes {
	if (symbolp(a0) && (!(alEqual(a0, true)))) {
		s := alStr(a0)
		if (alLen(s) > 0) {
			return xaireOk([]any{alSym("imm-sym"), s})
		} else {
			return xaireErr("empty sym arg0")
		}
	} else if stringp(a0) {
		if (alLen(a0) > 0) {
			return xaireOk([]any{alSym("imm-sym"), a0})
		} else {
			return xaireErr("empty str arg0")
		}
	} else {
		return xaireParseOperand(a0)
	}
}

// Parses the kind operand of `h.is` / `h.check` (bare kind or `(kind K)`), including `fix`, `nil`, `number`, and `list`.
func xaireParseKindArg0(a0 any) XaaeParseRes {
	if (pairp(a0) && alTruthy(xaireProperListP(a0)) && alEqual(xaireIdentStr(alHead(a0)), "kind")) {
		return xaireParseSimpleOp(a0)
	} else {
		k := xaireIdentStr(a0)
		if alTruthy(xaireGuardKindP(k)) {
			return xaireOk([]any{alSym("imm-kind"), k})
		} else {
			return xaireErr("unknown kind")
		}
	}
}

// Parses the fact operand of `h.refine` (bare fact or `(fact F)`) into an `imm-fact` node.
func xaireParseFactArg(a1 any) XaaeParseRes {
	if (pairp(a1) && alTruthy(xaireProperListP(a1)) && alEqual(xaireIdentStr(alHead(a1)), "fact")) {
		return xaireParseSimpleOp(a1)
	} else {
		fr := xaireParseFact(a1)
		if alTruthy(xaireErrP(fr)) {
			return fr
		} else {
			return xaireOk([]any{alSym("imm-fact"), alTail(fr)})
		}
	}
}

// Parses a `switch` / `h.case` dispatch key (nil, t, int, symbol, string, or tagged `(i|sym|str ...)`).
func xaireParseSwKey(k any) XaaeParseRes {
	if (k == nil) {
		return xaireOk([]any{alSym("k-nil")})
	} else if alEq(k, true) {
		return xaireOk([]any{alSym("k-t")})
	} else if numberp(k) {
		return xaireOk([]any{alSym("k-int"), k})
	} else if symbolp(k) {
		return xaireOk([]any{alSym("k-sym"), alStr(k)})
	} else if stringp(k) {
		return xaireOk([]any{alSym("k-str"), k})
	} else if (pairp(k) && alTruthy(xaireProperListP(k)) && (xaireListLen(k) == 2)) {
		hd := xaireIdentStr(alHead(k))
		if (alEqual(hd, "i") && numberp(nth(1, k))) {
			return xaireOk([]any{alSym("k-int"), nth(1, k)})
		} else if alEqual(hd, "sym") {
			s := xaireIdentStr(nth(1, k))
			if stringp(s) {
				return xaireOk([]any{alSym("k-sym"), s})
			} else {
				return xaireErr("invalid switch key")
			}
		} else if (alEqual(hd, "str") && stringp(nth(1, k))) {
			return xaireOk([]any{alSym("k-str"), nth(1, k)})
		} else {
			return xaireErr("invalid switch key")
		}
	} else {
		return xaireErr("invalid switch key")
	}
}

// Distinguishes a single tagged switch key `(i|sym|str V)` from a grouped list of multiple keys sharing one arm.
func xaireSwKeyTagListP(k any) bool {
	return (pairp(k) &&
		alTruthy(xaireProperListP(k)) &&
		(xaireListLen(k) == 2) &&
		alTruthy(func() any {
			hd := xaireIdentStr(alHead(k))
			return (alEqual(hd, "i") || alEqual(hd, "sym") || alEqual(hd, "str"))
		}()))
}

// Expands a multi-key arm `((k1 k2 ...) target)` into individual `sw-arm` nodes targeting the same block.
func xaireParseSwKeyGroup(ks XaaeAnyList, bref any, acc XaaeAnyList) XaaeParseRes {
	if (ks == nil) {
		return xaireOk(reverse(acc))
	} else {
		kr := xaireParseSwKey(alHead(ks))
		if alTruthy(xaireErrP(kr)) {
			return kr
		} else {
			return xaireParseSwKeyGroup(alTail(ks), bref, alCons([]any{alSym("sw-arm"), alTail(kr), bref}, acc))
		}
	}
}

// Parses a single `(key-or-keys target)` arm of a `switch` or `h.case` dispatch.
func xaireParseSwArm(arm any) XaaeParseRes {
	if (!(pairp(arm) && alTruthy(xaireProperListP(arm)) && (xaireListLen(arm) == 2))) {
		return xaireErr("malformed switch arm")
	} else {
		kform := alHead(arm)
		br := xaireParseBlkRef(nth(1, arm))
		if alTruthy(xaireErrP(br)) {
			return br
		} else if (pairp(kform) && alTruthy(xaireProperListP(kform)) && (!alTruthy(xaireSwKeyTagListP(kform)))) {
			return xaireParseSwKeyGroup(kform, alTail(br), nil)
		} else {
			kr := xaireParseSwKey(kform)
			if alTruthy(xaireErrP(kr)) {
				return kr
			} else {
				return xaireOk([]any{[]any{alSym("sw-arm"), alTail(kr), alTail(br)}})
			}
		}
	}
}

// Parses switch arms in order and accumulates their flattened keys in reverse for a single final reversal.
func xaireParseSwArms(xs XaaeAnyList, revArms XaaeAnyList) XaaeParseRes {
	if (xs == nil) {
		return xaireOk(reverse(revArms))
	} else {
		ar := xaireParseSwArm(alHead(xs))
		if alTruthy(xaireErrP(ar)) {
			return ar
		} else {
			return xaireParseSwArms(alTail(xs), xaireRevAppend(alTail(ar), revArms))
		}
	}
}

// Checks whether every element of a list has the 2-element shape of a switch arm.
func xaireAllSwArmsP(xs XaaeAnyList) bool {
	return xaireListEvery(
		func(x any) bool {
			return (pairp(x) && alTruthy(xaireProperListP(x)) && (xaireListLen(x) == 2))
		},
		xs,
	)
}

// Detects grouped `((k1 b1) (k2 b2) ...)` switch-arm syntax without misclassifying a tagged `(i|sym|str ...)` operand.
func xaireGroupedSwArmsP(r1 any) bool {
	if (r1 == nil) {
		return true
	} else if (pairp(r1) && alTruthy(xaireProperListP(r1)) && alTruthy(xaireAllSwArmsP(r1))) {
		a0 := alHead(r1)
		hd := xaireIdentStr(alHead(a0))
		return (((!(alEqual(hd, "i"))) && (!(alEqual(hd, "sym"))) && (!(alEqual(hd, "str")))) ||
			pairp(nth(1, a0)))
	} else {
		return nil
	}
}

// Recognizes a `(default target)` clause in `switch` and `h.case`.
func xaireDefaultClauseP(x any) bool {
	return (pairp(x) &&
		alTruthy(xaireProperListP(x)) &&
		(xaireListLen(x) == 2) &&
		alEqual(xaireIdentStr(alHead(x)), "default"))
}

// Recognizes head tags of structured operands (i, f, sym, str, data, type, kind, fact, blk) to disambiguate flat `h.case` arms.
func xaireOpTagHdP(hd any) bool {
	return (alEqual(hd, "i") ||
		alEqual(hd, "f") ||
		alEqual(hd, "sym") ||
		alEqual(hd, "str") ||
		alEqual(hd, "data") ||
		alEqual(hd, "type") ||
		alEqual(hd, "kind") ||
		alEqual(hd, "fact") ||
		alEqual(hd, "blk"))
}

// Parses ungrouped `h.case` tail entries supporting `(default ...)`, `(key target)` arms, and bare trailing default targets.
func xaireParseHcaseFlat(xs XaaeAnyList, acc XaaeAnyList) XaaeParseRes {
	if (xs == nil) {
		return xaireOk(acc)
	} else {
		x := alHead(xs)
		rem := alTail(xs)
		if (pairp(x) && alTruthy(xaireProperListP(x)) && (xaireListLen(x) == 2)) {
			hd := xaireIdentStr(alHead(x))
			x1 := nth(1, x)
			if alEqual(hd, "default") {
				dr := xaireParseBlkRef(x1)
				if alTruthy(xaireErrP(dr)) {
					return dr
				} else {
					return xaireParseHcaseFlat(rem, xaireAppend(acc, []any{alTail(dr)}))
				}
			} else if (alTruthy(xaireOpTagHdP(hd)) && (!pairp(x1))) {
				or1 := xaireParseOperand(x)
				if alTruthy(xaireErrP(or1)) {
					return or1
				} else {
					return xaireParseHcaseFlat(rem, xaireAppend(acc, []any{alTail(or1)}))
				}
			} else {
				ar := xaireParseSwArm(x)
				if alTruthy(xaireErrP(ar)) {
					return ar
				} else {
					return xaireParseHcaseFlat(rem, xaireAppend(acc, alTail(ar)))
				}
			}
		} else if ((rem == nil) && (symbolp(x) || stringp(x))) {
			dr := xaireParseBlkRef(x)
			if alTruthy(xaireErrP(dr)) {
				return dr
			} else {
				return xaireParseHcaseFlat(rem, xaireAppend(acc, []any{alTail(dr)}))
			}
		} else {
			or1 := xaireParseOperand(x)
			if alTruthy(xaireErrP(or1)) {
				return or1
			} else {
				return xaireParseHcaseFlat(rem, xaireAppend(acc, []any{alTail(or1)}))
			}
		}
	}
}

// Parses the arm list and optional `(default ...)` clause of an `h.case` instruction or terminator.
func xaireParseHcaseTail(rest XaaeAnyList) XaaeParseRes {
	if (rest == nil) {
		return xaireOk(nil)
	} else {
		r1 := alHead(rest)
		tail := alTail(rest)
		if (alTruthy(xaireGroupedSwArmsP(r1)) &&
			((tail == nil) || alTruthy(xaireDefaultClauseP(alHead(tail))))) {
			ar := xaireParseSwArms(r1, nil)
			if alTruthy(xaireErrP(ar)) {
				return ar
			} else if (tail == nil) {
				return xaireOk(alTail(ar))
			} else {
				dr := xaireParseBlkRef(nth(1, alHead(tail)))
				rr := xaireParseOpList(alTail(tail), nil)
				if alTruthy(xaireErrP(dr)) {
					return dr
				} else if alTruthy(xaireErrP(rr)) {
					return rr
				} else {
					return xaireOk(xaireAppend(alTail(ar), alCons(alTail(dr), alTail(rr))))
				}
			}
		} else {
			return xaireParseHcaseFlat(rest, nil)
		}
	}
}

// Parses a leading type operand followed by ordinary operands for typed AIR-L instructions.
func xaireParseTyped0Rest(a0 any, rest XaaeAnyList) XaaeParseRes {
	r0 := xaireParseTypeArg0(a0)
	if alTruthy(xaireErrP(r0)) {
		return r0
	} else {
		rr := xaireParseOpList(rest, nil)
		if alTruthy(xaireErrP(rr)) {
			return rr
		} else {
			return xaireOk(alCons(alTail(r0), alTail(rr)))
		}
	}
}

// Parses a leading symbol operand followed by ordinary operands for named-target instructions.
func xaireParseSym0Rest(a0 any, rest XaaeAnyList) XaaeParseRes {
	r0 := xaireParseSymArg0(a0)
	if alTruthy(xaireErrP(r0)) {
		return r0
	} else {
		rr := xaireParseOpList(rest, nil)
		if alTruthy(xaireErrP(rr)) {
			return rr
		} else {
			return xaireOk(alCons(alTail(r0), alTail(rr)))
		}
	}
}

// Dispatches op-specific argument parsing rules (types, symbols, kinds, facts, TC slots, predicates, and `h.case`).
func xaireParseOpArgs(op string, rawArgs XaaeAnyList) XaaeParseRes {
	if (rawArgs == nil) {
		return xaireOk(nil)
	} else {
		a0 := alHead(rawArgs)
		rest := alTail(rawArgs)
		n := xaireListLen(rawArgs)
		if alTruthy(xaireOpTakesType0P(op)) {
			if alTruthy(xaireTypeFormP(a0)) {
				return xaireParseTyped0Rest(a0, rest)
			} else {
				return xaireParseOpList(rawArgs, nil)
			}
		} else if (alEqual(op, "l.tc.load") || alEqual(op, "l.tc.store")) {
			if (((alEqual(op, "l.tc.load") && (n >= 2)) || (alEqual(op, "l.tc.store") && (n >= 3))) &&
				alTruthy(xaireTypeFormP(a0))) {
				r0 := xaireParseTypeArg0(a0)
				r1 := xaireParseSymArg0(alHead(rest))
				rr := xaireParseOpList(alTail(rest), nil)
				if alTruthy(xaireErrP(r0)) {
					return r0
				} else if alTruthy(xaireErrP(r1)) {
					return r1
				} else if alTruthy(xaireErrP(rr)) {
					return rr
				} else {
					return xaireOk(alCons(alTail(r0), alCons(alTail(r1), alTail(rr))))
				}
			} else {
				return xaireParseSym0Rest(a0, rest)
			}
		} else if (alEqual(op, "l.store.wb") && (n == 4) && alTruthy(xaireTypeFormP(a0))) {
			return xaireParseTyped0Rest(a0, rest)
		} else if ((alEqual(op, "l.zext") ||
				alEqual(op, "l.sext") ||
				alEqual(op, "l.trunc") ||
				alEqual(op, "l.bitcast") ||
				alEqual(op, "v.broadcast") ||
				alEqual(op, "v.movemask") ||
				alEqual(op, "v.widen")) &&
			(n == 2) &&
			alTruthy(xaireTypeFormP(a0))) {
			return xaireParseTyped0Rest(a0, rest)
		} else if (alEqual(op, "v.extract") && (n == 3) && alTruthy(xaireTypeFormP(a0))) {
			return xaireParseTyped0Rest(a0, rest)
		} else if alTruthy(xaireOpTakesSym0P(op)) {
			return xaireParseSym0Rest(a0, rest)
		} else if (alEqual(op, "h.is") || alEqual(op, "h.check")) {
			r0 := xaireParseKindArg0(a0)
			rr := xaireParseOpList(rest, nil)
			if alTruthy(xaireErrP(r0)) {
				return r0
			} else if alTruthy(xaireErrP(rr)) {
				return rr
			} else {
				return xaireOk(alCons(alTail(r0), alTail(rr)))
			}
		} else if (alEqual(op, "h.refine") && (n == 2)) {
			r0 := xaireParseOperand(a0)
			r1 := xaireParseFactArg(nth(1, rawArgs))
			if alTruthy(xaireErrP(r0)) {
				return r0
			} else if alTruthy(xaireErrP(r1)) {
				return r1
			} else {
				return xaireOk([]any{alTail(r0), alTail(r1)})
			}
		} else if (alEqual(op, "h.catch.enter") && (n == 1)) {
			br1 := func() any { if (pairp(a0) && alTruthy(xaireProperListP(a0)) && alEqual(xaireIdentStr(alHead(a0)), "blk")) { return xaireParseBlkRef(alTail(a0)) }; return xaireParseBlkRef(a0) }()
			if alTruthy(xaireErrP(br1)) {
				return br1
			} else {
				return xaireOk([]any{alTail(br1)})
			}
		} else if (alEqual(op, "l.fcmp") &&
			(n == 3) &&
			(symbolp(a0) ||
				stringp(a0) ||
				(pairp(a0) && alTruthy(xaireProperListP(a0)) && alEqual(xaireIdentStr(alHead(a0)), "sym")))) {
			return xaireParseSym0Rest(a0, rest)
		} else if (alEqual(op, "v.reduce") &&
			((n == 2) || (n == 3)) &&
			(symbolp(a0) ||
				stringp(a0) ||
				(pairp(a0) && alTruthy(xaireProperListP(a0)) && alEqual(xaireIdentStr(alHead(a0)), "sym")))) {
			return xaireParseSym0Rest(a0, rest)
		} else if (alEqual(op, "l.fence") && (n == 1) && symbolp(a0)) {
			return xaireOk([]any{[]any{alSym("imm-sym"), alStr(a0)}})
		} else if (alEqual(op, "h.struct.new") || (alEqual(op, "h.struct.get") && (n == 3))) {
			k0 := xaireIdentStr(a0)
			if (stringp(k0) && (!(xaireKindInfo(k0) == nil))) {
				rr := xaireParseOpList(rest, nil)
				if alTruthy(xaireErrP(rr)) {
					return rr
				} else {
					return xaireOk(alCons([]any{alSym("imm-kind"), k0}, alTail(rr)))
				}
			} else {
				return xaireParseOpList(rawArgs, nil)
			}
		} else if alEqual(op, "h.case") {
			r0 := xaireParseOperand(a0)
			rr := xaireParseHcaseTail(rest)
			if alTruthy(xaireErrP(r0)) {
				return r0
			} else if alTruthy(xaireErrP(rr)) {
				return rr
			} else {
				return xaireOk(alCons(alTail(r0), alTail(rr)))
			}
		} else {
			return xaireParseOpList(rawArgs, nil)
		}
	}
}

// Identifies trailing instruction metadata clauses: `facts`, `src`, `ord`, `reuse`, `cap`, `eff`, `attr`.
func xaireClauseHeadP(x any) bool {
	if (pairp(x) && alTruthy(xaireProperListP(x))) {
		hd := xaireIdentStr(alHead(x))
		return (alEqual(hd, "facts") ||
			alEqual(hd, "src") ||
			alEqual(hd, "ord") ||
			alEqual(hd, "reuse") ||
			alEqual(hd, "cap") ||
			alEqual(hd, "eff") ||
			alEqual(hd, "attr"))
	} else {
		panic("non-exhaustive")
	}
}

// Peels recognized trailing metadata clauses off a reversed argument list, preserving operand order.
func xaireSplitTailClauses(revXs XaaeAnyList, clauses XaaeAnyList) struct{ Head XaaeAnyList; Tail XaaeAnyList } {
	if (pairp(revXs) && alTruthy(xaireClauseHeadP(alHead(revXs)))) {
		return xaireSplitTailClauses(alTail(revXs), alCons(alHead(revXs), clauses))
	} else {
		return struct{ Head XaaeAnyList; Tail XaaeAnyList }{Head: reverse(revXs), Tail: clauses}
	}
}

// Parses trailing metadata clauses into `(facts src attrs)` for instructions and terminators.
func xaireParseClauses(xs XaaeAnyList, facts XaaeAnyList, src any, attrs XaaeAnyList) XaaeParseRes {
	if (xs == nil) {
		return xaireOk([]any{facts, src, reverse(attrs)})
	} else {
		cl := alHead(xs)
		if (!(pairp(cl) && alTruthy(xaireProperListP(cl)))) {
			return xaireErr("malformed trailing clause")
		} else {
			hd := xaireIdentStr(alHead(cl))
			if alEqual(hd, "facts") {
				fr := xaireParseFactsLoop(alTail(cl), nil)
				if alTruthy(xaireErrP(fr)) {
					return fr
				} else {
					return xaireParseClauses(alTail(xs), xaireAppend(facts, alTail(fr)), src, attrs)
				}
			} else if alEqual(hd, "src") {
				return xaireParseClauses(alTail(xs), facts, nth(1, cl), attrs)
			} else if alEqual(hd, "ord") {
				return xaireParseClauses(
					alTail(xs),
					facts,
					src,
					alCons([]any{"ord", xaireIdentStr(nth(1, cl))}, attrs),
				)
			} else if alEqual(hd, "reuse") {
				rv := func() any { if (xaireListLen(cl) == 2) { return nth(1, cl) }; return true }()
				return xaireParseClauses(alTail(xs), facts, src, alCons([]any{"reuse", (!(rv == nil))}, attrs))
			} else if alEqual(hd, "attr") {
				return xaireParseClauses(
					alTail(xs),
					facts,
					src,
					alCons([]any{xaireIdentStr(nth(1, cl)), nth(2, cl)}, attrs),
				)
			} else {
				return xaireParseClauses(alTail(xs), facts, src, attrs)
			}
		}
	}
}

// Parses one SSA destination binding as `name` (default val) or `(name type)`.
func xaireParseDstSpec(spec any) XaaeParseRes {
	if (symbolp(spec) || stringp(spec)) {
		nm := xaireValIdentStr(spec)
		if (nm == nil) {
			return xaireErr("invalid dst name")
		} else {
			return xaireOk([]any{nm, "val"})
		}
	} else if (pairp(spec) && alTruthy(xaireProperListP(spec)) && (xaireListLen(spec) == 2)) {
		nm := xaireValIdentStr(alHead(spec))
		tr := xaireParseType(nth(1, spec))
		if (nm == nil) {
			return xaireErr("invalid dst name")
		} else if alTruthy(xaireErrP(tr)) {
			return tr
		} else {
			return xaireOk([]any{nm, alTail(tr)})
		}
	} else {
		return xaireErr("malformed dst spec")
	}
}

// Parses a list of SSA destination specifications for multi-result instructions.
func xaireParseDstsLoop(xs XaaeAnyList, acc XaaeAnyList) XaaeParseRes {
	return xaireParseMapLoop(xaireParseDstSpec, xs, acc)
}

// Disambiguates a single typed destination `(x i64)` from a 2-destination list `(x y)` where `y` is not a type.
func xaireSingleTypedDstP(dstForm any) bool {
	return (pairp(dstForm) &&
		alTruthy(xaireProperListP(dstForm)) &&
		(xaireListLen(dstForm) == 2) &&
		(!(xaireValIdentStr(alHead(dstForm)) == nil)) &&
		(!(alTruthy(xaireErrP(xaireParseType(nth(1, dstForm)))))))
}

// Parses the LHS destination specification of `(= dsts (op ...))` (empty, single bare/typed, or multi-result list).
func xaireParseDsts(dstForm any) XaaeParseRes {
	if (dstForm == nil) {
		return xaireOk(nil)
	} else if symbolp(dstForm) {
		nm := xaireValIdentStr(dstForm)
		if (nm == nil) {
			return xaireErr("invalid dst")
		} else {
			return xaireOk([]any{[]any{nm, "val"}})
		}
	} else if alTruthy(xaireSingleTypedDstP(dstForm)) {
		tr := xaireParseType(nth(1, dstForm))
		return xaireOk([]any{[]any{xaireValIdentStr(alHead(dstForm)), alTail(tr)}})
	} else if (pairp(dstForm) && alTruthy(xaireProperListP(dstForm))) {
		return xaireParseDstsLoop(dstForm, nil)
	} else {
		return xaireErr("malformed dst list")
	}
}

// Cache the opcode for case dispatch while retaining the spelling for traps and sub-operations.
// local
func xaireInstTag(head any, op *string) any {
	if symbolp(head) {
		return head
	} else if (op == nil) {
		return nil
	} else {
		tag := alSym(op)
		if alEqual(alStr(tag), op) {
			return tag
		} else {
			return nil
		}
	}
}

// Parses a non-terminator AIR instruction (`(= dsts (op ...))` or void `(op ...)`) with trailing clauses.
func xaireParseInst(form any) XaaeParseRes {
	if (!(pairp(form) && alTruthy(xaireProperListP(form)))) {
		return xaireErr("malformed instruction")
	} else {
		hd := xaireIdentStr(alHead(form))
		if alEqual(hd, "=") {
			if (xaireListLen(form) < 3) {
				return xaireErr("(= dst (op ...)) requires dst and op")
			} else {
				dr := xaireParseDsts(nth(1, form))
				opform := nth(2, form)
				clauses := alTail(alTail(alTail(form)))
				if alTruthy(xaireErrP(dr)) {
					return dr
				} else if (!(pairp(opform) && alTruthy(xaireProperListP(opform)))) {
					return xaireErr("expected (op ...) in =")
				} else {
					op := xaireIdentStr(alHead(opform))
					ar := func() any { if (op == nil) { return xaireErr("empty op") }; return xaireParseOpArgs(op, alTail(opform)) }()
					cr := xaireParseClauses(clauses, nil, nil, nil)
					if alTruthy(xaireErrP(ar)) {
						return ar
					} else if alTruthy(xaireErrP(cr)) {
						return cr
					} else {
						ci := alTail(cr)
						return xaireOk(
							[]any{
								xaireInstTag(alHead(opform), op),
								alTail(dr),
								op,
								alTail(ar),
								nth(0, ci),
								nth(1, ci),
								nth(2, ci),
							},
						)
					}
				}
			}
		} else {
			split := xaireSplitTailClauses(reverse(alTail(form)), nil)
			rawArgs := alHead(split)
			clauses := alTail(split)
			ar := func() any { if (hd == nil) { return xaireErr("empty op") }; return xaireParseOpArgs(hd, rawArgs) }()
			cr := xaireParseClauses(clauses, nil, nil, nil)
			if alTruthy(xaireErrP(ar)) {
				return ar
			} else if alTruthy(xaireErrP(cr)) {
				return cr
			} else {
				ci := alTail(cr)
				return xaireOk([]any{xaireInstTag(alHead(form), hd), nil, hd, alTail(ar), nth(0, ci), nth(1, ci), nth(2, ci)})
			}
		}
	}
}

// Splits flat ungrouped `switch` arms from the mandatory `(default target)` clause.
func xaireSplitSwitchFlat(xs XaaeAnyList, acc XaaeAnyList) XaaeParseRes {
	if (xs == nil) {
		return xaireErr("switch missing (default ...)")
	} else if alTruthy(xaireDefaultClauseP(alHead(xs))) {
		return xaireOk([]any{reverse(acc), alHead(xs), alTail(xs)})
	} else {
		return xaireSplitSwitchFlat(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Parses a block terminator (`br`, `jump`, `switch`, `ret`, `tailcall*`, `h.catch-ret`, `trap`, `h.case`, `unreachable`).
func xaireParseTerm(form any) XaaeParseRes {
	if (!(pairp(form) && alTruthy(xaireProperListP(form)))) {
		return xaireErr("malformed terminator")
	} else {
		op := xaireIdentStr(alHead(form))
		if (op == nil) {
			return xaireErr("empty terminator op")
		} else if alEqual(op, "br") {
			raw := alTail(form)
			if (xaireListLen(raw) < 3) {
				return xaireErr("br requires cond and 2 targets")
			} else {
				cnd := xaireParseOperand(nth(0, raw))
				b1 := xaireParseBlkRef(nth(1, raw))
				b2 := xaireParseBlkRef(nth(2, raw))
				cr := xaireParseClauses(alTail(alTail(alTail(raw))), nil, nil, nil)
				if alTruthy(xaireErrP(cnd)) {
					return cnd
				} else if alTruthy(xaireErrP(b1)) {
					return b1
				} else if alTruthy(xaireErrP(b2)) {
					return b2
				} else if alTruthy(xaireErrP(cr)) {
					return cr
				} else {
					return xaireOk([]any{xaireInstTag(alHead(form), op), op, []any{alTail(cnd), alTail(b1), alTail(b2)}})
				}
			}
		} else if alEqual(op, "jump") {
			raw := alTail(form)
			if (raw == nil) {
				return xaireErr("jump requires target")
			} else {
				split := xaireSplitTailClauses(reverse(alTail(raw)), nil)
				ra := alCons(alHead(raw), alHead(split))
				cr := xaireParseClauses(alTail(split), nil, nil, nil)
				br1 := func() any {
					if ((xaireListLen(ra) == 1) && pairp(alHead(ra))) {
						return xaireParseBlkRef(alHead(ra))
					} else {
						bn := xaireIdentStr(alHead(ra))
						ar := xaireParseBlkRefArgs(alTail(ra), nil)
						if (bn == nil) {
							return xaireErr("invalid jump target")
						} else if alTruthy(xaireErrP(ar)) {
							return ar
						} else {
							return xaireOk([]any{alSym("blk-ref"), bn, alTail(ar)})
						}
					}
				}()
				if alTruthy(xaireErrP(br1)) {
					return br1
				} else if alTruthy(xaireErrP(cr)) {
					return cr
				} else {
					return xaireOk([]any{xaireInstTag(alHead(form), op), op, []any{alTail(br1)}, nth(2, alTail(cr))})
				}
			}
		} else if alEqual(op, "switch") {
			raw := alTail(form)
			if (xaireListLen(raw) < 2) {
				return xaireErr("switch requires value, arms, default")
			} else {
				vr := xaireParseOperand(alHead(raw))
				rest := alTail(raw)
				if alTruthy(xaireErrP(vr)) {
					return vr
				} else {
					r1 := alHead(rest)
					if (alTruthy(xaireGroupedSwArmsP(r1)) &&
						(xaireListLen(rest) >= 2) &&
						alTruthy(xaireDefaultClauseP(nth(1, rest)))) {
						ar := xaireParseSwArms(r1, nil)
						dr := xaireParseBlkRef(nth(1, nth(1, rest)))
						if alTruthy(xaireErrP(ar)) {
							return ar
						} else if alTruthy(xaireErrP(dr)) {
							return dr
						} else {
							return xaireOk(
								[]any{
									xaireInstTag(alHead(form), op),
									op,
									alCons(alTail(vr), xaireAppend(alTail(ar), []any{alTail(dr)})),
								},
							)
						}
					} else {
						sr := xaireSplitSwitchFlat(rest, nil)
						if alTruthy(xaireErrP(sr)) {
							return sr
						} else {
							si := alTail(sr)
							ar := xaireParseSwArms(nth(0, si), nil)
							dr := xaireParseBlkRef(nth(1, nth(1, si)))
							if alTruthy(xaireErrP(ar)) {
								return ar
							} else if alTruthy(xaireErrP(dr)) {
								return dr
							} else {
								return xaireOk(
									[]any{
										xaireInstTag(alHead(form), op),
										op,
										alCons(alTail(vr), xaireAppend(alTail(ar), []any{alTail(dr)})),
									},
								)
							}
						}
					}
				}
			}
		} else {
			split := xaireSplitTailClauses(reverse(alTail(form)), nil)
			ar := xaireParseOpArgs(op, alHead(split))
			cr := xaireParseClauses(alTail(split), nil, nil, nil)
			if alTruthy(xaireErrP(ar)) {
				return ar
			} else if alTruthy(xaireErrP(cr)) {
				return cr
			} else {
				return xaireOk([]any{xaireInstTag(alHead(form), op), op, alTail(ar), nth(2, alTail(cr))})
			}
		}
	}
}

// Parses a block's instruction sequence and final terminator, rejecting empty blocks without a terminator.
func xaireParseBlkBody(xs XaaeAnyList, acc XaaeAnyList) XaaeParseRes {
	if (xs == nil) {
		return xaireErr("block missing terminator")
	} else if (alTail(xs) == nil) {
		tr := xaireParseTerm(alHead(xs))
		if alTruthy(xaireErrP(tr)) {
			return tr
		} else {
			return xaireOk(alCons(reverse(acc), alTail(tr)))
		}
	} else {
		ir := xaireParseInst(alHead(xs))
		if alTruthy(xaireErrP(ir)) {
			return ir
		} else {
			return xaireParseBlkBody(alTail(xs), alCons(alTail(ir), acc))
		}
	}
}

// Parses `(block name (params...) [(attrs ...)] insts... term)` into a `blk` record with a vector of instructions.
func xaireParseBlock(form any) XaaeParseRes {
	if (!(pairp(form) && alTruthy(xaireProperListP(form)) && (xaireListLen(form) >= 4))) {
		return xaireErr("malformed block")
	} else {
		hd := xaireIdentStr(alHead(form))
		bname := xaireIdentStr(nth(1, form))
		pforms := nth(2, form)
		rest := alTail(alTail(alTail(form)))
		if (!(alEqual(hd, "block"))) {
			return xaireErr("expected (block ...)")
		} else if (bname == nil) {
			return xaireErr("invalid block name")
		} else if (!alTruthy(xaireProperListP(pforms))) {
			return xaireErr("block params must be list")
		} else {
			pr := xaireParseParamsLoop(pforms, nil)
			if alTruthy(xaireErrP(pr)) {
				return pr
			} else {
				hasAttrs := alAnd(
					pairp(rest),
					func() any {
						return alAnd(
							pairp(alHead(rest)),
							func() any {
								return alAnd(
									xaireProperListP(alHead(rest)),
									func() any {
										return alEqual(xaireIdentStr(alHead(alHead(rest))), "attrs")
									},
								)
							},
						)
					},
				)
				body := func() any { if alTruthy(hasAttrs) { return alTail(rest) }; return rest }()
				br1 := xaireParseBlkBody(body, nil)
				if alTruthy(xaireErrP(br1)) {
					return br1
				} else {
					return xaireOk([]any{alSym("blk"), bname, alTail(pr), xaireListToVec(alHead(alTail(br1))), alTail(alTail(br1))})
				}
			}
		}
	}
}

// Records declared parameter types into a function's `valtypes` map for width-sensitive AIR-L ops.
func xaireRegParamsTypes(params XaaeAnyList, valtypes XaaeStrMap) XaaeStrMap {
	if (params == nil) {
		return valtypes
	} else {
		p := alHead(params)
		return xaireRegParamsTypes(alTail(params), alPut(valtypes, nth(0, p), nth(1, p)))
	}
}

// Records declared SSA destination types into a function's `valtypes` map.
func xaireRegDstsTypes(dsts XaaeAnyList, op string, args XaaeAnyList, valtypes XaaeStrMap) XaaeStrMap {
	if (dsts == nil) {
		return valtypes
	} else {
		d := alHead(dsts)
		dname := nth(0, d)
		__th_1 := d
		__th_2 := nth(1, __th_1)
		__th_3 := alPut(valtypes, dname, __th_2)
		return xaireRegDstsTypes(alTail(dsts), op, args, __th_3)
	}
}

// Walks a block's instruction vector to register all SSA destination types in `valtypes`.
func xaireRegInstsTypes(insts XaaeAnyVec, i int64, n int64, valtypes XaaeStrMap) XaaeStrMap {
	if (i >= n) {
		return valtypes
	} else {
		ins := alVecRef(insts, i)
		return xaireRegInstsTypes(
			insts,
			alWrap((i + 1)),
			n,
			xaireRegDstsTypes(nth(1, ins), nth(2, ins), nth(3, ins), valtypes),
		)
	}
}

// Parses all basic blocks of a function into a block list, tracking the entry block name and accumulated `valtypes`.
func xaireParseBlocksLoop(bforms XaaeAnyList, blksRev XaaeAnyList, firstBlk any, valtypes XaaeStrMap) XaaeParseRes {
	if (bforms == nil) {
		return xaireOk([]any{reverse(blksRev), firstBlk, valtypes})
	} else {
		br1 := xaireParseBlock(alHead(bforms))
		if alTruthy(xaireErrP(br1)) {
			return br1
		} else {
			blk := alTail(br1)
			bn := nth(1, blk)
			fb := func() any { if (firstBlk == nil) { return bn }; return firstBlk }()
			vt1 := xaireRegParamsTypes(nth(2, blk), valtypes)
			insts := nth(3, blk)
			vt2 := xaireRegInstsTypes(insts, 0, alLen(insts), vt1)
			return xaireParseBlocksLoop(alTail(bforms), alCons(blk, blksRev), fb, vt2)
		}
	}
}

// Parses `(func name (params...) [-> (rets...)] [(attrs ...)] blocks...)` into a compiled `fn` vector.
func xaireParseFunc(form any) XaaeParseRes {
	if (!(pairp(form) && alTruthy(xaireProperListP(form)) && (xaireListLen(form) >= 4))) {
		return xaireErr("malformed func")
	} else {
		hd := xaireIdentStr(alHead(form))
		fname := xaireIdentStr(nth(1, form))
		pforms := nth(2, form)
		afterP := alTail(alTail(alTail(form)))
		if (!(alEqual(hd, "func"))) {
			return xaireErr("expected (func ...)")
		} else if (fname == nil) {
			return xaireErr("invalid func name")
		} else if (!alTruthy(xaireProperListP(pforms))) {
			return xaireErr("func params must be list")
		} else {
			pr := xaireParseParamsLoop(pforms, nil)
			if alTruthy(xaireErrP(pr)) {
				return pr
			} else {
				hasArrow := (pairp(afterP) && alEqual(xaireIdentStr(alHead(afterP)), "->"))
				rr := func() any { if alTruthy(hasArrow) { return func() any { if (pairp(alTail(afterP)) && alTruthy(xaireProperListP(nth(1, afterP)))) { return xaireParseRetsLoop(nth(1, afterP), nil) }; return xaireErr("-> must be followed by return types") }() }; return xaireOk(nil) }()
				body0 := func() any { if alTruthy(hasArrow) { return alTail(alTail(afterP)) }; return afterP }()
				if alTruthy(xaireErrP(rr)) {
					return rr
				} else {
					hasAttrs := alAnd(
						pairp(body0),
						func() any {
							return alAnd(
								pairp(alHead(body0)),
								func() any {
									return alAnd(
										xaireProperListP(alHead(body0)),
										func() any {
											return alEqual(xaireIdentStr(alHead(alHead(body0))), "attrs")
										},
									)
								},
							)
						},
					)
					bforms := func() any { if alTruthy(hasAttrs) { return alTail(body0) }; return body0 }()
					if (bforms == nil) {
						return xaireErr("func requires at least one block")
					} else {
						br1 := xaireParseBlocksLoop(bforms, nil, nil, xaireRegParamsTypes(alTail(pr), map[any]any{}))
						if alTruthy(xaireErrP(br1)) {
							return br1
						} else {
							bi := alTail(br1)
							return xaireOk(
								[]any{
									alSym("fn"),
									fname,
									alTail(pr),
									alTail(rr),
									nil,
									nth(1, bi),
									nth(2, bi),
									func() any { if alTruthy(hasAttrs) { return alTail(alHead(body0)) }; return nil }(),
									nil,
									-1,
									nth(0, bi),
									nil,
									nil,
								},
							)
						}
					}
				}
			}
		}
	}
}

// Checks that a data payload element is an integer byte in 0..255.
func xaireByteIntP(x any) bool {
	return (numberp(x) && (!f64p(x)) && (x >= 0) && (x <= 255))
}

// Validates that a list contains only integer byte values 0..255.
func xaireByteListOkP(xs any) bool {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		if alTruthy(xaireByteIntP(alHead(xs))) {
			return xaireByteListOkP(alTail(xs))
		} else {
			panic("non-exhaustive")
		}
	} else {
		return nil
	}
}

// Validates and extracts byte elements 0..255 from a vector data payload.
func xaireByteVecToList(v XaaeAnyVec, i int64, n int64, acc XaaeIntList) (any, any) {
	if (i >= n) {
		return true, reverse(acc)
	} else {
		b := alVecRef(v, i)
		if alTruthy(xaireByteIntP(b)) {
			return xaireByteVecToList(v, alWrap((i + 1)), n, alCons(b, acc))
		} else {
			return nil, "invalid byte in vector"
		}
	}
}

// Accepts either a list or vector of bytes 0..255 for `bytes` and `raw` data declarations.
func xaireExtractByteList(payload any) any {
	if alTruthy(xaireByteListOkP(payload)) {
		return alValues(true, payload)
	} else if vecp(payload) {
		return xaireByteVecToList(payload, 0, alLen(payload), nil)
	} else {
		return alValues(nil, "expected list or vector of bytes 0..255")
	}
}

// Converts a list of byte integers into a host byte-string.
func xaireByteListToStrLoop(bs XaaeIntList, acc XaaeStrList) string {
	if (bs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xaireByteListToStrLoop(alTail(bs), alCons(bytesByte(alHead(bs)), acc))
	}
}

// Encodes a host string as a NUL-terminated list of byte integers for `raw` data materialization.
func xaireStrToCbytesLoop(s string, i int64, n int64, acc XaaeIntList) XaaeIntList {
	if (i >= n) {
		return reverse(alCons(0, acc))
	} else {
		return xaireStrToCbytesLoop(s, alWrap((i + 1)), n, alCons(alAt(s, i), acc))
	}
}

// Resolves a `(data label kind payload)` declaration into its runtime value or deferred `xaire-raw-bytes` buffer.
func xaireResolveDataVal(kind string, payload any) any {
	if alEqual(kind, "string") {
		return alValues(true, func() any { if stringp(payload) { return payload }; return alStr(payload) }())
	} else if alEqual(kind, "bytes") {
		if stringp(payload) {
			return alValues(true, payload)
		} else {
			ok, bs := xaireExtractByteList(payload)
			if (ok == nil) {
				return alValues(nil, alCat("invalid bytes payload: ", bs))
			} else {
				return alValues(true, xaireByteListToStrLoop(bs, nil))
			}
		}
	} else if alEqual(kind, "raw") {
		if (numberp(payload) && (!f64p(payload))) {
			return alValues(true, xaireMkI64(payload))
		} else if stringp(payload) {
			return alValues(true, []any{alSym("xaire-raw-bytes"), xaireStrToCbytesLoop(payload, 0, alLen(payload), nil)})
		} else {
			ok, bs := xaireExtractByteList(payload)
			if (ok == nil) {
				return alValues(nil, alCat("invalid raw payload: ", bs))
			} else {
				return alValues(true, []any{alSym("xaire-raw-bytes"), bs})
			}
		}
	} else if alEqual(kind, "symbol") {
		return alValues(true, func() any { if symbolp(payload) { return payload }; return alSym(alStr(payload)) }())
	} else if alEqual(kind, "bigint") {
		if (numberp(payload) && (!f64p(payload))) {
			return alValues(true, payload)
		} else if stringp(payload) {
			iv := xaireParseIntStr(payload)
			if numberp(iv) {
				return alValues(true, iv)
			} else {
				return alValues(nil, alCat("invalid bigint payload: ", payload))
			}
		} else {
			return alValues(nil, "invalid bigint payload")
		}
	} else if alEqual(kind, "f64") {
		if f64p(payload) {
			return alValues(true, payload)
		} else if numberp(payload) {
			return alValues(true, f64(payload))
		} else if (stringp(payload) || symbolp(payload)) {
			s := func() any { if symbolp(payload) { return alStr(payload) }; return payload }()
			fv := xaireParseF64Str(s)
			if f64p(fv) {
				return alValues(true, fv)
			} else {
				return alValues(nil, alCat("invalid f64 payload: ", s))
			}
		} else {
			return alValues(nil, "invalid f64 payload")
		}
	} else if alEqual(kind, "vec") {
		return alValues(true, func() any {
			if vecp(payload) {
				return payload
			} else if (payload == nil) {
				return []any{}
			} else if alTruthy(xaireProperListP(payload)) {
				return xaireListToVec(payload)
			} else {
				return []any{payload}
			}
		}())
	} else if alEqual(kind, "pair") {
		return alValues(true, payload)
	} else {
		return alValues(true, payload)
	}
}

// Parses top-level `(air-module ...)` items (`attrs`, `data`, `func`) into data/function maps and declaration order.
func xaireParseModItems(items XaaeAnyList, dataMap XaaeStrMap, fnMap XaaeStrMap, fnOrder XaaeStrList) XaaeParseRes {
	if (items == nil) {
		return xaireOk([]any{dataMap, fnMap, reverse(fnOrder)})
	} else {
		it := alHead(items)
		if (!(pairp(it) && alTruthy(xaireProperListP(it)))) {
			return xaireErr("malformed module item")
		} else {
			hd := xaireIdentStr(alHead(it))
			if alEqual(hd, "attrs") {
				return xaireParseModItems(alTail(items), dataMap, fnMap, fnOrder)
			} else if alEqual(hd, "data") {
				if (!(xaireListLen(it) == 4)) {
					return xaireErr("(data LABEL KIND PAYLOAD) expects 3 args")
				} else {
					lbl := xaireIdentStr(nth(1, it))
					kind := xaireIdentStr(nth(2, it))
					pl := nth(3, it)
					if ((lbl == nil) || (kind == nil)) {
						return xaireErr("invalid data label/kind")
					} else {
						ok, dv := xaireResolveDataVal(kind, pl)
						if (ok == nil) {
							return xaireErr(dv)
						} else {
							return xaireParseModItems(alTail(items), alPut(dataMap, lbl, dv), fnMap, fnOrder)
						}
					}
				}
			} else if alEqual(hd, "func") {
				fr := xaireParseFunc(it)
				if alTruthy(xaireErrP(fr)) {
					return fr
				} else {
					fn := alTail(fr)
					return xaireParseModItems(
						alTail(items),
						dataMap,
						alPut(fnMap, alAt(fn, 1), fn),
						alCons(alAt(fn, 1), fnOrder),
					)
				}
			} else {
				return xaireErr(alCat("unknown module item ", func() any { if stringp(hd) { return hd }; return "" }()))
			}
		}
	}
}

// Parses a full AIR-H/AIR-L module string into a `mod` record, reporting syntax or schema errors without crashing.
func xaireParseModule(src any) XaaeParseRes {
	if (!stringp(src)) {
		return xaireErr("expected string AIR source")
	} else {
		pr := xaireSafeParseLisp(src)
		if alTruthy(xaireErrP(pr)) {
			return pr
		} else {
			forms := alTail(pr)
			if (forms == nil) {
				return xaireErr("empty AIR source")
			} else if pairp(alTail(forms)) {
				return xaireErr("expected single (air-module ...) form")
			} else {
				m := alHead(forms)
				if (!(pairp(m) &&
					alTruthy(xaireProperListP(m)) &&
					(xaireListLen(m) >= 2) &&
					alEqual(xaireIdentStr(alHead(m)), "air-module"))) {
					return xaireErr("expected (air-module NAME ...)")
				} else {
					ir := xaireParseModItems(alTail(alTail(m)), map[any]any{}, map[any]any{}, nil)
					if alTruthy(xaireErrP(ir)) {
						return ir
					} else {
						info := alTail(ir)
						return xaireOk([]any{alSym("mod"), xaireIdentStr(nth(1, m)), nth(0, info), nth(1, info), nth(2, info)})
					}
				}
			}
		}
	}
}

// Engine state is private to the interpreter; AIR values never observe this representation.
type XaaeState = []any

// Reads slot 0 of engine state: the currently executing function record.
// macro
func xaireStFn(st any) any {
	return alQuasiquote(alList(alSym("vec-ref"), alUnquote(st), 0))
}

// Reads slot 1 of engine state: the currently executing basic block record.
// macro
func xaireStBlk(st any) any {
	return alQuasiquote(alList(alSym("vec-ref"), alUnquote(st), 1))
}

// Reads slot 2 of engine state: the instruction index within the current block.
// macro
func xaireStPc(st any) any {
	return alQuasiquote(alList(alSym("vec-ref"), alUnquote(st), 2))
}

// Reads slot 3 of engine state: the SSA variable environment map (plus symbol-keyed MV result-count tables).
// macro
func xaireStEnv(st any) any {
	return alQuasiquote(alList(alSym("vec-ref"), alUnquote(st), 3))
}

// Reads slot 4 of engine state: the explicit call-return frame stack.
// local
func xaireStCstk(st XaaeState) XaaeAnyList {
	return alVecRef(st, 4)
}

// Reads slot 5 of engine state: the dynamic `h.catch.enter` handler stack.
// local
func xaireStKstk(st XaaeState) XaaeAnyList {
	return alVecRef(st, 5)
}

// Reads slot 6 of engine state: the active arena stack of `(gen-id . owner-fid)` pairs.
// macro
func xaireStAstk(st any) any {
	return alQuasiquote(alList(alSym("vec-ref"), alUnquote(st), 6))
}

// Reads slot 7 of engine state: the next monotonic arena generation counter.
// macro
func xaireStNgen(st any) any {
	return alQuasiquote(alList(alSym("vec-ref"), alUnquote(st), 7))
}

// Reads slot 8 of engine state: the map of exited/dead arena generations for UAF detection.
// macro
func xaireStDgen(st any) any {
	return alQuasiquote(alList(alSym("vec-ref"), alUnquote(st), 8))
}

// Reads slot 9 of engine state: the map from 8-byte aligned heap addresses to owning arena generations.
// local
func xaireStAgen(st XaaeState) XaaeIntMap {
	return alVecRef(st, 9)
}

// Reads slot 10 of engine state: the virtual memory map of 8-byte aligned addresses to words.
// macro
func xaireStMem(st any) any {
	return alQuasiquote(alList(alSym("vec-ref"), alUnquote(st), 10))
}

// Reads slot 11 of engine state: the virtual heap bump pointer.
// local
func xaireStHp(st XaaeState) any {
	return alVecRef(st, 11)
}

// Reads slot 12 of engine state: the simulated Thread Context slot map.
// macro
func xaireStTc(st any) any {
	return alQuasiquote(alList(alSym("vec-ref"), alUnquote(st), 12))
}

// Reads slot 13 of engine state: remaining execution fuel before trapping with `fuel`.
// macro
func xaireStFuel(st any) any {
	return alQuasiquote(alList(alSym("vec-ref"), alUnquote(st), 13))
}

// Reads slot 14 of engine state: the monotonic cycle counter returned by `l.cycles`.
// local
func xaireStCyc(st XaaeState) any {
	return alVecRef(st, 14)
}

// Reads slot 15 of engine state: the module `(data ...)` label-to-value map.
// macro
func xaireStData(st any) any {
	return alQuasiquote(alList(alSym("vec-ref"), alUnquote(st), 15))
}

// Reads slot 16 of engine state: the module function-name-to-record map.
// macro
func xaireStFmap(st any) any {
	return alQuasiquote(alList(alSym("vec-ref"), alUnquote(st), 16))
}

// Reads slot 17 of engine state: the `--check-facts` dynamic verification toggle.
// macro
func xaireStChkf(st any) any {
	return alQuasiquote(alList(alSym("vec-ref"), alUnquote(st), 17))
}

// Reads slot 18 of engine state: the next monotonic call frame id counter.
// local
func xaireStNfid(st XaaeState) int64 {
	return alVecRef(st, 18)
}

// Reads slot 19 of engine state: the current call frame id used to scope catch/arena frames and O(1) TCO.
// local
func xaireStCfid(st XaaeState) int64 {
	return alVecRef(st, 19)
}

// Reads slot 20 of engine state: the map from heap allocation base addresses to byte sizes for evacuation.
// local
func xaireStAsize(st XaaeState) XaaeIntMap {
	return alVecRef(st, 20)
}

// Reads slot 21 of engine state: the active closure value exposed by `l.clo.self`.
// local
func xaireStCurClo(st XaaeState) any {
	return alVecRef(st, 21)
}

// Advances engine state to the next block/PC/environment while decrementing fuel and incrementing cycles by 1.
// local
func xaireStWithPc(st XaaeState, fn []any, blk []any, pc int64, env XaaeEnvMap) XaaeState {
	return []any{
		fn,
		blk,
		pc,
		env,
		alVecRef(st, 4),
		alVecRef(st, 5),
		alVecRef(st, 6),
		alVecRef(st, 7),
		alVecRef(st, 8),
		alVecRef(st, 9),
		alVecRef(st, 10),
		alVecRef(st, 11),
		alVecRef(st, 12),
		(alVecRef(st, 13) - 1),
		(alVecRef(st, 14) + 1),
		alVecRef(st, 15),
		alVecRef(st, 16),
		alVecRef(st, 17),
		alVecRef(st, 18),
		alVecRef(st, 19),
		alVecRef(st, 20),
		alVecRef(st, 21),
	}
}

// Updates engine state after a memory, heap, or TC mutation while charging the operation's fuel cost.
// local
func xaireStWithMem(st XaaeState, pc int64, env XaaeEnvMap, agen XaaeIntMap, mem XaaeMemMap, hp any, tc XaaeMemMap, fuelCost any, asize XaaeIntMap) XaaeState {
	return []any{
		alVecRef(st, 0),
		alVecRef(st, 1),
		pc,
		env,
		alVecRef(st, 4),
		alVecRef(st, 5),
		alVecRef(st, 6),
		alVecRef(st, 7),
		alVecRef(st, 8),
		agen,
		mem,
		hp,
		tc,
		(alVecRef(st, 13) - fuelCost),
		(alVecRef(st, 14) + fuelCost),
		alVecRef(st, 15),
		alVecRef(st, 16),
		alVecRef(st, 17),
		alVecRef(st, 18),
		alVecRef(st, 19),
		asize,
		alVecRef(st, 21),
	}
}

// Unwraps an integer/pointer operand or returns a `type` trap naming the instruction.
func xaireReqInt(v any, op string) (any, any) {
	n := xaireUnwrapInt(v)
	if numberp(n) {
		return true, n
	} else {
		return nil, []any{alSym("trap"), "type", alCat(op, ": expected integer/ptr, got ", xaireFormatVal(v))}
	}
}

// Unwraps an f64 operand or returns a `type` trap naming the instruction.
func xaireReqF64(v any, op string) (any, any) {
	x := xaireUnwrapF64(v)
	if f64p(x) {
		return true, x
	} else {
		return nil, []any{alSym("trap"), "type", alCat(op, ": expected f64, got ", xaireFormatVal(v))}
	}
}

// Evaluates a parsed AIR operand via dense O(1) register-file indexing, preserving bound nil and operand traps.
// local
func xaireEvalOp(op XaaeAnyList, env XaaeEnvMap, modData XaaeStrMap, valtypes XaaeStrMap) any {
	__xar_case_k := alHead(op)
	switch __xar_case_k {
	case alSym("var"):
		r1 := alTail(op)
		nm := alHead(r1)
		v := func() any {
			if vecp(env) {
				r2 := alTail(r1)
				sl := func() any { if pairp(r2) { return alHead(r2) }; return alMapGetOr(alAt(env, 1), nm, -1) }()
				if (sl >= 2) {
					return alAt(env, sl)
				} else {
					return xaireMissingOperand
				}
			} else {
				return alMapGetOr(env, nm, xaireMissingOperand)
			}
		}()
		if alEq(v, xaireMissingOperand) {
			return alValues(nil, []any{alSym("trap"), "user", alCat("undefined SSA variable: ", nm)})
		} else {
			return alValues(true, v)
		}
	case alSym("imm-i"):
		return alValues(true, xaireMkI64(alHead(alTail(op))))
	case alSym("imm-f"):
		return alValues(true, xaireMkF64(alHead(alTail(op))))
	case alSym("imm-nil"):
		return alValues(true, nil)
	case alSym("imm-t"):
		return alValues(true, true)
	case alSym("imm-sym"):
		return alValues(true, alSym(alHead(alTail(op))))
	case alSym("imm-str"), alSym("imm-quote"):
		return alValues(true, alHead(alTail(op)))
	case alSym("imm-data"):
		lbl := alHead(alTail(op))
		v := alMapGetOr(modData, lbl, xaireMissingOperand)
		if alEq(v, xaireMissingOperand) {
			return alValues(nil, []any{alSym("trap"), "user", alCat("unknown data label: ", lbl)})
		} else {
			return alValues(true, v)
		}
	default:
		return alValues(nil, []any{alSym("trap"), "user", alCat("cannot evaluate operand ", formatSexp(op))})
	}
}

// Collects long operand lists without growing the host stack, trapping at the first undefined operand.
// local
func xaireEvalOpsLoop(ops XaaeAnyList, env XaaeEnvMap, modData XaaeStrMap, valtypes XaaeStrMap, acc XaaeAnyList) (any, any) {
	if (ops == nil) {
		return true, reverse(acc)
	} else {
		ok, v := xaireEvalOp(alHead(ops), env, modData, valtypes)
		if (ok == nil) {
			return nil, v
		} else {
			return xaireEvalOpsLoop(alTail(ops), env, modData, valtypes, alCons(v, acc))
		}
	}
}

// Build the common zero-, one- and two-operand lists directly, preserving left-to-right traps.
// local
func xaireEvalOps(ops XaaeAnyList, env XaaeEnvMap, modData XaaeStrMap, valtypes XaaeStrMap) (any, any) {
	if (ops == nil) {
		return true, nil
	} else {
		ok, a := xaireEvalOp(alHead(ops), env, modData, valtypes)
		if (ok == nil) {
			return nil, a
		} else {
			rest := alTail(ops)
			if (rest == nil) {
				return true, []any{a}
			} else {
				ok2, b := xaireEvalOp(alHead(rest), env, modData, valtypes)
				if (ok2 == nil) {
					return nil, b
				} else {
					tail := alTail(rest)
					if (tail == nil) {
						return true, []any{a, b}
					} else {
						return xaireEvalOpsLoop(tail, env, modData, valtypes, []any{b, a})
					}
				}
			}
		}
	}
}

// Determines an operand's static AIR type from `valtypes` (or immediate tag) for width-sensitive ops like `l.sext`/`l.store`.
func xaireOpValType(op XaaeAnyList, valtypes XaaeStrMap) any {
	tag := alHead(op)
	if alEq(tag, alSym("var")) {
		return alMapGetOr(valtypes, nth(1, op), "val")
	} else if alEq(tag, alSym("imm-i")) {
		return "i64"
	} else if alEq(tag, alSym("imm-f")) {
		return "f64"
	} else {
		return "val"
	}
}

// Writes parameter bindings in place into a thawed register-file `!vec` with arity checking.
// local
// !unique: regs: (!vec any)
func xaireBindParamsMut(params XaaeAnyList, vals XaaeAnyList, regs []any, ctx string) any {
	if ((params == nil) && (vals == nil)) {
		return alValues(true, regs)
	} else if ((params == nil) || (vals == nil)) {
		return alValues(nil, []any{alSym("trap"), "arity", alCat(ctx, ": parameter arity mismatch")})
	} else {
		p := alHead(params)
		sl := nth(3, p)
		return xaireBindParamsMut(
			alTail(params),
			alTail(vals),
			func() any { if (sl >= 2) { return alPut(regs, sl, alHead(vals)) }; return regs }(),
			ctx,
		)
	}
}

// Writes parameter bindings into a string-keyed environment map in O(arity) with zero vector copies.
// local
func xaireBindParamsMap(params XaaeAnyList, vals XaaeAnyList, env map[any]any, ctx string) any {
	if ((params == nil) && (vals == nil)) {
		return alValues(true, env)
	} else if ((params == nil) || (vals == nil)) {
		return alValues(nil, []any{alSym("trap"), "arity", alCat(ctx, ": parameter arity mismatch")})
	} else {
		return xaireBindParamsMap(
			alTail(params),
			alTail(vals),
			alPut(env, alHead(alHead(params)), alHead(vals)),
			ctx,
		)
	}
}

// Binds all parameter names to argument values in parallel before fact checks so cross-param `(len-of ...)` sees new bindings.
// local
func xaireBindParamsEnv(params XaaeAnyList, vals XaaeAnyList, env XaaeEnvMap, ctx string) any {
	if ((params == nil) && (vals == nil)) {
		return alValues(true, env)
	} else if ((params == nil) || (vals == nil)) {
		return alValues(nil, []any{alSym("trap"), "arity", alCat(ctx, ": parameter arity mismatch")})
	} else if vecp(env) {
		return xaireBindParamsMut(params, vals, xaireThawRegs(env), ctx)
	} else {
		return xaireBindParamsMap(params, vals, env, ctx)
	}
}

// Runs `--check-facts` assertions on every parameter after the full parameter environment has been bound.
func xaireCheckParamsFacts(params XaaeAnyList, env XaaeEnvMap, deadGens XaaeGenSet, mem XaaeMemMap, ctx string) (any, any) {
	if (params == nil) {
		return true, nil
	} else {
		p := alHead(params)
		nm := nth(0, p)
		facts := nth(2, p)
		if (facts == nil) {
			return xaireCheckParamsFacts(alTail(params), env, deadGens, mem, ctx)
		} else {
			pv := func() any { if vecp(env) { return alAt(env, nth(3, p)) }; return alMapGetOr(env, nm, xaireMissingOperand) }()
			ok, err := xaireCheckFactsList(pv, facts, env, deadGens, mem, alCat(ctx, " param ", nm))
			if (ok == nil) {
				return nil, err
			} else {
				return xaireCheckParamsFacts(alTail(params), env, deadGens, mem, ctx)
			}
		}
	}
}

// Binds function or block parameters with arity checking and optional `--check-facts` verification.
func xaireBindParamsLoop(params XaaeAnyList, vals XaaeAnyList, env XaaeEnvMap, chkFacts bool, deadGens XaaeGenSet, mem XaaeMemMap, ctx string) any {
	ok, nenv := xaireBindParamsEnv(params, vals, env, ctx)
	if (ok == nil) {
		return alValues(nil, nenv)
	} else if (chkFacts == nil) {
		return alValues(true, nenv)
	} else {
		ok2, err := xaireCheckParamsFacts(params, nenv, deadGens, mem, ctx)
		if (ok2 == nil) {
			return alValues(nil, err)
		} else {
			return alValues(true, nenv)
		}
	}
}

// Writes multi-destination bindings into a thawed register-file `!vec` in place.
// local
// !unique: regs: (!vec any)
func xaireBindDstsMut(dsts XaaeAnyList, vals XaaeAnyList, regs []any, ctx string) any {
	if (dsts == nil) {
		return alValues(true, regs)
	} else if (vals == nil) {
		return alValues(nil, []any{alSym("trap"), "arity", alCat(ctx, ": missing return value")})
	} else {
		sl := nth(2, alHead(dsts))
		return xaireBindDstsMut(
			alTail(dsts),
			alTail(vals),
			func() any { if (sl >= 2) { return alPut(regs, sl, alHead(vals)) }; return regs }(),
			ctx,
		)
	}
}

// Writes multi-destination bindings into a string-keyed environment map in O(k).
// local
func xaireBindDstsMap(dsts XaaeAnyList, vals XaaeAnyList, env map[any]any, ctx string) any {
	if (dsts == nil) {
		return alValues(true, env)
	} else if (vals == nil) {
		return alValues(nil, []any{alSym("trap"), "arity", alCat(ctx, ": missing return value")})
	} else {
		return xaireBindDstsMap(
			alTail(dsts),
			alTail(vals),
			alPut(env, alHead(alHead(dsts)), alHead(vals)),
			ctx,
		)
	}
}

// Binds instruction SSA destinations to result values and checks trailing `(facts ...)` on dst0 only.
// local
func xaireBindDstsLoop(dsts XaaeAnyList, vals XaaeAnyList, env XaaeEnvMap, facts XaaeAnyList, chkFacts bool, deadGens XaaeGenSet, mem XaaeMemMap, ctx string) any {
	if (dsts == nil) {
		return alValues(true, env)
	} else if (vals == nil) {
		return alValues(nil, []any{alSym("trap"), "arity", alCat(ctx, ": missing return value")})
	} else if (alTail(dsts) == nil) {
		d := alHead(dsts)
		nm := alHead(d)
		v := alHead(vals)
		env1 := func() any {
			if vecp(env) {
				sl := nth(2, d)
				if (sl >= 2) {
					return vecSet(env, sl, v)
				} else {
					return env
				}
			} else {
				return alPut(env, nm, v)
			}
		}()
		if (alTruthy(chkFacts) && (!(facts == nil))) {
			ok, err := xaireCheckFactsList(v, facts, env1, deadGens, mem, alCat(ctx, " dst ", nm))
			if (ok == nil) {
				return alValues(nil, err)
			} else {
				return alValues(true, env1)
			}
		} else {
			return alValues(true, env1)
		}
	} else {
		d0 := alHead(dsts)
		nm0 := alHead(d0)
		v0 := alHead(vals)
		ok1, env1 := func() any { if vecp(env) { return xaireBindDstsMut(dsts, vals, xaireThawRegs(env), ctx) }; return xaireBindDstsMap(dsts, vals, env, ctx) }()
		if (ok1 == nil) {
			return alValues(nil, env1)
		} else if (alTruthy(chkFacts) && (!(facts == nil))) {
			ok2, err := xaireCheckFactsList(v0, facts, env1, deadGens, mem, alCat(ctx, " dst ", nm0))
			if (ok2 == nil) {
				return alValues(nil, err)
			} else {
				return alValues(true, env1)
			}
		} else {
			return alValues(true, env1)
		}
	}
}

// Evaluates edge arguments, binds target block parameters (with parallel swap semantics), and transfers control.
func xaireJumpToBlk(st XaaeState, fn []any, bname string, edgeArgOps XaaeAnyList) (any, any) {
	blkMap := alAt(fn, 4)
	tblk := alGet(blkMap, bname)
	if (tblk == nil) {
		return nil, []any{alSym("trap"), "user", alCat("unknown block: ", bname)}
	} else {
		env := xaireStEnv(st)
		vt := alAt(fn, 6)
		mdata := xaireStData(st)
		ok, eargs := xaireEvalOps(edgeArgOps, env, mdata, vt)
		if (ok == nil) {
			return nil, eargs
		} else {
			ok2, nenv := xaireBindParamsLoop(
	alAt(tblk, 2),
	eargs,
	env,
	xaireStChkf(st),
	xaireStDgen(st),
	xaireStMem(st),
	alCat(alAt(fn, 1), ":", bname),
)
			if (ok2 == nil) {
				return nil, nenv
			} else {
				return true, xaireStWithPc(st, fn, tblk, 0, nenv)
			}
		}
	}
}

// Pops any stale `h.catch.enter` entries owned by frames deeper than the returning frame id.
func xaireDropCatchesForFrame(kstk XaaeAnyList, rfid int64) XaaeAnyList {
	if (kstk == nil) {
		return nil
	} else if (nth(0, alHead(kstk)) > rfid) {
		return xaireDropCatchesForFrame(alTail(kstk), rfid)
	} else {
		return kstk
	}
}

// Unwinds the arena stack down to a saved catch depth, marking all unwound arena generations dead.
func xaireUnwindArenasTo(astk XaaeArenaStack, targetDepth int64, dgen XaaeGenSet) struct{ Head XaaeArenaStack; Tail XaaeGenSet } {
	if (xaireListLen(astk) <= targetDepth) {
		return struct{ Head XaaeArenaStack; Tail XaaeGenSet }{Head: astk, Tail: dgen}
	} else {
		return xaireUnwindArenasTo(alTail(astk), targetDepth, alPut(dgen, alHead(alHead(astk)), true))
	}
}

// Tail-recursive 56-bit polynomial hash loop used to synthesize non-aliasing pseudo-addresses.
func xaireStrHash56Loop(s string, i int64, n int64, h int64) int64 {
	if (i >= n) {
		return (1 + alMod(h, 72057594037927935))
	} else {
		return xaireStrHash56Loop(
			s,
			alWrap((i + 1)),
			n,
			alMod(((h * 131) + (alAt(s, i) + 1)), 72057594037927936),
		)
	}
}

// Computes a deterministic nonzero 56-bit hash for `l.val.bits` and `l.sym.addr` synthetic pointers.
func xaireStrHash56(s string) int64 {
	return xaireStrHash56Loop(s, 0, alLen(s), 2166136261)
}

// Share boxed f64 arithmetic between AIR-H instructions and AIR-L runtime fallbacks.
func xaireBoxedF64Binop(op string, a float64, b float64, astk XaaeArenaStack) any {
	return xaireWrapArena(
		func() any {
			if (alEqual(op, "h.add") || alEqual(op, "rt_add2") || alEqual(op, "rt_b_add")) {
				return (a + b)
			} else if (alEqual(op, "h.sub") || alEqual(op, "rt_sub2") || alEqual(op, "rt_b_sub")) {
				return (a - b)
			} else if (alEqual(op, "h.mul") || alEqual(op, "rt_mul2") || alEqual(op, "rt_b_mul")) {
				return (a * b)
			} else {
				return (a / b)
			}
		}(),
		astk,
	)
}

// Share the IEEE ordered comparisons admitted by the dynamic numeric operations.
func xaireBoxedF64Cmp(op string, a float64, b float64) bool {
	if (alEqual(op, "h.lt") || alEqual(op, "rt_b_lt")) {
		return (a < b)
	} else if (alEqual(op, "h.gt") || alEqual(op, "rt_b_gt")) {
		return (a > b)
	} else {
		return (a == b)
	}
}

// Map a later direct-fold step's slow path (`rt_add2_fold`, `rt_sub2_fold`, `rt_mul2_fold`) to its binary routine:
// both trap on a mixed f64/non-f64 pair (only the native diagnostic text differs), so they share one implementation.
func xaireRtFoldBase(rname string) string {
	if alEqual(rname, "rt_add2_fold") {
		return "rt_add2"
	} else if alEqual(rname, "rt_sub2_fold") {
		return "rt_sub2"
	} else if alEqual(rname, "rt_mul2_fold") {
		return "rt_mul2"
	} else {
		return rname
	}
}

// Implements runtime numeric binary routines (`rt_add2`, `rt_b_add`, etc.) with BigInt arena wrapping and div0 traps.
func xaireRtNumBinop(rname string, vals XaaeAnyList, dgen XaaeGenSet, astk XaaeArenaStack, mem XaaeMemMap) (any, any) {
	if (!(xaireListLen(vals) == 2)) {
		return nil, []any{alSym("trap"), "arity", alCat(rname, " expects 2 args")}
	} else {
		ok1, a := xaireDerefMem(nth(0, vals), dgen, mem)
		if (ok1 == nil) {
			return nil, a
		} else {
			ok2, b := xaireDerefMem(nth(1, vals), dgen, mem)
			if (ok2 == nil) {
				return nil, b
			} else if (numberp(a) && numberp(b)) {
				if ((alEqual(rname, "rt_div2") || alEqual(rname, "rt_mod2")) && (b == 0)) {
					return nil, []any{alSym("trap"), "div0", alCat(rname, ": division by zero")}
				} else {
					r := func() any {
						if (alEqual(rname, "rt_add2") || alEqual(rname, "rt_b_add")) {
							return (a + b)
						} else if (alEqual(rname, "rt_sub2") || alEqual(rname, "rt_b_sub")) {
							return (a - b)
						} else if (alEqual(rname, "rt_mul2") || alEqual(rname, "rt_b_mul")) {
							return (a * b)
						} else if alEqual(rname, "rt_div2") {
							return alDiv(a, b)
						} else {
							return alMod(a, b)
						}
					}()
					return true, []any{func() any { if alTruthy(xaireFixnumP(r)) { return r }; return xaireWrapArena(r, astk) }()}
				}
			} else if (f64p(a) && f64p(b) && (!(alEqual(rname, "rt_mod2")))) {
				return true, []any{xaireBoxedF64Binop(rname, a, b, astk)}
			} else {
				return nil, []any{alSym("trap"), "type", alCat(rname, " expects matching numbers")}
			}
		}
	}
}

// Implements runtime numeric comparisons (`rt_b_lt`..`rt_b_num_eq`) over matching integers or f64s.
func xaireRtNumCmp(rname string, vals XaaeAnyList, dgen XaaeGenSet, mem XaaeMemMap) (any, any) {
	if (!(xaireListLen(vals) == 2)) {
		return nil, []any{alSym("trap"), "arity", alCat(rname, " expects 2 args")}
	} else {
		ok1, a := xaireDerefMem(nth(0, vals), dgen, mem)
		if (ok1 == nil) {
			return nil, a
		} else {
			ok2, b := xaireDerefMem(nth(1, vals), dgen, mem)
			if (ok2 == nil) {
				return nil, b
			} else if (numberp(a) && numberp(b)) {
				res := func() any {
					if alEqual(rname, "rt_b_lt") {
						return (a < b)
					} else if alEqual(rname, "rt_b_le") {
						return (a <= b)
					} else if alEqual(rname, "rt_b_gt") {
						return (a > b)
					} else if alEqual(rname, "rt_b_ge") {
						return (a >= b)
					} else {
						return (a == b)
					}
				}()
				return true, []any{func() any { if alTruthy(res) { return true }; return nil }()}
			} else if (f64p(a) && f64p(b) && (!(alEqual(rname, "rt_b_le") || alEqual(rname, "rt_b_ge")))) {
				return true, []any{func() any { if alTruthy(xaireBoxedF64Cmp(rname, a, b)) { return true }; return nil }()}
			} else {
				return nil, []any{alSym("trap"), "type", alCat(rname, " expects matching numbers")}
			}
		}
	}
}

// Dereferences and bounds-checks `(str/slice, i, j)` arguments for `rt_slice_chk` and `rt_str_range_*` routines.
func xaireCheckStrRange(sOp any, iOp any, jOp any, dgen XaaeGenSet, opname string) any {
	ok1, ds := xaireDeref(sOp, dgen)
	if (ok1 == nil) {
		return alValues(nil, ds)
	} else if (!(stringp(ds) || alTruthy(slicep(ds)))) {
		return alValues(nil, []any{alSym("trap"), "type", alCat(opname, ": expected string or slice")})
	} else {
		s0 := func() any { if alTruthy(slicep(ds)) { return sliceToString(ds) }; return ds }()
		slen := alLen(s0)
		ok2, di := xaireDeref(iOp, dgen)
		if (ok2 == nil) {
			return alValues(nil, di)
		} else {
			ok3, dj := xaireDeref(jOp, dgen)
			if (ok3 == nil) {
				return alValues(nil, dj)
			} else if ((!alTruthy(xaireFixnumP(di))) ||
				(!alTruthy(xaireFixnumP(dj))) ||
				(di < 0) ||
				(di > dj) ||
				(dj > slen)) {
				return alValues(nil, []any{alSym("trap"), "bounds", alCat(opname, ": range out of bounds")})
			} else {
				return alValues(true, []any{s0, di, dj})
			}
		}
	}
}

// Extracts total allocation byte size from the upper bits of an AIR-L heap object's header word.
func xaireHrefTotb(addr any, mem XaaeMemMap) any {
	w := alGet(mem, addr)
	if alTruthy(xaireTagHeadP(w, alSym("wraw"))) {
		return alDiv(nth(1, w), 256)
	} else if numberp(w) {
		return alDiv(w, 256)
	} else {
		return 0
	}
}

// Reads all boxed `val` elements of a tag-5 heap vector href (header kind 104) into a host list.
func xaireHrefVecToList(mem XaaeMemMap, addr any, i int64, n int64, acc XaaeAnyList) XaaeAnyList {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaireHrefVecToList(
			mem,
			addr,
			alWrap((i + 1)),
			n,
			alCons(xaireMemLoad(mem, (addr + 16 + (i * 8)), "val"), acc),
		)
	}
}

// Unboxes an f64 from a host float, integer, tag-5 kind-216 heap f64 href, or tag-6 heap BigInt href.
func xaireRtUnboxF64(v any, dgen XaaeGenSet, mem XaaeMemMap) any {
	okd, dv := xaireDeref(v, dgen)
	if (okd == nil) {
		return alValues(nil, dv)
	} else if f64p(dv) {
		return alValues(true, dv)
	} else if numberp(dv) {
		return alValues(true, f64(dv))
	} else if (alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) && (nth(2, dv) == 5)) {
		hk := xaireHrefHdrKind(nth(1, dv), mem)
		if (numberp(hk) && (hk == 216)) {
			return alValues(true, xaireUnwrapF64(xaireMemLoad(mem, (nth(1, dv) + 8), "f64")))
		} else {
			return alValues(nil, []any{alSym("trap"), "type", "expected f64 or number"})
		}
	} else if (alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) && (nth(2, dv) == 6)) {
		iv := xaireHrefBigintVal(nth(1, dv), mem)
		if numberp(iv) {
			sign := xaireUnwrapInt(xaireMemLoad(mem, (nth(1, dv) + 8), "i64"))
			return alValues(true, func() any { if ((iv == 0) && numberp(sign) && (sign < 0)) { return xaireF64NegZero() }; return f64(iv) }())
		} else {
			return alValues(nil, []any{alSym("trap"), "type", "expected f64 or number"})
		}
	} else {
		return alValues(nil, []any{alSym("trap"), "type", "expected f64 or number"})
	}
}

// Dereferences an index argument and requires a 61-bit fixnum (or raw i64), rejecting BigInts and non-integers.
func xaireReqFixnum(v any, dgen XaaeGenSet, opname string) any {
	ok, dv := xaireDeref(v, dgen)
	if (ok == nil) {
		return alValues(nil, dv)
	} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-i64"))) {
		return alValues(true, nth(1, dv))
	} else if alTruthy(xaireFixnumP(dv)) {
		return alValues(true, dv)
	} else {
		return alValues(nil, []any{alSym("trap"), "type", alCat(opname, ": index must be fixnum")})
	}
}

// Evaluate string-find with the same index boundaries as the native runtime.
func xaireRtStringFind(vals XaaeAnyList, dgen XaaeGenSet) (any, any) {
	if (!(xaireListLen(vals) == 3)) {
		return nil, []any{alSym("trap"), "arity", "rt_b_string_find expects 3 args"}
	} else {
		okh, hay := xaireDeref(nth(0, vals), dgen)
		if (okh == nil) {
			return nil, hay
		} else {
			okn, needle := xaireDeref(nth(1, vals), dgen)
			if (okn == nil) {
				return nil, needle
			} else if (!(stringp(hay) && stringp(needle))) {
				return nil, []any{alSym("trap"), "type", "rt_b_string_find expects strings"}
			} else {
				oki, start := xaireReqFixnum(nth(2, vals), dgen, "rt_b_string_find")
				if (oki == nil) {
					return nil, start
				} else if (start > alLen(hay)) {
					return true, []any{-1}
				} else {
					from := func() any { if (start < 0) { return 0 }; return start }()
					return true, []any{stringFind(hay, needle, from)}
				}
			}
		}
	}
}

// Wraps a negative string index by adding length and clamps the result into [0, slen] for `rt_b_substring`.
func xaireClampStrIdx(idx int64, slen int64) int64 {
	i1 := func() any { if (idx < 0) { return (idx + slen) }; return idx }()
	if (i1 < 0) {
		return 0
	} else if (i1 > slen) {
		return slen
	} else {
		return i1
	}
}

// Cycle-guarded helper indexing a list (host pairs or tag-1 hrefs) for `rt_b_nth`, returning nil past the end.
// local
func xaireRtNthVis(i int64, xs any, dgen XaaeGenSet, mem XaaeMemMap, vis XaaeGenSet) any {
	ok0, dv0 := xaireDeref(xs, dgen)
	if (ok0 == nil) {
		return alValues(nil, dv0)
	} else if (alTruthy(xaireTagHeadP(dv0, alSym("xaire-href"))) && (nth(2, dv0) == 1) && (!(mem == nil))) {
		addr := nth(1, dv0)
		if (i == 0) {
			return alValues(true, []any{xaireMemLoad(mem, (addr + 8), "val")})
		} else if alHas(vis, addr) {
			return alValues(nil, []any{alSym("trap"), "fuel", "cyclic heap list in nth"})
		} else {
			return xaireRtNthVis((i - 1), xaireMemLoad(mem, (addr + 16), "val"), dgen, mem, alPut(vis, addr, true))
		}
	} else if (pairp(dv0) && (!alTruthy(xaireRawP(dv0))) && (!alTruthy(xaireSpecialValP(dv0)))) {
		if (i == 0) {
			return alValues(true, []any{alHead(dv0)})
		} else {
			return xaireRtNthVis((i - 1), alTail(dv0), dgen, mem, vis)
		}
	} else {
		return alValues(true, []any{nil})
	}
}

// Tail-recursively indexes a list (host pairs or tag-1 hrefs) for `rt_b_nth`, returning nil past the end.
func xaireRtNthLoop(i int64, xs any, dgen XaaeGenSet, mem XaaeMemMap) any {
	return xaireRtNthVis(i, xs, dgen, mem, map[any]any{})
}

// Cycle-guarded helper reversing a list (host pairs or tag-1 hrefs) stopping at any non-pair, matching `rt_b_reverse`.
// local
func xaireRtReverseVis(xs any, acc XaaeAnyList, dgen XaaeGenSet, mem XaaeMemMap, vis XaaeGenSet) any {
	ok0, dv0 := xaireDeref(xs, dgen)
	if (ok0 == nil) {
		return alValues(nil, dv0)
	} else if (alTruthy(xaireTagHeadP(dv0, alSym("xaire-href"))) && (nth(2, dv0) == 1) && (!(mem == nil))) {
		addr := nth(1, dv0)
		if alHas(vis, addr) {
			return alValues(nil, []any{alSym("trap"), "fuel", "cyclic heap list in reverse"})
		} else {
			return xaireRtReverseVis(
				xaireMemLoad(mem, (addr + 16), "val"),
				alCons(xaireMemLoad(mem, (addr + 8), "val"), acc),
				dgen,
				mem,
				alPut(vis, addr, true),
			)
		}
	} else if (pairp(dv0) && (!alTruthy(xaireRawP(dv0))) && (!alTruthy(xaireSpecialValP(dv0)))) {
		return xaireRtReverseVis(alTail(dv0), alCons(alHead(dv0), acc), dgen, mem, vis)
	} else {
		return alValues(true, acc)
	}
}

// Tail-recursively reverses a list (host pairs or tag-1 hrefs) stopping at any non-pair, matching `rt_b_reverse`.
func xaireRtReverseLoop(xs any, acc XaaeAnyList, dgen XaaeGenSet, mem XaaeMemMap) any {
	return xaireRtReverseVis(xs, acc, dgen, mem, map[any]any{})
}

// Converts an f64 to a signed 64-bit integer with exact IEEE-754 range checks matching `rt_b_f64_to_int`.
func xaireRtF64ToInt(fv float64, astk XaaeArenaStack) any {
	bits := xaireF64ToBits(fv)
	absBits := alMod(bits, xaireI64Half())
	if (absBits >= 4890909195324358656) {
		if (bits == alBigInt("14114281232179134464")) {
			return alValues(true, []any{xaireWrapArena(xaireI64Min(), astk)})
		} else {
			return alValues(nil, []any{
				alSym("trap"),
				"overflow",
				"f64->int: value is NaN, infinite, or outside the 64-bit integer range",
			})
		}
	} else {
		iv := alInt(fv)
		return alValues(true, []any{func() any { if alTruthy(xaireFixnumP(iv)) { return iv }; return xaireWrapArena(iv, astk) }()})
	}
}

// Resolve packed-vector, slice and builder entries to the trusted host builtins and their arities.
func xairePackedRtSpec(rname string) any {
	__xar_case_k := rname
	switch __xar_case_k {
	case "rt_b_i64_vec_from_list":
		return alCons(1, i64VecFromList)
	case "rt_b_i64_vec_make":
		return alCons(2, i64VecMake)
	case "rt_b_i64_vecp":
		return alCons(1, i64Vecp)
	case "rt_b_i64_vec_len":
		return alCons(1, i64VecLen)
	case "rt_b_i64_vec_ref":
		return alCons(2, i64VecRef)
	case "rt_b_i64_vec_set", "rt_fbip_i64_vec_set":
		return alCons(3, i64VecSet)
	case "rt_b_i64_vec_sum":
		return alCons(1, i64VecSum)
	case "rt_b_f64_vec_from_list":
		return alCons(1, f64VecFromList)
	case "rt_b_f64_vecp":
		return alCons(1, f64Vecp)
	case "rt_b_f64_vec_len":
		return alCons(1, f64VecLen)
	case "rt_b_f64_vec_ref":
		return alCons(2, f64VecRef)
	case "rt_b_f64_vec_set", "rt_fbip_f64_vec_set":
		return alCons(3, f64VecSet)
	case "rt_b_f64_vec_sum":
		return alCons(1, f64VecSum)
	case "rt_b_f64_vec_dot":
		return alCons(2, f64VecDot)
	case "rt_b_f64_vec_add":
		return alCons(2, f64VecAdd)
	case "rt_b_f64_vec_mul":
		return alCons(2, f64VecMul)
	case "rt_b_f64_vec_scale":
		return alCons(2, f64VecScale)
	case "rt_b_f64_vec_axpy", "rt_fbip_f64_vec_axpy":
		return alCons(3, f64VecAxpy)
	case "rt_b_f32_vec_from_list":
		return alCons(1, f32VecFromList)
	case "rt_b_f32_vec_make":
		return alCons(2, f32VecMake)
	case "rt_b_f64_vec_make":
		return alCons(2, f64VecMake)
	case "rt_b_f32_vecp":
		return alCons(1, f32Vecp)
	case "rt_b_f32_vec_len":
		return alCons(1, f32VecLen)
	case "rt_b_f32_vec_ref":
		return alCons(2, f32VecRef)
	case "rt_b_f32_vec_set", "rt_fbip_f32_vec_set":
		return alCons(3, f32VecSet)
	case "rt_b_f32_vec_sum":
		return alCons(1, f32VecSum)
	case "rt_b_f32_vec_dot":
		return alCons(2, f32VecDot)
	case "rt_b_f32_vec_add":
		return alCons(2, f32VecAdd)
	case "rt_b_f32_vec_scale":
		return alCons(2, f32VecScale)
	case "rt_b_i32_vec_from_list":
		return alCons(1, i32VecFromList)
	case "rt_b_i32_vec_make":
		return alCons(2, i32VecMake)
	case "rt_b_i32_vecp":
		return alCons(1, i32Vecp)
	case "rt_b_i32_vec_len":
		return alCons(1, i32VecLen)
	case "rt_b_i32_vec_ref":
		return alCons(2, i32VecRef)
	case "rt_b_i32_vec_set", "rt_fbip_i32_vec_set":
		return alCons(3, i32VecSet)
	case "rt_b_i32_vec_sum":
		return alCons(1, i32VecSum)
	case "rt_b_i32_vec_dot":
		return alCons(2, i32VecDot)
	case "rt_b_i32_vec_add":
		return alCons(2, i32VecAdd)
	case "rt_b_u8_vec_from_list":
		return alCons(1, u8VecFromList)
	case "rt_b_u8_vec_make":
		return alCons(2, u8VecMake)
	case "rt_b_u8_vecp":
		return alCons(1, u8Vecp)
	case "rt_b_u8_vec_len":
		return alCons(1, u8VecLen)
	case "rt_b_u8_vec_ref":
		return alCons(2, u8VecRef)
	case "rt_b_u8_vec_set", "rt_fbip_u8_vec_set":
		return alCons(3, u8VecSet)
	case "rt_b_u8_vec_u16_at":
		return alCons(2, u8VecU16At)
	case "rt_b_u8_vec_u32_at":
		return alCons(2, u8VecU32At)
	case "rt_b_u8_vec_u56_at":
		return alCons(2, u8VecU56At)
	case "rt_b_u8_vec_set_u16", "rt_fbip_u8_vec_set_u16":
		return alCons(3, u8VecSetU16)
	case "rt_b_u8_vec_set_u32", "rt_fbip_u8_vec_set_u32":
		return alCons(3, u8VecSetU32)
	case "rt_b_u8_vec_set_u56", "rt_fbip_u8_vec_set_u56":
		return alCons(3, u8VecSetU56)
	case "rt_b_u8_vec_copy", "rt_fbip_u8_vec_copy":
		return alCons(5, u8VecCopy)
	case "rt_b_u8_vec_fill", "rt_fbip_u8_vec_fill":
		return alCons(4, u8VecFill)
	case "rt_b_u8_vec_eq_range":
		return alCons(5, u8VecEqRange)
	case "rt_b_u8_vec_sum":
		return alCons(1, u8VecSum)
	case "rt_b_u8_vec_find":
		return alCons(3, u8VecFind)
	case "rt_b_slice":
		return alCons(3, slice)
	case "rt_b_slicep":
		return alCons(1, slicep)
	case "rt_b_slice_len":
		return alCons(1, sliceLen)
	case "rt_b_slice_ref":
		return alCons(2, sliceRef)
	case "rt_b_slice_to_string":
		return alCons(1, sliceToString)
	case "rt_b_slice_to_symbol":
		return alCons(1, sliceToSymbol)
	case "rt_b_slice_eq":
		return alCons(2, sliceEq)
	case "rt_b_strbuf_new":
		return alCons(1, strbufNew)
	case "rt_b_strbuf_len":
		return alCons(1, strbufLen)
	case "rt_b_strbuf_to_str", "rt_fbip_strbuf_to_str":
		return alCons(1, strbufToStr)
	case "rt_b_strbuf_push_byte", "rt_fbip_strbuf_push_byte":
		return alCons(2, strbufPushByteBang)
	case "rt_b_strbuf_push_str", "rt_fbip_strbuf_push_str":
		return alCons(2, strbufPushStrBang)
	case "rt_b_strbuf_push_slice", "rt_fbip_strbuf_push_slice":
		return alCons(4, strbufPushSliceBang)
	case "rt_b_strbuf_push_backref", "rt_fbip_strbuf_push_backref":
		return alCons(3, strbufPushBackrefBang)
	case "rt_b_strbuf_push_i64", "rt_fbip_strbuf_push_i64":
		return alCons(2, strbufPushI64Bang)
	case "rt_b_strbuf_push_u16", "rt_fbip_strbuf_push_u16":
		return alCons(2, strbufPushU16Bang)
	case "rt_b_strbuf_push_u32", "rt_fbip_strbuf_push_u32":
		return alCons(2, strbufPushU32Bang)
	case "rt_b_strbuf_push_u56", "rt_fbip_strbuf_push_u56":
		return alCons(2, strbufPushU56Bang)
	case "rt_b_strbuf_push_u64", "rt_fbip_strbuf_push_u64":
		return alCons(2, strbufPushU64Bang)
	case "rt_b_strbuf_push_f64", "rt_fbip_strbuf_push_f64":
		return alCons(2, strbufPushF64Bang)
	case "rt_b_strbuf_push_f32", "rt_fbip_strbuf_push_f32":
		return alCons(2, strbufPushF32Bang)
	case "rt_b_strbuf_clear", "rt_fbip_strbuf_clear":
		return alCons(1, strbufClearBang)
	case "rt_b_f64_to_bits":
		return alCons(1, f64ToBits)
	case "rt_b_bits_to_f64":
		return alCons(1, bitsToF64)
	case "rt_b_i64_popcnt":
		return alCons(1, i64Popcnt)
	case "rt_b_i64_ctz":
		return alCons(1, i64Ctz)
	case "rt_b_i64_clz":
		return alCons(1, i64Clz)
	case "rt_b_crc32_ieee_str":
		return alCons(4, crc32IeeeStr)
	case "rt_b_crc32_ieee_u8_vec":
		return alCons(4, crc32IeeeU8Vec)
	case "rt_b_adler32_update":
		return alCons(4, adler32Update)
	case "rt_b_adler32_combine":
		return alCons(3, adler32Combine)
	default:
		return xairePackedRtSpecExt(rname)
	}
}

// Resolve u64 word-arithmetic, u8-vec blit/copy-str, and sha256-slice runtime entries to host builtins.
// local
func xairePackedRtSpecExt(rname string) any {
	__xar_case_k := rname
	switch __xar_case_k {
	case "rt_b_u8_vec_copy_str", "rt_fbip_u8_vec_copy_str":
		return alCons(3, u8VecCopyStr)
	case "rt_b_u8_vec_copy_str_2d", "rt_fbip_u8_vec_copy_str_2d":
		return alCons(5, u8VecCopyStr2d)
	case "rt_b_u8_vec_blit_2d", "rt_fbip_u8_vec_blit_2d":
		return alCons(8, u8VecBlit2d)
	case "rt_b_bytes_sha256_slice":
		return alCons(4, bytesSha256Slice)
	case "rt_b_u64":
		return alCons(1, u64)
	case "rt_b_u64_to_i64":
		return alCons(1, u64ToI64)
	case "rt_b_u64_not":
		return alCons(1, u64Not)
	case "rt_b_u64_bswap":
		return alCons(1, u64Bswap)
	case "rt_b_u64_add":
		return alCons(2, u64Plus)
	case "rt_b_u64_sub":
		return alCons(2, u64_2)
	case "rt_b_u64_mul":
		return alCons(2, u64Star)
	case "rt_b_u64_mulhi":
		return alCons(2, u64Mulhi)
	case "rt_b_u64_div":
		return alCons(2, u64Div)
	case "rt_b_u64_rem":
		return alCons(2, u64Rem)
	case "rt_b_u64_add_carry":
		return alCons(2, u64AddCarry)
	case "rt_b_u64_sub_borrow":
		return alCons(2, u64SubBorrow)
	case "rt_b_u64_and":
		return alCons(2, u64And)
	case "rt_b_u64_or":
		return alCons(2, u64Or)
	case "rt_b_u64_xor":
		return alCons(2, u64Xor)
	case "rt_b_u64_shl":
		return alCons(2, u64Shl)
	case "rt_b_u64_shr":
		return alCons(2, u64Shr)
	case "rt_b_u64_sar":
		return alCons(2, u64Sar)
	case "rt_b_u64_rotl":
		return alCons(2, u64Rotl)
	case "rt_b_u64_rotr":
		return alCons(2, u64Rotr)
	case "rt_b_u64_eq":
		return alCons(2, u64Eq)
	case "rt_b_u64_lt":
		return alCons(2, u64Lt)
	case "rt_b_u64_le":
		return alCons(2, u64LtEq)
	case "rt_b_u64_gt":
		return alCons(2, u64Gt)
	case "rt_b_u64_ge":
		return alCons(2, u64GtEq)
	default:
		return nil
	}
}

// Check arena liveness before reifying a tag-1 heap cell or boxed lane from AIR-L memory.
func xairePackedDeref(x any, dgen XaaeGenSet, agen XaaeIntMap, mem XaaeMemMap) (any, any) {
	ok, dv := xaireDerefLiveHref(x, dgen, agen)
	if (ok == nil) {
		return nil, dv
	} else {
		return xaireDerefMem(dv, dgen, mem)
	}
}

// Dismantle the VM list spine first (including AIR-L heap pairs); never send VM wrappers to the host builtin.
func xairePackedList(xs any, dgen XaaeGenSet, agen XaaeIntMap, mem XaaeMemMap, acc XaaeAnyList) any {
	ok, dv := xairePackedDeref(xs, dgen, agen, mem)
	if (ok == nil) {
		return alValues(nil, dv)
	} else if (dv == nil) {
		return alValues(true, reverse(acc))
	} else if (pairp(dv) && (!alTruthy(xaireRawP(dv))) && (!alTruthy(xaireSpecialValP(dv)))) {
		return xairePackedList(alTail(dv), dgen, agen, mem, alCons(alHead(dv), acc))
	} else {
		return alValues(nil, []any{alSym("trap"), "pair", "Expected pair"})
	}
}

// Dereference argument values, reifying boxed f64 and preserving any VM arena-lifetime trap.
func xairePackedArgs(xs XaaeAnyList, dgen XaaeGenSet, agen XaaeIntMap, mem XaaeMemMap, acc XaaeAnyList) (any, any) {
	if (xs == nil) {
		return true, reverse(acc)
	} else {
		ok, dv := xairePackedDeref(alHead(xs), dgen, agen, mem)
		if (ok == nil) {
			return nil, dv
		} else {
			return xairePackedArgs(alTail(xs), dgen, agen, mem, alCons(dv, acc))
		}
	}
}

// Recover the native error type name for a virtual value passed to the host as a wrapper.
// local
func xaireVirtualTypeName(v any, mem XaaeMemMap) *string {
	if alTruthy(xaireTagHeadP(v, alSym("xaire-clo"))) {
		return "function"
	} else if alTruthy(xaireTagHeadP(v, alSym("xaire-struct"))) {
		if alEqual(nth(1, v), "vec") {
			return "vec"
		} else {
			return "struct"
		}
	} else if (alTruthy(xaireTagHeadP(v, alSym("xaire-fut"))) ||
		alTruthy(xaireTagHeadP(v, alSym("xaire-hamt-fallback")))) {
		return "object"
	} else if alTruthy(xaireTagHeadP(v, alSym("xaire-href"))) {
		__xar_case_k := nth(2, v)
		switch __xar_case_k {
		case 1:
			return "pair"
		case 2:
			return "string"
		case 3:
			return "symbol"
		case 4:
			return "function"
		case 6:
			return "integer"
		case 5:
			__xar_case_k_2 := xaireHrefHdrKind(nth(1, v), mem)
			switch __xar_case_k_2 {
			case 56:
				return "f64-vec"
			case 72:
				return "pid"
			case 88:
				return "f32-vec"
			case 104:
				return "vec"
			case 120, 152:
				return "struct"
			case 136:
				return "i64-vec"
			case 168:
				return "map"
			case 184:
				return "i32-vec"
			case 200:
				return "slice"
			case 216:
				return "f64"
			case 248:
				return "u8-vec"
			default:
				return "object"
			}
		default:
			return "object"
		}
	} else if alTruthy(else_) {
		return nil
	} else {
		panic("non-exhaustive")
	}
}

// Run a checked host builtin and translate its native error into a catchable interpreter trap.
// !caps: !try
func xairePackedApply(rname string, f any, args XaaeAnyList, astk XaaeArenaStack, mem XaaeMemMap) (any, any) {
	r := xaTry(
		func() any {
			return alApply(f, args)
		},
	)
	if alEq(alVecRef(r, 0), alSym("ok")) {
		v := alVecRef(r, 1)
		return true, []any{func() any { if ((v == nil) || symbolp(v) || alTruthy(xaireFixnumP(v))) { return v }; return xaireWrapArena(v, astk) }()}
	} else {
		raw := alVecRef(r, 1)
		n := func() any { if stringp(raw) { return alLen(raw) }; return 0 }()
		msg := func() any { if ((n > 0) && (alAt(raw, alWrap((n - 1))) == 10)) { return alSub(raw, 0, alWrap((n - 1))) }; return raw }()
		kind := func() any {
			if (alEqual(msg, "Index out of bounds") ||
				(stringp(msg) && (alLen(msg) >= 24) && alEqual(alSub(msg, 0, 24), "Vector size out of range"))) {
				return "bounds"
			} else if alEqual(msg, "Expected pair") {
				return "pair"
			} else if alEqual(msg, "Division by zero") {
				return "div0"
			} else {
				return "type"
			}
		}()
		bitsOp := (alEqual(rname, "rt_b_f64_to_bits") || alEqual(rname, "rt_b_bits_to_f64"))
		strbufOp := alOr(
			bitsOp,
			func() any {
				return alOr(
					stringEqAt(rname, 0, "rt_b_strbuf_"),
					func() any {
						return stringEqAt(rname, 0, "rt_fbip_strbuf_")
					},
				)
			},
		)
		prefix := func() any {
			if (!(alTruthy(strbufOp) && stringp(msg))) {
				return nil
			} else if alTruthy(stringEqAt(msg, 0, "strbuf: expected builder, got ")) {
				return "strbuf: expected builder, got "
			} else if (alTruthy(stringEqAt(msg, 0, "expected an f64 value, got ")) &&
				(alTruthy(bitsOp) || pairp(alTail(args)))) {
				return "expected an f64 value, got "
			} else if alTruthy(else_) {
				return nil
			} else {
				return nil
			}
		}()
		virtualType := func() any {
			if (prefix == nil) {
				return nil
			} else if (alTruthy(bitsOp) || alTruthy(stringEqAt(prefix, 0, "strbuf"))) {
				return xaireVirtualTypeName(alHead(args), mem)
			} else if alTruthy(else_) {
				return xaireVirtualTypeName(alHead(alTail(args)), mem)
			} else {
				return nil
			}
		}()
		return nil, []any{
			alSym("trap"),
			kind,
			func() any {
				if alTruthy(virtualType) {
					return alCat(prefix, virtualType, "\n")
				} else if alTruthy(strbufOp) {
					return raw
				} else if alTruthy(else_) {
					return msg
				} else {
					return nil
				}
			}(),
		}
	}
}

// Dispatch constructor and accessor calls through the same fallback for AIR-H, AIR-L and builtin closures.
// !caps: !try
func xaireCallPackedRt(rname string, spec any, vals XaaeAnyList, st XaaeState) any {
	argc := alHead(spec)
	f := alTail(spec)
	dgen := xaireStDgen(st)
	agen := xaireStAgen(st)
	mem := xaireStMem(st)
	astk := xaireStAstk(st)
	if (!(xaireListLen(vals) == argc)) {
		return alValues(nil, []any{alSym("trap"), "arity", alCat(rname, " expects ", alStr(argc), " args")})
	} else if ((alLen(rname) >= 10) &&
		alEqual(alSub(rname, alWrap((alLen(rname) - 10)), alLen(rname)), "_from_list")) {
		ok, xs := xairePackedList(alHead(vals), dgen, agen, mem, nil)
		if (ok == nil) {
			return alValues(nil, xs)
		} else {
			ok2, elems := xairePackedArgs(xs, dgen, agen, mem, nil)
			if (ok2 == nil) {
				return alValues(nil, elems)
			} else {
				return xairePackedApply(rname, f, []any{elems}, astk, mem)
			}
		}
	} else {
		ok, args := xairePackedArgs(vals, dgen, agen, mem, nil)
		if (ok == nil) {
			return alValues(nil, args)
		} else {
			return xairePackedApply(rname, f, args, astk, mem)
		}
	}
}

// Recognize the same byte primitives from a direct runtime call or a first-class builtin closure.
func xaireByteOp(key string) any {
	__xar_case_k := key
	switch __xar_case_k {
	case "bytes-byte", "rt_b_bytes_byte":
		return []any{"rt_b_bytes_byte", 1, alSym("byte")}
	case "bytes-u32", "rt_b_bytes_u32":
		return []any{"rt_b_bytes_u32", 1, alSym("u32")}
	case "bytes-u64", "rt_b_bytes_u64":
		return []any{"rt_b_bytes_u64", 1, alSym("u64")}
	case "bytes-concat", "rt_b_bytes_concat":
		return []any{"rt_b_bytes_concat", 1, alSym("concat")}
	case "bytes-u32-at", "rt_b_bytes_u32_at":
		return []any{"rt_b_bytes_u32_at", 2, alSym("u32-at"), 4}
	case "bytes-u16-at", "rt_b_bytes_u16_at":
		return []any{"rt_b_bytes_u16_at", 2, alSym("u16-at"), 2}
	case "bytes-u56-at", "rt_b_bytes_u56_at":
		return []any{"rt_b_bytes_u56_at", 2, alSym("u56-at"), 7}
	case "bytes-u16be-at", "rt_b_bytes_u16be_at":
		return []any{"rt_b_bytes_u16be_at", 2, alSym("u16be-at"), 2}
	case "bytes-u32be-at", "rt_b_bytes_u32be_at":
		return []any{"rt_b_bytes_u32be_at", 2, alSym("u32be-at"), 4}
	case "bytes-f64-at", "rt_b_bytes_f64_at":
		return []any{"rt_b_bytes_f64_at", 2, alSym("f64-at"), 8}
	case "bytes-f32-at", "rt_b_bytes_f32_at":
		return []any{"rt_b_bytes_f32_at", 2, alSym("f32-at"), 4}
	case "bytes-f64be-at", "rt_b_bytes_f64be_at":
		return []any{"rt_b_bytes_f64be_at", 2, alSym("f64be-at"), 8}
	case "bytes-u64-at", "rt_b_bytes_u64_at":
		return []any{"rt_b_bytes_u64_at", 2, alSym("u64-at"), 8}
	case "bytes-i64-at", "rt_b_bytes_i64_at":
		return []any{"rt_b_bytes_i64_at", 2, alSym("i64-at"), 8}
	case "bytes-patch-u32", "rt_b_bytes_patch_u32":
		return []any{"rt_b_bytes_patch_u32", 3, alSym("patch"), 4}
	case "bytes-skip-ws", "rt_b_bytes_skip_ws":
		return []any{"rt_b_bytes_skip_ws", 2, alSym("ws")}
	case "bytes-scan-atom", "rt_b_bytes_scan_atom":
		return []any{"rt_b_bytes_scan_atom", 2, alSym("atom")}
	case "bytes-find-byte", "rt_b_bytes_find_byte":
		return []any{"rt_b_bytes_find_byte", 3, alSym("find")}
	case "bytes-find-non-ascii", "rt_b_bytes_find_non_ascii":
		return []any{"rt_b_bytes_find_non_ascii", 2, alSym("non-ascii")}
	case "bytes-find-html-special", "rt_b_bytes_find_html_special":
		return []any{"rt_b_bytes_find_html_special", 2, alSym("html")}
	case "bytes-find-byte-in", "rt_b_bytes_find_byte_in":
		return []any{"rt_b_bytes_find_byte_in", 4, alSym("find-in")}
	case "bytes-find-json-special", "rt_b_bytes_find_json_special":
		return []any{"rt_b_bytes_find_json_special", 3, alSym("special")}
	case "bytes-skip-json-ws", "rt_b_bytes_skip_json_ws":
		return []any{"rt_b_bytes_skip_json_ws", 3, alSym("json-ws")}
	case "bytes-write-file", "rt_b_bytes_write_file":
		return []any{"rt_b_bytes_write_file", 3, alSym("write")}
	case "bytes-xxh32", "rt_b_bytes_xxh32":
		return []any{"rt_b_bytes_xxh32", 4, alSym("xxh32")}
	case "bytes-xxh64", "rt_b_bytes_xxh64":
		return []any{"rt_b_bytes_xxh64", 4, alSym("xxh64")}
	case "bytes-xxh64-low", "rt_b_bytes_xxh64_low":
		return []any{"rt_b_bytes_xxh64_low", 4, alSym("xxh64-low")}
	default:
		return nil
	}
}

// Interpret the range hashes like the native rt_w1d_xxh_entry: a string ("Expected string"), then three exact
// integers ("Expected integer"), then 0 <= start <= end <= (len s); the host builtin hashes the range and a BigInt
// XXH64 is arena-wrapped like every interpreted allocation.
func xaireByteXxh(op AlSym, args XaaeAnyList, dgen XaaeGenSet, astk XaaeArenaStack, mem XaaeMemMap) any {
	okS, s := xaireDerefMem(nth(0, args), dgen, mem)
	okA, a := xaireDerefMem(nth(1, args), dgen, mem)
	okB, b := xaireDerefMem(nth(2, args), dgen, mem)
	okK, k := xaireDerefMem(nth(3, args), dgen, mem)
	if (okS == nil) {
		return alValues(nil, s)
	} else if (okA == nil) {
		return alValues(nil, a)
	} else if (okB == nil) {
		return alValues(nil, b)
	} else if (okK == nil) {
		return alValues(nil, k)
	} else if (!stringp(s)) {
		return alValues(nil, []any{alSym("trap"), "type", "Expected string"})
	} else if (!(alTruthy(integerp(a)) && alTruthy(integerp(b)) && alTruthy(integerp(k)))) {
		return alValues(nil, []any{alSym("trap"), "type", "Expected integer"})
	} else if ((!alTruthy(fixnump(a))) || (!alTruthy(fixnump(b))) || (a < 0) || (b < a) || (b > alLen(s))) {
		return alValues(nil, []any{alSym("trap"), "bounds", "Index out of bounds"})
	} else {
		h := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("xxh32"):
				return bytesXxh32(s, a, b, k)
			case alSym("xxh64"):
				return bytesXxh64(s, a, b, k)
			default:
				return bytesXxh64Low(s, a, b, k)
			}
		}()
		return alValues(true, []any{func() any { if alTruthy(fixnump(h)) { return h }; return xaireWrapArena(h, astk) }()})
	}
}

// Resolve the interpreted cons spine and each arena-wrapped string before concatenating.
func xaireByteConcat(xs any, dgen XaaeGenSet, mem XaaeMemMap, acc XaaeStrList) any {
	ok, rest := xaireDerefMem(xs, dgen, mem)
	if (ok == nil) {
		return alValues(nil, rest)
	} else if (rest == nil) {
		return alValues(true, bytesConcat(reverse(acc)))
	} else if ((!pairp(rest)) || alTruthy(xaireRawP(rest)) || alTruthy(xaireSpecialValP(rest))) {
		return alValues(nil, []any{alSym("trap"), "type", "Expected pair"})
	} else {
		okItem, item := xaireDerefMem(alHead(rest), dgen, mem)
		if (okItem == nil) {
			return alValues(nil, item)
		} else if (!stringp(item)) {
			return alValues(nil, []any{alSym("trap"), "type", "Expected string"})
		} else {
			return xaireByteConcat(alTail(rest), dgen, mem, alCons(item, acc))
		}
	}
}

// Distinguish reader/patch range checks from scanner offsets (which clamp in the native primitive).
func xaireByteIndexed(op AlSym, width any, text string, args XaaeAnyList, dgen XaaeGenSet, astk XaaeArenaStack, mem XaaeMemMap) any {
	ok, i := xaireDerefMem(alHead(args), dgen, mem)
	if (ok == nil) {
		return alValues(nil, i)
	} else if ((!alTruthy(xaireFixnumP(i))) || (alTruthy(width) && ((i < 0) || ((i + width) > alLen(text))))) {
		return alValues(nil, []any{alSym("trap"), "bounds", "Index out of bounds"})
	} else if alEq(op, alSym("ws")) {
		return alValues(true, []any{bytesSkipWs(text, i)})
	} else if alEq(op, alSym("atom")) {
		return alValues(true, []any{bytesScanAtom(text, i)})
	} else if alEq(op, alSym("html")) {
		return alValues(true, []any{bytesFindHtmlSpecial(text, i)})
	} else if alEq(op, alSym("non-ascii")) {
		if ((i < 0) || (i > alLen(text))) {
			return alValues(nil, []any{alSym("trap"), "bounds", "Index out of bounds"})
		} else {
			return alValues(true, []any{bytesFindNonAscii(text, i)})
		}
	} else if alEq(op, alSym("patch")) {
		okValue, n := xaireDerefMem(alHead(alTail(args)), dgen, mem)
		if (okValue == nil) {
			return alValues(nil, n)
		} else if (!numberp(n)) {
			return alValues(nil, []any{alSym("trap"), "type", "Expected integer"})
		} else {
			return alValues(true, []any{xaireWrapArena(bytesPatchU32(text, i, alMod(n, 4294967296)), astk)})
		}
	} else if (alEq(op, alSym("find-in")) || alEq(op, alSym("special")) || alEq(op, alSym("json-ws"))) {
		okEnd, end := xaireDerefMem(alHead(alTail(args)), dgen, mem)
		if (okEnd == nil) {
			return alValues(nil, end)
		} else if (!alTruthy(xaireFixnumP(end))) {
			return alValues(nil, []any{alSym("trap"), "bounds", "Index out of bounds"})
		} else if alEq(op, alSym("special")) {
			return alValues(true, []any{bytesFindJsonSpecial(text, i, end)})
		} else if alEq(op, alSym("json-ws")) {
			return alValues(true, []any{bytesSkipJsonWs(text, i, end)})
		} else {
			okByte, n := xaireDerefMem(nth(2, args), dgen, mem)
			if (okByte == nil) {
				return alValues(nil, n)
			} else if (!alTruthy(xaireFixnumP(n))) {
				return alValues(nil, []any{alSym("trap"), "bounds", "Index out of bounds"})
			} else {
				return alValues(true, []any{bytesFindByteIn(text, i, end, n)})
			}
		}
	} else if alEq(op, alSym("find")) {
		okByte, n := xaireDerefMem(alHead(alTail(args)), dgen, mem)
		if (okByte == nil) {
			return alValues(nil, n)
		} else if (!alTruthy(xaireFixnumP(n))) {
			return alValues(nil, []any{alSym("trap"), "bounds", "Index out of bounds"})
		} else {
			return alValues(true, []any{bytesFindByte(text, i, n)})
		}
	} else {
		n := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("u32-at"):
				return bytesU32At(text, i)
			case alSym("u64-at"):
				return bytesU64At(text, i)
			case alSym("u16-at"):
				return bytesU16At(text, i)
			case alSym("u56-at"):
				return bytesU56At(text, i)
			case alSym("u16be-at"):
				return bytesU16beAt(text, i)
			case alSym("u32be-at"):
				return bytesU32beAt(text, i)
			case alSym("f64-at"):
				return bytesF64At(text, i)
			case alSym("f32-at"):
				return bytesF32At(text, i)
			case alSym("f64be-at"):
				return bytesF64beAt(text, i)
			default:
				return bytesI64At(text, i)
			}
		}()
		return alValues(true, []any{func() any { if alTruthy(xaireFixnumP(n)) { return n }; return xaireWrapArena(n, astk) }()})
	}
}

// Interpret pure binary primitives without bypassing the interpreter's ban on host filesystem writes.
func xaireCallByteOp(spec XaaeAnyList, args XaaeAnyList, st XaaeState) any {
	rname := alHead(spec)
	arity := nth(1, spec)
	op := nth(2, spec)
	dgen := xaireStDgen(st)
	mem := xaireStMem(st)
	astk := xaireStAstk(st)
	if (!(xaireListLen(args) == arity)) {
		return alValues(nil, []any{alSym("trap"), "arity", alCat(rname, " expects ", alStr(arity), " args")})
	} else if alEq(op, alSym("write")) {
		return alValues(nil, []any{alSym("trap"), "cap", "bytes-write-file not permitted in interpreter"})
	} else if alEq(op, alSym("concat")) {
		ok, text := xaireByteConcat(alHead(args), dgen, mem, nil)
		if (ok == nil) {
			return alValues(nil, text)
		} else {
			return alValues(true, []any{xaireWrapArena(text, astk)})
		}
	} else if (alEq(op, alSym("xxh32")) || alEq(op, alSym("xxh64")) || alEq(op, alSym("xxh64-low"))) {
		return xaireByteXxh(op, args, dgen, astk, mem)
	} else if alEq(op, alSym("find-in")) {
		okByte, n := xaireDerefMem(nth(3, args), dgen, mem)
		if (okByte == nil) {
			return alValues(nil, n)
		} else if (!alTruthy(xaireFixnumP(n))) {
			return alValues(nil, []any{alSym("trap"), "bounds", "Index out of bounds"})
		} else {
			ok, v := xaireDerefMem(alHead(args), dgen, mem)
			if (ok == nil) {
				return alValues(nil, v)
			} else if (!stringp(v)) {
				return alValues(nil, []any{alSym("trap"), "type", "Expected string"})
			} else {
				return xaireByteIndexed(op, nth(3, spec), v, alTail(args), dgen, astk, mem)
			}
		}
	} else {
		ok, v := xaireDerefMem(alHead(args), dgen, mem)
		if (ok == nil) {
			return alValues(nil, v)
		} else if (arity == 1) {
			if (!numberp(v)) {
				return alValues(nil, []any{alSym("trap"), "type", "Expected integer"})
			} else {
				text := func() any {
					__xar_case_k := op
					switch __xar_case_k {
					case alSym("byte"):
						return bytesByte(alMod(v, 256))
					case alSym("u32"):
						return bytesU32(alMod(v, 4294967296))
					default:
						return bytesU64(alMod(v, alBigInt("18446744073709551616")))
					}
				}()
				return alValues(true, []any{func() any { if alEq(op, alSym("byte")) { return text }; return xaireWrapArena(text, astk) }()})
			}
		} else if (!stringp(v)) {
			return alValues(nil, []any{alSym("trap"), "type", "Expected string"})
		} else {
			return xaireByteIndexed(op, nth(3, spec), v, alTail(args), dgen, astk, mem)
		}
	}
}

// Reads a runtime operand without following references past the lifetime of their arena.
func xaireDerefLiveHref(v any, dgen XaaeGenSet, agen XaaeIntMap) (any, any) {
	ok, dv := xaireDeref(v, dgen)
	if (alTruthy(ok) && alTruthy(xaireTagHeadP(dv, alSym("xaire-href")))) {
		okl, res := xaireCheckAddrLive(nth(1, dv), dgen, agen)
		if alTruthy(okl) {
			return true, dv
		} else {
			return nil, res
		}
	} else {
		return ok, dv
	}
}

// Recognizes a user pair after shallow dereferencing (including AIR-L heap cons cells).
func xaireRtPairP(v any) bool {
	return (pairp(v) && (!alTruthy(xaireRawP(v))) && (!alTruthy(xaireSpecialValP(v))))
}

// Checks for a byte match using boxed source arguments and the public runtime errors.
func xaireRtStringEqAt(vals XaaeAnyList, dgen XaaeGenSet, mem XaaeMemMap) (any, any) {
	if (!(xaireListLen(vals) == 3)) {
		return nil, []any{alSym("trap"), "arity", "rt_b_string_eq_at expects 3 args"}
	} else {
		ok1, s := xaireDerefMem(nth(0, vals), dgen, mem)
		if (ok1 == nil) {
			return nil, s
		} else {
			ok2, i := xaireDerefMem(nth(1, vals), dgen, mem)
			if (ok2 == nil) {
				return nil, i
			} else {
				ok3, pat := xaireDerefMem(nth(2, vals), dgen, mem)
				if (ok3 == nil) {
					return nil, pat
				} else if ((!stringp(s)) || (!stringp(pat))) {
					return nil, []any{alSym("trap"), "type", "Expected string\n"}
				} else if (!numberp(i)) {
					return nil, []any{alSym("trap"), "type", "Expected integer\n"}
				} else {
					return true, []any{
						alAnd(
							xaireFixnumP(i),
							func() any {
								return alAnd((i >= 0), func() any { return stringEqAt(s, i, pat) })
							},
						),
					}
				}
			}
		}
	}
}

// Validates each cons cell and string independently, retaining the original first element for singleton joins.
func xaireRtJoinLoop(xs any, sep string, dgen XaaeGenSet, mem XaaeMemMap, astk XaaeArenaStack, first any, rev XaaeStrList) any {
	ok, v := xaireDerefMem(xs, dgen, mem)
	if (ok == nil) {
		return alValues(nil, v)
	} else if (v == nil) {
		return alValues(true, []any{
			func() any {
				if (rev == nil) {
					return ""
				} else if (alTail(rev) == nil) {
					return first
				} else {
					return xaireWrapArena(stringJoin(reverse(rev), sep), astk)
				}
			}(),
		})
	} else if (!alTruthy(xaireRtPairP(v))) {
		return alValues(nil, []any{alSym("trap"), "type", "Expected pair\n"})
	} else {
		oks, s := xaireDeref(alHead(v), dgen)
		if (oks == nil) {
			return alValues(nil, s)
		} else if (!stringp(s)) {
			return alValues(nil, []any{alSym("trap"), "type", "Expected string\n"})
		} else {
			return xaireRtJoinLoop(
				alTail(v),
				sep,
				dgen,
				mem,
				astk,
				func() any { if (rev == nil) { return alHead(v) }; return first }(),
				alCons(s, rev),
			)
		}
	}
}

// Validates separator and list elements for `rt_b_string_join` (both direct calls and closures).
func xaireRtStringJoin(vals XaaeAnyList, dgen XaaeGenSet, mem XaaeMemMap, astk XaaeArenaStack) (any, any) {
	if (!(xaireListLen(vals) == 2)) {
		return nil, []any{alSym("trap"), "arity", "rt_b_string_join expects 2 args"}
	} else {
		ok, sep := xaireDeref(nth(1, vals), dgen)
		if (ok == nil) {
			return nil, sep
		} else if (!stringp(sep)) {
			return nil, []any{alSym("trap"), "type", "Expected string\n"}
		} else {
			return xaireRtJoinLoop(alHead(vals), sep, dgen, mem, astk, nil, nil)
		}
	}
}

// Dispatches boxed sequence operations (`len`, `at`, `elt`), delegating packed vectors and slices to `xaire-call-packed-rt`.
// !caps: !try
func xaireRtSequence(rname string, vals XaaeAnyList, dgen XaaeGenSet, mem XaaeMemMap, st XaaeState) (any, any) {
	lenP := alEqual(rname, "rt_b_len")
	eltP := alEqual(rname, "rt_b_elt")
	n := func() any { if alTruthy(lenP) { return 1 }; return 2 }()
	if (!(xaireListLen(vals) == n)) {
		return nil, []any{alSym("trap"), "arity", alCat(rname, " expects ", alStr(n), " args")}
	} else {
		ok, v := xaireDerefLiveHref(alHead(vals), dgen, xaireStAgen(st))
		if (ok == nil) {
			return nil, v
		} else {
			href := xaireTagHeadP(v, alSym("xaire-href"))
			addr := func() any { if alTruthy(href) { return nth(1, v) }; return 0 }()
			hk := func() any { if (alTruthy(href) && (nth(2, v) == 5) && (!(mem == nil))) { return xaireHrefHdrKind(addr, mem) }; return nil }()
			hkm := func() any { if numberp(hk) { return hk }; return -1 }()
			vecLike := alOr(
				vecp(v),
				func() any {
					return alOr(
						xaireTagHeadP(v, alSym("xaire-struct")),
						func() any {
							return ((hkm == 104) || (hkm == 120) || (hkm == 152))
						},
					)
				},
			)
			listLike := alOr(
				(v == nil),
				func() any {
					return alOr(xaireRtPairP(v), func() any { return alAnd(href, func() any { return (nth(2, v) == 1) }) })
				},
			)
			if alTruthy(lenP) {
				if stringp(v) {
					return true, []any{alLen(v)}
				} else if alTruthy(slicep(v)) {
					return true, []any{alLen(v)}
				} else if mapp(v) {
					return true, []any{xaireMapCount(v)}
				} else if (hkm == 168) {
					return xaireCallRt("rt_b_map_len", vals, st)
				} else if ((hkm == 56) || (hkm == 88) || (hkm == 136) || (hkm == 184) || (hkm == 248)) {
					return true, []any{xaireUnwrapInt(xaireMemLoad(mem, (addr + 8), "i64"))}
				} else if (hkm == 200) {
					return true, []any{xaireUnwrapInt(xaireMemLoad(mem, (addr + 24), "i64"))}
				} else if i64Vecp(v) {
					return true, []any{alLen(v)}
				} else if i32Vecp(v) {
					return true, []any{alLen(v)}
				} else if u8Vecp(v) {
					return true, []any{alLen(v)}
				} else if f64Vecp(v) {
					return true, []any{alLen(v)}
				} else if f32Vecp(v) {
					return true, []any{alLen(v)}
				} else if alTruthy(vecLike) {
					return xaireCallRt("rt_b_vec_len", vals, st)
				} else if alTruthy(listLike) {
					return xaireRtListLength(v, dgen, mem, 0)
				} else {
					return nil, []any{
						alSym("trap"),
						"type",
						alCat("len expects str, vec, map, slice, or list, got ", xaireRtTypeName(v, mem), "\n"),
					}
				}
			} else if stringp(v) {
				return xaireCallRt(
					func() any { if alTruthy(eltP) { return "rt_b_string_ref" }; return "rt_b_char_code_at" }(),
					vals,
					st,
				)
			} else if alTruthy(vecLike) {
				return xaireCallRt("rt_b_vec_ref", vals, st)
			} else if ((!alTruthy(eltP)) && alTruthy(slicep(v))) {
				return xaireCallRt("rt_b_slice_ref", vals, st)
			} else if ((!alTruthy(eltP)) && i64Vecp(v)) {
				return xaireCallRt("rt_b_i64_vec_ref", vals, st)
			} else if ((!alTruthy(eltP)) && f64Vecp(v)) {
				return xaireCallRt("rt_b_f64_vec_ref", vals, st)
			} else if ((!alTruthy(eltP)) && f32Vecp(v)) {
				return xaireCallRt("rt_b_f32_vec_ref", vals, st)
			} else if ((!alTruthy(eltP)) && i32Vecp(v)) {
				return xaireCallRt("rt_b_i32_vec_ref", vals, st)
			} else if ((!alTruthy(eltP)) && u8Vecp(v)) {
				return xaireCallRt("rt_b_u8_vec_ref", vals, st)
			} else if (alTruthy(listLike) || alTruthy(eltP)) {
				return xaireCallRt("rt_b_nth", []any{nth(1, vals), v}, st)
			} else {
				return nil, []any{
					alSym("trap"),
					"type",
					alCat("at expects str, list, vec, typed vec, or slice, got ", xaireRtTypeName(v, mem), "\n"),
				}
			}
		}
	}
}

// Names boxed values (including AIR-L heap f64, BigInt, and map hrefs) in polymorphic collection diagnostics.
func xaireRtTypeName(v any, mem XaaeMemMap) string {
	if numberp(v) {
		return "integer"
	} else if f64p(v) {
		return "f64"
	} else if symbolp(v) {
		return "symbol"
	} else if mapp(v) {
		return "map"
	} else if alTruthy(strbufp(v)) {
		return "strbuf"
	} else if alTruthy(xaireTagHeadP(v, alSym("xaire-clo"))) {
		return "function"
	} else if alTruthy(xaireTagHeadP(v, alSym("xaire-href"))) {
		tg := nth(2, v)
		if (tg == 6) {
			return "integer"
		} else if (tg == 4) {
			return "function"
		} else if ((tg == 5) && (!(mem == nil))) {
			hk := xaireHrefHdrKind(nth(1, v), mem)
			if alEqual(hk, 216) {
				return "f64"
			} else if alEqual(hk, 168) {
				return "map"
			} else if alEqual(hk, 208) {
				return "strbuf"
			} else {
				return "object"
			}
		} else {
			return "object"
		}
	} else {
		return "object"
	}
}

// Reads either field without losing access to virtual heap-backed pairs.
func xaireRtPairField(v any, carP bool, dgen XaaeGenSet, mem XaaeMemMap) any {
	ok, p := xaireDerefMem(v, dgen, mem)
	if (ok == nil) {
		return alValues(nil, p)
	} else if (p == nil) {
		return alValues(true, nil)
	} else if (!alTruthy(xaireRtPairP(p))) {
		return alValues(nil, []any{alSym("trap"), "type", "Expected pair\n"})
	} else {
		return alValues(true, func() any { if alTruthy(carP) { return alHead(p) }; return alTail(p) }())
	}
}

// Implements pair accessors for both runtime calls and first-class closures.
func xaireRtAccessor(rname string, vals XaaeAnyList, dgen XaaeGenSet, mem XaaeMemMap) (any, any) {
	if (!(xaireListLen(vals) == 1)) {
		return nil, []any{alSym("trap"), "arity", alCat(rname, " expects 1 arg")}
	} else {
		ok, v := xaireRtPairField(
	alHead(vals),
	(alEqual(rname, "rt_b_car") || alEqual(rname, "rt_b_caar") || alEqual(rname, "rt_b_cdar")),
	dgen,
	mem,
)
		if (ok == nil) {
			return nil, v
		} else if (alEqual(rname, "rt_b_car") || alEqual(rname, "rt_b_cdr")) {
			return true, []any{v}
		} else {
			ok2, w := xaireRtPairField(v, (alEqual(rname, "rt_b_caar") || alEqual(rname, "rt_b_cadr")), dgen, mem)
			if alTruthy(ok2) {
				return true, []any{w}
			} else {
				return nil, w
			}
		}
	}
}

// Finds a member tail or association entry without copying it, preserving object identity.
func xaireRtListSearch(needle any, xs any, assocP bool, dgen XaaeGenSet, mem XaaeMemMap) any {
	ok, v := xaireDerefMem(xs, dgen, mem)
	if (ok == nil) {
		return alValues(nil, v)
	} else if (!alTruthy(xaireRtPairP(v))) {
		return alValues(true, []any{nil})
	} else {
		oke, entry := func() any { if alTruthy(assocP) { return xaireDerefMem(alHead(v), dgen, mem) }; return alValues(true, nil) }()
		if (oke == nil) {
			return alValues(nil, entry)
		} else if (alTruthy(assocP) && (!alTruthy(xaireRtPairP(entry)))) {
			return xaireRtListSearch(needle, alTail(v), assocP, dgen, mem)
		} else {
			okm, hit := xaireDeepEqualWl(
	[]any{alCons(needle, func() any { if alTruthy(assocP) { return alHead(entry) }; return alHead(v) }())},
	dgen,
	mem,
)
			if (okm == nil) {
				return alValues(nil, hit)
			} else if alTruthy(hit) {
				return alValues(true, []any{func() any { if alTruthy(assocP) { return alHead(v) }; return xs }()})
			} else {
				return xaireRtListSearch(needle, alTail(v), assocP, dgen, mem)
			}
		}
	}
}

// Moves a reversed prefix onto an arbitrary (possibly dotted) list tail.
func xaireRtAppendPrefix(rev XaaeAnyList, tail any) any {
	if (rev == nil) {
		return tail
	} else {
		return xaireRtAppendPrefix(alTail(rev), alCons(alHead(rev), tail))
	}
}

// Copies the cons prefixes of each argument except the final tail, which may be any value.
func xaireRtAppendLoop(cur any, rest XaaeAnyList, rev XaaeAnyList, dgen XaaeGenSet, mem XaaeMemMap, astk XaaeArenaStack) (any, any) {
	if (rest == nil) {
		return true, []any{func() any { if (rev == nil) { return cur }; return xaireWrapArena(xaireRtAppendPrefix(rev, cur), astk) }()}
	} else {
		ok, v := xaireDerefMem(cur, dgen, mem)
		if (ok == nil) {
			return nil, v
		} else if alTruthy(xaireRtPairP(v)) {
			return xaireRtAppendLoop(alTail(v), rest, alCons(alHead(v), rev), dgen, mem, astk)
		} else {
			return xaireRtAppendLoop(alHead(rest), alTail(rest), rev, dgen, mem, astk)
		}
	}
}

// Applies the pure collection calls whose result can be represented as a host map or list.
func xaireRtMapOp(rname string, vals XaaeAnyList, dgen XaaeGenSet, agen XaaeIntMap, mem XaaeMemMap, astk XaaeArenaStack) any {
	keysP := alEqual(rname, "rt_b_map_keys")
	pairsP := alEqual(rname, "rt_b_map_from_pairs")
	mergeP := alEqual(rname, "rt_b_map_merge")
	n := func() any { if (alTruthy(keysP) || alTruthy(pairsP)) { return 1 }; return 2 }()
	if (!(xaireListLen(vals) == n)) {
		return alValues(nil, []any{alSym("trap"), "arity", alCat(rname, " expects ", alStr(n), " args")})
	} else if alTruthy(pairsP) {
		return xaireRtMapPairs(alHead(vals), map[any]any{}, dgen, agen, mem, astk)
	} else {
		ok, m := xaireDerefMem(alHead(vals), dgen, mem)
		if (ok == nil) {
			return alValues(nil, m)
		} else if (!mapp(m)) {
			return alValues(nil, []any{alSym("trap"), "type", "Expected map\n"})
		} else if alTruthy(keysP) {
			return alValues(true, []any{xaireWrapArena(xaireMapOrigKeys(m), astk)})
		} else {
			ok2, k := xaireDerefMem(nth(1, vals), dgen, mem)
			if (ok2 == nil) {
				return alValues(nil, k)
			} else if alTruthy(mergeP) {
				if (!mapp(k)) {
					return alValues(nil, []any{alSym("trap"), "type", "Expected map\n"})
				} else {
					return alValues(true, []any{xaireWrapArena(xaireMapMerge(m, k), astk)})
				}
			} else {
				ok3, err := xaireCheckNoDeadWl([]any{nth(1, vals)}, dgen, agen)
				if alTruthy(ok3) {
					return alValues(true, []any{xaireWrapArena(alDel(m, xaireMapKey(k, mem)), astk)})
				} else {
					return alValues(nil, err)
				}
			}
		}
	}
}

// Builds the map in source order so the last occurrence of each key wins.
func xaireRtMapPairs(xs any, m XaaeAnyMap, dgen XaaeGenSet, agen XaaeIntMap, mem XaaeMemMap, astk XaaeArenaStack) any {
	ok, v := xaireDerefMem(xs, dgen, mem)
	if (ok == nil) {
		return alValues(nil, v)
	} else if (!alTruthy(xaireRtPairP(v))) {
		return alValues(true, []any{xaireWrapArena(m, astk)})
	} else {
		oke, entry := xaireDerefMem(alHead(v), dgen, mem)
		if (oke == nil) {
			return alValues(nil, entry)
		} else if (!alTruthy(xaireRtPairP(entry))) {
			return alValues(nil, []any{alSym("trap"), "type", "Expected pair\n"})
		} else {
			okc, err := xaireCheckNoDeadWl([]any{alHead(entry)}, dgen, agen)
			if (okc == nil) {
				return alValues(nil, err)
			} else {
				okk, key := xaireDerefMem(alHead(entry), dgen, mem)
				if alTruthy(okk) {
					return xaireRtMapPairs(alTail(v), xaireMapPutKey(m, key, alTail(entry), mem), dgen, agen, mem, astk)
				} else {
					return alValues(nil, key)
				}
			}
		}
	}
}

// Host closure sentinel substituted for VM closures during format-sexp/format-program so nested functions print as #<fn>.
func xaireFmtFnSentinel(x any) any {
	return x
}

// Unforgeable private closure tag marking pre-formatted opaque AIR-L heap values (e.g. kind-168 maps of any length).
func xaireFmtRawTag(x any) any {
	return alCons(x, nil)
}

// Formats non-structural tag-5 AIR-L heap objects (#<map:N>, packed vecs, pid, future, or #<obj>) in O(1).
func xaireHrefOpaqueSexp(addr any, hk int64, mem XaaeMemMap) string {
	if (hk == 168) {
		mlen := xaireUnwrapInt(xaireMemLoad(mem, (addr + 8), "i64"))
		if (numberp(mlen) && (mlen >= 0)) {
			return alCat("#<map:", alCat(alStr(mlen), ">"))
		} else {
			return "#<obj>"
		}
	} else if ((hk == 136) || (hk == 56) || (hk == 88) || (hk == 184) || (hk == 248)) {
		vlen := xaireUnwrapInt(xaireMemLoad(mem, (addr + 8), "i64"))
		pfx := func() any {
			if (hk == 136) {
				return "#<i64-vec:"
			} else if (hk == 56) {
				return "#<f64-vec:"
			} else if (hk == 88) {
				return "#<f32-vec:"
			} else if (hk == 184) {
				return "#<i32-vec:"
			} else {
				return "#<u8-vec:"
			}
		}()
		if (numberp(vlen) && (vlen >= 0)) {
			return alCat(pfx, alCat(alStr(vlen), ">"))
		} else {
			return "#<obj>"
		}
	} else if (hk == 176) {
		return "#<future>"
	} else if (hk == 72) {
		pv := xaireUnwrapInt(xaireMemLoad(mem, (addr + 8), "i64"))
		if numberp(pv) {
			u := xaireUwrap(pv, 64)
			hi := alDiv(u, 4294967296)
			lo := alMod(u, 4294967296)
			return alCat("#<pid:", alCat(alStr(hi), alCat(".", alCat(alStr(lo), ">"))))
		} else {
			return "#<obj>"
		}
	} else {
		return "#<obj>"
	}
}

// Walks a cons spine (host pairs or tag-1 heap hrefs) while checking arena liveness at each link.
// Returns (values ok elems-in-order dotted-tail), with dotted-tail nil for proper lists.
func xaireReifyCollectSpine(cur any, mem XaaeMemMap, dgen XaaeGenSet, agen XaaeIntMap, revAcc XaaeAnyList) any {
	ok, dv := xaireDerefLiveHref(cur, dgen, agen)
	if (ok == nil) {
		return alValues(nil, dv, nil)
	} else if (dv == nil) {
		return alValues(true, reverse(revAcc), nil)
	} else if (alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) && (nth(2, dv) == 1) && (!(mem == nil))) {
		addr := nth(1, dv)
		return xaireReifyCollectSpine(
			xaireMemLoad(mem, (addr + 16), "val"),
			mem,
			dgen,
			agen,
			alCons(xaireMemLoad(mem, (addr + 8), "val"), revAcc),
		)
	} else if alTruthy(xaireRtPairP(dv)) {
		return xaireReifyCollectSpine(alTail(dv), mem, dgen, agen, alCons(alHead(dv), revAcc))
	} else {
		return alValues(true, reverse(revAcc), dv)
	}
}

// Explicit-stack iterative state machine reifying VM wrappers, closures, and AIR-L heap values at arbitrary depth.
// Returns (values ok reified-val has-raw-p) without host-stack recursion.
func xaireReifySexpLoop(mode AlSym, v any, stk XaaeAnyList, hasRaw bool, mem XaaeMemMap, dgen XaaeGenSet, agen XaaeIntMap) any {
	if alEq(mode, alSym("enter")) {
		ok, dv := xaireDerefLiveHref(v, dgen, agen)
		if (ok == nil) {
			return alValues(nil, dv, nil)
		} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-clo"))) {
			okc, err := xaireCheckNoDeadWl(nth(2, dv), dgen, agen)
			if (okc == nil) {
				return alValues(nil, err, nil)
			} else {
				return xaireReifySexpLoop(alSym("ret"), xaireFmtFnSentinel, stk, hasRaw, mem, dgen, agen)
			}
		} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-fut"))) {
			okc, err := xaireCheckNoDeadWl([]any{nth(1, dv)}, dgen, agen)
			if (okc == nil) {
				return alValues(nil, err, nil)
			} else {
				return xaireReifySexpLoop(
					alSym("ret"),
					alCons(xaireFmtRawTag, "#<future>"),
					stk,
					true,
					mem,
					dgen,
					agen,
				)
			}
		} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-struct"))) {
			sk := nth(1, dv)
			if (alEqual(sk, "vec") || alEqual(sk, "raw-f64-struct") || alEqual(sk, "raw-i64-struct")) {
				items := nth(2, dv)
				if (items == nil) {
					return xaireReifySexpLoop(alSym("ret"), []any{}, stk, hasRaw, mem, dgen, agen)
				} else {
					return xaireReifySexpLoop(
						alSym("enter"),
						alHead(items),
						alCons([]any{alSym("vec-items"), alTail(items), nil}, stk),
						hasRaw,
						mem,
						dgen,
						agen,
					)
				}
			} else {
				return xaireReifySexpLoop(alSym("ret"), alCons(xaireFmtRawTag, "#<obj>"), stk, true, mem, dgen, agen)
			}
		} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) {
			addr := nth(1, dv)
			htag := nth(2, dv)
			if ((htag == 1) && (!(mem == nil))) {
				oks, elems, tail := xaireReifyCollectSpine(dv, mem, dgen, agen, nil)
				if (oks == nil) {
					return alValues(nil, elems, nil)
				} else {
					return xaireReifySexpLoop(
						alSym("enter"),
						alHead(elems),
						alCons([]any{alSym("list-elems"), alTail(elems), nil, (!(tail == nil)), tail}, stk),
						hasRaw,
						mem,
						dgen,
						agen,
					)
				}
			} else if (htag == 4) {
				return xaireReifySexpLoop(alSym("ret"), xaireFmtFnSentinel, stk, hasRaw, mem, dgen, agen)
			} else if ((htag == 5) && (!(mem == nil))) {
				hk := xaireHrefHdrKind(addr, mem)
				if (numberp(hk) && (hk == 104)) {
					vlen := xaireUnwrapInt(xaireMemLoad(mem, (addr + 8), "i64"))
					if (numberp(vlen) && (vlen >= 0)) {
						items := xaireHrefVecToList(mem, addr, 0, vlen, nil)
						if (items == nil) {
							return xaireReifySexpLoop(alSym("ret"), []any{}, stk, hasRaw, mem, dgen, agen)
						} else {
							return xaireReifySexpLoop(
								alSym("enter"),
								alHead(items),
								alCons([]any{alSym("vec-items"), alTail(items), nil}, stk),
								hasRaw,
								mem,
								dgen,
								agen,
							)
						}
					} else {
						return xaireReifySexpLoop(alSym("ret"), alCons(xaireFmtRawTag, "#<obj>"), stk, true, mem, dgen, agen)
					}
				} else if (numberp(hk) && ((hk == 120) || (hk == 152))) {
					totb := xaireHrefTotb(addr, mem)
					if (totb >= 16) {
						fs := xaireHrefRawStructFields(mem, addr, 16, totb, (hk == 120), nil)
						return xaireReifySexpLoop(
							alSym("enter"),
							xaireMemLoad(mem, (addr + 8), "val"),
							alCons([]any{alSym("raw-struct"), fs}, stk),
							hasRaw,
							mem,
							dgen,
							agen,
						)
					} else {
						return xaireReifySexpLoop(alSym("ret"), alCons(xaireFmtRawTag, "#<obj>"), stk, true, mem, dgen, agen)
					}
				} else if (numberp(hk) && (hk == 216)) {
					return xaireReifySexpLoop(
						alSym("ret"),
						xaireUnwrapF64(xaireMemLoad(mem, (addr + 8), "f64")),
						stk,
						hasRaw,
						mem,
						dgen,
						agen,
					)
				} else if numberp(hk) {
					return xaireReifySexpLoop(
						alSym("ret"),
						alCons(xaireFmtRawTag, xaireHrefOpaqueSexp(addr, hk, mem)),
						stk,
						true,
						mem,
						dgen,
						agen,
					)
				} else {
					return xaireReifySexpLoop(alSym("ret"), alCons(xaireFmtRawTag, "#<obj>"), stk, true, mem, dgen, agen)
				}
			} else if ((htag == 6) && (!(mem == nil))) {
				iv := xaireHrefBigintVal(addr, mem)
				if numberp(iv) {
					return xaireReifySexpLoop(alSym("ret"), iv, stk, hasRaw, mem, dgen, agen)
				} else {
					return xaireReifySexpLoop(alSym("ret"), alCons(xaireFmtRawTag, "#<obj>"), stk, true, mem, dgen, agen)
				}
			} else {
				return xaireReifySexpLoop(alSym("ret"), alCons(xaireFmtRawTag, "#<obj>"), stk, true, mem, dgen, agen)
			}
		} else if alTruthy(xaireRtPairP(dv)) {
			oks, elems, tail := xaireReifyCollectSpine(dv, mem, dgen, agen, nil)
			if (oks == nil) {
				return alValues(nil, elems, nil)
			} else {
				return xaireReifySexpLoop(
					alSym("enter"),
					alHead(elems),
					alCons([]any{alSym("list-elems"), alTail(elems), nil, (!(tail == nil)), tail}, stk),
					hasRaw,
					mem,
					dgen,
					agen,
				)
			}
		} else if vecp(dv) {
			items := xaireVecToList(dv)
			if (items == nil) {
				return xaireReifySexpLoop(alSym("ret"), []any{}, stk, hasRaw, mem, dgen, agen)
			} else {
				return xaireReifySexpLoop(
					alSym("enter"),
					alHead(items),
					alCons([]any{alSym("vec-items"), alTail(items), nil}, stk),
					hasRaw,
					mem,
					dgen,
					agen,
				)
			}
		} else if mapp(dv) {
			okm, err := xaireCheckNoDeadWl([]any{dv}, dgen, agen)
			if (okm == nil) {
				return alValues(nil, err, nil)
			} else {
				return xaireReifySexpLoop(alSym("ret"), xaireMapPlain(dv), stk, hasRaw, mem, dgen, agen)
			}
		} else {
			return xaireReifySexpLoop(alSym("ret"), dv, stk, hasRaw, mem, dgen, agen)
		}
	} else if (stk == nil) {
		return alValues(true, v, hasRaw)
	} else {
		fr := alHead(stk)
		rest := alTail(stk)
		ftag := alHead(fr)
		if alEq(ftag, alSym("vec-items")) {
			rem := nth(1, fr)
			ndone := alCons(v, nth(2, fr))
			if (rem == nil) {
				return xaireReifySexpLoop(alSym("ret"), xaireListToVec(reverse(ndone)), rest, hasRaw, mem, dgen, agen)
			} else {
				return xaireReifySexpLoop(
					alSym("enter"),
					alHead(rem),
					alCons([]any{alSym("vec-items"), alTail(rem), ndone}, rest),
					hasRaw,
					mem,
					dgen,
					agen,
				)
			}
		} else if alEq(ftag, alSym("raw-struct")) {
			return xaireReifySexpLoop(
				alSym("ret"),
				xaireListToVec(alCons(v, nth(1, fr))),
				rest,
				hasRaw,
				mem,
				dgen,
				agen,
			)
		} else if alEq(ftag, alSym("list-elems")) {
			rem := nth(1, fr)
			ndone := alCons(v, nth(2, fr))
			hasTail := nth(3, fr)
			rawTail := nth(4, fr)
			if (!(rem == nil)) {
				return xaireReifySexpLoop(
					alSym("enter"),
					alHead(rem),
					alCons([]any{alSym("list-elems"), alTail(rem), ndone, hasTail, rawTail}, rest),
					hasRaw,
					mem,
					dgen,
					agen,
				)
			} else if alTruthy(hasTail) {
				return xaireReifySexpLoop(
					alSym("enter"),
					rawTail,
					alCons([]any{alSym("list-tail"), ndone}, rest),
					hasRaw,
					mem,
					dgen,
					agen,
				)
			} else {
				return xaireReifySexpLoop(alSym("ret"), reverse(ndone), rest, hasRaw, mem, dgen, agen)
			}
		} else {
			return xaireReifySexpLoop(
				alSym("ret"),
				xaireRtAppendPrefix(nth(1, fr), v),
				rest,
				hasRaw,
				mem,
				dgen,
				agen,
			)
		}
	}
}

// Reifies VM wrappers, nested closures, and AIR-L heap objects iteratively for S-expression and program formatting.
func xaireReifySexpVal(v any, mem XaaeMemMap, dgen XaaeGenSet, agen XaaeIntMap) any {
	return xaireReifySexpLoop(alSym("enter"), v, nil, nil, mem, dgen, agen)
}

// Collects elements along a reified cons spine while stopping before any opaque `(xaire-fmt-raw-tag . text)` tail.
func xaireCollectReifiedPair(p any, acc XaaeAnyList) struct{ Head XaaeAnyList; Tail any } {
	if (pairp(p) && (!(alEq(alHead(p), xaireFmtRawTag)))) {
		return xaireCollectReifiedPair(alTail(p), alCons(alHead(p), acc))
	} else {
		return struct{ Head XaaeAnyList; Tail any }{Head: acc, Tail: p}
	}
}

// Verifies that a reified host value is a nil-terminated proper list without treating raw-tag cells as pairs.
func xaireReifyProperListP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && (!(alEq(alHead(xs), xaireFmtRawTag)))) {
		return xaireReifyProperListP(alTail(xs))
	} else {
		return nil
	}
}

// Explicit-stack formatter matching native `format-sexp` at arbitrary nesting depth, including opaque AIR-L heap tags.
func xaireFormatSexpLoop(stk XaaeFmtStk, out XaaeStrList) string {
	if (stk == nil) {
		return bytesConcat(reverse(out))
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		tag := alHead(top)
		item := alTail(top)
		if (tag == 0) {
			return xaireFormatSexpLoop(rem, alCons(item, out))
		} else if (pairp(item) && alEq(alHead(item), xaireFmtRawTag)) {
			return xaireFormatSexpLoop(rem, alCons(alTail(item), out))
		} else if pairp(item) {
			col := xaireCollectReifiedPair(item, nil)
			return xaireFormatSexpLoop(
				xairePushSepItems(
					reverse(alHead(col)),
					func() any { if (alTail(col) == nil) { return alCons(alCons(0, ")"), rem) }; return alCons(alCons(0, " . "), alCons(alCons(1, alTail(col)), alCons(alCons(0, ")"), rem))) }(),
				),
				alCons("(", out),
			)
		} else if vecp(item) {
			es := xaireVecToList(item)
			return xaireFormatSexpLoop(xairePushSepItems(es, alCons(alCons(0, ")"), rem)), alCons("#(", out))
		} else {
			return xaireFormatSexpLoop(rem, alCons(formatSexp(item), out))
		}
	}
}

// Formats a reified value into its canonical native S-expression string representation.
func xaireFormatSexpReified(rv any) string {
	return xaireFormatSexpLoop([]any{alCons(1, rv)}, nil)
}

// Picks a lowercase alphanumeric prefix absent from `flat` so placeholder symbols cannot collide with program text.
func xaireFreshRawPrefix(flat string, pfx string) string {
	if (stringFind(flat, pfx, 0) < 0) {
		return pfx
	} else {
		return xaireFreshRawPrefix(flat, alCat(pfx, "x"))
	}
}

// Replaces all occurrences of `needle` in `s` with `rep` tail-recursively.
func xaireStrReplaceLoop(s string, needle string, rep string, pos int64, acc XaaeStrList) string {
	hit := stringFind(s, needle, pos)
	if (hit < 0) {
		return bytesConcat(reverse(alCons(alSub(s, pos, alLen(s)), acc)))
	} else {
		return xaireStrReplaceLoop(
			s,
			needle,
			rep,
			(hit + alLen(needle)),
			alCons(rep, alCons(alSub(s, pos, hit), acc)),
		)
	}
}

// Substitutes recorded `(placeholder . raw-text)` pairs back into formatted program output.
func xaireApplyRawSubs(text string, subs XaaePairList[string, string]) string {
	if (subs == nil) {
		return text
	} else {
		pr := alHead(subs)
		return xaireApplyRawSubs(xaireStrReplaceLoop(text, alHead(pr), alTail(pr), 0, nil), alTail(subs))
	}
}

// Iteratively replaces `(xaire-fmt-raw-tag . text)` leaves with collision-free lowercase symbols for `format-program`.
func xaireSubstRawLoop(mode AlSym, v any, stk XaaeAnyList, pfx string, idx int64, subs XaaePairList[string, string]) any {
	if alEq(mode, alSym("enter")) {
		if (pairp(v) && alEq(alHead(v), xaireFmtRawTag)) {
			tok := alCat(pfx, alCat(alStr(idx), "z"))
			return xaireSubstRawLoop(
				alSym("ret"),
				alSym(tok),
				stk,
				pfx,
				alWrap((idx + 1)),
				alCons(alCons(tok, alTail(v)), subs),
			)
		} else if pairp(v) {
			col := xaireCollectReifiedPair(v, nil)
			elems := reverse(alHead(col))
			tail := alTail(col)
			return xaireSubstRawLoop(
				alSym("enter"),
				alHead(elems),
				alCons([]any{alSym("list-elems"), alTail(elems), nil, (!(tail == nil)), tail}, stk),
				pfx,
				idx,
				subs,
			)
		} else if vecp(v) {
			items := xaireVecToList(v)
			if (items == nil) {
				return xaireSubstRawLoop(alSym("ret"), []any{}, stk, pfx, idx, subs)
			} else {
				return xaireSubstRawLoop(
					alSym("enter"),
					alHead(items),
					alCons([]any{alSym("vec-items"), alTail(items), nil}, stk),
					pfx,
					idx,
					subs,
				)
			}
		} else {
			return xaireSubstRawLoop(alSym("ret"), v, stk, pfx, idx, subs)
		}
	} else if (stk == nil) {
		return alValues(v, subs)
	} else {
		fr := alHead(stk)
		rest := alTail(stk)
		ftag := alHead(fr)
		if alEq(ftag, alSym("vec-items")) {
			rem := nth(1, fr)
			ndone := alCons(v, nth(2, fr))
			if (rem == nil) {
				return xaireSubstRawLoop(alSym("ret"), xaireListToVec(reverse(ndone)), rest, pfx, idx, subs)
			} else {
				return xaireSubstRawLoop(
					alSym("enter"),
					alHead(rem),
					alCons([]any{alSym("vec-items"), alTail(rem), ndone}, rest),
					pfx,
					idx,
					subs,
				)
			}
		} else if alEq(ftag, alSym("list-elems")) {
			rem := nth(1, fr)
			ndone := alCons(v, nth(2, fr))
			hasTail := nth(3, fr)
			rawTail := nth(4, fr)
			if (!(rem == nil)) {
				return xaireSubstRawLoop(
					alSym("enter"),
					alHead(rem),
					alCons([]any{alSym("list-elems"), alTail(rem), ndone, hasTail, rawTail}, rest),
					pfx,
					idx,
					subs,
				)
			} else if alTruthy(hasTail) {
				return xaireSubstRawLoop(
					alSym("enter"),
					rawTail,
					alCons([]any{alSym("list-tail"), ndone}, rest),
					pfx,
					idx,
					subs,
				)
			} else {
				return xaireSubstRawLoop(alSym("ret"), reverse(ndone), rest, pfx, idx, subs)
			}
		} else {
			return xaireSubstRawLoop(alSym("ret"), xaireRtAppendPrefix(nth(1, fr), v), rest, pfx, idx, subs)
		}
	}
}

// Formats a reified proper list of forms via host `format-program`, preserving any opaque AIR-L heap summaries.
func xaireFormatProgramReified(rv any, hasRaw bool) string {
	if (hasRaw == nil) {
		return formatProgram(rv)
	} else {
		pfx := xaireFreshRawPrefix(xaireFormatSexpReified(rv), "xairerawtok")
		clean, subs := xaireSubstRawLoop(alSym("enter"), rv, nil, pfx, 0, nil)
		return xaireApplyRawSubs(formatProgram(clean), subs)
	}
}

// Runs public conversion, reader, and digest builtins on dereferenced arguments with source-style traps.
func xaireRtTextOp(rname string, vals XaaeAnyList, dgen XaaeGenSet, agen XaaeIntMap, mem XaaeMemMap, astk XaaeArenaStack) (any, any) {
	hmacP := alEqual(rname, "rt_b_hmac_sha256")
	n := func() any { if alTruthy(hmacP) { return 2 }; return 1 }()
	op := alHead(vals)
	if (!(xaireListLen(vals) == n)) {
		return nil, []any{alSym("trap"), "arity", alCat(rname, " expects ", alStr(n), " args")}
	} else {
		okl, lv := xaireDerefLiveHref(op, dgen, agen)
		if (okl == nil) {
			return nil, lv
		} else {
			ok, v := xaireDerefMem(lv, dgen, mem)
			if (ok == nil) {
				return nil, v
			} else if alEqual(rname, "rt_b_number_to_string") {
				if numberp(v) {
					return true, []any{xaireWrapArena(alStr(v), astk)}
				} else {
					return nil, []any{alSym("trap"), "type", "Expected integer\n"}
				}
			} else if alEqual(rname, "rt_b_symbol_to_string") {
				if ((v == nil) || symbolp(v)) {
					return true, []any{func() any { if (v == nil) { return "nil" }; return alStr(v) }()}
				} else {
					return nil, []any{alSym("trap"), "type", "Runtime type error\n"}
				}
			} else if (alEqual(rname, "rt_b_str") && stringp(v)) {
				return true, []any{op}
			} else if (alEqual(rname, "rt_b_str") &&
				(numberp(v) || f64p(v) || alTruthy(slicep(v)) || (v == nil) || symbolp(v))) {
				return true, []any{xaireWrapArena(alStr(v), astk)}
			} else if (alEqual(rname, "rt_b_format_sexp") ||
				alEqual(rname, "rt_b_str") ||
				alEqual(rname, "rt_b_format_program")) {
				okc, err := xaireCheckNoDeadWl([]any{op}, dgen, agen)
				if (okc == nil) {
					return nil, err
				} else {
					okr, rv, hasRaw := xaireReifySexpVal(op, mem, dgen, agen)
					if (okr == nil) {
						return nil, rv
					} else if alEqual(rname, "rt_b_format_program") {
						if alTruthy(xaireReifyProperListP(rv)) {
							return true, []any{xaireWrapArena(xaireFormatProgramReified(rv, hasRaw), astk)}
						} else {
							return nil, []any{alSym("trap"), "type", "Expected pair\n"}
						}
					} else {
						return true, []any{xaireWrapArena(xaireFormatSexpReified(rv), astk)}
					}
				}
			} else if (!stringp(v)) {
				return nil, []any{alSym("trap"), "type", "Expected string\n"}
			} else if alEqual(rname, "rt_b_parse_lisp") {
				r := xaireSafeParseLisp(v)
				if alTruthy(xaireErrP(r)) {
					return nil, []any{alSym("trap"), "user", alTail(r)}
				} else {
					return true, []any{xaireWrapArena(alTail(r), astk)}
				}
			} else if alTruthy(hmacP) {
				ok2, s := xaireDerefMem(nth(1, vals), dgen, mem)
				if (ok2 == nil) {
					return nil, s
				} else if (!stringp(s)) {
					return nil, []any{alSym("trap"), "type", "Expected string\n"}
				} else {
					return true, []any{xaireWrapArena(hmacSha256(v, s), astk)}
				}
			} else {
				return true, []any{xaireWrapArena(sha256(v), astk)}
			}
		}
	}
}

// Uses the host fixnum operations after checking source-level arity and operand types.
func xaireRtFx(op string, vals XaaeAnyList, dgen XaaeGenSet) (any, any) {
	n := xaireListLen(vals)
	unary := ((n == 1) && alEqual(op, "fx-"))
	if (!(alTruthy(unary) || (n == 2))) {
		return nil, []any{alSym("trap"), "arity", "Arity mismatch\n"}
	} else {
		ok, vs := xaireDerefList(vals, dgen, nil)
		if (ok == nil) {
			return nil, vs
		} else {
			a := func() any { if alTruthy(unary) { return 0 }; return alHead(vs) }()
			b := func() any { if alTruthy(unary) { return alHead(vs) }; return nth(1, vs) }()
			if (!(alTruthy(xaireFixnumP(a)) && alTruthy(xaireFixnumP(b)))) {
				return nil, []any{alSym("trap"), "type", "Expected integer\n"}
			} else if ((b == 0) && (alEqual(op, "fx/") || alEqual(op, "fxmod"))) {
				return nil, []any{alSym("trap"), "div0", "Division by zero\n"}
			} else {
				return true, []any{
					func() any {
						if alEqual(op, "fx+") {
							return alWrap((a + b))
						} else if alEqual(op, "fx-") {
							return alWrap((a - b))
						} else if alEqual(op, "fx*") {
							return alWrap((a * b))
						} else if alEqual(op, "fx/") {
							return alWrap(alDiv(a, b))
						} else if alEqual(op, "fxmod") {
							return alMod(a, b)
						} else if alEqual(op, "fx<") {
							return (a < b)
						} else if alEqual(op, "fx>") {
							return (a > b)
						} else if alEqual(op, "fx<=") {
							return (a <= b)
						} else if alEqual(op, "fx>=") {
							return (a >= b)
						} else if alEqual(op, "fx=") {
							return (a == b)
						} else if alEqual(op, "fxand") {
							return (a & b)
						} else if alEqual(op, "fxor") {
							return (a | b)
						} else if alEqual(op, "fxxor") {
							return (a ^ b)
						} else if alEqual(op, "fxshl") {
							return alWrap(alShl(a, b))
						} else if alEqual(op, "fxmulhi") {
							return fxmulhi(a, b)
						} else {
							return alShr(a, b)
						}
					}(),
				}
			}
		}
	}
}

// Maps each fixnum runtime entry point to its source-level builtin name.
func xaireRtFxName(rname string) any {
	if alEqual(rname, "rt_b_fx_add") {
		return "fx+"
	} else if (alEqual(rname, "rt_b_fx_sub") || alEqual(rname, "rt_b_fx_sub_v")) {
		return "fx-"
	} else if alEqual(rname, "rt_b_fx_mul") {
		return "fx*"
	} else if alEqual(rname, "rt_b_fx_div") {
		return "fx/"
	} else if alEqual(rname, "rt_b_fx_mod") {
		return "fxmod"
	} else if alEqual(rname, "rt_b_fx_lt") {
		return "fx<"
	} else if alEqual(rname, "rt_b_fx_gt") {
		return "fx>"
	} else if alEqual(rname, "rt_b_fx_le") {
		return "fx<="
	} else if alEqual(rname, "rt_b_fx_ge") {
		return "fx>="
	} else if alEqual(rname, "rt_b_fx_eq") {
		return "fx="
	} else if alEqual(rname, "rt_b_fxand") {
		return "fxand"
	} else if alEqual(rname, "rt_b_fxor") {
		return "fxor"
	} else if alEqual(rname, "rt_b_fxxor") {
		return "fxxor"
	} else if alEqual(rname, "rt_b_fxshl") {
		return "fxshl"
	} else if alEqual(rname, "rt_b_fxshr") {
		return "fxshr"
	} else if alEqual(rname, "rt_b_fxmulhi") {
		return "fxmulhi"
	} else {
		return nil
	}
}

// Extracts the element count of a host vec, AIR-H struct, or tag-5 heap vec/raw-struct href, returning `nil` otherwise.
// local
func xaireVecLenVal(dv any, mem XaaeMemMap) any {
	if vecp(dv) {
		return alLen(dv)
	} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-struct"))) {
		return xaireListLen(nth(2, dv))
	} else if (alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) && (nth(2, dv) == 5)) {
		addr := nth(1, dv)
		hk := xaireHrefHdrKind(addr, mem)
		if alEqual(hk, 104) {
			return xaireUnwrapInt(xaireMemLoad(mem, (addr + 8), "i64"))
		} else if (alEqual(hk, 120) || alEqual(hk, 152)) {
			return alDiv((xaireHrefTotb(addr, mem) - 8), 8)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Reads element `idx-v` from a host vec, AIR-H struct, or tag-5 heap vec/raw-struct href, boxing raw fields in `astk`.
// local
func xaireVecRefVal(dv any, idxV any, op string, mem XaaeMemMap, astk XaaeArenaStack) any {
	if vecp(dv) {
		return xaireOkStar((idx(xaireResolveIdx(idxV, alLen(dv), op)))(), alValues(true, alVecRef(dv, idx)))
	} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-struct"))) {
		fs := nth(2, dv)
		return xaireOkStar((idx(xaireResolveIdx(idxV, xaireListLen(fs), op)))(), alValues(true, nth(idx, fs)))
	} else if (alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) && (nth(2, dv) == 5)) {
		addr := nth(1, dv)
		hk := xaireHrefHdrKind(addr, mem)
		if alEqual(hk, 104) {
			vlen := xaireUnwrapInt(xaireMemLoad(mem, (addr + 8), "i64"))
			return xaireOkStar(
				(idx(xaireResolveIdx(idxV, vlen, op)))(),
				alValues(true, xaireMemLoad(mem, (addr + 16 + (idx * 8)), "val")),
			)
		} else if (alEqual(hk, 120) || alEqual(hk, 152)) {
			nfields := alDiv((xaireHrefTotb(addr, mem) - 8), 8)
			return xaireOkStar(
				(idx(xaireResolveIdx(idxV, nfields, op)))(),
				alValues(true, func() any {
					if (idx == 0) {
						return xaireMemLoad(mem, (addr + 8), "val")
					} else if (hk == 120) {
						return xaireWrapArena(xaireUnwrapF64(xaireMemLoad(mem, (addr + 16 + ((idx - 1) * 8)), "f64")), astk)
					} else {
						iv := xaireUnwrapInt(xaireMemLoad(mem, (addr + 16 + ((idx - 1) * 8)), "i64"))
						if alTruthy(xaireFixnumP(iv)) {
							return iv
						} else {
							return xaireWrapArena(iv, astk)
						}
					}
				}()),
			)
		} else {
			return xaireTrap("type", alCat(op, " expects vec or struct"))
		}
	} else {
		return xaireTrap("type", alCat(op, " expects vec or struct"))
	}
}

