// [Alien pure view (go) | 136 fns, 0 structs | 4 effectful]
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
func alMapFold[A any, K comparable, V any](fn func(A, K, V) A, init A, m map[K]V) A {
	acc := init
	for k, v := range m {
		acc = fn(acc, k, v)
	}
	return acc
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

// Return true when `x` is a fixnum integer (not a float or BigInt).
// local
func xavA64FxP(x any) bool {
	return fixnump(x)
}

// Return true when `r` is a valid AArch64 register index in `0..31`.
// local
func xavA64Reg31P(r any) bool {
	return (alTruthy(fixnump(r)) && (r >= 0) && (r <= 31))
}

// Return true when `r` is a valid non-SP/XZR GPR index in `0..30`.
// local
func xavA64Gpr30P(r any) bool {
	return (alTruthy(fixnump(r)) && (r >= 0) && (r <= 30))
}

// Return true when `cc` is a valid ARMv8 condition code string.
// local
func xavA64CcP(cc any) bool {
	return (stringp(cc) &&
		(alEqual(cc, "eq") ||
			alEqual(cc, "e") ||
			alEqual(cc, "ne") ||
			alEqual(cc, "cs") ||
			alEqual(cc, "hs") ||
			alEqual(cc, "ae") ||
			alEqual(cc, "cc") ||
			alEqual(cc, "lo") ||
			alEqual(cc, "b") ||
			alEqual(cc, "mi") ||
			alEqual(cc, "s") ||
			alEqual(cc, "pl") ||
			alEqual(cc, "ns") ||
			alEqual(cc, "vs") ||
			alEqual(cc, "o") ||
			alEqual(cc, "vc") ||
			alEqual(cc, "no") ||
			alEqual(cc, "hi") ||
			alEqual(cc, "a") ||
			alEqual(cc, "ls") ||
			alEqual(cc, "be") ||
			alEqual(cc, "ge") ||
			alEqual(cc, "lt") ||
			alEqual(cc, "l") ||
			alEqual(cc, "gt") ||
			alEqual(cc, "g") ||
			alEqual(cc, "le") ||
			alEqual(cc, "al")))
}

// Return true when `op` is a forbidden privileged, exception, system-register, PAC/BTI, or cache-maintenance mnemonic.
func xavA64PrivOpP(op any) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("svc"), alSym("hvc"), alSym("smc"), alSym("eret"), alSym("wfi"), alSym("msr"), alSym("mrs"), alSym("msr-tpidr"), alSym("mrs-tpidr"), alSym("mrs-ctr-el0"), alSym("mrs-cntvct"), alSym("mrs-sysreg"), alSym("msr-sysreg"), alSym("dc-cvau"), alSym("dc-zva"), alSym("dc-civac"), alSym("dc-cvac"), alSym("dc-ivac"), alSym("ic-ivau"), alSym("ic-iallu"), alSym("sys"), alSym("sysl"), alSym("at"), alSym("tlbi"), alSym("tlbi-aside1is"), alSym("tlbi-vae1is"), alSym("msr-daifset"), alSym("msr-daifclr"), alSym("paciasp"), alSym("autiasp"), alSym("pacibsp"), alSym("autibsp"), alSym("pacia"), alSym("autia"), alSym("pacib"), alSym("autib"), alSym("bti"), alSym("retaa"), alSym("retab"), alSym("braa"), alSym("brab"), alSym("blraa"), alSym("blrab"), alSym("xpaclri"):
		return true
	default:
		return nil
	}
}

// Return true when `arr` is an encodable NEON arrangement for vector opcode `op`.
// local
func xavA64VArrP(op any, arr any) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("v-fmls"):
		return (alEq(arr, alSym("s4")) || alEq(arr, alSym("d2")))
	case alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fsqrt"), alSym("v-fmla"), alSym("v-fcmeq"), alSym("v-fcmgt"):
		return (alEq(arr, alSym("s2")) || alEq(arr, alSym("s4")) || alEq(arr, alSym("d2")))
	case alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"):
		return (alEq(arr, alSym("b8")) ||
			alEq(arr, alSym("b16")) ||
			alEq(arr, alSym("h4")) ||
			alEq(arr, alSym("h8")) ||
			alEq(arr, alSym("s2")) ||
			alEq(arr, alSym("s4")))
	case alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"):
		return (alEq(arr, alSym("b8")) ||
			alEq(arr, alSym("b16")) ||
			alEq(arr, alSym("h4")) ||
			alEq(arr, alSym("h8")) ||
			alEq(arr, alSym("s4")))
	case alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"):
		return (alEq(arr, alSym("b8")) || alEq(arr, alSym("b16")))
	default:
		return (alEq(arr, alSym("b8")) ||
			alEq(arr, alSym("b16")) ||
			alEq(arr, alSym("h4")) ||
			alEq(arr, alSym("h8")) ||
			alEq(arr, alSym("s2")) ||
			alEq(arr, alSym("s4")) ||
			alEq(arr, alSym("d2")))
	}
}

// Return the element bit-width for a NEON arrangement symbol, or 0 if invalid.
// local
func xavA64VEbits(arr any) int64 {
	__xar_case_k := arr
	switch __xar_case_k {
	case alSym("b8"), alSym("b16"):
		return 8
	case alSym("h4"), alSym("h8"):
		return 16
	case alSym("s2"), alSym("s4"):
		return 32
	case alSym("d2"):
		return 64
	default:
		return 0
	}
}

// Return true when `idx` is a valid lane index for `ebits`-bit elements inside a 128-bit NEON register.
// local
func xavA64VLaneP(ebits int64, idx any) bool {
	return (alTruthy(fixnump(idx)) &&
		(idx >= 0) &&
		(idx <= func() any {
			__xar_case_k := ebits
			switch __xar_case_k {
			case 8:
				return 15
			case 16:
				return 7
			case 32:
				return 3
			case 64:
				return 1
			default:
				return -1
			}
		}()))
}

// Return scaled byte alignment for a scaled AArch64 load/store mnemonic.
// local
func xavA64MemScale(op any) int64 {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldr-x"), alSym("str-x"), alSym("ldr-d"), alSym("str-d"):
		return 8
	case alSym("ldr-w"), alSym("str-w"), alSym("ldrsw-x"), alSym("ldr-s"), alSym("str-s"):
		return 4
	case alSym("ldr-h"), alSym("str-h"), alSym("ldrsh-x"):
		return 2
	case alSym("ldr-q"), alSym("str-q"):
		return 16
	default:
		return 1
	}
}

// Validate operands for AArch64 instruction group 1 (ALU, bitfield, select, scalar/vector memory).
// local
func xavA64ChkInstG1(ins []any, fnName string, idx int64, op any) string {
	n := xavListLen(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("lbl"):
		l := xavI1(ins)
		if (!((n == 2) && (!(l == nil)))) {
			return alCat(fnName, "@", alStr(idx), ": invalid lbl")
		} else if alTruthy(fixnump(l)) {
			return ""
		} else if (!stringp(l)) {
			return alCat(fnName, "@", alStr(idx), ": invalid lbl")
		} else if (alEqual(l, fnName) && ((idx == 0) || (idx == 1))) {
			return ""
		} else if (alTruthy(xavA64LocalLblP(l)) &&
			(!alTruthy(xavAmirRtReservedLblP(l))) &&
			(!(alTruthy(xavStrContainsP(l, "#"))))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": forbidden AArch64 label definition outside local code namespaces: ", l)
		}
	case alSym("movz"), alSym("movk"), alSym("movn"):
		if ((n == 4) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64FxP(xavI2(ins))) &&
			(xavI2(ins) >= 0) &&
			(xavI2(ins) <= 65535) &&
			alTruthy(xavA64FxP(xavI3(ins))) &&
			(xavI3(ins) >= 0) &&
			(xavI3(ins) <= 3)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid movw operand")
		}
	case alSym("mov-rr"), alSym("mvn-r"), alSym("neg-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmov-dd"), alSym("fmov-dx"), alSym("fmov-xd"), alSym("scvtf-dx"), alSym("fcvtzs-xd"), alSym("fsqrt-s"), alSym("fmov-ss"), alSym("fmov-sx"), alSym("fmov-xs"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("cnt-8b"), alSym("addv-8b"), alSym("ldar-x"), alSym("stlr-x"), alSym("ldar-w"), alSym("stlr-w"), alSym("ldar-h"), alSym("stlr-h"), alSym("ldar-b"), alSym("stlr-b"), alSym("ldaxr-x"), alSym("ldaxr-w"), alSym("ldaxr-h"), alSym("ldaxr-b"), alSym("fcmp-d"), alSym("fcmp-s"), alSym("cmp-r"), alSym("cmp-sp"), alSym("cmp-r-asr63"), alSym("tst-r"):
		if ((n == 3) && alTruthy(xavA64Reg31P(xavI1(ins))) && alTruthy(xavA64Reg31P(xavI2(ins)))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid 2-reg operand")
		}
	case alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"):
		if ((n == 4) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64Reg31P(xavI3(ins))) &&
			(!(xavI1(ins) == xavI2(ins))) &&
			(!(xavI1(ins) == xavI3(ins)))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid stlxr operand")
		}
	case alSym("add-r"), alSym("adds-r"), alSym("sub-r"), alSym("subs-r"), alSym("add-ext"), alSym("sub-ext"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("crc32cb"), alSym("crc32ch"), alSym("crc32cw"), alSym("crc32cx"), alSym("v-sha1c"), alSym("v-sha1p"), alSym("v-sha1m"), alSym("v-sha1su0"), alSym("v-sha256h"), alSym("v-sha256h2"), alSym("v-sha256su1"), alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-sdot-s4"), alSym("v-zip1-d"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		if ((n == 4) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64Reg31P(xavI3(ins)))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid 3-reg operand")
		}
	case alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"):
		if ((n == 5) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64Reg31P(xavI3(ins))) &&
			alTruthy(xavA64FxP(xavI4(ins))) &&
			(xavI4(ins) >= 0) &&
			(xavI4(ins) <= 63)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid shifted 3-reg operand")
		}
	case alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"):
		if ((n == 4) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64FxP(xavI3(ins))) &&
			(xavI3(ins) >= 0) &&
			(xavI3(ins) <= 63)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid shifted cmp/tst operand")
		}
	case alSym("msub"), alSym("madd"), alSym("fmadd-d"), alSym("fmadd-s"), alSym("fmsub-d"), alSym("fmsub-s"):
		if ((n == 5) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64Reg31P(xavI3(ins))) &&
			alTruthy(xavA64Reg31P(xavI4(ins)))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid 4-reg operand")
		}
	case alSym("add-i"), alSym("add-i12"), alSym("sub-i"), alSym("sub-i12"), alSym("adds-i"), alSym("adds-i12"), alSym("subs-i"), alSym("subs-i12"):
		if ((n == 4) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64FxP(xavI3(ins))) &&
			(xavI3(ins) >= 0) &&
			(xavI3(ins) <= 4095)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid imm12 operand")
		}
	case alSym("cmp-i"), alSym("cmp-i12"), alSym("cmn-i"), alSym("cmn-i12"):
		if ((n == 3) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64FxP(xavI2(ins))) &&
			(xavI2(ins) >= 0) &&
			(xavI2(ins) <= 4095)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid cmp-i operand")
		}
	case alSym("ccmp-i"):
		if ((n == 5) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64FxP(xavI2(ins))) &&
			(xavI2(ins) >= 0) &&
			(xavI2(ins) <= 31) &&
			alTruthy(xavA64FxP(xavI3(ins))) &&
			(xavI3(ins) >= 0) &&
			(xavI3(ins) <= 15) &&
			alTruthy(xavA64CcP(xavI4(ins)))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid ccmp-i operand")
		}
	case alSym("ror-i32"), alSym("ror-i64"):
		lim := func() any { if alEq(op, alSym("ror-i32")) { return 31 }; return 63 }()
		if ((n == 4) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64FxP(xavI3(ins))) &&
			(xavI3(ins) >= 0) &&
			(xavI3(ins) <= lim)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid rotate operand")
		}
	case alSym("and-bm"), alSym("orr-bm"), alSym("eor-bm"), alSym("and-bm0"), alSym("orr-bm0"), alSym("eor-bm0"):
		if ((n == 5) &&
			alTruthy(xavA64Gpr30P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64FxP(xavI3(ins))) &&
			(xavI3(ins) >= 0) &&
			(xavI3(ins) <= 63) &&
			alTruthy(xavA64FxP(xavI4(ins))) &&
			(xavI4(ins) >= 0) &&
			(xavI4(ins) <= 63)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid logical bitmask operand (rd=31 writes sp)")
		}
	case alSym("ubfm"), alSym("sbfm"):
		if ((n == 5) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64FxP(xavI3(ins))) &&
			(xavI3(ins) >= 0) &&
			(xavI3(ins) <= 63) &&
			alTruthy(xavA64FxP(xavI4(ins))) &&
			(xavI4(ins) >= 0) &&
			(xavI4(ins) <= 63)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid bitfield operand")
		}
	case alSym("tst-bm"), alSym("tst-bm0"):
		if ((n == 4) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64FxP(xavI2(ins))) &&
			(xavI2(ins) >= 0) &&
			(xavI2(ins) <= 63) &&
			alTruthy(xavA64FxP(xavI3(ins))) &&
			(xavI3(ins) >= 0) &&
			(xavI3(ins) <= 63)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid tst-bm operand")
		}
	case alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("fcsel-d"):
		if ((n == 5) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64Reg31P(xavI3(ins))) &&
			alTruthy(xavA64CcP(xavI4(ins)))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid csel operand")
		}
	case alSym("cset"):
		if ((n == 3) && alTruthy(xavA64Reg31P(xavI1(ins))) && alTruthy(xavA64CcP(xavI2(ins)))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid cset operand")
		}
	default:
		return xavA64ChkInstG2(ins, fnName, idx, op, n)
	}
}

// Validate operands for AArch64 instruction group 2 (loads/stores, pairs, branches, barriers, NEON).
// local
func xavA64ChkInstG2(ins []any, fnName string, idx int64, op any, n int64) string {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldur-x"), alSym("stur-x"), alSym("ldur-w"), alSym("stur-w"), alSym("ldursw-x"), alSym("ldur-h"), alSym("stur-h"), alSym("ldursh-x"), alSym("ldur-b"), alSym("stur-b"), alSym("ldursb-x"), alSym("ldur-d"), alSym("stur-d"), alSym("ldur-s"), alSym("stur-s"), alSym("ldur-q"), alSym("stur-q"):
		if ((n == 4) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64FxP(xavI3(ins))) &&
			(xavI3(ins) >= -256) &&
			(xavI3(ins) <= 255)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid unscaled mem simm9 operand")
		}
	case alSym("ldr-x"), alSym("str-x"), alSym("ldr-w"), alSym("str-w"), alSym("ldrsw-x"), alSym("ldr-h"), alSym("str-h"), alSym("ldrsh-x"), alSym("ldr-b"), alSym("str-b"), alSym("ldrsb-x"), alSym("ldr-d"), alSym("str-d"), alSym("ldr-s"), alSym("str-s"), alSym("ldr-q"), alSym("str-q"):
		sc := xavA64MemScale(op)
		if ((n == 4) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64FxP(xavI3(ins))) &&
			(xavI3(ins) >= 0) &&
			(xavI3(ins) <= alWrap((4095 * sc))) &&
			(alMod(xavI3(ins), sc) == 0)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid scaled mem operand")
		}
	case alSym("ldr-rx"), alSym("str-rx"), alSym("ldr-rw"), alSym("str-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("str-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("str-rb"), alSym("ldrsb-rx"), alSym("ldr-rd"), alSym("str-rd"), alSym("ldr-rs"), alSym("str-rs"), alSym("ldr-rq"), alSym("str-rq"):
		if ((n == 5) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64Reg31P(xavI3(ins))) &&
			alTruthy(xavA64FxP(xavI4(ins))) &&
			((xavI4(ins) == 0) || (xavI4(ins) == 1))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid reg-offset mem operand")
		}
	case alSym("stp-pre"):
		if (!((n == 5) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64Reg31P(xavI3(ins))) &&
			alTruthy(xavA64FxP(xavI4(ins))) &&
			(xavI4(ins) >= -64) &&
			(xavI4(ins) <= 63))) {
			return alCat(fnName, "@", alStr(idx), ": invalid stp-pre operand")
		} else if (!(xavI3(ins) == 31)) {
			return alCat(fnName, "@", alStr(idx), ": forbidden stp-pre writeback on non-sp base x", alStr(xavI3(ins)))
		} else {
			return ""
		}
	case alSym("stp-off"), alSym("stp-d-off"), alSym("stp-q-off"):
		if ((n == 5) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64Reg31P(xavI3(ins))) &&
			alTruthy(xavA64FxP(xavI4(ins))) &&
			(xavI4(ins) >= -64) &&
			(xavI4(ins) <= 63)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid stp pair operand")
		}
	case alSym("ldp-post"):
		if (!((n == 5) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			(!(xavI1(ins) == xavI2(ins))) &&
			alTruthy(xavA64Reg31P(xavI3(ins))) &&
			alTruthy(xavA64FxP(xavI4(ins))) &&
			(xavI4(ins) >= -64) &&
			(xavI4(ins) <= 63))) {
			return alCat(fnName, "@", alStr(idx), ": invalid ldp-post operand")
		} else if (!(xavI3(ins) == 31)) {
			return alCat(fnName, "@", alStr(idx), ": forbidden ldp-post writeback on non-sp base x", alStr(xavI3(ins)))
		} else {
			return ""
		}
	case alSym("ldp-off"), alSym("ldp-d-off"), alSym("ldp-q-off"):
		if ((n == 5) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			(!(xavI1(ins) == xavI2(ins))) &&
			alTruthy(xavA64Reg31P(xavI3(ins))) &&
			alTruthy(xavA64FxP(xavI4(ins))) &&
			(xavI4(ins) >= -64) &&
			(xavI4(ins) <= 63)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid ldp pair operand")
		}
	case alSym("b"), alSym("bl"):
		if ((n == 2) && (!(xavI1(ins) == nil))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": missing branch target")
		}
	case alSym("bcond"):
		if ((n == 3) && alTruthy(xavA64CcP(xavI1(ins))) && (!(xavI2(ins) == nil))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid bcond operand")
		}
	case alSym("cbz"), alSym("cbnz"):
		if ((n == 3) && alTruthy(xavA64Gpr30P(xavI1(ins))) && (!(xavI2(ins) == nil))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid cbz/cbnz operand")
		}
	case alSym("tbz"), alSym("tbnz"):
		if ((n == 4) &&
			alTruthy(xavA64Gpr30P(xavI1(ins))) &&
			alTruthy(xavA64FxP(xavI2(ins))) &&
			(xavI2(ins) >= 0) &&
			(xavI2(ins) <= 63) &&
			(!(xavI3(ins) == nil))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid tbz/tbnz operand")
		}
	case alSym("adr-lbl"):
		if ((n == 3) && alTruthy(xavA64Reg31P(xavI1(ins))) && (!(xavI2(ins) == nil))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid adr-lbl operand")
		}
	case alSym("adr-lbl-add"):
		if ((n == 4) &&
			alTruthy(xavA64Gpr30P(xavI1(ins))) &&
			(!(xavI2(ins) == nil)) &&
			alTruthy(xavA64FxP(xavI3(ins))) &&
			(xavI3(ins) >= 0) &&
			(xavI3(ins) <= 7)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid adr-lbl-add operand")
		}
	case alSym("adr-ldr-x"):
		if ((n == 3) && alTruthy(xavA64Gpr30P(xavI1(ins))) && (!(xavI2(ins) == nil))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid adr-ldr-x operand")
		}
	case alSym("adr-str-x"):
		if ((n == 4) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Gpr30P(xavI2(ins))) &&
			(!(xavI1(ins) == xavI2(ins))) &&
			(!(xavI3(ins) == nil))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid adr-str-x operand")
		}
	case alSym("br"), alSym("blr"):
		if ((n == 2) && alTruthy(xavA64Gpr30P(xavI1(ins)))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid indirect branch operand")
		}
	case alSym("ret"), alSym("nop"), alSym("dmb-ish"), alSym("dmb-ishld"), alSym("dmb-oshld"), alSym("dmb-osh"), alSym("dsb-ish"), alSym("dsb-ishst"), alSym("dsb-sy"), alSym("isb"), alSym("yield"), alSym("clrex"):
		if (n == 1) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": unexpected operand on nullary op")
		}
	case alSym("align32"):
		if ((n == 1) && (idx == 0)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": align32 is only allowed at function entry (index 0)")
		}
	case alSym("brk"):
		if ((n == 2) && alTruthy(xavA64FxP(xavI1(ins))) && (xavI1(ins) == 0)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid brk immediate")
		}
	case alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-bsl"):
		if ((n == 5) &&
			alTruthy(xavA64VArrP(op, xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64Reg31P(xavI3(ins))) &&
			alTruthy(xavA64Reg31P(xavI4(ins)))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid NEON 3-reg operand")
		}
	case alSym("v-eor"):
		if (((n == 5) &&
				alTruthy(xavA64VArrP(op, xavI1(ins))) &&
				alTruthy(xavA64Reg31P(xavI2(ins))) &&
				alTruthy(xavA64Reg31P(xavI3(ins))) &&
				alTruthy(xavA64Reg31P(xavI4(ins)))) ||
			((n == 4) &&
				alTruthy(xavA64Reg31P(xavI1(ins))) &&
				alTruthy(xavA64Reg31P(xavI2(ins))) &&
				alTruthy(xavA64Reg31P(xavI3(ins))))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid NEON v-eor operand")
		}
	case alSym("v-mov"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-fcvtl-h"), alSym("v-fcvtl2-h"), alSym("v-fcvtn-h"), alSym("v-fcvtn2-h"), alSym("v-sxtl"), alSym("v-addp-d"), alSym("v-faddp-d"), alSym("v-rev32"), alSym("v-sha1h"), alSym("v-sha1su1"), alSym("v-sha256su0"), alSym("v-saddlp-s4"):
		if ((n == 3) && alTruthy(xavA64Reg31P(xavI1(ins))) && alTruthy(xavA64Reg31P(xavI2(ins)))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid NEON 2-reg operand")
		}
	case alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-dup-gpr"), alSym("v-fsqrt"):
		if ((n == 4) &&
			alTruthy(xavA64VArrP(op, xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64Reg31P(xavI3(ins)))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid NEON 2-reg-arr operand")
		}
	case alSym("v-ushr"), alSym("v-usra"):
		if ((n == 5) &&
			alTruthy(xavA64VArrP(op, xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64Reg31P(xavI3(ins))) &&
			alTruthy(xavA64FxP(xavI4(ins))) &&
			(xavI4(ins) >= 1) &&
			(xavI4(ins) <= xavA64VEbits(xavI1(ins)))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid NEON shift operand")
		}
	case alSym("v-dup-elt"):
		if ((n == 5) &&
			alTruthy(xavA64VArrP(op, xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64Reg31P(xavI3(ins))) &&
			alTruthy(xavA64VLaneP(xavA64VEbits(xavI1(ins)), xavI4(ins)))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid NEON dup-elt operand")
		}
	case alSym("v-dup-s"), alSym("v-dup-d"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"):
		eb := func() any {
			__xar_case_k_2 := op
			switch __xar_case_k_2 {
			case alSym("v-umov-b"), alSym("v-smov-b"):
				return 8
			case alSym("v-umov-h"), alSym("v-smov-h"):
				return 16
			case alSym("v-dup-s"), alSym("v-umov-s"), alSym("v-smov-s"):
				return 32
			default:
				return 64
			}
		}()
		if ((n == 4) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64Reg31P(xavI2(ins))) &&
			alTruthy(xavA64VLaneP(eb, xavI3(ins)))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid NEON lane operand")
		}
	case alSym("v-movi0"):
		if ((n == 2) && alTruthy(xavA64Reg31P(xavI1(ins)))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid NEON movi0 operand")
		}
	case alSym("fmov-di"):
		if ((n == 3) &&
			alTruthy(xavA64Reg31P(xavI1(ins))) &&
			alTruthy(xavA64FxP(xavI2(ins))) &&
			(xavI2(ins) >= 0) &&
			(xavI2(ins) <= 255)) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid fmov immediate operand")
		}
	default:
		return alCat(fnName, "@", alStr(idx), ": unknown or disallowed AArch64 opcode: ", alStr(op))
	}
}

// Validate one symbolic AArch64 instruction for privileged opcodes, standalone `brk`, and operand legality.
func xavA64CheckInstOp(ins any, fnName string, idx int64, prevTrapBl bool, strictP bool, allowPriv bool) string {
	if (!pairp(ins)) {
		return alCat(fnName, "@", alStr(idx), ": non-list AArch64 instruction")
	} else if alTruthy(xavA64D4aPrivOpP(alHead(ins))) {
		return xavA64ChkD4aOp(ins, fnName, idx, strictP, allowPriv)
	} else if alTruthy(xavA64PrivOpP(alHead(ins))) {
		return alCat(fnName, "@", alStr(idx), ": forbidden privileged/system instruction: ", alStr(alHead(ins)))
	} else if (alEq(alHead(ins), alSym("brk")) && (!alTruthy(prevTrapBl))) {
		return alCat(fnName, "@", alStr(idx), ": forbidden standalone brk instruction outside trap stub")
	} else {
		return xavA64ChkInstG1(ins, fnName, idx, alHead(ins))
	}
}

// Return true when `lbl` names an intra-function local block or trampoline label.
func xavA64LocalLblP(lbl any) bool {
	if alTruthy(fixnump(lbl)) {
		return true
	} else if (!stringp(lbl)) {
		return nil
	} else if ((alLen(lbl) >= 2) && alTruthy(stringEqAt(lbl, 0, ".L"))) {
		return true
	} else if ((alLen(lbl) >= 5) &&
		(alTruthy(stringEqAt(lbl, 0, "xjta_")) ||
			alTruthy(stringEqAt(lbl, 0, "xjtd_")) ||
			alTruthy(stringEqAt(lbl, 0, "xjtb_")))) {
		return true
	} else {
		return nil
	}
}

// Return true when `lbl` names a static data/table/closure object that must never be jumped or called directly.
// local
func xavA64DataLblP(lbl any) bool {
	if (!stringp(lbl)) {
		return nil
	} else {
		return (alTruthy(xavStrStartsWithP(lbl, "xjtbl_")) ||
			alTruthy(xavStrStartsWithP(lbl, "xstr_")) ||
			alTruthy(xavStrStartsWithP(lbl, "xraw_")) ||
			alTruthy(xavStrStartsWithP(lbl, "xglb_")) ||
			alTruthy(xavStrStartsWithP(lbl, "xbig_")) ||
			alTruthy(xavStrStartsWithP(lbl, "xsym_")) ||
			alTruthy(xavStrStartsWithP(lbl, "xquo_")) ||
			alTruthy(xavStrStartsWithP(lbl, "xf64_")) ||
			alTruthy(xavStrStartsWithP(lbl, "xclo_")) ||
			alTruthy(xavStrStartsWithP(lbl, "xrt_")) ||
			alTruthy(xavStrStartsWithP(lbl, "rt_clo_")) ||
			alTruthy(xavStrStartsWithP(lbl, "rt_acr_clo_")))
	}
}

// Return true when `lbl` is a noreturn runtime trap or unwind label (never wildcarding `rt_sb_`, since
// `rt_sandbox_tick` and `rt_sb_chk_cap` return normally).
func xavA64TrapLblP(lbl any) bool {
	return (stringp(lbl) &&
		(!(alEqual(lbl, "rt_err_i64_msg"))) &&
		(alTruthy(xavTrapLabelP(lbl)) ||
			alTruthy(xavStrStartsWithP(lbl, "rt_err_")) ||
			alEqual(lbl, "rt_sb_stack_err") ||
			alEqual(lbl, "rt_sb_cap_err") ||
			alEqual(lbl, "rt_sandbox_fuel_err") ||
			alEqual(lbl, "rt_prim_oob") ||
			alEqual(lbl, "rt_div_zero") ||
			alEqual(lbl, "rt_fx_ovf") ||
			alEqual(lbl, "rt_type_err") ||
			alEqual(lbl, "rt_gc_oom") ||
			alEqual(lbl, "rt_fatal_str") ||
			alEqual(lbl, "rt_bad_ret") ||
			alEqual(lbl, "rt_error") ||
			alEqual(lbl, "rt_b_error") ||
			alEqual(lbl, "rt_unwind_return")))
}

// Check call/tail-branch target `tgt` against Tier A (defined function entries, callable `rt_*`, or externally
// callable entries xav-env-ext-call-p) and Tier B (`--strict-unpriv`) runtime/module policies.
func xavA64TargetPolicyErr(tgt any, fnEntries XaiStrSet, strictP bool, fnName string, idx int64) string {
	if (!stringp(tgt)) {
		return alCat(fnName, "@", alStr(idx), ": invalid non-string external target: ", alStr(tgt))
	} else if alTruthy(xavA64DataLblP(tgt)) {
		return alCat(fnName, "@", alStr(idx), ": forbidden transfer to data/closure label: ", tgt)
	} else if alTruthy(xavStrStartsWithP(tgt, "rt_")) {
		if (xavAmirVecScratchSize(tgt) > 0) {
			return alCat(fnName, "@", alStr(idx), ": x86-64-only scratch helper on AArch64: ", tgt)
		} else if alEqual(tgt, "rt_x64_wr_slow") {
			return alCat(fnName, "@", alStr(idx), ": x86-64-only helper on AArch64: ", tgt)
		} else if (!alTruthy(xavAmirRtCallableP(tgt))) {
			return alCat(fnName, "@", alStr(idx), ": non-user-callable runtime routine: ", tgt)
		} else if (alTruthy(strictP) && (!alTruthy(xavAmirRtStrictUnprivP(tgt)))) {
			return alCat(fnName, "@", alStr(idx), ": forbidden effectful runtime routine under --strict-unpriv: ", tgt)
		} else {
			return ""
		}
	} else if alHas(fnEntries, tgt) {
		return ""
	} else if alTruthy(strictP) {
		return alCat(fnName, "@", alStr(idx), ": forbidden cross-unit call/jump under --strict-unpriv: ", tgt)
	} else if (!alTruthy(xavEnvExtCallP(tgt))) {
		return alCat(fnName, "@", alStr(idx), ": forbidden cross-unit call/jump to non-exported label: ", tgt)
	} else {
		return ""
	}
}

// Check `adr-lbl` / `adr-lbl-add` target `lbl` against Tier A/B closure and cross-unit policies, and (both tiers)
// reject runtime data, trampoline, or internal labels other than static closures and user-callable routines (the
// address of a runtime cell such as `rt_sa_main_tc` would hand MIR an untracked thread-context alias).
// local
func xavA64AdrPolicyErr(lbl any, fnEntries XaiStrSet, localLbls XaiStrSet, strictP bool, fnName string, idx int64) string {
	if (!stringp(lbl)) {
		if (alTruthy(fixnump(lbl)) && alHas(localLbls, xavLblKey(lbl))) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": adr-lbl references undefined local label: ", alStr(lbl))
		}
	} else if alTruthy(xavA64LocalLblP(lbl)) {
		if alHas(localLbls, lbl) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": adr-lbl references undefined local label: ", lbl)
		}
	} else if (alTruthy(xavAmirRtReservedLblP(lbl)) || alTruthy(xavAmirRtTrampCodeLblP(lbl))) {
		return alCat(fnName, "@", alStr(idx), ": forbidden adr-lbl of runtime or trampoline label: ", lbl)
	} else if (alTruthy(xavStrStartsWithP(lbl, "rt_")) &&
		(!alTruthy(xavA64CloLblP(lbl))) &&
		((!alTruthy(xavAmirRtCallableP(lbl))) ||
			(xavAmirVecScratchSize(lbl) > 0) ||
			alEqual(lbl, "rt_x64_wr_slow"))) {
		return alCat(fnName, "@", alStr(idx), ": forbidden adr-lbl of runtime data or internal label: ", lbl)
	} else if (alTruthy(strictP) && (!alTruthy(xavAmirCloStrictUnprivP(lbl)))) {
		return alCat(fnName, "@", alStr(idx), ": forbidden adr-lbl of effectful builtin closure under --strict-unpriv: ", lbl)
	} else if ((alTruthy(xavAmirUserNsP(lbl, "xfn_")) || alTruthy(xavAmirUserNsP(lbl, "xfn:"))) &&
		(!(alHas(fnEntries, lbl)))) {
		if alTruthy(strictP) {
			return alCat(fnName, "@", alStr(idx), ": forbidden cross-unit code address under --strict-unpriv: ", lbl)
		} else if (!alTruthy(xavEnvExtCallP(lbl))) {
			return alCat(fnName, "@", alStr(idx), ": forbidden cross-unit adr-lbl of non-exported code label: ", lbl)
		} else {
			return ""
		}
	} else {
		return ""
	}
}

