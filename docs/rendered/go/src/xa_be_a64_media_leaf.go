// [Alien pure view (go) | 66 fns, 0 structs | 0 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// Encode a 3-register ARMv8 instruction word `(base | rm<<16 | rn<<5 | rd)` as `(raw-u32 w)`.
// local
func xaR4aR3(base any, rd any, rn any, rm any) any {
	return []any{alSym("raw-u32"), (base | (alWrap(alShl(rm, 16)) | (alWrap(alShl(rn, 5)) | rd)))}
}

// Encode a 2-register ARMv8 instruction word `(base | rn<<5 | rd)` as `(raw-u32 w)`.
// local
func xaR4aR2(base any, rd any, rn any) any {
	return []any{alSym("raw-u32"), (base | (alWrap(alShl(rn, 5)) | rd))}
}

// Emit one NEON 16B/iter byte-op loop onto reversed accumulator `acc` (x1=dst, x2=a, x3=b, x4=cnt16).
// local
func xaR4aByteOpArm(acc any, lhead any, ins any, ldone any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), lhead}, __th_1)
	__th_3 := alCons(xaR4aR2(1019282432, 0, 2), __th_2)
	__th_4 := alCons(xaR4aR2(1019282432, 1, 3), __th_3)
	__th_5 := alCons(ins, __th_4)
	__th_6 := alCons(xaR4aR2(1015088128, 0, 1), __th_5)
	__th_7 := alCons([]any{alSym("sub-i"), 4, 4, 16}, __th_6)
	__th_8 := alCons([]any{alSym("cbnz"), 4, lhead}, __th_7)
	return alCons([]any{alSym("b"), ldone}, __th_8)
}

// Emit `rt_r4_byte_op_hw(x0=op, x1=dst, x2=a, x3=b, x4=cnt16, x5=mode) -> x0=0`.
// local
func xaR4aByteOpIr(lbl any) any {
	a0 := func() any {
		__th_1 := []any{[]any{alSym("lbl"), lbl}}
		__th_2 := alCons([]any{alSym("cmp-i"), 0, 0}, __th_1)
		__th_3 := alCons([]any{alSym("bcond"), "eq", ".Lr4b_0"}, __th_2)
		__th_4 := alCons([]any{alSym("cmp-i"), 0, 1}, __th_3)
		__th_5 := alCons([]any{alSym("bcond"), "eq", ".Lr4b_1"}, __th_4)
		__th_6 := alCons([]any{alSym("cmp-i"), 0, 2}, __th_5)
		__th_7 := alCons([]any{alSym("bcond"), "eq", ".Lr4b_2"}, __th_6)
		__th_8 := alCons([]any{alSym("cmp-i"), 0, 3}, __th_7)
		__th_9 := alCons([]any{alSym("bcond"), "eq", ".Lr4b_3"}, __th_8)
		__th_10 := alCons([]any{alSym("cmp-i"), 0, 4}, __th_9)
		__th_11 := alCons([]any{alSym("bcond"), "eq", ".Lr4b_4"}, __th_10)
		return alCons([]any{alSym("b"), ".Lr4b_5"}, __th_11)
	}()
	a1 := xaR4aByteOpArm(a0, ".Lr4b_0", []any{alSym("v-add"), alSym("b16"), 0, 0, 1}, ".Lr4b_done")
	a2 := xaR4aByteOpArm(a1, ".Lr4b_1", []any{alSym("v-sub"), alSym("b16"), 0, 0, 1}, ".Lr4b_done")
	a3 := xaR4aByteOpArm(a2, ".Lr4b_2", xaR4aR3(1847591936, 0, 0, 1), ".Lr4b_done")
	a4 := xaR4aByteOpArm(a3, ".Lr4b_3", xaR4aR3(1847620608, 0, 0, 1), ".Lr4b_done")
	a5 := xaR4aByteOpArm(a4, ".Lr4b_4", xaR4aR3(1847618560, 0, 0, 1), ".Lr4b_done")
	a6 := xaR4aByteOpArm(a5, ".Lr4b_5", xaR4aR3(1847616512, 0, 0, 1), ".Lr4b_done")
	return reverse(
		func() any {
			__th_1 := a6
			__th_2 := alCons([]any{alSym("lbl"), ".Lr4b_done"}, __th_1)
			__th_3 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_2)
			__th_4 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_3)
			return alCons([]any{alSym("ret")}, __th_4)
		}(),
	)
}

// Emit `rt_r4_swizzle4_hw(x0=dst, x1=src, x2=perm, x3=cnt_px4, x4=mode) -> x0=0`.
// Builds 16B TBL index mask (`[sp..sp+15]`) and OR-0xff mask (`[sp+16..sp+31]`), then runs NEON 4 px/iter.
// local
func xaR4aSwizzle4Ir(lbl any) any {
	return reverse(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("sub-i"), 31, 31, 32}, __th_1)
			__th_3 := alCons([]any{alSym("add-i"), 17, 31, 0}, __th_2)
			__th_4 := alCons([]any{alSym("movz"), 5, 0, 0}, __th_3)
			__th_5 := alCons([]any{alSym("lbl"), ".Lr4sw_m"}, __th_4)
			__th_6 := alCons([]any{alSym("ubfm"), 6, 5, 0, 1}, __th_5)
			__th_7 := alCons([]any{alSym("add-r"), 7, 6, 6}, __th_6)
			__th_8 := alCons([]any{alSym("add-r"), 7, 7, 6}, __th_7)
			__th_9 := alCons([]any{alSym("lsrv"), 8, 2, 7}, __th_8)
			__th_10 := alCons([]any{alSym("ubfm"), 8, 8, 0, 2}, __th_9)
			__th_11 := alCons([]any{alSym("ubfm"), 9, 5, 2, 63}, __th_10)
			__th_12 := alCons([]any{alSym("ubfm"), 9, 9, 62, 61}, __th_11)
			__th_13 := alCons([]any{alSym("cmp-i"), 8, 4}, __th_12)
			__th_14 := alCons([]any{alSym("bcond"), "ge", ".Lr4sw_c"}, __th_13)
			__th_15 := alCons([]any{alSym("add-r"), 8, 8, 9}, __th_14)
			__th_16 := alCons([]any{alSym("add-r"), 10, 17, 5}, __th_15)
			__th_17 := alCons([]any{alSym("str-b"), 8, 10, 0}, __th_16)
			__th_18 := alCons([]any{alSym("str-b"), 31, 10, 16}, __th_17)
			__th_19 := alCons([]any{alSym("b"), ".Lr4sw_n"}, __th_18)
			__th_20 := alCons([]any{alSym("lbl"), ".Lr4sw_c"}, __th_19)
			__th_21 := alCons([]any{alSym("movz"), 11, 255, 0}, __th_20)
			__th_22 := alCons([]any{alSym("add-r"), 10, 17, 5}, __th_21)
			__th_23 := alCons([]any{alSym("str-b"), 11, 10, 0}, __th_22)
			__th_24 := alCons([]any{alSym("cmp-i"), 8, 5}, __th_23)
			__th_25 := alCons([]any{alSym("bcond"), "eq", ".Lr4sw_ff"}, __th_24)
			__th_26 := alCons([]any{alSym("str-b"), 31, 10, 16}, __th_25)
			__th_27 := alCons([]any{alSym("b"), ".Lr4sw_n"}, __th_26)
			__th_28 := alCons([]any{alSym("lbl"), ".Lr4sw_ff"}, __th_27)
			__th_29 := alCons([]any{alSym("str-b"), 11, 10, 16}, __th_28)
			__th_30 := alCons([]any{alSym("lbl"), ".Lr4sw_n"}, __th_29)
			__th_31 := alCons([]any{alSym("add-i"), 5, 5, 1}, __th_30)
			__th_32 := alCons([]any{alSym("cmp-i"), 5, 16}, __th_31)
			__th_33 := alCons([]any{alSym("bcond"), "lo", ".Lr4sw_m"}, __th_32)
			__th_34 := alCons([]any{alSym("ldr-q"), 1, 31, 0}, __th_33)
			__th_35 := alCons([]any{alSym("ldr-q"), 2, 31, 16}, __th_34)
			__th_36 := alCons([]any{alSym("lbl"), ".Lr4sw_lp"}, __th_35)
			__th_37 := alCons(xaR4aR2(1019282432, 0, 1), __th_36)
			__th_38 := alCons(xaR4aR3(1308622848, 0, 0, 1), __th_37)
			__th_39 := alCons([]any{alSym("v-orr"), alSym("b16"), 0, 0, 2}, __th_38)
			__th_40 := alCons(xaR4aR2(1015088128, 0, 0), __th_39)
			__th_41 := alCons([]any{alSym("sub-i"), 3, 3, 4}, __th_40)
			__th_42 := alCons([]any{alSym("cbnz"), 3, ".Lr4sw_lp"}, __th_41)
			__th_43 := alCons([]any{alSym("add-i"), 31, 31, 32}, __th_42)
			__th_44 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_43)
			__th_45 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_44)
			return alCons([]any{alSym("ret")}, __th_45)
		}(),
	)
}

// Emit `rt_r4_deinterleave_hw(x0=dst, x1=dstr, x2=src, x3=ch, x4=cnt16, x5=mode) -> x0=0`.
// Native ARMv8 NEON `ld2`/`ld3`/`ld4` 16 pixels/iter.
// local
func xaR4aDeinterleaveIr(lbl any) any {
	return reverse(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("add-r"), 6, 0, 1}, __th_1)
			__th_3 := alCons([]any{alSym("add-r"), 7, 6, 1}, __th_2)
			__th_4 := alCons([]any{alSym("add-r"), 8, 7, 1}, __th_3)
			__th_5 := alCons([]any{alSym("cmp-i"), 3, 2}, __th_4)
			__th_6 := alCons([]any{alSym("bcond"), "eq", ".Lr4d_2"}, __th_5)
			__th_7 := alCons([]any{alSym("cmp-i"), 3, 3}, __th_6)
			__th_8 := alCons([]any{alSym("bcond"), "eq", ".Lr4d_3"}, __th_7)
			__th_9 := alCons([]any{alSym("lbl"), ".Lr4d_4"}, __th_8)
			__th_10 := alCons(xaR4aR2(1289682944, 0, 2), __th_9)
			__th_11 := alCons(xaR4aR2(1015088128, 0, 0), __th_10)
			__th_12 := alCons(xaR4aR2(1015088128, 1, 6), __th_11)
			__th_13 := alCons(xaR4aR2(1015088128, 2, 7), __th_12)
			__th_14 := alCons(xaR4aR2(1015088128, 3, 8), __th_13)
			__th_15 := alCons([]any{alSym("sub-i"), 4, 4, 16}, __th_14)
			__th_16 := alCons([]any{alSym("cbnz"), 4, ".Lr4d_4"}, __th_15)
			__th_17 := alCons([]any{alSym("b"), ".Lr4d_ok"}, __th_16)
			__th_18 := alCons([]any{alSym("lbl"), ".Lr4d_2"}, __th_17)
			__th_19 := alCons(xaR4aR2(1289715712, 0, 2), __th_18)
			__th_20 := alCons(xaR4aR2(1015088128, 0, 0), __th_19)
			__th_21 := alCons(xaR4aR2(1015088128, 1, 6), __th_20)
			__th_22 := alCons([]any{alSym("sub-i"), 4, 4, 16}, __th_21)
			__th_23 := alCons([]any{alSym("cbnz"), 4, ".Lr4d_2"}, __th_22)
			__th_24 := alCons([]any{alSym("b"), ".Lr4d_ok"}, __th_23)
			__th_25 := alCons([]any{alSym("lbl"), ".Lr4d_3"}, __th_24)
			__th_26 := alCons(xaR4aR2(1289699328, 0, 2), __th_25)
			__th_27 := alCons(xaR4aR2(1015088128, 0, 0), __th_26)
			__th_28 := alCons(xaR4aR2(1015088128, 1, 6), __th_27)
			__th_29 := alCons(xaR4aR2(1015088128, 2, 7), __th_28)
			__th_30 := alCons([]any{alSym("sub-i"), 4, 4, 16}, __th_29)
			__th_31 := alCons([]any{alSym("cbnz"), 4, ".Lr4d_3"}, __th_30)
			__th_32 := alCons([]any{alSym("lbl"), ".Lr4d_ok"}, __th_31)
			__th_33 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_32)
			__th_34 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_33)
			return alCons([]any{alSym("ret")}, __th_34)
		}(),
	)
}

// Emit `rt_r4_interleave_hw(x0=dst, x1=src, x2=sstr, x3=ch, x4=cnt16, x5=mode) -> x0=0`.
// Native ARMv8 NEON `st2`/`st3`/`st4` 16 pixels/iter.
// local
func xaR4aInterleaveIr(lbl any) any {
	return reverse(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("add-r"), 6, 1, 2}, __th_1)
			__th_3 := alCons([]any{alSym("add-r"), 7, 6, 2}, __th_2)
			__th_4 := alCons([]any{alSym("add-r"), 8, 7, 2}, __th_3)
			__th_5 := alCons([]any{alSym("cmp-i"), 3, 2}, __th_4)
			__th_6 := alCons([]any{alSym("bcond"), "eq", ".Lr4i_2"}, __th_5)
			__th_7 := alCons([]any{alSym("cmp-i"), 3, 3}, __th_6)
			__th_8 := alCons([]any{alSym("bcond"), "eq", ".Lr4i_3"}, __th_7)
			__th_9 := alCons([]any{alSym("lbl"), ".Lr4i_4"}, __th_8)
			__th_10 := alCons(xaR4aR2(1019282432, 0, 1), __th_9)
			__th_11 := alCons(xaR4aR2(1019282432, 1, 6), __th_10)
			__th_12 := alCons(xaR4aR2(1019282432, 2, 7), __th_11)
			__th_13 := alCons(xaR4aR2(1019282432, 3, 8), __th_12)
			__th_14 := alCons(xaR4aR2(1285488640, 0, 0), __th_13)
			__th_15 := alCons([]any{alSym("sub-i"), 4, 4, 16}, __th_14)
			__th_16 := alCons([]any{alSym("cbnz"), 4, ".Lr4i_4"}, __th_15)
			__th_17 := alCons([]any{alSym("b"), ".Lr4i_ok"}, __th_16)
			__th_18 := alCons([]any{alSym("lbl"), ".Lr4i_2"}, __th_17)
			__th_19 := alCons(xaR4aR2(1019282432, 0, 1), __th_18)
			__th_20 := alCons(xaR4aR2(1019282432, 1, 6), __th_19)
			__th_21 := alCons(xaR4aR2(1285521408, 0, 0), __th_20)
			__th_22 := alCons([]any{alSym("sub-i"), 4, 4, 16}, __th_21)
			__th_23 := alCons([]any{alSym("cbnz"), 4, ".Lr4i_2"}, __th_22)
			__th_24 := alCons([]any{alSym("b"), ".Lr4i_ok"}, __th_23)
			__th_25 := alCons([]any{alSym("lbl"), ".Lr4i_3"}, __th_24)
			__th_26 := alCons(xaR4aR2(1019282432, 0, 1), __th_25)
			__th_27 := alCons(xaR4aR2(1019282432, 1, 6), __th_26)
			__th_28 := alCons(xaR4aR2(1019282432, 2, 7), __th_27)
			__th_29 := alCons(xaR4aR2(1285505024, 0, 0), __th_28)
			__th_30 := alCons([]any{alSym("sub-i"), 4, 4, 16}, __th_29)
			__th_31 := alCons([]any{alSym("cbnz"), 4, ".Lr4i_3"}, __th_30)
			__th_32 := alCons([]any{alSym("lbl"), ".Lr4i_ok"}, __th_31)
			__th_33 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_32)
			__th_34 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_33)
			return alCons([]any{alSym("ret")}, __th_34)
		}(),
	)
}

// Emit NEON lane-loader for `rt_r4_macc_u8_hw`: loads 16 u8s from `[x9]` with stride `x10` into `v16`.
// local
func xaR4aMaccLoad(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("cmp-i"), 10, 1}, __th_1)
	__th_3 := alCons([]any{alSym("bcond"), "eq", ".Lr4m_s1"}, __th_2)
	__th_4 := alCons([]any{alSym("add-i"), 11, 10, 4}, __th_3)
	__th_5 := alCons([]any{alSym("cbz"), 11, ".Lr4m_sm4"}, __th_4)
	__th_6 := alCons([]any{alSym("add-i"), 11, 10, 2}, __th_5)
	__th_7 := alCons([]any{alSym("cbz"), 11, ".Lr4m_sm2"}, __th_6)
	__th_8 := alCons([]any{alSym("cmp-i"), 10, 0}, __th_7)
	__th_9 := alCons([]any{alSym("bcond"), "eq", ".Lr4m_s0"}, __th_8)
	__th_10 := alCons([]any{alSym("cmp-i"), 10, 2}, __th_9)
	__th_11 := alCons([]any{alSym("bcond"), "eq", ".Lr4m_s2"}, __th_10)
	__th_12 := alCons([]any{alSym("cmp-i"), 10, 3}, __th_11)
	__th_13 := alCons([]any{alSym("bcond"), "eq", ".Lr4m_s3"}, __th_12)
	__th_14 := alCons(xaR4aR2(1289682944, 16, 9), __th_13)
	__th_15 := alCons([]any{alSym("b"), ".Lr4m_ld"}, __th_14)
	__th_16 := alCons([]any{alSym("lbl"), ".Lr4m_s1"}, __th_15)
	__th_17 := alCons(xaR4aR2(1019282432, 16, 9), __th_16)
	__th_18 := alCons([]any{alSym("b"), ".Lr4m_ld"}, __th_17)
	__th_19 := alCons([]any{alSym("lbl"), ".Lr4m_sm4"}, __th_18)
	__th_20 := alCons(xaR4aR2(1019282432, 16, 9), __th_19)
	__th_21 := alCons(xaR4aR3(1308622848, 16, 16, 7), __th_20)
	__th_22 := alCons([]any{alSym("b"), ".Lr4m_ld"}, __th_21)
	__th_23 := alCons([]any{alSym("lbl"), ".Lr4m_sm2"}, __th_22)
	__th_24 := alCons(xaR4aR2(4232086528, 16, 9), __th_23)
	__th_25 := alCons(xaR4aR3(1308637184, 16, 16, 16), __th_24)
	__th_26 := alCons([]any{alSym("b"), ".Lr4m_ld"}, __th_25)
	__th_27 := alCons([]any{alSym("lbl"), ".Lr4m_s0"}, __th_26)
	__th_28 := alCons([]any{alSym("ldr-b"), 11, 9, 0}, __th_27)
	__th_29 := alCons(xaR4aR2(1308691456, 16, 11), __th_28)
	__th_30 := alCons([]any{alSym("b"), ".Lr4m_ld"}, __th_29)
	__th_31 := alCons([]any{alSym("lbl"), ".Lr4m_s2"}, __th_30)
	__th_32 := alCons(xaR4aR2(1289715712, 16, 9), __th_31)
	__th_33 := alCons([]any{alSym("b"), ".Lr4m_ld"}, __th_32)
	__th_34 := alCons([]any{alSym("lbl"), ".Lr4m_s3"}, __th_33)
	__th_35 := alCons(xaR4aR2(1289699328, 16, 9), __th_34)
	return alCons([]any{alSym("lbl"), ".Lr4m_ld"}, __th_35)
}

// Emit `rt_r4_macc_u8_hw(x0=dst, x1=ptrs, x2=spec, x3=cnt16, x4=mode) -> x0=0`.
// Unified 32-bit NEON `mla.4s` handling all |c_k| <= 65535 and all st_k in {0,1,2,3,4,-2,-4} at 16 B/iter.
// local
func xaR4aMaccU8Ir(lbl any) any {
	a0 := xaBeA64EmitImm64Onto(
		6,
		1012760212052510728,
		xaBeA64EmitImm64Onto(
			5,
			434038829347897344,
			alCons([]any{alSym("sub-i"), 31, 31, 48}, []any{[]any{alSym("lbl"), lbl}}),
		),
	)
	a1 := func() any {
		__th_1 := a0
		__th_2 := alCons([]any{alSym("add-i"), 17, 31, 0}, __th_1)
		__th_3 := alCons([]any{alSym("str-x"), 5, 31, 32}, __th_2)
		__th_4 := alCons([]any{alSym("str-x"), 6, 31, 40}, __th_3)
		__th_5 := alCons([]any{alSym("ldr-q"), 7, 31, 32}, __th_4)
		__th_6 := alCons([]any{alSym("ldr-x"), 5, 1, 0}, __th_5)
		__th_7 := alCons([]any{alSym("str-x"), 5, 31, 0}, __th_6)
		__th_8 := alCons([]any{alSym("ldr-x"), 5, 1, 8}, __th_7)
		__th_9 := alCons([]any{alSym("str-x"), 5, 31, 8}, __th_8)
		__th_10 := alCons([]any{alSym("ldr-x"), 5, 1, 16}, __th_9)
		__th_11 := alCons([]any{alSym("str-x"), 5, 31, 16}, __th_10)
		__th_12 := alCons([]any{alSym("ldr-x"), 5, 1, 24}, __th_11)
		__th_13 := alCons([]any{alSym("str-x"), 5, 31, 24}, __th_12)
		__th_14 := alCons([]any{alSym("ldr-x"), 5, 2, 80}, __th_13)
		__th_15 := alCons(xaR4aR2(1308888064, 5, 5), __th_14)
		__th_16 := alCons([]any{alSym("ldr-x"), 6, 2, 88}, __th_15)
		__th_17 := alCons([]any{alSym("sub-r"), 6, 31, 6}, __th_16)
		__th_18 := alCons(xaR4aR2(1308888064, 6, 6), __th_17)
		__th_19 := alCons([]any{alSym("ldr-x"), 12, 2, 0}, __th_18)
		__th_20 := alCons([]any{alSym("lbl"), ".Lr4m_out"}, __th_19)
		__th_21 := alCons([]any{alSym("v-mov"), 0, 5}, __th_20)
		__th_22 := alCons([]any{alSym("v-mov"), 1, 5}, __th_21)
		__th_23 := alCons([]any{alSym("v-mov"), 2, 5}, __th_22)
		__th_24 := alCons([]any{alSym("v-mov"), 3, 5}, __th_23)
		__th_25 := alCons([]any{alSym("movz"), 8, 0, 0}, __th_24)
		__th_26 := alCons([]any{alSym("lbl"), ".Lr4m_in"}, __th_25)
		__th_27 := alCons([]any{alSym("ubfm"), 13, 8, 61, 60}, __th_26)
		__th_28 := alCons([]any{alSym("add-r"), 14, 17, 13}, __th_27)
		__th_29 := alCons([]any{alSym("ldr-x"), 9, 14, 0}, __th_28)
		__th_30 := alCons([]any{alSym("add-r"), 15, 2, 13}, __th_29)
		return alCons([]any{alSym("ldr-x"), 10, 15, 48}, __th_30)
	}()
	a2 := xaR4aMaccLoad(a1)
	return reverse(
		func() any {
			__th_1 := a2
			__th_2 := alCons([]any{alSym("str-x"), 9, 14, 0}, __th_1)
			__th_3 := alCons([]any{alSym("ldr-x"), 11, 15, 16}, __th_2)
			__th_4 := alCons(xaR4aR2(1308888064, 4, 11), __th_3)
			__th_5 := alCons(xaR4aR2(789095424, 21, 16), __th_4)
			__th_6 := alCons(xaR4aR2(1862837248, 22, 16), __th_5)
			__th_7 := alCons(xaR4aR2(789619712, 17, 21), __th_6)
			__th_8 := alCons([]any{alSym("v-mla"), alSym("s4"), 0, 17, 4}, __th_7)
			__th_9 := alCons(xaR4aR2(1863361536, 18, 21), __th_8)
			__th_10 := alCons([]any{alSym("v-mla"), alSym("s4"), 1, 18, 4}, __th_9)
			__th_11 := alCons(xaR4aR2(789619712, 19, 22), __th_10)
			__th_12 := alCons([]any{alSym("v-mla"), alSym("s4"), 2, 19, 4}, __th_11)
			__th_13 := alCons(xaR4aR2(1863361536, 20, 22), __th_12)
			__th_14 := alCons([]any{alSym("v-mla"), alSym("s4"), 3, 20, 4}, __th_13)
			__th_15 := alCons([]any{alSym("add-i"), 8, 8, 1}, __th_14)
			__th_16 := alCons([]any{alSym("cmp-r"), 8, 12}, __th_15)
			__th_17 := alCons([]any{alSym("bcond"), "lo", ".Lr4m_in"}, __th_16)
			__th_18 := alCons(xaR4aR3(1319126016, 0, 0, 6), __th_17)
			__th_19 := alCons(xaR4aR3(1319126016, 1, 1, 6), __th_18)
			__th_20 := alCons(xaR4aR3(1319126016, 2, 2, 6), __th_19)
			__th_21 := alCons(xaR4aR3(1319126016, 3, 3, 6), __th_20)
			__th_22 := alCons(xaR4aR2(241256448, 0, 0), __th_21)
			__th_23 := alCons(xaR4aR2(1314998272, 0, 1), __th_22)
			__th_24 := alCons(xaR4aR2(241256448, 2, 2), __th_23)
			__th_25 := alCons(xaR4aR2(1314998272, 2, 3), __th_24)
			__th_26 := alCons(xaR4aR2(773924864, 0, 0), __th_25)
			__th_27 := alCons(xaR4aR2(1847666688, 0, 2), __th_26)
			__th_28 := alCons(xaR4aR2(1015088128, 0, 0), __th_27)
			__th_29 := alCons([]any{alSym("sub-i"), 3, 3, 16}, __th_28)
			__th_30 := alCons([]any{alSym("cbnz"), 3, ".Lr4m_out"}, __th_29)
			__th_31 := alCons([]any{alSym("add-i"), 31, 31, 48}, __th_30)
			__th_32 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_31)
			__th_33 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_32)
			return alCons([]any{alSym("ret")}, __th_33)
		}(),
	)
}

// Emit `rt_r4_resample_h_hw(x0=dst16, x1=src, x2=tidx, x3=tw, x4=toff, x5=params) -> x0=0`.
// NEON ch==4 horizontal resampler with exact 64-bit `smlal`/`smlal2` accumulators + deterministic clamp_i32.
// local
func xaR4aResampleHIr(lbl any) any {
	return reverse(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("sub-i"), 31, 31, 32}, __th_1)
			__th_3 := alCons([]any{alSym("add-i"), 17, 31, 0}, __th_2)
			__th_4 := alCons([]any{alSym("ldr-x"), 6, 5, 0}, __th_3)
			__th_5 := alCons([]any{alSym("ldr-x"), 7, 5, 16}, __th_4)
			__th_6 := alCons([]any{alSym("ldr-x"), 8, 5, 24}, __th_5)
			__th_7 := alCons([]any{alSym("ldr-x"), 9, 5, 32}, __th_6)
			__th_8 := alCons([]any{alSym("movz"), 10, 0, 0}, __th_7)
			__th_9 := alCons([]any{alSym("lbl"), ".Lr4rh_d"}, __th_8)
			__th_10 := alCons([]any{alSym("cmp-r"), 10, 6}, __th_9)
			__th_11 := alCons([]any{alSym("bcond"), "hs", ".Lr4rh_ok"}, __th_10)
			__th_12 := alCons([]any{alSym("ubfm"), 11, 10, 61, 60}, __th_11)
			__th_13 := alCons([]any{alSym("add-r"), 11, 4, 11}, __th_12)
			__th_14 := alCons([]any{alSym("ldr-x"), 12, 11, 0}, __th_13)
			__th_15 := alCons([]any{alSym("ldr-x"), 13, 11, 8}, __th_14)
			__th_16 := alCons([]any{alSym("v-movi0"), 0}, __th_15)
			__th_17 := alCons([]any{alSym("v-movi0"), 1}, __th_16)
			__th_18 := alCons([]any{alSym("lbl"), ".Lr4rh_t"}, __th_17)
			__th_19 := alCons([]any{alSym("cmp-r"), 12, 13}, __th_18)
			__th_20 := alCons([]any{alSym("bcond"), "hs", ".Lr4rh_fin"}, __th_19)
			__th_21 := alCons([]any{alSym("ubfm"), 14, 12, 61, 60}, __th_20)
			__th_22 := alCons([]any{alSym("add-r"), 15, 2, 14}, __th_21)
			__th_23 := alCons([]any{alSym("ldr-x"), 15, 15, 0}, __th_22)
			__th_24 := alCons([]any{alSym("ubfm"), 15, 15, 62, 61}, __th_23)
			__th_25 := alCons([]any{alSym("add-r"), 15, 1, 15}, __th_24)
			__th_26 := alCons(xaR4aR2(3175088128, 2, 15), __th_25)
			__th_27 := alCons(xaR4aR2(789095424, 2, 2), __th_26)
			__th_28 := alCons(xaR4aR2(789619712, 2, 2), __th_27)
			__th_29 := alCons([]any{alSym("add-r"), 15, 3, 14}, __th_28)
			__th_30 := alCons([]any{alSym("ldr-x"), 15, 15, 0}, __th_29)
			__th_31 := alCons(xaR4aR2(1308888064, 3, 15), __th_30)
			__th_32 := alCons(xaR4aR3(245399552, 0, 2, 3), __th_31)
			__th_33 := alCons(xaR4aR3(1319141376, 1, 2, 3), __th_32)
			__th_34 := alCons([]any{alSym("add-i"), 12, 12, 1}, __th_33)
			__th_35 := alCons([]any{alSym("b"), ".Lr4rh_t"}, __th_34)
			__th_36 := alCons([]any{alSym("lbl"), ".Lr4rh_fin"}, __th_35)
			__th_37 := alCons([]any{alSym("str-q"), 0, 31, 0}, __th_36)
			__th_38 := alCons([]any{alSym("str-q"), 1, 31, 16}, __th_37)
			__th_39 := alCons([]any{alSym("movz"), 12, 0, 0}, __th_38)
			__th_40 := alCons([]any{alSym("lbl"), ".Lr4rh_c"}, __th_39)
			__th_41 := alCons([]any{alSym("ubfm"), 14, 12, 61, 60}, __th_40)
			__th_42 := alCons([]any{alSym("add-r"), 14, 17, 14}, __th_41)
			__th_43 := alCons([]any{alSym("ldr-x"), 15, 14, 0}, __th_42)
			__th_44 := alCons([]any{alSym("cbnz"), 7, ".Lr4rh_div"}, __th_43)
			__th_45 := alCons([]any{alSym("add-r"), 15, 15, 8}, __th_44)
			__th_46 := alCons([]any{alSym("asrv"), 15, 15, 9}, __th_45)
			__th_47 := alCons([]any{alSym("b"), ".Lr4rh_cl"}, __th_46)
			__th_48 := alCons([]any{alSym("lbl"), ".Lr4rh_div"}, __th_47)
			__th_49 := alCons([]any{alSym("ubfm"), 15, 15, 56, 55}, __th_48)
			__th_50 := alCons([]any{alSym("add-r"), 15, 15, 8}, __th_49)
			__th_51 := alCons([]any{alSym("udiv"), 15, 15, 9}, __th_50)
			__th_52 := alCons([]any{alSym("lbl"), ".Lr4rh_cl"}, __th_51)
			__th_53 := alCons([]any{alSym("movn"), 16, 0, 0}, __th_52)
			__th_54 := alCons([]any{alSym("ubfm"), 16, 16, 33, 32}, __th_53)
			__th_55 := alCons([]any{alSym("cmp-r"), 15, 16}, __th_54)
			__th_56 := alCons([]any{alSym("bcond"), "ge", ".Lr4rh_hi"}, __th_55)
			__th_57 := alCons([]any{alSym("mov-rr"), 15, 16}, __th_56)
			__th_58 := alCons([]any{alSym("lbl"), ".Lr4rh_hi"}, __th_57)
			__th_59 := alCons([]any{alSym("movz"), 16, 32767, 1}, __th_58)
			__th_60 := alCons([]any{alSym("movk"), 16, 65535, 0}, __th_59)
			__th_61 := alCons([]any{alSym("cmp-r"), 15, 16}, __th_60)
			__th_62 := alCons([]any{alSym("bcond"), "le", ".Lr4rh_st"}, __th_61)
			__th_63 := alCons([]any{alSym("mov-rr"), 15, 16}, __th_62)
			__th_64 := alCons([]any{alSym("lbl"), ".Lr4rh_st"}, __th_63)
			__th_65 := alCons([]any{alSym("ubfm"), 14, 10, 62, 61}, __th_64)
			__th_66 := alCons([]any{alSym("add-r"), 14, 14, 12}, __th_65)
			__th_67 := alCons([]any{alSym("ubfm"), 14, 14, 62, 61}, __th_66)
			__th_68 := alCons([]any{alSym("add-r"), 14, 0, 14}, __th_67)
			__th_69 := alCons([]any{alSym("str-w"), 15, 14, 0}, __th_68)
			__th_70 := alCons([]any{alSym("add-i"), 12, 12, 1}, __th_69)
			__th_71 := alCons([]any{alSym("cmp-i"), 12, 4}, __th_70)
			__th_72 := alCons([]any{alSym("bcond"), "lo", ".Lr4rh_c"}, __th_71)
			__th_73 := alCons([]any{alSym("add-i"), 10, 10, 1}, __th_72)
			__th_74 := alCons([]any{alSym("b"), ".Lr4rh_d"}, __th_73)
			__th_75 := alCons([]any{alSym("lbl"), ".Lr4rh_ok"}, __th_74)
			__th_76 := alCons([]any{alSym("add-i"), 31, 31, 32}, __th_75)
			__th_77 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_76)
			__th_78 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_77)
			return alCons([]any{alSym("ret")}, __th_78)
		}(),
	)
}

