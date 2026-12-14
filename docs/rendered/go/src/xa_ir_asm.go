// [Alien pure view (go) | 221 fns, 0 structs | 0 effectful]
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

// List of string chunks, label names, or mnemonics used across IR and assembler passes.
type XaIrStrList = []string

// List of fixnum integers used for register indices, opcodes, and packed byte chunks.
type XaIrIntList = []int64

// Pair of strings for two-part assembler and label records.
type XaIrStrPair = struct{ Head string; Tail string }

// Pair of fixnum integers for offset/size and code/data records.
type XaIrIntPair = struct{ Head int64; Tail int64 }

// String-to-integer map alias for assembler label and symbol tables.
type XaIrIdMap = map[string]int64

// String membership set alias for assembler label and routine tables.
type XaIrStrSet = map[string]bool

// Concatenate three strings using Stage-0-safe fixed-arity cat.
func xaCat3(s1 string, s2 string, s3 string) string {
	return alCat(s1, s2, s3)
}

// Concatenate four strings without variadic cat overhead in Stage-0.
func xaCat4(s1 string, s2 string, s3 string, s4 string) string {
	return alCat(s1, alCat(s2, s3, s4))
}

// Concatenate five strings via nested fixed-arity cat calls for Stage-0 compatibility.
func xaCat5(s1 string, s2 string, s3 string, s4 string, s5 string) string {
	return alCat(s1, xaCat4(s2, s3, s4, s5))
}

// Pairwise-merge adjacent strings in one O(n) pass so tree-joining avoids quadratic copying.
func xaJoinPass(xs XaIrStrList, acc XaIrStrList) XaIrStrList {
	if (xs == nil) {
		return reverse(acc)
	} else if (alTail(xs) == nil) {
		return reverse(alCons(alHead(xs), acc))
	} else {
		merged := alCat(alHead(xs), nth(1, xs))
		return xaJoinPass(alTail(alTail(xs)), alCons(merged, acc))
	}
}

// Concatenate a list of string chunks in O(n log n) via repeated pairwise merges.
func xaJoinChunks(xs XaIrStrList) string {
	if (xs == nil) {
		return ""
	} else if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xaJoinChunks(xaJoinPass(xs, nil))
	}
}

// Reverse an accumulated string-chunk list and join it via balanced pairwise concatenation.
func xaJoinRev(revxs XaIrStrList) string {
	return xaJoinChunks(reverse(revxs))
}

// Prepend two cells at a time so the native compiler can combine their allocation checks.
// local
func xaRevPrependPairs(xs any, acc any) any {
	if pairp(xs) {
		rest := alTail(xs)
		if pairp(rest) {
			return xaRevPrependPairs(alTail(rest), alCons(alHead(rest), alCons(alHead(xs), acc)))
		} else if (rest == nil) {
			return alCons(alHead(xs), acc)
		} else {
			panic("Expected a proper list")
		}
	} else if (xs == nil) {
		return acc
	} else {
		panic("Expected a proper list")
	}
}

// Reverse-prepend without copying the destination tail. An empty tail needs only the native reverse.
func xaRevPrepend(xs []any, acc any) any {
	if (acc == nil) {
		return reverse(xs)
	} else {
		return xaRevPrependPairs(xs, acc)
	}
}

// Append two lists, copying only the first rather than building and then copying its reversal.
func xaAppendFast(xs []any, ys []any) []any {
	return append(xs, ys)
}

// Count a proper compiler list using the native unrolled list traversal.
func xaListLen(xs []any) int64 {
	return alLen(xs)
}

// Abort compilation with an explicit diagnostic when an unknown x86-64 IR mnemonic is encountered.
func xaOpIdBad(op string) int64 {
	panic(alCat("Unknown IR opcode: ", op))
}

// Fail closed on an x86-64 MIR opcode that no sizer, encoder or GAS printer arm names (an unassigned id from 227 up, a
// negative id): their catch-all arms used to size it as 3 bytes, encode it as the 0xF7 unary `idiv` and print `imul`.
func xaX64MirUnknownErr(op any) any {
	panic(alCat("Unknown x86-64 MIR opcode: ", alStr(op)))
}

// Map 'a'-prefixed x86-64 IR mnemonics (add/and/adc/ascii/align/SSE add) to dense integer opcode IDs.
func xaOpIdA(op string) int64 {
	if alEqual(op, "add-ri") {
		return 11
	} else if alEqual(op, "add32-ri") {
		return 266
	} else if alEqual(op, "add-rr") {
		return 23
	} else if alEqual(op, "and-ri") {
		return 31
	} else if alEqual(op, "and-rr") {
		return 26
	} else if alEqual(op, "adc-rr") {
		return 29
	} else if alEqual(op, "ascii") {
		return 48
	} else if alEqual(op, "align8") {
		return 50
	} else if alEqual(op, "align16") {
		return 51
	} else if alEqual(op, "align32") {
		return 191
	} else if alEqual(op, "align64") {
		return 267
	} else if alEqual(op, "addsd-xx") {
		return 86
	} else if alEqual(op, "addpd-xx") {
		return 99
	} else if alEqual(op, "addss-xx") {
		return 118
	} else if alEqual(op, "addps-xx") {
		return 169
	} else {
		return xaOpIdBad(op)
	}
}

// Map 'c'-prefixed x86-64 IR mnemonics (cmp/call/cpuid/cqo/cmovcc/FP conversions) to opcode IDs.
func xaOpIdC(op string) int64 {
	if alEqual(op, "cmp-ri") {
		return 10
	} else if alEqual(op, "cmp-rr") {
		return 22
	} else if alEqual(op, "call") {
		return 9
	} else if alEqual(op, "call-r") {
		return 59
	} else if alEqual(op, "cpuid") {
		return 103
	} else if alEqual(op, "cqo") {
		return 52
	} else if alEqual(op, "cmovcc") {
		return 76
	} else if alEqual(op, "cvtsi2sd-xr") {
		return 92
	} else if alEqual(op, "cvttsd2si-rx") {
		return 93
	} else if alEqual(op, "cvtss2sd-xx") {
		return 116
	} else if alEqual(op, "cvtsd2ss-xx") {
		return 117
	} else if alEqual(op, "cmpps-xxi") {
		return 223
	} else {
		return xaOpIdBad(op)
	}
}

// Map the primary 'm'-prefixed x86-64 IR mov/movzx mnemonics to dense integer opcode IDs.
func xaOpIdM(op string) int64 {
	if alEqual(op, "mov-rr") {
		return 1
	} else if alEqual(op, "mov-rm") {
		return 2
	} else if alEqual(op, "mov-mr") {
		return 3
	} else if alEqual(op, "mov-ri") {
		return 4
	} else if alEqual(op, "mov-rrip") {
		return 16
	} else if alEqual(op, "mov-ripr") {
		return 17
	} else if alEqual(op, "mov-mr8") {
		return 39
	} else if alEqual(op, "movzx-rm8") {
		return 38
	} else if alEqual(op, "movzx-rx8") {
		return 40
	} else if alEqual(op, "mov-xr8") {
		return 41
	} else if alEqual(op, "mov-rx32") {
		return 42
	} else {
		return xaOpIdM2(op)
	}
}

// Map extended 'm'-prefixed IR mnemonics (indexed/32-bit/16-bit/TLS/SSE/mul) to opcode IDs.
func xaOpIdM2(op string) int64 {
	if alEqual(op, "mov-xr32") {
		return 43
	} else if alEqual(op, "mov-rx64") {
		return 44
	} else if alEqual(op, "mov-xr64") {
		return 45
	} else if alEqual(op, "mov-rr32") {
		return 56
	} else if alEqual(op, "mov-rgs") {
		return 70
	} else if alEqual(op, "mov-gsr") {
		return 71
	} else if alEqual(op, "mul-r") {
		return 63
	} else if alEqual(op, "movq-xr") {
		return 79
	} else if alEqual(op, "movq-rx") {
		return 80
	} else if alEqual(op, "movdqu-xm") {
		return 81
	} else if alEqual(op, "mulsd-xx") {
		return 88
	} else if alEqual(op, "minsd-xx") {
		return 184
	} else if alEqual(op, "maxsd-xx") {
		return 185
	} else if alEqual(op, "minps-xx") {
		return 200
	} else if alEqual(op, "minpd-xx") {
		return 201
	} else if alEqual(op, "maxps-xx") {
		return 202
	} else if alEqual(op, "maxpd-xx") {
		return 203
	} else if alEqual(op, "mulpd-xx") {
		return 100
	} else if alEqual(op, "movsd-xx") {
		return 94
	} else if alEqual(op, "movsd-xm") {
		return 95
	} else if alEqual(op, "movsd-mx") {
		return 96
	} else if alEqual(op, "movupd-xm") {
		return 97
	} else if alEqual(op, "movupd-mx") {
		return 98
	} else if alEqual(op, "movss-xm") {
		return 114
	} else if alEqual(op, "movss-mx") {
		return 115
	} else if alEqual(op, "mulss-xx") {
		return 119
	} else if alEqual(op, "mulps-xx") {
		return 170
	} else if alEqual(op, "movsxd-rx32") {
		return 120
	} else if alEqual(op, "mov-rm32") {
		return 135
	} else if alEqual(op, "movsxd-rm32") {
		return 261
	} else if alEqual(op, "bt-rr") {
		return 263
	} else if alEqual(op, "mov-mr32") {
		return 136
	} else if alEqual(op, "movzx-rb") {
		return 141
	} else if alEqual(op, "mov-mi64") {
		return 142
	} else if alEqual(op, "movsx-rm16") {
		return 143
	} else if alEqual(op, "movzx-rm16") {
		return 245
	} else if alEqual(op, "movzx-rx16") {
		return 246
	} else if alEqual(op, "mov-rx32-1") {
		return 247
	} else if alEqual(op, "mov-xr32-1") {
		return 248
	} else if alEqual(op, "mov-mr16") {
		return 144
	} else if alEqual(op, "movsx-rr") {
		return 145
	} else if alEqual(op, "mov-gsi64") {
		return 150
	} else if alEqual(op, "movdqu-mx") {
		return 151
	} else if alEqual(op, "movdqa-xx") {
		return 152
	} else if alEqual(op, "movdqu-xrip") {
		return 180
	} else {
		return xaOpIdBad(op)
	}
}

// Map 'p'-prefixed IR mnemonics (push/pop/popcnt/pause/SSE/SSSE3 packed ops) to dense opcode IDs.
func xaOpIdP(op string) int64 {
	if alEqual(op, "push") {
		return 18
	} else if alEqual(op, "pop") {
		return 19
	} else if alEqual(op, "push-i") {
		return 20
	} else if alEqual(op, "popcnt-rr") {
		return 69
	} else if alEqual(op, "pause") {
		return 75
	} else if alEqual(op, "pcmpeqb-xx") {
		return 82
	} else if alEqual(op, "por-xx") {
		return 83
	} else if alEqual(op, "pmovmskb-rx") {
		return 84
	} else if alEqual(op, "punpcklqdq-xx") {
		return 85
	} else if alEqual(op, "punpckhqdq-xx") {
		return 153
	} else if alEqual(op, "paddd-xx") {
		return 154
	} else if alEqual(op, "paddb-xx") {
		return 179
	} else if alEqual(op, "pcmpgtb-xx") {
		return 181
	} else if alEqual(op, "paddq-xx") {
		return 192
	} else if alEqual(op, "psubq-xx") {
		return 193
	} else if alEqual(op, "pand-xx") {
		return 195
	} else if alEqual(op, "psubd-xx") {
		return 199
	} else if alEqual(op, "pcmpgtd-xx") {
		return 204
	} else if alEqual(op, "pmuludq-xx") {
		return 205
	} else if alEqual(op, "punpckldq-xx") {
		return 206
	} else if alEqual(op, "pshufd-xxi") {
		return 155
	} else if alEqual(op, "pshufb-xx") {
		return 156
	} else if alEqual(op, "palignr-xxi") {
		return 157
	} else if alEqual(op, "pxor-xx") {
		return 168
	} else if alEqual(op, "pmaddwd-xx") {
		return 217
	} else if alEqual(op, "punpcklbw-xx") {
		return 218
	} else if alEqual(op, "punpckhbw-xx") {
		return 219
	} else if alEqual(op, "psraw-xi") {
		return 220
	} else if alEqual(op, "packssdw-xx") {
		return 222
	} else if alEqual(op, "pandn-xx") {
		return 224
	} else {
		return xaOpIdBad(op)
	}
}

// Map 's'-prefixed IR mnemonics (sub/sbb/shifts/syscall/SSE scalar/setcc/SHA-NI) to opcode IDs.
func xaOpIdS(op string) int64 {
	if alEqual(op, "sub-ri") {
		return 12
	} else if alEqual(op, "sub-rr") {
		return 24
	} else if alEqual(op, "sbb-rr") {
		return 30
	} else if alEqual(op, "shl-ri") {
		return 34
	} else if alEqual(op, "shr-ri") {
		return 35
	} else if alEqual(op, "sar-ri") {
		return 36
	} else if alEqual(op, "syscall") {
		return 53
	} else if alEqual(op, "shl-rcl") {
		return 57
	} else if alEqual(op, "shr-rcl") {
		return 58
	} else if alEqual(op, "sar-rcl") {
		return 67
	} else if alEqual(op, "subsd-xx") {
		return 87
	} else if alEqual(op, "subpd-xx") {
		return 194
	} else if alEqual(op, "subps-xx") {
		return 198
	} else if alEqual(op, "sqrtsd-xx") {
		return 90
	} else if alEqual(op, "sqrtpd-xx") {
		return 209
	} else if alEqual(op, "setcc") {
		return 140
	} else if alEqual(op, "sha256rnds2-xx") {
		return 158
	} else if alEqual(op, "sha256msg1-xx") {
		return 159
	} else if alEqual(op, "sha256msg2-xx") {
		return 160
	} else if alEqual(op, "sha1rnds4-xxi") {
		return 239
	} else if alEqual(op, "sha1nexte-xx") {
		return 240
	} else if alEqual(op, "sha1msg1-xx") {
		return 241
	} else if alEqual(op, "sha1msg2-xx") {
		return 242
	} else if alEqual(op, "shufps-xxi") {
		return 221
	} else {
		return xaOpIdBad(op)
	}
}

// Map primary AVX/AVX2/FMA 'v'-prefixed f64 and vzeroupper IR mnemonics to opcode IDs.
func xaOpIdV(op string) int64 {
	if alEqual(op, "vzeroupper") {
		return 105
	} else if alEqual(op, "vmovupd-ym") {
		return 106
	} else if alEqual(op, "vmovupd-my") {
		return 107
	} else if alEqual(op, "vaddpd-yyy") {
		return 108
	} else if alEqual(op, "vmulpd-yyy") {
		return 109
	} else if alEqual(op, "vfmadd231pd-yyy") {
		return 110
	} else if alEqual(op, "vfmadd231sd-xxx") {
		return 161
	} else if alEqual(op, "vbroadcastsd-ym") {
		return 111
	} else if alEqual(op, "vextractf128-xyi") {
		return 112
	} else if alEqual(op, "vpxor-yyy") {
		return 113
	} else if alEqual(op, "vsubpd-yyy") {
		return 212
	} else if alEqual(op, "vdivpd-yyy") {
		return 213
	} else if alEqual(op, "vsqrtpd-yy") {
		return 214
	} else if alEqual(op, "vfnmadd231sd-xxx") {
		return 215
	} else if alEqual(op, "vfnmadd231ss-xxx") {
		return 216
	} else if alEqual(op, "vcvtph2ps-xx") {
		return 225
	} else if alEqual(op, "vcvtps2ph-xxi") {
		return 226
	} else {
		return xaOpIdV2(op)
	}
}

// Map secondary AVX/AVX2/FMA 'v'-prefixed f32 and packed-integer IR mnemonics to opcode IDs.
func xaOpIdV2(op string) int64 {
	if alEqual(op, "vmovups-ym") {
		return 121
	} else if alEqual(op, "vmovups-my") {
		return 122
	} else if alEqual(op, "vaddps-yyy") {
		return 123
	} else if alEqual(op, "vmulps-yyy") {
		return 124
	} else if alEqual(op, "vfmadd231ps-yyy") {
		return 125
	} else if alEqual(op, "vfmadd231ss-xxx") {
		return 162
	} else if alEqual(op, "vbroadcastss-ym") {
		return 126
	} else if alEqual(op, "vmovdqu-ym") {
		return 127
	} else if alEqual(op, "vmovdqu-my") {
		return 128
	} else if alEqual(op, "vpaddd-yyy") {
		return 129
	} else if alEqual(op, "vpmulld-yyy") {
		return 130
	} else if alEqual(op, "vpcmpeqb-yyy") {
		return 131
	} else if alEqual(op, "vpmovmskb-ry") {
		return 132
	} else if alEqual(op, "vpbroadcastb-yx") {
		return 133
	} else if alEqual(op, "vcvtps2pd-ym") {
		return 134
	} else if alEqual(op, "vmovapd-yy") {
		return 164
	} else if alEqual(op, "vbroadcastsd-yx") {
		return 165
	} else if alEqual(op, "vbroadcastss-yx") {
		return 166
	} else if alEqual(op, "vcvtps2pd-yx") {
		return 167
	} else if alEqual(op, "vpmovsxdq-ym") {
		return 171
	} else if alEqual(op, "vpaddq-yyy") {
		return 172
	} else if alEqual(op, "vpmovsxdq-yx") {
		return 173
	} else if alEqual(op, "vpor-yyy") {
		return 174
	} else if alEqual(op, "vfmadd213pd-yyy") {
		return 175
	} else if alEqual(op, "vfmadd213ps-yyy") {
		return 176
	} else if alEqual(op, "vpsubq-yyy") {
		return 249
	} else if alEqual(op, "vpand-yyy") {
		return 250
	} else if alEqual(op, "vpmuludq-yyy") {
		return 251
	} else if alEqual(op, "vpunpcklqdq-yyy") {
		return 252
	} else if alEqual(op, "vpsrlq-yyi") {
		return 253
	} else if alEqual(op, "vpsllq-yyi") {
		return 254
	} else if alEqual(op, "vpshufd-yyi") {
		return 255
	} else if alEqual(op, "vpbroadcastq-yx") {
		return 256
	} else if alEqual(op, "vinserti128-yyxi") {
		return 257
	} else if alEqual(op, "vextracti128-xyi") {
		return 258
	} else if alEqual(op, "vmovq-xr") {
		return 259
	} else if alEqual(op, "vmovq-rx") {
		return 260
	} else if alEqual(op, "vpmullq-yyy") {
		return 264
	} else if alEqual(op, "vprolq-yyi") {
		return 265
	} else if alEqual(op, "vpcmpgtb-yyy") {
		return 268
	} else if alEqual(op, "vpcmpgtd-yyy") {
		return 269
	} else if alEqual(op, "vcmppd-yyyi") {
		return 270
	} else if alEqual(op, "vmovmskps-ry") {
		return 271
	} else if alEqual(op, "vmovmskpd-ry") {
		return 272
	} else {
		return xaOpIdBad(op)
	}
}

// Dispatch an IR mnemonic string (or passthrough integer ID) by first byte to its numeric opcode.
func xaOpId(op any) int64 {
	if numberp(op) {
		return op
	} else if (alLen(op) == 0) {
		panic("Empty IR opcode")
	} else {
		__xar_case_k := alAt(op, 0)
		switch __xar_case_k {
		case 97:
			return xaOpIdA(op)
		case 98:
			if alEqual(op, "bsf-rr") {
				return 78
			} else if alEqual(op, "bsr-rr") {
				return 139
			} else if alEqual(op, "bswap32") {
				return 138
			} else if alEqual(op, "bswap64") {
				return 207
			} else {
				return xaOpIdBad(op)
			}
		case 99:
			return xaOpIdC(op)
		case 100:
			if alEqual(op, "div-r") {
				return 65
			} else if alEqual(op, "div-r32") {
				return 238
			} else if alEqual(op, "divsd-xx") {
				return 89
			} else if alEqual(op, "divpd-xx") {
				return 208
			} else {
				return xaOpIdBad(op)
			}
		case 102:
			if alEqual(op, "fence") {
				return 186
			} else {
				return xaOpIdBad(op)
			}
		case 104:
			if alEqual(op, "hlt") {
				return 237
			} else {
				return xaOpIdBad(op)
			}
		case 105:
			if alEqual(op, "imul-rr") {
				return 37
			} else if alEqual(op, "imul-r") {
				return 64
			} else if alEqual(op, "idiv-r") {
				return 66
			} else if alEqual(op, "imul-rri") {
				return 77
			} else if alEqual(op, "in-al-dx") {
				return 227
			} else if alEqual(op, "in-ax-dx") {
				return 228
			} else if alEqual(op, "in-eax-dx") {
				return 229
			} else {
				return xaOpIdBad(op)
			}
		case 106:
			if alEqual(op, "jcc") {
				return 5
			} else if alEqual(op, "jcc-s") {
				return 6
			} else if alEqual(op, "jmp") {
				return 7
			} else if alEqual(op, "jmp-s") {
				return 8
			} else if alEqual(op, "jmp-r") {
				return 60
			} else {
				return xaOpIdBad(op)
			}
		case 108:
			if alEqual(op, "label") {
				return 0
			} else if alEqual(op, "lea-rm") {
				return 14
			} else if alEqual(op, "lea-rip") {
				return 15
			} else if alEqual(op, "lea-sib") {
				return 148
			} else if alEqual(op, "lock-xadd-mr") {
				return 72
			} else if alEqual(op, "lock-xchg-mr") {
				return 73
			} else if alEqual(op, "lock-cmpxchg-mr") {
				return 74
			} else {
				return xaOpIdBad(op)
			}
		case 109:
			return xaOpIdM(op)
		case 110:
			if alEqual(op, "neg-r") {
				return 61
			} else if alEqual(op, "not-r") {
				return 62
			} else {
				return xaOpIdBad(op)
			}
		case 111:
			if alEqual(op, "or-rr") {
				return 25
			} else if alEqual(op, "or-ri") {
				return 32
			} else if alEqual(op, "out-dx-al") {
				return 230
			} else if alEqual(op, "out-dx-ax") {
				return 231
			} else if alEqual(op, "out-dx-eax") {
				return 232
			} else {
				return xaOpIdBad(op)
			}
		case 112:
			return xaOpIdP(op)
		case 113:
			if alEqual(op, "quad-data") {
				return 46
			} else if alEqual(op, "quad-label") {
				return 47
			} else {
				return xaOpIdBad(op)
			}
		case 114:
			if alEqual(op, "ret") {
				return 21
			} else if alEqual(op, "rep-movsb") {
				return 54
			} else if alEqual(op, "rep-movsq") {
				return 55
			} else if alEqual(op, "rep-stosb") {
				return 243
			} else if alEqual(op, "rep-stosq") {
				return 244
			} else if alEqual(op, "rdtsc") {
				return 68
			} else if alEqual(op, "ror-ri32") {
				return 137
			} else if alEqual(op, "ror-ri64") {
				return 183
			} else if alEqual(op, "rdgsbase") {
				return 177
			} else if alEqual(op, "rdmsr") {
				return 233
			} else if alEqual(op, "rdrand-r") {
				return 235
			} else if alEqual(op, "rdseed-r") {
				return 236
			} else if alEqual(op, "roundsd-xxi") {
				return 262
			} else {
				return xaOpIdBad(op)
			}
		case 115:
			return xaOpIdS(op)
		case 116:
			if alEqual(op, "test-ri") {
				return 13
			} else if alEqual(op, "test-rr") {
				return 28
			} else {
				return xaOpIdBad(op)
			}
		case 117:
			if alEqual(op, "ucomisd-xx") {
				return 91
			} else if alEqual(op, "unpcklpd-xx") {
				return 101
			} else if alEqual(op, "unpckhpd-xx") {
				return 102
			} else {
				return xaOpIdBad(op)
			}
		case 118:
			return xaOpIdV(op)
		case 119:
			if alEqual(op, "wrgsbase") {
				return 178
			} else if alEqual(op, "wrmsr") {
				return 234
			} else {
				return xaOpIdBad(op)
			}
		case 120:
			if alEqual(op, "xor-rr") {
				return 27
			} else if alEqual(op, "xor-rr32") {
				return 163
			} else if alEqual(op, "xor-ri") {
				return 33
			} else if alEqual(op, "xgetbv") {
				return 104
			} else {
				return xaOpIdBad(op)
			}
		case 122:
			if alEqual(op, "zero-bytes") {
				return 49
			} else {
				return xaOpIdBad(op)
			}
		default:
			return xaOpIdBad(op)
		}
	}
}

// Tail-recursively convert any string-head IR instructions into dense numeric-opcode form.
func xaNormInstsLoop(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if numberp(op) {
			return xaNormInstsLoop(alTail(xs), alCons(ins, acc))
		} else {
			nins := alCons(xaOpId(op), alTail(ins))
			return xaNormInstsLoop(alTail(xs), alCons(nins, acc))
		}
	}
}

// Fast-path scan checking whether an instruction list still contains string mnemonics needing normalization.
func xaHasStrOpP(xs any) any {
	if (xs == nil) {
		return nil
	} else if (numberp(alHead(alHead(xs))) == nil) {
		return true
	} else {
		return xaHasStrOpP(alTail(xs))
	}
}

// Normalize an IR stream to numeric opcodes only if any string mnemonics are present.
func xaNormInsts(xs any) any {
	if (xaHasStrOpP(xs) == nil) {
		return xs
	} else {
		return xaNormInstsLoop(xs, nil)
	}
}

