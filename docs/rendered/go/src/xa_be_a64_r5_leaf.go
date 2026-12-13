// [Alien pure view (go) | 105 fns, 0 structs | 0 effectful]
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
func xaR5aR3(base any, rd any, rn any, rm any) any {
	return []any{alSym("raw-u32"), (base | (alWrap(alShl(rm, 16)) | (alWrap(alShl(rn, 5)) | rd)))}
}

// Encode a 2-register ARMv8 instruction word `(base | rn<<5 | rd)` as `(raw-u32 w)`.
// local
func xaR5aR2(base any, rd any, rn any) any {
	return []any{alSym("raw-u32"), (base | (alWrap(alShl(rn, 5)) | rd))}
}

// Emit exact 2-byte (bpp==2), 3-byte (bpp==3), or 4-byte (bpp==4) store of w12 to [x1], advance by x5 (bpp).
// local
func xaR5aPngStPx(l23 any, lnext any, lloop any, acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("cmp-i"), 5, 4}, __th_1)
	__th_3 := alCons([]any{alSym("bcond"), "ne", l23}, __th_2)
	__th_4 := alCons([]any{alSym("str-w"), 12, 1, 0}, __th_3)
	__th_5 := alCons([]any{alSym("b"), lnext}, __th_4)
	__th_6 := alCons([]any{alSym("lbl"), l23}, __th_5)
	__th_7 := alCons([]any{alSym("str-h"), 12, 1, 0}, __th_6)
	__th_8 := alCons([]any{alSym("cmp-i"), 5, 2}, __th_7)
	__th_9 := alCons([]any{alSym("bcond"), "eq", lnext}, __th_8)
	__th_10 := alCons([]any{alSym("ubfm"), 13, 12, 16, 23}, __th_9)
	__th_11 := alCons([]any{alSym("str-b"), 13, 1, 2}, __th_10)
	__th_12 := alCons([]any{alSym("lbl"), lnext}, __th_11)
	__th_13 := alCons([]any{alSym("add-r"), 1, 1, 5}, __th_12)
	__th_14 := alCons([]any{alSym("add-r"), 2, 2, 5}, __th_13)
	__th_15 := alCons([]any{alSym("add-r"), 3, 3, 5}, __th_14)
	__th_16 := alCons([]any{alSym("add-r"), 6, 6, 5}, __th_15)
	__th_17 := alCons([]any{alSym("add-i"), 7, 6, 4}, __th_16)
	__th_18 := alCons([]any{alSym("cmp-r"), 7, 4}, __th_17)
	return alCons([]any{alSym("bcond"), "ls", lloop}, __th_18)
}

// Emit PNG bpp=1 tight register loops for Sub/FirstPaeth (1/6), Avg (3), FirstRowAvg (5, never loads pp), Paeth (4).
// local
func xaR5aPngBpp1Onto(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".Lr5p_b1"}, __th_1)
	__th_3 := alCons([]any{alSym("cbz"), 4, ".Lr5p_zero"}, __th_2)
	__th_4 := alCons([]any{alSym("cmp-i"), 0, 1}, __th_3)
	__th_5 := alCons([]any{alSym("bcond"), "eq", ".Lr5p_b1sub"}, __th_4)
	__th_6 := alCons([]any{alSym("cmp-i"), 0, 6}, __th_5)
	__th_7 := alCons([]any{alSym("bcond"), "eq", ".Lr5p_b1sub"}, __th_6)
	__th_8 := alCons([]any{alSym("cmp-i"), 0, 3}, __th_7)
	__th_9 := alCons([]any{alSym("bcond"), "eq", ".Lr5p_b1avg"}, __th_8)
	__th_10 := alCons([]any{alSym("cmp-i"), 0, 5}, __th_9)
	__th_11 := alCons([]any{alSym("bcond"), "eq", ".Lr5p_b1favg"}, __th_10)
	__th_12 := alCons([]any{alSym("cmp-i"), 0, 4}, __th_11)
	__th_13 := alCons([]any{alSym("bcond"), "ne", ".Lr5p_zero"}, __th_12)
	__th_14 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_13)
	__th_15 := alCons([]any{alSym("movz"), 7, 0, 0}, __th_14)
	__th_16 := alCons([]any{alSym("mov-rr"), 8, 4}, __th_15)
	__th_17 := alCons([]any{alSym("lbl"), ".Lr5p_b1plp"}, __th_16)
	__th_18 := alCons([]any{alSym("ldr-b"), 9, 3, 0}, __th_17)
	__th_19 := alCons([]any{alSym("sub-r"), 10, 9, 7}, __th_18)
	__th_20 := alCons([]any{alSym("sub-r"), 11, 6, 7}, __th_19)
	__th_21 := alCons([]any{alSym("add-r"), 12, 10, 11}, __th_20)
	__th_22 := alCons([]any{alSym("cmp-i"), 10, 0}, __th_21)
	__th_23 := alCons([]any{alSym("bcond"), "ge", ".Lr5p_b1pa"}, __th_22)
	__th_24 := alCons([]any{alSym("sub-r"), 10, 31, 10}, __th_23)
	__th_25 := alCons([]any{alSym("lbl"), ".Lr5p_b1pa"}, __th_24)
	__th_26 := alCons([]any{alSym("cmp-i"), 11, 0}, __th_25)
	__th_27 := alCons([]any{alSym("bcond"), "ge", ".Lr5p_b1pb"}, __th_26)
	__th_28 := alCons([]any{alSym("sub-r"), 11, 31, 11}, __th_27)
	__th_29 := alCons([]any{alSym("lbl"), ".Lr5p_b1pb"}, __th_28)
	__th_30 := alCons([]any{alSym("cmp-i"), 12, 0}, __th_29)
	__th_31 := alCons([]any{alSym("bcond"), "ge", ".Lr5p_b1pc"}, __th_30)
	__th_32 := alCons([]any{alSym("sub-r"), 12, 31, 12}, __th_31)
	__th_33 := alCons([]any{alSym("lbl"), ".Lr5p_b1pc"}, __th_32)
	__th_34 := alCons([]any{alSym("mov-rr"), 13, 6}, __th_33)
	__th_35 := alCons([]any{alSym("cmp-r"), 11, 10}, __th_34)
	__th_36 := alCons([]any{alSym("bcond"), "ge", ".Lr5p_b1nb"}, __th_35)
	__th_37 := alCons([]any{alSym("mov-rr"), 10, 11}, __th_36)
	__th_38 := alCons([]any{alSym("mov-rr"), 13, 9}, __th_37)
	__th_39 := alCons([]any{alSym("lbl"), ".Lr5p_b1nb"}, __th_38)
	__th_40 := alCons([]any{alSym("cmp-r"), 12, 10}, __th_39)
	__th_41 := alCons([]any{alSym("bcond"), "ge", ".Lr5p_b1nc"}, __th_40)
	__th_42 := alCons([]any{alSym("mov-rr"), 13, 7}, __th_41)
	__th_43 := alCons([]any{alSym("lbl"), ".Lr5p_b1nc"}, __th_42)
	__th_44 := alCons([]any{alSym("ldr-b"), 14, 2, 0}, __th_43)
	__th_45 := alCons([]any{alSym("add-r"), 13, 13, 14}, __th_44)
	__th_46 := alCons([]any{alSym("ubfm"), 6, 13, 0, 7}, __th_45)
	__th_47 := alCons([]any{alSym("str-b"), 6, 1, 0}, __th_46)
	__th_48 := alCons([]any{alSym("mov-rr"), 7, 9}, __th_47)
	__th_49 := alCons([]any{alSym("add-i"), 1, 1, 1}, __th_48)
	__th_50 := alCons([]any{alSym("add-i"), 2, 2, 1}, __th_49)
	__th_51 := alCons([]any{alSym("add-i"), 3, 3, 1}, __th_50)
	__th_52 := alCons([]any{alSym("sub-i"), 8, 8, 1}, __th_51)
	__th_53 := alCons([]any{alSym("cbnz"), 8, ".Lr5p_b1plp"}, __th_52)
	__th_54 := alCons([]any{alSym("mov-rr"), 0, 4}, __th_53)
	__th_55 := alCons([]any{alSym("b"), ".Lr5p_ret"}, __th_54)
	__th_56 := alCons([]any{alSym("lbl"), ".Lr5p_b1sub"}, __th_55)
	__th_57 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_56)
	__th_58 := alCons([]any{alSym("mov-rr"), 7, 4}, __th_57)
	__th_59 := alCons([]any{alSym("lbl"), ".Lr5p_b1slp"}, __th_58)
	__th_60 := alCons([]any{alSym("ldr-b"), 8, 2, 0}, __th_59)
	__th_61 := alCons([]any{alSym("add-r"), 6, 6, 8}, __th_60)
	__th_62 := alCons([]any{alSym("ubfm"), 6, 6, 0, 7}, __th_61)
	__th_63 := alCons([]any{alSym("str-b"), 6, 1, 0}, __th_62)
	__th_64 := alCons([]any{alSym("add-i"), 1, 1, 1}, __th_63)
	__th_65 := alCons([]any{alSym("add-i"), 2, 2, 1}, __th_64)
	__th_66 := alCons([]any{alSym("sub-i"), 7, 7, 1}, __th_65)
	__th_67 := alCons([]any{alSym("cbnz"), 7, ".Lr5p_b1slp"}, __th_66)
	__th_68 := alCons([]any{alSym("mov-rr"), 0, 4}, __th_67)
	__th_69 := alCons([]any{alSym("b"), ".Lr5p_ret"}, __th_68)
	__th_70 := alCons([]any{alSym("lbl"), ".Lr5p_b1avg"}, __th_69)
	__th_71 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_70)
	__th_72 := alCons([]any{alSym("mov-rr"), 7, 4}, __th_71)
	__th_73 := alCons([]any{alSym("lbl"), ".Lr5p_b1alp"}, __th_72)
	__th_74 := alCons([]any{alSym("ldr-b"), 8, 2, 0}, __th_73)
	__th_75 := alCons([]any{alSym("ldr-b"), 9, 3, 0}, __th_74)
	__th_76 := alCons([]any{alSym("add-r"), 6, 6, 9}, __th_75)
	__th_77 := alCons([]any{alSym("ubfm"), 6, 6, 1, 63}, __th_76)
	__th_78 := alCons([]any{alSym("add-r"), 6, 6, 8}, __th_77)
	__th_79 := alCons([]any{alSym("ubfm"), 6, 6, 0, 7}, __th_78)
	__th_80 := alCons([]any{alSym("str-b"), 6, 1, 0}, __th_79)
	__th_81 := alCons([]any{alSym("add-i"), 1, 1, 1}, __th_80)
	__th_82 := alCons([]any{alSym("add-i"), 2, 2, 1}, __th_81)
	__th_83 := alCons([]any{alSym("add-i"), 3, 3, 1}, __th_82)
	__th_84 := alCons([]any{alSym("sub-i"), 7, 7, 1}, __th_83)
	__th_85 := alCons([]any{alSym("cbnz"), 7, ".Lr5p_b1alp"}, __th_84)
	__th_86 := alCons([]any{alSym("mov-rr"), 0, 4}, __th_85)
	__th_87 := alCons([]any{alSym("b"), ".Lr5p_ret"}, __th_86)
	__th_88 := alCons([]any{alSym("lbl"), ".Lr5p_b1favg"}, __th_87)
	__th_89 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_88)
	__th_90 := alCons([]any{alSym("mov-rr"), 7, 4}, __th_89)
	__th_91 := alCons([]any{alSym("lbl"), ".Lr5p_b1flp"}, __th_90)
	__th_92 := alCons([]any{alSym("ldr-b"), 8, 2, 0}, __th_91)
	__th_93 := alCons([]any{alSym("ubfm"), 6, 6, 1, 63}, __th_92)
	__th_94 := alCons([]any{alSym("add-r"), 6, 6, 8}, __th_93)
	__th_95 := alCons([]any{alSym("ubfm"), 6, 6, 0, 7}, __th_94)
	__th_96 := alCons([]any{alSym("str-b"), 6, 1, 0}, __th_95)
	__th_97 := alCons([]any{alSym("add-i"), 1, 1, 1}, __th_96)
	__th_98 := alCons([]any{alSym("add-i"), 2, 2, 1}, __th_97)
	__th_99 := alCons([]any{alSym("sub-i"), 7, 7, 1}, __th_98)
	__th_100 := alCons([]any{alSym("cbnz"), 7, ".Lr5p_b1flp"}, __th_99)
	__th_101 := alCons([]any{alSym("mov-rr"), 0, 4}, __th_100)
	return alCons([]any{alSym("b"), ".Lr5p_ret"}, __th_101)
}

// Emit AArch64 `flt 7` (pal8 RGB24 single/multi-row, nrows=x15), `flt 8` (pal8 RGBA32), `flt 12` (i32->u8 + bpp=3 2-lit pack).
// Entry: x1=dp, x2=rp, x3=pp, x4=rb, x5=bpp, x15=nrows (for flt 7). Uses only caller-saved x0..x17 + v0..v1!
// local
func xaR5aPngExtOnto(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_pal8_rgb"}, __th_1)
	__th_3 := alCons([]any{alSym("movz"), 10, 0, 0}, __th_2)
	__th_4 := alCons([]any{alSym("lbl"), ".Lr5a_p8_row"}, __th_3)
	__th_5 := alCons([]any{alSym("cbz"), 15, ".Lr5a_p8_go"}, __th_4)
	__th_6 := alCons([]any{alSym("ldr-b"), 6, 2, 0}, __th_5)
	__th_7 := alCons([]any{alSym("cbnz"), 6, ".Lr5a_p8_oob"}, __th_6)
	__th_8 := alCons([]any{alSym("add-i"), 2, 2, 1}, __th_7)
	__th_9 := alCons([]any{alSym("lbl"), ".Lr5a_p8_go"}, __th_8)
	__th_10 := alCons([]any{alSym("mov-rr"), 9, 4}, __th_9)
	__th_11 := alCons([]any{alSym("lbl"), ".Lr5a_p8_q"}, __th_10)
	__th_12 := alCons([]any{alSym("cmp-i"), 9, 5}, __th_11)
	__th_13 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_p8_t"}, __th_12)
	__th_14 := alCons([]any{alSym("ldr-b"), 11, 2, 0}, __th_13)
	__th_15 := alCons([]any{alSym("ldr-rw"), 12, 3, 11, 1}, __th_14)
	__th_16 := alCons([]any{alSym("orr-r"), 10, 10, 12}, __th_15)
	__th_17 := alCons([]any{alSym("str-w"), 12, 1, 0}, __th_16)
	__th_18 := alCons([]any{alSym("ldr-b"), 11, 2, 1}, __th_17)
	__th_19 := alCons([]any{alSym("ldr-rw"), 12, 3, 11, 1}, __th_18)
	__th_20 := alCons([]any{alSym("orr-r"), 10, 10, 12}, __th_19)
	__th_21 := alCons([]any{alSym("add-i"), 6, 1, 3}, __th_20)
	__th_22 := alCons([]any{alSym("str-w"), 12, 6, 0}, __th_21)
	__th_23 := alCons([]any{alSym("ldr-b"), 11, 2, 2}, __th_22)
	__th_24 := alCons([]any{alSym("ldr-rw"), 12, 3, 11, 1}, __th_23)
	__th_25 := alCons([]any{alSym("orr-r"), 10, 10, 12}, __th_24)
	__th_26 := alCons([]any{alSym("add-i"), 6, 1, 6}, __th_25)
	__th_27 := alCons([]any{alSym("str-w"), 12, 6, 0}, __th_26)
	__th_28 := alCons([]any{alSym("ldr-b"), 11, 2, 3}, __th_27)
	__th_29 := alCons([]any{alSym("ldr-rw"), 12, 3, 11, 1}, __th_28)
	__th_30 := alCons([]any{alSym("orr-r"), 10, 10, 12}, __th_29)
	__th_31 := alCons([]any{alSym("add-i"), 6, 1, 9}, __th_30)
	__th_32 := alCons([]any{alSym("str-w"), 12, 6, 0}, __th_31)
	__th_33 := alCons([]any{alSym("add-i"), 2, 2, 4}, __th_32)
	__th_34 := alCons([]any{alSym("add-i"), 1, 1, 12}, __th_33)
	__th_35 := alCons([]any{alSym("sub-i"), 9, 9, 4}, __th_34)
	__th_36 := alCons([]any{alSym("b"), ".Lr5a_p8_q"}, __th_35)
	__th_37 := alCons([]any{alSym("lbl"), ".Lr5a_p8_t"}, __th_36)
	__th_38 := alCons([]any{alSym("cbz"), 9, ".Lr5a_p8_rdn"}, __th_37)
	__th_39 := alCons([]any{alSym("ldr-b"), 11, 2, 0}, __th_38)
	__th_40 := alCons([]any{alSym("ldr-rw"), 12, 3, 11, 1}, __th_39)
	__th_41 := alCons([]any{alSym("orr-r"), 10, 10, 12}, __th_40)
	__th_42 := alCons([]any{alSym("str-h"), 12, 1, 0}, __th_41)
	__th_43 := alCons([]any{alSym("ubfm"), 13, 12, 16, 23}, __th_42)
	__th_44 := alCons([]any{alSym("str-b"), 13, 1, 2}, __th_43)
	__th_45 := alCons([]any{alSym("add-i"), 2, 2, 1}, __th_44)
	__th_46 := alCons([]any{alSym("add-i"), 1, 1, 3}, __th_45)
	__th_47 := alCons([]any{alSym("sub-i"), 9, 9, 1}, __th_46)
	__th_48 := alCons([]any{alSym("b"), ".Lr5a_p8_t"}, __th_47)
	__th_49 := alCons([]any{alSym("lbl"), ".Lr5a_p8_rdn"}, __th_48)
	__th_50 := alCons([]any{alSym("cmp-i"), 15, 1}, __th_49)
	__th_51 := alCons([]any{alSym("bcond"), "le", ".Lr5a_p8_end"}, __th_50)
	__th_52 := alCons([]any{alSym("sub-i"), 15, 15, 1}, __th_51)
	__th_53 := alCons([]any{alSym("b"), ".Lr5a_p8_row"}, __th_52)
	__th_54 := alCons([]any{alSym("lbl"), ".Lr5a_p8_end"}, __th_53)
	__th_55 := alCons([]any{alSym("sbfm"), 10, 10, 0, 31}, __th_54)
	__th_56 := alCons([]any{alSym("cmp-i"), 10, 0}, __th_55)
	__th_57 := alCons([]any{alSym("bcond"), "lt", ".Lr5a_p8_oob"}, __th_56)
	__th_58 := alCons([]any{alSym("mov-rr"), 0, 4}, __th_57)
	__th_59 := alCons([]any{alSym("b"), ".Lr5a_ext_r"}, __th_58)
	__th_60 := alCons([]any{alSym("lbl"), ".Lr5a_p8_oob"}, __th_59)
	__th_61 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_60)
	__th_62 := alCons([]any{alSym("sub-r"), 0, 31, 0}, __th_61)
	__th_63 := alCons([]any{alSym("b"), ".Lr5a_ext_r"}, __th_62)
	__th_64 := alCons([]any{alSym("lbl"), ".Lr5a_pal8_rgba"}, __th_63)
	__th_65 := alCons([]any{alSym("mov-rr"), 9, 4}, __th_64)
	__th_66 := alCons([]any{alSym("lbl"), ".Lr5a_p8a_q"}, __th_65)
	__th_67 := alCons([]any{alSym("cmp-i"), 9, 4}, __th_66)
	__th_68 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_p8a_t"}, __th_67)
	__th_69 := alCons([]any{alSym("ldr-b"), 11, 2, 0}, __th_68)
	__th_70 := alCons([]any{alSym("ldr-rw"), 12, 3, 11, 1}, __th_69)
	__th_71 := alCons([]any{alSym("str-w"), 12, 1, 0}, __th_70)
	__th_72 := alCons([]any{alSym("ldr-b"), 11, 2, 1}, __th_71)
	__th_73 := alCons([]any{alSym("ldr-rw"), 12, 3, 11, 1}, __th_72)
	__th_74 := alCons([]any{alSym("str-w"), 12, 1, 4}, __th_73)
	__th_75 := alCons([]any{alSym("ldr-b"), 11, 2, 2}, __th_74)
	__th_76 := alCons([]any{alSym("ldr-rw"), 12, 3, 11, 1}, __th_75)
	__th_77 := alCons([]any{alSym("str-w"), 12, 1, 8}, __th_76)
	__th_78 := alCons([]any{alSym("ldr-b"), 11, 2, 3}, __th_77)
	__th_79 := alCons([]any{alSym("ldr-rw"), 12, 3, 11, 1}, __th_78)
	__th_80 := alCons([]any{alSym("str-w"), 12, 1, 12}, __th_79)
	__th_81 := alCons([]any{alSym("add-i"), 2, 2, 4}, __th_80)
	__th_82 := alCons([]any{alSym("add-i"), 1, 1, 16}, __th_81)
	__th_83 := alCons([]any{alSym("sub-i"), 9, 9, 4}, __th_82)
	__th_84 := alCons([]any{alSym("b"), ".Lr5a_p8a_q"}, __th_83)
	__th_85 := alCons([]any{alSym("lbl"), ".Lr5a_p8a_t"}, __th_84)
	__th_86 := alCons([]any{alSym("cbz"), 9, ".Lr5a_p8a_end"}, __th_85)
	__th_87 := alCons([]any{alSym("ldr-b"), 11, 2, 0}, __th_86)
	__th_88 := alCons([]any{alSym("ldr-rw"), 12, 3, 11, 1}, __th_87)
	__th_89 := alCons([]any{alSym("str-w"), 12, 1, 0}, __th_88)
	__th_90 := alCons([]any{alSym("add-i"), 2, 2, 1}, __th_89)
	__th_91 := alCons([]any{alSym("add-i"), 1, 1, 4}, __th_90)
	__th_92 := alCons([]any{alSym("sub-i"), 9, 9, 1}, __th_91)
	__th_93 := alCons([]any{alSym("b"), ".Lr5a_p8a_t"}, __th_92)
	__th_94 := alCons([]any{alSym("lbl"), ".Lr5a_p8a_end"}, __th_93)
	__th_95 := alCons([]any{alSym("mov-rr"), 0, 4}, __th_94)
	__th_96 := alCons([]any{alSym("b"), ".Lr5a_ext_r"}, __th_95)
	__th_97 := alCons([]any{alSym("lbl"), ".Lr5a_i32u8"}, __th_96)
	__th_98 := alCons([]any{alSym("cmp-i"), 5, 0}, __th_97)
	__th_99 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_i32c"}, __th_98)
	__th_100 := alCons([]any{alSym("cmp-i"), 5, 3}, __th_99)
	__th_101 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_i32sw"}, __th_100)
	__th_102 := alCons([]any{alSym("lbl"), ".Lr5a_i32c"}, __th_101)
	__th_103 := alCons([]any{alSym("mov-rr"), 7, 1}, __th_102)
	__th_104 := alCons([]any{alSym("mov-rr"), 9, 4}, __th_103)
	__th_105 := alCons([]any{alSym("lbl"), ".Lr5a_i32q"}, __th_104)
	__th_106 := alCons([]any{alSym("cmp-i"), 9, 4}, __th_105)
	__th_107 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_i32s"}, __th_106)
	__th_108 := alCons(xaR5aR2(1019282432, 0, 2), __th_107)
	__th_109 := alCons(xaR5aR2(1015088128, 0, 1), __th_108)
	__th_110 := alCons([]any{alSym("sub-i"), 9, 9, 4}, __th_109)
	__th_111 := alCons([]any{alSym("b"), ".Lr5a_i32q"}, __th_110)
	__th_112 := alCons([]any{alSym("lbl"), ".Lr5a_i32s"}, __th_111)
	__th_113 := alCons([]any{alSym("cbz"), 9, ".Lr5a_i32p2"}, __th_112)
	__th_114 := alCons([]any{alSym("ldr-w"), 11, 2, 0}, __th_113)
	__th_115 := alCons([]any{alSym("str-w"), 11, 1, 0}, __th_114)
	__th_116 := alCons([]any{alSym("add-i"), 2, 2, 4}, __th_115)
	__th_117 := alCons([]any{alSym("add-i"), 1, 1, 4}, __th_116)
	__th_118 := alCons([]any{alSym("sub-i"), 9, 9, 1}, __th_117)
	__th_119 := alCons([]any{alSym("b"), ".Lr5a_i32s"}, __th_118)
	__th_120 := alCons([]any{alSym("lbl"), ".Lr5a_i32p2"}, __th_119)
	__th_121 := alCons([]any{alSym("cmp-i"), 5, 3}, __th_120)
	__th_122 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_i32dn"}, __th_121)
	__th_123 := alCons([]any{alSym("movz"), 9, 2047, 0}, __th_122)
	__th_124 := alCons([]any{alSym("movz"), 14, 256, 1}, __th_123)
	__th_125 := alCons([]any{alSym("movz"), 15, 512, 1}, __th_124)
	__th_126 := alCons([]any{alSym("lbl"), ".Lr5a_p2lp"}, __th_125)
	__th_127 := alCons([]any{alSym("ldr-rw"), 11, 7, 9, 1}, __th_126)
	__th_128 := alCons([]any{alSym("sub-r"), 12, 11, 14}, __th_127)
	__th_129 := alCons([]any{alSym("cmp-r"), 12, 14}, __th_128)
	__th_130 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_p2nx"}, __th_129)
	__th_131 := alCons([]any{alSym("ubfm"), 12, 11, 0, 3}, __th_130)
	__th_132 := alCons([]any{alSym("cmp-i"), 12, 10}, __th_131)
	__th_133 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_p2nx"}, __th_132)
	__th_134 := alCons([]any{alSym("lsrv"), 13, 9, 12}, __th_133)
	__th_135 := alCons([]any{alSym("ldr-rw"), 13, 7, 13, 1}, __th_134)
	__th_136 := alCons([]any{alSym("sub-r"), 16, 13, 14}, __th_135)
	__th_137 := alCons([]any{alSym("cmp-r"), 16, 14}, __th_136)
	__th_138 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_p2nx"}, __th_137)
	__th_139 := alCons([]any{alSym("ubfm"), 16, 13, 0, 3}, __th_138)
	__th_140 := alCons([]any{alSym("add-r"), 12, 12, 16}, __th_139)
	__th_141 := alCons([]any{alSym("cmp-i"), 12, 11}, __th_140)
	__th_142 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_p2nx"}, __th_141)
	__th_143 := alCons([]any{alSym("ubfm"), 11, 11, 8, 15}, __th_142)
	__th_144 := alCons([]any{alSym("orr-r-lsl"), 12, 12, 11, 8}, __th_143)
	__th_145 := alCons([]any{alSym("ubfm"), 13, 13, 8, 15}, __th_144)
	__th_146 := alCons([]any{alSym("orr-r-lsl"), 12, 12, 13, 16}, __th_145)
	__th_147 := alCons([]any{alSym("orr-r"), 12, 12, 15}, __th_146)
	__th_148 := alCons([]any{alSym("str-rw"), 12, 7, 9, 1}, __th_147)
	__th_149 := alCons([]any{alSym("lbl"), ".Lr5a_p2nx"}, __th_148)
	__th_150 := alCons([]any{alSym("sub-i"), 9, 9, 1}, __th_149)
	__th_151 := alCons([]any{alSym("cmp-i"), 9, 0}, __th_150)
	__th_152 := alCons([]any{alSym("bcond"), "ge", ".Lr5a_p2lp"}, __th_151)
	__th_153 := alCons([]any{alSym("lbl"), ".Lr5a_i32dn"}, __th_152)
	__th_154 := alCons([]any{alSym("mov-rr"), 0, 4}, __th_153)
	__th_155 := alCons([]any{alSym("b"), ".Lr5a_ext_r"}, __th_154)
	__th_156 := alCons([]any{alSym("lbl"), ".Lr5a_i32sw"}, __th_155)
	__th_157 := alCons([]any{alSym("mov-rr"), 9, 4}, __th_156)
	__th_158 := alCons([]any{alSym("lbl"), ".Lr5a_swlp"}, __th_157)
	__th_159 := alCons([]any{alSym("cbz"), 9, ".Lr5a_i32dn"}, __th_158)
	__th_160 := alCons([]any{alSym("ldr-w"), 11, 2, 0}, __th_159)
	__th_161 := alCons([]any{alSym("ubfm"), 12, 11, 0, 7}, __th_160)
	__th_162 := alCons([]any{alSym("ubfm"), 13, 11, 8, 15}, __th_161)
	__th_163 := alCons([]any{alSym("ubfm"), 14, 11, 16, 23}, __th_162)
	__th_164 := alCons([]any{alSym("ubfm"), 15, 11, 24, 31}, __th_163)
	__th_165 := alCons([]any{alSym("cmp-i"), 5, 2}, __th_164)
	__th_166 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_swnog"}, __th_165)
	__th_167 := alCons([]any{alSym("add-r"), 12, 12, 13}, __th_166)
	__th_168 := alCons([]any{alSym("ubfm"), 12, 12, 0, 7}, __th_167)
	__th_169 := alCons([]any{alSym("add-r"), 14, 14, 13}, __th_168)
	__th_170 := alCons([]any{alSym("ubfm"), 14, 14, 0, 7}, __th_169)
	__th_171 := alCons([]any{alSym("lbl"), ".Lr5a_swnog"}, __th_170)
	__th_172 := alCons([]any{alSym("orr-r-lsl"), 14, 14, 13, 8}, __th_171)
	__th_173 := alCons([]any{alSym("orr-r-lsl"), 14, 14, 12, 16}, __th_172)
	__th_174 := alCons([]any{alSym("orr-r-lsl"), 14, 14, 15, 24}, __th_173)
	__th_175 := alCons([]any{alSym("str-w"), 14, 1, 0}, __th_174)
	__th_176 := alCons([]any{alSym("add-i"), 2, 2, 4}, __th_175)
	__th_177 := alCons([]any{alSym("add-i"), 1, 1, 4}, __th_176)
	__th_178 := alCons([]any{alSym("sub-i"), 9, 9, 1}, __th_177)
	return alCons([]any{alSym("b"), ".Lr5a_swlp"}, __th_178)
}

// Emit one unrolled branchless 1-lit/2-lit 11-bit lookup step for AArch64 flt 13 (x9=bb, x10=bc, x3=lt, x7=out).
// Uses x11=entry, x12/x13 scratch, x17=0x01000000, x16=0x02000000 (hoisted once per call!).
// local
func xaR5aInfLitStep(mlbl any, acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("ubfm"), 11, 9, 0, 10}, __th_1)
	__th_3 := alCons([]any{alSym("ldr-rw"), 11, 3, 11, 1}, __th_2)
	__th_4 := alCons([]any{alSym("sub-r"), 12, 11, 17}, __th_3)
	__th_5 := alCons([]any{alSym("cmp-r"), 12, 16}, __th_4)
	__th_6 := alCons([]any{alSym("bcond"), "hs", mlbl}, __th_5)
	__th_7 := alCons([]any{alSym("ubfm"), 12, 11, 0, 3}, __th_6)
	__th_8 := alCons([]any{alSym("lsrv"), 9, 9, 12}, __th_7)
	__th_9 := alCons([]any{alSym("sub-r"), 10, 10, 12}, __th_8)
	__th_10 := alCons([]any{alSym("ubfm"), 12, 11, 8, 23}, __th_9)
	__th_11 := alCons([]any{alSym("str-h"), 12, 7, 0}, __th_10)
	__th_12 := alCons([]any{alSym("ubfm"), 12, 11, 24, 31}, __th_11)
	return alCons([]any{alSym("add-r"), 7, 7, 12}, __th_12)
}

// Emit AArch64 `flt 13` (R5 DEFLATE fast inflate): zero stack frame (uses x0..x17 + v0), branchless 64b refill,
// 3x unrolled 1/2-lit 11-bit lt, 2-level sec, 10-bit dt, 16B NEON match copy + dup.16b/8h/4s dist=1/2/3/4 RLE!
// Entry: x1=dp, x2=rp(s_base), x3=pp(lt 16384B), x4=ocap. State at [x1+x4]: bp, olen, lb, ol.
// local
func xaR5aInflateOnto(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_inf"}, __th_1)
	__th_3 := alCons([]any{alSym("add-r"), 4, 1, 4}, __th_2)
	__th_4 := alCons([]any{alSym("ldr-x"), 11, 4, 0}, __th_3)
	__th_5 := alCons([]any{alSym("ldr-x"), 7, 4, 8}, __th_4)
	__th_6 := alCons([]any{alSym("ldr-x"), 6, 4, 16}, __th_5)
	__th_7 := alCons([]any{alSym("ldr-x"), 8, 4, 24}, __th_6)
	__th_8 := alCons([]any{alSym("add-r"), 7, 1, 7}, __th_7)
	__th_9 := alCons([]any{alSym("add-r"), 8, 1, 8}, __th_8)
	__th_10 := alCons([]any{alSym("ubfm"), 6, 6, 3, 63}, __th_9)
	__th_11 := alCons([]any{alSym("add-r"), 6, 2, 6}, __th_10)
	__th_12 := alCons([]any{alSym("ubfm"), 5, 11, 3, 63}, __th_11)
	__th_13 := alCons([]any{alSym("add-r"), 5, 2, 5}, __th_12)
	__th_14 := alCons([]any{alSym("movz"), 9, 0, 0}, __th_13)
	__th_15 := alCons([]any{alSym("movz"), 10, 0, 0}, __th_14)
	__th_16 := alCons([]any{alSym("ubfm"), 12, 11, 0, 2}, __th_15)
	__th_17 := alCons([]any{alSym("cbz"), 12, ".Lr5a_inf_go"}, __th_16)
	__th_18 := alCons([]any{alSym("ldr-b"), 9, 5, 0}, __th_17)
	__th_19 := alCons([]any{alSym("lsrv"), 9, 9, 12}, __th_18)
	__th_20 := alCons([]any{alSym("movz"), 10, 8, 0}, __th_19)
	__th_21 := alCons([]any{alSym("sub-r"), 10, 10, 12}, __th_20)
	__th_22 := alCons([]any{alSym("add-i"), 5, 5, 1}, __th_21)
	__th_23 := alCons([]any{alSym("lbl"), ".Lr5a_inf_go"}, __th_22)
	__th_24 := alCons([]any{alSym("movz"), 17, 256, 1}, __th_23)
	__th_25 := alCons([]any{alSym("movz"), 16, 512, 1}, __th_24)
	__th_26 := alCons([]any{alSym("lbl"), ".Lr5a_inf_lp"}, __th_25)
	__th_27 := alCons([]any{alSym("cmp-r"), 5, 6}, __th_26)
	__th_28 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_inf_dn"}, __th_27)
	__th_29 := alCons([]any{alSym("cmp-r"), 7, 8}, __th_28)
	__th_30 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_inf_dn"}, __th_29)
	__th_31 := alCons([]any{alSym("ldr-x"), 12, 5, 0}, __th_30)
	__th_32 := alCons([]any{alSym("lslv"), 12, 12, 10}, __th_31)
	__th_33 := alCons([]any{alSym("orr-r"), 9, 9, 12}, __th_32)
	__th_34 := alCons([]any{alSym("movz"), 12, 63, 0}, __th_33)
	__th_35 := alCons([]any{alSym("sub-r"), 12, 12, 10}, __th_34)
	__th_36 := alCons([]any{alSym("ubfm"), 12, 12, 3, 63}, __th_35)
	__th_37 := alCons([]any{alSym("add-r"), 5, 5, 12}, __th_36)
	__th_38 := alCons([]any{alSym("movz"), 12, 56, 0}, __th_37)
	__th_39 := alCons([]any{alSym("orr-r"), 10, 10, 12}, __th_38)
	__th_40 := xaR5aInfLitStep(".Lr5a_inf_m0", __th_39)
	__th_41 := xaR5aInfLitStep(".Lr5a_inf_m", __th_40)
	__th_42 := xaR5aInfLitStep(".Lr5a_inf_m", __th_41)
	__th_43 := alCons([]any{alSym("b"), ".Lr5a_inf_lp"}, __th_42)
	__th_44 := alCons([]any{alSym("lbl"), ".Lr5a_inf_m"}, __th_43)
	__th_45 := alCons([]any{alSym("movz"), 12, 2048, 1}, __th_44)
	__th_46 := alCons([]any{alSym("cmp-r"), 11, 12}, __th_45)
	__th_47 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_inf_dn"}, __th_46)
	__th_48 := alCons([]any{alSym("cmp-i"), 10, 44}, __th_47)
	__th_49 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_inf_mr"}, __th_48)
	__th_50 := alCons([]any{alSym("cmp-r"), 5, 6}, __th_49)
	__th_51 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_inf_dn"}, __th_50)
	__th_52 := alCons([]any{alSym("ldr-x"), 12, 5, 0}, __th_51)
	__th_53 := alCons([]any{alSym("lslv"), 12, 12, 10}, __th_52)
	__th_54 := alCons([]any{alSym("orr-r"), 9, 9, 12}, __th_53)
	__th_55 := alCons([]any{alSym("movz"), 12, 63, 0}, __th_54)
	__th_56 := alCons([]any{alSym("sub-r"), 12, 12, 10}, __th_55)
	__th_57 := alCons([]any{alSym("ubfm"), 12, 12, 3, 63}, __th_56)
	__th_58 := alCons([]any{alSym("add-r"), 5, 5, 12}, __th_57)
	__th_59 := alCons([]any{alSym("movz"), 12, 56, 0}, __th_58)
	__th_60 := alCons([]any{alSym("orr-r"), 10, 10, 12}, __th_59)
	__th_61 := alCons([]any{alSym("b"), ".Lr5a_inf_mr"}, __th_60)
	__th_62 := alCons([]any{alSym("lbl"), ".Lr5a_inf_m0"}, __th_61)
	__th_63 := alCons([]any{alSym("movz"), 12, 2048, 1}, __th_62)
	__th_64 := alCons([]any{alSym("cmp-r"), 11, 12}, __th_63)
	__th_65 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_inf_dn"}, __th_64)
	__th_66 := alCons([]any{alSym("lbl"), ".Lr5a_inf_mr"}, __th_65)
	__th_67 := alCons([]any{alSym("movz"), 12, 8192, 1}, __th_66)
	__th_68 := alCons([]any{alSym("cmp-r"), 11, 12}, __th_67)
	__th_69 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_inf_mgo"}, __th_68)
	__th_70 := alCons([]any{alSym("ubfm"), 12, 11, 0, 3}, __th_69)
	__th_71 := alCons([]any{alSym("cmp-i"), 12, 1}, __th_70)
	__th_72 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_inf_dn"}, __th_71)
	__th_73 := alCons([]any{alSym("cmp-i"), 12, 4}, __th_72)
	__th_74 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_inf_dn"}, __th_73)
	__th_75 := alCons([]any{alSym("ubfm"), 13, 11, 4, 15}, __th_74)
	__th_76 := alCons([]any{alSym("movz"), 14, 1, 0}, __th_75)
	__th_77 := alCons([]any{alSym("lslv"), 14, 14, 12}, __th_76)
	__th_78 := alCons([]any{alSym("sub-i"), 14, 14, 1}, __th_77)
	__th_79 := alCons([]any{alSym("ubfm"), 15, 9, 11, 63}, __th_78)
	__th_80 := alCons([]any{alSym("and-r"), 15, 15, 14}, __th_79)
	__th_81 := alCons([]any{alSym("add-r"), 13, 13, 15}, __th_80)
	__th_82 := alCons([]any{alSym("cmp-i"), 13, 3072}, __th_81)
	__th_83 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_inf_dn"}, __th_82)
	__th_84 := alCons([]any{alSym("ldr-rw"), 11, 3, 13, 1}, __th_83)
	__th_85 := alCons([]any{alSym("movz"), 12, 2048, 1}, __th_84)
	__th_86 := alCons([]any{alSym("cmp-r"), 11, 12}, __th_85)
	__th_87 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_inf_mgo"}, __th_86)
	__th_88 := alCons([]any{alSym("sub-r"), 12, 11, 17}, __th_87)
	__th_89 := alCons([]any{alSym("cmp-r"), 12, 17}, __th_88)
	__th_90 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_inf_dn"}, __th_89)
	__th_91 := alCons([]any{alSym("ubfm"), 12, 11, 0, 3}, __th_90)
	__th_92 := alCons([]any{alSym("cmp-i"), 12, 12}, __th_91)
	__th_93 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_inf_dn"}, __th_92)
	__th_94 := alCons([]any{alSym("ubfm"), 13, 11, 8, 15}, __th_93)
	__th_95 := alCons([]any{alSym("str-b"), 13, 7, 0}, __th_94)
	__th_96 := alCons([]any{alSym("add-i"), 7, 7, 1}, __th_95)
	__th_97 := alCons([]any{alSym("lsrv"), 9, 9, 12}, __th_96)
	__th_98 := alCons([]any{alSym("sub-r"), 10, 10, 12}, __th_97)
	__th_99 := alCons([]any{alSym("b"), ".Lr5a_inf_lp"}, __th_98)
	__th_100 := alCons([]any{alSym("lbl"), ".Lr5a_inf_mgo"}, __th_99)
	__th_101 := alCons([]any{alSym("movz"), 12, 4096, 1}, __th_100)
	__th_102 := alCons([]any{alSym("cmp-r"), 11, 12}, __th_101)
	__th_103 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_inf_dn"}, __th_102)
	__th_104 := alCons([]any{alSym("ubfm"), 12, 11, 0, 3}, __th_103)
	__th_105 := alCons([]any{alSym("cbz"), 12, ".Lr5a_inf_dn"}, __th_104)
	__th_106 := alCons([]any{alSym("ubfm"), 13, 11, 22, 24}, __th_105)
	__th_107 := alCons([]any{alSym("lsrv"), 14, 9, 12}, __th_106)
	__th_108 := alCons([]any{alSym("add-r"), 15, 12, 13}, __th_107)
	__th_109 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_108)
	__th_110 := alCons([]any{alSym("lslv"), 0, 0, 13}, __th_109)
	__th_111 := alCons([]any{alSym("sub-i"), 0, 0, 1}, __th_110)
	__th_112 := alCons([]any{alSym("and-r"), 14, 14, 0}, __th_111)
	__th_113 := alCons([]any{alSym("ubfm"), 11, 11, 13, 21}, __th_112)
	__th_114 := alCons([]any{alSym("add-r"), 11, 11, 14}, __th_113)
	__th_115 := alCons([]any{alSym("sub-i"), 12, 11, 1}, __th_114)
	__th_116 := alCons([]any{alSym("cmp-i"), 12, 257}, __th_115)
	__th_117 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_inf_dn"}, __th_116)
	__th_118 := alCons([]any{alSym("lsrv"), 14, 9, 15}, __th_117)
	__th_119 := alCons([]any{alSym("ubfm"), 12, 14, 0, 9}, __th_118)
	__th_120 := alCons([]any{alSym("add-i12"), 13, 3, 3}, __th_119)
	__th_121 := alCons([]any{alSym("ldr-rw"), 12, 13, 12, 1}, __th_120)
	__th_122 := alCons([]any{alSym("sub-i"), 13, 12, 1}, __th_121)
	__th_123 := alCons([]any{alSym("movz"), 0, 4096, 1}, __th_122)
	__th_124 := alCons([]any{alSym("sub-i"), 0, 0, 1}, __th_123)
	__th_125 := alCons([]any{alSym("cmp-r"), 13, 0}, __th_124)
	__th_126 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_inf_dn"}, __th_125)
	__th_127 := alCons([]any{alSym("ubfm"), 13, 12, 0, 3}, __th_126)
	__th_128 := alCons([]any{alSym("cbz"), 13, ".Lr5a_inf_dn"}, __th_127)
	__th_129 := alCons([]any{alSym("lsrv"), 14, 14, 13}, __th_128)
	__th_130 := alCons([]any{alSym("ubfm"), 0, 12, 24, 27}, __th_129)
	__th_131 := alCons([]any{alSym("add-r"), 15, 15, 13}, __th_130)
	__th_132 := alCons([]any{alSym("add-r"), 15, 15, 0}, __th_131)
	__th_133 := alCons([]any{alSym("cmp-r"), 15, 10}, __th_132)
	__th_134 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_inf_dn"}, __th_133)
	__th_135 := alCons([]any{alSym("movz"), 13, 1, 0}, __th_134)
	__th_136 := alCons([]any{alSym("lslv"), 13, 13, 0}, __th_135)
	__th_137 := alCons([]any{alSym("sub-i"), 13, 13, 1}, __th_136)
	__th_138 := alCons([]any{alSym("and-r"), 14, 14, 13}, __th_137)
	__th_139 := alCons([]any{alSym("ubfm"), 12, 12, 9, 23}, __th_138)
	__th_140 := alCons([]any{alSym("add-r"), 12, 12, 14}, __th_139)
	__th_141 := alCons([]any{alSym("cbz"), 12, ".Lr5a_inf_dn"}, __th_140)
	__th_142 := alCons([]any{alSym("sub-r"), 13, 7, 1}, __th_141)
	__th_143 := alCons([]any{alSym("cmp-r"), 12, 13}, __th_142)
	__th_144 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_inf_dn"}, __th_143)
	__th_145 := alCons([]any{alSym("lsrv"), 9, 9, 15}, __th_144)
	__th_146 := alCons([]any{alSym("sub-r"), 10, 10, 15}, __th_145)
	__th_147 := alCons([]any{alSym("mov-rr"), 14, 7}, __th_146)
	__th_148 := alCons([]any{alSym("add-r"), 7, 7, 11}, __th_147)
	__th_149 := alCons([]any{alSym("sub-r"), 13, 14, 12}, __th_148)
	__th_150 := alCons([]any{alSym("cmp-i"), 12, 16}, __th_149)
	__th_151 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_inf_csm"}, __th_150)
	__th_152 := alCons(xaR5aR2(1019282432, 0, 13), __th_151)
	__th_153 := alCons(xaR5aR2(1015088128, 0, 14), __th_152)
	__th_154 := alCons([]any{alSym("cmp-i"), 11, 16}, __th_153)
	__th_155 := alCons([]any{alSym("bcond"), "le", ".Lr5a_inf_lp"}, __th_154)
	__th_156 := alCons([]any{alSym("lbl"), ".Lr5a_inf_c16"}, __th_155)
	__th_157 := alCons([]any{alSym("sub-i"), 11, 11, 16}, __th_156)
	__th_158 := alCons(xaR5aR2(1019282432, 0, 13), __th_157)
	__th_159 := alCons(xaR5aR2(1015088128, 0, 14), __th_158)
	__th_160 := alCons([]any{alSym("cmp-i"), 11, 16}, __th_159)
	__th_161 := alCons([]any{alSym("bcond"), "gt", ".Lr5a_inf_c16"}, __th_160)
	__th_162 := alCons([]any{alSym("b"), ".Lr5a_inf_lp"}, __th_161)
	__th_163 := alCons([]any{alSym("lbl"), ".Lr5a_inf_csm"}, __th_162)
	__th_164 := alCons([]any{alSym("cmp-i"), 12, 1}, __th_163)
	__th_165 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_inf_d2"}, __th_164)
	__th_166 := alCons([]any{alSym("ldr-b"), 15, 13, 0}, __th_165)
	__th_167 := alCons(xaR5aR2(1308691456, 0, 15), __th_166)
	__th_168 := alCons([]any{alSym("b"), ".Lr5a_inf_rle"}, __th_167)
	__th_169 := alCons([]any{alSym("lbl"), ".Lr5a_inf_d2"}, __th_168)
	__th_170 := alCons([]any{alSym("cmp-i"), 12, 2}, __th_169)
	__th_171 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_inf_d4"}, __th_170)
	__th_172 := alCons([]any{alSym("ldr-h"), 15, 13, 0}, __th_171)
	__th_173 := alCons(xaR5aR2(1308756992, 0, 15), __th_172)
	__th_174 := alCons([]any{alSym("b"), ".Lr5a_inf_rle"}, __th_173)
	__th_175 := alCons([]any{alSym("lbl"), ".Lr5a_inf_d4"}, __th_174)
	__th_176 := alCons([]any{alSym("cmp-i"), 12, 4}, __th_175)
	__th_177 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_inf_d3"}, __th_176)
	__th_178 := alCons([]any{alSym("ldr-w"), 15, 13, 0}, __th_177)
	__th_179 := alCons(xaR5aR2(1308888064, 0, 15), __th_178)
	__th_180 := alCons([]any{alSym("lbl"), ".Lr5a_inf_rle"}, __th_179)
	__th_181 := alCons(xaR5aR2(1015088128, 0, 14), __th_180)
	__th_182 := alCons([]any{alSym("cmp-i"), 11, 16}, __th_181)
	__th_183 := alCons([]any{alSym("bcond"), "le", ".Lr5a_inf_lp"}, __th_182)
	__th_184 := alCons([]any{alSym("lbl"), ".Lr5a_inf_rlp"}, __th_183)
	__th_185 := alCons([]any{alSym("sub-i"), 11, 11, 16}, __th_184)
	__th_186 := alCons(xaR5aR2(1015088128, 0, 14), __th_185)
	__th_187 := alCons([]any{alSym("cmp-i"), 11, 16}, __th_186)
	__th_188 := alCons([]any{alSym("bcond"), "gt", ".Lr5a_inf_rlp"}, __th_187)
	__th_189 := alCons([]any{alSym("b"), ".Lr5a_inf_lp"}, __th_188)
	__th_190 := alCons([]any{alSym("lbl"), ".Lr5a_inf_d3"}, __th_189)
	__th_191 := alCons([]any{alSym("cmp-i"), 12, 3}, __th_190)
	__th_192 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_inf_d8"}, __th_191)
	__th_193 := alCons([]any{alSym("ldr-w"), 15, 13, 0}, __th_192)
	__th_194 := alCons([]any{alSym("ubfm"), 15, 15, 0, 23}, __th_193)
	__th_195 := alCons([]any{alSym("orr-r-lsl"), 15, 15, 15, 24}, __th_194)
	__th_196 := alCons([]any{alSym("lbl"), ".Lr5a_inf_r3"}, __th_195)
	__th_197 := alCons([]any{alSym("str-x"), 15, 14, 0}, __th_196)
	__th_198 := alCons([]any{alSym("add-i"), 14, 14, 6}, __th_197)
	__th_199 := alCons([]any{alSym("sub-i"), 11, 11, 6}, __th_198)
	__th_200 := alCons([]any{alSym("cmp-i"), 11, 0}, __th_199)
	__th_201 := alCons([]any{alSym("bcond"), "gt", ".Lr5a_inf_r3"}, __th_200)
	__th_202 := alCons([]any{alSym("b"), ".Lr5a_inf_lp"}, __th_201)
	__th_203 := alCons([]any{alSym("lbl"), ".Lr5a_inf_d8"}, __th_202)
	__th_204 := alCons([]any{alSym("cmp-i"), 12, 8}, __th_203)
	__th_205 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_inf_d1"}, __th_204)
	__th_206 := alCons([]any{alSym("lbl"), ".Lr5a_inf_c8"}, __th_205)
	__th_207 := alCons([]any{alSym("ldr-x"), 15, 13, 0}, __th_206)
	__th_208 := alCons([]any{alSym("str-x"), 15, 14, 0}, __th_207)
	__th_209 := alCons([]any{alSym("add-i"), 13, 13, 8}, __th_208)
	__th_210 := alCons([]any{alSym("add-i"), 14, 14, 8}, __th_209)
	__th_211 := alCons([]any{alSym("sub-i"), 11, 11, 8}, __th_210)
	__th_212 := alCons([]any{alSym("cmp-i"), 11, 0}, __th_211)
	__th_213 := alCons([]any{alSym("bcond"), "gt", ".Lr5a_inf_c8"}, __th_212)
	__th_214 := alCons([]any{alSym("b"), ".Lr5a_inf_lp"}, __th_213)
	__th_215 := alCons([]any{alSym("lbl"), ".Lr5a_inf_d1"}, __th_214)
	__th_216 := alCons([]any{alSym("ldr-b"), 15, 13, 0}, __th_215)
	__th_217 := alCons([]any{alSym("str-b"), 15, 14, 0}, __th_216)
	__th_218 := alCons([]any{alSym("add-i"), 13, 13, 1}, __th_217)
	__th_219 := alCons([]any{alSym("add-i"), 14, 14, 1}, __th_218)
	__th_220 := alCons([]any{alSym("sub-i"), 11, 11, 1}, __th_219)
	__th_221 := alCons([]any{alSym("cmp-i"), 11, 0}, __th_220)
	__th_222 := alCons([]any{alSym("bcond"), "gt", ".Lr5a_inf_d1"}, __th_221)
	__th_223 := alCons([]any{alSym("b"), ".Lr5a_inf_lp"}, __th_222)
	__th_224 := alCons([]any{alSym("lbl"), ".Lr5a_inf_dn"}, __th_223)
	__th_225 := alCons([]any{alSym("sub-r"), 5, 5, 2}, __th_224)
	__th_226 := alCons([]any{alSym("ubfm"), 5, 5, 61, 60}, __th_225)
	__th_227 := alCons([]any{alSym("sub-r"), 5, 5, 10}, __th_226)
	__th_228 := alCons([]any{alSym("str-x"), 5, 4, 0}, __th_227)
	__th_229 := alCons([]any{alSym("sub-r"), 7, 7, 1}, __th_228)
	__th_230 := alCons([]any{alSym("str-x"), 7, 4, 8}, __th_229)
	__th_231 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_230)
	return alCons([]any{alSym("b"), ".Lr5a_inf_r"}, __th_231)
}

// Broadcast 32-bit signed constant `c` into NEON `vd.4s` using x14 (`movz`/`movk` + `dup.4s`).
// local
func xaR5aDupS4Full(vd any, c any, acc any) any {
	u := (c & 4294967295)
	lo := (u & 65535)
	hi := alShr(u, 16)
	a0 := func() any { if (hi == 0) { return alCons([]any{alSym("movz"), 14, lo, 0}, acc) }; return alCons([]any{alSym("movk"), 14, hi, 1}, alCons([]any{alSym("movz"), 14, lo, 0}, acc)) }()
	return alCons(xaR5aR2(1308888064, vd, 14), a0)
}

// Fancy 4:2:0 chroma upsample (8+2 bytes at [r0] & [r1] -> 16 u16 pixels in v_lo.8h & v_hi.8h; optional -128 if sub128).
// Clobbers v0, v1, v2, v3, v28, v29, v30, v31; uses hoisted v27 = 8 (8h), v26 = 128 (8h).
// local
func xaR5aFancyCh(r0 any, r1 any, vLo any, vHi any, sub128 any, acc any) any {
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("ldr-d"), 0, r0, 0}, __th_1)
		__th_3 := alCons([]any{alSym("ldr-d"), 1, r1, 0}, __th_2)
		__th_4 := alCons(xaR5aR2(789095424, 0, 0), __th_3)
		__th_5 := alCons(xaR5aR2(789095424, 1, 1), __th_4)
		__th_6 := alCons([]any{alSym("v-add"), alSym("h8"), 28, 0, 0}, __th_5)
		__th_7 := alCons([]any{alSym("v-add"), alSym("h8"), 28, 28, 0}, __th_6)
		__th_8 := alCons([]any{alSym("v-add"), alSym("h8"), 28, 28, 1}, __th_7)
		__th_9 := alCons([]any{alSym("add-i"), 14, r0, 1}, __th_8)
		__th_10 := alCons([]any{alSym("add-i"), 15, r1, 1}, __th_9)
		__th_11 := alCons([]any{alSym("ldr-d"), 0, 14, 0}, __th_10)
		__th_12 := alCons([]any{alSym("ldr-d"), 1, 15, 0}, __th_11)
		__th_13 := alCons(xaR5aR2(789095424, 0, 0), __th_12)
		__th_14 := alCons(xaR5aR2(789095424, 1, 1), __th_13)
		__th_15 := alCons([]any{alSym("v-add"), alSym("h8"), 29, 0, 0}, __th_14)
		__th_16 := alCons([]any{alSym("v-add"), alSym("h8"), 29, 29, 0}, __th_15)
		__th_17 := alCons([]any{alSym("v-add"), alSym("h8"), 29, 29, 1}, __th_16)
		__th_18 := alCons([]any{alSym("add-i"), 14, r0, 2}, __th_17)
		__th_19 := alCons([]any{alSym("add-i"), 15, r1, 2}, __th_18)
		__th_20 := alCons([]any{alSym("ldr-d"), 0, 14, 0}, __th_19)
		__th_21 := alCons([]any{alSym("ldr-d"), 1, 15, 0}, __th_20)
		__th_22 := alCons(xaR5aR2(789095424, 0, 0), __th_21)
		__th_23 := alCons(xaR5aR2(789095424, 1, 1), __th_22)
		__th_24 := alCons([]any{alSym("v-add"), alSym("h8"), 30, 0, 0}, __th_23)
		__th_25 := alCons([]any{alSym("v-add"), alSym("h8"), 30, 30, 0}, __th_24)
		__th_26 := alCons([]any{alSym("v-add"), alSym("h8"), 30, 30, 1}, __th_25)
		__th_27 := alCons([]any{alSym("v-add"), alSym("h8"), 31, 29, 29}, __th_26)
		__th_28 := alCons([]any{alSym("v-add"), alSym("h8"), 31, 31, 29}, __th_27)
		__th_29 := alCons([]any{alSym("v-add"), alSym("h8"), 31, 31, 27}, __th_28)
		__th_30 := alCons([]any{alSym("v-add"), alSym("h8"), 28, 31, 28}, __th_29)
		__th_31 := alCons(xaR5aR2(1864107008, 28, 28), __th_30)
		return alCons([]any{alSym("v-add"), alSym("h8"), 30, 31, 30}, __th_31)
	}()
	a1 := func() any {
		if alTruthy(sub128) {
			__th_1 := a0
			__th_2 := alCons([]any{alSym("movz"), 14, 1, 0}, __th_1)
			__th_3 := alCons(xaR5aR2(1308756992, 31, 14), __th_2)
			__th_4 := alCons([]any{alSym("v-sub"), alSym("h8"), 30, 30, 31}, __th_3)
			return alCons(xaR5aR2(1864107008, 30, 30), __th_4)
		} else {
			return alCons(xaR5aR2(1864107008, 30, 30), a0)
		}
	}()
	a2 := func() any {
		__th_1 := a1
		__th_2 := alCons(xaR5aR3(1312831488, vLo, 28, 30), __th_1)
		return alCons(xaR5aR3(1312847872, vHi, 28, 30), __th_2)
	}()
	if alTruthy(sub128) {
		__th_1 := a2
		__th_2 := alCons([]any{alSym("v-sub"), alSym("h8"), vLo, vLo, 26}, __th_1)
		return alCons([]any{alSym("v-sub"), alSym("h8"), vHi, vHi, 26}, __th_2)
	} else {
		return a2
	}
}

// Convert 8 pixels (vy.8h, vcb.8h signed, vcr.8h signed) -> R/G/B in v28/v29/v30 (8h) using exact 32b JPEG BT.601!
// Hoisted constants: v20=91881, v21=-22554, v22=-46802, v23=116130, v24=32768.
// local
func xaR5aJpegYcc8(vy any, vcb any, vcr any, acc any) any {
	half := func(a any, isHi any) any {
		wop := func() any { if alTruthy(isHi) { return 1326490624 }; return 252748800 }()
		uop := func() any { if alTruthy(isHi) { return 1863361536 }; return 789619712 }()
		nop := func() any { if alTruthy(isHi) { return 1314998272 }; return 241256448 }()
		__th_1 := a
		__th_2 := alCons(xaR5aR2(uop, 2, vy), __th_1)
		__th_3 := alCons(xaR5aR2(wop, 3, vcb), __th_2)
		__th_4 := alCons(xaR5aR2(wop, 31, vcr), __th_3)
		__th_5 := alCons([]any{alSym("v-mov"), 25, 24}, __th_4)
		__th_6 := alCons(xaR5aR3(1319146496, 25, 31, 20), __th_5)
		__th_7 := alCons(xaR5aR2(1328546816, 25, 25), __th_6)
		__th_8 := alCons([]any{alSym("v-add"), alSym("s4"), 25, 25, 2}, __th_7)
		__th_9 := alCons(xaR5aR2(nop, 28, 25), __th_8)
		__th_10 := alCons([]any{alSym("v-mov"), 25, 24}, __th_9)
		__th_11 := alCons(xaR5aR3(1319146496, 25, 3, 21), __th_10)
		__th_12 := alCons(xaR5aR3(1319146496, 25, 31, 22), __th_11)
		__th_13 := alCons(xaR5aR2(1328546816, 25, 25), __th_12)
		__th_14 := alCons([]any{alSym("v-add"), alSym("s4"), 25, 25, 2}, __th_13)
		__th_15 := alCons(xaR5aR2(nop, 29, 25), __th_14)
		__th_16 := alCons([]any{alSym("v-mov"), 25, 24}, __th_15)
		__th_17 := alCons(xaR5aR3(1319146496, 25, 3, 23), __th_16)
		__th_18 := alCons(xaR5aR2(1328546816, 25, 25), __th_17)
		__th_19 := alCons([]any{alSym("v-add"), alSym("s4"), 25, 25, 2}, __th_18)
		return alCons(xaR5aR2(nop, 30, 25), __th_19)
	}
	return half(half(acc, nil), true)
}

// Convert 8 pixels (vy.8h, vu.8h, vv.8h unsigned) -> R/G/B in v28/v29/v30 (8h) using exact 32b VP8 ITU-R BT.601!
// Hoisted constants: v20=19077, v21=26149, v22=6419, v23=13320, v24=33050, v25=-14234, v26=8708, v19=255(16b).
// local
func xaR5aVp8Yuv8(vy any, vu any, vv any, acc any) any {
	half := func(a any, isHi any) any {
		uop := func() any { if alTruthy(isHi) { return 1863361536 }; return 789619712 }()
		nop := func() any { if alTruthy(isHi) { return 1314998272 }; return 241256448 }()
		__th_1 := a
		__th_2 := alCons(xaR5aR2(uop, 2, vy), __th_1)
		__th_3 := alCons(xaR5aR3(1319148544, 2, 2, 20), __th_2)
		__th_4 := alCons(xaR5aR2(1329071104, 2, 2), __th_3)
		__th_5 := alCons(xaR5aR2(uop, 3, vu), __th_4)
		__th_6 := alCons(xaR5aR2(uop, 31, vv), __th_5)
		__th_7 := alCons(xaR5aR3(1319148544, 16, 31, 21), __th_6)
		__th_8 := alCons(xaR5aR2(1329071104, 16, 16), __th_7)
		__th_9 := alCons([]any{alSym("v-add"), alSym("s4"), 16, 16, 2}, __th_8)
		__th_10 := alCons([]any{alSym("v-add"), alSym("s4"), 16, 16, 25}, __th_9)
		__th_11 := alCons(xaR5aR2(1329202176, 16, 16), __th_10)
		__th_12 := alCons(xaR5aR2(nop, 28, 16), __th_11)
		__th_13 := alCons(xaR5aR3(1319148544, 16, 3, 22), __th_12)
		__th_14 := alCons(xaR5aR2(1329071104, 16, 16), __th_13)
		__th_15 := alCons(xaR5aR3(1319148544, 17, 31, 23), __th_14)
		__th_16 := alCons(xaR5aR2(1329071104, 17, 17), __th_15)
		__th_17 := alCons([]any{alSym("v-sub"), alSym("s4"), 16, 2, 16}, __th_16)
		__th_18 := alCons([]any{alSym("v-sub"), alSym("s4"), 16, 16, 17}, __th_17)
		__th_19 := alCons([]any{alSym("v-add"), alSym("s4"), 16, 16, 26}, __th_18)
		__th_20 := alCons(xaR5aR2(1329202176, 16, 16), __th_19)
		__th_21 := alCons(xaR5aR2(nop, 29, 16), __th_20)
		__th_22 := alCons(xaR5aR3(1319148544, 16, 3, 24), __th_21)
		__th_23 := alCons(xaR5aR2(1329071104, 16, 16), __th_22)
		__th_24 := alCons([]any{alSym("v-add"), alSym("s4"), 16, 16, 2}, __th_23)
		__th_25 := alCons([]any{alSym("v-add"), alSym("s4"), 16, 16, 18}, __th_24)
		__th_26 := alCons(xaR5aR2(1329202176, 16, 16), __th_25)
		return alCons(xaR5aR2(nop, 30, 16), __th_26)
	}
	return half(half(acc, nil), true)
}

// Emit AArch64 NEON `flt 10` color kernels: bpp=11/12 (JPEG 4:2:0 RGB24 st3.16b) & bpp=14/15 (VP8 fancy RGBA32 st4.16b)!
// bpp=12/14 accept a 32B pointer descriptor pp={u0p, u1p, v0p, v1p} for direct zero-copy planar I420 conversion!
// Entry: x1=dp, x2=yp, x3=c0p/pp, x4=rb, x5=bpp, x15=fbm>>12. Uses only x0..x17, v0..v7, v16..v31!
// local
func xaR5aColorOnto(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_color"}, __th_1)
	__th_3 := alCons([]any{alSym("cmp-i"), 4, 20}, __th_2)
	__th_4 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_col_z"}, __th_3)
	__th_5 := alCons([]any{alSym("sub-i"), 6, 4, 4}, __th_4)
	__th_6 := alCons([]any{alSym("ubfm"), 6, 6, 4, 63}, __th_5)
	__th_7 := alCons([]any{alSym("ubfm"), 6, 6, 60, 59}, __th_6)
	__th_8 := alCons([]any{alSym("cbz"), 6, ".Lr5a_col_z"}, __th_7)
	__th_9 := alCons([]any{alSym("ubfm"), 7, 15, 0, 3}, __th_8)
	__th_10 := alCons([]any{alSym("ubfm"), 8, 15, 4, 27}, __th_9)
	__th_11 := alCons([]any{alSym("cmp-i"), 5, 11}, __th_10)
	__th_12 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_c420"}, __th_11)
	__th_13 := alCons([]any{alSym("cmp-i"), 5, 12}, __th_12)
	__th_14 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_c4pl"}, __th_13)
	__th_15 := alCons([]any{alSym("cmp-i"), 5, 15}, __th_14)
	__th_16 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_vp8f"}, __th_15)
	__th_17 := alCons([]any{alSym("cmp-i"), 5, 14}, __th_16)
	__th_18 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_vfpl"}, __th_17)
	__th_19 := alCons([]any{alSym("b"), ".Lr5a_col_z"}, __th_18)
	__th_20 := alCons([]any{alSym("lbl"), ".Lr5a_c4pl"}, __th_19)
	__th_21 := alCons([]any{alSym("ldr-x"), 9, 3, 8}, __th_20)
	__th_22 := alCons([]any{alSym("ldr-x"), 10, 3, 16}, __th_21)
	__th_23 := alCons([]any{alSym("ldr-x"), 11, 3, 24}, __th_22)
	__th_24 := alCons([]any{alSym("ldr-x"), 3, 3, 0}, __th_23)
	__th_25 := alCons([]any{alSym("b"), ".Lr5a_c4pgo"}, __th_24)
	__th_26 := alCons([]any{alSym("lbl"), ".Lr5a_c420"}, __th_25)
	__th_27 := alCons([]any{alSym("mov-rr"), 9, 3}, __th_26)
	__th_28 := alCons([]any{alSym("cmp-i"), 7, 1}, __th_27)
	__th_29 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_c4m2"}, __th_28)
	__th_30 := alCons([]any{alSym("add-r"), 9, 3, 8}, __th_29)
	__th_31 := alCons([]any{alSym("b"), ".Lr5a_c4go"}, __th_30)
	__th_32 := alCons([]any{alSym("lbl"), ".Lr5a_c4m2"}, __th_31)
	__th_33 := alCons([]any{alSym("cmp-i"), 7, 2}, __th_32)
	__th_34 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_c4go"}, __th_33)
	__th_35 := alCons([]any{alSym("sub-r"), 9, 3, 8}, __th_34)
	__th_36 := alCons([]any{alSym("lbl"), ".Lr5a_c4go"}, __th_35)
	__th_37 := alCons([]any{alSym("add-r-lsl"), 10, 3, 8, 3}, __th_36)
	__th_38 := alCons([]any{alSym("add-r-lsl"), 11, 9, 8, 3}, __th_37)
	__th_39 := alCons([]any{alSym("lbl"), ".Lr5a_c4pgo"}, __th_38)
	__th_40 := alCons([]any{alSym("add-i"), 1, 1, 6}, __th_39)
	__th_41 := alCons([]any{alSym("add-i"), 2, 2, 2}, __th_40)
	__th_42 := alCons([]any{alSym("mov-rr"), 12, 6}, __th_41)
	__th_43 := xaR5aDupS4Full(20, 91881, __th_42)
	__th_44 := xaR5aDupS4Full(21, -22554, __th_43)
	__th_45 := xaR5aDupS4Full(22, -46802, __th_44)
	__th_46 := xaR5aDupS4Full(23, 116130, __th_45)
	__th_47 := xaR5aDupS4Full(24, 32768, __th_46)
	__th_48 := alCons([]any{alSym("movz"), 14, 128, 0}, __th_47)
	__th_49 := alCons(xaR5aR2(1308756992, 26, 14), __th_48)
	__th_50 := alCons([]any{alSym("movz"), 14, 8, 0}, __th_49)
	__th_51 := alCons(xaR5aR2(1308756992, 27, 14), __th_50)
	__th_52 := alCons([]any{alSym("lbl"), ".Lr5a_c4lp"}, __th_51)
	__th_53 := xaR5aFancyCh(3, 9, 4, 5, true, __th_52)
	__th_54 := xaR5aFancyCh(10, 11, 6, 7, true, __th_53)
	__th_55 := alCons(xaR5aR2(1019282432, 0, 2), __th_54)
	__th_56 := alCons(xaR5aR2(1862837248, 1, 0), __th_55)
	__th_57 := alCons(xaR5aR2(789095424, 0, 0), __th_56)
	__th_58 := xaR5aJpegYcc8(0, 4, 6, __th_57)
	__th_59 := alCons(xaR5aR2(773924864, 16, 28), __th_58)
	__th_60 := alCons(xaR5aR2(773924864, 17, 29), __th_59)
	__th_61 := alCons(xaR5aR2(773924864, 18, 30), __th_60)
	__th_62 := xaR5aJpegYcc8(1, 5, 7, __th_61)
	__th_63 := alCons(xaR5aR2(1847666688, 16, 28), __th_62)
	__th_64 := alCons(xaR5aR2(1847666688, 17, 29), __th_63)
	__th_65 := alCons(xaR5aR2(1847666688, 18, 30), __th_64)
	__th_66 := alCons([]any{alSym("raw-u32"), 1285505072}, __th_65)
	__th_67 := alCons([]any{alSym("add-i"), 3, 3, 8}, __th_66)
	__th_68 := alCons([]any{alSym("add-i"), 9, 9, 8}, __th_67)
	__th_69 := alCons([]any{alSym("add-i"), 10, 10, 8}, __th_68)
	__th_70 := alCons([]any{alSym("add-i"), 11, 11, 8}, __th_69)
	__th_71 := alCons([]any{alSym("sub-i"), 12, 12, 16}, __th_70)
	__th_72 := alCons([]any{alSym("cbnz"), 12, ".Lr5a_c4lp"}, __th_71)
	__th_73 := alCons([]any{alSym("mov-rr"), 0, 6}, __th_72)
	__th_74 := alCons([]any{alSym("b"), ".Lr5a_col_r"}, __th_73)
	__th_75 := alCons([]any{alSym("lbl"), ".Lr5a_vfpl"}, __th_74)
	__th_76 := alCons([]any{alSym("ldr-x"), 9, 3, 8}, __th_75)
	__th_77 := alCons([]any{alSym("ldr-x"), 10, 3, 16}, __th_76)
	__th_78 := alCons([]any{alSym("ldr-x"), 11, 3, 24}, __th_77)
	__th_79 := alCons([]any{alSym("ldr-x"), 3, 3, 0}, __th_78)
	__th_80 := alCons([]any{alSym("b"), ".Lr5a_vfpgo"}, __th_79)
	__th_81 := alCons([]any{alSym("lbl"), ".Lr5a_vp8f"}, __th_80)
	__th_82 := alCons([]any{alSym("mov-rr"), 9, 3}, __th_81)
	__th_83 := alCons([]any{alSym("cmp-i"), 7, 1}, __th_82)
	__th_84 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_vfm2"}, __th_83)
	__th_85 := alCons([]any{alSym("add-r"), 9, 3, 8}, __th_84)
	__th_86 := alCons([]any{alSym("b"), ".Lr5a_vfgo"}, __th_85)
	__th_87 := alCons([]any{alSym("lbl"), ".Lr5a_vfm2"}, __th_86)
	__th_88 := alCons([]any{alSym("cmp-i"), 7, 2}, __th_87)
	__th_89 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_vfgo"}, __th_88)
	__th_90 := alCons([]any{alSym("sub-r"), 9, 3, 8}, __th_89)
	__th_91 := alCons([]any{alSym("lbl"), ".Lr5a_vfgo"}, __th_90)
	__th_92 := alCons([]any{alSym("add-r-lsl"), 14, 8, 8, 2}, __th_91)
	__th_93 := alCons([]any{alSym("add-r"), 14, 14, 14}, __th_92)
	__th_94 := alCons([]any{alSym("add-r"), 10, 3, 14}, __th_93)
	__th_95 := alCons([]any{alSym("add-r"), 11, 9, 14}, __th_94)
	__th_96 := alCons([]any{alSym("lbl"), ".Lr5a_vfpgo"}, __th_95)
	__th_97 := alCons([]any{alSym("add-i"), 1, 1, 8}, __th_96)
	__th_98 := alCons([]any{alSym("add-i"), 2, 2, 2}, __th_97)
	__th_99 := alCons([]any{alSym("mov-rr"), 12, 6}, __th_98)
	__th_100 := xaR5aDupS4Full(20, 19077, __th_99)
	__th_101 := xaR5aDupS4Full(21, 26149, __th_100)
	__th_102 := xaR5aDupS4Full(22, 6419, __th_101)
	__th_103 := xaR5aDupS4Full(23, 13320, __th_102)
	__th_104 := xaR5aDupS4Full(24, 33050, __th_103)
	__th_105 := xaR5aDupS4Full(25, -14234, __th_104)
	__th_106 := xaR5aDupS4Full(26, 8708, __th_105)
	__th_107 := alCons([]any{alSym("movz"), 14, 8, 0}, __th_106)
	__th_108 := alCons(xaR5aR2(1308756992, 27, 14), __th_107)
	__th_109 := alCons([]any{alSym("raw-u32"), 1325918195}, __th_108)
	__th_110 := alCons([]any{alSym("lbl"), ".Lr5a_vflp"}, __th_109)
	__th_111 := alCons([]any{alSym("cmp-i"), 7, 3}, __th_110)
	__th_112 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_vfnr"}, __th_111)
	__th_113 := xaR5aFancyCh(3, 9, 4, 5, nil, __th_112)
	__th_114 := xaR5aFancyCh(10, 11, 6, 7, nil, __th_113)
	__th_115 := alCons([]any{alSym("b"), ".Lr5a_vfcv"}, __th_114)
	__th_116 := alCons([]any{alSym("lbl"), ".Lr5a_vfnr"}, __th_115)
	__th_117 := alCons([]any{alSym("add-i"), 14, 3, 1}, __th_116)
	__th_118 := alCons([]any{alSym("ldr-d"), 4, 14, 0}, __th_117)
	__th_119 := alCons([]any{alSym("add-i"), 15, 10, 1}, __th_118)
	__th_120 := alCons([]any{alSym("ldr-d"), 6, 15, 0}, __th_119)
	__th_121 := alCons([]any{alSym("raw-u32"), 1308899460}, __th_120)
	__th_122 := alCons([]any{alSym("raw-u32"), 1309030598}, __th_121)
	__th_123 := alCons(xaR5aR2(1862837248, 5, 4), __th_122)
	__th_124 := alCons(xaR5aR2(789095424, 4, 4), __th_123)
	__th_125 := alCons(xaR5aR2(1862837248, 7, 6), __th_124)
	__th_126 := alCons(xaR5aR2(789095424, 6, 6), __th_125)
	__th_127 := alCons([]any{alSym("lbl"), ".Lr5a_vfcv"}, __th_126)
	__th_128 := alCons(xaR5aR2(1019282432, 0, 2), __th_127)
	__th_129 := alCons(xaR5aR2(1862837248, 1, 0), __th_128)
	__th_130 := alCons(xaR5aR2(789095424, 0, 0), __th_129)
	__th_131 := xaR5aDupS4Full(18, -17685, __th_130)
	__th_132 := xaR5aVp8Yuv8(0, 4, 6, __th_131)
	__th_133 := alCons([]any{alSym("v-mov"), 0, 28}, __th_132)
	__th_134 := alCons([]any{alSym("v-mov"), 4, 29}, __th_133)
	__th_135 := alCons([]any{alSym("v-mov"), 6, 30}, __th_134)
	__th_136 := xaR5aVp8Yuv8(1, 5, 7, __th_135)
	__th_137 := alCons(xaR5aR2(773924864, 16, 0), __th_136)
	__th_138 := alCons(xaR5aR2(773924864, 17, 4), __th_137)
	__th_139 := alCons(xaR5aR2(773924864, 18, 6), __th_138)
	__th_140 := alCons(xaR5aR2(1847666688, 16, 28), __th_139)
	__th_141 := alCons(xaR5aR2(1847666688, 17, 29), __th_140)
	__th_142 := alCons(xaR5aR2(1847666688, 18, 30), __th_141)
	__th_143 := alCons([]any{alSym("raw-u32"), 1285488688}, __th_142)
	__th_144 := alCons([]any{alSym("add-i"), 3, 3, 8}, __th_143)
	__th_145 := alCons([]any{alSym("add-i"), 9, 9, 8}, __th_144)
	__th_146 := alCons([]any{alSym("add-i"), 10, 10, 8}, __th_145)
	__th_147 := alCons([]any{alSym("add-i"), 11, 11, 8}, __th_146)
	__th_148 := alCons([]any{alSym("sub-i"), 12, 12, 16}, __th_147)
	__th_149 := alCons([]any{alSym("cbnz"), 12, ".Lr5a_vflp"}, __th_148)
	__th_150 := alCons([]any{alSym("mov-rr"), 0, 6}, __th_149)
	return alCons([]any{alSym("b"), ".Lr5a_col_r"}, __th_150)
}

// Emit inline AArch64 MSB-aligned SWAR big-endian 32-bit JPEG refill into (x24=bb_msb, x25=bc) from x22=src (x23=safe_end).
// Uses x0, x1, x2, x6 scratch; reads send_ptr from [sp+536].
// local
func xaR5aJdecRefill(pfx any, acc any) any {
	lok := alCat(pfx, "_ok")
	lsl := alCat(pfx, "_sl")
	llp := alCat(pfx, "_lp")
	lff := alCat(pfx, "_ff")
	ldb := alCat(pfx, "_db")
	ldn := alCat(pfx, "_dn")
	__th_1 := acc
	__th_2 := alCons([]any{alSym("cmp-i"), 25, 29}, __th_1)
	__th_3 := alCons([]any{alSym("bcond"), "hs", lok}, __th_2)
	__th_4 := alCons([]any{alSym("cmp-r"), 22, 23}, __th_3)
	__th_5 := alCons([]any{alSym("bcond"), "hi", lsl}, __th_4)
	__th_6 := alCons([]any{alSym("ldr-w"), 0, 22, 0}, __th_5)
	__th_7 := alCons([]any{alSym("raw-u32"), 1522534400}, __th_6)
	__th_8 := alCons([]any{alSym("movz"), 6, 65535, 0}, __th_7)
	__th_9 := alCons([]any{alSym("movk"), 6, 65535, 1}, __th_8)
	__th_10 := alCons([]any{alSym("eor-r"), 6, 0, 6}, __th_9)
	__th_11 := alCons([]any{alSym("movz"), 1, 257, 0}, __th_10)
	__th_12 := alCons([]any{alSym("movk"), 1, 257, 1}, __th_11)
	__th_13 := alCons([]any{alSym("sub-r"), 6, 6, 1}, __th_12)
	__th_14 := alCons([]any{alSym("and-r"), 6, 6, 0}, __th_13)
	__th_15 := alCons([]any{alSym("movz"), 1, 32896, 0}, __th_14)
	__th_16 := alCons([]any{alSym("movk"), 1, 32896, 1}, __th_15)
	__th_17 := alCons([]any{alSym("and-r"), 6, 6, 1}, __th_16)
	__th_18 := alCons([]any{alSym("cbnz"), 6, lsl}, __th_17)
	__th_19 := alCons([]any{alSym("movz"), 1, 32, 0}, __th_18)
	__th_20 := alCons([]any{alSym("sub-r"), 1, 1, 25}, __th_19)
	__th_21 := alCons([]any{alSym("lslv"), 0, 0, 1}, __th_20)
	__th_22 := alCons([]any{alSym("orr-r"), 24, 24, 0}, __th_21)
	__th_23 := alCons([]any{alSym("add-i"), 25, 25, 32}, __th_22)
	__th_24 := alCons([]any{alSym("add-i"), 22, 22, 4}, __th_23)
	__th_25 := alCons([]any{alSym("b"), lok}, __th_24)
	__th_26 := alCons([]any{alSym("lbl"), lsl}, __th_25)
	__th_27 := alCons([]any{alSym("ldr-x"), 2, 31, 536}, __th_26)
	__th_28 := alCons([]any{alSym("lbl"), llp}, __th_27)
	__th_29 := alCons([]any{alSym("cmp-i"), 25, 52}, __th_28)
	__th_30 := alCons([]any{alSym("bcond"), "hi", ldn}, __th_29)
	__th_31 := alCons([]any{alSym("cmp-r"), 22, 2}, __th_30)
	__th_32 := alCons([]any{alSym("bcond"), "hs", ldn}, __th_31)
	__th_33 := alCons([]any{alSym("ldr-b"), 0, 22, 0}, __th_32)
	__th_34 := alCons([]any{alSym("add-i"), 22, 22, 1}, __th_33)
	__th_35 := alCons([]any{alSym("cmp-i"), 0, 255}, __th_34)
	__th_36 := alCons([]any{alSym("bcond"), "ne", lff}, __th_35)
	__th_37 := alCons([]any{alSym("cmp-r"), 22, 2}, __th_36)
	__th_38 := alCons([]any{alSym("bcond"), "hs", ldb}, __th_37)
	__th_39 := alCons([]any{alSym("ldr-b"), 6, 22, 0}, __th_38)
	__th_40 := alCons([]any{alSym("cbnz"), 6, ldb}, __th_39)
	__th_41 := alCons([]any{alSym("add-i"), 22, 22, 1}, __th_40)
	__th_42 := alCons([]any{alSym("lbl"), lff}, __th_41)
	__th_43 := alCons([]any{alSym("movz"), 1, 56, 0}, __th_42)
	__th_44 := alCons([]any{alSym("sub-r"), 1, 1, 25}, __th_43)
	__th_45 := alCons([]any{alSym("lslv"), 0, 0, 1}, __th_44)
	__th_46 := alCons([]any{alSym("orr-r"), 24, 24, 0}, __th_45)
	__th_47 := alCons([]any{alSym("add-i"), 25, 25, 8}, __th_46)
	__th_48 := alCons([]any{alSym("b"), llp}, __th_47)
	__th_49 := alCons([]any{alSym("lbl"), ldb}, __th_48)
	__th_50 := alCons([]any{alSym("sub-i"), 22, 22, 1}, __th_49)
	__th_51 := alCons([]any{alSym("lbl"), ldn}, __th_50)
	return alCons([]any{alSym("lbl"), lok}, __th_51)
}

// Emit inline 1..16-bit canonical JPEG Huffman slow decode from MSB-aligned x24 (tbl-off=0 for DC, 512 for AC).
// local
func xaR5aJdecSlow(tblOff any, pfx any, lgot any, acc any) any {
	llp := alCat(pfx, "_lp")
	lnx := alCat(pfx, "_nx")
	__th_1 := xaR5aJdecRefill(alCat(pfx, "_r"), acc)
	__th_2 := alCons([]any{alSym("ldr-x"), 11, 31, 664}, __th_1)
	__th_3 := alCons([]any{alSym("add-i"), 11, 11, tblOff}, __th_2)
	__th_4 := alCons([]any{alSym("movz"), 6, 1, 0}, __th_3)
	__th_5 := alCons([]any{alSym("lbl"), llp}, __th_4)
	__th_6 := alCons([]any{alSym("cmp-i"), 6, 16}, __th_5)
	__th_7 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_jd_rb"}, __th_6)
	__th_8 := alCons([]any{alSym("cmp-r"), 6, 25}, __th_7)
	__th_9 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_jd_rb"}, __th_8)
	__th_10 := alCons([]any{alSym("sub-i"), 2, 6, 1}, __th_9)
	__th_11 := alCons([]any{alSym("add-r-lsl"), 2, 11, 2, 2}, __th_10)
	__th_12 := alCons([]any{alSym("ldr-w"), 9, 2, 0}, __th_11)
	__th_13 := alCons([]any{alSym("sbfm"), 9, 9, 0, 31}, __th_12)
	__th_14 := alCons([]any{alSym("movz"), 1, 64, 0}, __th_13)
	__th_15 := alCons([]any{alSym("sub-r"), 1, 1, 6}, __th_14)
	__th_16 := alCons([]any{alSym("lsrv"), 0, 24, 1}, __th_15)
	__th_17 := alCons([]any{alSym("cmp-r"), 0, 9}, __th_16)
	__th_18 := alCons([]any{alSym("bcond"), "ge", lnx}, __th_17)
	__th_19 := alCons([]any{alSym("lslv"), 24, 24, 6}, __th_18)
	__th_20 := alCons([]any{alSym("sub-r"), 25, 25, 6}, __th_19)
	__th_21 := alCons([]any{alSym("ldr-w"), 9, 2, 64}, __th_20)
	__th_22 := alCons([]any{alSym("sbfm"), 9, 9, 0, 31}, __th_21)
	__th_23 := alCons([]any{alSym("add-r"), 0, 0, 9}, __th_22)
	__th_24 := alCons([]any{alSym("cmp-i"), 0, 0}, __th_23)
	__th_25 := alCons([]any{alSym("bcond"), "lt", ".Lr5a_jd_rb"}, __th_24)
	__th_26 := alCons([]any{alSym("cmp-i"), 0, 255}, __th_25)
	__th_27 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_jd_rb"}, __th_26)
	__th_28 := alCons([]any{alSym("add-r"), 0, 11, 0}, __th_27)
	__th_29 := alCons([]any{alSym("ldr-b"), 0, 0, 128}, __th_28)
	__th_30 := alCons([]any{alSym("b"), lgot}, __th_29)
	__th_31 := alCons([]any{alSym("lbl"), lnx}, __th_30)
	__th_32 := alCons([]any{alSym("add-i"), 6, 6, 1}, __th_31)
	return alCons([]any{alSym("b"), llp}, __th_32)
}

// Emit AArch64 Baseline JPEG DC + AC Huffman decode into s32[64] at [sp+256..511] (sets x17=has_ac, [sp+672]=dc0).
// local
func xaR5aJdecHuff(acc any) any {
	z0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("v-movi0"), 0}, __th_1)
		__th_3 := alCons([]any{alSym("add-i"), 6, 31, 256}, __th_2)
		__th_4 := alCons([]any{alSym("movz"), 7, 16, 0}, __th_3)
		__th_5 := alCons([]any{alSym("lbl"), ".Lr5a_jd_zlp"}, __th_4)
		__th_6 := alCons(xaR5aR2(1015088128, 0, 6), __th_5)
		__th_7 := alCons([]any{alSym("sub-i"), 7, 7, 1}, __th_6)
		__th_8 := alCons([]any{alSym("cbnz"), 7, ".Lr5a_jd_zlp"}, __th_7)
		return alCons([]any{alSym("movz"), 17, 0, 0}, __th_8)
	}()
	a1 := xaR5aJdecRefill(".Lr5a_jdr", z0)
	a2 := func() any {
		__th_1 := a1
		__th_2 := alCons([]any{alSym("cmp-i"), 25, 10}, __th_1)
		__th_3 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_jdc_sl"}, __th_2)
		__th_4 := alCons([]any{alSym("ubfm"), 0, 24, 54, 63}, __th_3)
		__th_5 := alCons([]any{alSym("ldr-x"), 11, 31, 656}, __th_4)
		__th_6 := alCons([]any{alSym("ldr-rw"), 0, 11, 0, 1}, __th_5)
		__th_7 := alCons([]any{alSym("cbz"), 0, ".Lr5a_jdc_sl"}, __th_6)
		__th_8 := alCons([]any{alSym("ubfm"), 1, 0, 0, 4}, __th_7)
		__th_9 := alCons([]any{alSym("cmp-r"), 1, 25}, __th_8)
		__th_10 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_jd_rb"}, __th_9)
		__th_11 := alCons([]any{alSym("lslv"), 24, 24, 1}, __th_10)
		__th_12 := alCons([]any{alSym("sub-r"), 25, 25, 1}, __th_11)
		__th_13 := alCons([]any{alSym("ubfm"), 6, 0, 5, 5}, __th_12)
		__th_14 := alCons([]any{alSym("cbz"), 6, ".Lr5a_jdc_unf"}, __th_13)
		__th_15 := alCons([]any{alSym("ubfm"), 0, 0, 10, 31}, __th_14)
		__th_16 := alCons([]any{alSym("sub-i"), 0, 0, 2048}, __th_15)
		__th_17 := alCons([]any{alSym("b"), ".Lr5a_jdc_hv"}, __th_16)
		return alCons([]any{alSym("lbl"), ".Lr5a_jdc_sl"}, __th_17)
	}()
	a2s := xaR5aJdecSlow(0, ".Lr5a_jdcs", ".Lr5a_jdc_sym", a2)
	a2u := func() any {
		__th_1 := a2s
		__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_jdc_unf"}, __th_1)
		__th_3 := alCons([]any{alSym("ubfm"), 0, 0, 6, 31}, __th_2)
		__th_4 := alCons([]any{alSym("lbl"), ".Lr5a_jdc_sym"}, __th_3)
		__th_5 := alCons([]any{alSym("cmp-i"), 0, 11}, __th_4)
		__th_6 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_jd_rb"}, __th_5)
		__th_7 := alCons([]any{alSym("cbz"), 0, ".Lr5a_jdc_hv"}, __th_6)
		return alCons([]any{alSym("mov-rr"), 9, 0}, __th_7)
	}()
	a3 := xaR5aJdecRefill(".Lr5a_jd2", a2u)
	a4 := func() any {
		__th_1 := a3
		__th_2 := alCons([]any{alSym("cmp-r"), 9, 25}, __th_1)
		__th_3 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_jd_rb"}, __th_2)
		__th_4 := alCons([]any{alSym("movz"), 1, 64, 0}, __th_3)
		__th_5 := alCons([]any{alSym("sub-r"), 1, 1, 9}, __th_4)
		__th_6 := alCons([]any{alSym("lsrv"), 0, 24, 1}, __th_5)
		__th_7 := alCons([]any{alSym("cmp-i"), 24, 0}, __th_6)
		__th_8 := alCons([]any{alSym("bcond"), "lt", ".Lr5a_jdc_p"}, __th_7)
		__th_9 := alCons(xaR5aR3(2854223872, 2, 31, 24), __th_8)
		__th_10 := alCons([]any{alSym("lsrv"), 2, 2, 1}, __th_9)
		__th_11 := alCons([]any{alSym("sub-r"), 0, 31, 2}, __th_10)
		__th_12 := alCons([]any{alSym("lbl"), ".Lr5a_jdc_p"}, __th_11)
		__th_13 := alCons([]any{alSym("lslv"), 24, 24, 9}, __th_12)
		__th_14 := alCons([]any{alSym("sub-r"), 25, 25, 9}, __th_13)
		__th_15 := alCons([]any{alSym("lbl"), ".Lr5a_jdc_hv"}, __th_14)
		__th_16 := alCons([]any{alSym("ldr-x"), 7, 31, 624}, __th_15)
		__th_17 := alCons([]any{alSym("add-i"), 11, 31, 592}, __th_16)
		__th_18 := alCons([]any{alSym("add-r-lsl"), 11, 11, 7, 3}, __th_17)
		__th_19 := alCons([]any{alSym("ldr-x"), 2, 11, 0}, __th_18)
		__th_20 := alCons([]any{alSym("add-r"), 0, 0, 2}, __th_19)
		__th_21 := alCons([]any{alSym("str-x"), 0, 11, 0}, __th_20)
		__th_22 := alCons([]any{alSym("ldr-x"), 15, 31, 648}, __th_21)
		__th_23 := alCons([]any{alSym("ldr-h"), 2, 15, 2}, __th_22)
		__th_24 := alCons([]any{alSym("sbfm"), 2, 2, 0, 15}, __th_23)
		__th_25 := alCons([]any{alSym("mul"), 0, 0, 2}, __th_24)
		__th_26 := alCons([]any{alSym("add-i"), 11, 0, 1024}, __th_25)
		__th_27 := alCons([]any{alSym("cmp-i"), 11, 2047}, __th_26)
		__th_28 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_jd_rb"}, __th_27)
		__th_29 := alCons([]any{alSym("str-x"), 0, 31, 672}, __th_28)
		__th_30 := alCons([]any{alSym("str-w"), 0, 31, 256}, __th_29)
		__th_31 := alCons([]any{alSym("movz"), 16, 1, 0}, __th_30)
		__th_32 := alCons([]any{alSym("ldr-x"), 10, 31, 656}, __th_31)
		__th_33 := alCons([]any{alSym("add-i12"), 10, 10, 1}, __th_32)
		__th_34 := alCons([]any{alSym("lbl"), ".Lr5a_jda_lp"}, __th_33)
		__th_35 := alCons([]any{alSym("cmp-i"), 16, 64}, __th_34)
		return alCons([]any{alSym("bcond"), "hs", ".Lr5a_jda_end"}, __th_35)
	}()
	a5 := xaR5aJdecRefill(".Lr5a_ja1", a4)
	a6 := func() any {
		__th_1 := a5
		__th_2 := alCons([]any{alSym("cmp-i"), 25, 10}, __th_1)
		__th_3 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_jda_sl"}, __th_2)
		__th_4 := alCons([]any{alSym("ubfm"), 0, 24, 54, 63}, __th_3)
		__th_5 := alCons([]any{alSym("ldr-rw"), 0, 10, 0, 1}, __th_4)
		__th_6 := alCons([]any{alSym("cbz"), 0, ".Lr5a_jda_sl"}, __th_5)
		__th_7 := alCons([]any{alSym("ubfm"), 1, 0, 0, 4}, __th_6)
		__th_8 := alCons([]any{alSym("cmp-r"), 1, 25}, __th_7)
		__th_9 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_jd_rb"}, __th_8)
		__th_10 := alCons([]any{alSym("lslv"), 24, 24, 1}, __th_9)
		__th_11 := alCons([]any{alSym("sub-r"), 25, 25, 1}, __th_10)
		__th_12 := alCons([]any{alSym("ubfm"), 6, 0, 5, 5}, __th_11)
		__th_13 := alCons([]any{alSym("cbz"), 6, ".Lr5a_jda_unf"}, __th_12)
		__th_14 := alCons([]any{alSym("ubfm"), 6, 0, 6, 9}, __th_13)
		__th_15 := alCons([]any{alSym("add-r"), 16, 16, 6}, __th_14)
		__th_16 := alCons([]any{alSym("cmp-i"), 16, 64}, __th_15)
		__th_17 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_jd_rb"}, __th_16)
		__th_18 := alCons([]any{alSym("ubfm"), 0, 0, 10, 31}, __th_17)
		__th_19 := alCons([]any{alSym("sub-i"), 0, 0, 2048}, __th_18)
		__th_20 := alCons([]any{alSym("b"), ".Lr5a_jda_st"}, __th_19)
		return alCons([]any{alSym("lbl"), ".Lr5a_jda_sl"}, __th_20)
	}()
	a6s := xaR5aJdecSlow(512, ".Lr5a_jacs", ".Lr5a_jda_sym", a6)
	a6u := func() any {
		__th_1 := a6s
		__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_jda_unf"}, __th_1)
		__th_3 := alCons([]any{alSym("ubfm"), 0, 0, 6, 31}, __th_2)
		__th_4 := alCons([]any{alSym("lbl"), ".Lr5a_jda_sym"}, __th_3)
		__th_5 := alCons([]any{alSym("cbz"), 0, ".Lr5a_jda_end"}, __th_4)
		__th_6 := alCons([]any{alSym("cmp-i"), 0, 240}, __th_5)
		__th_7 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_jda_rs"}, __th_6)
		__th_8 := alCons([]any{alSym("add-i"), 16, 16, 16}, __th_7)
		__th_9 := alCons([]any{alSym("cmp-i"), 16, 64}, __th_8)
		__th_10 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_jd_rb"}, __th_9)
		__th_11 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_jda_end"}, __th_10)
		__th_12 := alCons([]any{alSym("b"), ".Lr5a_jda_lp"}, __th_11)
		__th_13 := alCons([]any{alSym("lbl"), ".Lr5a_jda_rs"}, __th_12)
		__th_14 := alCons([]any{alSym("ubfm"), 9, 0, 0, 3}, __th_13)
		__th_15 := alCons([]any{alSym("cbz"), 9, ".Lr5a_jd_rb"}, __th_14)
		__th_16 := alCons([]any{alSym("cmp-i"), 9, 11}, __th_15)
		__th_17 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_jd_rb"}, __th_16)
		__th_18 := alCons([]any{alSym("ubfm"), 6, 0, 4, 7}, __th_17)
		__th_19 := alCons([]any{alSym("add-r"), 16, 16, 6}, __th_18)
		__th_20 := alCons([]any{alSym("cmp-i"), 16, 64}, __th_19)
		return alCons([]any{alSym("bcond"), "hs", ".Lr5a_jd_rb"}, __th_20)
	}()
	a7 := xaR5aJdecRefill(".Lr5a_ja2", a6u)
	__th_1 := a7
	__th_2 := alCons([]any{alSym("cmp-r"), 9, 25}, __th_1)
	__th_3 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_jd_rb"}, __th_2)
	__th_4 := alCons([]any{alSym("movz"), 1, 64, 0}, __th_3)
	__th_5 := alCons([]any{alSym("sub-r"), 1, 1, 9}, __th_4)
	__th_6 := alCons([]any{alSym("lsrv"), 0, 24, 1}, __th_5)
	__th_7 := alCons([]any{alSym("cmp-i"), 24, 0}, __th_6)
	__th_8 := alCons([]any{alSym("bcond"), "lt", ".Lr5a_jda_p"}, __th_7)
	__th_9 := alCons(xaR5aR3(2854223872, 2, 31, 24), __th_8)
	__th_10 := alCons([]any{alSym("lsrv"), 2, 2, 1}, __th_9)
	__th_11 := alCons([]any{alSym("sub-r"), 0, 31, 2}, __th_10)
	__th_12 := alCons([]any{alSym("lbl"), ".Lr5a_jda_p"}, __th_11)
	__th_13 := alCons([]any{alSym("lslv"), 24, 24, 9}, __th_12)
	__th_14 := alCons([]any{alSym("sub-r"), 25, 25, 9}, __th_13)
	__th_15 := alCons([]any{alSym("lbl"), ".Lr5a_jda_st"}, __th_14)
	__th_16 := alCons([]any{alSym("ldr-rw"), 2, 15, 16, 1}, __th_15)
	__th_17 := alCons([]any{alSym("ubfm"), 6, 2, 0, 15}, __th_16)
	__th_18 := alCons([]any{alSym("sbfm"), 2, 2, 16, 31}, __th_17)
	__th_19 := alCons([]any{alSym("mul"), 0, 0, 2}, __th_18)
	__th_20 := alCons([]any{alSym("add-i"), 11, 0, 1024}, __th_19)
	__th_21 := alCons([]any{alSym("cmp-i"), 11, 2047}, __th_20)
	__th_22 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_jd_rb"}, __th_21)
	__th_23 := alCons([]any{alSym("add-i"), 11, 31, 256}, __th_22)
	__th_24 := alCons([]any{alSym("add-r-lsl"), 11, 11, 6, 1}, __th_23)
	__th_25 := alCons([]any{alSym("str-w"), 0, 11, 0}, __th_24)
	__th_26 := alCons([]any{alSym("movz"), 17, 1, 0}, __th_25)
	__th_27 := alCons([]any{alSym("add-i"), 16, 16, 1}, __th_26)
	__th_28 := alCons([]any{alSym("b"), ".Lr5a_jda_lp"}, __th_27)
	return alCons([]any{alSym("lbl"), ".Lr5a_jda_end"}, __th_28)
}

// Emit AArch64 NEON `flt 15 bpp=2` (Baseline 4:2:0 JPEG MCU-row decoder: fused Huffman + DC-only + NEON 8x8 IDCT!).
// Entry: x1=dp, x2=rp, x3=pp(tab 19456B), x4=st_off, x15=fbm>>12 (bits 4..27=pw, bits 28..51=nmcu).
// local
func xaR5aJdecRowOnto(acc any) any {
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_jdec_row"}, __th_1)
		__th_3 := alCons([]any{alSym("sub-i"), 31, 31, 768}, __th_2)
		__th_4 := alCons([]any{alSym("str-x"), 19, 31, 680}, __th_3)
		__th_5 := alCons([]any{alSym("str-x"), 20, 31, 688}, __th_4)
		__th_6 := alCons([]any{alSym("str-x"), 21, 31, 696}, __th_5)
		__th_7 := alCons([]any{alSym("str-x"), 22, 31, 704}, __th_6)
		__th_8 := alCons([]any{alSym("str-x"), 23, 31, 712}, __th_7)
		__th_9 := alCons([]any{alSym("str-x"), 24, 31, 720}, __th_8)
		__th_10 := alCons([]any{alSym("str-x"), 25, 31, 728}, __th_9)
		__th_11 := alCons([]any{alSym("str-x"), 26, 31, 736}, __th_10)
		__th_12 := alCons([]any{alSym("mov-rr"), 19, 1}, __th_11)
		__th_13 := alCons([]any{alSym("mov-rr"), 20, 2}, __th_12)
		__th_14 := alCons([]any{alSym("mov-rr"), 21, 3}, __th_13)
		__th_15 := alCons([]any{alSym("ubfm"), 0, 15, 4, 27}, __th_14)
		__th_16 := alCons([]any{alSym("str-x"), 0, 31, 512}, __th_15)
		__th_17 := alCons([]any{alSym("ubfm"), 0, 15, 28, 51}, __th_16)
		__th_18 := alCons([]any{alSym("str-x"), 0, 31, 520}, __th_17)
		__th_19 := alCons([]any{alSym("add-r"), 8, 19, 4}, __th_18)
		__th_20 := alCons([]any{alSym("str-x"), 8, 31, 528}, __th_19)
		__th_21 := alCons([]any{alSym("ldr-x"), 22, 8, 0}, __th_20)
		__th_22 := alCons([]any{alSym("add-r"), 22, 20, 22}, __th_21)
		__th_23 := alCons([]any{alSym("ldr-x"), 24, 8, 8}, __th_22)
		__th_24 := alCons([]any{alSym("ldr-x"), 25, 8, 16}, __th_23)
		__th_25 := alCons([]any{alSym("cbnz"), 25, ".Lr5a_jdi_sh"}, __th_24)
		__th_26 := alCons([]any{alSym("movz"), 24, 0, 0}, __th_25)
		__th_27 := alCons([]any{alSym("b"), ".Lr5a_jdi_dn"}, __th_26)
		__th_28 := alCons([]any{alSym("lbl"), ".Lr5a_jdi_sh"}, __th_27)
		__th_29 := alCons([]any{alSym("movz"), 1, 64, 0}, __th_28)
		__th_30 := alCons([]any{alSym("sub-r"), 1, 1, 25}, __th_29)
		__th_31 := alCons([]any{alSym("lslv"), 24, 24, 1}, __th_30)
		__th_32 := alCons([]any{alSym("lbl"), ".Lr5a_jdi_dn"}, __th_31)
		__th_33 := alCons([]any{alSym("ldr-x"), 0, 8, 24}, __th_32)
		__th_34 := alCons([]any{alSym("str-x"), 0, 31, 592}, __th_33)
		__th_35 := alCons([]any{alSym("ldr-x"), 0, 8, 32}, __th_34)
		__th_36 := alCons([]any{alSym("str-x"), 0, 31, 600}, __th_35)
		__th_37 := alCons([]any{alSym("ldr-x"), 0, 8, 40}, __th_36)
		__th_38 := alCons([]any{alSym("str-x"), 0, 31, 608}, __th_37)
		__th_39 := alCons([]any{alSym("ldr-x"), 0, 8, 56}, __th_38)
		__th_40 := alCons([]any{alSym("add-r"), 0, 20, 0}, __th_39)
		__th_41 := alCons([]any{alSym("str-x"), 0, 31, 536}, __th_40)
		__th_42 := alCons([]any{alSym("sub-i"), 23, 0, 4}, __th_41)
		__th_43 := alCons([]any{alSym("movz"), 26, 0, 0}, __th_42)
		__th_44 := alCons([]any{alSym("lbl"), ".Lr5a_jdm_lp"}, __th_43)
		__th_45 := alCons([]any{alSym("ldr-x"), 1, 31, 520}, __th_44)
		__th_46 := alCons([]any{alSym("cmp-r"), 26, 1}, __th_45)
		__th_47 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_jd_ok"}, __th_46)
		__th_48 := alCons([]any{alSym("str-x"), 22, 31, 544}, __th_47)
		__th_49 := alCons([]any{alSym("str-x"), 24, 31, 552}, __th_48)
		__th_50 := alCons([]any{alSym("str-x"), 25, 31, 560}, __th_49)
		__th_51 := alCons([]any{alSym("ldr-x"), 0, 31, 592}, __th_50)
		__th_52 := alCons([]any{alSym("str-x"), 0, 31, 568}, __th_51)
		__th_53 := alCons([]any{alSym("ldr-x"), 0, 31, 600}, __th_52)
		__th_54 := alCons([]any{alSym("str-x"), 0, 31, 576}, __th_53)
		__th_55 := alCons([]any{alSym("ldr-x"), 0, 31, 608}, __th_54)
		__th_56 := alCons([]any{alSym("str-x"), 0, 31, 584}, __th_55)
		__th_57 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_56)
		__th_58 := alCons([]any{alSym("str-x"), 0, 31, 616}, __th_57)
		__th_59 := alCons([]any{alSym("lbl"), ".Lr5a_jdb_lp"}, __th_58)
		__th_60 := alCons([]any{alSym("ldr-x"), 1, 31, 512}, __th_59)
		__th_61 := alCons([]any{alSym("ldr-x"), 7, 31, 616}, __th_60)
		__th_62 := alCons([]any{alSym("cmp-i"), 7, 4}, __th_61)
		__th_63 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_jdb_c"}, __th_62)
		__th_64 := alCons([]any{alSym("add-r-lsl"), 6, 19, 26, 4}, __th_63)
		__th_65 := alCons([]any{alSym("ubfm"), 2, 7, 0, 0}, __th_64)
		__th_66 := alCons([]any{alSym("add-r-lsl"), 6, 6, 2, 3}, __th_65)
		__th_67 := alCons([]any{alSym("cmp-i"), 7, 2}, __th_66)
		__th_68 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_jdb_y0"}, __th_67)
		__th_69 := alCons([]any{alSym("add-r-lsl"), 6, 6, 1, 3}, __th_68)
		__th_70 := alCons([]any{alSym("lbl"), ".Lr5a_jdb_y0"}, __th_69)
		__th_71 := alCons([]any{alSym("str-x"), 6, 31, 632}, __th_70)
		__th_72 := alCons([]any{alSym("str-x"), 1, 31, 640}, __th_71)
		__th_73 := alCons([]any{alSym("movz"), 2, 0, 0}, __th_72)
		__th_74 := alCons([]any{alSym("str-x"), 2, 31, 624}, __th_73)
		__th_75 := alCons([]any{alSym("add-i12"), 2, 21, 4}, __th_74)
		__th_76 := alCons([]any{alSym("str-x"), 2, 31, 648}, __th_75)
		__th_77 := alCons([]any{alSym("str-x"), 21, 31, 656}, __th_76)
		__th_78 := alCons([]any{alSym("add-i12"), 2, 21, 4}, __th_77)
		__th_79 := alCons([]any{alSym("add-i"), 2, 2, 512}, __th_78)
		__th_80 := alCons([]any{alSym("str-x"), 2, 31, 664}, __th_79)
		__th_81 := alCons([]any{alSym("b"), ".Lr5a_jdb_go"}, __th_80)
		__th_82 := alCons([]any{alSym("lbl"), ".Lr5a_jdb_c"}, __th_81)
		__th_83 := alCons([]any{alSym("add-r-lsl"), 6, 19, 26, 3}, __th_82)
		__th_84 := alCons([]any{alSym("add-r-lsl"), 6, 6, 1, 4}, __th_83)
		__th_85 := alCons([]any{alSym("cmp-i"), 7, 4}, __th_84)
		__th_86 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_jdb_cb"}, __th_85)
		__th_87 := alCons([]any{alSym("add-r-lsl"), 6, 6, 1, 2}, __th_86)
		__th_88 := alCons([]any{alSym("lbl"), ".Lr5a_jdb_cb"}, __th_87)
		__th_89 := alCons([]any{alSym("ubfm"), 1, 1, 1, 63}, __th_88)
		__th_90 := alCons([]any{alSym("str-x"), 6, 31, 632}, __th_89)
		__th_91 := alCons([]any{alSym("str-x"), 1, 31, 640}, __th_90)
		__th_92 := alCons([]any{alSym("sub-i"), 7, 7, 3}, __th_91)
		__th_93 := alCons([]any{alSym("str-x"), 7, 31, 624}, __th_92)
		__th_94 := alCons([]any{alSym("add-i12"), 2, 21, 4}, __th_93)
		__th_95 := alCons([]any{alSym("add-i"), 2, 2, 256}, __th_94)
		__th_96 := alCons([]any{alSym("str-x"), 2, 31, 648}, __th_95)
		__th_97 := alCons([]any{alSym("add-i12"), 2, 21, 2}, __th_96)
		__th_98 := alCons([]any{alSym("str-x"), 2, 31, 656}, __th_97)
		__th_99 := alCons([]any{alSym("add-i12"), 2, 21, 4}, __th_98)
		__th_100 := alCons([]any{alSym("add-i"), 2, 2, 1536}, __th_99)
		__th_101 := alCons([]any{alSym("str-x"), 2, 31, 664}, __th_100)
		return alCons([]any{alSym("lbl"), ".Lr5a_jdb_go"}, __th_101)
	}()
	a1 := xaR5aJdecHuff(a0)
	a2 := func() any {
		__th_1 := a1
		__th_2 := alCons([]any{alSym("cbnz"), 17, ".Lr5a_jdi_fl"}, __th_1)
		__th_3 := alCons([]any{alSym("ldr-x"), 0, 31, 672}, __th_2)
		__th_4 := alCons([]any{alSym("add-i"), 0, 0, 4}, __th_3)
		__th_5 := alCons([]any{alSym("sbfm"), 0, 0, 3, 63}, __th_4)
		__th_6 := alCons([]any{alSym("add-i"), 0, 0, 128}, __th_5)
		__th_7 := alCons([]any{alSym("cmp-i"), 0, 0}, __th_6)
		__th_8 := alCons([]any{alSym("bcond"), "ge", ".Lr5a_jdc_lo"}, __th_7)
		__th_9 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_8)
		__th_10 := alCons([]any{alSym("lbl"), ".Lr5a_jdc_lo"}, __th_9)
		__th_11 := alCons([]any{alSym("cmp-i"), 0, 255}, __th_10)
		__th_12 := alCons([]any{alSym("bcond"), "le", ".Lr5a_jdc_hi"}, __th_11)
		__th_13 := alCons([]any{alSym("movz"), 0, 255, 0}, __th_12)
		__th_14 := alCons([]any{alSym("lbl"), ".Lr5a_jdc_hi"}, __th_13)
		__th_15 := alCons(xaR5aR2(1308691456, 0, 0), __th_14)
		__th_16 := alCons([]any{alSym("ldr-x"), 6, 31, 632}, __th_15)
		__th_17 := alCons([]any{alSym("ldr-x"), 1, 31, 640}, __th_16)
		__th_18 := alCons([]any{alSym("movz"), 7, 8, 0}, __th_17)
		__th_19 := alCons([]any{alSym("lbl"), ".Lr5a_jdc_st"}, __th_18)
		__th_20 := alCons([]any{alSym("str-d"), 0, 6, 0}, __th_19)
		__th_21 := alCons([]any{alSym("add-r"), 6, 6, 1}, __th_20)
		__th_22 := alCons([]any{alSym("sub-i"), 7, 7, 1}, __th_21)
		__th_23 := alCons([]any{alSym("cbnz"), 7, ".Lr5a_jdc_st"}, __th_22)
		__th_24 := alCons([]any{alSym("b"), ".Lr5a_jdb_nx"}, __th_23)
		return alCons([]any{alSym("lbl"), ".Lr5a_jdi_fl"}, __th_24)
	}()
	a3 := xaR5aIdctPassOnto(a2, ".Lr5a_jip1", 256, 0, 1024, 11)
	a4 := func() any {
		__th_1 := a3
		__th_2 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_1)
		__th_3 := alCons([]any{alSym("lbl"), ".Lr5a_jitr"}, __th_2)
		__th_4 := alCons([]any{alSym("ubfm"), 7, 6, 3, 5}, __th_3)
		__th_5 := alCons([]any{alSym("ubfm"), 8, 6, 0, 2}, __th_4)
		__th_6 := alCons([]any{alSym("add-i"), 10, 31, 0}, __th_5)
		__th_7 := alCons([]any{alSym("add-r-lsl"), 10, 10, 6, 2}, __th_6)
		__th_8 := alCons([]any{alSym("ldr-w"), 11, 10, 0}, __th_7)
		__th_9 := alCons([]any{alSym("add-r-lsl"), 12, 7, 8, 3}, __th_8)
		__th_10 := alCons([]any{alSym("add-i"), 10, 31, 256}, __th_9)
		__th_11 := alCons([]any{alSym("add-r-lsl"), 10, 10, 12, 2}, __th_10)
		__th_12 := alCons([]any{alSym("str-w"), 11, 10, 0}, __th_11)
		__th_13 := alCons([]any{alSym("add-i"), 6, 6, 1}, __th_12)
		__th_14 := alCons([]any{alSym("cmp-i"), 6, 64}, __th_13)
		return alCons([]any{alSym("bcond"), "lo", ".Lr5a_jitr"}, __th_14)
	}()
	a5 := xaR5aIdctPassOnto(a4, ".Lr5a_jip2", 256, 0, 131072, 18)
	__th_1 := a5
	__th_2 := alCons([]any{alSym("ldr-x"), 0, 31, 632}, __th_1)
	__th_3 := alCons([]any{alSym("ldr-x"), 1, 31, 640}, __th_2)
	__th_4 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_3)
	__th_5 := alCons([]any{alSym("lbl"), ".Lr5a_jist"}, __th_4)
	__th_6 := alCons([]any{alSym("movz"), 7, 0, 0}, __th_5)
	__th_7 := alCons([]any{alSym("lbl"), ".Lr5a_jisc"}, __th_6)
	__th_8 := alCons([]any{alSym("add-r-lsl"), 8, 6, 7, 3}, __th_7)
	__th_9 := alCons([]any{alSym("add-i"), 9, 31, 0}, __th_8)
	__th_10 := alCons([]any{alSym("add-r-lsl"), 9, 9, 8, 2}, __th_9)
	__th_11 := alCons([]any{alSym("ldr-w"), 10, 9, 0}, __th_10)
	__th_12 := alCons([]any{alSym("sbfm"), 10, 10, 0, 31}, __th_11)
	__th_13 := alCons([]any{alSym("add-i"), 10, 10, 128}, __th_12)
	__th_14 := alCons([]any{alSym("cmp-i"), 10, 0}, __th_13)
	__th_15 := alCons([]any{alSym("bcond"), "ge", ".Lr5a_jihi"}, __th_14)
	__th_16 := alCons([]any{alSym("movz"), 10, 0, 0}, __th_15)
	__th_17 := alCons([]any{alSym("lbl"), ".Lr5a_jihi"}, __th_16)
	__th_18 := alCons([]any{alSym("cmp-i"), 10, 255}, __th_17)
	__th_19 := alCons([]any{alSym("bcond"), "le", ".Lr5a_jiok"}, __th_18)
	__th_20 := alCons([]any{alSym("movz"), 10, 255, 0}, __th_19)
	__th_21 := alCons([]any{alSym("lbl"), ".Lr5a_jiok"}, __th_20)
	__th_22 := alCons([]any{alSym("str-rb"), 10, 0, 7, 0}, __th_21)
	__th_23 := alCons([]any{alSym("add-i"), 7, 7, 1}, __th_22)
	__th_24 := alCons([]any{alSym("cmp-i"), 7, 8}, __th_23)
	__th_25 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_jisc"}, __th_24)
	__th_26 := alCons([]any{alSym("add-r"), 0, 0, 1}, __th_25)
	__th_27 := alCons([]any{alSym("add-i"), 6, 6, 1}, __th_26)
	__th_28 := alCons([]any{alSym("cmp-i"), 6, 8}, __th_27)
	__th_29 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_jist"}, __th_28)
	__th_30 := alCons([]any{alSym("lbl"), ".Lr5a_jdb_nx"}, __th_29)
	__th_31 := alCons([]any{alSym("ldr-x"), 7, 31, 616}, __th_30)
	__th_32 := alCons([]any{alSym("add-i"), 7, 7, 1}, __th_31)
	__th_33 := alCons([]any{alSym("str-x"), 7, 31, 616}, __th_32)
	__th_34 := alCons([]any{alSym("cmp-i"), 7, 6}, __th_33)
	__th_35 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_jdb_lp"}, __th_34)
	__th_36 := alCons([]any{alSym("add-i"), 26, 26, 1}, __th_35)
	__th_37 := alCons([]any{alSym("b"), ".Lr5a_jdm_lp"}, __th_36)
	__th_38 := alCons([]any{alSym("lbl"), ".Lr5a_jd_rb"}, __th_37)
	__th_39 := alCons([]any{alSym("ldr-x"), 22, 31, 544}, __th_38)
	__th_40 := alCons([]any{alSym("ldr-x"), 24, 31, 552}, __th_39)
	__th_41 := alCons([]any{alSym("ldr-x"), 25, 31, 560}, __th_40)
	__th_42 := alCons([]any{alSym("ldr-x"), 0, 31, 568}, __th_41)
	__th_43 := alCons([]any{alSym("str-x"), 0, 31, 592}, __th_42)
	__th_44 := alCons([]any{alSym("ldr-x"), 0, 31, 576}, __th_43)
	__th_45 := alCons([]any{alSym("str-x"), 0, 31, 600}, __th_44)
	__th_46 := alCons([]any{alSym("ldr-x"), 0, 31, 584}, __th_45)
	__th_47 := alCons([]any{alSym("str-x"), 0, 31, 608}, __th_46)
	__th_48 := alCons([]any{alSym("movz"), 7, 1, 0}, __th_47)
	__th_49 := alCons([]any{alSym("b"), ".Lr5a_jd_fn"}, __th_48)
	__th_50 := alCons([]any{alSym("lbl"), ".Lr5a_jd_ok"}, __th_49)
	__th_51 := alCons([]any{alSym("movz"), 7, 0, 0}, __th_50)
	__th_52 := alCons([]any{alSym("lbl"), ".Lr5a_jd_fn"}, __th_51)
	__th_53 := alCons([]any{alSym("cbnz"), 25, ".Lr5a_jdo_sh"}, __th_52)
	__th_54 := alCons([]any{alSym("movz"), 24, 0, 0}, __th_53)
	__th_55 := alCons([]any{alSym("b"), ".Lr5a_jdo_dn"}, __th_54)
	__th_56 := alCons([]any{alSym("lbl"), ".Lr5a_jdo_sh"}, __th_55)
	__th_57 := alCons([]any{alSym("movz"), 1, 64, 0}, __th_56)
	__th_58 := alCons([]any{alSym("sub-r"), 1, 1, 25}, __th_57)
	__th_59 := alCons([]any{alSym("lsrv"), 24, 24, 1}, __th_58)
	__th_60 := alCons([]any{alSym("lbl"), ".Lr5a_jdo_dn"}, __th_59)
	__th_61 := alCons([]any{alSym("ldr-x"), 8, 31, 528}, __th_60)
	__th_62 := alCons([]any{alSym("sub-r"), 22, 22, 20}, __th_61)
	__th_63 := alCons([]any{alSym("str-x"), 22, 8, 0}, __th_62)
	__th_64 := alCons([]any{alSym("str-x"), 24, 8, 8}, __th_63)
	__th_65 := alCons([]any{alSym("str-x"), 25, 8, 16}, __th_64)
	__th_66 := alCons([]any{alSym("ldr-x"), 0, 31, 592}, __th_65)
	__th_67 := alCons([]any{alSym("str-x"), 0, 8, 24}, __th_66)
	__th_68 := alCons([]any{alSym("ldr-x"), 0, 31, 600}, __th_67)
	__th_69 := alCons([]any{alSym("str-x"), 0, 8, 32}, __th_68)
	__th_70 := alCons([]any{alSym("ldr-x"), 0, 31, 608}, __th_69)
	__th_71 := alCons([]any{alSym("str-x"), 0, 8, 40}, __th_70)
	__th_72 := alCons([]any{alSym("str-x"), 26, 8, 48}, __th_71)
	__th_73 := alCons([]any{alSym("str-x"), 7, 8, 56}, __th_72)
	__th_74 := alCons([]any{alSym("ldr-x"), 19, 31, 680}, __th_73)
	__th_75 := alCons([]any{alSym("ldr-x"), 20, 31, 688}, __th_74)
	__th_76 := alCons([]any{alSym("ldr-x"), 21, 31, 696}, __th_75)
	__th_77 := alCons([]any{alSym("ldr-x"), 22, 31, 704}, __th_76)
	__th_78 := alCons([]any{alSym("ldr-x"), 23, 31, 712}, __th_77)
	__th_79 := alCons([]any{alSym("ldr-x"), 24, 31, 720}, __th_78)
	__th_80 := alCons([]any{alSym("ldr-x"), 25, 31, 728}, __th_79)
	__th_81 := alCons([]any{alSym("ldr-x"), 26, 31, 736}, __th_80)
	__th_82 := alCons([]any{alSym("add-i"), 31, 31, 768}, __th_81)
	__th_83 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_82)
	return alCons([]any{alSym("b"), ".Lr5a_jd_r"}, __th_83)
}

// Emit AArch64 64-bit JPEG Huffman bit-packer `put64` (x0=bits, x1=nbits 1..27 -> x24=bb, x25=bc, x22=out_ptr).
// Uses SWAR 8-byte zero-0xFF fast path (`rev x0, x24` + 1x `str-x`), falling back to byte-stuffing on any 0xFF!
// local
func xaR5aJencPut64(pfx any, acc any) any {
	lfl := alCat(pfx, "_fl")
	lnf := alCat(pfx, "_nf")
	lsl := alCat(pfx, "_sl")
	llp := alCat(pfx, "_lp")
	lff := alCat(pfx, "_ff")
	__th_1 := acc
	__th_2 := alCons([]any{alSym("add-r"), 2, 25, 1}, __th_1)
	__th_3 := alCons([]any{alSym("cmp-i"), 2, 64}, __th_2)
	__th_4 := alCons([]any{alSym("bcond"), "hs", lfl}, __th_3)
	__th_5 := alCons([]any{alSym("lslv"), 24, 24, 1}, __th_4)
	__th_6 := alCons([]any{alSym("orr-r"), 24, 24, 0}, __th_5)
	__th_7 := alCons([]any{alSym("mov-rr"), 25, 2}, __th_6)
	__th_8 := alCons([]any{alSym("b"), lnf}, __th_7)
	__th_9 := alCons([]any{alSym("lbl"), lfl}, __th_8)
	__th_10 := alCons([]any{alSym("sub-i"), 2, 2, 64}, __th_9)
	__th_11 := alCons([]any{alSym("movz"), 6, 64, 0}, __th_10)
	__th_12 := alCons([]any{alSym("sub-r"), 6, 6, 25}, __th_11)
	__th_13 := alCons([]any{alSym("lslv"), 24, 24, 6}, __th_12)
	__th_14 := alCons([]any{alSym("lsrv"), 6, 0, 2}, __th_13)
	__th_15 := alCons([]any{alSym("orr-r"), 24, 24, 6}, __th_14)
	__th_16 := alCons([]any{alSym("raw-u32"), 3670019840}, __th_15)
	__th_17 := alCons([]any{alSym("movz"), 6, 65535, 0}, __th_16)
	__th_18 := alCons([]any{alSym("movk"), 6, 65535, 1}, __th_17)
	__th_19 := alCons([]any{alSym("movk"), 6, 65535, 2}, __th_18)
	__th_20 := alCons([]any{alSym("movk"), 6, 65535, 3}, __th_19)
	__th_21 := alCons([]any{alSym("eor-r"), 6, 0, 6}, __th_20)
	__th_22 := alCons([]any{alSym("movz"), 7, 257, 0}, __th_21)
	__th_23 := alCons([]any{alSym("movk"), 7, 257, 1}, __th_22)
	__th_24 := alCons([]any{alSym("movk"), 7, 257, 2}, __th_23)
	__th_25 := alCons([]any{alSym("movk"), 7, 257, 3}, __th_24)
	__th_26 := alCons([]any{alSym("sub-r"), 6, 6, 7}, __th_25)
	__th_27 := alCons([]any{alSym("and-r"), 6, 6, 0}, __th_26)
	__th_28 := alCons([]any{alSym("movz"), 7, 32896, 0}, __th_27)
	__th_29 := alCons([]any{alSym("movk"), 7, 32896, 1}, __th_28)
	__th_30 := alCons([]any{alSym("movk"), 7, 32896, 2}, __th_29)
	__th_31 := alCons([]any{alSym("movk"), 7, 32896, 3}, __th_30)
	__th_32 := alCons([]any{alSym("and-r"), 6, 6, 7}, __th_31)
	__th_33 := alCons([]any{alSym("cbnz"), 6, lsl}, __th_32)
	__th_34 := alCons([]any{alSym("str-x"), 0, 22, 0}, __th_33)
	__th_35 := alCons([]any{alSym("add-i"), 22, 22, 8}, __th_34)
	__th_36 := alCons([]any{alSym("b"), lff}, __th_35)
	__th_37 := alCons([]any{alSym("lbl"), lsl}, __th_36)
	__th_38 := alCons([]any{alSym("movz"), 6, 8, 0}, __th_37)
	__th_39 := alCons([]any{alSym("lbl"), llp}, __th_38)
	__th_40 := alCons([]any{alSym("ubfm"), 7, 0, 0, 7}, __th_39)
	__th_41 := alCons([]any{alSym("str-b"), 7, 22, 0}, __th_40)
	__th_42 := alCons([]any{alSym("add-i"), 22, 22, 1}, __th_41)
	__th_43 := alCons([]any{alSym("cmp-i"), 7, 255}, __th_42)
	__th_44 := alCons([]any{alSym("bcond"), "ne", alCat(pfx, "_n0")}, __th_43)
	__th_45 := alCons([]any{alSym("str-b"), 31, 22, 0}, __th_44)
	__th_46 := alCons([]any{alSym("add-i"), 22, 22, 1}, __th_45)
	__th_47 := alCons([]any{alSym("lbl"), alCat(pfx, "_n0")}, __th_46)
	__th_48 := alCons([]any{alSym("ubfm"), 0, 0, 8, 63}, __th_47)
	__th_49 := alCons([]any{alSym("sub-i"), 6, 6, 1}, __th_48)
	__th_50 := alCons([]any{alSym("cbnz"), 6, llp}, __th_49)
	__th_51 := alCons([]any{alSym("lbl"), lff}, __th_50)
	__th_52 := alCons([]any{alSym("mov-rr"), 25, 2}, __th_51)
	__th_53 := alCons([]any{alSym("cbz"), 2, alCat(pfx, "_zr")}, __th_52)
	__th_54 := alCons([]any{alSym("movz"), 6, 64, 0}, __th_53)
	__th_55 := alCons([]any{alSym("sub-r"), 6, 6, 2}, __th_54)
	__th_56 := alCons([]any{alSym("lslv"), 24, 15, 6}, __th_55)
	__th_57 := alCons([]any{alSym("lsrv"), 24, 24, 6}, __th_56)
	__th_58 := alCons([]any{alSym("b"), lnf}, __th_57)
	__th_59 := alCons([]any{alSym("lbl"), alCat(pfx, "_zr")}, __th_58)
	__th_60 := alCons([]any{alSym("movz"), 24, 0, 0}, __th_59)
	return alCons([]any{alSym("lbl"), lnf}, __th_60)
}

// Emit AArch64 NEON 16x16 RGB24 -> Y420 into [sp+640..1023] (Y 256B + Cb 64B + Cr 64B) using ld3.16b!
// Reads from [x20 + x26*48], row stride [sp+1032]. Exact BT.601 + alternating +1/+2 2x2 chroma bias!
// local
func xaR5aJencRgb16(acc any) any {
	ycc4 := func(a any, isHi any) any {
		uop := func() any { if alTruthy(isHi) { return 1863361536 }; return 789619712 }()
		nop := func() any { if alTruthy(isHi) { return 1314998272 }; return 241256448 }()
		__th_1 := a
		__th_2 := alCons(xaR5aR2(uop, 16, 3), __th_1)
		__th_3 := alCons(xaR5aR2(uop, 17, 4), __th_2)
		__th_4 := alCons(xaR5aR2(uop, 18, 5), __th_3)
		__th_5 := alCons([]any{alSym("v-mov"), 19, 24}, __th_4)
		__th_6 := alCons(xaR5aR3(1319146496, 19, 16, 20), __th_5)
		__th_7 := alCons(xaR5aR3(1319146496, 19, 17, 21), __th_6)
		__th_8 := alCons(xaR5aR3(1319146496, 19, 18, 22), __th_7)
		__th_9 := alCons(xaR5aR2(1328546816, 19, 19), __th_8)
		__th_10 := alCons(xaR5aR2(nop, 28, 19), __th_9)
		__th_11 := alCons([]any{alSym("v-mov"), 19, 25}, __th_10)
		__th_12 := alCons(xaR5aR3(1319146496, 19, 16, 26), __th_11)
		__th_13 := alCons(xaR5aR3(1319146496, 19, 17, 27), __th_12)
		__th_14 := alCons(xaR5aR3(1319146496, 19, 18, 24), __th_13)
		__th_15 := alCons(xaR5aR2(1328546816, 19, 19), __th_14)
		__th_16 := alCons(xaR5aR2(nop, 29, 19), __th_15)
		__th_17 := alCons([]any{alSym("v-mov"), 19, 25}, __th_16)
		__th_18 := alCons(xaR5aR3(1319146496, 19, 16, 24), __th_17)
		__th_19 := alCons(xaR5aR3(1319146496, 19, 17, 23), __th_18)
		__th_20 := alCons(xaR5aR3(1319146496, 19, 18, 31), __th_19)
		__th_21 := alCons(xaR5aR2(1328546816, 19, 19), __th_20)
		return alCons(xaR5aR2(nop, 30, 19), __th_21)
	}
	row8 := func(isHi any, crOff any, a any) any {
		uop := func() any { if alTruthy(isHi) { return 1862837248 }; return 789095424 }()
		qop := func() any { if alTruthy(isHi) { return 1847666688 }; return 773924864 }()
		__th_1 := ycc4(ycc4(func() any {
			__th_1 := a
			__th_2 := alCons(xaR5aR2(uop, 3, 0), __th_1)
			__th_3 := alCons(xaR5aR2(uop, 4, 1), __th_2)
			return alCons(xaR5aR2(uop, 5, 2), __th_3)
		}(), nil), true)
		__th_2 := alCons(xaR5aR2(qop, 6, 28), __th_1)
		__th_3 := alCons(xaR5aR2(qop, 7, 29), __th_2)
		__th_4 := alCons(xaR5aR2(773924864, 3, 30), __th_3)
		return alCons([]any{
			alSym("str-d"),
			3,
			31,
			func() any { if alTruthy(isHi) { return (crOff + 8) }; return crOff }(),
		}, __th_4)
	}
	__th_1 := acc
	__th_2 := xaR5aDupS4Full(20, 19595, __th_1)
	__th_3 := xaR5aDupS4Full(21, 38470, __th_2)
	__th_4 := xaR5aDupS4Full(22, 7471, __th_3)
	__th_5 := xaR5aDupS4Full(23, -27439, __th_4)
	__th_6 := xaR5aDupS4Full(24, 32768, __th_5)
	__th_7 := xaR5aDupS4Full(25, 8421375, __th_6)
	__th_8 := xaR5aDupS4Full(26, -11059, __th_7)
	__th_9 := xaR5aDupS4Full(27, -21709, __th_8)
	__th_10 := xaR5aDupS4Full(31, -5329, __th_9)
	__th_11 := alCons([]any{alSym("add-r-lsl"), 6, 26, 26, 1}, __th_10)
	__th_12 := alCons([]any{alSym("add-r-lsl"), 6, 20, 6, 4}, __th_11)
	__th_13 := alCons([]any{alSym("ldr-x"), 8, 31, 1032}, __th_12)
	__th_14 := alCons([]any{alSym("add-i"), 9, 31, 640}, __th_13)
	__th_15 := alCons([]any{alSym("add-i"), 10, 31, 896}, __th_14)
	__th_16 := alCons([]any{alSym("add-i"), 11, 31, 960}, __th_15)
	__th_17 := alCons([]any{alSym("movz"), 12, 8, 0}, __th_16)
	__th_18 := alCons([]any{alSym("lbl"), ".Lr5a_r16lp"}, __th_17)
	__th_19 := alCons([]any{alSym("raw-u32"), 1279279296}, __th_18)
	__th_20 := row8(nil, 16, __th_19)
	__th_21 := row8(true, 16, __th_20)
	__th_22 := alCons([]any{alSym("str-q"), 6, 9, 0}, __th_21)
	__th_23 := alCons([]any{alSym("str-q"), 7, 31, 0}, __th_22)
	__th_24 := alCons([]any{alSym("add-r"), 6, 6, 8}, __th_23)
	__th_25 := alCons([]any{alSym("raw-u32"), 1279279296}, __th_24)
	__th_26 := row8(nil, 48, __th_25)
	__th_27 := row8(true, 48, __th_26)
	__th_28 := alCons([]any{alSym("str-q"), 6, 9, 16}, __th_27)
	__th_29 := alCons([]any{alSym("str-q"), 7, 31, 32}, __th_28)
	__th_30 := alCons([]any{alSym("add-r"), 6, 6, 8}, __th_29)
	__th_31 := alCons([]any{alSym("add-i"), 9, 9, 32}, __th_30)
	__th_32 := alCons([]any{alSym("movz"), 13, 0, 0}, __th_31)
	__th_33 := alCons([]any{alSym("lbl"), ".Lr5a_r16c"}, __th_32)
	__th_34 := alCons([]any{alSym("add-i"), 14, 31, 0}, __th_33)
	__th_35 := alCons([]any{alSym("add-r-lsl"), 14, 14, 13, 1}, __th_34)
	__th_36 := alCons([]any{alSym("ldr-b"), 0, 14, 0}, __th_35)
	__th_37 := alCons([]any{alSym("ldr-b"), 1, 14, 1}, __th_36)
	__th_38 := alCons([]any{alSym("add-r"), 0, 0, 1}, __th_37)
	__th_39 := alCons([]any{alSym("ldr-b"), 1, 14, 32}, __th_38)
	__th_40 := alCons([]any{alSym("add-r"), 0, 0, 1}, __th_39)
	__th_41 := alCons([]any{alSym("ldr-b"), 1, 14, 33}, __th_40)
	__th_42 := alCons([]any{alSym("add-r"), 0, 0, 1}, __th_41)
	__th_43 := alCons([]any{alSym("ubfm"), 1, 13, 0, 0}, __th_42)
	__th_44 := alCons([]any{alSym("add-i"), 1, 1, 1}, __th_43)
	__th_45 := alCons([]any{alSym("add-r"), 0, 0, 1}, __th_44)
	__th_46 := alCons([]any{alSym("ubfm"), 0, 0, 2, 63}, __th_45)
	__th_47 := alCons([]any{alSym("str-rb"), 0, 10, 13, 0}, __th_46)
	__th_48 := alCons([]any{alSym("ldr-b"), 0, 14, 16}, __th_47)
	__th_49 := alCons([]any{alSym("ldr-b"), 1, 14, 17}, __th_48)
	__th_50 := alCons([]any{alSym("add-r"), 0, 0, 1}, __th_49)
	__th_51 := alCons([]any{alSym("ldr-b"), 1, 14, 48}, __th_50)
	__th_52 := alCons([]any{alSym("add-r"), 0, 0, 1}, __th_51)
	__th_53 := alCons([]any{alSym("ldr-b"), 1, 14, 49}, __th_52)
	__th_54 := alCons([]any{alSym("add-r"), 0, 0, 1}, __th_53)
	__th_55 := alCons([]any{alSym("ubfm"), 1, 13, 0, 0}, __th_54)
	__th_56 := alCons([]any{alSym("add-i"), 1, 1, 1}, __th_55)
	__th_57 := alCons([]any{alSym("add-r"), 0, 0, 1}, __th_56)
	__th_58 := alCons([]any{alSym("ubfm"), 0, 0, 2, 63}, __th_57)
	__th_59 := alCons([]any{alSym("str-rb"), 0, 11, 13, 0}, __th_58)
	__th_60 := alCons([]any{alSym("add-i"), 13, 13, 1}, __th_59)
	__th_61 := alCons([]any{alSym("cmp-i"), 13, 8}, __th_60)
	__th_62 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_r16c"}, __th_61)
	__th_63 := alCons([]any{alSym("add-i"), 10, 10, 8}, __th_62)
	__th_64 := alCons([]any{alSym("add-i"), 11, 11, 8}, __th_63)
	__th_65 := alCons([]any{alSym("sub-i"), 12, 12, 1}, __th_64)
	return alCons([]any{alSym("cbnz"), 12, ".Lr5a_r16lp"}, __th_65)
}

// Emit direct DC+AC Huffman encoding from zigzag s16[64] at [sp+512..639] + 64-bit nz_mask in x27.
// local
func xaR5aJencHuff(acc any) any {
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_1)
		__th_3 := alCons([]any{alSym("ubfm"), 11, 27, 0, 0}, __th_2)
		__th_4 := alCons([]any{alSym("cbz"), 11, ".Lr5a_je_dcz"}, __th_3)
		__th_5 := alCons([]any{alSym("ldr-h"), 0, 31, 512}, __th_4)
		__th_6 := alCons([]any{alSym("sbfm"), 0, 0, 0, 15}, __th_5)
		__th_7 := alCons([]any{alSym("lbl"), ".Lr5a_je_dcz"}, __th_6)
		__th_8 := alCons([]any{alSym("ldr-x"), 7, 31, 1064}, __th_7)
		__th_9 := alCons([]any{alSym("add-i"), 11, 31, 1072}, __th_8)
		__th_10 := alCons([]any{alSym("add-r-lsl"), 11, 11, 7, 3}, __th_9)
		__th_11 := alCons([]any{alSym("ldr-x"), 2, 11, 0}, __th_10)
		__th_12 := alCons([]any{alSym("str-x"), 0, 11, 0}, __th_11)
		__th_13 := alCons([]any{alSym("sub-r"), 0, 0, 2}, __th_12)
		__th_14 := alCons([]any{alSym("add-i"), 6, 0, 1023}, __th_13)
		__th_15 := alCons([]any{alSym("cmp-i"), 6, 2046}, __th_14)
		__th_16 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_je_dbig"}, __th_15)
		__th_17 := alCons([]any{alSym("add-i12"), 11, 21, 1}, __th_16)
		__th_18 := alCons([]any{alSym("add-i"), 11, 11, 2052}, __th_17)
		__th_19 := alCons([]any{alSym("ldr-rw"), 2, 11, 6, 1}, __th_18)
		__th_20 := alCons([]any{alSym("ubfm"), 1, 2, 16, 31}, __th_19)
		__th_21 := alCons([]any{alSym("ubfm"), 2, 2, 0, 15}, __th_20)
		__th_22 := alCons([]any{alSym("b"), ".Lr5a_je_dem"}, __th_21)
		__th_23 := alCons([]any{alSym("lbl"), ".Lr5a_je_dbig"}, __th_22)
		__th_24 := alCons([]any{alSym("add-i"), 6, 0, 2047}, __th_23)
		__th_25 := alCons([]any{alSym("cmp-i"), 6, 4094}, __th_24)
		__th_26 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_je_err"}, __th_25)
		__th_27 := alCons([]any{alSym("movz"), 1, 11, 0}, __th_26)
		__th_28 := alCons([]any{alSym("sbfm"), 6, 0, 63, 63}, __th_27)
		__th_29 := alCons([]any{alSym("add-r"), 2, 0, 6}, __th_28)
		__th_30 := alCons([]any{alSym("ubfm"), 2, 2, 0, 10}, __th_29)
		__th_31 := alCons([]any{alSym("lbl"), ".Lr5a_je_dem"}, __th_30)
		__th_32 := alCons([]any{alSym("movz"), 11, 0, 0}, __th_31)
		__th_33 := alCons([]any{alSym("cbz"), 7, ".Lr5a_je_db0"}, __th_32)
		__th_34 := alCons([]any{alSym("movz"), 11, 16, 0}, __th_33)
		__th_35 := alCons([]any{alSym("lbl"), ".Lr5a_je_db0"}, __th_34)
		__th_36 := alCons([]any{alSym("add-r"), 11, 11, 1}, __th_35)
		__th_37 := alCons([]any{alSym("add-i"), 6, 21, 1792}, __th_36)
		__th_38 := alCons([]any{alSym("add-r-lsl"), 6, 6, 11, 3}, __th_37)
		__th_39 := alCons([]any{alSym("ldr-w"), 0, 6, 0}, __th_38)
		__th_40 := alCons([]any{alSym("ldr-w"), 1, 6, 4}, __th_39)
		__th_41 := alCons([]any{alSym("orr-r"), 0, 0, 2}, __th_40)
		return alCons([]any{alSym("mov-rr"), 15, 0}, __th_41)
	}()
	a1 := xaR5aJencPut64(".Lr5a_jedc", a0)
	a2 := func() any {
		__th_1 := a1
		__th_2 := alCons([]any{alSym("ldr-x"), 7, 31, 1064}, __th_1)
		__th_3 := alCons([]any{alSym("add-i12"), 10, 21, 3}, __th_2)
		__th_4 := alCons([]any{alSym("add-i"), 10, 10, 2048}, __th_3)
		__th_5 := alCons([]any{alSym("cbz"), 7, ".Lr5a_je_ab0"}, __th_4)
		__th_6 := alCons([]any{alSym("add-i"), 10, 10, 2048}, __th_5)
		__th_7 := alCons([]any{alSym("lbl"), ".Lr5a_je_ab0"}, __th_6)
		__th_8 := alCons([]any{alSym("add-i12"), 12, 21, 2}, __th_7)
		__th_9 := alCons([]any{alSym("add-i"), 12, 12, 2048}, __th_8)
		__th_10 := alCons([]any{alSym("ubfm"), 27, 27, 1, 63}, __th_9)
		__th_11 := alCons([]any{alSym("movz"), 13, 0, 0}, __th_10)
		__th_12 := alCons([]any{alSym("cbz"), 27, ".Lr5a_je_aend"}, __th_11)
		__th_13 := alCons([]any{alSym("lbl"), ".Lr5a_je_alp"}, __th_12)
		__th_14 := alCons([]any{alSym("raw-u32"), 3670016872}, __th_13)
		__th_15 := alCons([]any{alSym("raw-u32"), 3670020360}, __th_14)
		__th_16 := alCons([]any{alSym("sub-i"), 11, 27, 1}, __th_15)
		__th_17 := alCons([]any{alSym("and-r"), 27, 27, 11}, __th_16)
		__th_18 := alCons([]any{alSym("sub-r"), 9, 8, 13}, __th_17)
		__th_19 := alCons([]any{alSym("add-i"), 13, 8, 1}, __th_18)
		__th_20 := alCons([]any{alSym("add-i"), 11, 31, 514}, __th_19)
		__th_21 := alCons([]any{alSym("add-r-lsl"), 11, 11, 8, 1}, __th_20)
		__th_22 := alCons([]any{alSym("ldr-h"), 14, 11, 0}, __th_21)
		__th_23 := alCons([]any{alSym("sbfm"), 14, 14, 0, 15}, __th_22)
		__th_24 := alCons([]any{alSym("lbl"), ".Lr5a_je_zrl"}, __th_23)
		__th_25 := alCons([]any{alSym("cmp-i"), 9, 16}, __th_24)
		__th_26 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_je_asym"}, __th_25)
		__th_27 := alCons([]any{alSym("sub-i"), 9, 9, 16}, __th_26)
		__th_28 := alCons([]any{alSym("ldr-w"), 0, 10, 1920}, __th_27)
		__th_29 := alCons([]any{alSym("ldr-w"), 1, 10, 1924}, __th_28)
		return alCons([]any{alSym("mov-rr"), 15, 0}, __th_29)
	}()
	a3 := xaR5aJencPut64(".Lr5a_jezr", a2)
	a4 := func() any {
		__th_1 := a3
		__th_2 := alCons([]any{alSym("b"), ".Lr5a_je_zrl"}, __th_1)
		__th_3 := alCons([]any{alSym("lbl"), ".Lr5a_je_asym"}, __th_2)
		__th_4 := alCons([]any{alSym("add-i"), 6, 14, 1023}, __th_3)
		__th_5 := alCons([]any{alSym("cmp-i"), 6, 2046}, __th_4)
		__th_6 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_je_err"}, __th_5)
		__th_7 := alCons([]any{alSym("add-r-lsl"), 11, 12, 14, 2}, __th_6)
		__th_8 := alCons([]any{alSym("ldr-w"), 2, 11, 0}, __th_7)
		__th_9 := alCons([]any{alSym("ubfm"), 1, 2, 16, 31}, __th_8)
		__th_10 := alCons([]any{alSym("ubfm"), 2, 2, 0, 15}, __th_9)
		__th_11 := alCons([]any{alSym("orr-r-lsl"), 11, 1, 9, 4}, __th_10)
		__th_12 := alCons([]any{alSym("add-r-lsl"), 11, 10, 11, 3}, __th_11)
		__th_13 := alCons([]any{alSym("ldr-w"), 0, 11, 0}, __th_12)
		__th_14 := alCons([]any{alSym("ldr-w"), 1, 11, 4}, __th_13)
		__th_15 := alCons([]any{alSym("orr-r"), 0, 0, 2}, __th_14)
		return alCons([]any{alSym("mov-rr"), 15, 0}, __th_15)
	}()
	a5 := xaR5aJencPut64(".Lr5a_jeac", a4)
	a6 := func() any {
		__th_1 := a5
		__th_2 := alCons([]any{alSym("cbnz"), 27, ".Lr5a_je_alp"}, __th_1)
		__th_3 := alCons([]any{alSym("lbl"), ".Lr5a_je_aend"}, __th_2)
		__th_4 := alCons([]any{alSym("cmp-i"), 13, 63}, __th_3)
		__th_5 := alCons([]any{alSym("bcond"), "ge", ".Lr5a_je_bdn"}, __th_4)
		__th_6 := alCons([]any{alSym("ldr-w"), 0, 10, 0}, __th_5)
		__th_7 := alCons([]any{alSym("ldr-w"), 1, 10, 4}, __th_6)
		return alCons([]any{alSym("mov-rr"), 15, 0}, __th_7)
	}()
	return xaR5aJencPut64(".Lr5a_jeeb", a6)
}

// Emit AArch64 NEON `flt 15 mode=0/1/11` fused JPEG fast encoder (RGB24->Y420 + NEON FDCT + Quant + Direct Huffman!).
// Entry: x1=dp(out), x2=rp(raw), x3=pp(etab 18432B), x4=nmcu, x5=mode(0/1/11), x15=fbm>>12 (bits 4..27=stride).
// local
func xaR5aJencRowOnto(acc any) any {
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_jenc_row"}, __th_1)
		__th_3 := alCons([]any{alSym("sub-i"), 31, 31, 1216}, __th_2)
		__th_4 := alCons([]any{alSym("str-x"), 19, 31, 1120}, __th_3)
		__th_5 := alCons([]any{alSym("str-x"), 20, 31, 1128}, __th_4)
		__th_6 := alCons([]any{alSym("str-x"), 21, 31, 1136}, __th_5)
		__th_7 := alCons([]any{alSym("str-x"), 22, 31, 1144}, __th_6)
		__th_8 := alCons([]any{alSym("str-x"), 23, 31, 1152}, __th_7)
		__th_9 := alCons([]any{alSym("str-x"), 24, 31, 1160}, __th_8)
		__th_10 := alCons([]any{alSym("str-x"), 25, 31, 1168}, __th_9)
		__th_11 := alCons([]any{alSym("str-x"), 26, 31, 1176}, __th_10)
		__th_12 := alCons([]any{alSym("str-x"), 27, 31, 1184}, __th_11)
		__th_13 := alCons([]any{alSym("mov-rr"), 19, 1}, __th_12)
		__th_14 := alCons([]any{alSym("mov-rr"), 20, 2}, __th_13)
		__th_15 := alCons([]any{alSym("mov-rr"), 21, 3}, __th_14)
		__th_16 := alCons([]any{alSym("str-x"), 5, 31, 1024}, __th_15)
		__th_17 := alCons([]any{alSym("ubfm"), 0, 15, 4, 27}, __th_16)
		__th_18 := alCons([]any{alSym("str-x"), 0, 31, 1032}, __th_17)
		__th_19 := alCons([]any{alSym("str-x"), 4, 31, 1040}, __th_18)
		__th_20 := alCons([]any{alSym("ldr-w"), 22, 19, 0}, __th_19)
		__th_21 := alCons([]any{alSym("add-r"), 22, 19, 22}, __th_20)
		__th_22 := alCons([]any{alSym("ldr-w"), 23, 19, 4}, __th_21)
		__th_23 := alCons([]any{alSym("add-r"), 23, 19, 23}, __th_22)
		__th_24 := alCons([]any{alSym("sub-i"), 23, 23, 3072}, __th_23)
		__th_25 := alCons([]any{alSym("ldur-x"), 24, 19, 12}, __th_24)
		__th_26 := alCons([]any{alSym("ldr-w"), 25, 19, 20}, __th_25)
		__th_27 := alCons([]any{alSym("ldr-w"), 0, 19, 28}, __th_26)
		__th_28 := alCons([]any{alSym("sub-i"), 0, 0, 2048}, __th_27)
		__th_29 := alCons([]any{alSym("str-x"), 0, 31, 1072}, __th_28)
		__th_30 := alCons([]any{alSym("ldr-w"), 0, 19, 32}, __th_29)
		__th_31 := alCons([]any{alSym("sub-i"), 0, 0, 2048}, __th_30)
		__th_32 := alCons([]any{alSym("str-x"), 0, 31, 1080}, __th_31)
		__th_33 := alCons([]any{alSym("ldr-w"), 0, 19, 36}, __th_32)
		__th_34 := alCons([]any{alSym("sub-i"), 0, 0, 2048}, __th_33)
		__th_35 := alCons([]any{alSym("str-x"), 0, 31, 1088}, __th_34)
		__th_36 := alCons([]any{alSym("movz"), 26, 0, 0}, __th_35)
		__th_37 := alCons([]any{alSym("lbl"), ".Lr5a_jem_lp"}, __th_36)
		__th_38 := alCons([]any{alSym("ldr-x"), 0, 31, 1040}, __th_37)
		__th_39 := alCons([]any{alSym("cmp-r"), 26, 0}, __th_38)
		__th_40 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_je_dn"}, __th_39)
		__th_41 := alCons([]any{alSym("cmp-r"), 22, 23}, __th_40)
		__th_42 := alCons([]any{alSym("bcond"), "hi", ".Lr5a_je_dn"}, __th_41)
		__th_43 := alCons([]any{alSym("ldr-x"), 0, 31, 1024}, __th_42)
		__th_44 := alCons([]any{alSym("cmp-i"), 0, 11}, __th_43)
		return alCons([]any{alSym("bcond"), "ne", ".Lr5a_je_nrgb"}, __th_44)
	}()
	a1 := func() any {
		__th_1 := xaR5aJencRgb16(a0)
		__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_je_nrgb"}, __th_1)
		__th_3 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_2)
		__th_4 := alCons([]any{alSym("str-x"), 0, 31, 1056}, __th_3)
		__th_5 := alCons([]any{alSym("lbl"), ".Lr5a_jeb_lp"}, __th_4)
		__th_6 := alCons([]any{alSym("ldr-x"), 5, 31, 1024}, __th_5)
		__th_7 := alCons([]any{alSym("ldr-x"), 7, 31, 1056}, __th_6)
		__th_8 := alCons([]any{alSym("cbnz"), 5, ".Lr5a_jeb_y4"}, __th_7)
		__th_9 := alCons([]any{alSym("add-r-lsl"), 6, 20, 26, 3}, __th_8)
		__th_10 := alCons([]any{alSym("ldr-x"), 8, 31, 1032}, __th_9)
		__th_11 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_10)
		__th_12 := alCons([]any{alSym("str-x"), 0, 31, 1064}, __th_11)
		__th_13 := alCons([]any{alSym("b"), ".Lr5a_jeb_ld"}, __th_12)
		__th_14 := alCons([]any{alSym("lbl"), ".Lr5a_jeb_y4"}, __th_13)
		__th_15 := alCons([]any{alSym("cmp-i"), 5, 11}, __th_14)
		__th_16 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_jeb_r16"}, __th_15)
		__th_17 := alCons([]any{alSym("ldr-x"), 8, 31, 1032}, __th_16)
		__th_18 := alCons([]any{alSym("cmp-i"), 7, 4}, __th_17)
		__th_19 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_jeb_s1c"}, __th_18)
		__th_20 := alCons([]any{alSym("add-r-lsl"), 6, 20, 26, 4}, __th_19)
		__th_21 := alCons([]any{alSym("ubfm"), 0, 7, 0, 0}, __th_20)
		__th_22 := alCons([]any{alSym("add-r-lsl"), 6, 6, 0, 3}, __th_21)
		__th_23 := alCons([]any{alSym("cmp-i"), 7, 2}, __th_22)
		__th_24 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_jeb_s1y"}, __th_23)
		__th_25 := alCons([]any{alSym("add-r-lsl"), 6, 6, 8, 3}, __th_24)
		__th_26 := alCons([]any{alSym("lbl"), ".Lr5a_jeb_s1y"}, __th_25)
		__th_27 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_26)
		__th_28 := alCons([]any{alSym("str-x"), 0, 31, 1064}, __th_27)
		__th_29 := alCons([]any{alSym("b"), ".Lr5a_jeb_ld"}, __th_28)
		__th_30 := alCons([]any{alSym("lbl"), ".Lr5a_jeb_s1c"}, __th_29)
		__th_31 := alCons([]any{alSym("add-r-lsl"), 6, 20, 26, 3}, __th_30)
		__th_32 := alCons([]any{alSym("add-r-lsl"), 6, 6, 8, 4}, __th_31)
		__th_33 := alCons([]any{alSym("cmp-i"), 7, 4}, __th_32)
		__th_34 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_jeb_s1cb"}, __th_33)
		__th_35 := alCons([]any{alSym("add-r-lsl"), 6, 6, 8, 2}, __th_34)
		__th_36 := alCons([]any{alSym("lbl"), ".Lr5a_jeb_s1cb"}, __th_35)
		__th_37 := alCons([]any{alSym("ubfm"), 8, 8, 1, 63}, __th_36)
		__th_38 := alCons([]any{alSym("sub-i"), 0, 7, 3}, __th_37)
		__th_39 := alCons([]any{alSym("str-x"), 0, 31, 1064}, __th_38)
		__th_40 := alCons([]any{alSym("b"), ".Lr5a_jeb_ld"}, __th_39)
		__th_41 := alCons([]any{alSym("lbl"), ".Lr5a_jeb_r16"}, __th_40)
		__th_42 := alCons([]any{alSym("cmp-i"), 7, 4}, __th_41)
		__th_43 := alCons([]any{alSym("bcond"), "hs", ".Lr5a_jeb_r16c"}, __th_42)
		__th_44 := alCons([]any{alSym("add-i"), 6, 31, 640}, __th_43)
		__th_45 := alCons([]any{alSym("ubfm"), 0, 7, 0, 0}, __th_44)
		__th_46 := alCons([]any{alSym("add-r-lsl"), 6, 6, 0, 3}, __th_45)
		__th_47 := alCons([]any{alSym("cmp-i"), 7, 2}, __th_46)
		__th_48 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_jeb_r16y"}, __th_47)
		__th_49 := alCons([]any{alSym("add-i"), 6, 6, 128}, __th_48)
		__th_50 := alCons([]any{alSym("lbl"), ".Lr5a_jeb_r16y"}, __th_49)
		__th_51 := alCons([]any{alSym("movz"), 8, 16, 0}, __th_50)
		__th_52 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_51)
		__th_53 := alCons([]any{alSym("str-x"), 0, 31, 1064}, __th_52)
		__th_54 := alCons([]any{alSym("b"), ".Lr5a_jeb_ld"}, __th_53)
		__th_55 := alCons([]any{alSym("lbl"), ".Lr5a_jeb_r16c"}, __th_54)
		__th_56 := alCons([]any{alSym("add-i"), 6, 31, 896}, __th_55)
		__th_57 := alCons([]any{alSym("cmp-i"), 7, 4}, __th_56)
		__th_58 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_jeb_r16cb"}, __th_57)
		__th_59 := alCons([]any{alSym("add-i"), 6, 6, 64}, __th_58)
		__th_60 := alCons([]any{alSym("lbl"), ".Lr5a_jeb_r16cb"}, __th_59)
		__th_61 := alCons([]any{alSym("movz"), 8, 8, 0}, __th_60)
		__th_62 := alCons([]any{alSym("sub-i"), 0, 7, 3}, __th_61)
		__th_63 := alCons([]any{alSym("str-x"), 0, 31, 1064}, __th_62)
		__th_64 := alCons([]any{alSym("lbl"), ".Lr5a_jeb_ld"}, __th_63)
		__th_65 := alCons([]any{alSym("movz"), 10, 0, 0}, __th_64)
		__th_66 := alCons([]any{alSym("lbl"), ".Lr5a_jeld_r"}, __th_65)
		__th_67 := alCons([]any{alSym("movz"), 11, 0, 0}, __th_66)
		__th_68 := alCons([]any{alSym("lbl"), ".Lr5a_jeld_c"}, __th_67)
		__th_69 := alCons([]any{alSym("ldr-rb"), 0, 6, 11, 0}, __th_68)
		__th_70 := alCons([]any{alSym("sub-i"), 0, 0, 128}, __th_69)
		__th_71 := alCons([]any{alSym("add-r-lsl"), 9, 10, 11, 3}, __th_70)
		__th_72 := alCons([]any{alSym("add-i"), 12, 31, 256}, __th_71)
		__th_73 := alCons([]any{alSym("add-r-lsl"), 12, 12, 9, 2}, __th_72)
		__th_74 := alCons([]any{alSym("str-w"), 0, 12, 0}, __th_73)
		__th_75 := alCons([]any{alSym("add-i"), 11, 11, 1}, __th_74)
		__th_76 := alCons([]any{alSym("cmp-i"), 11, 8}, __th_75)
		__th_77 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_jeld_c"}, __th_76)
		__th_78 := alCons([]any{alSym("add-r"), 6, 6, 8}, __th_77)
		__th_79 := alCons([]any{alSym("add-i"), 10, 10, 1}, __th_78)
		__th_80 := alCons([]any{alSym("cmp-i"), 10, 8}, __th_79)
		return alCons([]any{alSym("bcond"), "lo", ".Lr5a_jeld_r"}, __th_80)
	}()
	a2 := xaR5aFdctPassOnto(a1, ".Lr5a_jfp1", 256, 0, nil)
	a3 := func() any {
		__th_1 := a2
		__th_2 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_1)
		__th_3 := alCons([]any{alSym("lbl"), ".Lr5a_jftr"}, __th_2)
		__th_4 := alCons([]any{alSym("ubfm"), 7, 6, 3, 5}, __th_3)
		__th_5 := alCons([]any{alSym("ubfm"), 8, 6, 0, 2}, __th_4)
		__th_6 := alCons([]any{alSym("add-i"), 10, 31, 0}, __th_5)
		__th_7 := alCons([]any{alSym("add-r-lsl"), 10, 10, 6, 2}, __th_6)
		__th_8 := alCons([]any{alSym("ldr-w"), 11, 10, 0}, __th_7)
		__th_9 := alCons([]any{alSym("add-r-lsl"), 12, 7, 8, 3}, __th_8)
		__th_10 := alCons([]any{alSym("add-i"), 10, 31, 256}, __th_9)
		__th_11 := alCons([]any{alSym("add-r-lsl"), 10, 10, 12, 2}, __th_10)
		__th_12 := alCons([]any{alSym("str-w"), 11, 10, 0}, __th_11)
		__th_13 := alCons([]any{alSym("add-i"), 6, 6, 1}, __th_12)
		__th_14 := alCons([]any{alSym("cmp-i"), 6, 64}, __th_13)
		return alCons([]any{alSym("bcond"), "lo", ".Lr5a_jftr"}, __th_14)
	}()
	a4 := xaR5aFdctPassOnto(a3, ".Lr5a_jfp2", 256, 0, true)
	a5 := func() any {
		__th_1 := a4
		__th_2 := alCons([]any{alSym("ldr-x"), 0, 31, 1064}, __th_1)
		__th_3 := alCons([]any{alSym("mov-rr"), 10, 21}, __th_2)
		__th_4 := alCons([]any{alSym("cbz"), 0, ".Lr5a_jeq_y"}, __th_3)
		__th_5 := alCons([]any{alSym("add-i"), 10, 10, 384}, __th_4)
		__th_6 := alCons([]any{alSym("lbl"), ".Lr5a_jeq_y"}, __th_5)
		__th_7 := alCons([]any{alSym("movz"), 27, 0, 0}, __th_6)
		__th_8 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_7)
		__th_9 := alCons([]any{alSym("lbl"), ".Lr5a_jeq_lp"}, __th_8)
		__th_10 := alCons([]any{alSym("add-i"), 11, 31, 0}, __th_9)
		__th_11 := alCons([]any{alSym("add-r-lsl"), 11, 11, 6, 2}, __th_10)
		__th_12 := alCons([]any{alSym("ldr-w"), 0, 11, 0}, __th_11)
		__th_13 := alCons([]any{alSym("sbfm"), 0, 0, 0, 31}, __th_12)
		__th_14 := alCons([]any{alSym("movz"), 12, 0, 0}, __th_13)
		__th_15 := alCons([]any{alSym("cmp-i"), 0, 0}, __th_14)
		__th_16 := alCons([]any{alSym("bcond"), "ge", ".Lr5a_jeq_p"}, __th_15)
		__th_17 := alCons([]any{alSym("sub-r"), 0, 31, 0}, __th_16)
		__th_18 := alCons([]any{alSym("movz"), 12, 1, 0}, __th_17)
		__th_19 := alCons([]any{alSym("lbl"), ".Lr5a_jeq_p"}, __th_18)
		__th_20 := alCons([]any{alSym("add-r-lsl"), 11, 10, 6, 1}, __th_19)
		__th_21 := alCons([]any{alSym("ldr-h"), 1, 11, 0}, __th_20)
		__th_22 := alCons([]any{alSym("ldr-h"), 2, 11, 128}, __th_21)
		__th_23 := alCons([]any{alSym("ldr-h"), 13, 11, 256}, __th_22)
		__th_24 := alCons([]any{alSym("add-r"), 0, 0, 1}, __th_23)
		__th_25 := alCons([]any{alSym("ubfm"), 0, 0, 1, 63}, __th_24)
		__th_26 := alCons([]any{alSym("mul"), 0, 0, 2}, __th_25)
		__th_27 := alCons([]any{alSym("ubfm"), 0, 0, 16, 63}, __th_26)
		__th_28 := alCons([]any{alSym("mul"), 0, 0, 13}, __th_27)
		__th_29 := alCons([]any{alSym("ubfm"), 0, 0, 16, 63}, __th_28)
		__th_30 := alCons([]any{alSym("cbz"), 0, ".Lr5a_jeq_nx"}, __th_29)
		__th_31 := alCons([]any{alSym("cbz"), 12, ".Lr5a_jeq_st"}, __th_30)
		__th_32 := alCons([]any{alSym("sub-r"), 0, 31, 0}, __th_31)
		__th_33 := alCons([]any{alSym("lbl"), ".Lr5a_jeq_st"}, __th_32)
		__th_34 := alCons([]any{alSym("add-i"), 11, 21, 1600}, __th_33)
		__th_35 := alCons([]any{alSym("ldr-rb"), 14, 11, 6, 0}, __th_34)
		__th_36 := alCons([]any{alSym("add-i"), 11, 31, 512}, __th_35)
		__th_37 := alCons([]any{alSym("add-r-lsl"), 11, 11, 14, 1}, __th_36)
		__th_38 := alCons([]any{alSym("str-h"), 0, 11, 0}, __th_37)
		__th_39 := alCons([]any{alSym("movz"), 15, 1, 0}, __th_38)
		__th_40 := alCons([]any{alSym("lslv"), 15, 15, 14}, __th_39)
		__th_41 := alCons([]any{alSym("orr-r"), 27, 27, 15}, __th_40)
		__th_42 := alCons([]any{alSym("lbl"), ".Lr5a_jeq_nx"}, __th_41)
		__th_43 := alCons([]any{alSym("add-i"), 6, 6, 1}, __th_42)
		__th_44 := alCons([]any{alSym("cmp-i"), 6, 64}, __th_43)
		return alCons([]any{alSym("bcond"), "lo", ".Lr5a_jeq_lp"}, __th_44)
	}()
	a6 := xaR5aJencHuff(a5)
	__th_1 := a6
	__th_2 := alCons([]any{alSym("lbl"), ".Lr5a_je_bdn"}, __th_1)
	__th_3 := alCons([]any{alSym("ldr-x"), 5, 31, 1024}, __th_2)
	__th_4 := alCons([]any{alSym("cbz"), 5, ".Lr5a_jem_nx"}, __th_3)
	__th_5 := alCons([]any{alSym("ldr-x"), 7, 31, 1056}, __th_4)
	__th_6 := alCons([]any{alSym("add-i"), 7, 7, 1}, __th_5)
	__th_7 := alCons([]any{alSym("str-x"), 7, 31, 1056}, __th_6)
	__th_8 := alCons([]any{alSym("cmp-i"), 7, 6}, __th_7)
	__th_9 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_jeb_lp"}, __th_8)
	__th_10 := alCons([]any{alSym("lbl"), ".Lr5a_jem_nx"}, __th_9)
	__th_11 := alCons([]any{alSym("add-i"), 26, 26, 1}, __th_10)
	__th_12 := alCons([]any{alSym("b"), ".Lr5a_jem_lp"}, __th_11)
	__th_13 := alCons([]any{alSym("lbl"), ".Lr5a_je_err"}, __th_12)
	__th_14 := alCons([]any{alSym("movz"), 0, 2, 0}, __th_13)
	__th_15 := alCons([]any{alSym("str-w"), 0, 19, 24}, __th_14)
	__th_16 := alCons([]any{alSym("lbl"), ".Lr5a_je_dn"}, __th_15)
	__th_17 := alCons([]any{alSym("cmp-i"), 25, 8}, __th_16)
	__th_18 := alCons([]any{alSym("bcond"), "lo", ".Lr5a_je_st"}, __th_17)
	__th_19 := alCons([]any{alSym("sub-i"), 25, 25, 8}, __th_18)
	__th_20 := alCons([]any{alSym("lsrv"), 0, 24, 25}, __th_19)
	__th_21 := alCons([]any{alSym("ubfm"), 0, 0, 0, 7}, __th_20)
	__th_22 := alCons([]any{alSym("str-b"), 0, 22, 0}, __th_21)
	__th_23 := alCons([]any{alSym("add-i"), 22, 22, 1}, __th_22)
	__th_24 := alCons([]any{alSym("cmp-i"), 0, 255}, __th_23)
	__th_25 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_je_dn"}, __th_24)
	__th_26 := alCons([]any{alSym("str-b"), 31, 22, 0}, __th_25)
	__th_27 := alCons([]any{alSym("add-i"), 22, 22, 1}, __th_26)
	__th_28 := alCons([]any{alSym("b"), ".Lr5a_je_dn"}, __th_27)
	__th_29 := alCons([]any{alSym("lbl"), ".Lr5a_je_st"}, __th_28)
	__th_30 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_29)
	__th_31 := alCons([]any{alSym("lslv"), 0, 0, 25}, __th_30)
	__th_32 := alCons([]any{alSym("sub-i"), 0, 0, 1}, __th_31)
	__th_33 := alCons([]any{alSym("and-r"), 24, 24, 0}, __th_32)
	__th_34 := alCons([]any{alSym("sub-r"), 22, 22, 19}, __th_33)
	__th_35 := alCons([]any{alSym("str-w"), 22, 19, 0}, __th_34)
	__th_36 := alCons([]any{alSym("stur-x"), 24, 19, 12}, __th_35)
	__th_37 := alCons([]any{alSym("str-w"), 25, 19, 20}, __th_36)
	__th_38 := alCons([]any{alSym("ldr-x"), 0, 31, 1072}, __th_37)
	__th_39 := alCons([]any{alSym("add-i"), 0, 0, 2048}, __th_38)
	__th_40 := alCons([]any{alSym("str-w"), 0, 19, 28}, __th_39)
	__th_41 := alCons([]any{alSym("ldr-x"), 0, 31, 1080}, __th_40)
	__th_42 := alCons([]any{alSym("add-i"), 0, 0, 2048}, __th_41)
	__th_43 := alCons([]any{alSym("str-w"), 0, 19, 32}, __th_42)
	__th_44 := alCons([]any{alSym("ldr-x"), 0, 31, 1088}, __th_43)
	__th_45 := alCons([]any{alSym("add-i"), 0, 0, 2048}, __th_44)
	__th_46 := alCons([]any{alSym("str-w"), 0, 19, 36}, __th_45)
	__th_47 := alCons([]any{alSym("str-w"), 26, 19, 56}, __th_46)
	__th_48 := alCons([]any{alSym("ldr-x"), 19, 31, 1120}, __th_47)
	__th_49 := alCons([]any{alSym("ldr-x"), 20, 31, 1128}, __th_48)
	__th_50 := alCons([]any{alSym("ldr-x"), 21, 31, 1136}, __th_49)
	__th_51 := alCons([]any{alSym("ldr-x"), 22, 31, 1144}, __th_50)
	__th_52 := alCons([]any{alSym("ldr-x"), 23, 31, 1152}, __th_51)
	__th_53 := alCons([]any{alSym("ldr-x"), 24, 31, 1160}, __th_52)
	__th_54 := alCons([]any{alSym("ldr-x"), 25, 31, 1168}, __th_53)
	__th_55 := alCons([]any{alSym("ldr-x"), 26, 31, 1176}, __th_54)
	__th_56 := alCons([]any{alSym("ldr-x"), 27, 31, 1184}, __th_55)
	__th_57 := alCons([]any{alSym("add-i"), 31, 31, 1216}, __th_56)
	__th_58 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_57)
	return alCons([]any{alSym("b"), ".Lr5a_je_r"}, __th_58)
}

// NEON Up (16B/iter), bpp=1 tight loops, bpp in {2,3,4} Sub/Avg/FirstAvg/Paeth, plus flt 7/8/10/12/13/15 ARM64 kernels!
// local
func xaR5aPngUnfilterIr(lbl any) any {
	return reverse(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("ubfm"), 15, 0, 12, 63}, __th_1)
			__th_3 := alCons([]any{alSym("ubfm"), 5, 0, 4, 7}, __th_2)
			__th_4 := alCons([]any{alSym("ubfm"), 0, 0, 0, 3}, __th_3)
			__th_5 := alCons([]any{alSym("cmp-i"), 0, 2}, __th_4)
			__th_6 := alCons([]any{alSym("bcond"), "eq", ".Lr5p_up"}, __th_5)
			__th_7 := alCons([]any{alSym("cmp-i"), 5, 1}, __th_6)
			__th_8 := alCons([]any{alSym("bcond"), "eq", ".Lr5p_b1"}, __th_7)
			__th_9 := alCons([]any{alSym("cmp-i"), 4, 4}, __th_8)
			__th_10 := alCons([]any{alSym("bcond"), "lo", ".Lr5p_zero"}, __th_9)
			__th_11 := alCons([]any{alSym("cmp-i"), 5, 2}, __th_10)
			__th_12 := alCons([]any{alSym("bcond"), "eq", ".Lr5p_ok"}, __th_11)
			__th_13 := alCons([]any{alSym("cmp-i"), 5, 3}, __th_12)
			__th_14 := alCons([]any{alSym("bcond"), "eq", ".Lr5p_ok"}, __th_13)
			__th_15 := alCons([]any{alSym("cmp-i"), 5, 4}, __th_14)
			__th_16 := alCons([]any{alSym("bcond"), "ne", ".Lr5p_zero"}, __th_15)
			__th_17 := alCons([]any{alSym("lbl"), ".Lr5p_ok"}, __th_16)
			__th_18 := alCons([]any{alSym("cmp-i"), 0, 4}, __th_17)
			__th_19 := alCons([]any{alSym("bcond"), "eq", ".Lr5p_paeth"}, __th_18)
			__th_20 := alCons([]any{alSym("cmp-i"), 0, 1}, __th_19)
			__th_21 := alCons([]any{alSym("bcond"), "eq", ".Lr5p_sub"}, __th_20)
			__th_22 := alCons([]any{alSym("cmp-i"), 0, 6}, __th_21)
			__th_23 := alCons([]any{alSym("bcond"), "eq", ".Lr5p_sub"}, __th_22)
			__th_24 := alCons([]any{alSym("cmp-i"), 0, 3}, __th_23)
			__th_25 := alCons([]any{alSym("bcond"), "eq", ".Lr5p_avg"}, __th_24)
			__th_26 := alCons([]any{alSym("cmp-i"), 0, 5}, __th_25)
			__th_27 := alCons([]any{alSym("bcond"), "eq", ".Lr5p_favg"}, __th_26)
			__th_28 := alCons([]any{alSym("b"), ".Lr5p_zero"}, __th_27)
			__th_29 := alCons([]any{alSym("lbl"), ".Lr5p_up"}, __th_28)
			__th_30 := alCons([]any{alSym("cmp-i"), 4, 16}, __th_29)
			__th_31 := alCons([]any{alSym("bcond"), "lo", ".Lr5p_zero"}, __th_30)
			__th_32 := alCons([]any{alSym("ubfm"), 6, 4, 4, 63}, __th_31)
			__th_33 := alCons([]any{alSym("ubfm"), 6, 6, 60, 59}, __th_32)
			__th_34 := alCons([]any{alSym("mov-rr"), 0, 6}, __th_33)
			__th_35 := alCons([]any{alSym("lbl"), ".Lr5p_uplp"}, __th_34)
			__th_36 := alCons(xaR5aR2(1019282432, 0, 2), __th_35)
			__th_37 := alCons(xaR5aR2(1019282432, 1, 3), __th_36)
			__th_38 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 1}, __th_37)
			__th_39 := alCons(xaR5aR2(1015088128, 0, 1), __th_38)
			__th_40 := alCons([]any{alSym("sub-i"), 6, 6, 16}, __th_39)
			__th_41 := alCons([]any{alSym("cbnz"), 6, ".Lr5p_uplp"}, __th_40)
			__th_42 := alCons([]any{alSym("b"), ".Lr5p_ret"}, __th_41)
			__th_43 := alCons([]any{alSym("lbl"), ".Lr5p_sub"}, __th_42)
			__th_44 := alCons([]any{alSym("v-movi0"), 0}, __th_43)
			__th_45 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_44)
			__th_46 := alCons([]any{alSym("lbl"), ".Lr5p_sublp"}, __th_45)
			__th_47 := alCons(xaR5aR2(3175088128, 1, 2), __th_46)
			__th_48 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 1}, __th_47)
			__th_49 := alCons([]any{alSym("v-umov-s"), 12, 0, 0}, __th_48)
			__th_50 := xaR5aPngStPx(".Lr5p_sub4", ".Lr5p_subn", ".Lr5p_sublp", __th_49)
			__th_51 := alCons([]any{alSym("mov-rr"), 0, 6}, __th_50)
			__th_52 := alCons([]any{alSym("b"), ".Lr5p_ret"}, __th_51)
			__th_53 := alCons([]any{alSym("lbl"), ".Lr5p_avg"}, __th_52)
			__th_54 := alCons([]any{alSym("v-movi0"), 0}, __th_53)
			__th_55 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_54)
			__th_56 := alCons([]any{alSym("lbl"), ".Lr5p_avglp"}, __th_55)
			__th_57 := alCons(xaR5aR2(3175088128, 1, 2), __th_56)
			__th_58 := alCons(xaR5aR2(3175088128, 2, 3), __th_57)
			__th_59 := alCons(xaR5aR3(1847591936, 0, 0, 2), __th_58)
			__th_60 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 1}, __th_59)
			__th_61 := alCons([]any{alSym("v-umov-s"), 12, 0, 0}, __th_60)
			__th_62 := xaR5aPngStPx(".Lr5p_avg4", ".Lr5p_avgn", ".Lr5p_avglp", __th_61)
			__th_63 := alCons([]any{alSym("mov-rr"), 0, 6}, __th_62)
			__th_64 := alCons([]any{alSym("b"), ".Lr5p_ret"}, __th_63)
			__th_65 := alCons([]any{alSym("lbl"), ".Lr5p_favg"}, __th_64)
			__th_66 := alCons([]any{alSym("v-movi0"), 0}, __th_65)
			__th_67 := alCons([]any{alSym("v-movi0"), 2}, __th_66)
			__th_68 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_67)
			__th_69 := alCons([]any{alSym("lbl"), ".Lr5p_favglp"}, __th_68)
			__th_70 := alCons(xaR5aR2(3175088128, 1, 2), __th_69)
			__th_71 := alCons(xaR5aR3(1847591936, 0, 0, 2), __th_70)
			__th_72 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 1}, __th_71)
			__th_73 := alCons([]any{alSym("v-umov-s"), 12, 0, 0}, __th_72)
			__th_74 := xaR5aPngStPx(".Lr5p_favg4", ".Lr5p_favgn", ".Lr5p_favglp", __th_73)
			__th_75 := alCons([]any{alSym("mov-rr"), 0, 6}, __th_74)
			__th_76 := alCons([]any{alSym("b"), ".Lr5p_ret"}, __th_75)
			__th_77 := alCons([]any{alSym("lbl"), ".Lr5p_paeth"}, __th_76)
			__th_78 := alCons([]any{alSym("v-movi0"), 0}, __th_77)
			__th_79 := alCons([]any{alSym("v-movi0"), 1}, __th_78)
			__th_80 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_79)
			__th_81 := alCons([]any{alSym("lbl"), ".Lr5p_plp"}, __th_80)
			__th_82 := alCons(xaR5aR2(3175088128, 2, 2), __th_81)
			__th_83 := alCons(xaR5aR2(3175088128, 3, 3), __th_82)
			__th_84 := alCons(xaR5aR2(789095424, 16, 2), __th_83)
			__th_85 := alCons(xaR5aR2(789095424, 17, 3), __th_84)
			__th_86 := alCons([]any{alSym("v-sub"), alSym("h8"), 4, 17, 1}, __th_85)
			__th_87 := alCons([]any{alSym("v-sub"), alSym("h8"), 5, 0, 1}, __th_86)
			__th_88 := alCons([]any{alSym("v-add"), alSym("h8"), 6, 4, 5}, __th_87)
			__th_89 := alCons(xaR5aR2(1314961408, 4, 4), __th_88)
			__th_90 := alCons(xaR5aR2(1314961408, 5, 5), __th_89)
			__th_91 := alCons(xaR5aR2(1314961408, 6, 6), __th_90)
			__th_92 := alCons([]any{alSym("v-smin"), alSym("h8"), 7, 4, 5}, __th_91)
			__th_93 := alCons([]any{alSym("v-smin"), alSym("h8"), 7, 7, 6}, __th_92)
			__th_94 := alCons([]any{alSym("v-cmeq"), alSym("h8"), 18, 4, 7}, __th_93)
			__th_95 := alCons([]any{alSym("v-cmeq"), alSym("h8"), 19, 5, 7}, __th_94)
			__th_96 := alCons([]any{alSym("v-bsl"), alSym("b16"), 19, 17, 1}, __th_95)
			__th_97 := alCons([]any{alSym("v-bsl"), alSym("b16"), 18, 0, 19}, __th_96)
			__th_98 := alCons([]any{alSym("v-add"), alSym("h8"), 18, 16, 18}, __th_97)
			__th_99 := alCons(xaR5aR2(237053952, 20, 18), __th_98)
			__th_100 := alCons(xaR5aR2(789095424, 0, 20), __th_99)
			__th_101 := alCons([]any{alSym("v-mov"), 1, 17}, __th_100)
			__th_102 := alCons([]any{alSym("v-umov-s"), 12, 20, 0}, __th_101)
			__th_103 := xaR5aPngStPx(".Lr5p_p4", ".Lr5p_pn", ".Lr5p_plp", __th_102)
			__th_104 := alCons([]any{alSym("mov-rr"), 0, 6}, __th_103)
			__th_105 := alCons([]any{alSym("b"), ".Lr5p_ret"}, __th_104)
			__th_106 := xaR5aPngBpp1Onto(__th_105)
			__th_107 := alCons([]any{alSym("lbl"), ".Lr5p_zero"}, __th_106)
			__th_108 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_107)
			__th_109 := alCons([]any{alSym("lbl"), ".Lr5p_ret"}, __th_108)
			__th_110 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_109)
			return alCons([]any{alSym("ret")}, __th_110)
		}(),
	)
}

// Split per-codec AArch64 NEON R5 leaves so single-codec mobile `.so`/`.dylib` builds only link their own NEON kernels.
// local
func xaR5aMediaExtIr(lbl any) any {
	return reverse(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("ubfm"), 15, 0, 12, 63}, __th_1)
			__th_3 := alCons([]any{alSym("ubfm"), 5, 0, 4, 7}, __th_2)
			__th_4 := alCons([]any{alSym("ubfm"), 0, 0, 0, 3}, __th_3)
			__th_5 := alCons([]any{alSym("cmp-i"), 0, 12}, __th_4)
			__th_6 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_i32u8"}, __th_5)
			__th_7 := alCons([]any{alSym("cmp-i"), 0, 7}, __th_6)
			__th_8 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_pal8_rgb"}, __th_7)
			__th_9 := alCons([]any{alSym("cmp-i"), 0, 8}, __th_8)
			__th_10 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_pal8_rgba"}, __th_9)
			__th_11 := alCons([]any{alSym("b"), ".Lr5a_ext_z"}, __th_10)
			__th_12 := xaR5aPngExtOnto(__th_11)
			__th_13 := alCons([]any{alSym("lbl"), ".Lr5a_ext_z"}, __th_12)
			__th_14 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_13)
			__th_15 := alCons([]any{alSym("lbl"), ".Lr5a_ext_r"}, __th_14)
			__th_16 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_15)
			return alCons([]any{alSym("ret")}, __th_16)
		}(),
	)
}

// local
func xaR5aInflateIr(lbl any) any {
	return reverse(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("ubfm"), 15, 0, 12, 63}, __th_1)
			__th_3 := alCons([]any{alSym("ubfm"), 5, 0, 4, 7}, __th_2)
			__th_4 := alCons([]any{alSym("ubfm"), 0, 0, 0, 3}, __th_3)
			__th_5 := xaR5aInflateOnto(__th_4)
			__th_6 := alCons([]any{alSym("lbl"), ".Lr5a_inf_r"}, __th_5)
			__th_7 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_6)
			return alCons([]any{alSym("ret")}, __th_7)
		}(),
	)
}

// local
func xaR5aColorIr(lbl any) any {
	return reverse(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("ubfm"), 15, 0, 12, 63}, __th_1)
			__th_3 := alCons([]any{alSym("ubfm"), 5, 0, 4, 7}, __th_2)
			__th_4 := alCons([]any{alSym("ubfm"), 0, 0, 0, 3}, __th_3)
			__th_5 := xaR5aColorOnto(__th_4)
			__th_6 := alCons([]any{alSym("lbl"), ".Lr5a_col_z"}, __th_5)
			__th_7 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_6)
			__th_8 := alCons([]any{alSym("lbl"), ".Lr5a_col_r"}, __th_7)
			__th_9 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_8)
			return alCons([]any{alSym("ret")}, __th_9)
		}(),
	)
}

// local
func xaR5aJdecIr(lbl any) any {
	return reverse(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("ubfm"), 15, 0, 12, 63}, __th_1)
			__th_3 := alCons([]any{alSym("ubfm"), 5, 0, 4, 7}, __th_2)
			__th_4 := alCons([]any{alSym("ubfm"), 0, 0, 0, 3}, __th_3)
			__th_5 := alCons([]any{alSym("cmp-i"), 5, 2}, __th_4)
			__th_6 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_jd_z"}, __th_5)
			__th_7 := xaR5aJdecRowOnto(__th_6)
			__th_8 := alCons([]any{alSym("lbl"), ".Lr5a_jd_z"}, __th_7)
			__th_9 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_8)
			__th_10 := alCons([]any{alSym("lbl"), ".Lr5a_jd_r"}, __th_9)
			__th_11 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_10)
			return alCons([]any{alSym("ret")}, __th_11)
		}(),
	)
}

// local
func xaR5aJencIr(lbl any) any {
	return reverse(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("ubfm"), 15, 0, 12, 63}, __th_1)
			__th_3 := alCons([]any{alSym("ubfm"), 5, 0, 4, 7}, __th_2)
			__th_4 := alCons([]any{alSym("ubfm"), 0, 0, 0, 3}, __th_3)
			__th_5 := alCons([]any{alSym("cmp-i"), 5, 0}, __th_4)
			__th_6 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_jenc_row"}, __th_5)
			__th_7 := alCons([]any{alSym("cmp-i"), 5, 1}, __th_6)
			__th_8 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_jenc_row"}, __th_7)
			__th_9 := alCons([]any{alSym("cmp-i"), 5, 11}, __th_8)
			__th_10 := alCons([]any{alSym("bcond"), "ne", ".Lr5a_je_z"}, __th_9)
			__th_11 := xaR5aJencRowOnto(__th_10)
			__th_12 := alCons([]any{alSym("lbl"), ".Lr5a_je_z"}, __th_11)
			__th_13 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_12)
			__th_14 := alCons([]any{alSym("lbl"), ".Lr5a_je_r"}, __th_13)
			__th_15 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_14)
			return alCons([]any{alSym("ret")}, __th_15)
		}(),
	)
}

// Emit NEON VP8L remaining serial modes 5, 6, 10 (uhadd) and 12, 13 (uxtl + sqxtun exact clamp).
// local
func xaR5aVp8lExtOnto(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".Lr5v_m5"}, __th_1)
	__th_3 := alCons([]any{alSym("mov-rr"), 0, 3}, __th_2)
	__th_4 := alCons([]any{alSym("sub-i"), 8, 1, 4}, __th_3)
	__th_5 := alCons(xaR5aR2(3175088128, 0, 8), __th_4)
	__th_6 := alCons([]any{alSym("lbl"), ".Lr5v_m5lp"}, __th_5)
	__th_7 := alCons([]any{alSym("add-i"), 8, 2, 8}, __th_6)
	__th_8 := alCons(xaR5aR2(3175088128, 1, 8), __th_7)
	__th_9 := alCons([]any{alSym("add-i"), 8, 2, 4}, __th_8)
	__th_10 := alCons(xaR5aR2(3175088128, 2, 8), __th_9)
	__th_11 := alCons(xaR5aR2(3175088128, 3, 1), __th_10)
	__th_12 := alCons(xaR5aR3(1847591936, 0, 0, 1), __th_11)
	__th_13 := alCons(xaR5aR3(1847591936, 0, 0, 2), __th_12)
	__th_14 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 3}, __th_13)
	__th_15 := alCons(xaR5aR2(3170893824, 0, 1), __th_14)
	__th_16 := alCons([]any{alSym("add-i"), 1, 1, 4}, __th_15)
	__th_17 := alCons([]any{alSym("add-i"), 2, 2, 4}, __th_16)
	__th_18 := alCons([]any{alSym("sub-i"), 3, 3, 1}, __th_17)
	__th_19 := alCons([]any{alSym("cbnz"), 3, ".Lr5v_m5lp"}, __th_18)
	__th_20 := alCons([]any{alSym("b"), ".Lr5v_ret"}, __th_19)
	__th_21 := alCons([]any{alSym("lbl"), ".Lr5v_m6"}, __th_20)
	__th_22 := alCons([]any{alSym("mov-rr"), 0, 3}, __th_21)
	__th_23 := alCons([]any{alSym("sub-i"), 8, 1, 4}, __th_22)
	__th_24 := alCons(xaR5aR2(3175088128, 0, 8), __th_23)
	__th_25 := alCons([]any{alSym("lbl"), ".Lr5v_m6lp"}, __th_24)
	__th_26 := alCons(xaR5aR2(3175088128, 1, 2), __th_25)
	__th_27 := alCons(xaR5aR2(3175088128, 3, 1), __th_26)
	__th_28 := alCons(xaR5aR3(1847591936, 0, 0, 1), __th_27)
	__th_29 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 3}, __th_28)
	__th_30 := alCons(xaR5aR2(3170893824, 0, 1), __th_29)
	__th_31 := alCons([]any{alSym("add-i"), 1, 1, 4}, __th_30)
	__th_32 := alCons([]any{alSym("add-i"), 2, 2, 4}, __th_31)
	__th_33 := alCons([]any{alSym("sub-i"), 3, 3, 1}, __th_32)
	__th_34 := alCons([]any{alSym("cbnz"), 3, ".Lr5v_m6lp"}, __th_33)
	__th_35 := alCons([]any{alSym("b"), ".Lr5v_ret"}, __th_34)
	__th_36 := alCons([]any{alSym("lbl"), ".Lr5v_m10"}, __th_35)
	__th_37 := alCons([]any{alSym("mov-rr"), 0, 3}, __th_36)
	__th_38 := alCons([]any{alSym("sub-i"), 8, 1, 4}, __th_37)
	__th_39 := alCons(xaR5aR2(3175088128, 0, 8), __th_38)
	__th_40 := alCons([]any{alSym("lbl"), ".Lr5v_m10lp"}, __th_39)
	__th_41 := alCons(xaR5aR2(3175088128, 1, 2), __th_40)
	__th_42 := alCons([]any{alSym("add-i"), 8, 2, 4}, __th_41)
	__th_43 := alCons(xaR5aR2(3175088128, 2, 8), __th_42)
	__th_44 := alCons([]any{alSym("add-i"), 8, 2, 8}, __th_43)
	__th_45 := alCons(xaR5aR2(3175088128, 4, 8), __th_44)
	__th_46 := alCons(xaR5aR2(3175088128, 3, 1), __th_45)
	__th_47 := alCons(xaR5aR3(1847591936, 0, 0, 1), __th_46)
	__th_48 := alCons(xaR5aR3(1847591936, 2, 2, 4), __th_47)
	__th_49 := alCons(xaR5aR3(1847591936, 0, 0, 2), __th_48)
	__th_50 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 3}, __th_49)
	__th_51 := alCons(xaR5aR2(3170893824, 0, 1), __th_50)
	__th_52 := alCons([]any{alSym("add-i"), 1, 1, 4}, __th_51)
	__th_53 := alCons([]any{alSym("add-i"), 2, 2, 4}, __th_52)
	__th_54 := alCons([]any{alSym("sub-i"), 3, 3, 1}, __th_53)
	__th_55 := alCons([]any{alSym("cbnz"), 3, ".Lr5v_m10lp"}, __th_54)
	__th_56 := alCons([]any{alSym("b"), ".Lr5v_ret"}, __th_55)
	__th_57 := alCons([]any{alSym("lbl"), ".Lr5v_m12"}, __th_56)
	__th_58 := alCons([]any{alSym("mov-rr"), 0, 3}, __th_57)
	__th_59 := alCons([]any{alSym("sub-i"), 8, 1, 4}, __th_58)
	__th_60 := alCons(xaR5aR2(3175088128, 0, 8), __th_59)
	__th_61 := alCons([]any{alSym("lbl"), ".Lr5v_m12lp"}, __th_60)
	__th_62 := alCons(xaR5aR2(3175088128, 1, 2), __th_61)
	__th_63 := alCons([]any{alSym("add-i"), 8, 2, 4}, __th_62)
	__th_64 := alCons(xaR5aR2(3175088128, 2, 8), __th_63)
	__th_65 := alCons(xaR5aR2(3175088128, 3, 1), __th_64)
	__th_66 := alCons(xaR5aR2(789095424, 0, 0), __th_65)
	__th_67 := alCons(xaR5aR2(789095424, 1, 1), __th_66)
	__th_68 := alCons(xaR5aR2(789095424, 2, 2), __th_67)
	__th_69 := alCons([]any{alSym("v-add"), alSym("h8"), 0, 0, 2}, __th_68)
	__th_70 := alCons([]any{alSym("v-sub"), alSym("h8"), 0, 0, 1}, __th_69)
	__th_71 := alCons(xaR5aR2(773924864, 0, 0), __th_70)
	__th_72 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 3}, __th_71)
	__th_73 := alCons(xaR5aR2(3170893824, 0, 1), __th_72)
	__th_74 := alCons([]any{alSym("add-i"), 1, 1, 4}, __th_73)
	__th_75 := alCons([]any{alSym("add-i"), 2, 2, 4}, __th_74)
	__th_76 := alCons([]any{alSym("sub-i"), 3, 3, 1}, __th_75)
	__th_77 := alCons([]any{alSym("cbnz"), 3, ".Lr5v_m12lp"}, __th_76)
	__th_78 := alCons([]any{alSym("b"), ".Lr5v_ret"}, __th_77)
	__th_79 := alCons([]any{alSym("lbl"), ".Lr5v_m13"}, __th_78)
	__th_80 := alCons([]any{alSym("mov-rr"), 0, 3}, __th_79)
	__th_81 := alCons([]any{alSym("sub-i"), 8, 1, 4}, __th_80)
	__th_82 := alCons(xaR5aR2(3175088128, 0, 8), __th_81)
	__th_83 := alCons([]any{alSym("lbl"), ".Lr5v_m13lp"}, __th_82)
	__th_84 := alCons(xaR5aR2(3175088128, 1, 2), __th_83)
	__th_85 := alCons([]any{alSym("add-i"), 8, 2, 4}, __th_84)
	__th_86 := alCons(xaR5aR2(3175088128, 2, 8), __th_85)
	__th_87 := alCons(xaR5aR2(3175088128, 3, 1), __th_86)
	__th_88 := alCons(xaR5aR3(1847591936, 0, 0, 2), __th_87)
	__th_89 := alCons(xaR5aR2(789095424, 0, 0), __th_88)
	__th_90 := alCons(xaR5aR2(789095424, 1, 1), __th_89)
	__th_91 := alCons([]any{alSym("v-sub"), alSym("h8"), 4, 0, 1}, __th_90)
	__th_92 := alCons([]any{alSym("v-ushr"), alSym("h8"), 5, 4, 15}, __th_91)
	__th_93 := alCons([]any{alSym("v-add"), alSym("h8"), 4, 4, 5}, __th_92)
	__th_94 := alCons([]any{alSym("v-sshr"), alSym("h8"), 4, 4, 1}, __th_93)
	__th_95 := alCons([]any{alSym("v-add"), alSym("h8"), 0, 0, 4}, __th_94)
	__th_96 := alCons(xaR5aR2(773924864, 0, 0), __th_95)
	__th_97 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 3}, __th_96)
	__th_98 := alCons(xaR5aR2(3170893824, 0, 1), __th_97)
	__th_99 := alCons([]any{alSym("add-i"), 1, 1, 4}, __th_98)
	__th_100 := alCons([]any{alSym("add-i"), 2, 2, 4}, __th_99)
	__th_101 := alCons([]any{alSym("sub-i"), 3, 3, 1}, __th_100)
	__th_102 := alCons([]any{alSym("cbnz"), 3, ".Lr5v_m13lp"}, __th_101)
	return alCons([]any{alSym("b"), ".Lr5v_ret"}, __th_102)
}

// Emit `rt_r5_vp8l_xform_hw(x0=opm, x1=dp, x2=pp, x3=px) -> x0=done`.
// NEON op 0 (SubtractGreen), parallel ops 2/3/4/8/9 (4px/iter), and ALL serial ops 1,5,6,7,10,11,12,13.
// local
func xaR5aVp8lXformIr(lbl any) any {
	a0 := func() any {
		__th_1 := []any{[]any{alSym("lbl"), lbl}}
		return alCons([]any{alSym("sub-i"), 31, 31, 16}, __th_1)
	}()
	return reverse(
		func() any {
			__th_1 := a0
			__th_2 := alCons([]any{alSym("ubfm"), 0, 0, 0, 7}, __th_1)
			__th_3 := alCons([]any{alSym("cmp-i"), 0, 0}, __th_2)
			__th_4 := alCons([]any{alSym("bcond"), "eq", ".Lr5v_g"}, __th_3)
			__th_5 := alCons([]any{alSym("cmp-i"), 0, 14}, __th_4)
			__th_6 := alCons([]any{alSym("bcond"), "eq", ".Lr5v_cc"}, __th_5)
			__th_7 := alCons([]any{alSym("cmp-i"), 0, 11}, __th_6)
			__th_8 := alCons([]any{alSym("bcond"), "eq", ".Lr5v_m11"}, __th_7)
			__th_9 := alCons([]any{alSym("cmp-i"), 0, 1}, __th_8)
			__th_10 := alCons([]any{alSym("bcond"), "eq", ".Lr5v_m1"}, __th_9)
			__th_11 := alCons([]any{alSym("cmp-i"), 0, 7}, __th_10)
			__th_12 := alCons([]any{alSym("bcond"), "eq", ".Lr5v_m7"}, __th_11)
			__th_13 := alCons([]any{alSym("cmp-i"), 0, 5}, __th_12)
			__th_14 := alCons([]any{alSym("bcond"), "eq", ".Lr5v_m5"}, __th_13)
			__th_15 := alCons([]any{alSym("cmp-i"), 0, 6}, __th_14)
			__th_16 := alCons([]any{alSym("bcond"), "eq", ".Lr5v_m6"}, __th_15)
			__th_17 := alCons([]any{alSym("cmp-i"), 0, 10}, __th_16)
			__th_18 := alCons([]any{alSym("bcond"), "eq", ".Lr5v_m10"}, __th_17)
			__th_19 := alCons([]any{alSym("cmp-i"), 0, 12}, __th_18)
			__th_20 := alCons([]any{alSym("bcond"), "eq", ".Lr5v_m12"}, __th_19)
			__th_21 := alCons([]any{alSym("cmp-i"), 0, 13}, __th_20)
			__th_22 := alCons([]any{alSym("bcond"), "eq", ".Lr5v_m13"}, __th_21)
			__th_23 := alCons([]any{alSym("cmp-i"), 0, 2}, __th_22)
			__th_24 := alCons([]any{alSym("bcond"), "eq", ".Lr5v_m2"}, __th_23)
			__th_25 := alCons([]any{alSym("cmp-i"), 0, 3}, __th_24)
			__th_26 := alCons([]any{alSym("bcond"), "eq", ".Lr5v_m3"}, __th_25)
			__th_27 := alCons([]any{alSym("cmp-i"), 0, 4}, __th_26)
			__th_28 := alCons([]any{alSym("bcond"), "eq", ".Lr5v_vec"}, __th_27)
			__th_29 := alCons([]any{alSym("cmp-i"), 0, 8}, __th_28)
			__th_30 := alCons([]any{alSym("bcond"), "eq", ".Lr5v_avg"}, __th_29)
			__th_31 := alCons([]any{alSym("cmp-i"), 0, 9}, __th_30)
			__th_32 := alCons([]any{alSym("bcond"), "eq", ".Lr5v_m9"}, __th_31)
			__th_33 := alCons([]any{alSym("b"), ".Lr5v_zero"}, __th_32)
			__th_34 := alCons([]any{alSym("lbl"), ".Lr5v_m2"}, __th_33)
			__th_35 := alCons([]any{alSym("add-i"), 2, 2, 4}, __th_34)
			__th_36 := alCons([]any{alSym("b"), ".Lr5v_vec"}, __th_35)
			__th_37 := alCons([]any{alSym("lbl"), ".Lr5v_m3"}, __th_36)
			__th_38 := alCons([]any{alSym("add-i"), 2, 2, 8}, __th_37)
			__th_39 := alCons([]any{alSym("b"), ".Lr5v_vec"}, __th_38)
			__th_40 := alCons([]any{alSym("lbl"), ".Lr5v_m9"}, __th_39)
			__th_41 := alCons([]any{alSym("add-i"), 2, 2, 4}, __th_40)
			__th_42 := alCons([]any{alSym("b"), ".Lr5v_avg"}, __th_41)
			__th_43 := alCons([]any{alSym("lbl"), ".Lr5v_g"}, __th_42)
			__th_44 := alCons([]any{alSym("cmp-i"), 3, 4}, __th_43)
			__th_45 := alCons([]any{alSym("bcond"), "lo", ".Lr5v_zero"}, __th_44)
			__th_46 := alCons([]any{alSym("movz"), 5, 65281, 0}, __th_45)
			__th_47 := alCons([]any{alSym("movk"), 5, 65281, 1}, __th_46)
			__th_48 := alCons([]any{alSym("movk"), 5, 65285, 2}, __th_47)
			__th_49 := alCons([]any{alSym("movk"), 5, 65285, 3}, __th_48)
			__th_50 := alCons([]any{alSym("movz"), 6, 65289, 0}, __th_49)
			__th_51 := alCons([]any{alSym("movk"), 6, 65289, 1}, __th_50)
			__th_52 := alCons([]any{alSym("movk"), 6, 65293, 2}, __th_51)
			__th_53 := alCons([]any{alSym("movk"), 6, 65293, 3}, __th_52)
			__th_54 := alCons([]any{alSym("str-x"), 5, 31, 0}, __th_53)
			__th_55 := alCons([]any{alSym("str-x"), 6, 31, 8}, __th_54)
			__th_56 := alCons([]any{alSym("ldr-q"), 2, 31, 0}, __th_55)
			__th_57 := alCons([]any{alSym("ubfm"), 7, 3, 2, 63}, __th_56)
			__th_58 := alCons([]any{alSym("ubfm"), 7, 7, 62, 61}, __th_57)
			__th_59 := alCons([]any{alSym("mov-rr"), 0, 7}, __th_58)
			__th_60 := alCons([]any{alSym("lbl"), ".Lr5v_glp"}, __th_59)
			__th_61 := alCons([]any{alSym("ldr-q"), 0, 1, 0}, __th_60)
			__th_62 := alCons(xaR5aR3(1308622848, 1, 0, 2), __th_61)
			__th_63 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 1}, __th_62)
			__th_64 := alCons(xaR5aR2(1015088128, 0, 1), __th_63)
			__th_65 := alCons([]any{alSym("sub-i"), 7, 7, 4}, __th_64)
			__th_66 := alCons([]any{alSym("cbnz"), 7, ".Lr5v_glp"}, __th_65)
			__th_67 := alCons([]any{alSym("b"), ".Lr5v_ret"}, __th_66)
			__th_68 := alCons([]any{alSym("lbl"), ".Lr5v_cc"}, __th_67)
			__th_69 := alCons([]any{alSym("cmp-i"), 3, 4}, __th_68)
			__th_70 := alCons([]any{alSym("bcond"), "lo", ".Lr5v_zero"}, __th_69)
			__th_71 := alCons([]any{alSym("ldr-b"), 5, 2, 0}, __th_70)
			__th_72 := alCons([]any{alSym("sbfm"), 5, 5, 0, 7}, __th_71)
			__th_73 := alCons([]any{alSym("ubfm"), 5, 5, 0, 15}, __th_72)
			__th_74 := alCons(xaR5aR2(1308888064, 3, 5), __th_73)
			__th_75 := alCons([]any{alSym("ldr-b"), 5, 2, 1}, __th_74)
			__th_76 := alCons([]any{alSym("sbfm"), 5, 5, 0, 7}, __th_75)
			__th_77 := alCons([]any{alSym("ubfm"), 5, 5, 0, 15}, __th_76)
			__th_78 := alCons(xaR5aR2(1308888064, 4, 5), __th_77)
			__th_79 := alCons([]any{alSym("ldr-b"), 5, 2, 2}, __th_78)
			__th_80 := alCons([]any{alSym("sbfm"), 5, 5, 0, 7}, __th_79)
			__th_81 := alCons([]any{alSym("ubfm"), 5, 5, 0, 15}, __th_80)
			__th_82 := alCons(xaR5aR2(1308888064, 5, 5), __th_81)
			__th_83 := alCons([]any{alSym("movz"), 5, 255, 1}, __th_82)
			__th_84 := alCons(xaR5aR2(1308888064, 6, 5), __th_83)
			__th_85 := alCons([]any{alSym("movz"), 5, 255, 0}, __th_84)
			__th_86 := alCons(xaR5aR2(1308888064, 7, 5), __th_85)
			__th_87 := alCons([]any{alSym("ubfm"), 7, 3, 2, 63}, __th_86)
			__th_88 := alCons([]any{alSym("ubfm"), 7, 7, 62, 61}, __th_87)
			__th_89 := alCons([]any{alSym("mov-rr"), 0, 7}, __th_88)
			__th_90 := alCons([]any{alSym("lbl"), ".Lr5v_cclp"}, __th_89)
			__th_91 := alCons([]any{alSym("ldr-q"), 0, 1, 0}, __th_90)
			__th_92 := alCons(xaR5aR2(1326973952, 1, 0), __th_91)
			__th_93 := alCons(xaR5aR3(1314954240, 2, 1, 3), __th_92)
			__th_94 := alCons(xaR5aR2(1327170560, 2, 2), __th_93)
			__th_95 := alCons(xaR5aR2(1328567296, 2, 2), __th_94)
			__th_96 := alCons(xaR5aR3(1310727168, 2, 2, 6), __th_95)
			__th_97 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 2}, __th_96)
			__th_98 := alCons(xaR5aR3(1314954240, 1, 1, 4), __th_97)
			__th_99 := alCons(xaR5aR2(1327170560, 1, 1), __th_98)
			__th_100 := alCons(xaR5aR2(1326994432, 2, 0), __th_99)
			__th_101 := alCons(xaR5aR2(1326973952, 2, 2), __th_100)
			__th_102 := alCons(xaR5aR2(1865417728, 2, 2), __th_101)
			__th_103 := alCons(xaR5aR3(1314954240, 2, 2, 5), __th_102)
			__th_104 := alCons(xaR5aR2(1327170560, 2, 2), __th_103)
			__th_105 := alCons(xaR5aR3(1314948096, 1, 1, 2), __th_104)
			__th_106 := alCons(xaR5aR3(1310727168, 1, 1, 7), __th_105)
			__th_107 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 1}, __th_106)
			__th_108 := alCons(xaR5aR2(1015088128, 0, 1), __th_107)
			__th_109 := alCons([]any{alSym("sub-i"), 7, 7, 4}, __th_108)
			__th_110 := alCons([]any{alSym("cbnz"), 7, ".Lr5v_cclp"}, __th_109)
			__th_111 := alCons([]any{alSym("b"), ".Lr5v_ret"}, __th_110)
			__th_112 := alCons([]any{alSym("lbl"), ".Lr5v_vec"}, __th_111)
			__th_113 := alCons([]any{alSym("cmp-i"), 3, 4}, __th_112)
			__th_114 := alCons([]any{alSym("bcond"), "lo", ".Lr5v_zero"}, __th_113)
			__th_115 := alCons([]any{alSym("ubfm"), 7, 3, 2, 63}, __th_114)
			__th_116 := alCons([]any{alSym("ubfm"), 7, 7, 62, 61}, __th_115)
			__th_117 := alCons([]any{alSym("mov-rr"), 0, 7}, __th_116)
			__th_118 := alCons([]any{alSym("lbl"), ".Lr5v_veclp"}, __th_117)
			__th_119 := alCons([]any{alSym("ldr-q"), 0, 1, 0}, __th_118)
			__th_120 := alCons(xaR5aR2(1019282432, 1, 2), __th_119)
			__th_121 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 1}, __th_120)
			__th_122 := alCons(xaR5aR2(1015088128, 0, 1), __th_121)
			__th_123 := alCons([]any{alSym("sub-i"), 7, 7, 4}, __th_122)
			__th_124 := alCons([]any{alSym("cbnz"), 7, ".Lr5v_veclp"}, __th_123)
			__th_125 := alCons([]any{alSym("b"), ".Lr5v_ret"}, __th_124)
			__th_126 := alCons([]any{alSym("lbl"), ".Lr5v_avg"}, __th_125)
			__th_127 := alCons([]any{alSym("cmp-i"), 3, 4}, __th_126)
			__th_128 := alCons([]any{alSym("bcond"), "lo", ".Lr5v_zero"}, __th_127)
			__th_129 := alCons([]any{alSym("ubfm"), 7, 3, 2, 63}, __th_128)
			__th_130 := alCons([]any{alSym("ubfm"), 7, 7, 62, 61}, __th_129)
			__th_131 := alCons([]any{alSym("mov-rr"), 0, 7}, __th_130)
			__th_132 := alCons([]any{alSym("lbl"), ".Lr5v_avglp"}, __th_131)
			__th_133 := alCons([]any{alSym("ldr-q"), 0, 1, 0}, __th_132)
			__th_134 := alCons([]any{alSym("ldr-q"), 1, 2, 0}, __th_133)
			__th_135 := alCons([]any{alSym("ldur-q"), 2, 2, 4}, __th_134)
			__th_136 := alCons(xaR5aR3(1847591936, 1, 1, 2), __th_135)
			__th_137 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 1}, __th_136)
			__th_138 := alCons(xaR5aR2(1015088128, 0, 1), __th_137)
			__th_139 := alCons([]any{alSym("add-i"), 2, 2, 16}, __th_138)
			__th_140 := alCons([]any{alSym("sub-i"), 7, 7, 4}, __th_139)
			__th_141 := alCons([]any{alSym("cbnz"), 7, ".Lr5v_avglp"}, __th_140)
			__th_142 := alCons([]any{alSym("b"), ".Lr5v_ret"}, __th_141)
			__th_143 := alCons([]any{alSym("lbl"), ".Lr5v_m11"}, __th_142)
			__th_144 := alCons([]any{alSym("mov-rr"), 0, 3}, __th_143)
			__th_145 := alCons([]any{alSym("sub-i"), 8, 1, 4}, __th_144)
			__th_146 := alCons(xaR5aR2(3175088128, 0, 8), __th_145)
			__th_147 := alCons([]any{alSym("lbl"), ".Lr5v_m11lp"}, __th_146)
			__th_148 := alCons(xaR5aR2(3175088128, 1, 2), __th_147)
			__th_149 := alCons([]any{alSym("add-i"), 8, 2, 4}, __th_148)
			__th_150 := alCons(xaR5aR2(3175088128, 2, 8), __th_149)
			__th_151 := alCons(xaR5aR2(3175088128, 3, 1), __th_150)
			__th_152 := alCons(xaR5aR3(1847620608, 4, 2, 1), __th_151)
			__th_153 := alCons(xaR5aR2(774912000, 4, 4), __th_152)
			__th_154 := alCons([]any{alSym("v-umov-s"), 9, 4, 0}, __th_153)
			__th_155 := alCons(xaR5aR3(1847620608, 5, 0, 1), __th_154)
			__th_156 := alCons(xaR5aR2(774912000, 5, 5), __th_155)
			__th_157 := alCons([]any{alSym("v-umov-s"), 10, 5, 0}, __th_156)
			__th_158 := alCons([]any{alSym("cmp-r"), 9, 10}, __th_157)
			__th_159 := alCons([]any{alSym("bcond"), "lo", ".Lr5v_m11l"}, __th_158)
			__th_160 := alCons([]any{alSym("v-mov"), 0, 2}, __th_159)
			__th_161 := alCons([]any{alSym("lbl"), ".Lr5v_m11l"}, __th_160)
			__th_162 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 3}, __th_161)
			__th_163 := alCons(xaR5aR2(3170893824, 0, 1), __th_162)
			__th_164 := alCons([]any{alSym("add-i"), 1, 1, 4}, __th_163)
			__th_165 := alCons([]any{alSym("add-i"), 2, 2, 4}, __th_164)
			__th_166 := alCons([]any{alSym("sub-i"), 3, 3, 1}, __th_165)
			__th_167 := alCons([]any{alSym("cbnz"), 3, ".Lr5v_m11lp"}, __th_166)
			__th_168 := alCons([]any{alSym("b"), ".Lr5v_ret"}, __th_167)
			__th_169 := alCons([]any{alSym("lbl"), ".Lr5v_m1"}, __th_168)
			__th_170 := alCons([]any{alSym("mov-rr"), 0, 3}, __th_169)
			__th_171 := alCons([]any{alSym("sub-i"), 8, 1, 4}, __th_170)
			__th_172 := alCons(xaR5aR2(3175088128, 0, 8), __th_171)
			__th_173 := alCons([]any{alSym("lbl"), ".Lr5v_m1lp"}, __th_172)
			__th_174 := alCons(xaR5aR2(3175088128, 1, 1), __th_173)
			__th_175 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 1}, __th_174)
			__th_176 := alCons(xaR5aR2(3170893824, 0, 1), __th_175)
			__th_177 := alCons([]any{alSym("add-i"), 1, 1, 4}, __th_176)
			__th_178 := alCons([]any{alSym("sub-i"), 3, 3, 1}, __th_177)
			__th_179 := alCons([]any{alSym("cbnz"), 3, ".Lr5v_m1lp"}, __th_178)
			__th_180 := alCons([]any{alSym("b"), ".Lr5v_ret"}, __th_179)
			__th_181 := alCons([]any{alSym("lbl"), ".Lr5v_m7"}, __th_180)
			__th_182 := alCons([]any{alSym("mov-rr"), 0, 3}, __th_181)
			__th_183 := alCons([]any{alSym("sub-i"), 8, 1, 4}, __th_182)
			__th_184 := alCons(xaR5aR2(3175088128, 0, 8), __th_183)
			__th_185 := alCons([]any{alSym("lbl"), ".Lr5v_m7lp"}, __th_184)
			__th_186 := alCons([]any{alSym("add-i"), 8, 2, 4}, __th_185)
			__th_187 := alCons(xaR5aR2(3175088128, 1, 8), __th_186)
			__th_188 := alCons(xaR5aR2(3175088128, 2, 1), __th_187)
			__th_189 := alCons(xaR5aR3(1847591936, 0, 0, 1), __th_188)
			__th_190 := alCons([]any{alSym("v-add"), alSym("b16"), 0, 0, 2}, __th_189)
			__th_191 := alCons(xaR5aR2(3170893824, 0, 1), __th_190)
			__th_192 := alCons([]any{alSym("add-i"), 1, 1, 4}, __th_191)
			__th_193 := alCons([]any{alSym("add-i"), 2, 2, 4}, __th_192)
			__th_194 := alCons([]any{alSym("sub-i"), 3, 3, 1}, __th_193)
			__th_195 := alCons([]any{alSym("cbnz"), 3, ".Lr5v_m7lp"}, __th_194)
			__th_196 := alCons([]any{alSym("b"), ".Lr5v_ret"}, __th_195)
			__th_197 := xaR5aVp8lExtOnto(__th_196)
			__th_198 := alCons([]any{alSym("lbl"), ".Lr5v_zero"}, __th_197)
			__th_199 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_198)
			__th_200 := alCons([]any{alSym("lbl"), ".Lr5v_ret"}, __th_199)
			__th_201 := alCons([]any{alSym("add-i"), 31, 31, 16}, __th_200)
			__th_202 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_201)
			return alCons([]any{alSym("ret")}, __th_202)
		}(),
	)
}

// Emit `rt_r5_idct8x8_hw(x0=dp, x1=stride4, x2=cp, x3=mode) -> x0=1` (or `x0=0` if any |c| > 1023).
// Uses 4-col NEON v-mul/v-mla in s4 (zero 16-bit pre-adds!) with exact Loeffler dot-product matrix.
// local
func xaR5aIdct8x8Ir(lbl any) any {
	a0 := func() any {
		__th_1 := []any{[]any{alSym("lbl"), lbl}}
		__th_2 := alCons([]any{alSym("sub-i"), 31, 31, 512}, __th_1)
		__th_3 := alCons([]any{alSym("add-i"), 4, 31, 256}, __th_2)
		__th_4 := alCons([]any{alSym("mov-rr"), 5, 2}, __th_3)
		__th_5 := alCons([]any{alSym("movz"), 6, 64, 0}, __th_4)
		__th_6 := alCons([]any{alSym("movz"), 8, 0, 0}, __th_5)
		__th_7 := alCons([]any{alSym("lbl"), ".Lr5i_ld"}, __th_6)
		__th_8 := alCons([]any{alSym("ldr-x"), 7, 5, 0}, __th_7)
		__th_9 := alCons([]any{alSym("add-i"), 9, 7, 1024}, __th_8)
		__th_10 := alCons([]any{alSym("orr-r"), 8, 8, 9}, __th_9)
		__th_11 := alCons([]any{alSym("str-w"), 7, 4, 0}, __th_10)
		__th_12 := alCons([]any{alSym("add-i"), 5, 5, 8}, __th_11)
		__th_13 := alCons([]any{alSym("add-i"), 4, 4, 4}, __th_12)
		__th_14 := alCons([]any{alSym("sub-i"), 6, 6, 1}, __th_13)
		__th_15 := alCons([]any{alSym("cbnz"), 6, ".Lr5i_ld"}, __th_14)
		__th_16 := alCons([]any{alSym("ubfm"), 8, 8, 11, 63}, __th_15)
		return alCons([]any{alSym("cbnz"), 8, ".Lr5i_fail"}, __th_16)
	}()
	a1 := xaR5aIdctPassOnto(a0, ".Lr5i_p1", 256, 0, 1024, 11)
	a2 := func() any {
		__th_1 := a1
		__th_2 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_1)
		__th_3 := alCons([]any{alSym("lbl"), ".Lr5i_tr"}, __th_2)
		__th_4 := alCons([]any{alSym("ubfm"), 7, 6, 3, 5}, __th_3)
		__th_5 := alCons([]any{alSym("ubfm"), 8, 6, 0, 2}, __th_4)
		__th_6 := alCons([]any{alSym("ubfm"), 9, 6, 62, 61}, __th_5)
		__th_7 := alCons([]any{alSym("add-i"), 10, 31, 0}, __th_6)
		__th_8 := alCons([]any{alSym("add-r"), 10, 10, 9}, __th_7)
		__th_9 := alCons([]any{alSym("ldr-w"), 11, 10, 0}, __th_8)
		__th_10 := alCons([]any{alSym("ubfm"), 12, 8, 61, 60}, __th_9)
		__th_11 := alCons([]any{alSym("add-r"), 12, 12, 7}, __th_10)
		__th_12 := alCons([]any{alSym("ubfm"), 12, 12, 62, 61}, __th_11)
		__th_13 := alCons([]any{alSym("add-i"), 10, 31, 256}, __th_12)
		__th_14 := alCons([]any{alSym("add-r"), 10, 10, 12}, __th_13)
		__th_15 := alCons([]any{alSym("str-w"), 11, 10, 0}, __th_14)
		__th_16 := alCons([]any{alSym("add-i"), 6, 6, 1}, __th_15)
		__th_17 := alCons([]any{alSym("cmp-i"), 6, 64}, __th_16)
		return alCons([]any{alSym("bcond"), "lo", ".Lr5i_tr"}, __th_17)
	}()
	a3 := xaR5aIdctPassOnto(a2, ".Lr5i_p2", 256, 0, 131072, 18)
	return reverse(
		func() any {
			__th_1 := a3
			__th_2 := alCons([]any{alSym("ubfm"), 1, 1, 62, 61}, __th_1)
			__th_3 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_2)
			__th_4 := alCons([]any{alSym("lbl"), ".Lr5i_st"}, __th_3)
			__th_5 := alCons([]any{alSym("movz"), 7, 0, 0}, __th_4)
			__th_6 := alCons([]any{alSym("lbl"), ".Lr5i_stc"}, __th_5)
			__th_7 := alCons([]any{alSym("ubfm"), 8, 7, 61, 60}, __th_6)
			__th_8 := alCons([]any{alSym("add-r"), 8, 8, 6}, __th_7)
			__th_9 := alCons([]any{alSym("ubfm"), 8, 8, 62, 61}, __th_8)
			__th_10 := alCons([]any{alSym("add-i"), 9, 31, 0}, __th_9)
			__th_11 := alCons([]any{alSym("add-r"), 9, 9, 8}, __th_10)
			__th_12 := alCons([]any{alSym("ldr-w"), 10, 9, 0}, __th_11)
			__th_13 := alCons([]any{alSym("sbfm"), 10, 10, 0, 31}, __th_12)
			__th_14 := alCons([]any{alSym("add-i"), 10, 10, 128}, __th_13)
			__th_15 := alCons([]any{alSym("cmp-i"), 10, 0}, __th_14)
			__th_16 := alCons([]any{alSym("bcond"), "ge", ".Lr5i_hi"}, __th_15)
			__th_17 := alCons([]any{alSym("movz"), 10, 0, 0}, __th_16)
			__th_18 := alCons([]any{alSym("lbl"), ".Lr5i_hi"}, __th_17)
			__th_19 := alCons([]any{alSym("cmp-i"), 10, 255}, __th_18)
			__th_20 := alCons([]any{alSym("bcond"), "le", ".Lr5i_ok"}, __th_19)
			__th_21 := alCons([]any{alSym("movz"), 10, 255, 0}, __th_20)
			__th_22 := alCons([]any{alSym("lbl"), ".Lr5i_ok"}, __th_21)
			__th_23 := alCons([]any{alSym("add-r"), 11, 0, 7}, __th_22)
			__th_24 := alCons([]any{alSym("str-b"), 10, 11, 0}, __th_23)
			__th_25 := alCons([]any{alSym("add-i"), 7, 7, 1}, __th_24)
			__th_26 := alCons([]any{alSym("cmp-i"), 7, 8}, __th_25)
			__th_27 := alCons([]any{alSym("bcond"), "lo", ".Lr5i_stc"}, __th_26)
			__th_28 := alCons([]any{alSym("add-r"), 0, 0, 1}, __th_27)
			__th_29 := alCons([]any{alSym("add-i"), 6, 6, 1}, __th_28)
			__th_30 := alCons([]any{alSym("cmp-i"), 6, 8}, __th_29)
			__th_31 := alCons([]any{alSym("bcond"), "lo", ".Lr5i_st"}, __th_30)
			__th_32 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_31)
			__th_33 := alCons([]any{alSym("b"), ".Lr5i_ret"}, __th_32)
			__th_34 := alCons([]any{alSym("lbl"), ".Lr5i_fail"}, __th_33)
			__th_35 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_34)
			__th_36 := alCons([]any{alSym("lbl"), ".Lr5i_ret"}, __th_35)
			__th_37 := alCons([]any{alSym("add-i"), 31, 31, 512}, __th_36)
			__th_38 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_37)
			return alCons([]any{alSym("ret")}, __th_38)
		}(),
	)
}

// Helper: load signed 16-bit immediate c into GPR x14 and broadcast to NEON v28.4s.
// local
func xaR5aDupS4(vreg any, c any, acc any) any {
	a0 := func() any { if (c >= 0) { return alCons([]any{alSym("movz"), 14, c, 0}, acc) }; return alCons([]any{alSym("movn"), 14, ((0 - c) - 1), 0}, acc) }()
	return alCons(xaR5aR2(1308888064, vreg, 14), a0)
}

// Helper: compute 4-term s4 dot product dst = c0*r0 + c1*r1 + c2*r2 + c3*r3 (uses v28, x14).
// local
func xaR5aS4Dot4(acc any, dst any, r0 any, c0 any, r1 any, c1 any, r2 any, c2 any, r3 any, c3 any) any {
	__th_1 := acc
	__th_2 := xaR5aDupS4(28, c0, __th_1)
	__th_3 := alCons([]any{alSym("v-mul"), alSym("s4"), dst, r0, 28}, __th_2)
	__th_4 := xaR5aDupS4(28, c1, __th_3)
	__th_5 := alCons([]any{alSym("v-mla"), alSym("s4"), dst, r1, 28}, __th_4)
	__th_6 := xaR5aDupS4(28, c2, __th_5)
	__th_7 := alCons([]any{alSym("v-mla"), alSym("s4"), dst, r2, 28}, __th_6)
	__th_8 := xaR5aDupS4(28, c3, __th_7)
	return alCons([]any{alSym("v-mla"), alSym("s4"), dst, r3, 28}, __th_8)
}

// Emit one NEON 8-col (2 x 4-col) exact s4 IDCT pass from [sp+in-off] to [sp+out-off] with (bias, shift).
// Uses ARMv8 sshr.4s (0x4F200400 | (32-shift)<<16) for exact arithmetic right shift!
// local
func xaR5aIdctPassOnto(acc any, pfx any, inOff any, outOff any, bias any, shift any) any {
	sshrBase := (1327498240 | alWrap(alShl(alWrap((32 - shift)), 16)))
	lhead := alCat(pfx, "_h")
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_1)
		__th_3 := alCons([]any{alSym("lbl"), lhead}, __th_2)
		__th_4 := alCons([]any{alSym("add-i"), 7, 31, inOff}, __th_3)
		__th_5 := alCons([]any{alSym("add-r"), 7, 7, 6}, __th_4)
		__th_6 := alCons([]any{alSym("ldr-q"), 0, 7, 0}, __th_5)
		__th_7 := alCons([]any{alSym("ldr-q"), 1, 7, 32}, __th_6)
		__th_8 := alCons([]any{alSym("ldr-q"), 2, 7, 64}, __th_7)
		__th_9 := alCons([]any{alSym("ldr-q"), 3, 7, 96}, __th_8)
		__th_10 := alCons([]any{alSym("ldr-q"), 4, 7, 128}, __th_9)
		__th_11 := alCons([]any{alSym("ldr-q"), 5, 7, 160}, __th_10)
		__th_12 := alCons([]any{alSym("ldr-q"), 6, 7, 192}, __th_11)
		__th_13 := alCons([]any{alSym("ldr-q"), 7, 7, 224}, __th_12)
		__th_14 := alCons([]any{alSym("v-add"), alSym("s4"), 16, 0, 4}, __th_13)
		__th_15 := alCons([]any{alSym("v-sub"), alSym("s4"), 17, 0, 4}, __th_14)
		__th_16 := xaR5aDupS4(28, 8192, __th_15)
		__th_17 := alCons([]any{alSym("v-mul"), alSym("s4"), 16, 16, 28}, __th_16)
		__th_18 := alCons([]any{alSym("v-mul"), alSym("s4"), 17, 17, 28}, __th_17)
		__th_19 := xaR5aDupS4(28, 4433, __th_18)
		__th_20 := alCons([]any{alSym("v-mul"), alSym("s4"), 18, 2, 28}, __th_19)
		__th_21 := alCons([]any{alSym("v-mul"), alSym("s4"), 19, 6, 28}, __th_20)
		__th_22 := xaR5aDupS4(28, -10704, __th_21)
		__th_23 := alCons([]any{alSym("v-mla"), alSym("s4"), 18, 6, 28}, __th_22)
		__th_24 := xaR5aDupS4(28, 10703, __th_23)
		__th_25 := alCons([]any{alSym("v-mla"), alSym("s4"), 19, 2, 28}, __th_24)
		__th_26 := alCons([]any{alSym("v-add"), alSym("s4"), 20, 16, 19}, __th_25)
		__th_27 := alCons([]any{alSym("v-sub"), alSym("s4"), 21, 16, 19}, __th_26)
		__th_28 := alCons([]any{alSym("v-add"), alSym("s4"), 22, 17, 18}, __th_27)
		return alCons([]any{alSym("v-sub"), alSym("s4"), 23, 17, 18}, __th_28)
	}()
	a1 := xaR5aS4Dot4(a0, 24, 7, -11363, 5, 9633, 3, -6436, 1, 2260)
	a2 := xaR5aS4Dot4(a1, 25, 7, 9633, 5, 2261, 3, -11362, 1, 6437)
	a3 := xaR5aS4Dot4(a2, 26, 7, -6436, 5, -11362, 3, -2259, 1, 9633)
	a4 := xaR5aS4Dot4(a3, 27, 7, 2260, 5, 6437, 3, 9633, 1, 11363)
	a5 := func() any {
		b0 := func() any { if (bias <= 65535) { return alCons([]any{alSym("movz"), 14, bias, 0}, a4) }; return alCons([]any{alSym("movz"), 14, alShr(bias, 16), 1}, a4) }()
		__th_1 := b0
		__th_2 := alCons(xaR5aR2(1308888064, 28, 14), __th_1)
		__th_3 := alCons([]any{alSym("v-add"), alSym("s4"), 20, 20, 28}, __th_2)
		__th_4 := alCons([]any{alSym("v-add"), alSym("s4"), 21, 21, 28}, __th_3)
		__th_5 := alCons([]any{alSym("v-add"), alSym("s4"), 22, 22, 28}, __th_4)
		return alCons([]any{alSym("v-add"), alSym("s4"), 23, 23, 28}, __th_5)
	}()
	__th_1 := a5
	__th_2 := alCons([]any{alSym("add-i"), 7, 31, outOff}, __th_1)
	__th_3 := alCons([]any{alSym("add-r"), 7, 7, 6}, __th_2)
	__th_4 := alCons([]any{alSym("v-add"), alSym("s4"), 0, 20, 27}, __th_3)
	__th_5 := alCons(xaR5aR2(sshrBase, 0, 0), __th_4)
	__th_6 := alCons([]any{alSym("str-q"), 0, 7, 0}, __th_5)
	__th_7 := alCons([]any{alSym("v-sub"), alSym("s4"), 0, 20, 27}, __th_6)
	__th_8 := alCons(xaR5aR2(sshrBase, 0, 0), __th_7)
	__th_9 := alCons([]any{alSym("str-q"), 0, 7, 224}, __th_8)
	__th_10 := alCons([]any{alSym("v-add"), alSym("s4"), 0, 22, 26}, __th_9)
	__th_11 := alCons(xaR5aR2(sshrBase, 0, 0), __th_10)
	__th_12 := alCons([]any{alSym("str-q"), 0, 7, 32}, __th_11)
	__th_13 := alCons([]any{alSym("v-sub"), alSym("s4"), 0, 22, 26}, __th_12)
	__th_14 := alCons(xaR5aR2(sshrBase, 0, 0), __th_13)
	__th_15 := alCons([]any{alSym("str-q"), 0, 7, 192}, __th_14)
	__th_16 := alCons([]any{alSym("v-add"), alSym("s4"), 0, 23, 25}, __th_15)
	__th_17 := alCons(xaR5aR2(sshrBase, 0, 0), __th_16)
	__th_18 := alCons([]any{alSym("str-q"), 0, 7, 64}, __th_17)
	__th_19 := alCons([]any{alSym("v-sub"), alSym("s4"), 0, 23, 25}, __th_18)
	__th_20 := alCons(xaR5aR2(sshrBase, 0, 0), __th_19)
	__th_21 := alCons([]any{alSym("str-q"), 0, 7, 160}, __th_20)
	__th_22 := alCons([]any{alSym("v-add"), alSym("s4"), 0, 21, 24}, __th_21)
	__th_23 := alCons(xaR5aR2(sshrBase, 0, 0), __th_22)
	__th_24 := alCons([]any{alSym("str-q"), 0, 7, 96}, __th_23)
	__th_25 := alCons([]any{alSym("v-sub"), alSym("s4"), 0, 21, 24}, __th_24)
	__th_26 := alCons(xaR5aR2(sshrBase, 0, 0), __th_25)
	__th_27 := alCons([]any{alSym("str-q"), 0, 7, 128}, __th_26)
	__th_28 := alCons([]any{alSym("add-i"), 6, 6, 16}, __th_27)
	__th_29 := alCons([]any{alSym("cmp-i"), 6, 32}, __th_28)
	return alCons([]any{alSym("bcond"), "lo", lhead}, __th_29)
}

// Emit one NEON 8-col (2 x 4-col) exact s4 FDCT pass from [sp+in-off] to [sp+out-off] (Pass 1 when p2=nil, Pass 2 when p2=t).
// local
func xaR5aFdctPassOnto(acc any, pfx any, inOff any, outOff any, p2 any) any {
	bias := func() any { if alTruthy(p2) { return 16384 }; return 1024 }()
	sh := func() any { if alTruthy(p2) { return 15 }; return 11 }()
	sshrAc := (1327498240 | alWrap(alShl(alWrap((32 - sh)), 16)))
	sshr2 := (1327498240 | alWrap(alShl(30, 16)))
	shl2 := (1327518720 | alWrap(alShl(2, 16)))
	lhead := alCat(pfx, "_h")
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_1)
		__th_3 := alCons([]any{alSym("lbl"), lhead}, __th_2)
		__th_4 := alCons([]any{alSym("add-i"), 7, 31, inOff}, __th_3)
		__th_5 := alCons([]any{alSym("add-r"), 7, 7, 6}, __th_4)
		__th_6 := alCons([]any{alSym("ldr-q"), 0, 7, 0}, __th_5)
		__th_7 := alCons([]any{alSym("ldr-q"), 1, 7, 32}, __th_6)
		__th_8 := alCons([]any{alSym("ldr-q"), 2, 7, 64}, __th_7)
		__th_9 := alCons([]any{alSym("ldr-q"), 3, 7, 96}, __th_8)
		__th_10 := alCons([]any{alSym("ldr-q"), 4, 7, 128}, __th_9)
		__th_11 := alCons([]any{alSym("ldr-q"), 5, 7, 160}, __th_10)
		__th_12 := alCons([]any{alSym("ldr-q"), 6, 7, 192}, __th_11)
		__th_13 := alCons([]any{alSym("ldr-q"), 7, 7, 224}, __th_12)
		__th_14 := alCons([]any{alSym("v-add"), alSym("s4"), 16, 0, 7}, __th_13)
		__th_15 := alCons([]any{alSym("v-sub"), alSym("s4"), 20, 0, 7}, __th_14)
		__th_16 := alCons([]any{alSym("v-add"), alSym("s4"), 17, 1, 6}, __th_15)
		__th_17 := alCons([]any{alSym("v-sub"), alSym("s4"), 21, 1, 6}, __th_16)
		__th_18 := alCons([]any{alSym("v-add"), alSym("s4"), 18, 2, 5}, __th_17)
		__th_19 := alCons([]any{alSym("v-sub"), alSym("s4"), 22, 2, 5}, __th_18)
		__th_20 := alCons([]any{alSym("v-add"), alSym("s4"), 19, 3, 4}, __th_19)
		__th_21 := alCons([]any{alSym("v-sub"), alSym("s4"), 23, 3, 4}, __th_20)
		__th_22 := alCons([]any{alSym("v-add"), alSym("s4"), 0, 16, 19}, __th_21)
		__th_23 := alCons([]any{alSym("v-sub"), alSym("s4"), 1, 16, 19}, __th_22)
		__th_24 := alCons([]any{alSym("v-add"), alSym("s4"), 2, 17, 18}, __th_23)
		__th_25 := alCons([]any{alSym("v-sub"), alSym("s4"), 3, 17, 18}, __th_24)
		__th_26 := alCons([]any{alSym("add-i"), 7, 31, outOff}, __th_25)
		__th_27 := alCons([]any{alSym("add-r"), 7, 7, 6}, __th_26)
		__th_28 := alCons([]any{alSym("v-add"), alSym("s4"), 4, 0, 2}, __th_27)
		return alCons([]any{alSym("v-sub"), alSym("s4"), 5, 0, 2}, __th_28)
	}()
	a1 := func() any {
		if alTruthy(p2) {
			__th_1 := a0
			__th_2 := xaR5aDupS4(28, 2, __th_1)
			__th_3 := alCons([]any{alSym("v-add"), alSym("s4"), 4, 4, 28}, __th_2)
			__th_4 := alCons([]any{alSym("v-add"), alSym("s4"), 5, 5, 28}, __th_3)
			__th_5 := alCons(xaR5aR2(sshr2, 4, 4), __th_4)
			return alCons(xaR5aR2(sshr2, 5, 5), __th_5)
		} else {
			__th_1 := a0
			__th_2 := alCons(xaR5aR2(shl2, 4, 4), __th_1)
			return alCons(xaR5aR2(shl2, 5, 5), __th_2)
		}
	}()
	a2 := func() any {
		__th_1 := a1
		__th_2 := alCons([]any{alSym("str-q"), 4, 7, 0}, __th_1)
		__th_3 := alCons([]any{alSym("str-q"), 5, 7, 128}, __th_2)
		__th_4 := xaR5aDupS4(28, 4433, __th_3)
		__th_5 := alCons([]any{alSym("v-mul"), alSym("s4"), 4, 3, 28}, __th_4)
		__th_6 := alCons([]any{alSym("v-mul"), alSym("s4"), 5, 1, 28}, __th_5)
		__th_7 := xaR5aDupS4(28, 10703, __th_6)
		__th_8 := alCons([]any{alSym("v-mla"), alSym("s4"), 4, 1, 28}, __th_7)
		__th_9 := xaR5aDupS4(28, -10704, __th_8)
		__th_10 := alCons([]any{alSym("v-mla"), alSym("s4"), 5, 3, 28}, __th_9)
		__th_11 := xaR5aDupS4(28, bias, __th_10)
		__th_12 := alCons([]any{alSym("v-add"), alSym("s4"), 4, 4, 28}, __th_11)
		__th_13 := alCons([]any{alSym("v-add"), alSym("s4"), 5, 5, 28}, __th_12)
		__th_14 := alCons(xaR5aR2(sshrAc, 4, 4), __th_13)
		__th_15 := alCons(xaR5aR2(sshrAc, 5, 5), __th_14)
		__th_16 := alCons([]any{alSym("str-q"), 4, 7, 64}, __th_15)
		return alCons([]any{alSym("str-q"), 5, 7, 192}, __th_16)
	}()
	a3 := xaR5aS4Dot4(a2, 24, 23, -11363, 22, 9633, 21, -6436, 20, 2260)
	a4 := xaR5aS4Dot4(a3, 25, 23, 9633, 22, 2261, 21, -11362, 20, 6437)
	a5 := xaR5aS4Dot4(a4, 26, 23, -6436, 22, -11362, 21, -2259, 20, 9633)
	a6 := xaR5aS4Dot4(a5, 27, 23, 2260, 22, 6437, 21, 9633, 20, 11363)
	__th_1 := a6
	__th_2 := xaR5aDupS4(28, bias, __th_1)
	__th_3 := alCons([]any{alSym("v-add"), alSym("s4"), 24, 24, 28}, __th_2)
	__th_4 := alCons(xaR5aR2(sshrAc, 24, 24), __th_3)
	__th_5 := alCons([]any{alSym("str-q"), 24, 7, 224}, __th_4)
	__th_6 := alCons([]any{alSym("v-add"), alSym("s4"), 25, 25, 28}, __th_5)
	__th_7 := alCons(xaR5aR2(sshrAc, 25, 25), __th_6)
	__th_8 := alCons([]any{alSym("str-q"), 25, 7, 160}, __th_7)
	__th_9 := alCons([]any{alSym("v-add"), alSym("s4"), 26, 26, 28}, __th_8)
	__th_10 := alCons(xaR5aR2(sshrAc, 26, 26), __th_9)
	__th_11 := alCons([]any{alSym("str-q"), 26, 7, 96}, __th_10)
	__th_12 := alCons([]any{alSym("v-add"), alSym("s4"), 27, 27, 28}, __th_11)
	__th_13 := alCons(xaR5aR2(sshrAc, 27, 27), __th_12)
	__th_14 := alCons([]any{alSym("str-q"), 27, 7, 32}, __th_13)
	__th_15 := alCons([]any{alSym("add-i"), 6, 6, 16}, __th_14)
	__th_16 := alCons([]any{alSym("cmp-i"), 6, 32}, __th_15)
	return alCons([]any{alSym("bcond"), "lo", lhead}, __th_16)
}

// Emit `rt_r5_fdct8x8_hw(x0=wsp, x1=coff, x2=sp, x3=stride, x4=qp, x5=rtab) -> x0=1` (zero divides, zero x16).
// local
func xaR5aFdct8x8Ir(lbl any) any {
	a0 := func() any {
		__th_1 := []any{[]any{alSym("lbl"), lbl}}
		__th_2 := alCons([]any{alSym("sub-i"), 31, 31, 512}, __th_1)
		__th_3 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_2)
		__th_4 := alCons([]any{alSym("lbl"), ".Lr5f_ldr"}, __th_3)
		__th_5 := alCons([]any{alSym("movz"), 7, 0, 0}, __th_4)
		__th_6 := alCons([]any{alSym("lbl"), ".Lr5f_ldc"}, __th_5)
		__th_7 := alCons([]any{alSym("add-r"), 8, 2, 7}, __th_6)
		__th_8 := alCons([]any{alSym("ldr-b"), 9, 8, 0}, __th_7)
		__th_9 := alCons([]any{alSym("sub-i"), 9, 9, 128}, __th_8)
		__th_10 := alCons([]any{alSym("ubfm"), 10, 7, 61, 60}, __th_9)
		__th_11 := alCons([]any{alSym("add-r"), 10, 10, 6}, __th_10)
		__th_12 := alCons([]any{alSym("ubfm"), 10, 10, 62, 61}, __th_11)
		__th_13 := alCons([]any{alSym("add-i"), 11, 31, 256}, __th_12)
		__th_14 := alCons([]any{alSym("add-r"), 11, 11, 10}, __th_13)
		__th_15 := alCons([]any{alSym("str-w"), 9, 11, 0}, __th_14)
		__th_16 := alCons([]any{alSym("add-i"), 7, 7, 1}, __th_15)
		__th_17 := alCons([]any{alSym("cmp-i"), 7, 8}, __th_16)
		__th_18 := alCons([]any{alSym("bcond"), "lo", ".Lr5f_ldc"}, __th_17)
		__th_19 := alCons([]any{alSym("add-r"), 2, 2, 3}, __th_18)
		__th_20 := alCons([]any{alSym("add-i"), 6, 6, 1}, __th_19)
		__th_21 := alCons([]any{alSym("cmp-i"), 6, 8}, __th_20)
		return alCons([]any{alSym("bcond"), "lo", ".Lr5f_ldr"}, __th_21)
	}()
	a1 := xaR5aFdctPassOnto(a0, ".Lr5f_p1", 256, 0, nil)
	a2 := func() any {
		__th_1 := a1
		__th_2 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_1)
		__th_3 := alCons([]any{alSym("lbl"), ".Lr5f_tr"}, __th_2)
		__th_4 := alCons([]any{alSym("ubfm"), 7, 6, 3, 5}, __th_3)
		__th_5 := alCons([]any{alSym("ubfm"), 8, 6, 0, 2}, __th_4)
		__th_6 := alCons([]any{alSym("ubfm"), 9, 6, 62, 61}, __th_5)
		__th_7 := alCons([]any{alSym("add-i"), 10, 31, 0}, __th_6)
		__th_8 := alCons([]any{alSym("add-r"), 10, 10, 9}, __th_7)
		__th_9 := alCons([]any{alSym("ldr-w"), 11, 10, 0}, __th_8)
		__th_10 := alCons([]any{alSym("ubfm"), 12, 8, 61, 60}, __th_9)
		__th_11 := alCons([]any{alSym("add-r"), 12, 12, 7}, __th_10)
		__th_12 := alCons([]any{alSym("ubfm"), 12, 12, 62, 61}, __th_11)
		__th_13 := alCons([]any{alSym("add-i"), 10, 31, 256}, __th_12)
		__th_14 := alCons([]any{alSym("add-r"), 10, 10, 12}, __th_13)
		__th_15 := alCons([]any{alSym("str-w"), 11, 10, 0}, __th_14)
		__th_16 := alCons([]any{alSym("add-i"), 6, 6, 1}, __th_15)
		__th_17 := alCons([]any{alSym("cmp-i"), 6, 64}, __th_16)
		return alCons([]any{alSym("bcond"), "lo", ".Lr5f_tr"}, __th_17)
	}()
	a3 := xaR5aFdctPassOnto(a2, ".Lr5f_p2", 256, 0, true)
	return reverse(
		func() any {
			__th_1 := a3
			__th_2 := alCons([]any{alSym("ubfm"), 1, 1, 61, 60}, __th_1)
			__th_3 := alCons([]any{alSym("add-r"), 1, 0, 1}, __th_2)
			__th_4 := alCons([]any{alSym("movz"), 6, 0, 0}, __th_3)
			__th_5 := alCons([]any{alSym("movz"), 15, 0, 0}, __th_4)
			__th_6 := alCons([]any{alSym("lbl"), ".Lr5f_q"}, __th_5)
			__th_7 := alCons([]any{alSym("ubfm"), 7, 6, 62, 61}, __th_6)
			__th_8 := alCons([]any{alSym("add-i"), 8, 31, 0}, __th_7)
			__th_9 := alCons([]any{alSym("add-r"), 8, 8, 7}, __th_8)
			__th_10 := alCons([]any{alSym("ldr-w"), 9, 8, 0}, __th_9)
			__th_11 := alCons([]any{alSym("sbfm"), 9, 9, 0, 31}, __th_10)
			__th_12 := alCons([]any{alSym("ubfm"), 7, 6, 61, 60}, __th_11)
			__th_13 := alCons([]any{alSym("add-r"), 8, 4, 7}, __th_12)
			__th_14 := alCons([]any{alSym("ldr-x"), 10, 8, 0}, __th_13)
			__th_15 := alCons([]any{alSym("movz"), 11, 0, 0}, __th_14)
			__th_16 := alCons([]any{alSym("cmp-i"), 9, 0}, __th_15)
			__th_17 := alCons([]any{alSym("bcond"), "ge", ".Lr5f_pos"}, __th_16)
			__th_18 := alCons([]any{alSym("sub-r"), 9, 31, 9}, __th_17)
			__th_19 := alCons([]any{alSym("movz"), 11, 1, 0}, __th_18)
			__th_20 := alCons([]any{alSym("lbl"), ".Lr5f_pos"}, __th_19)
			__th_21 := alCons([]any{alSym("ubfm"), 12, 10, 62, 61}, __th_20)
			__th_22 := alCons([]any{alSym("add-r"), 9, 9, 12}, __th_21)
			__th_23 := alCons([]any{alSym("ubfm"), 9, 9, 3, 63}, __th_22)
			__th_24 := alCons([]any{alSym("add-r"), 12, 5, 12}, __th_23)
			__th_25 := alCons([]any{alSym("ldr-w"), 12, 12, 0}, __th_24)
			__th_26 := alCons([]any{alSym("mul"), 9, 9, 12}, __th_25)
			__th_27 := alCons([]any{alSym("ubfm"), 9, 9, 24, 63}, __th_26)
			__th_28 := alCons([]any{alSym("cbz"), 11, ".Lr5f_sgn"}, __th_27)
			__th_29 := alCons([]any{alSym("sub-r"), 9, 31, 9}, __th_28)
			__th_30 := alCons([]any{alSym("lbl"), ".Lr5f_sgn"}, __th_29)
			__th_31 := alCons([]any{alSym("ubfm"), 12, 6, 3, 5}, __th_30)
			__th_32 := alCons([]any{alSym("ubfm"), 13, 6, 0, 2}, __th_31)
			__th_33 := alCons([]any{alSym("add-r"), 14, 12, 13}, __th_32)
			__th_34 := alCons([]any{alSym("cmp-i"), 14, 7}, __th_33)
			__th_35 := alCons([]any{alSym("bcond"), "gt", ".Lr5f_hi"}, __th_34)
			__th_36 := alCons([]any{alSym("add-i"), 7, 14, 1}, __th_35)
			__th_37 := alCons([]any{alSym("mul"), 7, 14, 7}, __th_36)
			__th_38 := alCons([]any{alSym("ubfm"), 7, 7, 1, 63}, __th_37)
			__th_39 := alCons([]any{alSym("ubfm"), 10, 14, 0, 0}, __th_38)
			__th_40 := alCons([]any{alSym("cbnz"), 10, ".Lr5f_lo1"}, __th_39)
			__th_41 := alCons([]any{alSym("add-r"), 7, 7, 13}, __th_40)
			__th_42 := alCons([]any{alSym("b"), ".Lr5f_zok"}, __th_41)
			__th_43 := alCons([]any{alSym("lbl"), ".Lr5f_lo1"}, __th_42)
			__th_44 := alCons([]any{alSym("add-r"), 7, 7, 12}, __th_43)
			__th_45 := alCons([]any{alSym("b"), ".Lr5f_zok"}, __th_44)
			__th_46 := alCons([]any{alSym("lbl"), ".Lr5f_hi"}, __th_45)
			__th_47 := alCons([]any{alSym("movz"), 7, 14, 0}, __th_46)
			__th_48 := alCons([]any{alSym("sub-r"), 7, 7, 14}, __th_47)
			__th_49 := alCons([]any{alSym("add-i"), 8, 7, 1}, __th_48)
			__th_50 := alCons([]any{alSym("add-i"), 10, 7, 2}, __th_49)
			__th_51 := alCons([]any{alSym("mul"), 8, 8, 10}, __th_50)
			__th_52 := alCons([]any{alSym("ubfm"), 8, 8, 1, 63}, __th_51)
			__th_53 := alCons([]any{alSym("movz"), 7, 64, 0}, __th_52)
			__th_54 := alCons([]any{alSym("sub-r"), 7, 7, 8}, __th_53)
			__th_55 := alCons([]any{alSym("sub-i"), 10, 14, 7}, __th_54)
			__th_56 := alCons([]any{alSym("ubfm"), 8, 14, 0, 0}, __th_55)
			__th_57 := alCons([]any{alSym("cbnz"), 8, ".Lr5f_hi1"}, __th_56)
			__th_58 := alCons([]any{alSym("sub-r"), 13, 13, 10}, __th_57)
			__th_59 := alCons([]any{alSym("add-r"), 7, 7, 13}, __th_58)
			__th_60 := alCons([]any{alSym("b"), ".Lr5f_zok"}, __th_59)
			__th_61 := alCons([]any{alSym("lbl"), ".Lr5f_hi1"}, __th_60)
			__th_62 := alCons([]any{alSym("sub-r"), 12, 12, 10}, __th_61)
			__th_63 := alCons([]any{alSym("add-r"), 7, 7, 12}, __th_62)
			__th_64 := alCons([]any{alSym("lbl"), ".Lr5f_zok"}, __th_63)
			__th_65 := alCons([]any{alSym("ubfm"), 8, 7, 61, 60}, __th_64)
			__th_66 := alCons([]any{alSym("add-r"), 8, 1, 8}, __th_65)
			__th_67 := alCons([]any{alSym("str-x"), 9, 8, 0}, __th_66)
			__th_68 := alCons([]any{alSym("cbz"), 9, ".Lr5f_nq"}, __th_67)
			__th_69 := alCons([]any{alSym("cmp-r"), 7, 15}, __th_68)
			__th_70 := alCons([]any{alSym("bcond"), "le", ".Lr5f_nq"}, __th_69)
			__th_71 := alCons([]any{alSym("mov-rr"), 15, 7}, __th_70)
			__th_72 := alCons([]any{alSym("lbl"), ".Lr5f_nq"}, __th_71)
			__th_73 := alCons([]any{alSym("add-i"), 6, 6, 1}, __th_72)
			__th_74 := alCons([]any{alSym("cmp-i"), 6, 64}, __th_73)
			__th_75 := alCons([]any{alSym("bcond"), "lo", ".Lr5f_q"}, __th_74)
			__th_76 := alCons([]any{alSym("str-x"), 15, 0, 0}, __th_75)
			__th_77 := alCons([]any{alSym("add-i"), 31, 31, 512}, __th_76)
			__th_78 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_77)
			__th_79 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_78)
			return alCons([]any{alSym("ret")}, __th_79)
		}(),
	)
}

// Helper: apply signed saturating delta d (v20) to u8 vector reg r (via XOR 0x80 with v29): add when add-p, else sub.
// local
func xaR5aLpfApply(r any, d any, addP any, acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("v-eor"), alSym("b16"), r, r, 29}, __th_1)
	__th_3 := alCons(xaR5aR3(func() any { if alTruthy(addP) { return 1310723072 }; return 1310731264 }(), r, r, d), __th_2)
	return alCons([]any{alSym("v-eor"), alSym("b16"), r, r, 29}, __th_3)
}

// Helper: compute MB filter delta v20 = sqxtn/2(sshr.8h(a_nh_lo/hi (v18/v19) * fac + 63 (v21), 7)).
// local
func xaR5aLpfMbDelta(fac any, acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("movz"), 14, fac, 0}, __th_1)
	__th_3 := alCons(xaR5aR2(1308756992, 28, 14), __th_2)
	__th_4 := alCons(xaR5aR3(1314954240, 20, 18, 28), __th_3)
	__th_5 := alCons(xaR5aR3(1314954240, 28, 19, 28), __th_4)
	__th_6 := alCons([]any{alSym("v-add"), alSym("h8"), 20, 20, 21}, __th_5)
	__th_7 := alCons([]any{alSym("v-add"), alSym("h8"), 28, 28, 21}, __th_6)
	__th_8 := alCons(xaR5aR2(1327039488, 20, 20), __th_7)
	__th_9 := alCons(xaR5aR2(1327039488, 28, 28), __th_8)
	__th_10 := alCons(xaR5aR2(237062144, 20, 20), __th_9)
	return alCons(xaR5aR2(1310803968, 20, 28), __th_10)
}

// Helper: transpose 8x8 u8 in v0..v7 in-place (uses v16..v23; leaves rows 0..7 in v0..v7 low 64 bits).
// local
func xaR5aLpfTr8x8(acc any) any {
	__th_1 := acc
	__th_2 := alCons(xaR5aR3(1308633088, 16, 0, 1), __th_1)
	__th_3 := alCons(xaR5aR3(1308649472, 17, 0, 1), __th_2)
	__th_4 := alCons(xaR5aR3(1308633088, 18, 2, 3), __th_3)
	__th_5 := alCons(xaR5aR3(1308649472, 19, 2, 3), __th_4)
	__th_6 := alCons(xaR5aR3(1308633088, 20, 4, 5), __th_5)
	__th_7 := alCons(xaR5aR3(1308649472, 21, 4, 5), __th_6)
	__th_8 := alCons(xaR5aR3(1308633088, 22, 6, 7), __th_7)
	__th_9 := alCons(xaR5aR3(1308649472, 23, 6, 7), __th_8)
	__th_10 := alCons(xaR5aR3(1312827392, 0, 16, 18), __th_9)
	__th_11 := alCons(xaR5aR3(1312843776, 2, 16, 18), __th_10)
	__th_12 := alCons(xaR5aR3(1312827392, 1, 17, 19), __th_11)
	__th_13 := alCons(xaR5aR3(1312843776, 3, 17, 19), __th_12)
	__th_14 := alCons(xaR5aR3(1312827392, 4, 20, 22), __th_13)
	__th_15 := alCons(xaR5aR3(1312843776, 6, 20, 22), __th_14)
	__th_16 := alCons(xaR5aR3(1312827392, 5, 21, 23), __th_15)
	__th_17 := alCons(xaR5aR3(1312843776, 7, 21, 23), __th_16)
	__th_18 := alCons(xaR5aR3(1317021696, 16, 0, 4), __th_17)
	__th_19 := alCons(xaR5aR3(1317038080, 20, 0, 4), __th_18)
	__th_20 := alCons(xaR5aR3(1317021696, 17, 1, 5), __th_19)
	__th_21 := alCons(xaR5aR3(1317038080, 21, 1, 5), __th_20)
	__th_22 := alCons(xaR5aR3(1317021696, 18, 2, 6), __th_21)
	__th_23 := alCons(xaR5aR3(1317038080, 22, 2, 6), __th_22)
	__th_24 := alCons(xaR5aR3(1317021696, 19, 3, 7), __th_23)
	__th_25 := alCons(xaR5aR3(1317038080, 23, 3, 7), __th_24)
	__th_26 := alCons([]any{alSym("v-mov"), 0, 16}, __th_25)
	__th_27 := alCons([]any{alSym("v-mov"), 1, 17}, __th_26)
	__th_28 := alCons([]any{alSym("v-mov"), 2, 18}, __th_27)
	__th_29 := alCons([]any{alSym("v-mov"), 3, 19}, __th_28)
	__th_30 := alCons([]any{alSym("v-mov"), 4, 20}, __th_29)
	__th_31 := alCons([]any{alSym("v-mov"), 5, 21}, __th_30)
	__th_32 := alCons([]any{alSym("v-mov"), 6, 22}, __th_31)
	return alCons([]any{alSym("v-mov"), 7, 23}, __th_32)
}

// Helper: zero upper 8 bytes of v25 (fmask) unconditionally when eight-only, else when x4 != 16.
// local
func xaR5aLpfMask8(eightOnly any, l8 any, acc any) any {
	if alTruthy(eightOnly) {
		return alCons(xaR5aR3(1321216000, 25, 25, 30), acc)
	} else {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("cmp-i"), 4, 16}, __th_1)
		__th_3 := alCons([]any{alSym("bcond"), "eq", l8}, __th_2)
		__th_4 := alCons(xaR5aR3(1321216000, 25, 25, 30), __th_3)
		return alCons([]any{alSym("lbl"), l8}, __th_4)
	}
}

// Core NEON RFC 6386 VP8 normal filter on 16 (or 8) parallel lanes in v0..v7 (p3..q3).
// Inputs: x5=lim, x6=thresh2, x8=hev, x10=is_mb, x4=cnt. Sets x12=nonhev_any; jumps to lskip if fmask==0.
// local
func xaR5aLpfCore(pfx any, lskip any, eightOnly any, acc any) any {
	l8 := alCat(pfx, "_8")
	lin := alCat(pfx, "_in")
	ldone := alCat(pfx, "_dn")
	__th_1 := acc
	__th_2 := alCons([]any{alSym("v-movi0"), 30}, __th_1)
	__th_3 := alCons([]any{alSym("movz"), 14, 128, 0}, __th_2)
	__th_4 := alCons(xaR5aR2(1308691456, 29, 14), __th_3)
	__th_5 := alCons(xaR5aR3(1847620608, 16, 2, 3), __th_4)
	__th_6 := alCons(xaR5aR3(1847620608, 17, 4, 5), __th_5)
	__th_7 := alCons(xaR5aR3(1847616512, 18, 16, 17), __th_6)
	__th_8 := alCons(xaR5aR2(1308691456, 28, 8), __th_7)
	__th_9 := alCons(xaR5aR3(1847602176, 24, 18, 28), __th_8)
	__th_10 := alCons([]any{alSym("v-cmeq"), alSym("b16"), 24, 24, 30}, __th_9)
	__th_11 := alCons([]any{alSym("v-cmeq"), alSym("b16"), 28, 30, 30}, __th_10)
	__th_12 := alCons([]any{alSym("v-eor"), alSym("b16"), 24, 24, 28}, __th_11)
	__th_13 := alCons(xaR5aR3(1847620608, 16, 1, 2), __th_12)
	__th_14 := alCons(xaR5aR3(1847616512, 18, 18, 16), __th_13)
	__th_15 := alCons(xaR5aR3(1847620608, 16, 5, 6), __th_14)
	__th_16 := alCons(xaR5aR3(1847616512, 18, 18, 16), __th_15)
	__th_17 := alCons(xaR5aR3(1847620608, 16, 0, 1), __th_16)
	__th_18 := alCons(xaR5aR3(1847616512, 18, 18, 16), __th_17)
	__th_19 := alCons(xaR5aR3(1847620608, 16, 6, 7), __th_18)
	__th_20 := alCons(xaR5aR3(1847616512, 18, 18, 16), __th_19)
	__th_21 := alCons(xaR5aR2(1308691456, 28, 5), __th_20)
	__th_22 := alCons(xaR5aR3(1847602176, 25, 18, 28), __th_21)
	__th_23 := alCons([]any{alSym("v-cmeq"), alSym("b16"), 25, 25, 30}, __th_22)
	__th_24 := alCons(xaR5aR3(1847620608, 16, 3, 4), __th_23)
	__th_25 := alCons(xaR5aR3(1847620608, 17, 2, 5), __th_24)
	__th_26 := alCons([]any{alSym("add-i"), 14, 6, 1}, __th_25)
	__th_27 := alCons(xaR5aR2(1308756992, 28, 14), __th_26)
	__th_28 := alCons(xaR5aR2(789095424, 18, 16), __th_27)
	__th_29 := alCons(xaR5aR2(789095424, 19, 17), __th_28)
	__th_30 := alCons(xaR5aR2(1326601216, 18, 18), __th_29)
	__th_31 := alCons([]any{alSym("v-add"), alSym("h8"), 18, 18, 19}, __th_30)
	__th_32 := alCons(xaR5aR3(1314927616, 20, 28, 18), __th_31)
	__th_33 := alCons(xaR5aR2(1862837248, 18, 16), __th_32)
	__th_34 := alCons(xaR5aR2(1862837248, 19, 17), __th_33)
	__th_35 := alCons(xaR5aR2(1326601216, 18, 18), __th_34)
	__th_36 := alCons([]any{alSym("v-add"), alSym("h8"), 18, 18, 19}, __th_35)
	__th_37 := alCons(xaR5aR3(1314927616, 21, 28, 18), __th_36)
	__th_38 := alCons(xaR5aR2(237062144, 26, 20), __th_37)
	__th_39 := alCons(xaR5aR2(1310803968, 26, 21), __th_38)
	__th_40 := alCons([]any{alSym("v-and"), alSym("b16"), 25, 25, 26}, __th_39)
	__th_41 := xaR5aLpfMask8(eightOnly, l8, __th_40)
	__th_42 := alCons(xaR5aR2(1848682496, 28, 25), __th_41)
	__th_43 := alCons([]any{alSym("v-umov-s"), 14, 28, 0}, __th_42)
	__th_44 := alCons([]any{alSym("cbz"), 14, lskip}, __th_43)
	__th_45 := alCons(xaR5aR3(1314921472, 26, 25, 24), __th_44)
	__th_46 := alCons(xaR5aR2(1848682496, 28, 26), __th_45)
	__th_47 := alCons([]any{alSym("v-umov-s"), 12, 28, 0}, __th_46)
	__th_48 := alCons([]any{alSym("v-eor"), alSym("b16"), 18, 2, 29}, __th_47)
	__th_49 := alCons([]any{alSym("v-eor"), alSym("b16"), 19, 5, 29}, __th_48)
	__th_50 := alCons(xaR5aR3(1310731264, 20, 18, 19), __th_49)
	__th_51 := alCons(xaR5aR2(252224512, 18, 20), __th_50)
	__th_52 := alCons(xaR5aR2(1325966336, 19, 20), __th_51)
	__th_53 := alCons([]any{alSym("movz"), 14, 3, 0}, __th_52)
	__th_54 := alCons(xaR5aR2(1308756992, 28, 14), __th_53)
	__th_55 := alCons(xaR5aR2(789095424, 16, 4), __th_54)
	__th_56 := alCons(xaR5aR2(789095424, 20, 3), __th_55)
	__th_57 := alCons([]any{alSym("v-sub"), alSym("h8"), 16, 16, 20}, __th_56)
	__th_58 := alCons(xaR5aR3(1314954240, 16, 16, 28), __th_57)
	__th_59 := alCons(xaR5aR2(1862837248, 17, 4), __th_58)
	__th_60 := alCons(xaR5aR2(1862837248, 20, 3), __th_59)
	__th_61 := alCons([]any{alSym("v-sub"), alSym("h8"), 17, 17, 20}, __th_60)
	__th_62 := alCons(xaR5aR3(1314954240, 17, 17, 28), __th_61)
	__th_63 := alCons([]any{alSym("v-add"), alSym("h8"), 18, 18, 16}, __th_62)
	__th_64 := alCons([]any{alSym("v-add"), alSym("h8"), 19, 19, 17}, __th_63)
	__th_65 := alCons(xaR5aR2(237062144, 27, 18), __th_64)
	__th_66 := alCons(xaR5aR2(1310803968, 27, 19), __th_65)
	__th_67 := alCons([]any{alSym("v-and"), alSym("b16"), 27, 27, 25}, __th_66)
	__th_68 := alCons([]any{alSym("movz"), 14, 4, 0}, __th_67)
	__th_69 := alCons(xaR5aR2(1308691456, 28, 14), __th_68)
	__th_70 := alCons(xaR5aR3(1310723072, 22, 27, 28), __th_69)
	__th_71 := alCons(xaR5aR2(1326253056, 22, 22), __th_70)
	__th_72 := alCons([]any{alSym("movz"), 14, 3, 0}, __th_71)
	__th_73 := alCons(xaR5aR2(1308691456, 28, 14), __th_72)
	__th_74 := alCons(xaR5aR3(1310723072, 23, 27, 28), __th_73)
	__th_75 := alCons(xaR5aR2(1326253056, 23, 23), __th_74)
	__th_76 := alCons([]any{alSym("cbz"), 10, lin}, __th_75)
	__th_77 := alCons(xaR5aR3(1314921472, 26, 27, 24), __th_76)
	__th_78 := alCons(xaR5aR2(252224512, 18, 26), __th_77)
	__th_79 := alCons(xaR5aR2(1325966336, 19, 26), __th_78)
	__th_80 := alCons([]any{alSym("movz"), 14, 63, 0}, __th_79)
	__th_81 := alCons(xaR5aR2(1308756992, 21, 14), __th_80)
	__th_82 := xaR5aLpfMbDelta(27, __th_81)
	__th_83 := alCons([]any{alSym("v-mov"), 28, 24}, __th_82)
	__th_84 := alCons([]any{alSym("v-bsl"), alSym("b16"), 28, 23, 20}, __th_83)
	__th_85 := xaR5aLpfApply(3, 28, true, __th_84)
	__th_86 := alCons([]any{alSym("v-mov"), 28, 24}, __th_85)
	__th_87 := alCons([]any{alSym("v-bsl"), alSym("b16"), 28, 22, 20}, __th_86)
	__th_88 := xaR5aLpfApply(4, 28, nil, __th_87)
	__th_89 := alCons([]any{alSym("cbz"), 12, ldone}, __th_88)
	__th_90 := xaR5aLpfMbDelta(18, __th_89)
	__th_91 := xaR5aLpfApply(2, 20, true, __th_90)
	__th_92 := xaR5aLpfApply(5, 20, nil, __th_91)
	__th_93 := xaR5aLpfMbDelta(9, __th_92)
	__th_94 := xaR5aLpfApply(1, 20, true, __th_93)
	__th_95 := xaR5aLpfApply(6, 20, nil, __th_94)
	__th_96 := alCons([]any{alSym("b"), ldone}, __th_95)
	__th_97 := alCons([]any{alSym("lbl"), lin}, __th_96)
	__th_98 := alCons(xaR5aR2(237062144, 27, 16), __th_97)
	__th_99 := alCons(xaR5aR2(1310803968, 27, 17), __th_98)
	__th_100 := alCons([]any{alSym("v-and"), alSym("b16"), 27, 27, 26}, __th_99)
	__th_101 := alCons([]any{alSym("movz"), 14, 4, 0}, __th_100)
	__th_102 := alCons(xaR5aR2(1308691456, 28, 14), __th_101)
	__th_103 := alCons(xaR5aR3(1310723072, 20, 27, 28), __th_102)
	__th_104 := alCons(xaR5aR2(1326253056, 20, 20), __th_103)
	__th_105 := alCons([]any{alSym("movz"), 14, 3, 0}, __th_104)
	__th_106 := alCons(xaR5aR2(1308691456, 28, 14), __th_105)
	__th_107 := alCons(xaR5aR3(1310723072, 21, 27, 28), __th_106)
	__th_108 := alCons(xaR5aR2(1326253056, 21, 21), __th_107)
	__th_109 := alCons([]any{alSym("v-mov"), 28, 24}, __th_108)
	__th_110 := alCons([]any{alSym("v-bsl"), alSym("b16"), 28, 23, 21}, __th_109)
	__th_111 := xaR5aLpfApply(3, 28, true, __th_110)
	__th_112 := alCons([]any{alSym("v-mov"), 28, 24}, __th_111)
	__th_113 := alCons([]any{alSym("v-bsl"), alSym("b16"), 28, 22, 20}, __th_112)
	__th_114 := xaR5aLpfApply(4, 28, nil, __th_113)
	__th_115 := alCons([]any{alSym("cbz"), 12, ldone}, __th_114)
	__th_116 := alCons([]any{alSym("movz"), 14, 1, 0}, __th_115)
	__th_117 := alCons(xaR5aR2(1308756992, 28, 14), __th_116)
	__th_118 := alCons(xaR5aR2(252224512, 18, 20), __th_117)
	__th_119 := alCons(xaR5aR2(1325966336, 19, 20), __th_118)
	__th_120 := alCons([]any{alSym("v-add"), alSym("h8"), 18, 18, 28}, __th_119)
	__th_121 := alCons([]any{alSym("v-add"), alSym("h8"), 19, 19, 28}, __th_120)
	__th_122 := alCons(xaR5aR2(1327432704, 18, 18), __th_121)
	__th_123 := alCons(xaR5aR2(1327432704, 19, 19), __th_122)
	__th_124 := alCons(xaR5aR2(237062144, 20, 18), __th_123)
	__th_125 := alCons(xaR5aR2(1310803968, 20, 19), __th_124)
	__th_126 := xaR5aLpfApply(2, 20, true, __th_125)
	__th_127 := xaR5aLpfApply(5, 20, nil, __th_126)
	return alCons([]any{alSym("lbl"), ldone}, __th_127)
}

// Store 8 transposed V-chunk rows from v0..v7 into [x7 + r*x2]: kind 0=all-HEV (2B), 1=Inner (4B), 2=MB (6B).
// local
func xaR5aLpfVstLoop(r any, kind any, acc any) any {
	if (r >= 8) {
		return acc
	} else {
		a0 := alCons(xaR5aR2(1309162496, 14, r), acc)
		return xaR5aLpfVstLoop(
			(r + 1),
			kind,
			func() any {
				if (kind == 0) {
					__th_1 := a0
					__th_2 := alCons([]any{alSym("ubfm"), 14, 14, 24, 63}, __th_1)
					__th_3 := alCons([]any{alSym("sub-i"), 13, 7, 1}, __th_2)
					__th_4 := alCons([]any{alSym("str-h"), 14, 13, 0}, __th_3)
					return alCons([]any{alSym("add-r"), 7, 7, 2}, __th_4)
				} else if (kind == 1) {
					__th_1 := a0
					__th_2 := alCons([]any{alSym("ubfm"), 14, 14, 16, 63}, __th_1)
					__th_3 := alCons([]any{alSym("sub-i"), 13, 7, 2}, __th_2)
					__th_4 := alCons([]any{alSym("str-w"), 14, 13, 0}, __th_3)
					return alCons([]any{alSym("add-r"), 7, 7, 2}, __th_4)
				} else {
					__th_1 := a0
					__th_2 := alCons([]any{alSym("ubfm"), 14, 14, 8, 63}, __th_1)
					__th_3 := alCons([]any{alSym("sub-i"), 13, 7, 3}, __th_2)
					__th_4 := alCons([]any{alSym("str-w"), 14, 13, 0}, __th_3)
					__th_5 := alCons([]any{alSym("ubfm"), 14, 14, 32, 63}, __th_4)
					__th_6 := alCons([]any{alSym("add-i"), 13, 7, 1}, __th_5)
					__th_7 := alCons([]any{alSym("str-h"), 14, 13, 0}, __th_6)
					return alCons([]any{alSym("add-r"), 7, 7, 2}, __th_7)
				}
			}(),
		)
	}
}

// Emit `rt_r5_vp8_lpf_hw(x0=mcm, x1=dp, x2=stride, x3=blh) -> x0=cnt` (VP8-only leaf: single-MB LPF + LPF-plane + P0!).
// local
func xaR5aVp8LpfIr(lbl any) any {
	return reverse(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("ubfm"), 15, 0, 16, 19}, __th_1)
			__th_3 := alCons([]any{alSym("cbnz"), 15, ".Lr5l_ext"}, __th_2)
			__th_4 := alCons([]any{alSym("lbl"), ".Lr5l_sub"}, __th_3)
			__th_5 := alCons([]any{alSym("ubfm"), 4, 0, 4, 11}, __th_4)
			__th_6 := alCons([]any{alSym("ubfm"), 5, 3, 8, 15}, __th_5)
			__th_7 := alCons([]any{alSym("ubfm"), 6, 3, 16, 23}, __th_6)
			__th_8 := alCons([]any{alSym("ubfm"), 6, 6, 63, 62}, __th_7)
			__th_9 := alCons([]any{alSym("add-i"), 6, 6, 1}, __th_8)
			__th_10 := alCons([]any{alSym("ubfm"), 8, 3, 0, 7}, __th_9)
			__th_11 := alCons([]any{alSym("ubfm"), 0, 0, 0, 3}, __th_10)
			__th_12 := alCons([]any{alSym("movz"), 10, 0, 0}, __th_11)
			__th_13 := alCons([]any{alSym("cmp-i"), 0, 2}, __th_12)
			__th_14 := alCons([]any{alSym("bcond"), "hs", ".Lr5l_m0"}, __th_13)
			__th_15 := alCons([]any{alSym("movz"), 10, 1, 0}, __th_14)
			__th_16 := alCons([]any{alSym("lbl"), ".Lr5l_m0"}, __th_15)
			__th_17 := alCons([]any{alSym("ubfm"), 9, 0, 0, 0}, __th_16)
			__th_18 := alCons([]any{alSym("cbnz"), 9, ".Lr5l_v"}, __th_17)
			__th_19 := alCons([]any{alSym("sub-r"), 7, 1, 2}, __th_18)
			__th_20 := alCons([]any{alSym("sub-r"), 7, 7, 2}, __th_19)
			__th_21 := alCons([]any{alSym("sub-r"), 7, 7, 2}, __th_20)
			__th_22 := alCons([]any{alSym("sub-r"), 7, 7, 2}, __th_21)
			__th_23 := alCons([]any{alSym("cmp-i"), 4, 16}, __th_22)
			__th_24 := alCons([]any{alSym("bcond"), "ne", ".Lr5l_h8ld"}, __th_23)
			__th_25 := alCons([]any{alSym("ldr-q"), 0, 7, 0}, __th_24)
			__th_26 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_25)
			__th_27 := alCons([]any{alSym("ldr-q"), 1, 7, 0}, __th_26)
			__th_28 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_27)
			__th_29 := alCons([]any{alSym("ldr-q"), 2, 7, 0}, __th_28)
			__th_30 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_29)
			__th_31 := alCons([]any{alSym("ldr-q"), 3, 7, 0}, __th_30)
			__th_32 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_31)
			__th_33 := alCons([]any{alSym("ldr-q"), 4, 7, 0}, __th_32)
			__th_34 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_33)
			__th_35 := alCons([]any{alSym("ldr-q"), 5, 7, 0}, __th_34)
			__th_36 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_35)
			__th_37 := alCons([]any{alSym("ldr-q"), 6, 7, 0}, __th_36)
			__th_38 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_37)
			__th_39 := alCons([]any{alSym("ldr-q"), 7, 7, 0}, __th_38)
			__th_40 := alCons([]any{alSym("b"), ".Lr5l_hcore"}, __th_39)
			__th_41 := alCons([]any{alSym("lbl"), ".Lr5l_h8ld"}, __th_40)
			__th_42 := alCons(xaR5aR2(4248829952, 0, 7), __th_41)
			__th_43 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_42)
			__th_44 := alCons(xaR5aR2(4248829952, 1, 7), __th_43)
			__th_45 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_44)
			__th_46 := alCons(xaR5aR2(4248829952, 2, 7), __th_45)
			__th_47 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_46)
			__th_48 := alCons(xaR5aR2(4248829952, 3, 7), __th_47)
			__th_49 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_48)
			__th_50 := alCons(xaR5aR2(4248829952, 4, 7), __th_49)
			__th_51 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_50)
			__th_52 := alCons(xaR5aR2(4248829952, 5, 7), __th_51)
			__th_53 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_52)
			__th_54 := alCons(xaR5aR2(4248829952, 6, 7), __th_53)
			__th_55 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_54)
			__th_56 := alCons(xaR5aR2(4248829952, 7, 7), __th_55)
			__th_57 := alCons([]any{alSym("lbl"), ".Lr5l_hcore"}, __th_56)
			__th_58 := xaR5aLpfCore(".Lr5l_h", ".Lr5l_ret", nil, __th_57)
			__th_59 := alCons([]any{alSym("sub-r"), 7, 1, 2}, __th_58)
			__th_60 := alCons([]any{alSym("sub-r"), 7, 7, 2}, __th_59)
			__th_61 := alCons([]any{alSym("sub-r"), 7, 7, 2}, __th_60)
			__th_62 := alCons([]any{alSym("cmp-i"), 4, 16}, __th_61)
			__th_63 := alCons([]any{alSym("bcond"), "ne", ".Lr5l_h8st"}, __th_62)
			__th_64 := alCons([]any{alSym("cbz"), 12, ".Lr5l_h16hev"}, __th_63)
			__th_65 := alCons([]any{alSym("cbz"), 10, ".Lr5l_h16in"}, __th_64)
			__th_66 := alCons([]any{alSym("str-q"), 1, 7, 0}, __th_65)
			__th_67 := alCons([]any{alSym("lbl"), ".Lr5l_h16in"}, __th_66)
			__th_68 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_67)
			__th_69 := alCons([]any{alSym("str-q"), 2, 7, 0}, __th_68)
			__th_70 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_69)
			__th_71 := alCons([]any{alSym("str-q"), 3, 7, 0}, __th_70)
			__th_72 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_71)
			__th_73 := alCons([]any{alSym("str-q"), 4, 7, 0}, __th_72)
			__th_74 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_73)
			__th_75 := alCons([]any{alSym("str-q"), 5, 7, 0}, __th_74)
			__th_76 := alCons([]any{alSym("cbz"), 10, ".Lr5l_ret"}, __th_75)
			__th_77 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_76)
			__th_78 := alCons([]any{alSym("str-q"), 6, 7, 0}, __th_77)
			__th_79 := alCons([]any{alSym("b"), ".Lr5l_ret"}, __th_78)
			__th_80 := alCons([]any{alSym("lbl"), ".Lr5l_h16hev"}, __th_79)
			__th_81 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_80)
			__th_82 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_81)
			__th_83 := alCons([]any{alSym("str-q"), 3, 7, 0}, __th_82)
			__th_84 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_83)
			__th_85 := alCons([]any{alSym("str-q"), 4, 7, 0}, __th_84)
			__th_86 := alCons([]any{alSym("b"), ".Lr5l_ret"}, __th_85)
			__th_87 := alCons([]any{alSym("lbl"), ".Lr5l_h8st"}, __th_86)
			__th_88 := alCons([]any{alSym("cbz"), 12, ".Lr5l_h8hev"}, __th_87)
			__th_89 := alCons([]any{alSym("cbz"), 10, ".Lr5l_h8in"}, __th_88)
			__th_90 := alCons(xaR5aR2(4244635648, 1, 7), __th_89)
			__th_91 := alCons([]any{alSym("lbl"), ".Lr5l_h8in"}, __th_90)
			__th_92 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_91)
			__th_93 := alCons(xaR5aR2(4244635648, 2, 7), __th_92)
			__th_94 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_93)
			__th_95 := alCons(xaR5aR2(4244635648, 3, 7), __th_94)
			__th_96 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_95)
			__th_97 := alCons(xaR5aR2(4244635648, 4, 7), __th_96)
			__th_98 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_97)
			__th_99 := alCons(xaR5aR2(4244635648, 5, 7), __th_98)
			__th_100 := alCons([]any{alSym("cbz"), 10, ".Lr5l_ret"}, __th_99)
			__th_101 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_100)
			__th_102 := alCons(xaR5aR2(4244635648, 6, 7), __th_101)
			__th_103 := alCons([]any{alSym("b"), ".Lr5l_ret"}, __th_102)
			__th_104 := alCons([]any{alSym("lbl"), ".Lr5l_h8hev"}, __th_103)
			__th_105 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_104)
			__th_106 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_105)
			__th_107 := alCons(xaR5aR2(4244635648, 3, 7), __th_106)
			__th_108 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_107)
			__th_109 := alCons(xaR5aR2(4244635648, 4, 7), __th_108)
			__th_110 := alCons([]any{alSym("b"), ".Lr5l_ret"}, __th_109)
			__th_111 := alCons([]any{alSym("lbl"), ".Lr5l_v"}, __th_110)
			__th_112 := alCons([]any{alSym("ubfm"), 11, 4, 3, 63}, __th_111)
			__th_113 := alCons([]any{alSym("lbl"), ".Lr5l_vlp"}, __th_112)
			__th_114 := alCons([]any{alSym("sub-i"), 7, 1, 4}, __th_113)
			__th_115 := alCons(xaR5aR2(4248829952, 0, 7), __th_114)
			__th_116 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_115)
			__th_117 := alCons(xaR5aR2(4248829952, 1, 7), __th_116)
			__th_118 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_117)
			__th_119 := alCons(xaR5aR2(4248829952, 2, 7), __th_118)
			__th_120 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_119)
			__th_121 := alCons(xaR5aR2(4248829952, 3, 7), __th_120)
			__th_122 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_121)
			__th_123 := alCons(xaR5aR2(4248829952, 4, 7), __th_122)
			__th_124 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_123)
			__th_125 := alCons(xaR5aR2(4248829952, 5, 7), __th_124)
			__th_126 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_125)
			__th_127 := alCons(xaR5aR2(4248829952, 6, 7), __th_126)
			__th_128 := alCons([]any{alSym("add-r"), 7, 7, 2}, __th_127)
			__th_129 := alCons(xaR5aR2(4248829952, 7, 7), __th_128)
			__th_130 := xaR5aLpfTr8x8(__th_129)
			__th_131 := xaR5aLpfCore(".Lr5l_v", ".Lr5l_vnxt", true, __th_130)
			__th_132 := xaR5aLpfTr8x8(__th_131)
			__th_133 := alCons([]any{alSym("mov-rr"), 7, 1}, __th_132)
			__th_134 := alCons([]any{alSym("cbz"), 12, ".Lr5l_vhev"}, __th_133)
			__th_135 := alCons([]any{alSym("cbz"), 10, ".Lr5l_vin"}, __th_134)
			__th_136 := xaR5aLpfVstLoop(0, 2, __th_135)
			__th_137 := alCons([]any{alSym("b"), ".Lr5l_vnxt"}, __th_136)
			__th_138 := alCons([]any{alSym("lbl"), ".Lr5l_vin"}, __th_137)
			__th_139 := xaR5aLpfVstLoop(0, 1, __th_138)
			__th_140 := alCons([]any{alSym("b"), ".Lr5l_vnxt"}, __th_139)
			__th_141 := alCons([]any{alSym("lbl"), ".Lr5l_vhev"}, __th_140)
			__th_142 := xaR5aLpfVstLoop(0, 0, __th_141)
			__th_143 := alCons([]any{alSym("lbl"), ".Lr5l_vnxt"}, __th_142)
			__th_144 := alCons([]any{alSym("sub-i"), 11, 11, 1}, __th_143)
			__th_145 := alCons([]any{alSym("cbz"), 11, ".Lr5l_ret"}, __th_144)
			__th_146 := alCons([]any{alSym("ubfm"), 14, 2, 61, 60}, __th_145)
			__th_147 := alCons([]any{alSym("add-r"), 1, 1, 14}, __th_146)
			__th_148 := alCons([]any{alSym("b"), ".Lr5l_vlp"}, __th_147)
			__th_149 := alCons([]any{alSym("lbl"), ".Lr5l_ret"}, __th_148)
			__th_150 := alCons([]any{alSym("mov-rr"), 0, 4}, __th_149)
			__th_151 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_150)
			__th_152 := alCons([]any{alSym("ret")}, __th_151)
			__th_153 := alCons([]any{alSym("lbl"), ".Lr5l_ext"}, __th_152)
			__th_154 := alCons([]any{alSym("cmp-i"), 15, 1}, __th_153)
			__th_155 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_vp8_res"}, __th_154)
			__th_156 := alCons([]any{alSym("cmp-i"), 15, 9}, __th_155)
			__th_157 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_vp8_p0"}, __th_156)
			__th_158 := alCons([]any{alSym("cmp-i"), 15, 11}, __th_157)
			__th_159 := alCons([]any{alSym("bcond"), "eq", ".Lr5a_vp8_lpfp"}, __th_158)
			__th_160 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_159)
			__th_161 := alCons([]any{alSym("b"), ".Lr5l_exit"}, __th_160)
			__th_162 := xaR5aVp8ResOnto(__th_161)
			__th_163 := xaR5aVp8P0RowOnto(__th_162)
			__th_164 := xaR5aVp8LpfPlaneOnto(__th_163)
			__th_165 := alCons([]any{alSym("lbl"), ".Lr5l_exit"}, __th_164)
			__th_166 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_165)
			return alCons([]any{alSym("ret")}, __th_166)
		}(),
	)
}

// Dispatch R5 hand-assembled AArch64 NEON `a64-media-hw` routines by name (returns nil if not an R5 leaf).
func xaA64R5MediaLeafIr(fname any, lbl any) any {
	if alEqual(fname, "rt_r5_png_unfilter_hw") {
		return xaR5aPngUnfilterIr(lbl)
	} else if alEqual(fname, "rt_r5_media_ext_hw") {
		return xaR5aMediaExtIr(lbl)
	} else if alEqual(fname, "rt_r5_inflate_hw") {
		return xaR5aInflateIr(lbl)
	} else if alEqual(fname, "rt_r5_color_hw") {
		return xaR5aColorIr(lbl)
	} else if alEqual(fname, "rt_r5_jdec_hw") {
		return xaR5aJdecIr(lbl)
	} else if alEqual(fname, "rt_r5_jenc_hw") {
		return xaR5aJencIr(lbl)
	} else if alEqual(fname, "rt_r5_vp8l_xform_hw") {
		return xaR5aVp8lXformIr(lbl)
	} else if alEqual(fname, "rt_r5_idct8x8_hw") {
		return xaR5aIdct8x8Ir(lbl)
	} else if alEqual(fname, "rt_r5_fdct8x8_hw") {
		return xaR5aFdct8x8Ir(lbl)
	} else if alEqual(fname, "rt_r5_vp8_lpf_hw") {
		return xaR5aVp8LpfIr(lbl)
	} else {
		return nil
	}
}

// Load access width in bytes for simple GPR loads usable as gap-1 `x16 -> x17` middle ops, or 0.
// local
func xaBeA64G1LoadSz(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldr-x"), alSym("ldur-x"):
		return 8
	case alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"):
		return 4
	case alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"):
		return 2
	case alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"):
		return 1
	default:
		return 0
	}
}

// True when `ins` is a safe middle op writing `x16` that can be retargeted to `x17` and hoisted across `(str/stur 16 B o0)`.
// local
func xaBeA64G1X16MidOkP(ins any, b any, o0 any) any {
	op := alHead(ins)
	if (!(alEqual(nth(1, ins), 16))) {
		return nil
	} else {
		ud := xaBeA64PeepLiveUd(ins, 0, 0, nil)
		use := (ud & 536870911)
		if (!((use & 131072) == 0)) {
			return nil
		} else {
			lsz := xaBeA64G1LoadSz(op)
			if (lsz > 0) {
				lb := nth(2, ins)
				lo := nth(3, ins)
				return (((lb == 29) && (b == 28)) ||
					((lb == 28) && (b == 29)) ||
					((lb == b) && ((alWrap((lo + lsz)) <= o0) || (alWrap((o0 + 8)) <= lo))))
			} else if alTruthy(func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case alSym("movz"), alSym("movn"), alSym("mov-rr"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("add-r"), alSym("sub-r"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"), alSym("neg-r"), alSym("mvn-r"), alSym("mul"), alSym("madd"), alSym("msub"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("ror-i32"), alSym("ror-i64"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"):
					return true
				default:
					return nil
				}
			}()) {
				return true
			} else {
				return nil
			}
		}
	}
}

// Pair `(str/stur r0 B o0); mid; (str/stur r2 B o2)` via either gap-1 `x16 -> x17` rename or pure-op hoist, or nil.
func xaBeA64PairGap1Store(xs any, x17Ok any) any {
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
			(!(alTruthy(nth(1, m0)))) &&
			(!(alTruthy(nth(1, m2)))) &&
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
			okAlign := alAnd(alOr(fwd, func() any { return rev }), func() any { return ((lo & 7) == 0) })
			q := func() any { if alTruthy(okAlign) { return alDiv(lo, 8) }; return 999 }()
			okBase := alAnd(
				okAlign,
				func() any {
					return ((q >= -64) &&
						(q <= 63) &&
						(!(b == 16)) &&
						(!(b == 17)) &&
						((!(b == 28)) || (lo >= 232)) &&
						(!((b == 29) && (lo >= -16) && (lo <= 8))))
				},
			)
			if (!alTruthy(okBase)) {
				return nil
			} else if ((r0 == 16) &&
				(r2 == 16) &&
				alTruthy(xaBeA64G1X16MidOkP(i1, b, o0)) &&
				((alTruthy(x17Ok) && alTruthy(xaBeA64PeepGprDeadInP(tail, 17, 24))) ||
					(pairp(tail) && alTruthy(xaBeA64PeepGprDeadInP(tail, 17, 24)))) &&
				alTruthy(xaBeA64PeepGprDeadInP(tail, 16, 24))) {
				i1n := alCons(alHead(i1), alCons(17, alTail(alTail(i1))))
				rlo := func() any { if alTruthy(fwd) { return 16 }; return 17 }()
				rhi := func() any { if alTruthy(fwd) { return 17 }; return 16 }()
				return alCons(tail, []any{i1n, []any{alSym("stp-off"), rlo, rhi, b, q}})
			} else if ((!(r0 == r2)) &&
				(r2 < 29) &&
				(!(r2 == b)) &&
				alEqual(nth(1, i1), r2) &&
				(alTruthy(xaBeA64PeepPureRegMidP(i1)) ||
					alTruthy(func() any {
						lsz := xaBeA64G1LoadSz(alHead(i1))
						return alAnd(
							(lsz > 0),
							func() any {
								return func() any {
									lb := nth(2, i1)
									lo1 := nth(3, i1)
									return (((lb == 29) && (b == 28)) ||
										((lb == 28) && (b == 29)) ||
										((lb == b) && ((alWrap((lo1 + lsz)) <= o0) || (alWrap((o0 + 8)) <= lo1))))
								}()
							},
						)
					}()))) {
				rlo := func() any { if alTruthy(fwd) { return r0 }; return r2 }()
				rhi := func() any { if alTruthy(fwd) { return r2 }; return r0 }()
				return alCons(tail, []any{i1, []any{alSym("stp-off"), rlo, rhi, b, q}})
			} else if ((b == 29) &&
				alEq(alHead(i1), alSym("ldp-off")) &&
				(nth(3, i1) == 29) &&
				alTruthy(func() any {
					ra := nth(1, i1)
					rb := nth(2, i1)
					lo1 := alWrap((nth(4, i1) * 8))
					return ((!(ra == 29)) &&
						(!(rb == 29)) &&
						(!(ra == r2)) &&
						(!(rb == r2)) &&
						((alWrap((lo1 + 16)) <= lo) || (alWrap((lo + 16)) <= lo1)))
				}())) {
				rlo := func() any { if alTruthy(fwd) { return r0 }; return r2 }()
				rhi := func() any { if alTruthy(fwd) { return r2 }; return r0 }()
				return alCons(tail, []any{[]any{alSym("stp-off"), rlo, rhi, 29, q}, i1})
			} else {
				return nil
			}
		}
	}
}

// Adjacent + safe-slot gap-1 `ldp`/`stp` pairing pass run after `post-peep` to fuse newly exposed `xzr`, spill-reload, and CSE-cleared pairs.
// local
func xaBeA64PpRePairLoop(xs any, fpOnly any, safeMin any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (alTail(xs) == nil) {
		return reverse(alCons(alHead(xs), acc))
	} else {
		i0 := alHead(xs)
		i1 := alHead(alTail(xs))
		m0 := func() any { if alTruthy(fpOnly) { return xaBeA64PeepMemInfo(i0) }; return nil }()
		p := func() any { if (alTruthy(fpOnly) && ((m0 == nil) || (!(nth(3, m0) == 29)))) { return nil }; return xaBeA64PeepTryPairLdst(i0, i1) }()
		if (!(p == nil)) {
			return xaBeA64PpRePairLoop(alTail(alTail(xs)), fpOnly, safeMin, alCons(p, acc))
		} else {
			g1 := func() any {
				if (alTail(alTail(xs)) == nil) {
					return nil
				} else {
					return alOr(
						func() any { if alTruthy(fpOnly) { return nil }; return xaBeA64PpGap1Safe(xs, safeMin) }(),
						func() any {
							return xaBeA64PpGap1Load(xs, fpOnly, safeMin)
						},
					)
				}
			}()
			if (!(g1 == nil)) {
				return xaBeA64PpRePairLoop(alHead(g1), fpOnly, safeMin, xaRevPrepend(alTail(g1), acc))
			} else {
				return xaBeA64PpRePairLoop(alTail(xs), fpOnly, safeMin, alCons(i0, acc))
			}
		}
	}
}

// Safe gap-1 store pairing after `post-peep`: either middle op loads a private `[x29, safe-min..-16]` slot while
// storing to heap `b != 29`, OR stores target private `[x29, safe-min..-16]` slots while middle op loads heap `lb < 29`.
// local
func xaBeA64PpGap1Safe(xs any, safeMin any) any {
	i0 := nth(0, xs)
	i1 := nth(1, xs)
	i2 := nth(2, xs)
	tail := alTail(alTail(alTail(xs)))
	m0 := xaBeA64PeepMemInfo(i0)
	m2 := xaBeA64PeepMemInfo(i2)
	lsz := xaBeA64G1LoadSz(alHead(i1))
	if (!((!(m0 == nil)) &&
		(!(m2 == nil)) &&
		(lsz > 0) &&
		alEq(nth(0, m0), alSym("x")) &&
		alEq(nth(0, m2), alSym("x")) &&
		(!(alTruthy(nth(1, m0)))) &&
		(!(alTruthy(nth(1, m2)))) &&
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
		okAlign := alAnd(alOr(fwd, func() any { return rev }), func() any { return ((lo & 7) == 0) })
		q := func() any { if alTruthy(okAlign) { return alDiv(lo, 8) }; return 999 }()
		lb := nth(2, i1)
		lo1 := nth(3, i1)
		disjA := ((b < 29) && (lb == 29) && (lo1 >= safeMin) && (lo1 < -8) && ((!(b == 28)) || (lo >= 232)))
		disjB := ((b == 29) && (lo >= safeMin) && (lo < -16) && (lb < 29) && (!(lb == 16)) && (!(lb == 17)))
		okBase := alAnd(
			okAlign,
			func() any {
				return alAnd(
					(q >= -64),
					func() any {
						return alAnd(
							(q <= 63),
							func() any {
								return alAnd(
									(!(b == 16)),
									func() any {
										return alAnd((!(b == 17)), func() any { return alOr(disjA, func() any { return disjB }) })
									},
								)
							},
						)
					},
				)
			},
		)
		if (!alTruthy(okBase)) {
			return nil
		} else if ((r0 == 16) &&
			(r2 == 16) &&
			alEqual(nth(1, i1), 16) &&
			(!(lb == 17)) &&
			pairp(tail) &&
			alTruthy(xaBeA64PeepGprDeadInP(tail, 17, 24)) &&
			alTruthy(xaBeA64PeepGprDeadInP(tail, 16, 24))) {
			i1n := alCons(alHead(i1), alCons(17, alTail(alTail(i1))))
			rlo := func() any { if alTruthy(fwd) { return 16 }; return 17 }()
			rhi := func() any { if alTruthy(fwd) { return 17 }; return 16 }()
			return alCons(tail, []any{i1n, []any{alSym("stp-off"), rlo, rhi, b, q}})
		} else if ((!(r0 == r2)) && (r2 < 29) && (!(r2 == b)) && alEqual(nth(1, i1), r2)) {
			rlo := func() any { if alTruthy(fwd) { return r0 }; return r2 }()
			rhi := func() any { if alTruthy(fwd) { return r2 }; return r0 }()
			return alCons(tail, []any{i1, []any{alSym("stp-off"), rlo, rhi, b, q}})
		} else {
			return nil
		}
	}
}

// Run lightweight adjacent + safe-slot gap-1 `ldp`/`stp` pairing after `post-peep` rules.
func xaBeA64PpRePair(xs any, fpOnly any, safeMin any) any {
	return xaBeA64PpRePairLoop(xs, fpOnly, safeMin, nil)
}

// True when opcode `op` is a pure single-GPR-def whose operand 1 can be retargeted to an immediately following `mov-rr`.
// local
func xaBeA64PpRetgtOkOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("movz"), alSym("movn"), alSym("add-i"), alSym("add-i12"), alSym("sub-i"), alSym("sub-i12"), alSym("add-r"), alSym("sub-r"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("madd"), alSym("msub"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("ror-i32"), alSym("ror-i64"), alSym("ubfm"), alSym("sbfm"), alSym("rbit"), alSym("clz"), alSym("rev"), alSym("rev32"), alSym("neg-r"), alSym("mvn-r"), alSym("cset"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("fmov-xd"), alSym("fmov-xs"), alSym("fcvtzs-xd"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"), alSym("ldr-x"), alSym("ldur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"):
		return true
	default:
		return nil
	}
}

// Fold `(orr-bm/orr-bm0 r 31 immr imms)` + `(and-r/orr-r/eor-r/tst-r ...)` using `r` into 1-insn `*-bm`/`*-bm0`.
// local
func xaBeA64PpFoldBm(ins any, i1 any, tail any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any) any {
	op := alHead(ins)
	r := nth(1, ins)
	immr := nth(3, ins)
	imms := nth(4, ins)
	bm0 := alEq(op, alSym("orr-bm0"))
	op1 := alHead(i1)
	if ((alEq(op1, alSym("and-r")) || alEq(op1, alSym("orr-r")) || alEq(op1, alSym("eor-r"))) &&
		(nth(1, i1) < 31) &&
		(nth(2, i1) < 31) &&
		(nth(3, i1) < 31)) {
		d := nth(1, i1)
		a := nth(2, i1)
		b := nth(3, i1)
		other := func() any {
			if ((b == r) && (!(a == r))) {
				return a
			} else if ((a == r) && (!(b == r))) {
				return b
			} else {
				return -1
			}
		}()
		if ((other >= 0) &&
			((d == r) ||
				alTruthy(xaBeA64PpDeadAfterP(r, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)))) {
			nop := func() any {
				__xar_case_k := op1
				switch __xar_case_k {
				case alSym("and-r"):
					if alTruthy(bm0) {
						return alSym("and-bm0")
					} else {
						return alSym("and-bm")
					}
				case alSym("orr-r"):
					if alTruthy(bm0) {
						return alSym("orr-bm0")
					} else {
						return alSym("orr-bm")
					}
				default:
					if alTruthy(bm0) {
						return alSym("eor-bm0")
					} else {
						return alSym("eor-bm")
					}
				}
			}()
			return alCons([]any{nop, d, other, immr, imms}, tail)
		} else {
			return nil
		}
	} else if (alEq(op1, alSym("tst-r")) && (nth(1, i1) < 31) && (nth(2, i1) < 31)) {
		a := nth(1, i1)
		b := nth(2, i1)
		other := func() any {
			if ((b == r) && (!(a == r))) {
				return a
			} else if ((a == r) && (!(b == r))) {
				return b
			} else {
				return -1
			}
		}()
		if ((other >= 0) &&
			alTruthy(xaBeA64PpDeadAfterP(r, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))) {
			return alCons([]any{
				func() any { if alTruthy(bm0) { return alSym("tst-bm0") }; return alSym("tst-bm") }(),
				other,
				immr,
				imms,
			}, tail)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Fold CFG-dead `ubfm`/`sbfm` shift + ALU/cmp/tst/`and-bm`/`sbfm` or 3-insn `lsr+lsl+orr` -> `ror-i64`.
// local
func xaBeA64PpFoldShift(ins any, i1 any, tail any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any) any {
	d := nth(1, ins)
	rn := nth(2, ins)
	op1 := alHead(i1)
	sk := xaBeA64PeepShiftKind(ins)
	if ((sk == nil) || (!(rn < 31)) || (!(d < 31))) {
		return nil
	} else if (alEq(alHead(ins), alSym("ubfm")) &&
		alEq(op1, alSym("ubfm")) &&
		pairp(tail) &&
		alEq(alHead(alHead(tail)), alSym("orr-r")) &&
		(nth(2, i1) == rn) &&
		(!(d == rn)) &&
		(!(nth(1, i1) == rn)) &&
		(!(d == nth(1, i1)))) {
		t2 := nth(1, i1)
		i2 := alHead(tail)
		tail2 := alTail(tail)
		dst := nth(1, i2)
		a := nth(2, i2)
		b := nth(3, i2)
		s := func() any {
			if ((nth(4, ins) == 63) &&
				(nth(3, ins) > 0) &&
				(nth(3, i1) == nth(3, ins)) &&
				(nth(4, i1) == alWrap((nth(3, ins) - 1)))) {
				return nth(3, ins)
			} else if ((nth(4, i1) == 63) &&
				(nth(3, i1) > 0) &&
				(nth(3, ins) == nth(3, i1)) &&
				(nth(4, ins) == alWrap((nth(3, i1) - 1)))) {
				return nth(3, i1)
			} else {
				return 0
			}
		}()
		if ((s > 0) &&
			(dst < 31) &&
			(((a == d) && (b == t2)) || ((a == t2) && (b == d))) &&
			((dst == d) ||
				alTruthy(xaBeA64PpDeadAfterP(d, tail2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))) &&
			((dst == t2) ||
				alTruthy(xaBeA64PpDeadAfterP(t2, tail2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)))) {
			return alCons([]any{alSym("ror-i64"), dst, rn, s}, tail2)
		} else {
			return nil
		}
	} else if ((alEq(alHead(sk), alSym("lsr")) || alEq(alHead(sk), alSym("asr"))) &&
		alEq(op1, alSym("and-bm")) &&
		alEqual(nth(2, i1), d) &&
		alEqual(nth(3, i1), 0) &&
		(alWrap((alTail(sk) + nth(4, i1))) <= 63) &&
		(nth(1, i1) < 31) &&
		(alEqual(nth(1, i1), d) ||
			alTruthy(xaBeA64PpDeadAfterP(d, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)))) {
		return alCons([]any{alSym("ubfm"), nth(1, i1), rn, alTail(sk), alWrap((alTail(sk) + nth(4, i1)))}, tail)
	} else if (alEq(alHead(sk), alSym("asr")) &&
		alEq(op1, alSym("sbfm")) &&
		alEqual(nth(2, i1), d) &&
		alEqual(nth(3, i1), 0) &&
		(alWrap((alTail(sk) + nth(4, i1))) <= 63) &&
		(nth(1, i1) < 31) &&
		(alEqual(nth(1, i1), d) ||
			alTruthy(xaBeA64PpDeadAfterP(d, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)))) {
		return alCons([]any{alSym("sbfm"), nth(1, i1), rn, alTail(sk), alWrap((alTail(sk) + nth(4, i1)))}, tail)
	} else if (alEq(op1, alSym("cmp-r")) &&
		alEqual(nth(2, i1), d) &&
		(!(alEqual(nth(1, i1), d))) &&
		(nth(1, i1) < 31) &&
		alTruthy(xaBeA64PpDeadAfterP(d, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))) {
		return alCons([]any{
			func() any {
				__xar_case_k := alHead(sk)
				switch __xar_case_k {
				case alSym("lsl"):
					return alSym("cmp-r-lsl")
				case alSym("lsr"):
					return alSym("cmp-r-lsr")
				default:
					return alSym("cmp-r-asr")
				}
			}(),
			nth(1, i1),
			rn,
			alTail(sk),
		}, tail)
	} else if (alEq(op1, alSym("tst-r")) &&
		alTruthy(xaBeA64PpDeadAfterP(d, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))) {
		a := nth(1, i1)
		b := nth(2, i1)
		top := func() any {
			__xar_case_k := alHead(sk)
			switch __xar_case_k {
			case alSym("lsl"):
				return alSym("tst-r-lsl")
			case alSym("lsr"):
				return alSym("tst-r-lsr")
			default:
				return alSym("tst-r-asr")
			}
		}()
		if (alEqual(b, d) && (!(alEqual(a, d))) && (a < 31)) {
			return alCons([]any{top, a, rn, alTail(sk)}, tail)
		} else if (alEqual(a, d) && (!(alEqual(b, d))) && (b < 31)) {
			return alCons([]any{top, b, rn, alTail(sk)}, tail)
		} else {
			return nil
		}
	} else {
		mop := xaBeA64PeepShOp(op1, alHead(sk))
		if ((mop == nil) ||
			(!(nth(1, i1) < 31)) ||
			(!(alEqual(nth(1, i1), d) ||
				alTruthy(xaBeA64PpDeadAfterP(d, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))))) {
			return nil
		} else {
			dst := nth(1, i1)
			a := nth(2, i1)
			b := nth(3, i1)
			if (alEqual(b, d) && (!(alEqual(a, d))) && (a < 31)) {
				return alCons([]any{mop, dst, a, rn, alTail(sk)}, tail)
			} else if ((!(alEq(op1, alSym("sub-r")))) && alEqual(a, d) && (!(alEqual(b, d))) && (b < 31)) {
				return alCons([]any{mop, dst, b, rn, alTail(sk)}, tail)
			} else {
				return nil
			}
		}
	}
}

// True when `ins` is a pure non-flag-touching op safe to cross for `cset r cc; <1..3 ops>; cmp-i r 0; csel`.
// local
func xaBeA64PpNoflagMidP(ins any, r any) any {
	op := alHead(ins)
	return alAnd(
		func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("ldr-x"), alSym("ldur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("ldr-d"), alSym("ldur-d"), alSym("ldr-s"), alSym("ldur-s"), alSym("ldr-q"), alSym("ldur-q"), alSym("movz"), alSym("movn"), alSym("movk"), alSym("mov-rr"), alSym("orr-bm"), alSym("orr-bm0"), alSym("and-bm"), alSym("and-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("add-r"), alSym("sub-r"), alSym("ubfm"), alSym("sbfm"), alSym("neg-r"), alSym("mvn-r"):
				return true
			default:
				return nil
			}
		}(),
		func() any {
			return func() any {
				ud := xaBeA64PeepLiveUd(ins, 0, 0, nil)
				rb := alWrap(alShl(1, r))
				return (((ud & rb) == 0) &&
					((alShr(ud, 29) & rb) == 0) &&
					(!(alEq(op, alSym("movk")) && alEqual(nth(1, ins), r))))
			}()
		},
	)
}

// Scan across 1..3 flag-preserving ops after `(cset r cc)` for `(cmp-i r 0); (csel dst a b ne/eq)`, returning `(out-xs . tail)` or nil.
// local
func xaBeA64PpFoldCsetGap(r any, cc any, xs any, mids any, rem int64, lblM any, linM any, flagM any, callUseM any, singleRetP any, rawMvP any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return nil
	} else {
		i0 := alHead(xs)
		i1 := alHead(alTail(xs))
		tail := alTail(alTail(xs))
		if (pairp(mids) &&
			alEq(alHead(i0), alSym("cmp-i")) &&
			alEqual(nth(1, i0), r) &&
			alEqual(nth(2, i0), 0) &&
			alEq(alHead(i1), alSym("csel")) &&
			(!(alEqual(nth(2, i1), r))) &&
			(!(alEqual(nth(3, i1), r))) &&
			(alEqual(nth(4, i1), "ne") || alEqual(nth(4, i1), "eq") || alEqual(nth(4, i1), "e")) &&
			(alEqual(nth(1, i1), r) ||
				alTruthy(xaBeA64PpDeadAfterP(r, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))) &&
			(!(flagM == nil)) &&
			alTruthy(xaBeA64PeepFlagsDeadNextP(tail, flagM, 16))) {
			eff := func() any { if alEqual(nth(4, i1), "ne") { return cc }; return xaBeA64InvertCc(cc) }()
			return alCons(xaAppendFast(
				reverse(mids),
				[]any{[]any{alSym("csel"), nth(1, i1), nth(2, i1), nth(3, i1), eff}},
			), tail)
		} else if ((rem > 0) && alTruthy(xaBeA64PpNoflagMidP(i0, r))) {
			return xaBeA64PpFoldCsetGap(
				r,
				cc,
				alTail(xs),
				alCons(i0, mids),
				alWrap((rem - 1)),
				lblM,
				linM,
				flagM,
				callUseM,
				singleRetP,
				rawMvP,
			)
		} else {
			return nil
		}
	}
}

// Public entry to `xa-be-a64-pp-fold-shift` for gap-1 shift fusion in `xa_be_a64_media_leaf.aln`.
func xaBeA64PpFoldShiftPub(ins any, i1 any, tail any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any) any {
	return xaBeA64PpFoldShift(ins, i1, tail, lblM, linM, callUseM, singleRetP, rawMvP)
}

// Fold `(mov-rr r s)` into immediately following register-offset load/store `(ldr/str-r* rt rn rm sbit)`.
// local
func xaBeA64PpFoldMovLdrx(r any, s any, i1 any, tail any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any) any {
	return xaBeA64PpFoldMovMemrx(r, s, i1, tail, lblM, linM, callUseM, singleRetP, rawMvP)
}

// CFG-liveness post-peephole extension: bitmask fold, shift-ALU/ubfx/sbfx/ror, mul->madd/msub, tst->tbz/tbnz, mov retarget/ldrx.
func xaBeA64PpExtRule(ins any, r1 any, lblM any, linM any, flagM any, callUseM any, singleRetP any, rawMvP any) any {
	if (r1 == nil) {
		return nil
	} else {
		op := alHead(ins)
		i1 := alHead(r1)
		tail := alTail(r1)
		if ((alEq(op, alSym("orr-bm")) || alEq(op, alSym("orr-bm0"))) &&
			alEqual(nth(2, ins), 31) &&
			(nth(1, ins) < 31) &&
			(!(xaBeA64PpFoldBm(ins, i1, tail, lblM, linM, callUseM, singleRetP, rawMvP) == nil))) {
			return xaBeA64PpFoldBm(ins, i1, tail, lblM, linM, callUseM, singleRetP, rawMvP)
		} else if ((alEq(op, alSym("ubfm")) || alEq(op, alSym("sbfm"))) &&
			(!(xaBeA64PpFoldShift(ins, i1, tail, lblM, linM, callUseM, singleRetP, rawMvP) == nil))) {
			return xaBeA64PpFoldShift(ins, i1, tail, lblM, linM, callUseM, singleRetP, rawMvP)
		} else if (alEq(op, alSym("mul")) &&
			(alEq(alHead(i1), alSym("add-r")) || alEq(alHead(i1), alSym("sub-r"))) &&
			(nth(1, ins) < 31) &&
			(nth(2, ins) < 31) &&
			(nth(3, ins) < 31) &&
			(nth(1, i1) < 31) &&
			(nth(2, i1) < 31) &&
			(nth(3, i1) < 31) &&
			(alEqual(nth(1, i1), nth(1, ins)) ||
				alTruthy(xaBeA64PpDeadAfterP(nth(1, ins), tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)))) {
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
		} else if (alEq(op, alSym("tst-bm")) &&
			alEqual(nth(3, ins), 0) &&
			(nth(1, ins) < 31) &&
			alEq(alHead(i1), alSym("bcond")) &&
			(alEqual(nth(1, i1), "eq") || alEqual(nth(1, i1), "e") || alEqual(nth(1, i1), "ne")) &&
			(!(flagM == nil)) &&
			alTruthy(xaBeA64PeepFlagsDeadBothP(tail, nth(2, i1), flagM))) {
			bit := (alWrap((64 - nth(2, ins))) & 63)
			return alCons([]any{
				func() any { if alEqual(nth(1, i1), "ne") { return alSym("tbnz") }; return alSym("tbz") }(),
				nth(1, ins),
				bit,
				nth(2, i1),
			}, tail)
		} else if (alEq(alHead(i1), alSym("mov-rr")) &&
			alTruthy(xaBeA64PpRetgtOkOpP(op)) &&
			(nth(1, ins) < 29) &&
			(nth(1, i1) < 29) &&
			(nth(2, i1) == nth(1, ins)) &&
			(!(nth(1, i1) == nth(1, ins))) &&
			alTruthy(xaBeA64PpDeadAfterP(nth(1, ins), tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32))) {
			return alCons(alCons(op, alCons(nth(1, i1), alTail(alTail(ins)))), tail)
		} else if (alEq(op, alSym("mov-rr")) &&
			(nth(1, ins) < 29) &&
			(nth(2, ins) < 29) &&
			(!(nth(1, ins) == nth(2, ins))) &&
			(!(xaBeA64PpFoldMovLdrx(
				nth(1, ins),
				nth(2, ins),
				i1,
				tail,
				lblM,
				linM,
				callUseM,
				singleRetP,
				rawMvP,
			) == nil))) {
			return xaBeA64PpFoldMovLdrx(
				nth(1, ins),
				nth(2, ins),
				i1,
				tail,
				lblM,
				linM,
				callUseM,
				singleRetP,
				rawMvP,
			)
		} else {
			return xaBeA64PpExtRuleW2(ins, i1, tail, lblM, linM, callUseM, singleRetP, rawMvP)
		}
	}
}

// Try non-adjacent `cset r cc; <1..3 non-flag ops>; cmp-i r 0; csel` fold, returning `(out-xs . tail)` or nil.
func xaBeA64PpTryCsetGap(ins any, r1 any, lblM any, linM any, flagM any, callUseM any, singleRetP any, rawMvP any) any {
	if (alEq(alHead(ins), alSym("cset")) && (nth(1, ins) < 29) && (xaBeA64CcCode(nth(2, ins)) < 14)) {
		return xaBeA64PpFoldCsetGap(
			nth(1, ins),
			nth(2, ins),
			r1,
			nil,
			3,
			lblM,
			linM,
			flagM,
			callUseM,
			singleRetP,
			rawMvP,
		)
	} else {
		return nil
	}
}

// Remove every entry `(k -> expr)` in `vm` where `k` or `expr`'s source reg is overwritten by bitmask `dm`.
// local
func xaBeA64VcseKill(ks any, dm any, vm any) any {
	if (ks == nil) {
		return vm
	} else {
		k := alHead(ks)
		e := alGet(vm, k)
		hit := alOr(
			(!((dm & alWrap(alShl(1, k))) == 0)),
			func() any {
				return alAnd(
					pairp(e),
					func() any {
						return func() any {
							t0 := alHead(e)
							return ((alEq(t0, alSym("add-i")) ||
									alEq(t0, alSym("sub-i")) ||
									alEq(t0, alSym("sbfm")) ||
									alEq(t0, alSym("ubfm"))) &&
								(!((dm & alWrap(alShl(1, nth(1, e)))) == 0)))
						}()
					},
				)
			},
		)
		return xaBeA64VcseKill(
			alTail(ks),
			dm,
			func() any { if alTruthy(hit) { return alDel(vm, k) }; return vm }(),
		)
	}
}

// Extract trackable pure value-number expression `(tag ...)` for GPR def `ins`, or nil.
// local
func xaBeA64VcseExpr(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("add-i"), alSym("sub-i"):
		if ((nth(1, ins) < 29) && (nth(2, ins) < 29) && (!(nth(1, ins) == nth(2, ins)))) {
			return []any{op, nth(2, ins), nth(3, ins)}
		} else {
			return nil
		}
	case alSym("movz"), alSym("movn"):
		if (nth(1, ins) < 29) {
			return []any{op, nth(2, ins), nth(3, ins)}
		} else {
			return nil
		}
	case alSym("orr-bm"), alSym("orr-bm0"):
		if ((nth(1, ins) < 29) && alEqual(nth(2, ins), 31)) {
			return []any{op, nth(3, ins), nth(4, ins)}
		} else {
			return nil
		}
	case alSym("sbfm"), alSym("ubfm"):
		if ((nth(1, ins) < 29) && (nth(2, ins) < 29) && (!(nth(1, ins) == nth(2, ins)))) {
			return []any{op, nth(2, ins), nth(3, ins), nth(4, ins)}
		} else {
			return nil
		}
	default:
		return nil
	}
}

// Fold `and-r`/`orr-r`/`eor-r`/`tst-r` when one operand is tracked in `vm` as an `orr-bm`/`orr-bm0` bitmask constant.
// local
func xaBeA64VcseBmFold(ins any, vm any) any {
	op := alHead(ins)
	if ((alEq(op, alSym("and-r")) || alEq(op, alSym("orr-r")) || alEq(op, alSym("eor-r"))) &&
		(nth(1, ins) < 31) &&
		(nth(2, ins) < 31) &&
		(nth(3, ins) < 31)) {
		d := nth(1, ins)
		a := nth(2, ins)
		b := nth(3, ins)
		eb := func() any { if alHas(vm, b) { return alGet(vm, b) }; return nil }()
		ea := func() any {
			if (((eb == nil) || (!(alEq(alHead(eb), alSym("orr-bm")) || alEq(alHead(eb), alSym("orr-bm0"))))) &&
				alHas(vm, a)) {
				return alGet(vm, a)
			} else {
				return nil
			}
		}()
		useB := (pairp(eb) &&
			(alEq(alHead(eb), alSym("orr-bm")) || alEq(alHead(eb), alSym("orr-bm0"))) &&
			(!(a == b)))
		useA := ((!alTruthy(useB)) &&
			pairp(ea) &&
			(alEq(alHead(ea), alSym("orr-bm")) || alEq(alHead(ea), alSym("orr-bm0"))) &&
			(!(a == b)))
		if alTruthy(useB) {
			bm0 := alEq(alHead(eb), alSym("orr-bm0"))
			return []any{
				func() any {
					__xar_case_k := op
					switch __xar_case_k {
					case alSym("and-r"):
						if alTruthy(bm0) {
							return alSym("and-bm0")
						} else {
							return alSym("and-bm")
						}
					case alSym("orr-r"):
						if alTruthy(bm0) {
							return alSym("orr-bm0")
						} else {
							return alSym("orr-bm")
						}
					default:
						if alTruthy(bm0) {
							return alSym("eor-bm0")
						} else {
							return alSym("eor-bm")
						}
					}
				}(),
				d,
				a,
				nth(1, eb),
				nth(2, eb),
			}
		} else if alTruthy(useA) {
			bm0 := alEq(alHead(ea), alSym("orr-bm0"))
			return []any{
				func() any {
					__xar_case_k := op
					switch __xar_case_k {
					case alSym("and-r"):
						if alTruthy(bm0) {
							return alSym("and-bm0")
						} else {
							return alSym("and-bm")
						}
					case alSym("orr-r"):
						if alTruthy(bm0) {
							return alSym("orr-bm0")
						} else {
							return alSym("orr-bm")
						}
					default:
						if alTruthy(bm0) {
							return alSym("eor-bm0")
						} else {
							return alSym("eor-bm")
						}
					}
				}(),
				d,
				b,
				nth(1, ea),
				nth(2, ea),
			}
		} else {
			return nil
		}
	} else if (alEq(op, alSym("tst-r")) && (nth(1, ins) < 31) && (nth(2, ins) < 31)) {
		a := nth(1, ins)
		b := nth(2, ins)
		eb := func() any { if alHas(vm, b) { return alGet(vm, b) }; return nil }()
		ea := func() any {
			if (((eb == nil) || (!(alEq(alHead(eb), alSym("orr-bm")) || alEq(alHead(eb), alSym("orr-bm0"))))) &&
				alHas(vm, a)) {
				return alGet(vm, a)
			} else {
				return nil
			}
		}()
		if (pairp(eb) &&
			(alEq(alHead(eb), alSym("orr-bm")) || alEq(alHead(eb), alSym("orr-bm0"))) &&
			(!(a == b))) {
			return []any{
				func() any { if alEq(alHead(eb), alSym("orr-bm0")) { return alSym("tst-bm0") }; return alSym("tst-bm") }(),
				a,
				nth(1, eb),
				nth(2, eb),
			}
		} else if (pairp(ea) &&
			(alEq(alHead(ea), alSym("orr-bm")) || alEq(alHead(ea), alSym("orr-bm0"))) &&
			(!(a == b))) {
			return []any{
				func() any { if alEq(alHead(ea), alSym("orr-bm0")) { return alSym("tst-bm0") }; return alSym("tst-bm") }(),
				b,
				nth(1, ea),
				nth(2, ea),
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Intersect two available-expression maps (`'top` is the lattice identity element).
// local
func xaBeA64AcseMeetKeys(ks any, m1 any, m2 any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		v := alGet(m1, k)
		return xaBeA64AcseMeetKeys(
			alTail(ks),
			m1,
			m2,
			func() any { if (alHas(m2, k) && alEqual(alGet(m2, k), v)) { return alPut(acc, k, v) }; return acc }(),
		)
	}
}

// Lattice meet `m1 ^ m2` for forward available-expression dataflow.
// local
func xaBeA64AcseMeet(m1 any, m2 any) any {
	if alEq(m1, alSym("top")) {
		return m2
	} else if alEq(m2, alSym("top")) {
		return m1
	} else if ((alLen(m1) == 0) || (alLen(m2) == 0)) {
		return map[any]any{}
	} else {
		return xaBeA64AcseMeetKeys(mapKeys(m1), m1, m2, map[any]any{})
	}
}

// True when two available-expression maps have identical key/value bindings.
// local
func xaBeA64AcseEqKeys(ks any, m1 any, m2 any) any {
	if (ks == nil) {
		return true
	} else if (alHas(m2, alHead(ks)) && alEqual(alGet(m1, alHead(ks)), alGet(m2, alHead(ks)))) {
		return xaBeA64AcseEqKeys(alTail(ks), m1, m2)
	} else {
		return nil
	}
}

// Compare two available-expression states (`'top` or map) for fixpoint convergence.
// local
func xaBeA64AcseStateEqP(a any, b any) any {
	if alEq(a, b) {
		return true
	} else if (alEq(a, alSym("top")) || alEq(b, alSym("top"))) {
		return nil
	} else if (!(alLen(a) == alLen(b))) {
		return nil
	} else {
		return xaBeA64AcseEqKeys(mapKeys(a), a, b)
	}
}

// Split AArch64 IR list `xs` into basic blocks `(vec-of (list insns-list succ-lbls ft-p))` + `lbl -> bid` map, or nil if `br`.
// local
func xaBeA64AcseSplit(xs any, bid int64, curRev any, lblM any, blksRev any) any {
	if (xs == nil) {
		all := func() any { if pairp(curRev) { return alCons([]any{reverse(curRev), nil, nil}, blksRev) }; return blksRev }()
		return alCons(xaAirListToVec(reverse(all)), lblM)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if alEq(op, alSym("br")) {
			return nil
		} else if alEq(op, alSym("lbl")) {
			if (curRev == nil) {
				return xaBeA64AcseSplit(r1, bid, []any{ins}, alPut(lblM, alHead(alTail(ins)), bid), blksRev)
			} else {
				nb := alWrap((bid + 1))
				return xaBeA64AcseSplit(
					r1,
					nb,
					[]any{ins},
					alPut(lblM, alHead(alTail(ins)), nb),
					alCons([]any{reverse(curRev), nil, true}, blksRev),
				)
			}
		} else if (alEq(op, alSym("b")) || alEq(op, alSym("b-far"))) {
			return xaBeA64AcseSplit(
				r1,
				alWrap((bid + 1)),
				nil,
				lblM,
				alCons([]any{reverse(alCons(ins, curRev)), []any{alHead(alTail(ins))}, nil}, blksRev),
			)
		} else if (alEq(op, alSym("ret")) || alEq(op, alSym("brk"))) {
			return xaBeA64AcseSplit(
				r1,
				alWrap((bid + 1)),
				nil,
				lblM,
				alCons([]any{reverse(alCons(ins, curRev)), nil, nil}, blksRev),
			)
		} else if alTruthy(func() any {
			tgt := xaBeA64LhJmpTgt(ins)
			return (!(tgt == nil))
		}()) {
			return xaBeA64AcseSplit(
				r1,
				alWrap((bid + 1)),
				nil,
				lblM,
				alCons([]any{reverse(alCons(ins, curRev)), []any{xaBeA64LhJmpTgt(ins)}, true}, blksRev),
			)
		} else {
			return xaBeA64AcseSplit(r1, bid, alCons(ins, curRev), lblM, blksRev)
		}
	}
}

// Transfer one basic block's instruction list `insns` through available-expression map `vm`, returning `out-vm`.
// local
func xaBeA64AcseXfer(insns any, vm any) any {
	if (insns == nil) {
		return vm
	} else {
		ins := alHead(insns)
		op := alHead(ins)
		r1 := alTail(insns)
		if (alEq(op, alSym("bl")) || alEq(op, alSym("blr")) || alEq(op, alSym("svc"))) {
			return xaBeA64AcseXfer(r1, map[any]any{})
		} else if alTruthy(func() any {
			e := xaBeA64VcseExpr(ins)
			return (!(e == nil))
		}()) {
			e := xaBeA64VcseExpr(ins)
			d := nth(1, ins)
			if (alHas(vm, d) && alEqual(alGet(vm, d), e)) {
				return xaBeA64AcseXfer(r1, vm)
			} else {
				return xaBeA64AcseXfer(r1, alPut(xaBeA64VcseKill(mapKeys(vm), alWrap(alShl(1, d)), vm), d, e))
			}
		} else {
			ud := xaBeA64PeepLiveUd(ins, 0, 0, nil)
			dm0 := alShr(ud, 29)
			dm := func() any { if (alEq(op, alSym("movk")) && (nth(1, ins) < 29)) { return (dm0 | alWrap(alShl(1, nth(1, ins)))) }; return dm0 }()
			vm1 := func() any {
				if (ud == 536870911) {
					return map[any]any{}
				} else if (dm == 0) {
					return vm
				} else {
					return xaBeA64VcseKill(mapKeys(vm), dm, vm)
				}
			}()
			return xaBeA64AcseXfer(r1, vm1)
		}
	}
}

// Propagate `out-vm` across a basic-block boundary into `tbid`, stripping `x16`/`x17` (AArch64 veneer/A-CSP discipline).
// local
func xaBeA64AcsePropEdge(tbid int64, nb int64, outVm any, inM any, chg any) any {
	if ((tbid < 0) || (tbid >= nb)) {
		return alCons(chg, inM)
	} else {
		safeVm := func() any { if (alLen(outVm) == 0) { return outVm }; return xaBeA64VcseKill(mapKeys(outVm), 196608, outVm) }()
		old := func() any { if alHas(inM, tbid) { return alGet(inM, tbid) }; return alSym("top") }()
		nw := xaBeA64AcseMeet(old, safeVm)
		if alTruthy(xaBeA64AcseStateEqP(old, nw)) {
			return alCons(chg, inM)
		} else {
			return alCons(true, alPut(inM, tbid, nw))
		}
	}
}

// One forward sweep of Kildall available-expression dataflow over `bvec[0..nb)`.
// local
func xaBeA64AcseSweep(bvec any, i int64, nb int64, lblM any, inM any, chg any) any {
	if (i >= nb) {
		return alCons(chg, inM)
	} else {
		st := func() any { if alHas(inM, i) { return alGet(inM, i) }; return alSym("top") }()
		if alEq(st, alSym("top")) {
			return xaBeA64AcseSweep(bvec, alWrap((i + 1)), nb, lblM, inM, chg)
		} else {
			blk := alVecRef(bvec, i)
			outVm := xaBeA64AcseXfer(nth(0, blk), st)
			succs := nth(1, blk)
			ftP := nth(2, blk)
			r1 := func() any { if (pairp(succs) && alHas(lblM, alHead(succs))) { return xaBeA64AcsePropEdge(alGet(lblM, alHead(succs)), nb, outVm, inM, chg) }; return alCons(chg, inM) }()
			r2 := func() any { if alTruthy(ftP) { return xaBeA64AcsePropEdge(alWrap((i + 1)), nb, outVm, alTail(r1), alHead(r1)) }; return r1 }()
			return xaBeA64AcseSweep(bvec, alWrap((i + 1)), nb, lblM, alTail(r2), alHead(r2))
		}
	}
}

// Iterate available-expression dataflow to exact fixpoint (`<= rem` sweeps), returning `in-m` or nil if unconverged.
// local
func xaBeA64AcseSolve(bvec any, nb int64, lblM any, inM any, rem int64) any {
	if (rem <= 0) {
		return nil
	} else {
		r := xaBeA64AcseSweep(bvec, 0, nb, lblM, inM, nil)
		if (!alTruthy(alHead(r))) {
			return alTail(r)
		} else {
			return xaBeA64AcseSolve(bvec, nb, lblM, alTail(r), alWrap((rem - 1)))
		}
	}
}

// Rewrite one basic block using converged entry available-expression map `vm`, appending reversed output onto `acc`.
// local
func xaBeA64AcseRwBlk(insns any, vm any, acc any) any {
	if (insns == nil) {
		return acc
	} else {
		ins := alHead(insns)
		op := alHead(ins)
		r1 := alTail(insns)
		if (alEq(op, alSym("bl")) || alEq(op, alSym("blr")) || alEq(op, alSym("svc"))) {
			return xaBeA64AcseRwBlk(r1, map[any]any{}, alCons(ins, acc))
		} else if alTruthy(func() any {
			e := xaBeA64VcseExpr(ins)
			return (!(e == nil))
		}()) {
			e := xaBeA64VcseExpr(ins)
			d := nth(1, ins)
			if (alHas(vm, d) && alEqual(alGet(vm, d), e)) {
				return xaBeA64AcseRwBlk(r1, vm, acc)
			} else {
				return xaBeA64AcseRwBlk(
					r1,
					alPut(xaBeA64VcseKill(mapKeys(vm), alWrap(alShl(1, d)), vm), d, e),
					alCons(ins, acc),
				)
			}
		} else if alTruthy(func() any {
			bf := xaBeA64VcseBmFold(ins, vm)
			return (!(bf == nil))
		}()) {
			bf := xaBeA64VcseBmFold(ins, vm)
			dm := alShr(xaBeA64PeepLiveUd(bf, 0, 0, nil), 29)
			vm1 := func() any { if (dm == 0) { return vm }; return xaBeA64VcseKill(mapKeys(vm), dm, vm) }()
			return xaBeA64AcseRwBlk(r1, vm1, alCons(bf, acc))
		} else {
			ud := xaBeA64PeepLiveUd(ins, 0, 0, nil)
			dm0 := alShr(ud, 29)
			dm := func() any { if (alEq(op, alSym("movk")) && (nth(1, ins) < 29)) { return (dm0 | alWrap(alShl(1, nth(1, ins)))) }; return dm0 }()
			vm1 := func() any {
				if (ud == 536870911) {
					return map[any]any{}
				} else if (dm == 0) {
					return vm
				} else {
					return xaBeA64VcseKill(mapKeys(vm), dm, vm)
				}
			}()
			return xaBeA64AcseRwBlk(r1, vm1, alCons(ins, acc))
		}
	}
}

// Emit rewritten IR across all blocks `bvec[0..nb)` using converged `in-m`.
// local
func xaBeA64AcseRwAll(bvec any, i int64, nb int64, inM any, acc any) any {
	if (i >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(bvec, i)
		st := func() any { if alHas(inM, i) { return alGet(inM, i) }; return alSym("top") }()
		vm := func() any { if alEq(st, alSym("top")) { return map[any]any{} }; return st }()
		return xaBeA64AcseRwAll(bvec, alWrap((i + 1)), nb, inM, xaBeA64AcseRwBlk(nth(0, blk), vm, acc))
	}
}

// Seed `in-m` with empty `(map)` for every local label whose address is taken via `adr-lbl`/`adr-lbl-add` (e.g. catch handlers).
// local
func xaBeA64AcseSeedAdr(xs any, lblM any, inM any) any {
	if (xs == nil) {
		return inM
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		in1 := func() any { if ((alEq(op, alSym("adr-lbl")) || alEq(op, alSym("adr-lbl-add"))) && alHas(lblM, nth(2, ins))) { return alPut(inM, alGet(lblM, nth(2, ins)), map[any]any{}) }; return inM }()
		return xaBeA64AcseSeedAdr(alTail(xs), lblM, in1)
	}
}

// CFG-wide Kildall available-expression CSE (`add-i`/`sub-i`/`movz`/`orr-bm`/`sbfm`/`ubfm`) + bitmask immediate folding.
// Eliminates redundant `add x16, base, #disp` across negative-index cold diamonds and loops, failing closed if unconverged.
func xaBeA64PpValCse(xs any) any {
	sp := xaBeA64AcseSplit(xs, 0, nil, map[any]any{}, nil)
	if (sp == nil) {
		return xs
	} else {
		bvec := alHead(sp)
		lblM := alTail(sp)
		nb := alLen(bvec)
		if ((nb == 0) || (nb > 800)) {
			return xs
		} else {
			in0 := xaBeA64AcseSeedAdr(xs, lblM, alPut(map[any]any{}, 0, map[any]any{}))
			inM := xaBeA64AcseSolve(bvec, nb, lblM, in0, 8)
			if (inM == nil) {
				return xs
			} else {
				return xaBeA64AcseRwAll(bvec, 0, nb, inM, nil)
			}
		}
	}
}

// Collect referenced branch/address-target labels into a map, or return `nil` if indirect `br` exists.
// local
func xaBeA64PpRefLbls(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alEq(op, alSym("br")) {
			return nil
		} else {
			tgt := func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case alSym("b"), alSym("b-far"):
					return alHead(alTail(ins))
				case alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"):
					return nth(2, ins)
				case alSym("adr-str-x"):
					return nth(3, ins)
				default:
					return xaBeA64LhJmpTgt(ins)
				}
			}()
			return xaBeA64PpRefLbls(
				alTail(xs),
				func() any { if (tgt == nil) { return m }; return alPut(m, tgt, true) }(),
			)
		}
	}
}

// Remove all `[x29, off] -> reg` entries whose mapped reg is in bitmask `def-m`.
// local
func xaBeA64FpKillMask(ks any, defM any, m any) any {
	if (ks == nil) {
		return m
	} else if alTruthy(func() any {
		r := alGet(m, alHead(ks))
		return (numberp(r) && (!((defM & alWrap(alShl(1, r))) == 0)))
	}()) {
		return xaBeA64FpKillMask(alTail(ks), defM, alDel(m, alHead(ks)))
	} else {
		return xaBeA64FpKillMask(alTail(ks), defM, m)
	}
}

// Intra-block `[x29, off]` spill/root slot reload forwarding across conditional branches and unreferenced labels (`safe-min <= off < -8`).
// local
func xaBeA64PpFwdFpLoop(xs any, refl any, safeMin any, fm any, acc any, chg any) any {
	if (xs == nil) {
		if alTruthy(chg) {
			return reverse(acc)
		} else {
			return nil
		}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (alEq(op, alSym("lbl")) && (!(refl == nil)) && (!(alHas(refl, alHead(alTail(ins)))))) {
			return xaBeA64PpFwdFpLoop(r1, refl, safeMin, fm, alCons(ins, acc), chg)
		} else if (alEq(op, alSym("lbl")) ||
			alEq(op, alSym("bl")) ||
			alEq(op, alSym("blr")) ||
			alEq(op, alSym("svc")) ||
			alEq(op, alSym("b")) ||
			alEq(op, alSym("b-far")) ||
			alEq(op, alSym("ret")) ||
			alEq(op, alSym("br")) ||
			alEq(op, alSym("brk"))) {
			return xaBeA64PpFwdFpLoop(r1, refl, safeMin, map[any]any{}, alCons(ins, acc), chg)
		} else if ((alEq(op, alSym("ldur-x")) || alEq(op, alSym("ldr-x"))) &&
			(nth(2, ins) == 29) &&
			(nth(3, ins) >= safeMin) &&
			(nth(3, ins) < -8) &&
			(nth(1, ins) < 29)) {
			rd := nth(1, ins)
			off := nth(3, ins)
			hit := func() any { if alHas(fm, off) { return alGet(fm, off) }; return -1 }()
			if (hit == rd) {
				return xaBeA64PpFwdFpLoop(r1, refl, safeMin, fm, acc, true)
			} else if (hit >= 0) {
				fm1 := xaBeA64FpKillMask(mapKeys(fm), alWrap(alShl(1, rd)), fm)
				return xaBeA64PpFwdFpLoop(
					r1,
					refl,
					safeMin,
					alPut(fm1, off, hit),
					alCons([]any{alSym("mov-rr"), rd, hit}, acc),
					true,
				)
			} else {
				fm1 := xaBeA64FpKillMask(mapKeys(fm), alWrap(alShl(1, rd)), fm)
				return xaBeA64PpFwdFpLoop(
					r1,
					refl,
					safeMin,
					func() any { if ((rd == 16) || (rd == 17)) { return fm1 }; return alPut(fm1, off, rd) }(),
					alCons(ins, acc),
					chg,
				)
			}
		} else if ((alEq(op, alSym("stur-x")) || alEq(op, alSym("str-x"))) && (nth(2, ins) == 29)) {
			rv := nth(1, ins)
			off := nth(3, ins)
			fm1 := func() any { if (!((off & 7) == 0)) { return map[any]any{} }; return alDel(fm, off) }()
			fm2 := func() any {
				if (((off & 7) == 0) &&
					(off >= safeMin) &&
					(off < -8) &&
					(rv < 29) &&
					(!(rv == 16)) &&
					(!(rv == 17))) {
					return alPut(fm1, off, rv)
				} else {
					return fm1
				}
			}()
			return xaBeA64PpFwdFpLoop(r1, refl, safeMin, fm2, alCons(ins, acc), chg)
		} else if (alEq(op, alSym("stp-off")) && (nth(3, ins) == 29)) {
			rt1 := nth(1, ins)
			rt2 := nth(2, ins)
			o1 := alWrap((nth(4, ins) * 8))
			o2 := alWrap((o1 + 8))
			fm1 := alDel(alDel(fm, o1), o2)
			fm2 := func() any { if ((o1 >= safeMin) && (o1 < -8) && (rt1 < 29) && (!(rt1 == 16)) && (!(rt1 == 17))) { return alPut(fm1, o1, rt1) }; return fm1 }()
			fm3 := func() any { if ((o2 >= safeMin) && (o2 < -8) && (rt2 < 29) && (!(rt2 == 16)) && (!(rt2 == 17))) { return alPut(fm2, o2, rt2) }; return fm2 }()
			return xaBeA64PpFwdFpLoop(r1, refl, safeMin, fm3, alCons(ins, acc), chg)
		} else if (alEq(op, alSym("ldp-off")) && (nth(3, ins) == 29)) {
			rt1 := nth(1, ins)
			rt2 := nth(2, ins)
			o1 := alWrap((nth(4, ins) * 8))
			o2 := alWrap((o1 + 8))
			dm := (func() any { if (rt1 < 29) { return alWrap(alShl(1, rt1)) }; return 0 }() | func() any { if (rt2 < 29) { return alWrap(alShl(1, rt2)) }; return 0 }())
			fm1 := func() any { if ((rt1 == 29) || (rt2 == 29)) { return map[any]any{} }; return xaBeA64FpKillMask(mapKeys(fm), dm, fm) }()
			fm2 := func() any { if ((o1 >= safeMin) && (o1 < -8) && (rt1 < 29) && (!(rt1 == 16)) && (!(rt1 == 17))) { return alPut(fm1, o1, rt1) }; return fm1 }()
			fm3 := func() any { if ((o2 >= safeMin) && (o2 < -8) && (rt2 < 29) && (!(rt2 == 16)) && (!(rt2 == 17))) { return alPut(fm2, o2, rt2) }; return fm2 }()
			return xaBeA64PpFwdFpLoop(r1, refl, safeMin, fm3, alCons(ins, acc), chg)
		} else if ((alTruthy(func() any {
					__xar_case_k := op
					switch __xar_case_k {
					case alSym("stur-x"), alSym("str-x"), alSym("stur-w"), alSym("str-w"), alSym("stur-h"), alSym("str-h"), alSym("stur-b"), alSym("str-b"), alSym("stur-d"), alSym("str-d"), alSym("stur-s"), alSym("str-s"), alSym("stur-q"), alSym("str-q"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"), alSym("stlr-x"), alSym("stlr-w"), alSym("stlr-h"), alSym("stlr-b"):
						return true
					default:
						return nil
					}
				}()) &&
				((nth(2, ins) == 29) || (nth(2, ins) == 31))) ||
			(alTruthy(func() any {
					__xar_case_k := op
					switch __xar_case_k {
					case alSym("stp-off"), alSym("stp-d-off"), alSym("stp-q-off"), alSym("stp-pre"), alSym("ldp-post"):
						return true
					default:
						return nil
					}
				}()) &&
				((nth(3, ins) == 29) || (nth(3, ins) == 31))) ||
			alTruthy(func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"), alSym("adr-str-x"):
					return true
				default:
					return nil
				}
			}())) {
			return xaBeA64PpFwdFpLoop(r1, refl, safeMin, map[any]any{}, alCons(ins, acc), chg)
		} else {
			ud := xaBeA64PeepLiveUd(ins, 0, 0, nil)
			dm0 := alShr(ud, 29)
			dm := func() any { if (alEq(op, alSym("movk")) && (nth(1, ins) < 29)) { return (dm0 | alWrap(alShl(1, nth(1, ins)))) }; return dm0 }()
			fm1 := func() any {
				if (ud == 536870911) {
					return map[any]any{}
				} else if ((alEq(op, alSym("movk")) || alTruthy(xaBeA64PeepSingleGprDefP(op))) &&
					alEqual(nth(1, ins), 29)) {
					return map[any]any{}
				} else if (dm == 0) {
					return fm
				} else {
					return xaBeA64FpKillMask(mapKeys(fm), dm, fm)
				}
			}()
			return xaBeA64PpFwdFpLoop(r1, refl, safeMin, fm1, alCons(ins, acc), chg)
		}
	}
}

// Run intra-block `[x29, off]` frame reload forwarding when `safe-min < -8` (returns `xs` eq-identical if unchanged).
func xaBeA64PpFwdFpReloads(xs any, safeMin any) any {
	if (safeMin >= -8) {
		return xs
	} else {
		r := xaBeA64PpFwdFpLoop(xs, xaBeA64PpRefLbls(xs, map[any]any{}), safeMin, map[any]any{}, nil, nil)
		if (r == nil) {
			return xs
		} else {
			return r
		}
	}
}

// True when `op` is an AArch64 register-offset load or store `(op rt rn rm sbit)`.
func xaBeA64LhRegoffOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
		return true
	default:
		return nil
	}
}

// True when `op` is a register-offset store (reads `rt` as well as `rn` and `rm`).
func xaBeA64LhRegoffStP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
		return true
	default:
		return nil
	}
}

// Local jump target of any direct branch (`b`/`b-far` and every conditional or `-far` form), or nil.
// Unlike `xa-be-a64-peep-br-tgt`, unconditional jumps count, so a cold path re-entering a loop is seen.
func xaBeA64LhJmpTgt(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("b"), alSym("b-far"):
		return alHead(alTail(ins))
	case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbnz"), alSym("cbz-far"), alSym("cbnz-far"):
		return nth(2, ins)
	case alSym("tbz"), alSym("tbnz"), alSym("tbz-far"), alSym("tbnz-far"):
		return nth(3, ins)
	default:
		return nil
	}
}

// Index labels (`lbl -> idx`) and jump target counts (`lbl -> count`) across IR vector `v`.
// local
func xaBeA64LhIndex(v any, i int64, n int64, lpos any, jcnt any) any {
	if (i >= n) {
		return alCons(lpos, jcnt)
	} else {
		ins := alVecRef(v, i)
		op := alHead(ins)
		if alEq(op, alSym("lbl")) {
			return xaBeA64LhIndex(v, alWrap((i + 1)), n, alPut(lpos, alHead(alTail(ins)), i), jcnt)
		} else {
			tgt := xaBeA64LhJmpTgt(ins)
			if (!(tgt == nil)) {
				return xaBeA64LhIndex(
					v,
					alWrap((i + 1)),
					n,
					lpos,
					alPut(jcnt, tgt, alWrap((func() any { if alHas(jcnt, tgt) { return alGet(jcnt, tgt) }; return 0 }() + 1))),
				)
			} else {
				return xaBeA64LhIndex(v, alWrap((i + 1)), n, lpos, jcnt)
			}
		}
	}
}

// Find the last backedge index `j > h` targeting `lbl`, or -1.
// local
func xaBeA64LhLastBe(v any, i int64, n int64, lbl any, best int64) any {
	if (i >= n) {
		return best
	} else {
		tgt := xaBeA64LhJmpTgt(alVecRef(v, i))
		return xaBeA64LhLastBe(
			v,
			alWrap((i + 1)),
			n,
			lbl,
			func() any { if alEqual(tgt, lbl) { return i }; return best }(),
		)
	}
}

// Return live-in GPR bitmask at label `lbl` using `lbl-m` and `lin-m` (dense `i64-vec` or map), failing closed to all-live.
func xaBeA64LhLiveAt(lbl any, lblM any, linM any) any {
	if (!(alHas(lblM, lbl))) {
		return 536870911
	} else {
		bid := alGet(lblM, lbl)
		if (!mapp(linM)) {
			if ((bid >= 0) && (bid < alLen(linM))) {
				return alVecRef(linM, bid)
			} else {
				return 536870911
			}
		} else if alHas(linM, bid) {
			return alGet(linM, bid)
		} else {
			return 536870911
		}
	}
}

// Public entry to `xa-be-a64-lh-index` for cold-diamond segment base hoisting.
func xaBeA64LhIndexPub(v any, i any, n any, lpos any, jcnt any) any {
	return xaBeA64LhIndex(v, i, n, lpos, jcnt)
}

// Scan natural loop slice `v[h..be]`: verify call-free, single-entry (or pure cold diamonds), collect `(def-m touch-m exit-live cands)`.
// local
func xaBeA64LhScanLoop(v any, i int64, h int64, be int64, n int64, lpos any, jcnt any, jsrc any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any, defM int64, tchM int64, exM int64, inJcnt any, llist any, cands any) any {
	if (i > be) {
		if (!pairp(cands)) {
			return nil
		} else if alTruthy(xaBeA64LhSingleEntryP(llist, jcnt, inJcnt)) {
			return []any{defM, tchM, exM, cands}
		} else {
			cd := xaBeA64LhCheckEntries(v, llist, n, h, be, jcnt, jsrc, lblM, linM, 0, 0, 0)
			if (cd == nil) {
				return nil
			} else {
				return []any{(defM | nth(1, cd)), (tchM | (nth(0, cd) | nth(1, cd))), (exM | nth(2, cd)), cands}
			}
		}
	} else {
		ins := alVecRef(v, i)
		op := alHead(ins)
		if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("bl"), alSym("blr"), alSym("svc"), alSym("brk"), alSym("br"), alSym("ret"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("adr-str-x"), alSym("b-far"):
				return true
			default:
				return nil
			}
		}()) {
			return nil
		} else {
			ud := xaBeA64PeepLiveUd(ins, 0, 0, nil)
			u := (ud & 536870911)
			d0 := alShr(ud, 29)
			d := func() any { if (alEq(op, alSym("movk")) && (nth(1, ins) < 29)) { return (d0 | alWrap(alShl(1, nth(1, ins)))) }; return d0 }()
			if (ud == 536870911) {
				return nil
			} else {
				dm1 := (defM | d)
				tm1 := (tchM | (u | d))
				ll1 := func() any { if alEq(op, alSym("lbl")) { return alCons(alHead(alTail(ins)), llist) }; return llist }()
				tgt := xaBeA64LhJmpTgt(ins)
				tpos := func() any { if ((!(tgt == nil)) && alHas(lpos, tgt)) { return alGet(lpos, tgt) }; return -1 }()
				inTgt := ((tpos >= h) && (tpos <= be))
				ij1 := func() any { if alTruthy(inTgt) { return alPut(inJcnt, tgt, alWrap((func() any { if alHas(inJcnt, tgt) { return alGet(inJcnt, tgt) }; return 0 }() + 1))) }; return inJcnt }()
				ex1 := func() any { if ((!(tgt == nil)) && (!alTruthy(inTgt))) { return (exM | xaBeA64LhLiveAt(tgt, lblM, linM)) }; return exM }()
				c1 := func() any {
					if ((alEq(op, alSym("add-i")) || alEq(op, alSym("sub-i"))) &&
						alEqual(nth(1, ins), 16) &&
						(nth(2, ins) < 29) &&
						(!(nth(2, ins) == 16)) &&
						(!(nth(2, ins) == 17)) &&
						(i < be) &&
						alTruthy(func() any {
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
																		t16 := xaBeA64LhVecTail(v, p2, e2, nil)
																		return xaBeA64PpDeadAfterP(16, t16, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 128)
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
						}())) {
						return alCons([]any{i, op, nth(2, ins), nth(3, ins)}, cands)
					} else {
						return cands
					}
				}()
				return xaBeA64LhScanLoop(
					v,
					alWrap((i + 1)),
					h,
					be,
					n,
					lpos,
					jcnt,
					jsrc,
					lblM,
					linM,
					callUseM,
					singleRetP,
					rawMvP,
					dm1,
					tm1,
					ex1,
					ij1,
					ll1,
					c1,
				)
			}
		}
	}
}

// True when every label inside `[h..be]` receives 100% of its incoming jumps from inside `[h..be]` (single-entry loop).
// local
func xaBeA64LhSingleEntryP(llist any, jcnt any, inJcnt any) any {
	if (llist == nil) {
		return true
	} else if alTruthy(func() any {
		l := alHead(llist)
		return (func() any { if alHas(jcnt, l) { return alGet(jcnt, l) }; return 0 }() == func() any { if alHas(inJcnt, l) { return alGet(inJcnt, l) }; return 0 }())
	}()) {
		return xaBeA64LhSingleEntryP(alTail(llist), jcnt, inJcnt)
	} else {
		return nil
	}
}

// Build `(key -> reg)` and preheader insns for loop-invariant `(op base disp)` pairs using dead caller-saved GPRs.
// local
func xaBeA64LhAssign(cands any, defM any, hLin any, busyM any, tail any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any, r int64, lim int64, km any, pins any) any {
	if ((cands == nil) || (lim <= 0) || (r >= 16)) {
		return alCons(km, reverse(pins))
	} else {
		c := alHead(cands)
		op := nth(1, c)
		base := nth(2, c)
		disp := nth(3, c)
		k := alCat(func() any { if alEq(op, alSym("add-i")) { return "+" }; return "-" }(), alCat(alStr(base), alCat(":", alStr(disp))))
		if ((!((defM & alWrap(alShl(1, base))) == 0)) ||
			((hLin & alWrap(alShl(1, base))) == 0) ||
			alHas(km, k)) {
			return xaBeA64LhAssign(
				alTail(cands),
				defM,
				hLin,
				busyM,
				tail,
				lblM,
				linM,
				callUseM,
				singleRetP,
				rawMvP,
				r,
				lim,
				km,
				pins,
			)
		} else {
			fr := xaBeA64LhFindFree(r, busyM, tail, lblM, linM, callUseM, singleRetP, rawMvP)
			if (fr < 0) {
				return alCons(km, reverse(pins))
			} else {
				return xaBeA64LhAssign(
					alTail(cands),
					defM,
					hLin,
					(busyM | alWrap(alShl(1, fr))),
					tail,
					lblM,
					linM,
					callUseM,
					singleRetP,
					rawMvP,
					alWrap((fr + 1)),
					alWrap((lim - 1)),
					alPut(km, k, fr),
					alCons([]any{op, fr, base, disp}, pins),
				)
			}
		}
	}
}

// Find next free caller-saved GPR `r in [r0..15]` not in `busy-m` and proven dead at loop fallthrough `tail`.
// local
func xaBeA64LhFindFree(r int64, busyM int64, tail any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any) any {
	if (r >= 16) {
		return -1
	} else if (((busyM & alWrap(alShl(1, r))) == 0) &&
		((tail == nil) ||
			alTruthy(xaBeA64PpDeadAfterP(r, tail, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32)))) {
		return r
	} else {
		return xaBeA64LhFindFree(alWrap((r + 1)), busyM, tail, lblM, linM, callUseM, singleRetP, rawMvP)
	}
}

// Rewrite loop slice `v[i..be]` replacing hoisted `(add-i/sub-i 16 base disp); (ldr/str-r* rt 16 rm sbit)` in `pos-m` with `xT`.
// local
func xaBeA64LhRwSlice(v any, i int64, be int64, km any, posM any, acc any) any {
	if (i > be) {
		return acc
	} else {
		ins := alVecRef(v, i)
		op := alHead(ins)
		if (alHas(posM, i) && (i < be)) {
			k := alCat(func() any { if alEq(op, alSym("add-i")) { return "+" }; return "-" }(), alCat(alStr(nth(2, ins)), alCat(":", alStr(nth(3, ins)))))
			nx := alVecRef(v, alWrap((i + 1)))
			if alHas(km, k) {
				return xaBeA64LhRwSlice(
					v,
					alWrap((i + 2)),
					be,
					km,
					posM,
					alCons([]any{alHead(nx), nth(1, nx), alGet(km, k), nth(3, nx), nth(4, nx)}, acc),
				)
			} else {
				return xaBeA64LhRwSlice(v, alWrap((i + 1)), be, km, posM, alCons(ins, acc))
			}
		} else {
			return xaBeA64LhRwSlice(v, alWrap((i + 1)), be, km, posM, alCons(ins, acc))
		}
	}
}

// Record verified candidate instruction indices into a fast lookup map.
// local
func xaBeA64LhPosMap(cands any, m any) any {
	if (cands == nil) {
		return m
	} else {
		return xaBeA64LhPosMap(alTail(cands), alPut(m, nth(0, alHead(cands)), true))
	}
}

// Build tail instruction list `v[i..e)` for exact fallthrough liveness checks (`e - i >= 34` when not at end of function).
func xaBeA64LhVecTail(v any, i int64, e int64, acc any) any {
	if (i >= e) {
		return reverse(acc)
	} else {
		return xaBeA64LhVecTail(v, alWrap((i + 1)), e, alCons(alVecRef(v, i), acc))
	}
}

// Walk AArch64 IR vector `v`, hoisting loop-invariant `add/sub x16, base, #disp` out of call-free single-entry loops.
// local
func xaBeA64LhWalk(v any, i int64, n int64, lpos any, jcnt any, jsrc any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any, acc any, chg any) any {
	if (i >= n) {
		if alTruthy(chg) {
			return reverse(acc)
		} else {
			return nil
		}
	} else {
		ins := alVecRef(v, i)
		op := alHead(ins)
		if (alEq(op, alSym("lbl")) &&
			(i > 0) &&
			alHas(jcnt, alHead(alTail(ins))) &&
			(!(alTruthy(func() any {
				__xar_case_k := alHead(alVecRef(v, alWrap((i - 1))))
				switch __xar_case_k {
				case alSym("b"), alSym("b-far"), alSym("ret"), alSym("br"), alSym("brk"):
					return true
				default:
					return nil
				}
			}())))) {
			lbl := alHead(alTail(ins))
			be := xaBeA64LhLastBe(v, alWrap((i + 1)), n, lbl, -1)
			sc := func() any {
				if (be > i) {
					return xaBeA64LhScanLoop(
						v,
						i,
						i,
						be,
						n,
						lpos,
						jcnt,
						jsrc,
						lblM,
						linM,
						callUseM,
						singleRetP,
						rawMvP,
						0,
						0,
						0,
						map[any]any{},
						nil,
						nil,
					)
				} else {
					return nil
				}
			}()
			if (sc == nil) {
				return xaBeA64LhWalk(
					v,
					alWrap((i + 1)),
					n,
					lpos,
					jcnt,
					jsrc,
					lblM,
					linM,
					callUseM,
					singleRetP,
					rawMvP,
					alCons(ins, acc),
					chg,
				)
			} else {
				defM := nth(0, sc)
				tchM := nth(1, sc)
				exM := nth(2, sc)
				cands := nth(3, sc)
				hLin := xaBeA64LhLiveAt(lbl, lblM, linM)
				busyM := (hLin | (tchM | exM))
				ftP := (!(alEq(alHead(alVecRef(v, be)), alSym("b"))))
				tail := func() any {
					if (alTruthy(ftP) && (alWrap((be + 1)) < n)) {
						return xaBeA64LhVecTail(
							v,
							alWrap((be + 1)),
							func() any { if (alWrap((be + 36)) < n) { return alWrap((be + 36)) }; return n }(),
							nil,
						)
					} else {
						return nil
					}
				}()
				as := xaBeA64LhAssign(
					reverse(cands),
					defM,
					hLin,
					busyM,
					tail,
					lblM,
					linM,
					callUseM,
					singleRetP,
					rawMvP,
					0,
					4,
					map[any]any{},
					nil,
				)
				km := alHead(as)
				pins := alTail(as)
				if (pins == nil) {
					return xaBeA64LhWalk(
						v,
						alWrap((i + 1)),
						n,
						lpos,
						jcnt,
						jsrc,
						lblM,
						linM,
						callUseM,
						singleRetP,
						rawMvP,
						alCons(ins, acc),
						chg,
					)
				} else {
					acc1 := xaRevPrepend(pins, acc)
					acc2 := xaBeA64LhRwSlice(v, i, be, km, xaBeA64LhPosMap(cands, map[any]any{}), acc1)
					return xaBeA64LhWalk(
						v,
						alWrap((be + 1)),
						n,
						lpos,
						jcnt,
						jsrc,
						lblM,
						linM,
						callUseM,
						singleRetP,
						rawMvP,
						acc2,
						true,
					)
				}
			}
		} else {
			return xaBeA64LhWalk(
				v,
				alWrap((i + 1)),
				n,
				lpos,
				jcnt,
				jsrc,
				lblM,
				linM,
				callUseM,
				singleRetP,
				rawMvP,
				alCons(ins, acc),
				chg,
			)
		}
	}
}

// Hoist loop-invariant `(add-i/sub-i 16 base disp)` out of call-free single-entry AArch64 loops into dead caller-saved GPRs.
func xaBeA64PpHoistBaseOff(ir any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any) any {
	v := xaAirListToVec(ir)
	n := alLen(v)
	if (n < 6) {
		return ir
	} else {
		ix := xaBeA64LhIndex(v, 0, n, map[any]any{}, map[any]any{})
		jsrc := xaBeA64CdJsrc(v, 0, n, map[any]any{})
		rw := xaBeA64LhWalk(
			v,
			0,
			n,
			alHead(ix),
			alTail(ix),
			jsrc,
			lblM,
			linM,
			callUseM,
			singleRetP,
			rawMvP,
			nil,
			nil,
		)
		if (rw == nil) {
			return ir
		} else {
			return rw
		}
	}
}

// True when `tgt` is a fatal non-returning exit trap (never returns or triggers GC recovery in caller).
func xaBeA64AbTrapP(tgt any) any {
	return (stringp(tgt) &&
		(alEqual(tgt, "rt_prim_oob") ||
			alEqual(tgt, "rt_prim_oob_val") ||
			alEqual(tgt, "rt_div_zero") ||
			alEqual(tgt, "rt_fx_ovf") ||
			alEqual(tgt, "rt_err_i64raw_ovf") ||
			alEqual(tgt, "rt_err_type") ||
			alEqual(tgt, "rt_err_pair") ||
			alEqual(tgt, "rt_err_not_num") ||
			alEqual(tgt, "rt_err_i64_val") ||
			alEqual(tgt, "rt_err_arity") ||
			alEqual(tgt, "rt_sb_stack_err") ||
			alEqual(tgt, "rt_sb_cap_err") ||
			alEqual(tgt, "rt_sandbox_fuel_err") ||
			alEqual(tgt, "rt_gc_oom")))
}

// Scan call-free function `v[0..n)` for `(add-i/sub-i 16 base disp); (ldr/str-r* ... 16 ...)` on incoming arg `base < 8`.
// Returns `(list tch-m first-def-m last-use-m cnt-m pos-m cands)` or nil if any non-trap call/indirect-branch exists.
// local
func xaBeA64AbScan(v any, i int64, n int64, lblM any, linM any, callUseM any, singleRetP any, rawMvP any, tchM int64, fdef any, luse any, cntM any, posM any, cands any) any {
	if (i >= n) {
		if pairp(cands) {
			return []any{tchM, fdef, luse, cntM, posM, cands}
		} else {
			return nil
		}
	} else {
		ins := alVecRef(v, i)
		op := alHead(ins)
		if (alEq(op, alSym("blr")) ||
			alEq(op, alSym("svc")) ||
			alEq(op, alSym("br")) ||
			(alEq(op, alSym("bl")) && (!alTruthy(xaBeA64AbTrapP(alHead(alTail(ins))))))) {
			return nil
		} else {
			ud := xaBeA64PeepLiveUd(ins, 0, 0, nil)
			u := (ud & 536870911)
			d0 := alShr(ud, 29)
			d := func() any { if (alEq(op, alSym("movk")) && (nth(1, ins) < 29)) { return (d0 | alWrap(alShl(1, nth(1, ins)))) }; return d0 }()
			if (ud == 536870911) {
				return nil
			} else {
				tm1 := (tchM | (u | d))
				fd1 := xaBeA64AbRecFdef(0, d, i, fdef)
				hit := alAnd(
					(alEq(op, alSym("add-i")) || alEq(op, alSym("sub-i"))),
					func() any {
						return alAnd(
							alEqual(nth(1, ins), 16),
							func() any {
								return alAnd(
									(nth(2, ins) >= 0),
									func() any {
										return alAnd(
											(nth(2, ins) < 8),
											func() any {
												return alAnd(
													(alWrap((i + 1)) < n),
													func() any {
														return alAnd(
															func() any {
																nx := alVecRef(v, alWrap((i + 1)))
																return alAnd(
																	xaBeA64LhRegoffOpP(alHead(nx)),
																	func() any {
																		return (alEqual(nth(2, nx), 16) &&
																			(!(alEqual(nth(3, nx), 16))) &&
																			((!alTruthy(xaBeA64LhRegoffStP(alHead(nx)))) || (!(alEqual(nth(1, nx), 16)))))
																	},
																)
															}(),
															func() any {
																return func() any {
																	p2 := alWrap((i + 2))
																	e2 := func() any { if (alWrap((p2 + 130)) < n) { return alWrap((p2 + 130)) }; return n }()
																	t16 := xaBeA64LhVecTail(v, p2, e2, nil)
																	return xaBeA64PpDeadAfterP(16, t16, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 128)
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
				k := func() any { if alTruthy(hit) { return alCat(func() any { if alEq(op, alSym("add-i")) { return "+" }; return "-" }(), alCat(alStr(nth(2, ins)), alCat(":", alStr(nth(3, ins))))) }; return nil }()
				lu1 := func() any { if alTruthy(hit) { return alPut(luse, nth(2, ins), i) }; return luse }()
				cm1 := func() any { if alTruthy(hit) { return alPut(cntM, k, alWrap((func() any { if alHas(cntM, k) { return alGet(cntM, k) }; return 0 }() + 1))) }; return cntM }()
				pm1 := func() any { if alTruthy(hit) { return alPut(posM, i, k) }; return posM }()
				c1 := func() any { if (alTruthy(hit) && (alGet(cm1, k) == 2)) { return alCons([]any{k, op, nth(2, ins), nth(3, ins)}, cands) }; return cands }()
				return xaBeA64AbScan(
					v,
					alWrap((i + 1)),
					n,
					lblM,
					linM,
					callUseM,
					singleRetP,
					rawMvP,
					tm1,
					fd1,
					lu1,
					cm1,
					pm1,
					c1,
				)
			}
		}
	}
}

// Record first write index `i` for every arg register `0..7` present in def-mask `d`.
// local
func xaBeA64AbRecFdef(r int64, d int64, i int64, fdef any) any {
	if (r >= 8) {
		return fdef
	} else if ((!((d & alWrap(alShl(1, r))) == 0)) && (!(alHas(fdef, r)))) {
		return xaBeA64AbRecFdef(alWrap((r + 1)), d, i, alPut(fdef, r, i))
	} else {
		return xaBeA64AbRecFdef(alWrap((r + 1)), d, i, fdef)
	}
}

// True when no branch at index `>= cut` in `v[cut..n)` targets any label at index `< cut`.
// local
func xaBeA64AbNoBackedgeP(v any, i int64, n int64, cut int64, lpos any) any {
	if (i >= n) {
		return true
	} else {
		tgt := xaBeA64LhJmpTgt(alVecRef(v, i))
		if ((!(tgt == nil)) && alHas(lpos, tgt) && (alGet(lpos, tgt) < cut)) {
			return nil
		} else {
			return xaBeA64AbNoBackedgeP(v, alWrap((i + 1)), n, cut, lpos)
		}
	}
}

// Insertion index right after entry label (and optional 3-insn stack-check prologue), only for frameless entries.
// local
func xaBeA64AbInsPos(v any, n int64) any {
	p := func() any {
		if ((n >= 5) &&
			alEq(alHead(alVecRef(v, 0)), alSym("lbl")) &&
			alEq(alHead(alVecRef(v, 1)), alSym("ldr-x")) &&
			alEqual(nth(1, alVecRef(v, 1)), 16) &&
			alEqual(nth(2, alVecRef(v, 1)), 28) &&
			alEq(alHead(alVecRef(v, 2)), alSym("cmp-sp")) &&
			alEq(alHead(alVecRef(v, 3)), alSym("bcond"))) {
			return 4
		} else if ((n >= 2) && alEq(alHead(alVecRef(v, 0)), alSym("lbl"))) {
			return 1
		} else {
			return -1
		}
	}()
	if ((p >= 0) &&
		(!(alEq(alHead(alVecRef(v, p)), alSym("stp-pre")))) &&
		(!(alEq(alHead(alVecRef(v, p)), alSym("sub-i"))))) {
		return p
	} else {
		return -1
	}
}

// Assign free AAPCS64 temporary GPRs `x9..x15` to repeated unmodified arg-base pairs `(op base disp)`.
// local
func xaBeA64AbAssign(cands any, tchM int64, fdef any, luse any, v any, n int64, lpos any, r int64, km any, pins any) any {
	if ((cands == nil) || (r >= 16)) {
		return alCons(km, reverse(pins))
	} else if (!((tchM & alWrap(alShl(1, r))) == 0)) {
		return xaBeA64AbAssign(cands, tchM, fdef, luse, v, n, lpos, alWrap((r + 1)), km, pins)
	} else {
		c := alHead(cands)
		k := nth(0, c)
		op := nth(1, c)
		base := nth(2, c)
		disp := nth(3, c)
		fd := func() any { if alHas(fdef, base) { return alGet(fdef, base) }; return n }()
		lu := func() any { if alHas(luse, base) { return alGet(luse, base) }; return -1 }()
		ok := alAnd(
			(fd > lu),
			func() any {
				return alOr((fd >= n), func() any { return xaBeA64AbNoBackedgeP(v, fd, n, fd, lpos) })
			},
		)
		if (!alTruthy(ok)) {
			return xaBeA64AbAssign(alTail(cands), tchM, fdef, luse, v, n, lpos, r, km, pins)
		} else {
			return xaBeA64AbAssign(
				alTail(cands),
				(tchM | alWrap(alShl(1, r))),
				fdef,
				luse,
				v,
				n,
				lpos,
				alWrap((r + 1)),
				alPut(km, k, r),
				alCons([]any{op, r, base, disp}, pins),
			)
		}
	}
}

// Emit rewritten call-free function `v[0..n)` inserting hoisted `pins` at `ins-pos` and replacing `pos-m` uses.
// local
func xaBeA64AbEmit(v any, i int64, n int64, insPos int64, pins any, km any, posM any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		a0 := func() any { if (i == insPos) { return xaRevPrepend(pins, acc) }; return acc }()
		if (alHas(posM, i) && alHas(km, alGet(posM, i)) && (alWrap((i + 1)) < n)) {
			nx := alVecRef(v, alWrap((i + 1)))
			rt := alGet(km, alGet(posM, i))
			return xaBeA64AbEmit(
				v,
				alWrap((i + 2)),
				n,
				insPos,
				pins,
				km,
				posM,
				alCons([]any{alHead(nx), nth(1, nx), rt, nth(3, nx), nth(4, nx)}, a0),
			)
		} else {
			return xaBeA64AbEmit(v, alWrap((i + 1)), n, insPos, pins, km, posM, alCons(alVecRef(v, i), a0))
		}
	}
}

// Hoist repeated `add/sub x16, arg, #disp` in frameless call-free functions into unused caller-saved `x9..x15` (100% veneer-safe).
func xaBeA64PpHoistArgBase(ir any, lblM any, linM any, callUseM any, singleRetP any, rawMvP any) any {
	v := xaAirListToVec(ir)
	n := alLen(v)
	ipos := xaBeA64AbInsPos(v, n)
	if ((n < 8) || (ipos < 0)) {
		return ir
	} else {
		sc := xaBeA64AbScan(
			v,
			0,
			n,
			lblM,
			linM,
			callUseM,
			singleRetP,
			rawMvP,
			0,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			nil,
		)
		if (sc == nil) {
			return ir
		} else {
			ix := xaBeA64LhIndex(v, 0, n, map[any]any{}, map[any]any{})
			as := xaBeA64AbAssign(
				reverse(nth(5, sc)),
				nth(0, sc),
				nth(1, sc),
				nth(2, sc),
				v,
				n,
				alHead(ix),
				9,
				map[any]any{},
				nil,
			)
			km := alHead(as)
			pins := alTail(as)
			if (pins == nil) {
				return ir
			} else {
				return xaBeA64AbEmit(v, 0, n, ipos, pins, km, nth(4, sc), nil)
			}
		}
	}
}

// Unit selftest covering positive and hostile-negative IR cases for gap-1 pairing, CFG avail-CSE, FP reload forwarding,
// the cset-gap fold (never drops a `cset` a `csel` still reads), `br` liveness (unknown jump-table successors), and
// loop base hoisting (never across a cold call path that re-enters the loop through an unconditional `b`).
func xaBeA64OptTrackbSelftest() any {
	g1Ok := xaBeA64PairGap1Store(
		[]any{
			[]any{alSym("stur-x"), 16, 0, 8},
			[]any{alSym("movz"), 16, 9, 0},
			[]any{alSym("stur-x"), 16, 0, 16},
			[]any{alSym("ret")},
		},
		true,
	)
	g1Live16 := xaBeA64PairGap1Store(
		[]any{
			[]any{alSym("stur-x"), 16, 0, 8},
			[]any{alSym("movz"), 16, 9, 0},
			[]any{alSym("stur-x"), 16, 0, 16},
			[]any{alSym("add-r"), 0, 0, 16},
			[]any{alSym("ret")},
		},
		true,
	)
	g1Live17 := xaBeA64PairGap1Store(
		[]any{
			[]any{alSym("stur-x"), 16, 0, 8},
			[]any{alSym("movz"), 16, 9, 0},
			[]any{alSym("stur-x"), 16, 0, 16},
			[]any{alSym("add-r"), 0, 0, 17},
			[]any{alSym("ret")},
		},
		nil,
	)
	g1Tls := xaBeA64PairGap1Store(
		[]any{
			[]any{alSym("str-x"), 16, 28, 216},
			[]any{alSym("ldr-x"), 16, 29, 0},
			[]any{alSym("str-x"), 16, 28, 224},
			[]any{alSym("ret")},
		},
		true,
	)
	g1Ldp := xaBeA64PairGap1Store(
		[]any{
			[]any{alSym("stur-x"), 24, 29, -72},
			[]any{alSym("ldp-off"), 24, 25, 29, -14},
			[]any{alSym("stur-x"), 23, 29, -80},
			[]any{alSym("ret")},
		},
		true,
	)
	g1LdpHaz := xaBeA64PairGap1Store(
		[]any{
			[]any{alSym("stur-x"), 24, 29, -72},
			[]any{alSym("ldp-off"), 23, 25, 29, -14},
			[]any{alSym("stur-x"), 23, 29, -80},
			[]any{alSym("ret")},
		},
		true,
	)
	cseDiam := xaBeA64PpValCse(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("add-i"), 8, 0, 11},
			[]any{alSym("ldrsw-rx"), 3, 8, 1, 1},
			[]any{alSym("cmp-r"), 2, 4},
			[]any{alSym("bcond"), "hs", ".Lc"},
			[]any{alSym("lbl"), ".Lj"},
			[]any{alSym("add-i"), 8, 0, 11},
			[]any{alSym("ldrsw-rx"), 5, 8, 2, 1},
			[]any{alSym("mov-rr"), 0, 5},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), ".Lc"},
			[]any{alSym("add-r"), 2, 2, 4},
			[]any{alSym("cmp-r"), 2, 4},
			[]any{alSym("bcond"), "lo", ".Lj"},
			[]any{alSym("brk"), 0},
		},
	)
	cseX16Lbl := xaBeA64PpValCse(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("add-i"), 16, 0, 11},
			[]any{alSym("ldrsw-rx"), 3, 16, 1, 1},
			[]any{alSym("cmp-r"), 2, 4},
			[]any{alSym("bcond"), "hs", ".Lc"},
			[]any{alSym("lbl"), ".Lj"},
			[]any{alSym("add-i"), 16, 0, 11},
			[]any{alSym("ldrsw-rx"), 5, 16, 2, 1},
			[]any{alSym("mov-rr"), 0, 5},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), ".Lc"},
			[]any{alSym("add-r"), 2, 2, 4},
			[]any{alSym("cmp-r"), 2, 4},
			[]any{alSym("bcond"), "lo", ".Lj"},
			[]any{alSym("brk"), 0},
		},
	)
	cseLoop := xaBeA64PpValCse(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("sbfm"), 4, 3, 0, 31},
			[]any{alSym("cmn-i"), 4, 1},
			[]any{alSym("bcond"), "ne", ".Le"},
			[]any{alSym("lbl"), ".Lh"},
			[]any{alSym("sbfm"), 4, 3, 0, 31},
			[]any{alSym("cmn-i"), 4, 1},
			[]any{alSym("bcond"), "ne", ".Le"},
			[]any{alSym("ldur-x"), 3, 0, 3},
			[]any{alSym("b"), ".Lh"},
			[]any{alSym("lbl"), ".Le"},
			[]any{alSym("mov-rr"), 0, 4},
			[]any{alSym("ret")},
		},
	)
	cseBm := xaBeA64PpValCse(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("orr-bm"), 4, 31, 61, 31},
			[]any{alSym("and-r"), 5, 2, 4},
			[]any{alSym("and-r"), 6, 3, 4},
			[]any{alSym("add-r"), 0, 5, 6},
			[]any{alSym("ret")},
		},
	)
	cseBr := xaBeA64PpValCse(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("add-i"), 16, 0, 11},
			[]any{alSym("br"), 1},
			[]any{alSym("lbl"), ".Lj"},
			[]any{alSym("add-i"), 16, 0, 11},
			[]any{alSym("ret")},
		},
	)
	cseAdr := xaBeA64PpValCse(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("adr-lbl"), 16, 10},
			[]any{alSym("movz"), 19, 42, 0},
			[]any{alSym("bl"), "rt_b_error"},
			[]any{alSym("movz"), 19, 7, 0},
			[]any{alSym("b"), 10},
			[]any{alSym("lbl"), 10},
			[]any{alSym("movz"), 19, 7, 0},
			[]any{alSym("mov-rr"), 0, 19},
			[]any{alSym("ret")},
		},
	)
	fpOk := xaBeA64PpFwdFpReloads(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("stur-x"), 1, 29, -24},
			[]any{alSym("cmp-i"), 2, 0},
			[]any{alSym("bcond"), "eq", ".Le"},
			[]any{alSym("ldur-x"), 1, 29, -24},
			[]any{alSym("lbl"), ".Le"},
			[]any{alSym("ret")},
		},
		-64,
	)
	fpAlloca := xaBeA64PpFwdFpReloads(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("stur-x"), 1, 29, -80},
			[]any{alSym("str-x"), 2, 0, 0},
			[]any{alSym("ldur-x"), 1, 29, -80},
			[]any{alSym("ret")},
		},
		-64,
	)
	fpCall := xaBeA64PpFwdFpReloads(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("stur-x"), 1, 29, -24},
			[]any{alSym("bl"), "rt_gc_run"},
			[]any{alSym("ldur-x"), 1, 29, -24},
			[]any{alSym("ret")},
		},
		-64,
	)
	fpMovk := xaBeA64PpFwdFpReloads(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("stur-x"), 1, 29, -24},
			[]any{alSym("movk"), 1, 4660, 16},
			[]any{alSym("ldur-x"), 1, 29, -24},
			[]any{alSym("ret")},
		},
		-64,
	)
	fpStrrx := xaBeA64PpFwdFpReloads(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("stur-x"), 1, 29, -24},
			[]any{alSym("str-rx"), 2, 29, 3, 0},
			[]any{alSym("ldur-x"), 1, 29, -24},
			[]any{alSym("ret")},
		},
		-64,
	)
	cseUnk := xaBeA64PpValCse(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("movz"), 4, 7, 0},
			[]any{alSym("unknown-a64-op"), 4, 5},
			[]any{alSym("movz"), 4, 7, 0},
			[]any{alSym("ret")},
		},
	)
	cgOk := xaBeA64PpTryCsetGap(
		[]any{alSym("cset"), 2, "lt"},
		[]any{
			[]any{alSym("movz"), 3, 5, 0},
			[]any{alSym("cmp-i"), 2, 0},
			[]any{alSym("csel"), 0, 4, 3, "ne"},
			[]any{alSym("ret")},
		},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		nil,
		true,
		nil,
	)
	cgReadsR := xaBeA64PpTryCsetGap(
		[]any{alSym("cset"), 2, "lt"},
		[]any{
			[]any{alSym("movz"), 3, 5, 0},
			[]any{alSym("cmp-i"), 2, 0},
			[]any{alSym("csel"), 0, 2, 3, "ne"},
			[]any{alSym("ret")},
		},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		nil,
		true,
		nil,
	)
	deadBr := xaBeA64PpDeadAfterP(
		3,
		[]any{
			[]any{alSym("br"), 16},
			[]any{alSym("lbl"), 1},
			[]any{alSym("movz"), 3, 0, 0},
			[]any{alSym("ret")},
		},
		map[any]any{},
		map[any]any{},
		nil,
		true,
		true,
		nil,
		16,
	)
	hbReent := xaBeA64LhSelftestRun(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("ldur-x"), 5, 0, 3},
			[]any{alSym("cmp-r"), 1, 2},
			[]any{alSym("bcond"), "ge", 92},
			[]any{alSym("lbl"), 91},
			[]any{alSym("cmp-r"), 1, 5},
			[]any{alSym("bcond"), "cs", 96},
			[]any{alSym("add-i"), 16, 0, 11},
			[]any{alSym("ldr-rx"), 6, 16, 1, 0},
			[]any{alSym("tst-bm"), 6, 0, 2},
			[]any{alSym("bcond"), "ne", 96},
			[]any{alSym("lbl"), 97},
			[]any{alSym("add-r"), 3, 3, 6},
			[]any{alSym("add-i"), 1, 1, 8},
			[]any{alSym("cmp-r"), 1, 2},
			[]any{alSym("bcond"), "lt", 91},
			[]any{alSym("b"), 92},
			[]any{alSym("lbl"), 92},
			[]any{alSym("mov-rr"), 0, 3},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 96},
			[]any{alSym("stp-pre"), 29, 30, 31, -2},
			[]any{alSym("mov-rr"), 29, 31},
			[]any{alSym("bl"), "rt_b_at"},
			[]any{alSym("mov-rr"), 6, 0},
			[]any{alSym("ldp-post"), 29, 30, 31, 2},
			[]any{alSym("b"), 97},
		},
	)
	hbMovk := xaBeA64LhSelftestRun(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("cmp-r"), 2, 3},
			[]any{alSym("bcond"), "ge", 92},
			[]any{alSym("lbl"), 91},
			[]any{alSym("add-i"), 16, 1, 11},
			[]any{alSym("ldr-rx"), 6, 16, 2, 0},
			[]any{alSym("add-r"), 4, 4, 6},
			[]any{alSym("movk"), 1, 4660, 16},
			[]any{alSym("add-i"), 2, 2, 8},
			[]any{alSym("cmp-r"), 2, 3},
			[]any{alSym("bcond"), "lt", 91},
			[]any{alSym("b"), 92},
			[]any{alSym("lbl"), 92},
			[]any{alSym("mov-rr"), 0, 4},
			[]any{alSym("ret")},
		},
	)
	hbTrap := xaBeA64LhSelftestRun(
		[]any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("ldur-x"), 5, 0, 3},
			[]any{alSym("cmp-r"), 1, 2},
			[]any{alSym("bcond"), "ge", 92},
			[]any{alSym("lbl"), 91},
			[]any{alSym("cmp-r"), 1, 5},
			[]any{alSym("bcond"), "cs", 96},
			[]any{alSym("add-i"), 16, 0, 11},
			[]any{alSym("ldr-rx"), 6, 16, 1, 0},
			[]any{alSym("add-r"), 3, 3, 6},
			[]any{alSym("add-i"), 1, 1, 8},
			[]any{alSym("cmp-r"), 1, 2},
			[]any{alSym("bcond"), "lt", 91},
			[]any{alSym("b"), 92},
			[]any{alSym("lbl"), 92},
			[]any{alSym("mov-rr"), 0, 3},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 96},
			[]any{alSym("stp-pre"), 29, 30, 31, -2},
			[]any{alSym("mov-rr"), 29, 31},
			[]any{alSym("bl"), "rt_prim_oob"},
			[]any{alSym("brk"), 0},
		},
	)
	return alAnd(
		alEqual(alTail(g1Ok), []any{[]any{alSym("movz"), 17, 9, 0}, []any{alSym("stp-off"), 16, 17, 0, 1}}),
		func() any {
			return alAnd(
				(g1Live16 == nil),
				func() any {
					return alAnd(
						(g1Live17 == nil),
						func() any {
							return alAnd(
								(g1Tls == nil),
								func() any {
									return alAnd(
										alEqual(alTail(g1Ldp), []any{[]any{alSym("stp-off"), 23, 24, 29, -10}, []any{alSym("ldp-off"), 24, 25, 29, -14}}),
										func() any {
											return alAnd(
												(g1LdpHaz == nil),
												func() any {
													return alAnd(
														(xaListLen(cseDiam) == 14),
														func() any {
															return alAnd(
																(xaListLen(cseX16Lbl) == 15),
																func() any {
																	return alAnd(
																		(xaListLen(cseLoop) == 13),
																		func() any {
																			return alAnd(
																				alEqual(cseBm, []any{
																					[]any{alSym("lbl"), "f"},
																					[]any{alSym("orr-bm"), 4, 31, 61, 31},
																					[]any{alSym("and-bm"), 5, 2, 61, 31},
																					[]any{alSym("and-bm"), 6, 3, 61, 31},
																					[]any{alSym("add-r"), 0, 5, 6},
																					[]any{alSym("ret")},
																				}),
																				func() any {
																					return alAnd(
																						(xaListLen(cseBr) == 6),
																						func() any {
																							return alAnd(
																								(xaListLen(cseAdr) == 10),
																								func() any {
																									return alAnd(
																										alEqual(fpOk, []any{
																											[]any{alSym("lbl"), "f"},
																											[]any{alSym("stur-x"), 1, 29, -24},
																											[]any{alSym("cmp-i"), 2, 0},
																											[]any{alSym("bcond"), "eq", ".Le"},
																											[]any{alSym("lbl"), ".Le"},
																											[]any{alSym("ret")},
																										}),
																										func() any {
																											return alAnd(
																												(xaListLen(fpAlloca) == 5),
																												func() any {
																													return alAnd(
																														(xaListLen(fpCall) == 5),
																														func() any {
																															return alAnd(
																																(xaListLen(fpMovk) == 5),
																																func() any {
																																	return alAnd(
																																		(xaListLen(fpStrrx) == 5),
																																		func() any {
																																			return alAnd(
																																				(xaListLen(cseUnk) == 5),
																																				func() any {
																																					return alAnd(
																																						(!(cgOk == nil)),
																																						func() any {
																																							return alAnd(
																																								(cgReadsR == nil),
																																								func() any {
																																									return alAnd(
																																										(deadBr == nil),
																																										func() any {
																																											return alAnd(
																																												(hbReent == nil),
																																												func() any {
																																													return alAnd(
																																														(hbMovk == nil),
																																														func() any {
																																															return alAnd((!(hbTrap == nil)), func() any { return xaBeA64Wave2Selftest() })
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

// Selftest helper: run `xa-be-a64-pp-hoist-base-off` on `ir` with fresh liveness, returning the rewrite or nil if unchanged.
// local
func xaBeA64LhSelftestRun(ir any) any {
	sp := xaBeA64PeepSplitBlksEx(
		ir,
		0,
		nil,
		nil,
		nil,
		0,
		0,
		477630463,
		477626369,
		nil,
		nil,
		nil,
		map[any]any{},
		nil,
	)
	lin := xaBeA64PeepLiveSolve(nth(0, sp), nth(1, sp), map[any]any{}, 477626369, nil, 8)
	rw := xaBeA64PpHoistBaseOff(ir, nth(1, sp), lin, nil, nil, nil)
	if alEq(rw, ir) {
		return nil
	} else {
		return rw
	}
}

// Fold paired `movz`/`movn` constants (`a`, `b` differing by `-a`, `~a`, or `a+1`) + `csel` into `csneg`/`csinv`/`csinc`, or nil.
// local
func xaBeA64PeepFoldCselImmOp(ins any, o0 any, csel any) any {
	op0 := alHead(ins)
	op1 := alHead(o0)
	a := nth(1, ins)
	v := nth(2, ins)
	sh0 := nth(3, ins)
	b := nth(1, o0)
	v2 := nth(2, o0)
	sh1 := nth(3, o0)
	dst := nth(1, csel)
	r1 := nth(2, csel)
	r2 := nth(3, csel)
	cc := nth(4, csel)
	if (!((a >= 0) &&
		(a <= 25) &&
		(b >= 0) &&
		(b <= 25) &&
		(!(a == b)) &&
		alEqual(sh0, 0) &&
		alEqual(sh1, 0) &&
		(xaBeA64CcCode(cc) < 14))) {
		return nil
	} else {
		cop := func() any {
			if (alEq(op0, alSym("movz")) && alEq(op1, alSym("movn")) && (v > 0) && (v2 == alWrap((v - 1)))) {
				return alSym("csneg")
			} else if (alEq(op0, alSym("movz")) && alEq(op1, alSym("movn")) && (v2 == v)) {
				return alSym("csinv")
			} else if (alEq(op0, alSym("movz")) && alEq(op1, alSym("movz")) && (v2 == alWrap((v + 1)))) {
				return alSym("csinc")
			} else if (alEq(op0, alSym("movn")) && alEq(op1, alSym("movz")) && (v2 == alWrap((v + 1)))) {
				return alSym("csneg")
			} else if (alEq(op0, alSym("movn")) && alEq(op1, alSym("movz")) && (v2 == v)) {
				return alSym("csinv")
			} else if (alEq(op0, alSym("movn")) && alEq(op1, alSym("movn")) && (v > 0) && (v2 == alWrap((v - 1)))) {
				return alSym("csinc")
			} else {
				return nil
			}
		}()
		if (cop == nil) {
			return nil
		} else if (alEqual(r1, a) && alEqual(r2, b)) {
			return []any{cop, dst, a, a, cc}
		} else if (alEqual(r1, b) && alEqual(r2, a)) {
			return []any{cop, dst, a, a, xaBeA64InvertCc(cc)}
		} else {
			return nil
		}
	}
}

// Fold 3/4-insn `neg-r`/`mvn-r`/`add-i 1` + pure `cmp` + `csel` and paired `movz`/`movn` + `[pure cmp]` + `csel` into `csneg`/`csinv`/`csinc`.
func xaBeA64PeepFoldCselFuse3(ins any, out any, lout any) any {
	op := alHead(ins)
	o0 := alHead(out)
	o1 := alHead(alTail(out))
	tailOut := alTail(alTail(out))
	tailLout := alTail(alTail(lout))
	laft := alHead(alTail(lout))
	if (alEq(op, alSym("neg-r")) || alEq(op, alSym("mvn-r")) || alEq(op, alSym("add-i"))) {
		d := nth(1, ins)
		if ((d >= 0) &&
			(d <= 25) &&
			alTruthy(xaBeA64PeepPureCmpP(alHead(o0))) &&
			alEq(alHead(o1), alSym("csel")) &&
			((xaBeA64PeepLiveUd(o0, 0, 0, nil) & xaBeA64PeepGbit(d)) == 0) &&
			(alEqual(nth(1, o1), d) || ((laft & xaBeA64PeepGbit(d)) == 0))) {
			fused := xaBeA64PeepFoldCselOp(ins, o1)
			if (fused == nil) {
				return nil
			} else {
				return []any{alSym("cselcmp"), o0, fused, tailOut, tailLout, laft}
			}
		} else {
			return nil
		}
	} else if ((alEq(op, alSym("movz")) || alEq(op, alSym("movn"))) &&
		(alEq(alHead(o0), alSym("movz")) || alEq(alHead(o0), alSym("movn")))) {
		b := nth(1, o0)
		if ((b >= 0) &&
			(b <= 25) &&
			alEq(alHead(o1), alSym("csel")) &&
			(alEqual(nth(1, o1), b) || ((laft & xaBeA64PeepGbit(b)) == 0))) {
			fused := xaBeA64PeepFoldCselImmOp(ins, o0, o1)
			if (fused == nil) {
				return nil
			} else {
				return []any{alSym("cselimm"), ins, fused, tailOut, tailLout, laft}
			}
		} else if ((b >= 0) &&
			(b <= 25) &&
			alTruthy(xaBeA64PeepPureCmpP(alHead(o1))) &&
			pairp(tailOut) &&
			alEq(alHead(alHead(tailOut)), alSym("csel")) &&
			((xaBeA64PeepLiveUd(o1, 0, 0, nil) & xaBeA64PeepGbit(b)) == 0) &&
			alTruthy(func() any {
				o2 := alHead(tailOut)
				lAft2 := alHead(tailLout)
				return (alEqual(nth(1, o2), b) || ((lAft2 & xaBeA64PeepGbit(b)) == 0))
			}())) {
			o2 := alHead(tailOut)
			fused := xaBeA64PeepFoldCselImmOp(ins, o0, o2)
			if (fused == nil) {
				return nil
			} else {
				lAft2 := alHead(tailLout)
				ud2 := xaBeA64PeepLiveUd(fused, 0, 0, nil)
				lBef2 := ((lAft2 & (536870911 ^ alShr(ud2, 29))) | (ud2 & 536870911))
				return []any{alSym("cselimm4"), ins, o1, alCons(fused, alTail(tailOut)), tailLout, lBef2}
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