// Emit `rt_r4_resample_v16_hw(x0=dst, x1=hbuf, x2=hstr, x3=tidx, x4=tw, x5=desc) -> x0=0`.
// NEON vertical resampler with exact 64-bit `smlal`/`smlal2` accumulators for all i32 hbuf values.
// local
func xaR4aResampleV16Ir(lbl any) any {
	return reverse(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("sub-i"), 31, 31, 32}, __th_1)
			__th_3 := alCons([]any{alSym("add-i"), 17, 31, 0}, __th_2)
			__th_4 := alCons([]any{alSym("ldr-x"), 6, 5, 8}, __th_3)
			__th_5 := alCons([]any{alSym("ldr-x"), 7, 5, 32}, __th_4)
			__th_6 := alCons([]any{alSym("ldr-x"), 8, 5, 40}, __th_5)
			__th_7 := alCons([]any{alSym("ldr-x"), 9, 5, 48}, __th_6)
			__th_8 := alCons([]any{alSym("ldr-x"), 10, 5, 56}, __th_7)
			__th_9 := alCons([]any{alSym("movz"), 11, 0, 0}, __th_8)
			__th_10 := alCons([]any{alSym("lbl"), ".Lr4rv_k"}, __th_9)
			__th_11 := alCons([]any{alSym("cmp-r"), 11, 6}, __th_10)
			__th_12 := alCons([]any{alSym("bcond"), "hs", ".Lr4rv_ok"}, __th_11)
			__th_13 := alCons([]any{alSym("ldr-x"), 12, 5, 16}, __th_12)
			__th_14 := alCons([]any{alSym("ldr-x"), 13, 5, 24}, __th_13)
			__th_15 := alCons([]any{alSym("v-movi0"), 0}, __th_14)
			__th_16 := alCons([]any{alSym("v-movi0"), 1}, __th_15)
			__th_17 := alCons([]any{alSym("lbl"), ".Lr4rv_t"}, __th_16)
			__th_18 := alCons([]any{alSym("cmp-r"), 12, 13}, __th_17)
			__th_19 := alCons([]any{alSym("bcond"), "hs", ".Lr4rv_fin"}, __th_18)
			__th_20 := alCons([]any{alSym("ubfm"), 14, 12, 61, 60}, __th_19)
			__th_21 := alCons([]any{alSym("add-r"), 15, 3, 14}, __th_20)
			__th_22 := alCons([]any{alSym("ldr-x"), 15, 15, 0}, __th_21)
			__th_23 := alCons([]any{alSym("sub-r"), 15, 15, 7}, __th_22)
			__th_24 := alCons([]any{alSym("mul"), 15, 15, 2}, __th_23)
			__th_25 := alCons([]any{alSym("add-r"), 15, 15, 11}, __th_24)
			__th_26 := alCons([]any{alSym("ubfm"), 15, 15, 62, 61}, __th_25)
			__th_27 := alCons([]any{alSym("add-r"), 15, 1, 15}, __th_26)
			__th_28 := alCons([]any{alSym("ldr-q"), 2, 15, 0}, __th_27)
			__th_29 := alCons([]any{alSym("add-r"), 15, 4, 14}, __th_28)
			__th_30 := alCons([]any{alSym("ldr-x"), 15, 15, 0}, __th_29)
			__th_31 := alCons(xaR4aR2(1308888064, 3, 15), __th_30)
			__th_32 := alCons(xaR4aR3(245399552, 0, 2, 3), __th_31)
			__th_33 := alCons(xaR4aR3(1319141376, 1, 2, 3), __th_32)
			__th_34 := alCons([]any{alSym("add-i"), 12, 12, 1}, __th_33)
			__th_35 := alCons([]any{alSym("b"), ".Lr4rv_t"}, __th_34)
			__th_36 := alCons([]any{alSym("lbl"), ".Lr4rv_fin"}, __th_35)
			__th_37 := alCons([]any{alSym("str-q"), 0, 31, 0}, __th_36)
			__th_38 := alCons([]any{alSym("str-q"), 1, 31, 16}, __th_37)
			__th_39 := alCons([]any{alSym("movz"), 12, 0, 0}, __th_38)
			__th_40 := alCons([]any{alSym("lbl"), ".Lr4rv_c"}, __th_39)
			__th_41 := alCons([]any{alSym("ubfm"), 14, 12, 61, 60}, __th_40)
			__th_42 := alCons([]any{alSym("add-r"), 14, 17, 14}, __th_41)
			__th_43 := alCons([]any{alSym("ldr-x"), 15, 14, 0}, __th_42)
			__th_44 := alCons([]any{alSym("add-r"), 15, 15, 9}, __th_43)
			__th_45 := alCons([]any{alSym("cbnz"), 8, ".Lr4rv_div"}, __th_44)
			__th_46 := alCons([]any{alSym("asrv"), 15, 15, 10}, __th_45)
			__th_47 := alCons([]any{alSym("b"), ".Lr4rv_cl"}, __th_46)
			__th_48 := alCons([]any{alSym("lbl"), ".Lr4rv_div"}, __th_47)
			__th_49 := alCons([]any{alSym("cmp-i"), 15, 0}, __th_48)
			__th_50 := alCons([]any{alSym("bcond"), "gt", ".Lr4rv_dp"}, __th_49)
			__th_51 := alCons([]any{alSym("movz"), 15, 0, 0}, __th_50)
			__th_52 := alCons([]any{alSym("b"), ".Lr4rv_cl"}, __th_51)
			__th_53 := alCons([]any{alSym("lbl"), ".Lr4rv_dp"}, __th_52)
			__th_54 := alCons([]any{alSym("udiv"), 15, 15, 10}, __th_53)
			__th_55 := alCons([]any{alSym("lbl"), ".Lr4rv_cl"}, __th_54)
			__th_56 := alCons([]any{alSym("cmp-i"), 15, 0}, __th_55)
			__th_57 := alCons([]any{alSym("bcond"), "ge", ".Lr4rv_hi"}, __th_56)
			__th_58 := alCons([]any{alSym("movz"), 15, 0, 0}, __th_57)
			__th_59 := alCons([]any{alSym("lbl"), ".Lr4rv_hi"}, __th_58)
			__th_60 := alCons([]any{alSym("cmp-i"), 15, 255}, __th_59)
			__th_61 := alCons([]any{alSym("bcond"), "le", ".Lr4rv_st"}, __th_60)
			__th_62 := alCons([]any{alSym("movz"), 15, 255, 0}, __th_61)
			__th_63 := alCons([]any{alSym("lbl"), ".Lr4rv_st"}, __th_62)
			__th_64 := alCons([]any{alSym("add-r"), 14, 11, 12}, __th_63)
			__th_65 := alCons([]any{alSym("add-r"), 14, 0, 14}, __th_64)
			__th_66 := alCons([]any{alSym("str-b"), 15, 14, 0}, __th_65)
			__th_67 := alCons([]any{alSym("add-i"), 12, 12, 1}, __th_66)
			__th_68 := alCons([]any{alSym("cmp-i"), 12, 4}, __th_67)
			__th_69 := alCons([]any{alSym("bcond"), "lo", ".Lr4rv_c"}, __th_68)
			__th_70 := alCons([]any{alSym("add-i"), 11, 11, 4}, __th_69)
			__th_71 := alCons([]any{alSym("b"), ".Lr4rv_k"}, __th_70)
			__th_72 := alCons([]any{alSym("lbl"), ".Lr4rv_ok"}, __th_71)
			__th_73 := alCons([]any{alSym("add-i"), 31, 31, 32}, __th_72)
			__th_74 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_73)
			__th_75 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_74)
			return alCons([]any{alSym("ret")}, __th_75)
		}(),
	)
}

// Dispatch R4 hand-assembled AArch64 NEON `a64-media-hw` routines by name (returns nil if not an R4 leaf).
func xaA64R4MediaLeafIr(fname any, lbl any) any {
	if alEqual(fname, "rt_r4_byte_op_hw") {
		return xaR4aByteOpIr(lbl)
	} else if alEqual(fname, "rt_r4_swizzle4_hw") {
		return xaR4aSwizzle4Ir(lbl)
	} else if alEqual(fname, "rt_r4_deinterleave_hw") {
		return xaR4aDeinterleaveIr(lbl)
	} else if alEqual(fname, "rt_r4_interleave_hw") {
		return xaR4aInterleaveIr(lbl)
	} else if alEqual(fname, "rt_r4_macc_u8_hw") {
		return xaR4aMaccU8Ir(lbl)
	} else if alEqual(fname, "rt_r4_resample_h_hw") {
		return xaR4aResampleHIr(lbl)
	} else if alEqual(fname, "rt_r4_resample_v16_hw") {
		return xaR4aResampleV16Ir(lbl)
	} else {
		return xaA64R5MediaLeafIr(fname, lbl)
	}
}

// Swap an ARMv8 relational condition code for operand-reversed `cmp b, a` (`nil` for non-relational `mi`/`pl`/`vs`/`vc`).
func xaBeA64SwapRelCc(cc any) any {
	if (alEqual(cc, "eq") || alEqual(cc, "e")) {
		return "eq"
	} else if alEqual(cc, "ne") {
		return "ne"
	} else if (alEqual(cc, "lt") || alEqual(cc, "l")) {
		return "gt"
	} else if (alEqual(cc, "gt") || alEqual(cc, "g")) {
		return "lt"
	} else if alEqual(cc, "le") {
		return "ge"
	} else if alEqual(cc, "ge") {
		return "le"
	} else if (alEqual(cc, "lo") || alEqual(cc, "cc") || alEqual(cc, "b")) {
		return "hi"
	} else if (alEqual(cc, "hi") || alEqual(cc, "a")) {
		return "lo"
	} else if (alEqual(cc, "ls") || alEqual(cc, "be")) {
		return "hs"
	} else if (alEqual(cc, "hs") || alEqual(cc, "cs") || alEqual(cc, "ae")) {
		return "ls"
	} else {
		return nil
	}
}

