// [Alien pure view (go) | 247 fns, 0 structs | 0 effectful]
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
func alApply(fn any, args any) any { _ = args; return fn }

// Verifies a signed 32-bit relocation fits in `i32`, formatting the label name only on overflow to keep the hot path allocation-free.
// local
func xaChkI32Lbl(n int64, lbl any) any {
	if ((n >= -2147483648) && (n <= 2147483647)) {
		return n
	} else {
		panic(alCat("32-bit immediate/disp/rel out of range: ", xaGasLbl(lbl)))
	}
}

// Compute the encoded byte length of ModR/M + optional SIB (rsp/r12) + disp0/8/32 tail.
func xaMemTailLen(base int64, disp int64) int64 {
	bl := (base & 7)
	sib := func() any { if (bl == 4) { return 1 }; return 0 }()
	if ((disp == 0) && (!(bl == 5))) {
		return alWrap((1 + sib))
	} else if ((disp >= -128) && (disp <= 127)) {
		return alWrap((2 + sib))
	} else {
		return alWrap((5 + sib))
	}
}

// Extract the optional 5th-element displacement from an indexed SIB IR instruction (default 0).
func xaIdxDisp(ins []any) int64 {
	t4 := alTail(alTail(alTail(alTail(ins))))
	if pairp(t4) {
		return alHead(t4)
	} else {
		return 0
	}
}

// Compute ModR/M + SIB + disp0/8/32 tail length for indexed SIB instructions (handling rbp/r13 disp0).
func xaIdxDispTailLen(base int64, disp int64) int64 {
	bl := (base & 7)
	if ((disp == 0) && (!(bl == 5))) {
		return 2
	} else if ((disp >= -128) && (disp <= 127)) {
		return 3
	} else {
		return 6
	}
}

// Compute bytes (0..7) needed to align an offset or vaddr up to an 8-byte boundary.
func xaAlign8Pad(n int64) int64 {
	return (alWrap((0 - n)) & 7)
}

// Compute bytes (0..15) needed to align an offset or vaddr up to a 16-byte boundary.
func xaAlign16Pad(n int64) int64 {
	return (alWrap((0 - n)) & 15)
}

// Compute bytes (0..31) needed to align an offset up to a 32-byte boundary.
func xaAlign32Pad(n int64) int64 {
	return (alWrap((0 - n)) & 31)
}

// Compute bytes (0..63) needed to align an offset up to a 64-byte L1I/op-cache line boundary.
func xaAlign64Pad(n int64) int64 {
	return (alWrap((0 - n)) & 63)
}

// Padding of an `align32` (191) or `align64` (267): explicit byte count `(op n)` from a relaxer, else pad of pos.
func xaAlignOpPad(ins any, pos int64, mask int64) int64 {
	if pairp(alTail(ins)) {
		return nth(1, ins)
	} else {
		return (alWrap((0 - pos)) & mask)
	}
}

// Return exact encoded x86-64 machine-code byte length of any IR instruction (must match xa-enc-inst-raw).
func xaInstSize(ins any, pos any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 0:
		return 0
	case 2, 14, 261:
		return alWrap((2 + xaMemTailLen(nth(2, ins), nth(3, ins))))
	case 3, 39:
		return alWrap((2 + xaMemTailLen(nth(1, ins), nth(2, ins))))
	case 135:
		return alWrap((func() any { if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) { return 2 }; return 1 }() + xaMemTailLen(nth(2, ins), nth(3, ins))))
	case 136:
		return alWrap((func() any { if ((nth(3, ins) >= 8) || (nth(1, ins) >= 8)) { return 2 }; return 1 }() + xaMemTailLen(nth(1, ins), nth(2, ins))))
	case 137:
		if (nth(1, ins) >= 8) {
			return 4
		} else {
			return 3
		}
	case 183, 263:
		return 4
	case 138:
		if (nth(1, ins) >= 8) {
			return 3
		} else {
			return 2
		}
	case 207:
		return 3
	case 4:
		return xaMovriSize(nth(1, ins), nth(2, ins))
	case 5:
		return 6
	case 6, 8, 52, 53, 54, 68, 75, 228, 231, 233, 234, 243:
		return 2
	case 7, 9, 69, 79, 80, 92, 93:
		return 5
	case 10, 11, 12, 31, 32, 33:
		return xaAluriSize(nth(1, ins), nth(2, ins))
	case 266:
		return xaAdd32riSize(nth(1, ins), nth(2, ins))
	case 13:
		return xaTestriSize(nth(1, ins), nth(2, ins))
	case 15, 16, 17:
		return 7
	case 18, 19:
		return alWrap((1 + xaRegHi(nth(1, ins))))
	case 20:
		return xaPushiSize(nth(1, ins))
	case 21, 227, 229, 230, 232, 237:
		return 1
	case 34, 35, 36:
		return xaShiftriSize(nth(2, ins))
	case 37, 76, 78, 139, 235, 236:
		return 4
	case 189:
		return 5
	case 38, 143, 245:
		return alWrap((3 + xaMemTailLen(nth(2, ins), nth(3, ins))))
	case 40, 246:
		return alWrap((3 + xaIdxDispTailLen(nth(2, ins), xaIdxDisp(ins))))
	case 41, 43, 45, 188, 190, 248:
		return alWrap((2 + xaIdxDispTailLen(nth(1, ins), xaIdxDisp(ins))))
	case 42, 44, 187, 247:
		return alWrap((2 + xaIdxDispTailLen(nth(2, ins), xaIdxDisp(ins))))
	case 196, 197, 210, 211:
		return xaXidxSize(ins)
	case 215, 216, 225:
		return 5
	case 226:
		return 6
	case 217, 218, 219, 222, 224, 221, 223:
		if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) {
			return 5
		} else {
			return 4
		}
	case 220:
		if (nth(1, ins) >= 8) {
			return 6
		} else {
			return 5
		}
	case 46, 47:
		return 8
	case 48:
		return alLen(nth(1, ins))
	case 49:
		return nth(1, ins)
	case 50:
		return xaAlign8Pad(pos)
	case 51:
		return xaAlign16Pad(pos)
	case 191:
		return xaAlignOpPad(ins, pos, 31)
	case 267:
		return xaAlignOpPad(ins, pos, 63)
	case 59, 60:
		return alWrap((2 + xaRegHi(nth(1, ins))))
	case 70, 71:
		return 9
	case 72, 74:
		return alWrap((4 + xaMemTailLen(nth(1, ins), nth(2, ins))))
	case 73:
		return alWrap((3 + xaMemTailLen(nth(1, ins), nth(2, ins))))
	case 77:
		return xaImm8Or32Size(nth(3, ins))
	case 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 94, 99, 100, 101, 102, 116, 117, 118, 119, 168:
		if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) {
			return 5
		} else {
			return 4
		}
	case 81, 95, 97, 114:
		tl := xaMemTailLen(nth(2, ins), nth(3, ins))
		if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) {
			return alWrap((4 + tl))
		} else {
			return alWrap((3 + tl))
		}
	case 96, 98, 115, 151:
		tl := xaMemTailLen(nth(1, ins), nth(2, ins))
		if ((nth(1, ins) >= 8) || (nth(3, ins) >= 8)) {
			return alWrap((4 + tl))
		} else {
			return alWrap((3 + tl))
		}
	case 103:
		return 2
	case 104, 105, 186:
		return 3
	case 106, 111, 121, 126, 127, 134:
		return alWrap((4 + xaMemTailLen(nth(2, ins), nth(3, ins))))
	case 107, 122, 128:
		return alWrap((4 + xaMemTailLen(nth(1, ins), nth(2, ins))))
	case 108, 109, 110, 113, 123, 124, 125, 129, 130, 131, 132, 133, 161, 162:
		return 5
	case 112, 253, 254, 255, 257, 258, 264, 270:
		return 6
	case 265:
		return 7
	case 120:
		return alWrap((2 + xaIdxDispTailLen(nth(2, ins), xaIdxDisp(ins))))
	case 140:
		if (nth(2, ins) >= 4) {
			return 4
		} else {
			return 3
		}
	case 141:
		if (nth(1, ins) >= 4) {
			return 4
		} else {
			return 3
		}
	case 142:
		return alWrap((6 + xaMemTailLen(nth(1, ins), nth(2, ins))))
	case 144:
		return alWrap((func() any { if ((nth(1, ins) >= 8) || (nth(3, ins) >= 8)) { return 3 }; return 2 }() + xaMemTailLen(nth(1, ins), nth(2, ins))))
	case 145:
		if (nth(1, ins) == 32) {
			return 3
		} else {
			return 4
		}
	case 148:
		return alWrap((2 + xaIdxDispTailLen(nth(2, ins), nth(5, ins))))
	case 150:
		return 13
	case 152, 153, 154, 158, 159, 160, 179, 181, 184, 185, 192, 193, 194, 195, 199, 201, 203, 204, 205, 206, 208, 209, 240, 241, 242:
		if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) {
			return 5
		} else {
			return 4
		}
	case 180:
		if (nth(1, ins) >= 8) {
			return 9
		} else {
			return 8
		}
	case 164, 165, 166, 167, 172, 173, 174, 175, 176, 177, 178, 212, 213, 214, 249, 250, 251, 252, 256, 259, 260, 268, 269, 271, 272:
		return 5
	case 169, 170, 198, 200, 202:
		if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) {
			return 4
		} else {
			return 3
		}
	case 171:
		return alWrap((4 + xaMemTailLen(nth(2, ins), nth(3, ins))))
	case 155, 156, 239:
		if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) {
			return 6
		} else {
			return 5
		}
	case 157, 262:
		if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) {
			return 7
		} else {
			return 6
		}
	case 163:
		if ((nth(1, ins) >= 8) || (nth(2, ins) >= 8)) {
			return 3
		} else {
			return 2
		}
	case 238:
		if (nth(1, ins) >= 8) {
			return 3
		} else {
			return 2
		}
	case 1, 22, 23, 24, 25, 26, 27, 28, 29, 30, 55, 56, 57, 58, 61, 62, 63, 64, 65, 66, 67, 182, 244:
		return 3
	default:
		return xaX64MirUnknownErr(alHead(ins))
	}
}

// Return encoded byte size of push imm (2 bytes for i8, 5 bytes for i32).
func xaPushiSize(imm any) any {
	if alTruthy(xaI8Fits(imm)) {
		return 2
	} else {
		return 5
	}
}

// Return exact byte size of mov-ri: 5/6 (u32 zero-ext), 7 (sign-ext i32), or 10 (full movabs i64).
func xaMovriSize(dst any, imm any) any {
	if alTruthy(xaU32Fits(imm)) {
		return alWrap((5 + xaRegHi(dst)))
	} else if alTruthy(xaI32Fits(imm)) {
		return 7
	} else {
		return 10
	}
}

// Return exact byte size of test-ri: compact 8-bit test for 0..127, else 7-byte REX.W test imm32.
func xaTestriSize(dst any, imm any) any {
	if ((imm >= 0) && (imm <= 127)) {
		return xaTestri8Size(dst)
	} else {
		return 7
	}
}

// Return exact byte size of compact 8-bit test r8, imm8 (2 for al, 3 for cl/dl/bl, 4 with REX).
func xaTestri8Size(dst any) any {
	if (dst == 0) {
		return 2
	} else if (dst <= 3) {
		return 3
	} else {
		return 4
	}
}

// Size immediate encodings with ModR/M and either a sign-extended byte or a full imm32.
func xaImm8Or32Size(imm any) any {
	if alTruthy(xaI8Fits(imm)) {
		return 4
	} else {
		return 7
	}
}

// Wide immediates targeting RAX can use the accumulator opcode without a ModR/M byte.
func xaAluriSize(dst any, imm any) any {
	if alTruthy(xaI8Fits(imm)) {
		return 4
	} else if (dst == 0) {
		return 6
	} else {
		return 7
	}
}

// x86 has an implicit-one immediate shift encoding that omits the count byte.
func xaShiftriSize(cnt any) any {
	if (cnt == 1) {
		return 3
	} else {
		return 4
	}
}

// Map register-register ALU/compare/test IR opcodes to their primary x86-64 opcode byte.
func xaAluRrOpcode(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 23:
		return 1
	case 25:
		return 9
	case 29:
		return 17
	case 30:
		return 25
	case 26:
		return 33
	case 24:
		return 41
	case 27:
		return 49
	case 22:
		return 57
	case 28:
		return 133
	default:
		return 137
	}
}

// Map register-immediate ALU IR opcodes to their ModR/M /reg opcode extension (0..7).
func xaAluRiExt(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 11:
		return 0
	case 32:
		return 1
	case 31:
		return 4
	case 12:
		return 5
	case 33:
		return 6
	default:
		return 7
	}
}

// Map unary/wide-mul/div IR opcodes (61..66) to their 0xF7 ModR/M /reg extension (2..7).
func xaUnaryExt(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 62:
		return 2
	case 61:
		return 3
	case 63:
		return 4
	case 64:
		return 5
	case 65:
		return 6
	default:
		return 7
	}
}

// Map shift IR opcodes (shl/shr/sar) to their 0xC1/0xD3 ModR/M /reg extension (4/5/7).
func xaShiftExt(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 34:
		return 4
	case 35:
		return 5
	default:
		return 7
	}
}

// Linearly looks up a key in a small `(key . val)` alist (returning `nil` if absent) so small functions avoid hash-map allocation.
func xaAlistGetVal(k any, xs any) any {
	if (xs == nil) {
		return nil
	} else {
		e := alHead(xs)
		if alEqual(alHead(e), k) {
			return alTail(e)
		} else {
			return xaAlistGetVal(k, alTail(xs))
		}
	}
}

// Looks up a label in a polymorphic table (`nil`, small alist, or hash map), returning its bound value or `nil`.
func xaLblGetVal(lbl any, tbl any) any {
	if (tbl == nil) {
		return nil
	} else if pairp(tbl) {
		return xaAlistGetVal(lbl, tbl)
	} else {
		return alGet(tbl, lbl)
	}
}

// Resolve a label's virtual address from the symbol table or abort on an undefined label.
func xaLookupLabel(lbl any, tbl any) any {
	dst := xaLblGetVal(lbl, tbl)
	if (dst == nil) {
		panic(alCat("Unknown x86 label: ", xaGasLbl(lbl)))
	} else {
		return dst
	}
}

// Represent cnt zero-padding bytes compactly as a negative integer run-length chunk.
func xaPushZerosRaw(cnt any, acc any) any {
	if (cnt <= 0) {
		return acc
	} else {
		return alCons(alWrap((0 - cnt)), acc)
	}
}

// Push a non-empty raw byte string directly onto the packed machine-code chunk list.
func xaPushAsciiRaw(s any, acc any) any {
	if (alLen(s) == 0) {
		return acc
	} else {
		return alCons(s, acc)
	}
}

// Pack a REX.W register-register encoding directly, without dispatching each REX and ModR/M field separately.
func xaEncRrWord(opc int64, dst int64, src int64) int64 {
	return (216172782126366792 | (func() any { if (src >= 8) { return 4 }; return 0 }() | (func() any { if (dst >= 8) { return 1 }; return 0 }() | (alWrap(alShl(opc, 8)) | (alWrap(alShl((src & 7), 19)) | alWrap(alShl((dst & 7), 16)))))))
}

// Encode 64-bit register-to-register mov (REX.W 0x89 ModRM) into a packed 3-byte chunk.
func xaEncMovrrRaw(dst any, src any, acc any) any {
	return alCons(xaEncRrWord(137, dst, src), acc)
}