// Check the `adr-ldr-x` (PC-relative load) label: only static value cells (module data, `rt_val_*`) may be read, never
// a local or function code label, a jump table, or another runtime cell (e.g. the thread-context pointer
// `rt_sa_main_tc`, which would escape TC provenance tracking).
// local
func xavA64AdrLdrPolicyErr(lbl any, fnEntries XaiStrSet, fnName string, idx int64) string {
	if (!stringp(lbl)) {
		return alCat(fnName, "@", alStr(idx), ": forbidden adr-ldr-x of local code label: ", alStr(lbl))
	} else if (alTruthy(xavA64LocalLblP(lbl)) ||
		alHas(fnEntries, lbl) ||
		alTruthy(xavAmirUserNsP(lbl, "xfn_")) ||
		alTruthy(xavAmirUserNsP(lbl, "xfn:")) ||
		alTruthy(xavAmirUserNsP(lbl, "xjtbl_")) ||
		alTruthy(xavAmirRtTrampCodeLblP(lbl))) {
		return alCat(fnName, "@", alStr(idx), ": forbidden adr-ldr-x of code or jump-table label: ", lbl)
	} else if (alTruthy(xavAmirRtReservedLblP(lbl)) ||
		(alTruthy(xavStrStartsWithP(lbl, "rt_")) && (!(alTruthy(xavStrStartsWithP(lbl, "rt_val_")))))) {
		return alCat(fnName, "@", alStr(idx), ": forbidden adr-ldr-x of runtime cell: ", lbl)
	} else {
		return ""
	}
}

// True when `adr-ldr-x` label `lbl` names a cell holding a tagged Alien value (module global `xglb_*`, interned symbol
// `xsym_*`, quoted constant `xq_*`, bignum `xbig_*`, runtime constant `rt_val_*`), not raw constant-pool bits.
// local
func xavA64ValueCellLblP(lbl any) bool {
	return (stringp(lbl) &&
		(alTruthy(xavStrStartsWithP(lbl, "xglb_")) ||
			alTruthy(xavStrStartsWithP(lbl, "xsym_")) ||
			alTruthy(xavStrStartsWithP(lbl, "xq_")) ||
			alTruthy(xavStrStartsWithP(lbl, "xbig_")) ||
			alTruthy(xavStrStartsWithP(lbl, "rt_val_"))))
}

// Return the bitmask of GPRs `0..30` written by `ins` (excluding `sp=31`, including `stp-pre`/`ldp-post` base
// writeback and `bl`/`blr` caller-saved `x0..x17` + `x30`).
// local
func xavA64GprWriteMask(ins []any) int64 {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("add-i"), alSym("mov-rr"), alSym("movz"), alSym("adr-lbl-add"), alSym("sub-i"), alSym("ldur-x"), alSym("ldr-x"), alSym("and-bm"), alSym("ubfm"), alSym("sbfm"), alSym("add-r"), alSym("sub-r"), alSym("cset"), alSym("adr-ldr-x"), alSym("movk"), alSym("csel"), alSym("orr-r"), alSym("eor-r"), alSym("and-r"), alSym("mul"), alSym("adr-lbl"), alSym("add-i12"), alSym("sub-i12"), alSym("movn"), alSym("neg-r"), alSym("mvn-r"), alSym("bic-r"), alSym("orr-bm"), alSym("eor-bm"), alSym("adds-i"), alSym("subs-i"), alSym("adds-r"), alSym("subs-r"), alSym("sdiv"), alSym("udiv"):
		r1 := xavI1(ins)
		if (alTruthy(fixnump(r1)) && (r1 >= 0) && (r1 < 31)) {
			return xavBit(r1)
		} else {
			return 0
		}
	case alSym("stp-off"), alSym("stur-x"), alSym("str-x"), alSym("lbl"), alSym("bcond"), alSym("cmp-i"), alSym("b"), alSym("cmp-r"), alSym("cbz"), alSym("cbnz"), alSym("tst-bm"), alSym("ret"), alSym("brk"):
		return 0
	case alSym("bl"), alSym("blr"):
		return (262143 | xavBit(30))
	case alSym("ldp-off"):
		r1 := xavI1(ins)
		r2 := xavI2(ins)
		return (func() any { if (r1 < 31) { return xavBit(r1) }; return 0 }() | func() any { if (r2 < 31) { return xavBit(r2) }; return 0 }())
	case alSym("stp-pre"):
		rb := xavI3(ins)
		if (rb < 31) {
			return xavBit(rb)
		} else {
			return 0
		}
	case alSym("ldp-post"):
		r1 := xavI1(ins)
		r2 := xavI2(ins)
		rb := xavI3(ins)
		return (func() any { if (r1 < 31) { return xavBit(r1) }; return 0 }() | (func() any { if (r2 < 31) { return xavBit(r2) }; return 0 }() | func() any { if (rb < 31) { return xavBit(rb) }; return 0 }()))
	case alSym("tbz"), alSym("tbnz"), alSym("br"), alSym("nop"), alSym("align32"), alSym("dmb-ish"), alSym("dmb-ishld"), alSym("dmb-oshld"), alSym("dmb-osh"), alSym("dsb-ish"), alSym("dsb-ishst"), alSym("dsb-sy"), alSym("isb"), alSym("wfi"), alSym("yield"), alSym("clrex"), alSym("msr-sysreg"), alSym("dc-cvac"), alSym("dc-civac"), alSym("dc-ivac"), alSym("ic-ivau"), alSym("tlbi-aside1is"), alSym("tlbi-vae1is"), alSym("msr-daifset"), alSym("msr-daifclr"), alSym("cmp-sp"), alSym("cmp-r-asr63"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("cmp-i12"), alSym("cmn-i"), alSym("cmn-i12"), alSym("ccmp-i"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"), alSym("tst-bm0"), alSym("str-w"), alSym("str-h"), alSym("str-b"), alSym("str-d"), alSym("str-s"), alSym("str-q"), alSym("stur-w"), alSym("stur-h"), alSym("stur-b"), alSym("stur-d"), alSym("stur-s"), alSym("stur-q"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"), alSym("stp-d-off"), alSym("stp-q-off"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"), alSym("ldr-d"), alSym("ldr-s"), alSym("ldr-q"), alSym("ldur-d"), alSym("ldur-s"), alSym("ldur-q"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("ldp-d-off"), alSym("ldp-q-off"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmadd-d"), alSym("fmsub-d"), alSym("fcmp-d"), alSym("fcsel-d"), alSym("fmov-dd"), alSym("fmov-dx"), alSym("scvtf-dx"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fsqrt-s"), alSym("fmadd-s"), alSym("fmsub-s"), alSym("fcmp-s"), alSym("fmov-ss"), alSym("fmov-sx"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("cnt-8b"), alSym("addv-8b"), alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fsqrt"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"), alSym("v-mov"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-sxtl"), alSym("v-ushr"), alSym("v-usra"), alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-addp-d"), alSym("v-faddp-d"), alSym("v-dup-gpr"), alSym("v-dup-elt"), alSym("v-dup-s"), alSym("v-dup-d"), alSym("v-movi0"), alSym("fmov-di"), alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-saddlp-s4"), alSym("v-sdot-s4"), alSym("v-zip1-d"), alSym("v-fcvtl-h"), alSym("v-fcvtl2-h"), alSym("v-fcvtn-h"), alSym("v-fcvtn2-h"), alSym("v-rev32"), alSym("v-sha1c"), alSym("v-sha1p"), alSym("v-sha1m"), alSym("v-sha1su0"), alSym("v-sha1h"), alSym("v-sha1su1"), alSym("v-sha256h"), alSym("v-sha256h2"), alSym("v-sha256su0"), alSym("v-sha256su1"):
		return 0
	case alSym("hvc"), alSym("smc"):
		return 262143
	case alSym("adr-str-x"):
		r2 := xavI2(ins)
		if (r2 < 31) {
			return xavBit(r2)
		} else {
			return 0
		}
	case alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"):
		rs := xavI1(ins)
		if (rs < 31) {
			return xavBit(rs)
		} else {
			return 0
		}
	case alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		rt := xavI2(ins)
		if (rt < 31) {
			return xavBit(rt)
		} else {
			return 0
		}
	default:
		r1 := xavI1(ins)
		if (alTruthy(fixnump(r1)) && (r1 >= 0) && (r1 < 31)) {
			return xavBit(r1)
		} else {
			return 0
		}
	}
}

// Return bitmask `(1 << r)` for GPR `r`, including bit 31 only when `sp-p` is true (`reg 31` is SP, not XZR).
// local
func xavA64RegBit(r int64, spP bool) int64 {
	if ((r < 0) || (r > 31)) {
		return 0
	} else if (r == 31) {
		if alTruthy(spP) {
			return xavBit(31)
		} else {
			return 0
		}
	} else {
		return xavBit(r)
	}
}

// Return the bitmask of GPR value-source operands read by `ins` (excluding memory base registers on loads/stores,
// and distinguishing `reg 31` = SP vs XZR per opcode matching `xa-be-a64-inst-word`).
// local
func xavA64GprValReadMask(ins []any) int64 {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("movz"), alSym("adr-lbl-add"), alSym("lbl"), alSym("bl"), alSym("bcond"), alSym("ldur-x"), alSym("ldr-x"), alSym("ldp-off"), alSym("b"), alSym("ret"), alSym("cset"), alSym("adr-lbl"), alSym("adr-ldr-x"), alSym("ldp-post"), alSym("brk"):
		return 0
	case alSym("add-i"), alSym("mov-rr"), alSym("sub-i"):
		return xavA64RegBit(xavI2(ins), true)
	case alSym("and-bm"), alSym("ubfm"), alSym("sbfm"), alSym("orr-bm"), alSym("eor-bm"), alSym("mvn-r"), alSym("neg-r"):
		return xavA64RegBit(xavI2(ins), nil)
	case alSym("add-r"), alSym("sub-r"), alSym("orr-r"), alSym("eor-r"), alSym("and-r"), alSym("bic-r"), alSym("mul"), alSym("csel"), alSym("adds-r"), alSym("subs-r"):
		return (xavA64RegBit(xavI2(ins), nil) | xavA64RegBit(xavI3(ins), nil))
	case alSym("stp-off"):
		return (xavA64RegBit(xavI1(ins), nil) | xavA64RegBit(xavI2(ins), nil))
	case alSym("stur-x"), alSym("str-x"), alSym("msr-sysreg"), alSym("dc-cvac"), alSym("dc-civac"), alSym("dc-ivac"), alSym("ic-ivau"), alSym("tlbi-aside1is"), alSym("tlbi-vae1is"):
		return xavA64RegBit(xavI1(ins), nil)
	case alSym("cmp-i"):
		return xavA64RegBit(xavI1(ins), true)
	case alSym("hvc"), alSym("smc"):
		return 15
	case alSym("nop"), alSym("align32"), alSym("dmb-ish"), alSym("dmb-ishld"), alSym("dmb-oshld"), alSym("dmb-osh"), alSym("dsb-ish"), alSym("dsb-ishst"), alSym("dsb-sy"), alSym("isb"), alSym("wfi"), alSym("yield"), alSym("clrex"), alSym("movn"), alSym("mrs-sysreg"), alSym("msr-daifset"), alSym("msr-daifclr"), alSym("ldr-w"), alSym("ldrsw-x"), alSym("ldr-h"), alSym("ldrsh-x"), alSym("ldr-b"), alSym("ldrsb-x"), alSym("ldr-d"), alSym("ldr-s"), alSym("ldr-q"), alSym("ldur-w"), alSym("ldursw-x"), alSym("ldur-h"), alSym("ldursh-x"), alSym("ldur-b"), alSym("ldursb-x"), alSym("ldur-d"), alSym("ldur-s"), alSym("ldur-q"), alSym("ldp-d-off"), alSym("ldp-q-off"), alSym("ldar-x"), alSym("ldar-w"), alSym("ldar-h"), alSym("ldar-b"), alSym("ldaxr-x"), alSym("ldaxr-w"), alSym("ldaxr-h"), alSym("ldaxr-b"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmadd-d"), alSym("fmsub-d"), alSym("fcmp-d"), alSym("fcsel-d"), alSym("fmov-dd"), alSym("fmov-xd"), alSym("fcvtzs-xd"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fsqrt-s"), alSym("fmadd-s"), alSym("fmsub-s"), alSym("fcmp-s"), alSym("fmov-ss"), alSym("fmov-xs"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("cnt-8b"), alSym("addv-8b"), alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fsqrt"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"), alSym("v-mov"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-sxtl"), alSym("v-ushr"), alSym("v-usra"), alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-addp-d"), alSym("v-faddp-d"), alSym("v-dup-elt"), alSym("v-dup-s"), alSym("v-dup-d"), alSym("v-movi0"), alSym("fmov-di"), alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-saddlp-s4"), alSym("v-sdot-s4"), alSym("v-zip1-d"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"), alSym("v-fcvtl-h"), alSym("v-fcvtl2-h"), alSym("v-fcvtn-h"), alSym("v-fcvtn2-h"), alSym("v-rev32"), alSym("v-sha1c"), alSym("v-sha1p"), alSym("v-sha1m"), alSym("v-sha1su0"), alSym("v-sha1h"), alSym("v-sha1su1"), alSym("v-sha256h"), alSym("v-sha256h2"), alSym("v-sha256su0"), alSym("v-sha256su1"):
		return 0
	case alSym("movk"):
		return xavA64RegBit(xavI1(ins), nil)
	case alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("adds-i12"), alSym("subs-i"), alSym("subs-i12"):
		return xavA64RegBit(xavI2(ins), true)
	case alSym("add-ext"), alSym("sub-ext"):
		return (xavA64RegBit(xavI2(ins), true) | xavA64RegBit(xavI3(ins), nil))
	case alSym("cmp-i12"), alSym("cmn-i"), alSym("cmn-i12"):
		return xavA64RegBit(xavI1(ins), true)
	case alSym("cmp-sp"):
		return (xavA64RegBit(xavI1(ins), true) | xavA64RegBit(xavI2(ins), nil))
	case alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("fmov-dx"), alSym("fmov-sx"), alSym("scvtf-dx"), alSym("ror-i32"), alSym("ror-i64"), alSym("and-bm0"), alSym("orr-bm0"), alSym("eor-bm0"):
		return xavA64RegBit(xavI2(ins), nil)
	case alSym("v-dup-gpr"):
		return xavA64RegBit(xavI3(ins), nil)
	case alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("orn-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("crc32cb"), alSym("crc32ch"), alSym("crc32cw"), alSym("crc32cx"), alSym("csinc"), alSym("csinv"), alSym("csneg"):
		return (xavA64RegBit(xavI2(ins), nil) | xavA64RegBit(xavI3(ins), nil))
	case alSym("madd"), alSym("msub"):
		return (xavA64RegBit(xavI2(ins), nil) | (xavA64RegBit(xavI3(ins), nil) | xavA64RegBit(xavI4(ins), nil)))
	case alSym("cmp-r"), alSym("cmp-r-asr63"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"):
		return (xavA64RegBit(xavI1(ins), nil) | xavA64RegBit(xavI2(ins), nil))
	case alSym("ccmp-i"), alSym("tst-bm"), alSym("tst-bm0"), alSym("cbz"), alSym("cbnz"), alSym("tbz"), alSym("tbnz"), alSym("br"), alSym("blr"), alSym("adr-str-x"), alSym("str-w"), alSym("str-h"), alSym("str-b"), alSym("stur-w"), alSym("stur-h"), alSym("stur-b"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"):
		return xavA64RegBit(xavI1(ins), nil)
	case alSym("stp-pre"):
		return (xavA64RegBit(xavI1(ins), nil) | xavA64RegBit(xavI2(ins), nil))
	case alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"):
		return xavA64RegBit(xavI2(ins), nil)
	case alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"):
		return (xavA64RegBit(xavI1(ins), nil) | xavA64RegBit(xavI2(ins), nil))
	case alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		return xavA64RegBit(xavI1(ins), nil)
	default:
		return 0
	}
}

// Construct a 32-slot AArch64 abstract state vector:
//   0:sp-off 1:framed 2:fp-saved 3:fp-off 4:cs-dirty (bits 0..6 x19..x25, 7..14 d8..d15)
//   5:cs-saves (keys 19..25 GPR, 108..115 d8..d15) 6:ubnds 7:um 8:hp-pre 9:hp-cand 10:hp-rem 11:clo-m 12:clofn-m
//   13:consts 14:tc-ptrs 15:stk-ptrs 16:unk-m 17:ctop-m 18:ccand-m 19:crec-m
//   20:flags 21:x9-save-sp (0 when unsaved, else exact negative sp-off of saved x9)
//   22:elig-m (closure-eligible GPRs) 23:eslots (stack words: bit 1 eligible, bit 2 static-address tainted, bit 4
//      a spilled dead scratch register, xav-a64-dead-spill-p)
//   24:tcf (TC words written here: bit 1 forged / not eligible, bit 2 static-address tainted)
//   25:sa-m (GPRs holding or derived from a static label address)
//   26:hstk (own installed catch handlers: nil never installed, (h (blk sp fp) ...) innermost first, or unk)
//   27:ftop-m (GPRs holding the current catch top, loaded from [x28 + 208] since the last catch-top store or call)
//   28:fsa-m (FP/SIMD registers v0..v31 holding bits derived from a static label address)
//   29:fuel-m (sandbox fuel copies, xav-a64-step-fuel: bits 0..29 x0..x29 equal [x28 + 328], bits 30..59 x0..x29
//      hold it minus a positive immediate)
//   30:env-w (closure-environment identity, xav-a64-step-env: bits 0..28 Q (x0..x28 other than x9 known bit-identical
//      to x9), bits 29..57 WR (clofn-m code words of a guarded closure bit-identical to the current x9), bit 58 EN (x9
//      still holds the closure an x9 reader was entered with, xav-a64-env-en-p)) 31:hdlv (xav-a64-hdlv-post)
//   32:us (allocated but unwritten stack bytes as ascending disjoint entry-SP-relative `(lo . hi)` ranges, xav-a64-step-us)
//   33:cd-m (call-clobbered-dead GPR bitmask for x0..x30, mirroring x86-64 slot 13, xav-a64-step-cd)
//   flags (20): 1 after rt_alloc, 2 x9 verified non-null catch top, 4 x9 spilled, 8 catch top proven null (ztop), 16 mv-marker cleared
// local
func xavA64MkSt(spOff int64, framed any, fpSaved any, fpOff int64, csDirty int64, csSaves XaiIntIntMap, ubnds XaiIntIntMap, um int64, hpPre XaiIntIntMap, hpCand int64, hpRem int64, cloM int64, clofnM int64, consts XaiIntIntMap, tcPtrs XaiIntIntMap, stkPtrs XaiIntIntMap, unkM int64, ctopM int64, ccandM int64, crecM int64, flags int64, x9SaveSp int64, eligM int64, eslots XaiIntIntMap, tcf XaiIntIntMap, saM int64, hstk any, ftopM int64, fsaM int64, fuelM int64, envW int64, hdlv int64, us any, cdM int64) []any {
	return []any{
		spOff,
		framed,
		fpSaved,
		fpOff,
		csDirty,
		csSaves,
		ubnds,
		um,
		hpPre,
		hpCand,
		hpRem,
		cloM,
		clofnM,
		consts,
		tcPtrs,
		stkPtrs,
		unkM,
		ctopM,
		ccandM,
		crecM,
		flags,
		x9SaveSp,
		eligM,
		eslots,
		tcf,
		saM,
		hstk,
		ftopM,
		fsaM,
		fuelM,
		envW,
		hdlv,
		us,
		cdM,
	}
}

// Return the initial AArch64 entry state (sp-off=0, unframed, all callee-saved clean, x28 -> TC+0, only the
// parameter registers x0..x7 closure-eligible).
// local
func xavA64EntrySt() []any {
	return xavA64MkSt(
		0,
		nil,
		nil,
		0,
		0,
		map[any]any{},
		map[any]any{},
		0,
		map[any]any{},
		0,
		0,
		0,
		0,
		map[any]any{},
		alPut(map[any]any{}, 28, 0),
		map[any]any{},
		0,
		0,
		0,
		0,
		31744,
		0,
		255,
		map[any]any{},
		map[any]any{},
		0,
		nil,
		0,
		0,
		0,
		0,
		0,
		nil,
		0,
	)
}

// True when catch-handler stack `h` may hold a record this function installed (or is unknown), so the frame must not
// be left and a potential throw reaches one of its handlers.
// local
func xavA64HstkLiveP(h any) bool {
	return (alEq(h, alSym("unk")) || (pairp(h) && pairp(alTail(h))))
}

// Merge two catch-handler stacks at a CFG join: equal stacks stay, two empty ones become installed-before `(h)`, and
// any other pair is a mismatch (`unk`, which the caller rejects).
// local
func xavA64HstkMerge(a any, b any) any {
	if alEqual(a, b) {
		return a
	} else if ((!alTruthy(xavA64HstkLiveP(a))) && (!alTruthy(xavA64HstkLiveP(b)))) {
		return []any{alSym("h")}
	} else {
		return alSym("unk")
	}
}

// Intersect two `int -> int` maps keeping only keys mapped to the exact same value on both sides.
// local
func xavA64MapEqInterLoop(ks XaiIntList, a XaiIntIntMap, b XaiIntIntMap, acc XaiIntIntMap) XaiIntIntMap {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		if (alHas(b, k) && (alGet(a, k) == alGet(b, k))) {
			return xavA64MapEqInterLoop(alTail(ks), a, b, alPut(acc, k, alGet(a, k)))
		} else {
			return xavA64MapEqInterLoop(alTail(ks), a, b, acc)
		}
	}
}

// Compare two `int -> int` maps by pointer identity, length, then entries (every entry of `a` in `b` with the same
// value: an unordered map-fold, so no sorted key list is built).
// local
func xavA64ImapEqP(a XaiIntIntMap, b XaiIntIntMap) bool {
	if alEq(a, b) {
		return true
	} else if (!(alLen(a) == alLen(b))) {
		return nil
	} else if (alLen(a) == 0) {
		return true
	} else {
		return alMapFold(func(acc bool, k int64, v any) bool {
			return (alTruthy(acc) && alHas(b, k) && (v == alGet(b, k)))
		}, true, a)
	}
}

// Merge two AArch64 unsigned upper-bound maps (`r in 0..30`, bitmask `um`), keeping `max` on common regs.
// local
func xavA64UbndMergeLoop(ks XaiIntList, u1 XaiIntIntMap, u2 XaiIntIntMap, acc XaiIntIntMap, am int64) (XaiIntIntMap, int64) {
	if (ks == nil) {
		return acc, am
	} else {
		r := alHead(ks)
		if alHas(u2, r) {
			v1 := alGet(u1, r)
			v2 := alGet(u2, r)
			if ((!(v1 == v2)) && ((v1 >= 2147483648) || (v2 >= 2147483648))) {
				return xavA64UbndMergeLoop(alTail(ks), u1, u2, acc, am)
			} else {
				return xavA64UbndMergeLoop(
					alTail(ks),
					u1,
					u2,
					alPut(acc, r, func() any { if (v2 > v1) { return v2 }; return v1 }()),
					(am | xavBit(r)),
				)
			}
		} else {
			return xavA64UbndMergeLoop(alTail(ks), u1, u2, acc, am)
		}
	}
}

// Delete every GPR in 31-bit mask `kill` from an `int -> int` map.
// local
func xavA64DelMaskLoop(m XaiIntIntMap, kill int64, r int64) XaiIntIntMap {
	if ((kill == 0) || (alLen(m) == 0)) {
		return m
	} else if ((kill & 1) == 0) {
		return xavA64DelMaskLoop(m, alShr(kill, 1), alWrap((r + 1)))
	} else {
		return xavA64DelMaskLoop(alDel(m, r), alShr(kill, 1), alWrap((r + 1)))
	}
}

// Clear bitmask `kill` from `(ubnds, um)` for GPRs `0..30`.
// local
func xavA64UbndKill(ubnds XaiIntIntMap, um int64, kill int64) (XaiIntIntMap, int64) {
	k := (um & kill)
	if (k == 0) {
		return ubnds, um
	} else {
		return xavA64DelMaskLoop(ubnds, k, 0), (um & (k ^ 2147483647))
	}
}

// Tighten GPR `r`'s exclusive unsigned upper bound (`0 <= unsigned(r) < u`, `u > 0`).
// local
func xavA64UbndTighten(ubnds XaiIntIntMap, um int64, r int64, u int64) (XaiIntIntMap, int64) {
	if ((r < 0) || (r >= 31) || (u <= 0)) {
		return ubnds, um
	} else {
		bit := xavBit(r)
		if (!((um & bit) == 0)) {
			if (u < alGet(ubnds, r)) {
				return alPut(ubnds, r, u), um
			} else {
				return ubnds, um
			}
		} else {
			return alPut(ubnds, r, u), (um | bit)
		}
	}
}

// Exact structural equality of two AArch64 abstract states.
// local
func xavA64StEqP(a []any, b []any) bool {
	return (alEq(a, b) ||
		((alAt(a, 0) == alAt(b, 0)) &&
			alEq(alAt(a, 1), alAt(b, 1)) &&
			alEq(alAt(a, 2), alAt(b, 2)) &&
			(alAt(a, 3) == alAt(b, 3)) &&
			(alAt(a, 4) == alAt(b, 4)) &&
			(alAt(a, 7) == alAt(b, 7)) &&
			(alAt(a, 9) == alAt(b, 9)) &&
			(alAt(a, 10) == alAt(b, 10)) &&
			(alAt(a, 11) == alAt(b, 11)) &&
			(alAt(a, 12) == alAt(b, 12)) &&
			(alAt(a, 16) == alAt(b, 16)) &&
			(alAt(a, 17) == alAt(b, 17)) &&
			(alAt(a, 18) == alAt(b, 18)) &&
			(alAt(a, 19) == alAt(b, 19)) &&
			(alAt(a, 20) == alAt(b, 20)) &&
			(alAt(a, 21) == alAt(b, 21)) &&
			(alAt(a, 22) == alAt(b, 22)) &&
			(alAt(a, 25) == alAt(b, 25)) &&
			(alEq(alAt(a, 26), alAt(b, 26)) || alEqual(alAt(a, 26), alAt(b, 26))) &&
			(alAt(a, 27) == alAt(b, 27)) &&
			(alAt(a, 28) == alAt(b, 28)) &&
			(alAt(a, 29) == alAt(b, 29)) &&
			(alAt(a, 30) == alAt(b, 30)) &&
			(alAt(a, 31) == alAt(b, 31)) &&
			(alAt(a, 33) == alAt(b, 33)) &&
			(alEq(alAt(a, 32), alAt(b, 32)) || alEqual(alAt(a, 32), alAt(b, 32))) &&
			(alEq(alAt(a, 23), alAt(b, 23)) || alTruthy(xavA64ImapEqP(alAt(a, 23), alAt(b, 23)))) &&
			(alEq(alAt(a, 24), alAt(b, 24)) || alTruthy(xavA64ImapEqP(alAt(a, 24), alAt(b, 24)))) &&
			(alEq(alAt(a, 5), alAt(b, 5)) || alTruthy(xavA64ImapEqP(alAt(a, 5), alAt(b, 5)))) &&
			(alEq(alAt(a, 6), alAt(b, 6)) || alTruthy(xavA64ImapEqP(alAt(a, 6), alAt(b, 6)))) &&
			(alEq(alAt(a, 8), alAt(b, 8)) || alTruthy(xavA64ImapEqP(alAt(a, 8), alAt(b, 8)))) &&
			(alEq(alAt(a, 13), alAt(b, 13)) || alTruthy(xavA64ImapEqP(alAt(a, 13), alAt(b, 13)))) &&
			(alEq(alAt(a, 14), alAt(b, 14)) || alTruthy(xavA64ImapEqP(alAt(a, 14), alAt(b, 14)))) &&
			(alEq(alAt(a, 15), alAt(b, 15)) || alTruthy(xavA64ImapEqP(alAt(a, 15), alAt(b, 15))))))
}

// Collect bitmask of keys in `ks` that are missing from `other`, for union tainting at CFG merge.
// local
func xavA64PtrOnlyBLoop(ks XaiIntList, other XaiIntIntMap, unk int64) int64 {
	if (ks == nil) {
		return unk
	} else {
		k := alHead(ks)
		return xavA64PtrOnlyBLoop(
			alTail(ks),
			other,
			func() any { if alHas(other, k) { return unk }; return (unk | xavBit(k)) }(),
		)
	}
}

// Merge two `tc-ptrs` or `stk-ptrs` maps over their key UNION: identical offsets stay exact; one-sided or
// disagreeing keys are tainted into `unk` (with `crec-keep` masking registers proven valid catch records on both edges).
// local
func xavA64PtrMergeA(ks XaiIntList, a XaiIntIntMap, b XaiIntIntMap, crecKeep int64, acc XaiIntIntMap, unk int64) (XaiIntIntMap, int64) {
	if (ks == nil) {
		return acc, unk
	} else {
		k := alHead(ks)
		if (alHas(b, k) && (alGet(a, k) == alGet(b, k))) {
			return xavA64PtrMergeA(alTail(ks), a, b, crecKeep, alPut(acc, k, alGet(a, k)), unk)
		} else if (!((crecKeep & xavBit(k)) == 0)) {
			return xavA64PtrMergeA(alTail(ks), a, b, crecKeep, acc, unk)
		} else {
			return xavA64PtrMergeA(alTail(ks), a, b, crecKeep, acc, (unk | xavBit(k)))
		}
	}
}

// Collect bitmask of GPRs mapped to exact catch-record base offset `8704` in `tc-ptrs`.
// local
func xavA64TcCrecMask(ks XaiIntList, tc XaiIntIntMap, acc int64) int64 {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xavA64TcCrecMask(
			alTail(ks),
			tc,
			func() any { if (alGet(tc, k) == 8704) { return (acc | xavBit(k)) }; return acc }(),
		)
	}
}

