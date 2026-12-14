// [Alien pure view (go) | 149 fns, 0 structs | 2 effectful]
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
		panic(alCat("xa-obj-coff-emit: unknown section kind: ", alStr(sec)))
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

// Return the byte length of logical section `sec` (text/data/bss), failing closed on unknown section kinds.
// local
func xaObjCoffSecSz(sec any, textSz any, dataSz any, bssSz any) any {
	if (alEq(sec, alSym("text")) || alEqual(sec, "text")) {
		return textSz
	} else if (alEq(sec, alSym("data")) || alEqual(sec, "data")) {
		return dataSz
	} else if (alEq(sec, alSym("bss")) || alEqual(sec, "bss")) {
		return bssSz
	} else {
		panic(alCat("xa-obj-coff-emit: unknown section kind: ", alStr(sec)))
	}
}

// Validate defined symbol names, section kinds, offset/size bounds, and (when `dup-p`) duplicate global names.
// local
func xaObjCoffCheckSyms(syms any, textSz any, dataSz any, bssSz any, dupP any, seen any) any {
	if (syms == nil) {
		return seen
	} else {
		s := alHead(syms)
		nm := xaObjSymName(s)
		lim := xaObjCoffSecSz(xaObjSymSec(s), textSz, dataSz, bssSz)
		off := xaObjSymOff(s)
		sz := xaObjSymSize(s)
		if (xaObjSymNameValidP(nm) == nil) {
			panic("xa-obj-coff-emit: symbol name must be non-empty and contain no NUL bytes")
		} else if (alTruthy(dupP) && alHas(seen, nm)) {
			panic(alCat("xa-obj-coff-emit: duplicate global symbol: ", nm))
		} else if ((!numberp(off)) ||
			f64p(off) ||
			(off < 0) ||
			(off > lim) ||
			(!numberp(sz)) ||
			f64p(sz) ||
			(sz < 0) ||
			((off + sz) > lim)) {
			panic(alCat("xa-obj-coff-emit: symbol out of section bounds: ", nm))
		} else {
			return xaObjCoffCheckSyms(
				alTail(syms),
				textSz,
				dataSz,
				bssSz,
				dupP,
				func() any { if alTruthy(dupP) { return alPut(seen, nm, true) }; return seen }(),
			)
		}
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
	_lchk := xaObjCoffCheckSyms(localsIn, textSz, dataSz, bssSz, nil, map[any]any{})
	gset := xaObjCoffCheckSyms(globalsIn, textSz, dataSz, bssSz, true, map[any]any{})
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
	b := xaObjPruneBssBundle(bundle0)
	return xaObjCoffEmitWithDsecs(b, xaObjLeafCoffDsecs(b, nil))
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
	return xaObjCoffEmitWithDsecs(bundle, xaObjLeafCoffDsecs(bundle, dsecs))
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
			} else if (alEqual(fty, "u64") || alEqual(fty, "c-ptr") || alEqual(fty, "leaf-ptr56")) {
				__th_1 := acc
				__th_2 := alCons([]any{1, 0, reg}, __th_1)
				__th_3 := alCons([]any{35, 0, func() any { if alEqual(fty, "leaf-ptr56") { return 56 }; return 60 }()}, __th_2)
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
			} else if (alEqual(fty, "u64") || alEqual(fty, "c-ptr") || alEqual(fty, "leaf-ptr56")) {
				a1 := alCons([]any{25, 11, 9}, alCons([]any{35, 9, func() any { if alEqual(fty, "leaf-ptr56") { return 56 }; return 60 }()}, alCons([]any{1, 9, reg}, acc)))
				return xaBeX64LeafChkI64OrLoop(alTail(params), alWrap((gi + 1)), seenI64, a1)
			} else {
				return xaBeX64LeafChkI64OrLoop(alTail(params), alWrap((gi + 1)), seenI64, acc)
			}
		}
	}
}

// Emit non-negative fast-filter `((a0 | a1 | ...) >>> 60)` OR'd into `r11` (leaves `rax` = top nibble, `r11` = guard | top nibble).
// local
func xaBeX64LeafChkNnLoop(params any, gi any, seen any, acc any) any {
	if (params == nil) {
		if alTruthy(seen) {
			return alCons([]any{25, 11, 0}, alCons([]any{35, 0, 60}, acc))
		} else {
			return acc
		}
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		if alEqual(fty, "f64") {
			return xaBeX64LeafChkNnLoop(alTail(params), gi, seen, acc)
		} else {
			reg := nth(gi, []any{7, 6, 2, 1, 8, 9})
			a1 := func() any { if alTruthy(seen) { return alCons([]any{25, 0, reg}, acc) }; return alCons([]any{1, 0, reg}, acc) }()
			return xaBeX64LeafChkNnLoop(alTail(params), alWrap((gi + 1)), true, a1)
		}
	}
}

// Emit fast non-negative 60-bit filter `(a0 | a1 | ...) >>> 60` into `rax` and OR into `r11` onto `acc`.
func xaBeX64LeafChkNnArgs(params any, acc any) any {
	return xaBeX64LeafChkNnLoop(params, 0, nil, acc)
}

