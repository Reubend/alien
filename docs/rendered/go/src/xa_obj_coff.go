// [Alien pure view (go) | 156 fns, 0 structs | 2 effectful]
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Return byte length of a raw section payload (list of byte ints or binary string).
func xaObjCoffPayloadLen(payload any) any {
	if stringp(payload) {
		return alLen(payload)
	} else {
		return xaListLen(payload)
	}
}

// Record a little-endian 32-bit inline relocation patch into byte patch-map m at offset off.
func xaObjCoffPatchU32(m any, off any, val any) any {
	u := func() any { if (val < 0) { return (val + 4294967296) }; return val }()
	m0 := alPut(m, off, (u & 255))
	m1 := alPut(m0, alWrap((off + 1)), (alShr(u, 8) & 255))
	m2 := alPut(m1, alWrap((off + 2)), (alShr(u, 16) & 255))
	return alPut(m2, alWrap((off + 3)), (alShr(u, 24) & 255))
}

// Record a little-endian 64-bit inline relocation patch into byte patch-map m at offset off.
func xaObjCoffPatchU64(m any, off any, val any) any {
	u := func() any { if (val < 0) { return (val + alBigInt("18446744073709551616")) }; return val }()
	lo := alMod(u, 4294967296)
	hi := alMod(alDiv((u - lo), 4294967296), 4294967296)
	m1 := xaObjCoffPatchU32(m, off, lo)
	return xaObjCoffPatchU32(m1, alWrap((off + 4)), hi)
}

// Stream list-of-ints payload onto reversed byte accumulator, applying inline patches from patch-m.
func xaObjCoffPushListPatched(xs any, i any, patchM any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		b := func() any { if alHas(patchM, i) { return alGet(patchM, i) }; return (alHead(xs) & 255) }()
		return xaObjCoffPushListPatched(alTail(xs), alWrap((i + 1)), patchM, alCons(b, acc))
	}
}

// Stream binary string payload onto reversed byte accumulator, applying inline patches from patch-m.
func xaObjCoffPushStrPatched(s any, i any, n any, patchM any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		b := func() any { if alHas(patchM, i) { return alGet(patchM, i) }; return alAt(s, i) }()
		return xaObjCoffPushStrPatched(s, alWrap((i + 1)), n, patchM, alCons(b, acc))
	}
}

// Stream section payload (list or string) onto reversed byte accumulator with inline reloc patches applied.
func xaObjCoffPushPayloadPatched(payload any, patchM any, acc any) any {
	if stringp(payload) {
		return xaObjCoffPushStrPatched(payload, 0, alLen(payload), patchM, acc)
	} else {
		return xaObjCoffPushListPatched(payload, 0, patchM, acc)
	}
}

// Push an 8-byte NUL-padded ASCII section or short symbol name onto reversed byte accumulator.
func xaObjCoffPushName8(s any, acc any) any {
	n := alLen(s)
	k := func() any { if (n > 8) { return 8 }; return n }()
	a1 := xaObjElfPushStrLoop(s, 0, k, acc)
	return xaObjElfPushZeros(alWrap((8 - k)), a1)
}

// Intern symbol name into COFF string table if len > 8, returning (inline-p off str-rev str-off).
func xaObjCoffInternStr(name any, strRev any, strOff any) any {
	if (alLen(name) <= 8) {
		return []any{true, 0, strRev, strOff}
	} else {
		n := alLen(name)
		s1 := alCons(0, xaObjElfPushStrLoop(name, 0, n, strRev))
		return []any{nil, strOff, s1, alWrap((strOff + alWrap((n + 1))))}
	}
}

// Push one 18-byte COFF symbol table entry onto reversed byte accumulator.
func xaObjCoffPushSym(name any, val any, secNum any, symType any, sclass any, naux any, strRev any, strOff any, acc any) any {
	_nchk := func() any { if alTruthy(xaObjSymNameValidP(name)) { return true }; return func() any { panic("xa-obj-coff-emit: symbol name must be non-empty and contain no NUL bytes") }() }()
	ir := xaObjCoffInternStr(name, strRev, strOff)
	inlineP := nth(0, ir)
	soff := nth(1, ir)
	nstrRev := nth(2, ir)
	nstrOff := nth(3, ir)
	a1 := func() any { if alTruthy(inlineP) { return xaObjCoffPushName8(name, acc) }; return xaObjElfPushU32(soff, xaObjElfPushU32(0, acc)) }()
	a2 := xaObjElfPushU32(val, a1)
	a3 := xaObjElfPushU16((secNum & 65535), a2)
	a4 := xaObjElfPushU16(symType, a3)
	a5 := alCons((naux & 255), alCons((sclass & 255), a4))
	return []any{a5, nstrRev, nstrOff}
}

// Push one 18-byte COFF Auxiliary Section Definition record (IMAGE_AUX_SYMBOL_SECTION).
func xaObjCoffPushAuxSec(secLen any, nrelocs any, secNum any, acc any) any {
	nr16 := func() any { if (nrelocs >= 65535) { return 65535 }; return nrelocs }()
	__th_1 := acc
	__th_2 := xaObjElfPushU32(secLen, __th_1)
	__th_3 := xaObjElfPushU16(nr16, __th_2)
	__th_4 := xaObjElfPushU16(0, __th_3)
	__th_5 := xaObjElfPushU32(0, __th_4)
	__th_6 := xaObjElfPushU16(secNum, __th_5)
	return xaObjElfPushZeros(4, __th_6)
}

// Push one 10-byte COFF relocation entry (VirtualAddress:u32, SymbolTableIndex:u32, Type:u16).
func xaObjCoffPushReloc(vaddr any, symIdx any, rtype any, acc any) any {
	return xaObjElfPushU16(rtype, xaObjElfPushU32(symIdx, xaObjElfPushU32(vaddr, acc)))
}

// Push a 20-byte COFF File Header (IMAGE_FILE_MACHINE_AMD64 = 0x8664, TimeDateStamp = 0).
func xaObjCoffPushFhdr(nsec any, symOff any, nsyms any, acc any) any {
	__th_1 := acc
	__th_2 := xaObjElfPushU16(34404, __th_1)
	__th_3 := xaObjElfPushU16(nsec, __th_2)
	__th_4 := xaObjElfPushU32(0, __th_3)
	__th_5 := xaObjElfPushU32(symOff, __th_4)
	__th_6 := xaObjElfPushU32(nsyms, __th_5)
	__th_7 := xaObjElfPushU16(0, __th_6)
	return xaObjElfPushU16(0, __th_7)
}

// Push a 40-byte COFF Section Header, setting IMAGE_SCN_LNK_NRELOC_OVFL when nrelocs >= 65535.
func xaObjCoffPushShdr(name any, rawSz any, rawPtr any, relPtr any, nrelocs any, chars any, acc any) any {
	ovflP := (nrelocs >= 65535)
	nr16 := func() any { if alTruthy(ovflP) { return 65535 }; return nrelocs }()
	ch := func() any { if alTruthy(ovflP) { return (chars + 16777216) }; return chars }()
	__th_1 := acc
	__th_2 := xaObjCoffPushName8(name, __th_1)
	__th_3 := xaObjElfPushU32(0, __th_2)
	__th_4 := xaObjElfPushU32(0, __th_3)
	__th_5 := xaObjElfPushU32(rawSz, __th_4)
	__th_6 := xaObjElfPushU32(rawPtr, __th_5)
	__th_7 := xaObjElfPushU32(relPtr, __th_6)
	__th_8 := xaObjElfPushU32(0, __th_7)
	__th_9 := xaObjElfPushU16(nr16, __th_8)
	__th_10 := xaObjElfPushU16(0, __th_9)
	return xaObjElfPushU32(ch, __th_10)
}

// Return true if ops-asc has any push-nonvol or alloc after a set-fpreg (making FrameRegister unsafe).
func xaObjCoffHasPostFpRspP(ops any, seenFp any) any {
	if (ops == nil) {
		return nil
	} else {
		kind := nth(0, alHead(ops))
		if alEq(kind, alSym("set-fpreg")) {
			return xaObjCoffHasPostFpRspP(alTail(ops), true)
		} else if (alTruthy(seenFp) && (alEq(kind, alSym("push-nonvol")) || alEq(kind, alSym("alloc")))) {
			return true
		} else {
			return xaObjCoffHasPostFpRspP(alTail(ops), seenFp)
		}
	}
}

// Extract (frame-reg . frame-off) from ops-asc if set-fpreg is unambiguous, else (0 . 0).
func xaObjCoffPickFpregLoop(ops any) any {
	if (ops == nil) {
		return alCons(0, 0)
	} else {
		op := alHead(ops)
		if alEq(nth(0, op), alSym("set-fpreg")) {
			return alCons(nth(2, op), nth(3, op))
		} else {
			return xaObjCoffPickFpregLoop(alTail(ops))
		}
	}
}

// Determine (frame-reg . frame-off) for a function's UNWIND_INFO header.
func xaObjCoffPickFpreg(opsAsc any) any {
	if alTruthy(xaObjCoffHasPostFpRspP(opsAsc, nil)) {
		return alCons(0, 0)
	} else {
		return xaObjCoffPickFpregLoop(opsAsc)
	}
}

// Encode one prologue op into reversed 16-bit UNWIND_CODE slot list (in execution-order slots, to be reversed).
func xaObjCoffEncodeUop(op any, useFpP any, slotsRev any) any {
	kind := nth(0, op)
	off := (nth(1, op) & 255)
	if alEq(kind, alSym("push-nonvol")) {
		reg := (nth(2, op) & 15)
		return alCons((off | alWrap(alShl((0 | alWrap(alShl(reg, 4))), 8))), slotsRev)
	} else if alEq(kind, alSym("set-fpreg")) {
		if alTruthy(useFpP) {
			return alCons((off | alWrap(alShl(3, 8))), slotsRev)
		} else {
			return slotsRev
		}
	} else if alEq(kind, alSym("alloc")) {
		sz := nth(2, op)
		if (!(numberp(sz) && (!f64p(sz)) && (sz > 0) && (sz <= 4294967288) && ((sz & 7) == 0))) {
			panic(alCat("xa-obj-coff-emit: invalid Win64 unwind alloc size: ", alStr(sz)))
		} else if ((sz >= 8) && (sz <= 128)) {
			info := alWrap((alShr(sz, 3) - 1))
			return alCons((off | alWrap(alShl((2 | alWrap(alShl(info, 4))), 8))), slotsRev)
		} else if (sz <= 524280) {
			s0 := (off | alWrap(alShl(1, 8)))
			s1 := alShr(sz, 3)
			return alCons(s1, alCons(s0, slotsRev))
		} else {
			s0 := (off | alWrap(alShl((1 | alWrap(alShl(1, 4))), 8)))
			s1 := (sz & 65535)
			s2 := (alShr(sz, 16) & 65535)
			return alCons(s2, alCons(s1, alCons(s0, slotsRev)))
		}
	} else if alEq(kind, alSym("save-xmm128")) {
		xmm := (nth(2, op) & 15)
		disp := nth(3, op)
		if (!(numberp(disp) && (!f64p(disp)) && (disp >= 0) && (disp <= 4294967280) && ((disp & 15) == 0))) {
			panic(alCat("xa-obj-coff-emit: invalid Win64 unwind save-xmm128 offset: ", alStr(disp)))
		} else {
			scaled := alShr(disp, 4)
			if (scaled <= 65535) {
				s0 := (off | alWrap(alShl((8 | alWrap(alShl(xmm, 4))), 8)))
				return alCons(scaled, alCons(s0, slotsRev))
			} else {
				s0 := (off | alWrap(alShl((9 | alWrap(alShl(xmm, 4))), 8)))
				s1 := (disp & 65535)
				s2 := (alShr(disp, 16) & 65535)
				return alCons(s2, alCons(s1, alCons(s0, slotsRev)))
			}
		}
	} else {
		return slotsRev
	}
}

// Encode descending-offset prologue ops into forward list of 16-bit UNWIND_CODE slots.
func xaObjCoffEncodeUopsLoop(opsDesc any, useFpP any, slotsRev any) any {
	if (opsDesc == nil) {
		return reverse(slotsRev)
	} else {
		return xaObjCoffEncodeUopsLoop(
			alTail(opsDesc),
			useFpP,
			xaObjCoffEncodeUop(alHead(opsDesc), useFpP, slotsRev),
		)
	}
}

// Push a list of 16-bit UNWIND_CODE slots onto reversed byte accumulator.
func xaObjCoffPushU16List(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaObjCoffPushU16List(alTail(xs), xaObjElfPushU16(alHead(xs), acc))
	}
}

// True when every prologue op of `ops` sits at an offset inside the prolog `[0, pro-sz]` (an UNWIND_CODE offset byte).
func xaObjCoffUopOffsOkP(ops any, proSz any) any {
	if (ops == nil) {
		return true
	} else if alTruthy(func() any {
		o := nth(1, alHead(ops))
		return (numberp(o) && (o >= 0) && (o <= proSz))
	}()) {
		return xaObjCoffUopOffsOkP(alTail(ops), proSz)
	} else {
		return nil
	}
}

// Fail closed unless the Win64 unwind entries describe ascending, disjoint, non-empty `.text` ranges whose prolog
// (size, op offsets and UNWIND_CODE count) fits the one-byte UNWIND_INFO fields; returns t. A corrupt entry would
// otherwise make the OS unwinder misread every frame of that function.
func xaObjCoffCheckUnwind(entries any, prevEnd any, textSz any) any {
	if (entries == nil) {
		return true
	} else {
		e := alHead(entries)
		st := nth(1, e)
		en := nth(2, e)
		pro := nth(3, e)
		ops := nth(4, e)
		nm := alStr(nth(0, e))
		if (!(numberp(st) && numberp(en) && (st >= prevEnd) && (st < en) && (en <= textSz))) {
			panic(alCat("xa-obj-coff-emit: Win64 unwind range out of order or out of .text bounds: ", nm))
		} else if (!(numberp(pro) &&
			(pro >= 0) &&
			(pro <= 255) &&
			(pro <= alWrap((en - st))) &&
			alTruthy(xaObjCoffUopOffsOkP(ops, pro)))) {
			panic(alCat("xa-obj-coff-emit: Win64 unwind prolog exceeds UNWIND_INFO limits: ", nm))
		} else if (xaListLen(xaObjCoffEncodeUopsLoop(reverse(ops), true, nil)) > 255) {
			panic(alCat("xa-obj-coff-emit: Win64 unwind code count exceeds 255: ", nm))
		} else {
			return xaObjCoffCheckUnwind(alTail(entries), en, textSz)
		}
	}
}

// Build .xdata bytes, .pdata bytes, and .pdata relocations from Win64 unwind entries.
// Section symbol indices: .text = 0, .xdata = 8.
func xaObjCoffBuildUnwindLoop(entries any, xrev any, xoff any, prev any, poff any, prelRev any) any {
	if (entries == nil) {
		return []any{reverse(xrev), xoff, reverse(prev), poff, reverse(prelRev)}
	} else {
		ent := alHead(entries)
		fnStart := nth(1, ent)
		fnEnd := nth(2, ent)
		proSz := nth(3, ent)
		opsAsc := nth(4, ent)
		fpPr := xaObjCoffPickFpreg(opsAsc)
		freg := alHead(fpPr)
		foff := alTail(fpPr)
		useFpP := (!(freg == 0))
		slots := xaObjCoffEncodeUopsLoop(reverse(opsAsc), useFpP, nil)
		ncodes := xaListLen(slots)
		oddP := ((ncodes & 1) == 1)
		uinfoSz := alWrap((4 + alWrap((func() any { if alTruthy(oddP) { return alWrap((ncodes + 1)) }; return ncodes }() * 2))))
		x1 := func() any {
			__th_1 := xrev
			__th_2 := alCons(1, __th_1)
			__th_3 := alCons((proSz & 255), __th_2)
			__th_4 := alCons((ncodes & 255), __th_3)
			__th_5 := alCons(((freg & 15) | alWrap(alShl((foff & 15), 4))), __th_4)
			return xaObjCoffPushU16List(slots, __th_5)
		}()
		x2 := func() any { if alTruthy(oddP) { return xaObjElfPushU16(0, x1) }; return x1 }()
		p1 := func() any {
			__th_1 := prev
			__th_2 := xaObjElfPushU32(fnStart, __th_1)
			__th_3 := xaObjElfPushU32(fnEnd, __th_2)
			return xaObjElfPushU32(xoff, __th_3)
		}()
		__th_1 := prelRev
		__th_2 := alCons([]any{poff, 0, 3}, __th_1)
		__th_3 := alCons([]any{alWrap((poff + 4)), 0, 3}, __th_2)
		__th_4 := alCons([]any{alWrap((poff + 8)), 8, 3}, __th_3)
		return xaObjCoffBuildUnwindLoop(
			alTail(entries),
			x2,
			alWrap((xoff + uinfoSz)),
			p1,
			alWrap((poff + 12)),
			__th_4,
		)
	}
}

// Map logical section symbol (text/data/bss) to COFF section number (1=.text, 3=.data, 4=.bss).
func xaObjCoffSecNum(sec any) any {
	if (alEq(sec, alSym("text")) || alEqual(sec, "text")) {
		return 1
	} else if (alEq(sec, alSym("data")) || alEqual(sec, "data")) {
		return 3
	} else if (alEq(sec, alSym("bss")) || alEqual(sec, "bss")) {
		return 4
	} else {
		return 1
	}
}

// Map logical section symbol (text/data/bss) to its COFF section symbol table index (0, 4, 6).
func xaObjCoffSecSymIdx(sec any) any {
	if (alEq(sec, alSym("text")) || alEqual(sec, "text")) {
		return 0
	} else if (alEq(sec, alSym("data")) || alEqual(sec, "data")) {
		return 4
	} else if (alEq(sec, alSym("bss")) || alEqual(sec, "bss")) {
		return 6
	} else {
		panic(alCat("xa-obj-coff-emit: unknown section kind: ", alStr(sec)))
	}
}

// Build a map of symbol-name -> t from global symbol definition records.
func xaObjCoffGlobalSet(gdefs any, m any) any {
	if (gdefs == nil) {
		return m
	} else {
		return xaObjCoffGlobalSet(alTail(gdefs), alPut(m, xaObjSymName(alHead(gdefs)), true))
	}
}

// Index local symbol definitions (name -> (sec-sym-idx . offset)) for resolving internal relocations.
func xaObjCoffIndexLocals(locals any, m any) any {
	if (locals == nil) {
		return m
	} else {
		s := alHead(locals)
		nm := xaObjSymName(s)
		sidx := xaObjCoffSecSymIdx(xaObjSymSec(s))
		off := xaObjSymOff(s)
		return xaObjCoffIndexLocals(alTail(locals), alPut(m, nm, alCons(sidx, off)))
	}
}

// Filter local non-dot symbols that are not already in gset.
func xaObjCoffFilterLocals(locals any, gset any, acc any) any {
	if (locals == nil) {
		return reverse(acc)
	} else {
		s := alHead(locals)
		nm := xaObjSymName(s)
		if (alTruthy(xaObjDotLblP(nm)) || alHas(gset, nm)) {
			return xaObjCoffFilterLocals(alTail(locals), gset, acc)
		} else {
			return xaObjCoffFilterLocals(alTail(locals), gset, alCons(s, acc))
		}
	}
}

// Emit symbol table entries for a list of defined symbols (locals or globals).
func xaObjCoffEmitDefSyms(syms any, sclass any, idx any, strRev any, strOff any, acc any) any {
	if (syms == nil) {
		return []any{idx, strRev, strOff, acc}
	} else {
		s := alHead(syms)
		nm := xaObjSymName(s)
		secn := xaObjCoffSecNum(xaObjSymSec(s))
		off := xaObjSymOff(s)
		kind := xaObjSymKind(s)
		sty := func() any { if (alEq(kind, alSym("func")) || alEqual(kind, "func")) { return 32 }; return 0 }()
		r := xaObjCoffPushSym(nm, off, secn, sty, sclass, 0, strRev, strOff, acc)
		return xaObjCoffEmitDefSyms(alTail(syms), sclass, alWrap((idx + 1)), nth(1, r), nth(2, r), nth(0, r))
	}
}

// Emit symbol table entries for external undefined symbols and populate ext-idx-m (name -> sym-idx).
func xaObjCoffEmitExtSyms(exts any, idx any, extM any, strRev any, strOff any, acc any) any {
	if (exts == nil) {
		return []any{idx, extM, strRev, strOff, acc}
	} else {
		nm := alHead(exts)
		if alHas(extM, nm) {
			return xaObjCoffEmitExtSyms(alTail(exts), idx, extM, strRev, strOff, acc)
		} else {
			r := xaObjCoffPushSym(nm, 0, 0, 0, 2, 0, strRev, strOff, acc)
			return xaObjCoffEmitExtSyms(
				alTail(exts),
				alWrap((idx + 1)),
				alPut(extM, nm, idx),
				nth(1, r),
				nth(2, r),
				nth(0, r),
			)
		}
	}
}

// Validate that an inline COFF REL32 addend fits in signed 32-bit range [-2^31, 2^31-1], failing closed on overflow.
// local
func xaObjCoffChkRel32(val any, sname any) any {
	if (numberp(val) && (!f64p(val)) && (val >= -2147483648) && (val <= 2147483647)) {
		return val
	} else {
		panic(alCat("xa-obj-coff-emit: 32-bit relocation addend out of range for ", alCat(alStr(sname), alCat(": ", alStr(val)))))
	}
}

// Resolve .text relocations into (relocs . patch-map) for inline COFF REL32* patching.
func xaObjCoffProcTrelocs(trelocs any, textSz any, localM any, extM any, patchM any, acc any) any {
	if (trelocs == nil) {
		return alCons(reverse(acc), patchM)
	} else {
		r := alHead(trelocs)
		off := xaObjTrOff(r)
		skind := xaObjTrSkind(r)
		sname := xaObjTrSname(r)
		addend := xaObjTrAddend(r)
		nextoff := xaObjTrNextoff(r)
		delta := func() any { if (nextoff > off) { return alWrap((nextoff - off)) }; return 4 }()
		trailing := alWrap((delta - 4))
		if ((off < 0) || ((off + 4) > textSz)) {
			panic(alCat("xa-obj-coff-emit: .text reloc offset out of bounds: ", alStr(off)))
		} else if ((trailing < 0) || (trailing > 5)) {
			panic(alCat("xa-obj-coff-emit: unsupported COFF REL32 trailing byte count: ", alStr(trailing)))
		} else {
			rtype := alWrap((4 + trailing))
			if (alEq(skind, alSym("ext")) || alEqual(skind, "ext")) {
				sidx := alGet(extM, sname)
				if (sidx == nil) {
					panic(alCat("xa-obj-coff-emit: undefined external symbol: ", sname))
				} else {
					a32 := xaObjCoffChkRel32(addend, sname)
					pm1 := func() any { if (!(a32 == 0)) { return xaObjCoffPatchU32(patchM, off, a32) }; return patchM }()
					return xaObjCoffProcTrelocs(
						alTail(trelocs),
						textSz,
						localM,
						extM,
						pm1,
						alCons([]any{off, sidx, rtype}, acc),
					)
				}
			} else {
				hit := alGet(localM, sname)
				if (hit == nil) {
					panic(alCat("xa-obj-coff-emit: undefined local symbol: ", sname))
				} else {
					sidx := alHead(hit)
					want := xaObjCoffSecSymIdx(skind)
					if (!(sidx == want)) {
						panic(alCat("xa-obj-coff-emit: section mismatch for local symbol: ", sname))
					} else {
						inl := xaObjCoffChkRel32((alTail(hit) + addend), sname)
						pm1 := xaObjCoffPatchU32(patchM, off, inl)
						return xaObjCoffProcTrelocs(
							alTail(trelocs),
							textSz,
							localM,
							extM,
							pm1,
							alCons([]any{off, sidx, rtype}, acc),
						)
					}
				}
			}
		}
	}
}