// Encodes low opcodes (moves, branches, ALU and indexed memory ops) into packed byte chunks.
// local
func xaEncInstRawLow(ins any, vaddr any, lbls any, acc any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 0:
		return acc
	case 1:
		return xaEncMovrrRaw(nth(1, ins), nth(2, ins), acc)
	case 2:
		return xaEncMemopRaw(1, 139, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 3:
		return xaEncMemopRaw(1, 137, nth(3, ins), nth(1, ins), nth(2, ins), acc)
	case 4:
		return xaEncMovriRaw(nth(1, ins), nth(2, ins), acc)
	case 5:
		return xaEncJccRaw(nth(1, ins), nth(2, ins), vaddr, lbls, acc)
	case 6:
		return xaEncJccsRaw(nth(1, ins), nth(2, ins), vaddr, lbls, acc)
	case 7:
		return xaEncRel5Raw(233, nth(1, ins), vaddr, lbls, acc)
	case 8:
		return xaEncJmpsRawTo(nth(1, ins), vaddr, lbls, acc)
	case 9:
		return xaEncRel5Raw(232, nth(1, ins), vaddr, lbls, acc)
	case 10, 11, 12, 31, 32, 33:
		return xaEncAluriRaw(op, nth(1, ins), nth(2, ins), acc)
	case 13:
		return xaEncTestriRaw(nth(1, ins), nth(2, ins), acc)
	case 14:
		return xaEncMemopRaw(1, 141, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 15:
		return xaEncRipopRaw(141, nth(1, ins), nth(2, ins), vaddr, lbls, acc)
	case 16:
		return xaEncRipopRaw(139, nth(1, ins), nth(2, ins), vaddr, lbls, acc)
	case 17:
		return xaEncRipopRaw(137, nth(2, ins), nth(1, ins), vaddr, lbls, acc)
	case 18:
		return xaEncPushpopRaw(80, nth(1, ins), acc)
	case 19:
		return xaEncPushpopRaw(88, nth(1, ins), acc)
	case 20:
		return xaEncPushiRaw(nth(1, ins), acc)
	case 21:
		return alCons(xaPk1(195), acc)
	case 22, 23, 24, 25, 26, 27, 28, 29, 30:
		return xaEncAlurrRaw(ins, op, acc)
	case 34, 35, 36:
		return xaEncShiftrRaw(op, nth(1, ins), nth(2, ins), acc)
	case 37:
		return xaEncImulrrRaw(nth(1, ins), nth(2, ins), acc)
	case 38:
		return xaEncMovxRmRaw(182, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 39:
		return xaEncMemopRaw(0, 136, nth(3, ins), nth(1, ins), nth(2, ins), acc)
	case 40:
		return xaEncMovzxIdxDispRaw(182, nth(1, ins), nth(2, ins), nth(3, ins), xaIdxDisp(ins), acc)
	case 41:
		return xaEncIdxopDispRaw(0, 136, nth(3, ins), nth(1, ins), nth(2, ins), 0, xaIdxDisp(ins), acc)
	case 42:
		return xaEncIdxopDispRaw(0, 139, nth(1, ins), nth(2, ins), nth(3, ins), 2, xaIdxDisp(ins), acc)
	case 43:
		return xaEncIdxopDispRaw(0, 137, nth(3, ins), nth(1, ins), nth(2, ins), 2, xaIdxDisp(ins), acc)
	case 44:
		return xaEncIdxopDispRaw(1, 139, nth(1, ins), nth(2, ins), nth(3, ins), 3, xaIdxDisp(ins), acc)
	case 45:
		return xaEncIdxopDispRaw(1, 137, nth(3, ins), nth(1, ins), nth(2, ins), 3, xaIdxDisp(ins), acc)
	case 46:
		return xaPushU64Raw(nth(1, ins), acc)
	case 47:
		return xaPushU64Raw(xaLookupLabel(nth(1, ins), lbls), acc)
	case 48:
		return xaPushAsciiRaw(nth(1, ins), acc)
	case 49:
		return xaPushZerosRaw(nth(1, ins), acc)
	case 50:
		return xaPushZerosRaw(xaAlign8Pad(vaddr), acc)
	case 51:
		return xaPushNopsRaw(xaAlign16Pad(vaddr), acc)
	case 52:
		return alCons(xaPk2(72, 153), acc)
	case 53:
		return alCons(xaPk2(15, 5), acc)
	case 54:
		return alCons(xaPk2(243, 164), acc)
	case 55:
		return alCons(xaPk3(243, 72, 165), acc)
	case 56:
		return xaEncMovrr32Raw(nth(1, ins), nth(2, ins), acc)
	case 57:
		return xaEncShiftclRaw(4, nth(1, ins), acc)
	case 58:
		return xaEncShiftclRaw(5, nth(1, ins), acc)
	case 59:
		return xaEncRegffRaw(2, nth(1, ins), acc)
	case 60:
		return xaEncRegffRaw(4, nth(1, ins), acc)
	case 67:
		return xaEncShiftclRaw(7, nth(1, ins), acc)
	case 68:
		return alCons(xaPk2(15, 49), acc)
	case 69:
		return xaEncPopcntRaw(nth(1, ins), nth(2, ins), acc)
	case 70:
		return xaEncGsopRaw(139, nth(1, ins), nth(2, ins), acc)
	case 71:
		return xaEncGsopRaw(137, nth(2, ins), nth(1, ins), acc)
	case 72:
		return xaEncLock0fRaw(193, nth(3, ins), nth(1, ins), nth(2, ins), acc)
	case 73:
		return xaEncLockxchgRaw(nth(3, ins), nth(1, ins), nth(2, ins), acc)
	case 74:
		return xaEncLock0fRaw(177, nth(3, ins), nth(1, ins), nth(2, ins), acc)
	case 75:
		return alCons(xaPk2(243, 144), acc)
	case 76:
		return xaEncCmovccRaw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 77:
		return xaEncImulrriRaw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 78:
		return xaEncBsfRaw(nth(1, ins), nth(2, ins), acc)
	case 79:
		return xaEncPfxRexwXrRaw(102, 110, nth(1, ins), nth(2, ins), acc)
	case 61, 62, 63, 64, 65, 66:
		return xaEncUnaryRaw(op, nth(1, ins), acc)
	default:
		return xaX64MirUnknownErr(op)
	}
}

// Encodes mid opcodes (GS, locks, SSE2 scalar, VEX and indexed ops) into packed byte chunks.
// local
func xaEncInstRawMid(ins any, vaddr any, lbls any, acc any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 80:
		return xaEncPfxRexwXrRaw(102, 126, nth(2, ins), nth(1, ins), acc)
	case 81:
		return xaEncMovdquxmRaw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 82, 83, 85, 91, 99, 100, 101, 102:
		return xaEncXxRaw(
			102,
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 82:
					return 116
				case 83:
					return 235
				case 85:
					return 108
				case 91:
					return 46
				case 99:
					return 88
				case 100:
					return 89
				case 101:
					return 20
				default:
					return 21
				}
			}(),
			nth(1, ins),
			nth(2, ins),
			acc,
		)
	case 84:
		return xaEncPmovmskbRaw(nth(1, ins), nth(2, ins), acc)
	case 86, 87, 88, 89, 90, 94, 117:
		return xaEncXxRaw(
			242,
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 86:
					return 88
				case 87:
					return 92
				case 88:
					return 89
				case 89:
					return 94
				case 90:
					return 81
				case 94:
					return 16
				default:
					return 90
				}
			}(),
			nth(1, ins),
			nth(2, ins),
			acc,
		)
	case 92:
		return xaEncPfxRexwXrRaw(242, 42, nth(1, ins), nth(2, ins), acc)
	case 93:
		return xaEncCvttsd2siRaw(nth(1, ins), nth(2, ins), acc)
	case 95, 97, 114:
		return xaEncPfxXmemRaw(
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 95:
					return 242
				case 97:
					return 102
				default:
					return 243
				}
			}(),
			16,
			nth(1, ins),
			nth(2, ins),
			nth(3, ins),
			acc,
		)
	case 96, 98, 115:
		return xaEncPfxXmemRaw(
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 96:
					return 242
				case 98:
					return 102
				default:
					return 243
				}
			}(),
			17,
			nth(3, ins),
			nth(1, ins),
			nth(2, ins),
			acc,
		)
	case 103:
		return alCons(xaPk2(15, 162), acc)
	case 104:
		return alCons(xaPk3(15, 1, 208), acc)
	case 105:
		return alCons(xaPk3(197, 248, 119), acc)
	case 106:
		return xaEncVexYmemRaw(1, 16, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 107:
		return xaEncVexYmemRaw(1, 17, nth(3, ins), nth(1, ins), nth(2, ins), acc)
	case 108, 109, 113:
		return xaEncVexYyyRaw(
			1,
			0,
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 108:
					return 88
				case 109:
					return 89
				default:
					return 239
				}
			}(),
			nth(1, ins),
			nth(2, ins),
			nth(3, ins),
			acc,
		)
	case 110:
		return xaEncVexRrrPpRaw(
			2,
			1,
			1,
			func() any { if alEqual(nth(4, ins), 0) { return 0 }; return 1 }(),
			184,
			nth(1, ins),
			nth(2, ins),
			nth(3, ins),
			acc,
		)
	case 111:
		return xaEncVexYmemRaw(2, 25, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 112:
		return xaEncVextractf128Raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 116, 118, 119:
		return xaEncXxRaw(
			243,
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 116:
					return 90
				case 118:
					return 88
				default:
					return 89
				}
			}(),
			nth(1, ins),
			nth(2, ins),
			acc,
		)
	case 120:
		return xaEncIdxopDispRaw(1, 99, nth(1, ins), nth(2, ins), nth(3, ins), 2, xaIdxDisp(ins), acc)
	case 121:
		return xaEncVexYmemPpRaw(1, 0, 16, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 122:
		return xaEncVexYmemPpRaw(1, 0, 17, nth(3, ins), nth(1, ins), nth(2, ins), acc)
	case 123:
		return xaEncVexYyyPpRaw(1, 0, 0, 88, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 124:
		return xaEncVexYyyPpRaw(1, 0, 0, 89, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 125:
		return xaEncVexRrrPpRaw(
			2,
			1,
			0,
			func() any { if alEqual(nth(4, ins), 0) { return 0 }; return 1 }(),
			184,
			nth(1, ins),
			nth(2, ins),
			nth(3, ins),
			acc,
		)
	case 126:
		return xaEncVexYmemPpRaw(2, 1, 24, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 127:
		return xaEncVexYmemPpRaw(1, 2, 111, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 128:
		return xaEncVexYmemPpRaw(1, 2, 127, nth(3, ins), nth(1, ins), nth(2, ins), acc)
	case 129:
		return xaEncVexYyyPpRaw(1, 1, 0, 254, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	default:
		return xaX64MirUnknownErr(op)
	}
}

// Encodes high opcodes (32-bit, AVX, SHA-NI and GS-base ops) into packed byte chunks.
// local
func xaEncInstRawHigh(ins any, vaddr any, lbls any, acc any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 135:
		return xaEncMemop32Raw(139, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 261:
		return xaEncMemopRaw(1, 99, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 263:
		b := nth(1, ins)
		k := nth(2, ins)
		return alCons(xaPk4(xaRex(1, xaRegHi(k), 0, xaRegHi(b)), 15, 163, xaModrm(3, xaRegLo(k), xaRegLo(b))), acc)
	case 266:
		return xaEncAdd32riRaw(nth(1, ins), nth(2, ins), acc)
	case 136:
		return xaEncMemop32Raw(137, nth(3, ins), nth(1, ins), nth(2, ins), acc)
	case 137:
		return xaEncRor32Raw(nth(1, ins), nth(2, ins), acc)
	case 183:
		return xaEncRor64Raw(nth(1, ins), nth(2, ins), acc)
	case 182:
		panic("xa-enc-inst-raw: op 182 is the Win64 page-probe pseudo-op, valid only in a Win64 object")
	case 138:
		return xaEncBswap32Raw(nth(1, ins), acc)
	case 207:
		return xaEncBswap64Raw(nth(1, ins), acc)
	case 139:
		return xaEncBsrRaw(nth(1, ins), nth(2, ins), acc)
	case 134:
		return xaEncVexYmemPpRaw(1, 0, 90, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 130:
		return xaEncVexYyyPpRaw(2, 1, 0, 64, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 131:
		return xaEncVexYyyPpRaw(1, 1, 0, 116, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 132:
		return xaEncVexYyPpRaw(1, 1, 215, nth(1, ins), nth(2, ins), acc)
	case 133:
		return xaEncVexYyPpRaw(2, 1, 120, nth(1, ins), nth(2, ins), acc)
	case 140:
		return xaEncSetccRaw(nth(1, ins), nth(2, ins), acc)
	case 141:
		return xaEncMovzxRbRaw(nth(1, ins), acc)
	case 142:
		return xaEncMovMi64Raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 143:
		return xaEncMovxRmRaw(191, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 144:
		return xaEncMovMr16Raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 145:
		return xaEncMovsxRrRaw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 148:
		return xaEncIdxopDispRaw(1, 141, nth(1, ins), nth(2, ins), nth(3, ins), nth(4, ins), nth(5, ins), acc)
	case 150:
		return xaEncMovGsi64Raw(nth(1, ins), nth(2, ins), acc)
	case 151:
		return xaEncPfxXmemRaw(243, 127, nth(3, ins), nth(1, ins), nth(2, ins), acc)
	case 152, 153, 154, 168, 179, 181, 192, 193, 194, 195, 199, 201, 203, 204, 205, 206, 208, 209:
		return xaEncXxRaw(
			102,
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 152:
					return 111
				case 153:
					return 109
				case 154:
					return 254
				case 168:
					return 239
				case 179:
					return 252
				case 181:
					return 100
				case 192:
					return 212
				case 193:
					return 251
				case 194:
					return 92
				case 195:
					return 219
				case 199:
					return 250
				case 201:
					return 93
				case 203:
					return 95
				case 204:
					return 102
				case 205:
					return 244
				case 206:
					return 98
				case 208:
					return 94
				default:
					return 81
				}
			}(),
			nth(1, ins),
			nth(2, ins),
			acc,
		)
	case 169, 170, 198, 200, 202:
		return xaEnc0fXxRaw(
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 169:
					return 88
				case 170:
					return 89
				case 198:
					return 92
				case 200:
					return 93
				default:
					return 95
				}
			}(),
			nth(1, ins),
			nth(2, ins),
			acc,
		)
	case 158, 159, 160, 240, 241, 242:
		return xaEnc0f38XxRaw(
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 158:
					return 203
				case 159:
					return 204
				case 160:
					return 205
				case 240:
					return 200
				case 241:
					return 201
				default:
					return 202
				}
			}(),
			nth(1, ins),
			nth(2, ins),
			acc,
		)
	case 155:
		return xaEncXxiRaw(102, 112, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 156:
		return xaEncPfx0f38XxRaw(102, 0, nth(1, ins), nth(2, ins), acc)
	case 157:
		return xaEncPfx0f3aXxiRaw(102, 15, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 262:
		return xaEncPfx0f3aXxiRaw(102, 11, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 239:
		return xaEnc0f3aXxiRaw(204, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 243:
		return alCons(xaPk2(243, 170), acc)
	case 244:
		return alCons(xaPk3(243, 72, 171), acc)
	case 245:
		return xaEncMovxRmRaw(183, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 246:
		return xaEncMovzxIdxDispRaw(183, nth(1, ins), nth(2, ins), nth(3, ins), xaIdxDisp(ins), acc)
	case 247:
		return xaEncIdxopDispRaw(0, 139, nth(1, ins), nth(2, ins), nth(3, ins), 0, xaIdxDisp(ins), acc)
	case 248:
		return xaEncIdxopDispRaw(0, 137, nth(3, ins), nth(1, ins), nth(2, ins), 0, xaIdxDisp(ins), acc)
	case 161:
		return xaEncVexRrrPpRaw(2, 1, 1, 0, 185, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 162:
		return xaEncVexRrrPpRaw(2, 1, 0, 0, 185, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 163:
		return xaEncXorrr32Raw(nth(1, ins), nth(2, ins), acc)
	case 164:
		return xaEncVexYyPpRaw(1, 1, 40, nth(1, ins), nth(2, ins), acc)
	case 165:
		return xaEncVexYyPpRaw(2, 1, 25, nth(1, ins), nth(2, ins), acc)
	case 166:
		return xaEncVexYyPpRaw(2, 1, 24, nth(1, ins), nth(2, ins), acc)
	case 167:
		return xaEncVexYyPpRaw(1, 0, 90, nth(1, ins), nth(2, ins), acc)
	case 171:
		return xaEncVexYmemPpRaw(2, 1, 37, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 172:
		return xaEncVexYyyPpRaw(1, 1, 0, 212, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 173:
		return xaEncVexYyPpRaw(2, 1, 37, nth(1, ins), nth(2, ins), acc)
	case 174:
		return xaEncVexYyyPpRaw(1, 1, 0, 235, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 175:
		return xaEncVexYyyRaw(2, 1, 168, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 176:
		return xaEncVexYyyPpRaw(2, 1, 0, 168, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 177:
		return xaEncGsbaseRaw(1, nth(1, ins), acc)
	case 178:
		return xaEncGsbaseRaw(3, nth(1, ins), acc)
	case 180:
		return xaEncMovdquXripRaw(nth(1, ins), nth(2, ins), vaddr, lbls, acc)
	case 184:
		return xaEncXxRaw(242, 93, nth(1, ins), nth(2, ins), acc)
	case 185:
		return xaEncXxRaw(242, 95, nth(1, ins), nth(2, ins), acc)
	case 212:
		return xaEncVexYyyRaw(1, 0, 92, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 213:
		return xaEncVexYyyRaw(1, 0, 94, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 214:
		return xaEncVexYyPpRaw(1, 1, 81, nth(1, ins), nth(2, ins), acc)
	case 186:
		return xaEncFenceRaw(nth(1, ins), acc)
	case 187:
		return xaEncIdxopDispRaw(1, 139, nth(1, ins), nth(2, ins), nth(3, ins), 0, xaIdxDisp(ins), acc)
	case 188:
		return xaEncIdxopDispRaw(1, 137, nth(3, ins), nth(1, ins), nth(2, ins), 0, xaIdxDisp(ins), acc)
	case 196:
		return xaEncPfxXidxRaw(242, 16, nth(1, ins), nth(2, ins), nth(3, ins), nth(5, ins), nth(4, ins), acc)
	case 197:
		return xaEncPfxXidxRaw(243, 16, nth(1, ins), nth(2, ins), nth(3, ins), nth(5, ins), nth(4, ins), acc)
	case 210, 211:
		return xaEncVsibRaw(ins, acc)
	case 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226:
		return xaEncFpxRaw(op, ins, acc)
	case 227, 229, 230, 232, 237:
		return alCons(xaPk1(
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 227:
					return 236
				case 229:
					return 237
				case 230:
					return 238
				case 232:
					return 239
				default:
					return 244
				}
			}(),
		), acc)
	case 228, 231, 233, 234:
		return alCons(func() any {
			__xar_case_k_2 := op
			switch __xar_case_k_2 {
			case 228:
				return xaPk2(102, 237)
			case 231:
				return xaPk2(102, 239)
			case 233:
				return xaPk2(15, 50)
			default:
				return xaPk2(15, 48)
			}
		}(), acc)
	case 235:
		r := xaChkReg16(nth(1, ins), "rdrand")
		return alCons(xaPk4((72 | xaRegHi(r)), 15, 199, (240 | (r & 7))), acc)
	case 236:
		r := xaChkReg16(nth(1, ins), "rdseed")
		return alCons(xaPk4((72 | xaRegHi(r)), 15, 199, (248 | (r & 7))), acc)
	case 238:
		return xaEncDiv32Raw(nth(1, ins), acc)
	case 189:
		return xaEncTzcntRaw(nth(1, ins), nth(2, ins), acc)
	case 191:
		return xaPushNopsRaw(xaAlignOpPad(ins, vaddr, 31), acc)
	case 267:
		return xaPushNopsRaw(xaAlignOpPad(ins, vaddr, 63), acc)
	case 190:
		return xaEncIdxopDispRaw(
			1,
			xaAluRrOpcode(nth(5, ins)),
			nth(3, ins),
			nth(1, ins),
			nth(2, ins),
			0,
			nth(4, ins),
			acc,
		)
	default:
		return xaX64MirUnknownErr(op)
	}
}

// Encode x86-64 hardware fence opcode 186: 0=lfence (0F AE E8), 1=sfence (0F AE F8), 2=mfence (0F AE F0).
// Note: x86-64 sfence orders stores only (not a full release fence on loads); mfence is the full fence.
func xaEncFenceRaw(k any, acc any) any {
	if (k == 0) {
		return alCons(xaPk3(15, 174, 232), acc)
	} else if (k == 1) {
		return alCons(xaPk3(15, 174, 248), acc)
	} else if (k == 2) {
		return alCons(xaPk3(15, 174, 240), acc)
	} else {
		panic(alCat("xa-enc-fence-raw: invalid fence kind (expected 0=lfence, 1=sfence, 2=mfence): ", alStr(k)))
	}
}

// Direct x86-64/SSE/AVX2/SHA-NI binary encoder emitting packed byte chunks.
func xaEncInstRaw(ins any, vaddr any, lbls any, acc any) any {
	op := alHead(ins)
	if (op < 80) {
		return xaEncInstRawLow(ins, vaddr, lbls, acc)
	} else if (op < 130) {
		return xaEncInstRawMid(ins, vaddr, lbls, acc)
	} else if (((op >= 249) && (op <= 260)) || (op == 264) || (op == 265) || ((op >= 268) && (op <= 272))) {
		return xaEncAvx2IntRaw(op, ins, acc)
	} else {
		return xaEncInstRawHigh(ins, vaddr, lbls, acc)
	}
}

// Validate a 1-bit AVX2 128-bit lane selector immediate (0 or 1).
// local
func xaChkU1(n any, what any) any {
	if (numberp(n) && (!f64p(n)) && ((n == 0) || (n == 1))) {
		return n
	} else {
		panic(alCat("Invalid 0..1 lane immediate in ", what, ": ", alStr(n)))
	}
}

// Encode first-class 256-bit AVX/AVX2/AVX-512VL+DQ & VEX.128 vmovq opcodes 249..260, 264..265, 268..272.
func xaEncAvx2IntRaw(op any, ins any, acc any) any {
	d := xaChkReg16(nth(1, ins), "avx2-int")
	s := xaChkReg16(nth(2, ins), "avx2-int")
	__xar_case_k := op
	switch __xar_case_k {
	case 249, 250, 251, 252, 268, 269:
		return xaEncVexYyyPpRaw(
			1,
			1,
			0,
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 249:
					return 251
				case 250:
					return 219
				case 251:
					return 244
				case 268:
					return 100
				case 269:
					return 102
				default:
					return 108
				}
			}(),
			d,
			s,
			xaChkReg16(nth(3, ins), "avx2-int"),
			acc,
		)
	case 253, 254:
		b1 := xaVexB1(0, xaRegHi(s), 1)
		b2 := xaVexB2Pp(0, d, 1, 1)
		mrm := xaModrm(3, func() any { if (op == 253) { return 2 }; return 6 }(), xaRegLo(s))
		ib := xaChkU8(nth(3, ins), "vpsrlq/vpsllq")
		return alCons(xaPk6(196, b1, b2, 115, mrm, ib), acc)
	case 255:
		b1 := xaVexB1(xaRegHi(d), xaRegHi(s), 1)
		b2 := xaVexB2Pp(0, 0, 1, 1)
		mrm := xaModrm(3, xaRegLo(d), xaRegLo(s))
		ib := xaChkU8(nth(3, ins), "vpshufd")
		return alCons(xaPk6(196, b1, b2, 112, mrm, ib), acc)
	case 256:
		return xaEncVexYyPpRaw(2, 1, 89, d, s, acc)
	case 257:
		s2 := xaChkReg16(nth(3, ins), "vinserti128")
		ib := xaChkU1(nth(4, ins), "vinserti128")
		b1 := xaVexB1(xaRegHi(d), xaRegHi(s2), 3)
		b2 := xaVexB2Pp(0, s, 1, 1)
		mrm := xaModrm(3, xaRegLo(d), xaRegLo(s2))
		return alCons(xaPk6(196, b1, b2, 56, mrm, ib), acc)
	case 258:
		ib := xaChkU1(nth(3, ins), "vextracti128")
		b1 := xaVexB1(xaRegHi(s), xaRegHi(d), 3)
		b2 := xaVexB2Pp(0, 0, 1, 1)
		mrm := xaModrm(3, xaRegLo(s), xaRegLo(d))
		return alCons(xaPk6(196, b1, b2, 57, mrm, ib), acc)
	case 259:
		return xaEncVexRrrPpRaw(1, 1, 1, 0, 110, d, 0, s, acc)
	case 260:
		return xaEncVexRrrPpRaw(1, 1, 1, 0, 126, s, 0, d, acc)
	case 264:
		s2 := xaChkReg16(nth(3, ins), "vpmullq")
		b1 := (82 | (alWrap(alShl(alWrap((1 - xaRegHi(d))), 7)) | alWrap(alShl(alWrap((1 - xaRegHi(s2))), 5))))
		return alCons(xaPk6(
			98,
			b1,
			(133 | alWrap(alShl(alWrap((15 - s)), 3))),
			40,
			64,
			xaModrm(3, xaRegLo(d), xaRegLo(s2)),
		), acc)
	case 265:
		ib := xaChkU8(nth(3, ins), "vprolq")
		b1 := (209 | alWrap(alShl(alWrap((1 - xaRegHi(s))), 5)))
		return alCons(xaPk1(ib), alCons(xaPk6(98, b1, (133 | alWrap(alShl(alWrap((15 - d)), 3))), 40, 114, xaModrm(3, 1, xaRegLo(s))), acc))
	case 270:
		s2 := xaChkReg16(nth(3, ins), "vcmppd")
		ib := nth(4, ins)
		if (numberp(ib) && (!f64p(ib)) && (ib >= 0) && (ib <= 31)) {
			return alCons(xaPk6(
				196,
				xaVexB1(xaRegHi(d), xaRegHi(s2), 1),
				xaVexB2Pp(0, s, 1, 1),
				194,
				xaModrm(3, xaRegLo(d), xaRegLo(s2)),
				ib,
			), acc)
		} else {
			panic(alCat("vcmppd: predicate imm8 out of range 0..31: ", alStr(ib)))
		}
	case 271, 272:
		return xaEncVexYyPpRaw(1, func() any { if (op == 271) { return 0 }; return 1 }(), 80, d, s, acc)
	default:
		return xaX64MirUnknownErr(op)
	}
}

// Render first-class 256-bit AVX/AVX2/AVX-512VL+DQ & VEX.128 vmovq opcodes 249..260, 264..265, 268..272 in Intel-syntax GAS.
func xaGasAvx2Int(op any, ins any) any {
	d := xaChkReg16(nth(1, ins), "avx2-int")
	s := xaChkReg16(nth(2, ins), "avx2-int")
	__xar_case_k := op
	switch __xar_case_k {
	case 249, 250, 251, 252, 264, 268, 269:
		return xaGasYyy(
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 249:
					return "  vpsubq "
				case 250:
					return "  vpand "
				case 251:
					return "  vpmuludq "
				case 264:
					return "  vpmullq "
				case 268:
					return "  vpcmpgtb "
				case 269:
					return "  vpcmpgtd "
				default:
					return "  vpunpcklqdq "
				}
			}(),
			d,
			s,
			xaChkReg16(nth(3, ins), "avx2-int"),
		)
	case 253, 254, 255, 265:
		return xaCat5(
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 253:
					return "  vpsrlq "
				case 254:
					return "  vpsllq "
				case 265:
					return "  vprolq "
				default:
					return "  vpshufd "
				}
			}(),
			xaYmmName(d),
			", ",
			xaYmmName(s),
			xaCat3(", ", alStr(xaChkU8(nth(3, ins), "avx2-int")), "\n"),
		)
	case 256:
		return xaCat5("  vpbroadcastq ", xaYmmName(d), ", ", xaXmmName(s), "\n")
	case 257:
		return xaCat5(
			"  vinserti128 ",
			xaYmmName(d),
			", ",
			xaYmmName(s),
			xaCat5(
				", ",
				xaXmmName(xaChkReg16(nth(3, ins), "vinserti128")),
				", ",
				alStr(xaChkU1(nth(4, ins), "vinserti128")),
				"\n",
			),
		)
	case 258:
		return xaCat5(
			"  vextracti128 ",
			xaXmmName(d),
			", ",
			xaYmmName(s),
			xaCat3(", ", alStr(xaChkU1(nth(3, ins), "vextracti128")), "\n"),
		)
	case 259:
		return xaCat5("  vmovq ", xaXmmName(d), ", ", xaRegName(s), "\n")
	case 260:
		return xaCat5("  vmovq ", xaRegName(d), ", ", xaXmmName(s), "\n")
	case 270:
		ib := nth(4, ins)
		if (numberp(ib) && (!f64p(ib)) && (ib >= 0) && (ib <= 31)) {
			return xaCat5(
				"  vcmppd ",
				xaYmmName(d),
				", ",
				xaYmmName(s),
				xaCat5(", ", xaYmmName(xaChkReg16(nth(3, ins), "vcmppd")), ", ", alStr(ib), "\n"),
			)
		} else {
			panic(alCat("vcmppd: predicate imm8 out of range 0..31: ", alStr(ib)))
		}
	case 271, 272:
		return xaCat5(
			func() any { if (op == 271) { return "  vmovmskps " }; return "  vmovmskpd " }(),
			xaReg32Name(d),
			", ",
			xaYmmName(s),
			"\n",
		)
	default:
		return xaX64MirUnknownErr(op)
	}
}

// Encode rdgsbase (ext=1: F3 REX.W 0F AE /1) or wrgsbase (ext=3: F3 REX.W 0F AE /3) for 64-bit GPR r.
func xaEncGsbaseRaw(ext any, r any, acc any) any {
	return alCons(xaPk5(243, xaRexB(xaRegHi(r)), 15, 174, xaModrm(3, ext, xaRegLo(r))), acc)
}

// Encode a 2-byte short unconditional jump (0xEB rel8), failing closed if target exceeds i8.
func xaEncJmpsRawTo(lbl any, vaddr any, lbls any, acc any) any {
	dst := xaLookupLabel(lbl, lbls)
	nxt := alWrap((vaddr + 2))
	rel := alWrap((dst - nxt))
	if (xaI8Fits(rel) == nil) {
		panic(alCat("Short jmp out of range: ", xaGasLbl(lbl)))
	} else {
		return alCons(xaPk2(235, rel), acc)
	}
}

// Encode a 2-byte short conditional jump (0x70+cc rel8), failing closed if target exceeds i8.
func xaEncJccsRaw(cc any, lbl any, vaddr any, lbls any, acc any) any {
	ccnum := xaCcCode(cc)
	dst := xaLookupLabel(lbl, lbls)
	nxt := alWrap((vaddr + 2))
	rel := alWrap((dst - nxt))
	if (xaI8Fits(rel) == nil) {
		panic(alCat("Short jcc out of range: ", xaGasLbl(lbl)))
	} else {
		opc := alWrap((112 + ccnum))
		return alCons(xaPk2(opc, rel), acc)
	}
}

// Encodes a 5-byte PC-relative `jmp`/`call` (`opc` + checked `rel32` from `vaddr+5`) using a pre-resolved target address.
func xaEncRel5Dst(opc any, lbl any, dst any, vaddr any, acc any) any {
	nxt := alWrap((vaddr + 5))
	rel := xaChkI32Lbl(alWrap((dst - nxt)), lbl)
	return alCons((360287970189639680 | (opc | alWrap(alShl((rel & 4294967295), 8)))), acc)
}

// Encode a 5-byte rel32 direct jmp (0xE9) or call (0xE8) relative to the next instruction vaddr.
func xaEncRel5Raw(opc any, lbl any, vaddr any, lbls any, acc any) any {
	return xaEncRel5Dst(opc, lbl, xaLookupLabel(lbl, lbls), vaddr, acc)
}

// Encodes a 6-byte near `jcc` (`0F 80+cc` + checked `rel32` from `vaddr+6`) using a pre-resolved target address.
func xaEncJccDst(cc any, lbl any, dst any, vaddr any, acc any) any {
	ccnum := xaCcCode(cc)
	nxt := alWrap((vaddr + 6))
	rel := xaChkI32Lbl(alWrap((dst - nxt)), lbl)
	return alCons((432345564227567631 | (alWrap(alShl(alWrap((128 + ccnum)), 8)) | alWrap(alShl((rel & 4294967295), 16)))), acc)
}

// Encode a 6-byte near conditional jump (0x0F 0x80+cc rel32) relative to the next instruction vaddr.
func xaEncJccRaw(cc any, lbl any, vaddr any, lbls any, acc any) any {
	return xaEncJccDst(cc, lbl, xaLookupLabel(lbl, lbls), vaddr, acc)
}

// Encode a 32-bit zero-extending mov r32, r32 (REX 0x89 ModRM).
func xaEncMovrr32Raw(dst any, src any, acc any) any {
	rex := xaRex(0, xaRegHi(src), 0, xaRegHi(dst))
	mrm := xaModrm(3, xaRegLo(src), xaRegLo(dst))
	return alCons(xaPk3(rex, 137, mrm), acc)
}

// Emit a 32-bit XOR with only the REX bits needed to address extended registers.
func xaEncXorrr32Raw(dst any, src any, acc any) any {
	r := xaRegHi(src)
	b := xaRegHi(dst)
	mrm := xaModrm(3, xaRegLo(src), xaRegLo(dst))
	if ((r | b) == 0) {
		return alCons(xaPk2(49, mrm), acc)
	} else {
		return alCons(xaPk3(xaRex(0, r, 0, b), 49, mrm), acc)
	}
}

// Assert that a register number lies in 0..15 (exact integer, never f64) before emitting REX/ModRM bits.
func xaChkReg16(r any, what any) any {
	if (numberp(r) && (!f64p(r)) && (r >= 0) && (r <= 15)) {
		return r
	} else {
		panic(alCat(what, ": register out of range 0..15: ", alStr(r)))
	}
}

// 32-bit forms: the REX prefix (0x40|R<<2|B) is emitted only when an extension bit is needed
// Encode 32-bit immediate rotate-right (optional REX.B 0xC1 /1 imm8) with range checks.
func xaEncRor32Raw(dst any, cnt any, acc any) any {
	d := xaChkReg16(dst, "ror-ri32")
	mrm := xaModrm(3, 1, xaRegLo(d))
	c := xaChkShift(cnt)
	if (xaRegHi(d) == 1) {
		return alCons(xaPk4(65, 193, mrm, c), acc)
	} else {
		return alCons(xaPk3(193, mrm, c), acc)
	}
}

// Encode the 64-bit rotate `ror r64, imm8` (REX.W 0xC1 /1 ib, always 4 bytes) emitted for the AIR-L rotate idiom.
func xaEncRor64Raw(dst any, cnt any, acc any) any {
	d := xaChkReg16(dst, "ror-ri64")
	mrm := xaModrm(3, 1, xaRegLo(d))
	if ((cnt >= 0) && (cnt <= 63)) {
		return alCons(xaPk4(xaRex(1, 0, 0, xaRegHi(d)), 193, mrm, cnt), acc)
	} else {
		panic(alCat("ror-ri64: rotate count out of range 0..63: ", alStr(cnt)))
	}
}

// Encode 32-bit byte-swap (optional REX.B 0x0F 0xC8+rd) for big-endian/hash conversions.
func xaEncBswap32Raw(dst any, acc any) any {
	d := xaChkReg16(dst, "bswap32")
	if (xaRegHi(d) == 1) {
		return alCons(xaPk3(65, 15, alWrap((200 + xaRegLo(d)))), acc)
	} else {
		return alCons(xaPk2(15, alWrap((200 + xaRegLo(d)))), acc)
	}
}

// Encode 64-bit byte-swap (REX.W [+ REX.B] 0x0F 0xC8+rd) for big-endian/hash conversions.
func xaEncBswap64Raw(dst any, acc any) any {
	d := xaChkReg16(dst, "bswap64")
	return alCons(xaPk3(alWrap((72 + xaRegHi(d))), 15, alWrap((200 + xaRegLo(d)))), acc)
}

// mov r32,[m] (opc 139) / mov [m],r32 (opc 137): REX only for r8-r15
func xaEncMemop32Raw(opc any, r any, base any, disp any, acc any) any {
	rr := xaChkReg16(r, "mov r32,[m]")
	bb := xaChkReg16(base, "mov r32,[m]")
	if ((xaRegHi(rr) == 0) && (xaRegHi(bb) == 0)) {
		return xaEncMemop32Nr(opc, rr, bb, disp, acc)
	} else {
		return xaEncMemopRaw(0, opc, rr, bb, disp, acc)
	}
}

// Encode 32-bit memory load/store without a REX prefix when both registers are in rax..rdi.
func xaEncMemop32Nr(opc any, r any, base any, disp any, acc any) any {
	rl := xaRegLo(r)
	bl := xaRegLo(base)
	hassib := alEqual(bl, 4)
	if (alEqual(disp, 0) && (!(alEqual(bl, 5)))) {
		if alTruthy(hassib) {
			return alCons(xaPk3(opc, xaModrm(0, rl, bl), 36), acc)
		} else {
			return alCons(xaPk2(opc, xaModrm(0, rl, bl)), acc)
		}
	} else if alTruthy(xaI8Fits(disp)) {
		if alTruthy(hassib) {
			return alCons(xaPk4(opc, xaModrm(1, rl, bl), 36, disp), acc)
		} else {
			return alCons(xaPk3(opc, xaModrm(1, rl, bl), disp), acc)
		}
	} else {
		d32 := xaChkI32(disp, "mem32")
		if alTruthy(hassib) {
			return alCons(xaPk1U32(36, d32), alCons(xaPk2(opc, xaModrm(2, rl, bl)), acc))
		} else {
			return alCons(xaPk2U32(opc, xaModrm(2, rl, bl), d32), acc)
		}
	}
}

// Validate that a 32-bit rotate immediate lies in 0..31 before encoding.
func xaChkShift(n any) any {
	if ((n >= 0) && (n <= 31)) {
		return n
	} else {
		panic(alCat("ror-ri32: rotate count out of range 0..31: ", alStr(n)))
	}
}

// Encode 64-bit variable shift by cl (REX.W 0xD3 /ext).
func xaEncShiftclRaw(ext any, dst any, acc any) any {
	rex := xaRex(1, 0, 0, xaRegHi(dst))
	mrm := xaModrm(3, ext, xaRegLo(dst))
	return alCons(xaPk3(rex, 211, mrm), acc)
}

// Encode 64-bit push (0x50+rd) or pop (0x58+rd), prepending REX.B (0x41) for r8..r15.
func xaEncPushpopRaw(baseop any, r any, acc any) any {
	opb := alWrap((baseop + xaRegLo(r)))
	if (xaRegHi(r) == 1) {
		return alCons(xaPk2(65, opb), acc)
	} else {
		return alCons(xaPk1(opb), acc)
	}
}

// Encode push immediate using 2-byte sign-extended 0x6A for i8 or 5-byte 0x68 for i32.
func xaEncPushiRaw(imm any, acc any) any {
	if alTruthy(xaI8Fits(imm)) {
		return alCons(xaPk2(106, imm), acc)
	} else {
		return alCons(xaPk1U32(104, xaChkI32(imm, "push-i")), acc)
	}
}

// Encode indirect register call (0xFF /2) or jmp (0xFF /4) with optional REX.B for r8..r15.
func xaEncRegffRaw(ext any, r any, acc any) any {
	mrm := xaModrm(3, ext, xaRegLo(r))
	if (xaRegHi(r) == 1) {
		return alCons(xaPk3(65, 255, mrm), acc)
	} else {
		return alCons(xaPk2(255, mrm), acc)
	}
}

// Encode 64-bit conditional move (REX.W 0x0F 0x40+cc ModRM).
func xaEncCmovccRaw(cc any, dst any, src any, acc any) any {
	rex := xaRex(1, xaRegHi(dst), 0, xaRegHi(src))
	opc2 := (64 + xaCcCode(cc))
	mrm := xaModrm(3, xaRegLo(dst), xaRegLo(src))
	return alCons(xaPk4(rex, 15, opc2, mrm), acc)
}

// Encode 3-operand 64-bit imul r64, r64, imm using 0x6B (i8) or 0x69 (i32).
func xaEncImulrriRaw(dst any, src any, imm any, acc any) any {
	rex := xaRex(1, xaRegHi(dst), 0, xaRegHi(src))
	mrm := xaModrm(3, xaRegLo(dst), xaRegLo(src))
	if alTruthy(xaI8Fits(imm)) {
		return alCons(xaPk4(rex, 107, mrm, imm), acc)
	} else {
		return alCons(xaPk3U32(rex, 105, mrm, xaChkI32(imm, "imul-rri")), acc)
	}
}

// Encode 64-bit bit-scan-forward (REX.W 0x0F 0xBC ModRM) for trailing-zero counts.
func xaEncBsfRaw(dst any, src any, acc any) any {
	rex := xaRex(1, xaRegHi(dst), 0, xaRegHi(src))
	mrm := xaModrm(3, xaRegLo(dst), xaRegLo(src))
	return alCons(xaPk4(rex, 15, 188, mrm), acc)
}

// Encode 64-bit tzcnt (F3 REX.W 0x0F 0xBC ModRM). Pre-BMI1 CPUs run it as bsf, which agrees for a nonzero source,
// so the backend only selects it for an `l.ctz` operand proven nonzero.
func xaEncTzcntRaw(dst any, src any, acc any) any {
	rex := xaRex(1, xaRegHi(dst), 0, xaRegHi(src))
	mrm := xaModrm(3, xaRegLo(dst), xaRegLo(src))
	return alCons(xaPk5(243, rex, 15, 188, mrm), acc)
}

// Encode 64-bit bit-scan-reverse (REX.W 0x0F 0xBD ModRM) for highest-set-bit/CLZ.
func xaEncBsrRaw(dst any, src any, acc any) any {
	rex := xaRex(1, xaRegHi(dst), 0, xaRegHi(src))
	mrm := xaModrm(3, xaRegLo(dst), xaRegLo(src))
	return alCons(xaPk4(rex, 15, 189, mrm), acc)
}

// Encode prefixed REX.W 0x0F XMM/GPR transfer or conversion ops (movq, cvtsi2sd).
func xaEncPfxRexwXrRaw(pfx any, opc2 any, xmm any, gpr any, acc any) any {
	rex := xaRex(1, xaRegHi(xmm), 0, xaRegHi(gpr))
	mrm := xaModrm(3, xaRegLo(xmm), xaRegLo(gpr))
	return alCons(xaPk5(pfx, rex, 15, opc2, mrm), acc)
}

// Encode prefixed 0x0F XMM memory load/store (movsd/movss/movupd/movdqu) with optional REX.
func xaEncPfxXmemRaw(pfx any, opc2 any, xmm any, base any, disp any, acc any) any {
	x := xaChkReg16(xmm, "pfx-xmem")
	b := xaChkReg16(base, "pfx-xmem")
	xhi := xaRegHi(x)
	bhi := xaRegHi(b)
	xlo := xaRegLo(x)
	blo := xaRegLo(b)
	a1 := func() any { if ((xhi == 1) || (bhi == 1)) { return alCons(xaPk4(pfx, xaRex(0, xhi, 0, bhi), 15, opc2), acc) }; return alCons(xaPk3(pfx, 15, opc2), acc) }()
	return xaEncMemTailRaw(xlo, blo, disp, a1)
}

// Encode unaligned 128-bit XMM load (0xF3 [REX] 0x0F 0x6F [base+disp]).
func xaEncMovdquxmRaw(xmm any, base any, disp any, acc any) any {
	return xaEncPfxXmemRaw(243, 111, xmm, base, disp, acc)
}

// Encode prefixed 0x0F XMM-to-XMM SSE2 ops (arithmetic, compare, unpack, move) with optional REX.
func xaEncXxRaw(pfx any, opc2 any, xdst any, xsrc any, acc any) any {
	d := xaChkReg16(xdst, "xx")
	s := xaChkReg16(xsrc, "xx")
	dhi := xaRegHi(d)
	shi := xaRegHi(s)
	mrm := xaModrm(3, xaRegLo(d), xaRegLo(s))
	if ((dhi == 1) || (shi == 1)) {
		return alCons(xaPk5(pfx, xaRex(0, dhi, 0, shi), 15, opc2, mrm), acc)
	} else {
		return alCons(xaPk4(pfx, 15, opc2, mrm), acc)
	}
}

// Validate an unsigned 8-bit immediate (0..255) for SSE/SSSE3 immediate instructions.
func xaChkU8(n any, what any) any {
	if (numberp(n) && (!f64p(n)) && (n >= 0) && (n <= 255)) {
		return n
	} else {
		panic(alCat("Invalid u8 immediate in ", what, ": ", alStr(n)))
	}
}

// Encode prefixed 0x0F XMM-to-XMM immediate ops (e.g. pshufd: 0x66 [REX] 0x0F opc2 ModRM imm8).
func xaEncXxiRaw(pfx any, opc2 any, xdst any, xsrc any, imm8 any, acc any) any {
	d := xaChkReg16(xdst, "xxi")
	s := xaChkReg16(xsrc, "xxi")
	ib := xaChkU8(imm8, "xxi")
	dhi := xaRegHi(d)
	shi := xaRegHi(s)
	mrm := xaModrm(3, xaRegLo(d), xaRegLo(s))
	if ((dhi == 1) || (shi == 1)) {
		return alCons(xaPk6(pfx, xaRex(0, dhi, 0, shi), 15, opc2, mrm, ib), acc)
	} else {
		return alCons(xaPk5(pfx, 15, opc2, mrm, ib), acc)
	}
}

// Encode prefixed 3-byte 0x0F 0x38 XMM-to-XMM ops (e.g. pshufb: 0x66 [REX] 0x0F 0x38 opc3 ModRM).
func xaEncPfx0f38XxRaw(pfx any, opc3 any, xdst any, xsrc any, acc any) any {
	d := xaChkReg16(xdst, "pfx-0f38")
	s := xaChkReg16(xsrc, "pfx-0f38")
	dhi := xaRegHi(d)
	shi := xaRegHi(s)
	mrm := xaModrm(3, xaRegLo(d), xaRegLo(s))
	if ((dhi == 1) || (shi == 1)) {
		return alCons(xaPk6(pfx, xaRex(0, dhi, 0, shi), 15, 56, opc3, mrm), acc)
	} else {
		return alCons(xaPk5(pfx, 15, 56, opc3, mrm), acc)
	}
}

// Encode prefixed 3-byte 0x0F 0x3A XMM-to-XMM immediate ops (e.g. palignr: 0x66 [REX] 0x0F 0x3A opc3 ModRM imm8).
func xaEncPfx0f3aXxiRaw(pfx any, opc3 any, xdst any, xsrc any, imm8 any, acc any) any {
	d := xaChkReg16(xdst, "pfx-0f3a")
	s := xaChkReg16(xsrc, "pfx-0f3a")
	ib := xaChkU8(imm8, "pfx-0f3a")
	dhi := xaRegHi(d)
	shi := xaRegHi(s)
	mrm := xaModrm(3, xaRegLo(d), xaRegLo(s))
	if ((dhi == 1) || (shi == 1)) {
		return alCons(xaPk1(ib), alCons(xaPk6(pfx, xaRex(0, dhi, 0, shi), 15, 58, opc3, mrm), acc))
	} else {
		return alCons(xaPk6(pfx, 15, 58, opc3, mrm, ib), acc)
	}
}

// Encode unprefixed 3-byte 0x0F 0x38 XMM-to-XMM SHA-NI ops ([REX] 0x0F 0x38 opc3 ModRM: sha1nexte/msg1/msg2, sha256rnds2/msg1/msg2).
func xaEnc0f38XxRaw(opc3 any, xdst any, xsrc any, acc any) any {
	d := xaChkReg16(xdst, "0f38-xx")
	s := xaChkReg16(xsrc, "0f38-xx")
	dhi := xaRegHi(d)
	shi := xaRegHi(s)
	mrm := xaModrm(3, xaRegLo(d), xaRegLo(s))
	if ((dhi == 1) || (shi == 1)) {
		return alCons(xaPk5(xaRex(0, dhi, 0, shi), 15, 56, opc3, mrm), acc)
	} else {
		return alCons(xaPk4(15, 56, opc3, mrm), acc)
	}
}

// Encode unprefixed 3-byte 0x0F 0x3A XMM-to-XMM immediate SHA-NI ops ([REX] 0x0F 0x3A opc3 ModRM imm8: sha1rnds4).
func xaEnc0f3aXxiRaw(opc3 any, xdst any, xsrc any, imm8 any, acc any) any {
	d := xaChkReg16(xdst, "0f3a-xxi")
	s := xaChkReg16(xsrc, "0f3a-xxi")
	ib := xaChkU8(imm8, "0f3a-xxi")
	dhi := xaRegHi(d)
	shi := xaRegHi(s)
	mrm := xaModrm(3, xaRegLo(d), xaRegLo(s))
	if ((dhi == 1) || (shi == 1)) {
		return alCons(xaPk6(xaRex(0, dhi, 0, shi), 15, 58, opc3, mrm, ib), acc)
	} else {
		return alCons(xaPk5(15, 58, opc3, mrm, ib), acc)
	}
}

// Encode unprefixed 2-byte 0x0F XMM-to-XMM packed-single SSE ops ([REX] 0x0F opc2 ModRM: addps/mulps).
func xaEnc0fXxRaw(opc2 any, xdst any, xsrc any, acc any) any {
	d := xaChkReg16(xdst, "0f-xx")
	s := xaChkReg16(xsrc, "0f-xx")
	dhi := xaRegHi(d)
	shi := xaRegHi(s)
	mrm := xaModrm(3, xaRegLo(d), xaRegLo(s))
	if ((dhi == 1) || (shi == 1)) {
		return alCons(xaPk4(xaRex(0, dhi, 0, shi), 15, opc2, mrm), acc)
	} else {
		return alCons(xaPk3(15, opc2, mrm), acc)
	}
}

// Encode SSE2 pmovmskb r32, xmm (0x66 [REX] 0x0F 0xD7) extracting 16 byte sign bits.
func xaEncPmovmskbRaw(gpr any, xsrc any, acc any) any {
	ghi := xaRegHi(gpr)
	xhi := xaRegHi(xsrc)
	mrm := xaModrm(3, xaRegLo(gpr), xaRegLo(xsrc))
	if ((ghi == 1) || (xhi == 1)) {
		return alCons(xaPk5(102, xaRex(0, ghi, 0, xhi), 15, 215, mrm), acc)
	} else {
		return alCons(xaPk4(102, 15, 215, mrm), acc)
	}
}

// Encode truncating f64-to-i64 conversion (0xF2 REX.W 0x0F 0x2C ModRM).
func xaEncCvttsd2siRaw(gpr any, xmm any, acc any) any {
	rex := xaRex(1, xaRegHi(gpr), 0, xaRegHi(xmm))
	mrm := xaModrm(3, xaRegLo(gpr), xaRegLo(xmm))
	return alCons(xaPk5(242, rex, 15, 44, mrm), acc)
}

// Compose 3-byte VEX byte 1 (~R<<7 | ~X=1<<6 | ~B<<5 | mmmmm) with no SIB index extension.
func xaVexB1(r any, b any, m5 any) any {
	return ((alWrap(alShl(alWrap((1 - r)), 7)) | 64) | (alWrap(alShl(alWrap((1 - b)), 5)) | m5))
}

// Compose 3-byte VEX byte 2 (W<<7 | ~vvvv<<3 | L<<2 | pp) for AVX/AVX2/FMA.
func xaVexB2Pp(w any, vreg any, l any, pp any) any {
	return (alWrap(alShl(w, 7)) | (alWrap(alShl(alWrap((15 - (vreg & 15))), 3)) | (alWrap(alShl(l, 2)) | pp)))
}

// Compose 3-byte VEX byte 2 with fixed pp=0x66 (1) for double-precision AVX/FMA ops.
func xaVexB2(w any, vreg any) any {
	return xaVexB2Pp(w, vreg, 1, 1)
}

// Encode a 3-operand VEX register instruction with the selected vector length.
func xaEncVexRrrPpRaw(m5 any, pp any, w any, l any, opc any, dst any, src1 any, src2 any, acc any) any {
	b1 := xaVexB1(xaRegHi(dst), xaRegHi(src2), m5)
	b2 := xaVexB2Pp(w, src1, l, pp)
	mrm := xaModrm(3, xaRegLo(dst), xaRegLo(src2))
	return alCons(xaPk5(196, b1, b2, opc, mrm), acc)
}

// Encode a 3-operand 256-bit VEX register-register instruction (0xC4 b1 b2 opc ModRM).
func xaEncVexYyyPpRaw(m5 any, pp any, w any, opc any, ydst any, ysrc1 any, ysrc2 any, acc any) any {
	return xaEncVexRrrPpRaw(m5, pp, w, 1, opc, ydst, ysrc1, ysrc2, acc)
}

// Encode a 3-operand 256-bit VEX instruction with mandatory 0x66 prefix (pp=1).
func xaEncVexYyyRaw(m5 any, w any, opc any, ydst any, ysrc1 any, ysrc2 any, acc any) any {
	return xaEncVexYyyPpRaw(m5, 1, w, opc, ydst, ysrc1, ysrc2, acc)
}

// Encode a 256-bit VEX YMM memory load/store/broadcast with base+disp tail.
func xaEncVexYmemPpRaw(m5 any, pp any, opc any, yreg any, base any, disp any, acc any) any {
	b1 := xaVexB1(xaRegHi(yreg), xaRegHi(base), m5)
	b2 := xaVexB2Pp(0, 0, 1, pp)
	a1 := alCons(xaPk4(196, b1, b2, opc), acc)
	return xaEncMemTailRaw(xaRegLo(yreg), xaRegLo(base), disp, a1)
}

// Encode a 256-bit VEX YMM memory op with mandatory 0x66 prefix (pp=1).
func xaEncVexYmemRaw(m5 any, opc any, yreg any, base any, disp any, acc any) any {
	return xaEncVexYmemPpRaw(m5, 1, opc, yreg, base, disp, acc)
}

// Encode a 2-operand 256-bit VEX register-register op (vpmovmskb, vpbroadcastb) with vvvv=0.
func xaEncVexYyPpRaw(m5 any, pp any, opc any, dst any, src any, acc any) any {
	b1 := xaVexB1(xaRegHi(dst), xaRegHi(src), m5)
	b2 := xaVexB2Pp(0, 0, 1, pp)
	mrm := xaModrm(3, xaRegLo(dst), xaRegLo(src))
	return alCons(xaPk5(196, b1, b2, opc, mrm), acc)
}

// Encode the W13-D SSE2 dot/mask and VEX scalar FMA / F16C forms, with no implicit operands.
func xaEncFpxRaw(op any, ins any, acc any) any {
	d := xaChkReg16(nth(1, ins), "fpx")
	s := nth(2, ins)
	u := nth(3, ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 215, 216:
		return xaEncVexRrrPpRaw(
			2,
			1,
			func() any { if (op == 215) { return 1 }; return 0 }(),
			0,
			189,
			d,
			xaChkReg16(s, "vfnmadd231"),
			xaChkReg16(u, "vfnmadd231"),
			acc,
		)
	case 217, 218, 219, 222, 224:
		return xaEncXxRaw(
			102,
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 217:
					return 245
				case 218:
					return 96
				case 219:
					return 104
				case 222:
					return 107
				default:
					return 223
				}
			}(),
			d,
			s,
			acc,
		)
	case 220:
		imm := xaChkU8(s, "psraw")
		m := xaModrm(3, 4, xaRegLo(d))
		if (d >= 8) {
			return alCons(xaPk6(102, 65, 15, 113, m, imm), acc)
		} else {
			return alCons(xaPk5(102, 15, 113, m, imm), acc)
		}
	case 221, 223:
		r := xaChkReg16(s, "shufps/cmpps")
		imm := xaChkU8(u, "shufps/cmpps")
		opc := func() any { if (op == 221) { return 198 }; return 194 }()
		m := xaModrm(3, xaRegLo(d), xaRegLo(r))
		if ((d >= 8) || (r >= 8)) {
			return alCons(xaPk5(xaRex(0, xaRegHi(d), 0, xaRegHi(r)), 15, opc, m, imm), acc)
		} else {
			return alCons(xaPk4(15, opc, m, imm), acc)
		}
	case 225:
		return xaEncVexRrrPpRaw(2, 1, 0, 0, 19, d, 0, xaChkReg16(s, "vcvtph2ps"), acc)
	default:
		r := xaChkReg16(s, "vcvtps2ph")
		b1 := xaVexB1(xaRegHi(r), xaRegHi(d), 3)
		m := xaModrm(3, xaRegLo(r), xaRegLo(d))
		if alEqual(u, 0) {
			return alCons(xaPk6(196, b1, 121, 29, m, 0), acc)
		} else {
			panic("vcvtps2ph requires the RNE immediate 0")
		}
	}
}

// Encode AVX vextractf128 xmm, ymm, imm8 (3-byte VEX map 0F3A, opcode 0x19).
func xaEncVextractf128Raw(xdst any, ysrc any, imm8 any, acc any) any {
	b1 := xaVexB1(xaRegHi(ysrc), xaRegHi(xdst), 3)
	b2 := xaVexB2(0, 0)
	mrm := xaModrm(3, xaRegLo(ysrc), xaRegLo(xdst))
	return alCons(xaPk6(196, b1, b2, 25, mrm, (imm8 & 255)), acc)
}

// Encode a register-register ALU/compare/test operation using its opcode and the shared REX.W register fields.
func xaEncAlurrRaw(ins any, op any, acc any) any {
	operands := alTail(ins)
	return alCons(xaEncRrWord(xaAluRrOpcode(op), alHead(operands), alHead(alTail(operands))), acc)
}

// Encodes a 7-byte REX.W RIP-relative instruction (`lea`/`mov` from `vaddr+7`) using a pre-resolved target address.
func xaEncRipopDst(opc any, r any, lbl any, dst any, vaddr any, acc any) any {
	rex := xaRexW1(xaRegHi(r), 0)
	mrm := xaModrm(0, xaRegLo(r), 5)
	nxt := alWrap((vaddr + 7))
	rel := xaChkI32Lbl(alWrap((dst - nxt)), lbl)
	return alCons((504403158265495552 | (rex | (alWrap(alShl(opc, 8)) | (alWrap(alShl(mrm, 16)) | alWrap(alShl((rel & 4294967295), 24)))))), acc)
}

// Encode a 7-byte RIP-relative 64-bit lea/load/store (REX.W opc ModRM(0,r,5) rel32).
func xaEncRipopRaw(opc any, r any, lbl any, vaddr any, lbls any, acc any) any {
	return xaEncRipopDst(opc, r, lbl, xaLookupLabel(lbl, lbls), vaddr, acc)
}

// Encodes an 8/9-byte RIP-relative 128-bit XMM load (`F3 [44] 0F 6F ModRM(0,xmm&7,5) rel32`) using a resolved target.
func xaEncMovdquXripDst(xmm any, lbl any, dst any, vaddr any, acc any) any {
	x := xaChkReg16(xmm, "movdqu-xrip")
	hi := xaRegHi(x)
	mrm := xaModrm(0, xaRegLo(x), 5)
	sz := func() any { if (hi == 1) { return 9 }; return 8 }()
	rel := xaChkI32Lbl(alWrap((dst - alWrap((vaddr + sz)))), lbl)
	pfx := func() any { if (hi == 1) { return xaPk5(243, 68, 15, 111, mrm) }; return xaPk4(243, 15, 111, mrm) }()
	return alCons(xaPkU32(rel), alCons(pfx, acc))
}

// Encode an 8/9-byte RIP-relative 128-bit XMM load (`movdqu xmm, [rip + lbl]`).
func xaEncMovdquXripRaw(xmm any, lbl any, vaddr any, lbls any, acc any) any {
	return xaEncMovdquXripDst(xmm, lbl, xaLookupLabel(lbl, lbls), vaddr, acc)
}

// Encode a placeholder 8/9-byte RIP-relative `movdqu` (`rel32` zeroed at `+4` for xmm0..7, `+5` for xmm8..15).
func xaEncMovdquXripExt(xmm any, acc any) any {
	x := xaChkReg16(xmm, "movdqu-xrip")
	hi := xaRegHi(x)
	mrm := xaModrm(0, xaRegLo(x), 5)
	pfx := func() any { if (hi == 1) { return xaPk5(243, 68, 15, 111, mrm) }; return xaPk4(243, 15, 111, mrm) }()
	return alCons(xaPkU32(0), alCons(pfx, acc))
}

// Encode 64-bit immediate load using shortest form: 32-bit zero-ext, sign-ext i32, or 10-byte movabs.
func xaEncMovriRaw(dst any, imm any, acc any) any {
	hi := xaRegHi(dst)
	dlo := xaRegLo(dst)
	if alTruthy(xaU32Fits(imm)) {
		return xaEncMovriU32(hi, dlo, imm, acc)
	} else {
		rex := xaRex(1, 0, 0, hi)
		if alTruthy(xaI32Fits(imm)) {
			return alCons(xaPk3U32(rex, 199, xaModrm(3, 0, dlo), imm), acc)
		} else {
			opb := (184 + dlo)
			a1 := alCons(xaPk2(rex, opb), acc)
			return xaPushU64Raw(imm, a1)
		}
	}
}

// Encode 5/6-byte mov r32, imm32 which implicitly zero-extends to the full 64-bit GPR.
func xaEncMovriU32(hi any, dlo any, imm any, acc any) any {
	opb := (184 + dlo)
	if alEqual(hi, 1) {
		return alCons(xaPk2U32(65, opb, imm), acc)
	} else {
		return alCons(xaPk1U32(opb, imm), acc)
	}
}

// Encode base+disp memory load/store/lea with REX and automatic rsp/r12 SIB and rbp/r13 disp8 handling.
func xaEncMemopRaw(w any, opc any, r any, base any, disp any, acc any) any {
	rex := xaRex(w, xaRegHi(r), 0, xaRegHi(base))
	rl := xaRegLo(r)
	bl := xaRegLo(base)
	hassib := alEqual(bl, 4)
	if (alEqual(disp, 0) && (!(alEqual(bl, 5)))) {
		return xaEncMem0Raw(rex, opc, xaModrm(0, rl, bl), hassib, acc)
	} else if alTruthy(xaI8Fits(disp)) {
		return xaEncMem8Raw(rex, opc, xaModrm(1, rl, bl), hassib, disp, acc)
	} else {
		return xaEncMem32Raw(rex, opc, xaModrm(2, rl, bl), hassib, disp, acc)
	}
}

// Emit mod=00 memory encoding bytes with optional 0x24 SIB byte when base is rsp/r12.
func xaEncMem0Raw(rex any, opc any, mrm any, hassib any, acc any) any {
	if alTruthy(hassib) {
		return alCons(xaPk4(rex, opc, mrm, 36), acc)
	} else {
		return alCons(xaPk3(rex, opc, mrm), acc)
	}
}

// Emit mod=01 disp8 memory encoding bytes with optional 0x24 SIB byte.
func xaEncMem8Raw(rex any, opc any, mrm any, hassib any, disp any, acc any) any {
	if alTruthy(hassib) {
		return alCons(xaPk5(rex, opc, mrm, 36, disp), acc)
	} else {
		return alCons(xaPk4(rex, opc, mrm, disp), acc)
	}
}

// Emit mod=10 disp32 memory encoding bytes with optional 0x24 SIB byte.
func xaEncMem32Raw(rex any, opc any, mrm any, hassib any, disp any, acc any) any {
	d32 := xaChkI32(disp, "mem32")
	if alTruthy(hassib) {
		return alCons(xaPk1U32(36, d32), alCons(xaPk3(rex, opc, mrm), acc))
	} else {
		return alCons(xaPk3U32(rex, opc, mrm, d32), acc)
	}
}

// Encode 64-bit population count (0xF3 REX.W 0x0F 0xB8 ModRM).
func xaEncPopcntRaw(dst any, src any, acc any) any {
	rex := xaRex(1, xaRegHi(dst), 0, xaRegHi(src))
	mrm := xaModrm(3, xaRegLo(dst), xaRegLo(src))
	return alCons(xaPk5(243, rex, 15, 184, mrm), acc)
}

// Encode 9-byte GS-segment TLS load/store (0x65 REX.W opc ModRM(0,r,4) SIB(0x25) disp32).
func xaEncGsopRaw(opc any, r any, off any, acc any) any {
	rex := xaRex(1, xaRegHi(r), 0, 0)
	mrm := xaModrm(0, xaRegLo(r), 4)
	a1 := alCons(xaPk5(101, rex, opc, mrm, 37), acc)
	return alCons(xaPkU32(xaChkI32(off, "gs-offset")), a1)
}

// Emit mod=00 ModRM(+SIB) tail bytes after a multi-byte prefix/opcode.
func xaEncMemTail0Raw(rl any, bl any, hassib any, acc any) any {
	mrm := xaModrm(0, rl, bl)
	if alTruthy(hassib) {
		return alCons(xaPk2(mrm, 36), acc)
	} else {
		return alCons(xaPk1(mrm), acc)
	}
}

// Emit mod=01 ModRM(+SIB)+disp8 tail bytes after a multi-byte prefix/opcode.
func xaEncMemTail8Raw(rl any, bl any, hassib any, disp any, acc any) any {
	mrm := xaModrm(1, rl, bl)
	if alTruthy(hassib) {
		return alCons(xaPk3(mrm, 36, disp), acc)
	} else {
		return alCons(xaPk2(mrm, disp), acc)
	}
}

// Emit mod=10 ModRM(+SIB)+disp32 tail bytes after a multi-byte prefix/opcode.
func xaEncMemTail32Raw(rl any, bl any, hassib any, disp any, acc any) any {
	d32 := xaChkI32(disp, "mem-tail32")
	mrm := xaModrm(2, rl, bl)
	if alTruthy(hassib) {
		return alCons(xaPk2U32(mrm, 36, d32), acc)
	} else {
		return alCons(xaPk1U32(mrm, d32), acc)
	}
}

// Emit ModRM + optional rsp/r12 SIB + disp0/8/32 tail for SSE, VEX, LOCK, and 16-bit memory ops.
func xaEncMemTailRaw(rl any, bl any, disp any, acc any) any {
	hassib := alEqual(bl, 4)
	if (alEqual(disp, 0) && (!(alEqual(bl, 5)))) {
		return xaEncMemTail0Raw(rl, bl, hassib, acc)
	} else if alTruthy(xaI8Fits(disp)) {
		return xaEncMemTail8Raw(rl, bl, hassib, disp, acc)
	} else {
		return xaEncMemTail32Raw(rl, bl, hassib, disp, acc)
	}
}

// Encode 64-bit LOCK 0x0F atomic memory ops (lock xadd 0xC1, lock cmpxchg 0xB1).
func xaEncLock0fRaw(opc2 any, r any, base any, disp any, acc any) any {
	rex := xaRex(1, xaRegHi(r), 0, xaRegHi(base))
	rl := xaRegLo(r)
	bl := xaRegLo(base)
	a1 := alCons(xaPk4(240, rex, 15, opc2), acc)
	return xaEncMemTailRaw(rl, bl, disp, a1)
}

// Encode 64-bit LOCK XCHG [base+disp], r64 (0xF0 REX.W 0x87 + memory tail).
func xaEncLockxchgRaw(r any, base any, disp any, acc any) any {
	rex := xaRex(1, xaRegHi(r), 0, xaRegHi(base))
	rl := xaRegLo(r)
	bl := xaRegLo(base)
	a1 := alCons(xaPk3(240, rex, 135), acc)
	return xaEncMemTailRaw(rl, bl, disp, a1)
}

// Encode 64-bit extending memory load (REX.W 0x0F opc2 [base+disp]): 0xB6 movzbq, 0xB7 movzwq, 0xBF movswq.
func xaEncMovxRmRaw(opc2 any, rd any, base any, disp any, acc any) any {
	r := xaChkReg16(rd, "movx-rm")
	b := xaChkReg16(base, "movx-rm")
	rex := xaRex(1, xaRegHi(r), 0, xaRegHi(b))
	a1 := alCons(xaPk3(rex, 15, opc2), acc)
	return xaEncMemTailRaw(xaRegLo(r), xaRegLo(b), disp, a1)
}

// Encode indexed zero-extending load movzx r64, byte/word ptr [base + idx + disp] (opc2 0xB6/0xB7), rejecting rsp index.
func xaEncMovzxIdxDispRaw(opc2 any, r any, base any, idx any, disp any, acc any) any {
	if alEqual(idx, 4) {
		panic("x86-64 SIB index cannot be rsp (reg 4)")
	} else {
		rex := xaRex(1, xaRegHi(r), xaRegHi(idx), xaRegHi(base))
		rl := xaRegLo(r)
		bl := xaRegLo(base)
		il := xaRegLo(idx)
		sib := ((il * 8) + bl)
		if (alEqual(disp, 0) && (!(alEqual(bl, 5)))) {
			return alCons(xaPk5(rex, 15, opc2, xaModrm(0, rl, 4), sib), acc)
		} else if alTruthy(xaI8Fits(disp)) {
			return alCons(xaPk3(xaModrm(1, rl, 4), sib, disp), alCons(xaPk3(rex, 15, opc2), acc))
		} else {
			d32 := xaChkI32(disp, "mz-idx32")
			return alCons(xaPkU32(d32), alCons(xaPk5(rex, 15, opc2, xaModrm(2, rl, 4), sib), acc))
		}
	}
}

// Encode scaled SIB indexed load/store/lea [base + idx*(1<<sc) + disp], validating index != rsp and scale 0..3.
func xaEncIdxopDispRaw(w any, opc any, r any, base any, idx any, sc any, disp any, acc any) any {
	if alEqual(idx, 4) {
		panic("x86-64 SIB index cannot be rsp (reg 4)")
	} else {
		_sc := func() any { if ((sc >= 0) && (sc <= 3)) { return sc }; return func() any { panic(alCat("Invalid SIB scale log2: ", alStr(sc))) }() }()
		rex := xaRex(w, xaRegHi(r), xaRegHi(idx), xaRegHi(base))
		rl := xaRegLo(r)
		bl := xaRegLo(base)
		il := xaRegLo(idx)
		sib := (((_sc * 64) + (il * 8)) + bl)
		if (alEqual(disp, 0) && (!(alEqual(bl, 5)))) {
			return alCons(xaPk4(rex, opc, xaModrm(0, rl, 4), sib), acc)
		} else if alTruthy(xaI8Fits(disp)) {
			return alCons(xaPk5(rex, opc, xaModrm(1, rl, 4), sib, disp), acc)
		} else {
			d32 := xaChkI32(disp, "idxop-disp32")
			return alCons(xaPkU32(d32), alCons(xaPk4(rex, opc, xaModrm(2, rl, 4), sib), acc))
		}
	}
}

// Exact byte length of an XMM SIB memory op, the movsd / movss loads (196 / 197) and the vector moves (210 load, 211
// store): `pfx [REX] 0F opc` (REX only for an extended XMM, base or index register) or, for kinds 2 / 3 of 210 / 211,
// a 3-byte VEX + opc, then ModR/M, SIB and disp0/8/32.
func xaXidxSize(ins any) any {
	return alWrap((func() any {
		if (((alHead(ins) >= 210) && (nth(6, ins) >= 2)) ||
			(nth(1, ins) >= 8) ||
			(nth(2, ins) >= 8) ||
			(nth(3, ins) >= 8)) {
			return 4
		} else {
			return 3
		}
	}() + xaIdxDispTailLen(
		func() any { if (alHead(ins) == 211) { return nth(1, ins) }; return nth(2, ins) }(),
		nth(4, ins),
	)))
}

// Encode an XMM SIB memory op `pfx [REX] 0F opc2 /r` of xmm and [base + idx*2^sc + disp] (movsd / movss loads 196 /
// 197, the movupd / movdqu kinds of 210 / 211): rbp/r13 bases keep a disp8 0, rsp/r12 bases need no extra SIB, an
// rsp index is rejected and r12 is a legal index.
func xaEncPfxXidxRaw(pfx any, opc2 any, xmm any, base any, idx any, sc any, disp any, acc any) any {
	x := xaChkReg16(xmm, "pfx-xidx")
	b := xaChkReg16(base, "pfx-xidx")
	i := xaChkSibIdx(idx, sc)
	rex := xaRex(0, xaRegHi(x), xaRegHi(i), xaRegHi(b))
	return xaEncSibTailRaw(
		xaRegLo(x),
		b,
		i,
		sc,
		disp,
		func() any { if (rex == 64) { return alCons(xaPk3(pfx, 15, opc2), acc) }; return alCons(xaPk4(pfx, rex, 15, opc2), acc) }(),
	)
}

// Validate a SIB index register (reg 4 is the no-index encoding, so rsp is never an index) and scale log2 0..3.
func xaChkSibIdx(idx any, sc any) any {
	i := xaChkReg16(idx, "sib-index")
	if (i == 4) {
		panic("x86-64 SIB index cannot be rsp (reg 4)")
	} else if ((sc >= 0) && (sc <= 3)) {
		return i
	} else {
		panic(alCat("Invalid SIB scale log2: ", alStr(sc)))
	}
}

// Emit the ModR/M (rm = 100) + SIB + disp0/8/32 tail of [base + idx*2^sc + disp] with `rl` in ModR/M.reg; an
// rbp/r13 base has no disp0 form, so it keeps a disp8 of 0.
func xaEncSibTailRaw(rl any, b any, i any, sc any, disp any, acc any) any {
	bl := xaRegLo(b)
	sib := alWrap((alWrap((alWrap((sc * 64)) + alWrap((xaRegLo(i) * 8)))) + xaRegLo(b)))
	if ((disp == 0) && (!(bl == 5))) {
		return alCons(xaPk2(xaModrm(0, rl, 4), sib), acc)
	} else if alTruthy(xaI8Fits(disp)) {
		return alCons(xaPk3(xaModrm(1, rl, 4), sib, disp), acc)
	} else {
		return alCons(xaPkU32(xaChkI32(disp, "sib-disp32")), alCons(xaPk2(xaModrm(2, rl, 4), sib), acc))
	}
}

// Encode a SIB vector move, load `(210 x base idx disp sc kind)` or store `(211 base idx x disp sc kind)`: kind 0
// movupd (66 0F 10/11), 1 movdqu (F3 0F 6F/7F), 2 vmovupd ymm and 3 vmovdqu ymm (3-byte VEX.256 66/F3 0F carrying
// ~R, ~X and ~B; vvvv unused).
func xaEncVsibRaw(ins any, acc any) any {
	stP := (alHead(ins) == 211)
	x := func() any { if alTruthy(stP) { return nth(3, ins) }; return nth(1, ins) }()
	b := func() any { if alTruthy(stP) { return nth(1, ins) }; return nth(2, ins) }()
	i := func() any { if alTruthy(stP) { return nth(2, ins) }; return nth(3, ins) }()
	k := nth(6, ins)
	opc := func() any {
		if ((k & 1) == 0) {
			if alTruthy(stP) {
				return 17
			} else {
				return 16
			}
		} else if alTruthy(stP) {
			return 127
		} else {
			return 111
		}
	}()
	if (!((k >= 0) && (k <= 3))) {
		panic(alCat("Invalid SIB vector move kind (0..3): ", alStr(k)))
	} else if (k < 2) {
		return xaEncPfxXidxRaw(
			func() any { if (k == 0) { return 102 }; return 243 }(),
			opc,
			x,
			b,
			i,
			nth(5, ins),
			nth(4, ins),
			acc,
		)
	} else {
		xc := xaChkReg16(x, "vsib")
		bc := xaChkReg16(b, "vsib")
		ic := xaChkSibIdx(i, nth(5, ins))
		return xaEncSibTailRaw(
			xaRegLo(xc),
			bc,
			ic,
			nth(5, ins),
			nth(4, ins),
			alCons(xaPk4(
				196,
				(xaVexB1(xaRegHi(xc), xaRegHi(bc), 1) ^ alWrap(alShl(xaRegHi(ic), 6))),
				xaVexB2Pp(0, 0, 1, alWrap((k - 1))),
				opc,
			), acc),
		)
	}
}

// Encode byte conditional set (0x0F 0x90+cc r8), inserting REX=0x40 for spl/bpl/sil/dil and 0x41 for r8b..r15b.
func xaEncSetccRaw(cc any, dst any, acc any) any {
	d := xaChkReg16(dst, "setcc")
	opc2 := alWrap((144 + xaCcCode(cc)))
	mrm := xaModrm(3, 0, xaRegLo(d))
	if (d <= 3) {
		return alCons(xaPk3(15, opc2, mrm), acc)
	} else if (d <= 7) {
		return alCons(xaPk4(64, 15, opc2, mrm), acc)
	} else {
		return alCons(xaPk4(65, 15, opc2, mrm), acc)
	}
}

// Encode in-place byte-to-64-bit zero-extension movzx r32, r8 with proper REX for regs 4..15.
func xaEncMovzxRbRaw(dst any, acc any) any {
	d := xaChkReg16(dst, "movzx-rb")
	dl := xaRegLo(d)
	mrm := xaModrm(3, dl, dl)
	if (d <= 3) {
		return alCons(xaPk3(15, 182, mrm), acc)
	} else if (d <= 7) {
		return alCons(xaPk4(64, 15, 182, mrm), acc)
	} else {
		return alCons(xaPk4(69, 15, 182, mrm), acc)
	}
}

// Encode sign-extended 32-bit immediate store to 64-bit memory (REX.W 0xC7 /0 [base+disp], imm32).
func xaEncMovMi64Raw(base any, disp any, imm any, acc any) any {
	b := xaChkReg16(base, "mov-mi64")
	i32 := xaChkI32(imm, "mov-mi64")
	rex := xaRex(1, 0, 0, xaRegHi(b))
	__th_1 := acc
	__th_2 := alCons(xaPk2(rex, 199), __th_1)
	__th_3 := xaEncMemTailRaw(0, xaRegLo(b), disp, __th_2)
	return alCons(xaPkU32(i32), __th_3)
}

// Encode 16-bit register store to memory (0x66 [REX] 0x89 [base+disp], r16).
func xaEncMovMr16Raw(base any, disp any, rs any, acc any) any {
	b := xaChkReg16(base, "mov-mr16")
	r := xaChkReg16(rs, "mov-mr16")
	rhi := xaRegHi(r)
	bhi := xaRegHi(b)
	a1 := func() any { if ((rhi == 1) || (bhi == 1)) { return alCons(xaPk3(102, xaRex(0, rhi, 0, bhi), 137), acc) }; return alCons(xaPk2(102, 137), acc) }()
	return xaEncMemTailRaw(xaRegLo(r), xaRegLo(b), disp, a1)
}

// Encode 8/16/32-to-64-bit sign-extending register move (0x0F 0xBE / 0x0F 0xBF / 0x63).
func xaEncMovsxRrRaw(wty any, rd any, rs any, acc any) any {
	r := xaChkReg16(rd, "movsx-rr")
	s := xaChkReg16(rs, "movsx-rr")
	rex := xaRex(1, xaRegHi(r), 0, xaRegHi(s))
	mrm := xaModrm(3, xaRegLo(r), xaRegLo(s))
	__xar_case_k := wty
	switch __xar_case_k {
	case 32:
		return alCons(xaPk3(rex, 99, mrm), acc)
	case 16:
		return alCons(xaPk4(rex, 15, 191, mrm), acc)
	case 8:
		return alCons(xaPk4(rex, 15, 190, mrm), acc)
	default:
		panic(alCat("movsx-rr: invalid width: ", alStr(wty)))
	}
}

// Encode 13-byte GS-segment 64-bit immediate store (0x65 0x48 0xC7 0x04 0x25 off32 imm32).
func xaEncMovGsi64Raw(off any, imm any, acc any) any {
	o32 := xaChkI32(off, "mov-gsi64-off")
	i32 := xaChkI32(imm, "mov-gsi64-imm")
	__th_1 := acc
	__th_2 := alCons(xaPk5(101, 72, 199, 4, 37), __th_1)
	__th_3 := alCons(xaPkU32(o32), __th_2)
	return alCons(xaPkU32(i32), __th_3)
}

// Encode 2-operand 64-bit signed multiply (REX.W 0x0F 0xAF ModRM).
func xaEncImulrrRaw(dst any, src any, acc any) any {
	rex := xaRex(1, xaRegHi(dst), 0, xaRegHi(src))
	mrm := xaModrm(3, xaRegLo(dst), xaRegLo(src))
	return alCons(xaPk4(rex, 15, 175, mrm), acc)
}

// Encode 64-bit immediate shift, using 0xD1 with an implicit count of one.
func xaEncShiftrRaw(op any, dst any, cnt any, acc any) any {
	rex := xaRex(1, 0, 0, xaRegHi(dst))
	mrm := xaModrm(3, xaShiftExt(op), xaRegLo(dst))
	if (cnt == 1) {
		return alCons(xaPk3(rex, 209, mrm), acc)
	} else {
		return alCons(xaPk4(rex, 193, mrm, cnt), acc)
	}
}

// Encode 64-bit 0xF7 unary/wide-mul/div ops (not, neg, mul, imul, div, idiv).
func xaEncUnaryRaw(op any, dst any, acc any) any {
	rex := xaRex(1, 0, 0, xaRegHi(dst))
	mrm := xaModrm(3, xaUnaryExt(op), xaRegLo(dst))
	return alCons(xaPk3(rex, 247, mrm), acc)
}

// Encode 32-bit unsigned `div r32` ([REX.B] 0xF7 /6), zero-extending quotient EAX -> RAX.
func xaEncDiv32Raw(dst any, acc any) any {
	mrm := xaModrm(3, 6, xaRegLo(dst))
	if (dst >= 8) {
		return alCons(xaPk3(65, 247, mrm), acc)
	} else {
		return alCons(xaPk2(247, mrm), acc)
	}
}

// Encode test r64, imm using compact 8-bit test for 0..127 or REX.W 0xF7 /0 imm32 otherwise.
func xaEncTestriRaw(dst any, imm any, acc any) any {
	if ((imm >= 0) && (imm <= 127)) {
		return xaEncTestri8Raw(dst, imm, acc)
	} else {
		rex := xaRex(1, 0, 0, xaRegHi(dst))
		mrm := xaModrm(3, 0, xaRegLo(dst))
		return alCons(xaPk3U32(rex, 247, mrm, xaChkI32(imm, "test-ri")), acc)
	}
}

// Encode compact 8-bit test r8, imm8 (0xA8 for al, 0xF6 /0 with REX for spl..r15b).
func xaEncTestri8Raw(dst any, imm any, acc any) any {
	if (dst == 0) {
		return alCons(xaPk2(168, imm), acc)
	} else if (dst <= 3) {
		return alCons(xaPk3(246, xaModrm(3, 0, dst), imm), acc)
	} else if (dst <= 7) {
		return alCons(xaPk4(64, 246, xaModrm(3, 0, dst), imm), acc)
	} else {
		return alCons(xaPk4(65, 246, xaModrm(3, 0, xaRegLo(dst)), imm), acc)
	}
}

// Prefer the sign-extended imm8 form, then the shorter accumulator imm32 form when available.
func xaEncAluriRaw(op any, dst any, imm any, acc any) any {
	rex := xaRex(1, 0, 0, xaRegHi(dst))
	ext := xaAluRiExt(op)
	mrm := xaModrm(3, ext, xaRegLo(dst))
	if alTruthy(xaI8Fits(imm)) {
		return alCons(xaPk4(rex, 131, mrm, imm), acc)
	} else if (dst == 0) {
		return alCons(xaPk2U32(rex, alWrap((5 + alWrap(alShl(ext, 3)))), xaChkI32(imm, "alu-ri")), acc)
	} else {
		return alCons(xaPk3U32(rex, 129, mrm, xaChkI32(imm, "alu-ri")), acc)
	}
}

// Assembler pass 1: walk numeric IR computing exact section size and recording label addresses.
// Return nil on a symbolic opcode so callers with mixed input can normalize and retry.
func xaPass1Loop(insts any, pos any, vbase any, tbl any) any {
	if (insts == nil) {
		return alCons(pos, tbl)
	} else {
		ins := alHead(insts)
		rest := alTail(insts)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 0:
			return xaPass1Loop(rest, pos, vbase, xaLblPut(alHead(alTail(ins)), alWrap((vbase + pos)), tbl))
		case 46, 47:
			return xaPass1Loop(rest, alWrap((pos + 8)), vbase, tbl)
		case 48:
			return xaPass1Loop(rest, alWrap((pos + alLen(alHead(alTail(ins))))), vbase, tbl)
		case 49:
			return xaPass1Loop(rest, alWrap((pos + alHead(alTail(ins)))), vbase, tbl)
		case 50:
			return xaPass1Loop(rest, alWrap((pos + xaAlign8Pad(pos))), vbase, tbl)
		default:
			if numberp(op) {
				return xaPass1Loop(rest, alWrap((pos + xaInstSize(ins, pos))), vbase, tbl)
			} else {
				return nil
			}
		}
	}
}

// Fuse the all-numeric check into sizing when emitting data. A mixed stream retries from the original
// position and label table, returning `(numeric-insts size . labels)` for pass 2. Public: src/xa_comp_mod_mir.aln
// sizes its data the same way, so a per-module XAO build must link it.
func xaPass1Data(insts any, pos any, vbase any, tbl any) any {
	p1 := xaPass1Loop(insts, pos, vbase, tbl)
	if (p1 == nil) {
		norm := xaNormInstsLoop(insts, nil)
		return alCons(norm, xaPass1Loop(norm, pos, vbase, tbl))
	} else {
		return alCons(insts, p1)
	}
}

// Use one chunk for common data words. The generic encoder handles arbitrary-precision integers.
func xaPushDataU64Raw(n any, acc any) any {
	if alEq(n, 0) {
		return alCons(-8, acc)
	} else if ((n >= -1152921504606846976) && (n <= 1152921504606846975)) {
		return alCons(bytesU64(n), acc)
	} else {
		return xaPushU64Raw(n, acc)
	}
}

// Assembler pass 2: encode IR at its resolved vaddr, using one byte chunk per data word.
func xaPass2RawLoop(insts any, pos any, vbase any, lbls any, acc any) any {
	if (insts == nil) {
		return acc
	} else {
		ins := alHead(insts)
		rest := alTail(insts)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 0:
			return xaPass2RawLoop(rest, pos, vbase, lbls, acc)
		case 46:
			return xaPass2RawLoop(rest, alWrap((pos + 8)), vbase, lbls, xaPushDataU64Raw(alHead(alTail(ins)), acc))
		case 47:
			return xaPass2RawLoop(
				rest,
				alWrap((pos + 8)),
				vbase,
				lbls,
				xaPushDataU64Raw(xaLookupLabel(alHead(alTail(ins)), lbls), acc),
			)
		case 48:
			s := alHead(alTail(ins))
			n := alLen(s)
			return xaPass2RawLoop(
				rest,
				alWrap((pos + n)),
				vbase,
				lbls,
				func() any { if (n == 0) { return acc }; return alCons(s, acc) }(),
			)
		case 49:
			n := alHead(alTail(ins))
			return xaPass2RawLoop(rest, alWrap((pos + n)), vbase, lbls, xaPushZerosRaw(n, acc))
		case 50:
			pad := xaAlign8Pad(pos)
			return xaPass2RawLoop(
				rest,
				alWrap((pos + pad)),
				vbase,
				lbls,
				xaPushZerosRaw(xaAlign8Pad(alWrap((vbase + pos))), acc),
			)
		default:
			sz := xaInstSize(ins, pos)
			va := alWrap((vbase + pos))
			nacc := xaEncInstRaw(ins, va, lbls, acc)
			return xaPass2RawLoop(rest, alWrap((pos + sz)), vbase, lbls, nacc)
		}
	}
}

// Round a byte offset up to the next 4096-byte Linux ELF page boundary.
func xaPageAlign(n any) any {
	rem := alMod(n, 4096)
	if alEqual(rem, 0) {
		return n
	} else {
		diff := (4096 - rem)
		return (n + diff)
	}
}

// Emit the 64-byte static Linux x86-64 ELF64 executable header (ET_EXEC, EM_X86_64) declaring `phnum` PHDRs at offset 64.
func xaPushElfEhdrPhnumRaw(entry any, phnum any, acc any) any {
	__th_1 := acc
	__th_2 := alCons(xaPk4(127, 69, 76, 70), __th_1)
	__th_3 := alCons(xaPk4(2, 1, 1, 0), __th_2)
	__th_4 := alCons(-8, __th_3)
	__th_5 := alCons(xaPk4(2, 0, 62, 0), __th_4)
	__th_6 := alCons(xaPk4(1, 0, 0, 0), __th_5)
	__th_7 := xaPushU64Raw(entry, __th_6)
	__th_8 := xaPushU64Raw(64, __th_7)
	__th_9 := alCons(-12, __th_8)
	__th_10 := alCons(xaPk4(64, 0, 56, 0), __th_9)
	__th_11 := alCons(xaPkU32(phnum), __th_10)
	return alCons(-4, __th_11)
}

// Emit the 64-byte static Linux x86-64 ELF64 executable header (ET_EXEC, EM_X86_64, 2 PHDRs).
func xaPushElfEhdrRaw(entry any, acc any) any {
	return xaPushElfEhdrPhnumRaw(entry, 2, acc)
}

// First code byte offset of a standard 2-PHDR ELF64 image: 64B header + 2x56B PHDRs (176B) padded to 32B (192B = 0xc0).
func xaElfCodeOff() any {
	return 192
}

// First code byte offset of a 3-PHDR AIR ELF image: 64-byte header + 3 x 56-byte PHDRs + 40-byte JIT note (272B)
// padded to a 32-byte boundary (288B = 0x120).
func xaElfAirJitCodeOff() any {
	return 288
}

// Validate that `code-off` is 32-byte aligned and >= `hdr-bytes`, returning the zero-pad byte count.
func xaElfHdrPad(codeOff any, hdrBytes any) any {
	pad := (codeOff - hdrBytes)
	if ((!((codeOff & 31) == 0)) || (pad < 0)) {
		panic(alCat("ELF code-off not 32-byte aligned or < headers: ", alStr(codeOff)))
	} else {
		return pad
	}
}

// Emit the PT_NOTE PHDR (file offset 232, inside the first PT_LOAD) followed by the 40-byte `ALIEN_AIR_1` note
// (type 0x41495201) whose NUL-terminated 15-char `desc` (`M4B_X64_JIT_V01`, `A64_AIR_JIT_V01`) tags JIT-capable
// AIR compiler binaries; it must be the last PHDR so the note bytes land at 232..272.
func xaPushAirJitNoteRaw(vbase any, desc any, acc any) any {
	if (!(stringp(desc) && (alLen(desc) == 15))) {
		panic("AIR JIT ELF note descriptor must be a 15-byte string")
	} else {
		nva := (vbase + 232)
		__th_1 := acc
		__th_2 := alCons(xaPkU32(4), __th_1)
		__th_3 := alCons(xaPkU32(4), __th_2)
		__th_4 := xaPushU64Raw(232, __th_3)
		__th_5 := xaPushU64Raw(nva, __th_4)
		__th_6 := xaPushU64Raw(nva, __th_5)
		__th_7 := xaPushU64Raw(40, __th_6)
		__th_8 := xaPushU64Raw(40, __th_7)
		__th_9 := xaPushU64Raw(4, __th_8)
		__th_10 := alCons(xaPkU32(12), __th_9)
		__th_11 := alCons(xaPkU32(16), __th_10)
		__th_12 := alCons(xaPkU32(1095324161), __th_11)
		__th_13 := alCons(alCat("ALIEN_", "AIR_1"), __th_12)
		__th_14 := alCons(-1, __th_13)
		__th_15 := alCons(desc, __th_14)
		return alCons(-1, __th_15)
	}
}

// Emit one 56-byte PT_LOAD ELF64 program header with 4096-byte page alignment.
func xaPushElfPhdrRaw(flags any, off any, vaddr any, filesz any, memsz any, acc any) any {
	__th_1 := acc
	__th_2 := alCons(xaPkU32(1), __th_1)
	__th_3 := alCons(xaPkU32(flags), __th_2)
	__th_4 := xaPushU64Raw(off, __th_3)
	__th_5 := xaPushU64Raw(vaddr, __th_4)
	__th_6 := xaPushU64Raw(vaddr, __th_5)
	__th_7 := xaPushU64Raw(filesz, __th_6)
	__th_8 := xaPushU64Raw(memsz, __th_7)
	return xaPushU64Raw(4096, __th_8)
}

// Return the non-negative magnitude of an integer for branch-relaxation distance bounds.
func xaAbsVal(n any) any {
	if (n < 0) {
		return (0 - n)
	} else {
		return n
	}
}

// Pre-relaxation pass recording each label's initial vaddr and cumulative alignment-directive count.
func xaPass1AlignLoop(insts any, pos any, vbase any, acnt any, tbl any) any {
	if (insts == nil) {
		return alCons(pos, tbl)
	} else {
		ins := alHead(insts)
		op := alHead(ins)
		if (op == 0) {
			return xaPass1AlignLoop(
				alTail(insts),
				pos,
				vbase,
				acnt,
				xaLblPut(nth(1, ins), alCons(alWrap((vbase + pos)), acnt), tbl),
			)
		} else {
			sz := xaInstSize(ins, pos)
			if ((op == 51) || (op == 50)) {
				return xaPass1AlignLoop(alTail(insts), alWrap((pos + sz)), vbase, alWrap((acnt + 1)), tbl)
			} else if (((op == 191) || (op == 267)) && (alTail(ins) == nil)) {
				return xaPass1AlignLoop(
					alTail(insts),
					alWrap((pos + sz)),
					vbase,
					alWrap((acnt + func() any { if (op == 267) { return 5 }; return 3 }())),
					tbl,
				)
			} else {
				return xaPass1AlignLoop(alTail(insts), alWrap((pos + sz)), vbase, acnt, tbl)
			}
		}
	}
}

// Bound rel8 using the full signed range, accounting for the branch's own shrink on forward edges.
// Intervening instructions never grow; each alignment directive adds <= 15B (align32 counts as 3, align64 as 5).
// local
func xaRel8SpanP(dst any, pos any, aligns any, nearSize any) any {
	gap := alWrap((dst - pos))
	pad := alWrap((xaAbsVal(aligns) * 15))
	if (gap > 0) {
		return (alWrap((alWrap((gap - nearSize)) + pad)) <= 127)
	} else {
		return (alWrap((alWrap((2 - gap)) + pad)) <= 128)
	}
}

// Test a branch's short displacement against the pre-relaxation label table.
func xaCanShortBrP(lbl any, va any, acnt any, tbl any, nearSize any) any {
	info := xaSbGetVal(lbl, tbl)
	return alAnd(
		(!(info == nil)),
		func() any {
			return xaRel8SpanP(alHead(info), va, alWrap((alTail(info) - acnt)), nearSize)
		},
	)
}

// Single-pass branch relaxation: shrink qualifying jmp/jcc to 2-byte short forms while recording final label vaddrs.
func xaRelaxPass1Loop(insts any, oldp any, newp any, vbase any, acnt any, tbla any, tbl1 any, acc any) any {
	if (insts == nil) {
		return []any{newp, tbl1, reverse(acc)}
	} else {
		ins := alHead(insts)
		op := alHead(ins)
		if (op == 0) {
			return xaRelaxPass1Loop(
				alTail(insts),
				oldp,
				newp,
				vbase,
				acnt,
				tbla,
				xaLblPut(nth(1, ins), alWrap((vbase + newp)), tbl1),
				alCons(ins, acc),
			)
		} else if (op == 51) {
			return xaRelaxP1Align16(ins, alTail(insts), oldp, newp, vbase, acnt, tbla, tbl1, acc)
		} else if (op == 50) {
			return xaRelaxP1Align8(ins, alTail(insts), oldp, newp, vbase, acnt, tbla, tbl1, acc)
		} else if (((op == 191) || (op == 267)) && (alTail(ins) == nil)) {
			m := func() any { if (op == 267) { return 63 }; return 31 }()
			osz := (alWrap((0 - oldp)) & m)
			nsz := (alWrap((0 - newp)) & m)
			return xaRelaxPass1Loop(
				alTail(insts),
				alWrap((oldp + osz)),
				alWrap((newp + nsz)),
				vbase,
				alWrap((acnt + func() any { if (op == 267) { return 5 }; return 3 }())),
				tbla,
				tbl1,
				alCons([]any{op, nsz}, acc),
			)
		} else {
			va := alWrap((vbase + oldp))
			if ((op == 5) && alTruthy(xaCanShortBrP(nth(2, ins), va, acnt, tbla, 6))) {
				return xaRelaxPass1Loop(
					alTail(insts),
					alWrap((oldp + 6)),
					alWrap((newp + 2)),
					vbase,
					acnt,
					tbla,
					tbl1,
					alCons([]any{6, nth(1, ins), nth(2, ins)}, acc),
				)
			} else if ((op == 7) && alTruthy(xaCanShortBrP(nth(1, ins), va, acnt, tbla, 5))) {
				return xaRelaxPass1Loop(
					alTail(insts),
					alWrap((oldp + 5)),
					alWrap((newp + 2)),
					vbase,
					acnt,
					tbla,
					tbl1,
					alCons([]any{8, nth(1, ins)}, acc),
				)
			} else {
				sz := xaInstSize(ins, oldp)
				return xaRelaxPass1Loop(
					alTail(insts),
					alWrap((oldp + sz)),
					alWrap((newp + sz)),
					vbase,
					acnt,
					tbla,
					tbl1,
					alCons(ins, acc),
				)
			}
		}
	}
}

// Track old vs relaxed 16-byte alignment padding deltas during branch relaxation.
func xaRelaxP1Align16(ins any, rem any, oldp any, newp any, vbase any, acnt any, tbla any, tbl1 any, acc any) any {
	osz := xaAlign16Pad(oldp)
	nsz := xaAlign16Pad(newp)
	return xaRelaxPass1Loop(
		rem,
		alWrap((oldp + osz)),
		alWrap((newp + nsz)),
		vbase,
		alWrap((acnt + 1)),
		tbla,
		tbl1,
		alCons(ins, acc),
	)
}

// Track old vs relaxed 8-byte alignment padding deltas during branch relaxation.
func xaRelaxP1Align8(ins any, rem any, oldp any, newp any, vbase any, acnt any, tbla any, tbl1 any, acc any) any {
	osz := xaAlign8Pad(oldp)
	nsz := xaAlign8Pad(newp)
	return xaRelaxPass1Loop(
		rem,
		alWrap((oldp + osz)),
		alWrap((newp + nsz)),
		vbase,
		alWrap((acnt + 1)),
		tbla,
		tbl1,
		alCons(ins, acc),
	)
}

// A straight-line immediate load or self-XOR already supplies the exact qword for a TC store.
// Never look past a label (alternate entry), nor change an out-of-range immediate diagnostic.
// local
func xaX64TcStoreSrc(prev any, ins any) any {
	imm := nth(2, ins)
	op := alHead(prev)
	if (alEq(op, 4) && alEqual(nth(2, prev), imm) && alTruthy(xaI32Fits(imm))) {
		return alHead(alTail(prev))
	} else if ((alEq(op, 27) || alEq(op, 163)) && alEq(imm, 0) && alEq(alHead(alTail(prev)), nth(2, prev))) {
		return alHead(alTail(prev))
	} else {
		return nil
	}
}

// Copy just the prefix leading up to a rewrite. The unchanged tail can be shared with the original IR.
func xaX64CompactTcPrefix(xs any, end any, acc any) any {
	if alEq(xs, end) {
		return acc
	} else {
		return xaX64CompactTcPrefix(alTail(xs), end, alCons(alHead(xs), acc))
	}
}

// Replace immediate TC stores after existing producers, saving four bytes without new instructions or clobbers.
// local
func xaX64CompactTcLoop(xs any, prev any, start any, acc any) any {
	if (xs == nil) {
		return xaRevPrepend(acc, start)
	} else if alEq(caar(xs), 150) {
		reg := xaX64TcStoreSrc(prev, alHead(xs))
		if (reg == nil) {
			return xaX64CompactTcLoop(alTail(xs), alHead(xs), start, acc)
		} else {
			return xaX64CompactTcLoop(
				alTail(xs),
				alHead(xs),
				alTail(xs),
				alCons([]any{71, alHead(alTail(alHead(xs))), reg}, xaX64CompactTcPrefix(start, xs, acc)),
			)
		}
	} else {
		return xaX64CompactTcLoop(alTail(xs), alHead(xs), start, acc)
	}
}

// Compact numeric x86 code after the IR optimizers and ABI checks, before sizing and relocations.
func xaX64CompactTcStores(insts any) any {
	return xaX64CompactTcLoop(insts, nil, insts, nil)
}

// Normalize, pre-measure, and relax a code IR chunk into final size, label table, and shrunk IR.
func xaRelaxCodeChunk(insts any, startpos any, vbase any, seedtbl any) any {
	ninsts := xaX64CompactTcStores(xaNormInsts(insts))
	p1a := xaPass1AlignLoop(ninsts, startpos, vbase, 0, nil)
	return xaRelaxPass1Loop(ninsts, startpos, startpos, vbase, 0, alTail(p1a), seedtbl, nil)
}

// Assemble code/data/bss into a 2-segment (RX text + RW data/bss) static ELF64 image at vbase 0x400000.
func xaEmitElfCore(codeinsts any, datainsts any, bsssize any) any {
	vbase := 4194304
	codeoff := xaElfCodeOff()
	rel := xaRelaxCodeChunk(codeinsts, codeoff, vbase, nil)
	codeend := alHead(rel)
	tbl1 := nth(1, rel)
	rcode := nth(2, rel)
	dnorm := xaNormInsts(datainsts)
	dataoff := xaPageAlign(codeend)
	datavaddr := (vbase + dataoff)
	p1d := xaPass1Loop(dnorm, 0, datavaddr, tbl1)
	datasz := alHead(p1d)
	tbl2 := alTail(p1d)
	bsspad := xaAlign8Pad(datasz)
	bssvaddr := ((datavaddr + datasz) + bsspad)
	tbl3 := xaLblPut("xa_bss_base", bssvaddr, tbl2)
	entry := xaLookupLabel("_start", tbl3)
	dmemsz := ((datasz + bsspad) + bsssize)
	r0 := xaPushElfEhdrRaw(entry, nil)
	r1 := xaPushElfPhdrRaw(5, 0, vbase, codeend, codeend, r0)
	r2 := xaPushElfPhdrRaw(6, dataoff, datavaddr, datasz, dmemsz, r1)
	r2p := xaPushZerosRaw(xaElfHdrPad(codeoff, 176), r2)
	r3 := xaPass2RawLoop(rcode, codeoff, vbase, tbl3, r2p)
	padlen := (dataoff - codeend)
	r4 := xaPushZerosRaw(padlen, r3)
	r5 := xaPass2RawLoop(dnorm, 0, datavaddr, tbl3, r4)
	chunks := reverse(r5)
	totbytes := (dataoff + datasz)
	codesz := (codeend - codeoff)
	return []any{chunks, totbytes, codesz, datasz, tbl3}
}

// Assemble code/data/bss into (totbytes . packed-chunks) ready for direct binary ELF output.
func xaEmitElfPacked(codeinsts any, datainsts any, bsssize any) any {
	core := xaEmitElfCore(codeinsts, datainsts, bsssize)
	return alCons(nth(1, core), alHead(core))
}

// Initialize a streaming incremental assembler state (current-pos global-label-map reverse-chunk-acc).
func xaStreamNew(startpos any, seedtbl any) any {
	return []any{startpos, seedtbl, nil}
}

// Emit a rel32 jmp/call opcode byte plus an unresolved (label . next-vaddr) patch placeholder.
func xaStreamPushRel5(opc any, lbl any, vaddr any, acc any) any {
	pfx := xaPk1(opc)
	a1 := alCons(pfx, acc)
	nxt := alWrap((vaddr + 5))
	ref := alCons(lbl, nxt)
	return alCons(ref, a1)
}

// Emit a resolved rel32 jmp/call immediately if target is known, else emit a streaming patch ref.
func xaStreamEncRel5(opc any, lbl any, vaddr any, lbls any, acc any) any {
	dst := xaLblGetVal(lbl, lbls)
	if (dst == nil) {
		return xaStreamPushRel5(opc, lbl, vaddr, acc)
	} else {
		return xaEncRel5Dst(opc, lbl, dst, vaddr, acc)
	}
}

// Emit a near jcc 2-byte opcode plus an unresolved (label . next-vaddr) patch placeholder.
func xaStreamPushJcc(cc any, lbl any, vaddr any, acc any) any {
	ccnum := xaCcCode(cc)
	opc2 := alWrap((128 + ccnum))
	pfx := xaPk2(15, opc2)
	a1 := alCons(pfx, acc)
	nxt := alWrap((vaddr + 6))
	ref := alCons(lbl, nxt)
	return alCons(ref, a1)
}

// Emit a resolved near jcc immediately if target is known, else emit a streaming patch ref.
func xaStreamEncJcc(cc any, lbl any, vaddr any, lbls any, acc any) any {
	dst := xaLblGetVal(lbl, lbls)
	if (dst == nil) {
		return xaStreamPushJcc(cc, lbl, vaddr, acc)
	} else {
		return xaEncJccDst(cc, lbl, dst, vaddr, acc)
	}
}

// Emit a RIP-relative op's REX+opcode+ModRM prefix plus an unresolved (label . next-vaddr) placeholder.
func xaStreamPushRipop(opc any, r any, lbl any, vaddr any, acc any) any {
	rex := xaRexW1(xaRegHi(r), 0)
	mrm := xaModrm(0, xaRegLo(r), 5)
	pfx := (216172782113783808 | (rex | (alWrap(alShl(opc, 8)) | alWrap(alShl(mrm, 16)))))
	a1 := alCons(pfx, acc)
	nxt := alWrap((vaddr + 7))
	ref := alCons(lbl, nxt)
	return alCons(ref, a1)
}

// Emit a resolved RIP-relative op immediately if target is known, else emit a streaming patch ref.
func xaStreamEncRipop(opc any, r any, lbl any, vaddr any, lbls any, acc any) any {
	dst := xaLblGetVal(lbl, lbls)
	if (dst == nil) {
		return xaStreamPushRipop(opc, r, lbl, vaddr, acc)
	} else {
		return xaEncRipopDst(opc, r, lbl, dst, vaddr, acc)
	}
}

// Emit a resolved RIP-relative movdqu load if target is known, else emit prefix + streaming rel32 patch ref.
func xaStreamEncMovdquXrip(xmm any, lbl any, vaddr any, lbls any, acc any) any {
	dst := xaLblGetVal(lbl, lbls)
	if (dst == nil) {
		x := xaChkReg16(xmm, "movdqu-xrip")
		hi := xaRegHi(x)
		mrm := xaModrm(0, xaRegLo(x), 5)
		sz := func() any { if (hi == 1) { return 9 }; return 8 }()
		pfx := func() any { if (hi == 1) { return xaPk5(243, 68, 15, 111, mrm) }; return xaPk4(243, 15, 111, mrm) }()
		return alCons(alCons(lbl, alWrap((vaddr + sz))), alCons(pfx, acc))
	} else {
		return xaEncMovdquXripDst(xmm, lbl, dst, vaddr, acc)
	}
}

// Packs a pass-1 byte offset and alignment count into one fixnum `(pos << 20) | acnt` (falling back to a
// cons pair) for allocation-free short-branch checks.
func xaPackPosAcnt(pos any, acnt any) any {
	if ((pos >= 0) && (pos < 1099511627776) && (acnt >= 0) && (acnt < 1048576)) {
		return (alWrap(alShl(pos, 20)) | acnt)
	} else {
		return alCons(pos, acnt)
	}
}

// Apply the same rel8 bound to the compact streaming label table.
func xaCanShortBrPosP(lbl any, pos any, acnt any, tbl any, nearSize any) any {
	info := xaLblGetVal(lbl, tbl)
	if (info == nil) {
		return nil
	} else {
		dstp := func() any { if pairp(info) { return alHead(info) }; return alShr(info, 20) }()
		dstac := func() any { if pairp(info) { return alTail(info) }; return (info & 1048575) }()
		return xaRel8SpanP(dstp, pos, alWrap((dstac - acnt)), nearSize)
	}
}

// Fused pass-1 scan over one function's numeric IR. The public cursor is a byte run since the last event;
// the inner loop keeps the run's origin fixed and only computes its length when it records an event.
func xaStreamPass1AlignFn(insts any, pos any, run any, evts any, meta any) any {
	return xaStreamPass1AlignCursor(insts, pos, alWrap((pos - run)), evts, meta)
}

// Sizes instructions and records compact label, branch and alignment events. `meta` packs
// hasbr|acnt<<1|nlbls<<21. Returns nil if symbolic opcodes require normalization.
// local
func xaStreamPass1AlignCursor(insts any, pos any, origin any, evts any, meta any) any {
	if (insts == nil) {
		return []any{pos, alWrap((pos - origin)), evts, alShr(meta, 21), (!((meta & 1) == 0))}
	} else {
		ins := alHead(insts)
		rest := alTail(insts)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 0:
			lbl := alHead(alTail(ins))
			pa := xaPackPosAcnt(pos, (alShr(meta, 1) & 1048575))
			return xaStreamPass1AlignCursor(
				rest,
				pos,
				pos,
				alCons(alCons(alWrap(alShl(alWrap((pos - origin)), 6)), alCons(pa, lbl)), evts),
				alWrap((meta + 2097152)),
			)
		case 1, 22, 23, 24, 25, 26, 27, 28, 29, 30:
			return xaStreamPass1AlignCursor(rest, alWrap((pos + 3)), origin, evts, meta)
		case 2, 14:
			t1 := alTail(ins)
			t2 := alTail(t1)
			bl := (alHead(t2) & 7)
			disp := alHead(alTail(t2))
			sib := func() any { if (bl == 4) { return 1 }; return 0 }()
			sz := func() any {
				if ((disp == 0) && (!(bl == 5))) {
					return alWrap((3 + sib))
				} else if ((disp >= -128) && (disp <= 127)) {
					return alWrap((4 + sib))
				} else {
					return alWrap((7 + sib))
				}
			}()
			return xaStreamPass1AlignCursor(rest, alWrap((pos + sz)), origin, evts, meta)
		case 3, 39:
			t1 := alTail(ins)
			bl := (alHead(t1) & 7)
			disp := alHead(alTail(t1))
			sib := func() any { if (bl == 4) { return 1 }; return 0 }()
			sz := func() any {
				if ((disp == 0) && (!(bl == 5))) {
					return alWrap((3 + sib))
				} else if ((disp >= -128) && (disp <= 127)) {
					return alWrap((4 + sib))
				} else {
					return alWrap((7 + sib))
				}
			}()
			return xaStreamPass1AlignCursor(rest, alWrap((pos + sz)), origin, evts, meta)
		case 4:
			t1 := alTail(ins)
			sz := xaMovriSize(alHead(t1), alHead(alTail(t1)))
			return xaStreamPass1AlignCursor(rest, alWrap((pos + sz)), origin, evts, meta)
		case 5:
			lbl := alHead(alTail(alTail(ins)))
			pa := xaPackPosAcnt(pos, (alShr(meta, 1) & 1048575))
			next := alWrap((pos + 6))
			return xaStreamPass1AlignCursor(
				rest,
				next,
				next,
				alCons(alCons((alWrap(alShl(alWrap((pos - origin)), 6)) | 5), alCons(pa, lbl)), evts),
				(meta | 1),
			)
		case 6, 8:
			return xaStreamPass1AlignCursor(rest, alWrap((pos + 2)), origin, evts, meta)
		case 7:
			lbl := alHead(alTail(ins))
			pa := xaPackPosAcnt(pos, (alShr(meta, 1) & 1048575))
			next := alWrap((pos + 5))
			return xaStreamPass1AlignCursor(
				rest,
				next,
				next,
				alCons(alCons((alWrap(alShl(alWrap((pos - origin)), 6)) | 7), alCons(pa, lbl)), evts),
				(meta | 1),
			)
		case 9:
			return xaStreamPass1AlignCursor(rest, alWrap((pos + 5)), origin, evts, meta)
		case 10, 11, 12, 31, 32, 33, 266:
			args := alTail(ins)
			sz := func() any { if (op == 266) { return xaAdd32riSize(alHead(args), alHead(alTail(args))) }; return xaAluriSize(alHead(args), alHead(alTail(args))) }()
			return xaStreamPass1AlignCursor(rest, alWrap((pos + sz)), origin, evts, meta)
		case 13:
			t1 := alTail(ins)
			sz := xaTestriSize(alHead(t1), alHead(alTail(t1)))
			return xaStreamPass1AlignCursor(rest, alWrap((pos + sz)), origin, evts, meta)
		case 15, 16, 17:
			return xaStreamPass1AlignCursor(rest, alWrap((pos + 7)), origin, evts, meta)
		case 18, 19:
			sz := func() any { if (alHead(alTail(ins)) >= 8) { return 2 }; return 1 }()
			return xaStreamPass1AlignCursor(rest, alWrap((pos + sz)), origin, evts, meta)
		case 21:
			return xaStreamPass1AlignCursor(rest, alWrap((pos + 1)), origin, evts, meta)
		case 34, 35, 36:
			return xaStreamPass1AlignCursor(rest, alWrap((pos + xaShiftriSize(nth(2, ins)))), origin, evts, meta)
		case 37:
			return xaStreamPass1AlignCursor(rest, alWrap((pos + 4)), origin, evts, meta)
		case 50, 51:
			next := alWrap((pos + func() any { if (op == 51) { return xaAlign16Pad(pos) }; return xaAlign8Pad(pos) }()))
			return xaStreamPass1AlignCursor(
				rest,
				next,
				next,
				alCons((alWrap(alShl(alWrap((pos - origin)), 6)) | op), evts),
				alWrap((meta + 2)),
			)
		default:
			if (((op == 191) || (op == 267)) && (alTail(ins) == nil)) {
				m := func() any { if (op == 267) { return 63 }; return 31 }()
				next := alWrap((pos + (alWrap((0 - pos)) & m)))
				return xaStreamPass1AlignCursor(
					rest,
					next,
					next,
					alCons((alWrap(alShl(alWrap((pos - origin)), 6)) | m), evts),
					alWrap((meta + func() any { if (op == 267) { return 10 }; return 6 }())),
				)
			} else if numberp(op) {
				return xaStreamPass1AlignCursor(rest, alWrap((pos + xaInstSize(ins, pos))), origin, evts, meta)
			} else {
				return nil
			}
		}
	}
}

// Populates a hash map of label -> packed `(pos, acnt)` from compact pass-1 events for branch-relaxation lookup (>8 labels).
func xaBuildTblaMap(fevts any, tbl any) any {
	if (fevts == nil) {
		return tbl
	} else {
		ev := alHead(fevts)
		if (pairp(ev) && ((alHead(ev) & 63) == 0)) {
			pl := alTail(ev)
			return xaBuildTblaMap(alTail(fevts), alPut(tbl, alTail(pl), alHead(pl)))
		} else {
			return xaBuildTblaMap(alTail(fevts), tbl)
		}
	}
}

// Builds an alist of `(lbl . packed (pos, acnt))` from compact pass-1 events for branch relaxation (<=8 labels).
func xaBuildTblaAlist(fevts any, tbl any) any {
	if (fevts == nil) {
		return tbl
	} else {
		ev := alHead(fevts)
		if (pairp(ev) && ((alHead(ev) & 63) == 0)) {
			pl := alTail(ev)
			return xaBuildTblaAlist(alTail(fevts), alCons(alCons(alTail(pl), alHead(pl)), tbl))
		} else {
			return xaBuildTblaAlist(alTail(fevts), tbl)
		}
	}
}

// Commits final global and local label virtual addresses directly from compact pass-1 events when a function has no relaxable branches.
func xaApplyEvtsNobr(fevts any, vbase any, usemap any, gtbl any, ltbl any) any {
	if (fevts == nil) {
		return alCons(gtbl, ltbl)
	} else {
		ev := alHead(fevts)
		if (pairp(ev) && ((alHead(ev) & 63) == 0)) {
			pl := alTail(ev)
			pa := alHead(pl)
			lbl := alTail(pl)
			pos := func() any { if pairp(pa) { return alHead(pa) }; return alShr(pa, 20) }()
			addr := alWrap((vbase + pos))
			if numberp(lbl) {
				return xaApplyEvtsNobr(
					alTail(fevts),
					vbase,
					usemap,
					gtbl,
					func() any { if alTruthy(usemap) { return alPut(ltbl, lbl, addr) }; return alCons(alCons(lbl, addr), ltbl) }(),
				)
			} else {
				return xaApplyEvtsNobr(
					alTail(fevts),
					vbase,
					usemap,
					alPut(func() any { if (gtbl == nil) { return map[any]any{} }; return gtbl }(), lbl, addr),
					ltbl,
				)
			}
		} else {
			return xaApplyEvtsNobr(alTail(fevts), vbase, usemap, gtbl, ltbl)
		}
	}
}

// Relax and stream-encode a top-level IR chunk, updating position, global labels, and chunk accumulator.
func xaStreamAddIr(insts any, vbase any, sst any) any {
	return xaStreamAddFnIr(insts, vbase, sst)
}

// Walks compact pass-1 events in one pass to relax eligible `jcc`/`jmp` branches to 2-byte `rel8` form, recompute
// align padding and label addresses, and record per-branch short flags.
func xaRelaxFnEvents(evts any, newp any, vbase any, tbla any, usemap any, gtbl any, ltbl any, brflags any) any {
	if (evts == nil) {
		return []any{newp, gtbl, ltbl, reverse(brflags)}
	} else {
		ev := alHead(evts)
		rest := alTail(evts)
		if pairp(ev) {
			hdr := alHead(ev)
			op := (hdr & 63)
			p0 := alWrap((newp + alShr(hdr, 6)))
			pl := alTail(ev)
			pa := alHead(pl)
			lbl := alTail(pl)
			__xar_case_k := op
			switch __xar_case_k {
			case 0:
				addr := alWrap((vbase + p0))
				if numberp(lbl) {
					return xaRelaxFnEvents(
						rest,
						p0,
						vbase,
						tbla,
						usemap,
						gtbl,
						func() any { if alTruthy(usemap) { return alPut(ltbl, lbl, addr) }; return alCons(alCons(lbl, addr), ltbl) }(),
						brflags,
					)
				} else {
					return xaRelaxFnEvents(
						rest,
						p0,
						vbase,
						tbla,
						usemap,
						alPut(func() any { if (gtbl == nil) { return map[any]any{} }; return gtbl }(), lbl, addr),
						ltbl,
						brflags,
					)
				}
			case 5:
				oldp := func() any { if pairp(pa) { return alHead(pa) }; return alShr(pa, 20) }()
				acnt := func() any { if pairp(pa) { return alTail(pa) }; return (pa & 1048575) }()
				if alTruthy(xaCanShortBrPosP(lbl, oldp, acnt, tbla, 6)) {
					return xaRelaxFnEvents(rest, alWrap((p0 + 2)), vbase, tbla, usemap, gtbl, ltbl, alCons(true, brflags))
				} else {
					return xaRelaxFnEvents(rest, alWrap((p0 + 6)), vbase, tbla, usemap, gtbl, ltbl, alCons(nil, brflags))
				}
			default:
				oldp := func() any { if pairp(pa) { return alHead(pa) }; return alShr(pa, 20) }()
				acnt := func() any { if pairp(pa) { return alTail(pa) }; return (pa & 1048575) }()
				if alTruthy(xaCanShortBrPosP(lbl, oldp, acnt, tbla, 5)) {
					return xaRelaxFnEvents(rest, alWrap((p0 + 2)), vbase, tbla, usemap, gtbl, ltbl, alCons(true, brflags))
				} else {
					return xaRelaxFnEvents(rest, alWrap((p0 + 5)), vbase, tbla, usemap, gtbl, ltbl, alCons(nil, brflags))
				}
			}
		} else {
			op := (ev & 63)
			p0 := alWrap((newp + alShr(ev, 6)))
			if (op == 51) {
				return xaRelaxFnEvents(rest, alWrap((p0 + xaAlign16Pad(p0))), vbase, tbla, usemap, gtbl, ltbl, brflags)
			} else if (op == 31) {
				return xaRelaxFnEvents(rest, alWrap((p0 + xaAlign32Pad(p0))), vbase, tbla, usemap, gtbl, ltbl, brflags)
			} else if (op == 63) {
				return xaRelaxFnEvents(rest, alWrap((p0 + xaAlign64Pad(p0))), vbase, tbla, usemap, gtbl, ltbl, brflags)
			} else {
				return xaRelaxFnEvents(rest, alWrap((p0 + xaAlign8Pad(p0))), vbase, tbla, usemap, gtbl, ltbl, brflags)
			}
		}
	}
}

// Per-function streaming encoder routing numeric local labels to ltbl and named labels to gtbl.
func xaStreamFnEncInst(ins any, vaddr any, gtbl any, ltbl any, acc any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 7:
		lbl := nth(1, ins)
		return xaStreamEncRel5(
			233,
			lbl,
			vaddr,
			func() any { if numberp(lbl) { return ltbl }; return gtbl }(),
			acc,
		)
	case 9:
		lbl := nth(1, ins)
		return xaStreamEncRel5(
			232,
			lbl,
			vaddr,
			func() any { if numberp(lbl) { return ltbl }; return gtbl }(),
			acc,
		)
	case 5:
		lbl := nth(2, ins)
		return xaStreamEncJcc(
			nth(1, ins),
			lbl,
			vaddr,
			func() any { if numberp(lbl) { return ltbl }; return gtbl }(),
			acc,
		)
	case 15:
		lbl := nth(2, ins)
		return xaStreamEncRipop(
			141,
			nth(1, ins),
			lbl,
			vaddr,
			func() any { if numberp(lbl) { return ltbl }; return gtbl }(),
			acc,
		)
	case 16:
		lbl := nth(2, ins)
		return xaStreamEncRipop(
			139,
			nth(1, ins),
			lbl,
			vaddr,
			func() any { if numberp(lbl) { return ltbl }; return gtbl }(),
			acc,
		)
	case 17:
		lbl := nth(1, ins)
		return xaStreamEncRipop(
			137,
			nth(2, ins),
			lbl,
			vaddr,
			func() any { if numberp(lbl) { return ltbl }; return gtbl }(),
			acc,
		)
	case 180:
		lbl := nth(2, ins)
		return xaStreamEncMovdquXrip(
			nth(1, ins),
			lbl,
			vaddr,
			func() any { if numberp(lbl) { return ltbl }; return gtbl }(),
			acc,
		)
	case 6:
		lbl := nth(2, ins)
		return xaEncJccsRaw(
			nth(1, ins),
			lbl,
			vaddr,
			func() any { if numberp(lbl) { return ltbl }; return gtbl }(),
			acc,
		)
	case 8:
		lbl := nth(1, ins)
		return xaEncJmpsRawTo(lbl, vaddr, func() any { if numberp(lbl) { return ltbl }; return gtbl }(), acc)
	case 47:
		lbl := nth(1, ins)
		return xaEncInstRaw(ins, vaddr, func() any { if numberp(lbl) { return ltbl }; return gtbl }(), acc)
	default:
		return xaEncInstRaw(ins, vaddr, gtbl, acc)
	}
}

// 6-register direct self-TCO pass-2 encoder for one function's relaxed IR (valid whenever `vbase` is 16-byte aligned).
// Inlines the hot `memop`/`movri`/`aluri`/`testri` encoders to eliminate mutual tail-call frame churn.
func xaStreamFnPass2Loop(insts any, va any, gtbl any, ltbl any, brflags any, acc any) any {
	if (insts == nil) {
		return acc
	} else {
		ins := alHead(insts)
		rest := alTail(insts)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 0:
			return xaStreamFnPass2Loop(rest, va, gtbl, ltbl, brflags, acc)
		case 1:
			fields := alTail(ins)
			return xaStreamFnPass2Loop(
				rest,
				alWrap((va + 3)),
				gtbl,
				ltbl,
				brflags,
				alCons(xaEncRrWord(137, alHead(fields), alHead(alTail(fields))), acc),
			)
		case 2, 14:
			t1 := alTail(ins)
			t2 := alTail(t1)
			r := alHead(t1)
			base := alHead(t2)
			disp := alHead(alTail(t2))
			opc8 := func() any { if (op == 2) { return 35584 }; return 36096 }()
			bl := (base & 7)
			hassib := (bl == 4)
			rex := (func() any { if (r >= 8) { return 76 }; return 72 }() | func() any { if (base >= 8) { return 1 }; return 0 }())
			hdr := ((rex | opc8) | alWrap(alShl((alWrap(alShl((r & 7), 3)) | bl), 16)))
			if ((disp == 0) && (!(bl == 5))) {
				if alTruthy(hassib) {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 4)),
						gtbl,
						ltbl,
						brflags,
						alCons((288230376755691520 | hdr), acc),
					)
				} else {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 3)),
						gtbl,
						ltbl,
						brflags,
						alCons((216172782113783808 | hdr), acc),
					)
				}
			} else if ((disp >= -128) && (disp <= 127)) {
				h3 := (hdr | 4194304)
				if alTruthy(hassib) {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 5)),
						gtbl,
						ltbl,
						brflags,
						alCons((360287970793619456 | (h3 | alWrap(alShl((disp & 255), 32)))), acc),
					)
				} else {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 4)),
						gtbl,
						ltbl,
						brflags,
						alCons((288230376151711744 | (h3 | alWrap(alShl((disp & 255), 24)))), acc),
					)
				}
			} else {
				d32 := (xaChkI32(disp, "mem32") & 4294967295)
				h3 := (hdr | 8388608)
				if alTruthy(hassib) {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 8)),
						gtbl,
						ltbl,
						brflags,
						alCons((360287970189639716 | alWrap(alShl(d32, 8))), alCons((216172782113783808 | h3), acc)),
					)
				} else {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 7)),
						gtbl,
						ltbl,
						brflags,
						alCons((504403158265495552 | (h3 | alWrap(alShl(d32, 24)))), acc),
					)
				}
			}
		case 3, 39:
			t1 := alTail(ins)
			t2 := alTail(t1)
			base := alHead(t1)
			disp := alHead(t2)
			r := alHead(alTail(t2))
			is3 := (op == 3)
			opc8 := func() any { if alTruthy(is3) { return 35072 }; return 34816 }()
			bl := (base & 7)
			hassib := (bl == 4)
			rex := (func() any { if alTruthy(is3) { return 72 }; return 64 }() | (func() any { if (r >= 8) { return 4 }; return 0 }() | func() any { if (base >= 8) { return 1 }; return 0 }()))
			hdr := ((rex | opc8) | alWrap(alShl((alWrap(alShl((r & 7), 3)) | bl), 16)))
			if ((disp == 0) && (!(bl == 5))) {
				if alTruthy(hassib) {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 4)),
						gtbl,
						ltbl,
						brflags,
						alCons((288230376755691520 | hdr), acc),
					)
				} else {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 3)),
						gtbl,
						ltbl,
						brflags,
						alCons((216172782113783808 | hdr), acc),
					)
				}
			} else if ((disp >= -128) && (disp <= 127)) {
				h3 := (hdr | 4194304)
				if alTruthy(hassib) {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 5)),
						gtbl,
						ltbl,
						brflags,
						alCons((360287970793619456 | (h3 | alWrap(alShl((disp & 255), 32)))), acc),
					)
				} else {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 4)),
						gtbl,
						ltbl,
						brflags,
						alCons((288230376151711744 | (h3 | alWrap(alShl((disp & 255), 24)))), acc),
					)
				}
			} else {
				d32 := (xaChkI32(disp, "mem32") & 4294967295)
				h3 := (hdr | 8388608)
				if alTruthy(hassib) {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 8)),
						gtbl,
						ltbl,
						brflags,
						alCons((360287970189639716 | alWrap(alShl(d32, 8))), alCons((216172782113783808 | h3), acc)),
					)
				} else {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 7)),
						gtbl,
						ltbl,
						brflags,
						alCons((504403158265495552 | (h3 | alWrap(alShl(d32, 24)))), acc),
					)
				}
			}
		case 4:
			t1 := alTail(ins)
			dst := alHead(t1)
			imm := alHead(alTail(t1))
			hi := xaRegHi(dst)
			dlo := xaRegLo(dst)
			if alTruthy(xaU32Fits(imm)) {
				opb := alWrap((184 + dlo))
				if (hi == 1) {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 6)),
						gtbl,
						ltbl,
						brflags,
						alCons((432345564227567681 | (alWrap(alShl(opb, 8)) | alWrap(alShl(imm, 16)))), acc),
					)
				} else {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 5)),
						gtbl,
						ltbl,
						brflags,
						alCons((360287970189639680 | (opb | alWrap(alShl(imm, 8)))), acc),
					)
				}
			} else {
				rex := xaRexB(hi)
				if alTruthy(xaI32Fits(imm)) {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 7)),
						gtbl,
						ltbl,
						brflags,
						alCons((504403158265546496 | (rex | (alWrap(alShl(xaModrm(3, 0, dlo), 16)) | alWrap(alShl((imm & 4294967295), 24))))), acc),
					)
				} else {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 10)),
						gtbl,
						ltbl,
						brflags,
						xaPushU64Raw(imm, alCons(xaPk2(rex, alWrap((184 + dlo))), acc)),
					)
				}
			}
		case 5:
			t1 := alTail(ins)
			cc := alHead(t1)
			lbl := alHead(alTail(t1))
			issh := alAnd(pairp(brflags), func() any { return alHead(brflags) })
			nbr := func() any { if pairp(brflags) { return alTail(brflags) }; return nil }()
			if alTruthy(issh) {
				return xaStreamFnPass2Loop(
					rest,
					alWrap((va + 2)),
					gtbl,
					ltbl,
					nbr,
					xaEncJccsRaw(cc, lbl, va, func() any { if numberp(lbl) { return ltbl }; return gtbl }(), acc),
				)
			} else {
				return xaStreamFnPass2Loop(
					rest,
					alWrap((va + 6)),
					gtbl,
					ltbl,
					nbr,
					xaStreamEncJcc(cc, lbl, va, func() any { if numberp(lbl) { return ltbl }; return gtbl }(), acc),
				)
			}
		case 6:
			t1 := alTail(ins)
			cc := alHead(t1)
			lbl := alHead(alTail(t1))
			return xaStreamFnPass2Loop(
				rest,
				alWrap((va + 2)),
				gtbl,
				ltbl,
				brflags,
				xaEncJccsRaw(cc, lbl, va, func() any { if numberp(lbl) { return ltbl }; return gtbl }(), acc),
			)
		case 7:
			lbl := alHead(alTail(ins))
			issh := alAnd(pairp(brflags), func() any { return alHead(brflags) })
			nbr := func() any { if pairp(brflags) { return alTail(brflags) }; return nil }()
			if alTruthy(issh) {
				return xaStreamFnPass2Loop(
					rest,
					alWrap((va + 2)),
					gtbl,
					ltbl,
					nbr,
					xaEncJmpsRawTo(lbl, va, func() any { if numberp(lbl) { return ltbl }; return gtbl }(), acc),
				)
			} else {
				return xaStreamFnPass2Loop(
					rest,
					alWrap((va + 5)),
					gtbl,
					ltbl,
					nbr,
					xaStreamEncRel5(
						233,
						lbl,
						va,
						func() any { if numberp(lbl) { return ltbl }; return gtbl }(),
						acc,
					),
				)
			}
		case 8:
			lbl := alHead(alTail(ins))
			return xaStreamFnPass2Loop(
				rest,
				alWrap((va + 2)),
				gtbl,
				ltbl,
				brflags,
				xaEncJmpsRawTo(lbl, va, func() any { if numberp(lbl) { return ltbl }; return gtbl }(), acc),
			)
		case 9:
			lbl := alHead(alTail(ins))
			return xaStreamFnPass2Loop(
				rest,
				alWrap((va + 5)),
				gtbl,
				ltbl,
				brflags,
				xaStreamEncRel5(
					232,
					lbl,
					va,
					func() any { if numberp(lbl) { return ltbl }; return gtbl }(),
					acc,
				),
			)
		case 10, 11, 12, 31, 32, 33, 266:
			args := alTail(ins)
			dst := alHead(args)
			imm := alHead(alTail(args))
			return xaStreamFnPass2Loop(
				rest,
				alWrap((va + func() any { if (op == 266) { return xaAdd32riSize(dst, imm) }; return xaAluriSize(dst, imm) }())),
				gtbl,
				ltbl,
				brflags,
				func() any { if (op == 266) { return xaEncAdd32riRaw(dst, imm, acc) }; return xaEncAluriRaw(op, dst, imm, acc) }(),
			)
		case 13:
			t1 := alTail(ins)
			dst := alHead(t1)
			imm := alHead(alTail(t1))
			if ((imm >= 0) && (imm <= 127)) {
				if (dst == 0) {
					return xaStreamFnPass2Loop(rest, alWrap((va + 2)), gtbl, ltbl, brflags, alCons(xaPk2(168, imm), acc))
				} else if (dst <= 3) {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 3)),
						gtbl,
						ltbl,
						brflags,
						alCons((216172782113784054 | (alWrap(alShl(xaModrm(3, 0, dst), 8)) | alWrap(alShl(imm, 16)))), acc),
					)
				} else if (dst <= 7) {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 4)),
						gtbl,
						ltbl,
						brflags,
						alCons((288230376151774784 | (alWrap(alShl(xaModrm(3, 0, dst), 16)) | alWrap(alShl(imm, 24)))), acc),
					)
				} else {
					return xaStreamFnPass2Loop(
						rest,
						alWrap((va + 4)),
						gtbl,
						ltbl,
						brflags,
						alCons((288230376151774785 | (alWrap(alShl(xaModrm(3, 0, xaRegLo(dst)), 16)) | alWrap(alShl(imm, 24)))), acc),
					)
				}
			} else {
				rex := xaRexB(xaRegHi(dst))
				mrm := xaModrm(3, 0, xaRegLo(dst))
				return xaStreamFnPass2Loop(
					rest,
					alWrap((va + 7)),
					gtbl,
					ltbl,
					brflags,
					alCons((504403158265558784 | (rex | (alWrap(alShl(mrm, 16)) | alWrap(alShl((xaChkI32(imm, "test-ri") & 4294967295), 24))))), acc),
				)
			}
		case 15:
			t1 := alTail(ins)
			r := alHead(t1)
			lbl := alHead(alTail(t1))
			return xaStreamFnPass2Loop(
				rest,
				alWrap((va + 7)),
				gtbl,
				ltbl,
				brflags,
				xaStreamEncRipop(
					141,
					r,
					lbl,
					va,
					func() any { if numberp(lbl) { return ltbl }; return gtbl }(),
					acc,
				),
			)
		case 16:
			t1 := alTail(ins)
			r := alHead(t1)
			lbl := alHead(alTail(t1))
			return xaStreamFnPass2Loop(
				rest,
				alWrap((va + 7)),
				gtbl,
				ltbl,
				brflags,
				xaStreamEncRipop(
					139,
					r,
					lbl,
					va,
					func() any { if numberp(lbl) { return ltbl }; return gtbl }(),
					acc,
				),
			)
		case 17:
			t1 := alTail(ins)
			lbl := alHead(t1)
			r := alHead(alTail(t1))
			return xaStreamFnPass2Loop(
				rest,
				alWrap((va + 7)),
				gtbl,
				ltbl,
				brflags,
				xaStreamEncRipop(
					137,
					r,
					lbl,
					va,
					func() any { if numberp(lbl) { return ltbl }; return gtbl }(),
					acc,
				),
			)
		case 18:
			r := alHead(alTail(ins))
			hi := xaRegHi(r)
			opb := alWrap((80 + xaRegLo(r)))
			if (hi == 1) {
				return xaStreamFnPass2Loop(
					rest,
					alWrap((va + 2)),
					gtbl,
					ltbl,
					brflags,
					alCons((144115188075855937 | alWrap(alShl(opb, 8))), acc),
				)
			} else {
				return xaStreamFnPass2Loop(
					rest,
					alWrap((va + 1)),
					gtbl,
					ltbl,
					brflags,
					alCons((72057594037927936 | opb), acc),
				)
			}
		case 19:
			r := alHead(alTail(ins))
			hi := xaRegHi(r)
			opb := alWrap((88 + xaRegLo(r)))
			if (hi == 1) {
				return xaStreamFnPass2Loop(
					rest,
					alWrap((va + 2)),
					gtbl,
					ltbl,
					brflags,
					alCons((144115188075855937 | alWrap(alShl(opb, 8))), acc),
				)
			} else {
				return xaStreamFnPass2Loop(
					rest,
					alWrap((va + 1)),
					gtbl,
					ltbl,
					brflags,
					alCons((72057594037927936 | opb), acc),
				)
			}
		case 21:
			return xaStreamFnPass2Loop(rest, alWrap((va + 1)), gtbl, ltbl, brflags, alCons(72057594037928131, acc))
		case 22, 23, 24, 25, 26, 27, 28, 29, 30:
			fields := alTail(ins)
			return xaStreamFnPass2Loop(
				rest,
				alWrap((va + 3)),
				gtbl,
				ltbl,
				brflags,
				alCons(xaEncRrWord(xaAluRrOpcode(op), alHead(fields), alHead(alTail(fields))), acc),
			)
		case 34, 35, 36:
			args := alTail(ins)
			dst := alHead(args)
			cnt := alHead(alTail(args))
			return xaStreamFnPass2Loop(
				rest,
				alWrap((va + xaShiftriSize(cnt))),
				gtbl,
				ltbl,
				brflags,
				xaEncShiftrRaw(op, dst, cnt, acc),
			)
		case 37:
			t1 := alTail(ins)
			return xaStreamFnPass2Loop(
				rest,
				alWrap((va + 4)),
				gtbl,
				ltbl,
				brflags,
				xaEncImulrrRaw(alHead(t1), alHead(alTail(t1)), acc),
			)
		default:
			sz := xaInstSize(ins, va)
			nacc := xaStreamFnEncInst(ins, va, gtbl, ltbl, acc)
			return xaStreamFnPass2Loop(rest, alWrap((va + sz)), gtbl, ltbl, brflags, nacc)
		}
	}
}