// Prepend a zero-operand x86-64 IR instruction onto a reverse instruction accumulator.
func xaOp0(op any, acc any) any {
	return alCons([]any{xaOpId(op)}, acc)
}

// Prepend a one-operand x86-64 IR instruction onto a reverse instruction accumulator.
func xaOp1(op any, x any, acc any) any {
	return alCons([]any{xaOpId(op), x}, acc)
}

// Prepend a two-operand x86-64 IR instruction onto a reverse instruction accumulator.
func xaOp2(op any, x any, y any, acc any) any {
	return alCons([]any{xaOpId(op), x, y}, acc)
}

// Prepend a three-operand x86-64 IR instruction onto a reverse instruction accumulator.
func xaOp3(op any, x any, y any, z any, acc any) any {
	return alCons([]any{xaOpId(op), x, y, z}, acc)
}

// Detect symbols with the 'xa-' prefix so xa-asm/xa-emit pass helper calls through unchanged.
func xaAsmIsXaSymP(s any) any {
	if (symbolp(s) == nil) {
		return nil
	} else {
		st := stringDowncase(alStr(s))
		return ((alLen(st) >= 3) && alEqual(alSub(st, 0, 3), "xa-"))
	}
}

// Reject nested xa-asm/xa-emit/xa-cmod-upd/xa-fnctx-upd macros inside instruction pipelines.
func xaAsmForbidNestedP(s any) any {
	if (symbolp(s) == nil) {
		return nil
	} else {
		st := stringDowncase(alStr(s))
		return (alEqual(st, "xa-asm") ||
			alEqual(st, "xa-emit") ||
			alEqual(st, "xa-cmod-upd") ||
			alEqual(st, "xa-fnctx-upd"))
	}
}

// Verify an S-expression operand list is nil-terminated before macro-expanding IR steps.
func xaAsmProperListP(xs any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		return xaAsmProperListP(alTail(xs))
	} else {
		return nil
	}
}

// Lower one xa-asm step into a threaded xa-op0..3 call or pass through a valid xa-* helper.
func xaAsmStep(op any) any {
	if (symbolp(op) && (!(op == nil)) && (!(alEq(op, true)))) {
		if alTruthy(xaAsmForbidNestedP(op)) {
			panic(alCat("xa-asm: nested macro step not allowed: ", alStr(op)))
		} else {
			return op
		}
	} else if (pairp(op) && alTruthy(xaAsmIsXaSymP(alHead(op)))) {
		if alTruthy(xaAsmForbidNestedP(alHead(op))) {
			panic(alCat("xa-asm: nested macro step not allowed: ", alStr(alHead(op))))
		} else {
			return op
		}
	} else if (pairp(op) && symbolp(alHead(op)) && alTruthy(xaAsmProperListP(alTail(op)))) {
		mn := stringDowncase(alStr(alHead(op)))
		id := xaOpId(mn)
		args := alTail(op)
		n := xaListLen(args)
		if alEqual(n, 0) {
			return []any{alSym("xa-op0"), id}
		} else if alEqual(n, 1) {
			return []any{alSym("xa-op1"), id, nth(0, args)}
		} else if alEqual(n, 2) {
			return []any{alSym("xa-op2"), id, nth(0, args), nth(1, args)}
		} else if alEqual(n, 3) {
			return []any{alSym("xa-op3"), id, nth(0, args), nth(1, args), nth(2, args)}
		} else {
			panic(alCat("xa-asm: invalid operand count for ", mn))
		}
	} else {
		panic("xa-asm: invalid instruction form")
	}
}

// Tail-recursively expand every step in an xa-asm body into a list of ->> pipeline forms.
func xaAsmStepsLoop(ops any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		return xaAsmStepsLoop(alTail(ops), alCons(xaAsmStep(alHead(ops)), acc))
	}
}

// Compile-time macro threading x86-64 IR instructions onto a reverse accumulator via ->>.
// macro
func xaAsm(acc any, ops ...any) any {
	return alCons(alSym("->>"), alCons(acc, xaAsmStepsLoop(ops, nil)))
}

// Lower one xa-emit step into an xa-cmod-emit call or pass through a valid xa-* module helper.
func xaEmitStep(op any) any {
	if (symbolp(op) && (!(op == nil)) && (!(alEq(op, true)))) {
		if alTruthy(xaAsmForbidNestedP(op)) {
			panic(alCat("xa-emit: nested macro step not allowed: ", alStr(op)))
		} else {
			return op
		}
	} else if (pairp(op) && alTruthy(xaAsmIsXaSymP(alHead(op)))) {
		if alTruthy(xaAsmForbidNestedP(alHead(op))) {
			panic(alCat("xa-emit: nested macro step not allowed: ", alStr(alHead(op))))
		} else {
			return op
		}
	} else if (pairp(op) && symbolp(alHead(op)) && alTruthy(xaAsmProperListP(alTail(op)))) {
		mn := stringDowncase(alStr(alHead(op)))
		id := xaOpId(mn)
		args := alTail(op)
		n := xaListLen(args)
		if (n > 4) {
			panic(alCat("xa-emit: invalid operand count for ", mn))
		} else {
			return []any{alSym("xa-cmod-emit"), alCons(alSym("list"), alCons(id, args))}
		}
	} else {
		panic("xa-emit: invalid instruction form")
	}
}

// Tail-recursively expand every step in an xa-emit body into a list of ->> pipeline forms.
func xaEmitStepsLoop(ops any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		return xaEmitStepsLoop(alTail(ops), alCons(xaEmitStep(alHead(ops)), acc))
	}
}

// Compile-time macro threading x86-64 IR instructions directly onto a compiler module state via ->>.
// macro
func xaEmit(mod any, ops ...any) any {
	return alCons(alSym("->>"), alCons(mod, xaEmitStepsLoop(ops, nil)))
}

// Linear membership test over small keyword, register, and label lists.
func xaSysMemq[A any](x A, xs []A) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), x) {
		return true
	} else {
		return xaSysMemq(x, alTail(xs))
	}
}

// Emit cnt pushes of rax (= tag 7 nil) to zero-initialize large GC root frames.
func xaRtProLoop(cnt any, acc any) any {
	if (cnt <= 0) {
		return acc
	} else {
		buf := xaAsm(acc, push(0))
		return xaRtProLoop((cnt - 1), buf)
	}
}

// Emit cnt compact push-imm 7 instructions to initialize small GC root slots to nil.
func xaRtProPush7Loop(cnt any, acc any) any {
	if (cnt <= 0) {
		return acc
	} else {
		buf := xaAsm(acc, pushI(7))
		return xaRtProPush7Loop((cnt - 1), buf)
	}
}

// Initialize extra GC-traced stack frame slots with tagged nil (7) using inline pushes or rax.
func xaRtProSlots(extra any, acc any) any {
	if (extra <= 0) {
		return acc
	} else if (extra <= 4) {
		return xaRtProPush7Loop(extra, acc)
	} else {
		buf := xaAsm(acc, movRi(0, 7))
		return xaRtProLoop(extra, buf)
	}
}

// Emit the standard Alien runtime GC-scannable frame prologue: push rbp, nslots tag, rbx/r14/r15, nil slots, and raw scratch.
// A frame needing more GC slots than the walkers scan fails the compile (`xa-frame-slots-check`).
func xaRtProWith(nslots any, rawb any, acc any) any {
	_n := xaFrameSlotsCheck(nslots)
	buf := xaAsm(acc, push(5))
	buf_2 := xaAsm(buf, movRr(5, 4))
	buf_3 := xaAsm(buf_2, pushI(nslots))
	buf_4 := xaAsm(buf_3, push(3))
	buf_5 := xaAsm(buf_4, push(14))
	buf_6 := xaAsm(buf_5, push(15))
	extra := (nslots - 3)
	buf_7 := xaRtProSlots(extra, buf_6)
	if (rawb > 0) {
		return xaAsm(buf_7, subRi(4, rawb))
	} else {
		return buf_7
	}
}

// Emit the standard Alien runtime frame epilogue restoring r15/r14/rbx/rsp/rbp and returning.
func xaRtEpiOnto(acc any) any {
	return xaAsm(acc, movRm(15, 5, -32), movRm(14, 5, -24), movRm(3, 5, -16), movRr(4, 5), pop(5), ret())
}

// Emit a NUL-terminated 8-byte-aligned C string literal into .data under label lbl (shared by the
// portable-runtime and AIR XAO data emitters).
func xaRtDataCstr(lbl any, text any, acc any) any {
	return xaAsm(acc, label(lbl), ascii(text), zeroBytes(1), align8())
}

// Emit a byte-addressed C string without padding; callers must align any following tagged objects.
func xaRtDataPackedCstr(lbl any, text any, acc any) any {
	return xaAsm(acc, label(lbl), ascii(text), zeroBytes(1))
}

// Emit a labeled 64-bit integer scalar word into .data.
func xaRtDataQ(lbl any, val any, acc any) any {
	buf := xaAsm(acc, label(lbl))
	return xaAsm(buf, quadData(val))
}

// Convert a 0-based local frame slot index to its negative rbp byte offset below the saved prologue registers
// (shared by the buffer-based init/quote emitters).
func xaSlotOff(slot int64) int64 {
	s8 := (slot * 8)
	return (-40 - s8)
}

// Largest GC slot count a counted frame may declare in its `[fp-8]` header: the runtime GC stack walkers scan a frame
// only while that header is below 65536, so the slots of a larger frame would never be traced or updated.
func xaFrameMaxSlots() int64 {
	return 65535
}

// Return `nslots` when a counted frame of that many GC slots stays within `xa-frame-max-slots`; otherwise fail the
// compile, since the GC would silently skip the whole frame and leave its objects stale after the first collection.
func xaFrameSlotsCheck(nslots int64) int64 {
	if (nslots > xaFrameMaxSlots()) {
		panic(alCat("Frame error: a counted GC frame needs ", alCat(alStr(nslots), " slots, above the 65535 the GC stack walkers scan (nest quoted literals less deeply or split the function)")))
	} else {
		return nslots
	}
}

// Highest init-frame GC slot a quoted `#(...)` literal may stage its elements in for one `rt_b_vec` call (16 KiB of
// slots, half the 4096-slot sandbox frame cap). A literal whose `n` staging slots would end past it is built in place in
// a heap vector instead (one slot), which keeps every startup init frame small and far below `xa-frame-max-slots`
// however wide its quoted vectors are.
func xaInitQvecSlotBudget() int64 {
	return 2048
}

// True when a quoted vector literal of `n` elements whose staging slots start at init-frame slot `slot` evaluates its
// elements into consecutive GC slots for `rt_b_vec`; nil selects the in-place build (`rt_w2p_alloc_vec_nil`, then one
// `rt_rem_slot` barrier store per element). Every x86-64 and AArch64 quote emitter and slot counter uses this test.
func xaInitQvecStagedP(slot int64, n int64) bool {
	return (alWrap((slot + n)) <= xaInitQvecSlotBudget())
}

// Emits one static 40-byte first-class builtin closure descriptor (header 10272, entry label, arity, nenv=0, self=nil),
// self-aligned to 8 bytes: its tagged value is address + 4, so an odd start after an unaligned record reads as tag 5.
func xaRtDataBclo(clbl any, flbl any, arity any, acc any) any {
	return xaAsm(
		acc,
		align8(),
		label(clbl),
		quadData(10272),
		quadLabel(flbl),
		quadData(arity),
		quadData(0),
		quadData(7),
	)
}

// Pack an even-length list of 32-bit unsigned constants into little-endian 64-bit .data quad words.
func xaRtActEmitU32sOnto(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		w0 := alHead(xs)
		w1 := nth(1, xs)
		q := ((w1 * 4294967296) + w0)
		return xaRtActEmitU32sOnto(alTail(alTail(xs)), xaAsm(acc, quadData(q)))
	}
}

// Return the 64 FIPS 180-4 SHA-256 round constants K[0..63].
func xaRtActShaKList() any {
	return []any{
		1116352408,
		1899447441,
		3049323471,
		3921009573,
		961987163,
		1508970993,
		2453635748,
		2870763221,
		3624381080,
		310598401,
		607225278,
		1426881987,
		1925078388,
		2162078206,
		2614888103,
		3248222580,
		3835390401,
		4022224774,
		264347078,
		604807628,
		770255983,
		1249150122,
		1555081692,
		1996064986,
		2554220882,
		2821834349,
		2952996808,
		3210313671,
		3336571891,
		3584528711,
		113926993,
		338241895,
		666307205,
		773529912,
		1294757372,
		1396182291,
		1695183700,
		1986661051,
		2177026350,
		2456956037,
		2730485921,
		2820302411,
		3259730800,
		3345764771,
		3516065817,
		3600352804,
		4094571909,
		275423344,
		430227734,
		506948616,
		659060556,
		883997877,
		958139571,
		1322822218,
		1537002063,
		1747873779,
		1955562222,
		2024104815,
		2227730452,
		2361852424,
		2428436474,
		2756734187,
		3204031479,
		3329325298,
	}
}

// Emit one 4-round Intel SHA-NI group g (0..15) with interleaved message schedule expansion.
// Expects rsi=block64, r8=&K32[0], xmm1=STATE0[A,B,E,F], xmm2=STATE1[C,D,G,H], xmm8=SHUF_MASK,
// xmm3..xmm6 preloaded & byte-swapped with W[0..15], and xmm11..xmm14 preloaded with K[0..3].
// Places `pshufd xmm0, xmm0, 14` immediately after the first `sha256rnds2` to hide its latency behind msg2.
func xaRtActEmitShaniGroupOnto(g any, acc any) any {
	m0 := (3 + (g & 3))
	m1 := (3 + ((g + 1) & 3))
	m3 := (3 + ((g + 3) & 3))
	koff := (g * 16)
	a2 := func() any { if (g < 4) { return xaAsm(acc, movdqaXx(0, (11 + g)), padddXx(0, m0), sha256rnds2Xx(2, 1), pshufdXxi(0, 0, 14)) }; return xaAsm(acc, movdquXm(0, 8, koff), padddXx(0, m0), sha256rnds2Xx(2, 1), pshufdXxi(0, 0, 14)) }()
	a3 := func() any { if ((g >= 3) && (g <= 14)) { return xaAsm(a2, movdqaXx(7, m0), palignrXxi(7, m3, 4), padddXx(m1, 7), sha256msg2Xx(m1, m0)) }; return a2 }()
	a4 := func() any { if ((g >= 1) && (g <= 12)) { return xaAsm(a3, sha256msg1Xx(m3, m0)) }; return a3 }()
	return xaAsm(a4, sha256rnds2Xx(1, 2))
}

// Tail-recursively emit all 16 4-round SHA-NI groups (rounds 0..63).
func xaRtActEmitShaniGroupsLoop(g any, acc any) any {
	if (g >= 16) {
		return acc
	} else {
		return xaRtActEmitShaniGroupsLoop((g + 1), xaRtActEmitShaniGroupOnto(g, acc))
	}
}

// Emit the shared 64-round SHA-NI block compression core: preloads all 4 message words W[0..15] up front,
// saves initial STATE0/STATE1 in xmm9/xmm10, runs 16 4-round groups using preloaded K[0..3] in xmm11..xmm14,
// and accumulates back into xmm1/xmm2. Preserves GPRs, xmm8, and xmm11..xmm14; clobbers xmm0, xmm3..7, xmm9..10.
func xaRtActEmitShani64roundsOnto(acc any) any {
	__th_1 := xaAsm(
		acc,
		movdquXm(3, 6, 0),
		movdquXm(4, 6, 16),
		movdquXm(5, 6, 32),
		movdquXm(6, 6, 48),
		pshufbXx(3, 8),
		pshufbXx(4, 8),
		pshufbXx(5, 8),
		pshufbXx(6, 8),
		movdqaXx(9, 1),
		movdqaXx(10, 2),
	)
	__th_2 := xaRtActEmitShaniGroupsLoop(0, __th_1)
	__th_3 := xaOp2("paddd-xx", 1, 9, __th_2)
	return xaOp2("paddd-xx", 2, 10, __th_3)
}

// Return the 6-byte encoding of SSE4.2 `crc32 rax, qword ptr [rsi]` (F2 48 0F 38 F1 06).
func xaRtCrc32cQBytes() any {
	return bytesConcat([]any{bytesByte(242), bytesByte(72), bytesByte(15), bytesByte(56), bytesByte(241), bytesByte(6)})
}

// Return the 5-byte encoding of SSE4.2 `crc32 eax, byte ptr [rsi]` (F2 0F 38 F0 06).
func xaRtCrc32cBBytes() any {
	return bytesConcat([]any{bytesByte(242), bytesByte(15), bytesByte(56), bytesByte(240), bytesByte(6)})
}

// Emit the x86-64 SSE4.2 (+ optional PCLMULQDQ / AVX2+VPCLMULQDQ) CRC32C leaf `rt_crc32c_hw(rdi=seed_u32, rsi=ptr, rdx=len) -> rax=crc_u32`.
// Frameless SysV nogc leaf; callers gate on `(rt_has_sse42 & 1) != 0` (`1`=SSE4.2, `3`=SSE4.2+PCLMUL, `7`=+VPCLMUL, `2`=SW).
// Negative len runs `m4b_detect_sse42` and returns the flag stored.
func xaRtCrc32cHwOnto(acc any) any {
	a0 := xaAsm(
		acc,
		label("rt_crc32c_hw"),
		cmpRi(2, 0),
		jcc("l", ".Lrt_crc32c_hw_probe"),
		movRr32(0, 7),
		notR(0),
		movRr32(0, 0),
	)
	a1 := xaRtCrc32cFastOnto(a0)
	return xaAsm(
		a1,
		label(".Lrt_crc32c_hw_1w"),
		cmpRi(2, 8),
		jcc("b", ".Lrt_crc32c_hw_tail"),
		label(".Lrt_crc32c_hw_q"),
		ascii(xaRtCrc32cQBytes()),
		addRi(6, 8),
		subRi(2, 8),
		cmpRi(2, 8),
		jcc("ae", ".Lrt_crc32c_hw_q"),
		label(".Lrt_crc32c_hw_tail"),
		cmpRi(2, 0),
		jcc("e", ".Lrt_crc32c_hw_done"),
		label(".Lrt_crc32c_hw_b"),
		ascii(xaRtCrc32cBBytes()),
		addRi(6, 1),
		subRi(2, 1),
		jcc("ne", ".Lrt_crc32c_hw_b"),
		label(".Lrt_crc32c_hw_done"),
		notR(0),
		movRr32(0, 0),
		ret(),
		label(".Lrt_crc32c_hw_probe"),
		call("m4b_detect_sse42"),
		movRrip(0, "rt_has_sse42"),
		ret(),
		xaRtCrc32cDetectOnto,
	)
}

// Emit `m4b_detect_sse42()`, called by `m4b_detect_cpu_features`: sets `rt_has_sse42` to 1 when CPUID.1:ECX bit 20
// (SSE4.2) is set and `ALIEN_NO_SSE42=1` is absent from the environment, else to 2 (portable CRC32C loop). Keeps rbx.
func xaRtCrc32cDetectOnto(acc any) any {
	return xaAsm(
		acc,
		label("m4b_detect_sse42"),
		push(3),
		movRi(0, 1),
		xorRr(1, 1),
		cpuid(),
		pop(3),
		movRi(0, 2),
		testRi(1, 1048576),
		jcc("e", ".Lrt_sse42_store"),
		movRrip(8, "rt_cli_envp"),
		cmpRi(8, 0),
		jcc("e", ".Lrt_sse42_set"),
		label(".Lrt_sse42_env_lp"),
		movRm(9, 8, 0),
		cmpRi(9, 0),
		jcc("e", ".Lrt_sse42_set"),
		addRi(8, 8),
		leaRip(10, ".Lrt_sse42_env_key"),
		movRi(11, 15),
		label(".Lrt_sse42_env_cmp"),
		cmpRi(11, 0),
		jcc("e", ".Lrt_sse42_env_hit"),
		movzxRm8(0, 9, 0),
		movzxRm8(2, 10, 0),
		cmpRr(0, 2),
		jcc("ne", ".Lrt_sse42_env_lp"),
		addRi(9, 1),
		addRi(10, 1),
		subRi(11, 1),
		jmp(".Lrt_sse42_env_cmp"),
		label(".Lrt_sse42_env_hit"),
		movzxRm8(0, 9, 0),
		cmpRi(0, 49),
		jcc("ne", ".Lrt_sse42_env_lp"),
		movzxRm8(0, 9, 1),
		cmpRi(0, 0),
		jcc("e", ".Lrt_sse42_no"),
		jmp(".Lrt_sse42_env_lp"),
		label(".Lrt_sse42_no"),
		movRi(0, 2),
		jmp(".Lrt_sse42_store"),
		label(".Lrt_sse42_set"),
		movRi(0, 1),
		testRi(1, 2),
		jcc("e", ".Lrt_sse42_store"),
		movRi(0, 3),
		movRr(10, 1),
		andRi(10, 402653184),
		cmpRi(10, 402653184),
		jcc("ne", ".Lrt_sse42_store"),
		movRrip(8, "rt_has_sse42"),
		testRi(8, 8),
		jcc("ne", ".Lrt_sse42_cap3_sticky"),
		movRrip(8, "rt_cli_envp"),
		cmpRi(8, 0),
		jcc("e", ".Lrt_sse42_vpchk"),
		label(".Lrt_sse42_noavx_lp"),
		movRm(9, 8, 0),
		cmpRi(9, 0),
		jcc("e", ".Lrt_sse42_vpchk"),
		addRi(8, 8),
		leaRip(10, ".Lrt_sse42_noavx_key"),
		movRi(11, 14),
		label(".Lrt_sse42_noavx_cmp"),
		cmpRi(11, 0),
		jcc("e", ".Lrt_sse42_noavx_hit"),
		movzxRm8(0, 9, 0),
		movzxRm8(2, 10, 0),
		cmpRr(0, 2),
		jcc("ne", ".Lrt_sse42_noavx_lp"),
		addRi(9, 1),
		addRi(10, 1),
		subRi(11, 1),
		jmp(".Lrt_sse42_noavx_cmp"),
		label(".Lrt_sse42_noavx_hit"),
		movzxRm8(0, 9, 0),
		cmpRi(0, 49),
		jcc("ne", ".Lrt_sse42_noavx_lp"),
		movzxRm8(0, 9, 1),
		cmpRi(0, 0),
		jcc("e", ".Lrt_sse42_cap3"),
		jmp(".Lrt_sse42_noavx_lp"),
		label(".Lrt_sse42_cap3"),
		movRi(0, 3),
		jmp(".Lrt_sse42_store"),
		label(".Lrt_sse42_vpchk"),
		push(3),
		movRi(0, 0),
		cpuid(),
		cmpRi(0, 7),
		jcc("b", ".Lrt_sse42_novp"),
		xorRr(1, 1),
		xgetbv(),
		andRi(0, 6),
		cmpRi(0, 6),
		jcc("ne", ".Lrt_sse42_novp"),
		movRi(0, 7),
		xorRr(1, 1),
		cpuid(),
		testRi(3, 32),
		jcc("e", ".Lrt_sse42_novp"),
		testRi(1, 1024),
		jcc("e", ".Lrt_sse42_novp"),
		pop(3),
		movRi(0, 7),
		jmp(".Lrt_sse42_store"),
		label(".Lrt_sse42_novp"),
		pop(3),
		movRi(0, 3),
		jmp(".Lrt_sse42_store"),
		label(".Lrt_sse42_cap3_sticky"),
		movRi(0, 11),
		label(".Lrt_sse42_store"),
		movRipr("rt_has_sse42", 0),
		ret(),
		label(".Lrt_sse42_env_key"),
		ascii("ALIEN_NO_SSE42="),
		label(".Lrt_sse42_noavx_key"),
		ascii("ALIEN_NO_AVX2="),
	)
}

// Emit `rt_x64_detect_avx2_fma()` and `rt_x64_detect_avx512vl_dq()`: probe CPUID + OSXSAVE + XGETBV(0) + F16C + AVX2
// and AVX-512F+DQ+VL for C-hosted `--out-obj`/`--lib`/ACR/Win64 binaries. Preserves rbx, rsi, rdi (SysV & Win64 safe).
func xaRtX64DetectAvx2Onto(acc any) any {
	return xaAsm(
		acc,
		label("rt_x64_detect_avx2_fma"),
		push(3),
		xorRr(0, 0),
		movRipr("rt_has_avx512vl_dq", 0),
		cpuid(),
		movRr(8, 0),
		cmpRi(8, 1),
		jcc("b", ".Lrt_det_avx2_done"),
		movRi(0, 1),
		cpuid(),
		movRr(9, 1),
		movRr(10, 9),
		andRi(10, 939524096),
		cmpRi(10, 939524096),
		jcc("ne", ".Lrt_det_chk_avx2"),
		xorRr(1, 1),
		xgetbv(),
		andRi(0, 6),
		cmpRi(0, 6),
		jcc("ne", ".Lrt_det_avx2_done"),
		movRi(0, 1),
		movRipr("rt_has_f16c", 0),
		label(".Lrt_det_chk_avx2"),
		cmpRi(8, 7),
		jcc("b", ".Lrt_det_avx2_done"),
		movRr(10, 9),
		andRi(10, 402657280),
		cmpRi(10, 402657280),
		jcc("ne", ".Lrt_det_avx2_done"),
		xorRr(1, 1),
		xgetbv(),
		andRi(0, 6),
		cmpRi(0, 6),
		jcc("ne", ".Lrt_det_avx2_done"),
		movRi(0, 7),
		xorRr(1, 1),
		cpuid(),
		testRi(3, 32),
		jcc("e", ".Lrt_det_avx2_done"),
		movRi(0, 1),
		movRipr("rt_has_avx2_fma", 0),
		label(".Lrt_det_avx2_done"),
		pop(3),
		ret(),
		label("rt_x64_detect_avx512vl_dq"),
		push(3),
		movRrip(0, "rt_has_avx2_fma"),
		cmpRi(0, 0),
		jcc("e", ".Lrt_det_a512_done"),
		movRi(0, 7),
		xorRr(1, 1),
		cpuid(),
		shrRi(3, 16),
		andRi(3, 32771),
		cmpRi(3, 32771),
		jcc("ne", ".Lrt_det_a512_done"),
		xorRr(1, 1),
		xgetbv(),
		andRi(0, 230),
		cmpRi(0, 230),
		jcc("ne", ".Lrt_det_a512_done"),
		movRi(0, 1),
		movRipr("rt_has_avx512vl_dq", 0),
		label(".Lrt_det_a512_done"),
		pop(3),
		ret(),
	)
}