// Merge two AArch64 abstract states at a CFG join; fails closed when stack depth or frame status disagrees.
// local
func xavA64StMerge(a []any, b []any, fnName string, blk int64) (bool, []any, string) {
	if (!((alAt(a, 0) == alAt(b, 0)) &&
		alEq(alAt(a, 1), alAt(b, 1)) &&
		alEq(alAt(a, 2), alAt(b, 2)) &&
		(alAt(a, 3) == alAt(b, 3)))) {
		return nil, a, alCat(fnName, "@B", alStr(blk), ": stack/frame mismatch at CFG merge (sp=", alStr(alAt(a, 0)), " vs ", alStr(alAt(b, 0)), ", framed=", alStr(alAt(a, 1)), " vs ", alStr(alAt(b, 1)), ")")
	} else if alTruthy(xavA64StEqP(a, b)) {
		return true, a, ""
	} else if alEq(xavA64HstkMerge(alAt(a, 26), alAt(b, 26)), alSym("unk")) {
		return nil, a, alCat(fnName, "@B", alStr(blk), ": catch handler stack mismatch at CFG merge")
	} else {
		nu, num := func() any {
	if alEq(alAt(a, 6), alAt(b, 6)) {
		return alValues(alAt(a, 6), alAt(a, 7))
	} else if ((alAt(a, 7) & alAt(b, 7)) == 0) {
		return alValues(map[any]any{}, 0)
	} else {
		return xavA64UbndMergeLoop(mapKeys(alAt(a, 6)), alAt(a, 6), alAt(b, 6), map[any]any{}, 0)
	}
}()
		crecA := (alAt(a, 19) | func() any { if ((alAt(a, 20) & 8) == 0) { return 0 }; return xavA64TcCrecMask(mapKeys(alAt(a, 14)), alAt(a, 14), 0) }())
		crecB := (alAt(b, 19) | func() any { if ((alAt(b, 20) & 8) == 0) { return 0 }; return xavA64TcCrecMask(mapKeys(alAt(b, 14)), alAt(b, 14), 0) }())
		ncrec := (crecA & crecB)
		notCrec := (ncrec ^ 2147483647)
		diffBm := (((alAt(a, 17) ^ alAt(b, 17)) | ((alAt(a, 18) ^ alAt(b, 18)) | (crecA ^ crecB))) & notCrec)
		unk0 := (((alAt(a, 16) | alAt(b, 16)) & notCrec) | diffBm)
		ntc, unk1b := func() any {
	if alEq(alAt(a, 14), alAt(b, 14)) {
		return alValues(alAt(a, 14), (unk0 & notCrec))
	} else {
		ntc0, unk1 := xavA64PtrMergeA(mapKeys(alAt(a, 14)), alAt(a, 14), alAt(b, 14), ncrec, map[any]any{}, unk0)
		return alValues(ntc0, (xavA64PtrOnlyBLoop(mapKeys(alAt(b, 14)), alAt(a, 14), unk1) & notCrec))
	}
}()
		nstk, unk3 := func() any {
	if alEq(alAt(a, 15), alAt(b, 15)) {
		return alValues(alAt(a, 15), unk1b)
	} else {
		nstk0, unk2 := xavA64PtrMergeA(mapKeys(alAt(a, 15)), alAt(a, 15), alAt(b, 15), 0, map[any]any{}, unk1b)
		return alValues(nstk0, xavA64PtrOnlyBLoop(mapKeys(alAt(b, 15)), alAt(a, 15), unk2))
	}
}()
		csSaves := func() any {
			if alEq(alAt(a, 5), alAt(b, 5)) {
				return alAt(a, 5)
			} else if ((alLen(alAt(a, 5)) == 0) || (alLen(alAt(b, 5)) == 0)) {
				return map[any]any{}
			} else {
				return xavA64MapEqInterLoop(mapKeys(alAt(a, 5)), alAt(a, 5), alAt(b, 5), map[any]any{})
			}
		}()
		hpPre := xavA64HpPreMerge(alAt(a, 8), alAt(b, 8))
		consts0 := func() any {
			if alEq(alAt(a, 13), alAt(b, 13)) {
				return alAt(a, 13)
			} else if ((alLen(alAt(a, 13)) == 0) || (alLen(alAt(b, 13)) == 0)) {
				return map[any]any{}
			} else {
				return xavA64MapEqInterLoop(mapKeys(alAt(a, 13)), alAt(a, 13), alAt(b, 13), map[any]any{})
			}
		}()
		consts := xavA64MergeDiscConsts(
			consts0,
			alAt(a, 13),
			alAt(b, 13),
			alAt(a, 23),
			alAt(b, 23),
			alAt(a, 25),
			alAt(b, 25),
		)
		hpRem := func() any { if (alAt(a, 10) < alAt(b, 10)) { return alAt(a, 10) }; return alAt(b, 10) }()
		sameX9s := ((alAt(a, 21) < 0) && (alAt(a, 21) == alAt(b, 21)))
		nx9s := func() any { if alTruthy(sameX9s) { return alAt(a, 21) }; return 0 }()
		nflags := xavA64FlagsMerge(alAt(a, 20), alAt(b, 20), sameX9s)
		nelig, neslots, ntcf := xavA64EligMerge(a, b)
		return true, xavA64MkSt(
			alAt(a, 0),
			alAt(a, 1),
			alAt(a, 2),
			alAt(a, 3),
			(alAt(a, 4) | alAt(b, 4)),
			csSaves,
			nu,
			num,
			hpPre,
			(alAt(a, 9) & alAt(b, 9)),
			hpRem,
			(alAt(a, 11) & alAt(b, 11)),
			(alAt(a, 12) & alAt(b, 12)),
			consts,
			ntc,
			nstk,
			unk3,
			(alAt(a, 17) & alAt(b, 17)),
			(alAt(a, 18) & alAt(b, 18)),
			ncrec,
			nflags,
			nx9s,
			nelig,
			neslots,
			ntcf,
			(alAt(a, 25) | alAt(b, 25)),
			xavA64HstkMerge(alAt(a, 26), alAt(b, 26)),
			(alAt(a, 27) & alAt(b, 27)),
			(alAt(a, 28) | alAt(b, 28)),
			(alAt(a, 29) & alAt(b, 29)),
			(alAt(a, 30) & alAt(b, 30)),
			xavA64HdlvMerge(a, b),
			xavUsUnion(alAt(a, 32), alAt(b, 32)),
			(alAt(a, 33) | alAt(b, 33)),
		), ""
	}
}

// Return true when byte span `[elo, ehi)` is completely contained within audited public writable Thread-Context
// (`x28`) slots (Appendix B of docs/AIR.md: 200=extra-argc, 208=catch-top, 216=mv-count, 224=mv-marker,
// 232..263=mv-roots, 328=sandbox-fuel, 512..8703=extra-args [zero control/cap fields], 8704..8735=initial
// catch frame; FFI slots 70016/70024/70056 forbidden under --strict-unpriv). Rejects wide stores spilling out.
// local
func xavA64TcStoreSpanOkP(elo int64, ehi int64, strictP bool) bool {
	w := alWrap((ehi - elo))
	return (((w == 8) &&
			((elo == 200) ||
				(elo == 208) ||
				(elo == 216) ||
				(elo == 224) ||
				(elo == 328) ||
				((!alTruthy(strictP)) && ((elo == 70016) || (elo == 70024) || (elo == 70056))))) ||
		((elo >= 232) && (ehi <= 264) && ((elo & 7) == 0)) ||
		((elo >= 512) && (ehi <= 8704) && ((elo & 7) == 0)) ||
		((elo >= 8704) && (ehi <= 8736) && ((elo & 7) == 0)))
}

// Compute `[lo, hi)` byte bounds of a memory store relative to its base register, or `(values nil -1 0 0)`.
// local
func xavA64StoreSpan(ins []any) (bool, int64, int64, int64) {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("stur-x"), alSym("str-x"), alSym("stur-d"), alSym("str-d"):
		o := xavI3(ins)
		return true, xavI2(ins), o, alWrap((o + 8))
	case alSym("stur-w"), alSym("str-w"), alSym("stur-s"), alSym("str-s"):
		o := xavI3(ins)
		return true, xavI2(ins), o, alWrap((o + 4))
	case alSym("stur-h"), alSym("str-h"):
		o := xavI3(ins)
		return true, xavI2(ins), o, alWrap((o + 2))
	case alSym("stur-b"), alSym("str-b"):
		o := xavI3(ins)
		return true, xavI2(ins), o, alWrap((o + 1))
	case alSym("stur-q"), alSym("str-q"):
		o := xavI3(ins)
		return true, xavI2(ins), o, alWrap((o + 16))
	case alSym("stp-off"), alSym("stp-d-off"):
		o := alWrap((8 * xavI4(ins)))
		return true, xavI3(ins), o, alWrap((o + 16))
	case alSym("stp-q-off"):
		o := alWrap((16 * xavI4(ins)))
		return true, xavI3(ins), o, alWrap((o + 32))
	case alSym("stp-pre"):
		o := alWrap((8 * xavI4(ins)))
		return true, xavI3(ins), o, alWrap((o + 16))
	default:
		return nil, -1, 0, 0
	}
}

// Return the index register `Rm` of a register-offset load or store (`ldr-r*`, `ldrs*-r*`, `str-r*`), or -1. The
// address is `Rn + (Rm << s)`, so with `s = 0` the index is as much an address operand as the base.
// local
func xavA64DynIndex(ins []any) int64 {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"):
		return xavI3(ins)
	default:
		return -1
	}
}

// True when GPR `r` (0..30) holds a frame, stack, TC, catch or unknown-offset pointer (x28, x29, `tc-ptrs`, `stk-ptrs`,
// `unk-m`, `ctop-m`, `ccand-m`, `crec-m`), which no indexed or atomic store may use as an address operand.
// local
func xavA64FramePtrRegP(r int64, st []any) bool {
	return ((r == 28) ||
		(r == 29) ||
		(r == 30) ||
		alHas(alAt(st, 14), r) ||
		alHas(alAt(st, 15), r) ||
		((r < 31) &&
			(!(((alAt(st, 16) | (alAt(st, 17) | (alAt(st, 18) | alAt(st, 19)))) & xavBit(r)) == 0))))
}

// Return base register for an indexed or atomic store (`str-r*`, `stlr-*`, `stlxr-*`, LSE atomics), or -1.
// local
func xavA64DynStoreBase(ins []any) int64 {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"):
		return xavI2(ins)
	case alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		return xavI3(ins)
	default:
		return -1
	}
}

// Return the bitmask of the GPR keys (0..30) of register map `m` (an unordered map-fold over its keys).
// local
func xavA64MapBitmask(m XaiIntIntMap) int64 {
	if (alLen(m) == 0) {
		return 0
	} else {
		return alMapFold(func(acc int64, r int64, _v any) int64 {
			if ((r >= 0) && (r < 31)) {
				return (acc | xavBit(r))
			} else {
				return acc
			}
		}, 0, m)
	}
}

// Return the bitmask of all GPRs (0..30) holding tracked or unknown TC/frame/stack/catch pointer provenance.
// local
func xavA64AllPtrMask(st []any) int64 {
	return (1879048192 | (alAt(st, 16) | (alAt(st, 17) | (alAt(st, 18) | (alAt(st, 19) | (func() any { if (alLen(alAt(st, 14)) <= 1) { return 0 }; return xavA64MapBitmask(alAt(st, 14)) }() | xavA64MapBitmask(alAt(st, 15))))))))
}

// Resolve a stack base register (`31`=SP, `29`=FP when framed, or `stk-ptrs`) to its entry-SP-relative offset.
// local
func xavA64StkBaseOff(base int64, st []any) (bool, int64) {
	if (base == 31) {
		return true, alAt(st, 0)
	} else if ((base == 29) && alTruthy(alAt(st, 1))) {
		return true, alAt(st, 3)
	} else if alHas(alAt(st, 15), base) {
		return true, alGet(alAt(st, 15), base)
	} else {
		return nil, 0
	}
}

// True when `[base + disp]` is the thread-context word at byte offset `off` in state `st` (through x28 or an exact
// `tc-ptrs` copy of it).
// local
func xavA64TcOffP(st []any, base any, disp any, off int64) bool {
	return (alTruthy(fixnump(base)) &&
		alTruthy(fixnump(disp)) &&
		(((base == 28) && (disp == off)) ||
			(alHas(alAt(st, 14), base) && (alWrap((alGet(alAt(st, 14), base) + disp)) == off))))
}

// True when TC store `ins` at offset `elo` may write the sandbox fuel word: only a whole `str-x` / `stur-x` of a GPR
// holding the current fuel minus a positive immediate (fuel-m bits 30..59), the compiler's fuel tick, so guest code
// can never reset or raise its own budget (W6-A R3).
// local
func xavA64FuelStoreOkP(ins []any, st []any, elo int64) bool {
	rt := xavI1(ins)
	return ((alEq(alHead(ins), alSym("str-x")) || alEq(alHead(ins), alSym("stur-x"))) &&
		(elo == 328) &&
		alTruthy(fixnump(rt)) &&
		(rt < 30) &&
		(!((alShr(alAt(st, 29), 30) & xavBit(rt)) == 0)))
}

// True when local label `lbl` of `imap` starts a block whose first instruction calls or branches to
// rt_sandbox_fuel_err (a cold fuel-exhaustion stub).
// local
func xavA64FuelStubP(imap []any, lbl any, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		ins := alAt(imap, i)
		return (alEq(alHead(ins), alSym("lbl")) && alEqual(xavLblKey(xavI1(ins)), xavLblKey(lbl)))
	}()) {
		j := xavA64SkipLblIdx(imap, alWrap((i + 1)), n)
		return ((j < n) &&
			alTruthy(func() any {
				nx := alAt(imap, j)
				return ((alEq(alHead(nx), alSym("bl")) || alEq(alHead(nx), alSym("b"))) &&
					alEqual(xavI1(nx), "rt_sandbox_fuel_err"))
			}()))
	} else {
		return xavA64FuelStubP(imap, lbl, alWrap((i + 1)), n)
	}
}

// First index at or after `i` (below `n`) of `imap` that is no `lbl` pseudo-instruction.
// local
func xavA64SkipLblIdx(imap []any, i int64, n int64) int64 {
	if ((i < n) && alEq(alHead(alAt(imap, i)), alSym("lbl"))) {
		return xavA64SkipLblIdx(imap, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Fuel tick shape check of instruction `i` of block `[s, ..)` in state `st` (before it): "" unless it stores to the
// fuel word [x28 + 328] without the instruction before it being the `subs-i` that produced the stored register (its
// flags reach the check) and the one after it `b.lt` to rt_sandbox_fuel_err or a cold stub calling it, the compiler
// fuel tick; without that trap a guest could keep storing smaller budgets past zero until the signed fuel wraps.
// local
func xavA64FuelTickErr(imap []any, s int64, i int64, st []any, fnName string) string {
	ins := alAt(imap, i)
	if (!((alEq(alHead(ins), alSym("str-x")) || alEq(alHead(ins), alSym("stur-x"))) &&
		alTruthy(xavA64TcOffP(st, xavI2(ins), xavI3(ins), 328)))) {
		return ""
	} else {
		n := alLen(imap)
		rt := xavI1(ins)
		pv := func() any { if (i > s) { return alAt(imap, alWrap((i - 1))) }; return []any{alSym("none")} }()
		nx := func() any { if (alWrap((i + 1)) < n) { return alAt(imap, alWrap((i + 1))) }; return []any{alSym("none")} }()
		tgt := func() any { if alEq(alHead(nx), alSym("bcond")) { return xavI2(nx) }; return nil }()
		if (!(alEq(alHead(pv), alSym("subs-i")) && alEqual(xavI1(pv), rt))) {
			return alCat(fnName, "@", alStr(i), ": sandbox fuel [x28 + 328] store not directly after the subs-i of its fuel tick")
		} else if (!(alEq(alHead(nx), alSym("bcond")) &&
			(alEqual(xavI1(nx), "lt") || alEqual(xavI1(nx), "l")) &&
			(alEqual(tgt, "rt_sandbox_fuel_err") || alTruthy(xavA64FuelStubP(imap, tgt, 0, n))))) {
			return alCat(fnName, "@", alStr(i), ": sandbox fuel [x28 + 328] store not directly followed by the b.lt", " rt_sandbox_fuel_err trap of its fuel tick")
		} else {
			return ""
		}
	}
}

// Sandbox fuel copies (slot 29) after `ins` from state `st` (`wmask` its GPR write mask): bits 0..29 mark x0..x29
// equal to the current fuel [x28 + 328] (a qword load of it, or a copy), bits 30..59 mark them holding it minus a
// positive immediate (one flag-setting `subs-i` of a current-fuel copy, the compiler tick, or a copy); the fuel store
// leaves its source the only copy equal to the new fuel, and a call (whose callee ticks the fuel) or any other write
// drops the marks.
// local
func xavA64StepFuel(ins []any, st []any, wmask int64) int64 {
	op := alHead(ins)
	fm := alAt(st, 29)
	keep := ((wmask ^ -1) & 1073741823)
	f0 := ((fm & keep) | alWrap(alShl((alShr(fm, 30) & keep), 30)))
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("bl"), alSym("blr"):
		return 0
	case alSym("ldr-x"), alSym("ldur-x"):
		rd := xavI1(ins)
		if (alTruthy(fixnump(rd)) && (rd < 30) && alTruthy(xavA64TcOffP(st, xavI2(ins), xavI3(ins), 328))) {
			return (f0 | xavBit(rd))
		} else {
			return f0
		}
	case alSym("subs-i"):
		rd := xavI1(ins)
		rn := xavI2(ins)
		k := xavI3(ins)
		if ((rd < 30) && (rn < 30) && alTruthy(fixnump(k)) && (k >= 1) && (!((fm & xavBit(rn)) == 0))) {
			return (f0 | alWrap(alShl(xavBit(rd), 30)))
		} else {
			return f0
		}
	case alSym("mov-rr"):
		rd := xavI1(ins)
		rn := xavI2(ins)
		if ((rd < 30) && (rn < 30)) {
			return (f0 | (func() any { if ((fm & xavBit(rn)) == 0) { return 0 }; return xavBit(rd) }() | func() any { if ((alShr(fm, 30) & xavBit(rn)) == 0) { return 0 }; return alWrap(alShl(xavBit(rd), 30)) }()))
		} else {
			return f0
		}
	case alSym("str-x"), alSym("stur-x"):
		rt := xavI1(ins)
		if (alTruthy(fixnump(rt)) && (rt < 30) && alTruthy(xavA64TcOffP(st, xavI2(ins), xavI3(ins), 328))) {
			return xavBit(rt)
		} else {
			return f0
		}
	default:
		return f0
	}
}

// Invalidate any callee-saved slot entry in `cs-saves` whose 8-byte slot overlaps `[lo, hi)` (except `keep1`/`keep2`).
// local
func xavA64InvalCsSlots(ks XaiIntList, cs XaiIntIntMap, lo int64, hi int64, keep1 int64, keep2 int64) XaiIntIntMap {
	if (ks == nil) {
		return cs
	} else {
		r := alHead(ks)
		off := alGet(cs, r)
		if ((!(r == keep1)) && (!(r == keep2)) && (off < hi) && (alWrap((off + 8)) > lo)) {
			return xavA64InvalCsSlots(alTail(ks), alDel(cs, r), lo, hi, keep1, keep2)
		} else {
			return xavA64InvalCsSlots(alTail(ks), cs, lo, hi, keep1, keep2)
		}
	}
}

// Update callee-saved `(cs-dirty, cs-saves)` across one instruction in unified entry-SP-relative coordinates
// (covering `x29`, `sp`, and derived `stk-ptrs` saves, reloads, and clobbering stores).
// local
func xavA64StepCs(ins []any, st []any, wmask int64) (int64, XaiIntIntMap) {
	op := alHead(ins)
	dirty := alAt(st, 4)
	saves := alAt(st, 5)
	if (alEq(op, alSym("stur-x")) || alEq(op, alSym("str-x"))) {
		isStk, boff := xavA64StkBaseOff(xavI2(ins), st)
		if (!alTruthy(isStk)) {
			return dirty, saves
		} else {
			rt := xavI1(ins)
			off := alWrap((boff + xavI3(ins)))
			isSave := ((rt >= 19) && (rt <= 25) && ((dirty & xavBit(alWrap((rt - 19)))) == 0))
			s1 := xavA64InvalCsSlots(
				mapKeys(saves),
				saves,
				off,
				alWrap((off + 8)),
				func() any { if alTruthy(isSave) { return rt }; return -1 }(),
				-1,
			)
			return dirty, func() any { if alTruthy(isSave) { return alPut(s1, rt, off) }; return s1 }()
		}
	} else if alEq(op, alSym("stp-off")) {
		isStk, boff := xavA64StkBaseOff(xavI3(ins), st)
		if (!alTruthy(isStk)) {
			return dirty, saves
		} else {
			r1 := xavI1(ins)
			r2 := xavI2(ins)
			off := alWrap((boff + alWrap((8 * xavI4(ins)))))
			s1Ok := ((r1 >= 19) && (r1 <= 25) && ((dirty & xavBit(alWrap((r1 - 19)))) == 0))
			s2Ok := ((r2 >= 19) && (r2 <= 25) && ((dirty & xavBit(alWrap((r2 - 19)))) == 0))
			s0 := xavA64InvalCsSlots(
				mapKeys(saves),
				saves,
				off,
				alWrap((off + 16)),
				func() any { if alTruthy(s1Ok) { return r1 }; return -1 }(),
				func() any { if alTruthy(s2Ok) { return r2 }; return -1 }(),
			)
			s1 := func() any { if alTruthy(s1Ok) { return alPut(s0, r1, off) }; return s0 }()
			s2 := func() any { if alTruthy(s2Ok) { return alPut(s1, r2, alWrap((off + 8))) }; return s1 }()
			return dirty, s2
		}
	} else if (alEq(op, alSym("ldur-x")) || alEq(op, alSym("ldr-x"))) {
		rt := xavI1(ins)
		isStk, boff := xavA64StkBaseOff(xavI2(ins), st)
		if (alTruthy(isStk) && (rt >= 19) && (rt <= 25)) {
			b := xavBit(alWrap((rt - 19)))
			off := alWrap((boff + xavI3(ins)))
			if (alHas(saves, rt) && (alGet(saves, rt) == off)) {
				return (dirty & (b ^ 32767)), saves
			} else {
				return (dirty | b), saves
			}
		} else {
			return (dirty | (alShr(wmask, 19) & 127)), saves
		}
	} else if alEq(op, alSym("ldp-off")) {
		isStk, boff := xavA64StkBaseOff(xavI3(ins), st)
		if (!alTruthy(isStk)) {
			return (dirty | (alShr(wmask, 19) & 127)), saves
		} else {
			r1 := xavI1(ins)
			r2 := xavI2(ins)
			off := alWrap((boff + alWrap((8 * xavI4(ins)))))
			d1 := func() any {
				if ((r1 >= 19) && (r1 <= 25)) {
					b := xavBit(alWrap((r1 - 19)))
					if (alHas(saves, r1) && (alGet(saves, r1) == off)) {
						return (dirty & (b ^ 32767))
					} else {
						return (dirty | b)
					}
				} else {
					return dirty
				}
			}()
			d2 := func() any {
				if ((r2 >= 19) && (r2 <= 25)) {
					b := xavBit(alWrap((r2 - 19)))
					if (alHas(saves, r2) && (alGet(saves, r2) == alWrap((off + 8)))) {
						return (d1 & (b ^ 32767))
					} else {
						return (d1 | b)
					}
				} else {
					return d1
				}
			}()
			return d2, saves
		}
	} else if (alEq(op, alSym("movz")) ||
		alEq(op, alSym("mov-rr")) ||
		alEq(op, alSym("add-i")) ||
		alEq(op, alSym("sub-i")) ||
		alEq(op, alSym("cmp-i")) ||
		alEq(op, alSym("cmp-r")) ||
		alEq(op, alSym("lbl")) ||
		alEq(op, alSym("bl")) ||
		alEq(op, alSym("blr")) ||
		alEq(op, alSym("tst-bm")) ||
		alEq(op, alSym("and-bm")) ||
		alEq(op, alSym("cset")) ||
		alEq(op, alSym("movk")) ||
		alEq(op, alSym("ubfm")) ||
		alEq(op, alSym("sbfm"))) {
		return (dirty | (alShr(wmask, 19) & 127)), saves
	} else {
		isSt, base, lo, hi := xavA64StoreSpan(ins)
		isStk, boff := func() any { if alTruthy(isSt) { return xavA64StkBaseOff(base, st) }; return alValues(nil, 0) }()
		s1 := func() any { if alTruthy(isStk) { return xavA64InvalCsSlots(mapKeys(saves), saves, alWrap((boff + lo)), alWrap((boff + hi)), -1, -1) }; return saves }()
		csW := (alShr(wmask, 19) & 127)
		return (dirty | csW), s1
	}
}

// Return the `cs-dirty` bit (7..14) of callee-saved FP/SIMD register `r` in 8..15 (AAPCS64 preserves the low 64 bits
// d8..d15 of v8..v15), or 0 for any other register.
// local
func xavA64FpCsBit(r any) int64 {
	if (alTruthy(fixnump(r)) && (r >= 8) && (r <= 15)) {
		return xavBit(alWrap((r - 1)))
	} else {
		return 0
	}
}

// Return the bit of FP/SIMD register `r` (0..31), or 0.
// local
func xavA64Vbit(r any) int64 {
	if (alTruthy(fixnump(r)) && (r >= 0) && (r <= 31)) {
		return xavBit(r)
	} else {
		return 0
	}
}

// Return the bitmask of FP/SIMD destination registers v0..v31 written by `ins` (scalar FP ops, FP loads, NEON lane and
// vector ops, `fmov-dx`/`scvtf-dx`/`v-dup-gpr` from a GPR); `bl`/`blr` count none here.
func xavA64FpDestMask(ins []any) int64 {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("add-i"), alSym("mov-rr"), alSym("stp-off"), alSym("movz"), alSym("stur-x"), alSym("adr-lbl-add"), alSym("str-x"), alSym("lbl"), alSym("sub-i"), alSym("ldur-x"), alSym("bl"), alSym("bcond"), alSym("ldp-off"), alSym("cmp-i"), alSym("b"), alSym("ldr-x"), alSym("cmp-r"), alSym("and-bm"):
		return 0
	case alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmov-dd"), alSym("fmov-dx"), alSym("scvtf-dx"), alSym("fsqrt-s"), alSym("fmov-ss"), alSym("fmov-sx"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("cnt-8b"), alSym("addv-8b"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("v-sha1c"), alSym("v-sha1p"), alSym("v-sha1m"), alSym("v-sha1su0"), alSym("v-sha256h"), alSym("v-sha256h2"), alSym("v-sha256su1"), alSym("fmadd-d"), alSym("fmadd-s"), alSym("fmsub-d"), alSym("fmsub-s"), alSym("fcsel-d"), alSym("ldr-d"), alSym("ldr-s"), alSym("ldr-q"), alSym("ldur-d"), alSym("ldur-s"), alSym("ldur-q"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("v-mov"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-sxtl"), alSym("v-addp-d"), alSym("v-faddp-d"), alSym("v-rev32"), alSym("v-sha1h"), alSym("v-sha1su1"), alSym("v-sha256su0"), alSym("v-dup-s"), alSym("v-dup-d"), alSym("v-movi0"), alSym("fmov-di"), alSym("v-fcvtl-h"), alSym("v-fcvtl2-h"), alSym("v-fcvtn-h"), alSym("v-fcvtn2-h"), alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-sdot-s4"), alSym("v-zip1-d"), alSym("v-saddlp-s4"):
		return xavA64Vbit(xavI1(ins))
	case alSym("ldp-d-off"), alSym("ldp-q-off"):
		return (xavA64Vbit(xavI1(ins)) | xavA64Vbit(xavI2(ins)))
	case alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-bsl"), alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-dup-gpr"), alSym("v-ushr"), alSym("v-usra"), alSym("v-dup-elt"), alSym("v-fdiv"), alSym("v-fsqrt"):
		return xavA64Vbit(xavI2(ins))
	case alSym("v-eor"):
		return xavA64Vbit(func() any { if (xavListLen(ins) == 4) { return xavI1(ins) }; return xavI2(ins) }())
	default:
		return 0
	}
}

// Return the d8..d15 `cs-dirty` bits (7..14) for the FP/SIMD destinations of `ins` (xav-a64-fp-dest-mask).
// local
func xavA64FpCsWmask(ins []any) int64 {
	return (alShr(xavA64FpDestMask(ins), 1) & 32640)
}

// Return the bitmask of FP/SIMD source registers of an FP/SIMD compute op or FP-to-GPR move `ins` (accumulating,
// SHA and high-half-inserting `v-fcvtn2-h` ops also read their destination); 0 for loads/stores, GPR-to-FP moves, immediates.
// local
func xavA64FpSrcMask(ins []any) int64 {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmov-dd"), alSym("fsqrt-s"), alSym("fmov-ss"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("cnt-8b"), alSym("addv-8b"), alSym("v-mov"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-fcvtl-h"), alSym("v-fcvtl2-h"), alSym("v-fcvtn-h"), alSym("v-sxtl"), alSym("v-addp-d"), alSym("v-faddp-d"), alSym("v-rev32"), alSym("v-sha1h"), alSym("v-dup-s"), alSym("v-dup-d"), alSym("fmov-xd"), alSym("fmov-xs"), alSym("fcvtzs-xd"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"), alSym("v-saddlp-s4"):
		return xavA64Vbit(xavI2(ins))
	case alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fcsel-d"), alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-zip1-d"):
		return (xavA64Vbit(xavI2(ins)) | xavA64Vbit(xavI3(ins)))
	case alSym("v-sha1c"), alSym("v-sha1p"), alSym("v-sha1m"), alSym("v-sha1su0"), alSym("v-sha256h"), alSym("v-sha256h2"), alSym("v-sha256su1"), alSym("v-sdot-s4"):
		return (xavA64Vbit(xavI1(ins)) | (xavA64Vbit(xavI2(ins)) | xavA64Vbit(xavI3(ins))))
	case alSym("v-sha1su1"), alSym("v-sha256su0"), alSym("v-fcvtn2-h"):
		return (xavA64Vbit(xavI1(ins)) | xavA64Vbit(xavI2(ins)))
	case alSym("fmadd-d"), alSym("fmadd-s"), alSym("fmsub-d"), alSym("fmsub-s"):
		return (xavA64Vbit(xavI2(ins)) | (xavA64Vbit(xavI3(ins)) | xavA64Vbit(xavI4(ins))))
	case alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-orr"), alSym("v-and"):
		return (xavA64Vbit(xavI3(ins)) | xavA64Vbit(xavI4(ins)))
	case alSym("v-eor"):
		if (xavListLen(ins) == 4) {
			return (xavA64Vbit(xavI2(ins)) | xavA64Vbit(xavI3(ins)))
		} else {
			return (xavA64Vbit(xavI3(ins)) | xavA64Vbit(xavI4(ins)))
		}
	case alSym("v-mla"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-bsl"):
		return (xavA64Vbit(xavI2(ins)) | (xavA64Vbit(xavI3(ins)) | xavA64Vbit(xavI4(ins))))
	case alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-ushr"), alSym("v-dup-elt"), alSym("v-fsqrt"):
		return xavA64Vbit(xavI3(ins))
	case alSym("v-usra"):
		return (xavA64Vbit(xavI2(ins)) | xavA64Vbit(xavI3(ins)))
	default:
		return 0
	}
}