// Fallback pass-2 loop for rare unaligned `vbase` values where `align8`/`align16` padding depends on `pos` rather than `vbase + pos`.
func xaStreamFnPass2Unaligned(insts any, pos any, vbase any, gtbl any, ltbl any, brflags any, acc any) any {
	if (insts == nil) {
		return acc
	} else {
		ins := alHead(insts)
		rest := alTail(insts)
		op := alHead(ins)
		va := alWrap((vbase + pos))
		__xar_case_k := op
		switch __xar_case_k {
		case 50:
			pad := xaAlign8Pad(pos)
			return xaStreamFnPass2Unaligned(
				rest,
				alWrap((pos + pad)),
				vbase,
				gtbl,
				ltbl,
				brflags,
				xaPushZerosRaw(pad, acc),
			)
		case 51, 191, 267:
			pad := func() any { if (op == 51) { return xaAlign16Pad(pos) }; return xaAlignOpPad(ins, pos, func() any { if (op == 267) { return 63 }; return 31 }()) }()
			return xaStreamFnPass2Unaligned(
				rest,
				alWrap((pos + pad)),
				vbase,
				gtbl,
				ltbl,
				brflags,
				xaPushNopsRaw(pad, acc),
			)
		case 5:
			t1 := alTail(ins)
			cc := alHead(t1)
			lbl := alHead(alTail(t1))
			issh := alAnd(pairp(brflags), func() any { return alHead(brflags) })
			nbr := func() any { if pairp(brflags) { return alTail(brflags) }; return nil }()
			if alTruthy(issh) {
				return xaStreamFnPass2Unaligned(
					rest,
					alWrap((pos + 2)),
					vbase,
					gtbl,
					ltbl,
					nbr,
					xaEncJccsRaw(cc, lbl, va, func() any { if numberp(lbl) { return ltbl }; return gtbl }(), acc),
				)
			} else {
				return xaStreamFnPass2Unaligned(
					rest,
					alWrap((pos + 6)),
					vbase,
					gtbl,
					ltbl,
					nbr,
					xaStreamEncJcc(cc, lbl, va, func() any { if numberp(lbl) { return ltbl }; return gtbl }(), acc),
				)
			}
		case 7:
			lbl := alHead(alTail(ins))
			issh := alAnd(pairp(brflags), func() any { return alHead(brflags) })
			nbr := func() any { if pairp(brflags) { return alTail(brflags) }; return nil }()
			if alTruthy(issh) {
				return xaStreamFnPass2Unaligned(
					rest,
					alWrap((pos + 2)),
					vbase,
					gtbl,
					ltbl,
					nbr,
					xaEncJmpsRawTo(lbl, va, func() any { if numberp(lbl) { return ltbl }; return gtbl }(), acc),
				)
			} else {
				return xaStreamFnPass2Unaligned(
					rest,
					alWrap((pos + 5)),
					vbase,
					gtbl,
					ltbl,
					nbr,
					xaStreamEncRel5(
						233,
						lbl,
						va,
						func() any { if numberp(lbl) { return ltbl }; return gtbl }(),
						acc,
					),
				)
			}
		default:
			sz := xaInstSize(ins, pos)
			nacc := xaStreamFnEncInst(ins, va, gtbl, ltbl, acc)
			return xaStreamFnPass2Unaligned(rest, alWrap((pos + sz)), vbase, gtbl, ltbl, brflags, nacc)
		}
	}
}