// Resolve .data 64-bit relocations into (relocs . patch-map) for inline COFF ADDR64 patching.
func xaObjCoffProcDrelocs(drelocs any, dataSz any, localM any, extM any, patchM any, acc any) any {
	if (drelocs == nil) {
		return alCons(reverse(acc), patchM)
	} else {
		r := alHead(drelocs)
		off := xaObjDrOff(r)
		skind := xaObjDrSkind(r)
		sname := xaObjDrSname(r)
		addend := xaObjDrAddend(r)
		if ((off < 0) || ((off + 8) > dataSz)) {
			panic(alCat("xa-obj-coff-emit: .data reloc offset out of bounds: ", alStr(off)))
		} else if (alEq(skind, alSym("ext")) || alEqual(skind, "ext")) {
			sidx := alGet(extM, sname)
			if (sidx == nil) {
				panic(alCat("xa-obj-coff-emit: undefined external .data symbol: ", sname))
			} else {
				pm1 := xaObjCoffPatchU64(patchM, off, addend)
				return xaObjCoffProcDrelocs(
					alTail(drelocs),
					dataSz,
					localM,
					extM,
					pm1,
					alCons([]any{off, sidx, 1}, acc),
				)
			}
		} else {
			hit := alGet(localM, sname)
			if (hit == nil) {
				panic(alCat("xa-obj-coff-emit: undefined local .data symbol: ", sname))
			} else {
				sidx := alHead(hit)
				want := xaObjCoffSecSymIdx(skind)
				if (!(sidx == want)) {
					panic(alCat("xa-obj-coff-emit: section mismatch for local .data symbol: ", sname))
				} else {
					inl := (alTail(hit) + addend)
					pm1 := xaObjCoffPatchU64(patchM, off, inl)
					return xaObjCoffProcDrelocs(
						alTail(drelocs),
						dataSz,
						localM,
						extM,
						pm1,
						alCons([]any{off, sidx, 1}, acc),
					)
				}
			}
		}
	}
}

// Emit a COFF relocation table (prepending NRELOC_OVFL sentinel when count >= 65535).
func xaObjCoffPushRelocsLoop(rels any, acc any) any {
	if (rels == nil) {
		return acc
	} else {
		r := alHead(rels)
		return xaObjCoffPushRelocsLoop(alTail(rels), xaObjCoffPushReloc(nth(0, r), nth(1, r), nth(2, r), acc))
	}
}

// Emit a full COFF section relocation table with NRELOC_OVFL support.
func xaObjCoffPushRelocTbl(rels any, nrels any, acc any) any {
	a1 := func() any { if (nrels >= 65535) { return xaObjCoffPushReloc(alWrap((nrels + 1)), 0, 0, acc) }; return acc }()
	return xaObjCoffPushRelocsLoop(rels, a1)
}

// Return total byte size of a COFF relocation table (including optional NRELOC_OVFL sentinel).
func xaObjCoffRelocTblSz(nrels any) any {
	if (nrels == 0) {
		return 0
	} else {
		return alWrap((func() any { if (nrels >= 65535) { return alWrap((nrels + 1)) }; return nrels }() * 10))
	}
}

// Emit a complete PE/COFF AMD64 .obj byte list from an already-pruned x86-64 ObjBundle and optional DWARF 4 section
// list `dsecs`. Keeps `.text`, `.rdata`, `.data`, `.bss`, `.xdata`, and `.pdata` section bytes identical whether
// `dsecs` is nil or not.
// local
func xaObjCoffEmitWithDsecs(bundle any, dsecs any) any {
	textPayload := xaObjBText(bundle)
	textSz := xaObjCoffPayloadLen(textPayload)
	dataPayload := xaObjBData(bundle)
	dataSz := xaObjCoffPayloadLen(dataPayload)
	bssSz := xaObjBBss(bundle)
	_schk := func() any {
		if ((!numberp(bssSz)) ||
			(bssSz < 0) ||
			(textSz > 2147483647) ||
			(dataSz > 2147483647) ||
			(bssSz > 2147483647)) {
			panic("xa-obj-coff-emit: section size out of 32-bit COFF range")
		} else {
			return true
		}
	}()
	trelocsIn := xaObjBTrelocs(bundle)
	drelocsIn := xaObjBDrelocs(bundle)
	localsIn := xaObjBLocals(bundle)
	globalsIn := xaObjBGlobals(bundle)
	extsIn := xaObjBExts(bundle)
	unwIn := func() any { if (xaListLen(bundle) > 15) { return nth(15, bundle) }; return nil }()
	_ = xaObjCoffCheckUnwind(unwIn, 0, textSz)
	unwRes := xaObjCoffBuildUnwindLoop(unwIn, nil, 0, nil, 0, nil)
	xdataBytes := nth(0, unwRes)
	xdataSz := nth(1, unwRes)
	pdataBytes := nth(2, unwRes)
	pdataSz := nth(3, unwRes)
	prelocs := nth(4, unwRes)
	npRels := xaListLen(prelocs)
	ndw := xaListLen(dsecs)
	nsec := alWrap((6 + ndw))
	gset := xaObjCoffGlobalSet(globalsIn, map[any]any{})
	localM := xaObjCoffIndexLocals(localsIn, map[any]any{})
	flocals := xaObjCoffFilterLocals(localsIn, gset, nil)
	ntRels := xaListLen(trelocsIn)
	ndRels := xaListLen(drelocsIn)
	sr0 := xaObjCoffPushSym(".text", 0, 1, 0, 3, 1, nil, 4, nil)
	sa0 := xaObjCoffPushAuxSec(textSz, ntRels, 1, nth(0, sr0))
	sr1 := xaObjCoffPushSym(".rdata", 0, 2, 0, 3, 1, nth(1, sr0), nth(2, sr0), sa0)
	sa1 := xaObjCoffPushAuxSec(0, 0, 2, nth(0, sr1))
	sr2 := xaObjCoffPushSym(".data", 0, 3, 0, 3, 1, nth(1, sr1), nth(2, sr1), sa1)
	sa2 := xaObjCoffPushAuxSec(dataSz, ndRels, 3, nth(0, sr2))
	sr3 := xaObjCoffPushSym(".bss", 0, 4, 0, 3, 1, nth(1, sr2), nth(2, sr2), sa2)
	sa3 := xaObjCoffPushAuxSec(bssSz, 0, 4, nth(0, sr3))
	sr4 := xaObjCoffPushSym(".xdata", 0, 5, 0, 3, 1, nth(1, sr3), nth(2, sr3), sa3)
	sa4 := xaObjCoffPushAuxSec(xdataSz, 0, 5, nth(0, sr4))
	sr5 := xaObjCoffPushSym(".pdata", 0, 6, 0, 3, 1, nth(1, sr4), nth(2, sr4), sa4)
	sa5 := xaObjCoffPushAuxSec(pdataSz, npRels, 6, nth(0, sr5))
	sdw := xaObjCoffPushDwSyms(dsecs, 7, nth(1, sr5), nth(2, sr5), sa5, nil)
	dwShnames := nth(3, sdw)
	srf := xaObjCoffPushSym("@feat.00", 0, -1, 0, 3, 0, nth(0, sdw), nth(1, sdw), nth(2, sdw))
	sl := xaObjCoffEmitDefSyms(
		flocals,
		3,
		alWrap((13 + alWrap((2 * ndw)))),
		nth(1, srf),
		nth(2, srf),
		nth(0, srf),
	)
	sg := xaObjCoffEmitDefSyms(globalsIn, 2, nth(0, sl), nth(1, sl), nth(2, sl), nth(3, sl))
	se := xaObjCoffEmitExtSyms(extsIn, nth(0, sg), map[any]any{}, nth(1, sg), nth(2, sg), nth(3, sg))
	nsyms := nth(0, se)
	extM := nth(1, se)
	strRev := nth(2, se)
	strSz := nth(3, se)
	symBytes := reverse(nth(4, se))
	trPair := xaObjCoffProcTrelocs(trelocsIn, textSz, localM, extM, map[any]any{}, nil)
	trelocs := alHead(trPair)
	tpatchM := alTail(trPair)
	drPair := xaObjCoffProcDrelocs(drelocsIn, dataSz, localM, extM, map[any]any{}, nil)
	drelocs := alHead(drPair)
	dpatchM := alTail(drPair)
	hdrEnd := alWrap((20 + alWrap((nsec * 40))))
	textPtr := func() any { if (textSz > 0) { return hdrEnd }; return 0 }()
	afterText := alWrap((hdrEnd + textSz))
	trelPtr := func() any { if (ntRels > 0) { return afterText }; return 0 }()
	afterTrel := alWrap((afterText + xaObjCoffRelocTblSz(ntRels)))
	dataOff := xaObjElfAlign(afterTrel, 4)
	padData := alWrap((dataOff - afterTrel))
	dataPtr := func() any { if (dataSz > 0) { return dataOff }; return 0 }()
	afterData := alWrap((dataOff + dataSz))
	drelPtr := func() any { if (ndRels > 0) { return afterData }; return 0 }()
	afterDrel := alWrap((afterData + xaObjCoffRelocTblSz(ndRels)))
	xdataOff := xaObjElfAlign(afterDrel, 4)
	padXdata := alWrap((xdataOff - afterDrel))
	xdataPtr := func() any { if (xdataSz > 0) { return xdataOff }; return 0 }()
	afterXdata := alWrap((xdataOff + xdataSz))
	pdataOff := xaObjElfAlign(afterXdata, 4)
	padPdata := alWrap((pdataOff - afterXdata))
	pdataPtr := func() any { if (pdataSz > 0) { return pdataOff }; return 0 }()
	afterPdata := alWrap((pdataOff + pdataSz))
	prelPtr := func() any { if (npRels > 0) { return afterPdata }; return 0 }()
	afterPrel := alWrap((afterPdata + xaObjCoffRelocTblSz(npRels)))
	dwLayRes := xaObjCoffLayoutDw(dsecs, afterPrel, nil)
	symPtr := alHead(dwLayRes)
	_ochk := func() any { if ((symPtr > 4294967295) || (strSz > 4294967295) || (nsyms > 4294967295)) { return func() any { panic("xa-obj-coff-emit: COFF symbol/string table offset exceeds 32-bit limit") }() }; return true }()
	dwLays := alTail(dwLayRes)
	outRev := func() any {
		__th_1 := nil
		__th_2 := xaObjCoffPushFhdr(nsec, symPtr, nsyms, __th_1)
		__th_3 := xaObjCoffPushShdr(".text", textSz, textPtr, trelPtr, ntRels, 1615855648, __th_2)
		__th_4 := xaObjCoffPushShdr(".rdata", 0, 0, 0, 0, 1077936192, __th_3)
		__th_5 := xaObjCoffPushShdr(".data", dataSz, dataPtr, drelPtr, ndRels, 3226468416, __th_4)
		__th_6 := xaObjCoffPushShdr(".bss", bssSz, 0, 0, 0, 3226468480, __th_5)
		__th_7 := xaObjCoffPushShdr(".xdata", xdataSz, xdataPtr, 0, 0, 1076887616, __th_6)
		__th_8 := xaObjCoffPushShdr(".pdata", pdataSz, pdataPtr, prelPtr, npRels, 1076887616, __th_7)
		__th_9 := xaObjCoffPushDwShdrs(dwShnames, dwLays, __th_8)
		__th_10 := xaObjCoffPushPayloadPatched(textPayload, tpatchM, __th_9)
		__th_11 := xaObjCoffPushRelocTbl(trelocs, ntRels, __th_10)
		__th_12 := xaObjElfPushZeros(padData, __th_11)
		__th_13 := xaObjCoffPushPayloadPatched(dataPayload, dpatchM, __th_12)
		__th_14 := xaObjCoffPushRelocTbl(drelocs, ndRels, __th_13)
		__th_15 := xaObjElfPushZeros(padXdata, __th_14)
		__th_16 := xaObjElfPushBytesList(xdataBytes, __th_15)
		__th_17 := xaObjElfPushZeros(padPdata, __th_16)
		__th_18 := xaObjElfPushBytesList(pdataBytes, __th_17)
		__th_19 := xaObjCoffPushRelocTbl(prelocs, npRels, __th_18)
		__th_20 := xaObjCoffPushDwBodies(dsecs, dwLays, __th_19)
		__th_21 := xaObjElfPushBytesList(symBytes, __th_20)
		__th_22 := xaObjElfPushU32(strSz, __th_21)
		return xaObjElfPushBytesList(reverse(strRev), __th_22)
	}()
	return reverse(outRev)
}

// Emit a complete PE/COFF AMD64 .obj byte list from an x86-64 ObjBundle (with optional 16th unwind field).
func xaObjCoffEmit(bundle0 any) any {
	return xaObjCoffEmitWithDsecs(xaObjPruneBssBundle(bundle0), nil)
}

// Win64-safe `xa_qs_chk` / `xa_qs_slow` / `xa_qs_fix` routines (forward IR): pure user-space x86-64 with
// `lock cmpxchg` + `pause` spinwait, zero `gs:` TLS accesses, zero Linux syscalls, preserving RFLAGS and every
// register. Both `xa_qs_chk` and `xa_qs_slow` open with `push rbp; mov rbp, rsp` (which leaves RFLAGS untouched)
// so the SEH unwind collector emits exact `SET_FPREG` + `PUSH_NONVOL` records; `xa_qs_fix` is a frameless leaf.
func xaObjCoffQsRoutinesIr() any {
	pushfq := bytesByte(156)
	popfq := bytesByte(157)
	a0 := xaAsm(
		nil,
		label("xa_qs_chk"),
		push(5),
		movRr(5, 4),
		ascii(pushfq),
		push(0),
		movRrip(0, "xa_qs_state"),
		testRr(0, 0),
		jcc("e", ".Lxa_qs_call_slow"),
		label(".Lxa_qs_ret"),
		pop(0),
		ascii(popfq),
		pop(5),
		ret(),
		label(".Lxa_qs_call_slow"),
		call("xa_qs_slow"),
		jmp(".Lxa_qs_ret"),
		label("xa_qs_slow"),
		push(5),
		movRr(5, 4),
		push(3),
		push(6),
		push(7),
		push(1),
		push(2),
		push(8),
		push(9),
		push(10),
		push(11),
		leaRip(3, "xa_qs_state"),
		label(".Lxa_qs_retry"),
		movRm(0, 3, 0),
		testRr(0, 0),
		jcc("ne", ".Lxa_qs_out"),
		movRi(0, 0),
		movRi(1, 1),
		lockCmpxchgMr(3, 8, 1),
		jcc("ne", ".Lxa_qs_spin"),
		movRm(0, 3, 0),
		testRr(0, 0),
		jcc("ne", ".Lxa_qs_unlock"),
		call("xa_qs_fix"),
		movRi(0, 1),
		movMr(3, 0, 0),
		label(".Lxa_qs_unlock"),
		movRi(0, 0),
		movMr(3, 8, 0),
		jmp(".Lxa_qs_out"),
		label(".Lxa_qs_spin"),
		pause(),
		jmp(".Lxa_qs_retry"),
		label(".Lxa_qs_out"),
		pop(11),
		pop(10),
		pop(9),
		pop(8),
		pop(2),
		pop(1),
		pop(7),
		pop(6),
		pop(3),
		pop(5),
		ret(),
	)
	return xaQsFixIr(a0)
}

// Emit Win64 `xa_init_program` plus lazy 8B/cell global-DAG static quote data (`xqp_all`, `.bss` `xa_qs_cells`)
// and `xa_qs_chk`/`xa_qs_slow`/`xa_qs_fix`, returning `(modf init-ir qs-data)` (zero overhead when no static quotes).
func xaObjCoffInitProgramIrQs(cmod any, topFn any, tcR15P any) any {
	qmod0 := alCons(nil, alCons(nil, alTail(alTail(cmod))))
	sq := func() any { if alTruthy(xaCmodSandboxP(qmod0)) { return nil }; return xaQsStaticQuos(reverse(xaCmodXcmquos(qmod0)), nil) }()
	if (sq == nil) {
		ipr := xaObjX64InitProgramIrOpts(cmod, topFn, tcR15P)
		return []any{alHead(ipr), alTail(ipr), nil}
	} else {
		st0 := []any{qmod0, map[any]any{}, nil, 0, map[any]any{}, nil, 0, map[any]any{}, map[any]any{}, nil, 0}
		ir := xaQsImagesLoop(sq, nil, st0)
		st1 := alAt(ir, 1)
		qmod1 := alAt(st1, 0)
		ncells := alAt(st1, 10)
		eager := xaQsEagerQuos(reverse(xaCmodXcmquos(qmod1)), xaQsQidSet(sq, map[any]any{}), nil)
		ipr := xaObjX64InitProgramIrFor(qmod1, eager, topFn, tcR15P)
		packed := bytesConcat(reverse(alAt(st1, 9)))
		qsd := xaQsData(alAt(ir, 0), alAt(st1, 5), reverse(alAt(st1, 2)), packed, ncells, qmod1)
		return []any{alHead(ipr), xaAppendFast(alTail(ipr), xaObjCoffQsRoutinesIr()), qsd}
	}
}

// Convert a section payload (binary string or list of byte ints) to a binary string.
// local
func xaObjCoffAsStr(payload any) any {
	if stringp(payload) {
		return payload
	} else {
		return xaDwcBytes(reverse(payload))
	}
}

// Map logical DWARF relocation target symbol to its COFF section symbol table index (sections 7..14 = syms 12..26).
// local
func xaObjCoffDwTargetSym(k any) any {
	if alEq(k, alSym("text")) {
		return 0
	} else if alEq(k, alSym("abbrev")) {
		return 12
	} else if alEq(k, alSym("info")) {
		return 14
	} else if alEq(k, alSym("line")) {
		return 16
	} else if alEq(k, alSym("ranges")) {
		return 18
	} else if alEq(k, alSym("frame")) {
		return 22
	} else if alEq(k, alSym("loc")) {
		return 24
	} else if alEq(k, alSym("str")) {
		return 26
	} else {
		panic(alCat("xa-obj-coff-emit-dbg: unknown DWARF reloc target: ", alStr(k)))
	}
}

// Convert DWARF relocs `(off ty tgt addend)` into `(coff-rels . patch-map)` using ADDR64 (1) and SECREL (11),
// failing closed if a relocation type is unknown or its patched bytes fall outside `[0, sec-sz]`.
// local
func xaObjCoffProcDwRels(rels any, secSz any, patchM any, acc any) any {
	if (rels == nil) {
		return alCons(reverse(acc), patchM)
	} else {
		r := alHead(rels)
		off := nth(0, r)
		ty := nth(1, r)
		sidx := xaObjCoffDwTargetSym(nth(2, r))
		add := nth(3, r)
		w := func() any {
			if (ty == 1) {
				return 8
			} else if (ty == 10) {
				return 4
			} else {
				panic(alCat("xa-obj-coff-emit-dbg: unsupported DWARF reloc type: ", alStr(ty)))
			}
		}()
		_bchk := func() any { if (numberp(off) && (off >= 0) && (off <= alWrap((secSz - w)))) { return true }; return func() any { panic(alCat("xa-obj-coff-emit-dbg: DWARF reloc offset out of bounds: ", alStr(off))) }() }()
		rtype := func() any { if (ty == 1) { return 1 }; return 11 }()
		pm1 := func() any { if (ty == 1) { return xaObjCoffPatchU64(patchM, off, add) }; return xaObjCoffPatchU32(patchM, off, add) }()
		return xaObjCoffProcDwRels(alTail(rels), secSz, pm1, alCons([]any{off, sidx, rtype}, acc))
	}
}

// Public entry point for validating and lowering DWARF relocations `(off ty tgt addend)` against section size `sec-sz`.
func xaObjCoffDwRelsCheck(rels any, secSz any) any {
	return xaObjCoffProcDwRels(rels, secSz, map[any]any{}, nil)
}

// Build all 8 DWARF 4 section records for Win64 COFF from assembled `.text`/`.data`, ObjBundle symbols, `-g` spec
// and optional `extra` (`#(xdbg-tbl dctx funs ftypes)` for locals, statement lines, inlined frames and structs).
// Returns a list of 8 records `(name payload patch-map relocs align-chars)` for `.debug_abbrev`..`.debug_str`.
// local
// !caps: (!fs-ro !try)
func xaObjCoffBuildDwarf(textS any, dataS any, locals any, globals any, dbg any, extra any) any {
	bs := xaDwoMBundleSyms(append(locals, globals), dataS, map[any]any{}, map[any]any{}, nil)
	lmap := alAt(bs, 0)
	usrcs := nth(1, dbg)
	rsrcs := nth(2, dbg)
	sc := xaDwScanSources(usrcs)
	ctx := []any{
		lmap,
		alAt(bs, 1),
		xaDwLamOwners(alAt(bs, 2), map[any]any{}),
		alAt(sc, 0),
		alAt(sc, 1),
		xaDwScanRtSources(rsrcs, 1, map[any]any{}, nil),
		alWrap((alLen(rsrcs) + 1)),
	}
	fs := xaDwFillLines(xaDwFnRecords(xaDwcIsort(mapKeys(lmap)), alLen(textS), ctx, nil), alAt(sc, 2))
	ufs := xaDwFilterUser(fs, true, nil)
	rfs := xaDwFilterUser(fs, nil, nil)
	disp := xaDwDisplay(dbg)
	ex := xaDwoBuildExtra(ufs, textS, sc, extra, nil, nil, xaDwScanStructs(usrcs))
	uss := alHead(ex)
	uext := alTail(ex)
	locS := func() any { if vecp(uext) { return alAt(uext, 4) }; return "" }()
	l1 := xaDwoLine(ufs, alAt(disp, 1), uss, 0)
	l1b := xaDwoBytes(l1)
	l2 := xaDwoLine(rfs, append(alAt(disp, 3), []any{"<alien-runtime>"}), nil, alLen(l1b))
	lineS := alCat(l1b, xaDwoBytes(l2))
	rg1 := xaDwRanges(xaDwoRelRuns(ufs), nil)
	rgS := alCat(rg1, xaDwRanges(xaDwoRelRuns(rfs), nil))
	i1 := xaDwoCuInfo(
		ufs,
		func() any { if (alAt(disp, 1) == nil) { return "<unknown>" }; return alHead(alAt(disp, 1)) }(),
		alAt(disp, 0),
		0,
		0,
		0,
		uext,
		xaDwStrtabNew(),
	)
	i1b := alAt(i1, 0)
	i2 := xaDwoCuInfo(
		rfs,
		"<alien-runtime>",
		alAt(disp, 2),
		alLen(rg1),
		alLen(l1b),
		alLen(i1b),
		nil,
		alAt(i1, 1),
	)
	infoS := alCat(i1b, alAt(i2, 0))
	strS := xaDwStrtabBytes(alAt(i2, 1))
	a1 := xaDwoAranges(xaDwRuns(ufs, 0, nil, nil), 0, 0)
	a1b := xaDwoBytes(a1)
	a2 := xaDwoAranges(xaDwRuns(rfs, 0, nil, nil), alLen(i1b), alLen(a1b))
	arS := alCat(a1b, xaDwoBytes(a2))
	fr := xaDwcDebugFrame(textS, 0, xaDwCfiFuncs(fs, 0, nil), nil)
	frS := alAt(fr, 0)
	ir := xaObjCoffProcDwRels(append(alAt(i1, 2), alAt(i2, 2)), alLen(infoS), map[any]any{}, nil)
	lr := xaObjCoffProcDwRels(append(alTail(l1), alTail(l2)), alLen(lineS), map[any]any{}, nil)
	ar := xaObjCoffProcDwRels(append(alTail(a1), alTail(a2)), alLen(arS), map[any]any{}, nil)
	frr := xaObjCoffProcDwRels(xaDwoFrameRel(alAt(fr, 3), nil), alLen(frS), map[any]any{}, nil)
	c1 := 1108344896
	c8 := 1111490624
	return []any{
		[]any{".debug_abbrev", xaDwAbbrev(), map[any]any{}, nil, c1},
		[]any{".debug_info", infoS, alTail(ir), alHead(ir), c1},
		[]any{".debug_line", lineS, alTail(lr), alHead(lr), c1},
		[]any{".debug_ranges", rgS, map[any]any{}, nil, c1},
		[]any{".debug_aranges", arS, alTail(ar), alHead(ar), c1},
		[]any{".debug_frame", frS, alTail(frr), alHead(frr), c8},
		[]any{".debug_loc", locS, map[any]any{}, nil, c1},
		[]any{".debug_str", strS, map[any]any{}, nil, c1},
	}
}