// Compare two equal-length strings right-to-left so label suffixes (e.g. .L123) diverge immediately.
func xaStrCmpRev(s1 string, s2 string, idx int64) int64 {
	if (idx < 0) {
		return 0
	} else {
		c1 := alAt(s1, idx)
		c2 := alAt(s2, idx)
		if (c1 < c2) {
			return -1
		} else if (c1 > c2) {
			return 1
		} else {
			return xaStrCmpRev(s1, s2, alWrap((idx - 1)))
		}
	}
}

// Fast length-first, reverse-byte string comparator providing a total order for AVL symbol trees.
func xaStrCmp(s1 string, s2 string) int64 {
	if alEqual(s1, s2) {
		return 0
	} else {
		l1 := alLen(s1)
		l2 := alLen(s2)
		if (l1 < l2) {
			return -1
		} else if (l1 > l2) {
			return 1
		} else {
			return xaStrCmpRev(s1, s2, alWrap((l1 - 1)))
		}
	}
}

// Return the greater of two numbers (used for AVL subtree height maintenance).
func xaMax2(x any, y any) any {
	if (x > y) {
		return x
	} else {
		return y
	}
}

// Insert or update a key-value entry in an immutable Stage-0 AVL map.
func xaAvlPut(k any, v any, tr any) any {
	return alPut(func() any { if (tr == nil) { return map[any]any{} }; return tr }(), k, v)
}

// Look up a string key in an AVL tree, returning (t . val) if present or nil if absent.
func xaAvlGet(k any, tr any) any {
	if (tr == nil) {
		return nil
	} else {
		v := alGet(tr, k)
		if (v == nil) {
			if alHas(tr, k) {
				return alCons(true, nil)
			} else {
				return nil
			}
		} else {
			return alCons(true, v)
		}
	}
}

// Look up a key in a hash-map symbol table, returning (t . val) to disambiguate stored nil from absent.
func xaSbGet(s any, sb any) any {
	if (sb == nil) {
		return nil
	} else {
		v := alGet(sb, s)
		if (v == nil) {
			if alHas(sb, s) {
				return alCons(true, nil)
			} else {
				return nil
			}
		} else {
			return alCons(true, v)
		}
	}
}

// Insert or update a key in a hash-map symbol table, lazily allocating the map when nil.
func xaSbPut(s any, v any, sb any) any {
	return alPut(func() any { if (sb == nil) { return map[any]any{} }; return sb }(), s, v)
}

// Non-consing lookup: returns the stored value directly (nil if absent).
// ONLY use on maps whose stored values are never nil (else absent vs nil is ambiguous).
func xaSbGetVal(s any, sb any) any {
	if (sb == nil) {
		return nil
	} else {
		return alGet(sb, s)
	}
}

// Non-consing membership test.
func xaSbHasP(s any, sb any) any {
	if (sb == nil) {
		return nil
	} else {
		return alHas(sb, s)
	}
}

// Record a label's address/entry in the assembler label map, lazily creating the map if nil.
func xaLblPut(lbl any, v any, ltbl any) any {
	return alPut(func() any { if (ltbl == nil) { return map[any]any{} }; return ltbl }(), lbl, v)
}

// Map x86-64 GPR number 0..15 to its 64-bit Intel/GAS register name (rax..r15).
func xaRegName(r int64) string {
	__xar_case_k := r
	switch __xar_case_k {
	case 0:
		return "rax"
	case 1:
		return "rcx"
	case 2:
		return "rdx"
	case 3:
		return "rbx"
	case 4:
		return "rsp"
	case 5:
		return "rbp"
	case 6:
		return "rsi"
	case 7:
		return "rdi"
	case 8:
		return "r8"
	case 9:
		return "r9"
	case 10:
		return "r10"
	case 11:
		return "r11"
	case 12:
		return "r12"
	case 13:
		return "r13"
	case 14:
		return "r14"
	default:
		return "r15"
	}
}

// Map x86-64 GPR number 0..15 to its low 8-bit register name (al..r15b).
func xaReg8Name(r int64) string {
	__xar_case_k := r
	switch __xar_case_k {
	case 0:
		return "al"
	case 1:
		return "cl"
	case 2:
		return "dl"
	case 3:
		return "bl"
	case 4:
		return "spl"
	case 5:
		return "bpl"
	case 6:
		return "sil"
	case 7:
		return "dil"
	case 8:
		return "r8b"
	case 9:
		return "r9b"
	case 10:
		return "r10b"
	case 11:
		return "r11b"
	case 12:
		return "r12b"
	case 13:
		return "r13b"
	case 14:
		return "r14b"
	default:
		return "r15b"
	}
}

// Map x86-64 GPR number 0..15 to its 32-bit register name (eax..r15d).
func xaReg32Name(r int64) string {
	__xar_case_k := r
	switch __xar_case_k {
	case 0:
		return "eax"
	case 1:
		return "ecx"
	case 2:
		return "edx"
	case 3:
		return "ebx"
	case 4:
		return "esp"
	case 5:
		return "ebp"
	case 6:
		return "esi"
	case 7:
		return "edi"
	case 8:
		return "r8d"
	case 9:
		return "r9d"
	case 10:
		return "r10d"
	case 11:
		return "r11d"
	case 12:
		return "r12d"
	case 13:
		return "r13d"
	case 14:
		return "r14d"
	default:
		return "r15d"
	}
}

// Map x86-64 GPR number 0..15 to its 16-bit register name (ax..r15w).
func xaReg16Name(r int64) string {
	__xar_case_k := r
	switch __xar_case_k {
	case 0:
		return "ax"
	case 1:
		return "cx"
	case 2:
		return "dx"
	case 3:
		return "bx"
	case 4:
		return "sp"
	case 5:
		return "bp"
	case 6:
		return "si"
	case 7:
		return "di"
	case 8:
		return "r8w"
	case 9:
		return "r9w"
	case 10:
		return "r10w"
	case 11:
		return "r11w"
	case 12:
		return "r12w"
	case 13:
		return "r13w"
	case 14:
		return "r14w"
	default:
		return "r15w"
	}
}

// Format an XMM vector register index as its Intel/GAS name (xmm0..xmm15).
func xaXmmName(r int64) string {
	return alCat("xmm", alStr(r))
}

// Format a YMM AVX register index as its Intel/GAS name (ymm0..ymm15).
func xaYmmName(r int64) string {
	return alCat("ymm", alStr(r))
}

// Map a canonical x86-64 condition-code mnemonic (o/no/b/ae/e/ne/be/a/s/ns/l/ge/le/g) to its 4-bit opcode nibble 0..15; fail closed on any other string.
func xaCcCode(cc string) int64 {
	if (alLen(cc) == 0) {
		panic("xa-cc-code: empty condition code")
	} else {
		__xar_case_k := alAt(cc, 0)
		switch __xar_case_k {
		case 110:
			if alEqual(cc, "ne") {
				return 5
			} else if alEqual(cc, "no") {
				return 1
			} else if alEqual(cc, "ns") {
				return 9
			} else {
				panic(alCat("xa-cc-code: unknown condition code: ", cc))
			}
		case 101:
			if alEqual(cc, "e") {
				return 4
			} else {
				panic(alCat("xa-cc-code: unknown condition code: ", cc))
			}
		case 108:
			if alEqual(cc, "l") {
				return 12
			} else if alEqual(cc, "le") {
				return 14
			} else {
				panic(alCat("xa-cc-code: unknown condition code: ", cc))
			}
		case 103:
			if alEqual(cc, "g") {
				return 15
			} else if alEqual(cc, "ge") {
				return 13
			} else {
				panic(alCat("xa-cc-code: unknown condition code: ", cc))
			}
		case 97:
			if alEqual(cc, "a") {
				return 7
			} else if alEqual(cc, "ae") {
				return 3
			} else {
				panic(alCat("xa-cc-code: unknown condition code: ", cc))
			}
		case 98:
			if alEqual(cc, "b") {
				return 2
			} else if alEqual(cc, "be") {
				return 6
			} else {
				panic(alCat("xa-cc-code: unknown condition code: ", cc))
			}
		case 111:
			if alEqual(cc, "o") {
				return 0
			} else {
				panic(alCat("xa-cc-code: unknown condition code: ", cc))
			}
		case 115:
			if alEqual(cc, "s") {
				return 8
			} else {
				panic(alCat("xa-cc-code: unknown condition code: ", cc))
			}
		default:
			panic(alCat("xa-cc-code: unknown condition code: ", cc))
		}
	}
}

// Format the low 8 bits of an integer as a two-character lowercase hex string via table slice.
func xaHexByte(b int64) string {
	u := (b & 255)
	off := alWrap(alShl(u, 1))
	return alSub("000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f909192939495969798999a9b9c9d9e9fa0a1a2a3a4a5a6a7a8a9aaabacadaeafb0b1b2b3b4b5b6b7b8b9babbbcbdbebfc0c1c2c3c4c5c6c7c8c9cacbcccdcecfd0d1d2d3d4d5d6d7d8d9dadbdcdddedfe0e1e2e3e4e5e6e7e8e9eaebecedeeeff0f1f2f3f4f5f6f7f8f9fafbfcfdfeff", off, alWrap((off + 2)))
}

// Build a hex string of cnt zero bytes using 8-byte chunks for fast padding.
func xaHexZerosLoop(cnt int64, acc XaIrStrList) string {
	if (cnt <= 0) {
		return xaJoinRev(acc)
	} else if (cnt >= 8) {
		return xaHexZerosLoop(alWrap((cnt - 8)), alCons("0000000000000000", acc))
	} else {
		return xaHexZerosLoop(alWrap((cnt - 1)), alCons("00", acc))
	}
}

// Tail-recursively hex-encode bytes of an ASCII/raw string slice into a chunk accumulator.
func xaHexStrLoop(s string, idx int64, lim int64, acc XaIrStrList) string {
	if (idx >= lim) {
		return xaJoinRev(acc)
	} else {
		cc := alAt(s, idx)
		return xaHexStrLoop(s, alWrap((idx + 1)), lim, alCons(xaHexByte(cc), acc))
	}
}

// Encode a raw byte string into lowercase hex for ELF hex output.
func xaHexAscii(s string) string {
	return xaHexStrLoop(s, 0, alLen(s), nil)
}

// Pack 1 machine-code byte into a tagged fixnum chunk (byte count 1 in bits 56..63).
func xaPk1(b0 int64) int64 {
	return (72057594037927936 | (b0 & 255))
}

// Pack 2 machine-code bytes little-endian into a single fixnum chunk (length 2 in high byte).
func xaPk2(b0 int64, b1 int64) int64 {
	return (144115188075855872 | ((b0 & 255) | alWrap(alShl((b1 & 255), 8))))
}

// Pack 3 machine-code bytes little-endian into a single fixnum chunk (length 3 in high byte).
func xaPk3(b0 int64, b1 int64, b2 int64) int64 {
	return (216172782113783808 | ((b0 & 255) | (alWrap(alShl((b1 & 255), 8)) | alWrap(alShl((b2 & 255), 16)))))
}

// Pack 4 machine-code bytes little-endian into a single fixnum chunk (length 4 in high byte).
func xaPk4(b0 int64, b1 int64, b2 int64, b3 int64) int64 {
	return (288230376151711744 | ((b0 & 255) | (alWrap(alShl((b1 & 255), 8)) | (alWrap(alShl((b2 & 255), 16)) | alWrap(alShl((b3 & 255), 24))))))
}

// Pack 5 machine-code bytes little-endian into a single fixnum chunk (length 5 in high byte).
func xaPk5(b0 int64, b1 int64, b2 int64, b3 int64, b4 int64) int64 {
	return (360287970189639680 | ((b0 & 255) | (alWrap(alShl((b1 & 255), 8)) | (alWrap(alShl((b2 & 255), 16)) | (alWrap(alShl((b3 & 255), 24)) | alWrap(alShl((b4 & 255), 32)))))))
}

// Pack 6 machine-code bytes little-endian into a single fixnum chunk (length 6 in high byte).
func xaPk6(b0 int64, b1 int64, b2 int64, b3 int64, b4 int64, b5 int64) int64 {
	return (432345564227567616 | ((b0 & 255) | (alWrap(alShl((b1 & 255), 8)) | (alWrap(alShl((b2 & 255), 16)) | (alWrap(alShl((b3 & 255), 24)) | (alWrap(alShl((b4 & 255), 32)) | alWrap(alShl((b5 & 255), 40))))))))
}

// Pack a little-endian 32-bit word into a 4-byte fixnum chunk (length 4 in bits 56..63).
func xaPkU32(n int64) int64 {
	return (288230376151711744 | (n & 4294967295))
}

// Pack 1 prefix/opcode byte followed by a little-endian 32-bit word into a 5-byte fixnum chunk.
func xaPk1U32(b0 int64, n int64) int64 {
	return (360287970189639680 | ((b0 & 255) | alWrap(alShl((n & 4294967295), 8))))
}

// Pack 2 prefix/opcode bytes followed by a little-endian 32-bit word into a 6-byte fixnum chunk.
func xaPk2U32(b0 int64, b1 int64, n int64) int64 {
	return (432345564227567616 | ((b0 & 255) | (alWrap(alShl((b1 & 255), 8)) | alWrap(alShl((n & 4294967295), 16)))))
}

// Pack 3 prefix/opcode/ModRM bytes followed by a little-endian 32-bit word into a 7-byte fixnum chunk.
func xaPk3U32(b0 int64, b1 int64, b2 int64, n int64) int64 {
	return (504403158265495552 | ((b0 & 255) | (alWrap(alShl((b1 & 255), 8)) | (alWrap(alShl((b2 & 255), 16)) | alWrap(alShl((n & 4294967295), 24))))))
}

// Emit a 64-bit little-endian integer as two 4-byte packed chunks onto the raw byte stream.
func xaPushU64Raw(n any, acc any) any {
	if ((n >= 0) && (n <= 1152921504606846975)) {
		lo := (n & 4294967295)
		hi := alShr(n, 32)
		return alCons(xaPkU32(hi), alCons(xaPkU32(lo), acc))
	} else {
		lo := alMod(n, 4294967296)
		diff := (n - lo)
		q := alDiv(diff, 4294967296)
		hi := alMod(q, 4294967296)
		a1 := alCons(xaPkU32(lo), acc)
		return alCons(xaPkU32(hi), a1)
	}
}

// Emit cnt bytes of NOP alignment padding as few instructions using Intel/AMD/GAS canonical 1..10-byte forms
// (66 90 for 2B, 0F 1F /0 for 3..10B) pre-packed into fixnum chunks so fall-through paths decode fast.
func xaPushNopsRaw(cnt any, acc any) any {
	if (cnt <= 0) {
		return acc
	} else if (cnt >= 10) {
		return xaPushNopsRaw(alWrap((cnt - 10)), alCons(288230376151711744, alCons(432346131684339302, acc)))
	} else {
		__xar_case_k := cnt
		switch __xar_case_k {
		case 9:
			return alCons(288230376151711744, alCons(360287972406267750, acc))
		case 8:
			return alCons(288230376151711744, alCons(288230376160370447, acc))
		case 7:
			return alCons(504403158273892111, acc)
		case 6:
			return alCons(432345565370453862, acc)
		case 5:
			return alCons(360287970194104079, acc)
		case 4:
			return alCons(288230376155913999, acc)
		case 3:
			return alCons(216172782113791759, acc)
		case 2:
			return alCons(144115188075892838, acc)
		default:
			return alCons(72057594037928080, acc)
		}
	}
}

// Test whether an integer fits in unsigned 32-bit range [0, 2^32 - 1] (enables shorter mov r32, imm32).
func xaU32Fits(n any) any {
	return ((n >= 0) && (n <= 4294967295))
}

// Test whether an integer fits in signed 32-bit range [-2^31, 2^31 - 1].
func xaI32Fits(n any) any {
	return ((n >= -2147483648) && (n <= 2147483647))
}

// Assert that a displacement, immediate, or branch offset fits in signed 32-bit range.
func xaChkI32(n any, ctx any) any {
	if alTruthy(xaI32Fits(n)) {
		return n
	} else {
		panic(alCat("32-bit immediate/disp/rel out of range: ", ctx))
	}
}

// Test whether a displacement, immediate, or short-branch offset fits in signed 8-bit [-128, 127].
func xaI8Fits(n int64) bool {
	return ((n >= -128) && (n <= 127))
}

// Return 1 if register index is extended (r8..r15 / xmm8..xmm15), else 0 for REX/VEX encoding.
func xaRegHi(r int64) int64 {
	if (r >= 8) {
		return 1
	} else {
		return 0
	}
}

// Extract the low 3-bit hardware register encoding field (0..7).
func xaRegLo(r int64) int64 {
	return (r & 7)
}

// Compose an x86-64 REX prefix byte (0x40 | W<<3 | R<<2 | X<<1 | B).
func xaRex(w int64, r int64, x int64, b int64) int64 {
	return (64 | (alWrap(alShl(w, 3)) | (alWrap(alShl(r, 2)) | (alWrap(alShl(x, 1)) | b))))
}

// Encodes a 64-bit x86-64 REX.W (`0x48`) prefix byte with `R` and `B` high-register bits and `X=0`.
func xaRexW1(rhi int64, bhi int64) int64 {
	return (72 | (alWrap(alShl(rhi, 2)) | bhi))
}

// Encodes a 64-bit REX.W (`0x48`) prefix byte with only the `B` register-extension bit set.
func xaRexB(bhi int64) int64 {
	return (72 | bhi)
}

// Compose an x86-64 ModR/M byte (mod<<6 | reg<<3 | rm).
func xaModrm(m int64, reg int64, rm int64) int64 {
	return (alWrap(alShl(m, 6)) | (alWrap(alShl(reg, 3)) | rm))
}

// O1 streaming peephole emitter: folds push/pop, jmp-to-next-label, redundant movs, and dead imm loads.
// It has no lookahead, so only flag-preserving shifts by 0 are dropped here (never `add/sub/or/xor r, 0`).
func xaPeepEmit(ins any, acc any) any {
	op2 := alHead(ins)
	if (acc == nil) {
		__xar_case_k := op2
		switch __xar_case_k {
		case 1, 94:
			if (alHead(alTail(ins)) == alHead(alTail(alTail(ins)))) {
				return acc
			} else {
				return alCons(ins, acc)
			}
		case 34, 35, 36:
			if alEqual(alHead(alTail(alTail(ins))), 0) {
				return acc
			} else {
				return alCons(ins, acc)
			}
		default:
			return alCons(ins, acc)
		}
	} else {
		prev := alHead(acc)
		op1 := alHead(prev)
		__xar_case_k := op2
		switch __xar_case_k {
		case 0:
			if (((op1 == 7) || (op1 == 8)) && alEqual(alHead(alTail(prev)), alHead(alTail(ins)))) {
				return alCons(ins, alTail(acc))
			} else {
				return alCons(ins, acc)
			}
		case 1:
			if (alHead(alTail(ins)) == alHead(alTail(alTail(ins)))) {
				return acc
			} else if (op1 == 1) {
				return xaPeepFoldMovmov(prev, ins, acc)
			} else if ((op1 == 4) && (alHead(alTail(prev)) == alHead(alTail(ins)))) {
				return xaPeepEmit(ins, alTail(acc))
			} else {
				return alCons(ins, acc)
			}
		case 2:
			if ((op1 == 3) &&
				(alHead(alTail(prev)) == 5) &&
				(alHead(alTail(alTail(ins))) == 5) &&
				(alHead(alTail(alTail(prev))) == alHead(alTail(alTail(alTail(ins)))))) {
				return xaPeepFoldPp(alHead(alTail(alTail(alTail(prev)))), alHead(alTail(ins)), acc)
			} else if ((op1 == 2) &&
				(alHead(alTail(prev)) == alHead(alTail(ins))) &&
				(alHead(alTail(alTail(prev))) == alHead(alTail(alTail(ins)))) &&
				(alHead(alTail(alTail(alTail(prev)))) == alHead(alTail(alTail(alTail(ins))))) &&
				(!(alHead(alTail(prev)) == alHead(alTail(alTail(prev)))))) {
				return acc
			} else {
				if (alHead(alTail(alTail(ins))) == 5) {
					fw := xaPeepFwdStoreload2(ins, acc)
					if (fw == nil) {
						return alCons(ins, acc)
					} else {
						return fw
					}
				} else {
					return alCons(ins, acc)
				}
			}
		case 4:
			if (((op1 == 4) || (op1 == 1)) && (alHead(alTail(prev)) == alHead(alTail(ins)))) {
				return xaPeepEmit(ins, alTail(acc))
			} else {
				return alCons(ins, acc)
			}
		case 34, 35, 36:
			if alEqual(alHead(alTail(alTail(ins))), 0) {
				return acc
			} else {
				return alCons(ins, acc)
			}
		case 19:
			if (op1 == 18) {
				return xaPeepFoldPp(alHead(alTail(prev)), alHead(alTail(ins)), alTail(acc))
			} else {
				return alCons(ins, acc)
			}
		case 79:
			if ((op1 == 79) &&
				(alHead(alTail(prev)) == alHead(alTail(ins))) &&
				(alHead(alTail(alTail(prev))) == alHead(alTail(alTail(ins))))) {
				return acc
			} else {
				return alCons(ins, acc)
			}
		case 80:
			if (((op1 == 79) &&
					(alHead(alTail(prev)) == alHead(alTail(alTail(ins)))) &&
					(alHead(alTail(alTail(prev))) == alHead(alTail(ins)))) ||
				((op1 == 80) &&
					(alHead(alTail(prev)) == alHead(alTail(ins))) &&
					(alHead(alTail(alTail(prev))) == alHead(alTail(alTail(ins)))))) {
				return acc
			} else {
				return alCons(ins, acc)
			}
		case 94:
			if (alHead(alTail(ins)) == alHead(alTail(alTail(ins)))) {
				return acc
			} else if ((op1 == 94) &&
				(((alHead(alTail(prev)) == alHead(alTail(alTail(ins)))) &&
						(alHead(alTail(alTail(prev))) == alHead(alTail(ins)))) ||
					((alHead(alTail(prev)) == alHead(alTail(ins))) &&
						(alHead(alTail(alTail(prev))) == alHead(alTail(alTail(ins))))))) {
				return acc
			} else {
				return alCons(ins, acc)
			}
		default:
			return alCons(ins, acc)
		}
	}
}

// O1 peephole rule canceling back-to-back inverse or overwritten mov-rr pairs.
func xaPeepFoldMovmov(prev any, ins any, acc any) any {
	p1 := alHead(alTail(prev))
	p2 := alHead(alTail(alTail(prev)))
	i1 := alHead(alTail(ins))
	i2 := alHead(alTail(alTail(ins)))
	if ((p1 == i2) && (p2 == i1)) {
		return acc
	} else if (p1 == i1) {
		if (p2 == i2) {
			return acc
		} else if (!(i2 == i1)) {
			return xaPeepEmit(ins, alTail(acc))
		} else {
			return alCons(ins, acc)
		}
	} else {
		return alCons(ins, acc)
	}
}

// Fold push src; pop dst into nothing (same reg) or mov-rr dst, src during O1 peephole.
func xaPeepFoldPp(src any, dst any, acc any) any {
	if (src == dst) {
		return acc
	} else {
		return xaPeepEmit([]any{1, dst, src}, acc)
	}
}

// Detect flag-preserving no-op IR instructions (self-moves, shifts by 0) to drop anywhere. `add/sub/or/xor r, 0`
// are NOT listed: they rewrite ZF/SF/PF/CF/OF, so they may only be elided when the next real instruction kills EFLAGS.
func xaPeepNopP(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 1, 94:
		return (nth(1, ins) == nth(2, ins))
	case 34, 35, 36:
		return alEqual(nth(2, ins), 0)
	default:
		return nil
	}
}

// Tail-recursively drive the O1 peephole pass over an IR stream; returns `'xa-need-norm` if symbolic opcodes appear.
func xaPeepLoop(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		i1 := alHead(xs)
		r1 := alTail(xs)
		op := alHead(i1)
		__xar_case_k := op
		switch __xar_case_k {
		case 0, 1, 2, 4, 19, 79, 80, 94:
			return xaPeepLoop(r1, xaPeepEmit(i1, acc))
		case 34, 35, 36:
			if alEqual(nth(2, i1), 0) {
				return xaPeepLoop(r1, acc)
			} else {
				return xaPeepLoop(r1, alCons(i1, acc))
			}
		case 11, 12, 32, 33:
			if (alEqual(nth(2, i1), 0) && alTruthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(r1)))) {
				return xaPeepLoop(r1, acc)
			} else {
				return xaPeepLoop(r1, alCons(i1, acc))
			}
		default:
			if numberp(op) {
				return xaPeepLoop(r1, alCons(i1, acc))
			} else {
				return alSym("xa-need-norm")
			}
		}
	}
}