// Return the required base-alignment mask (`15`, `31`, or `63`) for `insts` to use the vaddr-aligned pass-2 fast path.
func xaAlignReqMask(insts any, m int64) int64 {
	if (insts == nil) {
		return m
	} else {
		op := alHead(alHead(insts))
		if (op == 267) {
			return 63
		} else if (op == 191) {
			return xaAlignReqMask(alTail(insts), 31)
		} else {
			return xaAlignReqMask(alTail(insts), m)
		}
	}
}

// Dispatch pass-2 encoding to the aligned fast path (when `vbase` satisfies `xa-align-req-mask`) or unaligned fallback.
func xaStreamFnPass2(insts any, pos any, vbase any, gtbl any, ltbl any, brflags any, acc any) any {
	if (((vbase & 63) == 0) || ((vbase & xaAlignReqMask(insts, 15)) == 0)) {
		return xaStreamFnPass2Loop(insts, alWrap((vbase + pos)), gtbl, ltbl, brflags, acc)
	} else {
		return xaStreamFnPass2Unaligned(insts, pos, vbase, gtbl, ltbl, brflags, acc)
	}
}

// Per-function streaming assembler: runs pass-1 sizing (normalizing symbolic IR on demand), applies fast-path
// or relaxed label layout, and encodes pass-2 bytes.
func xaStreamAddFnIrNorm(ninsts any, pos any, vbase any, gtbl any, acc any) any {
	p1 := xaStreamPass1AlignFn(ninsts, pos, 0, nil, 0)
	if (p1 == nil) {
		return xaStreamAddFnIrNorm(xaNormInstsLoop(ninsts, nil), pos, vbase, gtbl, acc)
	} else {
		endpos := nth(0, p1)
		tailrun := nth(1, p1)
		evts := nth(2, p1)
		nlbls := nth(3, p1)
		hasbr := nth(4, p1)
		if (nlbls == 0) {
			return []any{endpos, gtbl, xaStreamFnPass2(ninsts, pos, vbase, gtbl, nil, nil, acc)}
		} else if (hasbr == nil) {
			fevts := reverse(evts)
			usemap := (nlbls > 8)
			tp := xaApplyEvtsNobr(
				fevts,
				vbase,
				usemap,
				gtbl,
				func() any { if alTruthy(usemap) { return map[any]any{} }; return nil }(),
			)
			gtbl1 := alHead(tp)
			ltbl1 := alTail(tp)
			nacc := xaStreamFnPass2(ninsts, pos, vbase, gtbl1, ltbl1, nil, acc)
			return []any{endpos, gtbl1, nacc}
		} else {
			fevts := reverse(evts)
			usemap := (nlbls > 8)
			tbla := func() any { if alTruthy(usemap) { return xaBuildTblaMap(fevts, map[any]any{}) }; return xaBuildTblaAlist(fevts, nil) }()
			rel := xaRelaxFnEvents(
				fevts,
				pos,
				vbase,
				tbla,
				usemap,
				gtbl,
				func() any { if alTruthy(usemap) { return map[any]any{} }; return nil }(),
				nil,
			)
			newpos := alWrap((alHead(rel) + tailrun))
			gtbl1 := nth(1, rel)
			ltbl1 := nth(2, rel)
			brflags := nth(3, rel)
			nacc := xaStreamFnPass2(ninsts, pos, vbase, gtbl1, ltbl1, brflags, acc)
			return []any{newpos, gtbl1, nacc}
		}
	}
}