// Emit COFF section + aux symbol entries for DWARF sections `dsecs` from section number `secn`, returning
// `(str-rev str-off acc shdr-names)` with inline names for <= 8 bytes or `"/<str-table-offset>"` for > 8 bytes.
// local
func xaObjCoffPushDwSyms(dsecs any, secn any, strRev any, strOff any, acc any, namesRev any) any {
	if (dsecs == nil) {
		return []any{strRev, strOff, acc, reverse(namesRev)}
	} else {
		ds := alHead(dsecs)
		nm := nth(0, ds)
		sz := alLen(nth(1, ds))
		nr := xaListLen(nth(3, ds))
		shname := func() any { if (alLen(nm) <= 8) { return nm }; return alCat("/", alStr(strOff)) }()
		_nchk := func() any { if (alLen(shname) <= 8) { return true }; return func() any { panic(alCat("xa-obj-coff-emit-dbg: COFF /offset section name exceeds 8 bytes: ", shname)) }() }()
		sr := xaObjCoffPushSym(nm, 0, secn, 0, 3, 1, strRev, strOff, acc)
		sa := xaObjCoffPushAuxSec(sz, nr, secn, nth(0, sr))
		return xaObjCoffPushDwSyms(
			alTail(dsecs),
			alWrap((secn + 1)),
			nth(1, sr),
			nth(2, sr),
			sa,
			alCons(shname, namesRev),
		)
	}
}

// Compute `(file-off raw-ptr rel-ptr nrels pad)` layout tuples for DWARF sections `dsecs` starting at `pos`.
// local
func xaObjCoffLayoutDw(dsecs any, pos any, acc any) any {
	if (dsecs == nil) {
		return alCons(pos, reverse(acc))
	} else {
		ds := alHead(dsecs)
		sz := alLen(nth(1, ds))
		nr := xaListLen(nth(3, ds))
		al := func() any { if (nth(4, ds) == 1111490624) { return 8 }; return 4 }()
		off := xaObjElfAlign(pos, al)
		pad := alWrap((off - pos))
		rptr := func() any { if (sz > 0) { return off }; return 0 }()
		afterD := alWrap((off + sz))
		relPtr := func() any { if (nr > 0) { return afterD }; return 0 }()
		relSz := xaObjCoffRelocTblSz(nr)
		return xaObjCoffLayoutDw(
			alTail(dsecs),
			alWrap((afterD + relSz)),
			alCons([]any{sz, rptr, relPtr, nr, pad, nth(4, ds)}, acc),
		)
	}
}

// Push 40-byte COFF section headers for DWARF sections using their `/offset` string-table names.
// local
func xaObjCoffPushDwShdrs(names any, lays any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		l := alHead(lays)
		return xaObjCoffPushDwShdrs(
			alTail(names),
			alTail(lays),
			xaObjCoffPushShdr(alHead(names), nth(0, l), nth(1, l), nth(2, l), nth(3, l), nth(5, l), acc),
		)
	}
}

// Push raw payloads (with inline reloc patches) and relocation tables for DWARF sections `dsecs`.
// local
func xaObjCoffPushDwBodies(dsecs any, lays any, acc any) any {
	if (dsecs == nil) {
		return acc
	} else {
		ds := alHead(dsecs)
		l := alHead(lays)
		__th_1 := acc
		__th_2 := xaObjElfPushZeros(nth(4, l), __th_1)
		__th_3 := xaObjCoffPushPayloadPatched(nth(1, ds), nth(2, ds), __th_2)
		__th_4 := xaObjCoffPushRelocTbl(nth(3, ds), nth(3, l), __th_3)
		return xaObjCoffPushDwBodies(alTail(dsecs), alTail(lays), __th_4)
	}
}

// Emit a PE/COFF AMD64 .obj byte list with DWARF 4 debug sections (`.debug_abbrev`..`.debug_str`) and 0-byte
// `.text`/`.data`/`.bss`/`.xdata`/`.pdata` section drift vs `xa-obj-coff-emit`.
// !caps: (!fs-ro !try)
func xaObjCoffEmitDbg(bundle0 any, dbg any, extra any) any {
	bundle := xaObjPruneBssBundle(bundle0)
	dsecs := xaObjCoffBuildDwarf(
		xaObjCoffAsStr(xaObjBText(bundle)),
		xaObjCoffAsStr(xaObjBData(bundle)),
		xaObjBLocals(bundle),
		xaObjBGlobals(bundle),
		dbg,
		extra,
	)
	return xaObjCoffEmitWithDsecs(bundle, dsecs)
}

// True when any FFI parameter descriptor in `params` has C type `"f64"`.
func xaBeLeafHasF64P(params any) any {
	if (params == nil) {
		return nil
	} else if alEqual(xaBeX64ParamFty(alHead(params)), "f64") {
		return true
	} else {
		return xaBeLeafHasF64P(alTail(params))
	}
}

// Count GPR (integer/pointer/bool) and FPR (`f64`) parameters in `params`, returning `(ngpr . nfpr)`.
func xaBeLeafCountRegs(params any, ng any, nf any) any {
	if (params == nil) {
		return alCons(ng, nf)
	} else if alEqual(xaBeX64ParamFty(alHead(params)), "f64") {
		return xaBeLeafCountRegs(alTail(params), ng, alWrap((nf + 1)))
	} else {
		return xaBeLeafCountRegs(alTail(params), alWrap((ng + 1)), nf)
	}
}

// True when AIR operand `o` is `(var name)`.
func xaBeLeafOpVarP(o any) any {
	return (pairp(o) && alEq(alHead(o), alSym("var")) && pairp(alTail(o)) && stringp(nth(1, o)))
}

// True when AIR operand `o` is `(imm-i v)`.
func xaBeLeafOpImmiP(o any, v any) any {
	return (pairp(o) && alEq(alHead(o), alSym("imm-i")) && alEqual(nth(1, o), v))
}

// True when AIR operand `o` is `(imm-type ty)`.
func xaBeLeafOpTyP(o any, ty any) any {
	return (pairp(o) && alEq(alHead(o), alSym("imm-type")) && alEqual(alStr(nth(1, o)), ty))
}

// Chase `f64-subst` replacement chains with a bounded step count.
func xaBeLeafUbResolve(nm any, subst any, fuel any) any {
	if ((fuel <= 0) || (!(alHas(subst, nm)))) {
		return nm
	} else {
		return xaBeLeafUbResolve(alGet(subst, nm), subst, alWrap((fuel - 1)))
	}
}

// Pure scalar AIR-L opcode allowlist for unboxed `f64` and integer/bool leaf clones.
func xaBeLeafUbOpOkP(op any) any {
	return alOr(
		xaBeX64LeafAirOpOkP(op),
		func() any {
			return xaBeX64LeafInP(
				op,
				[]any{
					"l.fadd",
					"l.fsub",
					"l.fmul",
					"l.fdiv",
					"l.fsqrt",
					"l.fmin",
					"l.fmax",
					"l.fcmp",
					"l.cvt.f64.i64",
					"l.bitcast",
				},
			)
		},
	)
}

// Check all blocks for unique block names and unique SSA definitions, building `name -> blk-index` or `'fail`.
func xaBeLeafUbChkSsa(blks any, b any, nb any, entry any, defs any, bidx any) any {
	if (b >= nb) {
		return alCons(defs, bidx)
	} else {
		blk := xaAirVBlkAt(blks, b)
		bnm := xaAirBlkName(blk)
		dup := ((b > 0) && (alHas(bidx, bnm) || alEqual(bnm, entry)))
		bps := func() any { if (b == 0) { return nil }; return xaAirBlkParams(blk) }()
		d1 := func() any { if alTruthy(dup) { return alSym("fail") }; return xaBeX64LeafAddDefs(bps, defs) }()
		insts := xaAirBlkInsts(blk)
		d2 := func() any { if alEq(d1, alSym("fail")) { return alSym("fail") }; return xaBeLeafUbChkInsts(insts, 0, xaAirVNinsts(insts), d1) }()
		if alEq(d2, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafUbChkSsa(blks, alWrap((b + 1)), nb, entry, d2, alPut(bidx, bnm, b))
		}
	}
}

// Add all instruction destination SSA names of `insts[i..n)` into `defs`, failing on duplicates.
func xaBeLeafUbChkInsts(insts any, i any, n any, defs any) any {
	if (i >= n) {
		return defs
	} else {
		d1 := xaBeX64LeafAddDefs(xaAirInstDsts(xaAirVInstAt(insts, i)), defs)
		if alEq(d1, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafUbChkInsts(insts, alWrap((i + 1)), n, d1)
		}
	}
}

// Seed initial `(f64-val fix-val f64-params)` maps from AIR params `fps` and FFI params `params`.
func xaBeLeafUbSeed(fps any, params any, fv any, fxv any, fp any) any {
	if ((fps == nil) || (params == nil)) {
		return []any{fv, fxv, fp}
	} else {
		pn := xaAirVParamName(alHead(fps))
		fty := xaBeX64ParamFty(alHead(params))
		if alEqual(fty, "f64") {
			return xaBeLeafUbSeed(alTail(fps), alTail(params), alPut(fv, pn, pn), fxv, alPut(fp, pn, true))
		} else if alTruthy(xaBeX64LeafIntFtyP(fty)) {
			return xaBeLeafUbSeed(alTail(fps), alTail(params), fv, alPut(fxv, pn, true), fp)
		} else {
			return xaBeLeafUbSeed(alTail(fps), alTail(params), fv, fxv, fp)
		}
	}
}

// Match a binary op comparing `(var x)` with `(imm-i c)` in either operand order, returning `(x . c)` or nil.
func xaBeLeafUbVarImm(a0 any, a1 any) any {
	if (alTruthy(xaBeLeafOpVarP(a0)) &&
		pairp(a1) &&
		alEq(alHead(a1), alSym("imm-i")) &&
		numberp(nth(1, a1))) {
		return alCons(nth(1, a0), nth(1, a1))
	} else if (alTruthy(xaBeLeafOpVarP(a1)) &&
		pairp(a0) &&
		alEq(alHead(a0), alSym("imm-i")) &&
		numberp(nth(1, a0))) {
		return alCons(nth(1, a1), nth(1, a0))
	} else {
		return nil
	}
}

// Analyze one AIR-L instruction `ins` in block `bid`, updating unboxing state vector `st` (11 slots) or `'fail`.
// Slots: 0=f64-val 1=fix-val 2=k-tag 3=k-hdr 4=k-const 5=k-b1 6=f64-subst 7=drop-defs 8=opt-drop 9=allocs 10=sel-f64.
func xaBeLeafUbScanInst(ins any, bid any, st any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	dsts := xaAirInstDsts(ins)
	d0 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
	a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
	a1 := func() any { if (pairp(args) && pairp(alTail(args))) { return nth(1, args) }; return nil }()
	fv := alAt(st, 0)
	fxv := alAt(st, 1)
	kt := alAt(st, 2)
	kh := alAt(st, 3)
	kc := alAt(st, 4)
	kb := alAt(st, 5)
	fs := alAt(st, 6)
	dd := alAt(st, 7)
	od := alAt(st, 8)
	al := alAt(st, 9)
	sf := alAt(st, 10)
	if (alEqual(op, "h.refine") && alTruthy(d0) && alTruthy(xaBeLeafOpVarP(a0))) {
		v := nth(1, a0)
		if alHas(fv, v) {
			return []any{alPut(fv, d0, alGet(fv, v)), fxv, kt, kh, kc, kb, fs, alPut(dd, d0, true), od, al, sf}
		} else if alHas(fxv, v) {
			return []any{fv, alPut(fxv, d0, true), kt, kh, kc, kb, fs, dd, od, al, sf}
		} else {
			return st
		}
	} else if (alEqual(op, "l.val.bits") && alTruthy(d0) && alTruthy(xaBeLeafOpVarP(a0))) {
		v := nth(1, a0)
		if alHas(fv, v) {
			return []any{fv, fxv, alPut(kt, d0, 5), kh, kc, kb, fs, alPut(dd, d0, true), od, al, sf}
		} else if alHas(fxv, v) {
			return []any{fv, fxv, alPut(kt, d0, 0), kh, kc, kb, fs, dd, od, al, sf}
		} else {
			return st
		}
	} else if (alEqual(op, "l.or") &&
		alTruthy(d0) &&
		alTruthy(xaBeLeafOpVarP(a0)) &&
		alTruthy(xaBeLeafOpVarP(a1))) {
		if (alEqual(alGet(kt, nth(1, a0)), 0) && alEqual(alGet(kt, nth(1, a1)), 0)) {
			return []any{fv, fxv, alPut(kt, d0, 0), kh, kc, kb, fs, dd, od, al, sf}
		} else {
			return st
		}
	} else if alEqual(op, "l.load") {
		a2 := func() any { if (xaListLen(args) >= 3) { return nth(2, args) }; return nil }()
		if (alTruthy(d0) &&
			alTruthy(xaBeLeafOpTyP(a0, "i64")) &&
			alTruthy(xaBeLeafOpVarP(a1)) &&
			alHas(fv, nth(1, a1)) &&
			alTruthy(xaBeLeafOpImmiP(a2, -5))) {
			return []any{fv, fxv, kt, alPut(kh, d0, true), kc, kb, fs, alPut(dd, d0, true), od, al, sf}
		} else if (alTruthy(d0) &&
			alTruthy(xaBeLeafOpTyP(a0, "f64")) &&
			alTruthy(xaBeLeafOpVarP(a1)) &&
			alHas(fv, nth(1, a1)) &&
			alTruthy(xaBeLeafOpImmiP(a2, 3))) {
			return []any{
				fv,
				fxv,
				kt,
				kh,
				kc,
				kb,
				alPut(fs, d0, xaBeLeafUbResolve(alGet(fv, nth(1, a1)), fs, 32)),
				alPut(dd, d0, true),
				od,
				al,
				sf,
			}
		} else {
			return alSym("fail")
		}
	} else if (alEqual(op, "l.and") && alTruthy(d0)) {
		vi := xaBeLeafUbVarImm(a0, a1)
		if (vi == nil) {
			return st
		} else if (alEqual(alTail(vi), 7) && alEqual(alGet(kt, alHead(vi)), 5)) {
			return []any{fv, fxv, kt, kh, alPut(kc, d0, 5), kb, fs, alPut(dd, d0, true), od, al, sf}
		} else if (alEqual(alTail(vi), 7) && alEqual(alGet(kt, alHead(vi)), 0)) {
			return []any{fv, fxv, kt, kh, alPut(kc, d0, 0), kb, fs, dd, alPut(od, d0, true), al, sf}
		} else if (alEqual(alTail(vi), 248) && alHas(kh, alHead(vi))) {
			return []any{fv, fxv, kt, kh, alPut(kc, d0, 216), kb, fs, alPut(dd, d0, true), od, al, sf}
		} else {
			return st
		}
	} else if ((alEqual(op, "l.eq") || alEqual(op, "l.ne")) && alTruthy(d0)) {
		vi := xaBeLeafUbVarImm(a0, a1)
		if (alTruthy(vi) && alHas(kc, alHead(vi))) {
			eqp := alEqual(alGet(kc, alHead(vi)), alTail(vi))
			bv := func() any { if alEqual(op, "l.eq") { return eqp }; return (!alTruthy(eqp)) }()
			kb1 := alPut(kb, d0, func() any { if alTruthy(bv) { return alSym("true") }; return alSym("false") }())
			if alHas(dd, alHead(vi)) {
				return []any{fv, fxv, kt, kh, kc, kb1, fs, alPut(dd, d0, true), od, al, sf}
			} else {
				return []any{fv, fxv, kt, kh, kc, kb1, fs, dd, alPut(od, d0, true), al, sf}
			}
		} else {
			return st
		}
	} else if (alEqual(op, "l.alloc") &&
		alTruthy(d0) &&
		alTruthy(xaBeLeafOpImmiP(a0, 16)) &&
		alTruthy(xaBeLeafOpImmiP(a1, 4312))) {
		return []any{
			fv,
			fxv,
			kt,
			kh,
			kc,
			kb,
			fs,
			alPut(dd, d0, true),
			od,
			alPut(al, d0, []any{alSym("alloc"), bid, nil}),
			sf,
		}
	} else if alEqual(op, "l.store") {
		a2 := func() any { if (xaListLen(args) >= 4) { return nth(2, args) }; return nil }()
		a3 := func() any { if (xaListLen(args) >= 4) { return nth(3, args) }; return nil }()
		p := func() any { if alTruthy(xaBeLeafOpVarP(a1)) { return nth(1, a1) }; return nil }()
		ae := func() any { if (alTruthy(p) && alHas(al, p)) { return alGet(al, p) }; return nil }()
		if ((dsts == nil) &&
			alTruthy(xaBeLeafOpTyP(a0, "f64")) &&
			alTruthy(ae) &&
			alEq(nth(0, ae), alSym("alloc")) &&
			alEqual(nth(1, ae), bid) &&
			alTruthy(xaBeLeafOpImmiP(a2, 8)) &&
			alTruthy(xaBeLeafOpVarP(a3))) {
			return []any{
				fv,
				fxv,
				kt,
				kh,
				kc,
				kb,
				fs,
				dd,
				od,
				alPut(al, p, []any{alSym("stored"), bid, xaBeLeafUbResolve(nth(1, a3), fs, 32)}),
				sf,
			}
		} else {
			return alSym("fail")
		}
	} else if alEqual(op, "l.tag") {
		p := func() any { if alTruthy(xaBeLeafOpVarP(a0)) { return nth(1, a0) }; return nil }()
		ae := func() any { if (alTruthy(p) && alHas(al, p)) { return alGet(al, p) }; return nil }()
		if (alTruthy(d0) &&
			alTruthy(ae) &&
			alEq(nth(0, ae), alSym("stored")) &&
			alEqual(nth(1, ae), bid) &&
			alTruthy(xaBeLeafOpImmiP(a1, 5))) {
			return []any{
				alPut(fv, d0, nth(2, ae)),
				fxv,
				kt,
				kh,
				kc,
				kb,
				fs,
				alPut(dd, d0, true),
				od,
				alPut(al, p, []any{alSym("tagged"), bid, nth(2, ae)}),
				sf,
			}
		} else {
			return alSym("fail")
		}
	} else if alEqual(op, "call.rt") {
		if (alTruthy(d0) &&
			(xaListLen(args) == 2) &&
			pairp(a0) &&
			alEq(alHead(a0), alSym("imm-sym")) &&
			alEqual(alStr(nth(1, a0)), "rt_f64_box") &&
			alTruthy(xaBeLeafOpVarP(a1))) {
			return []any{
				alPut(fv, d0, xaBeLeafUbResolve(nth(1, a1), fs, 32)),
				fxv,
				kt,
				kh,
				kc,
				kb,
				fs,
				alPut(dd, d0, true),
				od,
				al,
				sf,
			}
		} else {
			return alSym("fail")
		}
	} else if (alEqual(op, "l.select") &&
		alTruthy(d0) &&
		(xaListLen(args) == 3) &&
		alTruthy(xaBeLeafOpVarP(a1)) &&
		alTruthy(xaBeLeafOpVarP(nth(2, args))) &&
		alHas(fv, nth(1, a1)) &&
		alHas(fv, nth(1, nth(2, args)))) {
		fa := xaBeLeafUbResolve(alGet(fv, nth(1, a1)), fs, 32)
		fb := xaBeLeafUbResolve(alGet(fv, nth(1, nth(2, args))), fs, 32)
		return []any{alPut(fv, d0, d0), fxv, kt, kh, kc, kb, fs, dd, od, al, alPut(sf, d0, []any{a0, fa, fb})}
	} else if alTruthy(xaBeLeafUbOpOkP(op)) {
		return st
	} else {
		return alSym("fail")
	}
}

// Scan all instructions `insts[i..n)` of block `bid`, threading unboxing state `st`.
func xaBeLeafUbScanInsts(insts any, i any, n any, bid any, st any) any {
	if (alEq(st, alSym("fail")) || (i >= n)) {
		return st
	} else {
		return xaBeLeafUbScanInsts(
			insts,
			alWrap((i + 1)),
			n,
			bid,
			xaBeLeafUbScanInst(xaAirVInstAt(insts, i), bid, st),
		)
	}
}