// Advance `fsa-m` (FP/SIMD registers holding bits of a static label address): a GPR-to-FP move or conversion of a
// `sa-m` register, an FP load of a tainted own stack/TC word, and any FP compute op with a tainted source taint their
// destination; other writes clean it, and calls keep v8..v15 plus any callee-returned `fsa`.
// local
func xavA64StepFsa(ins []any, st []any, csa int64) int64 {
	op := alHead(ins)
	f := alAt(st, 28)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("movz"), alSym("mov-rr"), alSym("add-i"), alSym("sub-i"), alSym("cmp-i"), alSym("cmp-r"), alSym("ldur-x"), alSym("ldr-x"), alSym("ldp-off"), alSym("stur-x"), alSym("str-x"), alSym("stp-off"), alSym("lbl"), alSym("tst-bm"), alSym("and-bm"), alSym("cset"), alSym("movk"), alSym("ubfm"), alSym("sbfm"):
		return f
	case alSym("bl"), alSym("blr"):
		return ((f & 65280) | (alShr(csa, 8) & 4294902015))
	default:
		dm := xavA64FpDestMask(ins)
		if (dm == 0) {
			return f
		} else {
			f0 := (f & (dm ^ 4294967295))
			saRaw := alAt(st, 25)
			saAll := ((saRaw & 1073741823) | alShr(saRaw, 30))
			taint := func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case alSym("fmov-dx"), alSym("fmov-sx"), alSym("scvtf-dx"):
					return (!((saAll & xavA64RegBit(xavI2(ins), nil)) == 0))
				case alSym("v-dup-gpr"):
					return (!((saAll & xavA64RegBit(xavI3(ins), nil)) == 0))
				case alSym("ldr-d"), alSym("ldur-d"), alSym("ldr-s"), alSym("ldur-s"), alSym("ldr-q"), alSym("ldur-q"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("ldp-d-off"), alSym("ldp-q-off"):
					b := nth(
						func() any { if (alEq(op, alSym("ldp-d-off")) || alEq(op, alSym("ldp-q-off"))) { return 3 }; return 2 }(),
						ins,
					)
					roF64 := xavA64RoLoadOkP(ins, alMapGetOr(alAt(st, 13), b, 0), alAt(st, 6), alAt(st, 7))
					bT := func() any { if alTruthy(roF64) { return 0 }; return xavA64RegBit(b, nil) }()
					iT := func() any { if (xavA64DynIndex(ins) >= 0) { return xavA64RegBit(xavI3(ins), nil) }; return 0 }()
					return alOr(
						alAnd(
							(!alTruthy(roF64)),
							func() any {
								return alOr(
									xavA64LoadReadsSaP(ins, st),
									func() any {
										return alAnd((alLen(alAt(st, 23)) > 0), func() any { return xavA64LoadReadsHiP(ins, st) })
									},
								)
							},
						),
						func() any {
							return (!((saAll & (bT | iT)) == 0))
						},
					)
				default:
					return (!((f & xavA64FpSrcMask(ins)) == 0))
				}
			}()
			if alTruthy(taint) {
				return (f0 | dm)
			} else {
				return f0
			}
		}
	}
}

// True when FP register `r` is a clean (unclobbered) callee-saved d8..d15 register, so storing it records a save.
// local
func xavA64FpCsCleanP(r any, dirty int64) bool {
	b := xavA64FpCsBit(r)
	return ((b > 0) && ((dirty & b) == 0))
}

// Reload transfer for callee-saved FP register `r` from entry-SP-relative slot `off`: restoring from the exact slot its
// clean value was saved to clears its dirty bit, any other write of d8..d15 sets it.
// local
func xavA64FpCsReload(r any, stk bool, off int64, dirty int64, saves XaiIntIntMap) int64 {
	b := xavA64FpCsBit(r)
	if (b == 0) {
		return dirty
	} else if (alTruthy(stk) && alHas(saves, alWrap((100 + r))) && (alGet(saves, alWrap((100 + r))) == off)) {
		return (dirty & (b ^ 32767))
	} else {
		return (dirty | b)
	}
}

// Update the d8..d15 part of `(cs-dirty, cs-saves)` (keys 108..115) after the GPR step `xav-a64-step-cs` (which already
// invalidated every save slot a store overlaps): stack saves by `str-d`/`stur-d`/`str-q`/`stur-q`/`stp-d-off`/
// `stp-q-off` of a clean register, exact-slot reloads by `ldr-d`/`ldur-d`/`ldr-q`/`ldur-q`/`ldp-d-off`/`ldp-q-off`.
// local
func xavA64StepCsFp(ins []any, st []any, dirty int64, saves XaiIntIntMap) (int64, XaiIntIntMap) {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("movz"), alSym("mov-rr"), alSym("add-i"), alSym("sub-i"), alSym("cmp-i"), alSym("cmp-r"), alSym("ldur-x"), alSym("ldr-x"), alSym("ldp-off"), alSym("stur-x"), alSym("str-x"), alSym("stp-off"), alSym("lbl"), alSym("bl"), alSym("blr"), alSym("tst-bm"), alSym("and-bm"), alSym("cset"), alSym("movk"), alSym("ubfm"), alSym("sbfm"):
		return dirty, saves
	case alSym("str-d"), alSym("stur-d"), alSym("str-q"), alSym("stur-q"):
		isStk, boff := xavA64StkBaseOff(xavI2(ins), st)
		if (alTruthy(isStk) && alTruthy(xavA64FpCsCleanP(xavI1(ins), dirty))) {
			return dirty, alPut(saves, alWrap((100 + xavI1(ins))), alWrap((boff + xavI3(ins))))
		} else {
			return dirty, saves
		}
	case alSym("stp-d-off"), alSym("stp-q-off"):
		isStk, boff := xavA64StkBaseOff(xavI3(ins), st)
		if (!alTruthy(isStk)) {
			return dirty, saves
		} else {
			sc := func() any { if alEq(op, alSym("stp-d-off")) { return 8 }; return 16 }()
			off := alWrap((boff + alWrap((sc * xavI4(ins)))))
			r1 := xavI1(ins)
			r2 := xavI2(ins)
			s1 := func() any { if alTruthy(xavA64FpCsCleanP(r1, dirty)) { return alPut(saves, alWrap((100 + r1)), off) }; return saves }()
			return dirty, func() any { if alTruthy(xavA64FpCsCleanP(r2, dirty)) { return alPut(s1, alWrap((100 + r2)), alWrap((off + sc))) }; return s1 }()
		}
	case alSym("ldr-d"), alSym("ldur-d"), alSym("ldr-q"), alSym("ldur-q"):
		isStk, boff := xavA64StkBaseOff(xavI2(ins), st)
		return xavA64FpCsReload(xavI1(ins), isStk, alWrap((boff + xavI3(ins))), dirty, saves), saves
	case alSym("ldp-d-off"), alSym("ldp-q-off"):
		isStk, boff := xavA64StkBaseOff(xavI3(ins), st)
		sc := func() any { if alEq(op, alSym("ldp-d-off")) { return 8 }; return 16 }()
		off := alWrap((boff + alWrap((sc * xavI4(ins)))))
		d1 := xavA64FpCsReload(xavI1(ins), isStk, off, dirty, saves)
		return xavA64FpCsReload(xavI2(ins), isStk, alWrap((off + sc)), d1, saves), saves
	default:
		return (dirty | xavA64FpCsWmask(ins)), saves
	}
}

// Advance per-GPR unsigned upper bounds `(ubnds, um)` across one AArch64 instruction.
// local
func xavA64StepUbnds(ins []any, ubnds XaiIntIntMap, um int64, wmask int64) (XaiIntIntMap, int64) {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("movz"):
		rd := xavI1(ins)
		imm := xavI2(ins)
		hw := xavI3(ins)
		if ((rd < 31) && (hw == 0)) {
			return alPut(ubnds, rd, alWrap((imm + 1))), (um | xavBit(rd))
		} else {
			return xavA64UbndKill(ubnds, um, wmask)
		}
	case alSym("mov-rr"):
		rd := xavI1(ins)
		rn := xavI2(ins)
		if ((rd < 31) && (rn < 31) && (!((um & xavBit(rn)) == 0))) {
			return alPut(ubnds, rd, alGet(ubnds, rn)), (um | xavBit(rd))
		} else {
			return xavA64UbndKill(ubnds, um, wmask)
		}
	case alSym("and-bm"), alSym("ubfm"):
		rd := xavI1(ins)
		rn := xavI2(ins)
		sub := func() any { if ((rn < 31) && (!((um & xavBit(rn)) == 0))) { return alGet(ubnds, rn) }; return 0 }()
		ub := func() any { if (rd < 31) { return xavA64UbndAluVal(op, ins, sub) }; return 0 }()
		if (ub > 0) {
			return alPut(ubnds, rd, ub), (um | xavBit(rd))
		} else {
			return xavA64UbndKill(ubnds, um, wmask)
		}
	case alSym("sbfm"), alSym("add-i"):
		rd := xavI1(ins)
		rn := xavI2(ins)
		if ((rd < 31) && (rn < 31) && (!((um & xavBit(rn)) == 0))) {
			ub := xavA64UbndAluVal(op, ins, alGet(ubnds, rn))
			if (ub > 0) {
				return alPut(ubnds, rd, ub), (um | xavBit(rd))
			} else {
				return xavA64UbndKill(ubnds, um, wmask)
			}
		} else {
			return xavA64UbndKill(ubnds, um, wmask)
		}
	case alSym("ldr-b"), alSym("ldur-b"), alSym("ldr-rb"):
		rd := xavI1(ins)
		if (rd < 31) {
			return alPut(ubnds, rd, 256), (um | xavBit(rd))
		} else {
			return ubnds, um
		}
	case alSym("ldr-h"), alSym("ldur-h"), alSym("ldr-rh"):
		rd := xavI1(ins)
		if (rd < 31) {
			return alPut(ubnds, rd, 65536), (um | xavBit(rd))
		} else {
			return ubnds, um
		}
	case alSym("cset"):
		rd := xavI1(ins)
		if (rd < 31) {
			return alPut(ubnds, rd, 2), (um | xavBit(rd))
		} else {
			return ubnds, um
		}
	default:
		return xavA64UbndKill(ubnds, um, wmask)
	}
}

// Advance tracked small GPR constants `consts` (used for large `sub-ext sp` and `add-r x27` checks), plus the code
// address markers of `adr-lbl` (local labels, and verified function entries / closure dispatchers for the A7 sinks; an
// x9 reader's own entry gets the self marker). `movz`/`movn`/`movk` keep an exact 48-bit sign-extended word exact
// (xav-a64-put-k48); a `movk` on a far-negative marker would drop its high bits and turn a code address into a small
// exact constant (W9-3), so it untracks the register.
// local
func xavA64StepConsts(ins []any, consts XaiIntIntMap, wmask int64, fnEntries XaiStrSet, strictP bool, fnName string, roP bool, xlens XaiStrIntMap) XaiIntIntMap {
	op := alHead(ins)
	c0 := xavA64ConstsInvalCset(consts, wmask)
	if (alEq(op, alSym("adr-lbl")) && (xavI1(ins) < 31) && alTruthy(xavA64LocalLblP(xavI2(ins)))) {
		return alNarrow[XaiIntIntMap](alPut(c0, xavI1(ins), xavA64CodeLblMark()))
	} else if (alEq(op, alSym("adr-lbl")) &&
		(xavI1(ins) < 31) &&
		(!(xavA64CodeAddrMark(xavI2(ins), fnEntries, strictP) == 0))) {
		mk := xavA64CodeAddrMark(xavI2(ins), fnEntries, strictP)
		return alNarrow[XaiIntIntMap](alPut(c0, xavI1(ins), func() any { if ((mk == xavA64EnvEntryMark()) && alEqual(xavI2(ins), fnName)) { return xavA64SelfEntryMark() }; return mk }()))
	} else if (alTruthy(roP) &&
		alEq(op, alSym("adr-lbl")) &&
		(xavI1(ins) < 31) &&
		stringp(xavI2(ins)) &&
		alTruthy(xavAmirUserNsP(xavI2(ins), "xba_dfk_"))) {
		return alNarrow[XaiIntIntMap](alPut(c0, xavI1(ins), -281474976710667))
	} else if (alTruthy(roP) &&
		alEq(op, alSym("adr-lbl-add")) &&
		(xavI1(ins) < 31) &&
		alEqual(xavI3(ins), 2) &&
		stringp(xavI2(ins)) &&
		alTruthy(xavAmirUserNsP(xavI2(ins), "xstr_"))) {
		bl := alMapGetOr(xlens, xavI2(ins), -1)
		if ((bl > 0) && (bl <= 16777215)) {
			return alNarrow[XaiIntIntMap](alPut(c0, xavI1(ins), alWrap((-281474976720000 - bl))))
		} else {
			return xavA64DelMaskLoop(c0, wmask, 0)
		}
	} else if ((alEq(op, alSym("add-i")) || alEq(op, alSym("add-i12"))) &&
		(xavI1(ins) < 31) &&
		(xavI2(ins) < 31) &&
		(!(xavA64XstrStepAdd(op, ins, alMapGetOr(c0, xavI2(ins), 0)) == 0))) {
		return alNarrow[XaiIntIntMap](alPut(c0, xavI1(ins), xavA64XstrStepAdd(op, ins, alMapGetOr(c0, xavI2(ins), 0))))
	} else if ((alEq(op, alSym("movz")) || alEq(op, alSym("movn"))) && (xavI1(ins) < 31)) {
		return xavA64PutK48(
			c0,
			xavI1(ins),
			xavA64MovwLo(op, xavI2(ins), xavI3(ins)),
			xavA64MovwHi(op, xavI2(ins), xavI3(ins)),
		)
	} else if (alEq(op, alSym("movk")) &&
		(xavI1(ins) < 31) &&
		alHas(c0, xavI1(ins)) &&
		alTruthy(xavA64K48P(alGet(c0, xavI1(ins))))) {
		rd := xavI1(ins)
		old := alGet(c0, rd)
		hw := xavI3(ins)
		lo := (old & 281474976710655)
		if (hw <= 2) {
			return xavA64PutK48(
				c0,
				rd,
				((lo & (alWrap(alShl(65535, alWrap((hw * 16)))) ^ 281474976710655)) | alWrap(alShl(xavI2(ins), alWrap((hw * 16))))),
				func() any { if (old < 0) { return 65535 }; return 0 }(),
			)
		} else {
			return xavA64PutK48(c0, rd, lo, xavI2(ins))
		}
	} else if (alEq(op, alSym("mov-rr")) && (xavI1(ins) < 31) && (xavI2(ins) < 31) && alHas(c0, xavI2(ins))) {
		return alNarrow[XaiIntIntMap](alPut(c0, xavI1(ins), alGet(c0, xavI2(ins))))
	} else {
		return xavA64DelMaskLoop(c0, wmask, 0)
	}
}

// Advance stack/frame fields `(sp-off framed fp-saved fp-off)` and check `x29`/`x30`/`sp` invariants.
// local
func xavA64StepFrame(ins []any, st []any, wmask int64, fnName string, idx int64, nextBrk bool) (bool, int64, bool, bool, int64, string) {
	op := alHead(ins)
	sp := alAt(st, 0)
	fr := alAt(st, 1)
	fps := alAt(st, 2)
	fpo := alAt(st, 3)
	consts := alAt(st, 13)
	if (alEq(alHead(ins), alSym("stp-pre")) && alEqual(ins, []any{alSym("stp-pre"), 29, 30, 31, -2})) {
		if (alTruthy(fr) || alTruthy(fps)) {
			return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": nested stp-pre x29/x30 while frame is active")
		} else {
			return true, alWrap((sp - 16)), nil, true, alWrap((sp - 16)), ""
		}
	} else if (alEq(op, alSym("stp-pre")) && (xavI3(ins) == 31)) {
		d := alWrap((8 * xavI4(ins)))
		if ((d < 0) && ((d & 15) == 0)) {
			return true, alWrap((sp + d)), fr, fps, fpo, ""
		} else {
			return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": unaligned or non-negative stp-pre on sp")
		}
	} else if (alEq(alHead(ins), alSym("ldp-post")) && alEqual(ins, []any{alSym("ldp-post"), 29, 30, 31, 2})) {
		if (alTruthy(fps) && (sp == fpo)) {
			return true, alWrap((sp + 16)), nil, nil, 0, ""
		} else {
			return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": unbalanced ldp-post x29/x30 (fps=", alStr(fps), " sp=", alStr(sp), " fp=", alStr(fpo), ")")
		}
	} else if (alEq(op, alSym("ldp-post")) && (xavI3(ins) == 31)) {
		d := alWrap((8 * xavI4(ins)))
		nsp := alWrap((sp + d))
		if ((!((wmask & (xavBit(29) | xavBit(30))) == 0)) &&
			(!(alEq(alHead(ins), alSym("ldp-post")) &&
				alEqual(ins, []any{alSym("ldp-post"), 9, 30, 31, 2}) &&
				(!((alAt(st, 20) & 4) == 0)) &&
				(alAt(st, 21) < 0) &&
				(sp == alAt(st, 21))))) {
			return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": ldp-post reloads x29/x30 from an unverified stack slot")
		} else if ((d > 0) &&
			((d & 15) == 0) &&
			(nsp <= func() any { if (alTruthy(fr) || alTruthy(fps)) { return fpo }; return 0 }())) {
			return true, nsp, fr, fps, fpo, ""
		} else {
			return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": unbalanced ldp-post on sp")
		}
	} else if (alEq(alHead(ins), alSym("mov-rr")) && alEqual(ins, []any{alSym("mov-rr"), 29, 31})) {
		if (alTruthy(fps) && (!alTruthy(fr)) && (sp == fpo)) {
			return true, sp, true, true, fpo, ""
		} else {
			return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": corrupted frame pointer x29 setup")
		}
	} else if (alEq(alHead(ins), alSym("mov-rr")) && alEqual(ins, []any{alSym("mov-rr"), 31, 29})) {
		if alTruthy(fr) {
			return true, fpo, fr, fps, fpo, ""
		} else {
			return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": mov sp, x29 without active frame")
		}
	} else if (alEq(op, alSym("mov-rr")) && (xavI1(ins) == 31)) {
		return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": untracked modification of sp")
	} else if ((alEq(op, alSym("sub-i")) ||
			alEq(op, alSym("sub-i12")) ||
			alEq(op, alSym("add-i")) ||
			alEq(op, alSym("add-i12"))) &&
		(xavI1(ins) == 31)) {
		if (!(xavI2(ins) == 31)) {
			return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": sp set from non-sp base register")
		} else {
			mag := func() any { if (alEq(op, alSym("sub-i12")) || alEq(op, alSym("add-i12"))) { return alWrap((xavI3(ins) * 4096)) }; return xavI3(ins) }()
			nsp := func() any { if (alEq(op, alSym("sub-i")) || alEq(op, alSym("sub-i12"))) { return alWrap((sp - mag)) }; return alWrap((sp + mag)) }()
			if (!((nsp & 15) == 0)) {
				return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": unaligned stack pointer sp (", alStr(nsp), ")")
			} else if (nsp > func() any { if (alTruthy(fr) || alTruthy(fps)) { return fpo }; return 0 }()) {
				return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": stack pointer sp raised above frame base")
			} else {
				return true, nsp, fr, fps, fpo, ""
			}
		}
	} else if ((alEq(op, alSym("sub-ext")) || alEq(op, alSym("add-ext"))) && (xavI1(ins) == 31)) {
		if ((xavI2(ins) == 31) && alHas(consts, xavI3(ins))) {
			mag := alGet(consts, xavI3(ins))
			nsp := func() any { if alEq(op, alSym("sub-ext")) { return alWrap((sp - mag)) }; return alWrap((sp + mag)) }()
			if ((mag > 0) &&
				((nsp & 15) == 0) &&
				(nsp <= func() any { if (alTruthy(fr) || alTruthy(fps)) { return fpo }; return 0 }())) {
				return true, nsp, fr, fps, fpo, ""
			} else {
				return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": unaligned or out-of-range sp ext adjustment")
			}
		} else {
			return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": unknown dynamic sp adjustment")
		}
	} else if (!((wmask & xavBit(29)) == 0)) {
		return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": corrupted frame pointer x29")
	} else if (alEq(op, alSym("bl")) || alEq(op, alSym("blr"))) {
		noreturnTrap := alAnd(
			alEq(op, alSym("bl")),
			func() any {
				return alAnd(xavA64TrapLblP(xavI1(ins)), func() any { return nextBrk })
			},
		)
		if (!((sp & 15) == 0)) {
			return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": unaligned stack pointer sp at call")
		} else if ((!alTruthy(fps)) && (!alTruthy(noreturnTrap))) {
			return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": call clobbers unsaved link register x30")
		} else if ((!alTruthy(fr)) &&
			(!alTruthy(noreturnTrap)) &&
			(!(alEq(op, alSym("bl")) && alTruthy(xavA64RtMvClrP(xavI1(ins)))))) {
			return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": call before frame pointer x29 is set up")
		} else {
			return true, sp, fr, fps, fpo, ""
		}
	} else if (!((wmask & xavBit(30)) == 0)) {
		return nil, sp, fr, fps, fpo, alCat(fnName, "@", alStr(idx), ": corrupted link register x30")
	} else {
		return true, sp, fr, fps, fpo, ""
	}
}

// Check function exit invariants at `ret`, non-trap tail-`b`, or closure tail-`br`.
// local
func xavA64CheckExit(st []any, fnName string, idx int64, what string, retM int64) string {
	if (alTruthy(alAt(st, 1)) || alTruthy(alAt(st, 2))) {
		return alCat(fnName, "@", alStr(idx), ": ", what, " with unbalanced x29/x30 frame still active")
	} else if (!(alAt(st, 0) == 0)) {
		return alCat(fnName, "@", alStr(idx), ": ", what, " with unbalanced stack pointer sp (", alStr(alAt(st, 0)), ")")
	} else if (!(alAt(st, 4) == 0)) {
		return alCat(fnName, "@", alStr(idx), ": ", what, " with unrestored callee-saved register(s) mask=", alStr(alAt(st, 4)))
	} else if alTruthy(xavA64HstkLiveP(alAt(st, 26))) {
		return alCat(fnName, "@", alStr(idx), ": ", what, " with own catch record still installed")
	} else if (!(alEqual(xavA64ExitPtrErr(st, what, retM), ""))) {
		return alCat(fnName, "@", alStr(idx), ": ", xavA64ExitPtrErr(st, what, retM))
	} else {
		return ""
	}
}

// Advance exact `tc-ptrs`, `stk-ptrs` (unified entry-SP-relative, framed or unframed), `unk-m`, and catch-record
// provenance `(ctop-m, ccand-m, crec-m)` using a strict whitelist: ANY non-whitelisted op reading a pointer value
// taints its written GPRs into `unk-m`, and non-plain TC loads taint their destination into `unk-m`.
// local
func xavA64StepPtrs(ins []any, st []any, wmask int64, framed bool, spOff int64, fpOff int64, t2InB int64) (XaiIntIntMap, XaiIntIntMap, int64, int64, int64, int64) {
	if ((wmask & 2147483647) == 0) {
		return alAt(st, 14), alAt(st, 15), alAt(st, 16), alAt(st, 17), alAt(st, 18), alAt(st, 19)
	} else {
		op := alHead(ins)
		keep := (wmask ^ 2147483647)
		tcIn := alAt(st, 14)
		stkIn := alAt(st, 15)
		unkIn := alAt(st, 16)
		ctopIn := alAt(st, 17)
		ccandIn := alAt(st, 18)
		crecIn := alAt(st, 19)
		tc0 := func() any { if (alLen(tcIn) <= 1) { return tcIn }; return alPut(xavA64DelMaskLoop(tcIn, wmask, 0), 28, 0) }()
		stk0 := xavA64DelMaskLoop(stkIn, wmask, 0)
		unk0 := (unkIn & keep)
		ctop0 := (ctopIn & keep)
		ccand0 := (ccandIn & keep)
		crec0 := (crecIn & keep)
		consts := alAt(st, 13)
		rd := func() any { if (pairp(alTail(ins)) && alTruthy(fixnump(xavI1(ins)))) { return xavI1(ins) }; return -1 }()
		rbit := func() any { if ((rd >= 0) && (rd < 31)) { return xavBit(rd) }; return 0 }()
		if (alEq(alHead(ins), alSym("ldp-post")) &&
			alEqual(ins, []any{alSym("ldp-post"), 9, 30, 31, 2}) &&
			(!((alAt(st, 20) & 4) == 0)) &&
			(alAt(st, 21) < 0) &&
			(alAt(st, 0) == alAt(st, 21))) {
			return tc0, stk0, (unk0 | xavBit(9)), (ctop0 | xavBit(9)), ccand0, crec0
		} else if ((alEq(op, alSym("ldr-x")) ||
				alEq(op, alSym("ldur-x")) ||
				alEq(op, alSym("ldr-w")) ||
				alEq(op, alSym("ldur-w")) ||
				alEq(op, alSym("ldrsw-x")) ||
				alEq(op, alSym("ldursw-x")) ||
				alEq(op, alSym("ldr-h")) ||
				alEq(op, alSym("ldur-h")) ||
				alEq(op, alSym("ldrsh-x")) ||
				alEq(op, alSym("ldursh-x")) ||
				alEq(op, alSym("ldr-b")) ||
				alEq(op, alSym("ldur-b")) ||
				alEq(op, alSym("ldrsb-x")) ||
				alEq(op, alSym("ldursb-x"))) &&
			(rbit > 0)) {
			isTc, toff := xavA64TcBaseOff(xavI2(ins), tcIn)
			if ((!alTruthy(isTc)) &&
				alEq(op, alSym("ldr-x")) &&
				(xavI3(ins) == 0) &&
				(xavI2(ins) < 31) &&
				(!(((ctopIn | crecIn) & xavBit(xavI2(ins))) == 0))) {
				return tc0, stk0, (unk0 | rbit), (ctop0 | rbit), ccand0, crec0
			} else if (!alTruthy(isTc)) {
				return tc0, stk0, (unk0 | xavA64LinkTaintMask(ins, st, wmask, t2InB)), ctop0, ccand0, crec0
			} else if (alEq(op, alSym("ldr-x")) && (alWrap((toff + xavI3(ins))) == 208)) {
				return tc0, stk0, (unk0 | rbit), (ctop0 | rbit), ccand0, crec0
			} else if alTruthy(xavA64TcPlainLoadP(ins, toff)) {
				return tc0, stk0, unk0, ctop0, ccand0, crec0
			} else {
				return tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0
			}
		} else if ((alEq(op, alSym("ldp-off")) || alEq(op, alSym("ldp-post"))) &&
			((xavI3(ins) == 28) || alHas(tcIn, xavI3(ins)))) {
			return tc0, stk0, (unk0 | wmask), ctop0, ccand0, crec0
		} else if ((wmask & 2147483647) == 0) {
			return tc0, stk0, unk0, ctop0, ccand0, crec0
		} else if (alEq(op, alSym("mov-rr")) && (rbit > 0)) {
			rn := xavI2(ins)
			if (rn == 28) {
				return alPut(tc0, rd, 0), stk0, unk0, ctop0, ccand0, crec0
			} else if alHas(tcIn, rn) {
				return alPut(tc0, rd, alGet(tcIn, rn)), stk0, unk0, ctop0, ccand0, crec0
			} else if (alTruthy(framed) && (rn == 29)) {
				return tc0, alPut(stk0, rd, fpOff), unk0, ctop0, ccand0, crec0
			} else if ((rn == 29) || (rn == 30)) {
				return tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0
			} else if (rn == 31) {
				return tc0, alPut(stk0, rd, spOff), unk0, ctop0, ccand0, crec0
			} else if alHas(stkIn, rn) {
				return tc0, alPut(stk0, rd, alGet(stkIn, rn)), unk0, ctop0, ccand0, crec0
			} else if ((rn < 31) && (!((crecIn & xavBit(rn)) == 0))) {
				return tc0, stk0, unk0, ctop0, ccand0, (crec0 | rbit)
			} else if ((rn < 31) && (!((ctopIn & xavBit(rn)) == 0))) {
				return tc0, stk0, (unk0 | rbit), (ctop0 | rbit), ccand0, crec0
			} else if ((rn < 31) && (!((ccandIn & xavBit(rn)) == 0))) {
				return tc0, stk0, (unk0 | rbit), ctop0, (ccand0 | rbit), crec0
			} else if ((rn < 31) && (!((unkIn & xavBit(rn)) == 0))) {
				return tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0
			} else {
				return tc0, stk0, unk0, ctop0, ccand0, crec0
			}
		} else if ((alEq(op, alSym("add-i")) ||
				alEq(op, alSym("add-i12")) ||
				alEq(op, alSym("sub-i")) ||
				alEq(op, alSym("sub-i12"))) &&
			(rbit > 0)) {
			rn := xavI2(ins)
			mag := func() any { if (alEq(op, alSym("add-i12")) || alEq(op, alSym("sub-i12"))) { return alWrap((xavI3(ins) * 4096)) }; return xavI3(ins) }()
			delta := func() any { if (alEq(op, alSym("sub-i")) || alEq(op, alSym("sub-i12"))) { return alWrap((0 - mag)) }; return mag }()
			if ((rn == 28) || alHas(tcIn, rn)) {
				return alPut(tc0, rd, alWrap((func() any { if (rn == 28) { return 0 }; return alGet(tcIn, rn) }() + delta))), stk0, unk0, ctop0, ccand0, crec0
			} else if ((alTruthy(framed) && (rn == 29)) || (rn == 31) || alHas(stkIn, rn)) {
				bo := func() any {
					if (rn == 29) {
						return fpOff
					} else if (rn == 31) {
						return spOff
					} else {
						return alGet(stkIn, rn)
					}
				}()
				return tc0, alPut(stk0, rd, alWrap((bo + delta))), unk0, ctop0, ccand0, crec0
			} else if (alEq(op, alSym("add-i")) &&
				(delta == 32) &&
				(rn < 31) &&
				(!((alAt(st, 27) & xavBit(rn)) == 0))) {
				return tc0, stk0, (unk0 | rbit), ctop0, (ccand0 | rbit), crec0
			} else if ((rn == 29) ||
				(rn == 30) ||
				((rn < 31) && (!(((unkIn | (ctopIn | (ccandIn | crecIn))) & xavBit(rn)) == 0)))) {
				return tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0
			} else {
				return tc0, stk0, unk0, ctop0, ccand0, crec0
			}
		} else if ((alEq(op, alSym("add-r")) ||
				alEq(op, alSym("sub-r")) ||
				alEq(op, alSym("add-ext")) ||
				alEq(op, alSym("sub-ext"))) &&
			(rbit > 0)) {
			rn := xavI2(ins)
			rm := xavI3(ins)
			isSub := (alEq(op, alSym("sub-r")) || alEq(op, alSym("sub-ext")))
			hasC := (alHas(consts, rm) && (alGet(consts, rm) >= 0))
			delta := func() any { if alTruthy(hasC) { return func() any { if alTruthy(isSub) { return alWrap((0 - alGet(consts, rm))) }; return alGet(consts, rm) }() }; return 0 }()
			pm := (xavA64AllPtrMask(st) | func() any { if (alEq(op, alSym("add-ext")) || alEq(op, alSym("sub-ext"))) { return xavBit(31) }; return 0 }())
			rmPtr := ((rm < 31) && (!((pm & xavBit(rm)) == 0)))
			if ((!alTruthy(rmPtr)) && ((rn == 28) || alHas(tcIn, rn))) {
				if alTruthy(hasC) {
					return alPut(tc0, rd, alWrap((func() any { if (rn == 28) { return 0 }; return alGet(tcIn, rn) }() + delta))), stk0, unk0, ctop0, ccand0, crec0
				} else {
					return tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0
				}
			} else if ((!alTruthy(rmPtr)) &&
				((alTruthy(framed) && (rn == 29)) ||
					((alEq(op, alSym("add-ext")) || alEq(op, alSym("sub-ext"))) && (rn == 31)) ||
					alHas(stkIn, rn))) {
				if alTruthy(hasC) {
					bo := func() any {
						if (rn == 29) {
							return fpOff
						} else if (rn == 31) {
							return spOff
						} else {
							return alGet(stkIn, rn)
						}
					}()
					return tc0, alPut(stk0, rd, alWrap((bo + delta))), unk0, ctop0, ccand0, crec0
				} else {
					return tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0
				}
			} else if (!((xavA64GprValReadMask(ins) & pm) == 0)) {
				return tc0, stk0, (unk0 | rbit), ctop0, ccand0, crec0
			} else {
				return tc0, stk0, unk0, ctop0, ccand0, crec0
			}
		} else {
			pm := (xavA64AllPtrMask(st) | xavBit(31))
			readsPtr := (!((xavA64GprValReadMask(ins) & pm) == 0))
			return tc0, stk0, (unk0 | func() any { if alTruthy(readsPtr) { return (wmask & 2147483647) }; return xavA64LinkTaintMask(ins, st, wmask, t2InB) }()), ctop0, ccand0, crec0
		}
	}
}