// Relax and stream-encode one function's IR without polluting the global label table with numeric local labels.
func xaStreamAddFnIr(insts any, vbase any, sst any) any {
	return xaStreamAddFnIrNorm(
		xaX64CompactTcStores(xaNormInsts(insts)),
		alHead(sst),
		vbase,
		nth(1, sst),
		nth(2, sst),
	)
}

// Resolves reversed XAO chunk relocations against the final label table into an `i64-vec` of
// `(fwd-idx, packed-rel32)` patches, failing on unknown labels or `i32` overflow.
func xaStreamResolveRelsRev(rrels any, last any, cvbase any, tbl any, acc any) any {
	if (rrels == nil) {
		return alVecFromList(acc)
	} else {
		rent := alHead(rrels)
		fwdIdx := alWrap((last - alHead(rent)))
		el := alTail(rent)
		lbl := alHead(el)
		dst := alGet(tbl, lbl)
		if (dst == nil) {
			panic(alCat("Unknown x86 label: ", xaGasLbl(lbl)))
		} else {
			nxt := alWrap((cvbase + alTail(el)))
			rel := alWrap((dst - nxt))
			if ((rel >= -2147483648) && (rel <= 2147483647)) {
				pk := (288230376151711744 | (rel & 4294967295))
				return xaStreamResolveRelsRev(alTail(rrels), last, cvbase, tbl, alCons(fwdIdx, alCons(pk, acc)))
			} else {
				panic(alCat("32-bit immediate/disp/rel out of range: ", xaGasLbl(lbl)))
			}
		}
	}
}