// BFS over reachable blocks starting from worklist `wl`, folding proven-constant `br` terminators to `jump`.
// Returns `(vis folded st)` or `'fail` when a reachable block traps, jumps to entry, or fails instruction checks.
func xaBeLeafUbScanBlks(blks any, bidx any, entry any, wl any, vis any, folded any, st any) any {
	if (wl == nil) {
		return []any{vis, folded, st}
	} else {
		bi := alHead(wl)
		if alHas(vis, bi) {
			return xaBeLeafUbScanBlks(blks, bidx, entry, alTail(wl), vis, folded, st)
		} else {
			blk := xaAirVBlkAt(blks, bi)
			insts := xaAirBlkInsts(blk)
			st1 := xaBeLeafUbScanInsts(insts, 0, xaAirVNinsts(insts), bi, st)
			if alEq(st1, alSym("fail")) {
				return alSym("fail")
			} else {
				tm := xaAirBlkTerm(blk)
				top := alStr(xaAirTermOp(tm))
				targs := xaAirTermArgs(tm)
				vis1 := alPut(vis, bi, true)
				if (alEqual(top, "ret") && (xaListLen(targs) == 1)) {
					return xaBeLeafUbScanBlks(blks, bidx, entry, alTail(wl), vis1, folded, st1)
				} else if (alEqual(top, "jump") &&
					(xaListLen(targs) == 1) &&
					alTruthy(xaBeX64LeafBrefP(alHead(targs))) &&
					(!(alEqual(nth(1, alHead(targs)), entry))) &&
					alHas(bidx, nth(1, alHead(targs)))) {
					return xaBeLeafUbScanBlks(
						blks,
						bidx,
						entry,
						alCons(alGet(bidx, nth(1, alHead(targs))), alTail(wl)),
						vis1,
						folded,
						st1,
					)
				} else if (alEqual(top, "br") &&
					(xaListLen(targs) == 3) &&
					alTruthy(xaBeLeafOpVarP(alHead(targs))) &&
					alTruthy(xaBeX64LeafBrefP(nth(1, targs))) &&
					alTruthy(xaBeX64LeafBrefP(nth(2, targs)))) {
					cv := alGet(alAt(st1, 5), nth(1, alHead(targs)))
					rt := nth(1, targs)
					rf := nth(2, targs)
					if alEq(cv, alSym("true")) {
						if (alEqual(nth(1, rt), entry) || (!(alHas(bidx, nth(1, rt))))) {
							return alSym("fail")
						} else {
							return xaBeLeafUbScanBlks(
								blks,
								bidx,
								entry,
								alCons(alGet(bidx, nth(1, rt)), alTail(wl)),
								vis1,
								alPut(folded, bi, xaAirMkTerm("jump", []any{rt}, xaAirTermSrc(tm), xaAirTermAttrs(tm))),
								st1,
							)
						}
					} else if alEq(cv, alSym("false")) {
						if (alEqual(nth(1, rf), entry) || (!(alHas(bidx, nth(1, rf))))) {
							return alSym("fail")
						} else {
							return xaBeLeafUbScanBlks(
								blks,
								bidx,
								entry,
								alCons(alGet(bidx, nth(1, rf)), alTail(wl)),
								vis1,
								alPut(folded, bi, xaAirMkTerm("jump", []any{rf}, xaAirTermSrc(tm), xaAirTermAttrs(tm))),
								st1,
							)
						}
					} else if (alEqual(nth(1, rt), entry) ||
						alEqual(nth(1, rf), entry) ||
						(!(alHas(bidx, nth(1, rt)))) ||
						(!(alHas(bidx, nth(1, rf))))) {
						return alSym("fail")
					} else {
						return xaBeLeafUbScanBlks(
							blks,
							bidx,
							entry,
							alCons(alGet(bidx, nth(1, rt)), alCons(alGet(bidx, nth(1, rf)), alTail(wl))),
							vis1,
							folded,
							st1,
						)
					}
				} else {
					return alSym("fail")
				}
			}
		}
	}
}

// Verify that every recognized `l.alloc` candidate in `al` reached its `'tagged` state.
func xaBeLeafUbAllocsOkP(ks any, al any) any {
	if (ks == nil) {
		return true
	} else if alEq(nth(0, alGet(al, alHead(ks))), alSym("tagged")) {
		return xaBeLeafUbAllocsOkP(alTail(ks), al)
	} else {
		return nil
	}
}

// Collect non-entry reachable block parameters and incoming edges `(target . args)` from folded terminators.
func xaBeLeafUbEdges(blks any, b any, nb any, vis any, folded any, edges any, bpm any, pns any) any {
	if (b >= nb) {
		return []any{edges, bpm, pns}
	} else if (!(alHas(vis, b))) {
		return xaBeLeafUbEdges(blks, alWrap((b + 1)), nb, vis, folded, edges, bpm, pns)
	} else {
		blk := xaAirVBlkAt(blks, b)
		bps := func() any { if (b == 0) { return nil }; return xaAirBlkParams(blk) }()
		bnames := xaBeX64LeafNames(bps, nil)
		bpm1 := func() any { if (b == 0) { return bpm }; return alPut(bpm, xaAirBlkName(blk), bnames) }()
		pns1 := xaRevPrepend(bnames, pns)
		tm := func() any { if alHas(folded, b) { return alGet(folded, b) }; return xaAirBlkTerm(blk) }()
		top := alStr(xaAirTermOp(tm))
		ta := xaAirTermArgs(tm)
		e1 := func() any {
			if alEqual(top, "jump") {
				return alCons(alCons(nth(1, alHead(ta)), nth(2, alHead(ta))), edges)
			} else if alEqual(top, "br") {
				return alCons(alCons(nth(1, nth(1, ta)), nth(2, nth(1, ta))), alCons(alCons(nth(1, nth(2, ta)), nth(2, nth(2, ta))), edges))
			} else {
				return edges
			}
		}()
		return xaBeLeafUbEdges(blks, alWrap((b + 1)), nb, vis, folded, e1, bpm1, pns1)
	}
}

// Promote non-entry reachable `val` block parameters whose every incoming edge passes an `f64-val`, returning
// `(f64-val-updated . f64-bparams-map)` or `'fail` on edge mismatch.
func xaBeLeafUbBparams(blks any, nb any, vis any, folded any, fv0 any) any {
	er := xaBeLeafUbEdges(blks, 0, nb, vis, folded, nil, map[any]any{}, nil)
	srcs := xaBeX64LeafEdgeSrcs(nth(0, er), nth(1, er), map[any]any{})
	if alEq(srcs, alSym("fail")) {
		return alSym("fail")
	} else {
		rules := xaBeX64LeafBparamRules(nth(2, er), srcs, nil)
		seed := xaBeX64LeafFmInit(rules, fv0)
		fm := xaBeX64LeafFmFix(rules, seed, alWrap((xaListLen(rules) + 1)))
		if alEq(fm, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafUbBparamCollect(nth(2, er), fm, fv0, map[any]any{})
		}
	}
}

// Add surviving promoted `f64` block parameters from `pns` into `(fv . fbp)`.
func xaBeLeafUbBparamCollect(pns any, fm any, fv any, fbp any) any {
	if (pns == nil) {
		return alCons(fv, fbp)
	} else {
		p := alHead(pns)
		if ((!(alGet(fm, p) == nil)) && (!(alHas(fv, p)))) {
			return xaBeLeafUbBparamCollect(alTail(pns), fm, alPut(fv, p, p), alPut(fbp, p, true))
		} else {
			return xaBeLeafUbBparamCollect(alTail(pns), fm, fv, fbp)
		}
	}
}

// Rewrite a single AIR operand, substituting `(var v)` through `fs` (and `fv` when `unbox-p` is true).
func xaBeLeafUbRwOp(o any, fv any, fs any, unboxP any) any {
	if alTruthy(xaBeLeafOpVarP(o)) {
		v := nth(1, o)
		v1 := func() any { if (alTruthy(unboxP) && alHas(fv, v)) { return alGet(fv, v) }; return v }()
		return []any{alSym("var"), xaBeLeafUbResolve(v1, fs, 32)}
	} else {
		return o
	}
}

// Rewrite an instruction's operand list through `fs`.
func xaBeLeafUbRwOps(os any, fv any, fs any, acc any) any {
	if (os == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafUbRwOps(alTail(os), fv, fs, alCons(xaBeLeafUbRwOp(alHead(os), fv, fs, nil), acc))
	}
}

// Rewrite edge argument operands against target block parameter names `pns`, unboxing promoted `f64` params.
func xaBeLeafUbRwEargs(pns any, args any, fv any, fs any, fbp any, acc any) any {
	if ((pns == nil) || (args == nil)) {
		return reverse(acc)
	} else {
		return xaBeLeafUbRwEargs(
			alTail(pns),
			alTail(args),
			fv,
			fs,
			fbp,
			alCons(xaBeLeafUbRwOp(alHead(args), fv, fs, alHas(fbp, alHead(pns))), acc),
		)
	}
}

// Rewrite a block reference `(blk-ref name args)`.
func xaBeLeafUbRwBref(br any, bpm any, fv any, fs any, fbp any) any {
	bn := nth(1, br)
	return []any{alSym("blk-ref"), bn, xaBeLeafUbRwEargs(alGet(bpm, bn), nth(2, br), fv, fs, fbp, nil)}
}

// Rewrite one block's terminator, unboxing `ret` operands when `ret-f64-p` is set.
func xaBeLeafUbRwTerm(tm any, bpm any, fv any, fs any, fbp any, retF64P any) any {
	top := alStr(xaAirTermOp(tm))
	ta := xaAirTermArgs(tm)
	if alEqual(top, "ret") {
		return xaAirMkTerm(
			"ret",
			[]any{xaBeLeafUbRwOp(alHead(ta), fv, fs, retF64P)},
			xaAirTermSrc(tm),
			xaAirTermAttrs(tm),
		)
	} else if alEqual(top, "jump") {
		return xaAirMkTerm(
			"jump",
			[]any{xaBeLeafUbRwBref(alHead(ta), bpm, fv, fs, fbp)},
			xaAirTermSrc(tm),
			xaAirTermAttrs(tm),
		)
	} else if alEqual(top, "br") {
		return xaAirMkTerm(
			"br",
			[]any{
				xaBeLeafUbRwOp(alHead(ta), fv, fs, nil),
				xaBeLeafUbRwBref(nth(1, ta), bpm, fv, fs, fbp),
				xaBeLeafUbRwBref(nth(2, ta), bpm, fv, fs, fbp),
			},
			xaAirTermSrc(tm),
			xaAirTermAttrs(tm),
		)
	} else {
		return tm
	}
}

// Rewrite parameter list `ps`, changing parameter types to `"f64"` for every name in `fmap`.
func xaBeLeafUbRwParams(ps any, fmap any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		return xaBeLeafUbRwParams(
			alTail(ps),
			fmap,
			alCons(func() any { if alHas(fmap, pn) { return []any{pn, "f64", nil} }; return []any{pn, xaAirVParamType(p), nil} }(), acc),
		)
	}
}

// Rewrite block instructions `insts[i..n)`, dropping unboxed/boxed/guard defs and rewriting `select-f64`.
func xaBeLeafUbRwInsts(insts any, i any, n any, dd any, sf any, fv any, fs any, al any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		args := xaAirInstArgs(ins)
		if (alTruthy(d0) && alHas(dd, d0)) {
			return xaBeLeafUbRwInsts(insts, alWrap((i + 1)), n, dd, sf, fv, fs, al, acc)
		} else if (alEqual(op, "l.store") &&
			(xaListLen(args) >= 4) &&
			alTruthy(xaBeLeafOpVarP(nth(1, args))) &&
			alHas(al, nth(1, nth(1, args)))) {
			return xaBeLeafUbRwInsts(insts, alWrap((i + 1)), n, dd, sf, fv, fs, al, acc)
		} else if (alTruthy(d0) && alHas(sf, d0)) {
			se := alGet(sf, d0)
			return xaBeLeafUbRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				dd,
				sf,
				fv,
				fs,
				al,
				alCons(xaAirMkInst(
					[]any{[]any{d0, "f64"}},
					"l.select",
					[]any{
						xaBeLeafUbRwOp(nth(0, se), fv, fs, nil),
						[]any{alSym("var"), xaBeLeafUbResolve(nth(1, se), fs, 32)},
						[]any{alSym("var"), xaBeLeafUbResolve(nth(2, se), fs, 32)},
					},
					nil,
					xaAirInstSrc(ins),
					nil,
				), acc),
			)
		} else {
			return xaBeLeafUbRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				dd,
				sf,
				fv,
				fs,
				al,
				alCons(xaAirMkInst(
					dsts,
					op,
					xaBeLeafUbRwOps(args, fv, fs, nil),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				), acc),
			)
		}
	}
}

// Rewrite all reachable blocks `b..nb-1` into a list of clean AIR-L blocks.
func xaBeLeafUbRwBlks(blks any, b any, nb any, vis any, folded any, bpm any, fp any, fbp any, fv any, fs any, dd any, sf any, al any, retF64P any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else if (!(alHas(vis, b))) {
		return xaBeLeafUbRwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			vis,
			folded,
			bpm,
			fp,
			fbp,
			fv,
			fs,
			dd,
			sf,
			al,
			retF64P,
			acc,
		)
	} else {
		blk := xaAirVBlkAt(blks, b)
		tm0 := func() any { if alHas(folded, b) { return alGet(folded, b) }; return xaAirBlkTerm(blk) }()
		bps := xaBeLeafUbRwParams(
			xaAirBlkParams(blk),
			func() any { if (b == 0) { return fp }; return fbp }(),
			nil,
		)
		insts := xaBeLeafUbRwInsts(
			xaAirBlkInsts(blk),
			0,
			xaAirVNinsts(xaAirBlkInsts(blk)),
			dd,
			sf,
			fv,
			fs,
			al,
			nil,
		)
		tm := xaBeLeafUbRwTerm(tm0, bpm, fv, fs, fbp, retF64P)
		return xaBeLeafUbRwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			vis,
			folded,
			bpm,
			fp,
			fbp,
			fv,
			fs,
			dd,
			sf,
			al,
			retF64P,
			alCons(xaAirMkBlk(-1, xaAirBlkName(blk), bps, insts, tm, nil), acc),
		)
	}
}

// Check that two AIR parameter lists match in length, SSA names, and declared types.
func xaBeLeafUbParamsMatchP(ps1 any, ps2 any) any {
	if ((ps1 == nil) && (ps2 == nil)) {
		return true
	} else if ((ps1 == nil) || (ps2 == nil)) {
		return nil
	} else if (alEqual(xaAirVParamName(alHead(ps1)), xaAirVParamName(alHead(ps2))) &&
		alEqual(alStr(xaAirVParamType(alHead(ps1))), alStr(xaAirVParamType(alHead(ps2))))) {
		return xaBeLeafUbParamsMatchP(alTail(ps1), alTail(ps2))
	} else {
		return nil
	}
}

// Check that rewritten entry AIR params `fps` match FFI `params` (`"f64"` iff FFI `"f64"`, else `"val"`).
func xaBeLeafUbParamsFfiOkP(fps any, params any) any {
	if ((fps == nil) && (params == nil)) {
		return true
	} else if ((fps == nil) || (params == nil)) {
		return nil
	} else if alTruthy(func() any {
		want := func() any { if alEqual(xaBeX64ParamFty(alHead(params)), "f64") { return "f64" }; return "val" }()
		return alEqual(alStr(xaAirVParamType(alHead(fps))), want)
	}()) {
		return xaBeLeafUbParamsFfiOkP(alTail(fps), alTail(params))
	} else {
		return nil
	}
}

// Add block parameter or instruction destination SSA names to `vt` (`name -> 'f64 | 'non-f64`), rejecting dupes/`f32`.
func xaBeLeafUbAddVtype(ps any, vt any) any {
	if (ps == nil) {
		return vt
	} else {
		nm := xaAirVDstName(alHead(ps))
		ty := alStr(xaAirVDstType(alHead(ps)))
		if ((nm == nil) || alHas(vt, nm) || alEqual(ty, "f32")) {
			return alSym("fail")
		} else {
			return xaBeLeafUbAddVtype(
				alTail(ps),
				alPut(vt, nm, func() any { if alEqual(ty, "f64") { return alSym("f64") }; return alSym("non-f64") }()),
			)
		}
	}
}

// Collect `'f64 | 'non-f64` kinds for block parameter list `ps` in order.
func xaBeLeafUbParamKinds(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafUbParamKinds(
			alTail(ps),
			alCons(func() any { if alEqual(alStr(xaAirVParamType(alHead(ps))), "f64") { return alSym("f64") }; return alSym("non-f64") }(), acc),
		)
	}
}

// Collect exact AIR type strings for block parameter list `ps` in order.
func xaBeLeafUbParamTys(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafUbParamTys(alTail(ps), alCons(alStr(xaAirVParamType(alHead(ps))), acc))
	}
}

// Record all single-dst instruction outputs of `insts[i..n)` into `vt`, failing on multi-dst/0-dst/duplicates.
func xaBeLeafUbVtInsts(insts any, i any, n any, vt any) any {
	if (i >= n) {
		return vt
	} else {
		dsts := xaAirInstDsts(xaAirVInstAt(insts, i))
		vt1 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaBeLeafUbAddVtype(dsts, vt) }; return alSym("fail") }()
		if alEq(vt1, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafUbVtInsts(insts, alWrap((i + 1)), n, vt1)
		}
	}
}

// Build `(vtype bpt bpty)` from every block param and instruction dst of rewritten `lfn`, or `'fail`.
func xaBeLeafUbBuildVt(blks any, b any, nb any, entry any, vt any, bpt any, bpty any) any {
	if (b >= nb) {
		return []any{vt, bpt, bpty}
	} else {
		blk := xaAirVBlkAt(blks, b)
		bnm := xaAirBlkName(blk)
		bps := xaAirBlkParams(blk)
		dup := ((b > 0) && (alHas(bpt, bnm) || alEqual(bnm, entry)))
		vt1 := func() any { if alTruthy(dup) { return alSym("fail") }; return xaBeLeafUbAddVtype(bps, vt) }()
		insts := xaAirBlkInsts(blk)
		vt2 := func() any { if alEq(vt1, alSym("fail")) { return alSym("fail") }; return xaBeLeafUbVtInsts(insts, 0, xaAirVNinsts(insts), vt1) }()
		if alEq(vt2, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafUbBuildVt(
				blks,
				alWrap((b + 1)),
				nb,
				entry,
				vt2,
				func() any { if (b == 0) { return bpt }; return alPut(bpt, bnm, xaBeLeafUbParamKinds(bps, nil)) }(),
				func() any { if (b == 0) { return bpty }; return alPut(bpty, bnm, xaBeLeafUbParamTys(bps, nil)) }(),
			)
		}
	}
}

// Classify AIR operand `o` via `vt` as `'f64`, `'non-f64`, `'meta`, or `'bad` (undefined var or disallowed literal).
func xaBeLeafUbOpKind(o any, vt any) any {
	if (!pairp(o)) {
		return alSym("bad")
	} else {
		tag := alHead(o)
		if alEq(tag, alSym("var")) {
			if (pairp(alTail(o)) && stringp(nth(1, o)) && alHas(vt, nth(1, o))) {
				return alGet(vt, nth(1, o))
			} else {
				return alSym("bad")
			}
		} else if alEq(tag, alSym("imm-f")) {
			return alSym("f64")
		} else if (alEq(tag, alSym("imm-i")) || alEq(tag, alSym("imm-nil")) || alEq(tag, alSym("imm-t"))) {
			return alSym("non-f64")
		} else if (alEq(tag, alSym("imm-type")) || alEq(tag, alSym("imm-sym")) || alEq(tag, alSym("imm-fact"))) {
			return alSym("meta")
		} else {
			return alSym("bad")
		}
	}
}

// Return the exact AIR type string of operand `o` from `valtbl`, or `""` when unknown.
func xaBeLeafUbOpTyStr(o any, valtbl any) any {
	ty := xaAirVOpType(o, valtbl)
	if (ty == nil) {
		return ""
	} else {
		return alStr(ty)
	}
}

// Verify that every operand in `os` is `'non-f64` with a raw integer (or optionally `ptr`) AIR type.
func xaBeLeafUbAllRawIntP(os any, vt any, valtbl any, allowPtrP any) any {
	if (os == nil) {
		return true
	} else if (alEq(xaBeLeafUbOpKind(alHead(os), vt), alSym("non-f64")) &&
		alTruthy(func() any {
			ty := xaBeLeafUbOpTyStr(alHead(os), valtbl)
			return alOr(
				xaAirVRawIntTypeP(ty),
				func() any {
					return alAnd(allowPtrP, func() any { return alEqual(ty, "ptr") })
				},
			)
		}())) {
		return xaBeLeafUbAllRawIntP(alTail(os), vt, valtbl, allowPtrP)
	} else {
		return nil
	}
}

// Verify exact arity and `'f64`/exact-type parity of edge arguments `args` against target param kinds `ks` and `tys`.
func xaBeLeafUbEargsOkP(args any, ks any, tys any, vt any, valtbl any) any {
	if ((args == nil) && (ks == nil) && (tys == nil)) {
		return true
	} else if ((args == nil) || (ks == nil) || (tys == nil)) {
		return nil
	} else if (alEq(xaBeLeafUbOpKind(alHead(args), vt), alHead(ks)) &&
		alEqual(xaBeLeafUbOpTyStr(alHead(args), valtbl), alHead(tys))) {
		return xaBeLeafUbEargsOkP(alTail(args), alTail(ks), alTail(tys), vt, valtbl)
	} else {
		return nil
	}
}

// Verify one block-ref terminator edge `(blk-ref tgt args)` against target block parameter signatures.
func xaBeLeafUbEdgeOkP(br any, entry any, bpt any, bpty any, vt any, valtbl any) any {
	return alAnd(
		xaBeX64LeafBrefP(br),
		func() any {
			return func() any {
				tgt := nth(1, br)
				return alAnd(
					(!(alEqual(tgt, entry))),
					func() any {
						return alAnd(
							alHas(bpt, tgt),
							func() any {
								return xaBeLeafUbEargsOkP(nth(2, br), alGet(bpt, tgt), alGet(bpty, tgt), vt, valtbl)
							},
						)
					},
				)
			}()
		},
	)
}