// Write mask of `ins` for facts anchored on the current `x27` (`hp-pre`, `hp-cand`): a call may allocate or collect,
// moving `x27` and `x26`, so `bl`/`blr` count as writing both.
// local
func xavA64HpWmask(ins []any, wmask int64) int64 {
	if (alEq(alHead(ins), alSym("bl")) || alEq(alHead(ins), alSym("blr"))) {
		return (wmask | (xavBit(27) | xavBit(26)))
	} else {
		return wmask
	}
}

// Advance `hp-pre` (positive 8-byte-aligned deltas above `x27` and dynamic alignment mask `100`, xav-a64-hp-pre-step).
// local
func xavA64StepHpPre(ins []any, hpPre XaiIntIntMap, consts XaiIntIntMap, ubnds XaiIntIntMap, um int64, wmask int64) XaiIntIntMap {
	op := alHead(ins)
	if ((alLen(hpPre) == 0) &&
		(!(alEq(op, alSym("add-i")) ||
			alEq(op, alSym("add-i12")) ||
			alEq(op, alSym("add-r")) ||
			alEq(op, alSym("add-ext")) ||
			alEq(op, alSym("ubfm")) ||
			(alEq(op, alSym("and-bm")) && alEqual(xavI3(ins), 61) && alEqual(xavI4(ins), 60))))) {
		return hpPre
	} else {
		return xavA64HpPreStep(ins, hpPre, consts, ubnds, um, wmask)
	}
}

// True when `lbl` names a static closure object (`rt_clo_*` excluding code routines `rt_clo_name` and
// `rt_clo_name_in_table`, `rt_acr_clo_*`, `xclo_*` / `xclo:*` bare or behind an object prefix, xav-sclo-lbl-p),
// whose tagged address `+ 4` is a real closure value.
// local
func xavA64CloLblP(lbl any) bool {
	return (stringp(lbl) &&
		((alTruthy(xavStrStartsWithP(lbl, "rt_clo_")) &&
				(!(alEqual(lbl, "rt_clo_name"))) &&
				(!(alEqual(lbl, "rt_clo_name_in_table")))) ||
			alTruthy(xavStrStartsWithP(lbl, "rt_acr_clo_")) ||
			alTruthy(xavScloLblP(lbl))))
}

// Return how runtime routine `lbl` receives the closure it calls after only a tag check (so a forged tag-4 word reaches
// an arbitrary code address, exactly like an inline `blr`): 1 in x0 (`rt_call_clo*`), 2 as `argv[0]` of the variadic
// `(x0 = argc, x1 = argv)` convention (`rt_b_funcall`, `rt_b_apply`), or 0 for any other label.
// local
func xavA64CloDispKind(lbl any) int64 {
	if (!stringp(lbl)) {
		return 0
	} else if (alEqual(lbl, "rt_call_clo") ||
		alEqual(lbl, "rt_call_clo_vec") ||
		alEqual(lbl, "rt_call_clo_task") ||
		alEqual(lbl, "rt_call_clo_task_vec")) {
		return 1
	} else if (alEqual(lbl, "rt_b_funcall") || alEqual(lbl, "rt_b_apply")) {
		return 2
	} else {
		return 0
	}
}

// Marker value in `consts` of a register holding the address of a verified, callable function entry or runtime routine
// from `adr-lbl` (a legal rt_tail_guard target or rt_alloc_clo code pointer); far negative like xav-a64-code-lbl-mark.
// local
func xavA64FnEntryMark() int64 {
	return -1152921504606846973
}

// Marker value in `consts` of a register holding the address of a verified function entry that reads x9 as its
// closure environment (xav-a64-env-fn-p): a legal rt_alloc_clo code pointer, never a rt_tail_guard target (W9-3: only
// the reader's own entry, xav-a64-self-entry-mark, while x9 is its unmodified entry closure).
// local
func xavA64EnvEntryMark() int64 {
	return -1152921504606846972
}

// Marker value in `consts` of a register holding the address of a closure dispatcher of kind `k` (xav-a64-clo-disp-kind)
// from `adr-lbl`: a legal rt_tail_guard target only when xav-a64-clo-disp-ok-p holds, never closure code.
// local
func xavA64DispMark(k int64) int64 {
	return alWrap((-1152921504606846973 + alWrap((2 * k))))
}

// Return the `consts` marker for `adr-lbl` of non-local label `lbl`: the dispatcher or function-entry marker when a
// direct `bl`/`b` to it would pass xav-a64-target-policy-err, or 0 for trap/unwind labels, the register-target
// trampolines (`rt_tail_guard*`, `rt_alloc_clo`) and every rejected or data label.
// local
func xavA64CodeAddrMark(lbl any, fnEntries XaiStrSet, strictP bool) int64 {
	if (!stringp(lbl)) {
		return 0
	} else if (alTruthy(xavA64TrapLblP(lbl)) ||
		alTruthy(xavStrStartsWithP(lbl, "rt_tail_guard")) ||
		alEqual(lbl, "rt_alloc_clo") ||
		alEqual(lbl, "rt_arena_unwind_to")) {
		return 0
	} else if (!(alEqual(xavA64TargetPolicyErr(lbl, fnEntries, strictP, "", 0), ""))) {
		return 0
	} else if (xavA64CloDispKind(lbl) > 0) {
		return xavA64DispMark(xavA64CloDispKind(lbl))
	} else if alTruthy(xavRtVariadicNameP(lbl)) {
		return 0
	} else if alTruthy(xavA64EnvFnP(lbl, fnEntries)) {
		return xavA64EnvEntryMark()
	} else {
		return xavA64FnEntryMark()
	}
}

// `m` without every key whose 8-byte word `[k, k + 8)` overlaps the byte span `[lo, hi)` (an unordered map-fold: the
// deletions do not depend on the visiting order, so no sorted key list is built).
// local
func xavA64DelOverlap(m XaiIntIntMap, lo int64, hi int64) XaiIntIntMap {
	if (alLen(m) == 0) {
		return m
	} else {
		return alMapFold(func(acc XaiIntIntMap, k int64, _v any) XaiIntIntMap {
			if ((k < hi) && (alWrap((k + 8)) > lo)) {
				return alNarrow[XaiIntIntMap](alDel(acc, k))
			} else {
				return acc
			}
		}, m, m)
	}
}

// `m` with every key below `lim` released (stack words under sp, which a callee, the unwinder or a signal frame may
// overwrite): such a word loses its eligibility (bit 1) but keeps its static-address (bit 2) and dead scratch (bit 4)
// taint, since lowering sp again exposes the same bytes; a key left with no bit is dropped.
// local
func xavA64DelBelow(m XaiIntIntMap, lim int64) XaiIntIntMap {
	return alMapFold(func(acc XaiIntIntMap, k int64, v int64) XaiIntIntMap {
		if (k >= lim) {
			return acc
		} else if ((v & 6) == 0) {
			return alNarrow[XaiIntIntMap](alDel(acc, k))
		} else if ((v & 1) == 0) {
			return acc
		} else {
			return alNarrow[XaiIntIntMap](alPut(acc, k, (v & 6)))
		}
	}, m, m)
}

// True when GPR `r` (0..30) is closure-eligible in mask `em`.
// local
func xavA64EligRegP(r any, em int64) bool {
	return (alTruthy(fixnump(r)) && (r >= 0) && (r < 31) && (!((em & xavBit(r)) == 0)))
}

// True when a 64-bit load of `[base + off]` may yield a closure-eligible word: an own stack slot only when it was last
// written whole by an eligible register, a TC word only in the extra-argument (512..8703) or multi-value root
// (232..263) areas and not forged in this function, never through x26/x27 or a TC/frame/catch pointer of unknown
// offset, and otherwise heap or global memory under the AIR-verified typed-value invariant.
// local
func xavA64LoadEligP(base int64, off int64, st []any) bool {
	isStk, boff := xavA64StkBaseOff(base, st)
	if alTruthy(isStk) {
		return ((alMapGetOr(alAt(st, 23), alWrap((boff + off)), 0) & 1) == 1)
	} else {
		isTc, toff := xavA64TcBaseOff(base, alAt(st, 14))
		if alTruthy(isTc) {
			w := alWrap((toff + off))
			return (((w & 7) == 0) &&
				((alMapGetOr(alAt(st, 24), w, 0) & 1) == 0) &&
				(!(alHas(alAt(st, 24), -16))) &&
				(((w >= 232) && (w < 264)) || ((w >= 512) && (w < 8704))))
		} else {
			saRaw := alAt(st, 25)
			saAll := ((saRaw & 1073741823) | alShr(saRaw, 30))
			return ((base < 31) &&
				(!(base == 26)) &&
				(!(base == 27)) &&
				(((saAll | xavA64AllPtrMask(st)) & xavBit(base)) == 0))
		}
	}
}

// True when register-offset index `x` keeps a load in heap memory: XZR, or a register that is neither a frame / stack /
// TC / catch pointer, x26/x27, nor a static label address (with shift 0 the index is a full address operand).
// local
func xavA64HeapIndexP(x int64, st []any) bool {
	return ((x == 31) ||
		alTruthy(func() any {
			saRaw := alAt(st, 25)
			saAll := ((saRaw & 1073741823) | alShr(saRaw, 30))
			return ((!(x == 26)) &&
				(!(x == 27)) &&
				(!(alTruthy(xavA64FramePtrRegP(x, st)))) &&
				((saAll & xavBit(x)) == 0))
		}()))
}

// Return the closure-eligibility bits a GPR-writing `ins` generates (A7). A register is eligible when, if its low 3
// bits are the closure tag 4, it holds a real closure: call results x0..x7, copies and `csel` of eligible registers,
// 64-bit loads passing xav-a64-load-elig-p (a dynamic `ldr-rx` only from heap memory), an `adr-lbl-add` of a closure
// label + 4, an `adr-ldr-x` of a value cell, `cset`, and an exact `movz`/`movk` constant (post-step `nconsts`)
// whose low 3 bits are not 4; 0 for every other op.
// local
func xavA64EligGen(ins []any, st []any, rbit int64, nconsts XaiIntIntMap) int64 {
	op := alHead(ins)
	em := alAt(st, 22)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("bl"), alSym("blr"):
		return 255
	case alSym("cset"):
		return rbit
	case alSym("movz"), alSym("movk"):
		rd := xavI1(ins)
		if (alHas(nconsts, rd) && (alGet(nconsts, rd) >= 0) && (!((alGet(nconsts, rd) & 7) == 4))) {
			return rbit
		} else {
			return 0
		}
	case alSym("mov-rr"):
		if alTruthy(xavA64EligRegP(xavI2(ins), em)) {
			return rbit
		} else {
			return 0
		}
	case alSym("csel"):
		if (alTruthy(xavA64EligRegP(xavI2(ins), em)) && alTruthy(xavA64EligRegP(xavI3(ins), em))) {
			return rbit
		} else {
			return 0
		}
	case alSym("ldr-x"), alSym("ldur-x"):
		if alTruthy(xavA64LoadEligP(xavI2(ins), xavI3(ins), st)) {
			return rbit
		} else {
			return 0
		}
	case alSym("ldar-x"), alSym("ldaxr-x"):
		if alTruthy(xavA64LoadEligP(xavI2(ins), 0, st)) {
			return rbit
		} else {
			return 0
		}
	case alSym("ldr-rx"):
		b := xavI2(ins)
		x := xavI3(ins)
		if ((!(b == 31)) &&
			(!(b == 29)) &&
			(!(b == 28)) &&
			(!(alHas(alAt(st, 14), b))) &&
			(!(alHas(alAt(st, 15), b))) &&
			alTruthy(xavA64HeapIndexP(x, st)) &&
			alTruthy(xavA64LoadEligP(b, 0, st))) {
			return rbit
		} else {
			return 0
		}
	case alSym("ldp-off"), alSym("ldp-post"):
		r1 := xavI1(ins)
		r2 := xavI2(ins)
		b := xavI3(ins)
		off := func() any { if alEq(op, alSym("ldp-post")) { return 0 }; return alWrap((8 * xavI4(ins))) }()
		return (func() any { if ((r1 < 31) && alTruthy(xavA64LoadEligP(b, off, st))) { return xavBit(r1) }; return 0 }() | func() any { if ((r2 < 31) && alTruthy(xavA64LoadEligP(b, alWrap((off + 8)), st))) { return xavBit(r2) }; return 0 }())
	case alSym("adr-lbl-add"):
		if (alTruthy(xavA64CloLblP(xavI2(ins))) && (xavI3(ins) == 4)) {
			return rbit
		} else {
			return 0
		}
	case alSym("adr-ldr-x"):
		if alTruthy(xavA64ValueCellLblP(xavI2(ins))) {
			return rbit
		} else {
			return 0
		}
	default:
		return 0
	}
}

// Return the address-register bitmask (base, plus index for `ldr-r*`) of a GPR load `ins`, or -1 for any other op.
// local
func xavA64LoadAddrMask(ins []any) int64 {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("ldr-x"), alSym("ldr-w"), alSym("ldrsw-x"), alSym("ldr-h"), alSym("ldrsh-x"), alSym("ldr-b"), alSym("ldrsb-x"), alSym("ldur-x"), alSym("ldur-w"), alSym("ldursw-x"), alSym("ldur-h"), alSym("ldursh-x"), alSym("ldur-b"), alSym("ldursb-x"), alSym("ldar-x"), alSym("ldar-w"), alSym("ldar-h"), alSym("ldar-b"), alSym("ldaxr-x"), alSym("ldaxr-w"), alSym("ldaxr-h"), alSym("ldaxr-b"):
		return xavA64RegBit(xavI2(ins), nil)
	case alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"):
		return (xavA64RegBit(xavI2(ins), nil) | xavA64RegBit(xavI3(ins), nil))
	case alSym("ldp-off"), alSym("ldp-post"):
		return xavA64RegBit(xavI3(ins), nil)
	default:
		return -1
	}
}

// Advance `ftop-m`: a 64-bit load of the catch top word [x28 + 208] (directly or through an exact TC pointer) and copies
// of it hold the current top; any catch-top store or call clears the mask (the top may have changed).
// local
func xavA64StepFtop(ins []any, st []any, wmask int64) int64 {
	op := alHead(ins)
	f0 := (alAt(st, 27) & ((wmask & 2147483647) ^ 2147483647))
	rd := func() any { if (pairp(alTail(ins)) && alTruthy(fixnump(xavI1(ins)))) { return xavI1(ins) }; return -1 }()
	if (alEq(op, alSym("bl")) || alEq(op, alSym("blr")) || alTruthy(xavA64TopStoreP(ins, st))) {
		return 0
	} else if ((rd < 0) || (rd >= 31)) {
		return f0
	} else if (alEq(op, alSym("mov-rr")) &&
		(xavI2(ins) < 31) &&
		(!((alAt(st, 27) & xavBit(xavI2(ins))) == 0))) {
		return (f0 | xavBit(rd))
	} else if (alEq(op, alSym("ldr-x")) || alEq(op, alSym("ldur-x"))) {
		isTc, toff := xavA64TcBaseOff(xavI2(ins), alAt(st, 14))
		if (alTruthy(isTc) && (alWrap((toff + xavI3(ins))) == 208)) {
			return (f0 | xavBit(rd))
		} else {
			return f0
		}
	} else {
		return f0
	}
}

// Advance the static-label-address taint `sa-m` (bits 0..29 intra-procedural and direct-call static addresses; bits
// 30..59 imprecise `clo-gen` union from indirect `blr`/`rt_call_clo`/`rt_b_funcall`/`rt_b_apply` calls): stores through
// either half are rejected (xav-a64-check-store), and loads through low `sa-m` propagate taint and block closure
// eligibility (xav-a64-load-elig-p).
// local
func xavA64StepSa(ins []any, st []any, wmask int64, csa int64, xstrB bool) int64 {
	op := alHead(ins)
	saRaw := alAt(st, 25)
	w30 := (wmask & 1073741823)
	if (w30 == 0) {
		return saRaw
	} else if (alEq(op, alSym("bl")) || alEq(op, alSym("blr"))) {
		keep := (w30 ^ 1073741823)
		isInd := (alEq(op, alSym("blr")) ||
			alEqual(xavI1(ins), "rt_call_clo") ||
			alEqual(xavI1(ins), "rt_b_funcall") ||
			alEqual(xavI1(ins), "rt_b_apply"))
		indHi := alAnd(isInd, func() any { return ((csa & 2199023255552) == 0) })
		g8 := (csa & 255)
		x0Hi := (!((csa & 8796093022208) == 0))
		x1Hi := (!((csa & 4398046511104) == 0))
		hiM := (func() any { if alTruthy(x0Hi) { return 1 }; return 0 }() | func() any { if alTruthy(x1Hi) { return 2 }; return 0 }())
		lo := ((saRaw & keep) | func() any {
			if alTruthy(indHi) {
				return 0
			} else if alTruthy(isInd) {
				return g8
			} else {
				return (g8 & (hiM ^ 255))
			}
		}())
		hi := ((alShr(saRaw, 30) & keep) | func() any {
			if alTruthy(indHi) {
				return g8
			} else if alTruthy(isInd) {
				return 0
			} else {
				return hiM
			}
		}())
		return (lo | alWrap(alShl(hi, 30)))
	} else if (alEq(op, alSym("adr-lbl")) || alEq(op, alSym("adr-lbl-add"))) {
		keep := (w30 ^ 1073741823)
		lo := ((saRaw & keep) | w30)
		hi := (alShr(saRaw, 30) & keep)
		return (lo | alWrap(alShl(hi, 30)))
	} else if ((saRaw == 0) &&
		(alAt(st, 28) == 0) &&
		alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("movz"), alSym("movn"), alSym("mov-rr"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("add-r"), alSym("sub-r"), alSym("orr-r"), alSym("eor-r"), alSym("and-r"), alSym("and-bm"), alSym("orr-bm"), alSym("eor-bm"), alSym("ubfm"), alSym("sbfm"), alSym("cset"), alSym("movk"), alSym("csel"), alSym("neg-r"), alSym("mvn-r"), alSym("mul"), alSym("adds-i"), alSym("subs-i"):
				return true
			default:
				return (xavA64LoadAddrMask(ins) < 0)
			}
		}())) {
		return 0
	} else {
		keep := (w30 ^ 1073741823)
		sa := (saRaw & 1073741823)
		hi := alShr(saRaw, 30)
		sa0 := (sa & keep)
		hi0 := (hi & keep)
		lm := xavA64LoadAddrMask(ins)
		if alTruthy(xavA64FpToGprOpP(op)) {
			if ((alAt(st, 28) & xavA64FpSrcMask(ins)) == 0) {
				return (sa0 | alWrap(alShl(hi0, 30)))
			} else {
				return ((sa0 | w30) | alWrap(alShl(hi0, 30)))
			}
		} else if (alEq(op, alSym("ldp-off")) || alEq(op, alSym("ldp-post"))) {
			if ((saRaw == 0) &&
				(alLen(alAt(st, 23)) == 0) &&
				(alLen(alAt(st, 24)) == 0) &&
				alEq(op, alSym("ldp-off")) &&
				alEqual(xavI3(ins), 29) &&
				alTruthy(alAt(st, 1)) &&
				(alWrap((alAt(st, 3) + alWrap((8 * xavI4(ins))))) >= alAt(st, 0))) {
				return 0
			} else {
				return xavA64StepSaLdp(ins, st, sa0, sa, hi0, hi, w30)
			}
		} else if (lm >= 0) {
			lm1 := func() any { if alTruthy(xstrB) { return (lm & (xavA64RegBit(xavI2(ins), nil) ^ 2147483647)) }; return lm }()
			lSa := alOr(
				(!((lm1 & sa) == 0)),
				func() any {
					return alAnd((!alTruthy(xstrB)), func() any { return xavA64LoadReadsSaP(ins, st) })
				},
			)
			lHi := alOr(
				(!((lm1 & hi) == 0)),
				func() any {
					return alAnd(
						(!alTruthy(xstrB)),
						func() any {
							return alAnd((alLen(alAt(st, 23)) > 0), func() any { return xavA64LoadReadsHiP(ins, st) })
						},
					)
				},
			)
			return (func() any { if alTruthy(lSa) { return (sa0 | w30) }; return sa0 }() | alWrap(alShl(func() any { if alTruthy(lHi) { return (hi0 | w30) }; return hi0 }(), 30)))
		} else if (alEq(op, alSym("and-bm")) &&
			(xavI4(ins) <= 15) &&
			((alWrap((xavI4(ins) + (alWrap((64 - xavI3(ins))) & 63))) < 16) || (xavI3(ins) == 61))) {
			return (sa0 | alWrap(alShl(hi0, 30)))
		} else {
			rm := xavA64GprValReadMask(ins)
			nlo := func() any { if ((rm & sa) == 0) { return sa0 }; return (sa0 | w30) }()
			nhi := func() any { if ((rm & hi) == 0) { return hi0 }; return (hi0 | w30) }()
			return (nlo | alWrap(alShl(nhi, 30)))
		}
	}
}

// True when `op` moves or converts an FP/SIMD register into a GPR.
// local
func xavA64FpToGprOpP(op any) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("fmov-xd"), alSym("fmov-xs"), alSym("fcvtzs-xd"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"):
		return true
	default:
		return nil
	}
}

// True when load `ins` may read a static-address tainted word of the own frame or thread context: an overlapping tainted
// stack or TC word, a frame read below sp (a callee's stale data), or a register-offset load whose base or index is a
// frame/stack/TC pointer (its slot is unknown). Spilling a label address and reloading it therefore keeps the taint.
// local
func xavA64LoadReadsSaP(ins []any, st []any) bool {
	op := alHead(ins)
	w := xavA64LoadWidth(op)
	di := xavA64DynIndex(ins)
	if (w == 0) {
		return nil
	} else if (di >= 0) {
		b := xavI2(ins)
		return ((b == 31) ||
			alTruthy(xavA64FramePtrRegP(b, st)) ||
			((di < 31) && alTruthy(xavA64FramePtrRegP(di, st))))
	} else {
		b := func() any {
			if (alEq(op, alSym("ldp-off")) ||
				alEq(op, alSym("ldp-post")) ||
				alEq(op, alSym("ldp-d-off")) ||
				alEq(op, alSym("ldp-q-off"))) {
				return xavI3(ins)
			} else {
				return xavI2(ins)
			}
		}()
		off := xavA64LoadOff(ins)
		isStk, boff := xavA64StkBaseOff(b, st)
		if alTruthy(isStk) {
			lo := alWrap((boff + off))
			return ((lo < alAt(st, 0)) || alTruthy(xavA64WordBitOverlapP(alAt(st, 23), lo, alWrap((lo + w)), 2)))
		} else {
			isTc, toff := xavA64TcBaseOff(b, alAt(st, 14))
			return (alTruthy(isTc) &&
				alTruthy(func() any {
					lo := alWrap((toff + off))
					return alOr(
						xavA64WordBitOverlapP(alAt(st, 24), lo, alWrap((lo + w)), 2),
						func() any {
							return alAnd(alHas(alAt(st, 24), -16), func() any { return xavA64TcWrOverlapP(lo, alWrap((lo + w))) })
						},
					)
				}()))
		}
	}
}

// Return the data register stored whole into the 8-byte word at `w` by a GPR store `ins` spanning from `elo`
// (`str-x`/`stur-x` Rt, `stp-off`/`stp-pre` Rt1 or Rt2), or -1 for any partial, FP/SIMD or other store.
// local
func xavA64WordSrc(ins []any, w int64, elo int64) int64 {
	op := alHead(ins)
	if (!((elo & 7) == 0)) {
		return -1
	} else if ((alEq(op, alSym("str-x")) || alEq(op, alSym("stur-x"))) && (w == elo)) {
		return xavI1(ins)
	} else if ((alEq(op, alSym("stp-off")) || alEq(op, alSym("stp-pre"))) && (w == elo)) {
		return xavI1(ins)
	} else if ((alEq(op, alSym("stp-off")) || alEq(op, alSym("stp-pre"))) && (w == alWrap((elo + 8)))) {
		return xavI2(ins)
	} else {
		return -1
	}
}

// True when a GPR store `ins` writes a static-address tainted data register (`sa`) into memory (Rt, and Rt2 of a pair).
// local
func xavA64StoreDataSaP(ins []any, sa int64) bool {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("str-x"), alSym("str-w"), alSym("str-h"), alSym("str-b"), alSym("stur-x"), alSym("stur-w"), alSym("stur-h"), alSym("stur-b"):
		return (!((sa & xavA64RegBit(xavI1(ins), nil)) == 0))
	case alSym("stp-off"), alSym("stp-pre"):
		return (!((sa & (xavA64RegBit(xavI1(ins), nil) | xavA64RegBit(xavI2(ins), nil))) == 0))
	default:
		return nil
	}
}

// True when x9 of `st` is a guarded closure that is no static closure record: no static-label-address taint (sa-m),
// which every `adr-lbl` / `adr-lbl-add` result carries, so a 40-byte record without captured slots never becomes the
// environment of a function that reads x9 (xav-sclo-err).
// local
func xavA64EnvX9OkP(st []any) bool {
	return ((!((alAt(st, 11) & 512) == 0)) && ((alAt(st, 25) & 549755814400) == 0))
}

// Check per-instruction policy rules (calls, indirect calls, `adr-lbl`/`adr-str-x`, and FP/SIMD pointer escape).
// local
func xavA64CheckInstPolicy(ins []any, st []any, fnEntries XaiStrSet, localLbls XaiStrSet, strictP bool, fnName string, idx int64, ctx []any) string {
	op := alHead(ins)
	if alEq(op, alSym("bl")) {
		pe := xavA64TargetPolicyErr(xavI1(ins), fnEntries, strictP, fnName, idx)
		if alEqual(pe, "") {
			return xavA64SinkErr(xavI1(ins), st, fnEntries, ctx, fnName, idx)
		} else {
			return pe
		}
	} else if alEq(op, alSym("blr")) {
		bad0 := (255 & (xavA64AllPtrMask(st) | alAt(st, 33)))
		am := func() any { if ((!(bad0 == 0)) || (!(alAt(alAt(ctx, 9), 4) == 0))) { return xavEnvACloUse(alAt(ctx, 3), alWrap((idx - 1)), 32, xavI1(ins), true) }; return 0 }()
		bad := (bad0 & am)
		if ((alAt(st, 12) & xavBit(xavI1(ins))) == 0) {
			return alCat(fnName, "@", alStr(idx), ": unvalidated indirect call blr x", alStr(xavI1(ins)))
		} else if ((alAt(st, 11) & xavBit(9)) == 0) {
			return alCat(fnName, "@", alStr(idx), ": closure call blr x", alStr(xavI1(ins)), " without a guarded closure environment in x9")
		} else if (!(alTruthy(xavA64EnvWrP(st, xavI1(ins))))) {
			return alCat(fnName, "@", alStr(idx), ": closure call blr x", alStr(xavI1(ins)), " with the code word of a guarded closure", " other than the closure environment x9 (mixed closure code word and environment)")
		} else if (!(bad == 0)) {
			return alCat(fnName, "@", alStr(idx), ": frame/stack/TC pointer passed in x", alStr(xavFirstBitLoop(bad, 0)), " to closure call blr")
		} else {
			return xavA64SaIndStoreErr(st, ctx, am, fnName, idx, "closure call blr")
		}
	} else if (alEq(op, alSym("adr-lbl")) || alEq(op, alSym("adr-lbl-add"))) {
		return xavA64AdrPolicyErr(xavI2(ins), fnEntries, localLbls, strictP, fnName, idx)
	} else if alEq(op, alSym("adr-ldr-x")) {
		return xavA64AdrLdrPolicyErr(xavI2(ins), fnEntries, fnName, idx)
	} else if alEq(op, alSym("adr-str-x")) {
		glbl := xavI3(ins)
		if (!(stringp(glbl) &&
			(alTruthy(xavStrStartsWithP(glbl, "xglb_")) || alTruthy(xavStrStartsWithP(glbl, "xpc_"))))) {
			return alCat(fnName, "@", alStr(idx), ": forbidden adr-str-x to non-global/counter label: ", alStr(glbl))
		} else if (!((xavA64GprValReadMask(ins) & (xavA64AllPtrMask(st) | alAt(st, 33))) == 0)) {
			return alCat(fnName, "@", alStr(idx), ": forbidden adr-str-x escaping TC/frame/stack pointer to global: ", glbl)
		} else {
			return ""
		}
	} else if (alEq(op, alSym("fmov-dx")) ||
		alEq(op, alSym("fmov-sx")) ||
		alEq(op, alSym("scvtf-dx")) ||
		alEq(op, alSym("v-dup-gpr"))) {
		if (!((xavA64GprValReadMask(ins) & (xavA64AllPtrMask(st) | alAt(st, 33))) == 0)) {
			return alCat(fnName, "@", alStr(idx), ": forbidden move of TC/frame/stack pointer into FP/SIMD register")
		} else {
			return ""
		}
	} else {
		return ""
	}
}