// Resolve deferred relocations for a pre-assembled XAO cache chunk into an i64-vec of (idx, packed-rel32) patches.
func xaStreamResolveRels(rels any, last any, cvbase any, tbl any, acc any) any {
	if (rels == nil) {
		return alVecFromList(nil)
	} else if (tbl == nil) {
		panic(alCat("Unknown x86 label: ", xaGasLbl(alHead(alTail(alHead(rels))))))
	} else {
		return xaStreamResolveRelsRev(reverse(rels), last, cvbase, tbl, nil)
	}
}

// Produce a patched (pvec rvec) pair for an XAO cached code chunk against the final global label map.
func xaStreamResolveChunk(el any, tbl any) any {
	pvec := alAt(el, 0)
	plen := alAt(el, 1)
	rels := alAt(el, 2)
	cvbase := alAt(el, 3)
	rvec := xaStreamResolveRels(rels, alWrap((plen - 1)), cvbase, tbl, nil)
	return []any{pvec, rvec}
}

// Resolve one deferred streaming (label . next-vaddr) pair into a packed 4-byte rel32 chunk.
func xaStreamResolveRef(el any, rem any, tbl any, out any) any {
	lbl := alHead(el)
	dst := xaLookupLabel(lbl, tbl)
	nxt := alTail(el)
	rel := xaChkI32Lbl(alWrap((dst - nxt)), lbl)
	pk := xaPkU32(rel)
	return xaStreamResolveLoop(rem, tbl, alCons(pk, out))
}

// Worker resolving one `(el . tbl)` chunk-relocation task in parallel. It returns only the patch `i64-vec`: the code
// `pvec` stays in the parent heap (the parent pairs them), so the worker result transfer never copies chunk code.
func xaStreamResolveChunkTask(task any) any {
	el := alHead(task)
	return xaStreamResolveRels(alAt(el, 2), alWrap((alAt(el, 1) - 1)), alAt(el, 3), alTail(task), nil)
}

// Collect all deferred XAO/parallel chunk vectors from `revacc` into a reverse task list for parallel resolution.
func xaStreamCollectVecTasks(revacc any, tbl any, cnt any, acc any) any {
	if (revacc == nil) {
		return alCons(cnt, acc)
	} else {
		el := alHead(revacc)
		if vecp(el) {
			return xaStreamCollectVecTasks(alTail(revacc), tbl, alWrap((cnt + 1)), alCons(alCons(el, tbl), acc))
		} else {
			return xaStreamCollectVecTasks(alTail(revacc), tbl, cnt, acc)
		}
	}
}

// Convert a list of tasks into a vector for `pmap-vec`.
func xaStreamTasksToVec(xs any) any {
	if (xs == nil) {
		return []any{}
	} else {
		return alApply(vec, xs)
	}
}

// Reverse the streaming chunk accumulator while pairing each chunk's code with its pre-resolved patch vector and
// patching scalar rel32 refs.
func xaStreamResolveParLoop(revacc any, tbl any, resVec any, vidx any, out any) any {
	if (revacc == nil) {
		return out
	} else {
		el := alHead(revacc)
		if pairp(el) {
			lbl := alHead(el)
			dst := xaLookupLabel(lbl, tbl)
			nxt := alTail(el)
			rel := xaChkI32Lbl(alWrap((dst - nxt)), lbl)
			pk := xaPkU32(rel)
			return xaStreamResolveParLoop(alTail(revacc), tbl, resVec, vidx, alCons(pk, out))
		} else if vecp(el) {
			return xaStreamResolveParLoop(
				alTail(revacc),
				tbl,
				resVec,
				alWrap((vidx + 1)),
				alCons([]any{alAt(el, 0), alAt(resVec, vidx)}, out),
			)
		} else {
			return xaStreamResolveParLoop(alTail(revacc), tbl, resVec, vidx, alCons(el, out))
		}
	}
}

// Resolve code chunks into the existing forward data tail, parallelizing when at least four vectors exist.
func xaStreamResolveAll(revacc any, tbl any, out any) any {
	vc := xaStreamCollectVecTasks(revacc, tbl, 0, nil)
	cnt := alHead(vc)
	if (cnt >= 4) {
		tasks := xaStreamTasksToVec(reverse(alTail(vc)))
		resVec := pmapVec(xaStreamResolveChunkTask, tasks)
		return xaStreamResolveParLoop(revacc, tbl, resVec, 0, out)
	} else {
		return xaStreamResolveLoop(revacc, tbl, out)
	}
}

// Reverse the streaming chunk accumulator while patching every deferred relocation and XAO chunk vector.
func xaStreamResolveLoop(revacc any, tbl any, out any) any {
	if (revacc == nil) {
		return out
	} else {
		el := alHead(revacc)
		if pairp(el) {
			return xaStreamResolveRef(el, alTail(revacc), tbl, out)
		} else if vecp(el) {
			return xaStreamResolveLoop(alTail(revacc), tbl, alCons(xaStreamResolveChunk(el, tbl), out))
		} else {
			return xaStreamResolveLoop(alTail(revacc), tbl, alCons(el, out))
		}
	}
}

// Only standalone runtime buffers may move. Other zero runs can be string padding, parts of
// initialized records, or members of a range traversed through start/end labels.
func xaRtBssBufferP(lbl any) any {
	return (alEqual(lbl, "rt_actor_buckets") ||
		alEqual(lbl, "rt_pool_l0_inline_job") ||
		alEqual(lbl, "rt_pool_l1_inline_job") ||
		alEqual(lbl, "rt_peer_buckets") ||
		alEqual(lbl, "rt_conn_pend") ||
		alEqual(lbl, "rt_hs_slots") ||
		alEqual(lbl, "rt_unix_fd_tab") ||
		alEqual(lbl, "rt_shm_tab") ||
		alEqual(lbl, "rt_proc_tab") ||
		alEqual(lbl, "rt_mmap_tab") ||
		alEqual(lbl, "rt_uring_tab") ||
		alEqual(lbl, "rt_pal_futex_table") ||
		alEqual(lbl, "rt_lib_init_errbuf") ||
		alEqual(lbl, "rt_lib_pool_thr") ||
		alEqual(lbl, "rt_slab_pool") ||
		alEqual(lbl, "xa_qs_cells"))
}

// Recognize an optional alignment before the next object in either target's data IR.
// local
func xaRtBssNextLabelP(forms any, labelOp any) any {
	op := caar(forms)
	return ((forms == nil) ||
		alEq(op, labelOp) ||
		((alEq(op, 50) || alEq(op, 51) || alEq(op, alSym("align8")) || alEq(op, alSym("align16"))) &&
			alEq(alHead(alHead(alTail(forms))), labelOp)))
}

// Collect NOBITS offsets without encoding zero bytes. Only remove whole aligned-size runs,
// so every remaining directive sees the same offset modulo the strongest data alignment (16).
// local
func xaRtBssSplitLoop(forms any, labelOp any, zeroOp any, acc any, size any, labels any) any {
	if (forms == nil) {
		return alCons(reverse(acc), alCons(size, reverse(labels)))
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		z := alHead(rem)
		n := func() any { if (alEq(alHead(f), labelOp) && alEq(alHead(z), zeroOp)) { return nth(1, z) }; return 0 }()
		if ((n > 0) &&
			((n & 15) == 0) &&
			alTruthy(xaRtBssBufferP(nth(1, f))) &&
			(!(alEq(caar(acc), labelOp))) &&
			alTruthy(xaRtBssNextLabelP(alTail(rem), labelOp))) {
			return xaRtBssSplitLoop(
				alTail(rem),
				labelOp,
				zeroOp,
				acc,
				alWrap((size + n)),
				alCons(alCons(nth(1, f), size), labels),
			)
		} else {
			return xaRtBssSplitLoop(rem, labelOp, zeroOp, alCons(f, acc), size, labels)
		}
	}
}

// Partition the runtime data IR before layout, returning (file-forms bss-size . bss-label-offsets).
func xaRtBssSplit(forms any, labelOp any, zeroOp any) any {
	return xaRtBssSplitLoop(forms, labelOp, zeroOp, nil, 0, nil)
}

// Bind the relocated zero-buffer labels in a static address table or an object offset map.
func xaRtBssBindLabels(labels any, base any, tbl any) any {
	if (labels == nil) {
		return tbl
	} else {
		lblOff := alHead(labels)
		return xaRtBssBindLabels(
			alTail(labels),
			base,
			xaLblPut(alHead(lblOff), alWrap((base + alTail(lblOff))), tbl),
		)
	}
}

// Finalize a streaming assembler session with .data/.bss layout, ELF64 headers, and relocation patching; a non-nil
// `note-desc` adds the AIR JIT capability PT_NOTE (the stream must then start at `xa-elf-air-jit-code-off`).
func xaStreamFinishElfOpts(sst any, rtdata any, udata any, bsssize any, noteDesc any) any {
	return alAt(xaStreamFinishElfParts(sst, rtdata, udata, bsssize, noteDesc), 0)
}

// `xa-stream-finish-elf-opts` that also returns the final layout, `#(elf labels code-end data-off data-size
// data-memsize note-p)`: elf is the packed image and labels the final label -> address table, from which a `-g`
// build (src/xa_dwarf.aln) describes the unchanged image.
func xaStreamFinishElfParts(sst any, rtdata any, udata any, bsssize any, noteDesc any) any {
	vbase := 4194304
	codeend := alHead(sst)
	tbl1 := nth(1, sst)
	codeacc := nth(2, sst)
	dataoff := xaPageAlign(codeend)
	datavaddr := (vbase + dataoff)
	rtSplit := xaRtBssSplit(rtdata, 0, 49)
	uSplit := xaRtBssSplit(udata, 0, 49)
	prd := xaPass1Data(alHead(rtSplit), 0, datavaddr, tbl1)
	rtnorm := alHead(prd)
	rtdsz := alHead(alTail(prd))
	pud := xaPass1Data(alHead(uSplit), rtdsz, datavaddr, alTail(alTail(prd)))
	unorm := alHead(pud)
	datasz := alHead(alTail(pud))
	tbl2 := alTail(alTail(pud))
	bssbase := alWrap((datasz + xaAlign8Pad(datasz)))
	bssend := alWrap((bssbase + bsssize))
	rtBssSize := alHead(alTail(rtSplit))
	rtBssBase := func() any { if (rtBssSize == 0) { return bssend }; return alWrap((bssend + xaAlign16Pad(bssend))) }()
	uBssSize := alHead(alTail(uSplit))
	uBssBase := func() any {
		e := alWrap((rtBssBase + rtBssSize))
		if (uBssSize == 0) {
			return e
		} else {
			return alWrap((e + xaAlign16Pad(e)))
		}
	}()
	tbl3a := xaRtBssBindLabels(
		alTail(alTail(rtSplit)),
		alWrap((datavaddr + rtBssBase)),
		xaLblPut("xa_bss_base", alWrap((datavaddr + bssbase)), tbl2),
	)
	tbl3 := xaRtBssBindLabels(alTail(alTail(uSplit)), alWrap((datavaddr + uBssBase)), tbl3a)
	entry := xaLookupLabel("_start", tbl3)
	dmemsz := alWrap((uBssBase + uBssSize))
	padlen := (dataoff - codeend)
	r5a := xaPass2RawLoop(rtnorm, 0, datavaddr, tbl3, nil)
	r5 := xaPass2RawLoop(unorm, rtdsz, datavaddr, tbl3, r5a)
	datachunks := reverse(r5)
	bodychunks := xaStreamResolveAll(codeacc, tbl3, xaPushZerosRaw(padlen, datachunks))
	noteP := (!(noteDesc == nil))
	h0 := xaPushElfEhdrPhnumRaw(entry, func() any { if alTruthy(noteP) { return 3 }; return 2 }(), nil)
	h1 := xaPushElfPhdrRaw(5, 0, vbase, codeend, codeend, h0)
	h2 := xaPushElfPhdrRaw(6, dataoff, datavaddr, datasz, dmemsz, h1)
	h3 := xaPushZerosRaw(
		xaElfHdrPad(
			func() any { if alTruthy(noteP) { return xaElfAirJitCodeOff() }; return xaElfCodeOff() }(),
			func() any { if alTruthy(noteP) { return 272 }; return 176 }(),
		),
		func() any { if alTruthy(noteP) { return xaPushAirJitNoteRaw(vbase, noteDesc, h2) }; return h2 }(),
	)
	chunks := xaRevPrepend(h3, bodychunks)
	totbytes := (dataoff + datasz)
	return []any{alCons(totbytes, chunks), tbl3, codeend, dataoff, datasz, dmemsz, noteP}
}