// Strictly type-check one rewritten leaf instruction (destination + every operand) against `vt` and `valtbl`.
func xaBeLeafUbVInstP(ins any, vt any, valtbl any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	nargs := xaListLen(args)
	dsts := xaAirInstDsts(ins)
	dty := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return alStr(xaAirVDstType(alHead(dsts))) }; return "" }()
	a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
	a1 := func() any { if (nargs >= 2) { return nth(1, args) }; return nil }()
	return alAnd(
		xaBeLeafUbOpOkP(op),
		func() any {
			return alAnd(
				(alLen(dty) > 0),
				func() any {
					return func() any {
						if alEqual(op, "h.const") {
							return (alEqual(dty, "val") &&
								(nargs == 1) &&
								pairp(a0) &&
								(alEq(alHead(a0), alSym("imm-i")) ||
									alEq(alHead(a0), alSym("imm-nil")) ||
									alEq(alHead(a0), alSym("imm-t"))))
						} else if alEqual(op, "h.refine") {
							return (alEqual(dty, "val") &&
								(nargs == 2) &&
								alEq(xaBeLeafUbOpKind(a0, vt), alSym("non-f64")) &&
								alEqual(xaBeLeafUbOpTyStr(a0, valtbl), "val") &&
								pairp(a1) &&
								alEq(alHead(a1), alSym("imm-fact")))
						} else if alEqual(op, "l.val.bits") {
							return (alEqual(dty, "i64") &&
								(nargs == 1) &&
								alEq(xaBeLeafUbOpKind(a0, vt), alSym("non-f64")) &&
								alEqual(xaBeLeafUbOpTyStr(a0, valtbl), "val"))
						} else if alEqual(op, "l.fix.word") {
							return (alEqual(dty, "val") &&
								(nargs == 1) &&
								alEq(xaBeLeafUbOpKind(a0, vt), alSym("non-f64")) &&
								alEqual(xaBeLeafUbOpTyStr(a0, valtbl), "i64"))
						} else if alEqual(op, "l.select") {
							return alAnd(
								(nargs == 3),
								func() any {
									return alAnd(
										(!(alEqual(dty, "f32"))),
										func() any {
											return alAnd(
												alEq(xaBeLeafUbOpKind(a0, vt), alSym("non-f64")),
												func() any {
													return alAnd(
														alEqual(xaBeLeafUbOpTyStr(a0, valtbl), "b1"),
														func() any {
															return func() any {
																a2 := nth(2, args)
																wk := func() any { if alEqual(dty, "f64") { return alSym("f64") }; return alSym("non-f64") }()
																return (alEq(xaBeLeafUbOpKind(a1, vt), wk) &&
																	alEq(xaBeLeafUbOpKind(a2, vt), wk) &&
																	alEqual(xaBeLeafUbOpTyStr(a1, valtbl), dty) &&
																	alEqual(xaBeLeafUbOpTyStr(a2, valtbl), dty))
															}()
														},
													)
												},
											)
										},
									)
								},
							)
						} else if alTruthy(xaBeX64LeafInP(op, []any{"l.fadd", "l.fsub", "l.fmul", "l.fdiv", "l.fmin", "l.fmax"})) {
							return (alEqual(dty, "f64") &&
								(nargs == 2) &&
								alEq(xaBeLeafUbOpKind(a0, vt), alSym("f64")) &&
								alEq(xaBeLeafUbOpKind(a1, vt), alSym("f64")) &&
								alEqual(xaBeLeafUbOpTyStr(a0, valtbl), "f64") &&
								alEqual(xaBeLeafUbOpTyStr(a1, valtbl), "f64"))
						} else if alEqual(op, "l.fsqrt") {
							return (alEqual(dty, "f64") &&
								(nargs == 1) &&
								alEq(xaBeLeafUbOpKind(a0, vt), alSym("f64")) &&
								alEqual(xaBeLeafUbOpTyStr(a0, valtbl), "f64"))
						} else if alEqual(op, "l.fcmp") {
							rem := func() any { if (pairp(args) && alEq(xaAirVOpTag(a0), alSym("imm-sym"))) { return alTail(args) }; return args }()
							return (alEqual(dty, "b1") &&
								(xaListLen(rem) == 2) &&
								alEq(xaBeLeafUbOpKind(nth(0, rem), vt), alSym("f64")) &&
								alEq(xaBeLeafUbOpKind(nth(1, rem), vt), alSym("f64")) &&
								alEqual(xaBeLeafUbOpTyStr(nth(0, rem), valtbl), "f64") &&
								alEqual(xaBeLeafUbOpTyStr(nth(1, rem), valtbl), "f64"))
						} else if alEqual(op, "l.cvt.f64.i64") {
							return (alEqual(dty, "f64") &&
								(nargs == 1) &&
								alEq(xaBeLeafUbOpKind(a0, vt), alSym("non-f64")) &&
								alEqual(xaBeLeafUbOpTyStr(a0, valtbl), "i64"))
						} else if alEqual(op, "l.bitcast") {
							return alAnd(
								(alEqual(dty, "f64") || alEqual(dty, "i64")),
								func() any {
									return alAnd(
										(nargs == 2),
										func() any {
											return alAnd(
												xaBeLeafOpTyP(a0, dty),
												func() any {
													return func() any {
														k1 := xaBeLeafUbOpKind(a1, vt)
														t1 := xaBeLeafUbOpTyStr(a1, valtbl)
														return ((alEq(k1, alSym("f64")) || alEq(k1, alSym("non-f64"))) &&
															(alEqual(t1, "f64") || alEqual(t1, "i64")))
													}()
												},
											)
										},
									)
								},
							)
						} else if alTruthy(xaBeX64LeafInP(op, []any{"l.zext", "l.sext", "l.trunc"})) {
							hasTy := (pairp(args) && alEq(xaAirVOpTag(a0), alSym("imm-type")))
							src := func() any { if alTruthy(hasTy) { return a1 }; return a0 }()
							st := xaBeLeafUbOpTyStr(src, valtbl)
							return alAnd(
								xaAirVRawIntTypeP(dty),
								func() any {
									return alAnd(
										func() any { if alTruthy(hasTy) { return alAnd((nargs == 2), func() any { return xaBeLeafOpTyP(a0, dty) }) }; return (nargs == 1) }(),
										func() any {
											return alAnd(
												alEq(xaBeLeafUbOpKind(src, vt), alSym("non-f64")),
												func() any {
													return alOr(xaAirVRawIntTypeP(st), func() any { return (alEqual(op, "l.zext") && alEqual(st, "b1")) })
												},
											)
										},
									)
								},
							)
						} else if alTruthy(xaBeX64LeafInP(
							op,
							[]any{"l.eq", "l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge"},
						)) {
							return alAnd(
								alEqual(dty, "b1"),
								func() any {
									return alAnd((nargs == 2), func() any { return xaBeLeafUbAllRawIntP(args, vt, valtbl, true) })
								},
							)
						} else {
							return alAnd(
								xaAirVRawIntTypeP(dty),
								func() any {
									return alAnd((nargs >= 1), func() any { return xaBeLeafUbAllRawIntP(args, vt, valtbl, nil) })
								},
							)
						}
					}()
				},
			)
		},
	)
}

// Verify all instructions `i..n-1` of one rewritten leaf block, also collecting fixnum rules onto `rules`.
func xaBeLeafUbVInsts(insts any, i any, n any, vt any, valtbl any, rules any) any {
	if (i >= n) {
		return rules
	} else {
		ins := xaAirVInstAt(insts, i)
		dsts := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		if (!(alTruthy(xaBeLeafUbVInstP(ins, vt, valtbl)))) {
			return alSym("fail")
		} else {
			return xaBeLeafUbVInsts(
				insts,
				alWrap((i + 1)),
				n,
				vt,
				valtbl,
				xaBeX64LeafInstRule(alStr(xaAirInstOp(ins)), xaAirInstArgs(ins), d0, rules),
			)
		}
	}
}

// Independently verify every block, instruction, terminator, and edge of rewritten `lfn` against `vt`/`bpt`/`bpty`.
func xaBeLeafUbVerifyBlks(blks any, b any, nb any, entry any, vt any, bpt any, bpty any, valtbl any, retAirTy any, rules any, edges any, rets any, bpm any, pns any) any {
	if (b >= nb) {
		return []any{rules, edges, rets, bpm, pns}
	} else {
		blk := xaAirVBlkAt(blks, b)
		bps := func() any { if (b == 0) { return nil }; return xaAirBlkParams(blk) }()
		bnames := xaBeX64LeafNames(bps, nil)
		bpm1 := func() any { if (b == 0) { return bpm }; return alPut(bpm, xaAirBlkName(blk), bnames) }()
		pns1 := xaRevPrepend(bnames, pns)
		insts := xaAirBlkInsts(blk)
		r1 := xaBeLeafUbVInsts(insts, 0, xaAirVNinsts(insts), vt, valtbl, rules)
		tm := xaAirBlkTerm(blk)
		top := alStr(xaAirTermOp(tm))
		ta := xaAirTermArgs(tm)
		retK := func() any { if alEqual(retAirTy, "f64") { return alSym("f64") }; return alSym("non-f64") }()
		if alEq(r1, alSym("fail")) {
			return alSym("fail")
		} else if (alEqual(top, "ret") &&
			(xaListLen(ta) == 1) &&
			(alTruthy(xaBeLeafOpVarP(alHead(ta))) ||
				(alEqual(retAirTy, "f64") && pairp(alHead(ta)) && alEq(alHead(alHead(ta)), alSym("imm-f")))) &&
			alEq(xaBeLeafUbOpKind(alHead(ta), vt), retK) &&
			alEqual(xaBeLeafUbOpTyStr(alHead(ta), valtbl), retAirTy)) {
			return xaBeLeafUbVerifyBlks(
				blks,
				alWrap((b + 1)),
				nb,
				entry,
				vt,
				bpt,
				bpty,
				valtbl,
				retAirTy,
				r1,
				edges,
				alCons(alHead(ta), rets),
				bpm1,
				pns1,
			)
		} else if (alEqual(top, "jump") &&
			(xaListLen(ta) == 1) &&
			alTruthy(xaBeLeafUbEdgeOkP(alHead(ta), entry, bpt, bpty, vt, valtbl))) {
			return xaBeLeafUbVerifyBlks(
				blks,
				alWrap((b + 1)),
				nb,
				entry,
				vt,
				bpt,
				bpty,
				valtbl,
				retAirTy,
				r1,
				alCons(alCons(nth(1, alHead(ta)), nth(2, alHead(ta))), edges),
				rets,
				bpm1,
				pns1,
			)
		} else if (alEqual(top, "br") &&
			(xaListLen(ta) == 3) &&
			alEq(xaBeLeafUbOpKind(alHead(ta), vt), alSym("non-f64")) &&
			alEqual(xaBeLeafUbOpTyStr(alHead(ta), valtbl), "b1") &&
			alTruthy(xaBeLeafUbEdgeOkP(nth(1, ta), entry, bpt, bpty, vt, valtbl)) &&
			alTruthy(xaBeLeafUbEdgeOkP(nth(2, ta), entry, bpt, bpty, vt, valtbl))) {
			return xaBeLeafUbVerifyBlks(
				blks,
				alWrap((b + 1)),
				nb,
				entry,
				vt,
				bpt,
				bpty,
				valtbl,
				retAirTy,
				r1,
				alCons(alCons(nth(1, nth(1, ta)), nth(2, nth(1, ta))), alCons(alCons(nth(1, nth(2, ta)), nth(2, nth(2, ta))), edges)),
				rets,
				bpm1,
				pns1,
			)
		} else {
			return alSym("fail")
		}
	}
}

// Independently verify rewritten leaf AIR-L function `lfn` against FFI `params` and `ret-ty` (fail-closed on any type mismatch).
func xaBeLeafUbVerifyFn(lfn any, params any, retTy any, retAirTy any) any {
	blks := xaAirFnBlocks(lfn)
	nb := xaAirVNblks(blks)
	valtbl := xaAirFnValtbl(lfn)
	fps := xaAirFnParams(lfn)
	b0 := func() any { if (nb > 0) { return xaAirVBlkAt(blks, 0) }; return nil }()
	vtr := func() any {
		if ((b0 == nil) ||
			(!(alTruthy(xaBeLeafUbParamsMatchP(fps, xaAirBlkParams(b0))))) ||
			(!(alTruthy(xaBeLeafUbParamsFfiOkP(fps, params))))) {
			return alSym("fail")
		} else {
			return xaBeLeafUbBuildVt(blks, 0, nb, xaAirBlkName(b0), map[any]any{}, map[any]any{}, map[any]any{})
		}
	}()
	vr := func() any {
		if alEq(vtr, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafUbVerifyBlks(
				blks,
				0,
				nb,
				xaAirBlkName(b0),
				nth(0, vtr),
				nth(1, vtr),
				nth(2, vtr),
				valtbl,
				retAirTy,
				xaBeX64LeafParamRules(fps, params, nil),
				nil,
				nil,
				map[any]any{},
				nil,
			)
		}
	}()
	if (alEq(vr, alSym("fail")) || (nth(2, vr) == nil)) {
		return nil
	} else {
		srcs := xaBeX64LeafEdgeSrcs(nth(1, vr), nth(3, vr), map[any]any{})
		if alEq(srcs, alSym("fail")) {
			return nil
		} else if (alEqual(retTy, "i64") || alEqual(retTy, "int")) {
			rules := xaBeX64LeafBparamRules(nth(4, vr), srcs, nth(0, vr))
			fm := xaBeX64LeafFmFix(rules, xaBeX64LeafFmInit(rules, map[any]any{}), alWrap((xaListLen(rules) + 1)))
			return alAnd((!(alEq(fm, alSym("fail")))), func() any { return xaBeX64LeafAllFixP(nth(2, vr), fm) })
		} else {
			return true
		}
	}
}

// Check whether `ret` values across reachable blocks `vis` are all unboxed `f64` (for `void` returning `f64`).
func xaBeLeafUbRetsF64P(blks any, b any, nb any, vis any, fv any) any {
	if (b >= nb) {
		return true
	} else if (!(alHas(vis, b))) {
		return xaBeLeafUbRetsF64P(blks, alWrap((b + 1)), nb, vis, fv)
	} else {
		tm := xaAirBlkTerm(xaAirVBlkAt(blks, b))
		if alEqual(alStr(xaAirTermOp(tm)), "ret") {
			a0 := alHead(xaAirTermArgs(tm))
			return alAnd(
				xaBeLeafOpVarP(a0),
				func() any {
					return alAnd(
						alHas(fv, nth(1, a0)),
						func() any {
							return xaBeLeafUbRetsF64P(blks, alWrap((b + 1)), nb, vis, fv)
						},
					)
				},
			)
		} else {
			return xaBeLeafUbRetsF64P(blks, alWrap((b + 1)), nb, vis, fv)
		}
	}
}

// Unbox an `export-c` AIR-L function `fn` with scalar `f64`/int/bool FFI signature `(params, ret-ty)` into a pure
// register-only AIR-L leaf function (unboxed `f64` params/returns, dead entry guards folded, `f64` boxes eliminated),
// returning the rebuilt verified AIR-L function or `nil` when any proof obligation fails.
func xaBeLeafUnboxAir(fn any, params any, retTy any) any {
	fps := xaAirFnParams(fn)
	rets := xaAirFnRets(fn)
	blks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blks)
	b0 := func() any { if (nb > 0) { return xaAirVBlkAt(blks, 0) }; return nil }()
	defs0 := xaBeX64LeafAddDefs(fps, map[any]any{})
	ssa := func() any {
		if ((b0 == nil) ||
			alEq(defs0, alSym("fail")) ||
			(!alTruthy(xaBeX64LeafAllValP(fps))) ||
			(!(pairp(rets) && (alTail(rets) == nil) && alTruthy(xaAirVTypeIsP(alHead(rets), "val")))) ||
			(!(xaListLen(fps) == xaListLen(params))) ||
			(!(alEqual(xaBeX64LeafNames(xaAirBlkParams(b0), nil), xaBeX64LeafNames(fps, nil))))) {
			return alSym("fail")
		} else {
			return xaBeLeafUbChkSsa(blks, 0, nb, xaAirBlkName(b0), defs0, map[any]any{})
		}
	}()
	if alEq(ssa, alSym("fail")) {
		return nil
	} else {
		sd := xaBeLeafUbSeed(fps, params, map[any]any{}, map[any]any{}, map[any]any{})
		st0 := []any{
			nth(0, sd),
			nth(1, sd),
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
		}
		sc := xaBeLeafUbScanBlks(
			blks,
			alTail(ssa),
			xaAirBlkName(b0),
			[]any{0},
			map[any]any{},
			map[any]any{},
			st0,
		)
		if alEq(sc, alSym("fail")) {
			return nil
		} else {
			vis := nth(0, sc)
			folded := nth(1, sc)
			st1 := nth(2, sc)
			al := alAt(st1, 9)
			bp := func() any { if alTruthy(xaBeLeafUbAllocsOkP(mapKeys(al), al)) { return xaBeLeafUbBparams(blks, nb, vis, folded, alAt(st1, 0)) }; return alSym("fail") }()
			if alEq(bp, alSym("fail")) {
				return nil
			} else {
				fv := alHead(bp)
				fbp := alTail(bp)
				er := xaBeLeafUbEdges(blks, 0, nb, vis, folded, nil, map[any]any{}, nil)
				retF64P := alOr(
					alEqual(retTy, "f64"),
					func() any {
						return alAnd(alEqual(retTy, "void"), func() any { return xaBeLeafUbRetsF64P(blks, 0, nb, vis, fv) })
					},
				)
				retAirTy := func() any { if alTruthy(retF64P) { return "f64" }; return "val" }()
				nfps := xaBeLeafUbRwParams(fps, nth(2, sd), nil)
				nblks := xaBeLeafUbRwBlks(
					blks,
					0,
					nb,
					vis,
					folded,
					nth(1, er),
					nth(2, sd),
					fbp,
					fv,
					alAt(st1, 6),
					alAt(st1, 7),
					alAt(st1, 10),
					al,
					retF64P,
					nil,
				)
				fn0 := xaAirMkFn(xaAirFnName(fn), nfps, []any{retAirTy}, 0, 0, nblks, nil, nil, nil, []any{"noguard"})
				lfn := xaAirOptRebuildFn(fn0, nblks)
				if alTruthy(xaBeLeafUbVerifyFn(lfn, params, retTy, retAirTy)) {
					return lfn
				} else {
					return nil
				}
			}
		}
	}
}

// SysV x86-64 volatile-only RA target for compiling register-only leaf clones (zero callee-saved registers).
func xaBeX64LeafRaTgtSysv() any {
	return xaAirRaMkTarget(
		"x86-64",
		nil,
		nil,
		[]any{"rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10"},
		[]any{
			"xmm0",
			"xmm1",
			"xmm2",
			"xmm3",
			"xmm4",
			"xmm5",
			"xmm6",
			"xmm7",
			"xmm8",
			"xmm9",
			"xmm10",
			"xmm11",
			"xmm12",
			"xmm13",
			"xmm14",
		},
		nil,
		[]any{"rbx", "rbp", "rsp", "r12", "r13", "r14", "r15"},
		[]any{"r11", "xmm15"},
		8,
		[]any{"rdi", "rsi", "rdx", "rcx", "r8", "r9"},
		[]any{"rax", "rdx", "rcx", "r8"},
	)
}

// Win64 x86-64 volatile-only RA target for compiling register-only leaf clones (zero rdi/rsi/rbx/rbp/r12..r15/xmm6..15).
func xaBeX64LeafRaTgtWin64() any {
	return xaAirRaMkTarget(
		"x86-64",
		nil,
		nil,
		[]any{"rax", "rcx", "rdx", "r8", "r9", "r10"},
		[]any{"xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"},
		nil,
		[]any{"rbx", "rbp", "rsp", "rsi", "rdi", "r12", "r13", "r14", "r15"},
		[]any{"r11"},
		8,
		[]any{"rcx", "rdx", "r8", "r9"},
		[]any{"rax", "rdx", "rcx", "r8"},
	)
}