// Fold `(ubfm/sbfm d rn ...) + (cmp-r d other) + <single rel-CC consumer>` -> `(cmp-r-{lsl|lsr|asr} other rn k) + <swapped consumer>`.
func xaBeA64PpFoldShiftCmpL(ins any, i1 any, tail any, lblM any, linM any, flagM any, callUseM any, singleRetP any, rawMvP any) any {
	if ((tail == nil) || (flagM == nil) || (!(alEq(alHead(i1), alSym("cmp-r"))))) {
		return nil
	} else {
		d := nth(1, ins)
		rn := nth(2, ins)
		sk := xaBeA64PeepShiftKind(ins)
		if ((sk == nil) ||
			(!(d < 31)) ||
			(!(rn < 31)) ||
			(!(alEqual(nth(1, i1), d))) ||
			alEqual(nth(2, i1), d) ||
			(!(nth(2, i1) < 31))) {
			return nil
		} else {
			other := nth(2, i1)
			i2 := alHead(tail)
			tail2 := alTail(tail)
			op2 := alHead(i2)
			cop := func() any {
				__xar_case_k := alHead(sk)
				switch __xar_case_k {
				case alSym("lsl"):
					return alSym("cmp-r-lsl")
				case alSym("lsr"):
					return alSym("cmp-r-lsr")
				default:
					return alSym("cmp-r-asr")
				}
			}()
			ncmp := []any{cop, other, rn, alTail(sk)}
			if alEq(op2, alSym("bcond")) {
				scc := xaBeA64SwapRelCc(nth(1, i2))
				tgt := nth(2, i2)
				if ((!(scc == nil)) &&
					alTruthy(xaBeA64PeepFlagsDeadBothP(tail2, tgt, flagM)) &&
					alTruthy(xaBeA64PpDeadAtLblP(d, tgt, lblM, linM)) &&
					alTruthy(xaBeA64PpDeadAfterP(d, tail2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))) {
					return alCons([]any{ncmp, []any{alSym("bcond"), scc, tgt}}, tail2)
				} else {
					return nil
				}
			} else if alEq(op2, alSym("cset")) {
				scc := xaBeA64SwapRelCc(nth(2, i2))
				if ((!(scc == nil)) &&
					alTruthy(xaBeA64PeepFlagsDeadNextP(tail2, flagM, 16)) &&
					(alEqual(nth(1, i2), d) ||
						alTruthy(xaBeA64PpDeadAfterP(d, tail2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)))) {
					return alCons([]any{ncmp, []any{alSym("cset"), nth(1, i2), scc}}, tail2)
				} else {
					return nil
				}
			} else if (alEq(op2, alSym("csel")) ||
				alEq(op2, alSym("csinc")) ||
				alEq(op2, alSym("csinv")) ||
				alEq(op2, alSym("csneg")) ||
				alEq(op2, alSym("fcsel-d"))) {
				scc := xaBeA64SwapRelCc(nth(4, i2))
				isFp := alEq(op2, alSym("fcsel-d"))
				readsD := ((!alTruthy(isFp)) && (alEqual(nth(2, i2), d) || alEqual(nth(3, i2), d)))
				if ((!(scc == nil)) &&
					(!alTruthy(readsD)) &&
					alTruthy(xaBeA64PeepFlagsDeadNextP(tail2, flagM, 16)) &&
					(((!alTruthy(isFp)) && alEqual(nth(1, i2), d)) ||
						alTruthy(xaBeA64PpDeadAfterP(d, tail2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)))) {
					return alCons([]any{ncmp, []any{op2, nth(1, i2), nth(2, i2), nth(3, i2), scc}}, tail2)
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// True when `mid` is a pure non-flag, non-store, non-branch op safe to hoist across `(shift/mul d r1 [r2])`.
// local
func xaBeA64PpG1SinkMidP(mid any, d any, r1 any, r2 any) any {
	op := alHead(mid)
	return alAnd(
		func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("movz"), alSym("movn"), alSym("mov-rr"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("add-r"), alSym("sub-r"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"), alSym("neg-r"), alSym("mvn-r"), alSym("mul"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("ror-i32"), alSym("ror-i64"), alSym("ldr-x"), alSym("ldur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("ldr-d"), alSym("ldur-d"), alSym("ldr-s"), alSym("ldur-s"), alSym("ldr-q"), alSym("ldur-q"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"):
				return true
			default:
				return nil
			}
		}(),
		func() any {
			return func() any {
				ud := xaBeA64PeepLiveUd(mid, 0, 0, nil)
				if (ud == 536870911) {
					return nil
				} else {
					u := (ud & 536870911)
					df := alShr(ud, 29)
					return (((u & alWrap(alShl(1, d))) == 0) &&
						((df & alWrap(alShl(1, d))) == 0) &&
						((df & alWrap(alShl(1, r1))) == 0) &&
						((r2 < 0) || ((df & alWrap(alShl(1, r2))) == 0)))
				}
			}()
		},
	)
}

// Fold `(mul d ma mb)` + `(add-r/sub-r ...)` into 1-insn `(madd/msub ...)` when `d` is overwritten or dead.
func xaBeA64PpFoldMulOne(ins any, i1 any, tail any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any) any {
	if (!(alEq(alHead(ins), alSym("mul")) &&
		(alEq(alHead(i1), alSym("add-r")) || alEq(alHead(i1), alSym("sub-r"))) &&
		(nth(1, ins) < 31) &&
		(nth(2, ins) < 31) &&
		(nth(3, ins) < 31) &&
		(nth(1, i1) < 31) &&
		(nth(2, i1) < 31) &&
		(nth(3, i1) < 31) &&
		(alEqual(nth(1, i1), nth(1, ins)) ||
			alTruthy(xaBeA64PpDeadAfterP(nth(1, ins), tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))))) {
		return nil
	} else {
		d := nth(1, ins)
		ma := nth(2, ins)
		mb := nth(3, ins)
		dst := nth(1, i1)
		x := nth(2, i1)
		y := nth(3, i1)
		if (alEq(alHead(i1), alSym("add-r")) && (x == d) && (!(y == d))) {
			return alCons([]any{alSym("madd"), dst, ma, mb, y}, tail)
		} else if (alEq(alHead(i1), alSym("add-r")) && (y == d) && (!(x == d))) {
			return alCons([]any{alSym("madd"), dst, ma, mb, x}, tail)
		} else if (alEq(alHead(i1), alSym("sub-r")) && (y == d) && (!(x == d))) {
			return alCons([]any{alSym("msub"), dst, ma, mb, x}, tail)
		} else {
			return nil
		}
	}
}

// Fold `(mov-rr r s)` into register-offset load OR store `(ldr/str-r* rt rn rm sb)` when `r` is overwritten or dead.
func xaBeA64PpFoldMovMemrx(r any, s any, i1 any, tail any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any) any {
	op1 := alHead(i1)
	if alTruthy(func() any {
		__xar_case_k := op1
		switch __xar_case_k {
		case alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"):
			return true
		default:
			return nil
		}
	}()) {
		rt := nth(1, i1)
		rn := nth(2, i1)
		rm := nth(3, i1)
		sb := nth(4, i1)
		if (((rn == r) || (rm == r)) &&
			((rt == r) ||
				alTruthy(xaBeA64PpDeadAfterP(r, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)))) {
			return alCons([]any{
				op1,
				rt,
				func() any { if (rn == r) { return s }; return rn }(),
				func() any { if (rm == r) { return s }; return rm }(),
				sb,
			}, tail)
		} else {
			return nil
		}
	} else if alTruthy(func() any {
		__xar_case_k := op1
		switch __xar_case_k {
		case alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"):
			return true
		default:
			return nil
		}
	}()) {
		rt := nth(1, i1)
		rn := nth(2, i1)
		rm := nth(3, i1)
		sb := nth(4, i1)
		if (((rt == r) || (rn == r) || (rm == r)) &&
			alTruthy(xaBeA64PpDeadAfterP(r, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))) {
			return alCons([]any{
				op1,
				func() any { if (rt == r) { return s }; return rt }(),
				func() any { if (rn == r) { return s }; return rn }(),
				func() any { if (rm == r) { return s }; return rm }(),
				sb,
			}, tail)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Single-instruction Wave-2 extensions for `xa-be-a64-pp-ext-rule`: single-bit `and-bm + cbz/cbnz -> tbz/tbnz`,
// all-width `movz 0 + str* -> str* xzr/wzr`, and `movz 0 + cmp-r/eor-bm`.
func xaBeA64PpExtRuleW2(ins any, i1 any, tail any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any) any {
	op := alHead(ins)
	op1 := alHead(i1)
	if (alEq(op, alSym("and-bm")) &&
		alEqual(nth(4, ins), 0) &&
		(nth(1, ins) < 31) &&
		(nth(2, ins) < 31) &&
		(alEq(op1, alSym("cbz")) || alEq(op1, alSym("cbnz"))) &&
		alEqual(nth(1, i1), nth(1, ins)) &&
		alTruthy(xaBeA64PpDeadAtLblP(nth(1, ins), nth(2, i1), lblM, linM)) &&
		alTruthy(xaBeA64PpDeadAfterP(nth(1, ins), tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))) {
		bit := (alWrap((64 - nth(3, ins))) & 63)
		return alCons([]any{
			func() any { if alEq(op1, alSym("cbnz")) { return alSym("tbnz") }; return alSym("tbz") }(),
			nth(2, ins),
			bit,
			nth(2, i1),
		}, tail)
	} else if (alEq(op, alSym("movz")) &&
		alEqual(nth(2, ins), 0) &&
		alEqual(nth(3, ins), 0) &&
		(nth(1, ins) < 29) &&
		alTruthy(func() any {
			__xar_case_k := op1
			switch __xar_case_k {
			case alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"):
				return true
			default:
				return nil
			}
		}()) &&
		alEqual(nth(1, i1), nth(1, ins)) &&
		(!(alEqual(nth(2, i1), nth(1, ins)))) &&
		alTruthy(xaBeA64PpDeadAfterP(nth(1, ins), tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))) {
		return alCons([]any{op1, 31, nth(2, i1), nth(3, i1)}, tail)
	} else if (alEq(op, alSym("movz")) &&
		alEqual(nth(2, ins), 0) &&
		alEqual(nth(3, ins), 0) &&
		(nth(1, ins) < 29) &&
		alTruthy(func() any {
			__xar_case_k := op1
			switch __xar_case_k {
			case alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"):
				return true
			default:
				return nil
			}
		}()) &&
		alEqual(nth(1, i1), nth(1, ins)) &&
		(!(alEqual(nth(2, i1), nth(1, ins)))) &&
		(!(alEqual(nth(3, i1), nth(1, ins)))) &&
		alTruthy(xaBeA64PpDeadAfterP(nth(1, ins), tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))) {
		return alCons([]any{op1, 31, nth(2, i1), nth(3, i1), nth(4, i1)}, tail)
	} else if (alEq(op, alSym("movz")) &&
		alEqual(nth(2, ins), 0) &&
		alEqual(nth(3, ins), 0) &&
		(nth(1, ins) < 29) &&
		alEq(op1, alSym("cmp-r")) &&
		alEqual(nth(2, i1), nth(1, ins)) &&
		(!(alEqual(nth(1, i1), nth(1, ins)))) &&
		(nth(1, i1) < 31) &&
		alTruthy(xaBeA64PpDeadAfterP(nth(1, ins), tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))) {
		return alCons([]any{alSym("cmp-i"), nth(1, i1), 0}, tail)
	} else if (alEq(op, alSym("movz")) &&
		alEqual(nth(2, ins), 0) &&
		alEqual(nth(3, ins), 0) &&
		(nth(1, ins) < 29) &&
		(alEq(op1, alSym("eor-bm")) || alEq(op1, alSym("eor-bm0"))) &&
		alEqual(nth(2, i1), nth(1, ins)) &&
		(nth(1, i1) < 29) &&
		(alEqual(nth(1, i1), nth(1, ins)) ||
			alTruthy(xaBeA64PpDeadAfterP(nth(1, ins), tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)))) {
		return alCons([]any{
			func() any { if alEq(op1, alSym("eor-bm")) { return alSym("orr-bm") }; return alSym("orr-bm0") }(),
			nth(1, i1),
			31,
			nth(3, i1),
			nth(4, i1),
		}, tail)
	} else {
		return nil
	}
}

// Fold `(cset c cc); <0..2 flag-preserving ops not touching c>; (add-r dst a b)` (where a or b == c) -> `<ops>; (csinc dst other other (inv cc))`.
// local
func xaBeA64PpFoldCsetAdd(c any, cc any, xs any, mids any, rem any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any) any {
	if (xs == nil) {
		return nil
	} else {
		i0 := alHead(xs)
		tail := alTail(xs)
		if (alEq(alHead(i0), alSym("add-r")) &&
			(nth(1, i0) < 31) &&
			(nth(2, i0) < 31) &&
			(nth(3, i0) < 31) &&
			((nth(2, i0) == c) || (nth(3, i0) == c))) {
			dst := nth(1, i0)
			a := nth(2, i0)
			b := nth(3, i0)
			other := func() any {
				if ((b == c) && (!(a == c))) {
					return a
				} else if ((a == c) && (!(b == c))) {
					return b
				} else {
					return -1
				}
			}()
			if ((other >= 0) &&
				((dst == c) ||
					alTruthy(xaBeA64PpDeadAfterP(c, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)))) {
				return alCons(xaAppendFast(
					reverse(mids),
					[]any{[]any{alSym("csinc"), dst, other, other, xaBeA64InvertCc(cc)}},
				), tail)
			} else {
				return nil
			}
		} else if ((rem > 0) && alTruthy(xaBeA64PpG1SinkMidP(i0, c, c, -1))) {
			return xaBeA64PpFoldCsetAdd(
				c,
				cc,
				tail,
				alCons(i0, mids),
				alWrap((rem - 1)),
				lblM,
				linM,
				callUseM,
				singleRetP,
				rawMvP,
			)
		} else {
			return nil
		}
	}
}

// Multi-instruction Wave-2 post-peephole fusions: left-operand shifted `cmp`, gap-1 `shift/mul/mov-rr`, and `cset..add -> csinc`.
// Returns `(out-xs . tail)` (strictly shorter than consumed input) or nil.
func xaBeA64PpExtMulti(ins any, r1 any, lblM any, linM any, flagM any, callUseM any, singleRetP any, rawMvP any) any {
	if (r1 == nil) {
		return nil
	} else {
		op := alHead(ins)
		i1 := alHead(r1)
		tail := alTail(r1)
		if (alEq(op, alSym("cset")) && (nth(1, ins) < 29) && (xaBeA64CcCode(nth(2, ins)) < 14)) {
			return xaBeA64PpFoldCsetAdd(
				nth(1, ins),
				nth(2, ins),
				r1,
				nil,
				2,
				lblM,
				linM,
				callUseM,
				singleRetP,
				rawMvP,
			)
		} else if (alEq(op, alSym("ubfm")) || alEq(op, alSym("sbfm"))) {
			cl := xaBeA64PpFoldShiftCmpL(ins, i1, tail, lblM, linM, flagM, callUseM, singleRetP, rawMvP)
			if (!(cl == nil)) {
				return cl
			} else if (pairp(tail) &&
				(nth(1, ins) < 29) &&
				(nth(2, ins) < 29) &&
				(!(xaBeA64PeepShiftKind(ins) == nil)) &&
				alTruthy(xaBeA64PpG1SinkMidP(i1, nth(1, ins), nth(2, ins), -1))) {
				f1 := xaBeA64PpFoldShiftPub(ins, alHead(tail), alTail(tail), lblM, linM, callUseM, singleRetP, rawMvP)
				if (!(f1 == nil)) {
					return alCons([]any{i1, alHead(f1)}, alTail(f1))
				} else {
					f2 := xaBeA64PpFoldShiftCmpL(
						ins,
						alHead(tail),
						alTail(tail),
						lblM,
						linM,
						flagM,
						callUseM,
						singleRetP,
						rawMvP,
					)
					if (!(f2 == nil)) {
						return alCons(alCons(i1, alHead(f2)), alTail(f2))
					} else {
						return nil
					}
				}
			} else {
				return nil
			}
		} else if (alEq(op, alSym("mul")) &&
			pairp(tail) &&
			(nth(1, ins) < 29) &&
			(nth(2, ins) < 29) &&
			(nth(3, ins) < 29) &&
			alTruthy(xaBeA64PpG1SinkMidP(i1, nth(1, ins), nth(2, ins), nth(3, ins)))) {
			fm := xaBeA64PpFoldMulOne(ins, alHead(tail), alTail(tail), lblM, linM, callUseM, singleRetP, rawMvP)
			if (!(fm == nil)) {
				return alCons([]any{i1, alHead(fm)}, alTail(fm))
			} else {
				return nil
			}
		} else if (alEq(op, alSym("mov-rr")) &&
			pairp(tail) &&
			(nth(1, ins) < 29) &&
			(nth(2, ins) < 29) &&
			(!(nth(1, ins) == nth(2, ins))) &&
			alTruthy(xaBeA64PpG1SinkMidP(i1, nth(1, ins), nth(2, ins), -1))) {
			fm := xaBeA64PpFoldMovMemrx(
				nth(1, ins),
				nth(2, ins),
				alHead(tail),
				alTail(tail),
				lblM,
				linM,
				callUseM,
				singleRetP,
				rawMvP,
			)
			if (!(fm == nil)) {
				return alCons([]any{i1, alHead(fm)}, alTail(fm))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Fast intra-block reverse/duplicate copy cleanup (`mov A, B; mov B, A` -> `mov A, B`, `mov A, A` -> drop).
// local
func xaBeA64PpCleanRevMovLoop(xs any, prevD any, prevS any, acc any, chg any) any {
	if (xs == nil) {
		if alTruthy(chg) {
			return reverse(acc)
		} else {
			return nil
		}
	} else {
		ins := alHead(xs)
		if (alEq(alHead(ins), alSym("mov-rr")) && (nth(1, ins) < 31) && (nth(2, ins) < 31)) {
			d := nth(1, ins)
			s := nth(2, ins)
			if (d == s) {
				return xaBeA64PpCleanRevMovLoop(alTail(xs), prevD, prevS, acc, true)
			} else if ((prevD >= 0) && (((d == prevS) && (s == prevD)) || ((d == prevD) && (s == prevS)))) {
				return xaBeA64PpCleanRevMovLoop(alTail(xs), prevD, prevS, acc, true)
			} else {
				return xaBeA64PpCleanRevMovLoop(alTail(xs), d, s, alCons(ins, acc), chg)
			}
		} else {
			return xaBeA64PpCleanRevMovLoop(alTail(xs), -1, -1, alCons(ins, acc), chg)
		}
	}
}

// Clean trivial redundant/reverse `mov-rr` pairs exposed by frame-reload forwarding (returns `xs` eq-identical if unchanged).
func xaBeA64PpCleanRevMov(xs any) any {
	r := xaBeA64PpCleanRevMovLoop(xs, -1, -1, nil, nil)
	if (r == nil) {
		return xs
	} else {
		return r
	}
}

// Gap-1 `ldp` load pairing: `(ldr/ldur r0 b o0); mid; (ldr/ldur r2 b o2)` -> `(ldp-off rlo rhi b q); mid`, or nil.
func xaBeA64PpGap1Load(xs any, fpOnly any, safeMin any) any {
	if (!(pairp(xs) && pairp(alTail(xs)) && pairp(alTail(alTail(xs))))) {
		return nil
	} else {
		i0 := nth(0, xs)
		i1 := nth(1, xs)
		i2 := nth(2, xs)
		tail := alTail(alTail(alTail(xs)))
		m0 := xaBeA64PeepMemInfo(i0)
		m2 := xaBeA64PeepMemInfo(i2)
		if (!((!(m0 == nil)) &&
			(!(m2 == nil)) &&
			alEq(nth(0, m0), alSym("x")) &&
			alEq(nth(0, m2), alSym("x")) &&
			alTruthy(nth(1, m0)) &&
			alTruthy(nth(1, m2)) &&
			(nth(3, m0) == nth(3, m2)))) {
			return nil
		} else {
			r0 := nth(2, m0)
			r2 := nth(2, m2)
			b := nth(3, m0)
			o0 := nth(4, m0)
			o2 := nth(4, m2)
			fwd := (o2 == alWrap((o0 + 8)))
			rev := ((!alTruthy(fwd)) && (o0 == alWrap((o2 + 8))))
			lo := func() any { if alTruthy(fwd) { return o0 }; return o2 }()
			okAl := alAnd(alOr(fwd, func() any { return rev }), func() any { return ((lo & 7) == 0) })
			q := func() any { if alTruthy(okAl) { return alDiv(lo, 8) }; return 999 }()
			midOk := alAnd(
				okAl,
				func() any {
					return alAnd(
						(q >= -64),
						func() any {
							return alAnd(
								(q <= 63),
								func() any {
									return alAnd(
										((!alTruthy(fpOnly)) || (b == 29)),
										func() any {
											return alAnd(
												(!(r0 == r2)),
												func() any {
													return alAnd(
														(r0 < 29),
														func() any {
															return alAnd(
																(r2 < 29),
																func() any {
																	return alAnd(
																		(b < 30),
																		func() any {
																			return alAnd(
																				(!(b == 16)),
																				func() any {
																					return alAnd(
																						(!(b == 17)),
																						func() any {
																							return alAnd(
																								(!(r0 == b)),
																								func() any {
																									return alAnd(
																										(!(r2 == b)),
																										func() any {
																											return alOr(
																												xaBeA64PeepPureRegMidP(i1),
																												func() any {
																													return alAnd(
																														(b == 29),
																														func() any {
																															return alAnd(
																																(lo >= safeMin),
																																func() any {
																																	return alAnd(
																																		(lo < -16),
																																		func() any {
																																			return alAnd(
																																				func() any {
																																					__xar_case_k := alHead(i1)
																																					switch __xar_case_k {
																																					case alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"):
																																						return true
																																					default:
																																						return nil
																																					}
																																				}(),
																																				func() any {
																																					return ((nth(2, i1) < 29) && (!(nth(2, i1) == 16)) && (!(nth(2, i1) == 17)))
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
										},
									)
								},
							)
						},
					)
				},
			)
			if (!alTruthy(midOk)) {
				return nil
			} else {
				ud := xaBeA64PeepLiveUd(i1, 0, 0, nil)
				if (ud == 536870911) {
					return nil
				} else {
					u := (ud & 536870911)
					df0 := alShr(ud, 29)
					df := func() any { if (alEq(alHead(i1), alSym("movk")) && (nth(1, i1) < 29)) { return (df0 | alWrap(alShl(1, nth(1, i1)))) }; return df0 }()
					if (((u & alWrap(alShl(1, r2))) == 0) &&
						((df & alWrap(alShl(1, r2))) == 0) &&
						((df & alWrap(alShl(1, b))) == 0)) {
						rlo := func() any { if alTruthy(fwd) { return r0 }; return r2 }()
						rhi := func() any { if alTruthy(fwd) { return r2 }; return r0 }()
						return alCons(tail, []any{[]any{alSym("ldp-off"), rlo, rhi, b, q}, i1})
					} else {
						return nil
					}
				}
			}
		}
	}
}

// Scan up to `rem` straight-line prologue ops for an overwriting `(stur-x/str-x rNew 29 o1|o2)` after `(stp-off rA rB 29 q)`.
// local
func xaBeA64DfpScan(xs any, o1 any, o2 any, wmask any, seen any, rem any, prev any) any {
	if ((xs == nil) || (rem <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((alEq(op, alSym("stur-x")) || alEq(op, alSym("str-x"))) && alEqual(nth(2, ins), 29)) {
			rv := nth(1, ins)
			off := nth(3, ins)
			if (!((off & 7) == 0)) {
				return nil
			} else if (((off == o1) || (off == o2)) &&
				(alGet(seen, off) == nil) &&
				(rv < 29) &&
				(!(rv == 16)) &&
				(!(rv == 17)) &&
				((wmask & alWrap(alShl(1, rv))) == 0)) {
				return []any{off, rv, xaRevPrepend(prev, alTail(xs))}
			} else {
				return xaBeA64DfpScan(
					alTail(xs),
					o1,
					o2,
					wmask,
					alPut(seen, off, true),
					alWrap((rem - 1)),
					alCons(ins, prev),
				)
			}
		} else if (alEq(op, alSym("stp-off")) && alEqual(nth(3, ins), 29)) {
			s1 := alWrap((nth(4, ins) * 8))
			return xaBeA64DfpScan(
				alTail(xs),
				o1,
				o2,
				wmask,
				alPut(alPut(seen, s1, true), alWrap((s1 + 8)), true),
				alWrap((rem - 1)),
				alCons(ins, prev),
			)
		} else if (alEq(op, alSym("mov-rr")) && (nth(1, ins) < 29) && (nth(2, ins) < 31)) {
			return xaBeA64DfpScan(
				alTail(xs),
				o1,
				o2,
				(wmask | alWrap(alShl(1, nth(1, ins)))),
				seen,
				alWrap((rem - 1)),
				alCons(ins, prev),
			)
		} else {
			return nil
		}
	}
}

// Fold dead prologue `nil`-slot stores strictly within the initial frame setup (after `stp-pre 29 30 31 -2; mov-rr 29 31`,
// stopping permanently at the first call/branch/label so post-call `[A-CSP]` GC-slot nil scrubs are NEVER altered).
// local
func xaBeA64DfpLoop(xs any, safeMin any, mode any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (mode == 2) {
		return xaRevPrepend(acc, xs)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (mode == 0) {
			if (alEq(op, alSym("stp-pre")) &&
				alEqual(nth(1, ins), 29) &&
				alEqual(nth(2, ins), 30) &&
				alEqual(nth(3, ins), 31) &&
				pairp(alTail(xs)) &&
				alEqual(alHead(alTail(xs)), []any{alSym("mov-rr"), 29, 31})) {
				return xaBeA64DfpLoop(alTail(alTail(xs)), safeMin, 1, alCons(alHead(alTail(xs)), alCons(ins, acc)))
			} else {
				return xaBeA64DfpLoop(alTail(xs), safeMin, 0, alCons(ins, acc))
			}
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("bl"), alSym("blr"), alSym("svc"), alSym("lbl"), alSym("b"), alSym("b-far"), alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbnz"), alSym("tbz"), alSym("tbnz"), alSym("br"), alSym("ret"), alSym("brk"):
				return true
			default:
				return nil
			}
		}()) {
			return xaRevPrepend(acc, xs)
		} else if (alEq(op, alSym("stp-off")) && alEqual(nth(3, ins), 29)) {
			ra := nth(1, ins)
			rb := nth(2, ins)
			q := nth(4, ins)
			o1 := alWrap((q * 8))
			o2 := alWrap((o1 + 8))
			c1 := ((ra == 16) && (o1 >= safeMin) && (o1 < -16))
			c2 := ((rb == 16) && (o2 >= safeMin) && (o2 < -16))
			if (!(alTruthy(c1) || alTruthy(c2))) {
				return xaBeA64DfpLoop(alTail(xs), safeMin, 1, alCons(ins, acc))
			} else {
				m := xaBeA64DfpScan(
					alTail(xs),
					func() any { if alTruthy(c1) { return o1 }; return 999999 }(),
					func() any { if alTruthy(c2) { return o2 }; return 999999 }(),
					0,
					map[any]any{},
					10,
					nil,
				)
				if (m == nil) {
					return xaBeA64DfpLoop(alTail(xs), safeMin, 1, alCons(ins, acc))
				} else {
					mo := nth(0, m)
					rv := nth(1, m)
					nins := []any{
						alSym("stp-off"),
						func() any { if (mo == o1) { return rv }; return ra }(),
						func() any { if (mo == o2) { return rv }; return rb }(),
						29,
						q,
					}
					return xaBeA64DfpLoop(alCons(nins, nth(2, m)), safeMin, 1, acc)
				}
			}
		} else {
			return xaBeA64DfpLoop(alTail(xs), safeMin, 1, alCons(ins, acc))
		}
	}
}

// Run entry-prologue-only dead private frame-slot `nil`-store folding when `safe-min < -16` (preserves all post-call `[A-CSP]` scrubs).
func xaBeA64PpFoldDeadFpSt(xs any, safeMin any) any {
	if (safeMin >= -16) {
		return xs
	} else {
		return xaBeA64DfpLoop(xs, safeMin, 0, nil)
	}
}

// Build `lbl -> list-of-jump-indices` map across IR vector `v[0..n)`.
func xaBeA64CdJsrc(v any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		tgt := xaBeA64LhJmpTgt(alVecRef(v, i))
		return xaBeA64CdJsrc(
			v,
			alWrap((i + 1)),
			n,
			func() any { if (tgt == nil) { return m }; return alPut(m, tgt, alCons(i, func() any { if alHas(m, tgt) { return alGet(m, tgt) }; return nil }())) }(),
		)
	}
}

// True when instruction `ins` is a pure non-call, non-store op allowed inside a cold negative-index adjustment block.
// local
func xaBeA64CdOpOkP(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("add-r"), alSym("sub-r"), alSym("add-i"), alSym("sub-i"), alSym("cmp-r"), alSym("cmp-i"), alSym("cmn-i"), alSym("mov-rr"), alSym("ubfm"), alSym("sbfm"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("movz"), alSym("movn"):
		return true
	default:
		return nil
	}
}

// True when instruction `ins` is an unconditional terminator preventing fallthrough into the following label.
// local
func xaBeA64CdUncondP(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("b"), alSym("b-far"), alSym("ret"), alSym("br"), alSym("brk"):
		return true
	default:
		return nil
	}
}

// Walk backward from `k` (up to `rem` steps) to find the opening `(lbl clbl)` of a pure cold side-block, accumulating `(use . def)`.
// local
func xaBeA64CdScanBack(v any, k any, rem any, uM any, dM any) any {
	if ((k < 0) || (rem <= 0)) {
		return nil
	} else if alEq(alHead(alVecRef(v, k)), alSym("lbl")) {
		if ((k > 0) && alTruthy(xaBeA64CdUncondP(alVecRef(v, alWrap((k - 1)))))) {
			return []any{alHead(alTail(alVecRef(v, k))), uM, dM}
		} else {
			return nil
		}
	} else if alTruthy(xaBeA64CdOpOkP(alVecRef(v, k))) {
		ud := xaBeA64PeepLiveUd(alVecRef(v, k), 0, 0, nil)
		if (ud == 536870911) {
			return nil
		} else {
			return xaBeA64CdScanBack(
				v,
				alWrap((k - 1)),
				alWrap((rem - 1)),
				(uM | (ud & 536870911)),
				(dM | alShr(ud, 29)),
			)
		}
	} else {
		return nil
	}
}

// Verify external jump `j` targeting `ret-pos` in `[in-s..in-e]` is a single-entry pure cold diamond entered strictly
// from `[in-s..src-hi]`. Returns `(list use-m def-m ft-tgt)` or nil.
func xaBeA64ColdDiamInfo(v any, j any, n any, inS any, srcHi any, jcnt any, jsrc any) any {
	jins := alVecRef(v, j)
	jud := xaBeA64PeepLiveUd(jins, 0, 0, nil)
	sb := func() any { if (jud == 536870911) { return nil }; return xaBeA64CdScanBack(v, alWrap((j - 1)), 8, (jud & 536870911), alShr(jud, 29)) }()
	if (sb == nil) {
		return nil
	} else {
		clbl := nth(0, sb)
		srcs := func() any { if alHas(jsrc, clbl) { return alGet(jsrc, clbl) }; return nil }()
		if (!(alHas(jcnt, clbl) &&
			(alGet(jcnt, clbl) == 1) &&
			pairp(srcs) &&
			(alTail(srcs) == nil) &&
			(alHead(srcs) >= inS) &&
			(alHead(srcs) <= srcHi))) {
			return nil
		} else {
			jop := alHead(jins)
			if alEq(jop, alSym("b")) {
				return []any{nth(1, sb), nth(2, sb), nil}
			} else if ((alWrap((j + 1)) < n) && alEq(alHead(alVecRef(v, alWrap((j + 1)))), alSym("b"))) {
				return []any{nth(1, sb), nth(2, sb), alHead(alTail(alVecRef(v, alWrap((j + 1)))))}
			} else if ((alWrap((j + 2)) < n) &&
				alEq(alHead(alVecRef(v, alWrap((j + 1)))), alSym("bl")) &&
				alTruthy(xaBeA64AbTrapP(alHead(alTail(alVecRef(v, alWrap((j + 1))))))) &&
				alEq(alHead(alVecRef(v, alWrap((j + 2)))), alSym("brk"))) {
				return []any{nth(1, sb), nth(2, sb), nil}
			} else {
				return nil
			}
		}
	}
}

// Verify every jump in `js` targeting a label inside `[in-s..in-e]` is either internal or a valid pure cold diamond.
// Returns `(list extra-use extra-def extra-ex-m)` or nil.
func xaBeA64CdCheckJumps(v any, js any, n any, inS any, inE any, srcHi any, jcnt any, jsrc any, lblM any, linM any, eu any, ed any, ex any) any {
	if (js == nil) {
		return []any{eu, ed, ex}
	} else {
		j := alHead(js)
		if ((j >= inS) && (j <= inE)) {
			return xaBeA64CdCheckJumps(v, alTail(js), n, inS, inE, srcHi, jcnt, jsrc, lblM, linM, eu, ed, ex)
		} else {
			ci := xaBeA64ColdDiamInfo(v, j, n, inS, srcHi, jcnt, jsrc)
			if (ci == nil) {
				return nil
			} else {
				et := nth(2, ci)
				return xaBeA64CdCheckJumps(
					v,
					alTail(js),
					n,
					inS,
					inE,
					srcHi,
					jcnt,
					jsrc,
					lblM,
					linM,
					(eu | nth(0, ci)),
					(ed | nth(1, ci)),
					func() any { if (et == nil) { return ex }; return (ex | xaBeA64LhLiveAt(et, lblM, linM)) }(),
				)
			}
		}
	}
}

// Verify every label in `llist` inside `[h..be]` receives jumps ONLY from `[h..be]` or valid pure cold diamonds.
func xaBeA64LhCheckEntries(v any, llist any, n any, h any, be any, jcnt any, jsrc any, lblM any, linM any, eu any, ed any, ex any) any {
	if (llist == nil) {
		return []any{eu, ed, ex}
	} else {
		l := alHead(llist)
		js := func() any { if alHas(jsrc, l) { return alGet(jsrc, l) }; return nil }()
		r := xaBeA64CdCheckJumps(v, js, n, h, be, be, jcnt, jsrc, lblM, linM, eu, ed, ex)
		if (r == nil) {
			return nil
		} else {
			return xaBeA64LhCheckEntries(
				v,
				alTail(llist),
				n,
				h,
				be,
				jcnt,
				jsrc,
				lblM,
				linM,
				nth(0, r),
				nth(1, r),
				nth(2, r),
			)
		}
	}
}

// True when instruction `ins` terminates a call-free segment (allows `lbl` when verified as a cold diamond).
// local
func xaBeA64SbBarrierP(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("bl"), alSym("blr"), alSym("svc"), alSym("b"), alSym("b-far"), alSym("br"), alSym("ret"), alSym("brk"), alSym("stp-pre"), alSym("ldp-post"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("adr-str-x"):
		return true
	default:
		return nil
	}
}

// Compute OR of all `use|def` GPR masks and non-diamond conditional-branch target live-in masks across `v[i..end]`,
// including cold-diamond `use|def|exit` masks for any verified cold-diamond `(lbl ...)` inside `[i..end]`.
// local
func xaBeA64SbBusy(v any, i any, end any, n any, segS any, jcnt any, jsrc any, lblM any, linM any, mask any) any {
	if (i > end) {
		return mask
	} else {
		ins := alVecRef(v, i)
		if alEq(alHead(ins), alSym("lbl")) {
			l := alHead(alTail(ins))
			js := func() any { if alHas(jsrc, l) { return alGet(jsrc, l) }; return nil }()
			ci := xaBeA64CdCheckJumps(v, js, n, segS, end, alWrap((i - 1)), jcnt, jsrc, lblM, linM, 0, 0, 0)
			if (ci == nil) {
				return 536870911
			} else {
				return xaBeA64SbBusy(
					v,
					alWrap((i + 1)),
					end,
					n,
					segS,
					jcnt,
					jsrc,
					lblM,
					linM,
					(mask | (nth(0, ci) | (nth(1, ci) | nth(2, ci)))),
				)
			}
		} else {
			ud := xaBeA64PeepLiveUd(ins, 0, 0, nil)
			if (ud == 536870911) {
				return 536870911
			} else {
				u := (ud & 536870911)
				d0 := alShr(ud, 29)
				d := func() any { if (alEq(alHead(ins), alSym("movk")) && (nth(1, ins) < 29)) { return (d0 | alWrap(alShl(1, nth(1, ins)))) }; return d0 }()
				tgt := xaBeA64LhJmpTgt(ins)
				tm := func() any { if (tgt == nil) { return 0 }; return xaBeA64LhLiveAt(tgt, lblM, linM) }()
				return xaBeA64SbBusy(v, alWrap((i + 1)), end, n, segS, jcnt, jsrc, lblM, linM, (mask | (u | (d | tm))))
			}
		}
	}
}

// True when `base` is never written anywhere in `v[i..end]` or in any cold diamond re-entering `v[i..end]`.
// local
func xaBeA64SbBaseInvP(v any, i any, end any, n any, segS any, jcnt any, jsrc any, lblM any, linM any, base any) any {
	if (i > end) {
		return true
	} else {
		ins := alVecRef(v, i)
		if alEq(alHead(ins), alSym("lbl")) {
			l := alHead(alTail(ins))
			js := func() any { if alHas(jsrc, l) { return alGet(jsrc, l) }; return nil }()
			ci := xaBeA64CdCheckJumps(v, js, n, segS, end, alWrap((i - 1)), jcnt, jsrc, lblM, linM, 0, 0, 0)
			if ((ci == nil) || (!((nth(1, ci) & alWrap(alShl(1, base))) == 0))) {
				return nil
			} else {
				return xaBeA64SbBaseInvP(v, alWrap((i + 1)), end, n, segS, jcnt, jsrc, lblM, linM, base)
			}
		} else {
			ud := xaBeA64PeepLiveUd(ins, 0, 0, nil)
			if (ud == 536870911) {
				return nil
			} else {
				d0 := alShr(ud, 29)
				d := func() any { if (alEq(alHead(ins), alSym("movk")) && (nth(1, ins) < 29)) { return (d0 | alWrap(alShl(1, nth(1, ins)))) }; return d0 }()
				if (!((d & alWrap(alShl(1, base))) == 0)) {
					return nil
				} else {
					return xaBeA64SbBaseInvP(v, alWrap((i + 1)), end, n, segS, jcnt, jsrc, lblM, linM, base)
				}
			}
		}
	}
}

// Flush active runs matching `def-m` (`def-m < 0` flushes all) into `done` when they have `>= 2` positions.
// local
func xaBeA64SbFlush(ks any, defM any, active any, done any) any {
	if (ks == nil) {
		return alCons(active, done)
	} else {
		k := alHead(ks)
		ent := alGet(active, k)
		base := alHead(ent)
		ps := alTail(ent)
		hit := ((defM < 0) || (!((defM & alWrap(alShl(1, base))) == 0)))
		if (!alTruthy(hit)) {
			return xaBeA64SbFlush(alTail(ks), defM, active, done)
		} else {
			done1 := func() any { if (pairp(ps) && pairp(alTail(ps))) { return alCons(alCons(base, reverse(ps)), done) }; return done }()
			return xaBeA64SbFlush(alTail(ks), defM, alDel(active, k), done1)
		}
	}
}

// Scan segment `v[i..end]` collecting candidate `(op base disp)` runs `(base . asc-pos-list)`, breaking on base writes.
// local
func xaBeA64SbCollect(v any, i any, end any, n any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any, active any, done any) any {
	if (i > end) {
		return alTail(xaBeA64SbFlush(mapKeys(active), -1, active, done))
	} else {
		ins := alVecRef(v, i)
		op := alHead(ins)
		ud := xaBeA64PeepLiveUd(ins, 0, 0, nil)
		d0 := func() any { if (ud == 536870911) { return 536870911 }; return alShr(ud, 29) }()
		d := func() any { if ((!(ud == 536870911)) && alEq(op, alSym("movk")) && (nth(1, ins) < 29)) { return (d0 | alWrap(alShl(1, nth(1, ins)))) }; return d0 }()
		hit := alAnd(
			(alEq(op, alSym("add-i")) || alEq(op, alSym("sub-i"))),
			func() any {
				return alAnd(
					alEqual(nth(1, ins), 16),
					func() any {
						return alAnd(
							(nth(2, ins) < 29),
							func() any {
								return alAnd(
									(!(nth(2, ins) == 16)),
									func() any {
										return alAnd(
											(!(nth(2, ins) == 17)),
											func() any {
												return alAnd(
													(i < end),
													func() any {
														return func() any {
															nx := alVecRef(v, alWrap((i + 1)))
															return alAnd(
																xaBeA64LhRegoffOpP(alHead(nx)),
																func() any {
																	return alAnd(
																		alEqual(nth(2, nx), 16),
																		func() any {
																			return alAnd(
																				(!(alEqual(nth(3, nx), 16))),
																				func() any {
																					return alAnd(
																						((!alTruthy(xaBeA64LhRegoffStP(alHead(nx)))) || (!(alEqual(nth(1, nx), 16)))),
																						func() any {
																							return alOr(
																								alAnd(
																									func() any {
																										__xar_case_k := alHead(nx)
																										switch __xar_case_k {
																										case alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"):
																											return true
																										default:
																											return nil
																										}
																									}(),
																									func() any {
																										return alEqual(nth(1, nx), 16)
																									},
																								),
																								func() any {
																									return func() any {
																										p2 := alWrap((i + 2))
																										e2 := func() any { if (alWrap((p2 + 130)) < n) { return alWrap((p2 + 130)) }; return n }()
																										return xaBeA64PpDeadAfterP(
																											16,
																											xaBeA64LhVecTail(v, p2, e2, nil),
																											lblM,
																											linM,
																											callUseM,
																											singleRetP,
																											singleRetP,
																											rawMvP,
																											128,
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
		if alTruthy(hit) {
			base := nth(2, ins)
			disp := nth(3, ins)
			k := alCat(func() any { if alEq(op, alSym("add-i")) { return "+" }; return "-" }(), alCat(alStr(base), alCat(":", alStr(disp))))
			prev := alGet(active, k)
			ps1 := alCons(i, func() any { if (prev == nil) { return nil }; return alTail(prev) }())
			nx := alVecRef(v, alWrap((i + 1)))
			nxUd := xaBeA64PeepLiveUd(nx, 0, 0, nil)
			nxD := func() any { if (nxUd == 536870911) { return 536870911 }; return alShr(nxUd, 29) }()
			a1 := alPut(active, k, alCons(base, ps1))
			fl := xaBeA64SbFlush(mapKeys(a1), nxD, a1, done)
			return xaBeA64SbCollect(
				v,
				alWrap((i + 2)),
				end,
				n,
				lblM,
				linM,
				callUseM,
				singleRetP,
				rawMvP,
				alHead(fl),
				alTail(fl),
			)
		} else {
			fl := func() any { if (d == 0) { return alCons(active, done) }; return xaBeA64SbFlush(mapKeys(active), d, active, done) }()
			return xaBeA64SbCollect(
				v,
				alWrap((i + 1)),
				end,
				n,
				lblM,
				linM,
				callUseM,
				singleRetP,
				rawMvP,
				alHead(fl),
				alTail(fl),
			)
		}
	}
}

// Find first caller-saved GPR `r in [0..15]` not in `busy-m` and proven dead after non-empty `tail`.
// local
func xaBeA64SbFindFree(r any, busyM any, tail any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any) any {
	if ((r >= 16) || (tail == nil)) {
		return -1
	} else if (((busyM & alWrap(alShl(1, r))) == 0) &&
		alTruthy(xaBeA64PpDeadAfterP(r, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))) {
		return r
	} else {
		return xaBeA64SbFindFree(alWrap((r + 1)), busyM, tail, lblM, linM, callUseM, singleRetP, rawMvP)
	}
}

// Last element of a non-empty list `xs`.
// local
func xaBeA64SbLast(xs any) any {
	if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xaBeA64SbLast(alTail(xs))
	}
}

// Mark all subsequent run indices `ps` into `drop-m` pointing to hoisted reg `xt`.
// local
func xaBeA64SbMarkDrops(ps any, xt any, dropM any) any {
	if (ps == nil) {
		return dropM
	} else {
		return xaBeA64SbMarkDrops(alTail(ps), xt, alPut(dropM, alHead(ps), xt))
	}
}

// Assign free caller-saved GPRs `x0..x15` to collected segment runs, returning `(list first-m drop-m seg-used)`.
// local
func xaBeA64SbAssign(runs any, v any, n any, segS any, jcnt any, jsrc any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any, segUsed any, firstM any, dropM any) any {
	if (runs == nil) {
		return []any{firstM, dropM, segUsed}
	} else {
		run := alHead(runs)
		base := alHead(run)
		ps := alTail(run)
		p0 := alHead(ps)
		pl := xaBeA64SbLast(ps)
		if (!(alTruthy(xaBeA64SbBaseInvP(v, p0, pl, n, p0, jcnt, jsrc, lblM, linM, base)))) {
			return xaBeA64SbAssign(
				alTail(runs),
				v,
				n,
				segS,
				jcnt,
				jsrc,
				lblM,
				linM,
				callUseM,
				singleRetP,
				rawMvP,
				segUsed,
				firstM,
				dropM,
			)
		} else {
			busy := (segUsed | xaBeA64SbBusy(v, p0, alWrap((pl + 1)), n, p0, jcnt, jsrc, lblM, linM, 0))
			p2 := alWrap((pl + 2))
			e2 := func() any { if (alWrap((p2 + 36)) < n) { return alWrap((p2 + 36)) }; return n }()
			tail := func() any { if (p2 < n) { return xaBeA64LhVecTail(v, p2, e2, nil) }; return nil }()
			xt := xaBeA64SbFindFree(0, busy, tail, lblM, linM, callUseM, singleRetP, rawMvP)
			if (xt < 0) {
				return xaBeA64SbAssign(
					alTail(runs),
					v,
					n,
					segS,
					jcnt,
					jsrc,
					lblM,
					linM,
					callUseM,
					singleRetP,
					rawMvP,
					segUsed,
					firstM,
					dropM,
				)
			} else {
				return xaBeA64SbAssign(
					alTail(runs),
					v,
					n,
					segS,
					jcnt,
					jsrc,
					lblM,
					linM,
					callUseM,
					singleRetP,
					rawMvP,
					(segUsed | alWrap(alShl(1, xt))),
					alPut(firstM, p0, xt),
					xaBeA64SbMarkDrops(alTail(ps), xt, dropM),
				)
			}
		}
	}
}

// Find end index of the maximal barrier-free segment starting at `seg-s`, crossing only unreferenced or cold-diamond labels.
// local
func xaBeA64SbSegEnd(v any, i any, segS any, n any, jcnt any, jsrc any, lblM any, linM any) any {
	if (i >= n) {
		return alWrap((i - 1))
	} else if alTruthy(xaBeA64SbBarrierP(alVecRef(v, i))) {
		return alWrap((i - 1))
	} else if ((i > segS) && alEq(alHead(alVecRef(v, i)), alSym("lbl"))) {
		l := alHead(alTail(alVecRef(v, i)))
		js := func() any { if alHas(jsrc, l) { return alGet(jsrc, l) }; return nil }()
		if ((js == nil) ||
			(!(xaBeA64CdCheckJumps(
				v,
				js,
				n,
				segS,
				alWrap((i - 1)),
				alWrap((i - 1)),
				jcnt,
				jsrc,
				lblM,
				linM,
				0,
				0,
				0,
			) == nil))) {
			return xaBeA64SbSegEnd(v, alWrap((i + 1)), segS, n, jcnt, jsrc, lblM, linM)
		} else {
			return alWrap((i - 1))
		}
	} else {
		return xaBeA64SbSegEnd(v, alWrap((i + 1)), segS, n, jcnt, jsrc, lblM, linM)
	}
}

// Walk all call-free segments of `v[0..n)` (crossing verified cold negative-index diamonds) collecting `(first-m . drop-m)`.
// local
func xaBeA64SbWalk(v any, i any, n any, jcnt any, jsrc any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any, firstM any, dropM any) any {
	if (i >= n) {
		return alCons(firstM, dropM)
	} else if alTruthy(xaBeA64SbBarrierP(alVecRef(v, i))) {
		return xaBeA64SbWalk(
			v,
			alWrap((i + 1)),
			n,
			jcnt,
			jsrc,
			lblM,
			linM,
			callUseM,
			singleRetP,
			rawMvP,
			firstM,
			dropM,
		)
	} else {
		e := xaBeA64SbSegEnd(v, i, i, n, jcnt, jsrc, lblM, linM)
		if (alWrap((e - i)) < 3) {
			return xaBeA64SbWalk(
				v,
				alWrap((e + 1)),
				n,
				jcnt,
				jsrc,
				lblM,
				linM,
				callUseM,
				singleRetP,
				rawMvP,
				firstM,
				dropM,
			)
		} else {
			runs := xaBeA64SbCollect(v, i, e, n, lblM, linM, callUseM, singleRetP, rawMvP, map[any]any{}, nil)
			if (runs == nil) {
				return xaBeA64SbWalk(
					v,
					alWrap((e + 1)),
					n,
					jcnt,
					jsrc,
					lblM,
					linM,
					callUseM,
					singleRetP,
					rawMvP,
					firstM,
					dropM,
				)
			} else {
				as := xaBeA64SbAssign(
					runs,
					v,
					n,
					i,
					jcnt,
					jsrc,
					lblM,
					linM,
					callUseM,
					singleRetP,
					rawMvP,
					0,
					firstM,
					dropM,
				)
				return xaBeA64SbWalk(
					v,
					alWrap((e + 1)),
					n,
					jcnt,
					jsrc,
					lblM,
					linM,
					callUseM,
					singleRetP,
					rawMvP,
					nth(0, as),
					nth(1, as),
				)
			}
		}
	}
}

// Emit rewritten IR from `v[0..n)` using `(first-m, drop-m)`.
// local
func xaBeA64SbEmit(v any, i any, n any, firstM any, dropM any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := alVecRef(v, i)
		if (alHas(firstM, i) && (alWrap((i + 1)) < n)) {
			xt := alGet(firstM, i)
			nx := alVecRef(v, alWrap((i + 1)))
			return xaBeA64SbEmit(
				v,
				alWrap((i + 2)),
				n,
				firstM,
				dropM,
				alCons([]any{alHead(nx), nth(1, nx), xt, nth(3, nx), nth(4, nx)}, alCons([]any{alHead(ins), xt, nth(2, ins), nth(3, ins)}, acc)),
			)
		} else if (alHas(dropM, i) && (alWrap((i + 1)) < n)) {
			xt := alGet(dropM, i)
			nx := alVecRef(v, alWrap((i + 1)))
			return xaBeA64SbEmit(
				v,
				alWrap((i + 2)),
				n,
				firstM,
				dropM,
				alCons([]any{alHead(nx), nth(1, nx), xt, nth(3, nx), nth(4, nx)}, acc),
			)
		} else {
			return xaBeA64SbEmit(v, alWrap((i + 1)), n, firstM, dropM, alCons(ins, acc))
		}
	}
}

// Intra-segment call-free base-offset hoisting across verified cold negative-index diamonds (100% veneer-safe & GC-safe).
func xaBeA64PpHoistSegBase(ir any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any) any {
	v := xaAirListToVec(ir)
	n := alLen(v)
	if (n < 6) {
		return ir
	} else {
		ix := xaBeA64LhIndexPub(v, 0, n, map[any]any{}, map[any]any{})
		jsrc := xaBeA64CdJsrc(v, 0, n, map[any]any{})
		rw := xaBeA64SbWalk(
			v,
			0,
			n,
			alTail(ix),
			jsrc,
			lblM,
			linM,
			callUseM,
			singleRetP,
			rawMvP,
			map[any]any{},
			map[any]any{},
		)
		if (alLen(alHead(rw)) == 0) {
			return ir
		} else {
			return xaBeA64SbEmit(v, 0, n, alHead(rw), alTail(rw), nil)
		}
	}
}

// Selftest helper: run full `xa-be-a64-post-peep-ex` on synthetic IR with `safe-min = -128` and `fp-only = nil`.
// local
func xaBeA64W2Pp(ir any) any {
	return xaBeA64PostPeepEx(ir, nil, true, nil, -128, nil)
}

// Wave-2 Track B unit selftest part 1: left-shift cmp, gap-1 mul/mov/cset-add, tbz, zero-store, gap-1 ldp, rev-mov, prologue fold.
// local
func xaBeA64Wave2SelftestA() any {
	scOk := xaBeA64W2Pp(
		[]any{
			[]any{alSym("ubfm"), 3, 1, 60, 59},
			[]any{alSym("cmp-r"), 3, 2},
			[]any{alSym("bcond"), "lt", 10},
			[]any{alSym("movz"), 0, 1, 0},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 10},
			[]any{alSym("movz"), 0, 2, 0},
			[]any{alSym("ret")},
		},
	)
	scMi := xaBeA64W2Pp(
		[]any{
			[]any{alSym("ubfm"), 3, 1, 60, 59},
			[]any{alSym("cmp-r"), 3, 2},
			[]any{alSym("bcond"), "mi", 10},
			[]any{alSym("movz"), 0, 1, 0},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 10},
			[]any{alSym("movz"), 0, 2, 0},
			[]any{alSym("ret")},
		},
	)
	scLv := xaBeA64W2Pp(
		[]any{
			[]any{alSym("ubfm"), 3, 1, 60, 59},
			[]any{alSym("cmp-r"), 3, 2},
			[]any{alSym("bcond"), "lt", 10},
			[]any{alSym("movz"), 0, 1, 0},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 10},
			[]any{alSym("mov-rr"), 0, 3},
			[]any{alSym("ret")},
		},
	)
	scCs := xaBeA64W2Pp(
		[]any{
			[]any{alSym("ubfm"), 3, 1, 60, 59},
			[]any{alSym("cmp-r"), 3, 2},
			[]any{alSym("csel"), 0, 3, 2, "lt"},
			[]any{alSym("ret")},
		},
	)
	mgOk := xaBeA64W2Pp(
		[]any{
			[]any{alSym("mul"), 3, 1, 2},
			[]any{alSym("ldr-x"), 6, 7, 8},
			[]any{alSym("sub-r"), 0, 6, 3},
			[]any{alSym("ret")},
		},
	)
	mgHz := xaBeA64W2Pp(
		[]any{
			[]any{alSym("mul"), 3, 1, 2},
			[]any{alSym("ldr-x"), 1, 7, 8},
			[]any{alSym("sub-r"), 0, 6, 3},
			[]any{alSym("ret")},
		},
	)
	mvOk := xaBeA64W2Pp(
		[]any{
			[]any{alSym("mov-rr"), 3, 4},
			[]any{alSym("movz"), 9, 5, 0},
			[]any{alSym("str-rx"), 9, 3, 5, 0},
			[]any{alSym("movz"), 0, 0, 0},
			[]any{alSym("ret")},
		},
	)
	caOk := xaBeA64W2Pp(
		[]any{
			[]any{alSym("adds-r"), 0, 0, 9},
			[]any{alSym("cset"), 9, "cs"},
			[]any{alSym("add-r"), 8, 8, 10},
			[]any{alSym("add-r"), 8, 8, 9},
			[]any{alSym("add-r"), 0, 0, 8},
			[]any{alSym("ret")},
		},
	)
	tbOk := xaBeA64W2Pp(
		[]any{
			[]any{alSym("and-bm"), 3, 1, 63, 0},
			[]any{alSym("cbz"), 3, 10},
			[]any{alSym("movz"), 0, 1, 0},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 10},
			[]any{alSym("movz"), 0, 2, 0},
			[]any{alSym("ret")},
		},
	)
	tbLv := xaBeA64W2Pp(
		[]any{
			[]any{alSym("and-bm"), 3, 1, 63, 0},
			[]any{alSym("cbz"), 3, 10},
			[]any{alSym("movz"), 0, 1, 0},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 10},
			[]any{alSym("mov-rr"), 0, 3},
			[]any{alSym("ret")},
		},
	)
	zsOk := xaBeA64W2Pp(
		[]any{
			[]any{alSym("movz"), 3, 0, 0},
			[]any{alSym("str-w"), 3, 1, 4},
			[]any{alSym("movz"), 0, 0, 0},
			[]any{alSym("ret")},
		},
	)
	zsHz := xaBeA64W2Pp(
		[]any{
			[]any{alSym("movz"), 3, 0, 0},
			[]any{alSym("str-x"), 3, 3, 8},
			[]any{alSym("movz"), 0, 0, 0},
			[]any{alSym("ret")},
		},
	)
	glOk := xaBeA64PpRePair(
		[]any{
			[]any{alSym("ldr-x"), 1, 3, 0},
			[]any{alSym("movz"), 5, 7, 0},
			[]any{alSym("ldr-x"), 2, 3, 8},
			[]any{alSym("ret")},
		},
		nil,
		-128,
	)
	glMk := xaBeA64PpRePair(
		[]any{
			[]any{alSym("ldr-x"), 1, 3, 0},
			[]any{alSym("movk"), 3, 1, 16},
			[]any{alSym("ldr-x"), 2, 3, 8},
			[]any{alSym("ret")},
		},
		nil,
		-128,
	)
	glEq := xaBeA64PpRePair(
		[]any{
			[]any{alSym("ldr-x"), 1, 3, 0},
			[]any{alSym("movz"), 5, 7, 0},
			[]any{alSym("ldr-x"), 1, 3, 8},
			[]any{alSym("ret")},
		},
		nil,
		-128,
	)
	glLr := xaBeA64PpRePair(
		[]any{
			[]any{alSym("ldr-x"), 1, 30, 0},
			[]any{alSym("add-i"), 30, 30, 8},
			[]any{alSym("ldr-x"), 2, 30, 8},
			[]any{alSym("ret")},
		},
		nil,
		-128,
	)
	gsSp := xaBeA64PpRePair(
		[]any{
			[]any{alSym("str-x"), 1, 31, 0},
			[]any{alSym("ldur-x"), 2, 29, -32},
			[]any{alSym("str-x"), 2, 31, 8},
			[]any{alSym("ret")},
		},
		nil,
		-128,
	)
	rmOk := xaBeA64PpCleanRevMov(
		[]any{
			[]any{alSym("mov-rr"), 1, 2},
			[]any{alSym("mov-rr"), 2, 1},
			[]any{alSym("mov-rr"), 3, 3},
			[]any{alSym("ret")},
		},
	)
	dfOk := xaBeA64PpFoldDeadFpSt(
		[]any{
			[]any{alSym("stp-pre"), 29, 30, 31, -2},
			[]any{alSym("mov-rr"), 29, 31},
			[]any{alSym("stp-off"), 16, 19, 29, -6},
			[]any{alSym("stur-x"), 0, 29, -48},
			[]any{alSym("ret")},
		},
		-128,
	)
	dfAc := xaBeA64PpFoldDeadFpSt(
		[]any{
			[]any{alSym("stp-pre"), 29, 30, 31, -2},
			[]any{alSym("mov-rr"), 29, 31},
			[]any{alSym("bl"), "rt_b_vec_ref"},
			[]any{alSym("stp-off"), 16, 2, 29, -4},
			[]any{alSym("stur-x"), 3, 29, -32},
			[]any{alSym("ret")},
		},
		-128,
	)
	dfUa := xaBeA64PpFoldDeadFpSt(
		[]any{
			[]any{alSym("stp-pre"), 29, 30, 31, -2},
			[]any{alSym("mov-rr"), 29, 31},
			[]any{alSym("stp-off"), 16, 19, 29, -6},
			[]any{alSym("stur-x"), 5, 29, -44},
			[]any{alSym("stur-x"), 0, 29, -48},
			[]any{alSym("ret")},
		},
		-128,
	)
	fpSp := xaBeA64PpFwdFpReloads(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("stur-x"), 1, 29, -32},
			[]any{alSym("str-x"), 2, 31, 0},
			[]any{alSym("ldur-x"), 3, 29, -32},
			[]any{alSym("ret")},
		},
		-128,
	)
	fpSp2 := xaBeA64PpFwdFpReloads(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("stur-x"), 1, 29, -32},
			[]any{alSym("stp-off"), 2, 4, 31, 0},
			[]any{alSym("ldur-x"), 3, 29, -32},
			[]any{alSym("ret")},
		},
		-128,
	)
	fpUa := xaBeA64PpFwdFpReloads(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("stur-x"), 1, 29, -32},
			[]any{alSym("stur-x"), 2, 29, -28},
			[]any{alSym("ldur-x"), 3, 29, -32},
			[]any{alSym("ret")},
		},
		-128,
	)
	return alAnd(
		xaBeA64IrHasOpP(scOk, alSym("cmp-r-lsl")),
		func() any {
			return alAnd(
				(!(alTruthy(xaBeA64IrHasOpP(scMi, alSym("cmp-r-lsl"))))),
				func() any {
					return alAnd(
						(!(alTruthy(xaBeA64IrHasOpP(scLv, alSym("cmp-r-lsl"))))),
						func() any {
							return alAnd(
								(!(alTruthy(xaBeA64IrHasOpP(scCs, alSym("cmp-r-lsl"))))),
								func() any {
									return alAnd(
										xaBeA64IrHasOpP(mgOk, alSym("msub")),
										func() any {
											return alAnd(
												(!(alTruthy(xaBeA64IrHasOpP(mgHz, alSym("msub"))))),
												func() any {
													return alAnd(
														xaBeA64IrHasExactOpP(mvOk, []any{alSym("str-rx"), 9, 4, 5, 0}),
														func() any {
															return alAnd(
																xaBeA64IrHasExactOpP(caOk, []any{alSym("csinc"), 8, 8, 8, "cc"}),
																func() any {
																	return alAnd(
																		xaBeA64IrHasExactOpP(tbOk, []any{alSym("tbz"), 1, 1, 10}),
																		func() any {
																			return alAnd(
																				(!(alTruthy(xaBeA64IrHasOpP(tbLv, alSym("tbz"))))),
																				func() any {
																					return alAnd(
																						xaBeA64IrHasExactOpP(zsOk, []any{alSym("str-w"), 31, 1, 4}),
																						func() any {
																							return alAnd(
																								(!(alTruthy(xaBeA64IrHasExactOpP(zsHz, []any{alSym("str-x"), 31, 3, 8})))),
																								func() any {
																									return alAnd(
																										xaBeA64IrHasExactOpP(glOk, []any{alSym("ldp-off"), 1, 2, 3, 0}),
																										func() any {
																											return alAnd(
																												(!(alTruthy(xaBeA64IrHasOpP(glMk, alSym("ldp-off"))))),
																												func() any {
																													return alAnd(
																														(!(alTruthy(xaBeA64IrHasOpP(glEq, alSym("ldp-off"))))),
																														func() any {
																															return alAnd(
																																(!(alTruthy(xaBeA64IrHasOpP(glLr, alSym("ldp-off"))))),
																																func() any {
																																	return alAnd(
																																		(!(alTruthy(xaBeA64IrHasOpP(gsSp, alSym("stp-off"))))),
																																		func() any {
																																			return alAnd(
																																				alEqual(rmOk, []any{[]any{alSym("mov-rr"), 1, 2}, []any{alSym("ret")}}),
																																				func() any {
																																					return alAnd(
																																						xaBeA64IrHasExactOpP(dfOk, []any{alSym("stp-off"), 0, 19, 29, -6}),
																																						func() any {
																																							return alAnd(
																																								xaBeA64IrHasExactOpP(dfAc, []any{alSym("stp-off"), 16, 2, 29, -4}),
																																								func() any {
																																									return alAnd(
																																										xaBeA64IrHasExactOpP(dfUa, []any{alSym("stp-off"), 16, 19, 29, -6}),
																																										func() any {
																																											return alAnd(
																																												xaBeA64IrHasExactOpP(fpSp, []any{alSym("ldur-x"), 3, 29, -32}),
																																												func() any {
																																													return alAnd(
																																														xaBeA64IrHasExactOpP(fpSp2, []any{alSym("ldur-x"), 3, 29, -32}),
																																														func() any {
																																															return xaBeA64IrHasExactOpP(fpUa, []any{alSym("ldur-x"), 3, 29, -32})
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
}

// Wave-2 Track B unit selftest part 2: cold-diamond segment and loop base hoisting (positive + hostile-negative).
// local
func xaBeA64Wave2SelftestB() any {
	sbOk := xaBeA64W2Pp(
		[]any{
			[]any{alSym("add-i"), 16, 0, 11},
			[]any{alSym("ldr-rx"), 2, 16, 3, 0},
			[]any{alSym("cbz"), 2, 20},
			[]any{alSym("lbl"), 10},
			[]any{alSym("add-i"), 16, 0, 11},
			[]any{alSym("ldr-rx"), 4, 16, 5, 0},
			[]any{alSym("add-r"), 0, 2, 4},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 20},
			[]any{alSym("add-r"), 2, 2, 6},
			[]any{alSym("cbnz"), 2, 10},
			[]any{alSym("b"), 30},
			[]any{alSym("lbl"), 30},
			[]any{alSym("movz"), 0, 0, 0},
			[]any{alSym("ret")},
		},
	)
	sbSk := xaBeA64W2Pp(
		[]any{
			[]any{alSym("cbz"), 1, 10},
			[]any{alSym("add-i"), 16, 0, 11},
			[]any{alSym("ldr-rx"), 2, 16, 3, 0},
			[]any{alSym("lbl"), 10},
			[]any{alSym("add-i"), 16, 0, 11},
			[]any{alSym("ldr-rx"), 4, 16, 5, 0},
			[]any{alSym("add-r"), 0, 2, 4},
			[]any{alSym("ret")},
		},
	)
	sbWb := xaBeA64W2Pp(
		[]any{
			[]any{alSym("add-i"), 16, 0, 11},
			[]any{alSym("ldr-rx"), 2, 16, 3, 0},
			[]any{alSym("cbz"), 2, 20},
			[]any{alSym("lbl"), 10},
			[]any{alSym("add-i"), 16, 0, 11},
			[]any{alSym("ldr-rx"), 4, 16, 5, 0},
			[]any{alSym("add-r"), 0, 2, 4},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 20},
			[]any{alSym("add-i"), 0, 0, 8},
			[]any{alSym("b"), 10},
		},
	)
	sbFp := xaBeA64W2Pp(
		[]any{
			[]any{alSym("add-i"), 16, 0, 11},
			[]any{alSym("ldr-rd"), 16, 16, 3, 0},
			[]any{alSym("add-i"), 16, 0, 11},
			[]any{alSym("ldr-rd"), 17, 16, 5, 0},
			[]any{alSym("mov-rr"), 0, 16},
			[]any{alSym("ret")},
		},
	)
	lhCd := xaBeA64W2Pp(
		[]any{
			[]any{alSym("movz"), 9, 0, 0},
			[]any{alSym("lbl"), 1},
			[]any{alSym("cmp-r"), 9, 3},
			[]any{alSym("bcond"), "cs", 20},
			[]any{alSym("lbl"), 11},
			[]any{alSym("add-i"), 16, 0, 11},
			[]any{alSym("ldr-rx"), 2, 16, 9, 0},
			[]any{alSym("add-r"), 4, 4, 2},
			[]any{alSym("add-i"), 9, 9, 1},
			[]any{alSym("cmp-i"), 9, 100},
			[]any{alSym("bcond"), "lt", 1},
			[]any{alSym("mov-rr"), 0, 4},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 20},
			[]any{alSym("add-r"), 9, 9, 3},
			[]any{alSym("cmp-r"), 9, 3},
			[]any{alSym("bcond"), "lo", 11},
			[]any{alSym("bl"), "rt_prim_oob"},
			[]any{alSym("brk"), 0},
		},
	)
	return alAnd(
		(!(alTruthy(xaBeA64IrHasExactOpP(sbOk, []any{alSym("add-i"), 16, 0, 11})))),
		func() any {
			return alAnd(
				xaBeA64IrHasExactOpP(sbSk, []any{alSym("add-i"), 16, 0, 11}),
				func() any {
					return alAnd(
						xaBeA64IrHasExactOpP(sbWb, []any{alSym("add-i"), 16, 0, 11}),
						func() any {
							return alAnd(
								xaBeA64IrHasExactOpP(sbFp, []any{alSym("add-i"), 16, 0, 11}),
								func() any {
									return (!(alTruthy(xaBeA64IrHasExactOpP(lhCd, []any{alSym("add-i"), 16, 0, 11}))))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Run both parts of the Wave-2 Track B AArch64 unit selftest.
func xaBeA64Wave2Selftest() any {
	return alAnd(xaBeA64Wave2SelftestA(), func() any { return xaBeA64Wave2SelftestB() })
}

// Emit AArch64 VP8 32-bit big-endian bool refill (`rev w0, w0`) into MSB-aligned (x24=val, x26=bits, x23=src_p, x22=s_lim).
// local
func xaR5aVp8Refill(minb any, leof any, lbl any, acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("cmp-i"), 26, minb}, __th_1)
	__th_3 := alCons([]any{alSym("bcond"), "ge", lbl}, __th_2)
	__th_4 := alCons([]any{alSym("cmp-r"), 23, 22}, __th_3)
	__th_5 := alCons([]any{alSym("bcond"), "hi", leof}, __th_4)
	__th_6 := alCons([]any{alSym("ldr-w"), 0, 23, 0}, __th_5)
	__th_7 := alCons([]any{alSym("raw-u32"), 1522534400}, __th_6)
	__th_8 := alCons([]any{alSym("movz"), 1, 24, 0}, __th_7)
	__th_9 := alCons([]any{alSym("sub-r"), 1, 1, 26}, __th_8)
	__th_10 := alCons([]any{alSym("lslv"), 0, 0, 1}, __th_9)
	__th_11 := alCons([]any{alSym("orr-r"), 24, 24, 0}, __th_10)
	__th_12 := alCons([]any{alSym("add-i"), 26, 26, 32}, __th_11)
	__th_13 := alCons([]any{alSym("add-i"), 23, 23, 4}, __th_12)
	return alCons([]any{alSym("lbl"), lbl}, __th_13)
}

// Emit single-branch ARMv8 VP8 bool bit decode using 1-cycle `clz w1, w25` (zero stack LUTs!).
// Input: x0=prob (1..255); jumps to lzero on bit=0, falls through on bit=1. Clobbers x0, x1.
// local
func xaR5aVp8BitJ0(lzero any, lone any, acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("mul"), 0, 0, 25}, __th_1)
	__th_3 := alCons([]any{alSym("ubfm"), 0, 0, 8, 63}, __th_2)
	__th_4 := alCons([]any{alSym("ubfm"), 1, 24, 56, 63}, __th_3)
	__th_5 := alCons([]any{alSym("cmp-r"), 1, 0}, __th_4)
	__th_6 := alCons([]any{alSym("bcond"), "hi", lone}, __th_5)
	__th_7 := alCons([]any{alSym("add-i"), 25, 0, 1}, __th_6)
	__th_8 := alCons([]any{alSym("raw-u32"), 1522537249}, __th_7)
	__th_9 := alCons([]any{alSym("sub-i"), 1, 1, 24}, __th_8)
	__th_10 := alCons([]any{alSym("lslv"), 25, 25, 1}, __th_9)
	__th_11 := alCons([]any{alSym("sub-i"), 25, 25, 1}, __th_10)
	__th_12 := alCons([]any{alSym("lslv"), 24, 24, 1}, __th_11)
	__th_13 := alCons([]any{alSym("sub-r"), 26, 26, 1}, __th_12)
	__th_14 := alCons([]any{alSym("b"), lzero}, __th_13)
	__th_15 := alCons([]any{alSym("lbl"), lone}, __th_14)
	__th_16 := alCons([]any{alSym("sub-r"), 25, 25, 0}, __th_15)
	__th_17 := alCons([]any{alSym("add-i"), 0, 0, 1}, __th_16)
	__th_18 := alCons([]any{alSym("ubfm"), 0, 0, 8, 7}, __th_17)
	__th_19 := alCons([]any{alSym("sub-r"), 24, 24, 0}, __th_18)
	__th_20 := alCons([]any{alSym("raw-u32"), 1522537249}, __th_19)
	__th_21 := alCons([]any{alSym("sub-i"), 1, 1, 24}, __th_20)
	__th_22 := alCons([]any{alSym("lslv"), 25, 25, 1}, __th_21)
	__th_23 := alCons([]any{alSym("sub-i"), 25, 25, 1}, __th_22)
	__th_24 := alCons([]any{alSym("lslv"), 24, 24, 1}, __th_23)
	return alCons([]any{alSym("sub-r"), 26, 26, 1}, __th_24)
}

// Emit AArch64 whole-row VP8 Partition 0 intra-mode bool decoder `.Lr5a_vp8_p0` (`rt_r5_vp8_lpf_hw` bits16..19 == 9).
// Entry: x0=0x90000|(send<<20), x1=v8tab, x2=s_base, x3=p0_off. Writes meta[mb_w*20] into v8tab[1456..], atomic top commit!
func xaR5aVp8P0RowOnto(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_vp8_p0"}, __th_1)
	__th_3 := alCons([]any{alSym("sub-i"), 31, 31, 144}, __th_2)
	__th_4 := alCons([]any{alSym("str-x"), 19, 31, 64}, __th_3)
	__th_5 := alCons([]any{alSym("str-x"), 20, 31, 72}, __th_4)
	__th_6 := alCons([]any{alSym("str-x"), 21, 31, 80}, __th_5)
	__th_7 := alCons([]any{alSym("str-x"), 22, 31, 88}, __th_6)
	__th_8 := alCons([]any{alSym("str-x"), 23, 31, 96}, __th_7)
	__th_9 := alCons([]any{alSym("str-x"), 24, 31, 104}, __th_8)
	__th_10 := alCons([]any{alSym("str-x"), 25, 31, 112}, __th_9)
	__th_11 := alCons([]any{alSym("str-x"), 26, 31, 120}, __th_10)
	__th_12 := alCons([]any{alSym("str-x"), 27, 31, 128}, __th_11)
	__th_13 := alCons([]any{alSym("mov-rr"), 19, 1}, __th_12)
	__th_14 := alCons([]any{alSym("add-r"), 20, 1, 3}, __th_13)
	__th_15 := alCons([]any{alSym("str-x"), 2, 31, 0}, __th_14)
	__th_16 := alCons([]any{alSym("ubfm"), 0, 0, 20, 63}, __th_15)
	__th_17 := alCons([]any{alSym("add-r"), 22, 2, 0}, __th_16)
	__th_18 := alCons([]any{alSym("sub-i"), 22, 22, 4}, __th_17)
	__th_19 := alCons([]any{alSym("ldr-x"), 23, 20, 0}, __th_18)
	__th_20 := alCons([]any{alSym("add-r"), 23, 23, 2}, __th_19)
	__th_21 := alCons([]any{alSym("ldr-x"), 24, 20, 8}, __th_20)
	__th_22 := alCons([]any{alSym("ldr-x"), 25, 20, 16}, __th_21)
	__th_23 := alCons([]any{alSym("sub-i"), 25, 25, 1}, __th_22)
	__th_24 := alCons([]any{alSym("ldr-x"), 26, 20, 24}, __th_23)
	__th_25 := alCons([]any{alSym("movn"), 1, 6, 0}, __th_24)
	__th_26 := alCons([]any{alSym("cmp-r"), 26, 1}, __th_25)
	__th_27 := alCons([]any{alSym("bcond"), "ge", ".Lr5ap_shi"}, __th_26)
	__th_28 := alCons([]any{alSym("movz"), 24, 0, 0}, __th_27)
	__th_29 := alCons([]any{alSym("b"), ".Lr5ap_shd"}, __th_28)
	__th_30 := alCons([]any{alSym("lbl"), ".Lr5ap_shi"}, __th_29)
	__th_31 := alCons([]any{alSym("movz"), 1, 56, 0}, __th_30)
	__th_32 := alCons([]any{alSym("sub-r"), 1, 1, 26}, __th_31)
	__th_33 := alCons([]any{alSym("lslv"), 24, 24, 1}, __th_32)
	__th_34 := alCons([]any{alSym("lbl"), ".Lr5ap_shd"}, __th_33)
	__th_35 := alCons([]any{alSym("str-x"), 23, 31, 24}, __th_34)
	__th_36 := alCons([]any{alSym("str-x"), 24, 31, 32}, __th_35)
	__th_37 := alCons([]any{alSym("str-x"), 25, 31, 40}, __th_36)
	__th_38 := alCons([]any{alSym("str-x"), 26, 31, 48}, __th_37)
	__th_39 := alCons([]any{alSym("ldr-x"), 27, 20, 32}, __th_38)
	__th_40 := alCons([]any{alSym("ldr-x"), 0, 20, 40}, __th_39)
	__th_41 := alCons([]any{alSym("str-x"), 0, 31, 8}, __th_40)
	__th_42 := alCons([]any{alSym("str-w"), 31, 31, 60}, __th_41)
	__th_43 := alCons([]any{alSym("str-x"), 31, 31, 16}, __th_42)
	__th_44 := alCons([]any{alSym("add-i"), 21, 19, 1456}, __th_43)
	__th_45 := alCons([]any{alSym("lbl"), ".Lr5ap_mlp"}, __th_44)
	__th_46 := alCons([]any{alSym("ldr-x"), 0, 31, 16}, __th_45)
	__th_47 := alCons([]any{alSym("ldr-x"), 1, 31, 8}, __th_46)
	__th_48 := alCons([]any{alSym("cmp-r"), 0, 1}, __th_47)
	__th_49 := alCons([]any{alSym("bcond"), "hs", ".Lr5ap_ok"}, __th_48)
	__th_50 := alCons([]any{alSym("add-i"), 6, 20, 984}, __th_49)
	__th_51 := alCons([]any{alSym("ldr-rw"), 7, 6, 0, 1}, __th_50)
	__th_52 := alCons([]any{alSym("str-w"), 7, 31, 56}, __th_51)
	__th_53 := xaR5aVp8Refill(21, ".Lr5ap_eof", ".Lr5ap_rfa", __th_52)
	__th_54 := alCons([]any{alSym("movz"), 2, 0, 0}, __th_53)
	__th_55 := alCons([]any{alSym("ubfm"), 0, 27, 0, 0}, __th_54)
	__th_56 := alCons([]any{alSym("cbz"), 0, ".Lr5ap_segd"}, __th_55)
	__th_57 := alCons([]any{alSym("ubfm"), 0, 27, 16, 23}, __th_56)
	__th_58 := xaR5aVp8BitJ0(".Lr5ap_sega", ".Lr5ap_psg", __th_57)
	__th_59 := alCons([]any{alSym("ubfm"), 0, 27, 32, 39}, __th_58)
	__th_60 := alCons([]any{alSym("b"), ".Lr5ap_segb"}, __th_59)
	__th_61 := alCons([]any{alSym("lbl"), ".Lr5ap_sega"}, __th_60)
	__th_62 := alCons([]any{alSym("ubfm"), 0, 27, 24, 31}, __th_61)
	__th_63 := xaR5aVp8BitJ0(".Lr5ap_sga", ".Lr5ap_psa", __th_62)
	__th_64 := alCons([]any{alSym("movz"), 2, 1, 0}, __th_63)
	__th_65 := alCons([]any{alSym("b"), ".Lr5ap_segd"}, __th_64)
	__th_66 := alCons([]any{alSym("lbl"), ".Lr5ap_sga"}, __th_65)
	__th_67 := alCons([]any{alSym("movz"), 2, 0, 0}, __th_66)
	__th_68 := alCons([]any{alSym("b"), ".Lr5ap_segd"}, __th_67)
	__th_69 := alCons([]any{alSym("lbl"), ".Lr5ap_segb"}, __th_68)
	__th_70 := xaR5aVp8BitJ0(".Lr5ap_sgb", ".Lr5ap_psb", __th_69)
	__th_71 := alCons([]any{alSym("movz"), 2, 3, 0}, __th_70)
	__th_72 := alCons([]any{alSym("b"), ".Lr5ap_segd"}, __th_71)
	__th_73 := alCons([]any{alSym("lbl"), ".Lr5ap_sgb"}, __th_72)
	__th_74 := alCons([]any{alSym("movz"), 2, 2, 0}, __th_73)
	__th_75 := alCons([]any{alSym("lbl"), ".Lr5ap_segd"}, __th_74)
	__th_76 := alCons([]any{alSym("str-b"), 2, 21, 0}, __th_75)
	__th_77 := alCons([]any{alSym("movz"), 2, 0, 0}, __th_76)
	__th_78 := alCons([]any{alSym("ubfm"), 0, 27, 1, 1}, __th_77)
	__th_79 := alCons([]any{alSym("cbz"), 0, ".Lr5ap_skd"}, __th_78)
	__th_80 := alCons([]any{alSym("ubfm"), 0, 27, 8, 15}, __th_79)
	__th_81 := xaR5aVp8BitJ0(".Lr5ap_skz", ".Lr5ap_psk", __th_80)
	__th_82 := alCons([]any{alSym("movz"), 2, 1, 0}, __th_81)
	__th_83 := alCons([]any{alSym("b"), ".Lr5ap_skd"}, __th_82)
	__th_84 := alCons([]any{alSym("lbl"), ".Lr5ap_skz"}, __th_83)
	__th_85 := alCons([]any{alSym("movz"), 2, 0, 0}, __th_84)
	__th_86 := alCons([]any{alSym("lbl"), ".Lr5ap_skd"}, __th_85)
	__th_87 := alCons([]any{alSym("str-b"), 2, 21, 1}, __th_86)
	__th_88 := xaR5aVp8Refill(21, ".Lr5ap_eof", ".Lr5ap_rfy", __th_87)
	__th_89 := alCons([]any{alSym("movz"), 0, 145, 0}, __th_88)
	__th_90 := xaR5aVp8BitJ0(".Lr5ap_i4", ".Lr5ap_pym", __th_89)
	__th_91 := alCons([]any{alSym("str-b"), 31, 21, 2}, __th_90)
	__th_92 := alCons([]any{alSym("movz"), 0, 156, 0}, __th_91)
	__th_93 := xaR5aVp8BitJ0(".Lr5ap_yma", ".Lr5ap_pya", __th_92)
	__th_94 := alCons([]any{alSym("movz"), 0, 128, 0}, __th_93)
	__th_95 := alCons([]any{alSym("b"), ".Lr5ap_ymb"}, __th_94)
	__th_96 := alCons([]any{alSym("lbl"), ".Lr5ap_yma"}, __th_95)
	__th_97 := alCons([]any{alSym("movz"), 0, 163, 0}, __th_96)
	__th_98 := xaR5aVp8BitJ0(".Lr5ap_ymz", ".Lr5ap_pyb", __th_97)
	__th_99 := alCons([]any{alSym("movz"), 2, 2, 0}, __th_98)
	__th_100 := alCons([]any{alSym("b"), ".Lr5ap_ymst"}, __th_99)
	__th_101 := alCons([]any{alSym("lbl"), ".Lr5ap_ymz"}, __th_100)
	__th_102 := alCons([]any{alSym("movz"), 2, 0, 0}, __th_101)
	__th_103 := alCons([]any{alSym("b"), ".Lr5ap_ymst"}, __th_102)
	__th_104 := alCons([]any{alSym("lbl"), ".Lr5ap_ymb"}, __th_103)
	__th_105 := xaR5aVp8BitJ0(".Lr5ap_ymc", ".Lr5ap_pyc", __th_104)
	__th_106 := alCons([]any{alSym("movz"), 2, 1, 0}, __th_105)
	__th_107 := alCons([]any{alSym("b"), ".Lr5ap_ymst"}, __th_106)
	__th_108 := alCons([]any{alSym("lbl"), ".Lr5ap_ymc"}, __th_107)
	__th_109 := alCons([]any{alSym("movz"), 2, 3, 0}, __th_108)
	__th_110 := alCons([]any{alSym("lbl"), ".Lr5ap_ymst"}, __th_109)
	__th_111 := alCons([]any{alSym("str-b"), 2, 21, 4}, __th_110)
	__th_112 := alCons([]any{alSym("orr-r-lsl"), 2, 2, 2, 8}, __th_111)
	__th_113 := alCons([]any{alSym("orr-r-lsl"), 2, 2, 2, 16}, __th_112)
	__th_114 := alCons([]any{alSym("str-w"), 2, 31, 60}, __th_113)
	__th_115 := alCons([]any{alSym("b"), ".Lr5ap_uv"}, __th_114)
	__th_116 := alCons([]any{alSym("lbl"), ".Lr5ap_i4"}, __th_115)
	__th_117 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_116)
	__th_118 := alCons([]any{alSym("str-b"), 0, 21, 2}, __th_117)
	__th_119 := alCons([]any{alSym("movz"), 8, 0, 0}, __th_118)
	__th_120 := alCons([]any{alSym("lbl"), ".Lr5ap_blp"}, __th_119)
	__th_121 := alCons([]any{alSym("cmp-i"), 8, 16}, __th_120)
	__th_122 := alCons([]any{alSym("bcond"), "hs", ".Lr5ap_uv"}, __th_121)
	__th_123 := alCons([]any{alSym("ubfm"), 0, 8, 0, 1}, __th_122)
	__th_124 := alCons([]any{alSym("add-i"), 6, 31, 56}, __th_123)
	__th_125 := alCons([]any{alSym("ldr-rb"), 7, 6, 0, 0}, __th_124)
	__th_126 := alCons([]any{alSym("cbnz"), 0, ".Lr5ap_lmok"}, __th_125)
	__th_127 := alCons([]any{alSym("ubfm"), 1, 8, 2, 3}, __th_126)
	__th_128 := alCons([]any{alSym("add-i"), 6, 31, 60}, __th_127)
	__th_129 := alCons([]any{alSym("ldr-rb"), 9, 6, 1, 0}, __th_128)
	__th_130 := alCons([]any{alSym("lbl"), ".Lr5ap_lmok"}, __th_129)
	__th_131 := alCons([]any{alSym("add-r-lsl"), 0, 7, 7, 2}, __th_130)
	__th_132 := alCons([]any{alSym("add-r"), 0, 0, 0}, __th_131)
	__th_133 := alCons([]any{alSym("add-r"), 0, 0, 9}, __th_132)
	__th_134 := alCons([]any{alSym("add-r-lsl"), 7, 0, 0, 3}, __th_133)
	__th_135 := alCons([]any{alSym("add-r"), 7, 7, 20}, __th_134)
	__th_136 := alCons([]any{alSym("add-i"), 7, 7, 64}, __th_135)
	__th_137 := xaR5aVp8Refill(8, ".Lr5ap_eof", ".Lr5ap_rf0", __th_136)
	__th_138 := alCons([]any{alSym("ldr-b"), 0, 7, 0}, __th_137)
	__th_139 := xaR5aVp8BitJ0(".Lr5ap_bmdc", ".Lr5ap_pb0", __th_138)
	__th_140 := alCons([]any{alSym("movz"), 10, 1, 0}, __th_139)
	__th_141 := alCons([]any{alSym("lbl"), ".Lr5ap_tlp"}, __th_140)
	__th_142 := xaR5aVp8Refill(8, ".Lr5ap_eof", ".Lr5ap_rfb", __th_141)
	__th_143 := alCons([]any{alSym("ldr-rb"), 0, 7, 10, 0}, __th_142)
	__th_144 := xaR5aVp8BitJ0(".Lr5ap_bmz", ".Lr5ap_bmo", __th_143)
	__th_145 := alCons([]any{alSym("add-i"), 6, 20, 965}, __th_144)
	__th_146 := alCons([]any{alSym("add-r-lsl"), 6, 6, 10, 1}, __th_145)
	__th_147 := alCons([]any{alSym("ldr-b"), 10, 6, 0}, __th_146)
	__th_148 := alCons([]any{alSym("b"), ".Lr5ap_bmg"}, __th_147)
	__th_149 := alCons([]any{alSym("lbl"), ".Lr5ap_bmz"}, __th_148)
	__th_150 := alCons([]any{alSym("add-i"), 6, 20, 964}, __th_149)
	__th_151 := alCons([]any{alSym("add-r-lsl"), 6, 6, 10, 1}, __th_150)
	__th_152 := alCons([]any{alSym("ldr-b"), 10, 6, 0}, __th_151)
	__th_153 := alCons([]any{alSym("lbl"), ".Lr5ap_bmg"}, __th_152)
	__th_154 := alCons([]any{alSym("sbfm"), 10, 10, 0, 7}, __th_153)
	__th_155 := alCons([]any{alSym("cmp-i"), 10, 0}, __th_154)
	__th_156 := alCons([]any{alSym("bcond"), "gt", ".Lr5ap_tlp"}, __th_155)
	__th_157 := alCons([]any{alSym("sub-r"), 9, 31, 10}, __th_156)
	__th_158 := alCons([]any{alSym("b"), ".Lr5ap_bmst"}, __th_157)
	__th_159 := alCons([]any{alSym("lbl"), ".Lr5ap_bmdc"}, __th_158)
	__th_160 := alCons([]any{alSym("movz"), 9, 0, 0}, __th_159)
	__th_161 := alCons([]any{alSym("lbl"), ".Lr5ap_bmst"}, __th_160)
	__th_162 := alCons([]any{alSym("add-i"), 6, 21, 4}, __th_161)
	__th_163 := alCons([]any{alSym("str-rb"), 9, 6, 8, 0}, __th_162)
	__th_164 := alCons([]any{alSym("ubfm"), 0, 8, 0, 1}, __th_163)
	__th_165 := alCons([]any{alSym("add-i"), 6, 31, 56}, __th_164)
	__th_166 := alCons([]any{alSym("str-rb"), 9, 6, 0, 0}, __th_165)
	__th_167 := alCons([]any{alSym("cmp-i"), 0, 3}, __th_166)
	__th_168 := alCons([]any{alSym("bcond"), "ne", ".Lr5ap_bnx"}, __th_167)
	__th_169 := alCons([]any{alSym("ubfm"), 1, 8, 2, 3}, __th_168)
	__th_170 := alCons([]any{alSym("add-i"), 6, 31, 60}, __th_169)
	__th_171 := alCons([]any{alSym("str-rb"), 9, 6, 1, 0}, __th_170)
	__th_172 := alCons([]any{alSym("lbl"), ".Lr5ap_bnx"}, __th_171)
	__th_173 := alCons([]any{alSym("add-i"), 8, 8, 1}, __th_172)
	__th_174 := alCons([]any{alSym("b"), ".Lr5ap_blp"}, __th_173)
	__th_175 := alCons([]any{alSym("lbl"), ".Lr5ap_uv"}, __th_174)
	__th_176 := xaR5aVp8Refill(21, ".Lr5ap_eof", ".Lr5ap_rfc", __th_175)
	__th_177 := alCons([]any{alSym("movz"), 0, 142, 0}, __th_176)
	__th_178 := xaR5aVp8BitJ0(".Lr5ap_uvz", ".Lr5ap_pua", __th_177)
	__th_179 := alCons([]any{alSym("movz"), 0, 114, 0}, __th_178)
	__th_180 := xaR5aVp8BitJ0(".Lr5ap_uvv", ".Lr5ap_pub", __th_179)
	__th_181 := alCons([]any{alSym("movz"), 0, 183, 0}, __th_180)
	__th_182 := xaR5aVp8BitJ0(".Lr5ap_uvh", ".Lr5ap_puc", __th_181)
	__th_183 := alCons([]any{alSym("movz"), 2, 1, 0}, __th_182)
	__th_184 := alCons([]any{alSym("b"), ".Lr5ap_uvst"}, __th_183)
	__th_185 := alCons([]any{alSym("lbl"), ".Lr5ap_uvz"}, __th_184)
	__th_186 := alCons([]any{alSym("movz"), 2, 0, 0}, __th_185)
	__th_187 := alCons([]any{alSym("b"), ".Lr5ap_uvst"}, __th_186)
	__th_188 := alCons([]any{alSym("lbl"), ".Lr5ap_uvv"}, __th_187)
	__th_189 := alCons([]any{alSym("movz"), 2, 2, 0}, __th_188)
	__th_190 := alCons([]any{alSym("b"), ".Lr5ap_uvst"}, __th_189)
	__th_191 := alCons([]any{alSym("lbl"), ".Lr5ap_uvh"}, __th_190)
	__th_192 := alCons([]any{alSym("movz"), 2, 3, 0}, __th_191)
	__th_193 := alCons([]any{alSym("lbl"), ".Lr5ap_uvst"}, __th_192)
	__th_194 := alCons([]any{alSym("str-b"), 2, 21, 3}, __th_193)
	__th_195 := alCons([]any{alSym("add-i"), 21, 21, 20}, __th_194)
	__th_196 := alCons([]any{alSym("ldr-x"), 0, 31, 16}, __th_195)
	__th_197 := alCons([]any{alSym("add-i"), 0, 0, 1}, __th_196)
	__th_198 := alCons([]any{alSym("str-x"), 0, 31, 16}, __th_197)
	__th_199 := alCons([]any{alSym("b"), ".Lr5ap_mlp"}, __th_198)
	__th_200 := alCons([]any{alSym("lbl"), ".Lr5ap_eof"}, __th_199)
	__th_201 := alCons([]any{alSym("ldr-x"), 23, 31, 24}, __th_200)
	__th_202 := alCons([]any{alSym("ldr-x"), 24, 31, 32}, __th_201)
	__th_203 := alCons([]any{alSym("ldr-x"), 25, 31, 40}, __th_202)
	__th_204 := alCons([]any{alSym("ldr-x"), 26, 31, 48}, __th_203)
	__th_205 := alCons([]any{alSym("movz"), 7, 2, 0}, __th_204)
	__th_206 := alCons([]any{alSym("b"), ".Lr5ap_fin"}, __th_205)
	__th_207 := alCons([]any{alSym("lbl"), ".Lr5ap_ok"}, __th_206)
	__th_208 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_207)
	__th_209 := alCons([]any{alSym("ldr-x"), 1, 31, 8}, __th_208)
	__th_210 := alCons([]any{alSym("add-i"), 6, 19, 1456}, __th_209)
	__th_211 := alCons([]any{alSym("add-i"), 8, 20, 984}, __th_210)
	__th_212 := alCons([]any{alSym("lbl"), ".Lr5ap_cmtlp"}, __th_211)
	__th_213 := alCons([]any{alSym("cmp-r"), 0, 1}, __th_212)
	__th_214 := alCons([]any{alSym("bcond"), "hs", ".Lr5ap_cmtdn"}, __th_213)
	__th_215 := alCons([]any{alSym("ldr-b"), 2, 6, 2}, __th_214)
	__th_216 := alCons([]any{alSym("cbnz"), 2, ".Lr5ap_cmti"}, __th_215)
	__th_217 := alCons([]any{alSym("ldr-b"), 2, 6, 4}, __th_216)
	__th_218 := alCons([]any{alSym("orr-r-lsl"), 2, 2, 2, 8}, __th_217)
	__th_219 := alCons([]any{alSym("orr-r-lsl"), 2, 2, 2, 16}, __th_218)
	__th_220 := alCons([]any{alSym("b"), ".Lr5ap_cmtst"}, __th_219)
	__th_221 := alCons([]any{alSym("lbl"), ".Lr5ap_cmti"}, __th_220)
	__th_222 := alCons([]any{alSym("ldr-w"), 2, 6, 16}, __th_221)
	__th_223 := alCons([]any{alSym("lbl"), ".Lr5ap_cmtst"}, __th_222)
	__th_224 := alCons([]any{alSym("str-w"), 2, 8, 0}, __th_223)
	__th_225 := alCons([]any{alSym("add-i"), 6, 6, 20}, __th_224)
	__th_226 := alCons([]any{alSym("add-i"), 8, 8, 4}, __th_225)
	__th_227 := alCons([]any{alSym("add-i"), 0, 0, 1}, __th_226)
	__th_228 := alCons([]any{alSym("b"), ".Lr5ap_cmtlp"}, __th_227)
	__th_229 := alCons([]any{alSym("lbl"), ".Lr5ap_cmtdn"}, __th_228)
	__th_230 := alCons([]any{alSym("movz"), 7, 1, 0}, __th_229)
	__th_231 := alCons([]any{alSym("lbl"), ".Lr5ap_fin"}, __th_230)
	__th_232 := alCons([]any{alSym("movn"), 1, 6, 0}, __th_231)
	__th_233 := alCons([]any{alSym("cmp-r"), 26, 1}, __th_232)
	__th_234 := alCons([]any{alSym("bcond"), "ge", ".Lr5ap_sho"}, __th_233)
	__th_235 := alCons([]any{alSym("movz"), 24, 0, 0}, __th_234)
	__th_236 := alCons([]any{alSym("b"), ".Lr5ap_shod"}, __th_235)
	__th_237 := alCons([]any{alSym("lbl"), ".Lr5ap_sho"}, __th_236)
	__th_238 := alCons([]any{alSym("movz"), 1, 56, 0}, __th_237)
	__th_239 := alCons([]any{alSym("sub-r"), 1, 1, 26}, __th_238)
	__th_240 := alCons([]any{alSym("lsrv"), 24, 24, 1}, __th_239)
	__th_241 := alCons([]any{alSym("lbl"), ".Lr5ap_shod"}, __th_240)
	__th_242 := alCons([]any{alSym("ldr-x"), 2, 31, 0}, __th_241)
	__th_243 := alCons([]any{alSym("sub-r"), 23, 23, 2}, __th_242)
	__th_244 := alCons([]any{alSym("add-i"), 25, 25, 1}, __th_243)
	__th_245 := alCons([]any{alSym("str-x"), 23, 20, 0}, __th_244)
	__th_246 := alCons([]any{alSym("str-x"), 24, 20, 8}, __th_245)
	__th_247 := alCons([]any{alSym("str-x"), 25, 20, 16}, __th_246)
	__th_248 := alCons([]any{alSym("str-x"), 26, 20, 24}, __th_247)
	__th_249 := alCons([]any{alSym("str-x"), 7, 20, 56}, __th_248)
	__th_250 := alCons([]any{alSym("ldr-x"), 19, 31, 64}, __th_249)
	__th_251 := alCons([]any{alSym("ldr-x"), 20, 31, 72}, __th_250)
	__th_252 := alCons([]any{alSym("ldr-x"), 21, 31, 80}, __th_251)
	__th_253 := alCons([]any{alSym("ldr-x"), 22, 31, 88}, __th_252)
	__th_254 := alCons([]any{alSym("ldr-x"), 23, 31, 96}, __th_253)
	__th_255 := alCons([]any{alSym("ldr-x"), 24, 31, 104}, __th_254)
	__th_256 := alCons([]any{alSym("ldr-x"), 25, 31, 112}, __th_255)
	__th_257 := alCons([]any{alSym("ldr-x"), 26, 31, 120}, __th_256)
	__th_258 := alCons([]any{alSym("ldr-x"), 27, 31, 128}, __th_257)
	__th_259 := alCons([]any{alSym("add-i"), 31, 31, 144}, __th_258)
	__th_260 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_259)
	return alCons([]any{alSym("b"), ".Lr5l_exit"}, __th_260)
}

// Emit AArch64 whole-plane / sliding-window VP8 NEON LPF `.Lr5a_vp8_lpfp` (`rt_r5_vp8_lpf_hw` bits16..19 == 11).
// Calls `.Lr5l_sub` directly in registers (0 AIR FFI overhead per edge!), supports is_y=0/1 and paired U+V!
// Entry: x0=0xB0000|(is_y<<20)|(mbw<<21)|(rows<<32)|(ft<<43)|(paired<<44), x1=base_p, x2=stride, x3=mp_b.
func xaR5aVp8LpfPlaneOnto(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_vp8_lpfp"}, __th_1)
	__th_3 := alCons([]any{alSym("sub-i"), 31, 31, 128}, __th_2)
	__th_4 := alCons([]any{alSym("str-x"), 19, 31, 32}, __th_3)
	__th_5 := alCons([]any{alSym("str-x"), 20, 31, 40}, __th_4)
	__th_6 := alCons([]any{alSym("str-x"), 21, 31, 48}, __th_5)
	__th_7 := alCons([]any{alSym("str-x"), 22, 31, 56}, __th_6)
	__th_8 := alCons([]any{alSym("str-x"), 23, 31, 64}, __th_7)
	__th_9 := alCons([]any{alSym("str-x"), 24, 31, 72}, __th_8)
	__th_10 := alCons([]any{alSym("str-x"), 25, 31, 80}, __th_9)
	__th_11 := alCons([]any{alSym("str-x"), 26, 31, 88}, __th_10)
	__th_12 := alCons([]any{alSym("str-x"), 27, 31, 96}, __th_11)
	__th_13 := alCons([]any{alSym("str-x"), 30, 31, 104}, __th_12)
	__th_14 := alCons([]any{alSym("mov-rr"), 19, 1}, __th_13)
	__th_15 := alCons([]any{alSym("mov-rr"), 20, 2}, __th_14)
	__th_16 := alCons([]any{alSym("mov-rr"), 21, 3}, __th_15)
	__th_17 := alCons([]any{alSym("ubfm"), 22, 0, 20, 20}, __th_16)
	__th_18 := alCons([]any{alSym("add-i"), 22, 22, 1}, __th_17)
	__th_19 := alCons([]any{alSym("ubfm"), 22, 22, 61, 60}, __th_18)
	__th_20 := alCons([]any{alSym("ubfm"), 23, 0, 21, 31}, __th_19)
	__th_21 := alCons([]any{alSym("ubfm"), 24, 0, 32, 42}, __th_20)
	__th_22 := alCons([]any{alSym("ubfm"), 25, 0, 43, 43}, __th_21)
	__th_23 := alCons([]any{alSym("ubfm"), 26, 0, 44, 44}, __th_22)
	__th_24 := alCons([]any{alSym("add-i"), 26, 26, 1}, __th_23)
	__th_25 := alCons([]any{alSym("movz"), 27, 0, 0}, __th_24)
	__th_26 := alCons([]any{alSym("lbl"), ".Lr5alp_pl"}, __th_25)
	__th_27 := alCons([]any{alSym("cmp-r"), 27, 26}, __th_26)
	__th_28 := alCons([]any{alSym("bcond"), "hs", ".Lr5alp_dn"}, __th_27)
	__th_29 := alCons([]any{alSym("mul"), 6, 22, 20}, __th_28)
	__th_30 := alCons([]any{alSym("add-r-lsl"), 7, 6, 6, 1}, __th_29)
	__th_31 := alCons([]any{alSym("mul"), 7, 7, 27}, __th_30)
	__th_32 := alCons([]any{alSym("add-r"), 7, 19, 7}, __th_31)
	__th_33 := alCons([]any{alSym("str-x"), 7, 31, 0}, __th_32)
	__th_34 := alCons([]any{alSym("str-x"), 31, 31, 8}, __th_33)
	__th_35 := alCons([]any{alSym("lbl"), ".Lr5alp_ylp"}, __th_34)
	__th_36 := alCons([]any{alSym("ldr-x"), 6, 31, 8}, __th_35)
	__th_37 := alCons([]any{alSym("cmp-r"), 6, 24}, __th_36)
	__th_38 := alCons([]any{alSym("bcond"), "hs", ".Lr5alp_pnx"}, __th_37)
	__th_39 := alCons([]any{alSym("mul"), 7, 22, 20}, __th_38)
	__th_40 := alCons([]any{alSym("mul"), 7, 7, 6}, __th_39)
	__th_41 := alCons([]any{alSym("ldr-x"), 8, 31, 0}, __th_40)
	__th_42 := alCons([]any{alSym("add-r"), 8, 8, 7}, __th_41)
	__th_43 := alCons([]any{alSym("str-x"), 8, 31, 16}, __th_42)
	__th_44 := alCons([]any{alSym("str-x"), 31, 31, 24}, __th_43)
	__th_45 := alCons([]any{alSym("lbl"), ".Lr5alp_xlp"}, __th_44)
	__th_46 := alCons([]any{alSym("ldr-x"), 6, 31, 24}, __th_45)
	__th_47 := alCons([]any{alSym("cmp-r"), 6, 23}, __th_46)
	__th_48 := alCons([]any{alSym("bcond"), "hs", ".Lr5alp_ynx"}, __th_47)
	__th_49 := alCons([]any{alSym("ldr-x"), 7, 31, 8}, __th_48)
	__th_50 := alCons([]any{alSym("mul"), 7, 7, 23}, __th_49)
	__th_51 := alCons([]any{alSym("add-r"), 7, 7, 6}, __th_50)
	__th_52 := alCons([]any{alSym("ubfm"), 7, 7, 62, 61}, __th_51)
	__th_53 := alCons([]any{alSym("add-r"), 7, 21, 7}, __th_52)
	__th_54 := alCons([]any{alSym("ldr-b"), 8, 7, 0}, __th_53)
	__th_55 := alCons([]any{alSym("cbz"), 8, ".Lr5alp_xnx"}, __th_54)
	__th_56 := alCons([]any{alSym("ldr-b"), 9, 7, 1}, __th_55)
	__th_57 := alCons([]any{alSym("ldr-b"), 10, 7, 2}, __th_56)
	__th_58 := alCons([]any{alSym("ldr-b"), 11, 7, 3}, __th_57)
	__th_59 := alCons([]any{alSym("add-r-lsl"), 12, 9, 8, 1}, __th_58)
	__th_60 := alCons([]any{alSym("ubfm"), 13, 12, 48, 47}, __th_59)
	__th_61 := alCons([]any{alSym("orr-r-lsl"), 13, 13, 9, 8}, __th_60)
	__th_62 := alCons([]any{alSym("orr-r"), 13, 13, 10}, __th_61)
	__th_63 := alCons([]any{alSym("add-i"), 12, 12, 4}, __th_62)
	__th_64 := alCons([]any{alSym("ubfm"), 14, 12, 48, 47}, __th_63)
	__th_65 := alCons([]any{alSym("orr-r-lsl"), 14, 14, 9, 8}, __th_64)
	__th_66 := alCons([]any{alSym("orr-r"), 14, 14, 10}, __th_65)
	__th_67 := alCons([]any{alSym("ldr-x"), 15, 31, 16}, __th_66)
	__th_68 := alCons([]any{alSym("mul"), 6, 6, 22}, __th_67)
	__th_69 := alCons([]any{alSym("add-r"), 15, 15, 6}, __th_68)
	__th_70 := alCons([]any{alSym("str-x"), 15, 31, 112}, __th_69)
	__th_71 := alCons([]any{alSym("orr-r-lsl"), 13, 13, 14, 24}, __th_70)
	__th_72 := alCons([]any{alSym("orr-r-lsl"), 13, 13, 11, 48}, __th_71)
	__th_73 := alCons([]any{alSym("str-x"), 13, 31, 120}, __th_72)
	__th_74 := alCons([]any{alSym("ldr-x"), 6, 31, 24}, __th_73)
	__th_75 := alCons([]any{alSym("cbz"), 6, ".Lr5alp_vi"}, __th_74)
	__th_76 := alCons([]any{alSym("ubfm"), 0, 22, 60, 59}, __th_75)
	__th_77 := alCons([]any{alSym("add-i"), 0, 0, 1}, __th_76)
	__th_78 := alCons([]any{alSym("mov-rr"), 1, 15}, __th_77)
	__th_79 := alCons([]any{alSym("mov-rr"), 2, 20}, __th_78)
	__th_80 := alCons([]any{alSym("mov-rr"), 3, 14}, __th_79)
	__th_81 := alCons([]any{alSym("bl"), ".Lr5l_sub"}, __th_80)
	__th_82 := alCons([]any{alSym("lbl"), ".Lr5alp_vi"}, __th_81)
	__th_83 := alCons([]any{alSym("ldr-x"), 13, 31, 120}, __th_82)
	__th_84 := alCons([]any{alSym("ubfm"), 11, 13, 48, 55}, __th_83)
	__th_85 := alCons([]any{alSym("cbnz"), 11, ".Lr5alp_hm"}, __th_84)
	__th_86 := alCons([]any{alSym("ubfm"), 0, 22, 60, 59}, __th_85)
	__th_87 := alCons([]any{alSym("add-i"), 0, 0, 3}, __th_86)
	__th_88 := alCons([]any{alSym("ldr-x"), 1, 31, 112}, __th_87)
	__th_89 := alCons([]any{alSym("add-i"), 1, 1, 4}, __th_88)
	__th_90 := alCons([]any{alSym("mov-rr"), 2, 20}, __th_89)
	__th_91 := alCons([]any{alSym("ubfm"), 3, 13, 0, 23}, __th_90)
	__th_92 := alCons([]any{alSym("bl"), ".Lr5l_sub"}, __th_91)
	__th_93 := alCons([]any{alSym("cmp-i"), 22, 16}, __th_92)
	__th_94 := alCons([]any{alSym("bcond"), "ne", ".Lr5alp_hm"}, __th_93)
	__th_95 := alCons([]any{alSym("ubfm"), 0, 22, 60, 59}, __th_94)
	__th_96 := alCons([]any{alSym("add-i"), 0, 0, 3}, __th_95)
	__th_97 := alCons([]any{alSym("ldr-x"), 1, 31, 112}, __th_96)
	__th_98 := alCons([]any{alSym("add-i"), 1, 1, 8}, __th_97)
	__th_99 := alCons([]any{alSym("mov-rr"), 2, 20}, __th_98)
	__th_100 := alCons([]any{alSym("ldr-x"), 3, 31, 120}, __th_99)
	__th_101 := alCons([]any{alSym("ubfm"), 3, 3, 0, 23}, __th_100)
	__th_102 := alCons([]any{alSym("bl"), ".Lr5l_sub"}, __th_101)
	__th_103 := alCons([]any{alSym("ubfm"), 0, 22, 60, 59}, __th_102)
	__th_104 := alCons([]any{alSym("add-i"), 0, 0, 3}, __th_103)
	__th_105 := alCons([]any{alSym("ldr-x"), 1, 31, 112}, __th_104)
	__th_106 := alCons([]any{alSym("add-i"), 1, 1, 12}, __th_105)
	__th_107 := alCons([]any{alSym("mov-rr"), 2, 20}, __th_106)
	__th_108 := alCons([]any{alSym("ldr-x"), 3, 31, 120}, __th_107)
	__th_109 := alCons([]any{alSym("ubfm"), 3, 3, 0, 23}, __th_108)
	__th_110 := alCons([]any{alSym("bl"), ".Lr5l_sub"}, __th_109)
	__th_111 := alCons([]any{alSym("lbl"), ".Lr5alp_hm"}, __th_110)
	__th_112 := alCons([]any{alSym("ldr-x"), 6, 31, 8}, __th_111)
	__th_113 := alCons([]any{alSym("orr-r"), 6, 6, 25}, __th_112)
	__th_114 := alCons([]any{alSym("cbz"), 6, ".Lr5alp_hi"}, __th_113)
	__th_115 := alCons([]any{alSym("ubfm"), 0, 22, 60, 59}, __th_114)
	__th_116 := alCons([]any{alSym("ldr-x"), 1, 31, 112}, __th_115)
	__th_117 := alCons([]any{alSym("mov-rr"), 2, 20}, __th_116)
	__th_118 := alCons([]any{alSym("ldr-x"), 3, 31, 120}, __th_117)
	__th_119 := alCons([]any{alSym("ubfm"), 3, 3, 24, 47}, __th_118)
	__th_120 := alCons([]any{alSym("bl"), ".Lr5l_sub"}, __th_119)
	__th_121 := alCons([]any{alSym("lbl"), ".Lr5alp_hi"}, __th_120)
	__th_122 := alCons([]any{alSym("ldr-x"), 13, 31, 120}, __th_121)
	__th_123 := alCons([]any{alSym("ubfm"), 11, 13, 48, 55}, __th_122)
	__th_124 := alCons([]any{alSym("cbnz"), 11, ".Lr5alp_xnx"}, __th_123)
	__th_125 := alCons([]any{alSym("ubfm"), 0, 22, 60, 59}, __th_124)
	__th_126 := alCons([]any{alSym("add-i"), 0, 0, 2}, __th_125)
	__th_127 := alCons([]any{alSym("ldr-x"), 1, 31, 112}, __th_126)
	__th_128 := alCons([]any{alSym("add-r-lsl"), 1, 1, 20, 2}, __th_127)
	__th_129 := alCons([]any{alSym("mov-rr"), 2, 20}, __th_128)
	__th_130 := alCons([]any{alSym("ubfm"), 3, 13, 0, 23}, __th_129)
	__th_131 := alCons([]any{alSym("bl"), ".Lr5l_sub"}, __th_130)
	__th_132 := alCons([]any{alSym("cmp-i"), 22, 16}, __th_131)
	__th_133 := alCons([]any{alSym("bcond"), "ne", ".Lr5alp_xnx"}, __th_132)
	__th_134 := alCons([]any{alSym("ubfm"), 0, 22, 60, 59}, __th_133)
	__th_135 := alCons([]any{alSym("add-i"), 0, 0, 2}, __th_134)
	__th_136 := alCons([]any{alSym("ldr-x"), 1, 31, 112}, __th_135)
	__th_137 := alCons([]any{alSym("add-r-lsl"), 1, 1, 20, 3}, __th_136)
	__th_138 := alCons([]any{alSym("mov-rr"), 2, 20}, __th_137)
	__th_139 := alCons([]any{alSym("ldr-x"), 3, 31, 120}, __th_138)
	__th_140 := alCons([]any{alSym("ubfm"), 3, 3, 0, 23}, __th_139)
	__th_141 := alCons([]any{alSym("bl"), ".Lr5l_sub"}, __th_140)
	__th_142 := alCons([]any{alSym("ubfm"), 0, 22, 60, 59}, __th_141)
	__th_143 := alCons([]any{alSym("add-i"), 0, 0, 2}, __th_142)
	__th_144 := alCons([]any{alSym("ldr-x"), 1, 31, 112}, __th_143)
	__th_145 := alCons([]any{alSym("add-r-lsl"), 1, 1, 20, 3}, __th_144)
	__th_146 := alCons([]any{alSym("add-r-lsl"), 1, 1, 20, 2}, __th_145)
	__th_147 := alCons([]any{alSym("mov-rr"), 2, 20}, __th_146)
	__th_148 := alCons([]any{alSym("ldr-x"), 3, 31, 120}, __th_147)
	__th_149 := alCons([]any{alSym("ubfm"), 3, 3, 0, 23}, __th_148)
	__th_150 := alCons([]any{alSym("bl"), ".Lr5l_sub"}, __th_149)
	__th_151 := alCons([]any{alSym("lbl"), ".Lr5alp_xnx"}, __th_150)
	__th_152 := alCons([]any{alSym("ldr-x"), 6, 31, 24}, __th_151)
	__th_153 := alCons([]any{alSym("add-i"), 6, 6, 1}, __th_152)
	__th_154 := alCons([]any{alSym("str-x"), 6, 31, 24}, __th_153)
	__th_155 := alCons([]any{alSym("b"), ".Lr5alp_xlp"}, __th_154)
	__th_156 := alCons([]any{alSym("lbl"), ".Lr5alp_ynx"}, __th_155)
	__th_157 := alCons([]any{alSym("ldr-x"), 6, 31, 8}, __th_156)
	__th_158 := alCons([]any{alSym("add-i"), 6, 6, 1}, __th_157)
	__th_159 := alCons([]any{alSym("str-x"), 6, 31, 8}, __th_158)
	__th_160 := alCons([]any{alSym("b"), ".Lr5alp_ylp"}, __th_159)
	__th_161 := alCons([]any{alSym("lbl"), ".Lr5alp_pnx"}, __th_160)
	__th_162 := alCons([]any{alSym("add-i"), 27, 27, 1}, __th_161)
	__th_163 := alCons([]any{alSym("b"), ".Lr5alp_pl"}, __th_162)
	__th_164 := alCons([]any{alSym("lbl"), ".Lr5alp_dn"}, __th_163)
	__th_165 := alCons([]any{alSym("ldr-x"), 19, 31, 32}, __th_164)
	__th_166 := alCons([]any{alSym("ldr-x"), 20, 31, 40}, __th_165)
	__th_167 := alCons([]any{alSym("ldr-x"), 21, 31, 48}, __th_166)
	__th_168 := alCons([]any{alSym("ldr-x"), 22, 31, 56}, __th_167)
	__th_169 := alCons([]any{alSym("ldr-x"), 23, 31, 64}, __th_168)
	__th_170 := alCons([]any{alSym("ldr-x"), 24, 31, 72}, __th_169)
	__th_171 := alCons([]any{alSym("ldr-x"), 25, 31, 80}, __th_170)
	__th_172 := alCons([]any{alSym("ldr-x"), 26, 31, 88}, __th_171)
	__th_173 := alCons([]any{alSym("ldr-x"), 27, 31, 96}, __th_172)
	__th_174 := alCons([]any{alSym("ldr-x"), 30, 31, 104}, __th_173)
	__th_175 := alCons([]any{alSym("add-i"), 31, 31, 128}, __th_174)
	__th_176 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_175)
	return alCons([]any{alSym("b"), ".Lr5l_exit"}, __th_176)
}

// Emit branchless ARMv8 VP8 bool bit decode returning 0/1 in x2 using 1-cycle `clz w1, w25`. Clobbers x0, x1, x2, x6.
// local
func xaR5aVp8BoolVal(pfx any, acc any) any {
	lo := alCat(pfx, "_o")
	ld := alCat(pfx, "_d")
	__th_1 := acc
	__th_2 := alCons([]any{alSym("mul"), 0, 0, 25}, __th_1)
	__th_3 := alCons([]any{alSym("ubfm"), 0, 0, 8, 63}, __th_2)
	__th_4 := alCons([]any{alSym("ubfm"), 1, 24, 56, 63}, __th_3)
	__th_5 := alCons([]any{alSym("cmp-r"), 1, 0}, __th_4)
	__th_6 := alCons([]any{alSym("bcond"), "hi", lo}, __th_5)
	__th_7 := alCons([]any{alSym("add-i"), 25, 0, 1}, __th_6)
	__th_8 := alCons([]any{alSym("movz"), 2, 0, 0}, __th_7)
	__th_9 := alCons([]any{alSym("b"), ld}, __th_8)
	__th_10 := alCons([]any{alSym("lbl"), lo}, __th_9)
	__th_11 := alCons([]any{alSym("sub-r"), 25, 25, 0}, __th_10)
	__th_12 := alCons([]any{alSym("add-i"), 0, 0, 1}, __th_11)
	__th_13 := alCons([]any{alSym("ubfm"), 0, 0, 8, 7}, __th_12)
	__th_14 := alCons([]any{alSym("sub-r"), 24, 24, 0}, __th_13)
	__th_15 := alCons([]any{alSym("movz"), 2, 1, 0}, __th_14)
	__th_16 := alCons([]any{alSym("lbl"), ld}, __th_15)
	__th_17 := alCons([]any{alSym("raw-u32"), 1522537249}, __th_16)
	__th_18 := alCons([]any{alSym("sub-i"), 1, 1, 24}, __th_17)
	__th_19 := alCons([]any{alSym("lslv"), 25, 25, 1}, __th_18)
	__th_20 := alCons([]any{alSym("sub-i"), 25, 25, 1}, __th_19)
	__th_21 := alCons([]any{alSym("lslv"), 24, 24, 1}, __th_20)
	return alCons([]any{alSym("sub-r"), 26, 26, 1}, __th_21)
}

// Emit exact RFC 6386 single-block VP8 token decoder `.Lr5a_vf_dec` (called by branch from Lr5a_vp8_res).
// Inputs: x8=first_k(0/1), x9=ctx*11, x10=probs_base, x20=v8tab, x22=s_lim, x23=src_p, x24=val, x25=rng_m1, x26=bits.
// Stack [sp+120]=cptr, [sp+128]=dq_dc, [sp+136]=dq_ac. Returns eob in x8 via `.Lr5a_vf_bret` (or jumps `.Lr5a_vf_eof`).
// local
func xaR5aVp8DecBlk(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_vf_dec"}, __th_1)
	__th_3 := xaR5aVp8Refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rff", __th_2)
	__th_4 := alCons([]any{alSym("add-i"), 7, 20, 1328}, __th_3)
	__th_5 := alCons([]any{alSym("ldr-rb"), 7, 7, 8, 0}, __th_4)
	__th_6 := alCons([]any{alSym("add-r"), 7, 7, 9}, __th_5)
	__th_7 := alCons([]any{alSym("add-r"), 7, 7, 10}, __th_6)
	__th_8 := alCons([]any{alSym("ldr-b"), 0, 7, 0}, __th_7)
	__th_9 := xaR5aVp8BitJ0(".Lr5a_vf_bret", ".Lr5a_vd_pzf", __th_8)
	__th_10 := alCons([]any{alSym("ldr-x"), 1, 31, 120}, __th_9)
	__th_11 := alCons([]any{alSym("str-x"), 31, 1, 0}, __th_10)
	__th_12 := alCons([]any{alSym("str-x"), 31, 1, 8}, __th_11)
	__th_13 := alCons([]any{alSym("str-x"), 31, 1, 16}, __th_12)
	__th_14 := alCons([]any{alSym("str-x"), 31, 1, 24}, __th_13)
	__th_15 := alCons([]any{alSym("b"), ".Lr5a_vd_cbpa"}, __th_14)
	__th_16 := alCons([]any{alSym("lbl"), ".Lr5a_vd_cblp"}, __th_15)
	__th_17 := alCons([]any{alSym("cmp-i"), 8, 16}, __th_16)
	__th_18 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_vf_bret"}, __th_17)
	__th_19 := xaR5aVp8Refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfa", __th_18)
	__th_20 := alCons([]any{alSym("add-i"), 7, 20, 1328}, __th_19)
	__th_21 := alCons([]any{alSym("ldr-rb"), 7, 7, 8, 0}, __th_20)
	__th_22 := alCons([]any{alSym("add-r"), 7, 7, 9}, __th_21)
	__th_23 := alCons([]any{alSym("add-r"), 7, 7, 10}, __th_22)
	__th_24 := alCons([]any{alSym("ldr-b"), 0, 7, 0}, __th_23)
	__th_25 := xaR5aVp8BitJ0(".Lr5a_vf_bret", ".Lr5a_vd_pza", __th_24)
	__th_26 := alCons([]any{alSym("lbl"), ".Lr5a_vd_cbpa"}, __th_25)
	__th_27 := alCons([]any{alSym("ldr-b"), 0, 7, 1}, __th_26)
	__th_28 := xaR5aVp8BitJ0(".Lr5a_vd_cbz", ".Lr5a_vd_pzb", __th_27)
	__th_29 := alCons([]any{alSym("ldr-b"), 0, 7, 2}, __th_28)
	__th_30 := xaR5aVp8BitJ0(".Lr5a_vd_cbone", ".Lr5a_vd_pzc", __th_29)
	__th_31 := alCons([]any{alSym("movz"), 9, 22, 0}, __th_30)
	__th_32 := alCons([]any{alSym("b"), ".Lr5a_vd_cbgea"}, __th_31)
	__th_33 := alCons([]any{alSym("lbl"), ".Lr5a_vd_cbz"}, __th_32)
	__th_34 := alCons([]any{alSym("add-i"), 8, 8, 1}, __th_33)
	__th_35 := alCons([]any{alSym("cmp-i"), 8, 16}, __th_34)
	__th_36 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_vf_bret"}, __th_35)
	__th_37 := xaR5aVp8Refill(15, ".Lr5a_vf_eof", ".Lr5a_vd_rfe", __th_36)
	__th_38 := alCons([]any{alSym("add-i"), 7, 20, 1328}, __th_37)
	__th_39 := alCons([]any{alSym("ldr-rb"), 7, 7, 8, 0}, __th_38)
	__th_40 := alCons([]any{alSym("add-r"), 7, 7, 10}, __th_39)
	__th_41 := alCons([]any{alSym("b"), ".Lr5a_vd_cbpa"}, __th_40)
	__th_42 := alCons([]any{alSym("lbl"), ".Lr5a_vd_cbone"}, __th_41)
	__th_43 := alCons([]any{alSym("movz"), 9, 11, 0}, __th_42)
	__th_44 := alCons([]any{alSym("ldr-x"), 11, 31, 136}, __th_43)
	__th_45 := alCons([]any{alSym("cbnz"), 8, ".Lr5a_vd_rfo"}, __th_44)
	__th_46 := alCons([]any{alSym("ldr-x"), 11, 31, 128}, __th_45)
	__th_47 := alCons([]any{alSym("b"), ".Lr5a_vd_rfo"}, __th_46)
	__th_48 := alCons([]any{alSym("lbl"), ".Lr5a_vd_cbgea"}, __th_47)
	__th_49 := xaR5aVp8Refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfg", __th_48)
	__th_50 := alCons([]any{alSym("ldr-b"), 0, 7, 3}, __th_49)
	__th_51 := xaR5aVp8BitJ0(".Lr5a_vd_cbtfa", ".Lr5a_vd_pda", __th_50)
	__th_52 := alCons([]any{alSym("b"), ".Lr5a_vd_cbgeb"}, __th_51)
	__th_53 := alCons([]any{alSym("lbl"), ".Lr5a_vd_cbtfa"}, __th_52)
	__th_54 := alCons([]any{alSym("ldr-b"), 0, 7, 4}, __th_53)
	__th_55 := xaR5aVp8BitJ0(".Lr5a_vd_cbtw", ".Lr5a_vd_pdb", __th_54)
	__th_56 := alCons([]any{alSym("ldr-b"), 0, 7, 5}, __th_55)
	__th_57 := alCons([]any{alSym("b"), ".Lr5a_vd_cbtf"}, __th_56)
	__th_58 := alCons([]any{alSym("lbl"), ".Lr5a_vd_cbtw"}, __th_57)
	__th_59 := alCons([]any{alSym("movz"), 11, 2, 0}, __th_58)
	__th_60 := alCons([]any{alSym("b"), ".Lr5a_vd_sign"}, __th_59)
	__th_61 := alCons([]any{alSym("lbl"), ".Lr5a_vd_cbtf"}, __th_60)
	__th_62 := xaR5aVp8BitJ0(".Lr5a_vd_cbth", ".Lr5a_vd_pdc", __th_61)
	__th_63 := alCons([]any{alSym("movz"), 11, 4, 0}, __th_62)
	__th_64 := alCons([]any{alSym("b"), ".Lr5a_vd_sign"}, __th_63)
	__th_65 := alCons([]any{alSym("lbl"), ".Lr5a_vd_cbth"}, __th_64)
	__th_66 := alCons([]any{alSym("movz"), 11, 3, 0}, __th_65)
	__th_67 := alCons([]any{alSym("b"), ".Lr5a_vd_sign"}, __th_66)
	__th_68 := alCons([]any{alSym("lbl"), ".Lr5a_vd_cbgeb"}, __th_67)
	__th_69 := xaR5aVp8Refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfb", __th_68)
	__th_70 := alCons([]any{alSym("ldr-b"), 0, 7, 6}, __th_69)
	__th_71 := xaR5aVp8BitJ0(".Lr5a_vd_cbfx", ".Lr5a_vd_pdd", __th_70)
	__th_72 := alCons([]any{alSym("b"), ".Lr5a_vd_cbcat"}, __th_71)
	__th_73 := alCons([]any{alSym("lbl"), ".Lr5a_vd_cbfx"}, __th_72)
	__th_74 := alCons([]any{alSym("ldr-b"), 0, 7, 7}, __th_73)
	__th_75 := xaR5aVp8BitJ0(".Lr5a_vd_cbfs", ".Lr5a_vd_pde", __th_74)
	__th_76 := alCons([]any{alSym("b"), ".Lr5a_vd_cbst"}, __th_75)
	__th_77 := alCons([]any{alSym("lbl"), ".Lr5a_vd_cbfs"}, __th_76)
	__th_78 := alCons([]any{alSym("movz"), 0, 159, 0}, __th_77)
	__th_79 := xaR5aVp8BitJ0(".Lr5a_vd_cbfv", ".Lr5a_vd_pdf", __th_78)
	__th_80 := alCons([]any{alSym("movz"), 11, 6, 0}, __th_79)
	__th_81 := alCons([]any{alSym("b"), ".Lr5a_vd_sign"}, __th_80)
	__th_82 := alCons([]any{alSym("lbl"), ".Lr5a_vd_cbfv"}, __th_81)
	__th_83 := alCons([]any{alSym("movz"), 11, 5, 0}, __th_82)
	__th_84 := alCons([]any{alSym("b"), ".Lr5a_vd_sign"}, __th_83)
	__th_85 := alCons([]any{alSym("lbl"), ".Lr5a_vd_cbst"}, __th_84)
	__th_86 := xaR5aVp8Refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfh", __th_85)
	__th_87 := alCons([]any{alSym("movz"), 0, 165, 0}, __th_86)
	__th_88 := xaR5aVp8BoolVal(".Lr5a_vd_c2a", __th_87)
	__th_89 := alCons([]any{alSym("add-r"), 11, 2, 2}, __th_88)
	__th_90 := alCons([]any{alSym("add-i"), 11, 11, 7}, __th_89)
	__th_91 := alCons([]any{alSym("movz"), 0, 145, 0}, __th_90)
	__th_92 := xaR5aVp8BoolVal(".Lr5a_vd_c2b", __th_91)
	__th_93 := alCons([]any{alSym("add-r"), 11, 11, 2}, __th_92)
	__th_94 := alCons([]any{alSym("b"), ".Lr5a_vd_sign"}, __th_93)
	__th_95 := alCons([]any{alSym("lbl"), ".Lr5a_vd_cbcat"}, __th_94)
	__th_96 := alCons([]any{alSym("ldr-b"), 0, 7, 8}, __th_95)
	__th_97 := xaR5aVp8BoolVal(".Lr5a_vd_cca", __th_96)
	__th_98 := alCons([]any{alSym("mov-rr"), 12, 2}, __th_97)
	__th_99 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_98)
	__th_100 := alCons([]any{alSym("ldr-b"), 0, 7, 9}, __th_99)
	__th_101 := xaR5aVp8BoolVal(".Lr5a_vd_ccb", __th_100)
	__th_102 := alCons([]any{alSym("add-r-lsl"), 12, 2, 12, 1}, __th_101)
	__th_103 := alCons([]any{alSym("cbnz"), 12, ".Lr5a_vd_ctb"}, __th_102)
	__th_104 := alCons([]any{alSym("movz"), 7, 1376, 0}, __th_103)
	__th_105 := alCons([]any{alSym("movz"), 13, 3, 0}, __th_104)
	__th_106 := alCons([]any{alSym("movz"), 14, 11, 0}, __th_105)
	__th_107 := alCons([]any{alSym("b"), ".Lr5a_vd_ctgo"}, __th_106)
	__th_108 := alCons([]any{alSym("lbl"), ".Lr5a_vd_ctb"}, __th_107)
	__th_109 := alCons([]any{alSym("cmp-i"), 12, 1}, __th_108)
	__th_110 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_vd_ctc"}, __th_109)
	__th_111 := alCons([]any{alSym("movz"), 7, 1380, 0}, __th_110)
	__th_112 := alCons([]any{alSym("movz"), 13, 4, 0}, __th_111)
	__th_113 := alCons([]any{alSym("movz"), 14, 19, 0}, __th_112)
	__th_114 := alCons([]any{alSym("b"), ".Lr5a_vd_ctgo"}, __th_113)
	__th_115 := alCons([]any{alSym("lbl"), ".Lr5a_vd_ctc"}, __th_114)
	__th_116 := alCons([]any{alSym("cmp-i"), 12, 2}, __th_115)
	__th_117 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_vd_ctd"}, __th_116)
	__th_118 := alCons([]any{alSym("movz"), 7, 1384, 0}, __th_117)
	__th_119 := alCons([]any{alSym("movz"), 13, 5, 0}, __th_118)
	__th_120 := alCons([]any{alSym("movz"), 14, 35, 0}, __th_119)
	__th_121 := alCons([]any{alSym("b"), ".Lr5a_vd_ctgo"}, __th_120)
	__th_122 := alCons([]any{alSym("lbl"), ".Lr5a_vd_ctd"}, __th_121)
	__th_123 := alCons([]any{alSym("movz"), 7, 1392, 0}, __th_122)
	__th_124 := alCons([]any{alSym("movz"), 13, 11, 0}, __th_123)
	__th_125 := alCons([]any{alSym("movz"), 14, 67, 0}, __th_124)
	__th_126 := alCons([]any{alSym("lbl"), ".Lr5a_vd_ctgo"}, __th_125)
	__th_127 := alCons([]any{alSym("add-r"), 7, 7, 20}, __th_126)
	__th_128 := alCons([]any{alSym("movz"), 11, 0, 0}, __th_127)
	__th_129 := alCons([]any{alSym("lbl"), ".Lr5a_vd_ctlp"}, __th_128)
	__th_130 := alCons([]any{alSym("cbz"), 13, ".Lr5a_vd_ctdn"}, __th_129)
	__th_131 := alCons([]any{alSym("sub-i"), 13, 13, 1}, __th_130)
	__th_132 := xaR5aVp8Refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfc", __th_131)
	__th_133 := alCons([]any{alSym("ldr-b"), 0, 7, 0}, __th_132)
	__th_134 := alCons([]any{alSym("add-i"), 7, 7, 1}, __th_133)
	__th_135 := xaR5aVp8BoolVal(".Lr5a_vd_ctb1", __th_134)
	__th_136 := alCons([]any{alSym("add-r-lsl"), 11, 2, 11, 1}, __th_135)
	__th_137 := alCons([]any{alSym("b"), ".Lr5a_vd_ctlp"}, __th_136)
	__th_138 := alCons([]any{alSym("lbl"), ".Lr5a_vd_ctdn"}, __th_137)
	__th_139 := alCons([]any{alSym("add-r"), 11, 11, 14}, __th_138)
	__th_140 := alCons([]any{alSym("lbl"), ".Lr5a_vd_sign"}, __th_139)
	__th_141 := xaR5aVp8Refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfd", __th_140)
	__th_142 := alCons([]any{alSym("ldr-x"), 0, 31, 136}, __th_141)
	__th_143 := alCons([]any{alSym("cbnz"), 8, ".Lr5a_vd_dq"}, __th_142)
	__th_144 := alCons([]any{alSym("ldr-x"), 0, 31, 128}, __th_143)
	__th_145 := alCons([]any{alSym("lbl"), ".Lr5a_vd_dq"}, __th_144)
	__th_146 := alCons([]any{alSym("mul"), 11, 11, 0}, __th_145)
	__th_147 := alCons([]any{alSym("lbl"), ".Lr5a_vd_rfo"}, __th_146)
	__th_148 := alCons([]any{alSym("ubfm"), 6, 25, 1, 63}, __th_147)
	__th_149 := alCons([]any{alSym("sub-r"), 0, 25, 6}, __th_148)
	__th_150 := alCons([]any{alSym("sub-i"), 0, 0, 1}, __th_149)
	__th_151 := alCons([]any{alSym("add-i"), 1, 6, 1}, __th_150)
	__th_152 := alCons([]any{alSym("ubfm"), 1, 1, 8, 7}, __th_151)
	__th_153 := alCons([]any{alSym("cmp-r"), 24, 1}, __th_152)
	__th_154 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_vd_sp"}, __th_153)
	__th_155 := alCons([]any{alSym("sub-r"), 24, 24, 1}, __th_154)
	__th_156 := alCons([]any{alSym("mov-rr"), 25, 0}, __th_155)
	__th_157 := alCons([]any{alSym("sub-r"), 11, 31, 11}, __th_156)
	__th_158 := alCons([]any{alSym("b"), ".Lr5a_vd_sn"}, __th_157)
	__th_159 := alCons([]any{alSym("lbl"), ".Lr5a_vd_sp"}, __th_158)
	__th_160 := alCons([]any{alSym("mov-rr"), 25, 6}, __th_159)
	__th_161 := alCons([]any{alSym("lbl"), ".Lr5a_vd_sn"}, __th_160)
	__th_162 := alCons([]any{alSym("add-r"), 25, 25, 25}, __th_161)
	__th_163 := alCons([]any{alSym("add-i"), 25, 25, 1}, __th_162)
	__th_164 := alCons([]any{alSym("add-r"), 24, 24, 24}, __th_163)
	__th_165 := alCons([]any{alSym("sub-i"), 26, 26, 1}, __th_164)
	__th_166 := alCons([]any{alSym("add-i"), 6, 20, 1312}, __th_165)
	__th_167 := alCons([]any{alSym("ldr-rb"), 6, 6, 8, 0}, __th_166)
	__th_168 := alCons([]any{alSym("ldr-x"), 2, 31, 120}, __th_167)
	__th_169 := alCons([]any{alSym("add-r-lsl"), 2, 2, 6, 1}, __th_168)
	__th_170 := alCons([]any{alSym("str-h"), 11, 2, 0}, __th_169)
	__th_171 := alCons([]any{alSym("add-i"), 8, 8, 1}, __th_170)
	return alCons([]any{alSym("b"), ".Lr5a_vd_cblp"}, __th_171)
}

// Emit exact RFC 6386 4x4 VP8 IDCT add `.Lr5a_vi_sub(x0=cptr, x1=dst, x2=stride, x3=eob)`.
// Frameless DC-only fast path (eob <= 1) + exact overflow-free 32-bit RFC 6386 mul1/mul2 full 4x4 IDCT!
// local
func xaR5aVp8IdctOne(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_vi_sub"}, __th_1)
	__th_3 := alCons([]any{alSym("ldr-h"), 4, 0, 0}, __th_2)
	__th_4 := alCons([]any{alSym("sbfm"), 4, 4, 0, 15}, __th_3)
	__th_5 := alCons([]any{alSym("cmp-i"), 3, 1}, __th_4)
	__th_6 := alCons([]any{alSym("bcond"), "gt", ".Lr5a_vi_full"}, __th_5)
	__th_7 := alCons([]any{alSym("add-i"), 4, 4, 4}, __th_6)
	__th_8 := alCons([]any{alSym("sbfm"), 4, 4, 3, 63}, __th_7)
	__th_9 := alCons([]any{alSym("cbz"), 4, ".Lr5a_vi_zret"}, __th_8)
	__th_10 := alCons([]any{alSym("movz"), 5, 4, 0}, __th_9)
	__th_11 := alCons([]any{alSym("lbl"), ".Lr5a_vi_dcr"}, __th_10)
	__th_12 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_11)
	__th_13 := alCons([]any{alSym("lbl"), ".Lr5a_vi_dcc"}, __th_12)
	__th_14 := alCons([]any{alSym("ldr-rb"), 7, 1, 6, 0}, __th_13)
	__th_15 := alCons([]any{alSym("add-r"), 7, 7, 4}, __th_14)
	__th_16 := alCons([]any{alSym("cmp-i"), 7, 0}, __th_15)
	__th_17 := alCons([]any{alSym("bcond"), "ge", ".Lr5a_vi_d0"}, __th_16)
	__th_18 := alCons([]any{alSym("movz"), 7, 0, 0}, __th_17)
	__th_19 := alCons([]any{alSym("lbl"), ".Lr5a_vi_d0"}, __th_18)
	__th_20 := alCons([]any{alSym("cmp-i"), 7, 255}, __th_19)
	__th_21 := alCons([]any{alSym("bcond"), "le", ".Lr5a_vi_d1"}, __th_20)
	__th_22 := alCons([]any{alSym("movz"), 7, 255, 0}, __th_21)
	__th_23 := alCons([]any{alSym("lbl"), ".Lr5a_vi_d1"}, __th_22)
	__th_24 := alCons([]any{alSym("str-rb"), 7, 1, 6, 0}, __th_23)
	__th_25 := alCons([]any{alSym("add-i"), 6, 6, 1}, __th_24)
	__th_26 := alCons([]any{alSym("cmp-i"), 6, 4}, __th_25)
	__th_27 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_vi_dcc"}, __th_26)
	__th_28 := alCons([]any{alSym("add-r"), 1, 1, 2}, __th_27)
	__th_29 := alCons([]any{alSym("sub-i"), 5, 5, 1}, __th_28)
	__th_30 := alCons([]any{alSym("cbnz"), 5, ".Lr5a_vi_dcr"}, __th_29)
	__th_31 := alCons([]any{alSym("lbl"), ".Lr5a_vi_zret"}, __th_30)
	__th_32 := alCons([]any{alSym("ret")}, __th_31)
	__th_33 := alCons([]any{alSym("lbl"), ".Lr5a_vi_full"}, __th_32)
	__th_34 := alCons([]any{alSym("sub-i"), 31, 31, 64}, __th_33)
	__th_35 := alCons([]any{alSym("movz"), 14, 20091, 0}, __th_34)
	__th_36 := alCons([]any{alSym("movz"), 15, 35468, 0}, __th_35)
	__th_37 := alCons([]any{alSym("movz"), 5, 0, 0}, __th_36)
	__th_38 := alCons([]any{alSym("lbl"), ".Lr5a_vi_v"}, __th_37)
	__th_39 := alCons([]any{alSym("add-r-lsl"), 6, 0, 5, 1}, __th_38)
	__th_40 := alCons([]any{alSym("ldr-h"), 7, 6, 0}, __th_39)
	__th_41 := alCons([]any{alSym("sbfm"), 7, 7, 0, 15}, __th_40)
	__th_42 := alCons([]any{alSym("ldr-h"), 8, 6, 8}, __th_41)
	__th_43 := alCons([]any{alSym("sbfm"), 8, 8, 0, 15}, __th_42)
	__th_44 := alCons([]any{alSym("ldr-h"), 9, 6, 16}, __th_43)
	__th_45 := alCons([]any{alSym("sbfm"), 9, 9, 0, 15}, __th_44)
	__th_46 := alCons([]any{alSym("ldr-h"), 10, 6, 24}, __th_45)
	__th_47 := alCons([]any{alSym("sbfm"), 10, 10, 0, 15}, __th_46)
	__th_48 := alCons([]any{alSym("add-r"), 11, 7, 9}, __th_47)
	__th_49 := alCons([]any{alSym("sub-r"), 12, 7, 9}, __th_48)
	__th_50 := alCons([]any{alSym("mul"), 13, 8, 15}, __th_49)
	__th_51 := alCons([]any{alSym("sbfm"), 13, 13, 16, 63}, __th_50)
	__th_52 := alCons([]any{alSym("mul"), 4, 10, 14}, __th_51)
	__th_53 := alCons([]any{alSym("sbfm"), 4, 4, 16, 63}, __th_52)
	__th_54 := alCons([]any{alSym("add-r"), 4, 4, 10}, __th_53)
	__th_55 := alCons([]any{alSym("sub-r"), 13, 13, 4}, __th_54)
	__th_56 := alCons([]any{alSym("mul"), 7, 8, 14}, __th_55)
	__th_57 := alCons([]any{alSym("sbfm"), 7, 7, 16, 63}, __th_56)
	__th_58 := alCons([]any{alSym("add-r"), 7, 7, 8}, __th_57)
	__th_59 := alCons([]any{alSym("mul"), 4, 10, 15}, __th_58)
	__th_60 := alCons([]any{alSym("sbfm"), 4, 4, 16, 63}, __th_59)
	__th_61 := alCons([]any{alSym("add-r"), 7, 7, 4}, __th_60)
	__th_62 := alCons([]any{alSym("add-i"), 6, 31, 0}, __th_61)
	__th_63 := alCons([]any{alSym("add-r-lsl"), 6, 6, 5, 2}, __th_62)
	__th_64 := alCons([]any{alSym("add-r"), 4, 11, 7}, __th_63)
	__th_65 := alCons([]any{alSym("str-w"), 4, 6, 0}, __th_64)
	__th_66 := alCons([]any{alSym("add-r"), 4, 12, 13}, __th_65)
	__th_67 := alCons([]any{alSym("str-w"), 4, 6, 16}, __th_66)
	__th_68 := alCons([]any{alSym("sub-r"), 4, 12, 13}, __th_67)
	__th_69 := alCons([]any{alSym("str-w"), 4, 6, 32}, __th_68)
	__th_70 := alCons([]any{alSym("sub-r"), 4, 11, 7}, __th_69)
	__th_71 := alCons([]any{alSym("str-w"), 4, 6, 48}, __th_70)
	__th_72 := alCons([]any{alSym("add-i"), 5, 5, 1}, __th_71)
	__th_73 := alCons([]any{alSym("cmp-i"), 5, 4}, __th_72)
	__th_74 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_vi_v"}, __th_73)
	__th_75 := alCons([]any{alSym("movz"), 5, 0, 0}, __th_74)
	__th_76 := alCons([]any{alSym("lbl"), ".Lr5a_vi_h"}, __th_75)
	__th_77 := alCons([]any{alSym("add-i"), 6, 31, 0}, __th_76)
	__th_78 := alCons([]any{alSym("add-r-lsl"), 6, 6, 5, 4}, __th_77)
	__th_79 := alCons([]any{alSym("ldr-w"), 7, 6, 0}, __th_78)
	__th_80 := alCons([]any{alSym("sbfm"), 7, 7, 0, 31}, __th_79)
	__th_81 := alCons([]any{alSym("add-i"), 7, 7, 4}, __th_80)
	__th_82 := alCons([]any{alSym("ldr-w"), 8, 6, 4}, __th_81)
	__th_83 := alCons([]any{alSym("sbfm"), 8, 8, 0, 31}, __th_82)
	__th_84 := alCons([]any{alSym("ldr-w"), 9, 6, 8}, __th_83)
	__th_85 := alCons([]any{alSym("sbfm"), 9, 9, 0, 31}, __th_84)
	__th_86 := alCons([]any{alSym("ldr-w"), 10, 6, 12}, __th_85)
	__th_87 := alCons([]any{alSym("sbfm"), 10, 10, 0, 31}, __th_86)
	__th_88 := alCons([]any{alSym("add-r"), 11, 7, 9}, __th_87)
	__th_89 := alCons([]any{alSym("sub-r"), 12, 7, 9}, __th_88)
	__th_90 := alCons([]any{alSym("mul"), 13, 8, 15}, __th_89)
	__th_91 := alCons([]any{alSym("sbfm"), 13, 13, 16, 63}, __th_90)
	__th_92 := alCons([]any{alSym("mul"), 4, 10, 14}, __th_91)
	__th_93 := alCons([]any{alSym("sbfm"), 4, 4, 16, 63}, __th_92)
	__th_94 := alCons([]any{alSym("add-r"), 4, 4, 10}, __th_93)
	__th_95 := alCons([]any{alSym("sub-r"), 13, 13, 4}, __th_94)
	__th_96 := alCons([]any{alSym("mul"), 7, 8, 14}, __th_95)
	__th_97 := alCons([]any{alSym("sbfm"), 7, 7, 16, 63}, __th_96)
	__th_98 := alCons([]any{alSym("add-r"), 7, 7, 8}, __th_97)
	__th_99 := alCons([]any{alSym("mul"), 4, 10, 15}, __th_98)
	__th_100 := alCons([]any{alSym("sbfm"), 4, 4, 16, 63}, __th_99)
	__th_101 := alCons([]any{alSym("add-r"), 7, 7, 4}, __th_100)
	__th_102 := alCons([]any{alSym("add-r"), 8, 11, 7}, __th_101)
	__th_103 := alCons([]any{alSym("sbfm"), 8, 8, 3, 63}, __th_102)
	__th_104 := alCons([]any{alSym("add-r"), 9, 12, 13}, __th_103)
	__th_105 := alCons([]any{alSym("sbfm"), 9, 9, 3, 63}, __th_104)
	__th_106 := alCons([]any{alSym("sub-r"), 10, 12, 13}, __th_105)
	__th_107 := alCons([]any{alSym("sbfm"), 10, 10, 3, 63}, __th_106)
	__th_108 := alCons([]any{alSym("sub-r"), 11, 11, 7}, __th_107)
	__th_109 := alCons([]any{alSym("sbfm"), 11, 11, 3, 63}, __th_108)
	__th_110 := alCons([]any{alSym("ldr-b"), 4, 1, 0}, __th_109)
	__th_111 := alCons([]any{alSym("add-r"), 4, 4, 8}, __th_110)
	__th_112 := alCons([]any{alSym("cmp-i"), 4, 0}, __th_111)
	__th_113 := alCons([]any{alSym("bcond"), "ge", ".Lr5a_vh0a"}, __th_112)
	__th_114 := alCons([]any{alSym("movz"), 4, 0, 0}, __th_113)
	__th_115 := alCons([]any{alSym("lbl"), ".Lr5a_vh0a"}, __th_114)
	__th_116 := alCons([]any{alSym("cmp-i"), 4, 255}, __th_115)
	__th_117 := alCons([]any{alSym("bcond"), "le", ".Lr5a_vh0b"}, __th_116)
	__th_118 := alCons([]any{alSym("movz"), 4, 255, 0}, __th_117)
	__th_119 := alCons([]any{alSym("lbl"), ".Lr5a_vh0b"}, __th_118)
	__th_120 := alCons([]any{alSym("str-b"), 4, 1, 0}, __th_119)
	__th_121 := alCons([]any{alSym("ldr-b"), 4, 1, 1}, __th_120)
	__th_122 := alCons([]any{alSym("add-r"), 4, 4, 9}, __th_121)
	__th_123 := alCons([]any{alSym("cmp-i"), 4, 0}, __th_122)
	__th_124 := alCons([]any{alSym("bcond"), "ge", ".Lr5a_vh1a"}, __th_123)
	__th_125 := alCons([]any{alSym("movz"), 4, 0, 0}, __th_124)
	__th_126 := alCons([]any{alSym("lbl"), ".Lr5a_vh1a"}, __th_125)
	__th_127 := alCons([]any{alSym("cmp-i"), 4, 255}, __th_126)
	__th_128 := alCons([]any{alSym("bcond"), "le", ".Lr5a_vh1b"}, __th_127)
	__th_129 := alCons([]any{alSym("movz"), 4, 255, 0}, __th_128)
	__th_130 := alCons([]any{alSym("lbl"), ".Lr5a_vh1b"}, __th_129)
	__th_131 := alCons([]any{alSym("str-b"), 4, 1, 1}, __th_130)
	__th_132 := alCons([]any{alSym("ldr-b"), 4, 1, 2}, __th_131)
	__th_133 := alCons([]any{alSym("add-r"), 4, 4, 10}, __th_132)
	__th_134 := alCons([]any{alSym("cmp-i"), 4, 0}, __th_133)
	__th_135 := alCons([]any{alSym("bcond"), "ge", ".Lr5a_vh2a"}, __th_134)
	__th_136 := alCons([]any{alSym("movz"), 4, 0, 0}, __th_135)
	__th_137 := alCons([]any{alSym("lbl"), ".Lr5a_vh2a"}, __th_136)
	__th_138 := alCons([]any{alSym("cmp-i"), 4, 255}, __th_137)
	__th_139 := alCons([]any{alSym("bcond"), "le", ".Lr5a_vh2b"}, __th_138)
	__th_140 := alCons([]any{alSym("movz"), 4, 255, 0}, __th_139)
	__th_141 := alCons([]any{alSym("lbl"), ".Lr5a_vh2b"}, __th_140)
	__th_142 := alCons([]any{alSym("str-b"), 4, 1, 2}, __th_141)
	__th_143 := alCons([]any{alSym("ldr-b"), 4, 1, 3}, __th_142)
	__th_144 := alCons([]any{alSym("add-r"), 4, 4, 11}, __th_143)
	__th_145 := alCons([]any{alSym("cmp-i"), 4, 0}, __th_144)
	__th_146 := alCons([]any{alSym("bcond"), "ge", ".Lr5a_vh3a"}, __th_145)
	__th_147 := alCons([]any{alSym("movz"), 4, 0, 0}, __th_146)
	__th_148 := alCons([]any{alSym("lbl"), ".Lr5a_vh3a"}, __th_147)
	__th_149 := alCons([]any{alSym("cmp-i"), 4, 255}, __th_148)
	__th_150 := alCons([]any{alSym("bcond"), "le", ".Lr5a_vh3b"}, __th_149)
	__th_151 := alCons([]any{alSym("movz"), 4, 255, 0}, __th_150)
	__th_152 := alCons([]any{alSym("lbl"), ".Lr5a_vh3b"}, __th_151)
	__th_153 := alCons([]any{alSym("str-b"), 4, 1, 3}, __th_152)
	__th_154 := alCons([]any{alSym("add-r"), 1, 1, 2}, __th_153)
	__th_155 := alCons([]any{alSym("add-i"), 5, 5, 1}, __th_154)
	__th_156 := alCons([]any{alSym("cmp-i"), 5, 4}, __th_155)
	__th_157 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_vi_h"}, __th_156)
	__th_158 := alCons([]any{alSym("add-i"), 31, 31, 64}, __th_157)
	return alCons([]any{alSym("ret")}, __th_158)
}

// Emit exact RFC 6386 16x16 & 8x8 VP8 intra predictor `.Lr5a_psq(x0=mode, x1=dst, x2=stride, x3=sz, x4=has_top, x5=has_left)`.
// local
func xaR5aVp8PredSq(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_psq"}, __th_1)
	__th_3 := alCons([]any{alSym("cbnz"), 0, ".Lr5a_ps_nv"}, __th_2)
	__th_4 := alCons([]any{alSym("orr-r"), 6, 4, 5}, __th_3)
	__th_5 := alCons([]any{alSym("cbnz"), 6, ".Lr5a_ps_dcs"}, __th_4)
	__th_6 := alCons([]any{alSym("movz"), 0, 128, 0}, __th_5)
	__th_7 := alCons([]any{alSym("b"), ".Lr5a_ps_fill"}, __th_6)
	__th_8 := alCons([]any{alSym("lbl"), ".Lr5a_ps_dcs"}, __th_7)
	__th_9 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_8)
	__th_10 := alCons([]any{alSym("cbz"), 4, ".Lr5a_ps_dcl"}, __th_9)
	__th_11 := alCons([]any{alSym("sub-r"), 6, 1, 2}, __th_10)
	__th_12 := alCons([]any{alSym("movz"), 7, 0, 0}, __th_11)
	__th_13 := alCons([]any{alSym("lbl"), ".Lr5a_ps_dct"}, __th_12)
	__th_14 := alCons([]any{alSym("ldr-rb"), 8, 6, 7, 0}, __th_13)
	__th_15 := alCons([]any{alSym("add-r"), 0, 0, 8}, __th_14)
	__th_16 := alCons([]any{alSym("add-i"), 7, 7, 1}, __th_15)
	__th_17 := alCons([]any{alSym("cmp-r"), 7, 3}, __th_16)
	__th_18 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_ps_dct"}, __th_17)
	__th_19 := alCons([]any{alSym("lbl"), ".Lr5a_ps_dcl"}, __th_18)
	__th_20 := alCons([]any{alSym("cbz"), 5, ".Lr5a_ps_dcd"}, __th_19)
	__th_21 := alCons([]any{alSym("sub-i"), 6, 1, 1}, __th_20)
	__th_22 := alCons([]any{alSym("movz"), 7, 0, 0}, __th_21)
	__th_23 := alCons([]any{alSym("lbl"), ".Lr5a_ps_dclp"}, __th_22)
	__th_24 := alCons([]any{alSym("ldr-b"), 8, 6, 0}, __th_23)
	__th_25 := alCons([]any{alSym("add-r"), 0, 0, 8}, __th_24)
	__th_26 := alCons([]any{alSym("add-r"), 6, 6, 2}, __th_25)
	__th_27 := alCons([]any{alSym("add-i"), 7, 7, 1}, __th_26)
	__th_28 := alCons([]any{alSym("cmp-r"), 7, 3}, __th_27)
	__th_29 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_ps_dclp"}, __th_28)
	__th_30 := alCons([]any{alSym("lbl"), ".Lr5a_ps_dcd"}, __th_29)
	__th_31 := alCons([]any{alSym("and-r"), 6, 4, 5}, __th_30)
	__th_32 := alCons([]any{alSym("cbz"), 6, ".Lr5a_ps_dco"}, __th_31)
	__th_33 := alCons([]any{alSym("add-r"), 0, 0, 3}, __th_32)
	__th_34 := alCons([]any{alSym("movz"), 6, 4, 0}, __th_33)
	__th_35 := alCons([]any{alSym("cmp-i"), 3, 16}, __th_34)
	__th_36 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_ps_sh"}, __th_35)
	__th_37 := alCons([]any{alSym("movz"), 6, 5, 0}, __th_36)
	__th_38 := alCons([]any{alSym("b"), ".Lr5a_ps_sh"}, __th_37)
	__th_39 := alCons([]any{alSym("lbl"), ".Lr5a_ps_dco"}, __th_38)
	__th_40 := alCons([]any{alSym("ubfm"), 7, 3, 1, 63}, __th_39)
	__th_41 := alCons([]any{alSym("add-r"), 0, 0, 7}, __th_40)
	__th_42 := alCons([]any{alSym("movz"), 6, 3, 0}, __th_41)
	__th_43 := alCons([]any{alSym("cmp-i"), 3, 16}, __th_42)
	__th_44 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_ps_sh"}, __th_43)
	__th_45 := alCons([]any{alSym("movz"), 6, 4, 0}, __th_44)
	__th_46 := alCons([]any{alSym("lbl"), ".Lr5a_ps_sh"}, __th_45)
	__th_47 := alCons([]any{alSym("lsrv"), 0, 0, 6}, __th_46)
	__th_48 := alCons([]any{alSym("lbl"), ".Lr5a_ps_fill"}, __th_47)
	__th_49 := alCons([]any{alSym("ubfm"), 0, 0, 0, 7}, __th_48)
	__th_50 := alCons([]any{alSym("orr-r-lsl"), 0, 0, 0, 8}, __th_49)
	__th_51 := alCons([]any{alSym("orr-r-lsl"), 0, 0, 0, 16}, __th_50)
	__th_52 := alCons([]any{alSym("orr-r-lsl"), 0, 0, 0, 32}, __th_51)
	__th_53 := alCons([]any{alSym("mov-rr"), 6, 1}, __th_52)
	__th_54 := alCons([]any{alSym("mov-rr"), 7, 3}, __th_53)
	__th_55 := alCons([]any{alSym("cmp-i"), 3, 16}, __th_54)
	__th_56 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_ps_f8"}, __th_55)
	__th_57 := alCons([]any{alSym("lbl"), ".Lr5a_ps_f16"}, __th_56)
	__th_58 := alCons([]any{alSym("str-x"), 0, 6, 0}, __th_57)
	__th_59 := alCons([]any{alSym("str-x"), 0, 6, 8}, __th_58)
	__th_60 := alCons([]any{alSym("add-r"), 6, 6, 2}, __th_59)
	__th_61 := alCons([]any{alSym("sub-i"), 7, 7, 1}, __th_60)
	__th_62 := alCons([]any{alSym("cbnz"), 7, ".Lr5a_ps_f16"}, __th_61)
	__th_63 := alCons([]any{alSym("ret")}, __th_62)
	__th_64 := alCons([]any{alSym("lbl"), ".Lr5a_ps_f8"}, __th_63)
	__th_65 := alCons([]any{alSym("str-x"), 0, 6, 0}, __th_64)
	__th_66 := alCons([]any{alSym("add-r"), 6, 6, 2}, __th_65)
	__th_67 := alCons([]any{alSym("sub-i"), 7, 7, 1}, __th_66)
	__th_68 := alCons([]any{alSym("cbnz"), 7, ".Lr5a_ps_f8"}, __th_67)
	__th_69 := alCons([]any{alSym("ret")}, __th_68)
	__th_70 := alCons([]any{alSym("lbl"), ".Lr5a_ps_nv"}, __th_69)
	__th_71 := alCons([]any{alSym("cmp-i"), 0, 2}, __th_70)
	__th_72 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_ps_nh"}, __th_71)
	__th_73 := alCons([]any{alSym("cbnz"), 4, ".Lr5a_ps_vt"}, __th_72)
	__th_74 := alCons([]any{alSym("movz"), 0, 127, 0}, __th_73)
	__th_75 := alCons([]any{alSym("b"), ".Lr5a_ps_fill"}, __th_74)
	__th_76 := alCons([]any{alSym("lbl"), ".Lr5a_ps_vt"}, __th_75)
	__th_77 := alCons([]any{alSym("sub-r"), 8, 1, 2}, __th_76)
	__th_78 := alCons([]any{alSym("mov-rr"), 6, 1}, __th_77)
	__th_79 := alCons([]any{alSym("mov-rr"), 7, 3}, __th_78)
	__th_80 := alCons([]any{alSym("cmp-i"), 3, 16}, __th_79)
	__th_81 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_ps_v8"}, __th_80)
	__th_82 := alCons([]any{alSym("ldr-q"), 0, 8, 0}, __th_81)
	__th_83 := alCons([]any{alSym("lbl"), ".Lr5a_ps_v16"}, __th_82)
	__th_84 := alCons([]any{alSym("str-q"), 0, 6, 0}, __th_83)
	__th_85 := alCons([]any{alSym("add-r"), 6, 6, 2}, __th_84)
	__th_86 := alCons([]any{alSym("sub-i"), 7, 7, 1}, __th_85)
	__th_87 := alCons([]any{alSym("cbnz"), 7, ".Lr5a_ps_v16"}, __th_86)
	__th_88 := alCons([]any{alSym("ret")}, __th_87)
	__th_89 := alCons([]any{alSym("lbl"), ".Lr5a_ps_v8"}, __th_88)
	__th_90 := alCons([]any{alSym("ldr-x"), 0, 8, 0}, __th_89)
	__th_91 := alCons([]any{alSym("lbl"), ".Lr5a_ps_v8l"}, __th_90)
	__th_92 := alCons([]any{alSym("str-x"), 0, 6, 0}, __th_91)
	__th_93 := alCons([]any{alSym("add-r"), 6, 6, 2}, __th_92)
	__th_94 := alCons([]any{alSym("sub-i"), 7, 7, 1}, __th_93)
	__th_95 := alCons([]any{alSym("cbnz"), 7, ".Lr5a_ps_v8l"}, __th_94)
	__th_96 := alCons([]any{alSym("ret")}, __th_95)
	__th_97 := alCons([]any{alSym("lbl"), ".Lr5a_ps_nh"}, __th_96)
	__th_98 := alCons([]any{alSym("cmp-i"), 0, 3}, __th_97)
	__th_99 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_ps_tm"}, __th_98)
	__th_100 := alCons([]any{alSym("cbnz"), 5, ".Lr5a_ps_hl"}, __th_99)
	__th_101 := alCons([]any{alSym("movz"), 0, 129, 0}, __th_100)
	__th_102 := alCons([]any{alSym("b"), ".Lr5a_ps_fill"}, __th_101)
	__th_103 := alCons([]any{alSym("lbl"), ".Lr5a_ps_hl"}, __th_102)
	__th_104 := alCons([]any{alSym("mov-rr"), 6, 1}, __th_103)
	__th_105 := alCons([]any{alSym("mov-rr"), 7, 3}, __th_104)
	__th_106 := alCons([]any{alSym("lbl"), ".Lr5a_ps_hlp"}, __th_105)
	__th_107 := alCons([]any{alSym("sub-i"), 8, 6, 1}, __th_106)
	__th_108 := alCons([]any{alSym("ldr-b"), 0, 8, 0}, __th_107)
	__th_109 := alCons([]any{alSym("orr-r-lsl"), 0, 0, 0, 8}, __th_108)
	__th_110 := alCons([]any{alSym("orr-r-lsl"), 0, 0, 0, 16}, __th_109)
	__th_111 := alCons([]any{alSym("orr-r-lsl"), 0, 0, 0, 32}, __th_110)
	__th_112 := alCons([]any{alSym("str-x"), 0, 6, 0}, __th_111)
	__th_113 := alCons([]any{alSym("cmp-i"), 3, 16}, __th_112)
	__th_114 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_ps_hn"}, __th_113)
	__th_115 := alCons([]any{alSym("str-x"), 0, 6, 8}, __th_114)
	__th_116 := alCons([]any{alSym("lbl"), ".Lr5a_ps_hn"}, __th_115)
	__th_117 := alCons([]any{alSym("add-r"), 6, 6, 2}, __th_116)
	__th_118 := alCons([]any{alSym("sub-i"), 7, 7, 1}, __th_117)
	__th_119 := alCons([]any{alSym("cbnz"), 7, ".Lr5a_ps_hlp"}, __th_118)
	__th_120 := alCons([]any{alSym("ret")}, __th_119)
	__th_121 := alCons([]any{alSym("lbl"), ".Lr5a_ps_tm"}, __th_120)
	__th_122 := alCons([]any{alSym("movz"), 9, 127, 0}, __th_121)
	__th_123 := alCons([]any{alSym("cbz"), 4, ".Lr5a_ps_tlok"}, __th_122)
	__th_124 := alCons([]any{alSym("movz"), 9, 129, 0}, __th_123)
	__th_125 := alCons([]any{alSym("cbz"), 5, ".Lr5a_ps_tlok"}, __th_124)
	__th_126 := alCons([]any{alSym("sub-r"), 8, 1, 2}, __th_125)
	__th_127 := alCons([]any{alSym("sub-i"), 8, 8, 1}, __th_126)
	__th_128 := alCons([]any{alSym("ldr-b"), 9, 8, 0}, __th_127)
	__th_129 := alCons([]any{alSym("lbl"), ".Lr5a_ps_tlok"}, __th_128)
	__th_130 := alCons([]any{alSym("sub-r"), 10, 1, 2}, __th_129)
	__th_131 := alCons([]any{alSym("mov-rr"), 6, 1}, __th_130)
	__th_132 := alCons([]any{alSym("movz"), 7, 0, 0}, __th_131)
	__th_133 := alCons([]any{alSym("lbl"), ".Lr5a_ps_tmr"}, __th_132)
	__th_134 := alCons([]any{alSym("movz"), 11, 129, 0}, __th_133)
	__th_135 := alCons([]any{alSym("cbz"), 5, ".Lr5a_ps_tml"}, __th_134)
	__th_136 := alCons([]any{alSym("sub-i"), 8, 6, 1}, __th_135)
	__th_137 := alCons([]any{alSym("ldr-b"), 11, 8, 0}, __th_136)
	__th_138 := alCons([]any{alSym("lbl"), ".Lr5a_ps_tml"}, __th_137)
	__th_139 := alCons([]any{alSym("sub-r"), 11, 11, 9}, __th_138)
	__th_140 := alCons([]any{alSym("movz"), 12, 0, 0}, __th_139)
	__th_141 := alCons([]any{alSym("lbl"), ".Lr5a_ps_tmc"}, __th_140)
	__th_142 := alCons([]any{alSym("movz"), 13, 127, 0}, __th_141)
	__th_143 := alCons([]any{alSym("cbz"), 4, ".Lr5a_ps_tmt"}, __th_142)
	__th_144 := alCons([]any{alSym("ldr-rb"), 13, 10, 12, 0}, __th_143)
	__th_145 := alCons([]any{alSym("lbl"), ".Lr5a_ps_tmt"}, __th_144)
	__th_146 := alCons([]any{alSym("add-r"), 13, 13, 11}, __th_145)
	__th_147 := alCons([]any{alSym("cmp-i"), 13, 0}, __th_146)
	__th_148 := alCons([]any{alSym("bcond"), "ge", ".Lr5a_ps_tc0"}, __th_147)
	__th_149 := alCons([]any{alSym("movz"), 13, 0, 0}, __th_148)
	__th_150 := alCons([]any{alSym("lbl"), ".Lr5a_ps_tc0"}, __th_149)
	__th_151 := alCons([]any{alSym("cmp-i"), 13, 255}, __th_150)
	__th_152 := alCons([]any{alSym("bcond"), "le", ".Lr5a_ps_tc1"}, __th_151)
	__th_153 := alCons([]any{alSym("movz"), 13, 255, 0}, __th_152)
	__th_154 := alCons([]any{alSym("lbl"), ".Lr5a_ps_tc1"}, __th_153)
	__th_155 := alCons([]any{alSym("str-rb"), 13, 6, 12, 0}, __th_154)
	__th_156 := alCons([]any{alSym("add-i"), 12, 12, 1}, __th_155)
	__th_157 := alCons([]any{alSym("cmp-r"), 12, 3}, __th_156)
	__th_158 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_ps_tmc"}, __th_157)
	__th_159 := alCons([]any{alSym("add-r"), 6, 6, 2}, __th_158)
	__th_160 := alCons([]any{alSym("add-i"), 7, 7, 1}, __th_159)
	__th_161 := alCons([]any{alSym("cmp-r"), 7, 3}, __th_160)
	__th_162 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_ps_tmr"}, __th_161)
	return alCons([]any{alSym("ret")}, __th_162)
}

// Helper emitting 1-row 4-byte store of `(r0 | r1<<8 | r2<<16 | r3<<24)` to [x1 + row*x2] for AArch64 4x4 VP8 pred.
// local
func xaR5aP4Strow(r0 any, r1 any, r2 any, r3 any, row any, acc any) any {
	a1 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("orr-r-lsl"), 15, r0, r1, 8}, __th_1)
		__th_3 := alCons([]any{alSym("orr-r-lsl"), 15, 15, r2, 16}, __th_2)
		return alCons([]any{alSym("orr-r-lsl"), 15, 15, r3, 24}, __th_3)
	}()
	if (row == 0) {
		return alCons([]any{alSym("str-w"), 15, 1, 0}, a1)
	} else {
		return alCons([]any{alSym("str-w"), 15, 1, 0}, alCons([]any{alSym("add-r"), 1, 1, 2}, a1))
	}
}

// Helper computing avg2(b[i], b[j]) -> rd from 13-byte border at [sp+0..12] (clobbers x14, x15).
// local
func xaR5aP4A2(rd any, i any, j any, acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("ldr-b"), rd, 31, i}, __th_1)
	__th_3 := alCons([]any{alSym("ldr-b"), 14, 31, j}, __th_2)
	__th_4 := alCons([]any{alSym("add-r"), rd, rd, 14}, __th_3)
	__th_5 := alCons([]any{alSym("add-i"), rd, rd, 1}, __th_4)
	return alCons([]any{alSym("ubfm"), rd, rd, 1, 63}, __th_5)
}

// Helper computing avg3(b[i], b[j], b[k]) -> rd from 13-byte border at [sp+0..12] (clobbers x14, x15).
// local
func xaR5aP4A3(rd any, i any, j any, k any, acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("ldr-b"), rd, 31, i}, __th_1)
	__th_3 := alCons([]any{alSym("ldr-b"), 14, 31, j}, __th_2)
	__th_4 := alCons([]any{alSym("ldr-b"), 15, 31, k}, __th_3)
	__th_5 := alCons([]any{alSym("add-r-lsl"), rd, rd, 14, 1}, __th_4)
	__th_6 := alCons([]any{alSym("add-r"), rd, rd, 15}, __th_5)
	__th_7 := alCons([]any{alSym("add-i"), rd, rd, 2}, __th_6)
	return alCons([]any{alSym("ubfm"), rd, rd, 2, 63}, __th_7)
}

// Emit exact RFC 6386 4x4 VP8 intra predictor `.Lr5a_p4(x0=mode, x1=dst, x2=stride, x3=flags)` part A: border + modes 0..4!
// local
func xaR5aVp8Pred4x4A(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_p4"}, __th_1)
	__th_3 := alCons([]any{alSym("sub-i"), 31, 31, 32}, __th_2)
	__th_4 := alCons([]any{alSym("ubfm"), 4, 3, 1, 1}, __th_3)
	__th_5 := alCons([]any{alSym("cbnz"), 4, ".Lr5a_p4_hl"}, __th_4)
	__th_6 := alCons([]any{alSym("movz"), 4, 33153, 0}, __th_5)
	__th_7 := alCons([]any{alSym("orr-r-lsl"), 4, 4, 4, 16}, __th_6)
	__th_8 := alCons([]any{alSym("str-w"), 4, 31, 0}, __th_7)
	__th_9 := alCons([]any{alSym("b"), ".Lr5a_p4_td"}, __th_8)
	__th_10 := alCons([]any{alSym("lbl"), ".Lr5a_p4_hl"}, __th_9)
	__th_11 := alCons([]any{alSym("sub-i"), 5, 1, 1}, __th_10)
	__th_12 := alCons([]any{alSym("ldr-b"), 6, 5, 0}, __th_11)
	__th_13 := alCons([]any{alSym("str-b"), 6, 31, 3}, __th_12)
	__th_14 := alCons([]any{alSym("add-r"), 5, 5, 2}, __th_13)
	__th_15 := alCons([]any{alSym("ldr-b"), 6, 5, 0}, __th_14)
	__th_16 := alCons([]any{alSym("str-b"), 6, 31, 2}, __th_15)
	__th_17 := alCons([]any{alSym("add-r"), 5, 5, 2}, __th_16)
	__th_18 := alCons([]any{alSym("ldr-b"), 6, 5, 0}, __th_17)
	__th_19 := alCons([]any{alSym("str-b"), 6, 31, 1}, __th_18)
	__th_20 := alCons([]any{alSym("add-r"), 5, 5, 2}, __th_19)
	__th_21 := alCons([]any{alSym("ldr-b"), 6, 5, 0}, __th_20)
	__th_22 := alCons([]any{alSym("str-b"), 6, 31, 0}, __th_21)
	__th_23 := alCons([]any{alSym("lbl"), ".Lr5a_p4_td"}, __th_22)
	__th_24 := alCons([]any{alSym("ubfm"), 4, 3, 0, 0}, __th_23)
	__th_25 := alCons([]any{alSym("cbnz"), 4, ".Lr5a_p4_ht"}, __th_24)
	__th_26 := alCons([]any{alSym("movz"), 4, 127, 0}, __th_25)
	__th_27 := alCons([]any{alSym("str-b"), 4, 31, 4}, __th_26)
	__th_28 := alCons([]any{alSym("orr-r-lsl"), 4, 4, 4, 8}, __th_27)
	__th_29 := alCons([]any{alSym("orr-r-lsl"), 4, 4, 4, 16}, __th_28)
	__th_30 := alCons([]any{alSym("stur-w"), 4, 31, 5}, __th_29)
	__th_31 := alCons([]any{alSym("stur-w"), 4, 31, 9}, __th_30)
	__th_32 := alCons([]any{alSym("b"), ".Lr5a_p4_go"}, __th_31)
	__th_33 := alCons([]any{alSym("lbl"), ".Lr5a_p4_ht"}, __th_32)
	__th_34 := alCons([]any{alSym("sub-r"), 5, 1, 2}, __th_33)
	__th_35 := alCons([]any{alSym("ldr-w"), 6, 5, 0}, __th_34)
	__th_36 := alCons([]any{alSym("stur-w"), 6, 31, 5}, __th_35)
	__th_37 := alCons([]any{alSym("movz"), 6, 129, 0}, __th_36)
	__th_38 := alCons([]any{alSym("ubfm"), 4, 3, 1, 1}, __th_37)
	__th_39 := alCons([]any{alSym("cbz"), 4, ".Lr5a_p4_ast"}, __th_38)
	__th_40 := alCons([]any{alSym("sub-i"), 7, 5, 1}, __th_39)
	__th_41 := alCons([]any{alSym("ldr-b"), 6, 7, 0}, __th_40)
	__th_42 := alCons([]any{alSym("lbl"), ".Lr5a_p4_ast"}, __th_41)
	__th_43 := alCons([]any{alSym("str-b"), 6, 31, 4}, __th_42)
	__th_44 := alCons([]any{alSym("ubfm"), 4, 3, 2, 2}, __th_43)
	__th_45 := alCons([]any{alSym("cbnz"), 4, ".Lr5a_p4_tr0"}, __th_44)
	__th_46 := alCons([]any{alSym("ubfm"), 4, 3, 3, 3}, __th_45)
	__th_47 := alCons([]any{alSym("cbnz"), 4, ".Lr5a_p4_tr1"}, __th_46)
	__th_48 := alCons([]any{alSym("movz"), 6, 127, 0}, __th_47)
	__th_49 := alCons([]any{alSym("orr-r-lsl"), 6, 6, 6, 8}, __th_48)
	__th_50 := alCons([]any{alSym("orr-r-lsl"), 6, 6, 6, 16}, __th_49)
	__th_51 := alCons([]any{alSym("stur-w"), 6, 31, 9}, __th_50)
	__th_52 := alCons([]any{alSym("b"), ".Lr5a_p4_go"}, __th_51)
	__th_53 := alCons([]any{alSym("lbl"), ".Lr5a_p4_tr1"}, __th_52)
	__th_54 := alCons([]any{alSym("ubfm"), 6, 3, 5, 6}, __th_53)
	__th_55 := alCons([]any{alSym("ubfm"), 6, 6, 62, 61}, __th_54)
	__th_56 := alCons([]any{alSym("mul"), 6, 6, 2}, __th_55)
	__th_57 := alCons([]any{alSym("sub-r"), 5, 5, 6}, __th_56)
	__th_58 := alCons([]any{alSym("ubfm"), 4, 3, 4, 4}, __th_57)
	__th_59 := alCons([]any{alSym("cbnz"), 4, ".Lr5a_p4_tr0"}, __th_58)
	__th_60 := alCons([]any{alSym("ldr-b"), 6, 5, 3}, __th_59)
	__th_61 := alCons([]any{alSym("orr-r-lsl"), 6, 6, 6, 8}, __th_60)
	__th_62 := alCons([]any{alSym("orr-r-lsl"), 6, 6, 6, 16}, __th_61)
	__th_63 := alCons([]any{alSym("stur-w"), 6, 31, 9}, __th_62)
	__th_64 := alCons([]any{alSym("b"), ".Lr5a_p4_go"}, __th_63)
	__th_65 := alCons([]any{alSym("lbl"), ".Lr5a_p4_tr0"}, __th_64)
	__th_66 := alCons([]any{alSym("ldr-w"), 6, 5, 4}, __th_65)
	__th_67 := alCons([]any{alSym("stur-w"), 6, 31, 9}, __th_66)
	__th_68 := alCons([]any{alSym("lbl"), ".Lr5a_p4_go"}, __th_67)
	__th_69 := alCons([]any{alSym("cbnz"), 0, ".Lr5a_p4_m1"}, __th_68)
	__th_70 := alCons([]any{alSym("ldr-b"), 4, 31, 0}, __th_69)
	__th_71 := alCons([]any{alSym("ldr-b"), 5, 31, 1}, __th_70)
	__th_72 := alCons([]any{alSym("add-r"), 4, 4, 5}, __th_71)
	__th_73 := alCons([]any{alSym("ldr-b"), 5, 31, 2}, __th_72)
	__th_74 := alCons([]any{alSym("add-r"), 4, 4, 5}, __th_73)
	__th_75 := alCons([]any{alSym("ldr-b"), 5, 31, 3}, __th_74)
	__th_76 := alCons([]any{alSym("add-r"), 4, 4, 5}, __th_75)
	__th_77 := alCons([]any{alSym("ldr-b"), 5, 31, 5}, __th_76)
	__th_78 := alCons([]any{alSym("add-r"), 4, 4, 5}, __th_77)
	__th_79 := alCons([]any{alSym("ldr-b"), 5, 31, 6}, __th_78)
	__th_80 := alCons([]any{alSym("add-r"), 4, 4, 5}, __th_79)
	__th_81 := alCons([]any{alSym("ldr-b"), 5, 31, 7}, __th_80)
	__th_82 := alCons([]any{alSym("add-r"), 4, 4, 5}, __th_81)
	__th_83 := alCons([]any{alSym("ldr-b"), 5, 31, 8}, __th_82)
	__th_84 := alCons([]any{alSym("add-r"), 4, 4, 5}, __th_83)
	__th_85 := alCons([]any{alSym("add-i"), 4, 4, 4}, __th_84)
	__th_86 := alCons([]any{alSym("ubfm"), 4, 4, 3, 63}, __th_85)
	__th_87 := alCons([]any{alSym("orr-r-lsl"), 4, 4, 4, 8}, __th_86)
	__th_88 := alCons([]any{alSym("orr-r-lsl"), 4, 4, 4, 16}, __th_87)
	__th_89 := alCons([]any{alSym("str-w"), 4, 1, 0}, __th_88)
	__th_90 := alCons([]any{alSym("add-r"), 1, 1, 2}, __th_89)
	__th_91 := alCons([]any{alSym("str-w"), 4, 1, 0}, __th_90)
	__th_92 := alCons([]any{alSym("add-r"), 1, 1, 2}, __th_91)
	__th_93 := alCons([]any{alSym("str-w"), 4, 1, 0}, __th_92)
	__th_94 := alCons([]any{alSym("add-r"), 1, 1, 2}, __th_93)
	__th_95 := alCons([]any{alSym("str-w"), 4, 1, 0}, __th_94)
	__th_96 := alCons([]any{alSym("b"), ".Lr5a_p4_dn"}, __th_95)
	__th_97 := alCons([]any{alSym("lbl"), ".Lr5a_p4_m1"}, __th_96)
	__th_98 := alCons([]any{alSym("cmp-i"), 0, 1}, __th_97)
	__th_99 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_p4_m2"}, __th_98)
	__th_100 := alCons([]any{alSym("ldr-b"), 4, 31, 4}, __th_99)
	__th_101 := alCons([]any{alSym("movz"), 5, 0, 0}, __th_100)
	__th_102 := alCons([]any{alSym("lbl"), ".Lr5a_p4_tmr"}, __th_101)
	__th_103 := alCons([]any{alSym("movz"), 6, 3, 0}, __th_102)
	__th_104 := alCons([]any{alSym("sub-r"), 6, 6, 5}, __th_103)
	__th_105 := alCons([]any{alSym("add-i"), 7, 31, 0}, __th_104)
	__th_106 := alCons([]any{alSym("ldr-rb"), 6, 7, 6, 0}, __th_105)
	__th_107 := alCons([]any{alSym("sub-r"), 6, 6, 4}, __th_106)
	__th_108 := alCons([]any{alSym("movz"), 8, 0, 0}, __th_107)
	__th_109 := alCons([]any{alSym("lbl"), ".Lr5a_p4_tmc"}, __th_108)
	__th_110 := alCons([]any{alSym("add-i"), 7, 31, 5}, __th_109)
	__th_111 := alCons([]any{alSym("ldr-rb"), 9, 7, 8, 0}, __th_110)
	__th_112 := alCons([]any{alSym("add-r"), 9, 9, 6}, __th_111)
	__th_113 := alCons([]any{alSym("cmp-i"), 9, 0}, __th_112)
	__th_114 := alCons([]any{alSym("bcond"), "ge", ".Lr5a_p4_t0"}, __th_113)
	__th_115 := alCons([]any{alSym("movz"), 9, 0, 0}, __th_114)
	__th_116 := alCons([]any{alSym("lbl"), ".Lr5a_p4_t0"}, __th_115)
	__th_117 := alCons([]any{alSym("cmp-i"), 9, 255}, __th_116)
	__th_118 := alCons([]any{alSym("bcond"), "le", ".Lr5a_p4_t1"}, __th_117)
	__th_119 := alCons([]any{alSym("movz"), 9, 255, 0}, __th_118)
	__th_120 := alCons([]any{alSym("lbl"), ".Lr5a_p4_t1"}, __th_119)
	__th_121 := alCons([]any{alSym("str-rb"), 9, 1, 8, 0}, __th_120)
	__th_122 := alCons([]any{alSym("add-i"), 8, 8, 1}, __th_121)
	__th_123 := alCons([]any{alSym("cmp-i"), 8, 4}, __th_122)
	__th_124 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_p4_tmc"}, __th_123)
	__th_125 := alCons([]any{alSym("add-r"), 1, 1, 2}, __th_124)
	__th_126 := alCons([]any{alSym("add-i"), 5, 5, 1}, __th_125)
	__th_127 := alCons([]any{alSym("cmp-i"), 5, 4}, __th_126)
	__th_128 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_p4_tmr"}, __th_127)
	__th_129 := alCons([]any{alSym("b"), ".Lr5a_p4_dn"}, __th_128)
	__th_130 := alCons([]any{alSym("lbl"), ".Lr5a_p4_m2"}, __th_129)
	__th_131 := alCons([]any{alSym("cmp-i"), 0, 2}, __th_130)
	__th_132 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_p4_m3"}, __th_131)
	__th_133 := xaR5aP4A3(4, 4, 5, 6, __th_132)
	__th_134 := xaR5aP4A3(5, 5, 6, 7, __th_133)
	__th_135 := xaR5aP4A3(6, 6, 7, 8, __th_134)
	__th_136 := xaR5aP4A3(7, 7, 8, 9, __th_135)
	__th_137 := alCons([]any{alSym("orr-r-lsl"), 4, 4, 5, 8}, __th_136)
	__th_138 := alCons([]any{alSym("orr-r-lsl"), 4, 4, 6, 16}, __th_137)
	__th_139 := alCons([]any{alSym("orr-r-lsl"), 4, 4, 7, 24}, __th_138)
	__th_140 := alCons([]any{alSym("str-w"), 4, 1, 0}, __th_139)
	__th_141 := alCons([]any{alSym("add-r"), 1, 1, 2}, __th_140)
	__th_142 := alCons([]any{alSym("str-w"), 4, 1, 0}, __th_141)
	__th_143 := alCons([]any{alSym("add-r"), 1, 1, 2}, __th_142)
	__th_144 := alCons([]any{alSym("str-w"), 4, 1, 0}, __th_143)
	__th_145 := alCons([]any{alSym("add-r"), 1, 1, 2}, __th_144)
	__th_146 := alCons([]any{alSym("str-w"), 4, 1, 0}, __th_145)
	__th_147 := alCons([]any{alSym("b"), ".Lr5a_p4_dn"}, __th_146)
	__th_148 := alCons([]any{alSym("lbl"), ".Lr5a_p4_m3"}, __th_147)
	__th_149 := alCons([]any{alSym("cmp-i"), 0, 3}, __th_148)
	__th_150 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_p4_m4"}, __th_149)
	__th_151 := xaR5aP4A3(4, 4, 3, 2, __th_150)
	__th_152 := alCons([]any{alSym("orr-r-lsl"), 4, 4, 4, 8}, __th_151)
	__th_153 := alCons([]any{alSym("orr-r-lsl"), 4, 4, 4, 16}, __th_152)
	__th_154 := alCons([]any{alSym("str-w"), 4, 1, 0}, __th_153)
	__th_155 := xaR5aP4A3(4, 3, 2, 1, __th_154)
	__th_156 := alCons([]any{alSym("orr-r-lsl"), 4, 4, 4, 8}, __th_155)
	__th_157 := alCons([]any{alSym("orr-r-lsl"), 4, 4, 4, 16}, __th_156)
	__th_158 := alCons([]any{alSym("add-r"), 1, 1, 2}, __th_157)
	__th_159 := alCons([]any{alSym("str-w"), 4, 1, 0}, __th_158)
	__th_160 := xaR5aP4A3(4, 2, 1, 0, __th_159)
	__th_161 := alCons([]any{alSym("orr-r-lsl"), 4, 4, 4, 8}, __th_160)
	__th_162 := alCons([]any{alSym("orr-r-lsl"), 4, 4, 4, 16}, __th_161)
	__th_163 := alCons([]any{alSym("add-r"), 1, 1, 2}, __th_162)
	__th_164 := alCons([]any{alSym("str-w"), 4, 1, 0}, __th_163)
	__th_165 := xaR5aP4A3(4, 1, 0, 0, __th_164)
	__th_166 := alCons([]any{alSym("orr-r-lsl"), 4, 4, 4, 8}, __th_165)
	__th_167 := alCons([]any{alSym("orr-r-lsl"), 4, 4, 4, 16}, __th_166)
	__th_168 := alCons([]any{alSym("add-r"), 1, 1, 2}, __th_167)
	__th_169 := alCons([]any{alSym("str-w"), 4, 1, 0}, __th_168)
	__th_170 := alCons([]any{alSym("b"), ".Lr5a_p4_dn"}, __th_169)
	__th_171 := alCons([]any{alSym("lbl"), ".Lr5a_p4_m4"}, __th_170)
	__th_172 := alCons([]any{alSym("cmp-i"), 0, 4}, __th_171)
	__th_173 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_p4_m5"}, __th_172)
	__th_174 := xaR5aP4A3(4, 0, 1, 2, __th_173)
	__th_175 := xaR5aP4A3(5, 1, 2, 3, __th_174)
	__th_176 := xaR5aP4A3(6, 2, 3, 4, __th_175)
	__th_177 := xaR5aP4A3(7, 3, 4, 5, __th_176)
	__th_178 := xaR5aP4A3(8, 4, 5, 6, __th_177)
	__th_179 := xaR5aP4A3(9, 5, 6, 7, __th_178)
	__th_180 := xaR5aP4A3(10, 6, 7, 8, __th_179)
	__th_181 := xaR5aP4Strow(7, 8, 9, 10, 0, __th_180)
	__th_182 := xaR5aP4Strow(6, 7, 8, 9, 1, __th_181)
	__th_183 := xaR5aP4Strow(5, 6, 7, 8, 2, __th_182)
	__th_184 := xaR5aP4Strow(4, 5, 6, 7, 3, __th_183)
	return alCons([]any{alSym("b"), ".Lr5a_p4_dn"}, __th_184)
}

// Emit exact RFC 6386 4x4 VP8 intra predictor `.Lr5a_p4` part B: modes 5..9 (VR, LD, VL, HD, HU) + exit!
// local
func xaR5aVp8Pred4x4B(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_p4_m5"}, __th_1)
	__th_3 := alCons([]any{alSym("cmp-i"), 0, 5}, __th_2)
	__th_4 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_p4_m6"}, __th_3)
	__th_5 := xaR5aP4A2(4, 4, 5, __th_4)
	__th_6 := xaR5aP4A2(5, 5, 6, __th_5)
	__th_7 := xaR5aP4A2(6, 6, 7, __th_6)
	__th_8 := xaR5aP4A2(7, 7, 8, __th_7)
	__th_9 := xaR5aP4A3(8, 1, 2, 3, __th_8)
	__th_10 := xaR5aP4A3(9, 2, 3, 4, __th_9)
	__th_11 := xaR5aP4A3(10, 3, 4, 5, __th_10)
	__th_12 := xaR5aP4A3(11, 4, 5, 6, __th_11)
	__th_13 := xaR5aP4A3(12, 5, 6, 7, __th_12)
	__th_14 := xaR5aP4A3(13, 6, 7, 8, __th_13)
	__th_15 := xaR5aP4Strow(4, 5, 6, 7, 0, __th_14)
	__th_16 := xaR5aP4Strow(10, 11, 12, 13, 1, __th_15)
	__th_17 := xaR5aP4Strow(9, 4, 5, 6, 2, __th_16)
	__th_18 := xaR5aP4Strow(8, 10, 11, 12, 3, __th_17)
	__th_19 := alCons([]any{alSym("b"), ".Lr5a_p4_dn"}, __th_18)
	__th_20 := alCons([]any{alSym("lbl"), ".Lr5a_p4_m6"}, __th_19)
	__th_21 := alCons([]any{alSym("cmp-i"), 0, 6}, __th_20)
	__th_22 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_p4_m7"}, __th_21)
	__th_23 := xaR5aP4A3(4, 5, 6, 7, __th_22)
	__th_24 := xaR5aP4A3(5, 6, 7, 8, __th_23)
	__th_25 := xaR5aP4A3(6, 7, 8, 9, __th_24)
	__th_26 := xaR5aP4A3(7, 8, 9, 10, __th_25)
	__th_27 := xaR5aP4A3(8, 9, 10, 11, __th_26)
	__th_28 := xaR5aP4A3(9, 10, 11, 12, __th_27)
	__th_29 := xaR5aP4A3(10, 11, 12, 12, __th_28)
	__th_30 := xaR5aP4Strow(4, 5, 6, 7, 0, __th_29)
	__th_31 := xaR5aP4Strow(5, 6, 7, 8, 1, __th_30)
	__th_32 := xaR5aP4Strow(6, 7, 8, 9, 2, __th_31)
	__th_33 := xaR5aP4Strow(7, 8, 9, 10, 3, __th_32)
	__th_34 := alCons([]any{alSym("b"), ".Lr5a_p4_dn"}, __th_33)
	__th_35 := alCons([]any{alSym("lbl"), ".Lr5a_p4_m7"}, __th_34)
	__th_36 := alCons([]any{alSym("cmp-i"), 0, 7}, __th_35)
	__th_37 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_p4_m8"}, __th_36)
	__th_38 := xaR5aP4A2(4, 5, 6, __th_37)
	__th_39 := xaR5aP4A2(5, 6, 7, __th_38)
	__th_40 := xaR5aP4A2(6, 7, 8, __th_39)
	__th_41 := xaR5aP4A2(7, 8, 9, __th_40)
	__th_42 := xaR5aP4A3(8, 5, 6, 7, __th_41)
	__th_43 := xaR5aP4A3(9, 6, 7, 8, __th_42)
	__th_44 := xaR5aP4A3(10, 7, 8, 9, __th_43)
	__th_45 := xaR5aP4A3(11, 8, 9, 10, __th_44)
	__th_46 := xaR5aP4A3(12, 9, 10, 11, __th_45)
	__th_47 := xaR5aP4A3(13, 10, 11, 12, __th_46)
	__th_48 := xaR5aP4Strow(4, 5, 6, 7, 0, __th_47)
	__th_49 := xaR5aP4Strow(8, 9, 10, 11, 1, __th_48)
	__th_50 := xaR5aP4Strow(5, 6, 7, 12, 2, __th_49)
	__th_51 := xaR5aP4Strow(9, 10, 11, 13, 3, __th_50)
	__th_52 := alCons([]any{alSym("b"), ".Lr5a_p4_dn"}, __th_51)
	__th_53 := alCons([]any{alSym("lbl"), ".Lr5a_p4_m8"}, __th_52)
	__th_54 := alCons([]any{alSym("cmp-i"), 0, 8}, __th_53)
	__th_55 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_p4_m9"}, __th_54)
	__th_56 := xaR5aP4A2(4, 3, 4, __th_55)
	__th_57 := xaR5aP4A2(5, 2, 3, __th_56)
	__th_58 := xaR5aP4A2(6, 1, 2, __th_57)
	__th_59 := xaR5aP4A2(7, 0, 1, __th_58)
	__th_60 := xaR5aP4A3(8, 2, 3, 4, __th_59)
	__th_61 := xaR5aP4A3(9, 3, 4, 5, __th_60)
	__th_62 := xaR5aP4A3(10, 4, 5, 6, __th_61)
	__th_63 := xaR5aP4A3(11, 5, 6, 7, __th_62)
	__th_64 := xaR5aP4A3(12, 1, 2, 3, __th_63)
	__th_65 := xaR5aP4A3(13, 0, 1, 2, __th_64)
	__th_66 := xaR5aP4Strow(4, 9, 10, 11, 0, __th_65)
	__th_67 := xaR5aP4Strow(5, 8, 4, 9, 1, __th_66)
	__th_68 := xaR5aP4Strow(6, 12, 5, 8, 2, __th_67)
	__th_69 := xaR5aP4Strow(7, 13, 6, 12, 3, __th_68)
	__th_70 := alCons([]any{alSym("b"), ".Lr5a_p4_dn"}, __th_69)
	__th_71 := alCons([]any{alSym("lbl"), ".Lr5a_p4_m9"}, __th_70)
	__th_72 := xaR5aP4A2(4, 3, 2, __th_71)
	__th_73 := xaR5aP4A2(5, 2, 1, __th_72)
	__th_74 := xaR5aP4A2(6, 1, 0, __th_73)
	__th_75 := xaR5aP4A3(7, 3, 2, 1, __th_74)
	__th_76 := xaR5aP4A3(8, 2, 1, 0, __th_75)
	__th_77 := xaR5aP4A3(9, 1, 0, 0, __th_76)
	__th_78 := alCons([]any{alSym("ldr-b"), 10, 31, 0}, __th_77)
	__th_79 := xaR5aP4Strow(4, 7, 5, 8, 0, __th_78)
	__th_80 := xaR5aP4Strow(5, 8, 6, 9, 1, __th_79)
	__th_81 := xaR5aP4Strow(6, 9, 10, 10, 2, __th_80)
	__th_82 := xaR5aP4Strow(10, 10, 10, 10, 3, __th_81)
	__th_83 := alCons([]any{alSym("lbl"), ".Lr5a_p4_dn"}, __th_82)
	__th_84 := alCons([]any{alSym("add-i"), 31, 31, 32}, __th_83)
	return alCons([]any{alSym("ret")}, __th_84)
}

// Emit inline 4x4 WHT for Lr5a_vp8_res: [sp+160..191] -> tmp [sp+1024..1087] -> y2_dc [sp+160..191] + nz check!
// local
func xaR5aVp8Wht(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("movz"), 9, 0, 0}, __th_1)
	__th_3 := alCons([]any{alSym("lbl"), ".Lr5a_vf_wv"}, __th_2)
	__th_4 := alCons([]any{alSym("add-i"), 6, 31, 160}, __th_3)
	__th_5 := alCons([]any{alSym("add-r-lsl"), 6, 6, 9, 1}, __th_4)
	__th_6 := alCons([]any{alSym("ldr-h"), 0, 6, 0}, __th_5)
	__th_7 := alCons([]any{alSym("sbfm"), 0, 0, 0, 15}, __th_6)
	__th_8 := alCons([]any{alSym("ldr-h"), 1, 6, 8}, __th_7)
	__th_9 := alCons([]any{alSym("sbfm"), 1, 1, 0, 15}, __th_8)
	__th_10 := alCons([]any{alSym("ldr-h"), 2, 6, 16}, __th_9)
	__th_11 := alCons([]any{alSym("sbfm"), 2, 2, 0, 15}, __th_10)
	__th_12 := alCons([]any{alSym("ldr-h"), 6, 6, 24}, __th_11)
	__th_13 := alCons([]any{alSym("sbfm"), 6, 6, 0, 15}, __th_12)
	__th_14 := alCons([]any{alSym("add-r"), 7, 0, 6}, __th_13)
	__th_15 := alCons([]any{alSym("sub-r"), 0, 0, 6}, __th_14)
	__th_16 := alCons([]any{alSym("add-r"), 8, 1, 2}, __th_15)
	__th_17 := alCons([]any{alSym("sub-r"), 10, 1, 2}, __th_16)
	__th_18 := alCons([]any{alSym("add-i"), 11, 31, 1024}, __th_17)
	__th_19 := alCons([]any{alSym("add-r-lsl"), 11, 11, 9, 2}, __th_18)
	__th_20 := alCons([]any{alSym("add-r"), 1, 7, 8}, __th_19)
	__th_21 := alCons([]any{alSym("str-w"), 1, 11, 0}, __th_20)
	__th_22 := alCons([]any{alSym("add-r"), 1, 0, 10}, __th_21)
	__th_23 := alCons([]any{alSym("str-w"), 1, 11, 16}, __th_22)
	__th_24 := alCons([]any{alSym("sub-r"), 1, 7, 8}, __th_23)
	__th_25 := alCons([]any{alSym("str-w"), 1, 11, 32}, __th_24)
	__th_26 := alCons([]any{alSym("sub-r"), 1, 0, 10}, __th_25)
	__th_27 := alCons([]any{alSym("str-w"), 1, 11, 48}, __th_26)
	__th_28 := alCons([]any{alSym("add-i"), 9, 9, 1}, __th_27)
	__th_29 := alCons([]any{alSym("cmp-i"), 9, 4}, __th_28)
	__th_30 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_vf_wv"}, __th_29)
	__th_31 := alCons([]any{alSym("movz"), 9, 0, 0}, __th_30)
	__th_32 := alCons([]any{alSym("lbl"), ".Lr5a_vf_wh"}, __th_31)
	__th_33 := alCons([]any{alSym("add-i"), 11, 31, 1024}, __th_32)
	__th_34 := alCons([]any{alSym("add-r-lsl"), 11, 11, 9, 4}, __th_33)
	__th_35 := alCons([]any{alSym("ldr-w"), 0, 11, 0}, __th_34)
	__th_36 := alCons([]any{alSym("sbfm"), 0, 0, 0, 31}, __th_35)
	__th_37 := alCons([]any{alSym("add-i"), 0, 0, 3}, __th_36)
	__th_38 := alCons([]any{alSym("ldr-w"), 1, 11, 4}, __th_37)
	__th_39 := alCons([]any{alSym("sbfm"), 1, 1, 0, 31}, __th_38)
	__th_40 := alCons([]any{alSym("ldr-w"), 2, 11, 8}, __th_39)
	__th_41 := alCons([]any{alSym("sbfm"), 2, 2, 0, 31}, __th_40)
	__th_42 := alCons([]any{alSym("ldr-w"), 6, 11, 12}, __th_41)
	__th_43 := alCons([]any{alSym("sbfm"), 6, 6, 0, 31}, __th_42)
	__th_44 := alCons([]any{alSym("add-r"), 7, 0, 6}, __th_43)
	__th_45 := alCons([]any{alSym("sub-r"), 0, 0, 6}, __th_44)
	__th_46 := alCons([]any{alSym("add-r"), 8, 1, 2}, __th_45)
	__th_47 := alCons([]any{alSym("sub-r"), 10, 1, 2}, __th_46)
	__th_48 := alCons([]any{alSym("add-i"), 11, 31, 160}, __th_47)
	__th_49 := alCons([]any{alSym("add-r-lsl"), 11, 11, 9, 3}, __th_48)
	__th_50 := alCons([]any{alSym("add-r"), 1, 7, 8}, __th_49)
	__th_51 := alCons([]any{alSym("sbfm"), 1, 1, 3, 63}, __th_50)
	__th_52 := alCons([]any{alSym("str-h"), 1, 11, 0}, __th_51)
	__th_53 := alCons([]any{alSym("add-r"), 1, 0, 10}, __th_52)
	__th_54 := alCons([]any{alSym("sbfm"), 1, 1, 3, 63}, __th_53)
	__th_55 := alCons([]any{alSym("str-h"), 1, 11, 2}, __th_54)
	__th_56 := alCons([]any{alSym("sub-r"), 1, 7, 8}, __th_55)
	__th_57 := alCons([]any{alSym("sbfm"), 1, 1, 3, 63}, __th_56)
	__th_58 := alCons([]any{alSym("str-h"), 1, 11, 4}, __th_57)
	__th_59 := alCons([]any{alSym("sub-r"), 1, 0, 10}, __th_58)
	__th_60 := alCons([]any{alSym("sbfm"), 1, 1, 3, 63}, __th_59)
	__th_61 := alCons([]any{alSym("str-h"), 1, 11, 6}, __th_60)
	__th_62 := alCons([]any{alSym("add-i"), 9, 9, 1}, __th_61)
	__th_63 := alCons([]any{alSym("cmp-i"), 9, 4}, __th_62)
	__th_64 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_vf_wh"}, __th_63)
	__th_65 := alCons([]any{alSym("ldr-x"), 0, 31, 160}, __th_64)
	__th_66 := alCons([]any{alSym("ldr-x"), 1, 31, 168}, __th_65)
	__th_67 := alCons([]any{alSym("orr-r"), 0, 0, 1}, __th_66)
	__th_68 := alCons([]any{alSym("ldr-x"), 1, 31, 176}, __th_67)
	__th_69 := alCons([]any{alSym("orr-r"), 0, 0, 1}, __th_68)
	__th_70 := alCons([]any{alSym("ldr-x"), 1, 31, 184}, __th_69)
	__th_71 := alCons([]any{alSym("orr-r"), 0, 0, 1}, __th_70)
	__th_72 := alCons([]any{alSym("cbz"), 0, ".Lr5a_vf_ystart"}, __th_71)
	__th_73 := alCons([]any{alSym("ldr-x"), 1, 31, 104}, __th_72)
	__th_74 := alCons([]any{alSym("movz"), 2, 2, 0}, __th_73)
	__th_75 := alCons([]any{alSym("orr-r"), 1, 1, 2}, __th_74)
	return alCons([]any{alSym("str-x"), 1, 31, 104}, __th_75)
}

// Emit per-MB recon phase `.Lr5a_vf_recon` for Lr5a_vp8_res (Y I16x16 or I4x4 + U + V pred & 4x4 IDCT!).
// local
func xaR5aVp8Recon(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_vf_recon"}, __th_1)
	__th_3 := alCons([]any{alSym("ldr-x"), 0, 31, 96}, __th_2)
	__th_4 := alCons([]any{alSym("cbnz"), 0, ".Lr5a_vf_rif"}, __th_3)
	__th_5 := alCons([]any{alSym("ldr-b"), 0, 21, 4}, __th_4)
	__th_6 := alCons([]any{alSym("ldr-x"), 1, 31, 64}, __th_5)
	__th_7 := alCons([]any{alSym("ldr-x"), 2, 31, 48}, __th_6)
	__th_8 := alCons([]any{alSym("movz"), 3, 16, 0}, __th_7)
	__th_9 := alCons([]any{alSym("ldr-x"), 4, 31, 32}, __th_8)
	__th_10 := alCons([]any{alSym("ldr-x"), 5, 31, 56}, __th_9)
	__th_11 := alCons([]any{alSym("cmp-i"), 5, 0}, __th_10)
	__th_12 := alCons([]any{alSym("cset"), 5, "ne"}, __th_11)
	__th_13 := alCons([]any{alSym("bl"), ".Lr5a_psq"}, __th_12)
	__th_14 := alCons([]any{alSym("ldr-x"), 0, 31, 104}, __th_13)
	__th_15 := alCons([]any{alSym("ubfm"), 0, 0, 1, 1}, __th_14)
	__th_16 := alCons([]any{alSym("cbz"), 0, ".Lr5a_vf_ruv"}, __th_15)
	__th_17 := alCons([]any{alSym("movz"), 27, 0, 0}, __th_16)
	__th_18 := alCons([]any{alSym("lbl"), ".Lr5a_vf_ryl"}, __th_17)
	__th_19 := alCons([]any{alSym("add-i"), 6, 31, 192}, __th_18)
	__th_20 := alCons([]any{alSym("ldr-rb"), 3, 6, 27, 0}, __th_19)
	__th_21 := alCons([]any{alSym("add-i"), 0, 31, 256}, __th_20)
	__th_22 := alCons([]any{alSym("add-r-lsl"), 0, 0, 27, 5}, __th_21)
	__th_23 := alCons([]any{alSym("ldr-x"), 6, 31, 104}, __th_22)
	__th_24 := alCons([]any{alSym("ubfm"), 6, 6, 0, 0}, __th_23)
	__th_25 := alCons([]any{alSym("cbz"), 6, ".Lr5a_vf_ryny"}, __th_24)
	__th_26 := alCons([]any{alSym("add-i"), 7, 31, 160}, __th_25)
	__th_27 := alCons([]any{alSym("add-r-lsl"), 7, 7, 27, 1}, __th_26)
	__th_28 := alCons([]any{alSym("ldr-h"), 8, 7, 0}, __th_27)
	__th_29 := alCons([]any{alSym("str-h"), 8, 0, 0}, __th_28)
	__th_30 := alCons([]any{alSym("cmp-i"), 3, 1}, __th_29)
	__th_31 := alCons([]any{alSym("bcond"), "gt", ".Lr5a_vf_rygo"}, __th_30)
	__th_32 := alCons([]any{alSym("cbz"), 8, ".Lr5a_vf_ryn"}, __th_31)
	__th_33 := alCons([]any{alSym("b"), ".Lr5a_vf_rygo"}, __th_32)
	__th_34 := alCons([]any{alSym("lbl"), ".Lr5a_vf_ryny"}, __th_33)
	__th_35 := alCons([]any{alSym("cmp-i"), 3, 1}, __th_34)
	__th_36 := alCons([]any{alSym("bcond"), "le", ".Lr5a_vf_ryn"}, __th_35)
	__th_37 := alCons([]any{alSym("str-h"), 31, 0, 0}, __th_36)
	__th_38 := alCons([]any{alSym("lbl"), ".Lr5a_vf_rygo"}, __th_37)
	__th_39 := alCons([]any{alSym("ldr-x"), 2, 31, 48}, __th_38)
	__th_40 := alCons([]any{alSym("ldr-x"), 1, 31, 64}, __th_39)
	__th_41 := alCons([]any{alSym("ubfm"), 6, 27, 2, 3}, __th_40)
	__th_42 := alCons([]any{alSym("ubfm"), 7, 27, 0, 1}, __th_41)
	__th_43 := alCons([]any{alSym("mul"), 6, 6, 2}, __th_42)
	__th_44 := alCons([]any{alSym("add-r-lsl"), 1, 1, 6, 2}, __th_43)
	__th_45 := alCons([]any{alSym("add-r-lsl"), 1, 1, 7, 2}, __th_44)
	__th_46 := alCons([]any{alSym("bl"), ".Lr5a_vi_sub"}, __th_45)
	__th_47 := alCons([]any{alSym("lbl"), ".Lr5a_vf_ryn"}, __th_46)
	__th_48 := alCons([]any{alSym("add-i"), 27, 27, 1}, __th_47)
	__th_49 := alCons([]any{alSym("cmp-i"), 27, 16}, __th_48)
	__th_50 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_vf_ryl"}, __th_49)
	__th_51 := alCons([]any{alSym("b"), ".Lr5a_vf_ruv"}, __th_50)
	__th_52 := alCons([]any{alSym("lbl"), ".Lr5a_vf_rif"}, __th_51)
	__th_53 := alCons([]any{alSym("movz"), 27, 0, 0}, __th_52)
	__th_54 := alCons([]any{alSym("lbl"), ".Lr5a_vf_ril"}, __th_53)
	__th_55 := alCons([]any{alSym("ubfm"), 6, 27, 2, 3}, __th_54)
	__th_56 := alCons([]any{alSym("ubfm"), 7, 27, 0, 1}, __th_55)
	__th_57 := alCons([]any{alSym("ldr-x"), 3, 31, 32}, __th_56)
	__th_58 := alCons([]any{alSym("ubfm"), 8, 3, 61, 60}, __th_57)
	__th_59 := alCons([]any{alSym("orr-r"), 3, 3, 8}, __th_58)
	__th_60 := alCons([]any{alSym("ldr-x"), 8, 31, 56}, __th_59)
	__th_61 := alCons([]any{alSym("cbz"), 8, ".Lr5a_vf_rfl"}, __th_60)
	__th_62 := alCons([]any{alSym("movz"), 9, 2, 0}, __th_61)
	__th_63 := alCons([]any{alSym("orr-r"), 3, 3, 9}, __th_62)
	__th_64 := alCons([]any{alSym("lbl"), ".Lr5a_vf_rfl"}, __th_63)
	__th_65 := alCons([]any{alSym("add-i"), 8, 8, 1}, __th_64)
	__th_66 := alCons([]any{alSym("ldr-x"), 9, 31, 40}, __th_65)
	__th_67 := alCons([]any{alSym("cmp-r"), 8, 9}, __th_66)
	__th_68 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_vf_rfr"}, __th_67)
	__th_69 := alCons([]any{alSym("movz"), 9, 16, 0}, __th_68)
	__th_70 := alCons([]any{alSym("orr-r"), 3, 3, 9}, __th_69)
	__th_71 := alCons([]any{alSym("lbl"), ".Lr5a_vf_rfr"}, __th_70)
	__th_72 := alCons([]any{alSym("orr-r-lsl"), 3, 3, 6, 5}, __th_71)
	__th_73 := alCons([]any{alSym("cbz"), 6, ".Lr5a_vf_rsy"}, __th_72)
	__th_74 := alCons([]any{alSym("movz"), 9, 1, 0}, __th_73)
	__th_75 := alCons([]any{alSym("orr-r"), 3, 3, 9}, __th_74)
	__th_76 := alCons([]any{alSym("lbl"), ".Lr5a_vf_rsy"}, __th_75)
	__th_77 := alCons([]any{alSym("cbz"), 7, ".Lr5a_vf_rsx"}, __th_76)
	__th_78 := alCons([]any{alSym("movz"), 9, 2, 0}, __th_77)
	__th_79 := alCons([]any{alSym("orr-r"), 3, 3, 9}, __th_78)
	__th_80 := alCons([]any{alSym("lbl"), ".Lr5a_vf_rsx"}, __th_79)
	__th_81 := alCons([]any{alSym("cmp-i"), 7, 3}, __th_80)
	__th_82 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_vf_rst"}, __th_81)
	__th_83 := alCons([]any{alSym("movz"), 9, 4, 0}, __th_82)
	__th_84 := alCons([]any{alSym("orr-r"), 3, 3, 9}, __th_83)
	__th_85 := alCons([]any{alSym("lbl"), ".Lr5a_vf_rst"}, __th_84)
	__th_86 := alCons([]any{alSym("add-i"), 8, 21, 4}, __th_85)
	__th_87 := alCons([]any{alSym("ldr-rb"), 0, 8, 27, 0}, __th_86)
	__th_88 := alCons([]any{alSym("ldr-x"), 2, 31, 48}, __th_87)
	__th_89 := alCons([]any{alSym("ldr-x"), 1, 31, 64}, __th_88)
	__th_90 := alCons([]any{alSym("mul"), 8, 6, 2}, __th_89)
	__th_91 := alCons([]any{alSym("add-r-lsl"), 1, 1, 8, 2}, __th_90)
	__th_92 := alCons([]any{alSym("add-r-lsl"), 1, 1, 7, 2}, __th_91)
	__th_93 := alCons([]any{alSym("bl"), ".Lr5a_p4"}, __th_92)
	__th_94 := alCons([]any{alSym("ldr-x"), 8, 31, 104}, __th_93)
	__th_95 := alCons([]any{alSym("ubfm"), 8, 8, 1, 1}, __th_94)
	__th_96 := alCons([]any{alSym("cbz"), 8, ".Lr5a_vf_rin"}, __th_95)
	__th_97 := alCons([]any{alSym("add-i"), 8, 31, 192}, __th_96)
	__th_98 := alCons([]any{alSym("ldr-rb"), 3, 8, 27, 0}, __th_97)
	__th_99 := alCons([]any{alSym("cbz"), 3, ".Lr5a_vf_rin"}, __th_98)
	__th_100 := alCons([]any{alSym("add-i"), 0, 31, 256}, __th_99)
	__th_101 := alCons([]any{alSym("add-r-lsl"), 0, 0, 27, 5}, __th_100)
	__th_102 := alCons([]any{alSym("ldr-x"), 2, 31, 48}, __th_101)
	__th_103 := alCons([]any{alSym("ldr-x"), 1, 31, 64}, __th_102)
	__th_104 := alCons([]any{alSym("ubfm"), 6, 27, 2, 3}, __th_103)
	__th_105 := alCons([]any{alSym("ubfm"), 7, 27, 0, 1}, __th_104)
	__th_106 := alCons([]any{alSym("mul"), 8, 6, 2}, __th_105)
	__th_107 := alCons([]any{alSym("add-r-lsl"), 1, 1, 8, 2}, __th_106)
	__th_108 := alCons([]any{alSym("add-r-lsl"), 1, 1, 7, 2}, __th_107)
	__th_109 := alCons([]any{alSym("bl"), ".Lr5a_vi_sub"}, __th_108)
	__th_110 := alCons([]any{alSym("lbl"), ".Lr5a_vf_rin"}, __th_109)
	__th_111 := alCons([]any{alSym("add-i"), 27, 27, 1}, __th_110)
	__th_112 := alCons([]any{alSym("cmp-i"), 27, 16}, __th_111)
	__th_113 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_vf_ril"}, __th_112)
	__th_114 := alCons([]any{alSym("lbl"), ".Lr5a_vf_ruv"}, __th_113)
	__th_115 := alCons([]any{alSym("ldr-b"), 0, 21, 3}, __th_114)
	__th_116 := alCons([]any{alSym("ldr-x"), 1, 31, 72}, __th_115)
	__th_117 := alCons([]any{alSym("ldr-x"), 2, 31, 48}, __th_116)
	__th_118 := alCons([]any{alSym("ubfm"), 2, 2, 1, 63}, __th_117)
	__th_119 := alCons([]any{alSym("movz"), 3, 8, 0}, __th_118)
	__th_120 := alCons([]any{alSym("ldr-x"), 4, 31, 32}, __th_119)
	__th_121 := alCons([]any{alSym("ldr-x"), 5, 31, 56}, __th_120)
	__th_122 := alCons([]any{alSym("cmp-i"), 5, 0}, __th_121)
	__th_123 := alCons([]any{alSym("cset"), 5, "ne"}, __th_122)
	__th_124 := alCons([]any{alSym("bl"), ".Lr5a_psq"}, __th_123)
	__th_125 := alCons([]any{alSym("ldr-b"), 0, 21, 3}, __th_124)
	__th_126 := alCons([]any{alSym("ldr-x"), 1, 31, 80}, __th_125)
	__th_127 := alCons([]any{alSym("ldr-x"), 2, 31, 48}, __th_126)
	__th_128 := alCons([]any{alSym("ubfm"), 2, 2, 1, 63}, __th_127)
	__th_129 := alCons([]any{alSym("movz"), 3, 8, 0}, __th_128)
	__th_130 := alCons([]any{alSym("ldr-x"), 4, 31, 32}, __th_129)
	__th_131 := alCons([]any{alSym("ldr-x"), 5, 31, 56}, __th_130)
	__th_132 := alCons([]any{alSym("cmp-i"), 5, 0}, __th_131)
	__th_133 := alCons([]any{alSym("cset"), 5, "ne"}, __th_132)
	__th_134 := alCons([]any{alSym("bl"), ".Lr5a_psq"}, __th_133)
	__th_135 := alCons([]any{alSym("ldr-x"), 0, 31, 104}, __th_134)
	__th_136 := alCons([]any{alSym("ubfm"), 0, 0, 1, 1}, __th_135)
	__th_137 := alCons([]any{alSym("cbz"), 0, ".Lr5a_vf_mbdn"}, __th_136)
	__th_138 := alCons([]any{alSym("movz"), 27, 16, 0}, __th_137)
	__th_139 := alCons([]any{alSym("lbl"), ".Lr5a_vf_ruvl"}, __th_138)
	__th_140 := alCons([]any{alSym("add-i"), 6, 31, 192}, __th_139)
	__th_141 := alCons([]any{alSym("ldr-rb"), 3, 6, 27, 0}, __th_140)
	__th_142 := alCons([]any{alSym("cbz"), 3, ".Lr5a_vf_ruvn"}, __th_141)
	__th_143 := alCons([]any{alSym("add-i"), 0, 31, 256}, __th_142)
	__th_144 := alCons([]any{alSym("add-r-lsl"), 0, 0, 27, 5}, __th_143)
	__th_145 := alCons([]any{alSym("ldr-x"), 2, 31, 48}, __th_144)
	__th_146 := alCons([]any{alSym("ubfm"), 2, 2, 1, 63}, __th_145)
	__th_147 := alCons([]any{alSym("ldr-x"), 1, 31, 72}, __th_146)
	__th_148 := alCons([]any{alSym("cmp-i"), 27, 20}, __th_147)
	__th_149 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_vf_ruvp"}, __th_148)
	__th_150 := alCons([]any{alSym("ldr-x"), 1, 31, 80}, __th_149)
	__th_151 := alCons([]any{alSym("lbl"), ".Lr5a_vf_ruvp"}, __th_150)
	__th_152 := alCons([]any{alSym("ubfm"), 6, 27, 1, 1}, __th_151)
	__th_153 := alCons([]any{alSym("ubfm"), 7, 27, 0, 0}, __th_152)
	__th_154 := alCons([]any{alSym("mul"), 6, 6, 2}, __th_153)
	__th_155 := alCons([]any{alSym("add-r-lsl"), 1, 1, 6, 2}, __th_154)
	__th_156 := alCons([]any{alSym("add-r-lsl"), 1, 1, 7, 2}, __th_155)
	__th_157 := alCons([]any{alSym("bl"), ".Lr5a_vi_sub"}, __th_156)
	__th_158 := alCons([]any{alSym("lbl"), ".Lr5a_vf_ruvn"}, __th_157)
	__th_159 := alCons([]any{alSym("add-i"), 27, 27, 1}, __th_158)
	__th_160 := alCons([]any{alSym("cmp-i"), 27, 24}, __th_159)
	__th_161 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_vf_ruvl"}, __th_160)
	return alCons([]any{alSym("b"), ".Lr5a_vf_mbdn"}, __th_161)
}

// Emit AArch64 fused whole-row VP8 decoder `.Lr5a_vp8_res` (`rt_r5_vp8_lpf_hw` bits16..19 == 1, flt=20 mode=0).
// Enables Alien's 3-slot L1/L2-hot streaming VP8 pipeline natively on Android ARM64 & Apple Silicon!
func xaR5aVp8ResOnto(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_vp8_res"}, __th_1)
	__th_3 := alCons([]any{alSym("sub-i"), 31, 31, 1216}, __th_2)
	__th_4 := alCons([]any{alSym("str-x"), 19, 31, 1136}, __th_3)
	__th_5 := alCons([]any{alSym("str-x"), 20, 31, 1144}, __th_4)
	__th_6 := alCons([]any{alSym("str-x"), 21, 31, 1152}, __th_5)
	__th_7 := alCons([]any{alSym("str-x"), 22, 31, 1160}, __th_6)
	__th_8 := alCons([]any{alSym("str-x"), 23, 31, 1168}, __th_7)
	__th_9 := alCons([]any{alSym("str-x"), 24, 31, 1176}, __th_8)
	__th_10 := alCons([]any{alSym("str-x"), 25, 31, 1184}, __th_9)
	__th_11 := alCons([]any{alSym("str-x"), 26, 31, 1192}, __th_10)
	__th_12 := alCons([]any{alSym("str-x"), 27, 31, 1200}, __th_11)
	__th_13 := alCons([]any{alSym("str-x"), 30, 31, 1208}, __th_12)
	__th_14 := alCons([]any{alSym("mov-rr"), 19, 1}, __th_13)
	__th_15 := alCons([]any{alSym("mov-rr"), 20, 3}, __th_14)
	__th_16 := alCons([]any{alSym("str-x"), 2, 31, 0}, __th_15)
	__th_17 := alCons([]any{alSym("str-x"), 1, 31, 8}, __th_16)
	__th_18 := alCons([]any{alSym("ubfm"), 6, 0, 20, 20}, __th_17)
	__th_19 := alCons([]any{alSym("str-x"), 6, 31, 32}, __th_18)
	__th_20 := alCons([]any{alSym("ubfm"), 7, 0, 21, 31}, __th_19)
	__th_21 := alCons([]any{alSym("str-x"), 7, 31, 40}, __th_20)
	__th_22 := alCons([]any{alSym("ubfm"), 0, 0, 32, 63}, __th_21)
	__th_23 := alCons([]any{alSym("add-r"), 22, 2, 0}, __th_22)
	__th_24 := alCons([]any{alSym("sub-i"), 22, 22, 4}, __th_23)
	__th_25 := alCons([]any{alSym("ubfm"), 8, 7, 60, 59}, __th_24)
	__th_26 := alCons([]any{alSym("str-x"), 8, 31, 48}, __th_25)
	__th_27 := alCons([]any{alSym("add-r-lsl"), 9, 8, 8, 3}, __th_26)
	__th_28 := alCons([]any{alSym("ubfm"), 9, 9, 61, 60}, __th_27)
	__th_29 := alCons([]any{alSym("add-r"), 9, 19, 9}, __th_28)
	__th_30 := alCons([]any{alSym("str-x"), 9, 31, 16}, __th_29)
	__th_31 := alCons([]any{alSym("ubfm"), 10, 7, 63, 62}, __th_30)
	__th_32 := alCons([]any{alSym("add-i"), 10, 10, 103}, __th_31)
	__th_33 := alCons([]any{alSym("ubfm"), 10, 10, 3, 63}, __th_32)
	__th_34 := alCons([]any{alSym("ubfm"), 10, 10, 61, 60}, __th_33)
	__th_35 := alCons([]any{alSym("add-r"), 10, 9, 10}, __th_34)
	__th_36 := alCons([]any{alSym("str-x"), 10, 31, 24}, __th_35)
	__th_37 := alCons([]any{alSym("ldr-x"), 23, 9, 0}, __th_36)
	__th_38 := alCons([]any{alSym("add-r"), 23, 23, 2}, __th_37)
	__th_39 := alCons([]any{alSym("ldr-x"), 24, 9, 8}, __th_38)
	__th_40 := alCons([]any{alSym("ldr-x"), 25, 9, 16}, __th_39)
	__th_41 := alCons([]any{alSym("sub-i"), 25, 25, 1}, __th_40)
	__th_42 := alCons([]any{alSym("ldr-x"), 26, 9, 24}, __th_41)
	__th_43 := alCons([]any{alSym("movn"), 1, 6, 0}, __th_42)
	__th_44 := alCons([]any{alSym("cmp-r"), 26, 1}, __th_43)
	__th_45 := alCons([]any{alSym("bcond"), "ge", ".Lr5a_vf_shi"}, __th_44)
	__th_46 := alCons([]any{alSym("movz"), 24, 0, 0}, __th_45)
	__th_47 := alCons([]any{alSym("b"), ".Lr5a_vf_shd"}, __th_46)
	__th_48 := alCons([]any{alSym("lbl"), ".Lr5a_vf_shi"}, __th_47)
	__th_49 := alCons([]any{alSym("movz"), 1, 56, 0}, __th_48)
	__th_50 := alCons([]any{alSym("sub-r"), 1, 1, 26}, __th_49)
	__th_51 := alCons([]any{alSym("lslv"), 24, 24, 1}, __th_50)
	__th_52 := alCons([]any{alSym("lbl"), ".Lr5a_vf_shd"}, __th_51)
	__th_53 := alCons([]any{alSym("str-x"), 31, 31, 56}, __th_52)
	__th_54 := alCons([]any{alSym("str-x"), 31, 31, 232}, __th_53)
	__th_55 := alCons([]any{alSym("str-x"), 31, 31, 240}, __th_54)
	__th_56 := alCons([]any{alSym("lbl"), ".Lr5a_vf_mlp"}, __th_55)
	__th_57 := alCons([]any{alSym("ldr-x"), 0, 31, 56}, __th_56)
	__th_58 := alCons([]any{alSym("ldr-x"), 1, 31, 40}, __th_57)
	__th_59 := alCons([]any{alSym("cmp-r"), 0, 1}, __th_58)
	__th_60 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_vf_ok"}, __th_59)
	__th_61 := alCons([]any{alSym("str-x"), 23, 31, 1088}, __th_60)
	__th_62 := alCons([]any{alSym("str-x"), 24, 31, 1096}, __th_61)
	__th_63 := alCons([]any{alSym("str-x"), 25, 31, 1104}, __th_62)
	__th_64 := alCons([]any{alSym("str-x"), 26, 31, 1112}, __th_63)
	__th_65 := alCons([]any{alSym("ldr-x"), 6, 31, 232}, __th_64)
	__th_66 := alCons([]any{alSym("str-x"), 6, 31, 1120}, __th_65)
	__th_67 := alCons([]any{alSym("ldr-b"), 6, 31, 240}, __th_66)
	__th_68 := alCons([]any{alSym("str-x"), 6, 31, 1128}, __th_67)
	__th_69 := alCons([]any{alSym("add-r-lsl"), 21, 0, 0, 2}, __th_68)
	__th_70 := alCons([]any{alSym("add-r-lsl"), 21, 20, 21, 2}, __th_69)
	__th_71 := alCons([]any{alSym("add-i"), 21, 21, 1456}, __th_70)
	__th_72 := alCons([]any{alSym("ldr-x"), 7, 31, 48}, __th_71)
	__th_73 := alCons([]any{alSym("ubfm"), 8, 7, 59, 58}, __th_72)
	__th_74 := alCons([]any{alSym("add-r-lsl"), 8, 8, 0, 4}, __th_73)
	__th_75 := alCons([]any{alSym("add-r"), 8, 8, 19}, __th_74)
	__th_76 := alCons([]any{alSym("str-x"), 8, 31, 64}, __th_75)
	__th_77 := alCons([]any{alSym("ubfm"), 8, 7, 58, 57}, __th_76)
	__th_78 := alCons([]any{alSym("ubfm"), 9, 7, 61, 60}, __th_77)
	__th_79 := alCons([]any{alSym("sub-r"), 8, 8, 9}, __th_78)
	__th_80 := alCons([]any{alSym("add-r-lsl"), 8, 8, 0, 3}, __th_79)
	__th_81 := alCons([]any{alSym("add-r"), 8, 8, 19}, __th_80)
	__th_82 := alCons([]any{alSym("str-x"), 8, 31, 72}, __th_81)
	__th_83 := alCons([]any{alSym("ubfm"), 8, 7, 58, 57}, __th_82)
	__th_84 := alCons([]any{alSym("ubfm"), 9, 7, 62, 61}, __th_83)
	__th_85 := alCons([]any{alSym("add-r"), 8, 8, 9}, __th_84)
	__th_86 := alCons([]any{alSym("add-r-lsl"), 8, 8, 0, 3}, __th_85)
	__th_87 := alCons([]any{alSym("add-r"), 8, 8, 19}, __th_86)
	__th_88 := alCons([]any{alSym("str-x"), 8, 31, 80}, __th_87)
	__th_89 := alCons([]any{alSym("ldr-x"), 11, 31, 16}, __th_88)
	__th_90 := alCons([]any{alSym("add-i"), 11, 11, 96}, __th_89)
	__th_91 := alCons([]any{alSym("add-r-lsl"), 11, 11, 0, 1}, __th_90)
	__th_92 := alCons([]any{alSym("ldr-h"), 7, 11, 0}, __th_91)
	__th_93 := alCons([]any{alSym("str-x"), 31, 31, 216}, __th_92)
	__th_94 := alCons([]any{alSym("str-x"), 31, 31, 224}, __th_93)
	__th_95 := alCons([]any{alSym("cbz"), 7, ".Lr5a_vf_ntdn"}, __th_94)
	__th_96 := alCons([]any{alSym("movz"), 1, 0, 0}, __th_95)
	__th_97 := alCons([]any{alSym("movz"), 6, 11, 0}, __th_96)
	__th_98 := alCons([]any{alSym("lbl"), ".Lr5a_vf_ntu"}, __th_97)
	__th_99 := alCons([]any{alSym("ubfm"), 8, 7, 0, 0}, __th_98)
	__th_100 := alCons([]any{alSym("cbz"), 8, ".Lr5a_vf_nt0"}, __th_99)
	__th_101 := alCons([]any{alSym("add-i"), 9, 31, 216}, __th_100)
	__th_102 := alCons([]any{alSym("str-rb"), 6, 9, 1, 0}, __th_101)
	__th_103 := alCons([]any{alSym("lbl"), ".Lr5a_vf_nt0"}, __th_102)
	__th_104 := alCons([]any{alSym("ubfm"), 7, 7, 1, 63}, __th_103)
	__th_105 := alCons([]any{alSym("add-i"), 1, 1, 1}, __th_104)
	__th_106 := alCons([]any{alSym("cbnz"), 7, ".Lr5a_vf_ntu"}, __th_105)
	__th_107 := alCons([]any{alSym("lbl"), ".Lr5a_vf_ntdn"}, __th_106)
	__th_108 := alCons([]any{alSym("ldr-b"), 0, 21, 2}, __th_107)
	__th_109 := alCons([]any{alSym("str-x"), 0, 31, 96}, __th_108)
	__th_110 := alCons([]any{alSym("str-x"), 31, 31, 104}, __th_109)
	__th_111 := alCons([]any{alSym("str-x"), 31, 31, 192}, __th_110)
	__th_112 := alCons([]any{alSym("str-x"), 31, 31, 200}, __th_111)
	__th_113 := alCons([]any{alSym("str-x"), 31, 31, 208}, __th_112)
	__th_114 := alCons([]any{alSym("ldr-b"), 1, 21, 1}, __th_113)
	__th_115 := alCons([]any{alSym("cbz"), 1, ".Lr5a_vf_nosk"}, __th_114)
	__th_116 := alCons([]any{alSym("str-x"), 31, 31, 216}, __th_115)
	__th_117 := alCons([]any{alSym("str-x"), 31, 31, 232}, __th_116)
	__th_118 := alCons([]any{alSym("cbnz"), 0, ".Lr5a_vf_recon"}, __th_117)
	__th_119 := alCons([]any{alSym("str-b"), 31, 31, 224}, __th_118)
	__th_120 := alCons([]any{alSym("str-b"), 31, 31, 240}, __th_119)
	__th_121 := alCons([]any{alSym("b"), ".Lr5a_vf_recon"}, __th_120)
	__th_122 := alCons([]any{alSym("lbl"), ".Lr5a_vf_nosk"}, __th_121)
	__th_123 := alCons([]any{alSym("ldr-b"), 0, 21, 0}, __th_122)
	__th_124 := alCons([]any{alSym("ubfm"), 0, 0, 0, 1}, __th_123)
	__th_125 := alCons([]any{alSym("add-r-lsl"), 1, 0, 0, 1}, __th_124)
	__th_126 := alCons([]any{alSym("ubfm"), 1, 1, 62, 61}, __th_125)
	__th_127 := alCons([]any{alSym("add-r"), 1, 20, 1}, __th_126)
	__th_128 := alCons([]any{alSym("add-i"), 1, 1, 1408}, __th_127)
	__th_129 := alCons([]any{alSym("str-x"), 1, 31, 88}, __th_128)
	__th_130 := alCons([]any{alSym("ldr-x"), 0, 31, 96}, __th_129)
	__th_131 := alCons([]any{alSym("cbnz"), 0, ".Lr5a_vf_ystart"}, __th_130)
	__th_132 := alCons([]any{alSym("movz"), 0, 24, 0}, __th_131)
	__th_133 := alCons([]any{alSym("str-x"), 0, 31, 144}, __th_132)
	__th_134 := alCons([]any{alSym("movz"), 8, 0, 0}, __th_133)
	__th_135 := alCons([]any{alSym("str-x"), 8, 31, 112}, __th_134)
	__th_136 := alCons([]any{alSym("add-i"), 10, 20, 264}, __th_135)
	__th_137 := alCons([]any{alSym("add-i"), 0, 31, 160}, __th_136)
	__th_138 := alCons([]any{alSym("str-x"), 0, 31, 120}, __th_137)
	__th_139 := alCons([]any{alSym("ldr-h"), 0, 1, 4}, __th_138)
	__th_140 := alCons([]any{alSym("str-x"), 0, 31, 128}, __th_139)
	__th_141 := alCons([]any{alSym("ldr-h"), 0, 1, 6}, __th_140)
	__th_142 := alCons([]any{alSym("str-x"), 0, 31, 136}, __th_141)
	__th_143 := alCons([]any{alSym("ldr-b"), 9, 31, 224}, __th_142)
	__th_144 := alCons([]any{alSym("ldr-b"), 2, 31, 240}, __th_143)
	__th_145 := alCons([]any{alSym("add-r"), 9, 9, 2}, __th_144)
	__th_146 := alCons([]any{alSym("b"), ".Lr5a_vf_dec"}, __th_145)
	__th_147 := alCons([]any{alSym("lbl"), ".Lr5a_vf_bret"}, __th_146)
	__th_148 := alCons([]any{alSym("ldr-x"), 0, 31, 144}, __th_147)
	__th_149 := alCons([]any{alSym("cmp-i"), 0, 24}, __th_148)
	__th_150 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_vf_fyuv"}, __th_149)
	__th_151 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_150)
	__th_152 := alCons([]any{alSym("cbz"), 8, ".Lr5a_vf_y20"}, __th_151)
	__th_153 := alCons([]any{alSym("movz"), 6, 11, 0}, __th_152)
	__th_154 := alCons([]any{alSym("lbl"), ".Lr5a_vf_y20"}, __th_153)
	__th_155 := alCons([]any{alSym("str-b"), 6, 31, 224}, __th_154)
	__th_156 := alCons([]any{alSym("str-b"), 6, 31, 240}, __th_155)
	__th_157 := alCons([]any{alSym("cbz"), 8, ".Lr5a_vf_ystart"}, __th_156)
	__th_158 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_157)
	__th_159 := alCons([]any{alSym("str-x"), 0, 31, 104}, __th_158)
	__th_160 := xaR5aVp8Wht(__th_159)
	__th_161 := alCons([]any{alSym("lbl"), ".Lr5a_vf_ystart"}, __th_160)
	__th_162 := alCons([]any{alSym("ldr-x"), 6, 31, 88}, __th_161)
	__th_163 := alCons([]any{alSym("ldr-x"), 7, 31, 96}, __th_162)
	__th_164 := alCons([]any{alSym("movz"), 1, 1, 0}, __th_163)
	__th_165 := alCons([]any{alSym("mov-rr"), 10, 20}, __th_164)
	__th_166 := alCons([]any{alSym("cbz"), 7, ".Lr5a_vf_ysa"}, __th_165)
	__th_167 := alCons([]any{alSym("movz"), 1, 0, 0}, __th_166)
	__th_168 := alCons([]any{alSym("add-i"), 10, 20, 792}, __th_167)
	__th_169 := alCons([]any{alSym("lbl"), ".Lr5a_vf_ysa"}, __th_168)
	__th_170 := alCons([]any{alSym("str-x"), 1, 31, 112}, __th_169)
	__th_171 := alCons([]any{alSym("ldr-h"), 1, 6, 0}, __th_170)
	__th_172 := alCons([]any{alSym("str-x"), 1, 31, 128}, __th_171)
	__th_173 := alCons([]any{alSym("ldr-h"), 1, 6, 2}, __th_172)
	__th_174 := alCons([]any{alSym("str-x"), 1, 31, 136}, __th_173)
	__th_175 := alCons([]any{alSym("str-x"), 31, 31, 144}, __th_174)
	__th_176 := alCons([]any{alSym("lbl"), ".Lr5a_vf_blp"}, __th_175)
	__th_177 := alCons([]any{alSym("ldr-x"), 0, 31, 144}, __th_176)
	__th_178 := alCons([]any{alSym("cmp-i"), 0, 24}, __th_177)
	__th_179 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_vf_recon"}, __th_178)
	__th_180 := alCons([]any{alSym("cmp-i"), 0, 16}, __th_179)
	__th_181 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_vf_bctx"}, __th_180)
	__th_182 := alCons([]any{alSym("ldr-x"), 6, 31, 88}, __th_181)
	__th_183 := alCons([]any{alSym("str-x"), 31, 31, 112}, __th_182)
	__th_184 := alCons([]any{alSym("add-i"), 10, 20, 528}, __th_183)
	__th_185 := alCons([]any{alSym("ldr-h"), 1, 6, 8}, __th_184)
	__th_186 := alCons([]any{alSym("str-x"), 1, 31, 128}, __th_185)
	__th_187 := alCons([]any{alSym("ldr-h"), 1, 6, 10}, __th_186)
	__th_188 := alCons([]any{alSym("str-x"), 1, 31, 136}, __th_187)
	__th_189 := alCons([]any{alSym("lbl"), ".Lr5a_vf_bctx"}, __th_188)
	__th_190 := alCons([]any{alSym("add-i"), 6, 31, 256}, __th_189)
	__th_191 := alCons([]any{alSym("add-r-lsl"), 6, 6, 0, 5}, __th_190)
	__th_192 := alCons([]any{alSym("str-x"), 6, 31, 120}, __th_191)
	__th_193 := alCons([]any{alSym("add-i"), 6, 20, 1344}, __th_192)
	__th_194 := alCons([]any{alSym("ldr-rb"), 6, 6, 0, 0}, __th_193)
	__th_195 := alCons([]any{alSym("str-x"), 6, 31, 152}, __th_194)
	__th_196 := alCons([]any{alSym("ubfm"), 1, 6, 0, 3}, __th_195)
	__th_197 := alCons([]any{alSym("add-i"), 7, 31, 216}, __th_196)
	__th_198 := alCons([]any{alSym("ldr-rb"), 9, 7, 1, 0}, __th_197)
	__th_199 := alCons([]any{alSym("ubfm"), 1, 6, 4, 7}, __th_198)
	__th_200 := alCons([]any{alSym("add-i"), 7, 31, 232}, __th_199)
	__th_201 := alCons([]any{alSym("ldr-rb"), 7, 7, 1, 0}, __th_200)
	__th_202 := alCons([]any{alSym("add-r"), 9, 9, 7}, __th_201)
	__th_203 := alCons([]any{alSym("ldr-x"), 8, 31, 112}, __th_202)
	__th_204 := alCons([]any{alSym("b"), ".Lr5a_vf_dec"}, __th_203)
	__th_205 := alCons([]any{alSym("lbl"), ".Lr5a_vf_fyuv"}, __th_204)
	__th_206 := alCons([]any{alSym("add-i"), 6, 31, 192}, __th_205)
	__th_207 := alCons([]any{alSym("str-rb"), 8, 6, 0, 0}, __th_206)
	__th_208 := alCons([]any{alSym("ldr-x"), 7, 31, 112}, __th_207)
	__th_209 := alCons([]any{alSym("movz"), 11, 0, 0}, __th_208)
	__th_210 := alCons([]any{alSym("cmp-r"), 8, 7}, __th_209)
	__th_211 := alCons([]any{alSym("bcond"), "le", ".Lr5a_vf_fn0"}, __th_210)
	__th_212 := alCons([]any{alSym("movz"), 11, 11, 0}, __th_211)
	__th_213 := alCons([]any{alSym("cmp-i"), 8, 1}, __th_212)
	__th_214 := alCons([]any{alSym("bcond"), "gt", ".Lr5a_vf_fshz"}, __th_213)
	__th_215 := alCons([]any{alSym("ldr-x"), 6, 31, 120}, __th_214)
	__th_216 := alCons([]any{alSym("ldr-h"), 6, 6, 0}, __th_215)
	__th_217 := alCons([]any{alSym("cbz"), 6, ".Lr5a_vf_fn0"}, __th_216)
	__th_218 := alCons([]any{alSym("lbl"), ".Lr5a_vf_fshz"}, __th_217)
	__th_219 := alCons([]any{alSym("ldr-x"), 2, 31, 104}, __th_218)
	__th_220 := alCons([]any{alSym("movz"), 6, 2, 0}, __th_219)
	__th_221 := alCons([]any{alSym("orr-r"), 2, 2, 6}, __th_220)
	__th_222 := alCons([]any{alSym("str-x"), 2, 31, 104}, __th_221)
	__th_223 := alCons([]any{alSym("lbl"), ".Lr5a_vf_fn0"}, __th_222)
	__th_224 := alCons([]any{alSym("ldr-x"), 6, 31, 152}, __th_223)
	__th_225 := alCons([]any{alSym("ubfm"), 1, 6, 0, 3}, __th_224)
	__th_226 := alCons([]any{alSym("add-i"), 7, 31, 216}, __th_225)
	__th_227 := alCons([]any{alSym("str-rb"), 11, 7, 1, 0}, __th_226)
	__th_228 := alCons([]any{alSym("ubfm"), 1, 6, 4, 7}, __th_227)
	__th_229 := alCons([]any{alSym("add-i"), 7, 31, 232}, __th_228)
	__th_230 := alCons([]any{alSym("str-rb"), 11, 7, 1, 0}, __th_229)
	__th_231 := alCons([]any{alSym("add-i"), 0, 0, 1}, __th_230)
	__th_232 := alCons([]any{alSym("str-x"), 0, 31, 144}, __th_231)
	__th_233 := alCons([]any{alSym("b"), ".Lr5a_vf_blp"}, __th_232)
	__th_234 := alCons([]any{alSym("lbl"), ".Lr5a_vf_mbdn"}, __th_233)
	__th_235 := alCons([]any{alSym("movz"), 7, 0, 0}, __th_234)
	__th_236 := alCons([]any{alSym("movz"), 1, 0, 0}, __th_235)
	__th_237 := alCons([]any{alSym("add-i"), 6, 31, 216}, __th_236)
	__th_238 := alCons([]any{alSym("lbl"), ".Lr5a_vf_pkt"}, __th_237)
	__th_239 := alCons([]any{alSym("ldr-rb"), 8, 6, 1, 0}, __th_238)
	__th_240 := alCons([]any{alSym("cbz"), 8, ".Lr5a_vf_pkt0"}, __th_239)
	__th_241 := alCons([]any{alSym("movz"), 9, 1, 0}, __th_240)
	__th_242 := alCons([]any{alSym("lslv"), 9, 9, 1}, __th_241)
	__th_243 := alCons([]any{alSym("orr-r"), 7, 7, 9}, __th_242)
	__th_244 := alCons([]any{alSym("lbl"), ".Lr5a_vf_pkt0"}, __th_243)
	__th_245 := alCons([]any{alSym("add-i"), 1, 1, 1}, __th_244)
	__th_246 := alCons([]any{alSym("cmp-i"), 1, 9}, __th_245)
	__th_247 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_vf_pkt"}, __th_246)
	__th_248 := alCons([]any{alSym("ldr-x"), 0, 31, 56}, __th_247)
	__th_249 := alCons([]any{alSym("ldr-x"), 11, 31, 16}, __th_248)
	__th_250 := alCons([]any{alSym("add-i"), 11, 11, 96}, __th_249)
	__th_251 := alCons([]any{alSym("add-r-lsl"), 11, 11, 0, 1}, __th_250)
	__th_252 := alCons([]any{alSym("str-h"), 7, 11, 0}, __th_251)
	__th_253 := alCons([]any{alSym("ldr-b"), 2, 21, 0}, __th_252)
	__th_254 := alCons([]any{alSym("ubfm"), 2, 2, 0, 1}, __th_253)
	__th_255 := alCons([]any{alSym("ldr-x"), 6, 31, 96}, __th_254)
	__th_256 := alCons([]any{alSym("add-r-lsl"), 2, 6, 2, 1}, __th_255)
	__th_257 := alCons([]any{alSym("ldr-x"), 11, 31, 16}, __th_256)
	__th_258 := alCons([]any{alSym("add-i"), 11, 11, 64}, __th_257)
	__th_259 := alCons([]any{alSym("ldr-rw"), 2, 11, 2, 1}, __th_258)
	__th_260 := alCons([]any{alSym("cbnz"), 6, ".Lr5a_vf_lfst"}, __th_259)
	__th_261 := alCons([]any{alSym("ldr-b"), 7, 21, 1}, __th_260)
	__th_262 := alCons([]any{alSym("cbnz"), 7, ".Lr5a_vf_lfsk"}, __th_261)
	__th_263 := alCons([]any{alSym("ldr-x"), 7, 31, 104}, __th_262)
	__th_264 := alCons([]any{alSym("ubfm"), 7, 7, 1, 1}, __th_263)
	__th_265 := alCons([]any{alSym("cbnz"), 7, ".Lr5a_vf_lfst"}, __th_264)
	__th_266 := alCons([]any{alSym("lbl"), ".Lr5a_vf_lfsk"}, __th_265)
	__th_267 := alCons([]any{alSym("movz"), 7, 256, 1}, __th_266)
	__th_268 := alCons([]any{alSym("orr-r"), 2, 2, 7}, __th_267)
	__th_269 := alCons([]any{alSym("lbl"), ".Lr5a_vf_lfst"}, __th_268)
	__th_270 := alCons([]any{alSym("ldr-x"), 11, 31, 24}, __th_269)
	__th_271 := alCons([]any{alSym("str-rw"), 2, 11, 0, 1}, __th_270)
	__th_272 := alCons([]any{alSym("add-i"), 0, 0, 1}, __th_271)
	__th_273 := alCons([]any{alSym("str-x"), 0, 31, 56}, __th_272)
	__th_274 := alCons([]any{alSym("b"), ".Lr5a_vf_mlp"}, __th_273)
	__th_275 := alCons([]any{alSym("lbl"), ".Lr5a_vf_eof"}, __th_274)
	__th_276 := alCons([]any{alSym("ldr-x"), 23, 31, 1088}, __th_275)
	__th_277 := alCons([]any{alSym("ldr-x"), 24, 31, 1096}, __th_276)
	__th_278 := alCons([]any{alSym("ldr-x"), 25, 31, 1104}, __th_277)
	__th_279 := alCons([]any{alSym("ldr-x"), 26, 31, 1112}, __th_278)
	__th_280 := alCons([]any{alSym("ldr-x"), 6, 31, 1120}, __th_279)
	__th_281 := alCons([]any{alSym("str-x"), 6, 31, 232}, __th_280)
	__th_282 := alCons([]any{alSym("ldr-x"), 6, 31, 1128}, __th_281)
	__th_283 := alCons([]any{alSym("str-b"), 6, 31, 240}, __th_282)
	__th_284 := alCons([]any{alSym("movz"), 7, 2, 0}, __th_283)
	__th_285 := alCons([]any{alSym("b"), ".Lr5a_vf_fin"}, __th_284)
	__th_286 := alCons([]any{alSym("lbl"), ".Lr5a_vf_ok"}, __th_285)
	__th_287 := alCons([]any{alSym("movz"), 7, 1, 0}, __th_286)
	__th_288 := alCons([]any{alSym("lbl"), ".Lr5a_vf_fin"}, __th_287)
	__th_289 := alCons([]any{alSym("movn"), 1, 6, 0}, __th_288)
	__th_290 := alCons([]any{alSym("cmp-r"), 26, 1}, __th_289)
	__th_291 := alCons([]any{alSym("bcond"), "ge", ".Lr5a_vf_sho"}, __th_290)
	__th_292 := alCons([]any{alSym("movz"), 24, 0, 0}, __th_291)
	__th_293 := alCons([]any{alSym("b"), ".Lr5a_vf_shod"}, __th_292)
	__th_294 := alCons([]any{alSym("lbl"), ".Lr5a_vf_sho"}, __th_293)
	__th_295 := alCons([]any{alSym("movz"), 1, 56, 0}, __th_294)
	__th_296 := alCons([]any{alSym("sub-r"), 1, 1, 26}, __th_295)
	__th_297 := alCons([]any{alSym("lsrv"), 24, 24, 1}, __th_296)
	__th_298 := alCons([]any{alSym("lbl"), ".Lr5a_vf_shod"}, __th_297)
	__th_299 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_298)
	__th_300 := alCons([]any{alSym("movz"), 1, 0, 0}, __th_299)
	__th_301 := alCons([]any{alSym("add-i"), 8, 31, 232}, __th_300)
	__th_302 := alCons([]any{alSym("lbl"), ".Lr5a_vf_pkl"}, __th_301)
	__th_303 := alCons([]any{alSym("ldr-rb"), 9, 8, 1, 0}, __th_302)
	__th_304 := alCons([]any{alSym("cbz"), 9, ".Lr5a_vf_pkl0"}, __th_303)
	__th_305 := alCons([]any{alSym("movz"), 10, 1, 0}, __th_304)
	__th_306 := alCons([]any{alSym("lslv"), 10, 10, 1}, __th_305)
	__th_307 := alCons([]any{alSym("orr-r"), 6, 6, 10}, __th_306)
	__th_308 := alCons([]any{alSym("lbl"), ".Lr5a_vf_pkl0"}, __th_307)
	__th_309 := alCons([]any{alSym("add-i"), 1, 1, 1}, __th_308)
	__th_310 := alCons([]any{alSym("cmp-i"), 1, 9}, __th_309)
	__th_311 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_vf_pkl"}, __th_310)
	__th_312 := alCons([]any{alSym("ldr-x"), 11, 31, 16}, __th_311)
	__th_313 := alCons([]any{alSym("ldr-x"), 2, 31, 0}, __th_312)
	__th_314 := alCons([]any{alSym("sub-r"), 23, 23, 2}, __th_313)
	__th_315 := alCons([]any{alSym("add-i"), 25, 25, 1}, __th_314)
	__th_316 := alCons([]any{alSym("str-x"), 23, 11, 0}, __th_315)
	__th_317 := alCons([]any{alSym("str-x"), 24, 11, 8}, __th_316)
	__th_318 := alCons([]any{alSym("str-x"), 25, 11, 16}, __th_317)
	__th_319 := alCons([]any{alSym("str-x"), 26, 11, 24}, __th_318)
	__th_320 := alCons([]any{alSym("ldr-x"), 0, 31, 56}, __th_319)
	__th_321 := alCons([]any{alSym("str-x"), 0, 11, 40}, __th_320)
	__th_322 := alCons([]any{alSym("str-x"), 6, 11, 48}, __th_321)
	__th_323 := alCons([]any{alSym("str-x"), 7, 11, 56}, __th_322)
	__th_324 := alCons([]any{alSym("ldr-x"), 19, 31, 1136}, __th_323)
	__th_325 := alCons([]any{alSym("ldr-x"), 20, 31, 1144}, __th_324)
	__th_326 := alCons([]any{alSym("ldr-x"), 21, 31, 1152}, __th_325)
	__th_327 := alCons([]any{alSym("ldr-x"), 22, 31, 1160}, __th_326)
	__th_328 := alCons([]any{alSym("ldr-x"), 23, 31, 1168}, __th_327)
	__th_329 := alCons([]any{alSym("ldr-x"), 24, 31, 1176}, __th_328)
	__th_330 := alCons([]any{alSym("ldr-x"), 25, 31, 1184}, __th_329)
	__th_331 := alCons([]any{alSym("ldr-x"), 26, 31, 1192}, __th_330)
	__th_332 := alCons([]any{alSym("ldr-x"), 27, 31, 1200}, __th_331)
	__th_333 := alCons([]any{alSym("ldr-x"), 30, 31, 1208}, __th_332)
	__th_334 := alCons([]any{alSym("add-i"), 31, 31, 1216}, __th_333)
	__th_335 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_334)
	__th_336 := alCons([]any{alSym("b"), ".Lr5l_exit"}, __th_335)
	__th_337 := xaR5aVp8DecBlk(__th_336)
	__th_338 := xaR5aVp8Recon(__th_337)
	__th_339 := xaR5aVp8IdctOne(__th_338)
	__th_340 := xaR5aVp8PredSq(__th_339)
	__th_341 := xaR5aVp8Pred4x4A(__th_340)
	return xaR5aVp8Pred4x4B(__th_341)
}