// Update saved catch-top spill tracking `(flags, x9-save-sp)` across one instruction, invalidating `x9-save-sp`
// if any stack store overlaps `[x9-save-sp, x9-save-sp + 16)` or if `sp` rises above it.
// local
func xavA64StepX9Save(ins []any, st []any, wmask int64, nsp int64, f1 int64) (int64, int64) {
	x9s := alAt(st, 21)
	if (alEq(alHead(ins), alSym("stp-pre")) &&
		alEqual(ins, []any{alSym("stp-pre"), 9, 30, 31, -2}) &&
		(!((f1 & 2) == 0))) {
		return (f1 | 4), nsp
	} else if (alEq(alHead(ins), alSym("ldp-post")) &&
		alEqual(ins, []any{alSym("ldp-post"), 9, 30, 31, 2}) &&
		(!((f1 & 4) == 0)) &&
		(x9s < 0) &&
		(alAt(st, 0) == x9s)) {
		return ((f1 & (4 ^ 67108863)) | 2), 0
	} else {
		fW9 := func() any { if (!((wmask & xavBit(9)) == 0)) { return (f1 & (2 ^ 67108863)) }; return f1 }()
		clob := func() any {
			if (x9s >= 0) {
				return nil
			} else {
				return alOr(
					(nsp > x9s),
					func() any {
						return func() any {
							isSt, base, lo, hi := xavA64StoreSpan(ins)
							if (!alTruthy(isSt)) {
								return nil
							} else {
								isStk, boff := xavA64StkBaseOff(base, st)
								return alAnd(
									isStk,
									func() any {
										return ((alWrap((boff + lo)) < alWrap((x9s + 16))) && (alWrap((boff + hi)) > x9s))
									},
								)
							}
						}()
					},
				)
			}
		}()
		if alTruthy(clob) {
			return (fW9 & (4 ^ 67108863)), 0
		} else {
			return fW9, x9s
		}
	}
}

// Advance the closure masks across one instruction: `clo-m` (guarded closures, kept by copies), `clofn-m` (code words
// loaded by `ldur-x d s 4` from a guarded, untainted closure) and `elig-m` (xav-a64-elig-gen on written GPRs).
// local
func xavA64StepClo(ins []any, st []any, wmask int64, nconsts XaiIntIntMap) (int64, int64, int64) {
	op := alHead(ins)
	keep := (wmask ^ 2147483647)
	rd := func() any { if (pairp(alTail(ins)) && alTruthy(fixnump(xavI1(ins)))) { return xavI1(ins) }; return -1 }()
	rbit := func() any { if ((rd >= 0) && (rd < 31) && (!((wmask & xavBit(rd)) == 0))) { return xavBit(rd) }; return 0 }()
	clo0 := (alAt(st, 11) & keep)
	clofn0 := (alAt(st, 12) & keep)
	return func() any {
		if (alEq(op, alSym("mov-rr")) &&
			(rbit > 0) &&
			(xavI2(ins) < 31) &&
			(!((alAt(st, 11) & xavBit(xavI2(ins))) == 0))) {
			return (clo0 | rbit)
		} else if (alEq(op, alSym("adr-lbl-add")) &&
			(rbit > 0) &&
			alTruthy(xavA64CloLblP(xavI2(ins))) &&
			(xavI3(ins) == 4)) {
			return (clo0 | rbit)
		} else {
			return clo0
		}
	}(), func() any {
		if (alEq(op, alSym("ldur-x")) &&
			(rbit > 0) &&
			(xavI3(ins) == 4) &&
			(!((alAt(st, 11) & xavBit(xavI2(ins))) == 0)) &&
			(((xavA64AllPtrMask(st) | alAt(st, 33)) & xavBit(xavI2(ins))) == 0)) {
			return (clofn0 | rbit)
		} else {
			return clofn0
		}
	}(), ((alAt(st, 22) & keep) | (xavA64EligGen(ins, st, rbit, nconsts) & wmask))
}

// True when GPR `s` holds the value of x9 in environment word `e` (x9 itself or a Q copy among x0..x28).
// local
func xavA64EnvX9P(e int64, s any) bool {
	return (alTruthy(fixnump(s)) && (s >= 0) && (s < 29) && ((s == 9) || (!((e & xavBit(s)) == 0))))
}

// Environment word (slot 30) after `ins` from `st` (`wmask` its GPR write mask, `nclofn` the post-step clofn-m): a
// write that may change x9 empties Q and WR (`mov-rr x9, s` of a register outside Q restarts Q as {s}; a copy from x9
// or a Q register keeps x9's value); a `mov-rr` copy of x9 or a Q register joins Q, any other write leaves it; the
// code-word load `ldur-x d s 4` of a guarded closure is WR when `s` is x9 or in Q. WR stays a subset of clofn-m, so
// a blr / br / rt_tail_guard closure transfer passes the very closure its code word came from as the environment;
// EN survives exactly while x9 keeps its value.
// local
func xavA64StepEnv(ins []any, st []any, wmask int64, nclofn int64) int64 {
	ew := alAt(st, 30)
	if ((wmask & 1073741823) == 0) {
		return (ew & (288230376151711744 | (536870911 | alWrap(alShl((nclofn & 536870911), 29)))))
	} else {
		op := alHead(ins)
		en := (ew & 288230376151711744)
		q := (ew & 536870911)
		wr := (alShr(ew, 29) & 536870911)
		keep := ((wmask ^ -1) & 536870911)
		q1 := (q & keep)
		wr1 := ((wr & keep) & nclofn)
		mv := alEq(op, alSym("mov-rr"))
		d := func() any { if pairp(alTail(ins)) { return xavI1(ins) }; return -1 }()
		s := func() any { if ((alTruthy(mv) || alEq(op, alSym("ldur-x"))) && pairp(alTail(alTail(ins)))) { return xavI2(ins) }; return -1 }()
		sX9 := xavA64EnvX9P(q, s)
		if (!((wmask & 512) == 0)) {
			if (alTruthy(mv) && alEqual(d, 9) && alTruthy(sX9)) {
				return (en | (q | alWrap(alShl((wr & nclofn), 29))))
			} else if (alTruthy(mv) && alEqual(d, 9) && alTruthy(fixnump(s)) && (s >= 0) && (s < 29)) {
				return xavBit(s)
			} else {
				return 0
			}
		} else if (alTruthy(mv) && alTruthy(sX9) && alTruthy(fixnump(d)) && (d >= 0) && (d < 29)) {
			return (en | ((q1 | xavBit(d)) | alWrap(alShl(wr1, 29))))
		} else if (alEq(op, alSym("ldur-x")) &&
			alTruthy(sX9) &&
			alEqual(xavI3(ins), 4) &&
			alTruthy(fixnump(d)) &&
			(d >= 0) &&
			(d < 29)) {
			return (en | (q1 | alWrap(alShl(((wr1 | xavBit(d)) & nclofn), 29))))
		} else {
			return (en | (q1 | alWrap(alShl(wr1, 29))))
		}
	}
}

// True when code-word register `r` holds the code word of a guarded closure bit-identical to x9 (env-w WR, slot 30).
// local
func xavA64EnvWrP(st []any, r any) bool {
	return (alTruthy(fixnump(r)) &&
		(r >= 0) &&
		(r < 29) &&
		(!((alShr(alAt(st, 30), 29) & xavBit(r)) == 0)))
}

// Step one non-branch AArch64 instruction (including `bl`/`blr`), returning `(values ok next-st err)`.
// local
func xavA64StepInst(ins []any, st []any, fnEntries XaiStrSet, localLbls XaiStrSet, strictP bool, fnName string, idx int64, nextBrk bool, inPat bool, t2InB int64, ctx []any) (bool, []any, string) {
	op := alHead(ins)
	wmask := xavA64GprWriteMask(ins)
	w30 := (wmask & 1073741823)
	isCall := (alEq(op, alSym("bl")) || alEq(op, alSym("blr")))
	nonstGpr := ((!(w30 == 0)) &&
		(!alTruthy(isCall)) &&
		(!(alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"), alSym("stp-pre"), alSym("adr-str-x"):
				return true
			default:
				return nil
			}
		}()))))
	pureAlu := alAnd(
		nonstGpr,
		func() any {
			return func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case alSym("movn"), alSym("and-bm"), alSym("orr-bm"), alSym("eor-bm"), alSym("ubfm"), alSym("sbfm"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("neg-r"), alSym("mvn-r"), alSym("add-r"), alSym("sub-r"), alSym("orr-r"), alSym("eor-r"), alSym("and-r"), alSym("bic-r"), alSym("mul"), alSym("sdiv"), alSym("udiv"):
					return true
				default:
					return nil
				}
			}()
		},
	)
	eSt := func() any { if alTruthy(nonstGpr) { return "" }; return xavA64CheckStore(ins, st, strictP, fnName, idx, inPat, alAt(ctx, 10)) }()
	if (!(alEqual(eSt, ""))) {
		return nil, st, eSt
	} else {
		eRes, nhpRem := func() any { if (((wmask & 470024192) == 0) && (!alTruthy(isCall))) { return alValues("", alAt(st, 10)) }; return xavA64CheckReservedWrites(ins, st, wmask, strictP, fnName, idx) }()
		ePol := func() any {
			if (!(alEqual(eRes, ""))) {
				return eRes
			} else if alTruthy(pureAlu) {
				return ""
			} else {
				return xavA64InstPolicyErr(ins, st, fnEntries, localLbls, strictP, fnName, idx, t2InB, ctx)
			}
		}()
		if (!(alEqual(ePol, ""))) {
			return nil, st, ePol
		} else {
			okf, nsp, nfr, nfps, nfpo, ef := func() any {
	if (((wmask & 1610612736) == 0) &&
		(!(alEq(op, alSym("stp-pre")) || alEq(op, alSym("ldp-post")) || alTruthy(isCall))) &&
		(!(pairp(alTail(ins)) && alEqual(xavI1(ins), 31)))) {
		return alValues(true, alAt(st, 0), alAt(st, 1), alAt(st, 2), alAt(st, 3), "")
	} else {
		return xavA64StepFrame(ins, st, wmask, fnName, idx, nextBrk)
	}
}()
			if (!alTruthy(okf)) {
				return nil, st, ef
			} else {
				ndirty0, nsaves0 := func() any { if (alTruthy(nonstGpr) && ((wmask & 66584576) == 0)) { return alValues(alAt(st, 4), alAt(st, 5)) }; return xavA64StepCs(ins, st, wmask) }()
				ndirty, nsaves1 := func() any { if (!(w30 == 0)) { return alValues(ndirty0, nsaves0) }; return xavA64StepCsFp(ins, st, ndirty0, nsaves0) }()
				nsaves := func() any { if (alTruthy(alAt(st, 2)) && (!alTruthy(nfps))) { return map[any]any{} }; return nsaves1 }()
				nub, num := func() any {
	if (((wmask & 2147483647) == 0) ||
		((alAt(st, 7) == 0) &&
			alTruthy(func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case alSym("mov-rr"), alSym("movn"), alSym("movk"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("orr-bm"), alSym("eor-bm"), alSym("sbfm"), alSym("neg-r"), alSym("mvn-r"), alSym("add-r"), alSym("sub-r"), alSym("orr-r"), alSym("eor-r"), alSym("and-r"), alSym("bic-r"), alSym("mul"), alSym("sdiv"), alSym("udiv"), alSym("csel"), alSym("ldur-x"), alSym("ldr-x"), alSym("ldp-off"), alSym("adr-lbl"), alSym("adr-lbl-add"):
					return true
				default:
					return nil
				}
			}()))) {
		return alValues(alAt(st, 6), alAt(st, 7))
	} else {
		return xavA64StepUbnds(ins, alAt(st, 6), alAt(st, 7), wmask)
	}
}()
				ntc, nstk, nunk, nctop, nccand, ncrec := func() any {
	if ((nsp == alAt(st, 0)) &&
		alEq(nfr, alAt(st, 1)) &&
		(nfpo == alAt(st, 3)) &&
		(((wmask & 2147483647) == 0) ||
			((alLen(alAt(st, 14)) == 0) &&
				(alLen(alAt(st, 15)) == 0) &&
				(alAt(st, 16) == 0) &&
				(alAt(st, 17) == 0) &&
				(alAt(st, 18) == 0) &&
				(alAt(st, 19) == 0) &&
				alTruthy(func() any {
					__xar_case_k := op
					switch __xar_case_k {
					case alSym("movz"), alSym("movn"), alSym("cset"), alSym("movk"), alSym("and-bm"), alSym("orr-bm"), alSym("eor-bm"), alSym("ubfm"), alSym("sbfm"), alSym("neg-r"), alSym("mvn-r"), alSym("mul"), alSym("sdiv"), alSym("udiv"), alSym("adr-lbl"), alSym("adr-lbl-add"):
						return true
					default:
						return nil
					}
				}())))) {
		return alValues(alAt(st, 14), alAt(st, 15), alAt(st, 16), alAt(st, 17), alAt(st, 18), alAt(st, 19))
	} else {
		return xavA64StepPtrs(ins, st, wmask, nfr, nsp, nfpo, t2InB)
	}
}()
				nconsts0 := func() any {
					if (((wmask & 2147483647) == 0) ||
						((alLen(alAt(st, 13)) == 0) &&
							(!(alEq(op, alSym("movz")) ||
								alEq(op, alSym("movn")) ||
								alEq(op, alSym("adr-lbl")) ||
								alEq(op, alSym("adr-lbl-add")))))) {
						return alAt(st, 13)
					} else {
						return xavA64StepConsts(
							ins,
							alAt(st, 13),
							wmask,
							fnEntries,
							strictP,
							fnName,
							alHas(alAt(alAt(ctx, 9), 7), fnName),
							alAt(alAt(ctx, 9), 9),
						)
					}
				}()
				nconsts1 := func() any { if (!(alHas(nconsts0, 101))) { return nconsts0 }; return xavA64InvalDiscConsts(nconsts0, ins, st, wmask, nsp) }()
				hwm := xavA64HpWmask(ins, wmask)
				nhpPre := xavA64StepHpPre(ins, alAt(st, 8), alAt(st, 13), alAt(st, 6), alAt(st, 7), hwm)
				keep := (wmask ^ 2147483647)
				hpCand := func() any { if (!((hwm & (xavBit(27) | xavBit(26))) == 0)) { return 0 }; return (alAt(st, 9) & keep) }()
				f0 := (alAt(st, 20) & func() any {
					if (alTruthy(isCall) ||
						((alEq(op, alSym("str-x")) ||
								alEq(op, alSym("stur-x")) ||
								alEq(op, alSym("stp-off")) ||
								alEq(op, alSym("stp-pre"))) &&
							alTruthy(xavA64TopStoreP(ins, st)))) {
						return (9 ^ 67108863)
					} else {
						return (1 ^ 67108863)
					}
				}())
				f0b := func() any { if (alEq(op, alSym("bl")) && alEqual(xavI1(ins), "rt_alloc")) { return (f0 | 1) }; return f0 }()
				f1 := func() any { if alTruthy(xavA64MvFlagsActiveP(op, ins, f0b, isCall, ctx)) { return xavA64StepMvFlags(ins, st, f0b, wmask, alAt(ctx, 4), alAt(ctx, 2)) }; return f0b }()
				ncd := func() any {
					if alTruthy(isCall) {
						return xavA64StepCd(ins, st, wmask, alAt(ctx, 1))
					} else if ((alAt(st, 33) == 0) || ((wmask & 2147483647) == 0)) {
						return alAt(st, 33)
					} else {
						return xavA64StepCd(ins, st, wmask, alAt(ctx, 1))
					}
				}()
				nus := func() any { if ((alAt(st, 32) == nil) && (nsp == alAt(st, 0))) { return nil }; return xavA64StepUs(ins, st, nsp) }()
				cloM, clofnM, nelig := func() any {
	if ((wmask & 2147483647) == 0) {
		return alValues(alAt(st, 11), alAt(st, 12), alAt(st, 22))
	} else if alTruthy(pureAlu) {
		return alValues((alAt(st, 11) & keep), (alAt(st, 12) & keep), (alAt(st, 22) & keep))
	} else {
		return xavA64StepClo(ins, st, wmask, nconsts1)
	}
}()
				csa := func() any { if alTruthy(isCall) { return xavA64CallSaPack(ins, st, ctx) }; return 0 }()
				neslots, ntcf := func() any { if (alTruthy(nonstGpr) && (nsp == alAt(st, 0))) { return alValues(alAt(st, 23), alAt(st, 24)) }; return xavA64StepWords(ins, st, nsp, csa, alAt(alAt(ctx, 9), 8)) }()
				f2, nx9s := func() any { if ((alAt(st, 21) >= 0) && ((wmask & 512) == 0) && (!(alEq(op, alSym("stp-pre"))))) { return alValues(f1, alAt(st, 21)) }; return xavA64StepX9Save(ins, st, wmask, nsp, f1) }()
				f2b := func() any { if alTruthy(isCall) { return ((f2 & (33554432 ^ 67108863)) | func() any { if (!((csa & 2199023255552) == 0)) { return 33554432 }; return 0 }()) }; return f2 }()
				nconsts := func() any {
					nc1 := func() any { if ((!alTruthy(nonstGpr)) && alHas(nconsts1, 4000)) { return xavA64ConstsSlotInval(nconsts1, ins, st) }; return nconsts1 }()
					__xar_case_k := op
					switch __xar_case_k {
					case alSym("bl"), alSym("csel"), alSym("cset"), alSym("stur-x"), alSym("str-x"), alSym("stp-off"), alSym("ldur-x"), alSym("ldr-x"), alSym("ldp-off"), alSym("adr-lbl-add"):
						return xavA64StepConstsExtra(op, ins, st, ctx, csa, nc1, idx)
					default:
						return nc1
					}
				}()
				saZero := ((alAt(st, 25) == 0) && (csa == 0) && (alAt(st, 28) == 0))
				lw := func() any {
					if (alTruthy(saZero) &&
						(!alTruthy(pureAlu)) &&
						(!(alEq(op, alSym("mov-rr")))) &&
						(!(alEq(op, alSym("add-i"))))) {
						return xavA64LoadWidth(op)
					} else {
						return 0
					}
				}()
				nsa := func() any {
					if (w30 == 0) {
						return alAt(st, 25)
					} else if (alTruthy(saZero) &&
						(lw == 0) &&
						(!(alEq(op, alSym("adr-lbl")))) &&
						(!(alEq(op, alSym("adr-lbl-add"))))) {
						return 0
					} else {
						return xavA64StepSa(
							ins,
							st,
							wmask,
							csa,
							alAnd(
								(alEq(op, alSym("ldr-rb")) ||
									alEq(op, alSym("ldr-rx")) ||
									alEq(op, alSym("ldr-rw")) ||
									alEq(op, alSym("ldr-rh"))),
								func() any {
									return xavA64RoLoadOkP(ins, alMapGetOr(alAt(st, 13), xavI2(ins), 0), alAt(st, 6), alAt(st, 7))
								},
							),
						)
					}
				}()
				nfsa := func() any { if (alTruthy(saZero) && ((!(w30 == 0)) || (lw == 0))) { return 0 }; return xavA64StepFsa(ins, st, csa) }()
				nst0 := xavA64MkSt(
					nsp,
					nfr,
					nfps,
					nfpo,
					ndirty,
					nsaves,
					nub,
					num,
					nhpPre,
					hpCand,
					nhpRem,
					cloM,
					clofnM,
					nconsts,
					ntc,
					nstk,
					nunk,
					nctop,
					nccand,
					ncrec,
					f2b,
					nx9s,
					func() any { if (ncd == 0) { return nelig }; return (nelig & (ncd ^ 2147483647)) }(),
					neslots,
					ntcf,
					nsa,
					alAt(st, 26),
					func() any { if ((alAt(st, 27) == 0) && (!(alEq(op, alSym("ldr-x")))) && (!(alEq(op, alSym("ldur-x"))))) { return 0 }; return xavA64StepFtop(ins, st, wmask) }(),
					nfsa,
					func() any { if ((alAt(st, 29) == 0) && (!(alEq(op, alSym("ldr-x")))) && (!(alEq(op, alSym("ldur-x"))))) { return 0 }; return xavA64StepFuel(ins, st, wmask) }(),
					func() any { if ((alAt(st, 30) == 0) && (!(alEq(op, alSym("mov-rr")))) && (!(alEq(op, alSym("ldur-x"))))) { return 0 }; return xavA64StepEnv(ins, st, wmask, clofnM) }(),
					alAt(st, 31),
					nus,
					ncd,
				)
				return true, func() any {
					if ((alAt(st, 31) == 0) &&
						((alTruthy(nonstGpr) &&
								((alLen(alAt(st, 23)) == 0) || (!(alEq(op, alSym("ldr-x")) || alEq(op, alSym("ldur-x")))))) ||
							(!(alTruthy(isCall) ||
								alEq(op, alSym("str-x")) ||
								alEq(op, alSym("stur-x")) ||
								alEq(op, alSym("stp-off")) ||
								alEq(op, alSym("stp-pre")) ||
								((alEq(op, alSym("ldr-x")) || alEq(op, alSym("ldur-x"))) && (alLen(alAt(st, 23)) > 0)))))) {
						return nst0
					} else {
						return xavA64StepPost(ins, st, nst0, alAt(ctx, 7))
					}
				}(), ""
			}
		}
	}
}

// Return true when AArch64 opcode `op` terminates a basic block.
// local
func xavA64TermOpP(op any) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("b"), alSym("br"), alSym("ret"), alSym("bcond"), alSym("cbz"), alSym("cbnz"), alSym("tbz"), alSym("tbnz"), alSym("brk"):
		return true
	default:
		return nil
	}
}

// Build `(imap bmap l2b local-lbls)` for one AArch64 function's instruction list.
// local
func xavA64IndexLoop(insts []any, idx int64, curS int64, nb int64, prevTerm bool, blksRev []any, l2b XaiStrIntMap, llbls XaiStrSet) []any {
	if (insts == nil) {
		b2 := func() any { if (idx > curS) { return alCons(alCons(curS, idx), blksRev) }; return blksRev }()
		return []any{reverse(b2), l2b, llbls}
	} else {
		ins := alHead(insts)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		isLbl := alEq(op, alSym("lbl"))
		split := alAnd((idx > curS), func() any { return alOr(isLbl, func() any { return prevTerm }) })
		blks1 := func() any { if alTruthy(split) { return alCons(alCons(curS, idx), blksRev) }; return blksRev }()
		ns := func() any { if alTruthy(split) { return idx }; return curS }()
		nb1 := func() any { if alTruthy(split) { return alWrap((nb + 1)) }; return nb }()
		lk := func() any { if alTruthy(isLbl) { return xavLblKey(xavI1(ins)) }; return nil }()
		l2b1 := func() any { if alTruthy(isLbl) { return alPut(l2b, lk, nb1) }; return l2b }()
		ll1 := func() any { if alTruthy(isLbl) { return alPut(llbls, lk, true) }; return llbls }()
		return xavA64IndexLoop(alTail(insts), alWrap((idx + 1)), ns, nb1, xavA64TermOpP(op), blks1, l2b1, ll1)
	}
}

// Validate all instructions in `imap` linearly (opcode legality, operand bounds, `brk`, `--strict-unpriv`, `--allow-priv-isa`).
// local
func xavA64PrecheckLoopOpts(imap []any, i int64, n int64, prevTrapBl bool, fnName string, strictP bool, allowPriv bool) string {
	if (i >= n) {
		return ""
	} else {
		ins := alAt(imap, i)
		e := xavA64CheckInstOp(ins, fnName, i, prevTrapBl, strictP, allowPriv)
		if (!(alEqual(e, ""))) {
			return e
		} else {
			isTrapBl := alAnd(
				pairp(ins),
				func() any {
					return alAnd(alEq(alHead(ins), alSym("bl")), func() any { return xavA64TrapLblP(xavI1(ins)) })
				},
			)
			return xavA64PrecheckLoopOpts(imap, alWrap((i + 1)), n, isTrapBl, fnName, strictP, allowPriv)
		}
	}
}

// Validate all instructions in `imap` linearly with `--allow-priv-isa` disabled (interprocedural CFG builder entrypoint).
// local
func xavA64PrecheckLoop(imap []any, i int64, n int64, prevTrapBl bool, fnName string, strictP bool) string {
	return xavA64PrecheckLoopOpts(imap, i, n, prevTrapBl, fnName, strictP, nil)
}

// Clone an AArch64 34-slot abstract state vector for an edge refinement.
// local
func xavA64StClone(st []any) []any {
	return []any{
		alAt(st, 0),
		alAt(st, 1),
		alAt(st, 2),
		alAt(st, 3),
		alAt(st, 4),
		alAt(st, 5),
		alAt(st, 6),
		alAt(st, 7),
		alAt(st, 8),
		alAt(st, 9),
		alAt(st, 10),
		alAt(st, 11),
		alAt(st, 12),
		alAt(st, 13),
		alAt(st, 14),
		alAt(st, 15),
		alAt(st, 16),
		alAt(st, 17),
		alAt(st, 18),
		alAt(st, 19),
		alAt(st, 20),
		alAt(st, 21),
		alAt(st, 22),
		alAt(st, 23),
		alAt(st, 24),
		alAt(st, 25),
		alAt(st, 26),
		alAt(st, 27),
		alAt(st, 28),
		alAt(st, 29),
		alAt(st, 30),
		alAt(st, 31),
		alAt(st, 32),
		alAt(st, 33),
	}
}

// Apply `(r < u)` to `st`, also tightening `sr` to `u - c` when `imap[i0 - 2]` is `(add-i r sr c)` on non-wrapping `sr`.
// local
func xavA64StWithUbndAdd(st []any, imap []any, s int64, i0 int64, r int64, u int64) []any {
	st1 := xavA64StWithUbnd(st, r, u)
	if (i0 < alWrap((s + 2))) {
		return st1
	} else {
		p2 := alAt(imap, alWrap((i0 - 2)))
		if (alEq(alHead(p2), alSym("add-i")) &&
			alEqual(xavI1(p2), r) &&
			alTruthy(fixnump(xavI2(p2))) &&
			(xavI2(p2) >= 0) &&
			(xavI2(p2) < 30) &&
			(!(xavI2(p2) == r)) &&
			alTruthy(fixnump(xavI3(p2))) &&
			(xavI3(p2) >= 1) &&
			(xavI3(p2) < u) &&
			(!((alAt(st, 7) & xavBit(xavI2(p2))) == 0))) {
			return xavA64StWithUbnd(st1, xavI2(p2), alWrap((u - xavI3(p2))))
		} else {
			return st1
		}
	}
}

// Apply an unsigned upper-bound refinement `(r < u)` onto an AArch64 abstract state.
// local
func xavA64StWithUbnd(st []any, r int64, u int64) []any {
	nu, nm := xavA64UbndTighten(alAt(st, 6), alAt(st, 7), r, u)
	return alNarrow[[]any](alPut(alPut(xavA64StClone(st), 6, nu), 7, nm))
}

// `st` with the static-label taint (both `sa-m` halves) of `r` dropped: used only on edges that prove `r` equals a
// small constant (`cbz` taken, `cmp-i r k` + `eq` taken / `ne` fallthrough), never on range bounds, since a value in
// `[0, 4096)` may still carry bits of a label address (e.g. its low 12 bits).
// local
func xavA64StDropSa(st []any, r int64) []any {
	sa := alAt(st, 25)
	if ((!(sa == 0)) &&
		(r >= 0) &&
		(r < 30) &&
		(!((((sa & 1073741823) | alShr(sa, 30)) & xavBit(r)) == 0))) {
		k := (xavBit(r) ^ 1073741823)
		return alNarrow[[]any](alPut(xavA64StClone(st), 25, ((sa & k) | alWrap(alShl((alShr(sa, 30) & k), 30)))))
	} else {
		return st
	}
}

// Set bit `bit` on slot `slot` of an AArch64 abstract state (for `hp-cand`, `clo-m`, `flags` edge refinements).
// local
func xavA64StSetBit(st []any, slot int64, bit int64) []any {
	nv := xavA64StClone(st)
	return alNarrow[[]any](alPut(nv, slot, (alAt(st, slot) | bit)))
}

// Promote `r` to verified catch-record `crec-m` (clearing `unk-m` and `ccand-m` bits) on a proven `< x28+63392` edge.
// local
func xavA64StPromoteCrec(st []any, r int64) []any {
	b := xavBit(r)
	clr := (b ^ 2147483647)
	nv := xavA64StClone(st)
	return alNarrow[[]any](alPut(alPut(alPut(nv, 16, (alAt(st, 16) & clr)), 18, (alAt(st, 18) & clr)), 19, (alAt(st, 19) | b)))
}

// Record a proven nursery limit check (`r <= x26`): set `hp-cand` bit and lift `hp-rem` if `hp-pre[r] > 0`.
// local
func xavA64StProveHp(st []any, r int64) []any {
	nv := xavA64StSetBit(st, 9, xavBit(r))
	d := alMapGetOr(alAt(st, 8), r, 0)
	if (d > alAt(st, 10)) {
		return alNarrow[[]any](alPut(nv, 10, d))
	} else {
		return nv
	}
}