// Emit `(a0 | a1 | ...) >>> 60` into `rax` (sets ZF iff all integer params are in `[0, 2^60-1]`).
func xaBeX64LeafNnTestRax(params any, gi any, seen any, acc any) any {
	if (params == nil) {
		if alTruthy(seen) {
			return alCons([]any{35, 0, 60}, acc)
		} else {
			return acc
		}
	} else {
		fty := xaBeX64ParamFty(alHead(params))
		if alEqual(fty, "f64") {
			return xaBeX64LeafNnTestRax(alTail(params), gi, seen, acc)
		} else {
			reg := nth(gi, []any{7, 6, 2, 1, 8, 9})
			a1 := func() any { if alTruthy(seen) { return alCons([]any{25, 0, reg}, acc) }; return alCons([]any{1, 0, reg}, acc) }()
			return xaBeX64LeafNnTestRax(alTail(params), alWrap((gi + 1)), true, a1)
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
				if (alEqual(fty, "i64") ||
					alEqual(fty, "int") ||
					alEqual(fty, "u64") ||
					alEqual(fty, "c-ptr") ||
					alEqual(fty, "leaf-ptr56")) {
					return alCons([]any{34, reg, 3}, a0)
				} else if alEqual(fty, "leaf-raw64") {
					return a0
				} else if alEqual(fty, "leaf-rawbool") {
					__th_1 := a0
					__th_2 := alCons([]any{141, reg}, __th_1)
					__th_3 := alCons([]any{28, reg, reg}, __th_2)
					__th_4 := alCons([]any{140, "ne", reg}, __th_3)
					return alCons([]any{141, reg}, __th_4)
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

// Emit a target-aware x86-64 `--lib` leaf-entry trampoline (Linux SysV, Android `tc-r15`, or Win64 COFF) in the
// three-symbol layout: frameless `c-sym`, then `xa_lf_fast_<c-sym>` and `xa_lf_slow_<c-sym>` (local non-dot labels;
// on Win64 `xa-obj-x64-collect-unwind` gives the framed slow path exact `.pdata`/`.xdata`).
// The SysV v2 slow arm (`gs:` or `tc-r15`) already clears ffi-last-err with balanced rt_lib_err_active accounting.
// Representation tags (nil for the int-only paths) pick each argument's entry check and packing.
func xaBeX64LeafEmitTrampTd(cSym any, alienFn any, params any, retTy any, onErr any, clone any, td any) any {
	return xaBeX64LeafEmitTrampTags(cSym, alienFn, params, retTy, onErr, clone, td, nil)
}

// Tag-aware x86-64 `--lib` leaf-entry trampoline (see `xa-be-x64-leaf-emit-tramp-td`).
func xaBeX64LeafEmitTrampTags(cSym any, alienFn any, params any, retTy any, onErr any, clone any, td any, tags any) any {
	eps := xaBeLeafEntryParams(params, tags)
	win64P := alAnd((!(td == nil)), func() any { return xaTgtWin64AbiP(td) })
	tcR15P := alAnd((!(td == nil)), func() any { return xaTgtTcR15P(td) })
	lSlow := xaBeLeafSlowLbl(cSym)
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
	g1 := alCons([]any{5, "ne", lSlow}, xaBeX64LeafChkArgsTd(eps, win64P, g0))
	g2 := xaBeX64LeafTagArgsTd(eps, 0, 0, 0, win64P, g1)
	if alEqual(alHead(slow0), []any{0, cSym}) {
		return xaRevPrepend(
			g2,
			alCons([]any{0, xaBeLeafFastLbl(cSym)}, xaAppendFast(clone, alCons([]any{0, lSlow}, alTail(slow0)))),
		)
	} else {
		panic(alCat("xa-be-x64-leaf-emit-tramp-td: general trampoline must start at its C symbol: ", cSym))
	}
}

// Build the verified register-only leaf body clone of export d (target label flbl) from idx for td as
// `(clone . tags)` (tags nil for the int-only paths, the representation tags of a unified AIR-L clone otherwise), or
// nil. Unified clones holding a `(trap "leaf_bail")` decline here: lowering it needs the explicit internal clone
// context of the framed Tier-2 codegen (Section 3.5), never the `no-tc` attribute alone.
func xaBeX64LeafCloneTryTags(d any, flbl any, idx any, td any) any {
	params := xaFfiExpParams(d)
	retTy := alStr(xaFfiExpRet(d))
	cSym := xaFfiExpCSym(d)
	win64P := alAnd((!(td == nil)), func() any { return xaTgtWin64AbiP(td) })
	hit := alGet(idx, flbl)
	hasF64 := alOr(alEqual(retTy, "f64"), func() any { return xaBeLeafHasF64P(params) })
	nameOk := alAnd(
		pairp(hit),
		func() any {
			return alAnd(
				xaBeX64LeafSigOkTdP(params, retTy, win64P, 0, 0),
				func() any {
					return alEqual(stringDowncase(alStr(xaAirFnName(alHead(hit)))), stringDowncase(alStr(xaFfiExpAlienFn(d))))
				},
			)
		},
	)
	if (!alTruthy(nameOk)) {
		return nil
	} else if alTruthy(hasF64) {
		u := xaBeLeafUnboxAirTags(alHead(hit), params, retTy)
		cl := func() any { if ((u == nil) || alTruthy(xaBeLeafFnHasBailP(alHead(u)))) { return nil }; return xaBeX64LeafCompileCloneTags(alHead(u), flbl, cSym, params, alTail(u), win64P, td) }()
		if (cl == nil) {
			return nil
		} else {
			return alCons(cl, alTail(u))
		}
	} else if (alTruthy(win64P) && alTruthy(xaBeX64LeafAirOkP(alHead(hit), params, retTy))) {
		cl := xaBeX64LeafCompileClone(alHead(hit), flbl, cSym, params, retTy, win64P, td)
		if (cl == nil) {
			return nil
		} else {
			return alCons(cl, nil)
		}
	} else if ((!alTruthy(win64P)) && alTruthy(xaBeX64LeafAirOkP(alHead(hit), params, retTy))) {
		cl := xaBeX64LeafCloneIrOpts(
			alTail(hit),
			flbl,
			alCat(".Lleaf_", cSym),
			alCat(".Llf_", alCat(cSym, "_")),
			xaBeX64LeafFixRegs(params, 0, nil),
			retTy,
			nil,
		)
		if (cl == nil) {
			return nil
		} else {
			return alCons(cl, nil)
		}
	} else {
		return nil
	}
}

// Legacy clone entry (shared freestanding trampolines pack arguments without representation tags): a unified clone
// is returned only when every tag packs identically there.
func xaBeX64LeafCloneTry(d any, flbl any, idx any, td any) any {
	r := xaBeX64LeafCloneTryTags(d, flbl, idx, td)
	if (pairp(r) && alTruthy(xaBeLeafLegacyTagsP(alTail(r)))) {
		return alHead(r)
	} else {
		return nil
	}
}

// Build the leaf-entry trampoline of export d (target label flbl) from idx for target td, or nil when proofs decline.
// Every eligible `--lib` export (int-only, f64, mixed, c-ptr, u64, bool) goes through the unified AIR-L pipeline and
// the three-symbol layout; there is no separate int-only path.
func xaBeX64LeafTrampTry(d any, flbl any, idx any, td any) any {
	u := xaBeX64LeafUTry(d, flbl, idx, td)
	if (u == nil) {
		return nil
	} else {
		return xaBeX64LeafEmitTramp3(
			xaFfiExpCSym(d),
			flbl,
			xaFfiExpParams(d),
			alStr(xaFfiExpRet(d)),
			xaFfiExpOnError(d),
			u,
			td,
			alVecRef(u, 4),
		)
	}
}

// Compile a unified AIR-L clone with MIR `ret-conv = nil` (the converted value is already in rax/xmm0) and the
// tagged-argument registers taken from the representation tags.
func xaBeX64LeafCompileCloneTags(lfn any, flbl any, cSym any, params any, tags any, win64P any, td any) any {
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
	if (alTruthy(xaAirErrP(cr)) || (!(xaCmodXcmdata(nth(1, alTail(cr))) == nil))) {
		return nil
	} else {
		return xaBeX64LeafCloneIrOpts(
			nth(0, alTail(cr)),
			flbl,
			alCat(".Lleaf_", cSym),
			alCat(".Llf_", alCat(cSym, "_")),
			xaBeX64LeafFixRegsTags(
				xaBeLeafEntryParams(params, tags),
				func() any { if alTruthy(win64P) { return []any{1, 2, 8, 9} }; return []any{7, 6, 2, 1, 8, 9} }(),
				0,
				nil,
			),
			xaBeLeafCloneRetTy(lfn),
			win64P,
		)
	}
}

// Argument GPRs holding tagged fixnums after tag-aware entry packing (skipping `f64` params).
func xaBeX64LeafFixRegsTags(eps any, regs any, gi any, acc any) any {
	if (eps == nil) {
		return acc
	} else {
		fty := xaBeX64ParamFty(alHead(eps))
		if alEqual(fty, "f64") {
			return xaBeX64LeafFixRegsTags(alTail(eps), regs, gi, acc)
		} else if alTruthy(xaBeLeafTaggedFtyP(fty)) {
			return xaBeX64LeafFixRegsTags(alTail(eps), regs, alWrap((gi + 1)), alCons(nth(gi, regs), acc))
		} else {
			return xaBeX64LeafFixRegsTags(alTail(eps), regs, alWrap((gi + 1)), acc)
		}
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
	} else if alTruthy(xaBeX64LeafInP(op, []any{1, 2, 14, 38, 56, 77, 135, 143, 245})) {
		return (!(alEqual(nth(2, ins), r)))
	} else if alTruthy(xaBeX64LeafInP(op, []any{40, 42, 44, 120, 148, 187, 246, 247})) {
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
			if alTruthy(xaBeX64LeafInP(r, []any{0, 1, 2, 8})) {
				return nil
			} else {
				return xaBeX64LeafR11DeadWl(rest, r, tails, seen)
			}
		} else if alEqual(alHead(alHead(xs)), 0) {
			l := nth(1, alHead(xs))
			if alHas(seen, l) {
				return xaBeX64LeafR11DeadWl(rest, r, tails, seen)
			} else {
				return xaBeX64LeafR11DeadWl(alCons(alTail(xs), rest), r, tails, alPut(seen, l, true))
			}
		} else if alTruthy(xaBeX64LeafInP(alHead(alHead(xs)), []any{7, 8})) {
			tgt := nth(1, alHead(xs))
			if alHas(seen, tgt) {
				return xaBeX64LeafR11DeadWl(rest, r, tails, seen)
			} else if alHas(tails, tgt) {
				return xaBeX64LeafR11DeadWl(alCons(alGet(tails, tgt), rest), r, tails, alPut(seen, tgt, true))
			} else {
				return nil
			}
		} else if alTruthy(xaBeX64LeafInP(alHead(alHead(xs)), []any{5, 6})) {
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

// Compile a unified AArch64 AIR-L clone with `ret-conv = nil` and tag-derived tagged-argument registers.
func xaBeA64LeafCompileCloneTags(lfn any, flbl any, cSym any, ps any, tags any) any {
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
	rc := xaBeLeafCountRegs(ps, 0, 0)
	if (alTruthy(xaAirErrP(cr)) || (!(xaCmodXcmdata(nth(1, alTail(cr))) == nil))) {
		return nil
	} else {
		return xaBeA64LeafCloneFp(
			nth(0, alTail(cr)),
			flbl,
			cSym,
			xaBeA64LeafFixRegs(xaBeLeafEntryParams(ps, tags), 0, nil),
			alHead(rc),
			alTail(rc),
			xaBeLeafCloneRetTy(lfn),
		)
	}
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
				} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub") || alEqual(op, "l.mul")) && (xaListLen(as) == 2)) {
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

// Absolute value of integer `x` for Stage-0 interval product bounds.
// local
func xaBeLeafUtAbs(x any) any {
	if (x < 0) {
		return (0 - x)
	} else {
		return x
	}
}

// True when operand `o` is a raw `l.sar` result (not a scaled multiple-of-8 tagged word).
// local
func xaBeLeafUtIsSarOpP(o any, fdef any) any {
	return alAnd(
		alEq(xaAirVOpTag(o), alSym("var")),
		func() any {
			return func() any {
				di := alGet(fdef, xaAirVOpArg1(o))
				return ((!(di == nil)) && alEqual(alStr(xaAirInstOp(di)), "l.sar"))
			}()
		},
	)
}

// Return the unscaled source operand of `(l.sar src (i 3))` when `o` is that `var`, else nil.
// local
func xaBeLeafUtSar3Src(o any, fdef any) any {
	if (!(alEq(xaAirVOpTag(o), alSym("var")))) {
		return nil
	} else {
		di := alGet(fdef, xaAirVOpArg1(o))
		if ((!(di == nil)) &&
			alEqual(alStr(xaAirInstOp(di)), "l.sar") &&
			(xaListLen(xaAirInstArgs(di)) == 2) &&
			alEqual(nth(1, xaAirInstArgs(di)), []any{alSym("imm-i"), 3})) {
			return nth(0, xaAirInstArgs(di))
		} else {
			return nil
		}
	}
}

// Evaluate exact unscaled product interval `[lo, hi]` for tagged `(l.mul (l.sar s0 3) s1)` or commuted form, or nil.
// local
func xaBeLeafUtMulIv(a0 any, a1 any, rx any, xlo any, xhi any, ivm any, fdef any, pAl any) any {
	u0 := xaBeLeafUtSar3Src(a0, fdef)
	u1 := func() any { if (u0 == nil) { return xaBeLeafUtSar3Src(a1, fdef) }; return nil }()
	p0 := func() any {
		if ((!(u0 == nil)) && (!(alTruthy(xaBeLeafUtIsSarOpP(a1, fdef))))) {
			return alCons(u0, a1)
		} else if ((!(u1 == nil)) && (!(alTruthy(xaBeLeafUtIsSarOpP(a0, fdef))))) {
			return alCons(u1, a0)
		} else {
			return nil
		}
	}()
	if (p0 == nil) {
		return nil
	} else {
		iv1 := xaBeLeafUtIvOp(alHead(p0), rx, xlo, xhi, ivm, fdef, pAl)
		iv2 := xaBeLeafUtIvOp(alTail(p0), rx, xlo, xhi, ivm, fdef, pAl)
		if ((iv1 == nil) || (iv2 == nil)) {
			return nil
		} else {
			a := alHead(iv1)
			b := alTail(iv1)
			c := alHead(iv2)
			d := alTail(iv2)
			m1 := func() any {
				aa := xaBeLeafUtAbs(a)
				ab := xaBeLeafUtAbs(b)
				if (aa > ab) {
					return aa
				} else {
					return ab
				}
			}()
			m2 := func() any {
				ac := xaBeLeafUtAbs(c)
				ad := xaBeLeafUtAbs(d)
				if (ac > ad) {
					return ac
				} else {
					return ad
				}
			}()
			if (!((m1 <= 1000000000) && (m2 <= 1000000000) && ((m1 == 0) || (m2 <= alDiv(1000000000000000, m1))))) {
				return nil
			} else {
				p1 := (a * c)
				p2 := (a * d)
				p3 := (b * c)
				p4 := (b * d)
				mn1 := func() any { if (p1 < p2) { return p1 }; return p2 }()
				mn2 := func() any { if (p3 < p4) { return p3 }; return p4 }()
				mx1 := func() any { if (p1 > p2) { return p1 }; return p2 }()
				mx2 := func() any { if (p3 > p4) { return p3 }; return p4 }()
				return alCons(func() any { if (mn1 < mn2) { return mn1 }; return mn2 }(), func() any { if (mx1 > mx2) { return mx1 }; return mx2 }())
			}
		}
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
				} else if alEqual(op, "l.mul") {
					return xaBeLeafUtMulIv(nth(0, as), nth(1, as), rx, xlo, xhi, ivm, fdef, pAl)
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

// Try pairing a single `l.select` arm (`c1`, `wt1`, `ev-op`) with every dominating `br` bound in `dbs`.
// local
func xaBeLeafUtTryDomClamps(dbs any, c1 any, wt1 any, evOp any, insts any, n any, bdef any, fdef any, pAl any, uc any, aok any) any {
	if (dbs == nil) {
		return aok
	} else {
		return xaBeLeafUtTryDomClamps(
			alTail(dbs),
			c1,
			wt1,
			evOp,
			insts,
			n,
			bdef,
			fdef,
			pAl,
			uc,
			xaBeLeafUtTryClampEv(alHead(dbs), c1, wt1, evOp, insts, n, bdef, fdef, pAl, uc, aok),
		)
	}
}

// local
func xaBeLeafUtScanClamps(insts any, i any, n any, bdef any, fdef any, pAl any, uc any, dbs any, aok any) any {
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
			a3 := func() any { if (dbs == nil) { return a2 }; return xaBeLeafUtTryDomClamps(dbs, c2, nil, nth(2, as), insts, n, bdef, fdef, pAl, uc, a2) }()
			a4 := func() any { if (dbs == nil) { return a3 }; return xaBeLeafUtTryDomClamps(dbs, c2, true, nth(1, as), insts, n, bdef, fdef, pAl, uc, a3) }()
			return xaBeLeafUtScanClamps(insts, alWrap((i + 1)), n, bdef, fdef, pAl, uc, dbs, a4)
		} else {
			return xaBeLeafUtScanClamps(insts, alWrap((i + 1)), n, bdef, fdef, pAl, uc, dbs, aok)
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

// Propagate dominating single-pred `br` comparison bounds along `ord` into `db` (`bid -> list of (rx kind bound)`).
// local
func xaBeLeafUtPropEdge(tid any, bnd any, cur any, ic any, db any) any {
	if ((tid == nil) || (!(alGet(ic, tid) == 1)) || alHas(db, tid)) {
		return db
	} else {
		return alPut(db, tid, func() any { if (bnd == nil) { return cur }; return alCons(bnd, cur) }())
	}
}

// local
func xaBeLeafUtDomBnds(ord any, blks any, bi any, ic any, fdef any, pAl any, db any) any {
	if (ord == nil) {
		return db
	} else {
		b := alHead(ord)
		blk := alVecRef(blks, b)
		cur := alGet(db, b)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if (alEqual(top, "br") &&
			(xaListLen(ta) == 3) &&
			alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, ta)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, ta)), alSym("blk-ref"))) {
			cn := xaAirVOpArg1(nth(0, ta))
			bt := xaBeLeafUtCmpBound(cn, true, fdef, pAl)
			bf := xaBeLeafUtCmpBound(cn, nil, fdef, pAl)
			__th_1 := db
			__th_2 := xaBeLeafUtPropEdge(alGet(bi, nth(1, nth(1, ta))), bt, cur, ic, __th_1)
			__th_3 := xaBeLeafUtPropEdge(alGet(bi, nth(1, nth(2, ta))), bf, cur, ic, __th_2)
			return xaBeLeafUtDomBnds(alTail(ord), blks, bi, ic, fdef, pAl, __th_3)
		} else if (alEqual(top, "jump") &&
			(xaListLen(ta) == 1) &&
			alEq(xaAirVOpTag(nth(0, ta)), alSym("blk-ref"))) {
			return xaBeLeafUtDomBnds(
				alTail(ord),
				blks,
				bi,
				ic,
				fdef,
				pAl,
				xaBeLeafUtPropEdge(alGet(bi, nth(1, nth(0, ta))), nil, cur, ic, db),
			)
		} else {
			return xaBeLeafUtDomBnds(alTail(ord), blks, bi, ic, fdef, pAl, db)
		}
	}
}

// Collect Rule 6a + Rule 6b arith-ok vars across block `insts`.
// local
func xaBeLeafUtBlkAok(insts any, n any, fdef any, pAl any, uc any, dbs any, aok any) any {
	bdef := alHead(xaBeLeafUtScanInsts(insts, 0, n, map[any]any{}, map[any]any{}))
	aok1 := xaBeLeafUtScanClamps(insts, 0, n, bdef, fdef, pAl, uc, dbs, aok)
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
func xaBeLeafUtOrdAok(ord any, blks any, fdef any, pAl any, uc any, db any, aok any) any {
	if (ord == nil) {
		return aok
	} else {
		b := alHead(ord)
		insts := xaAirBlkInsts(alVecRef(blks, b))
		return xaBeLeafUtOrdAok(
			alTail(ord),
			blks,
			fdef,
			pAl,
			uc,
			db,
			xaBeLeafUtBlkAok(insts, alLen(insts), fdef, pAl, uc, alGet(db, b), aok),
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
		} else if (alHas(aok, dn) && alEqual(op, "l.mul") && (xaListLen(as) == 2)) {
			a0 := nth(0, as)
			a1 := nth(1, as)
			sr0 := func() any { if alEq(xaAirVOpTag(a0), alSym("var")) { return alGet(sarM, xaAirVOpArg1(a0)) }; return nil }()
			sr1 := func() any { if alEq(xaAirVOpTag(a1), alSym("var")) { return alGet(sarM, xaAirVOpArg1(a1)) }; return nil }()
			if ((!(sr0 == nil)) && (alTail(sr0) == 3)) {
				s1 := xaBeLeafUtScOp(a1, scM)
				if (s1 == nil) {
					return nil
				} else {
					return []any{
						xaAirMkInst(dI64, "l.mul", []any{alHead(sr0), s1}, nil, src, nil),
						alPut(scM, dn, alSym("scaled")),
						b01M,
						sarM,
						ubM,
					}
				}
			} else if ((!(sr1 == nil)) && (alTail(sr1) == 3)) {
				s0 := xaBeLeafUtScOp(a0, scM)
				if (s0 == nil) {
					return nil
				} else {
					return []any{
						xaAirMkInst(dI64, "l.mul", []any{s0, alHead(sr1)}, nil, src, nil),
						alPut(scM, dn, alSym("scaled")),
						b01M,
						sarM,
						ubM,
					}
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
			db := xaBeLeafUtDomBnds(ord, blks, bi, ic, alHead(sc), pAl, map[any]any{})
			aok := xaBeLeafUtOrdAok(ord, blks, alHead(sc), pAl, alTail(sc), db, map[any]any{})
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
				fn2 := xaBeLeafUntagMinClampAir(fn1)
				chk := xaAirVerifyModOpts(xaAirMkMod("untag_chk", nil, []any{fn2}, []any{"privileged"}), true)
				if alTruthy(alHead(chk)) {
					return fn2
				} else {
					return nil
				}
			}
		}
	}
}

// Build parameter-name set `pm` (`name -> t`) for an untagged `i64` leaf.
// local
func xaBeLeafNnzPmap(fps any, m any) any {
	if (fps == nil) {
		return m
	} else {
		return xaBeLeafNnzPmap(alTail(fps), alPut(m, xaAirVParamName(alHead(fps)), true))
	}
}

// True when every parameter name in `fps` appears in non-negative root set `nn`.
// local
func xaBeLeafNnzAllPsP(fps any, nn any) any {
	if (fps == nil) {
		return true
	} else if alHas(nn, xaAirVParamName(alHead(fps))) {
		return xaBeLeafNnzAllPsP(alTail(fps), nn)
	} else {
		return nil
	}
}

// True when every root name in `rks` belongs to entry parameter map `pm` (rejects non-param `select`/`fxxor`/imm leaves).
// local
func xaBeLeafNnzRootsInPmP(rks any, pm any) any {
	if (rks == nil) {
		return true
	} else if alHas(pm, alHead(rks)) {
		return xaBeLeafNnzRootsInPmP(alTail(rks), pm)
	} else {
		return nil
	}
}

// Find a conjunction `b1` var `cn` in `ks` of shape `(l.ge or_tree (i 0))` whose `l.or` leaves are EXACTLY the entry params `fps`.
// local
func xaBeLeafNnzFindGe0(ks any, fps any, pm any, bdef any) any {
	if (ks == nil) {
		return nil
	} else {
		cn := alHead(ks)
		ci := alGet(bdef, cn)
		if ((!(ci == nil)) &&
			alEqual(alStr(xaAirInstOp(ci)), "l.ge") &&
			(xaListLen(xaAirInstArgs(ci)) == 2) &&
			alEq(xaAirVOpTag(nth(0, xaAirInstArgs(ci))), alSym("var")) &&
			alEqual(nth(1, xaAirInstArgs(ci)), []any{alSym("imm-i"), 0}) &&
			alTruthy(func() any {
				nn := xaBeLeafUtOrRoots(
					[]any{xaAirVOpArg1(nth(0, xaAirInstArgs(ci)))},
					bdef,
					bdef,
					map[any]any{},
					map[any]any{},
				)
				return alAnd(xaBeLeafNnzAllPsP(fps, nn), func() any { return xaBeLeafNnzRootsInPmP(mapKeys(nn), pm) })
			}())) {
			return cn
		} else {
			return xaBeLeafNnzFindGe0(alTail(ks), fps, pm, bdef)
		}
	}
}

// Index param-vs-param `b <= a` comparisons in `ks` as `"b|a" -> cn`.
// local
func xaBeLeafNnzLeMap(ks any, pm any, bdef any, m any) any {
	if (ks == nil) {
		return m
	} else {
		cn := alHead(ks)
		ci := alGet(bdef, cn)
		if (ci == nil) {
			return xaBeLeafNnzLeMap(alTail(ks), pm, bdef, m)
		} else {
			op := alStr(xaAirInstOp(ci))
			as := xaAirInstArgs(ci)
			if (alEqual(op, "l.le") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				alHas(pm, xaAirVOpArg1(nth(0, as))) &&
				alHas(pm, xaAirVOpArg1(nth(1, as)))) {
				return xaBeLeafNnzLeMap(
					alTail(ks),
					pm,
					bdef,
					alPut(m, alCat(xaAirVOpArg1(nth(0, as)), alCat("|", xaAirVOpArg1(nth(1, as)))), cn),
				)
			} else if (alEqual(op, "l.ge") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				alHas(pm, xaAirVOpArg1(nth(0, as))) &&
				alHas(pm, xaAirVOpArg1(nth(1, as)))) {
				return xaBeLeafNnzLeMap(
					alTail(ks),
					pm,
					bdef,
					alPut(m, alCat(xaAirVOpArg1(nth(1, as)), alCat("|", xaAirVOpArg1(nth(0, as)))), cn),
				)
			} else {
				return xaBeLeafNnzLeMap(alTail(ks), pm, bdef, m)
			}
		}
	}
}

// Match `(b <= a) && (c <= a - b)` where `a, b, c` are entry params in `[0, 2^60-1]` and `a - b` is single-use.
// Returns `(list le-cn sub-vn sub-cn a b c)` or nil.
// local
func xaBeLeafNnzFindSubLe(ks any, pm any, lem any, bdef any, uc any) any {
	if (ks == nil) {
		return nil
	} else {
		cn := alHead(ks)
		ci := alGet(bdef, cn)
		if (ci == nil) {
			return xaBeLeafNnzFindSubLe(alTail(ks), pm, lem, bdef, uc)
		} else {
			op := alStr(xaAirInstOp(ci))
			as := xaAirInstArgs(ci)
			pr := func() any {
				if (alEqual(op, "l.le") &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alHas(pm, xaAirVOpArg1(nth(0, as)))) {
					return alCons(xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(1, as)))
				} else if (alEqual(op, "l.ge") &&
					(xaListLen(as) == 2) &&
					alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
					alHas(pm, xaAirVOpArg1(nth(1, as)))) {
					return alCons(xaAirVOpArg1(nth(1, as)), xaAirVOpArg1(nth(0, as)))
				} else {
					return nil
				}
			}()
			si := func() any { if ((!(pr == nil)) && alEqual(alGet(uc, alTail(pr)), 1)) { return alGet(bdef, alTail(pr)) }; return nil }()
			if ((!(si == nil)) &&
				alEqual(alStr(xaAirInstOp(si)), "l.sub") &&
				(xaListLen(xaAirInstArgs(si)) == 2) &&
				alEq(xaAirVOpTag(nth(0, xaAirInstArgs(si))), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, xaAirInstArgs(si))), alSym("var"))) {
				a := xaAirVOpArg1(nth(0, xaAirInstArgs(si)))
				b := xaAirVOpArg1(nth(1, xaAirInstArgs(si)))
				leCn := func() any { if (alHas(pm, a) && alHas(pm, b)) { return alGet(lem, alCat(b, alCat("|", a))) }; return nil }()
				if (!(leCn == nil)) {
					return []any{leCn, alTail(pr), cn, a, b, alHead(pr)}
				} else {
					return xaBeLeafNnzFindSubLe(alTail(ks), pm, lem, bdef, uc)
				}
			} else {
				return xaBeLeafNnzFindSubLe(alTail(ks), pm, lem, bdef, uc)
			}
		}
	}
}

// Rewrite single-block untagged conjunction under proven `0 <= param < 2^60`, dropping constant-true terms.
// local
func xaBeLeafNnzRwInsts(insts any, i any, n any, trues any, subM any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		src := xaAirInstSrc(ins)
		if ((!(dn == nil)) && alHas(trues, dn)) {
			return xaBeLeafNnzRwInsts(insts, alWrap((i + 1)), n, trues, subM, acc)
		} else if ((!(dn == nil)) && (!(subM == nil)) && alEqual(dn, nth(1, subM))) {
			return xaBeLeafNnzRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				trues,
				subM,
				alCons(xaAirMkInst(
					ds,
					"l.add",
					[]any{[]any{alSym("var"), nth(4, subM)}, []any{alSym("var"), nth(5, subM)}},
					nil,
					src,
					nil,
				), acc),
			)
		} else if ((!(dn == nil)) && (!(subM == nil)) && alEqual(dn, nth(2, subM))) {
			return xaBeLeafNnzRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				trues,
				subM,
				alCons(xaAirMkInst(
					ds,
					"l.le",
					[]any{[]any{alSym("var"), nth(1, subM)}, []any{alSym("var"), nth(3, subM)}},
					nil,
					src,
					nil,
				), acc),
			)
		} else if ((!(dn == nil)) &&
			alEqual(op, "l.zext") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alHas(trues, xaAirVOpArg1(nth(1, as)))) {
			return xaBeLeafNnzRwInsts(insts, alWrap((i + 1)), n, alPut(trues, dn, true), subM, acc)
		} else if ((!(dn == nil)) &&
			alEqual(op, "l.and") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
			t0 := alHas(trues, xaAirVOpArg1(nth(0, as)))
			t1 := alHas(trues, xaAirVOpArg1(nth(1, as)))
			if (alTruthy(t0) && alTruthy(t1)) {
				return xaBeLeafNnzRwInsts(
					insts,
					alWrap((i + 1)),
					n,
					alPut(trues, dn, true),
					subM,
					alCons(xaAirMkInst(
						ds,
						"l.or",
						[]any{[]any{alSym("imm-i"), 1}, []any{alSym("imm-i"), 0}},
						nil,
						src,
						nil,
					), acc),
				)
			} else if alTruthy(t0) {
				return xaBeLeafNnzRwInsts(
					insts,
					alWrap((i + 1)),
					n,
					trues,
					subM,
					alCons(xaAirMkInst(ds, "l.or", []any{nth(1, as), []any{alSym("imm-i"), 0}}, nil, src, nil), acc),
				)
			} else if alTruthy(t1) {
				return xaBeLeafNnzRwInsts(
					insts,
					alWrap((i + 1)),
					n,
					trues,
					subM,
					alCons(xaAirMkInst(ds, "l.or", []any{nth(0, as), []any{alSym("imm-i"), 0}}, nil, src, nil), acc),
				)
			} else {
				return xaBeLeafNnzRwInsts(insts, alWrap((i + 1)), n, trues, subM, alCons(ins, acc))
			}
		} else {
			return xaBeLeafNnzRwInsts(insts, alWrap((i + 1)), n, trues, subM, alCons(ins, acc))
		}
	}
}

// Match clamp `(l.select c_hi (i 0) (l.select c_lo (i C) expr))` (or 1-sided) and return `(list sel-lo-vn C expr-vn y-vn M)` or nil
// when `y <= M => expr >= C` holds without 64-bit signed overflow for all 61-bit fixnums `y in [-2^60, 2^60-1]`.
// local
func xaBeLeafMcMatchClamp(vn any, bdef any) any {
	si := alGet(bdef, vn)
	if (!((!(si == nil)) &&
		alEqual(alStr(xaAirInstOp(si)), "l.select") &&
		(xaListLen(xaAirInstArgs(si)) == 3))) {
		return nil
	} else {
		as := xaAirInstArgs(si)
		a1 := nth(1, as)
		a2 := nth(2, as)
		loVn := func() any {
			if (alEqual(a1, []any{alSym("imm-i"), 0}) && alEq(xaAirVOpTag(a2), alSym("var"))) {
				return xaAirVOpArg1(a2)
			} else if (alEqual(a2, []any{alSym("imm-i"), 0}) && alEq(xaAirVOpTag(a1), alSym("var"))) {
				return xaAirVOpArg1(a1)
			} else {
				return nil
			}
		}()
		li := func() any { if (loVn == nil) { return nil }; return alGet(bdef, loVn) }()
		if (!((!(li == nil)) &&
			alEqual(alStr(xaAirInstOp(li)), "l.select") &&
			(xaListLen(xaAirInstArgs(li)) == 3))) {
			return nil
		} else {
			la := xaAirInstArgs(li)
			cv := func() any { if alEq(xaAirVOpTag(nth(0, la)), alSym("var")) { return alGet(bdef, xaAirVOpArg1(nth(0, la))) }; return nil }()
			cop := func() any { if (cv == nil) { return "" }; return alStr(xaAirInstOp(cv)) }()
			cas := func() any { if (cv == nil) { return nil }; return xaAirInstArgs(cv) }()
			ym := func() any {
				if (alEqual(cop, "l.le") &&
					(xaListLen(cas) == 2) &&
					alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i"))) {
					return alCons(xaAirVOpArg1(nth(0, cas)), xaAirVOpArg1(nth(1, cas)))
				} else if (alEqual(cop, "l.lt") &&
					(xaListLen(cas) == 2) &&
					alEq(xaAirVOpTag(nth(0, cas)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i"))) {
					return alCons(xaAirVOpArg1(nth(0, cas)), (xaAirVOpArg1(nth(1, cas)) - 1))
				} else {
					return nil
				}
			}()
			if ((!(ym == nil)) &&
				alEq(xaAirVOpTag(nth(1, la)), alSym("imm-i")) &&
				alEq(xaAirVOpTag(nth(2, la)), alSym("var"))) {
				return []any{loVn, xaAirVOpArg1(nth(1, la)), xaAirVOpArg1(nth(2, la)), alHead(ym), alTail(ym)}
			} else {
				return nil
			}
		}
	}
}

// True when `ev` is `(l.sar (l.sub (i K) y) (i S))` with `S in 0..60`, `|K| <= 1e12`, and `(K - M) >> S >= C` (monotone decreasing in `y`).
// local
func xaBeLeafMcSarGeP(ev any, y any, m any, c any, bdef any) any {
	ei := alGet(bdef, ev)
	if (!((!(ei == nil)) &&
		alEqual(alStr(xaAirInstOp(ei)), "l.sar") &&
		(xaListLen(xaAirInstArgs(ei)) == 2) &&
		alEq(xaAirVOpTag(nth(0, xaAirInstArgs(ei))), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, xaAirInstArgs(ei))), alSym("imm-i")))) {
		return nil
	} else {
		s := xaAirVOpArg1(nth(1, xaAirInstArgs(ei)))
		di := alGet(bdef, xaAirVOpArg1(nth(0, xaAirInstArgs(ei))))
		if ((s >= 0) &&
			(s <= 30) &&
			(!(di == nil)) &&
			alEqual(alStr(xaAirInstOp(di)), "l.sub") &&
			(xaListLen(xaAirInstArgs(di)) == 2) &&
			alEq(xaAirVOpTag(nth(0, xaAirInstArgs(di))), alSym("imm-i")) &&
			alEqual(nth(1, xaAirInstArgs(di)), []any{alSym("var"), y})) {
			k := xaAirVOpArg1(nth(0, xaAirInstArgs(di)))
			return ((k >= -1000000000000) &&
				(k <= 1000000000000) &&
				(m >= -1000000000000) &&
				(m <= 1000000000000) &&
				((k - m) >= 0) &&
				(alShr((k - m), s) >= c))
		} else {
			return nil
		}
	}
}

// Proven upper bound `hi` for a clamped variable `vn` of shape `(select (x >= H) 0 (select (x <= L) C expr))`, or nil.
// local
func xaBeLeafMcClampHi(vn any, bdef any) any {
	si := alGet(bdef, vn)
	mc := xaBeLeafMcMatchClamp(vn, bdef)
	if ((si == nil) ||
		(mc == nil) ||
		(!(alEqual(nth(1, xaAirInstArgs(si)), []any{alSym("imm-i"), 0})))) {
		return nil
	} else {
		sa := xaAirInstArgs(si)
		cv := func() any { if alEq(xaAirVOpTag(nth(0, sa)), alSym("var")) { return alGet(bdef, xaAirVOpArg1(nth(0, sa))) }; return nil }()
		cop := func() any { if (cv == nil) { return "" }; return alStr(xaAirInstOp(cv)) }()
		cas := func() any { if (cv == nil) { return nil }; return xaAirInstArgs(cv) }()
		c := nth(1, mc)
		ev := nth(2, mc)
		x := nth(3, mc)
		l := nth(4, mc)
		h := func() any {
			if (alEqual(cop, "l.ge") &&
				(xaListLen(cas) == 2) &&
				alEqual(nth(0, cas), []any{alSym("var"), x}) &&
				alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i"))) {
				return xaAirVOpArg1(nth(1, cas))
			} else if (alEqual(cop, "l.gt") &&
				(xaListLen(cas) == 2) &&
				alEqual(nth(0, cas), []any{alSym("var"), x}) &&
				alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i"))) {
				return (xaAirVOpArg1(nth(1, cas)) + 1)
			} else {
				return nil
			}
		}()
		if ((h == nil) || (c < 0) || (l >= h) || ((h - l) < 1) || ((h - l) > 1000000)) {
			return nil
		} else {
			ei := alGet(bdef, ev)
			eop := func() any { if (ei == nil) { return "" }; return alStr(xaAirInstOp(ei)) }()
			eas := func() any { if (ei == nil) { return nil }; return xaAirInstArgs(ei) }()
			eHi := func() any {
				if (alEqual(eop, "l.add") &&
					(xaListLen(eas) == 2) &&
					alEq(xaAirVOpTag(nth(0, eas)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, eas)), alSym("var"))) {
					v0 := xaAirVOpArg1(nth(0, eas))
					v1 := xaAirVOpArg1(nth(1, eas))
					s0 := alGet(bdef, v0)
					s1 := alGet(bdef, v1)
					pr := func() any {
						if ((!(s0 == nil)) &&
							alEqual(alStr(xaAirInstOp(s0)), "l.shl") &&
							alEqual(nth(0, xaAirInstArgs(s0)), []any{alSym("var"), v1}) &&
							alEq(xaAirVOpTag(nth(1, xaAirInstArgs(s0))), alSym("imm-i"))) {
							return alCons(v1, xaAirVOpArg1(nth(1, xaAirInstArgs(s0))))
						} else if ((!(s1 == nil)) &&
							alEqual(alStr(xaAirInstOp(s1)), "l.shl") &&
							alEqual(nth(0, xaAirInstArgs(s1)), []any{alSym("var"), v0}) &&
							alEq(xaAirVOpTag(nth(1, xaAirInstArgs(s1))), alSym("imm-i"))) {
							return alCons(v0, xaAirVOpArg1(nth(1, xaAirInstArgs(s1))))
						} else {
							return nil
						}
					}()
					di := func() any { if (pr == nil) { return nil }; return alGet(bdef, alHead(pr)) }()
					if ((!(pr == nil)) &&
						(alTail(pr) >= 1) &&
						(alTail(pr) <= 20) &&
						(!(di == nil)) &&
						alEqual(alStr(xaAirInstOp(di)), "l.sub") &&
						alEqual(nth(0, xaAirInstArgs(di)), []any{alSym("imm-i"), h}) &&
						alEqual(nth(1, xaAirInstArgs(di)), []any{alSym("var"), x})) {
						return ((h - (l + 1)) * (alWrap(alShl(1, alTail(pr))) + 1))
					} else {
						return nil
					}
				} else if (alEqual(eop, "l.mul") &&
					(xaListLen(eas) == 2) &&
					alEq(xaAirVOpTag(nth(0, eas)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, eas)), alSym("imm-i"))) {
					di := alGet(bdef, xaAirVOpArg1(nth(0, eas)))
					k := xaAirVOpArg1(nth(1, eas))
					if ((k >= 0) &&
						(k <= 1000000) &&
						(!(di == nil)) &&
						alEqual(alStr(xaAirInstOp(di)), "l.sub") &&
						alEqual(nth(0, xaAirInstArgs(di)), []any{alSym("imm-i"), h}) &&
						alEqual(nth(1, xaAirInstArgs(di)), []any{alSym("var"), x})) {
						return ((h - (l + 1)) * k)
					} else {
						return nil
					}
				} else if alTruthy(xaBeLeafMcSarGeP(ev, x, l, 0, bdef)) {
					di := alGet(bdef, xaAirVOpArg1(nth(0, eas)))
					s := xaAirVOpArg1(nth(1, eas))
					k := xaAirVOpArg1(nth(0, xaAirInstArgs(di)))
					if (k == h) {
						return alShr((h - (l + 1)), s)
					} else {
						return nil
					}
				} else {
					return nil
				}
			}()
			if ((!(eHi == nil)) && (eHi <= c)) {
				return c
			} else {
				return nil
			}
		}
	}
}