// Run the O1 peephole optimizer over an instruction list, normalizing symbolic opcodes lazily on demand (`-g`
// statement labels are kept out of its way by `xa-dws-peep`).
func xaPeephole(insts any) any {
	if alTruthy(xaDwsIrMarkedP(insts)) {
		return xaDwsPeep(insts, nil)
	} else {
		res := xaPeepLoop(insts, nil)
		if alEq(res, alSym("xa-need-norm")) {
			return xaPeepLoop(xaNormInstsLoop(insts, nil), nil)
		} else {
			return res
		}
	}
}

// Test whether an instruction is a direct jmp or jcc targeting a specific label.
func xaO2BranchToP(ins any, lbl any) any {
	op := alHead(ins)
	if ((op == 7) || (op == 8)) {
		return alEqual(nth(1, ins), lbl)
	} else if ((op == 5) || (op == 6)) {
		return alEqual(nth(2, ins), lbl)
	} else {
		return nil
	}
}

// Test whether an instruction unconditionally overwrites a register without reading it first.
func xaO2OverwritesRegP(ins any, reg any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 4, 16:
		return (nth(1, ins) == reg)
	case 1, 2, 14:
		return ((nth(1, ins) == reg) && (!(nth(2, ins) == reg)))
	default:
		return nil
	}
}

// Advance past consecutive numeric label definitions to inspect the first real instruction at that address.
func xaO2SkipLabels(xs any) any {
	if (xs == nil) {
		return nil
	} else if alEq(alHead(alHead(xs)), 0) {
		return xaO2SkipLabels(alTail(xs))
	} else {
		return xs
	}
}

// Promote a small jump-threading alist to a hash map when more than 8 labels are recorded.
func xaO2FwdAlistToMap(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		e := alHead(xs)
		return xaO2FwdAlistToMap(alTail(xs), alPut(m, alHead(e), alTail(e)))
	}
}

// Insert a label -> forward-target entry into the O2 jump-threading table (alist for <=8 entries, hash map above).
func xaO2FwdPut(lbl any, val any, tbl any, cnt any) any {
	if (cnt < 8) {
		return alCons(alCons(lbl, val), tbl)
	} else if (cnt == 8) {
		return alPut(xaO2FwdAlistToMap(reverse(tbl), map[any]any{}), lbl, val)
	} else {
		return alPut(tbl, lbl, val)
	}
}

// Build the O2 jump-threading table mapping labels that land directly on jmp or ret to their targets;
// returns `'xa-need-norm` if any symbolic (non-numeric) opcode is encountered.
func xaO2BuildFwdLoop(xs any, tbl any, cnt any) any {
	if (xs == nil) {
		return tbl
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alEq(op, 0) {
			nxt := xaO2SkipLabels(alTail(xs))
			if (nxt == nil) {
				return xaO2BuildFwdLoop(alTail(xs), tbl, cnt)
			} else {
				lbl := nth(1, ins)
				ni := alHead(nxt)
				nop := alHead(ni)
				if (!numberp(nop)) {
					return alSym("xa-need-norm")
				} else if ((nop == 7) || (nop == 8)) {
					dst := nth(1, ni)
					if (!(alEqual(lbl, dst))) {
						return xaO2BuildFwdLoop(alTail(xs), xaO2FwdPut(lbl, alCons(1, dst), tbl, cnt), alWrap((cnt + 1)))
					} else {
						return xaO2BuildFwdLoop(alTail(xs), tbl, cnt)
					}
				} else if (nop == 21) {
					return xaO2BuildFwdLoop(alTail(xs), xaO2FwdPut(lbl, alCons(2, true), tbl, cnt), alWrap((cnt + 1)))
				} else {
					return xaO2BuildFwdLoop(alTail(xs), tbl, cnt)
				}
			}
		} else if numberp(op) {
			return xaO2BuildFwdLoop(alTail(xs), tbl, cnt)
		} else {
			return alSym("xa-need-norm")
		}
	}
}

// Chase up to hops entries in the O2 jump-threading table, collapsing jump chains and jmp-to-ret.
func xaO2ResolveLbl(lbl any, ftbl any, hops any, isjmp any) any {
	if (hops <= 0) {
		return alCons(1, lbl)
	} else {
		ent := xaLblGetVal(lbl, ftbl)
		if (ent == nil) {
			return alCons(1, lbl)
		} else if (alHead(ent) == 2) {
			if alTruthy(isjmp) {
				return alCons(2, true)
			} else {
				return alCons(1, lbl)
			}
		} else {
			dst := alTail(ent)
			if alEqual(dst, lbl) {
				return alCons(1, lbl)
			} else {
				return xaO2ResolveLbl(dst, ftbl, alWrap((hops - 1)), isjmp)
			}
		}
	}
}

// Rewrite jmp/jcc targets through the O2 jump-threading table (converting jmp-to-ret into ret).
func xaO2ThreadInst(ins any, ftbl any) any {
	if (ftbl == nil) {
		return ins
	} else {
		op := alHead(ins)
		if ((op == 7) || (op == 8)) {
			lbl := nth(1, ins)
			res := xaO2ResolveLbl(lbl, ftbl, 4, true)
			if (alHead(res) == 2) {
				return []any{21}
			} else if (!(alEqual(alTail(res), lbl))) {
				return []any{7, alTail(res)}
			} else {
				return ins
			}
		} else if ((op == 5) || (op == 6)) {
			lbl := nth(2, ins)
			res := xaO2ResolveLbl(lbl, ftbl, 4, nil)
			if (!(alEqual(alTail(res), lbl))) {
				return []any{5, nth(1, ins), alTail(res)}
			} else {
				return ins
			}
		} else {
			return ins
		}
	}
}

// Register-only instruction (no store, call, branch, label or implicit register) that a stack-slot reload may be
// forwarded across: returns its destination register, -1 if it writes only flags, or nil if it is not such an op.
func xaPeepFwdDst(x any) any {
	__xar_case_k := alHead(x)
	switch __xar_case_k {
	case 1, 2, 4, 14, 15, 16, 11, 12, 23, 24, 25, 26, 27, 31, 32, 33, 34, 35, 36, 37, 77, 61, 62, 38, 40, 42, 44, 187, 163, 245, 246, 247, 261, 266:
		return nth(1, x)
	case 10, 13, 22, 28, 263:
		return -1
	default:
		return nil
	}
}

// Walk back over at most `k` already-emitted instructions looking for a store `mov [rbp+off], S` or prior load
// `mov R, [rbp+off]` that a reload of [rbp+off] can be forwarded from; `wmask` accumulates registers written on the
// way. Only register-only ops, conditional branches (fall-through path), and 8-byte stores (`mov-mr`/`mov-mi64`) to
// OTHER, non-overlapping rbp slots may intervene; anything writing rbp is a blocker. Returns source reg, or nil.
func xaPeepFwdFind(xs any, off any, k any, wmask any) any {
	if ((xs == nil) || (k <= 0)) {
		return nil
	} else {
		x := alHead(xs)
		op := alHead(x)
		if (op == 3) {
			if (!(nth(1, x) == 5)) {
				return nil
			} else if (nth(2, x) == off) {
				sr := nth(3, x)
				if ((sr == 5) || (sr == 4) || (!((wmask & alWrap(alShl(1, sr))) == 0))) {
					return nil
				} else {
					return sr
				}
			} else if ((alWrap((nth(2, x) - off)) >= 8) || (alWrap((off - nth(2, x))) >= 8)) {
				return xaPeepFwdFind(alTail(xs), off, alWrap((k - 1)), wmask)
			} else {
				return nil
			}
		} else if (op == 142) {
			if ((nth(1, x) == 5) && ((alWrap((nth(2, x) - off)) >= 8) || (alWrap((off - nth(2, x))) >= 8))) {
				return xaPeepFwdFind(alTail(xs), off, alWrap((k - 1)), wmask)
			} else {
				return nil
			}
		} else if (op == 2) {
			xd := nth(1, x)
			if (xd == 5) {
				return nil
			} else if ((nth(2, x) == 5) &&
				(nth(3, x) == off) &&
				(!(xd == 4)) &&
				((wmask & alWrap(alShl(1, xd))) == 0)) {
				return xd
			} else {
				return xaPeepFwdFind(alTail(xs), off, alWrap((k - 1)), (wmask | alWrap(alShl(1, xd))))
			}
		} else if ((op == 5) || (op == 6)) {
			return xaPeepFwdFind(alTail(xs), off, alWrap((k - 1)), wmask)
		} else {
			xd := xaPeepFwdDst(x)
			if (xd == nil) {
				return nil
			} else if (xd == -1) {
				return xaPeepFwdFind(alTail(xs), off, alWrap((k - 1)), wmask)
			} else if (xd == 5) {
				return nil
			} else {
				return xaPeepFwdFind(alTail(xs), off, alWrap((k - 1)), (wmask | alWrap(alShl(1, xd))))
			}
		}
	}
}

// Store/load-to-load forwarding: `mov [rbp+off], S` or `mov S, [rbp+off]` followed by `mov D, [rbp+off]` becomes
// `mov D, S` (or drops the reload when D = S) when intervening instructions leave S and the slot intact (no GC).
// Returns the new accumulator, or nil when the pattern does not apply.
func xaPeepFwdStoreload2(ins any, acc any) any {
	if ((acc == nil) || (!(alHead(alTail(alTail(ins))) == 5))) {
		return nil
	} else {
		sr := xaPeepFwdFind(acc, alHead(alTail(alTail(alTail(ins)))), 8, 0)
		if (sr == nil) {
			return nil
		} else if (sr == alHead(alTail(ins))) {
			return acc
		} else {
			return alCons([]any{1, alHead(alTail(ins)), sr}, acc)
		}
	}
}

// O2 peephole rule folding dead lea overwrites and combining lea + mov-rm/lea displacements within i32.
func xaPeepO2FoldLea(prev any, ins any, op2 any, acc any, rem any) any {
	if (nth(1, prev) == nth(1, ins)) {
		if (op2 == 4) {
			return xaPeepO2Emit(ins, alTail(acc), rem)
		} else if ((op2 == 1) && (!(nth(2, ins) == nth(1, ins)))) {
			return xaPeepO2Emit(ins, alTail(acc), rem)
		} else if (((op2 == 2) || (op2 == 14)) && (nth(1, prev) == nth(2, ins))) {
			sum := (nth(3, prev) + nth(3, ins))
			if alTruthy(xaI32Fits(sum)) {
				return xaPeepO2Emit([]any{op2, nth(1, ins), nth(2, prev), sum}, alTail(acc), rem)
			} else {
				return alCons(ins, acc)
			}
		} else {
			return alCons(ins, acc)
		}
	} else {
		return alCons(ins, acc)
	}
}

// Test whether an instruction writes a register or imposes a barrier to cross-instruction peephole copy tracking.
func xaPeepOpModifiesRegP(ins any, reg any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 3, 10, 13, 17, 22, 28, 263, 39, 41, 43, 45, 188, 190, 248, 71, 75, 136, 142, 144, 150, 79, 81, 82, 83, 85, 86, 87, 88, 89, 90, 91, 92, 94, 95, 96, 97, 98, 99, 100, 101, 102, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 133, 134, 161, 162, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 178, 179, 180, 181, 184, 185, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 259, 262, 264, 265, 268, 269, 270:
		return nil
	case 1, 2, 4, 11, 12, 14, 15, 16, 23, 24, 25, 26, 27, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 40, 42, 44, 187, 245, 246, 247, 56, 57, 58, 61, 62, 67, 69, 70, 77, 78, 189, 80, 84, 93, 120, 132, 135, 137, 183, 138, 207, 139, 141, 143, 148, 163, 177, 260, 261, 266, 271, 272:
		return (nth(1, ins) == reg)
	case 76, 140, 145:
		return (nth(2, ins) == reg)
	default:
		return true
	}
}

// Test whether a single lookahead instruction is guaranteed to clobber EFLAGS without reading them.
func xaPeepEflagsSafeNextP(ins any) any {
	if (pairp(ins) == nil) {
		return nil
	} else {
		__xar_case_k := alHead(ins)
		switch __xar_case_k {
		case 9, 10, 11, 12, 13, 21, 22, 23, 24, 25, 26, 27, 28, 31, 32, 33, 59, 163, 266:
			return true
		default:
			return nil
		}
	}
}

// Test whether EFLAGS is provably dead across at most `depth` straight-line non-flag-reading instructions before
// reaching an instruction that unconditionally kills EFLAGS without reading them.
func xaPeepEflagsDeadP(xs any, depth any) any {
	if ((xs == nil) || (depth <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alTruthy(xaPeepNopP(ins)) {
			return xaPeepEflagsDeadP(alTail(xs), depth)
		} else if ((op == 50) || (op == 51) || (op == 191) || (op == 267)) {
			return xaPeepEflagsDeadP(alTail(xs), depth)
		} else if alTruthy(xaPeepEflagsSafeNextP(ins)) {
			return true
		} else {
			__xar_case_k := op
			switch __xar_case_k {
			case 1, 2, 3, 4, 14, 15, 16, 17, 18, 19, 34, 35, 36, 38, 39, 40, 41, 42, 43, 44, 187, 45, 188, 196, 197, 210, 211, 245, 246, 247, 248, 56, 70, 71, 135, 136, 142, 150, 261:
				return xaPeepEflagsDeadP(alTail(xs), alWrap((depth - 1)))
			default:
				return nil
			}
		}
	}
}

// Scan lookahead instruction stream skipping nops and align directives to find the next real instruction.
func xaPeepNextRealIns(xs any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xaPeepNopP(alHead(xs))) {
		return xaPeepNextRealIns(alTail(xs))
	} else if alTruthy(func() any {
		op := alHead(alHead(xs))
		return (alEq(op, 50) || alEq(op, 51) || alEq(op, 191) || alEq(op, 267))
	}()) {
		return xaPeepNextRealIns(alTail(xs))
	} else {
		return alHead(xs)
	}
}

// Drop a dead pure register producer `prev2` sitting immediately behind a non-reading `mov-mr`/`mov-mi64` store
// `prev` when `ins` unconditionally overwrites `prev2`'s destination register without reading it.
func xaPeepO2DeadBeforeStore(prev any, ins any, acc any, rem any) any {
	if (alTail(acc) == nil) {
		return nil
	} else {
		prev2 := alHead(alTail(acc))
		op2a := alHead(prev2)
		if ((op2a == 1) ||
			(op2a == 4) ||
			(op2a == 14) ||
			((op2a == 2) && (alHead(alTail(alTail(prev2))) == 5))) {
			ra := alHead(alTail(prev2))
			op1 := alHead(prev)
			if (alTruthy(xaO2OverwritesRegP(ins, ra)) &&
				(!(alHead(alTail(prev)) == ra)) &&
				((op1 == 142) || (!(alHead(alTail(alTail(alTail(prev)))) == ra)))) {
				return xaPeepO2Emit(ins, alCons(prev, alTail(alTail(acc))), rem)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Process mov-rr against immediate previous instruction in O2 peephole pass.
// local
func xaPeepO2EmitMov(prev any, op1 any, ins any, acc any, rem any) any {
	if (op1 == 1) {
		return xaPeepO2FoldMovmov(prev, ins, acc, rem)
	} else if (op1 == 14) {
		return xaPeepO2FoldLea(prev, ins, 1, acc, rem)
	} else if ((op1 == 4) &&
		(alHead(alTail(prev)) == alHead(alTail(ins))) &&
		(!(alHead(alTail(alTail(ins))) == alHead(alTail(ins))))) {
		return xaPeepO2Emit(ins, alTail(acc), rem)
	} else if ((op1 == 2) &&
		(alHead(alTail(alTail(prev))) == 5) &&
		(alHead(alTail(prev)) == alHead(alTail(ins))) &&
		(!(alHead(alTail(alTail(ins))) == alHead(alTail(ins))))) {
		return xaPeepO2Emit(ins, alTail(acc), rem)
	} else if ((op1 == 3) || (op1 == 142)) {
		ds := xaPeepO2DeadBeforeStore(prev, ins, acc, rem)
		if (ds == nil) {
			return alCons(ins, acc)
		} else {
			return ds
		}
	} else {
		return alCons(ins, acc)
	}
}

// Fold `mov r, 0` into the shorter zero-latency `xor r64, r64` (`27`) when EFLAGS is provably dead and
// the next instruction does not immediately overwrite or copy-fold `r`.
func xaPeepO2ZeroRi(ins any, acc any, rem any) any {
	if (alEqual(alHead(alTail(alTail(ins))), 0) &&
		(!(pairp(rem) &&
			(alTruthy(xaO2OverwritesRegP(alHead(rem), alHead(alTail(ins)))) ||
				((alHead(alHead(rem)) == 1) && (nth(2, alHead(rem)) == alHead(alTail(ins))))))) &&
		alTruthy(xaPeepEflagsDeadP(rem, 3))) {
		return alCons([]any{27, alHead(alTail(ins)), alHead(alTail(ins))}, acc)
	} else {
		return alCons(ins, acc)
	}
}

// Handles a mov-rr step against the previous instruction, dropping swaps and redundant moves.
// local
func xaPeepO2EmitOp1(prev any, op1 any, ins any, acc any, rem any) any {
	if (alHead(alTail(ins)) == alHead(alTail(alTail(ins)))) {
		return acc
	} else if ((!(alTail(acc) == nil)) && (alHead(alHead(alTail(acc))) == 1)) {
		prev2 := alHead(alTail(acc))
		ra := alHead(alTail(prev2))
		rb := alHead(alTail(alTail(prev2)))
		i1 := alHead(alTail(ins))
		i2 := alHead(alTail(alTail(ins)))
		if ((((i1 == rb) && (i2 == ra)) || ((i1 == ra) && (i2 == rb))) &&
			(xaPeepOpModifiesRegP(prev, ra) == nil) &&
			(xaPeepOpModifiesRegP(prev, rb) == nil)) {
			return acc
		} else {
			return xaPeepO2EmitMov(prev, op1, ins, acc, rem)
		}
	} else {
		return xaPeepO2EmitMov(prev, op1, ins, acc, rem)
	}
}

// Handles a mov-mi step, folding it into a preceding mov, lea, store or load when safe.
// local
func xaPeepO2EmitOp2(prev any, op1 any, ins any, acc any, rem any) any {
	if (op1 == 1) {
		if ((alHead(alTail(prev)) == alHead(alTail(ins))) &&
			(alHead(alTail(prev)) == alHead(alTail(alTail(ins))))) {
			return xaPeepO2Emit(
				[]any{2, alHead(alTail(ins)), alHead(alTail(alTail(prev))), alHead(alTail(alTail(alTail(ins))))},
				alTail(acc),
				rem,
			)
		} else {
			return xaPeepO2EmitCopy3(prev, ins, acc, rem)
		}
	} else if (op1 == 14) {
		return xaPeepO2FoldLea(prev, ins, 2, acc, rem)
	} else if ((op1 == 3) &&
		(alHead(alTail(prev)) == 5) &&
		(alHead(alTail(alTail(ins))) == 5) &&
		(alHead(alTail(alTail(prev))) == alHead(alTail(alTail(alTail(ins)))))) {
		return xaPeepO2FoldPp(alHead(alTail(alTail(alTail(prev)))), alHead(alTail(ins)), acc, rem)
	} else if ((op1 == 2) &&
		(alHead(alTail(alTail(ins))) == 5) &&
		(alHead(alTail(prev)) == alHead(alTail(ins))) &&
		(alHead(alTail(alTail(prev))) == alHead(alTail(alTail(ins)))) &&
		(alHead(alTail(alTail(alTail(prev)))) == alHead(alTail(alTail(alTail(ins))))) &&
		(!(alHead(alTail(prev)) == alHead(alTail(alTail(prev)))))) {
		return acc
	} else {
		ds := func() any { if ((op1 == 3) || (op1 == 142)) { return xaPeepO2DeadBeforeStore(prev, ins, acc, rem) }; return nil }()
		if (!(ds == nil)) {
			return ds
		} else if (alHead(alTail(alTail(ins))) == 5) {
			fw := xaPeepFwdStoreload2(ins, acc)
			if (fw == nil) {
				return alCons(ins, acc)
			} else {
				return fw
			}
		} else {
			return alCons(ins, acc)
		}
	}
}

// Handles a store step, folding it against a preceding mov, load or store.
// local
func xaPeepO2EmitOp3(prev any, op1 any, ins any, acc any, rem any) any {
	if ((op1 == 1) &&
		(alHead(alTail(alTail(alTail(ins)))) == alHead(alTail(prev))) &&
		(!(alHead(alTail(prev)) == alHead(alTail(alTail(prev)))))) {
		return alCons([]any{3, alHead(alTail(ins)), alHead(alTail(alTail(ins))), alHead(alTail(alTail(prev)))}, acc)
	} else if ((op1 == 2) &&
		(alHead(alTail(alTail(prev))) == 5) &&
		(alHead(alTail(ins)) == 5) &&
		(alHead(alTail(prev)) == alHead(alTail(alTail(alTail(ins))))) &&
		(alHead(alTail(alTail(alTail(prev)))) == alHead(alTail(alTail(ins)))) &&
		(!(alHead(alTail(prev)) == 5))) {
		return acc
	} else if ((op1 == 3) &&
		(alHead(alTail(prev)) == 5) &&
		(alHead(alTail(ins)) == 5) &&
		(alHead(alTail(alTail(prev))) == alHead(alTail(alTail(ins))))) {
		return xaPeepO2Emit(ins, alTail(acc), rem)
	} else {
		return alCons(ins, acc)
	}
}

// Handles a mov-ri step, folding it into a preceding lea, mov or store when safe.
// local
func xaPeepO2EmitOp4(prev any, op1 any, ins any, acc any, rem any) any {
	if (op1 == 14) {
		return xaPeepO2FoldLea(prev, ins, 4, acc, rem)
	} else if ((op1 == 4) && (alHead(alTail(prev)) == alHead(alTail(ins)))) {
		return xaPeepO2Emit(ins, alTail(acc), rem)
	} else if (op1 == 1) {
		if (alHead(alTail(prev)) == alHead(alTail(ins))) {
			return xaPeepO2Emit(ins, alTail(acc), rem)
		} else {
			return xaPeepO2EmitCopy3(prev, ins, acc, rem)
		}
	} else if ((op1 == 2) &&
		(alHead(alTail(alTail(prev))) == 5) &&
		(alHead(alTail(prev)) == alHead(alTail(ins)))) {
		return xaPeepO2Emit(ins, alTail(acc), rem)
	} else if ((op1 == 3) || (op1 == 142)) {
		ds := xaPeepO2DeadBeforeStore(prev, ins, acc, rem)
		if (!(ds == nil)) {
			return ds
		} else {
			return xaPeepO2ZeroRi(ins, acc, rem)
		}
	} else {
		return xaPeepO2ZeroRi(ins, acc, rem)
	}
}

// Folds consecutive add/sub immediate steps with a zero or fitting sum.
// local
func xaPeepO2EmitAluRi(op2 any, prev any, op1 any, ins any, acc any, rem any) any {
	__xar_case_k := op2
	switch __xar_case_k {
	case 11:
		if (alEqual(alHead(alTail(alTail(ins))), 0) &&
			alTruthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(rem)))) {
			return acc
		} else if ((op1 == 11) &&
			(alHead(alTail(prev)) == alHead(alTail(ins))) &&
			alTruthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(rem)))) {
			sum := (alHead(alTail(alTail(prev))) + alHead(alTail(alTail(ins))))
			if alEqual(sum, 0) {
				return alTail(acc)
			} else if alTruthy(xaI32Fits(sum)) {
				return xaPeepO2Emit([]any{11, alHead(alTail(ins)), sum}, alTail(acc), rem)
			} else {
				return alCons(ins, acc)
			}
		} else {
			return alCons(ins, acc)
		}
	case 12:
		if (alEqual(alHead(alTail(alTail(ins))), 0) &&
			alTruthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(rem)))) {
			return acc
		} else if ((op1 == 12) &&
			(alHead(alTail(prev)) == alHead(alTail(ins))) &&
			alTruthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(rem)))) {
			sum := (alHead(alTail(alTail(prev))) + alHead(alTail(alTail(ins))))
			if alEqual(sum, 0) {
				return alTail(acc)
			} else if alTruthy(xaI32Fits(sum)) {
				return xaPeepO2Emit([]any{12, alHead(alTail(ins)), sum}, alTail(acc), rem)
			} else {
				return alCons(ins, acc)
			}
		} else {
			return alCons(ins, acc)
		}
	default:
		return nil
	}
}