// Compute taken and fallthrough refined states for a conditional branch ending block `[s, e)`.
// local
func xavA64RefineBranch(imap []any, s int64, e int64, st []any) ([]any, []any) {
	i0 := alWrap((e - 1))
	ins0 := alAt(imap, i0)
	op0 := alHead(ins0)
	if alEq(op0, alSym("cbz")) {
		r := xavI1(ins0)
		stT0 := xavA64StDropSa(xavA64StWithUbnd(st, r, 1), r)
		stT := func() any { if ((r < 31) && (!((alAt(st, 27) & xavBit(r)) == 0))) { return alPut(stT0, 20, (alAt(stT0, 20) | 8)) }; return stT0 }()
		isCatch := ((r == 9) && (!((alAt(st, 17) & xavBit(9)) == 0)))
		stF0 := func() any { if alTruthy(isCatch) { return xavA64StSetBit(st, 20, 2) }; return st }()
		wr := func() any { if ((r == 0) && (i0 >= alWrap((s + 2))) && alEq(alHead(alAt(imap, alWrap((i0 - 1)))), alSym("bl"))) { return xavA64SaBlWrReg(xavI1(alAt(imap, alWrap((i0 - 1)))), imap, s, alWrap((i0 - 1))) }; return 31 }()
		stF1 := func() any { if (wr < 31) { return xavA64StDropSa(stF0, wr) }; return stF0 }()
		stF := func() any {
			if (alHas(alAt(st, 13), 5030) && alHas(alAt(st, 13), alWrap((5000 + r)))) {
				pv := alGet(alAt(st, 13), alWrap((5000 + r)))
				return xavA64StWithUbnd(stF1, (alShr(pv, 12) & 31), (pv & 4095))
			} else {
				return stF1
			}
		}()
		return stT, stF
	} else if alEq(op0, alSym("bcond")) {
		cc := xavI1(ins0)
		if (i0 < alWrap((s + 1))) {
			return st, st
		} else {
			ins1 := alAt(imap, alWrap((i0 - 1)))
			op1 := alHead(ins1)
			if (alEq(op1, alSym("cmp-i")) && (xavI1(ins1) < 31)) {
				r := xavI1(ins1)
				k := xavI2(ins1)
				cloSrc := func() any {
					if ((k == 4) && (i0 >= alWrap((s + 2)))) {
						ins2 := alAt(imap, alWrap((i0 - 2)))
						if (alEq(alHead(ins2), alSym("and-bm")) &&
							(xavI1(ins2) == r) &&
							(xavI2(ins2) < 31) &&
							(!(xavI2(ins2) == r)) &&
							(xavI3(ins2) == 0) &&
							(xavI4(ins2) == 2) &&
							alTruthy(xavA64EligRegP(xavI2(ins2), alAt(st, 22)))) {
							return xavI2(ins2)
						} else {
							return -1
						}
					} else {
						return -1
					}
				}()
				if ((alEqual(cc, "cs") || alEqual(cc, "hs") || alEqual(cc, "ae")) && (k >= 1)) {
					return st, xavA64StWithUbndAdd(st, imap, s, i0, r, k)
				} else if (alEqual(cc, "hi") || alEqual(cc, "a")) {
					return st, xavA64StWithUbndAdd(st, imap, s, i0, r, alWrap((k + 1)))
				} else if ((alEqual(cc, "cc") || alEqual(cc, "lo") || alEqual(cc, "b")) && (k >= 1)) {
					return xavA64StWithUbndAdd(st, imap, s, i0, r, k), st
				} else if (alEqual(cc, "ls") || alEqual(cc, "be")) {
					return xavA64StWithUbndAdd(st, imap, s, i0, r, alWrap((k + 1))), st
				} else if (alEqual(cc, "eq") || alEqual(cc, "e")) {
					stT1 := func() any {
						if ((k >= 0) && (k < 4096)) {
							return xavA64StDropSlotFromLd(
								xavA64StDropSa(xavA64StWithUbnd(st, r, alWrap((k + 1))), r),
								imap,
								alWrap((i0 - 2)),
								r,
								true,
							)
						} else {
							return xavA64StWithUbnd(st, r, alWrap((k + 1)))
						}
					}()
					return func() any { if (cloSrc >= 0) { return xavA64StSetBit(stT1, 11, xavBit(cloSrc)) }; return stT1 }(), st
				} else if alEqual(cc, "ne") {
					stF0 := func() any {
						if ((k >= 0) && (k < 4096)) {
							return xavA64StDropSlotFromLd(
								xavA64StDropSa(xavA64StWithUbnd(st, r, alWrap((k + 1))), r),
								imap,
								alWrap((i0 - 2)),
								r,
								true,
							)
						} else {
							return xavA64StWithUbnd(st, r, alWrap((k + 1)))
						}
					}()
					return st, func() any { if (cloSrc >= 0) { return xavA64StSetBit(stF0, 11, xavBit(cloSrc)) }; return stF0 }()
				} else {
					return st, st
				}
			} else if (alEq(op1, alSym("cmp-r")) &&
				(xavI2(ins1) == 26) &&
				(xavI1(ins1) < 31) &&
				alHas(alAt(st, 8), xavI1(ins1))) {
				r := xavI1(ins1)
				if (alEqual(cc, "hi") || alEqual(cc, "a")) {
					return st, xavA64StProveHp(st, r)
				} else if (alEqual(cc, "ls") || alEqual(cc, "be")) {
					return xavA64StProveHp(st, r), st
				} else {
					return st, st
				}
			} else if (alEq(op1, alSym("cmp-r")) &&
				(xavI1(ins1) < 31) &&
				(!((alAt(st, 18) & xavBit(xavI1(ins1))) == 0)) &&
				alHas(alAt(st, 14), xavI2(ins1)) &&
				(alGet(alAt(st, 14), xavI2(ins1)) == 63392)) {
				r := xavI1(ins1)
				if (alEqual(cc, "cs") || alEqual(cc, "hs") || alEqual(cc, "ae")) {
					return st, xavA64StPromoteCrec(st, r)
				} else if (alEqual(cc, "cc") || alEqual(cc, "lo") || alEqual(cc, "b")) {
					return xavA64StPromoteCrec(st, r), st
				} else {
					return st, st
				}
			} else if (alEq(op1, alSym("cmp-r")) &&
				(xavI1(ins1) < 31) &&
				(xavI2(ins1) < 31) &&
				alHas(alAt(st, 13), xavI2(ins1))) {
				r := xavI1(ins1)
				k := alGet(alAt(st, 13), xavI2(ins1))
				if ((k <= 0) || (k > 1073741824)) {
					return st, st
				} else if (alEqual(cc, "hi") || alEqual(cc, "a")) {
					return st, xavA64StWithUbnd(st, r, alWrap((k + 1)))
				} else if (alEqual(cc, "ls") || alEqual(cc, "be")) {
					return xavA64StWithUbnd(st, r, alWrap((k + 1))), st
				} else if (alEqual(cc, "cs") || alEqual(cc, "hs") || alEqual(cc, "ae")) {
					return st, xavA64StWithUbnd(st, r, k)
				} else if (alEqual(cc, "cc") || alEqual(cc, "lo") || alEqual(cc, "b")) {
					return xavA64StWithUbnd(st, r, k), st
				} else {
					return st, st
				}
			} else {
				return st, st
			}
		}
	} else {
		return st, st
	}
}

// Match a jump-table dispatch ending at `(br dst)` (`adr-lbl base xjtbl_*` -> `ldr-rx dst base idx 1` -> `br dst`),
// returning `(values t jtbl-lbl idx-reg)` or `(values nil nil -1)`.
// local
func xavA64MatchJtblBr(imap []any, s int64, i0 int64, dst int64) (bool, string, int64) {
	if (i0 < alWrap((s + 2))) {
		return nil, "", -1
	} else {
		ld := alAt(imap, alWrap((i0 - 1)))
		ad := alAt(imap, alWrap((i0 - 2)))
		if (alEq(alHead(ld), alSym("ldr-rx")) &&
			(xavI1(ld) == dst) &&
			(xavI4(ld) == 1) &&
			(xavI3(ld) < 31) &&
			(!(xavI2(ld) == xavI3(ld))) &&
			alEq(alHead(ad), alSym("adr-lbl")) &&
			(xavI1(ad) == xavI2(ld)) &&
			stringp(xavI2(ad)) &&
			alTruthy(xavStrStartsWithP(xavI2(ad), "xjtbl_"))) {
			return true, xavI2(ad), xavI3(ld)
		} else {
			return nil, "", -1
		}
	}
}

// Resolve every slot target in a jump-table manifest to its local block index, rejecting any non-local/undefined slot.
// local
func xavA64JtblTargets(slots []any, l2b XaiStrIntMap, st []any, tlbl string, fnName string, idx int64, acc []any) (bool, []any, string) {
	if (slots == nil) {
		return true, acc, ""
	} else {
		t0 := alHead(slots)
		tk := xavLblKey(t0)
		if (!(alHas(l2b, tk))) {
			return nil, nil, alCat(fnName, "@", alStr(idx), ": jump-table ", tlbl, " target ", alStr(t0), " is not a local label")
		} else {
			return xavA64JtblTargets(
				alTail(slots),
				l2b,
				st,
				tlbl,
				fnName,
				idx,
				alCons(alCons(alGet(l2b, tk), st), acc),
			)
		}
	}
}