// Rewrite a single-block untagged leaf returning `min(A, B)` to drop a redundant upper clamp `B_lo = (select (y <= M) C expr)`
// when `A <= C` is proven and `y <= M => expr >= C` without overflow across all 61-bit fixnums.
// local
func xaBeLeafMcRwInsts(insts any, i any, n any, dropVn any, replVn any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if alEqual(dn, dropVn) {
			return xaBeLeafMcRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				dropVn,
				replVn,
				alCons(xaAirMkInst(
					ds,
					"l.or",
					[]any{[]any{alSym("var"), replVn}, []any{alSym("imm-i"), 0}},
					nil,
					xaAirInstSrc(ins),
					nil,
				), acc),
			)
		} else {
			return xaBeLeafMcRwInsts(insts, alWrap((i + 1)), n, dropVn, replVn, alCons(ins, acc))
		}
	}
}

// local
func xaBeLeafUntagMinClampAir(fn any) any {
	blks := xaAirFnBlocks(fn)
	if (!(alLen(blks) == 1)) {
		return fn
	} else {
		blk := alVecRef(blks, 0)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if (!(alEqual(top, "ret") && (xaListLen(ta) == 1) && alEq(xaAirVOpTag(alHead(ta)), alSym("var")))) {
			return fn
		} else {
			rv := xaAirVOpArg1(alHead(ta))
			insts := xaAirBlkInsts(blk)
			n := alLen(insts)
			sc := xaBeLeafUtScanInsts(insts, 0, n, map[any]any{}, map[any]any{})
			bdef := alHead(sc)
			uc := xaBeLeafUtAddUc(ta, alTail(sc))
			ri := alGet(bdef, rv)
			if (!((!(ri == nil)) &&
				alEqual(alStr(xaAirInstOp(ri)), "l.select") &&
				(xaListLen(xaAirInstArgs(ri)) == 3) &&
				alEq(xaAirVOpTag(nth(0, xaAirInstArgs(ri))), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, xaAirInstArgs(ri))), alSym("var")) &&
				alEq(xaAirVOpTag(nth(2, xaAirInstArgs(ri))), alSym("var")))) {
				return fn
			} else {
				ra := xaAirInstArgs(ri)
				cvn := xaAirVOpArg1(nth(0, ra))
				a := xaAirVOpArg1(nth(1, ra))
				b := xaAirVOpArg1(nth(2, ra))
				ci := alGet(bdef, cvn)
				cop := func() any { if (ci == nil) { return "" }; return alStr(xaAirInstOp(ci)) }()
				cas := func() any { if (ci == nil) { return nil }; return xaAirInstArgs(ci) }()
				minP := ((!(alEqual(a, b))) &&
					alEqual(alGet(uc, cvn), 1) &&
					(((alEqual(cop, "l.lt") || alEqual(cop, "l.le")) &&
							alEqual(nth(0, cas), []any{alSym("var"), a}) &&
							alEqual(nth(1, cas), []any{alSym("var"), b})) ||
						((alEqual(cop, "l.gt") || alEqual(cop, "l.ge")) &&
							alEqual(nth(0, cas), []any{alSym("var"), b}) &&
							alEqual(nth(1, cas), []any{alSym("var"), a}))))
				ha := func() any { if (alTruthy(minP) && alEqual(alGet(uc, b), 2)) { return xaBeLeafMcClampHi(a, bdef) }; return nil }()
				mb := func() any { if (!(ha == nil)) { return xaBeLeafMcMatchClamp(b, bdef) }; return nil }()
				hitB := func() any {
					if ((!(mb == nil)) &&
						alEqual(alGet(uc, nth(0, mb)), 1) &&
						(ha <= nth(1, mb)) &&
						alTruthy(xaBeLeafMcSarGeP(nth(2, mb), nth(3, mb), nth(4, mb), nth(1, mb), bdef))) {
						return alCons(nth(0, mb), nth(2, mb))
					} else {
						return nil
					}
				}()
				hb := func() any { if (alTruthy(minP) && (hitB == nil) && alEqual(alGet(uc, a), 2)) { return xaBeLeafMcClampHi(b, bdef) }; return nil }()
				ma := func() any { if (!(hb == nil)) { return xaBeLeafMcMatchClamp(a, bdef) }; return nil }()
				hit := func() any {
					if (!(hitB == nil)) {
						return hitB
					} else if ((!(ma == nil)) &&
						alEqual(alGet(uc, nth(0, ma)), 1) &&
						(hb <= nth(1, ma)) &&
						alTruthy(xaBeLeafMcSarGeP(nth(2, ma), nth(3, ma), nth(4, ma), nth(1, ma), bdef))) {
						return alCons(nth(0, ma), nth(2, ma))
					} else {
						return nil
					}
				}()
				if (hit == nil) {
					return fn
				} else {
					ni := xaAirListToVec(xaBeLeafMcRwInsts(insts, 0, n, alHead(hit), alTail(hit), nil))
					nblk := xaAirMkBlk(0, xaAirBlkName(blk), xaAirBlkParams(blk), ni, tm, xaAirBlkAttrs(blk))
					nblks := xaAirListToVec([]any{nblk})
					fn0 := xaAirMkFn(
						xaAirFnName(fn),
						xaAirFnParams(fn),
						xaAirFnRets(fn),
						0,
						0,
						nblks,
						nil,
						nil,
						nil,
						xaAirFnAttrs(fn),
					)
					fn1 := xaAirOptDceFn(xaAirOptLFnCore(xaAirOptRebuildFn(fn0, nblks)))
					chk := xaAirVerifyModOpts(xaAirMkMod("untag_mc_chk", nil, []any{fn1}, []any{"privileged"}), true)
					if alTruthy(alHead(chk)) {
						return fn1
					} else {
						return fn
					}
				}
			}
		}
	}
}