// Check an x86-64 export-c signature against target ABI limits: Win64 <= 4 positional args, SysV <= 6 GPR + <= 8 XMM.
func xaBeX64LeafSigOkTdP(params any, retTy any, win64P any, gi any, fi any) any {
	if (params == nil) {
		return xaBeX64LeafInP(retTy, []any{"i64", "int", "bool", "void", "f64"})
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		if alEqual(fty, "f64") {
			if alTruthy(func() any { if alTruthy(win64P) { return (alWrap((gi + fi)) < 4) }; return (fi < 8) }()) {
				return xaBeX64LeafSigOkTdP(alTail(params), retTy, win64P, gi, alWrap((fi + 1)))
			} else {
				return nil
			}
		} else if (alTruthy(xaBeX64LeafIntFtyP(fty)) || alEqual(fty, "bool")) {
			if alTruthy(func() any { if alTruthy(win64P) { return (alWrap((gi + fi)) < 4) }; return (gi < 6) }()) {
				return xaBeX64LeafSigOkTdP(alTail(params), retTy, win64P, alWrap((gi + 1)), fi)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Return the argument GPRs holding tagged fixnums after leaf-entry packing and tagging (skipping `f64` params).
func xaBeX64LeafFixRegsTd(params any, regs any, gi any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		if alEqual(fty, "f64") {
			return xaBeX64LeafFixRegsTd(alTail(params), regs, gi, acc)
		} else if alTruthy(xaBeX64LeafIntFtyP(fty)) {
			return xaBeX64LeafFixRegsTd(alTail(params), regs, alWrap((gi + 1)), alCons(nth(gi, regs), acc))
		} else {
			return xaBeX64LeafFixRegsTd(alTail(params), regs, alWrap((gi + 1)), acc)
		}
	}
}

// Count `i64`/`int` parameters in `params` for 61-bit range-check bias amortization.
func xaBeX64LeafCntI64(params any, n any) any {
	if (params == nil) {
		return n
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		return xaBeX64LeafCntI64(
			alTail(params),
			func() any { if (alEqual(fty, "i64") || alEqual(fty, "int")) { return alWrap((n + 1)) }; return n }(),
		)
	}
}

// Range-check integer/pointer arguments into `r11` without modifying any C argument GPR or XMM register.
// On Win64, slot `pos` is in `(rcx rdx r8 r9)`; on SysV, integer slot `gi` is in `(rdi rsi rdx rcx r8 r9)`.
func xaBeX64LeafChkLoopTd(params any, pos any, gi any, win64P any, useBias any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		if alEqual(fty, "f64") {
			return xaBeX64LeafChkLoopTd(alTail(params), alWrap((pos + 1)), gi, win64P, useBias, acc)
		} else {
			reg := func() any { if alTruthy(win64P) { return nth(pos, []any{1, 2, 8, 9}) }; return nth(gi, []any{7, 6, 2, 1, 8, 9}) }()
			if (alTruthy(useBias) && (alEqual(fty, "i64") || alEqual(fty, "int"))) {
				__th_1 := acc
				__th_2 := alCons([]any{148, 0, reg, 10, 0, 0}, __th_1)
				__th_3 := alCons([]any{35, 0, 61}, __th_2)
				__th_4 := alCons([]any{25, 11, 0}, __th_3)
				return xaBeX64LeafChkLoopTd(
					alTail(params),
					alWrap((pos + 1)),
					alWrap((gi + 1)),
					win64P,
					useBias,
					__th_4,
				)
			} else if (alEqual(fty, "i64") || alEqual(fty, "int")) {
				__th_1 := acc
				__th_2 := alCons([]any{1, 0, reg}, __th_1)
				__th_3 := alCons([]any{34, 0, 3}, __th_2)
				__th_4 := alCons([]any{36, 0, 3}, __th_3)
				__th_5 := alCons([]any{27, 0, reg}, __th_4)
				__th_6 := alCons([]any{25, 11, 0}, __th_5)
				return xaBeX64LeafChkLoopTd(
					alTail(params),
					alWrap((pos + 1)),
					alWrap((gi + 1)),
					win64P,
					useBias,
					__th_6,
				)
			} else if (alEqual(fty, "u64") || alEqual(fty, "c-ptr")) {
				__th_1 := acc
				__th_2 := alCons([]any{1, 0, reg}, __th_1)
				__th_3 := alCons([]any{35, 0, 60}, __th_2)
				__th_4 := alCons([]any{25, 11, 0}, __th_3)
				return xaBeX64LeafChkLoopTd(
					alTail(params),
					alWrap((pos + 1)),
					alWrap((gi + 1)),
					win64P,
					useBias,
					__th_4,
				)
			} else {
				return xaBeX64LeafChkLoopTd(alTail(params), alWrap((pos + 1)), alWrap((gi + 1)), win64P, useBias, acc)
			}
		}
	}
}

// Count total non-f64 (GPR) parameters in `params`.
// local
func xaBeX64LeafCntGpr(params any, n any) any {
	if (params == nil) {
		return n
	} else {
		return xaBeX64LeafCntGpr(
			alTail(params),
			func() any { if alEqual(xaBeX64ParamFty(alHead(params)), "f64") { return n }; return alWrap((n + 1)) }(),
		)
	}
}

// Fast SysV path for 2..5 GPR params with >=2 `i64`/`int` args: accumulate `(arg + 2^60)` via OR into `rax`
// (using unused volatile `r9`) and perform ONE `shr rax, 61; or r11, rax` instead of N serial shifts.
// local
func xaBeX64LeafChkI64OrLoop(params any, gi any, seenI64 any, acc any) any {
	if (params == nil) {
		if alTruthy(seenI64) {
			return alCons([]any{25, 11, 0}, alCons([]any{35, 0, 61}, acc))
		} else {
			return acc
		}
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		if alEqual(fty, "f64") {
			return xaBeX64LeafChkI64OrLoop(alTail(params), gi, seenI64, acc)
		} else {
			reg := nth(gi, []any{7, 6, 2, 1, 8, 9})
			if (alEqual(fty, "i64") || alEqual(fty, "int")) {
				a1 := func() any { if alTruthy(seenI64) { return alCons([]any{25, 0, 9}, alCons([]any{148, 9, reg, 10, 0, 0}, acc)) }; return alCons([]any{148, 0, reg, 10, 0, 0}, acc) }()
				return xaBeX64LeafChkI64OrLoop(alTail(params), alWrap((gi + 1)), true, a1)
			} else if (alEqual(fty, "u64") || alEqual(fty, "c-ptr")) {
				a1 := alCons([]any{25, 11, 9}, alCons([]any{35, 9, 60}, alCons([]any{1, 9, reg}, acc)))
				return xaBeX64LeafChkI64OrLoop(alTail(params), alWrap((gi + 1)), seenI64, a1)
			} else {
				return xaBeX64LeafChkI64OrLoop(alTail(params), alWrap((gi + 1)), seenI64, acc)
			}
		}
	}
}

// Emit target-aware 61-bit range checks for all integer/pointer params onto reversed accumulator `acc`.
func xaBeX64LeafChkArgsTd(params any, win64P any, acc any) any {
	ni64 := xaBeX64LeafCntI64(params, 0)
	useBias := (ni64 >= 2)
	a0 := func() any { if alTruthy(useBias) { return alCons([]any{4, 10, 1152921504606846976}, acc) }; return acc }()
	if (alTruthy(useBias) && (!alTruthy(win64P)) && (xaBeX64LeafCntGpr(params, 0) <= 5)) {
		return xaBeX64LeafChkI64OrLoop(params, 0, nil, a0)
	} else {
		return xaBeX64LeafChkLoopTd(params, 0, 0, win64P, useBias, a0)
	}
}

// Pack Win64 positional arguments (`pos -> gi` for GPRs, `pos -> fi` for XMMs; always `gi <= pos` and `fi <= pos` so
// ascending order is cycle-free) and tag integer/bool scalars in place for both SysV and Win64 leaf entries.
func xaBeX64LeafTagArgsTd(params any, pos any, gi any, fi any, win64P any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		if alEqual(fty, "f64") {
			a1 := func() any { if (alTruthy(win64P) && (!(fi == pos))) { return alCons([]any{94, fi, pos}, acc) }; return acc }()
			return xaBeX64LeafTagArgsTd(alTail(params), alWrap((pos + 1)), gi, alWrap((fi + 1)), win64P, a1)
		} else {
			src := func() any { if alTruthy(win64P) { return nth(pos, []any{1, 2, 8, 9}) }; return nth(gi, []any{7, 6, 2, 1, 8, 9}) }()
			reg := func() any { if alTruthy(win64P) { return nth(gi, []any{1, 2, 8, 9}) }; return src }()
			a0 := func() any { if (!(reg == src)) { return alCons([]any{1, reg, src}, acc) }; return acc }()
			a1 := func() any {
				if (alEqual(fty, "i64") || alEqual(fty, "int") || alEqual(fty, "u64") || alEqual(fty, "c-ptr")) {
					return alCons([]any{34, reg, 3}, a0)
				} else if alEqual(fty, "i32") {
					return alCons([]any{34, reg, 3}, alCons([]any{145, 32, reg, reg}, a0))
				} else if alEqual(fty, "u32") {
					return alCons([]any{34, reg, 3}, alCons([]any{56, reg, reg}, a0))
				} else if alEqual(fty, "bool") {
					__th_1 := a0
					__th_2 := alCons([]any{141, reg}, __th_1)
					__th_3 := alCons([]any{28, reg, reg}, __th_2)
					__th_4 := alCons([]any{4, 11, 7}, __th_3)
					__th_5 := alCons([]any{16, 10, "rt_val_t"}, __th_4)
					__th_6 := alCons([]any{76, "ne", 11, 10}, __th_5)
					return alCons([]any{1, reg, 11}, __th_6)
				} else {
					panic(alCat("xa-be-x64-leaf-tag-args-td: unsupported type: ", fty))
				}
			}()
			return xaBeX64LeafTagArgsTd(alTail(params), alWrap((pos + 1)), alWrap((gi + 1)), fi, win64P, a1)
		}
	}
}

// Emit a target-aware x86-64 `--lib` leaf-entry trampoline (Linux SysV, Android `tc-r15`, or Win64 COFF).
// On Win64, the slow trampoline begins at non-dot local label `xa_lf_slow_<c-sym>` so `xa-obj-x64-collect-unwind`
// emits exact `.pdata`/`.xdata` SEH unwind info for the framed slow path while `c-sym` remains a frameless leaf.
// The SysV v2 slow arm (`gs:` or `tc-r15`) already clears ffi-last-err with balanced rt_lib_err_active accounting.
func xaBeX64LeafEmitTrampTd(cSym any, alienFn any, params any, retTy any, onErr any, clone any, td any) any {
	win64P := alAnd((!(td == nil)), func() any { return xaTgtWin64AbiP(td) })
	tcR15P := alAnd((!(td == nil)), func() any { return xaTgtTcR15P(td) })
	lSlow := alCat(func() any { if alTruthy(win64P) { return "xa_lf_slow_" }; return ".Ltramp_slow_" }(), cSym)
	slow0 := func() any { if alTruthy(win64P) { return xaBeX64EmitExportCTrampWin64Err(cSym, alienFn, params, retTy, onErr) }; return xaBeX64EmitExportCTrampSysvV2Err(cSym, alienFn, params, retTy, tcR15P, onErr) }()
	g0 := func() any {
		__th_1 := []any{[]any{0, cSym}}
		__th_2 := alCons([]any{16, 11, "rt_lib_init_state"}, __th_1)
		__th_3 := alCons([]any{33, 11, 1}, __th_2)
		__th_4 := alCons([]any{16, 10, "rt_lib_err_active"}, __th_3)
		__th_5 := alCons([]any{25, 11, 10}, __th_4)
		__th_6 := alCons([]any{16, 10, "rt_lib_init_errbuf"}, __th_5)
		__th_7 := alCons([]any{31, 10, 255}, __th_6)
		return alCons([]any{25, 11, 10}, __th_7)
	}()
	g1 := alCons([]any{5, "ne", lSlow}, xaBeX64LeafChkArgsTd(params, win64P, g0))
	g2 := xaBeX64LeafTagArgsTd(params, 0, 0, 0, win64P, g1)
	if alEqual(alHead(slow0), []any{0, cSym}) {
		return xaRevPrepend(g2, xaAppendFast(clone, alCons([]any{0, lSlow}, alTail(slow0))))
	} else {
		panic(alCat("xa-be-x64-leaf-emit-tramp-td: general trampoline must start at its C symbol: ", cSym))
	}
}

// True when x86-64 MIR instruction `ins` unconditionally defines GPR `r` without reading `r` first.
func xaBeX64LeafPureDefP(ins any, r any) any {
	op := alHead(ins)
	if alEqual(op, 145) {
		return (alEqual(nth(2, ins), r) && (!(alEqual(nth(3, ins), r))))
	} else if (!(alEqual(nth(1, ins), r))) {
		return nil
	} else if alTruthy(xaBeX64LeafInP(op, []any{4, 16, 80})) {
		return true
	} else if alTruthy(xaBeX64LeafInP(op, []any{1, 14, 56, 77})) {
		return (!(alEqual(nth(2, ins), r)))
	} else if alEqual(op, 148) {
		return ((!(alEqual(nth(2, ins), r))) && (!(alEqual(nth(3, ins), r))))
	} else if alTruthy(xaBeX64LeafInP(op, []any{27, 163})) {
		return alEqual(nth(2, ins), r)
	} else {
		return nil
	}
}

// Tail-recursive worklist walk proving GPR `r` is never read before being defined on any path in `wl`.
func xaBeX64LeafR11DeadWl(wl any, r any, tails any, seen any) any {
	if (wl == nil) {
		return true
	} else {
		xs := alHead(wl)
		rest := alTail(wl)
		if (xs == nil) {
			return xaBeX64LeafR11DeadWl(rest, r, tails, seen)
		} else if (!pairp(alHead(xs))) {
			return nil
		} else if alEqual(alHead(alHead(xs)), 21) {
			return xaBeX64LeafR11DeadWl(rest, r, tails, seen)
		} else if alEqual(alHead(alHead(xs)), 0) {
			l := nth(1, alHead(xs))
			if alHas(seen, l) {
				return xaBeX64LeafR11DeadWl(rest, r, tails, seen)
			} else {
				return xaBeX64LeafR11DeadWl(alCons(alTail(xs), rest), r, tails, alPut(seen, l, true))
			}
		} else if alEqual(alHead(alHead(xs)), 7) {
			tgt := nth(1, alHead(xs))
			if alHas(seen, tgt) {
				return xaBeX64LeafR11DeadWl(rest, r, tails, seen)
			} else if alHas(tails, tgt) {
				return xaBeX64LeafR11DeadWl(alCons(alGet(tails, tgt), rest), r, tails, alPut(seen, tgt, true))
			} else {
				return nil
			}
		} else if alEqual(alHead(alHead(xs)), 5) {
			tgt := nth(2, alHead(xs))
			if alHas(seen, tgt) {
				return xaBeX64LeafR11DeadWl(alCons(alTail(xs), rest), r, tails, seen)
			} else if alHas(tails, tgt) {
				return xaBeX64LeafR11DeadWl(
					alCons(alTail(xs), alCons(alGet(tails, tgt), rest)),
					r,
					tails,
					alPut(seen, tgt, true),
				)
			} else {
				return nil
			}
		} else if alTruthy(xaBeX64LeafPureDefP(alHead(xs), r)) {
			return xaBeX64LeafR11DeadWl(rest, r, tails, seen)
		} else if alTruthy(xaBeX64LeafReadsRegP(alHead(xs), r)) {
			return nil
		} else {
			return xaBeX64LeafR11DeadWl(alCons(alTail(xs), rest), r, tails, seen)
		}
	}
}

// Prove GPR `r` (specifically `r11` after a dropped entry stack guard) is never read before being defined on any path.
func xaBeX64LeafR11DeadP(xs any, r any, tails any, seen any) any {
	return xaBeX64LeafR11DeadWl([]any{xs}, r, tails, seen)
}

// Compile an unboxed, untagged, or Win64-volatile AIR-L leaf candidate `lfn` into x86-64 MIR and verify/clone it; nil on reject.
// When `untag-p` is true, parameter registers hold raw untagged `i64` values, so `fixr` MUST be `nil` (never strip user `test r, 7`).
func xaBeX64LeafCompileCloneOpts(lfn any, flbl any, cSym any, params any, retTy any, win64P any, td any, untagP any) any {
	raTgt := func() any { if alTruthy(win64P) { return xaBeX64LeafRaTgtWin64() }; return xaBeX64LeafRaTgtSysv() }()
	fm := alPut(map[any]any{}, xaAirFnName(lfn), []any{flbl, ""})
	cr := xaBeX64CompileFnRaSvTdNhr(
		lfn,
		fm,
		map[any]any{},
		xaCmodNew(),
		nil,
		true,
		raTgt,
		map[any]any{},
		td,
		nil,
		nil,
	)
	if alTruthy(xaAirErrP(cr)) {
		return nil
	} else {
		pl := alTail(cr)
		ir := nth(0, pl)
		cmOut := nth(1, pl)
		if (!(xaCmodXcmdata(cmOut) == nil)) {
			return nil
		} else {
			return xaBeX64LeafCloneIrOpts(
				ir,
				flbl,
				alCat(".Lleaf_", cSym),
				alCat(".Llf_", alCat(cSym, "_")),
				func() any {
					if alTruthy(untagP) {
						return nil
					} else {
						return xaBeX64LeafFixRegsTd(
							params,
							func() any { if alTruthy(win64P) { return []any{1, 2, 8, 9} }; return []any{7, 6, 2, 1, 8, 9} }(),
							0,
							nil,
						)
					}
				}(),
				retTy,
				win64P,
			)
		}
	}
}

// Compile an unboxed or Win64-volatile AIR-L leaf candidate `lfn` into x86-64 MIR and verify/clone it; nil on reject.
func xaBeX64LeafCompileClone(lfn any, flbl any, cSym any, params any, retTy any, win64P any, td any) any {
	return xaBeX64LeafCompileCloneOpts(lfn, flbl, cSym, params, retTy, win64P, td, nil)
}

// AAPCS64 volatile-only RA target for compiling register-only `f64` leaf clones (zero x18..x30 or d8..d15).
func xaBeA64LeafRaTgt() any {
	return xaAirRaMkTarget(
		"aarch64",
		nil,
		nil,
		[]any{
			"x0",
			"x1",
			"x2",
			"x3",
			"x4",
			"x5",
			"x6",
			"x7",
			"x8",
			"x9",
			"x10",
			"x11",
			"x12",
			"x13",
			"x14",
			"x15",
		},
		[]any{
			"d0",
			"d1",
			"d2",
			"d3",
			"d4",
			"d5",
			"d6",
			"d7",
			"d16",
			"d17",
			"d18",
			"d19",
			"d20",
			"d21",
			"d22",
			"d23",
			"d24",
			"d25",
			"d26",
			"d27",
			"d28",
			"d29",
		},
		nil,
		[]any{
			"x18",
			"x19",
			"x20",
			"x21",
			"x22",
			"x23",
			"x24",
			"x25",
			"x26",
			"x27",
			"x28",
			"x29",
			"x30",
			"sp",
			"d8",
			"d9",
			"d10",
			"d11",
			"d12",
			"d13",
			"d14",
			"d15",
		},
		[]any{"x16", "x17"},
		16,
		[]any{"x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"},
		[]any{"x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"},
	)
}

// Compile an unboxed or untagged AArch64 AIR-L leaf candidate `lfn` and verify/clone it; returns nil on any rejection.
// When `untag-p` is true, parameter registers hold raw untagged `i64` values, so `fixr` MUST be `nil` (never strip user `tst xN, #7`).
func xaBeA64LeafCompileCloneOpts(lfn any, flbl any, cSym any, ps any, rt any, untagP any) any {
	fm := alPut(map[any]any{}, xaAirFnName(lfn), []any{flbl, ""})
	cr := xaBeA64CompileFnWithTgtSvNhr(
		lfn,
		fm,
		map[any]any{},
		xaCmodNew(),
		nil,
		true,
		xaBeA64LeafRaTgt(),
		map[any]any{},
		nil,
	)
	if alTruthy(xaAirErrP(cr)) {
		return nil
	} else {
		pl := alTail(cr)
		ir := nth(0, pl)
		cmOut := nth(1, pl)
		rc := xaBeLeafCountRegs(ps, 0, 0)
		if (!(xaCmodXcmdata(cmOut) == nil)) {
			return nil
		} else {
			return xaBeA64LeafCloneFp(
				ir,
				flbl,
				cSym,
				func() any { if alTruthy(untagP) { return nil }; return xaBeA64LeafFixRegs(ps, 0, nil) }(),
				alHead(rc),
				alTail(rc),
				rt,
			)
		}
	}
}

// Compile an unboxed AArch64 AIR-L leaf candidate `lfn` and verify/clone it; returns nil on any rejection.
func xaBeA64LeafCompileClone(lfn any, flbl any, cSym any, ps any, rt any) any {
	return xaBeA64LeafCompileCloneOpts(lfn, flbl, cSym, ps, rt, nil)
}

// True when every FFI parameter in `params` is a 61-bit range-checked `i64`/`int`.
// local
func xaBeLeafUtParamsI64P(params any) any {
	if (params == nil) {
		return true
	} else if alTruthy(func() any {
		fty := xaBeX64ParamFty(alHead(params))
		return (alEqual(fty, "i64") || alEqual(fty, "int"))
	}()) {
		return xaBeLeafUtParamsI64P(alTail(params))
	} else {
		return nil
	}
}

// Divide tagged multiple-of-8 integer constant `k` by 8 if `k` is a multiple of 8 and `k/8` fits in signed 60 bits.
// local
func xaBeLeafUtDiv8(k any) any {
	if (numberp(k) && (!f64p(k)) && (alMod(k, 8) == 0)) {
		q := alDiv(k, 8)
		if ((q >= -1152921504606846976) && (q <= 1152921504606846975)) {
			return q
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Peel linear single-pred entry fixnum guards from `bid`; returns `(list body-bid rev-alias-pairs)`.
func xaBeLeafUtPeel(bid any, blks any, blkidx any, ic any, seen any, left any, aliases any) any {
	if ((left <= 0) || alHas(seen, bid)) {
		return []any{bid, aliases}
	} else {
		g := xaAirOptLSlFixGuard(alVecRef(blks, bid), blks, blkidx)
		if (g == nil) {
			return []any{bid, aliases}
		} else {
			nid := nth(1, g)
			bi := nth(2, g)
			if ((nid == 0) || (!(alGet(ic, nid) == 1))) {
				return []any{bid, aliases}
			} else {
				dn := xaAirVDstName(alHead(xaAirInstDsts(bi)))
				return xaBeLeafUtPeel(
					nid,
					blks,
					blkidx,
					ic,
					alPut(seen, bid, true),
					alWrap((left - 1)),
					alCons(alCons(dn, nth(0, g)), aliases),
				)
			}
		}
	}
}

// Collect target block IDs from terminator `tm` onto `wl`.
// local
func xaBeLeafUtTermSuccs(tm any, blkidx any, wl any) any {
	if (tm == nil) {
		return wl
	} else {
		return xaBeLeafUtOpsSuccs(xaAirTermArgs(tm), blkidx, wl)
	}
}

// local
func xaBeLeafUtOpsSuccs(ops any, blkidx any, wl any) any {
	if (ops == nil) {
		return wl
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if alEq(tg, alSym("blk-ref")) {
			id := alGet(blkidx, nth(1, o))
			return xaBeLeafUtOpsSuccs(
				alTail(ops),
				blkidx,
				func() any { if (id == nil) { return wl }; return alCons(id, wl) }(),
			)
		} else if (alEq(tg, alSym("sw-arm")) && pairp(nth(2, o)) && alEq(alHead(nth(2, o)), alSym("blk-ref"))) {
			id := alGet(blkidx, nth(1, nth(2, o)))
			return xaBeLeafUtOpsSuccs(
				alTail(ops),
				blkidx,
				func() any { if (id == nil) { return wl }; return alCons(id, wl) }(),
			)
		} else {
			return xaBeLeafUtOpsSuccs(alTail(ops), blkidx, wl)
		}
	}
}

// BFS/DFS reachability from `body-bid`, returning `(cons reach-map order-fwd)`.
func xaBeLeafUtReach(wl any, blks any, blkidx any, seen any, ord any) any {
	if (wl == nil) {
		return alCons(seen, reverse(ord))
	} else {
		b := alHead(wl)
		rest := alTail(wl)
		if alHas(seen, b) {
			return xaBeLeafUtReach(rest, blks, blkidx, seen, ord)
		} else {
			tm := xaAirBlkTerm(alVecRef(blks, b))
			return xaBeLeafUtReach(
				xaBeLeafUtTermSuccs(tm, blkidx, rest),
				blks,
				blkidx,
				alPut(seen, b, true),
				alCons(b, ord),
			)
		}
	}
}

// True when no terminator operand in `ops` targets block name `bnm`.
// local
func xaBeLeafUtOpsNoTgtP(ops any, bnm any) any {
	if (ops == nil) {
		return true
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if (alEq(tg, alSym("blk-ref")) && alEqual(nth(1, o), bnm)) {
			return nil
		} else if (alEq(tg, alSym("sw-arm")) &&
			pairp(nth(2, o)) &&
			alEq(alHead(nth(2, o)), alSym("blk-ref")) &&
			alEqual(nth(1, nth(2, o)), bnm)) {
			return nil
		} else {
			return xaBeLeafUtOpsNoTgtP(alTail(ops), bnm)
		}
	}
}

// Verify reachable blocks have no non-entry block params, no `trap`/`switch` terminators, and no back-edges to `body-bid`.
func xaBeLeafUtCfgOkP(ord any, bodyBid any, blks any) any {
	if (ord == nil) {
		return true
	} else {
		b := alHead(ord)
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		bodyNm := xaAirBlkName(alVecRef(blks, bodyBid))
		if (((!(b == 0)) && (!(xaAirBlkParams(blk) == nil))) ||
			alEqual(top, "trap") ||
			alEqual(top, "switch") ||
			((!(tm == nil)) && (!(alTruthy(xaBeLeafUtOpsNoTgtP(xaAirTermArgs(tm), bodyNm)))))) {
			return nil
		} else {
			return xaBeLeafUtCfgOkP(alTail(ord), bodyBid, blks)
		}
	}
}

// Build per-var total use count map `uc` and single-dst def map `fdef` across reachable blocks `ord`.
// local
func xaBeLeafUtAddUc(ops any, uc any) any {
	if (ops == nil) {
		return uc
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if alEq(tg, alSym("var")) {
			vn := xaAirVOpArg1(o)
			c := alGet(uc, vn)
			return xaBeLeafUtAddUc(
				alTail(ops),
				alPut(uc, vn, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
			)
		} else if alEq(tg, alSym("blk-ref")) {
			return xaBeLeafUtAddUc(xaAppendFast(nth(2, o), alTail(ops)), uc)
		} else {
			return xaBeLeafUtAddUc(alTail(ops), uc)
		}
	}
}

// local
func xaBeLeafUtScanInsts(insts any, i any, n any, fdef any, uc any) any {
	if (i >= n) {
		return alCons(fdef, uc)
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		f1 := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return alPut(fdef, xaAirVDstName(alHead(ds)), ins) }; return fdef }()
		return xaBeLeafUtScanInsts(insts, alWrap((i + 1)), n, f1, xaBeLeafUtAddUc(xaAirInstArgs(ins), uc))
	}
}

// local
func xaBeLeafUtScanOrd(ord any, blks any, fdef any, uc any) any {
	if (ord == nil) {
		return alCons(fdef, uc)
	} else {
		blk := alVecRef(blks, alHead(ord))
		insts := xaAirBlkInsts(blk)
		r := xaBeLeafUtScanInsts(insts, 0, alLen(insts), fdef, uc)
		tm := xaAirBlkTerm(blk)
		uc1 := func() any { if (tm == nil) { return alTail(r) }; return xaBeLeafUtAddUc(xaAirTermArgs(tm), alTail(r)) }()
		return xaBeLeafUtScanOrd(alTail(ord), blks, alHead(r), uc1)
	}
}

// Resolve SSA alias through `l.val.bits`, `l.fix.word`, `h.refine`, `l.copy`, and peeled entry aliases.
// local
func xaBeLeafUtRoot(vn any, fdef any, pAl any, left any) any {
	if (left <= 0) {
		return vn
	} else {
		pa := alGet(pAl, vn)
		if (!(pa == nil)) {
			return pa
		} else {
			di := alGet(fdef, vn)
			if (di == nil) {
				return vn
			} else {
				op := alStr(xaAirInstOp(di))
				as := xaAirInstArgs(di)
				if ((alEqual(op, "l.val.bits") ||
						alEqual(op, "l.fix.word") ||
						alEqual(op, "h.refine") ||
						alEqual(op, "l.copy")) &&
					pairp(as) &&
					alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
					return xaBeLeafUtRoot(xaAirVOpArg1(alHead(as)), fdef, pAl, alWrap((left - 1)))
				} else {
					return vn
				}
			}
		}
	}
}

// Extract upper/lower bound on unscaled `x` when condition `cn` has truth value `want-t`:
// returns `(list root-x kind bound-val)` where `kind` is `'lo` (`x >= bound`) or `'hi` (`x <= bound`), or nil.
// local
func xaBeLeafUtCmpBound(cn any, wantT any, fdef any, pAl any) any {
	ci := alGet(fdef, cn)
	if (ci == nil) {
		return nil
	} else {
		op := alStr(xaAirInstOp(ci))
		as := xaAirInstArgs(ci)
		if (!((xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")))) {
			return nil
		} else {
			q := xaBeLeafUtDiv8(xaAirVOpArg1(nth(1, as)))
			rx := xaBeLeafUtRoot(xaAirVOpArg1(nth(0, as)), fdef, pAl, 12)
			if ((q == nil) || (q < -1000000000) || (q > 1000000000)) {
				return nil
			} else if ((alTruthy(wantT) && alEqual(op, "l.lt")) || ((!alTruthy(wantT)) && alEqual(op, "l.ge"))) {
				return []any{rx, alSym("hi"), (q - 1)}
			} else if ((alTruthy(wantT) && alEqual(op, "l.le")) || ((!alTruthy(wantT)) && alEqual(op, "l.gt"))) {
				return []any{rx, alSym("hi"), q}
			} else if ((alTruthy(wantT) && alEqual(op, "l.gt")) || ((!alTruthy(wantT)) && alEqual(op, "l.le"))) {
				return []any{rx, alSym("lo"), (q + 1)}
			} else if ((alTruthy(wantT) && alEqual(op, "l.ge")) || ((!alTruthy(wantT)) && alEqual(op, "l.lt"))) {
				return []any{rx, alSym("lo"), q}
			} else {
				return nil
			}
		}
	}
}

// Evaluate interval `[lo, hi]` for single-block pure linear DAG rooted at `root-v` with `rx in [xlo, xhi]`.
// Verifies every node has zero uses outside the DAG + `root-v` and stays in `[-10^15, 10^15]`. Returns node-map or nil.
// local
func xaBeLeafUtDagCollect(wl any, rx any, bdef any, fdef any, pAl any, seen any, ord any) any {
	if (wl == nil) {
		return alCons(seen, ord)
	} else {
		v := alHead(wl)
		rest := alTail(wl)
		if (alEqual(xaBeLeafUtRoot(v, fdef, pAl, 12), rx) || alHas(seen, v)) {
			return xaBeLeafUtDagCollect(rest, rx, bdef, fdef, pAl, seen, ord)
		} else {
			di := alGet(bdef, v)
			if (di == nil) {
				return nil
			} else {
				op := alStr(xaAirInstOp(di))
				as := xaAirInstArgs(di)
				if ((alEqual(op, "l.val.bits") ||
						alEqual(op, "l.fix.word") ||
						alEqual(op, "h.refine") ||
						alEqual(op, "l.copy")) &&
					pairp(as) &&
					alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
					return xaBeLeafUtDagCollect(
						alCons(xaAirVOpArg1(alHead(as)), rest),
						rx,
						bdef,
						fdef,
						pAl,
						alPut(seen, v, true),
						alCons(v, ord),
					)
				} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) && (xaListLen(as) == 2)) {
					w1 := func() any { if alEq(xaAirVOpTag(nth(0, as)), alSym("var")) { return alCons(xaAirVOpArg1(nth(0, as)), rest) }; return rest }()
					w2 := func() any { if alEq(xaAirVOpTag(nth(1, as)), alSym("var")) { return alCons(xaAirVOpArg1(nth(1, as)), w1) }; return w1 }()
					return xaBeLeafUtDagCollect(w2, rx, bdef, fdef, pAl, alPut(seen, v, true), alCons(v, ord))
				} else if ((alEqual(op, "l.shl") || alEqual(op, "l.sar") || alEqual(op, "l.and")) &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
					return xaBeLeafUtDagCollect(
						alCons(xaAirVOpArg1(nth(0, as)), rest),
						rx,
						bdef,
						fdef,
						pAl,
						alPut(seen, v, true),
						alCons(v, ord),
					)
				} else {
					return nil
				}
			}
		}
	}
}

// Count internal uses of nodes in `seen` across `ord` (plus 1 for `root-v`) and verify exact match with global `uc`.
// local
func xaBeLeafUtDagIuc(ord any, bdef any, seen any, iuc any) any {
	if (ord == nil) {
		return iuc
	} else {
		di := alGet(bdef, alHead(ord))
		return xaBeLeafUtDagIuc(alTail(ord), bdef, seen, xaBeLeafUtAddUc(xaAirInstArgs(di), iuc))
	}
}

// local
func xaBeLeafUtDagClosedP(ord any, uc any, iuc any) any {
	if (ord == nil) {
		return true
	} else {
		v := alHead(ord)
		if alEqual(alGet(uc, v), alGet(iuc, v)) {
			return xaBeLeafUtDagClosedP(alTail(ord), uc, iuc)
		} else {
			return nil
		}
	}
}

// Evaluate exact intervals `[lo, hi]` across `insts[i..n-1]` for DAG nodes in `seen` (order matches SSA def order!).
// local
func xaBeLeafUtIvOp(o any, rx any, xlo any, xhi any, ivm any, fdef any, pAl any) any {
	tg := xaAirVOpTag(o)
	if alEq(tg, alSym("imm-i")) {
		q := xaBeLeafUtDiv8(xaAirVOpArg1(o))
		if (q == nil) {
			return nil
		} else {
			return alCons(q, q)
		}
	} else if alEq(tg, alSym("var")) {
		vn := xaAirVOpArg1(o)
		if alEqual(xaBeLeafUtRoot(vn, fdef, pAl, 12), rx) {
			return alCons(xlo, xhi)
		} else {
			return alGet(ivm, vn)
		}
	} else {
		return nil
	}
}

// local
func xaBeLeafUtIvOk(lo any, hi any) any {
	return ((lo >= -1000000000000000) && (hi <= 1000000000000000))
}

// local
func xaBeLeafUtDagEval(insts any, i any, n any, seen any, rx any, xlo any, xhi any, fdef any, pAl any, ivm any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if ((dn == nil) || (!(alHas(seen, dn)))) {
			return xaBeLeafUtDagEval(insts, alWrap((i + 1)), n, seen, rx, xlo, xhi, fdef, pAl, ivm)
		} else {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			iv := func() any {
				if (alEqual(op, "l.val.bits") ||
					alEqual(op, "l.fix.word") ||
					alEqual(op, "h.refine") ||
					alEqual(op, "l.copy")) {
					return xaBeLeafUtIvOp(nth(0, as), rx, xlo, xhi, ivm, fdef, pAl)
				} else if alEqual(op, "l.add") {
					a := xaBeLeafUtIvOp(nth(0, as), rx, xlo, xhi, ivm, fdef, pAl)
					b := xaBeLeafUtIvOp(nth(1, as), rx, xlo, xhi, ivm, fdef, pAl)
					if ((a == nil) || (b == nil)) {
						return nil
					} else {
						return alCons((alHead(a) + alHead(b)), (alTail(a) + alTail(b)))
					}
				} else if alEqual(op, "l.sub") {
					a := xaBeLeafUtIvOp(nth(0, as), rx, xlo, xhi, ivm, fdef, pAl)
					b := xaBeLeafUtIvOp(nth(1, as), rx, xlo, xhi, ivm, fdef, pAl)
					if ((a == nil) || (b == nil)) {
						return nil
					} else {
						return alCons((alHead(a) - alTail(b)), (alTail(a) - alHead(b)))
					}
				} else if alEqual(op, "l.shl") {
					a := xaBeLeafUtIvOp(nth(0, as), rx, xlo, xhi, ivm, fdef, pAl)
					sh := xaAirVOpArg1(nth(1, as))
					if ((a == nil) || (sh < 1) || (sh > 16)) {
						return nil
					} else {
						lim := alShr(1000000000000000, sh)
						if ((alHead(a) >= (0 - lim)) && (alTail(a) <= lim)) {
							return alCons(alWrap(alShl(alHead(a), sh)), alWrap(alShl(alTail(a), sh)))
						} else {
							return nil
						}
					}
				} else if alEqual(op, "l.sar") {
					a := xaBeLeafUtIvOp(nth(0, as), rx, xlo, xhi, ivm, fdef, pAl)
					sh := xaAirVOpArg1(nth(1, as))
					if ((a == nil) || (sh < 1) || (sh > 16)) {
						return nil
					} else {
						d := alWrap(alShl(1, sh))
						return alCons((alDiv(alHead(a), d) - 1), (alDiv(alTail(a), d) + 1))
					}
				} else if (alEqual(op, "l.and") && alEqual(nth(1, as), []any{alSym("imm-i"), -8})) {
					sv := xaAirVOpArg1(nth(0, as))
					si := alGet(fdef, sv)
					if ((!(si == nil)) && alEqual(alStr(xaAirInstOp(si)), "l.sar")) {
						return alGet(ivm, sv)
					} else {
						return nil
					}
				} else {
					return nil
				}
			}()
			if ((!(iv == nil)) && alTruthy(xaBeLeafUtIvOk(alHead(iv), alTail(iv)))) {
				return xaBeLeafUtDagEval(insts, alWrap((i + 1)), n, seen, rx, xlo, xhi, fdef, pAl, alPut(ivm, dn, iv))
			} else {
				return nil
			}
		}
	}
}

// local
func xaBeLeafUtMarkSet(ks any, m any) any {
	if (ks == nil) {
		return m
	} else {
		return xaBeLeafUtMarkSet(alTail(ks), alPut(m, alHead(ks), true))
	}
}

// Rule 6a: scan `l.select` pairs in block `insts[i..n-1]` for window-clamped linear DAGs.
// local
func xaBeLeafUtTryClampArm(c2 any, wt2 any, s1Var any, insts any, n any, bdef any, fdef any, pAl any, uc any, aok any) any {
	s1 := alGet(bdef, s1Var)
	s1Op := func() any { if (s1 == nil) { return "" }; return alStr(xaAirInstOp(s1)) }()
	s1As := func() any { if (s1 == nil) { return nil }; return xaAirInstArgs(s1) }()
	if (!(alEqual(s1Op, "l.select") &&
		(xaListLen(s1As) == 3) &&
		alEqual(alGet(uc, s1Var), 1) &&
		alEq(xaAirVOpTag(nth(0, s1As)), alSym("var")))) {
		return aok
	} else {
		b2 := xaBeLeafUtCmpBound(c2, wt2, fdef, pAl)
		if (b2 == nil) {
			return aok
		} else {
			c1 := xaAirVOpArg1(nth(0, s1As))
			aok1 := xaBeLeafUtTryClampEv(b2, c1, nil, nth(2, s1As), insts, n, bdef, fdef, pAl, uc, aok)
			return xaBeLeafUtTryClampEv(b2, c1, true, nth(1, s1As), insts, n, bdef, fdef, pAl, uc, aok1)
		}
	}
}

// local
func xaBeLeafUtTryClampEv(b2 any, c1 any, wt1 any, evOp any, insts any, n any, bdef any, fdef any, pAl any, uc any, aok any) any {
	if (!(alEq(xaAirVOpTag(evOp), alSym("var")))) {
		return aok
	} else {
		b1 := xaBeLeafUtCmpBound(c1, wt1, fdef, pAl)
		if ((b1 == nil) || (!(alEqual(nth(0, b1), nth(0, b2)))) || alEq(nth(1, b1), nth(1, b2))) {
			return aok
		} else {
			rx := nth(0, b1)
			lo := func() any { if alEq(nth(1, b1), alSym("lo")) { return nth(2, b1) }; return nth(2, b2) }()
			hi := func() any { if alEq(nth(1, b1), alSym("hi")) { return nth(2, b1) }; return nth(2, b2) }()
			ev := xaAirVOpArg1(evOp)
			if (lo > hi) {
				return aok
			} else {
				dc := xaBeLeafUtDagCollect([]any{ev}, rx, bdef, fdef, pAl, map[any]any{}, nil)
				if ((dc == nil) || (alLen(alHead(dc)) == 0)) {
					return aok
				} else {
					seen := alHead(dc)
					ord := alTail(dc)
					iuc := xaBeLeafUtDagIuc(ord, bdef, seen, alPut(map[any]any{}, ev, 1))
					if (alTruthy(xaBeLeafUtDagClosedP(ord, uc, iuc)) &&
						alTruthy(xaBeLeafUtDagEval(insts, 0, n, seen, rx, lo, hi, fdef, pAl, map[any]any{}))) {
						return xaBeLeafUtMarkSet(ord, aok)
					} else {
						return aok
					}
				}
			}
		}
	}
}

// local
func xaBeLeafUtScanClamps(insts any, i any, n any, bdef any, fdef any, pAl any, uc any, aok any) any {
	if (i >= n) {
		return aok
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "l.select") && (xaListLen(as) == 3) && alEq(xaAirVOpTag(nth(0, as)), alSym("var"))) {
			c2 := xaAirVOpArg1(nth(0, as))
			a1 := func() any { if alEq(xaAirVOpTag(nth(2, as)), alSym("var")) { return xaBeLeafUtTryClampArm(c2, nil, xaAirVOpArg1(nth(2, as)), insts, n, bdef, fdef, pAl, uc, aok) }; return aok }()
			a2 := func() any { if alEq(xaAirVOpTag(nth(1, as)), alSym("var")) { return xaBeLeafUtTryClampArm(c2, true, xaAirVOpArg1(nth(1, as)), insts, n, bdef, fdef, pAl, uc, a1) }; return a1 }()
			return xaBeLeafUtScanClamps(insts, alWrap((i + 1)), n, bdef, fdef, pAl, uc, a2)
		} else {
			return xaBeLeafUtScanClamps(insts, alWrap((i + 1)), n, bdef, fdef, pAl, uc, aok)
		}
	}
}