// Folds consecutive shift steps whose combined count stays below 64.
// local
func xaPeepO2EmitShift(op2 any, prev any, op1 any, ins any, acc any, rem any) any {
	__xar_case_k := op2
	switch __xar_case_k {
	case 34:
		if alEqual(alHead(alTail(alTail(ins))), 0) {
			return acc
		} else if ((op1 == 34) &&
			(alHead(alTail(prev)) == alHead(alTail(ins))) &&
			alTruthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(rem)))) {
			k1 := alHead(alTail(alTail(prev)))
			k2 := alHead(alTail(alTail(ins)))
			sum := (k1 + k2)
			if ((k1 > 0) && (k1 < 64) && (k2 > 0) && (k2 < 64) && (sum < 64)) {
				return xaPeepO2Emit([]any{34, alHead(alTail(ins)), sum}, alTail(acc), rem)
			} else {
				return alCons(ins, acc)
			}
		} else {
			return alCons(ins, acc)
		}
	case 36:
		if alEqual(alHead(alTail(alTail(ins))), 0) {
			return acc
		} else if ((op1 == 36) &&
			(alHead(alTail(prev)) == alHead(alTail(ins))) &&
			alTruthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(rem)))) {
			k1 := alHead(alTail(alTail(prev)))
			k2 := alHead(alTail(alTail(ins)))
			sum := (k1 + k2)
			if ((k1 > 0) && (k1 < 64) && (k2 > 0) && (k2 < 64) && (sum < 64)) {
				return xaPeepO2Emit([]any{36, alHead(alTail(ins)), sum}, alTail(acc), rem)
			} else {
				return alCons(ins, acc)
			}
		} else {
			return alCons(ins, acc)
		}
	default:
		return nil
	}
}

// Handles the remaining SIMD and exchange steps that only fold against an identical predecessor.
// local
func xaPeepO2EmitMisc(op2 any, prev any, op1 any, ins any, acc any, rem any) any {
	__xar_case_k := op2
	switch __xar_case_k {
	case 79:
		if ((op1 == 79) &&
			(alHead(alTail(prev)) == alHead(alTail(ins))) &&
			(alHead(alTail(alTail(prev))) == alHead(alTail(alTail(ins))))) {
			return acc
		} else {
			return alCons(ins, acc)
		}
	case 80:
		if (((op1 == 79) &&
				(alHead(alTail(prev)) == alHead(alTail(alTail(ins)))) &&
				(alHead(alTail(alTail(prev))) == alHead(alTail(ins)))) ||
			((op1 == 80) &&
				(alHead(alTail(prev)) == alHead(alTail(ins))) &&
				(alHead(alTail(alTail(prev))) == alHead(alTail(alTail(ins)))))) {
			return acc
		} else {
			return alCons(ins, acc)
		}
	case 94:
		if ((op1 == 94) &&
			(((alHead(alTail(prev)) == alHead(alTail(alTail(ins)))) &&
					(alHead(alTail(alTail(prev))) == alHead(alTail(ins)))) ||
				((alHead(alTail(prev)) == alHead(alTail(ins))) &&
					(alHead(alTail(alTail(prev))) == alHead(alTail(alTail(ins))))))) {
			return acc
		} else {
			return alCons(ins, acc)
		}
	default:
		return alCons(ins, acc)
	}
}

// Primary O2 streaming peephole emitter adding label branch-fallthrough elimination, base forwarding, and lea folding.
// EFLAGS-visible rewrites (zero-imm ALU elision, add/sub/shl/sar folds) lazily inspect `rem` for a flag-killing next instruction.
func xaPeepO2Emit(ins any, acc any, rem any) any {
	op2 := alHead(ins)
	if (acc == nil) {
		if (op2 == 4) {
			return xaPeepO2ZeroRi(ins, acc, rem)
		} else if (((op2 == 11) || (op2 == 12) || (op2 == 32) || (op2 == 33)) &&
			alEqual(alHead(alTail(alTail(ins))), 0) &&
			alTruthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(rem)))) {
			return acc
		} else {
			return alCons(ins, acc)
		}
	} else {
		prev := alHead(acc)
		op1 := alHead(prev)
		__xar_case_k := op2
		switch __xar_case_k {
		case 0:
			return xaPeepO2EmitLbl(ins, acc, rem)
		case 1:
			return xaPeepO2EmitOp1(prev, op1, ins, acc, rem)
		case 2:
			return xaPeepO2EmitOp2(prev, op1, ins, acc, rem)
		case 3:
			return xaPeepO2EmitOp3(prev, op1, ins, acc, rem)
		case 4:
			return xaPeepO2EmitOp4(prev, op1, ins, acc, rem)
		case 11, 12:
			return xaPeepO2EmitAluRi(op2, prev, op1, ins, acc, rem)
		case 14:
			if (op1 == 1) {
				if ((alHead(alTail(prev)) == alHead(alTail(ins))) &&
					(alHead(alTail(prev)) == alHead(alTail(alTail(ins))))) {
					return xaPeepO2Emit(
						[]any{
							14,
							alHead(alTail(ins)),
							alHead(alTail(alTail(prev))),
							alHead(alTail(alTail(alTail(ins)))),
						},
						alTail(acc),
						rem,
					)
				} else {
					return xaPeepO2EmitCopy3(prev, ins, acc, rem)
				}
			} else if (op1 == 14) {
				return xaPeepO2FoldLea(prev, ins, 14, acc, rem)
			} else if ((op1 == 3) || (op1 == 142)) {
				ds := xaPeepO2DeadBeforeStore(prev, ins, acc, rem)
				if (ds == nil) {
					return alCons(ins, acc)
				} else {
					return ds
				}
			} else {
				return alCons(ins, acc)
			}
		case 16:
			if (op1 == 1) {
				return xaPeepO2EmitCopy3(prev, ins, acc, rem)
			} else if ((op1 == 3) || (op1 == 142)) {
				ds := xaPeepO2DeadBeforeStore(prev, ins, acc, rem)
				if (ds == nil) {
					return alCons(ins, acc)
				} else {
					return ds
				}
			} else {
				return alCons(ins, acc)
			}
		case 19:
			if (op1 == 18) {
				return xaPeepO2FoldPp(alHead(alTail(prev)), alHead(alTail(ins)), alTail(acc), rem)
			} else {
				return alCons(ins, acc)
			}
		case 31:
			if ((op1 == 31) && (alHead(alTail(prev)) == alHead(alTail(ins)))) {
				k := (alHead(alTail(alTail(prev))) & alHead(alTail(alTail(ins))))
				return xaPeepO2Emit([]any{31, alHead(alTail(ins)), k}, alTail(acc), rem)
			} else {
				return alCons(ins, acc)
			}
		case 34, 36:
			return xaPeepO2EmitShift(op2, prev, op1, ins, acc, rem)
		case 35:
			if alEqual(alHead(alTail(alTail(ins))), 0) {
				return acc
			} else {
				return alCons(ins, acc)
			}
		case 32, 33:
			if (alEqual(alHead(alTail(alTail(ins))), 0) &&
				alTruthy(xaPeepEflagsSafeNextP(xaPeepNextRealIns(rem)))) {
				return acc
			} else {
				return alCons(ins, acc)
			}
		default:
			return xaPeepO2EmitMisc(op2, prev, op1, ins, acc, rem)
		}
	}
}

// Drop redundant jumps/conditional branches immediately preceding their target label (even across align16).
func xaPeepO2EmitLbl(ins any, acc any, rem any) any {
	lbl := nth(1, ins)
	prev := alHead(acc)
	if alTruthy(xaO2BranchToP(prev, lbl)) {
		return xaPeepO2Emit(ins, alTail(acc), rem)
	} else if (((alHead(prev) == 51) || (alHead(prev) == 191) || (alHead(prev) == 267)) &&
		(!(alTail(acc) == nil)) &&
		alTruthy(xaO2BranchToP(alHead(alTail(acc)), lbl))) {
		return xaPeepO2Emit(ins, alCons(prev, alTail(alTail(acc))), rem)
	} else {
		return alCons(ins, acc)
	}
}

// Identify single-destination producer ops (mov/lea/mov-rrip) eligible for O2 3-instruction copy retargeting.
func xaPeepO2Copy3SrcP(op any) any {
	return ((op == 1) || (op == 2) || (op == 14) || (op == 4) || (op == 16))
}

// Retarget a producer instruction directly to the final destination register in O2 copy3 folding.
func xaPeepO2Copy3Rewrite(prev2 any, rc any) any {
	op2a := alHead(prev2)
	if ((op2a == 2) || (op2a == 14)) {
		return []any{op2a, rc, nth(2, prev2), nth(3, prev2)}
	} else {
		return []any{op2a, rc, nth(2, prev2)}
	}
}

// Identify register-immediate ALU/shift opcodes eligible for O2 `mov rA,rB; op rA,imm; mov rB,rA; kill rA` folding.
func xaPeepO2AluRiP(op any) any {
	return ((op == 11) ||
		(op == 12) ||
		(op == 31) ||
		(op == 32) ||
		(op == 33) ||
		(op == 34) ||
		(op == 35) ||
		(op == 36))
}

// O2 3/4-instruction window collapsing `prod rB; mov rC, rB; kill rB` into `prod rC`, and collapsing
// `mov rA, rB; alu-ri rA, imm; mov rB, rA; kill rA` directly into `alu-ri rB, imm` (exact same EFLAGS).
func xaPeepO2EmitCopy3(prev any, ins any, acc any, rem any) any {
	if ((!(alTail(acc) == nil)) && (alHead(prev) == 1)) {
		prev2 := alHead(alTail(acc))
		op2a := alHead(prev2)
		if (alTruthy(xaPeepO2Copy3SrcP(op2a)) &&
			(alHead(alTail(alTail(prev))) == alHead(alTail(prev2))) &&
			(!(alHead(alTail(prev)) == alHead(alTail(alTail(prev))))) &&
			alTruthy(xaO2OverwritesRegP(ins, alHead(alTail(prev2))))) {
			rc := alHead(alTail(prev))
			if ((op2a == 1) && (rc == alHead(alTail(alTail(prev2))))) {
				return xaPeepO2Emit(ins, alTail(alTail(acc)), rem)
			} else {
				return xaPeepO2Emit(ins, alCons(xaPeepO2Copy3Rewrite(prev2, rc), alTail(alTail(acc))), rem)
			}
		} else if (alTruthy(xaPeepO2AluRiP(op2a)) &&
			(alHead(alTail(alTail(prev))) == alHead(alTail(prev2))) &&
			(!(alHead(alTail(prev)) == alHead(alTail(alTail(prev))))) &&
			(!(alTail(alTail(acc)) == nil)) &&
			alTruthy(xaO2OverwritesRegP(ins, alHead(alTail(prev2))))) {
			prev3 := alHead(alTail(alTail(acc)))
			if ((alHead(prev3) == 1) &&
				(nth(1, prev3) == alHead(alTail(prev2))) &&
				(nth(2, prev3) == alHead(alTail(prev)))) {
				return xaPeepO2Emit(
					ins,
					alCons([]any{op2a, alHead(alTail(prev)), alHead(alTail(alTail(prev2)))}, alTail(alTail(alTail(acc)))),
					rem,
				)
			} else {
				return alCons(ins, acc)
			}
		} else {
			return alCons(ins, acc)
		}
	} else {
		return alCons(ins, acc)
	}
}

// O2 peephole rule canceling redundant/inverse mov-rr pairs or delegating to 3-instruction copy folding.
func xaPeepO2FoldMovmov(prev any, ins any, acc any, rem any) any {
	p1 := alHead(alTail(prev))
	p2 := alHead(alTail(alTail(prev)))
	i1 := alHead(alTail(ins))
	i2 := alHead(alTail(alTail(ins)))
	if ((p1 == i2) && (p2 == i1)) {
		return acc
	} else if (p1 == i1) {
		if (p2 == i2) {
			return acc
		} else if (!(i2 == i1)) {
			return xaPeepO2Emit(ins, alTail(acc), rem)
		} else {
			return alCons(ins, acc)
		}
	} else {
		return xaPeepO2EmitCopy3(prev, ins, acc, rem)
	}
}

// Fold push src; pop dst into nothing or mov-rr dst, src during O2 peephole.
func xaPeepO2FoldPp(src any, dst any, acc any, rem any) any {
	if (src == dst) {
		return acc
	} else {
		return xaPeepO2Emit([]any{1, dst, src}, acc, rem)
	}
}

// Combine dead-code elimination, jump threading and folding. Return (insts . t) on change, else nil.
// local
func xaPeepO2Loop(xs any, acc any, ftbl any, dead any, chg any) any {
	if (xs == nil) {
		if alTruthy(chg) {
			return alCons(reverse(acc), true)
		} else {
			return nil
		}
	} else {
		orig := alHead(xs)
		r1 := alTail(xs)
		op0 := alHead(orig)
		if alTruthy(dead) {
			if (op0 == 0) {
				a1 := xaPeepO2Emit(orig, acc, r1)
				return xaPeepO2Loop(
					r1,
					a1,
					ftbl,
					nil,
					alOr(
						chg,
						func() any {
							return (!(pairp(a1) && alEq(alHead(a1), orig) && alEq(alTail(a1), acc)))
						},
					),
				)
			} else if (((op0 >= 46) && (op0 <= 51)) || (op0 == 191) || (op0 == 267)) {
				return xaPeepO2Loop(r1, alCons(orig, acc), ftbl, true, chg)
			} else {
				return xaPeepO2Loop(r1, acc, ftbl, true, true)
			}
		} else {
			__xar_case_k := op0
			switch __xar_case_k {
			case 0, 2, 3, 4, 11, 12, 16, 19, 31, 32, 33:
				a1 := xaPeepO2Emit(orig, acc, r1)
				return xaPeepO2Loop(
					r1,
					a1,
					ftbl,
					nil,
					alOr(
						chg,
						func() any {
							return (!(pairp(a1) && alEq(alHead(a1), orig) && alEq(alTail(a1), acc)))
						},
					),
				)
			case 1:
				if (alHead(alTail(orig)) == alHead(alTail(alTail(orig)))) {
					return xaPeepO2Loop(r1, acc, ftbl, nil, true)
				} else {
					a1 := xaPeepO2Emit(orig, acc, r1)
					return xaPeepO2Loop(
						r1,
						a1,
						ftbl,
						nil,
						alOr(
							chg,
							func() any {
								return (!(pairp(a1) && alEq(alHead(a1), orig) && alEq(alTail(a1), acc)))
							},
						),
					)
				}
			case 14:
				i0 := func() any { if (alHead(alTail(alTail(alTail(orig)))) == 0) { return []any{1, alHead(alTail(orig)), alHead(alTail(alTail(orig)))} }; return orig }()
				if ((alHead(i0) == 1) && (alHead(alTail(i0)) == alHead(alTail(alTail(i0))))) {
					return xaPeepO2Loop(r1, acc, ftbl, nil, true)
				} else {
					a1 := xaPeepO2Emit(i0, acc, r1)
					return xaPeepO2Loop(
						r1,
						a1,
						ftbl,
						nil,
						alOr(
							chg,
							func() any {
								return (!(alEq(i0, orig) && pairp(a1) && alEq(alHead(a1), orig) && alEq(alTail(a1), acc)))
							},
						),
					)
				}
			case 34, 36:
				if alEqual(alHead(alTail(alTail(orig))), 0) {
					return xaPeepO2Loop(r1, acc, ftbl, nil, true)
				} else {
					a1 := xaPeepO2Emit(orig, acc, r1)
					return xaPeepO2Loop(
						r1,
						a1,
						ftbl,
						nil,
						alOr(
							chg,
							func() any {
								return (!(pairp(a1) && alEq(alHead(a1), orig) && alEq(alTail(a1), acc)))
							},
						),
					)
				}
			case 35:
				if alEqual(alHead(alTail(alTail(orig))), 0) {
					return xaPeepO2Loop(r1, acc, ftbl, nil, true)
				} else {
					return xaPeepO2Loop(r1, alCons(orig, acc), ftbl, nil, chg)
				}
			case 7, 8:
				ti := func() any { if (ftbl == nil) { return orig }; return xaO2ThreadInst(orig, ftbl) }()
				nchg := alOr(chg, func() any { return (!(alEq(ti, orig))) })
				return xaPeepO2Loop(r1, alCons(ti, acc), ftbl, true, nchg)
			case 5, 6:
				ti := func() any { if (ftbl == nil) { return orig }; return xaO2ThreadInst(orig, ftbl) }()
				nchg := alOr(chg, func() any { return (!(alEq(ti, orig))) })
				return xaPeepO2Loop(r1, alCons(ti, acc), ftbl, nil, nchg)
			case 21:
				return xaPeepO2Loop(r1, alCons(orig, acc), ftbl, true, chg)
			default:
				__xar_case_k_2 := op0
				switch __xar_case_k_2 {
				case 60:
					return xaPeepO2Loop(r1, alCons(orig, acc), ftbl, true, chg)
				case 79, 80:
					a1 := xaPeepO2Emit(orig, acc, r1)
					return xaPeepO2Loop(
						r1,
						a1,
						ftbl,
						nil,
						alOr(
							chg,
							func() any {
								return (!(pairp(a1) && alEq(alHead(a1), orig) && alEq(alTail(a1), acc)))
							},
						),
					)
				case 94:
					if (alHead(alTail(orig)) == alHead(alTail(alTail(orig)))) {
						return xaPeepO2Loop(r1, acc, ftbl, nil, true)
					} else {
						a1 := xaPeepO2Emit(orig, acc, r1)
						return xaPeepO2Loop(
							r1,
							a1,
							ftbl,
							nil,
							alOr(
								chg,
								func() any {
									return (!(pairp(a1) && alEq(alHead(a1), orig) && alEq(alTail(a1), acc)))
								},
							),
						)
					}
				default:
					return xaPeepO2Loop(r1, alCons(orig, acc), ftbl, nil, chg)
				}
			}
		}
	}
}

// Reuse the original forward list if no rewrite changed any instruction or its position.
// local
func xaPeepO2Run(insts any, ftbl any) any {
	res := xaPeepO2Loop(insts, nil, ftbl, nil, nil)
	if (res == nil) {
		return alCons(insts, nil)
	} else {
		return res
	}
}

// Runs one `-O2` IR peephole/jump-threading/DCE pass and returns `(insts . changed-p)` so `xa-peephole-o2` skips redundant passes.
func xaPeepO2PassChg(insts any) any {
	ftbl := xaO2BuildFwdLoop(insts, nil, 0)
	if alEq(ftbl, alSym("xa-need-norm")) {
		n := xaNormInstsLoop(insts, nil)
		return xaPeepO2Run(n, xaO2BuildFwdLoop(n, nil, 0))
	} else {
		return xaPeepO2Run(insts, ftbl)
	}
}

// Build the jump-threading table and execute one full O2 optimization pass over an IR stream.
func xaPeepO2Pass(insts any) any {
	return alHead(xaPeepO2PassChg(insts))
}

// Run two consecutive O2 peephole/threading/DCE passes so secondary simplifications converge (`-g` statement labels
// are kept out of their way by `xa-dws-peep`).
func xaPeepholeO2(insts any) any {
	if alTruthy(xaDwsIrMarkedP(insts)) {
		return xaDwsPeep(insts, true)
	} else {
		p1 := xaPeepO2PassChg(insts)
		if alTruthy(alTail(p1)) {
			return xaPeepO2Pass(alHead(p1))
		} else {
			return alHead(p1)
		}
	}
}

// Bitmask with bits 0..k-1 set: the GC slots a running count of k scans.
func xaGcdLowmask(k any) any {
	if (k <= 0) {
		return 0
	} else {
		return alWrap((alWrap(alShl(1, k)) - 1))
	}
}

// Count of slots needed to cover a slot mask: one plus the index of its highest set bit (0 when empty).
func xaGcdHibit(m any, i any) any {
	if (m == 0) {
		return i
	} else {
		return xaGcdHibit(alShr(m, 1), alWrap((i + 1)))
	}
}

// Memory operand of an IR instruction as (base disp width kind): kind 0 load, 1 validating 8-byte store,
// 2 other store, 3 read-modify-write, 4 lea, 5 indexed (disp/width unknown); nil when it has none.
func xaGcdMemop(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 2, 135, 143, 245, 38, 261:
		return []any{
			nth(2, ins),
			nth(3, ins),
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 2:
					return 8
				case 135, 261:
					return 4
				case 143, 245:
					return 2
				default:
					return 1
				}
			}(),
			0,
		}
	case 81, 95, 97, 106, 111, 114, 121, 126, 127, 134, 171:
		return []any{
			nth(2, ins),
			nth(3, ins),
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 106, 121, 127:
					return 32
				case 81, 97, 134, 171:
					return 16
				case 114, 126:
					return 4
				default:
					return 8
				}
			}(),
			0,
		}
	case 3:
		return []any{nth(1, ins), nth(2, ins), 8, 1}
	case 142:
		return []any{
			nth(1, ins),
			nth(2, ins),
			8,
			func() any { if (alEqual(nth(3, ins), 7) || ((nth(3, ins) & 7) == 0)) { return 1 }; return 2 }(),
		}
	case 39, 136, 144, 96, 98, 107, 115, 122, 128, 151:
		return []any{
			nth(1, ins),
			nth(2, ins),
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 39:
					return 1
				case 144:
					return 2
				case 136, 115:
					return 4
				case 96:
					return 8
				case 98, 151:
					return 16
				default:
					return 32
				}
			}(),
			2,
		}
	case 72, 73, 74:
		return []any{nth(1, ins), nth(2, ins), 8, 3}
	case 14:
		return []any{nth(2, ins), nth(3, ins), 0, 4}
	case 40, 42, 44, 187, 196, 197, 210, 120, 148, 246, 247:
		return []any{nth(2, ins), nil, nil, 5}
	case 41, 43, 45, 188, 190, 211, 248:
		return []any{nth(1, ins), nil, nil, 5}
	default:
		return nil
	}
}

// Register operand positions (excluding memory bases) of a known IR opcode, or 'unk for an opcode the pass does not model.
func xaGcdRegpos(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 5, 6, 7, 8, 9, 20, 21, 46, 47, 48, 49, 50, 51, 191, 267, 52, 53, 54, 55, 68, 75, 103, 104, 105, 142, 150, 186, 227, 228, 229, 230, 231, 232, 233, 234, 237, 243, 244:
		return nil
	case 1, 22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 56, 69, 77, 78, 189, 139, 163, 263:
		return []any{1, 2}
	case 4, 10, 11, 12, 13, 31, 32, 33, 34, 35, 36, 15, 16, 18, 19, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 238, 67, 70, 80, 84, 93, 132, 137, 183, 138, 207, 141, 177, 178, 235, 236, 260, 266, 271, 272:
		return []any{1}
	case 2, 14, 38, 135, 143, 245, 261:
		return []any{1}
	case 3, 39, 136, 144, 72, 73, 74:
		return []any{3}
	case 17, 71, 79, 92, 140, 259:
		return []any{2}
	case 40, 42, 44, 187, 120, 148, 246, 247:
		return []any{1, 3}
	case 196, 197, 210:
		return []any{3}
	case 211:
		return []any{2}
	case 41, 43, 45, 188, 190, 248:
		return []any{2, 3}
	case 76, 145:
		return []any{2, 3}
	case 81, 82, 83, 85, 86, 87, 88, 89, 90, 91, 94, 95, 96, 97, 98, 99, 100, 101, 102, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 133, 134, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 179, 180, 181, 184, 185, 192, 193, 194, 195, 198, 199, 200, 201, 202, 203, 204, 205, 206, 208, 209, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 239, 240, 241, 242, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 262, 264, 265, 268, 269, 270:
		return nil
	default:
		return alSym("unk")
	}
}

// True when register r occupies one of the given operand positions of ins.
func xaGcdRegAtP(ins any, poss any, r any) any {
	if (poss == nil) {
		return nil
	} else if alEqual(nth(alHead(poss), ins), r) {
		return true
	} else {
		return xaGcdRegAtP(ins, alTail(poss), r)
	}
}

// Slot mask of the rbp-relative byte range [lo, lo+w) inside the GC area of an n-slot frame, or -1 when the range
// touches the count header or straddles the GC area boundary (0 when it lies wholly outside the area).
func xaGcdRangeMask(lo any, w any, n any) any {
	hi := alWrap((lo + alWrap((func() any { if (w < 1) { return 1 }; return w }() - 1))))
	gclo := alWrap((-8 - alWrap((8 * n))))
	if (lo >= 0) {
		return 0
	} else if (hi < gclo) {
		return 0
	} else if (hi >= -8) {
		return -1
	} else if (lo < gclo) {
		return -1
	} else {
		ihi := alShr(alWrap((-9 - lo)), 3)
		ilo := alShr(alWrap((-9 - hi)), 3)
		return (xaGcdLowmask(alWrap((ihi + 1))) & (xaGcdLowmask(ilo) ^ -1))
	}
}

// True when ins may sit between a slot-address lea and the call that consumes it: a simple move/lea/store that
// neither reads nor overwrites any pending staged-pointer register.
func xaGcdWindowOkP(ins any, regs any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 4, 15, 16, 70:
		return (!(alTruthy(xaSysMemq(nth(1, ins), regs))))
	case 1:
		return ((!(alTruthy(xaSysMemq(nth(1, ins), regs)))) && (!(alTruthy(xaSysMemq(nth(2, ins), regs)))))
	case 2, 14:
		return ((!(alTruthy(xaSysMemq(nth(1, ins), regs)))) && (!(alTruthy(xaSysMemq(nth(2, ins), regs)))))
	case 3:
		return ((!(alTruthy(xaSysMemq(nth(1, ins), regs)))) && (!(alTruthy(xaSysMemq(nth(3, ins), regs)))))
	case 142:
		return (!(alTruthy(xaSysMemq(nth(1, ins), regs))))
	default:
		return nil
	}
}

// Caller-saved registers that may carry a staged-argument slot pointer into the call that consumes it.
func xaGcdScratchRegP(r any) any {
	return xaSysMemq(r, []any{0, 1, 2, 6, 7, 8, 9, 10, 11})
}