// Specialize a single-block untagged `i64 -> i64` leaf whose return is an AND-conjunction requiring every param `>= 0`
// (so any negative arg returns `0` in the caller's entry guard, and inside the hot body every param lies in `[0, 2^60-1]`).
// Also rewrites `(b <= a) && (c <= a - b)` -> `(b + c <= a)` (zero overflow since `b + c <= 2^61 - 2 < 2^63`). Returns new fn or nil.
func xaBeLeafUntagNnzAir(fn any) any {
	blks := xaAirFnBlocks(fn)
	fps := xaAirFnParams(fn)
	if ((!(alLen(blks) == 1)) || (fps == nil)) {
		return nil
	} else {
		blk := alVecRef(blks, 0)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if (!(alEqual(top, "ret") && (xaListLen(ta) == 1) && alEq(xaAirVOpTag(alHead(ta)), alSym("var")))) {
			return nil
		} else {
			rv := xaAirVOpArg1(alHead(ta))
			insts := xaAirBlkInsts(blk)
			n := alLen(insts)
			sc := xaBeLeafUtScanInsts(insts, 0, n, map[any]any{}, map[any]any{})
			bdef := alHead(sc)
			uc := xaBeLeafUtAddUc(ta, alTail(sc))
			cs := xaBeLeafUtAndCs([]any{rv}, rv, bdef, uc, map[any]any{})
			ks := mapKeys(cs)
			pm := xaBeLeafNnzPmap(fps, map[any]any{})
			nnC := func() any { if (alLen(cs) >= 2) { return xaBeLeafNnzFindGe0(ks, fps, pm, bdef) }; return nil }()
			if (nnC == nil) {
				return nil
			} else {
				lem := xaBeLeafNnzLeMap(ks, pm, bdef, map[any]any{})
				subM := xaBeLeafNnzFindSubLe(ks, pm, lem, bdef, uc)
				trues0 := alPut(map[any]any{}, nnC, true)
				trues := func() any { if (subM == nil) { return trues0 }; return alPut(trues0, nth(0, subM), true) }()
				ni := xaAirListToVec(xaBeLeafNnzRwInsts(insts, 0, n, trues, subM, nil))
				nblk := xaAirMkBlk(0, xaAirBlkName(blk), xaAirBlkParams(blk), ni, tm, xaAirBlkAttrs(blk))
				nblks := xaAirListToVec([]any{nblk})
				fn0 := xaAirMkFn(xaAirFnName(fn), fps, xaAirFnRets(fn), 0, 0, nblks, nil, nil, nil, xaAirFnAttrs(fn))
				fn1 := xaAirOptDceFn(xaAirOptLFnCore(xaAirOptRebuildFn(fn0, nblks)))
				chk := xaAirVerifyModOpts(xaAirMkMod("untag_nnz_chk", nil, []any{fn1}, []any{"privileged"}), true)
				if alTruthy(alHead(chk)) {
					return fn1
				} else {
					return nil
				}
			}
		}
	}
}

// Try compiling an untagged x86-64 leaf clone; returns `(cons mir nn-zero-p)` (preferring `nn-zero` when proven
// and `params <= 5`, matching the freestanding `nn-fast-p` entry filter) or nil.
func xaBeX64LeafUntagCloneTryEx(d any, flbl any, idx any, td any) any {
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
			nnz := func() any { if (xaListLen(params) <= 5) { return xaBeLeafUntagNnzAir(lfn) }; return nil }()
			clNnz := func() any { if (nnz == nil) { return nil }; return xaBeX64LeafCompileCloneOpts(nnz, flbl, cSym, params, "void", nil, td, true) }()
			if (!(clNnz == nil)) {
				return alCons(clNnz, true)
			} else {
				cl := xaBeX64LeafCompileCloneOpts(lfn, flbl, cSym, params, "void", nil, td, true)
				if (cl == nil) {
					return nil
				} else {
					return alCons(cl, nil)
				}
			}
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