// Rule 6b: collect `b1` conditions AND-ed exclusively into conjunction root `root-v` (requiring `uc == 1` on every
// interior `l.and`, `l.zext`, and `b1` comparison below `root-v` so no branch/select can observe them outside the guards).
// local
func xaBeLeafUtAndCs(wl any, rootV any, bdef any, uc any, cs any) any {
	if (wl == nil) {
		return cs
	} else {
		v := alHead(wl)
		rest := alTail(wl)
		di := alGet(bdef, v)
		okU := (alEqual(v, rootV) || alEqual(alGet(uc, v), 1))
		if ((di == nil) || (!alTruthy(okU))) {
			return xaBeLeafUtAndCs(rest, rootV, bdef, uc, cs)
		} else {
			op := alStr(xaAirInstOp(di))
			as := xaAirInstArgs(di)
			if (alEqual(op, "l.and") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
				return xaBeLeafUtAndCs(
					alCons(xaAirVOpArg1(nth(0, as)), alCons(xaAirVOpArg1(nth(1, as)), rest)),
					rootV,
					bdef,
					uc,
					cs,
				)
			} else if (alEqual(op, "l.zext") && (xaListLen(as) == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
				cn := xaAirVOpArg1(nth(1, as))
				return xaBeLeafUtAndCs(
					rest,
					rootV,
					bdef,
					uc,
					func() any { if alEqual(alGet(uc, cn), 1) { return alPut(cs, cn, true) }; return cs }(),
				)
			} else {
				return xaBeLeafUtAndCs(rest, rootV, bdef, uc, cs)
			}
		}
	}
}

// Collect root vars in an `l.or` tree `wl` known `>= 0` (when `(l.ge root 0)` holds).
// local
func xaBeLeafUtOrRoots(wl any, bdef any, fdef any, pAl any, acc any) any {
	if (wl == nil) {
		return acc
	} else {
		v := alHead(wl)
		rest := alTail(wl)
		di := alGet(bdef, v)
		if ((!(di == nil)) &&
			alEqual(alStr(xaAirInstOp(di)), "l.or") &&
			(xaListLen(xaAirInstArgs(di)) == 2) &&
			alEq(xaAirVOpTag(nth(0, xaAirInstArgs(di))), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, xaAirInstArgs(di))), alSym("var"))) {
			return xaBeLeafUtOrRoots(
				alCons(xaAirVOpArg1(nth(0, xaAirInstArgs(di))), alCons(xaAirVOpArg1(nth(1, xaAirInstArgs(di))), rest)),
				bdef,
				fdef,
				pAl,
				acc,
			)
		} else {
			return xaBeLeafUtOrRoots(rest, bdef, fdef, pAl, alPut(acc, xaBeLeafUtRoot(v, fdef, pAl, 12), true))
		}
	}
}

// Build non-negative root-var set and `b <= a` pair-key set `"b|a"` from AND-ed conditions `cs`.
// local
func xaBeLeafUtCsFacts(ks any, bdef any, fdef any, pAl any, nn any, leM any) any {
	if (ks == nil) {
		return alCons(nn, leM)
	} else {
		ci := alGet(bdef, alHead(ks))
		if (ci == nil) {
			return xaBeLeafUtCsFacts(alTail(ks), bdef, fdef, pAl, nn, leM)
		} else {
			op := alStr(xaAirInstOp(ci))
			as := xaAirInstArgs(ci)
			if (alEqual(op, "l.ge") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEqual(nth(1, as), []any{alSym("imm-i"), 0})) {
				return xaBeLeafUtCsFacts(
					alTail(ks),
					bdef,
					fdef,
					pAl,
					xaBeLeafUtOrRoots([]any{xaAirVOpArg1(nth(0, as))}, bdef, fdef, pAl, nn),
					leM,
				)
			} else if (alEqual(op, "l.le") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
				rb := xaBeLeafUtRoot(xaAirVOpArg1(nth(0, as)), fdef, pAl, 12)
				ra := xaBeLeafUtRoot(xaAirVOpArg1(nth(1, as)), fdef, pAl, 12)
				return xaBeLeafUtCsFacts(alTail(ks), bdef, fdef, pAl, nn, alPut(leM, alCat(rb, alCat("|", ra)), true))
			} else if (alEqual(op, "l.ge") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
				ra := xaBeLeafUtRoot(xaAirVOpArg1(nth(0, as)), fdef, pAl, 12)
				rb := xaBeLeafUtRoot(xaAirVOpArg1(nth(1, as)), fdef, pAl, 12)
				return xaBeLeafUtCsFacts(alTail(ks), bdef, fdef, pAl, nn, alPut(leM, alCat(rb, alCat("|", ra)), true))
			} else {
				return xaBeLeafUtCsFacts(alTail(ks), bdef, fdef, pAl, nn, leM)
			}
		}
	}
}

// Walk single-use alias chain `l.fix.word`/`l.val.bits` to check if `sub-var` is ONLY used by one cmp in `cs`.
// local
func xaBeLeafUtSubOnlyInCsP(subV any, insts any, i any, n any, uc any, cs any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if ((!(dn == nil)) &&
			alEqual(alGet(uc, subV), 1) &&
			(alEqual(op, "l.fix.word") ||
				alEqual(op, "l.val.bits") ||
				alEqual(op, "h.refine") ||
				alEqual(op, "l.copy")) &&
			pairp(as) &&
			alEqual(alHead(as), []any{alSym("var"), subV})) {
			return xaBeLeafUtSubOnlyInCsP(dn, insts, alWrap((i + 1)), n, uc, cs)
		} else if ((!(dn == nil)) &&
			alEqual(alGet(uc, subV), 1) &&
			alHas(cs, dn) &&
			(alEqual(op, "l.le") ||
				alEqual(op, "l.lt") ||
				alEqual(op, "l.ge") ||
				alEqual(op, "l.gt") ||
				alEqual(op, "l.eq") ||
				alEqual(op, "l.ne")) &&
			(xaListLen(as) == 2) &&
			(alEqual(nth(0, as), []any{alSym("var"), subV}) ||
				alEqual(nth(1, as), []any{alSym("var"), subV}))) {
			return true
		} else {
			return xaBeLeafUtSubOnlyInCsP(subV, insts, alWrap((i + 1)), n, uc, cs)
		}
	}
}

// local
func xaBeLeafUtScanConjSubs(insts any, i any, n any, bdef any, fdef any, pAl any, uc any, cs any, nn any, leM any, aok any) any {
	if (i >= n) {
		return aok
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if ((!(dn == nil)) &&
			alEqual(op, "l.sub") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
			ra := xaBeLeafUtRoot(xaAirVOpArg1(nth(0, as)), fdef, pAl, 12)
			rb := xaBeLeafUtRoot(xaAirVOpArg1(nth(1, as)), fdef, pAl, 12)
			if (alHas(nn, ra) &&
				alHas(nn, rb) &&
				alHas(leM, alCat(rb, alCat("|", ra))) &&
				alTruthy(xaBeLeafUtSubOnlyInCsP(dn, insts, alWrap((i + 1)), n, uc, cs))) {
				return xaBeLeafUtScanConjSubs(
					insts,
					alWrap((i + 1)),
					n,
					bdef,
					fdef,
					pAl,
					uc,
					cs,
					nn,
					leM,
					alPut(aok, dn, true),
				)
			} else {
				return xaBeLeafUtScanConjSubs(insts, alWrap((i + 1)), n, bdef, fdef, pAl, uc, cs, nn, leM, aok)
			}
		} else {
			return xaBeLeafUtScanConjSubs(insts, alWrap((i + 1)), n, bdef, fdef, pAl, uc, cs, nn, leM, aok)
		}
	}
}