// True when `[k, k + 6)` inside `[s, lim)` is the exact compiler catch-enter sequence installing record R with handler
// L: `(stp-off P 29 R 0) (mov-rr T 31) (str-x T R 16) (adr-lbl T L) (str-x T R 24) (str-x R 28 208)`, so the record
// holds the current x29 and sp and the unwinder lands at a block verified with exactly that frame.
// local
func xavA64CatchEnterAtP(imap []any, s int64, lim int64, k int64) bool {
	return ((k >= s) &&
		(alWrap((k + 5)) < lim) &&
		alTruthy(func() any {
			i0 := alAt(imap, k)
			i1 := alAt(imap, alWrap((k + 1)))
			i3 := alAt(imap, alWrap((k + 3)))
			return alAnd(
				alEq(alHead(i0), alSym("stp-off")),
				func() any {
					return alAnd(
						(xavI2(i0) == 29),
						func() any {
							return alAnd(
								(xavI4(i0) == 0),
								func() any {
									return alAnd(
										(xavI3(i0) < 31),
										func() any {
											return alAnd(
												alEq(alHead(i1), alSym("mov-rr")),
												func() any {
													return alAnd(
														(xavI2(i1) == 31),
														func() any {
															return alAnd(
																(xavI1(i1) < 31),
																func() any {
																	return alAnd(
																		(!(xavI1(i1) == xavI3(i0))),
																		func() any {
																			return func() any {
																				r := xavI3(i0)
																				tt := xavI1(i1)
																				return alAnd(
																					alEqual(alAt(imap, alWrap((k + 2))), []any{alSym("str-x"), tt, r, 16}),
																					func() any {
																						return alAnd(
																							alEq(alHead(i3), alSym("adr-lbl")),
																							func() any {
																								return alAnd(
																									(nth(1, i3) == tt),
																									func() any {
																										return alAnd(
																											xavA64LocalLblP(nth(2, i3)),
																											func() any {
																												return (alEqual(alAt(imap, alWrap((k + 4))), []any{alSym("str-x"), tt, r, 24}) &&
																													alEqual(alAt(imap, alWrap((k + 5))), []any{alSym("str-x"), r, 28, 208}))
																											},
																										)
																									},
																								)
																							},
																						)
																					},
																				)
																			}()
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
								},
							)
						},
					)
				},
			)
		}()))
}

// True when `[k, k + 5)` inside `[s, lim)` is the 5-instruction paired catch-enter sequence:
// `(stp-off P 29 R 0) (mov-rr T1 31) (adr-lbl T2 L) (stp-off T1 T2 R 2) (str-x R 28 208)`.
// local
func xavA64CatchEnter5AtP(imap []any, s int64, lim int64, k int64) bool {
	return ((k >= s) &&
		(alWrap((k + 4)) < lim) &&
		alTruthy(func() any {
			i0 := alAt(imap, k)
			i1 := alAt(imap, alWrap((k + 1)))
			i2 := alAt(imap, alWrap((k + 2)))
			return alAnd(
				alEq(alHead(i0), alSym("stp-off")),
				func() any {
					return alAnd(
						(xavI2(i0) == 29),
						func() any {
							return alAnd(
								(xavI4(i0) == 0),
								func() any {
									return alAnd(
										(xavI3(i0) < 31),
										func() any {
											return alAnd(
												alEq(alHead(i1), alSym("mov-rr")),
												func() any {
													return alAnd(
														(xavI2(i1) == 31),
														func() any {
															return alAnd(
																(xavI1(i1) < 31),
																func() any {
																	return alAnd(
																		(!(xavI1(i1) == xavI3(i0))),
																		func() any {
																			return alAnd(
																				alEq(alHead(i2), alSym("adr-lbl")),
																				func() any {
																					return alAnd(
																						(xavI1(i2) < 31),
																						func() any {
																							return alAnd(
																								(!(xavI1(i2) == xavI3(i0))),
																								func() any {
																									return alAnd(
																										(!(xavI1(i2) == xavI1(i1))),
																										func() any {
																											return alAnd(
																												xavA64LocalLblP(nth(2, i2)),
																												func() any {
																													return func() any {
																														r := xavI3(i0)
																														t1 := xavI1(i1)
																														t2 := xavI1(i2)
																														return (alEqual(alAt(imap, alWrap((k + 3))), []any{alSym("stp-off"), t1, t2, r, 2}) &&
																															alEqual(alAt(imap, alWrap((k + 4))), []any{alSym("str-x"), r, 28, 208}))
																													}()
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
								},
							)
						},
					)
				},
			)
		}()))
}

// Return the start of the 6- or 5-instruction catch-enter sequence that store instruction `i` belongs to, or -1.
// local
func xavA64CatchEnterK(imap []any, s int64, lim int64, i int64) int64 {
	op := alHead(alAt(imap, i))
	if (!(alEq(op, alSym("str-x")) || alEq(op, alSym("stp-off")))) {
		return -1
	} else if alTruthy(xavA64CatchEnterAtP(imap, s, lim, i)) {
		return i
	} else if alTruthy(xavA64CatchEnterAtP(imap, s, lim, alWrap((i - 2)))) {
		return alWrap((i - 2))
	} else if alTruthy(xavA64CatchEnterAtP(imap, s, lim, alWrap((i - 4)))) {
		return alWrap((i - 4))
	} else if alTruthy(xavA64CatchEnterAtP(imap, s, lim, alWrap((i - 5)))) {
		return alWrap((i - 5))
	} else if alTruthy(xavA64CatchEnter5AtP(imap, s, lim, i)) {
		return i
	} else if alTruthy(xavA64CatchEnter5AtP(imap, s, lim, alWrap((i - 3)))) {
		return alWrap((i - 3))
	} else if alTruthy(xavA64CatchEnter5AtP(imap, s, lim, alWrap((i - 4)))) {
		return alWrap((i - 4))
	} else {
		return -1
	}
}

// True when store `i` is the compiler's catch-record pop `(ldr-x R 28 208) (ldr-x R R 0) (str-x R 28 208)`: it
// reinstalls the link word of the current catch top.
// local
func xavA64CatchPopAtP(imap []any, s int64, i int64) bool {
	ins := alAt(imap, i)
	return ((i >= alWrap((s + 2))) &&
		alEq(alHead(ins), alSym("str-x")) &&
		(xavI2(ins) == 28) &&
		(xavI3(ins) == 208) &&
		alTruthy(func() any {
			r := xavI1(ins)
			return ((r < 28) &&
				alEqual(alAt(imap, alWrap((i - 1))), []any{alSym("ldr-x"), r, r, 0}) &&
				alEqual(alAt(imap, alWrap((i - 2))), []any{alSym("ldr-x"), r, 28, 208}))
		}()))
}

// Build the CFG edge from a potential throw point in state `st` (a call, or with `trap-p` a trap branch) to the
// innermost own catch handler of stack `h`: the unwinder pops the record and lands with the record's sp and x29, every
// callee-saved register dirty (skipped frames never restore them). It restores nothing else: x0 is the delivered value
// (on a trap edge this function's own x0), every x1..x25 is an unknown-offset pointer (the lanes x1..x7 dead until a
// verified multi-value receive revives them, x9/x10 the popped record and its prev link, x19..x25 and the caller-saved
// scratch what the thrower or the unwinder left; xav-a64-hdl-unk-m, xav-a64-hdl-hdlv), and pre-throw pointers and
// static addresses (FP/SIMD ones too) stay tainted (xav-a64-hdl-sa-m), like the stack words below the record's sp
// (released by xav-a64-del-below). Fails on an unknown stack, a dead frame or an sp above the record's.
// local
func xavA64UnwindEdges(st []any, h any, fnName string, idx int64, trapP bool) (bool, []any, string) {
	if alEq(h, alSym("unk")) {
		return nil, nil, alCat(fnName, "@", alStr(idx), ": potential throw with an unknown catch handler stack")
	} else if (!alTruthy(xavA64HstkLiveP(h))) {
		return true, nil, ""
	} else {
		e := alHead(alTail(h))
		hsp := nth(1, e)
		hfp := nth(2, e)
		if (!(alTruthy(alAt(st, 1)) && alTruthy(alAt(st, 2)) && (alAt(st, 3) == hfp) && (alAt(st, 0) <= hsp))) {
			return nil, nil, alCat(fnName, "@", alStr(idx), ": potential throw outside the frame of its installed catch record")
		} else {
			return true, []any{
				alCons(alHead(e), xavA64MkSt(
					hsp,
					true,
					true,
					hfp,
					32767,
					xavA64InvalCsSlots(mapKeys(alAt(st, 5)), alAt(st, 5), -1099511627776, hsp, -1, -1),
					map[any]any{},
					0,
					map[any]any{},
					0,
					0,
					0,
					0,
					map[any]any{},
					alPut(map[any]any{}, 28, 0),
					map[any]any{},
					xavA64HdlUnkM(st, trapP),
					0,
					0,
					0,
					31744,
					0,
					xavA64HdlEligM(st, trapP),
					func() any { if (alLen(alAt(st, 23)) == 0) { return alAt(st, 23) }; return xavA64DelBelow(alAt(st, 23), hsp) }(),
					alAt(st, 24),
					xavA64HdlSaM(st, trapP),
					alCons(alSym("h"), alTail(alTail(h))),
					0,
					alAt(st, 28),
					0,
					0,
					xavA64HdlHdlv(st),
					xavUsDropBelow(alAt(st, 32), hsp),
					(alAt(st, 33) & func() any { if alTruthy(trapP) { return 2415918849 }; return 2415918848 }()),
				)),
			}, ""
		}
	}
}

// Advance the catch-handler stack across instruction `i` (pre-state `st`, post-state `nst`): the catch-enter install
// pushes `(handler-block sp fp)`, the compiler pop idiom pops, any other catch-top store makes an installed stack
// unknown, and a call (a potential throw) yields an unwind edge to the innermost own handler (a trap edge for a direct
// call of rt_unwind_return, which delivers this function's own x0).
// local
func xavA64CatchStep(ins []any, st []any, nst []any, imap []any, s int64, lim int64, k int64, i int64, l2b XaiStrIntMap, fnName string) (bool, []any, string, []any) {
	op := alHead(ins)
	h := alAt(st, 26)
	if (alEq(op, alSym("bl")) || alEq(op, alSym("blr"))) {
		ok, edges, err := xavA64UnwindEdges(
	st,
	h,
	fnName,
	i,
	(alEq(op, alSym("bl")) && alEqual(xavI1(ins), "rt_unwind_return")),
)
		return ok, nst, err, edges
	} else if (!(alTruthy(xavA64TopStoreP(ins, st)))) {
		return true, nst, "", nil
	} else if ((k >= 0) &&
		(((i == alWrap((k + 5))) && alTruthy(xavA64CatchEnterAtP(imap, s, lim, k))) ||
			((i == alWrap((k + 4))) && alTruthy(xavA64CatchEnter5AtP(imap, s, lim, k))))) {
		lk := xavLblKey(nth(2, alAt(imap, alWrap((i - 2)))))
		r := xavI1(ins)
		if (!(alHas(l2b, lk))) {
			return nil, nst, alCat(fnName, "@", alStr(i), ": catch handler label is not a local block"), nil
		} else if (!(alTruthy(alAt(st, 1)))) {
			return nil, nst, alCat(fnName, "@", alStr(i), ": catch record installed outside an active x29 frame"), nil
		} else if (((alAt(st, 19) & xavBit(r)) == 0) && ((alAt(st, 20) & 8) == 0)) {
			return nil, nst, alCat(fnName, "@", alStr(i), ": TC initial catch frame installed while the catch top may be non-null"), nil
		} else if alEq(h, alSym("unk")) {
			return true, xavA64TopStoreClear(nst), "", nil
		} else {
			return true, alPut(xavA64TopStoreClear(nst), 26, alCons(alSym("h"), alCons([]any{alGet(l2b, lk), alAt(st, 0), alAt(st, 3)}, func() any { if pairp(h) { return alTail(h) }; return nil }()))), "", nil
		}
	} else if alTruthy(xavA64CatchPopAtP(imap, s, i)) {
		n2 := xavA64TopStoreClear(nst)
		return true, func() any { if alTruthy(xavA64HstkLiveP(h)) { return alPut(n2, 26, func() any { if alEq(h, alSym("unk")) { return h }; return alCons(alSym("h"), alTail(alTail(h))) }()) }; return n2 }(), "", nil
	} else if (h == nil) {
		return true, xavA64TopStoreClear(nst), "", nil
	} else {
		return true, alPut(xavA64TopStoreClear(nst), 26, alSym("unk")), "", nil
	}
}

// State after any store to the catch top: every record built so far (`crec-m`) or about to be (`ccand-m`) may now alias
// a live record and keeps only its unknown-pointer taint, and `ftop-m` plus the proven-null top flag 8 are void, so a
// new record must be rebuilt from a fresh catch-top load (it then lies strictly above every live record).
// local
func xavA64TopStoreClear(nst []any) []any {
	n2 := xavA64StClone(nst)
	return alNarrow[[]any](alPut(alPut(alPut(alPut(alPut(n2, 16, (alAt(nst, 16) | (alAt(nst, 18) | alAt(nst, 19)))), 18, 0), 19, 0), 27, 0), 20, (alAt(nst, 20) & (8 ^ 67108863))))
}

// True when `ins` stores to the catch top word [x28 + 208] (directly or through an exact TC pointer).
// local
func xavA64TopStoreP(ins []any, st []any) bool {
	op := alHead(ins)
	if (alEq(op, alSym("str-x")) ||
		alEq(op, alSym("stur-x")) ||
		alEq(op, alSym("stp-off")) ||
		alEq(op, alSym("stp-pre")) ||
		alEq(op, alSym("str-w")) ||
		alEq(op, alSym("stur-w")) ||
		alEq(op, alSym("str-h")) ||
		alEq(op, alSym("stur-h")) ||
		alEq(op, alSym("str-b")) ||
		alEq(op, alSym("stur-b")) ||
		alEq(op, alSym("str-d")) ||
		alEq(op, alSym("stur-d")) ||
		alEq(op, alSym("str-s")) ||
		alEq(op, alSym("stur-s")) ||
		alEq(op, alSym("str-q")) ||
		alEq(op, alSym("stur-q")) ||
		alEq(op, alSym("stp-d-off")) ||
		alEq(op, alSym("stp-q-off"))) {
		isSt, base, lo, hi := xavA64StoreSpan(ins)
		return (alTruthy(isSt) &&
			alTruthy(func() any {
				isTc, toff := xavA64TcBaseOff(base, alAt(st, 14))
				return alAnd(isTc, func() any { return ((alWrap((toff + lo)) < 216) && (alWrap((toff + hi)) > 208)) })
			}()))
	} else {
		panic("non-exhaustive")
	}
}

// Return the unwind edges of a block terminator that is a potential throw (a direct or conditional branch to a
// noreturn trap / unwind label), taken from the pre-terminator state `st`.
// local
func xavA64TermThrowEdges(ins0 []any, st []any, fnName string, idx int64) (bool, []any, string) {
	op0 := alHead(ins0)
	tgt := func() any {
		__xar_case_k := op0
		switch __xar_case_k {
		case alSym("b"):
			return xavI1(ins0)
		case alSym("bcond"), alSym("cbz"), alSym("cbnz"):
			return xavI2(ins0)
		case alSym("tbz"), alSym("tbnz"):
			return xavI3(ins0)
		default:
			return nil
		}
	}()
	if (stringp(tgt) && alTruthy(xavA64TrapLblP(tgt))) {
		return xavA64TrapUnwindEdges(st, tgt, fnName, idx)
	} else {
		return true, nil, ""
	}
}

// Step all non-terminator instructions in block `[s, lim)`, returning `(values ok st err extra-edges dead)` where the
// extra edges lead from potential throw points to the function's own catch handlers and `dead` marks a block cut short
// by a call to a noreturn trap / unwind label (xav-a64-trap-lbl-p), whose fallthrough never executes.
// local
func xavA64StepBlkBody(imap []any, s int64, i int64, lim int64, st []any, fnEntries XaiStrSet, localLbls XaiStrSet, l2b XaiStrIntMap, strictP bool, fnName string, acc []any, t2InB int64, ctx []any) (bool, []any, string, []any, bool) {
	if (i >= lim) {
		return true, st, "", acc, nil
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if (alTruthy(func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case alSym("lbl"), alSym("nop"), alSym("align32"), alSym("cmp-i"), alSym("cmp-r"), alSym("cmp-r-lsl"), alSym("tst-bm"), alSym("tst-r"), alSym("ccmp-i"), alSym("cmp-sp"), alSym("fcmp-d"), alSym("fcmp-s"), alSym("cmn-i"), alSym("cmn-r"):
					return true
				default:
					return nil
				}
			}()) &&
			((alAt(st, 20) & 65537) == 0) &&
			(alAt(st, 31) == 0) &&
			((!(alTruthy(alAt(ctx, 8)))) || ((alShr(alAt(st, 20), 10) & 31) >= 30))) {
			return xavA64StepBlkBody(
				imap,
				s,
				alWrap((i + 1)),
				lim,
				st,
				fnEntries,
				localLbls,
				l2b,
				strictP,
				fnName,
				acc,
				t2InB,
				ctx,
			)
		} else {
			nextBrk := (alEq(op, alSym("bl")) &&
				(alWrap((i + 1)) < alLen(imap)) &&
				alEqual(alAt(imap, alWrap((i + 1))), []any{alSym("brk"), 0}))
			k := func() any { if (alEq(op, alSym("str-x")) || alEq(op, alSym("stp-off"))) { return xavA64CatchEnterK(imap, s, lim, i) }; return -1 }()
			ok, nst, err := xavA64StepInst(ins, st, fnEntries, localLbls, strictP, fnName, i, nextBrk, (k >= 0), t2InB, ctx)
			fe := func() any { if (alTruthy(ok) && (alEq(op, alSym("str-x")) || alEq(op, alSym("stur-x")))) { return xavA64FuelTickErr(imap, s, i, st, fnName) }; return "" }()
			if ((!alTruthy(ok)) || (!(alEqual(fe, "")))) {
				return nil, st, func() any { if (!alTruthy(ok)) { return err }; return fe }(), acc, nil
			} else if (!(alTruthy(func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case alSym("bl"), alSym("blr"), alSym("str-x"), alSym("stur-x"), alSym("stp-off"), alSym("stp-pre"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"), alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"), alSym("stp-d-off"), alSym("stp-q-off"):
					return true
				default:
					return nil
				}
			}()))) {
				return xavA64StepBlkBody(
					imap,
					s,
					alWrap((i + 1)),
					lim,
					nst,
					fnEntries,
					localLbls,
					l2b,
					strictP,
					fnName,
					acc,
					t2InB,
					ctx,
				)
			} else {
				okc, nst2, errc, edges := xavA64CatchStep(ins, st, nst, imap, s, lim, k, i, l2b, fnName)
				acc1 := func() any { if (edges == nil) { return acc }; return append(edges, acc) }()
				if (!alTruthy(okc)) {
					return nil, st, errc, acc, nil
				} else if (alEq(op, alSym("bl")) && alTruthy(xavA64TrapLblP(xavI1(ins)))) {
					return true, nst2, "", acc1, true
				} else {
					return xavA64StepBlkBody(
						imap,
						s,
						alWrap((i + 1)),
						lim,
						nst2,
						fnEntries,
						localLbls,
						l2b,
						strictP,
						fnName,
						acc1,
						t2InB,
						ctx,
					)
				}
			}
		}
	}
}

// Validate a block terminator and return its outgoing `(dst-blk . dst-st)` edge list.
// local
func xavA64StepTerm(imap []any, b int64, nb int64, s int64, e int64, st []any, l2b XaiStrIntMap, jtblM map[string][]any, fnEntries XaiStrSet, strictP bool, fnName string, ctx []any) (bool, []any, string) {
	i0 := alWrap((e - 1))
	ins0 := alAt(imap, i0)
	op0 := alHead(ins0)
	__xar_case_k := op0
	switch __xar_case_k {
	case alSym("ret"):
		ee := xavA64CheckExit(st, fnName, i0, "ret", alAt(ctx, 6))
		if alEqual(ee, "") {
			return true, nil, ""
		} else {
			return nil, nil, ee
		}
	case alSym("brk"):
		return true, nil, ""
	case alSym("b"):
		tgt := xavI1(ins0)
		tk := xavLblKey(tgt)
		if alHas(l2b, tk) {
			return true, []any{alCons(alGet(l2b, tk), st)}, ""
		} else if alTruthy(xavA64LocalLblP(tgt)) {
			return nil, nil, alCat(fnName, "@", alStr(i0), ": branch to undefined local label: ", alStr(tgt))
		} else {
			pe := xavA64TargetPolicyErr(tgt, fnEntries, strictP, fnName, i0)
			ee := func() any { if alTruthy(xavA64TrapLblP(tgt)) { return "" }; return xavA64CheckExit(st, fnName, i0, alCat("tail branch to ", alStr(tgt)), alAt(ctx, 6)) }()
			se := xavA64SinkErr(tgt, st, fnEntries, ctx, fnName, i0)
			re := xavA64RmvTailErr(tgt, alAt(ctx, 1), alAt(ctx, 6), fnName, i0)
			if (!(alEqual(pe, ""))) {
				return nil, nil, pe
			} else if ((!(alEqual(ee, ""))) &&
				(!(alTruthy(xavStrStartsWithP(tgt, "rt_")))) &&
				(!(alTruthy(xavA64EnvFnP(tgt, fnEntries))))) {
				return nil, nil, ee
			} else if (!(alEqual(se, ""))) {
				return nil, nil, se
			} else if alTruthy(xavA64TrapLblP(tgt)) {
				return true, nil, ""
			} else if (!(alEqual(ee, ""))) {
				return nil, nil, ee
			} else if (!(alEqual(re, ""))) {
				return nil, nil, re
			} else {
				return true, nil, ""
			}
		}
	case alSym("bcond"), alSym("cbz"), alSym("cbnz"), alSym("tbz"), alSym("tbnz"):
		if (alWrap((b + 1)) >= nb) {
			return nil, nil, alCat(fnName, "@", alStr(i0), ": conditional branch falls off end of function")
		} else {
			tgt := func() any { if (alEq(op0, alSym("tbz")) || alEq(op0, alSym("tbnz"))) { return xavI3(ins0) }; return xavI2(ins0) }()
			tk := xavLblKey(tgt)
			stT, stF := xavA64RefineBranchMv(imap, s, e, st, alAt(ctx, 9))
			if alHas(l2b, tk) {
				ck := func() any {
					if (alEq(op0, alSym("bcond")) && (i0 >= alWrap((s + 1)))) {
						ins1 := alAt(imap, alWrap((i0 - 1)))
						cs := alAt(st, 13)
						if (alEq(alHead(ins1), alSym("cmp-r")) &&
							alHas(cs, xavI1(ins1)) &&
							alHas(cs, xavI2(ins1)) &&
							alTruthy(xavA64K48P(alGet(cs, xavI1(ins1)))) &&
							alTruthy(xavA64K48P(alGet(cs, xavI2(ins1))))) {
							eqp := (alGet(cs, xavI1(ins1)) == alGet(cs, xavI2(ins1)))
							cc := xavI1(ins0)
							if ((alEqual(cc, "eq") && alTruthy(eqp)) || (alEqual(cc, "ne") && (!alTruthy(eqp)))) {
								return 1
							} else if ((alEqual(cc, "eq") && (!alTruthy(eqp))) || (alEqual(cc, "ne") && alTruthy(eqp))) {
								return 2
							} else {
								return 0
							}
						} else {
							return 0
						}
					} else {
						return 0
					}
				}()
				if (ck == 1) {
					return true, []any{alCons(alGet(l2b, tk), stT)}, ""
				} else if (ck == 2) {
					return true, []any{alCons(alWrap((b + 1)), stF)}, ""
				} else {
					return true, []any{alCons(alGet(l2b, tk), stT), alCons(alWrap((b + 1)), stF)}, ""
				}
			} else if alTruthy(xavA64LocalLblP(tgt)) {
				return nil, nil, alCat(fnName, "@", alStr(i0), ": conditional branch to undefined local label: ", alStr(tgt))
			} else {
				pe := xavA64TargetPolicyErr(tgt, fnEntries, strictP, fnName, i0)
				ee := func() any { if alTruthy(xavA64TrapLblP(tgt)) { return "" }; return xavA64CheckExit(stT, fnName, i0, alCat("conditional tail branch to ", alStr(tgt)), alAt(ctx, 6)) }()
				se := xavA64SinkErr(tgt, stT, fnEntries, ctx, fnName, i0)
				re := xavA64RmvTailErr(tgt, alAt(ctx, 1), alAt(ctx, 6), fnName, i0)
				if (!(alEqual(pe, ""))) {
					return nil, nil, pe
				} else if ((!(alEqual(ee, ""))) &&
					(!(alTruthy(xavStrStartsWithP(tgt, "rt_")))) &&
					(!(alTruthy(xavA64EnvFnP(tgt, fnEntries))))) {
					return nil, nil, ee
				} else if (!(alEqual(se, ""))) {
					return nil, nil, se
				} else if alTruthy(xavA64TrapLblP(tgt)) {
					return true, []any{alCons(alWrap((b + 1)), stF)}, ""
				} else if (!(alEqual(ee, ""))) {
					return nil, nil, ee
				} else if (!(alEqual(re, ""))) {
					return nil, nil, re
				} else {
					return true, []any{alCons(alWrap((b + 1)), stF)}, ""
				}
			}
		}
	case alSym("br"):
		r := xavI1(ins0)
		isJt, tlbl, ireg := xavA64MatchJtblBr(imap, s, i0, r)
		if alTruthy(isJt) {
			slots := alMapGetOr(jtblM, tlbl, nil)
			if (!pairp(slots)) {
				return nil, nil, alCat(fnName, "@", alStr(i0), ": missing jump-table metadata for ", alStr(tlbl))
			} else {
				span := xavListLen(slots)
				ubnds := alAt(st, 6)
				um := alAt(st, 7)
				if ((um & xavBit(ireg)) == 0) {
					return nil, nil, alCat(fnName, "@", alStr(i0), ": jump-table ", alStr(tlbl), " index x", alStr(ireg), " not proven in [0, ", alStr(span), ")")
				} else if (alGet(ubnds, ireg) > span) {
					return nil, nil, alCat(fnName, "@", alStr(i0), ": jump-table ", alStr(tlbl), " index x", alStr(ireg), " bound ", alStr(alGet(ubnds, ireg)), " exceeds table span ", alStr(span))
				} else {
					return xavA64JtblTargets(slots, l2b, st, tlbl, fnName, i0, nil)
				}
			}
		} else if ((!((alAt(st, 12) & xavBit(r)) == 0)) && ((alAt(st, 11) & xavBit(9)) == 0)) {
			return nil, nil, alCat(fnName, "@", alStr(i0), ": closure tail br x", alStr(r), " without a guarded closure environment in x9")
		} else if ((!((alAt(st, 12) & xavBit(r)) == 0)) && (!(alTruthy(xavA64EnvWrP(st, r))))) {
			return nil, nil, alCat(fnName, "@", alStr(i0), ": closure tail br x", alStr(r), " with the code word of a guarded", " closure other than the closure environment x9 (mixed closure code word and environment)")
		} else if (!((alAt(st, 12) & xavBit(r)) == 0)) {
			ee := xavA64CheckExit(st, fnName, i0, "closure tail br", alAt(ctx, 6))
			re := xavA64RmvTailErr("closure", alAt(ctx, 1), alAt(ctx, 6), fnName, i0)
			bad0 := (255 & (xavA64AllPtrMask(st) | alAt(st, 33)))
			am := func() any { if ((!(bad0 == 0)) || (!(alAt(alAt(ctx, 9), 4) == 0))) { return xavEnvACloUse(imap, alWrap((i0 - 1)), 32, r, true) }; return 0 }()
			bad := (bad0 & am)
			ie := xavA64SaIndStoreErr(st, ctx, am, fnName, i0, "closure tail br")
			if (!(alEqual(ee, ""))) {
				return nil, nil, ee
			} else if (!(alEqual(re, ""))) {
				return nil, nil, re
			} else if (!(bad == 0)) {
				return nil, nil, alCat(fnName, "@", alStr(i0), ": frame/stack/TC pointer passed in x", alStr(xavFirstBitLoop(bad, 0)), " to closure tail br")
			} else if (!(alEqual(ie, ""))) {
				return nil, nil, ie
			} else {
				return true, nil, ""
			}
		} else {
			return nil, nil, alCat(fnName, "@", alStr(i0), ": unvalidated indirect branch br x", alStr(r))
		}
	default:
		if (alWrap((b + 1)) >= nb) {
			return nil, nil, alCat(fnName, "@", alStr(i0), ": control falls off end of function")
		} else {
			return true, []any{alCons(alWrap((b + 1)), st)}, ""
		}
	}
}

// Push outgoing CFG edges into the worklist, merging states at already-visited blocks.
// local
func xavA64PushEdges(edges []any, inMap map[int64][]any, wl []any, fnName string) (bool, map[int64][]any, []any, string) {
	if (edges == nil) {
		return true, inMap, wl, ""
	} else {
		ed := alHead(edges)
		dst := alHead(ed)
		nst := alTail(ed)
		if (!(alHas(inMap, dst))) {
			return xavA64PushEdges(alTail(edges), alPut(inMap, dst, nst), alCons(dst, wl), fnName)
		} else {
			old := inMap[dst]
			okm, mst, em := xavA64StMerge(old, nst, fnName, dst)
			if (!alTruthy(okm)) {
				return nil, inMap, nil, em
			} else if alTruthy(xavA64StEqP(old, mst)) {
				return xavA64PushEdges(alTail(edges), inMap, wl, fnName)
			} else {
				return xavA64PushEdges(alTail(edges), alPut(inMap, dst, mst), alCons(dst, wl), fnName)
			}
		}
	}
}

// The state of the first edge of `edges` that enters block 0 (the function entry) without the unmodified entry closure
// in x9 (EN, xav-a64-env-en-p), or nil.
// local
func xavA64EntryEdgesBad(edges []any) any {
	if (edges == nil) {
		return nil
	} else if ((alHead(alHead(edges)) == 0) && (!alTruthy(xavA64EnvEnP(alTail(alHead(edges)))))) {
		return alTail(alHead(edges))
	} else {
		return xavA64EntryEdgesBad(alTail(edges))
	}
}

// xav-a64-push-edges after the entry check of a function that reads x9 on entry (xav-a64-env-fn-p): a branch back to
// its entry block re-enters its body with that environment, so it must still carry its unmodified entry closure in
// x9 (instruction `i` names the branch in the diagnostic).
// local
func xavA64PushEdgesEnv(edges []any, inMap map[int64][]any, wl []any, fnName string, fnEntries XaiStrSet, i int64) (bool, map[int64][]any, []any, string) {
	bad := xavA64EntryEdgesBad(edges)
	if ((!(bad == nil)) && alTruthy(xavA64EnvFnP(fnName, fnEntries))) {
		return nil, inMap, nil, alCat(fnName, "@", alStr(i), ": branch back to the entry of a function that reads x9 as its closure", " environment with an x9 ", func() any { if alTruthy(xavA64EnvX9OkP(bad)) { return "other than its unmodified entry closure" }; return "that is not a guarded closure (or is a static closure record)" }())
	} else {
		return xavA64PushEdges(edges, inMap, wl, fnName)
	}
}

// Run worklist fixpoint dataflow verification over all reachable AArch64 basic blocks.
// local
func xavA64WlLoop(wl []any, inMap map[int64][]any, bmap []any, imap []any, l2b XaiStrIntMap, llbls XaiStrSet, jtblM map[string][]any, fnEntries XaiStrSet, strictP bool, fnName string, steps int64, maxSteps int64, t2InB int64, ctx []any) (bool, string) {
	if (wl == nil) {
		return true, "OK"
	} else if (steps > maxSteps) {
		return nil, alCat(fnName, ": AArch64 CFG dataflow exceeded step budget")
	} else {
		b := alHead(wl)
		nb := alLen(bmap)
		rng := alAt(bmap, b)
		s := alHead(rng)
		e := alTail(rng)
		st0 := inMap[b]
		tailN := xavA64CatchUnwindLen(imap, s, e)
		isCatchTail := (tailN > 0)
		lastOp := alHead(alAt(imap, alWrap((e - 1))))
		bodyEnd := func() any {
			if alTruthy(isCatchTail) {
				return alWrap((e - tailN))
			} else if alTruthy(xavA64TermOpP(lastOp)) {
				return alWrap((e - 1))
			} else {
				return e
			}
		}()
		okb, st1, eb, xedges, dead := xavA64StepBlkBody(
	imap,
	s,
	s,
	bodyEnd,
	st0,
	fnEntries,
	llbls,
	l2b,
	strictP,
	fnName,
	nil,
	t2InB,
	ctx,
)
		if (!alTruthy(okb)) {
			return nil, eb
		} else if alTruthy(dead) {
			okp, nim, nwl, ep := xavA64PushEdgesEnv(xedges, inMap, alTail(wl), fnName, fnEntries, alWrap((e - 1)))
			if (!alTruthy(okp)) {
				return nil, ep
			} else {
				return xavA64WlLoop(
					nwl,
					nim,
					bmap,
					imap,
					l2b,
					llbls,
					jtblM,
					fnEntries,
					strictP,
					fnName,
					alWrap((steps + 1)),
					maxSteps,
					t2InB,
					ctx,
				)
			}
		} else if alTruthy(isCatchTail) {
			ce := xavA64CatchTailErr(st1, imap, s, bodyEnd)
			if (!(alEqual(ce, ""))) {
				return nil, alCat(fnName, "@", alStr(alWrap((e - tailN))), ": ", ce)
			} else {
				okp, nim, nwl, ep := xavA64PushEdgesEnv(xedges, inMap, alTail(wl), fnName, fnEntries, alWrap((e - 1)))
				if (!alTruthy(okp)) {
					return nil, ep
				} else {
					return xavA64WlLoop(
						nwl,
						nim,
						bmap,
						imap,
						l2b,
						llbls,
						jtblM,
						fnEntries,
						strictP,
						fnName,
						alWrap((steps + 1)),
						maxSteps,
						t2InB,
						ctx,
					)
				}
			}
		} else {
			okt, edges, et := xavA64StepTerm(imap, b, nb, s, e, st1, l2b, jtblM, fnEntries, strictP, fnName, ctx)
			okw, wedges, ew := func() any { if alTruthy(okt) { return xavA64TermThrowEdges(alAt(imap, alWrap((e - 1))), st1, fnName, alWrap((e - 1))) }; return alValues(true, nil, "") }()
			if (!alTruthy(okt)) {
				return nil, et
			} else if (!alTruthy(okw)) {
				return nil, ew
			} else {
				okp, nim, nwl, ep := xavA64PushEdgesEnv(
	append(wedges, append(xedges, edges)),
	inMap,
	alTail(wl),
	fnName,
	fnEntries,
	alWrap((e - 1)),
)
				if (!alTruthy(okp)) {
					return nil, ep
				} else {
					return xavA64WlLoop(
						nwl,
						nim,
						bmap,
						imap,
						l2b,
						llbls,
						jtblM,
						fnEntries,
						strictP,
						fnName,
						alWrap((steps + 1)),
						maxSteps,
						t2InB,
						ctx,
					)
				}
			}
		}
	}
}

// Build a map `xjtbl-lbl -> ordered slot target list` from a function's 6th-element jump-table manifest.
// local
func xavA64BuildJtblMap(jtbls any, acc map[string][]any) map[string][]any {
	if (!pairp(jtbls)) {
		return acc
	} else {
		jt := alHead(jtbls)
		if (pairp(jt) && stringp(alHead(jt))) {
			return xavA64BuildJtblMap(alTail(jtbls), alPut(acc, alHead(jt), alTail(jt)))
		} else {
			return xavA64BuildJtblMap(alTail(jtbls), acc)
		}
	}
}

// Collect all declared function entry labels from an AArch64 MIR function list.
// local
func xavA64CollectEntries(fents any, m XaiStrSet) XaiStrSet {
	if (!pairp(fents)) {
		return m
	} else {
		fe := alHead(fents)
		if (pairp(fe) && stringp(alHead(fe))) {
			return xavA64CollectEntries(alTail(fents), alPut(m, alHead(fe), true))
		} else {
			return xavA64CollectEntries(alTail(fents), m)
		}
	}
}

// Check for malformed, forbidden-namespace (xav-a64-fn-lbl-ok-p), or duplicate function entry labels in an AArch64 MIR dump.
// local
func xavA64DupEntryErr(fents any, seen XaiStrSet, sModeP bool) *string {
	if (!pairp(fents)) {
		return nil
	} else {
		fe := alHead(fents)
		if (!(pairp(fe) && stringp(alHead(fe)))) {
			return "malformed AArch64 MIR function entry"
		} else if (!(alTruthy(xavA64FnLblOkP(alHead(fe), sModeP)))) {
			return alCat("forbidden AArch64 MIR function label outside the user code namespaces: ", alHead(fe))
		} else if alHas(seen, alHead(fe)) {
			return alCat("duplicate AArch64 MIR function label: ", alHead(fe))
		} else {
			return xavA64DupEntryErr(alTail(fents), alPut(seen, alHead(fe), true), sModeP)
		}
	}
}

// Verify one AArch64 MIR function entry `(fn-lbl n-gc tot-bytes noguard insts [jtbls])`.
func xavA64VerifyFn(fent []any, fnEntries XaiStrSet, strictP bool) (bool, string, int64) {
	return xavA64VerifyFnCfg(
		fent,
		fnEntries,
		strictP,
		nil,
		nil,
		[]any{
			nil,
			map[any]any{},
			nil,
			nil,
			[]any{map[any]any{}, map[any]any{}, map[any]any{}},
			map[any]any{},
			1,
			nil,
			true,
			[]any{
				map[any]any{},
				0,
				map[any]any{},
				map[any]any{},
				0,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				nil,
			},
			map[any]any{},
		},
	)
}

// xav-a64-verify-fn with the function's liveness CFG `cfg` (xav-a64-x9-cfg, nil when absent): a CFG that exists already
// passed the operand pre-check over the same instruction vector, so its vector, blocks and label maps are reused.
// A verified body is then handed to the W13 cold-safepoint and Tier-2 shards with the dump's AIR-L module `lmod`.
// local
func xavA64VerifyFnCfg(fent []any, fnEntries XaiStrSet, strictP bool, cfg any, lmod any, ctx []any) (bool, string, int64) {
	flen := xavListLen(fent)
	if (!(((flen == 5) || (flen == 6) || ((flen == 7) && alTruthy(xavMirEvElemP(nth(6, fent))))) &&
		stringp(nth(0, fent)) &&
		alTruthy(fixnump(nth(1, fent))) &&
		alTruthy(fixnump(nth(2, fent))) &&
		pairp(nth(4, fent)))) {
		return nil, "malformed AArch64 MIR function entry shape", 0
	} else {
		fnName := nth(0, fent)
		insts := nth(4, fent)
		jtbls := func() any { if (flen >= 6) { return nth(5, fent) }; return nil }()
		n := xavListLen(insts)
		if (n <= 0) {
			return nil, alCat(fnName, ": empty or dotted AArch64 instruction list"), 0
		} else {
			imap := func() any { if pairp(cfg) { return nth(0, cfg) }; return alApply(vec, insts) }()
			i0 := alAt(imap, 0)
			hasAlign := (pairp(i0) && alEq(alHead(i0), alSym("align32")) && (n > 1))
			entryIns := func() any { if alTruthy(hasAlign) { return alAt(imap, 1) }; return i0 }()
			if (!(pairp(entryIns) && alEq(alHead(entryIns), alSym("lbl")) && alEqual(nth(1, entryIns), fnName))) {
				return nil, alCat(fnName, ": AArch64 function must start with (lbl \"", fnName, "\")"), 0
			} else {
				allowPriv := ((alLen(ctx) > 11) && (!(alAt(ctx, 11) == nil)))
				pe := func() any { if (pairp(cfg) && (!alTruthy(allowPriv))) { return "" }; return xavA64PrecheckLoopOpts(imap, 0, n, nil, fnName, strictP, allowPriv) }()
				if (!(alEqual(pe, ""))) {
					return nil, pe, 0
				} else {
					ix := func() any { if pairp(cfg) { return nil }; return xavA64IndexLoop(insts, 0, 0, 0, nil, nil, map[any]any{}, map[any]any{}) }()
					bmap := func() any { if pairp(cfg) { return nth(1, cfg) }; return alApply(vec, nth(0, ix)) }()
					l2b := func() any { if pairp(cfg) { return nth(3, cfg) }; return nth(1, ix) }()
					llbls := func() any { if pairp(cfg) { return nth(7, cfg) }; return nth(2, ix) }()
					nb := alLen(bmap)
					jtblM := xavA64BuildJtblMap(jtbls, map[any]any{})
					envP := xavA64EnvFnP(fnName, fnEntries)
					t2Pm := alAt(ctx, 5)
					ecd := (func() any { if alTruthy(envP) { return 523520 }; return 524032 }() | func() any { if ((!(t2Pm == nil)) && alHas(t2Pm, fnName)) { return (255 & (alGet(t2Pm, fnName) ^ 255)) }; return 0 }())
					est0 := func() any { if alTruthy(envP) { return xavA64StSetBit(xavA64StSetBit(xavA64EntrySt(), 11, xavBit(9)), 30, 288230376151711744) }; return xavA64EntrySt() }()
					inMap := alPut(map[any]any{}, 0, xavA64StSetBit(est0, 33, ecd))
					mvEn := func() any { if pairp(cfg) { return alHas(alAt(alAt(ctx, 4), 2), fnName) }; return xavA64FnReadsMvP(imap, 0, n) }()
					mvWr := func() any { if pairp(cfg) { return alHas(alAt(alAt(ctx, 4), 0), fnName) }; return true }()
					ok, msg := xavA64WlLoop(
	[]any{0},
	inMap,
	bmap,
	imap,
	l2b,
	llbls,
	jtblM,
	fnEntries,
	strictP,
	fnName,
	0,
	alWrap((256 + alWrap((nb * 32)))),
	xavT2FnInBytes(fent, lmod),
	[]any{
		alAt(ctx, 0),
		alAt(ctx, 1),
		alAt(ctx, 2),
		imap,
		alAt(ctx, 4),
		t2Pm,
		alMapGetOr(alAt(ctx, 1), fnName, 1),
		mvEn,
		mvWr,
		alAt(ctx, 9),
		alHas(alAt(ctx, 10), fnName),
		allowPriv,
	},
)
					ok1, msg1 := func() any { if alTruthy(ok) { return xavA64CspCheck(fent, imap, cfg, lmod) }; return alValues(ok, msg) }()
					return ok1, msg1, n
				}
			}
		}
	}
}

// Verify all AArch64 MIR functions in a dump sequentially, totaling verified instruction count; a root entrypoint
// that reads x9 on entry (`roots` value t, xav-a64-env-roots) or a function materializing a refused static closure
// record (`roots` value its diagnostic) is rejected once its body verifies. `cfgm` maps each function to its liveness
// CFG (xav-a64-env-cfgs) and `ctx` holds `(vec arg-masks raw-mv-map)`.
// local
func xavA64VerifyFnsLoop(fents any, fnEntries XaiStrSet, strictP bool, roots map[any]any, cfgm map[any]any, ctx []any, nf int64, ni int64, lmod any) (bool, string, int64, int64) {
	if (fents == nil) {
		return true, "OK", nf, ni
	} else {
		ok, msg, cnt := xavA64VerifyFnCfg(
	alHead(fents),
	fnEntries,
	strictP,
	func() any { if (pairp(alHead(fents)) && stringp(nth(0, alHead(fents)))) { return alMapGetOr(cfgm, nth(0, alHead(fents)), nil) }; return nil }(),
	lmod,
	ctx,
)
		if (!alTruthy(ok)) {
			return nil, msg, nf, ni
		} else if ((alLen(roots) > 0) && stringp(alMapGetOr(roots, nth(0, alHead(fents)), nil))) {
			return nil, alCat(nth(0, alHead(fents)), alGet(roots, nth(0, alHead(fents)))), nf, ni
		} else if ((alLen(roots) > 0) && alHas(roots, nth(0, alHead(fents)))) {
			fn := nth(0, alHead(fents))
			rv := alGet(roots, fn)
			return nil, func() any {
				if alTruthy(xavEnvExtEntryP(fn)) {
					return alCat(fn, ": externally callable entry reads x9 as its closure environment on entry;", " another unit can enter it without a verified environment")
				} else if alEq(rv, alSym("wp-top")) {
					return alCat(fn, ": top-level function reads x9 as its closure environment on entry;", " the host enters it through its static closure record")
				} else {
					return alCat(fn, ": root entrypoint reads x9 as its closure environment on entry, but no", " verified caller in this dump passes it one (no function that does not read x9 itself reaches it", " through direct transfers or entry addresses)")
				}
			}(), nf, ni
		} else {
			return xavA64VerifyFnsLoop(
				alTail(fents),
				fnEntries,
				strictP,
				roots,
				cfgm,
				ctx,
				alWrap((nf + 1)),
				alWrap((ni + cnt)),
				lmod,
			)
		}
	}
}

// Verify a `(xa-air-a64-mir-dump[-v2] <mode> <air-h> <air-l> <mir-fns>)` form (`-v2` entries carry their evidence).
func xavA64VerifyFormRt(form any, rtTbls []any) (bool, string, int64, int64, int64) {
	if (!(pairp(xavMirDumpRootOf(form, "a64")) &&
		alTruthy(xavMirDumpLenOkP(xavMirDumpRootOf(form, "a64"), form)) &&
		stringp(nth(1, form)))) {
		return nil, "malformed xa-air-a64-mir-dump root form", 0, 0, 0
	} else if ((nth(2, form) == nil) && (nth(3, form) == nil) && (nth(4, form) == nil)) {
		return nil, "empty xa-air-a64-mir-dump (no AIR or AArch64 MIR input)", 0, 0, 0
	} else if (alEqual(nth(1, xavMirDumpRootOf(form, "a64")), 1) && (!alTruthy(xavA64CspLegacyP(rtTbls)))) {
		return nil, "-v1 xa-air-a64-mir-dump root requires --legacy-dump (use the versioned -v2 dump)", 0, 0, 0
	} else if (!(xavMirDumpFormEvErr(form, "a64") == nil)) {
		return nil, alCat("[", nth(1, form), " A64-MIR] ", alStr(xavMirDumpFormEvErr(form, "a64"))), 0, 0, 0
	} else {
		mode := nth(1, form)
		hmod := nth(2, form)
		lmod := nth(3, form)
		mirFns := nth(4, form)
		strictP := xavRtStrictUnprivP(rtTbls)
		allowPriv := xavRtAllowPrivIsaP(rtTbls)
		okH, msgH, nfH := func() any { if (hmod == nil) { return alValues(true, "OK", 0) }; return xavAirVerifyModOpts(hmod, (mirFns == nil)) }()
		if (okH == nil) {
			return nil, alCat("[", mode, " AIR-H] ", msgH), 0, 0, 0
		} else {
			okL, msgL, nfL := func() any { if (lmod == nil) { return alValues(true, "OK", 0) }; return xavAirVerifyModOpts(lmod, (mirFns == nil)) }()
			if (okL == nil) {
				return nil, alCat("[", mode, " AIR-L] ", msgL), nfH, 0, 0
			} else if ((!(mirFns == nil)) && (xavListLen(mirFns) < 0)) {
				return nil, alCat("[", mode, " A64-MIR] malformed mir-fns list"), alWrap((nfH + nfL)), 0, 0
			} else if (mirFns == nil) {
				return true, "OK", alWrap((nfH + nfL)), 0, 0
			} else {
				dup := alOr(
					xavA64DupEntryErr(mirFns, map[any]any{}, alEqual(mode, "a64-alien-s")),
					func() any {
						return func() any { if ((!alTruthy(strictP)) && ((!(hmod == nil)) || (!(lmod == nil)))) { return xavA64CheckUnprivD4aFns(mirFns) }; return nil }()
					},
				)
				if (!(dup == nil)) {
					return nil, alCat("[", mode, " A64-MIR] ", dup), alWrap((nfH + nfL)), 0, 0
				} else {
					cfgs, env1, added := xavA64EnvCfgs(
	mirFns,
	xavA64CollectEntries(mirFns, map[any]any{}),
	alAnd(strictP, func() any { return (!alTruthy(allowPriv)) }),
)
					entries := func() any { if (alLen(added) == 0) { return env1 }; return xavA64EnvFixRounds(cfgs, env1, added, 63) }()
					roots, am := xavA64AllocRootsAm(
	cfgs,
	entries,
	xavA64EnvExtents(cfgs, entries, map[any]any{}),
	strictP,
	xavA64EnvRoots(cfgs, entries, strictP),
)
					cfgm := xavListFold(
						func(acc map[any]any, c any) map[any]any {
							if pairp(alTail(c)) {
								return alNarrow[map[any]any](alPut(acc, alHead(c), alTail(c)))
							} else {
								return acc
							}
						},
						map[any]any{},
						cfgs,
					)
					am1 := func() any {
						if ((am == nil) &&
							alTruthy(xavListFold(
								func(acc bool, c any) bool {
									return (alTruthy(acc) || (pairp(alTail(c)) && alTruthy(xavA64AnyInSetP(nth(6, alTail(c)), cfgm))))
								},
								nil,
								cfgs,
							))) {
							return xavA64ArgMasks(cfgs)
						} else {
							return am
						}
					}()
					mvSets := xavA64BuildMvSets(cfgs, cfgm)
					v2P := alEqual(nth(1, xavMirDumpRootOf(form, "a64")), 2)
					rmvM, t2Pm := xavT2A64AirMaps(mirFns, lmod)
					saInfo := xavA64BuildSaRet(cfgs, cfgm, mvSets, rmvM, mirFns, lmod)
					ctx := []any{
						am1,
						rmvM,
						cfgm,
						nil,
						mvSets,
						t2Pm,
						1,
						nil,
						nil,
						saInfo,
						xavT2RawMvSet(mirFns, lmod),
						allowPriv,
					}
					okM, msgM, mf, mi := xavA64VerifyFnsLoop(
	mirFns,
	entries,
	strictP,
	roots,
	cfgm,
	ctx,
	0,
	0,
	xavA64CspPrepForm(form, lmod, mirFns, rtTbls),
)
					if (!alTruthy(okM)) {
						return nil, xavA64MirFailMsg(mirFns, lmod, v2P, mode, msgM), alWrap((nfH + nfL)), mf, mi
					} else {
						okT2, msgT2 := xavA64Tier2VerifyMod(mirFns, lmod, v2P)
						if (!alTruthy(okT2)) {
							return nil, alCat("[", mode, " A64-MIR-T2] ", msgT2), alWrap((nfH + nfL)), mf, mi
						} else {
							okGc, msgGc := xavA64GcR14VerifyMod(mirFns, lmod, cfgm, xavRtStrictNoallocSet())
							if (!alTruthy(okGc)) {
								return nil, alCat("[", mode, " A64-MIR-GC] ", msgGc), alWrap((nfH + nfL)), mf, mi
							} else {
								return true, "OK", alWrap((nfH + nfL)), mf, mi
							}
						}
					}
				}
			}
		}
	}
}

// Verify a parsed dump file containing either an AArch64 MIR dump or a standard AIR/x86-64 MIR dump.
// !caps: (!fs-ro !try)
func xavA64VerifyAirFileRt(airPath string, rtTbls []any) (bool, string, int64, int64, int64) {
	if (!alTruthy(xavFileExistsP(airPath))) {
		return nil, alCat("AIR file not found: ", airPath), 0, 0, 0
	} else {
		rf := xaTry(
			func() string {
				return readFile(airPath)
			},
		)
		if (!(vecp(rf) && alEq(alAt(rf, 0), alSym("ok")))) {
			return nil, alCat("AIR read error in ", airPath, ": ", alStr(alAt(rf, 1))), 0, 0, 0
		} else {
			pr := tryParseLisp(alAt(rf, 1))
			if (!(vecp(pr) && alEq(alAt(pr, 0), alSym("ok")))) {
				return nil, alCat("AIR parse error in ", airPath, ": ", alStr(alAt(pr, 1))), 0, 0, 0
			} else {
				forms := alAt(pr, 1)
				if (forms == nil) {
					return nil, alCat("empty AIR file: ", airPath), 0, 0, 0
				} else if (!(alTail(forms) == nil)) {
					return nil, alCat("unexpected top-level forms after the AIR dump in ", airPath), 0, 0, 0
				} else if pairp(xavMirDumpRootOf(alHead(forms), "a64")) {
					return xavA64VerifyFormRt(alHead(forms), rtTbls)
				} else {
					return xavVerifyAirFormsRt(forms, rtTbls, airPath)
				}
			}
		}
	}
}

// Dump and verify a `.aln` source file through AArch64 MIR at `-O1` or `-O2`.
// !caps: (!fs-ro !exec !try)
func xavA64VerifyLispRt(comp string, lispPath string, td string, tag string, o2 bool, rtTbls []any) (bool, string, int64, int64, int64) {
	ap := xavPathJoin(td, alCat(tag, ".a64dump"))
	fnName := func() any { if alTruthy(o2) { return "xa-dump-air-a64-mir-o2-to" }; return "xa-dump-air-a64-mir-to" }()
	okD, msgD := xavRunCmd(
	[]any{comp, "--call", fnName, "--aln-file-arg", lispPath, "--arg", ap},
	alCat("dump-a64 ", tag),
)
	if (okD == nil) {
		return nil, msgD, 0, 0, 0
	} else {
		return xavA64VerifyAirFileRt(ap, rtTbls)
	}
}

// Dump and verify a Typed Alien-S `.aln` module file through AArch64 MIR.
// !caps: (!fs-ro !exec !try)
func xavA64VerifySLispRt(comp string, sPath string, td string, tag string, rtTbls []any) (bool, string, int64, int64, int64) {
	ap := xavPathJoin(td, alCat(tag, ".a64sdump"))
	okD, msgD := xavRunCmd(
	[]any{comp, "--call", "xa-dump-air-a64-s-mir-to", "--aln-file-arg", sPath, "--arg", ap},
	alCat("dump-a64-s ", tag),
)
	if (okD == nil) {
		return nil, msgD, 0, 0, 0
	} else {
		return xavA64VerifyAirFileRt(ap, rtTbls)
	}
}

// CLI `--arch aarch64 --file <aln>` mode: verify AArch64 MIR at both `-O1` and `-O2`.
// !caps: (!io !fs-ro !exec !try)
func xavA64RunFileMode(cfg XaiCfgMap, td string, t0 any) int64 {
	comp := alGet(cfg, "compiler")
	lp := alGet(cfg, "file")
	lbl := xavFileLabel(cfg)
	if (!alTruthy(xavFileExistsP(lp))) {
		return xavFinish(td, t0, nil, alCat("source file not found: ", lp))
	} else {
		rtTbls := xavMakeRtTablesOpts(alGet(cfg, "strict-unpriv"))
		ok1, m1, af1, mf1, mi1 := xavA64VerifyLispRt(comp, lp, td, "file_a64_o1", nil, rtTbls)
		if (ok1 == nil) {
			return xavFinish(td, t0, nil, alCat(lbl, " (AArch64 -O1): ", m1))
		} else {
			ok2, m2, af2, mf2, mi2 := xavA64VerifyLispRt(comp, lp, td, "file_a64_o2", true, rtTbls)
			if (ok2 == nil) {
				return xavFinish(td, t0, nil, alCat(lbl, " (AArch64 -O2): ", m2))
			} else {
				return xavFinish(
					td,
					t0,
					true,
					alCat("file=", lbl, " a64-o1(air_fns=", alStr(af1), ",mir_fns=", alStr(mf1), ",mir_insts=", alStr(mi1), ")", " a64-o2(air_fns=", alStr(af2), ",mir_fns=", alStr(mf2), ",mir_insts=", alStr(mi2), ")"),
				)
			}
		}
	}
}