// Finalize a streaming W^X JIT session with page-aligned user data, relocation patching, and export addresses.
func xaStreamFinishJit(sst any, udata any, jitvbase any) any {
	codeend := alHead(sst)
	tbl1 := nth(1, sst)
	codeacc := nth(2, sst)
	dnorm := xaNormInsts(udata)
	dataoff := xaPageAlign(codeend)
	datavaddr := (jitvbase + dataoff)
	p1d := xaPass1Loop(dnorm, 0, datavaddr, tbl1)
	datasz := alHead(p1d)
	tbl2 := alTail(p1d)
	initaddr := xaLookupLabel("xa_init_program", tbl2)
	expaddr := xaLookupLabel("xa_exports_table", tbl2)
	gsaddr := xaLookupLabel("xa_user_globals_start", tbl2)
	geaddr := xaLookupLabel("xa_user_globals_end", tbl2)
	padlen := (dataoff - codeend)
	r2 := xaPushZerosRaw(padlen, codeacc)
	r3 := xaPass2RawLoop(dnorm, 0, datavaddr, tbl2, r2)
	chunks := xaStreamResolveLoop(r3, tbl2, nil)
	totbytes := (dataoff + datasz)
	return []any{totbytes, dataoff, initaddr, expaddr, gsaddr, geaddr, chunks}
}

// Decode cnt packed little-endian bytes from a fixnum chunk into lowercase hex text.
func xaPkHexLoop(val int64, cnt int64, acc XaIrStrList) string {
	if (cnt <= 0) {
		return xaJoinRev(acc)
	} else {
		b := (val & 255)
		nxt := alShr(val, 8)
		return xaPkHexLoop(nxt, alWrap((cnt - 1)), alCons(xaHexByte(b), acc))
	}
}

// Hex-render an XAO i64-vec chunk while splicing patched relocation words from rvec in index order.
func xaPvecChunkHexLoop(pvec []int64, plen int64, rvec []int64, rlen int64, pi int64, ri int64, acc XaIrStrList) string {
	if (pi >= plen) {
		return xaJoinRev(acc)
	} else {
		hasRel := ((ri < rlen) && (pi == alVecRef(rvec, ri)))
		v := func() any { if alTruthy(hasRel) { return alVecRef(rvec, alWrap((ri + 1))) }; return alVecRef(pvec, pi) }()
		nri := func() any { if alTruthy(hasRel) { return alWrap((ri + 2)) }; return ri }()
		h := func() any { if (v < 0) { return xaHexZerosLoop((0 - v), nil) }; return xaPkHexLoop(v, alShr(v, 56), nil) }()
		return xaPvecChunkHexLoop(pvec, plen, rvec, rlen, alWrap((pi + 1)), nri, alCons(h, acc))
	}
}

// Convert any emitted chunk form (string, XAO patch vector, negative zero-run, or packed fixnum) to hex.
func xaChunkToHex(ch any) string {
	if stringp(ch) {
		return xaHexAscii(ch)
	} else if vecp(ch) {
		pvec := alAt(ch, 0)
		rvec := alAt(ch, 1)
		return xaPvecChunkHexLoop(pvec, alLen(pvec), rvec, alLen(rvec), 0, 0, nil)
	} else if (ch < 0) {
		return xaHexZerosLoop((0 - ch), nil)
	} else {
		cnt := alShr(ch, 56)
		return xaPkHexLoop(ch, cnt, nil)
	}
}

// Tail-recursively convert an entire packed ELF chunk list into one hex string.
func xaChunksToHexLoop(xs []any, acc XaIrStrList) string {
	if (xs == nil) {
		return xaJoinRev(acc)
	} else {
		return xaChunksToHexLoop(alTail(xs), alCons(xaChunkToHex(alHead(xs)), acc))
	}
}

// Tail-recursively convert packed ELF chunks into hex strings, joining into one string when total hex length fits
// within the 64 MiB string limit, else returning the forward list of hex chunk strings for streaming `--out-elf-hex`.
func xaChunksToHexSafeLoop(xs []any, tot int64, acc XaIrStrList) any {
	if (xs == nil) {
		if (tot <= 67108864) {
			return xaJoinRev(acc)
		} else {
			return reverse(acc)
		}
	} else {
		h := xaChunkToHex(alHead(xs))
		return xaChunksToHexSafeLoop(alTail(xs), (tot + alLen(h)), alCons(h, acc))
	}
}

// Convert packed ELF chunks to one hex string (<= 32 MiB ELF) or a list of hex chunk strings (> 32 MiB ELF).
func xaChunksToHexSafe(xs []any) any {
	return xaChunksToHexSafeLoop(xs, 0, nil)
}

// Unpack cnt little-endian bytes from a packed fixnum chunk onto reversed byte list acc.
func xaObjUnpackPk(val any, cnt any, acc any) any {
	if (cnt <= 0) {
		return acc
	} else {
		return xaObjUnpackPk(alShr(val, 8), alWrap((cnt - 1)), alCons((val & 255), acc))
	}
}

// Push raw bytes of string s[i..lim) onto reversed byte list acc.
func xaObjUnpackStr(s any, i any, lim any, acc any) any {
	if (i >= lim) {
		return acc
	} else {
		return xaObjUnpackStr(s, alWrap((i + 1)), lim, alCons(alAt(s, i), acc))
	}
}

// Convert a forward-ordered list of packed IR byte chunks into a forward byte list (0..255).
func xaObjUnpackChunksLoop(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ch := alHead(xs)
		return xaObjUnpackChunksLoop(
			alTail(xs),
			func() any {
				if stringp(ch) {
					return xaObjUnpackStr(ch, 0, alLen(ch), acc)
				} else if (ch < 0) {
					return xaGcdZeros((0 - ch), acc)
				} else {
					return xaObjUnpackPk(ch, alShr(ch, 56), acc)
				}
			}(),
		)
	}
}

// Grow zero padding geometrically so a large .zero form never allocates one cell per byte.
// local
func xaObjZeroStrLoop(n any, zeros any) any {
	sz := alLen(zeros)
	left := alWrap((n - sz))
	if (left == 0) {
		return zeros
	} else if (left < 0) {
		return alSub(zeros, 0, n)
	} else if (left < sz) {
		return alCat(zeros, alSub(zeros, 0, left))
	} else {
		return xaObjZeroStrLoop(n, alCat(zeros, zeros))
	}
}

// Decode one raw-encoder chunk without exploding its packed bytes into individual cells.
// local
func xaObjChunkStr(ch any) any {
	if stringp(ch) {
		return ch
	} else if (ch < 0) {
		return xaObjZeroStrLoop(alWrap((0 - ch)), bytesU64(0))
	} else {
		n := alShr(ch, 56)
		__xar_case_k := n
		switch __xar_case_k {
		case 1:
			return bytesByte((ch & 255))
		case 4:
			return bytesU32((ch & 4294967295))
		default:
			return alSub(bytesU64(ch), 0, n)
		}
	}
}

// Read newest chunks first: prepending reverses each block and orders the finished blocks without another list copy.
// local
func xaObjChunksStrLoop(xs any, blk any, nblk any, done any) any {
	if (xs == nil) {
		return bytesConcat(func() any { if (blk == nil) { return done }; return alCons(bytesConcat(blk), done) }())
	} else if (nblk >= 1024) {
		return xaObjChunksStrLoop(xs, nil, 0, alCons(bytesConcat(blk), done))
	} else {
		return xaObjChunksStrLoop(alTail(xs), alCons(xaObjChunkStr(alHead(xs)), blk), alWrap((nblk + 1)), done)
	}
}

// Make a flat binary section from the encoders' reversed packed chunks using Stage-0 byte primitives.
func xaObjChunksStr(xs any) any {
	return xaObjChunksStrLoop(xs, nil, 0, nil)
}

// Return true when label string starts with '.' (compiler-internal basic-block label).
func xaObjDotLblP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alAnd(
				(alLen(s) > 0),
				func() any {
					return alOr(
						(alAt(s, 0) == 46),
						func() any {
							return alAnd((alLen(s) >= 5), func() any { return stringEqAt(s, 0, "xdbg_") })
						},
					)
				},
			)
		},
	)
}

// Pass 1 for relocatable .text/.data: compute section size, label map (name -> off), and ordered (name . off) list;
// a label defined twice is a hard error (it would silently alias two symbols, e.g. an export and a trampoline).
func xaObjX64Pass1(insts any, pos any, lmap any, revOrd any) any {
	if (insts == nil) {
		return []any{pos, lmap, reverse(revOrd)}
	} else {
		ins := alHead(insts)
		op := alHead(ins)
		if (op == 0) {
			lbl := nth(1, ins)
			if alHas(lmap, lbl) {
				panic(alCat("xa-emit-x64-obj-bundle: duplicate label definition: ", alStr(lbl)))
			} else {
				return xaObjX64Pass1(alTail(insts), pos, alPut(lmap, lbl, pos), alCons(alCons(lbl, pos), revOrd))
			}
		} else {
			return xaObjX64Pass1(alTail(insts), alWrap((pos + xaInstSize(ins, pos))), lmap, revOrd)
		}
	}
}

// Find the next non-dot label offset in ordered (name . off) pairs, or sec-end if none.
func xaObjX64NextNondotOff(ord any, secEnd any) any {
	if (ord == nil) {
		return secEnd
	} else if ((!stringp(alHead(alHead(ord)))) || alTruthy(xaObjDotLblP(alHead(alHead(ord))))) {
		return xaObjX64NextNondotOff(alTail(ord), secEnd)
	} else {
		return alTail(alHead(ord))
	}
}

// Convert ordered (name . off) pairs into local symbol definitions with accurate function/object st_size.
func xaObjX64MkSecSyms(ord any, sec any, secEnd any, kind any, acc any) any {
	if (ord == nil) {
		return reverse(acc)
	} else {
		cur := alHead(ord)
		nm := alHead(cur)
		off := alTail(cur)
		if (!stringp(nm)) {
			return xaObjX64MkSecSyms(alTail(ord), sec, secEnd, kind, acc)
		} else {
			sz := func() any {
				if alTruthy(xaObjDotLblP(nm)) {
					return 0
				} else if alEq(kind, alSym("func")) {
					return alWrap((xaObjX64NextNondotOff(alTail(ord), secEnd) - off))
				} else if pairp(alTail(ord)) {
					return alWrap((alTail(alHead(alTail(ord))) - off))
				} else {
					return alWrap((secEnd - off))
				}
			}()
			return xaObjX64MkSecSyms(
				alTail(ord),
				sec,
				secEnd,
				kind,
				alCons([]any{nm, sec, off, func() any { if (sz < 0) { return 0 }; return sz }(), kind}, acc),
			)
		}
	}
}

// Look up which section symbol (text, data, bss, or ext) owns lbl, failing closed if undefined.
func xaObjX64ClassifyLbl(lbl any, textM any, dataM any, bssM any, extM any) any {
	if alHas(textM, lbl) {
		return alSym("text")
	} else if alHas(dataM, lbl) {
		return alSym("data")
	} else if alHas(bssM, lbl) {
		return alSym("bss")
	} else if alHas(extM, lbl) {
		return alSym("ext")
	} else {
		panic(alCat("xa-emit-x64-obj-bundle: undefined symbol reference: ", lbl))
	}
}

// Encode a relocatable `movdqu-xrip` (op 180) and its PC32 relocation, returning `(bytes-acc . rels-acc)`.
// local
func xaObjX64EncMovdquXrip(ins any, pos any, sz any, textM any, dataM any, bssM any, extM any, bytesAcc any, relsAcc any) any {
	x := xaChkReg16(nth(1, ins), "movdqu-xrip")
	lbl := nth(2, ins)
	hi := xaRegHi(x)
	mrm := xaModrm(0, xaRegLo(x), 5)
	skind := xaObjX64ClassifyLbl(lbl, textM, dataM, bssM, extM)
	localP := (alEq(skind, alSym("text")) && (!stringp(lbl)))
	disp := func() any { if alTruthy(localP) { return alWrap((alGet(textM, lbl) - alWrap((pos + sz)))) }; return 0 }()
	pfx := func() any { if (hi == 1) { return xaPk5(243, 68, 15, 111, mrm) }; return xaPk4(243, 15, 111, mrm) }()
	nb := alCons(xaPkU32(disp), alCons(pfx, bytesAcc))
	nr := func() any {
		if alTruthy(localP) {
			return relsAcc
		} else {
			return alCons([]any{
				alWrap((pos + func() any { if (hi == 1) { return 5 }; return 4 }())),
				alSym("x64-pc32"),
				skind,
				lbl,
				0,
				alWrap((pos + sz)),
			}, relsAcc)
		}
	}()
	return alCons(nb, nr)
}

// Pass 2 for relocatable .text: resolve intra-.text branches and RIP refs to gensym labels directly, record cross-section
// RIP and external PLT32 relocs.
func xaObjX64Pass2Code(insts any, pos any, textM any, dataM any, bssM any, extM any, bytesAcc any, relsAcc any) any {
	if (insts == nil) {
		return alCons(bytesAcc, reverse(relsAcc))
	} else {
		ins := alHead(insts)
		op := alHead(ins)
		sz := xaInstSize(ins, pos)
		__xar_case_k := op
		switch __xar_case_k {
		case 0:
			return xaObjX64Pass2Code(alTail(insts), pos, textM, dataM, bssM, extM, bytesAcc, relsAcc)
		case 7, 9:
			lbl := nth(1, ins)
			if alHas(textM, lbl) {
				return xaObjX64Pass2Code(
					alTail(insts),
					alWrap((pos + sz)),
					textM,
					dataM,
					bssM,
					extM,
					xaEncRel5Dst(
						func() any { if (op == 9) { return 232 }; return 233 }(),
						lbl,
						alGet(textM, lbl),
						pos,
						bytesAcc,
					),
					relsAcc,
				)
			} else if alHas(extM, lbl) {
				return xaObjX64Pass2Code(
					alTail(insts),
					alWrap((pos + sz)),
					textM,
					dataM,
					bssM,
					extM,
					alCons(xaPk1U32(func() any { if (op == 9) { return 232 }; return 233 }(), 0), bytesAcc),
					alCons([]any{alWrap((pos + 1)), alSym("x64-plt32"), alSym("ext"), lbl, 0, alWrap((pos + 5))}, relsAcc),
				)
			} else {
				panic(alCat("xa-emit-x64-obj-bundle: undefined call/jmp target: ", lbl))
			}
		case 5, 6, 8:
			lbl := func() any { if (op == 8) { return nth(1, ins) }; return nth(2, ins) }()
			dst := alGet(textM, lbl)
			if (dst == nil) {
				panic(alCat("xa-emit-x64-obj-bundle: undefined intra-text branch target: ", lbl))
			} else {
				nb := func() any {
					__xar_case_k_2 := op
					switch __xar_case_k_2 {
					case 5:
						return xaEncJccDst(nth(1, ins), lbl, dst, pos, bytesAcc)
					case 6:
						return xaEncJccsRaw(nth(1, ins), lbl, pos, textM, bytesAcc)
					default:
						return xaEncJmpsRawTo(lbl, pos, textM, bytesAcc)
					}
				}()
				return xaObjX64Pass2Code(alTail(insts), alWrap((pos + sz)), textM, dataM, bssM, extM, nb, relsAcc)
			}
		case 15, 16, 17:
			lbl := func() any { if (op == 17) { return nth(1, ins) }; return nth(2, ins) }()
			r := func() any { if (op == 17) { return nth(2, ins) }; return nth(1, ins) }()
			opc := func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 15:
					return 141
				case 16:
					return 139
				default:
					return 137
				}
			}()
			skind := xaObjX64ClassifyLbl(lbl, textM, dataM, bssM, extM)
			localP := (alEq(skind, alSym("text")) && (!stringp(lbl)))
			disp := func() any { if alTruthy(localP) { return alWrap((alGet(textM, lbl) - alWrap((pos + 7)))) }; return 0 }()
			nb := alCons(xaPk3U32(xaRexW1(xaRegHi(r), 0), opc, xaModrm(0, xaRegLo(r), 5), disp), bytesAcc)
			nr := func() any { if alTruthy(localP) { return relsAcc }; return alCons([]any{alWrap((pos + 3)), alSym("x64-pc32"), skind, lbl, 0, alWrap((pos + 7))}, relsAcc) }()
			return xaObjX64Pass2Code(alTail(insts), alWrap((pos + sz)), textM, dataM, bssM, extM, nb, nr)
		case 180:
			res := xaObjX64EncMovdquXrip(ins, pos, sz, textM, dataM, bssM, extM, bytesAcc, relsAcc)
			return xaObjX64Pass2Code(
				alTail(insts),
				alWrap((pos + sz)),
				textM,
				dataM,
				bssM,
				extM,
				alHead(res),
				alTail(res),
			)
		case 47:
			panic(alCat("xa-emit-x64-obj-bundle: quad-label (op 47) is not permitted in .text: ", alStr(nth(1, ins))))
		default:
			return xaObjX64Pass2Code(
				alTail(insts),
				alWrap((pos + sz)),
				textM,
				dataM,
				bssM,
				extM,
				xaEncInstRaw(ins, pos, textM, bytesAcc),
				relsAcc,
			)
		}
	}
}

// Pass 2 for relocatable .data: emit raw data bytes and record 64-bit relocations for quad-label entries.
func xaObjX64Pass2Data(insts any, pos any, textM any, dataM any, bssM any, extM any, bytesAcc any, relsAcc any) any {
	if (insts == nil) {
		return alCons(bytesAcc, reverse(relsAcc))
	} else {
		ins := alHead(insts)
		op := alHead(ins)
		sz := xaInstSize(ins, pos)
		__xar_case_k := op
		switch __xar_case_k {
		case 0:
			return xaObjX64Pass2Data(alTail(insts), pos, textM, dataM, bssM, extM, bytesAcc, relsAcc)
		case 46:
			return xaObjX64Pass2Data(
				alTail(insts),
				alWrap((pos + 8)),
				textM,
				dataM,
				bssM,
				extM,
				xaPushDataU64Raw(nth(1, ins), bytesAcc),
				relsAcc,
			)
		case 47:
			lbl := nth(1, ins)
			skind := xaObjX64ClassifyLbl(lbl, textM, dataM, bssM, extM)
			return xaObjX64Pass2Data(
				alTail(insts),
				alWrap((pos + 8)),
				textM,
				dataM,
				bssM,
				extM,
				xaPushZerosRaw(8, bytesAcc),
				alCons([]any{pos, skind, lbl, 0}, relsAcc),
			)
		case 48:
			s := nth(1, ins)
			return xaObjX64Pass2Data(
				alTail(insts),
				alWrap((pos + alLen(s))),
				textM,
				dataM,
				bssM,
				extM,
				xaPushAsciiRaw(s, bytesAcc),
				relsAcc,
			)
		case 49:
			n := nth(1, ins)
			return xaObjX64Pass2Data(
				alTail(insts),
				alWrap((pos + n)),
				textM,
				dataM,
				bssM,
				extM,
				xaPushZerosRaw(n, bytesAcc),
				relsAcc,
			)
		case 50:
			pad := xaAlign8Pad(pos)
			return xaObjX64Pass2Data(
				alTail(insts),
				alWrap((pos + pad)),
				textM,
				dataM,
				bssM,
				extM,
				xaPushZerosRaw(pad, bytesAcc),
				relsAcc,
			)
		case 51:
			pad := xaAlign16Pad(pos)
			return xaObjX64Pass2Data(
				alTail(insts),
				alWrap((pos + pad)),
				textM,
				dataM,
				bssM,
				extM,
				xaPushZerosRaw(pad, bytesAcc),
				relsAcc,
			)
		default:
			panic(alCat("xa-emit-x64-obj-bundle: unsupported .data opcode: ", alStr(op)))
		}
	}
}

// Build a lookup map from a list of string keys to t.
func xaObjX64StrSet(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		return xaObjX64StrSet(alTail(xs), alPut(m, alHead(xs), true))
	}
}

// Build a lookup map from an alist of (name . off) pairs and produce corresponding .bss local symbol records.
func xaObjX64IndexBss(pairs any, m any, syms any) any {
	if (pairs == nil) {
		return alCons(m, reverse(syms))
	} else {
		p := alHead(pairs)
		nm := alHead(p)
		off := alTail(p)
		return xaObjX64IndexBss(
			alTail(pairs),
			alPut(m, nm, off),
			alCons([]any{nm, alSym("bss"), off, 0, alSym("obj")}, syms),
		)
	}
}

// Build a name -> sym-record lookup map from local symbol definitions.
func xaObjX64SymMap(syms any, m any) any {
	if (syms == nil) {
		return m
	} else {
		return xaObjX64SymMap(alTail(syms), alPut(m, nth(0, alHead(syms)), alHead(syms)))
	}
}

// Resolve global-defs entries (either symbol name strings or prebuilt 5-tuple records) against local-defs.
func xaObjX64ResolveGlobals(gdefs any, symM any, acc any) any {
	if (gdefs == nil) {
		return reverse(acc)
	} else {
		g := alHead(gdefs)
		if pairp(g) {
			return xaObjX64ResolveGlobals(alTail(gdefs), symM, alCons(g, acc))
		} else {
			hit := alGet(symM, g)
			if (hit == nil) {
				panic(alCat("xa-emit-x64-obj-bundle: exported global symbol not defined: ", alStr(g)))
			} else {
				return xaObjX64ResolveGlobals(alTail(gdefs), symM, alCons(hit, acc))
			}
		}
	}
}

// Look up an optional key in opts alist, returning default when absent.
func xaObjX64OptGet(opts any, key any, defval any) any {
	if (opts == nil) {
		return defval
	} else if (pairp(alHead(opts)) && alEqual(alHead(alHead(opts)), key)) {
		return alTail(alHead(opts))
	} else {
		return xaObjX64OptGet(alTail(opts), key, defval)
	}
}

// Attach optional human-readable display names (6th tuple element) to local symbol definitions for .symtab profiling.
func xaObjX64ApplySymNames(syms any, nameM any, acc any) any {
	if (syms == nil) {
		return reverse(acc)
	} else {
		s := alHead(syms)
		hit := func() any { if (nameM == nil) { return nil }; return alGet(nameM, nth(0, s)) }()
		return xaObjX64ApplySymNames(
			alTail(syms),
			nameM,
			alCons(func() any { if stringp(hit) { return []any{nth(0, s), nth(1, s), nth(2, s), nth(3, s), nth(4, s), hit} }; return s }(), acc),
		)
	}
}

// Keep raw list output for direct assembler callers without a target request; the CLI uses flat payloads.
// local
func xaObjX64SectionPayload(chunks any, flatP any) any {
	if alTruthy(flatP) {
		return xaObjChunksStr(chunks)
	} else {
		return xaObjUnpackChunksLoop(reverse(chunks), nil)
	}
}

// Fails closed unless pass 2 emitted exactly the `sz` bytes pass 1 sized for a section (`what`): every label,
// relocation and symbol size was placed from the pass-1 sizes, so an opcode the two passes read differently (the
// old Win64 probe pseudo-op 180 sized as a 9-byte movdqu-xrip) would otherwise shift them silently.
// local
func xaObjX64ChkSecSize(bytes any, sz any, what any) any {
	if (alLen(bytes) == sz) {
		return bytes
	} else {
		panic(alCat("xa-emit-x64-obj-bundle: pass 2 emitted ", alCat(alStr(alLen(bytes)), alCat(" ", alCat(what, alCat(" bytes but pass 1 sized ", alStr(sz)))))))
	}
}

// Assemble x86-64 code/data IR, selecting the payload representation after encoding the packed chunks.
// local
func xaEmitX64ObjBundleFormat(codeInsts any, dataInsts any, bssSize any, globalDefs any, extSyms any, opts any, flatP any) any {
	ncode0 := xaNormInsts(codeInsts)
	ncode := func() any { if alTruthy(flatP) { return nth(2, xaRelaxCodeChunk(ncode0, 0, 0, nil)) }; return ncode0 }()
	ndata := xaNormInsts(dataInsts)
	cp1 := xaObjX64Pass1(ncode, 0, map[any]any{}, nil)
	textSz := nth(0, cp1)
	textM := nth(1, cp1)
	textOrd := nth(2, cp1)
	dp1 := xaObjX64Pass1(ndata, 0, map[any]any{}, nil)
	dataSz := nth(0, dp1)
	dataM := nth(1, dp1)
	dataOrd := nth(2, dp1)
	bssPairs0 := xaObjX64OptGet(opts, alSym("bss-labels"), nil)
	bssPairs := func() any { if (assoc("xa_bss_base", bssPairs0) == nil) { return alCons(alCons("xa_bss_base", 0), bssPairs0) }; return bssPairs0 }()
	bssR := xaObjX64IndexBss(bssPairs, map[any]any{}, nil)
	rtBssLabels := xaObjX64OptGet(opts, alSym("rt-bss-labels"), nil)
	bssM := xaRtBssBindLabels(rtBssLabels, 0, alHead(bssR))
	bssSyms := xaAppendFast(
		alTail(bssR),
		xaObjX64MkSecSyms(rtBssLabels, alSym("bss"), bssSize, alSym("obj"), nil),
	)
	extM := xaObjX64StrSet(extSyms, map[any]any{})
	symNames := xaObjX64OptGet(opts, alSym("sym-names"), nil)
	textSyms0 := xaObjX64MkSecSyms(textOrd, alSym("text"), textSz, alSym("func"), nil)
	textSyms := func() any { if (symNames == nil) { return textSyms0 }; return xaObjX64ApplySymNames(textSyms0, symNames, nil) }()
	dataSyms := xaObjX64MkSecSyms(dataOrd, alSym("data"), dataSz, alSym("obj"), nil)
	localDefs := append(textSyms, append(dataSyms, bssSyms))
	symM := xaObjX64SymMap(localDefs, map[any]any{})
	gdefsResolved := xaObjX64ResolveGlobals(globalDefs, symM, nil)
	cp2 := xaObjX64Pass2Code(ncode, 0, textM, dataM, bssM, extM, nil, nil)
	textBytes := xaObjX64ChkSecSize(xaObjX64SectionPayload(alHead(cp2), flatP), textSz, ".text")
	dp2 := xaObjX64Pass2Data(ndata, 0, textM, dataM, bssM, extM, nil, nil)
	dataBytes := xaObjX64ChkSecSize(xaObjX64SectionPayload(alHead(dp2), flatP), dataSz, ".data")
	tmap := xaObjMapNumTrelocs(alTail(cp2), textM, dataM, map[any]any{}, nil, nil)
	dmap := xaObjMapNumDrelocs(alTail(dp2), textM, dataM, nth(2, tmap), nth(1, tmap), nil)
	trelocs := nth(0, tmap)
	drelocs := nth(0, dmap)
	localDefsAll := xaAppendFast(localDefs, reverse(nth(1, dmap)))
	libP := xaObjX64OptGet(opts, alSym("lib-p"), nil)
	libPfx := xaObjX64OptGet(opts, alSym("lib-pfx"), "")
	return []any{
		"x86-64",
		"linux",
		"elf64",
		libP,
		libPfx,
		0,
		0,
		textBytes,
		dataBytes,
		bssSize,
		trelocs,
		drelocs,
		localDefsAll,
		gdefsResolved,
		extSyms,
	}
}

// Preserve the byte-list bundle interface for direct, unoptioned assembler callers.
func xaEmitX64ObjBundle(codeInsts any, dataInsts any, bssSize any, globalDefs any, extSyms any, opts any) any {
	return xaEmitX64ObjBundleFormat(codeInsts, dataInsts, bssSize, globalDefs, extSyms, opts, nil)
}

// Encode 7-byte r15-pinned TC load/store (REX.W|B opc ModRM(10,r,7) disp32).
func xaEncR15opRaw(opc any, r any, off any, acc any) any {
	rex := xaRex(1, xaRegHi(r), 0, 1)
	mrm := xaModrm(2, xaRegLo(r), 7)
	d32 := xaChkI32(off, "tc-r15-offset")
	return alCons(xaPk3U32(rex, opc, mrm, d32), acc)
}

// Encode 11-byte r15-pinned TC 64-bit immediate store (0x49 0xC7 0x87 off32 imm32).
func xaEncMovR15i64Raw(off any, imm any, acc any) any {
	o32 := xaChkI32(off, "tc-r15-imm-off")
	i32 := xaChkI32(imm, "tc-r15-imm-val")
	__th_1 := acc
	__th_2 := alCons(xaPk3U32(73, 199, 135, o32), __th_1)
	return alCons(xaPkU32(i32), __th_2)
}

// Return exact encoded byte length of an IR instruction, honoring tc-r15 sizing for ops 70/71/150; the Win64 probe
// pseudo-op 182 is always the 8-byte `test [rsp-disp32], rsp`, so pass 1 matches pass 2 whatever the tc-r15 setting.
func xaInstSizeOpts(ins any, pos any, tcR15P any) any {
	op := alHead(ins)
	if (op == 182) {
		return 8
	} else if (alTruthy(tcR15P) && ((op == 70) || (op == 71))) {
		return 7
	} else if (alTruthy(tcR15P) && (op == 150)) {
		return 11
	} else {
		return xaInstSize(ins, pos)
	}
}