// Jump tables emitted to the data section, as label -> list of target labels (data entries in forward order).
func xaGcdJtables(ds any, cur any, acc any) any {
	if (ds == nil) {
		return acc
	} else if (alHead(alHead(ds)) == 0) {
		return xaGcdJtables(alTail(ds), nth(1, alHead(ds)), acc)
	} else if ((alHead(alHead(ds)) == 47) && (!(cur == nil))) {
		return xaGcdJtables(
			alTail(ds),
			cur,
			alPut(acc, cur, alCons(nth(1, alHead(ds)), func() any { if alHas(acc, cur) { return alGet(acc, cur) }; return nil }())),
		)
	} else {
		return xaGcdJtables(alTail(ds), nil, acc)
	}
}

// Data entries a function added to the module data accumulator: the prefix of CUR before OLD, in forward order.
func xaGcdNewData(cur any, old any, acc any) any {
	if ((cur == nil) || alEq(cur, old)) {
		return acc
	} else {
		return xaGcdNewData(alTail(cur), old, alCons(alHead(cur), acc))
	}
}

// Label pre-pass over the instruction chunks: (ids leas jmpr-p count), IDS numbering the function's labels 0, 1,
// ... in order (map label -> id), LEAS the labels materialized by lea-rip, JMPR-P whether it has an indirect jump,
// COUNT the number of label definitions (more than the size of IDS only if a label is defined twice).
func xaGcdLabelIds(xs any, chunks any, k any, ids any, leas any, jr any) any {
	if (xs == nil) {
		if (chunks == nil) {
			return []any{ids, leas, jr, k}
		} else {
			return xaGcdLabelIds(alHead(chunks), alTail(chunks), k, ids, leas, jr)
		}
	} else if alEq(alHead(alHead(xs)), 0) {
		return xaGcdLabelIds(
			alTail(xs),
			chunks,
			alWrap((k + 1)),
			alPut(ids, alHead(alTail(alHead(xs))), k),
			leas,
			jr,
		)
	} else if alEq(alHead(alHead(xs)), 15) {
		return xaGcdLabelIds(alTail(xs), chunks, k, ids, alCons(alHead(alTail(alTail(alHead(xs)))), leas), jr)
	} else if alEq(alHead(alHead(xs)), 60) {
		return xaGcdLabelIds(alTail(xs), chunks, k, ids, leas, true)
	} else {
		return xaGcdLabelIds(alTail(xs), chunks, k, ids, leas, jr)
	}
}

// Ids of the labels of a list that the function defines (address-taken code labels = possible landing pads).
func xaGcdLocalIds(ls any, ids any, acc any) any {
	if (ls == nil) {
		return acc
	} else if (alHas(ids, alHead(ls)) && (!(alTruthy(xaSysMemq(alGet(ids, alHead(ls)), acc))))) {
		return xaGcdLocalIds(alTail(ls), ids, alCons(alGet(ids, alHead(ls)), acc))
	} else {
		return xaGcdLocalIds(alTail(ls), ids, acc)
	}
}

// True when ins may disturb a jump-table dispatch register rb between its table load and the jmp-r: control flow,
// an opcode the pass does not model, or any use of rb as a register operand or memory base.
func xaGcdJtTouchP(ins any, rb any) any {
	op := alHead(ins)
	rp := xaGcdRegpos(op)
	mo := xaGcdMemop(ins)
	return alOr(
		xaSysMemq(op, []any{0, 5, 6, 7, 8, 9, 21, 46, 47, 48, 49, 59, 60}),
		func() any {
			return alOr(
				alEq(rp, alSym("unk")),
				func() any {
					return alOr(
						xaGcdRegAtP(ins, rp, rb),
						func() any {
							return ((!(mo == nil)) && alEqual(alHead(mo), rb))
						},
					)
				},
			)
		},
	)
}

// True when the instructions after a table load, up to K of them, reach the jmp-r JINS itself without disturbing rb.
func xaGcdJtGapOkP(xs any, jins any, rb any, k any) any {
	if (xs == nil) {
		return nil
	} else if alEq(alHead(xs), jins) {
		return true
	} else if ((k <= 0) || alTruthy(xaGcdJtTouchP(alHead(xs), rb))) {
		return nil
	} else {
		return xaGcdJtGapOkP(alTail(xs), jins, rb, alWrap((k - 1)))
	}
}