// Collect Rule 6a + Rule 6b arith-ok vars across block `insts`.
// local
func xaBeLeafUtBlkAok(insts any, n any, fdef any, pAl any, uc any, aok any) any {
	bdef := alHead(xaBeLeafUtScanInsts(insts, 0, n, map[any]any{}, map[any]any{}))
	aok1 := xaBeLeafUtScanClamps(insts, 0, n, bdef, fdef, pAl, uc, aok)
	return xaBeLeafUtScanConjRoots(insts, 0, n, bdef, fdef, pAl, uc, aok1)
}

// local
func xaBeLeafUtScanConjRoots(insts any, i any, n any, bdef any, fdef any, pAl any, uc any, aok any) any {
	if (i >= n) {
		return aok
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if ((!(dn == nil)) && alEqual(op, "l.and") && (xaListLen(as) == 2)) {
			cs := xaBeLeafUtAndCs([]any{dn}, dn, bdef, uc, map[any]any{})
			facts := func() any { if (alLen(cs) >= 3) { return xaBeLeafUtCsFacts(mapKeys(cs), bdef, fdef, pAl, map[any]any{}, map[any]any{}) }; return nil }()
			aok1 := func() any { if (facts == nil) { return aok }; return xaBeLeafUtScanConjSubs(insts, 0, n, bdef, fdef, pAl, uc, cs, alHead(facts), alTail(facts), aok) }()
			return xaBeLeafUtScanConjRoots(insts, alWrap((i + 1)), n, bdef, fdef, pAl, uc, aok1)
		} else {
			return xaBeLeafUtScanConjRoots(insts, alWrap((i + 1)), n, bdef, fdef, pAl, uc, aok)
		}
	}
}

// local
func xaBeLeafUtOrdAok(ord any, blks any, fdef any, pAl any, uc any, aok any) any {
	if (ord == nil) {
		return aok
	} else {
		insts := xaAirBlkInsts(alVecRef(blks, alHead(ord)))
		return xaBeLeafUtOrdAok(
			alTail(ord),
			blks,
			fdef,
			pAl,
			uc,
			xaBeLeafUtBlkAok(insts, alLen(insts), fdef, pAl, uc, aok),
		)
	}
}

// Rewrite a scaled operand (`var` in `sc-m` as `'scaled`, or multiple-of-8 `imm-i`); returns new operand or nil.
// local
func xaBeLeafUtScOp(o any, scM any) any {
	tg := xaAirVOpTag(o)
	if (alEq(tg, alSym("var")) && alEq(alGet(scM, xaAirVOpArg1(o)), alSym("scaled"))) {
		return o
	} else if alEq(tg, alSym("imm-i")) {
		q := xaBeLeafUtDiv8(xaAirVOpArg1(o))
		if (q == nil) {
			return nil
		} else {
			return []any{alSym("imm-i"), q}
		}
	} else {
		return nil
	}
}

// local
func xaBeLeafUtRawOpP(o any, scM any) any {
	tg := xaAirVOpTag(o)
	return (alEq(tg, alSym("imm-i")) ||
		(alEq(tg, alSym("var")) && alEq(alGet(scM, xaAirVOpArg1(o)), alSym("raw"))))
}

// Safe non-negative upper bound of a scaled operand from `ub-m`, or nil.
// local
func xaBeLeafUtOpUb(o any, ubM any) any {
	tg := xaAirVOpTag(o)
	if alEq(tg, alSym("imm-i")) {
		q := xaBeLeafUtDiv8(xaAirVOpArg1(o))
		if ((!(q == nil)) && (q >= 0) && (q <= 1000000000000000)) {
			return q
		} else {
			return nil
		}
	} else if alEq(tg, alSym("var")) {
		return alGet(ubM, xaAirVOpArg1(o))
	} else {
		return nil
	}
}

// local
func xaBeLeafUtUbCap(v any) any {
	if ((!(v == nil)) && (v >= 0) && (v <= 1000000000000000)) {
		return v
	} else {
		return nil
	}
}

// Rewrite one instruction for untagged `i64` execution; returns `(list new-inst sc-m b01-m sar-m ub-m)` or nil.
// local
func xaBeLeafUtRwInst(ins any, scM any, b01M any, sarM any, ubM any, aok any) any {
	ds := xaAirInstDsts(ins)
	if (!(pairp(ds) && (alTail(ds) == nil))) {
		return nil
	} else {
		d0 := alHead(ds)
		dn := xaAirVDstName(d0)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		src := xaAirInstSrc(ins)
		dI64 := []any{[]any{dn, "i64"}}
		if (alEqual(op, "l.val.bits") ||
			alEqual(op, "l.fix.word") ||
			alEqual(op, "h.refine") ||
			alEqual(op, "l.copy")) {
			if (pairp(as) && alEq(xaAirVOpTag(alHead(as)), alSym("var"))) {
				sv := xaAirVOpArg1(alHead(as))
				sk := alGet(scM, sv)
				su := alGet(ubM, sv)
				if (alEq(sk, alSym("scaled")) || alEq(sk, alSym("raw"))) {
					return []any{
						xaAirMkInst(dI64, "l.or", []any{alHead(as), []any{alSym("imm-i"), 0}}, nil, src, nil),
						alPut(scM, dn, sk),
						b01M,
						sarM,
						func() any { if (su == nil) { return ubM }; return alPut(ubM, dn, su) }(),
					}
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if alEqual(op, "h.const") {
			if (pairp(as) &&
				alEq(xaAirVOpTag(alHead(as)), alSym("imm-i")) &&
				alTruthy(xaAirOptLAfS60P(xaAirVOpArg1(alHead(as))))) {
				cv := xaAirVOpArg1(alHead(as))
				ub1 := func() any { if ((cv >= 0) && (cv <= 1000000000000000)) { return alPut(ubM, dn, cv) }; return ubM }()
				return []any{
					xaAirMkInst(dI64, "l.or", []any{alHead(as), []any{alSym("imm-i"), 0}}, nil, src, nil),
					alPut(scM, dn, alSym("scaled")),
					b01M,
					sarM,
					ub1,
				}
			} else {
				return nil
			}
		} else if (alEqual(op, "l.zext") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEq(alGet(scM, xaAirVOpArg1(nth(1, as))), alSym("b1"))) {
			return []any{ins, alPut(scM, dn, alSym("raw")), alPut(b01M, dn, true), sarM, ubM}
		} else if (alEqual(op, "l.shl") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(nth(1, as), []any{alSym("imm-i"), 3}) &&
			alHas(b01M, xaAirVOpArg1(nth(0, as)))) {
			return []any{
				xaAirMkInst(dI64, "l.or", []any{nth(0, as), []any{alSym("imm-i"), 0}}, nil, src, nil),
				alPut(scM, dn, alSym("scaled")),
				b01M,
				sarM,
				alPut(ubM, dn, 1),
			}
		} else if (alEqual(op, "l.and") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			(!(alGet(sarM, xaAirVOpArg1(nth(0, as))) == nil)) &&
			(!(xaBeLeafUtDiv8(xaAirVOpArg1(nth(1, as))) == nil))) {
			sv := xaAirVOpArg1(nth(0, as))
			sr := alGet(sarM, sv)
			q := xaBeLeafUtDiv8(xaAirVOpArg1(nth(1, as)))
			u0 := xaBeLeafUtOpUb(alHead(sr), ubM)
			nu := func() any {
				if ((q >= 0) && (q <= 1000000000000000)) {
					if ((!(u0 == nil)) && (u0 < q)) {
						return u0
					} else {
						return q
					}
				} else {
					return u0
				}
			}()
			ub1 := func() any { if (nu == nil) { return ubM }; return alPut(ubM, dn, nu) }()
			ni := func() any {
				if (q == -1) {
					return xaAirMkInst(
						dI64,
						"l.or",
						[]any{[]any{alSym("var"), sv}, []any{alSym("imm-i"), 0}},
						nil,
						src,
						nil,
					)
				} else {
					return xaAirMkInst(
						dI64,
						"l.and",
						[]any{[]any{alSym("var"), sv}, []any{alSym("imm-i"), q}},
						nil,
						src,
						nil,
					)
				}
			}()
			return []any{ni, alPut(scM, dn, alSym("scaled")), b01M, sarM, ub1}
		} else if ((alEqual(op, "l.and") || alEqual(op, "l.or") || alEqual(op, "l.xor")) && (xaListLen(as) == 2)) {
			s0 := xaBeLeafUtScOp(nth(0, as), scM)
			s1 := xaBeLeafUtScOp(nth(1, as), scM)
			if ((!(s0 == nil)) && (!(s1 == nil))) {
				u0 := xaBeLeafUtOpUb(nth(0, as), ubM)
				u1 := xaBeLeafUtOpUb(nth(1, as), ubM)
				nu := func() any {
					if alEqual(op, "l.and") {
						if ((!(u0 == nil)) && (!(u1 == nil))) {
							if (u0 < u1) {
								return u0
							} else {
								return u1
							}
						} else if (!(u0 == nil)) {
							return u0
						} else if (!(u1 == nil)) {
							return u1
						} else {
							return nil
						}
					} else if ((!(u0 == nil)) && (!(u1 == nil))) {
						return xaBeLeafUtUbCap((u0 + u1))
					} else {
						return nil
					}
				}()
				ub1 := func() any { if (nu == nil) { return ubM }; return alPut(ubM, dn, nu) }()
				return []any{
					xaAirMkInst(dI64, op, []any{s0, s1}, nil, src, nil),
					alPut(scM, dn, alSym("scaled")),
					b01M,
					sarM,
					ub1,
				}
			} else if (alTruthy(xaBeLeafUtRawOpP(nth(0, as), scM)) && alTruthy(xaBeLeafUtRawOpP(nth(1, as), scM))) {
				b01 := (alEqual(op, "l.and") &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alHas(b01M, xaAirVOpArg1(nth(0, as))) &&
					alHas(b01M, xaAirVOpArg1(nth(1, as))))
				return []any{
					ins,
					alPut(scM, dn, alSym("raw")),
					func() any { if alTruthy(b01) { return alPut(b01M, dn, true) }; return b01M }(),
					sarM,
					ubM,
				}
			} else {
				return nil
			}
		} else if ((alEqual(op, "l.eq") ||
				alEqual(op, "l.ne") ||
				alEqual(op, "l.lt") ||
				alEqual(op, "l.le") ||
				alEqual(op, "l.gt") ||
				alEqual(op, "l.ge")) &&
			(xaListLen(as) == 2)) {
			s0 := xaBeLeafUtScOp(nth(0, as), scM)
			s1 := xaBeLeafUtScOp(nth(1, as), scM)
			if ((!(s0 == nil)) && (!(s1 == nil))) {
				return []any{
					xaAirMkInst(ds, op, []any{s0, s1}, nil, src, nil),
					alPut(scM, dn, alSym("b1")),
					b01M,
					sarM,
					ubM,
				}
			} else if (alTruthy(xaBeLeafUtRawOpP(nth(0, as), scM)) && alTruthy(xaBeLeafUtRawOpP(nth(1, as), scM))) {
				return []any{ins, alPut(scM, dn, alSym("b1")), b01M, sarM, ubM}
			} else {
				return nil
			}
		} else if (alEqual(op, "l.select") &&
			(xaListLen(as) == 3) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(alGet(scM, xaAirVOpArg1(nth(0, as))), alSym("b1"))) {
			s1 := xaBeLeafUtScOp(nth(1, as), scM)
			s2 := xaBeLeafUtScOp(nth(2, as), scM)
			if ((!(s1 == nil)) && (!(s2 == nil))) {
				u1 := xaBeLeafUtOpUb(nth(1, as), ubM)
				u2 := xaBeLeafUtOpUb(nth(2, as), ubM)
				ub1 := func() any { if ((!(u1 == nil)) && (!(u2 == nil))) { return alPut(ubM, dn, func() any { if (u1 > u2) { return u1 }; return u2 }()) }; return ubM }()
				return []any{
					xaAirMkInst(dI64, "l.select", []any{nth(0, as), s1, s2}, nil, src, nil),
					alPut(scM, dn, alSym("scaled")),
					b01M,
					sarM,
					ub1,
				}
			} else if (alTruthy(xaBeLeafUtRawOpP(nth(1, as), scM)) && alTruthy(xaBeLeafUtRawOpP(nth(2, as), scM))) {
				return []any{ins, alPut(scM, dn, alSym("raw")), b01M, sarM, ubM}
			} else {
				return nil
			}
		} else if (alHas(aok, dn) && (alEqual(op, "l.add") || alEqual(op, "l.sub")) && (xaListLen(as) == 2)) {
			s0 := xaBeLeafUtScOp(nth(0, as), scM)
			s1 := xaBeLeafUtScOp(nth(1, as), scM)
			if ((!(s0 == nil)) && (!(s1 == nil))) {
				return []any{
					xaAirMkInst(dI64, op, []any{s0, s1}, nil, src, nil),
					alPut(scM, dn, alSym("scaled")),
					b01M,
					sarM,
					ubM,
				}
			} else {
				return nil
			}
		} else if (alEqual(op, "l.shl") && (xaListLen(as) == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
			s0 := xaBeLeafUtScOp(nth(0, as), scM)
			sh := xaAirVOpArg1(nth(1, as))
			u0 := xaBeLeafUtOpUb(nth(0, as), ubM)
			ubOk := ((!(u0 == nil)) && (sh >= 1) && (sh <= 30) && (u0 <= alShr(1000000000000000, sh)))
			if ((!(s0 == nil)) && (alHas(aok, dn) || alTruthy(ubOk))) {
				return []any{
					xaAirMkInst(dI64, "l.shl", []any{s0, nth(1, as)}, nil, src, nil),
					alPut(scM, dn, alSym("scaled")),
					b01M,
					sarM,
					func() any { if alTruthy(ubOk) { return alPut(ubM, dn, alWrap(alShl(u0, sh))) }; return ubM }(),
				}
			} else {
				return nil
			}
		} else if (alEqual(op, "l.sar") && (xaListLen(as) == 2) && alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i"))) {
			s0 := xaBeLeafUtScOp(nth(0, as), scM)
			sh := xaAirVOpArg1(nth(1, as))
			if ((!(s0 == nil)) && (sh >= 1) && (sh <= 60)) {
				return []any{
					xaAirMkInst(dI64, "l.sar", []any{s0, nth(1, as)}, nil, src, nil),
					alPut(scM, dn, alSym("sar-tmp")),
					b01M,
					alPut(sarM, dn, alCons(s0, sh)),
					ubM,
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// local
func xaBeLeafUtRwInsts(insts any, i any, n any, scM any, b01M any, sarM any, ubM any, aok any, acc any) any {
	if (i >= n) {
		return []any{reverse(acc), scM, b01M, sarM, ubM}
	} else {
		r := xaBeLeafUtRwInst(alVecRef(insts, i), scM, b01M, sarM, ubM, aok)
		if (r == nil) {
			return nil
		} else {
			return xaBeLeafUtRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				nth(1, r),
				nth(2, r),
				nth(3, r),
				nth(4, r),
				aok,
				alCons(nth(0, r), acc),
			)
		}
	}
}

// Emit initial `l.or x 0` alias instructions for peeled guard `l.val.bits` vars onto `acc`.
// local
func xaBeLeafUtAliasInsts(aliases any, scM any, acc any) any {
	if (aliases == nil) {
		return alCons(reverse(acc), scM)
	} else {
		a := alHead(aliases)
		dn := alHead(a)
		pn := alTail(a)
		ins := xaAirMkInst(
			[]any{[]any{dn, "i64"}},
			"l.or",
			[]any{[]any{alSym("var"), pn}, []any{alSym("imm-i"), 0}},
			nil,
			nil,
			nil,
		)
		return xaBeLeafUtAliasInsts(alTail(aliases), alPut(scM, dn, alSym("scaled")), alCons(ins, acc))
	}
}

// Retype entry parameters `val -> i64` and seed `sc-m` with `'scaled`.
// local
func xaBeLeafUtRetypeParams(fps any, scM any, acc any) any {
	if (fps == nil) {
		return alCons(reverse(acc), scM)
	} else {
		pn := xaAirVParamName(alHead(fps))
		return xaBeLeafUtRetypeParams(
			alTail(fps),
			alPut(scM, pn, alSym("scaled")),
			alCons([]any{pn, "i64", nil}, acc),
		)
	}
}

// local
func xaBeLeafUtRwBlks(ord any, idx any, blks any, bodyBid any, nfps any, alInsts any, scM any, b01M any, sarM any, ubM any, aok any, acc any) any {
	if (ord == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		b := alHead(ord)
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		r := xaBeLeafUtRwInsts(insts, 0, alLen(insts), scM, b01M, sarM, ubM, aok, nil)
		if (r == nil) {
			return nil
		} else {
			tm := xaAirBlkTerm(blk)
			top := alStr(xaAirTermOp(tm))
			ta := xaAirTermArgs(tm)
			retOk := func() any {
				if alEqual(top, "ret") {
					return ((xaListLen(ta) == 1) &&
						alEq(xaAirVOpTag(alHead(ta)), alSym("var")) &&
						alEq(alGet(nth(1, r), xaAirVOpArg1(alHead(ta))), alSym("scaled")))
				} else {
					return true
				}
			}()
			if (!alTruthy(retOk)) {
				return nil
			} else {
				isE := (b == bodyBid)
				ni := func() any { if alTruthy(isE) { return xaAirListToVec(xaAppendFast(alInsts, nth(0, r))) }; return xaAirListToVec(nth(0, r)) }()
				nb := xaAirMkBlk(
					idx,
					xaAirBlkName(blk),
					func() any { if alTruthy(isE) { return nfps }; return nil }(),
					ni,
					tm,
					xaAirBlkAttrs(blk),
				)
				return xaBeLeafUtRwBlks(
					alTail(ord),
					alWrap((idx + 1)),
					blks,
					bodyBid,
					nfps,
					nil,
					nth(1, r),
					nth(2, r),
					nth(3, r),
					nth(4, r),
					aok,
					alCons(nb, acc),
				)
			}
		}
	}
}

// local
func xaBeLeafUtAlMap(aliases any, m any) any {
	if (aliases == nil) {
		return m
	} else {
		return xaBeLeafUtAlMap(alTail(aliases), alPut(m, alHead(alHead(aliases)), alTail(alHead(aliases))))
	}
}

// Sound untagged `i64 -> i64` AIR-L specialization for pure-scalar `i64`/`int` leaf exports.
// Eliminates entry fixnum guards, `shl 3`, `sar 3`, and `and -8` when bit-exactness is proven for all 61-bit inputs.
func xaBeLeafUntagAir(fn any, params any, retTy any) any {
	if (!((alEqual(retTy, "i64") || alEqual(retTy, "int")) &&
		alTruthy(xaBeLeafUtParamsI64P(params)) &&
		alTruthy(xaBeX64LeafAirOkP(fn, params, retTy)))) {
		return nil
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		bi := xaAirFnBlkidx(fn)
		ic := xaAirOptLIcIncnts(blks, 0, nb, bi, map[any]any{})
		pl := xaBeLeafUtPeel(0, blks, bi, ic, map[any]any{}, 8, nil)
		bodyBid := nth(0, pl)
		aliases := reverse(nth(1, pl))
		rc := xaBeLeafUtReach([]any{bodyBid}, blks, bi, map[any]any{}, nil)
		ord := alTail(rc)
		if (!(alTruthy(xaBeLeafUtCfgOkP(ord, bodyBid, blks)))) {
			return nil
		} else {
			pAl := xaBeLeafUtAlMap(aliases, map[any]any{})
			sc := xaBeLeafUtScanOrd(ord, blks, map[any]any{}, map[any]any{})
			aok := xaBeLeafUtOrdAok(ord, blks, alHead(sc), pAl, alTail(sc), map[any]any{})
			pr := xaBeLeafUtRetypeParams(xaAirFnParams(fn), map[any]any{}, nil)
			ar := xaBeLeafUtAliasInsts(aliases, alTail(pr), nil)
			nblks := xaBeLeafUtRwBlks(
				ord,
				0,
				blks,
				bodyBid,
				alHead(pr),
				alHead(ar),
				alTail(ar),
				map[any]any{},
				map[any]any{},
				map[any]any{},
				aok,
				nil,
			)
			if (nblks == nil) {
				return nil
			} else {
				fn0 := xaAirMkFn(
					xaAirFnName(fn),
					alHead(pr),
					[]any{"i64"},
					0,
					0,
					nblks,
					nil,
					nil,
					nil,
					[]any{"noguard", "loop-opt"},
				)
				fn1 := xaAirOptDceFn(xaAirOptLFnCore(xaAirOptRebuildFn(fn0, nblks)))
				chk := xaAirVerifyModOpts(xaAirMkMod("untag_chk", nil, []any{fn1}, []any{"privileged"}), true)
				if alTruthy(alHead(chk)) {
					return fn1
				} else {
					return nil
				}
			}
		}
	}
}

// Try compiling an untagged x86-64 leaf clone (no `shl 3` on args, no `sar 3` on return); returns MIR or nil.
func xaBeX64LeafUntagCloneTry(d any, flbl any, idx any, td any) any {
	params := xaFfiExpParams(d)
	retTy := alStr(xaFfiExpRet(d))
	cSym := xaFfiExpCSym(d)
	win64P := alAnd((!(td == nil)), func() any { return xaTgtWin64AbiP(td) })
	hit := alGet(idx, flbl)
	if (pairp(hit) &&
		(!alTruthy(win64P)) &&
		alTruthy(xaBeX64LeafSigOkTdP(params, retTy, nil, 0, 0)) &&
		alEqual(stringDowncase(alStr(xaAirFnName(alHead(hit)))), stringDowncase(alStr(xaFfiExpAlienFn(d))))) {
		lfn := xaBeLeafUntagAir(alHead(hit), params, retTy)
		if (lfn == nil) {
			return nil
		} else {
			return xaBeX64LeafCompileCloneOpts(lfn, flbl, cSym, params, "void", nil, td, true)
		}
	} else {
		return nil
	}
}

// Try compiling an untagged AArch64 leaf clone (no `lsl #3` on args, no `asr #3` on return); returns MIR or nil.
func xaBeA64LeafUntagCloneTry(d any, flbl any, idx any) any {
	params := xaFfiExpParams(d)
	retTy := alStr(xaFfiExpRet(d))
	cSym := xaFfiExpCSym(d)
	hit := func() any { if (idx == nil) { return nil }; return alGet(idx, flbl) }()
	if (pairp(hit) &&
		alTruthy(xaBeA64LeafSigOkP(params, retTy, 0)) &&
		alEqual(stringDowncase(alStr(xaAirFnName(alHead(hit)))), stringDowncase(alStr(xaFfiExpAlienFn(d))))) {
		lfn := xaBeLeafUntagAir(alHead(hit), params, retTy)
		if (lfn == nil) {
			return nil
		} else {
			return xaBeA64LeafCompileCloneOpts(lfn, flbl, cSym, params, "void", true)
		}
	} else {
		return nil
	}
}