// Encode one x86-64 IR instruction honoring tc-r15 TC lowering and fail-closed target checks.
func xaEncInstRawOpts(ins any, vaddr any, lbls any, acc any, tcR15P any, win64P any) any {
	op := alHead(ins)
	if (alTruthy(win64P) && (op == 53)) {
		panic("xa-enc-inst-raw-opts: raw syscall instruction (op 53) is forbidden on Windows x64")
	} else if (alTruthy(tcR15P) && ((op == 177) || (op == 178))) {
		panic("xa-enc-inst-raw-opts: rdgsbase/wrgsbase (ops 177/178) are forbidden in tc-r15 mode")
	} else if (alTruthy(tcR15P) && (op == 70)) {
		return xaEncR15opRaw(139, nth(1, ins), nth(2, ins), acc)
	} else if (alTruthy(tcR15P) && (op == 71)) {
		return xaEncR15opRaw(137, nth(2, ins), nth(1, ins), acc)
	} else if (alTruthy(tcR15P) && (op == 150)) {
		return xaEncMovR15i64Raw(nth(1, ins), nth(2, ins), acc)
	} else if (alTruthy(win64P) && (op == 182)) {
		return alCons(xaPkU32(xaChkI32(nth(1, ins), "win64-probe")), alCons(xaPk4(72, 133, 164, 36), acc))
	} else {
		return xaEncInstRaw(ins, vaddr, lbls, acc)
	}
}

// Pass 1 for relocatable .text/.data with optional tc-r15 instruction sizing (duplicate labels are a hard error).
func xaObjX64Pass1Opts(insts any, pos any, lmap any, revOrd any, tcR15P any) any {
	if (insts == nil) {
		return []any{pos, lmap, reverse(revOrd)}
	} else {
		ins := alHead(insts)
		op := alHead(ins)
		if (op == 0) {
			lbl := nth(1, ins)
			if alHas(lmap, lbl) {
				panic(alCat("xa-emit-x64-obj-bundle-opts: duplicate label definition: ", alStr(lbl)))
			} else {
				return xaObjX64Pass1Opts(
					alTail(insts),
					pos,
					alPut(lmap, lbl, pos),
					alCons(alCons(lbl, pos), revOrd),
					tcR15P,
				)
			}
		} else {
			return xaObjX64Pass1Opts(
				alTail(insts),
				alWrap((pos + xaInstSizeOpts(ins, pos, tcR15P))),
				lmap,
				revOrd,
				tcR15P,
			)
		}
	}
}

// Pass 2 for relocatable .text honoring tc-r15 encoding, Win64 page probes and fail-closed checks (RIP refs to gensym labels
// are resolved in place).
func xaObjX64Pass2CodeOpts(insts any, pos any, textM any, dataM any, bssM any, extM any, bytesAcc any, relsAcc any, tcR15P any, win64P any) any {
	if (insts == nil) {
		return alCons(bytesAcc, reverse(relsAcc))
	} else {
		ins := alHead(insts)
		op := alHead(ins)
		sz := xaInstSizeOpts(ins, pos, tcR15P)
		__xar_case_k := op
		switch __xar_case_k {
		case 0:
			return xaObjX64Pass2CodeOpts(
				alTail(insts),
				pos,
				textM,
				dataM,
				bssM,
				extM,
				bytesAcc,
				relsAcc,
				tcR15P,
				win64P,
			)
		case 7, 9:
			lbl := nth(1, ins)
			if alHas(textM, lbl) {
				return xaObjX64Pass2CodeOpts(
					alTail(insts),
					alWrap((pos + sz)),
					textM,
					dataM,
					bssM,
					extM,
					xaEncRel5Dst(
						func() any { if (op == 9) { return 232 }; return 233 }(),
						lbl,
						alGet(textM, lbl),
						pos,
						bytesAcc,
					),
					relsAcc,
					tcR15P,
					win64P,
				)
			} else if alHas(extM, lbl) {
				return xaObjX64Pass2CodeOpts(
					alTail(insts),
					alWrap((pos + sz)),
					textM,
					dataM,
					bssM,
					extM,
					alCons(xaPk1U32(func() any { if (op == 9) { return 232 }; return 233 }(), 0), bytesAcc),
					alCons([]any{alWrap((pos + 1)), alSym("x64-plt32"), alSym("ext"), lbl, 0, alWrap((pos + 5))}, relsAcc),
					tcR15P,
					win64P,
				)
			} else {
				panic(alCat("xa-emit-x64-obj-bundle-opts: undefined call/jmp target: ", lbl))
			}
		case 5, 6, 8:
			lbl := func() any { if (op == 8) { return nth(1, ins) }; return nth(2, ins) }()
			dst := alGet(textM, lbl)
			if (dst == nil) {
				panic(alCat("xa-emit-x64-obj-bundle-opts: undefined intra-text branch target: ", lbl))
			} else {
				nb := func() any {
					__xar_case_k_2 := op
					switch __xar_case_k_2 {
					case 5:
						return xaEncJccDst(nth(1, ins), lbl, dst, pos, bytesAcc)
					case 6:
						return xaEncJccsRaw(nth(1, ins), lbl, pos, textM, bytesAcc)
					default:
						return xaEncJmpsRawTo(lbl, pos, textM, bytesAcc)
					}
				}()
				return xaObjX64Pass2CodeOpts(
					alTail(insts),
					alWrap((pos + sz)),
					textM,
					dataM,
					bssM,
					extM,
					nb,
					relsAcc,
					tcR15P,
					win64P,
				)
			}
		case 15, 16, 17:
			lbl := func() any { if (op == 17) { return nth(1, ins) }; return nth(2, ins) }()
			r := func() any { if (op == 17) { return nth(2, ins) }; return nth(1, ins) }()
			opc := func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 15:
					return 141
				case 16:
					return 139
				default:
					return 137
				}
			}()
			skind := xaObjX64ClassifyLbl(lbl, textM, dataM, bssM, extM)
			localP := (alEq(skind, alSym("text")) && (!stringp(lbl)))
			disp := func() any { if alTruthy(localP) { return alWrap((alGet(textM, lbl) - alWrap((pos + 7)))) }; return 0 }()
			nb := alCons(xaPk3U32(xaRexW1(xaRegHi(r), 0), opc, xaModrm(0, xaRegLo(r), 5), disp), bytesAcc)
			nr := func() any { if alTruthy(localP) { return relsAcc }; return alCons([]any{alWrap((pos + 3)), alSym("x64-pc32"), skind, lbl, 0, alWrap((pos + 7))}, relsAcc) }()
			return xaObjX64Pass2CodeOpts(
				alTail(insts),
				alWrap((pos + sz)),
				textM,
				dataM,
				bssM,
				extM,
				nb,
				nr,
				tcR15P,
				win64P,
			)
		case 180:
			res := xaObjX64EncMovdquXrip(ins, pos, sz, textM, dataM, bssM, extM, bytesAcc, relsAcc)
			return xaObjX64Pass2CodeOpts(
				alTail(insts),
				alWrap((pos + sz)),
				textM,
				dataM,
				bssM,
				extM,
				alHead(res),
				alTail(res),
				tcR15P,
				win64P,
			)
		case 47:
			panic(alCat("xa-emit-x64-obj-bundle-opts: quad-label (op 47) is not permitted in .text: ", alStr(nth(1, ins))))
		default:
			return xaObjX64Pass2CodeOpts(
				alTail(insts),
				alWrap((pos + sz)),
				textM,
				dataM,
				bssM,
				extM,
				xaEncInstRawOpts(ins, pos, textM, bytesAcc, tcR15P, win64P),
				relsAcc,
				tcR15P,
				win64P,
			)
		}
	}
}

// Return true when x86-64 GPR number r is nonvolatile under the Windows x64 ABI (rbx,rbp,rsi,rdi,r12..r15).
func xaObjX64Win64NonvolP(r any) any {
	return ((r == 3) ||
		(r == 5) ||
		(r == 6) ||
		(r == 7) ||
		(r == 12) ||
		(r == 13) ||
		(r == 14) ||
		(r == 15))
}

// Return true when an IR instruction outside a frame (before the prologue) leaves rsp and rbp untouched: GPR-destination
// ops must not target rsp/rbp, pop is rejected; stores, compares, branches, calls and SSE ops never write them.
func xaObjX64UnwPreOkP(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 19:
		return nil
	case 1, 2, 4, 11, 12, 14, 15, 16, 23, 24, 25, 26, 27, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 40, 42, 44, 187, 245, 246, 247, 52, 56, 57, 58, 61, 62, 63, 64, 65, 66, 238, 67, 69, 70, 77, 78, 189, 80, 84, 93, 120, 132, 135, 137, 138, 207, 139, 141, 143, 145, 148, 163, 183, 260, 261, 266, 271, 272:
		d := nth(1, ins)
		return (!(alEqual(d, 4) || alEqual(d, 5)))
	case 76:
		d := nth(2, ins)
		return (!(alEqual(d, 4) || alEqual(d, 5)))
	default:
		return true
	}
}

// Close a push-rbp / mov-rbp-rsp prologue followed by nk pushes: pad with a virtual 8-byte alloc when nk is odd so
// rbp == described rsp + 16*F, then append SET_FPREG(rbp, F) so later rsp moves in the body never affect unwinding.
// With more than 30 pushes F would overflow the 4-bit FrameOffset (240 bytes), so SET_FPREG(rbp, 15) goes right after
// the 30th push and the later pushes (8-byte allocations such as counted-frame nil slots) are left undescribed: the
// unwinder resets rsp from rbp before undoing the first 30, and the prolog then ends at that SET_FPREG. Returns the
// reversed op list; a nonvolatile register pushed past the 30th push cannot be described and fails compilation.
func xaObjX64UnwFpClose(fn any, ops any, pro any, nk any) any {
	if (nk <= 30) {
		pad := func() any { if ((nk & 1) == 1) { return 8 }; return 0 }()
		f := alShr(alWrap((alWrap((nk * 8)) + pad)), 4)
		ops1 := func() any { if (pad == 8) { return alCons([]any{alSym("alloc"), pro, 8}, ops) }; return ops }()
		return alCons([]any{alSym("set-fpreg"), pro, 5, f}, ops1)
	} else {
		kept := xaObjX64UnwDropAllocs(fn, ops, alWrap((nk - 30)))
		return alCons([]any{alSym("set-fpreg"), nth(1, alHead(kept)), 5, 15}, kept)
	}
}

// Drop the k newest ops of a reversed rbp-frame push list for xa-obj-x64-unw-fp-close; each must be an 8-byte alloc
// (an immediate or volatile register push), since a nonvolatile push there would never be restored by the unwinder.
func xaObjX64UnwDropAllocs(fn any, ops any, k any) any {
	if (k <= 0) {
		return ops
	} else if alEq(alHead(alHead(ops)), alSym("alloc")) {
		return xaObjX64UnwDropAllocs(fn, alTail(ops), alWrap((k - 1)))
	} else {
		panic(alCat("xa-emit-x64-obj-bundle-opts: Win64 unwind: nonvolatile push past the 30-push SET_FPREG window in ", alStr(fn)))
	}
}

// Fail closed when the 255-byte PrologSize limit cuts a prologue short: in an rbp frame the remaining run of pushes is
// left to the frame register like the pushes past the 30th, so it must hold no nonvolatile register; in an rsp-only
// prologue a push, stack allocation, xmm save or frame-register set past the limit could never be described.
func xaObjX64UnwChkCutoff(fn any, mode any, insts any) any {
	if alEq(mode, alSym("fppush")) {
		return xaObjX64UnwChkTailPushes(fn, insts)
	} else if (alEq(mode, alSym("nofp")) && pairp(insts) && alTruthy(xaObjX64UnwPrologOpP(alHead(insts)))) {
		panic(alCat("xa-emit-x64-obj-bundle-opts: Win64 unwind: prologue longer than 255 bytes in ", alStr(fn)))
	} else {
		return true
	}
}

// Walk the run of pushes (op 18 register, op 20 immediate) at the head of insts, rejecting any nonvolatile register.
func xaObjX64UnwChkTailPushes(fn any, insts any) any {
	if (insts == nil) {
		return true
	} else if (alHead(alHead(insts)) == 20) {
		return xaObjX64UnwChkTailPushes(fn, alTail(insts))
	} else if ((alHead(alHead(insts)) == 18) && (!(alTruthy(xaObjX64Win64NonvolP(nth(1, alHead(insts))))))) {
		return xaObjX64UnwChkTailPushes(fn, alTail(insts))
	} else if (alHead(alHead(insts)) == 18) {
		panic(alCat("xa-emit-x64-obj-bundle-opts: Win64 unwind: nonvolatile push past the 30-push SET_FPREG window in ", alStr(fn)))
	} else {
		return true
	}
}

// True for a nofp prologue insn or Win64 stack probe before sub rsp (push, probe 182, sub rsp 8k, mov/lea rbp, xmm save).
func xaObjX64UnwPrologOpP(ins any) any {
	op := alHead(ins)
	return ((op == 18) ||
		(op == 20) ||
		(op == 182) ||
		((op == 1) && (nth(1, ins) == 5) && (nth(2, ins) == 4)) ||
		((op == 12) && (nth(1, ins) == 4) && (nth(2, ins) > 0) && ((nth(2, ins) & 7) == 0)) ||
		((op == 14) && (nth(1, ins) == 5) && (nth(2, ins) == 4)) ||
		(((op == 151) || (op == 98)) && (nth(1, ins) == 4) && (nth(3, ins) >= 6)))
}

// Finish the reversed op list of the current collection mode (only an open rbp frame needs closing).
func xaObjX64UnwFinal(fn any, mode any, ops any, pro any, nk any) any {
	if alEq(mode, alSym("fppush")) {
		return xaObjX64UnwFpClose(fn, ops, pro, nk)
	} else {
		return ops
	}
}

// Append a finished unwind entry (fn-name start end prolog-size ops-asc) if non-empty; prolog ends at newest op (or SET_FPREG cap).
func xaObjX64UnwEmit(fn any, start any, pos any, pro any, ops any, acc any) any {
	if ((!(fn == nil)) && pairp(ops)) {
		return alCons([]any{
			fn,
			start,
			pos,
			func() any { if (nth(1, alHead(ops)) < pro) { return nth(1, alHead(ops)) }; return pro }(),
			reverse(ops),
		}, acc)
	} else {
		return acc
	}
}

// Rewrite a reversed op list so every op applies at offset 0 (continuation label reusing preceding frame, e.g. rt_try_catch).
func xaObjX64UnwZeroOffs(ops any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		o := alHead(ops)
		return xaObjX64UnwZeroOffs(alTail(ops), alCons(alCons(alHead(o), alCons(0, alTail(alTail(o)))), acc))
	}
}

// Return the unwind op for a push of GPR r (PUSH_NONVOL for Win64 nonvolatile registers, else an 8-byte alloc).
func xaObjX64UnwPushOp(r any, rel any) any {
	if alTruthy(xaObjX64Win64NonvolP(r)) {
		return []any{alSym("push-nonvol"), rel, r}
	} else {
		return []any{alSym("alloc"), rel, 8}
	}
}

// Collect per-function Win64 SEH unwind records from normalized .text IR (design 5.3).
// Modes: pre (stack check / tests before the frame), fpwait (after push rbp), fppush (rbp frame established; pushes
// follow), nofp (rsp-only prologue: pushes, sub rsp, xmm saves, optional SET_FPREG last), done.
// rbp frames are described with SET_FPREG so body pushes and call.ext areas stay unwindable; the continuation labels
// rt_tail_guard_ret and rt_try_catch run inside an already established rbp frame and get offset-0 records.
// Each record is (fn-name start-off end-off prolog-size ops-asc) in ascending function order.
func xaObjX64CollectUnwind(insts any, pos any, tcR15P any, fn any, start any, mode any, pro any, ops any, nk any, acc any) any {
	if (insts == nil) {
		return reverse(xaObjX64UnwEmit(fn, start, pos, pro, xaObjX64UnwFinal(fn, mode, ops, pro, nk), acc))
	} else {
		ins := alHead(insts)
		op := alHead(ins)
		if (op == 0) {
			lbl := nth(1, ins)
			if alEqual(lbl, "rt_tail_guard_ret") {
				return xaObjX64CollectUnwind(
					alTail(insts),
					pos,
					tcR15P,
					lbl,
					pos,
					alSym("done"),
					0,
					[]any{
						[]any{alSym("set-fpreg"), 0, 5, 1},
						[]any{alSym("alloc"), 0, 16},
						[]any{alSym("push-nonvol"), 0, 5},
					},
					0,
					xaObjX64UnwEmit(fn, start, pos, pro, xaObjX64UnwFinal(fn, mode, ops, pro, nk), acc),
				)
			} else if alEqual(lbl, "rt_try_catch") {
				return xaObjX64CollectUnwind(
					alTail(insts),
					pos,
					tcR15P,
					lbl,
					pos,
					alSym("done"),
					0,
					xaObjX64UnwZeroOffs(xaObjX64UnwFinal(fn, mode, ops, pro, nk), nil),
					0,
					xaObjX64UnwEmit(fn, start, pos, pro, xaObjX64UnwFinal(fn, mode, ops, pro, nk), acc),
				)
			} else if (stringp(lbl) && (!alTruthy(xaObjDotLblP(lbl)))) {
				return xaObjX64CollectUnwind(
					alTail(insts),
					pos,
					tcR15P,
					lbl,
					pos,
					alSym("pre"),
					0,
					nil,
					0,
					xaObjX64UnwEmit(fn, start, pos, pro, xaObjX64UnwFinal(fn, mode, ops, pro, nk), acc),
				)
			} else if alEq(mode, alSym("pre")) {
				return xaObjX64CollectUnwind(alTail(insts), pos, tcR15P, fn, start, mode, pro, ops, nk, acc)
			} else {
				return xaObjX64CollectUnwind(
					alTail(insts),
					pos,
					tcR15P,
					fn,
					start,
					alSym("done"),
					pro,
					xaObjX64UnwFinal(fn, mode, ops, pro, nk),
					0,
					acc,
				)
			}
		} else {
			npos := alWrap((pos + xaInstSizeOpts(ins, pos, tcR15P)))
			rel := alWrap((npos - start))
			if (alEq(mode, alSym("done")) || ((!(alEq(mode, alSym("pre")))) && (rel > 255))) {
				_cut := xaObjX64UnwChkCutoff(fn, mode, insts)
				return xaObjX64CollectUnwind(
					alTail(insts),
					npos,
					tcR15P,
					fn,
					start,
					alSym("done"),
					pro,
					xaObjX64UnwFinal(fn, mode, ops, pro, nk),
					0,
					acc,
				)
			} else if alEq(mode, alSym("pre")) {
				if ((op == 18) && (nth(1, ins) == 5)) {
					return xaObjX64CollectUnwind(
						alTail(insts),
						npos,
						tcR15P,
						fn,
						pos,
						alSym("fpwait"),
						alWrap((npos - pos)),
						[]any{[]any{alSym("push-nonvol"), alWrap((npos - pos)), 5}},
						0,
						acc,
					)
				} else if ((op == 18) || (op == 20) || ((op == 12) && (nth(1, ins) == 4))) {
					return xaObjX64CollectUnwind(insts, pos, tcR15P, fn, pos, alSym("nofp"), 0, ops, nk, acc)
				} else if alTruthy(xaObjX64UnwPreOkP(ins)) {
					return xaObjX64CollectUnwind(alTail(insts), npos, tcR15P, fn, start, alSym("pre"), pro, ops, nk, acc)
				} else {
					return xaObjX64CollectUnwind(alTail(insts), npos, tcR15P, fn, start, alSym("done"), pro, ops, 0, acc)
				}
			} else if alEq(mode, alSym("fpwait")) {
				if ((op == 1) && (nth(1, ins) == 5) && (nth(2, ins) == 4)) {
					return xaObjX64CollectUnwind(alTail(insts), npos, tcR15P, fn, start, alSym("fppush"), rel, ops, 0, acc)
				} else {
					return xaObjX64CollectUnwind(insts, pos, tcR15P, fn, start, alSym("nofp"), pro, ops, nk, acc)
				}
			} else if alEq(mode, alSym("fppush")) {
				if (op == 18) {
					return xaObjX64CollectUnwind(
						alTail(insts),
						npos,
						tcR15P,
						fn,
						start,
						alSym("fppush"),
						rel,
						alCons(xaObjX64UnwPushOp(nth(1, ins), rel), ops),
						alWrap((nk + 1)),
						acc,
					)
				} else if (op == 20) {
					return xaObjX64CollectUnwind(
						alTail(insts),
						npos,
						tcR15P,
						fn,
						start,
						alSym("fppush"),
						rel,
						alCons([]any{alSym("alloc"), rel, 8}, ops),
						alWrap((nk + 1)),
						acc,
					)
				} else {
					lc := xaObjX64LeafUnwClose(fn, ins, ops, pro, rel, nk)
					return xaObjX64CollectUnwind(
						alTail(insts),
						npos,
						tcR15P,
						fn,
						start,
						alSym("done"),
						alHead(lc),
						alTail(lc),
						0,
						acc,
					)
				}
			} else {
				if (op == 18) {
					return xaObjX64CollectUnwind(
						alTail(insts),
						npos,
						tcR15P,
						fn,
						start,
						alSym("nofp"),
						rel,
						alCons(xaObjX64UnwPushOp(nth(1, ins), rel), ops),
						nk,
						acc,
					)
				} else if (op == 20) {
					return xaObjX64CollectUnwind(
						alTail(insts),
						npos,
						tcR15P,
						fn,
						start,
						alSym("nofp"),
						rel,
						alCons([]any{alSym("alloc"), rel, 8}, ops),
						nk,
						acc,
					)
				} else if (op == 182) {
					return xaObjX64CollectUnwind(alTail(insts), npos, tcR15P, fn, start, alSym("nofp"), pro, ops, nk, acc)
				} else if ((op == 1) && (nth(1, ins) == 5) && (nth(2, ins) == 4)) {
					return xaObjX64CollectUnwind(
						alTail(insts),
						npos,
						tcR15P,
						fn,
						start,
						alSym("done"),
						rel,
						alCons([]any{alSym("set-fpreg"), rel, 5, 0}, ops),
						0,
						acc,
					)
				} else if ((op == 12) && (nth(1, ins) == 4) && (nth(2, ins) > 0) && ((nth(2, ins) & 7) == 0)) {
					return xaObjX64CollectUnwind(
						alTail(insts),
						npos,
						tcR15P,
						fn,
						start,
						alSym("nofp"),
						rel,
						alCons([]any{alSym("alloc"), rel, nth(2, ins)}, ops),
						nk,
						acc,
					)
				} else if ((op == 14) &&
					(nth(1, ins) == 5) &&
					(nth(2, ins) == 4) &&
					(nth(3, ins) >= 0) &&
					(nth(3, ins) <= 240) &&
					((nth(3, ins) & 15) == 0)) {
					return xaObjX64CollectUnwind(
						alTail(insts),
						npos,
						tcR15P,
						fn,
						start,
						alSym("done"),
						rel,
						alCons([]any{alSym("set-fpreg"), rel, 5, alShr(nth(3, ins), 4)}, ops),
						0,
						acc,
					)
				} else if (((op == 151) || (op == 98)) &&
					(nth(1, ins) == 4) &&
					(nth(3, ins) >= 6) &&
					(nth(2, ins) >= 0) &&
					((nth(2, ins) & 15) == 0)) {
					return xaObjX64CollectUnwind(
						alTail(insts),
						npos,
						tcR15P,
						fn,
						start,
						alSym("nofp"),
						rel,
						alCons([]any{alSym("save-xmm128"), rel, nth(3, ins), nth(2, ins)}, ops),
						nk,
						acc,
					)
				} else {
					return xaObjX64CollectUnwind(alTail(insts), npos, tcR15P, fn, start, alSym("done"), pro, ops, 0, acc)
				}
			}
		}
	}
}

// Emit Win64 page probes (op 182 = test [rsp+d], rsp) for every 4 KiB page from rsp-4096 down to rsp-n.
func xaObjX64Win64Probes(k any, n any, acc any) any {
	if (k > n) {
		if ((n & 4095) == 0) {
			return acc
		} else {
			return alCons([]any{182, alWrap((0 - n))}, acc)
		}
	} else {
		return xaObjX64Win64Probes(alWrap((k + 4096)), n, alCons([]any{182, alWrap((0 - k))}, acc))
	}
}

// Precede each Win64 `sub rsp, N` with N >= 4096 by page probes (the __chkstk rule) so a large frame can never
// skip the thread's guard page on a partially committed stack.
func xaObjX64Win64ProbeExpand(insts any, acc any) any {
	if (insts == nil) {
		return reverse(acc)
	} else {
		ins := alHead(insts)
		if ((alHead(ins) == 12) && (nth(1, ins) == 4) && (nth(2, ins) >= 4096)) {
			return xaObjX64Win64ProbeExpand(
				alTail(insts),
				alCons(ins, xaObjX64Win64Probes(4096, nth(2, ins), acc)),
			)
		} else {
			return xaObjX64Win64ProbeExpand(alTail(insts), alCons(ins, acc))
		}
	}
}

// Assemble x86-64 code/data IR honoring tc-r15 and Win64 unwind options; target-aware callers get flat sections.
func xaEmitX64ObjBundleOpts(codeInsts any, dataInsts any, bssSize any, globalDefs any, extSyms any, opts any) any {
	tcR15P := (!(xaObjX64OptGet(opts, alSym("tc-r15"), nil) == nil))
	win64P := (!(xaObjX64OptGet(opts, alSym("win64"), nil) == nil))
	flatP := (!(assoc(alSym("target"), opts) == nil))
	if ((!alTruthy(tcR15P)) && (!alTruthy(win64P))) {
		return xaEmitX64ObjBundleFormat(codeInsts, dataInsts, bssSize, globalDefs, extSyms, opts, flatP)
	} else {
		ncode0 := xaNormInsts(codeInsts)
		ncode := func() any { if alTruthy(win64P) { return xaObjX64Win64ProbeExpand(ncode0, nil) }; return ncode0 }()
		ndata := xaNormInsts(dataInsts)
		cp1 := xaObjX64Pass1Opts(ncode, 0, map[any]any{}, nil, tcR15P)
		textSz := nth(0, cp1)
		textM := nth(1, cp1)
		textOrd := nth(2, cp1)
		dp1 := xaObjX64Pass1Opts(ndata, 0, map[any]any{}, nil, nil)
		dataSz := nth(0, dp1)
		dataM := nth(1, dp1)
		dataOrd := nth(2, dp1)
		bssPairs0 := xaObjX64OptGet(opts, alSym("bss-labels"), nil)
		bssPairs := func() any { if (assoc("xa_bss_base", bssPairs0) == nil) { return alCons(alCons("xa_bss_base", 0), bssPairs0) }; return bssPairs0 }()
		bssR := xaObjX64IndexBss(bssPairs, map[any]any{}, nil)
		rtBssLabels := xaObjX64OptGet(opts, alSym("rt-bss-labels"), nil)
		bssM := xaRtBssBindLabels(rtBssLabels, 0, alHead(bssR))
		bssSyms := xaAppendFast(
			alTail(bssR),
			xaObjX64MkSecSyms(rtBssLabels, alSym("bss"), bssSize, alSym("obj"), nil),
		)
		extM := xaObjX64StrSet(extSyms, map[any]any{})
		textSyms := xaObjX64MkSecSyms(textOrd, alSym("text"), textSz, alSym("func"), nil)
		dataSyms := xaObjX64MkSecSyms(dataOrd, alSym("data"), dataSz, alSym("obj"), nil)
		localDefs := append(textSyms, append(dataSyms, bssSyms))
		symM := xaObjX64SymMap(localDefs, map[any]any{})
		gdefsResolved := xaObjX64ResolveGlobals(globalDefs, symM, nil)
		cp2 := xaObjX64Pass2CodeOpts(ncode, 0, textM, dataM, bssM, extM, nil, nil, tcR15P, win64P)
		textBytes := xaObjX64ChkSecSize(xaObjX64SectionPayload(alHead(cp2), flatP), textSz, ".text")
		trelocs := alTail(cp2)
		dp2 := xaObjX64Pass2Data(ndata, 0, textM, dataM, bssM, extM, nil, nil)
		dataBytes := xaObjX64ChkSecSize(xaObjX64SectionPayload(alHead(dp2), flatP), dataSz, ".data")
		drelocs := alTail(dp2)
		libP := xaObjX64OptGet(opts, alSym("lib-p"), nil)
		libPfx := xaObjX64OptGet(opts, alSym("lib-pfx"), "")
		td := xaObjX64OptGet(opts, alSym("target"), nil)
		osName := func() any {
			if alTruthy(win64P) {
				return "windows"
			} else if pairp(td) {
				return nth(2, td)
			} else {
				return "android"
			}
		}()
		objFmt := func() any { if alTruthy(win64P) { return "coff64" }; return "elf64" }()
		if alTruthy(win64P) {
			unw := xaObjX64CollectUnwind(ncode, 0, tcR15P, nil, 0, alSym("pre"), 0, nil, 0, nil)
			return []any{
				"x86-64",
				osName,
				objFmt,
				libP,
				libPfx,
				0,
				0,
				textBytes,
				dataBytes,
				bssSize,
				trelocs,
				drelocs,
				localDefs,
				gdefsResolved,
				extSyms,
				unw,
			}
		} else {
			return []any{
				"x86-64",
				osName,
				objFmt,
				libP,
				libPfx,
				0,
				0,
				textBytes,
				dataBytes,
				bssSize,
				trelocs,
				drelocs,
				localDefs,
				gdefsResolved,
				extSyms,
			}
		}
	}
}