// True when TAIL (the instruction list from a lea-rip of a jump table) is exactly a dispatch through it ending at the
// jmp-r JINS: lea-rip rA, table; mov rB, [rA + idx*8]; up to two instructions that leave rB alone; jmp-r rB.
func xaGcdJtMatchP(tail any, jins any) any {
	lea := alHead(tail)
	ld := func() any { if pairp(alTail(tail)) { return alHead(alTail(tail)) }; return nil }()
	return alAnd(
		pairp(ld),
		func() any {
			return alAnd(
				alEq(alHead(lea), 15),
				func() any {
					return alAnd(
						alEq(alHead(ld), 44),
						func() any {
							return alAnd(
								alEqual(nth(2, ld), nth(1, lea)),
								func() any {
									return alAnd(
										alEqual(nth(1, ld), nth(1, jins)),
										func() any {
											return xaGcdJtGapOkP(alTail(alTail(tail)), jins, nth(1, jins), 2)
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
}

// Ids of a jump table's targets, or 'all when a target is not a label of this function.
func xaGcdTableIds(ls any, ids any, acc any) any {
	if (ls == nil) {
		return acc
	} else if alHas(ids, alHead(ls)) {
		return xaGcdTableIds(alTail(ls), ids, alCons(alGet(ids, alHead(ls)), acc))
	} else {
		return alSym("all")
	}
}

// Flush the pending GC slot effects as an event.
func xaGcdFlush(gen any, kill any, evs any) any {
	if ((gen == 0) && (kill == 0)) {
		return evs
	} else {
		return alCons([]any{0, gen, kill}, evs)
	}
}

// Effect of an rbp-based memory operand (base disp width kind) or 'bail: (gen kill st).
func xaGcdFwdRbp(ins any, i any, mo any, gen any, kill any, st any) any {
	m := xaGcdRangeMask(nth(1, mo), nth(2, mo), alVecRef(st, 2))
	knd := nth(3, mo)
	pregs := alVecRef(st, 5)
	if alTruthy(alVecRef(st, 4)) {
		return alSym("bail")
	} else if (knd == 5) {
		return alSym("bail")
	} else if (m < 0) {
		return alSym("bail")
	} else if (m == 0) {
		return []any{gen, kill, st}
	} else if ((!(pregs == nil)) && (!(knd == 4))) {
		return alSym("bail")
	} else if (knd == 0) {
		return []any{(gen | (m & (kill ^ -1))), kill, st}
	} else if ((knd == 1) && ((nth(1, mo) & 7) == 0) && (m == (m & alWrap((0 - m))))) {
		return []any{gen, (kill | m), st}
	} else if ((knd == 4) &&
		alTruthy(xaGcdScratchRegP(nth(1, ins))) &&
		(!(alTruthy(xaSysMemq(nth(1, ins), pregs))))) {
		return []any{
			gen,
			kill,
			alPut(alPut(func() any { if (pregs == nil) { return alPut(st, 11, i) }; return st }(), 5, alCons(nth(1, ins), pregs)), 6, (alVecRef(st, 6) | xaGcdLowmask(xaGcdHibit(m, 0)))),
		}
	} else {
		return alSym("bail")
	}
}

// Effect of any other instruction (register operands, memory operands, lea-rip) or 'bail: (gen kill st).
func xaGcdFwdMem(ins any, i any, gen any, kill any, st any) any {
	rp := xaGcdRegpos(alHead(ins))
	pregs := alVecRef(st, 5)
	if alEq(rp, alSym("unk")) {
		return alSym("bail")
	} else if alTruthy(xaGcdRegAtP(ins, rp, 5)) {
		return alSym("bail")
	} else if ((!(pregs == nil)) && (!(alTruthy(xaGcdWindowOkP(ins, pregs))))) {
		return alSym("bail")
	} else if alEq(alHead(ins), 15) {
		return []any{gen, kill, alPut(st, 7, nth(2, ins))}
	} else {
		mo := xaGcdMemop(ins)
		if (mo == nil) {
			return []any{gen, kill, st}
		} else if alEq(alHead(mo), 4) {
			if ((nth(3, mo) == 4) && alTruthy(alVecRef(st, 4))) {
				return []any{gen, kill, st}
			} else {
				return alSym("bail")
			}
		} else if alEq(alHead(mo), 5) {
			return xaGcdFwdRbp(ins, i, mo, gen, kill, st)
		} else {
			return []any{gen, kill, st}
		}
	}
}

// Generic forward step through xa-gcd-fwd-mem.
func xaGcdFwdGen(xs any, i any, gen any, kill any, evs any, st any) any {
	r := xaGcdFwdMem(alHead(xs), i, gen, kill, st)
	if alEq(r, alSym("bail")) {
		return alSym("bail")
	} else if alEq(alHead(alHead(xs)), 15) {
		return xaGcdFwd(alTail(xs), alWrap((i + 1)), nth(0, r), nth(1, r), evs, alPut(nth(2, r), 8, xs))
	} else {
		return xaGcdFwd(alTail(xs), alWrap((i + 1)), nth(0, r), nth(1, r), evs, nth(2, r))
	}
}

// Close a block at an exit: flush, emit the exit event and leave frame-dead mode (no staged pointer may be pending).
func xaGcdFwdExit(xs any, i any, gen any, kill any, evs any, st any) any {
	if (!(alVecRef(st, 5) == nil)) {
		return alSym("bail")
	} else {
		return xaGcdFwd(
			alTail(xs),
			alWrap((i + 1)),
			0,
			0,
			alCons([]any{4}, xaGcdFlush(gen, kill, evs)),
			func() any { if alTruthy(alVecRef(st, 4)) { return alPut(st, 4, nil) }; return st }(),
		)
	}
}

// Forward validation pass over the instruction chunks: checks every rbp use, records GC slot effects, labels,
// branches, calls and exits as reversed events. Returns (events . instruction-count) or 'bail. Code after the
// epilogue's mov rsp, rbp may only pop rbp, use non-rbp operands and leave the function.
func xaGcdFwd(xs any, i any, gen any, kill any, evs any, st any) any {
	if (xs == nil) {
		more := alVecRef(st, 9)
		if (!(more == nil)) {
			return xaGcdFwd(alHead(more), i, gen, kill, evs, alPut(st, 9, alTail(more)))
		} else if ((!(alVecRef(st, 5) == nil)) || alTruthy(alVecRef(st, 4))) {
			return alSym("bail")
		} else {
			return alCons(xaGcdFlush(gen, kill, evs), i)
		}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 10, 11, 12, 13, 31, 32, 33, 34, 35, 36, 4, 61, 62, 63, 64, 65, 66, 238, 57, 58, 67, 18, 20, 70, 137, 183, 138, 207, 266:
			if (alEq(alHead(alTail(ins)), 5) || (!(alVecRef(st, 5) == nil))) {
				return xaGcdFwdGen(xs, i, gen, kill, evs, st)
			} else {
				return xaGcdFwd(alTail(xs), alWrap((i + 1)), gen, kill, evs, st)
			}
		case 22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 56, 69, 77, 78, 189, 139, 163, 263:
			if (alEq(alHead(alTail(ins)), 5) ||
				alEq(alHead(alTail(alTail(ins))), 5) ||
				(!(alVecRef(st, 5) == nil))) {
				return xaGcdFwdGen(xs, i, gen, kill, evs, st)
			} else {
				return xaGcdFwd(alTail(xs), alWrap((i + 1)), gen, kill, evs, st)
			}
		case 2:
			b := alHead(alTail(alTail(ins)))
			if (alEq(b, 5) &&
				(alVecRef(st, 5) == nil) &&
				(!(alTruthy(alVecRef(st, 4)))) &&
				(!(alEq(alHead(alTail(ins)), 5)))) {
				m := xaGcdRangeMask(nth(3, ins), 8, alVecRef(st, 2))
				if (m == 0) {
					return xaGcdFwd(alTail(xs), alWrap((i + 1)), gen, kill, evs, st)
				} else if (m > 0) {
					return xaGcdFwd(alTail(xs), alWrap((i + 1)), (gen | (m & (kill ^ -1))), kill, evs, st)
				} else {
					return alSym("bail")
				}
			} else if (alEq(b, 5) || alEq(b, 4) || alEq(alHead(alTail(ins)), 5) || (!(alVecRef(st, 5) == nil))) {
				return xaGcdFwdGen(xs, i, gen, kill, evs, st)
			} else {
				return xaGcdFwd(alTail(xs), alWrap((i + 1)), gen, kill, evs, st)
			}
		case 3:
			b := alHead(alTail(ins))
			if (alEq(b, 5) &&
				(alVecRef(st, 5) == nil) &&
				(!(alTruthy(alVecRef(st, 4)))) &&
				(!(alEq(nth(3, ins), 5)))) {
				m := xaGcdRangeMask(nth(2, ins), 8, alVecRef(st, 2))
				if (m == 0) {
					return xaGcdFwd(alTail(xs), alWrap((i + 1)), gen, kill, evs, st)
				} else if ((m > 0) && ((nth(2, ins) & 7) == 0)) {
					return xaGcdFwd(alTail(xs), alWrap((i + 1)), gen, (kill | m), evs, st)
				} else {
					return alSym("bail")
				}
			} else if (alEq(b, 5) || alEq(b, 4) || alEq(nth(3, ins), 5) || (!(alVecRef(st, 5) == nil))) {
				return xaGcdFwdGen(xs, i, gen, kill, evs, st)
			} else {
				return xaGcdFwd(alTail(xs), alWrap((i + 1)), gen, kill, evs, st)
			}
		case 0:
			if (alTruthy(alVecRef(st, 4)) || (!(alVecRef(st, 5) == nil))) {
				return alSym("bail")
			} else {
				return xaGcdFwd(
					alTail(xs),
					alWrap((i + 1)),
					0,
					0,
					alCons([]any{1, alGet(alVecRef(st, 0), alHead(alTail(ins))), i}, xaGcdFlush(gen, kill, evs)),
					st,
				)
			}
		case 5, 6:
			id := alGet(alVecRef(st, 0), nth(2, ins))
			if (alTruthy(alVecRef(st, 4)) || (!(alVecRef(st, 5) == nil))) {
				return alSym("bail")
			} else if (!(id == nil)) {
				return xaGcdFwd(
					alTail(xs),
					alWrap((i + 1)),
					0,
					0,
					alCons([]any{2, id, i}, xaGcdFlush(gen, kill, evs)),
					st,
				)
			} else if alTruthy(alVecRef(st, 1)) {
				return xaGcdFwd(
					alTail(xs),
					alWrap((i + 1)),
					0,
					0,
					alCons([]any{7, i, 0}, xaGcdFlush(gen, kill, evs)),
					st,
				)
			} else {
				return xaGcdFwd(alTail(xs), alWrap((i + 1)), 0, 0, alCons([]any{8}, xaGcdFlush(gen, kill, evs)), st)
			}
		case 7, 8:
			id := alGet(alVecRef(st, 0), alHead(alTail(ins)))
			if (!(alVecRef(st, 5) == nil)) {
				return alSym("bail")
			} else if (!(id == nil)) {
				if alTruthy(alVecRef(st, 4)) {
					return alSym("bail")
				} else {
					return xaGcdFwd(
						alTail(xs),
						alWrap((i + 1)),
						0,
						0,
						alCons([]any{3, id, i}, xaGcdFlush(gen, kill, evs)),
						st,
					)
				}
			} else if (alTruthy(alVecRef(st, 1)) && (!(alTruthy(alVecRef(st, 4))))) {
				return xaGcdFwd(
					alTail(xs),
					alWrap((i + 1)),
					0,
					0,
					alCons([]any{4}, alCons([]any{7, i, 1}, xaGcdFlush(gen, kill, evs))),
					st,
				)
			} else {
				return xaGcdFwdExit(xs, i, gen, kill, evs, st)
			}
		case 60:
			if ((!(alVecRef(st, 5) == nil)) || alEq(alHead(alTail(ins)), 5)) {
				return alSym("bail")
			} else if alTruthy(alVecRef(st, 4)) {
				return xaGcdFwdExit(xs, i, gen, kill, evs, st)
			} else {
				tl := alVecRef(st, 7)
				jt := alVecRef(st, 10)
				tids := func() any {
					if ((!(tl == nil)) &&
						pairp(alVecRef(st, 8)) &&
						alHas(jt, tl) &&
						alTruthy(xaGcdJtMatchP(alVecRef(st, 8), ins))) {
						return xaGcdTableIds(alGet(jt, tl), alVecRef(st, 0), nil)
					} else {
						return alSym("all")
					}
				}()
				return xaGcdFwd(
					alTail(xs),
					alWrap((i + 1)),
					0,
					0,
					alCons([]any{5, tids, i}, xaGcdFlush(gen, kill, evs)),
					st,
				)
			}
		case 9, 59:
			if alTruthy(alVecRef(st, 4)) {
				return alSym("bail")
			} else if (alEq(op, 59) && alEq(alHead(alTail(ins)), 5)) {
				return alSym("bail")
			} else {
				sp := func() any { if (alEq(op, 9) && alHas(alVecRef(st, 3), alHead(alTail(ins)))) { return 2 }; return 1 }()
				return xaGcdFwd(
					alTail(xs),
					alWrap((i + 1)),
					0,
					0,
					alCons([]any{
						6,
						i,
						alVecRef(st, 6),
						sp,
						func() any { if (alVecRef(st, 5) == nil) { return i }; return alVecRef(st, 11) }(),
					}, xaGcdFlush(gen, kill, evs)),
					func() any { if (alVecRef(st, 5) == nil) { return st }; return alPut(alPut(st, 5, nil), 6, 0) }(),
				)
			}
		case 21:
			if alTruthy(alVecRef(st, 4)) {
				return xaGcdFwdExit(xs, i, gen, kill, evs, st)
			} else {
				return alSym("bail")
			}
		case 46, 47, 48, 49:
			if alTruthy(alVecRef(st, 4)) {
				return alSym("bail")
			} else {
				return xaGcdFwdExit(xs, i, gen, kill, evs, st)
			}
		case 1:
			if (alEq(alHead(alTail(ins)), 4) && alEq(alHead(alTail(alTail(ins))), 5)) {
				if (alTruthy(alVecRef(st, 4)) || (!(alVecRef(st, 5) == nil))) {
					return alSym("bail")
				} else {
					return xaGcdFwd(
						alTail(xs),
						alWrap((i + 1)),
						0,
						0,
						alCons([]any{4}, xaGcdFlush(gen, kill, evs)),
						alPut(st, 4, true),
					)
				}
			} else if (alEq(alHead(alTail(ins)), 5) ||
				alEq(alHead(alTail(alTail(ins))), 5) ||
				(!(alVecRef(st, 5) == nil))) {
				return xaGcdFwdGen(xs, i, gen, kill, evs, st)
			} else {
				return xaGcdFwd(alTail(xs), alWrap((i + 1)), gen, kill, evs, st)
			}
		case 19:
			if alEq(alHead(alTail(ins)), 5) {
				if alTruthy(alVecRef(st, 4)) {
					return xaGcdFwd(alTail(xs), alWrap((i + 1)), gen, kill, evs, st)
				} else {
					return alSym("bail")
				}
			} else {
				return xaGcdFwdGen(xs, i, gen, kill, evs, st)
			}
		default:
			return xaGcdFwdGen(xs, i, gen, kill, evs, st)
		}
	}
}

// Live-in of label id t while walking backward: this pass's value when the label was already visited and is
// near (CUR lists the visited labels k, k+1, ... in order), else -1 - (the previous pass's value), flagging staleness.
func xaGcdLv(t1 any, k any, cur any, old any) any {
	d := alWrap((t1 - k))
	if ((d >= 0) && (d < 48)) {
		return nth(d, cur)
	} else {
		return alWrap((-1 - alVecRef(old, t1)))
	}
}

// Union of the live-ins of a list of label ids as (mask . stale-p).
func xaGcdLvUnion(ts any, k any, cur any, old any, acc any, stale any) any {
	if (ts == nil) {
		return alCons(acc, stale)
	} else {
		v := xaGcdLv(alHead(ts), k, cur, old)
		if (v < 0) {
			return xaGcdLvUnion(alTail(ts), k, cur, old, (acc | alWrap((-1 - v))), true)
		} else {
			return xaGcdLvUnion(alTail(ts), k, cur, old, (acc | v), stale)
		}
	}
}

// List of label ids 0..n-1.
func xaGcdIota(n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaGcdIota(alWrap((n - 1)), alCons(alWrap((n - 1)), acc))
	}
}

// Backward state vector: 0 old (previous pass values), 1 handler ids, 2 n labels, 3 changed-p, 4 stale-p.
// One backward liveness pass over the reversed events. LIVE is the GC slot set live at the current point, K the id
// of the nearest following label (its block region), CUR this pass's label values. Records every GC safepoint as
// (vec idx live-after region ins) in program order, INS the index its count store goes before. Returns (vec cur entry-live records changed-p stale-p).
func xaGcdBwd(evs any, live any, k any, cur any, recs any, bs any) any {
	if (evs == nil) {
		return []any{cur, live, recs, alVecRef(bs, 3), alVecRef(bs, 4)}
	} else {
		e := alHead(evs)
		tag := alVecRef(e, 0)
		__xar_case_k := tag
		switch __xar_case_k {
		case 0:
			return xaGcdBwd(alTail(evs), (alVecRef(e, 1) | (live & (alVecRef(e, 2) ^ -1))), k, cur, recs, bs)
		case 1:
			id := alVecRef(e, 1)
			return xaGcdBwd(
				alTail(evs),
				live,
				id,
				alCons(live, cur),
				recs,
				func() any { if (alTruthy(alVecRef(bs, 3)) || (live == alVecRef(alVecRef(bs, 0), id))) { return bs }; return alPut(bs, 3, true) }(),
			)
		case 2, 3:
			v := xaGcdLv(alVecRef(e, 1), k, cur, alVecRef(bs, 0))
			return xaGcdBwd(
				alTail(evs),
				(func() any { if (tag == 2) { return live }; return 0 }() | func() any { if (v < 0) { return alWrap((-1 - v)) }; return v }()),
				k,
				cur,
				recs,
				func() any { if ((v < 0) && (!(alTruthy(alVecRef(bs, 4))))) { return alPut(bs, 4, true) }; return bs }(),
			)
		case 4:
			return xaGcdBwd(alTail(evs), 0, k, cur, recs, bs)
		case 5:
			u := xaGcdLvUnion(
				func() any { if alEq(alVecRef(e, 1), alSym("all")) { return xaGcdIota(alVecRef(bs, 2), nil) }; return alVecRef(e, 1) }(),
				k,
				cur,
				alVecRef(bs, 0),
				0,
				nil,
			)
			return xaGcdBwd(
				alTail(evs),
				alHead(u),
				k,
				cur,
				recs,
				func() any { if (alTruthy(alTail(u)) && (!(alTruthy(alVecRef(bs, 4))))) { return alPut(bs, 4, true) }; return bs }(),
			)
		case 6:
			hu := func() any { if (alVecRef(bs, 1) == nil) { return alCons(0, nil) }; return xaGcdLvUnion(alVecRef(bs, 1), k, cur, alVecRef(bs, 0), 0, nil) }()
			la := ((live | alVecRef(e, 2)) | alHead(hu))
			bs1 := func() any { if (alTruthy(alTail(hu)) && (!(alTruthy(alVecRef(bs, 4))))) { return alPut(bs, 4, true) }; return bs }()
			return xaGcdBwd(
				alTail(evs),
				la,
				k,
				cur,
				func() any { if alEq(alVecRef(e, 3), 1) { return alCons([]any{alVecRef(e, 1), la, k, alVecRef(e, 4)}, recs) }; return recs }(),
				bs1,
			)
		case 7:
			hu := xaGcdLvUnion(alVecRef(bs, 1), k, cur, alVecRef(bs, 0), 0, nil)
			la := (func() any { if alEq(alVecRef(e, 2), 0) { return live }; return 0 }() | alHead(hu))
			bs1 := func() any { if (alTruthy(alTail(hu)) && (!(alTruthy(alVecRef(bs, 4))))) { return alPut(bs, 4, true) }; return bs }()
			return xaGcdBwd(
				alTail(evs),
				la,
				k,
				cur,
				alCons([]any{alVecRef(e, 1), la, k, alVecRef(e, 1)}, recs),
				bs1,
			)
		default:
			return xaGcdBwd(alTail(evs), live, k, cur, recs, bs)
		}
	}
}

// Iterate backward passes to a fixed point; returns (entry-live . records) or nil after 40 passes.
func xaGcdSolve(evs any, nl any, hids any, old any, n any) any {
	if (n > 40) {
		return nil
	} else {
		r := xaGcdBwd(evs, 0, nl, nil, nil, []any{old, hids, nl, nil, nil})
		if (alTruthy(alVecRef(r, 3)) && alTruthy(alVecRef(r, 4))) {
			return xaGcdSolve(evs, nl, hids, alApply(vec, alVecRef(r, 0)), alWrap((n + 1)))
		} else {
			return alCons(alVecRef(r, 1), alVecRef(r, 2))
		}
	}
}

// List of k zeros.
func xaGcdZeros(k any, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaGcdZeros(alWrap((k - 1)), alCons(0, acc))
	}
}

// Mask of GC slots unconditionally written (and never read before written) in the entry straight-line prefix
// before the first label, branch, exit, or safepoint. `evs` is in reverse program order, so the entry prefix
// is the final contiguous run of tag-0 `(vec 0 gen kill)` events.
func xaGcdEntryKill(evs any, gen any, kill any) any {
	if (evs == nil) {
		return (kill & (gen ^ -1))
	} else {
		e := alHead(evs)
		if (alVecRef(e, 0) == 0) {
			return xaGcdEntryKill(
				alTail(evs),
				(alVecRef(e, 1) | (gen & (alVecRef(e, 2) ^ -1))),
				(kill | alVecRef(e, 2)),
			)
		} else {
			return xaGcdEntryKill(alTail(evs), 0, 0)
		}
	}
}

// Decide the count stores over the GC safepoint records in program order. BASE here is the count floor F: the
// count in [rbp-8] never drops below it and slots below it stay valid (filled by the prologue or entry prefix, always
// scanned). The count known to be in [rbp-8] is F at every block region start (label) and the stored need after each
// store; a safepoint whose live slots reach past it stores its need (F or one past its highest live slot) after
// nil-filling every dead slot between `l1` and `nd` (slots < `l1` were already scanned at every earlier safepoint in
// this straight-line region, while slots >= `l1` may hold stale pointers from an earlier GC and must be nil-filled).
func xaGcdDecide(recs any, l any, rg any, base any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else {
		rc := alHead(recs)
		l1 := func() any { if alEq(alVecRef(rc, 2), rg) { return l }; return base }()
		le := alVecRef(rc, 1)
		h := xaGcdHibit(le, 0)
		nd := func() any { if (h > base) { return h }; return base }()
		if (l1 >= nd) {
			return xaGcdDecide(alTail(recs), l1, alVecRef(rc, 2), base, acc)
		} else {
			return xaGcdDecide(
				alTail(recs),
				nd,
				alVecRef(rc, 2),
				base,
				alCons([]any{alVecRef(rc, 3), (xaGcdLowmask(nd) & ((le | xaGcdLowmask(l1)) ^ -1)), nd}, acc),
			)
		}
	}
}

// Prepend nil stores for every slot in mask m (slot i lives at [rbp-16-8i]) onto a reversed accumulator.
func xaGcdEmitFills(m any, i any, acc any) any {
	if (m == 0) {
		return acc
	} else if ((m & 1) == 1) {
		return xaGcdEmitFills(
			alShr(m, 1),
			alWrap((i + 1)),
			alCons([]any{142, 5, alWrap((-16 - alWrap((8 * i)))), 7}, acc),
		)
	} else {
		return xaGcdEmitFills(alShr(m, 1), alWrap((i + 1)), acc)
	}
}

// Instruction indices of the labels, in id order (label events arrive in reverse program order, highest id first).
func xaGcdLabelPos(evs any, acc any) any {
	if (evs == nil) {
		return acc
	} else if alEq(alVecRef(alHead(evs), 0), 1) {
		return xaGcdLabelPos(alTail(evs), alCons(alVecRef(alHead(evs), 2), acc))
	} else {
		return xaGcdLabelPos(alTail(evs), acc)
	}
}

// Smallest index among label ids TS whose position is at or before instruction i, or -1.
func xaGcdMinBack(ts any, pos any, i any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		q := alVecRef(pos, alHead(ts))
		return xaGcdMinBack(
			alTail(ts),
			pos,
			i,
			func() any { if ((q <= i) && ((acc < 0) || (q < acc))) { return q }; return acc }(),
		)
	}
}

// Back-edge intervals (start . end) of the event CFG: a local jump, jump-table jump (any label for 'all) or, with
// landing pads HIDS, a safepoint that may reach a label at or before it closes a possible cycle [start, end].
func xaGcdBackEdges(evs any, pos any, hids any, all any, acc any) any {
	if (evs == nil) {
		return acc
	} else {
		e := alHead(evs)
		tag := alVecRef(e, 0)
		b := func() any {
			__xar_case_k := tag
			switch __xar_case_k {
			case 2, 3:
				if (alVecRef(pos, alVecRef(e, 1)) <= alVecRef(e, 2)) {
					return alVecRef(pos, alVecRef(e, 1))
				} else {
					return -1
				}
			case 5:
				return xaGcdMinBack(
					func() any { if alEq(alVecRef(e, 1), alSym("all")) { return all }; return alVecRef(e, 1) }(),
					pos,
					alVecRef(e, 2),
					-1,
				)
			case 6, 7:
				if (hids == nil) {
					return -1
				} else {
					return xaGcdMinBack(hids, pos, alVecRef(e, 1), -1)
				}
			default:
				return -1
			}
		}()
		return xaGcdBackEdges(
			alTail(evs),
			pos,
			hids,
			all,
			func() any { if (b < 0) { return acc }; return alCons(alCons(b, func() any { if (tag >= 6) { return alVecRef(e, 1) }; return alVecRef(e, 2) }()), acc) }(),
		)
	}
}

// True when position q starts a back-edge interval closed from hot code (before COLD): a loop head label. Jumps
// from the out-of-line slow paths back into the body are returns from rare paths, not loops.
func xaGcdLoopHeadP(q any, ivs any, cold any) any {
	if (ivs == nil) {
		return nil
	} else if ((alHead(alHead(ivs)) == q) && (alTail(alHead(ivs)) < cold)) {
		return true
	} else {
		return xaGcdLoopHeadP(q, alTail(ivs), cold)
	}
}

// Largest count needed by a hot GC safepoint record (before instruction COLD) in a loop head's block region (the
// label opening its region is a back-edge target, so it runs on every iteration that passes the head), at least M.
// Those needs become the count floor set once by the prologue instead of count stores repeated per iteration;
// safepoints elsewhere in a loop (one arm of a dispatch, slow paths) keep count stores on their own paths.
func xaGcdLoopFloor(recs any, cold any, ivs any, pos any, m any) any {
	if (recs == nil) {
		return m
	} else {
		rc := alHead(recs)
		h := xaGcdHibit(alVecRef(rc, 1), 0)
		k := alVecRef(rc, 2)
		return xaGcdLoopFloor(
			alTail(recs),
			cold,
			ivs,
			pos,
			func() any {
				if ((h > m) &&
					(alVecRef(rc, 0) < cold) &&
					(k > 0) &&
					alTruthy(xaGcdLoopHeadP(alVecRef(pos, alWrap((k - 1))), ivs, cold))) {
					return h
				} else {
					return m
				}
			}(),
		)
	}
}

// True when some GC safepoint record needs more than M slots.
func xaGcdNeedsAboveP(recs any, m any) any {
	if (recs == nil) {
		return nil
	} else if (xaGcdHibit(alVecRef(alHead(recs), 1), 0) > m) {
		return true
	} else {
		return xaGcdNeedsAboveP(alTail(recs), m)
	}
}

// Push the instruction chunks onto the reversed accumulator ACC (the caller's code buffer), each planned
// safepoint preceded by its nil fills and its count store.
func xaGcdRewrite(xs any, chunks any, i any, plan any, acc any) any {
	if (xs == nil) {
		if (chunks == nil) {
			return acc
		} else {
			return xaGcdRewrite(alHead(chunks), alTail(chunks), i, plan, acc)
		}
	} else if (plan == nil) {
		return xaGcdRewrite(nil, chunks, i, plan, xaRevPrepend(xs, acc))
	} else if (i == alHead(alHead(plan))) {
		p := alHead(plan)
		return xaGcdRewrite(
			alTail(xs),
			chunks,
			alWrap((i + 1)),
			alTail(plan),
			alCons(alHead(xs), alCons([]any{142, 5, -8, nth(2, p)}, xaGcdEmitFills(nth(1, p), 0, acc))),
		)
	} else {
		return xaGcdRewrite(alTail(xs), chunks, alWrap((i + 1)), plan, alCons(alHead(xs), acc))
	}
}

// Entry point. CHUNKS: a counted function's instructions after its prologue, as a list of forward instruction lists
// (numeric opcodes; anything else makes the pass decline); NS: its GC slot count (slot i at [rbp-16-8i]); BASE:
// slots 0..BASE-1 the prologue always fills (saved callee roots); DNEW/DOLD: the module data accumulator after and
// before the function was compiled (its jump tables are the data entries in between, read only when it has an
// indirect jump); NOGC: call targets that can neither collect nor unwind (map label -> t, nil = none); COLD: index of the first
// instruction of the out-of-line cold code (slow paths), or a huge number. Returns (initmask plan count) for
// xa-gcd-rewrite, or nil when the pass does not apply (keep the full nil-filling prologue). COUNT, the count the
// prologue pushes, is the floor F: the largest need of the hot-code safepoints that may repeat inside a loop (BASE
// when none). INITMASK = every non-base slot below F plus the slots read before written; PLAN = the count stores
// raising the count above F where needed. nil when F = NS (that is the full prologue). In a function that
// materializes the address of one of its own labels (a catch landing pad), every call and external jump may also
// enter every such label.
// Extended entry point returning `(initmask plan count ekill)` or nil when the pass declines (`ekill` is the entry
// straight-line unconditionally-written slot mask, valid only for suppressing prologue nil-fills below the floor).
func xaGcdRunEx(chunks any, ns any, base any, dnew any, dold any, nogc any, cold any) any {
	if ((ns <= base) || (ns > 50) || (chunks == nil)) {
		return nil
	} else {
		lp := xaGcdLabelIds(alHead(chunks), alTail(chunks), 0, map[any]any{}, nil, nil)
		ids := alHead(lp)
		hids := xaGcdLocalIds(nth(1, lp), ids, nil)
		jt := func() any { if alTruthy(nth(2, lp)) { return xaGcdJtables(xaGcdNewData(dnew, dold, nil), nil, map[any]any{}) }; return map[any]any{} }()
		st0 := []any{
			ids,
			(!(hids == nil)),
			ns,
			func() any { if (nogc == nil) { return map[any]any{} }; return nogc }(),
			nil,
			nil,
			0,
			nil,
			nil,
			alTail(chunks),
			jt,
			0,
		}
		fw := xaGcdFwd(alHead(chunks), 0, 0, 0, nil, st0)
		if (alEq(fw, alSym("bail")) || (!(nth(3, lp) == alLen(ids)))) {
			return nil
		} else {
			nl := alLen(ids)
			sol := xaGcdSolve(alHead(fw), nl, hids, alApply(vec, xaGcdZeros(nl, nil)), 0)
			if (sol == nil) {
				return nil
			} else {
				fl := func() any {
					if (!(alTruthy(xaGcdNeedsAboveP(alTail(sol), base)))) {
						return base
					} else {
						pos := alApply(vec, xaGcdLabelPos(alHead(fw), nil))
						return xaGcdLoopFloor(
							alTail(sol),
							cold,
							xaGcdBackEdges(alHead(fw), pos, hids, xaGcdIota(nl, nil), nil),
							pos,
							base,
						)
					}
				}()
				ekill := func() any { if (fl <= base) { return 0 }; return xaGcdEntryKill(alHead(fw), 0, 0) }()
				initm := (((xaGcdLowmask(fl) & (ekill ^ -1)) | alHead(sol)) & (xaGcdLowmask(base) ^ -1))
				fullm := (xaGcdLowmask(ns) & (xaGcdLowmask(base) ^ -1))
				if ((fl >= ns) && (initm == fullm)) {
					return nil
				} else {
					return []any{
						initm,
						func() any { if (fl >= ns) { return nil }; return xaGcdDecide(alTail(sol), fl, -1, fl, nil) }(),
						fl,
						ekill,
					}
				}
			}
		}
	}
}

// Public 3-tuple entry point returning `(initmask plan count)` or nil (see `xa-gcd-run-ex`).
func xaGcdRun(chunks any, ns any, base any, dnew any, dold any, nogc any, cold any) any {
	r := xaGcdRunEx(chunks, ns, base, dnew, dold, nogc, cold)
	if (r == nil) {
		return nil
	} else {
		return []any{nth(0, r), nth(1, r), nth(2, r)}
	}
}

// Format a [base +/- disp] memory operand in Intel-syntax GAS assembly.
func xaGasMem(base int64, disp int64) string {
	bn := xaRegName(base)
	if alEqual(disp, 0) {
		return xaCat3("[", bn, "]")
	} else if (disp > 0) {
		return xaCat5("[", bn, " + ", alStr(disp), "]")
	} else {
		negd := (0 - disp)
		return xaCat5("[", bn, " - ", alStr(negd), "]")
	}
}

// Format a scaled SIB [base + idx*scale +/- disp] memory operand in Intel-syntax GAS assembly.
func xaGasIdxmemDisp(base int64, idx int64, scale int64, disp int64) string {
	bn := xaRegName(base)
	iname := xaRegName(idx)
	idxpart := func() any { if alEqual(scale, 1) { return iname }; return alCat(iname, alCat("*", alStr(scale))) }()
	dpart := func() any {
		if alEqual(disp, 0) {
			return ""
		} else if (disp > 0) {
			return alCat(" + ", alStr(disp))
		} else {
			return alCat(" - ", alStr((0 - disp)))
		}
	}()
	return alCat("[", alCat(bn, alCat(" + ", alCat(idxpart, alCat(dpart, "]")))))
}

// Format a raw string's bytes as a comma-separated decimal list for GAS .byte directives.
func xaGasBytesLoop(s string, idx int64, lim int64, acc XaIrStrList) string {
	if (idx >= lim) {
		return xaJoinRev(acc)
	} else {
		cc := alAt(s, idx)
		piece := alStr(cc)
		if (acc == nil) {
			return xaGasBytesLoop(s, alWrap((idx + 1)), lim, []any{piece})
		} else {
			return xaGasBytesLoop(s, alWrap((idx + 1)), lim, alCons(piece, alCons(", ", acc)))
		}
	}
}

// Map numeric ALU/shift/compare IR opcodes to their GAS Intel mnemonic strings.
func xaGasAluOp(op int64) string {
	__xar_case_k := op
	switch __xar_case_k {
	case 23, 11:
		return "add"
	case 24, 12:
		return "sub"
	case 26, 31:
		return "and"
	case 25, 32:
		return "or"
	case 27, 33:
		return "xor"
	case 29:
		return "adc"
	case 30:
		return "sbb"
	case 22, 10:
		return "cmp"
	case 28, 13:
		return "test"
	case 34:
		return "shl"
	case 35:
		return "shr"
	case 36:
		return "sar"
	default:
		return "imul"
	}
}

// Render a raw byte string as a GAS .byte directive line (or empty string if length 0).
func xaGasAscii(s string) string {
	if (alLen(s) == 0) {
		return ""
	} else {
		body := xaGasBytesLoop(s, 0, alLen(s), nil)
		return xaCat3("  .byte ", body, "\n")
	}
}

// Format a label ID as a GAS symbol name, prefixing numeric local labels with '.L'.
func xaGasLbl(lbl any) any {
	if numberp(lbl) {
		return alCat(".L", alStr(lbl))
	} else {
		return lbl
	}
}

// Renders GAS lines for low opcodes (labels, moves, branches and ALU immediates).
// local
func xaGasInstLow(op any, ins any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 0:
		return alCat(xaGasLbl(nth(1, ins)), ":\n")
	case 1:
		return xaCat5("  mov ", xaRegName(nth(1, ins)), ", ", xaRegName(nth(2, ins)), "\n")
	case 2:
		return xaGasRm("  mov ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 3:
		return xaGasMr("  mov qword ptr ", nth(1, ins), nth(2, ins), xaRegName(nth(3, ins)))
	case 4:
		return xaCat5("  mov ", xaRegName(nth(1, ins)), ", ", alStr(nth(2, ins)), "\n")
	case 5, 6:
		return xaCat5("  j", nth(1, ins), " ", xaGasLbl(nth(2, ins)), "\n")
	case 7, 8:
		return xaCat3("  jmp ", xaGasLbl(nth(1, ins)), "\n")
	case 9:
		return xaCat3("  call ", xaGasLbl(nth(1, ins)), "\n")
	case 10, 11, 12, 13, 31, 32, 33, 34, 35, 36:
		return xaGasAluLine(alCat("  ", xaGasAluOp(op)), xaRegName(nth(1, ins)), alStr(nth(2, ins)))
	case 14:
		return xaGasLearm(nth(1, ins), nth(2, ins), nth(3, ins))
	case 15:
		return xaCat5("  lea ", xaRegName(nth(1, ins)), ", [rip + ", xaGasLbl(nth(2, ins)), "]\n")
	case 16:
		return xaCat5("  mov ", xaRegName(nth(1, ins)), ", qword ptr [rip + ", xaGasLbl(nth(2, ins)), "]\n")
	case 17:
		return xaCat5("  mov qword ptr [rip + ", xaGasLbl(nth(1, ins)), "], ", xaRegName(nth(2, ins)), "\n")
	case 18:
		return xaCat3("  push ", xaRegName(nth(1, ins)), "\n")
	case 19:
		return xaCat3("  pop ", xaRegName(nth(1, ins)), "\n")
	case 20:
		return xaCat3("  push ", alStr(nth(1, ins)), "\n")
	case 21:
		return "  ret\n"
	case 38:
		return xaGasMovzxrm(nth(1, ins), nth(2, ins), nth(3, ins))
	case 39:
		return xaGasMr("  mov byte ptr ", nth(1, ins), nth(2, ins), xaReg8Name(nth(3, ins)))
	case 40:
		return xaGasRxDisp(
			"  movzx ",
			xaRegName(nth(1, ins)),
			", byte ptr ",
			nth(2, ins),
			nth(3, ins),
			1,
			xaIdxDisp(ins),
		)
	case 41:
		return xaGasXrDisp(
			"  mov byte ptr ",
			nth(1, ins),
			nth(2, ins),
			1,
			xaIdxDisp(ins),
			xaReg8Name(nth(3, ins)),
		)
	case 42:
		return xaGasRxDisp(
			"  mov ",
			xaReg32Name(nth(1, ins)),
			", dword ptr ",
			nth(2, ins),
			nth(3, ins),
			4,
			xaIdxDisp(ins),
		)
	case 43:
		return xaGasXrDisp(
			"  mov dword ptr ",
			nth(1, ins),
			nth(2, ins),
			4,
			xaIdxDisp(ins),
			xaReg32Name(nth(3, ins)),
		)
	case 44:
		return xaGasRxDisp(
			"  mov ",
			xaRegName(nth(1, ins)),
			", qword ptr ",
			nth(2, ins),
			nth(3, ins),
			8,
			xaIdxDisp(ins),
		)
	case 45:
		return xaGasXrDisp(
			"  mov qword ptr ",
			nth(1, ins),
			nth(2, ins),
			8,
			xaIdxDisp(ins),
			xaRegName(nth(3, ins)),
		)
	case 46:
		return xaCat3("  .quad ", alStr(nth(1, ins)), "\n")
	case 47:
		return xaCat3("  .quad ", xaGasLbl(nth(1, ins)), "\n")
	case 48:
		return xaGasAscii(nth(1, ins))
	case 49:
		return xaCat3("  .zero ", alStr(nth(1, ins)), "\n")
	case 50:
		return "  .p2align 3\n"
	case 51:
		return "  .p2align 4\n"
	case 52:
		return "  cqo\n"
	case 53:
		return "  syscall\n"
	case 54:
		return "  rep movsb\n"
	case 55:
		return "  rep movsq\n"
	case 56:
		return xaCat5("  mov ", xaReg32Name(nth(1, ins)), ", ", xaReg32Name(nth(2, ins)), "\n")
	case 57:
		return xaCat3("  shl ", xaRegName(nth(1, ins)), ", cl\n")
	case 58:
		return xaCat3("  shr ", xaRegName(nth(1, ins)), ", cl\n")
	case 59:
		return xaCat3("  call ", xaRegName(nth(1, ins)), "\n")
	case 60:
		return xaCat3("  jmp ", xaRegName(nth(1, ins)), "\n")
	case 61:
		return xaCat3("  neg ", xaRegName(nth(1, ins)), "\n")
	case 62:
		return xaCat3("  not ", xaRegName(nth(1, ins)), "\n")
	case 63:
		return xaCat3("  mul ", xaRegName(nth(1, ins)), "\n")
	case 64:
		return xaCat3("  imul ", xaRegName(nth(1, ins)), "\n")
	case 65:
		return xaCat3("  div ", xaRegName(nth(1, ins)), "\n")
	case 66:
		return xaCat3("  idiv ", xaRegName(nth(1, ins)), "\n")
	case 67:
		return xaCat3("  sar ", xaRegName(nth(1, ins)), ", cl\n")
	case 68:
		return "  rdtsc\n"
	case 69:
		return xaCat5("  popcnt ", xaRegName(nth(1, ins)), ", ", xaRegName(nth(2, ins)), "\n")
	case 22, 23, 24, 25, 26, 27, 28, 29, 30, 37:
		return xaGasAluLine(alCat("  ", xaGasAluOp(op)), xaRegName(nth(1, ins)), xaRegName(nth(2, ins)))
	default:
		return xaX64MirUnknownErr(op)
	}
}

// Renders GAS lines for mid opcodes (shifts, calls, 32-bit ops and SSE2 scalar ops).
// local
func xaGasInstMid(op any, ins any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 70:
		return xaCat5("  mov ", xaRegName(nth(1, ins)), ", qword ptr gs:[", alStr(nth(2, ins)), "]\n")
	case 71:
		return xaCat5("  mov qword ptr gs:[", alStr(nth(1, ins)), "], ", xaRegName(nth(2, ins)), "\n")
	case 72:
		return xaGasMr("  lock xadd qword ptr ", nth(1, ins), nth(2, ins), xaRegName(nth(3, ins)))
	case 73:
		return xaGasMr("  lock xchg qword ptr ", nth(1, ins), nth(2, ins), xaRegName(nth(3, ins)))
	case 74:
		return xaGasMr("  lock cmpxchg qword ptr ", nth(1, ins), nth(2, ins), xaRegName(nth(3, ins)))
	case 75:
		return "  pause\n"
	case 76:
		return xaCat5(
			"  cmov",
			nth(1, ins),
			" ",
			xaRegName(nth(2, ins)),
			xaCat3(", ", xaRegName(nth(3, ins)), "\n"),
		)
	case 77:
		return xaCat5(
			"  imul ",
			xaRegName(nth(1, ins)),
			", ",
			xaRegName(nth(2, ins)),
			xaCat3(", ", alStr(nth(3, ins)), "\n"),
		)
	case 78:
		return xaCat5("  bsf ", xaRegName(nth(1, ins)), ", ", xaRegName(nth(2, ins)), "\n")
	case 79:
		return xaCat5("  movq ", xaXmmName(nth(1, ins)), ", ", xaRegName(nth(2, ins)), "\n")
	case 80:
		return xaCat5("  movq ", xaRegName(nth(1, ins)), ", ", xaXmmName(nth(2, ins)), "\n")
	case 81:
		return xaGasMovdquxm(nth(1, ins), nth(2, ins), nth(3, ins))
	case 82:
		return xaGasXx("  pcmpeqb ", nth(1, ins), nth(2, ins))
	case 83:
		return xaGasXx("  por ", nth(1, ins), nth(2, ins))
	case 84:
		return xaCat5("  pmovmskb ", xaReg32Name(nth(1, ins)), ", ", xaXmmName(nth(2, ins)), "\n")
	case 85:
		return xaGasXx("  punpcklqdq ", nth(1, ins), nth(2, ins))
	case 86:
		return xaGasXx("  addsd ", nth(1, ins), nth(2, ins))
	case 87:
		return xaGasXx("  subsd ", nth(1, ins), nth(2, ins))
	case 88:
		return xaGasXx("  mulsd ", nth(1, ins), nth(2, ins))
	case 89:
		return xaGasXx("  divsd ", nth(1, ins), nth(2, ins))
	case 90:
		return xaGasXx("  sqrtsd ", nth(1, ins), nth(2, ins))
	case 91:
		return xaGasXx("  ucomisd ", nth(1, ins), nth(2, ins))
	case 92:
		return xaCat5("  cvtsi2sd ", xaXmmName(nth(1, ins)), ", ", xaRegName(nth(2, ins)), "\n")
	case 93:
		return xaCat5("  cvttsd2si ", xaRegName(nth(1, ins)), ", ", xaXmmName(nth(2, ins)), "\n")
	case 94:
		return xaGasXx("  movsd ", nth(1, ins), nth(2, ins))
	case 95:
		return xaGasMovsdxm(nth(1, ins), nth(2, ins), nth(3, ins))
	case 96:
		return xaGasMr("  movsd qword ptr ", nth(1, ins), nth(2, ins), xaXmmName(nth(3, ins)))
	case 97:
		return xaGasXm("  movupd ", "xmmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 98:
		return xaGasMr("  movupd xmmword ptr ", nth(1, ins), nth(2, ins), xaXmmName(nth(3, ins)))
	case 99:
		return xaGasXx("  addpd ", nth(1, ins), nth(2, ins))
	case 100:
		return xaGasXx("  mulpd ", nth(1, ins), nth(2, ins))
	case 101:
		return xaGasXx("  unpcklpd ", nth(1, ins), nth(2, ins))
	case 102:
		return xaGasXx("  unpckhpd ", nth(1, ins), nth(2, ins))
	case 103:
		return "  cpuid\n"
	case 104:
		return "  xgetbv\n"
	case 105:
		return "  vzeroupper\n"
	case 106:
		return xaGasYm("  vmovupd ", "ymmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 107:
		return xaGasMr("  vmovupd ymmword ptr ", nth(1, ins), nth(2, ins), xaYmmName(nth(3, ins)))
	case 108:
		return xaGasYyy("  vaddpd ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 109:
		return xaGasYyy("  vmulpd ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 110:
		return xaGasPackedFma("  vfmadd231pd ", ins)
	case 111:
		return xaGasYm("  vbroadcastsd ", "qword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 112:
		return xaCat5(
			"  vextractf128 ",
			xaXmmName(nth(1, ins)),
			", ",
			xaYmmName(nth(2, ins)),
			xaCat3(", ", alStr(nth(3, ins)), "\n"),
		)
	case 113:
		return xaGasYyy("  vpxor ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 114:
		return xaGasXm("  movss ", "dword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 115:
		return xaGasMr("  movss dword ptr ", nth(1, ins), nth(2, ins), xaXmmName(nth(3, ins)))
	case 116:
		return xaGasXx("  cvtss2sd ", nth(1, ins), nth(2, ins))
	case 117:
		return xaGasXx("  cvtsd2ss ", nth(1, ins), nth(2, ins))
	case 118:
		return xaGasXx("  addss ", nth(1, ins), nth(2, ins))
	case 119:
		return xaGasXx("  mulss ", nth(1, ins), nth(2, ins))
	default:
		return xaX64MirUnknownErr(op)
	}
}

// Renders GAS lines for high opcodes (AVX, packed, SHA-NI, GS-base and setcc ops).
// local
func xaGasInstHigh(op any, ins any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 135:
		return xaCat5(
			"  mov ",
			xaReg32Name(nth(1, ins)),
			", dword ptr ",
			xaGasMem(nth(2, ins), nth(3, ins)),
			"\n",
		)
	case 261:
		return xaCat5(
			"  movsxd ",
			xaRegName(nth(1, ins)),
			", dword ptr ",
			xaGasMem(nth(2, ins), nth(3, ins)),
			"\n",
		)
	case 263:
		return xaCat5("  bt ", xaRegName(nth(1, ins)), ", ", xaRegName(nth(2, ins)), "\n")
	case 266:
		return xaCat5("  add ", xaReg32Name(nth(1, ins)), ", ", alStr(nth(2, ins)), "\n")
	case 136:
		return xaCat5(
			"  mov dword ptr ",
			xaGasMem(nth(1, ins), nth(2, ins)),
			", ",
			xaReg32Name(nth(3, ins)),
			"\n",
		)
	case 137:
		return xaCat5("  ror ", xaReg32Name(nth(1, ins)), ", ", alStr(nth(2, ins)), "\n")
	case 183:
		return xaCat5("  ror ", xaRegName(nth(1, ins)), ", ", alStr(nth(2, ins)), "\n")
	case 187:
		return xaGasRxDisp(
			"  mov ",
			xaRegName(nth(1, ins)),
			", qword ptr ",
			nth(2, ins),
			nth(3, ins),
			1,
			xaIdxDisp(ins),
		)
	case 188:
		return xaGasXrDisp(
			"  mov qword ptr ",
			nth(1, ins),
			nth(2, ins),
			1,
			xaIdxDisp(ins),
			xaRegName(nth(3, ins)),
		)
	case 196:
		return xaGasXidx("  movsd ", "qword ptr ", ins)
	case 197:
		return xaGasXidx("  movss ", "dword ptr ", ins)
	case 210, 211:
		return xaGasVsib(ins)
	case 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226:
		return xaGasFpx(op, ins)
	case 227:
		return "  in al, dx\n"
	case 228:
		return "  in ax, dx\n"
	case 229:
		return "  in eax, dx\n"
	case 230:
		return "  out dx, al\n"
	case 231:
		return "  out dx, ax\n"
	case 232:
		return "  out dx, eax\n"
	case 233:
		return "  rdmsr\n"
	case 234:
		return "  wrmsr\n"
	case 235:
		return xaCat3("  rdrand ", xaRegName(nth(1, ins)), "\n")
	case 236:
		return xaCat3("  rdseed ", xaRegName(nth(1, ins)), "\n")
	case 237:
		return "  hlt\n"
	case 191:
		if pairp(alTail(ins)) {
			return alCat("  .skip ", alStr(nth(1, ins)), ", 0x90\n")
		} else {
			return "  .p2align 5\n"
		}
	case 267:
		if pairp(alTail(ins)) {
			return alCat("  .skip ", alStr(nth(1, ins)), ", 0x90\n")
		} else {
			return "  .p2align 6\n"
		}
	case 189:
		return xaCat5("  tzcnt ", xaRegName(nth(1, ins)), ", ", xaRegName(nth(2, ins)), "\n")
	case 190:
		return xaGasXrDisp(
			alCat("  ", xaGasAluOp(nth(5, ins)), " qword ptr "),
			nth(1, ins),
			nth(2, ins),
			1,
			nth(4, ins),
			xaRegName(nth(3, ins)),
		)
	case 138:
		return xaCat3("  bswap ", xaReg32Name(nth(1, ins)), "\n")
	case 207:
		return xaCat3("  bswap ", xaRegName(nth(1, ins)), "\n")
	case 139:
		return xaCat5("  bsr ", xaRegName(nth(1, ins)), ", ", xaRegName(nth(2, ins)), "\n")
	case 120:
		return xaGasRxDisp(
			"  movsxd ",
			xaRegName(nth(1, ins)),
			", dword ptr ",
			nth(2, ins),
			nth(3, ins),
			4,
			xaIdxDisp(ins),
		)
	case 121:
		return xaGasYm("  vmovups ", "ymmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 134:
		return xaGasYm("  vcvtps2pd ", "xmmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 122:
		return xaGasMr("  vmovups ymmword ptr ", nth(1, ins), nth(2, ins), xaYmmName(nth(3, ins)))
	case 123:
		return xaGasYyy("  vaddps ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 124:
		return xaGasYyy("  vmulps ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 125:
		return xaGasPackedFma("  vfmadd231ps ", ins)
	case 126:
		return xaGasYm("  vbroadcastss ", "dword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 127:
		return xaGasYm("  vmovdqu ", "ymmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 128:
		return xaGasMr("  vmovdqu ymmword ptr ", nth(1, ins), nth(2, ins), xaYmmName(nth(3, ins)))
	case 129:
		return xaGasYyy("  vpaddd ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 130:
		return xaGasYyy("  vpmulld ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 131:
		return xaGasYyy("  vpcmpeqb ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 132:
		return xaCat5("  vpmovmskb ", xaReg32Name(nth(1, ins)), ", ", xaYmmName(nth(2, ins)), "\n")
	case 133:
		return xaCat5("  vpbroadcastb ", xaYmmName(nth(1, ins)), ", ", xaXmmName(nth(2, ins)), "\n")
	case 140:
		return xaCat5("  set", nth(1, ins), " ", xaReg8Name(nth(2, ins)), "\n")
	case 141:
		return xaCat5("  movzx ", xaReg32Name(nth(1, ins)), ", ", xaReg8Name(nth(1, ins)), "\n")
	case 142:
		return xaGasMr("  mov qword ptr ", nth(1, ins), nth(2, ins), alStr(nth(3, ins)))
	case 143:
		return xaCat5(
			"  movsx ",
			xaRegName(nth(1, ins)),
			", word ptr ",
			xaGasMem(nth(2, ins), nth(3, ins)),
			"\n",
		)
	case 144:
		return xaGasMr("  mov word ptr ", nth(1, ins), nth(2, ins), xaReg16Name(nth(3, ins)))
	case 145:
		return xaGasMovsxRr(nth(1, ins), nth(2, ins), nth(3, ins))
	case 148:
		return xaCat5(
			"  lea ",
			xaRegName(nth(1, ins)),
			", ",
			xaGasIdxmemDisp(nth(2, ins), nth(3, ins), alWrap(alShl(1, nth(4, ins))), nth(5, ins)),
			"\n",
		)
	case 150:
		return xaCat5("  mov qword ptr gs:[", alStr(nth(1, ins)), "], ", alStr(nth(2, ins)), "\n")
	case 151:
		return xaGasMr("  movdqu xmmword ptr ", nth(1, ins), nth(2, ins), xaXmmName(nth(3, ins)))
	case 152, 153, 154, 156, 159, 160, 168, 169, 170, 179, 181, 184, 185, 192, 193, 194, 195, 198, 199, 200, 201, 202, 203, 204, 205, 206, 208, 209, 240, 241, 242:
		return xaGasXx(
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 152:
					return "  movdqa "
				case 153:
					return "  punpckhqdq "
				case 154:
					return "  paddd "
				case 156:
					return "  pshufb "
				case 159:
					return "  sha256msg1 "
				case 160:
					return "  sha256msg2 "
				case 168:
					return "  pxor "
				case 169:
					return "  addps "
				case 170:
					return "  mulps "
				case 179:
					return "  paddb "
				case 181:
					return "  pcmpgtb "
				case 184:
					return "  minsd "
				case 185:
					return "  maxsd "
				case 192:
					return "  paddq "
				case 193:
					return "  psubq "
				case 194:
					return "  subpd "
				case 195:
					return "  pand "
				case 198:
					return "  subps "
				case 199:
					return "  psubd "
				case 200:
					return "  minps "
				case 201:
					return "  minpd "
				case 202:
					return "  maxps "
				case 203:
					return "  maxpd "
				case 204:
					return "  pcmpgtd "
				case 205:
					return "  pmuludq "
				case 206:
					return "  punpckldq "
				case 208:
					return "  divpd "
				case 209:
					return "  sqrtpd "
				case 240:
					return "  sha1nexte "
				case 241:
					return "  sha1msg1 "
				default:
					return "  sha1msg2 "
				}
			}(),
			nth(1, ins),
			nth(2, ins),
		)
	case 155:
		return xaCat5(
			"  pshufd ",
			xaXmmName(nth(1, ins)),
			", ",
			xaXmmName(nth(2, ins)),
			xaCat3(", ", alStr(nth(3, ins)), "\n"),
		)
	case 157:
		return xaCat5(
			"  palignr ",
			xaXmmName(nth(1, ins)),
			", ",
			xaXmmName(nth(2, ins)),
			xaCat3(", ", alStr(nth(3, ins)), "\n"),
		)
	case 262:
		return xaCat5(
			"  roundsd ",
			xaXmmName(nth(1, ins)),
			", ",
			xaXmmName(nth(2, ins)),
			xaCat3(", ", alStr(nth(3, ins)), "\n"),
		)
	case 158:
		return xaCat5("  sha256rnds2 ", xaXmmName(nth(1, ins)), ", ", xaXmmName(nth(2, ins)), ", xmm0\n")
	case 239:
		return xaCat5(
			"  sha1rnds4 ",
			xaXmmName(nth(1, ins)),
			", ",
			xaXmmName(nth(2, ins)),
			xaCat3(", ", alStr(nth(3, ins)), "\n"),
		)
	case 243:
		return "  rep stosb\n"
	case 244:
		return "  rep stosq\n"
	case 245:
		return xaCat5(
			"  movzx ",
			xaRegName(nth(1, ins)),
			", word ptr ",
			xaGasMem(nth(2, ins), nth(3, ins)),
			"\n",
		)
	case 246:
		return xaGasRxDisp(
			"  movzx ",
			xaRegName(nth(1, ins)),
			", word ptr ",
			nth(2, ins),
			nth(3, ins),
			1,
			xaIdxDisp(ins),
		)
	case 247:
		return xaGasRxDisp(
			"  mov ",
			xaReg32Name(nth(1, ins)),
			", dword ptr ",
			nth(2, ins),
			nth(3, ins),
			1,
			xaIdxDisp(ins),
		)
	case 248:
		return xaGasXrDisp(
			"  mov dword ptr ",
			nth(1, ins),
			nth(2, ins),
			1,
			xaIdxDisp(ins),
			xaReg32Name(nth(3, ins)),
		)
	case 161:
		return xaGasXxx("  vfmadd231sd ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 162:
		return xaGasXxx("  vfmadd231ss ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 163:
		return xaCat5("  xor ", xaReg32Name(nth(1, ins)), ", ", xaReg32Name(nth(2, ins)), "\n")
	case 164:
		return xaCat5("  vmovapd ", xaYmmName(nth(1, ins)), ", ", xaYmmName(nth(2, ins)), "\n")
	case 165:
		return xaCat5("  vbroadcastsd ", xaYmmName(nth(1, ins)), ", ", xaXmmName(nth(2, ins)), "\n")
	case 166:
		return xaCat5("  vbroadcastss ", xaYmmName(nth(1, ins)), ", ", xaXmmName(nth(2, ins)), "\n")
	case 167:
		return xaCat5("  vcvtps2pd ", xaYmmName(nth(1, ins)), ", ", xaXmmName(nth(2, ins)), "\n")
	case 171:
		return xaGasYm("  vpmovsxdq ", "xmmword ptr ", nth(1, ins), nth(2, ins), nth(3, ins))
	case 173:
		return xaCat5("  vpmovsxdq ", xaYmmName(nth(1, ins)), ", ", xaXmmName(nth(2, ins)), "\n")
	case 172, 174, 175, 176, 212, 213:
		return xaGasYyy(
			func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 172:
					return "  vpaddq "
				case 174:
					return "  vpor "
				case 175:
					return "  vfmadd213pd "
				case 176:
					return "  vfmadd213ps "
				case 212:
					return "  vsubpd "
				default:
					return "  vdivpd "
				}
			}(),
			nth(1, ins),
			nth(2, ins),
			nth(3, ins),
		)
	case 177:
		return xaCat3("  rdgsbase ", xaRegName(nth(1, ins)), "\n")
	case 178:
		return xaCat3("  wrgsbase ", xaRegName(nth(1, ins)), "\n")
	case 180:
		return xaCat5(
			"  movdqu ",
			xaXmmName(nth(1, ins)),
			", xmmword ptr [rip + ",
			xaGasLbl(nth(2, ins)),
			"]\n",
		)
	case 214:
		return xaCat5("  vsqrtpd ", xaYmmName(nth(1, ins)), ", ", xaYmmName(nth(2, ins)), "\n")
	case 238:
		return xaCat3("  div ", xaReg32Name(nth(1, ins)), "\n")
	case 186:
		__xar_case_k_2 := nth(1, ins)
		switch __xar_case_k_2 {
		case 0:
			return "  lfence\n"
		case 1:
			return "  sfence\n"
		case 2:
			return "  mfence\n"
		default:
			panic(alCat("xa-gas-inst: invalid fence kind: ", alStr(nth(1, ins))))
		}
	case 182:
		panic("xa-gas-inst: op 182 is the Win64 page-probe pseudo-op, valid only in a Win64 object")
	default:
		return xaX64MirUnknownErr(op)
	}
}

// Render one normalized x86-64 IR instruction as an Intel-syntax GAS assembly line.
func xaGasInst(ins any) any {
	op := alHead(ins)
	if (op < 70) {
		return xaGasInstLow(op, ins)
	} else if (op < 120) {
		return xaGasInstMid(op, ins)
	} else if (((op >= 249) && (op <= 260)) || (op == 264) || (op == 265) || ((op >= 268) && (op <= 272))) {
		return xaGasAvx2Int(op, ins)
	} else {
		return xaGasInstHigh(op, ins)
	}
}

// Render a register-to-register sign-extension (8/16/32 -> 64) in Intel-syntax GAS.
func xaGasMovsxRr(wty any, rd any, rs any) any {
	dn := xaRegName(rd)
	__xar_case_k := wty
	switch __xar_case_k {
	case 32:
		return xaCat5("  movsxd ", dn, ", ", xaReg32Name(rs), "\n")
	case 16:
		return xaCat5("  movsx ", dn, ", ", xaReg16Name(rs), "\n")
	default:
		return xaCat5("  movsx ", dn, ", ", xaReg8Name(rs), "\n")
	}
}

// Render a 64-bit memory-to-register load instruction line in Intel-syntax GAS.
func xaGasRm(pfx any, dst any, base any, disp any) any {
	m := xaGasMem(base, disp)
	return xaCat5(pfx, xaRegName(dst), ", qword ptr ", m, "\n")
}

// Render a base+disp lea instruction line in Intel-syntax GAS.
func xaGasLearm(dst any, base any, disp any) any {
	m := xaGasMem(base, disp)
	return xaCat5("  lea ", xaRegName(dst), ", ", m, "\n")
}

// Render a register/immediate-to-memory store instruction line in Intel-syntax GAS.
func xaGasMr(pfx any, base any, disp any, rname any) any {
	m := xaGasMem(base, disp)
	return xaCat5(pfx, m, ", ", rname, "\n")
}

// Render an indexed SIB memory-to-register load with optional displacement in GAS.
func xaGasRxDisp(pfx any, rname any, mid any, base any, idx any, sc any, disp any) any {
	m := xaGasIdxmemDisp(base, idx, sc, disp)
	return xaCat5(pfx, rname, mid, m, "\n")
}

// Render a scalar SSE SIB load `(196|197 xmm base idx disp sc)` as `movsd/movss xmmN, ptr [base + idx*2^sc + disp]`.
func xaGasXidx(pfx any, ptr any, ins any) any {
	m := xaGasIdxmemDisp(nth(2, ins), nth(3, ins), alWrap(alShl(1, nth(5, ins))), nth(4, ins))
	return xaCat5(pfx, xaXmmName(nth(1, ins)), alCat(", ", ptr), m, "\n")
}

// Render a SIB vector move, load `(210 x base idx disp sc kind)` or store `(211 base idx x disp sc kind)`, as
// movupd / movdqu (xmmword, kinds 0 / 1) or vmovupd / vmovdqu (ymmword, kinds 2 / 3).
func xaGasVsib(ins any) any {
	stP := (alHead(ins) == 211)
	k := nth(6, ins)
	r := func() any { if alTruthy(stP) { return nth(3, ins) }; return nth(1, ins) }()
	rn := func() any { if (k >= 2) { return xaYmmName(r) }; return xaXmmName(r) }()
	m := alCat(func() any { if (k >= 2) { return "ymmword ptr " }; return "xmmword ptr " }(), xaGasIdxmemDisp(
		func() any { if alTruthy(stP) { return nth(1, ins) }; return nth(2, ins) }(),
		func() any { if alTruthy(stP) { return nth(2, ins) }; return nth(3, ins) }(),
		alWrap(alShl(1, nth(5, ins))),
		nth(4, ins),
	))
	mn := func() any {
		__xar_case_k := k
		switch __xar_case_k {
		case 0:
			return "  movupd "
		case 1:
			return "  movdqu "
		case 2:
			return "  vmovupd "
		default:
			return "  vmovdqu "
		}
	}()
	if alTruthy(stP) {
		return xaCat5(mn, m, ", ", rn, "\n")
	} else {
		return xaCat5(mn, rn, ", ", m, "\n")
	}
}

// Render an indexed SIB register-to-memory store with optional displacement in GAS.
func xaGasXrDisp(pfx any, base any, idx any, sc any, disp any, rname any) any {
	m := xaGasIdxmemDisp(base, idx, sc, disp)
	return xaCat5(pfx, m, ", ", rname, "\n")
}

// Render a zero-extending byte memory load (movzx r64, byte ptr [base+disp]) in GAS.
func xaGasMovzxrm(dst any, base any, disp any) any {
	m := xaGasMem(base, disp)
	return xaCat5("  movzx ", xaRegName(dst), ", byte ptr ", m, "\n")
}

// Render an XMM memory-load instruction line with explicit pointer width in GAS.
func xaGasXm(pfx any, ptr any, xmm any, base any, disp any) any {
	m := xaGasMem(base, disp)
	return xaCat5(pfx, xaXmmName(xmm), alCat(", ", ptr), m, "\n")
}

// Render an unaligned 128-bit movdqu XMM load in Intel-syntax GAS.
func xaGasMovdquxm(xmm any, base any, disp any) any {
	return xaGasXm("  movdqu ", "xmmword ptr ", xmm, base, disp)
}

// Render a scalar 64-bit movsd XMM load in Intel-syntax GAS.
func xaGasMovsdxm(xmm any, base any, disp any) any {
	return xaGasXm("  movsd ", "qword ptr ", xmm, base, disp)
}

// Render a two-operand XMM-to-XMM SSE instruction line in Intel-syntax GAS.
func xaGasXx(pfx any, xdst any, xsrc any) any {
	return xaCat5(pfx, xaXmmName(xdst), ", ", xaXmmName(xsrc), "\n")
}

// Render a YMM memory-load/broadcast AVX instruction line in Intel-syntax GAS.
func xaGasYm(pfx any, ptr any, ymm any, base any, disp any) any {
	m := xaGasMem(base, disp)
	return xaCat5(pfx, xaYmmName(ymm), alCat(", ", ptr), m, "\n")
}

// Render a three-operand YMM AVX/AVX2/FMA instruction line in Intel-syntax GAS.
func xaGasYyy(pfx any, ydst any, ysrc1 any, ysrc2 any) any {
	return xaCat5(pfx, xaYmmName(ydst), ", ", xaYmmName(ysrc1), xaCat3(", ", xaYmmName(ysrc2), "\n"))
}

// Render a scalar three-operand VEX instruction with XMM operands in Intel syntax.
func xaGasXxx(pfx any, dst any, src1 any, src2 any) any {
	return xaCat5(pfx, xaXmmName(dst), ", ", xaXmmName(src1), xaCat3(", ", xaXmmName(src2), "\n"))
}

// Packed FMA defaults to YMM for legacy runtime kernels; an explicit zero selects XMM.
// local
func xaGasPackedFma(pfx any, ins any) any {
	d := nth(1, ins)
	a := nth(2, ins)
	b := nth(3, ins)
	if alEqual(nth(4, ins), 0) {
		return xaGasXxx(pfx, d, a, b)
	} else {
		return xaGasYyy(pfx, d, a, b)
	}
}

// Render the SIMD forms used by signed dot, scalar negated FMA and F16C conversion.
func xaGasFpx(op any, ins any) any {
	d := nth(1, ins)
	s := nth(2, ins)
	u := nth(3, ins)
	pfx := nth(
		alWrap((op - 215)),
		[]any{
			"  vfnmadd231sd ",
			"  vfnmadd231ss ",
			"  pmaddwd ",
			"  punpcklbw ",
			"  punpckhbw ",
			"  psraw ",
			"  shufps ",
			"  packssdw ",
			"  cmpps ",
			"  pandn ",
			"  vcvtph2ps ",
			"  vcvtps2ph ",
		},
	)
	__xar_case_k := op
	switch __xar_case_k {
	case 215, 216:
		return xaGasXxx(pfx, d, s, u)
	case 220:
		return xaCat5(pfx, xaXmmName(d), ", ", alStr(s), "\n")
	case 221, 223, 226:
		if ((op == 226) && (!(alEqual(u, 0)))) {
			panic("vcvtps2ph requires the RNE immediate 0")
		} else {
			return alCat(pfx, xaXmmName(d), ", ", xaXmmName(s), ", ", alStr(u), "\n")
		}
	default:
		return xaGasXx(pfx, d, s)
	}
}

// Format a generic two-operand Intel-syntax GAS ALU instruction line.
func xaGasAluLine(pfx string, lhs string, rhs string) string {
	head := alCat(pfx, " ")
	tail := alCat(", ", rhs)
	return xaCat4(head, lhs, tail, "\n")
}

// Tail-recursively render an entire normalized IR list into Intel-syntax GAS text.
func xaEmitGasLoop(insts []any, acc XaIrStrList) string {
	if (insts == nil) {
		return xaJoinRev(acc)
	} else {
		return xaEmitGasLoop(alTail(insts), alCons(xaGasInst(alHead(insts)), acc))
	}
}

// Emit a complete Linux x86-64 .s assembly file (.text, .data, .bss) for optional GAS cross-checks.
func xaEmitGas(codeinsts []any, datainsts []any, bsssize int64) string {
	hdr := ".intel_syntax noprefix\n.text\n.global _start\n"
	ctxt := xaEmitGasLoop(xaX64CompactTcStores(xaNormInsts(codeinsts)), nil)
	dhdr := "\n.data\n.p2align 3\n"
	dtxt := xaEmitGasLoop(xaNormInsts(datainsts), nil)
	btxt := xaCat3("\n.bss\n.p2align 3\nxa_bss_base:\n  .zero ", alStr(bsssize), "\n")
	return xaCat5(hdr, ctxt, dhdr, dtxt, btxt)
}

// Size & raw byte encoding for 32-bit `add r32, imm` (`op 266`, sets 32-bit OF/ZF and zero-extends dst).
func xaAdd32riSize(dst int64, imm int64) int64 {
	hi := xaRegHi(dst)
	if alTruthy(xaI8Fits(imm)) {
		return alWrap((3 + hi))
	} else if (dst == 0) {
		return 5
	} else {
		return alWrap((6 + hi))
	}
}

func xaEncAdd32riRaw(dst any, imm any, acc any) any {
	d := func() any { if (numberp(dst) && (dst >= 0) && (dst <= 15)) { return dst }; return func() any { panic("add32-ri: reg out of range") }() }()
	hi := xaRegHi(d)
	mrm := xaModrm(3, 0, xaRegLo(d))
	if alTruthy(xaI8Fits(imm)) {
		if (hi == 0) {
			return alCons(xaPk3(131, mrm, imm), acc)
		} else {
			return alCons(xaPk4(65, 131, mrm, imm), acc)
		}
	} else if (d == 0) {
		return alCons(xaPk1U32(5, xaChkI32(imm, "add32-ri")), acc)
	} else if (hi == 0) {
		return alCons(xaPk2U32(129, mrm, xaChkI32(imm, "add32-ri")), acc)
	} else {
		return alCons(xaPk3U32(65, 129, mrm, xaChkI32(imm, "add32-ri")), acc)
	}
}

